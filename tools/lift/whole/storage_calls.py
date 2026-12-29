"""Exact standalone C++ storage calls. Never grant a thunk, import slot, or destructor."""
import csv
import hashlib
import io
from pathlib import Path

from emit import BASE, bounds, require

RUNS = Path(__file__).resolve().parents[3] / 'runs'
GUARDED_RELEASE = RUNS / 'sho-release-sites-913311e/approved.tsv'
LEDGERS = {
    RUNS / 'sho-lifetime-913311e/approved.tsv': '94b761f5ec86df41a4bf26b8ca7be780141e554d0b74f607420091f54eceab25',
    RUNS / 'sho-allocation-sites-913311e/approved.tsv': 'c55a97a12591c753a7f10f009bb14d0368f3d22ef15300eaa53189521048a2f2',
    GUARDED_RELEASE: '8d773db8b6b820ed370499874f21198b3769116254d7bb235dd88d9ff059ff25',
}
PROVIDERS = {
    'allocate_new': (0x694fd8, 0x8a4690, '??2@YAPAXI@Z'),
    'allocate_array': (0x694b89, 0x8a4690, '??2@YAPAXI@Z'),
    'release_new': (0x694fc6, 0x8a46a0, '??3@YAXPAX@Z'),
    'release_array': (0x69501a, 0x8a4658, '??_V@YAXPAX@Z'),
}
# Previously approved W10 scalar requests. Its lone dynamic new[] has a
# separate live stack-string proof and must never acquire a literal rule.
PREVIOUS = {0x41f14f: 0x31138, 0x62317e: 0x200, 0x811b82: 0x30}


def stack_store(code):
    # One MOV byte/dword to [ESP+disp8/disp32], strictly above the argument.
    # Only no-index SIB 24; 88/89 use a register, C6/C7 require /0 and an immediate.
    if len(code) < 4 or code[0] not in (0x88, 0x89, 0xc6, 0xc7) or code[2] != 0x24:
        return False
    modrm = code[1]
    if modrm & 0xc7 not in (0x44, 0x84):
        return False
    end = 4 if modrm < 0x80 else 7
    if code[0] in (0xc6, 0xc7):
        if modrm & 0x38:
            return False
        imm = 1 if code[0] == 0xc6 else 4
    else:
        imm = 0
    return len(code) == end + imm and int.from_bytes(code[3:end], 'little', signed=True) >= 4


def check_argument(raw, size, *, pc=None):
    if size is None:
        # The array caller has an intervening register-only SUB before CALL.
        require(raw in (b'\x50', b'\x51', b'\x53\x2b\xe8'), 'release-argument')
        return
    require(raw and raw[0] in (0x68, 0x6a), 'allocation-argument')
    length = 2 if raw[0] == 0x6a else 5
    require(len(raw) >= length and 0 < size <= 16 << 20 and
            int.from_bytes(raw[1:length], 'little', signed=True) == size, 'allocation-size')
    if pc == 0x62350f:
        # The following ADD only updates EDI and status.
        require(raw == bytes.fromhex('68 00020000 83c701'), 'append-allocation-window')
    elif pc == 0x68b5d2:
        # The ESI-relative publication also needs the live first allocation
        # and exact protected callers in ctor_pair::require_second.
        require(raw == bytes.fromhex('6a28 894620'), 'paired-allocation-window')
    else:
        require(len(raw) == length or stack_store(raw[length:]), 'allocation-stack-store')


def manifest():
    for path, expected in LEDGERS.items():
        raw = path.read_bytes()
        require(hashlib.sha256(raw).hexdigest() == expected, 'unreviewed storage callers')
        for row in csv.DictReader(io.StringIO(raw.decode('ascii')), delimiter='\t'):
            yield row, path == GUARDED_RELEASE


def load(image, layout, imports, denied, stubs):
    rules = {pc: (size, 'allocate_new') for pc, size in PREVIOUS.items()}
    require(all(stubs[pc][1] == name for pc, (_, name) in rules.items()), 'missing prior scalar site')
    for item, guarded in manifest():
        pc, owner, resume, target, slot, push, cleanup = (int(item[k], 16) for k in
            ('pc', 'owner', 'resume', 'target', 'slot', 'push', 'cleanup'))
        name = item['service']
        t, s, symbol = PROVIDERS[name]
        require((t, s) == (target, slot) and imports.get(slot) == 'MSVCR80.dll!' + symbol,
                'storage-import-mismatch')
        require(target in layout.thunks and target not in denied and pc not in stubs and pc not in rules and
                owner and owner not in layout.thunks and push < pc and resume == pc+5 <= cleanup and
                all(layout.owner(v) == owner and v not in denied for v in range(push, cleanup+3)),
                'storage-call-window')
        if guarded:
            # The JZ skips the PUSH, E8 and complete caller cleanup. Neither
            # path may borrow a register or flag definition from the other.
            require(name == 'release_new' and push == pc-1 and cleanup == resume and
                    image[pc-8-BASE:pc-BASE] == bytes.fromhex('8b4304 85c0 7409 50') and
                    all(layout.owner(v) == owner and v not in denied for v in range(pc-8, cleanup+4)),
                    'unconfirmed guarded release')
        # abi.allocation_sites already validates the E9 new[] -> scalar FF25 pair.
        if name != 'allocate_array':
            require(bounds(layout.rows[target]) == [(target, target+6)] and
                    image[target-BASE:target-BASE+6] == b'\xff\x25' + slot.to_bytes(4, 'little'), 'storage-stub')
        require(image[pc-BASE:resume-BASE] == b'\xe8' + (target-resume).to_bytes(4, 'little', signed=True)
                and image[cleanup-BASE:cleanup-BASE+3] == b'\x83\xc4\x04', 'storage-cdecl')
        size = int(item['size'], 16) if item['size'] else None
        require((size is None) == name.startswith('release_'), 'storage-size-contract')
        check_argument(image[push-BASE:pc-BASE], size, pc=pc)
        stubs[pc] = target, name, imports[slot]
        rules[pc] = (0 if size is None else size, name)
    return rules


def emit_rules(rules):
    yield 'std::span<const StorageRule> storage_rules() noexcept {'
    yield '    static constexpr StorageRule rules[] = {'
    for pc, (size, name) in sorted(rules.items()):
        yield f'        {{{pc:#x}u,{size:#x}u,Service::{name}}},'
    yield '    };'
    yield '    return rules;'
    yield '}'
