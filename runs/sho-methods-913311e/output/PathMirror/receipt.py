"""Read-only path custody evidence. No code loading, instruction evaluation, or grants."""
from collections import Counter
import csv
import gzip
import hashlib
import json
from pathlib import Path
import re
import struct

W5 = Path('runs/sho-bringup-913311e/output')
W6 = Path('runs/sho-init-913311e/export')
W10 = Path('runs/sho-libraries-913311e/generated')
PINS = {
    Path('Storm Hawks Sky Race/dev/game/sho.exe'): '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    W5 / 'CommandLine/cave_track.json': '405ef4c2bb2ddc249515283bb89df394c1dab908edd2fd687aa256e28fb41eda',
    W5 / 'CommandLine/saharr_test_2.json': '42213179e318a8b39c4c6a09930e5292ce3ebe7e768ab447ef8ae5cedfb16001',
    W5 / 'ReturnFrame/ledger.json': '0d266cd3c693f43071f527d5e521ba9c0127f2601b02db42b81a13bc11c5c1e1',
    W6 / 'functions.tsv': 'd60d2f5078df36870fa1a2d9294481a1f49fd261d4bc41744ba7a2001b9c81b3',
    W6 / 'indexed/sho.text.jsonl.gz': 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
    W10 / 'sites.tsv': '32451a8d864a04ca1f88928e0bc534ee89a7d9a5da7791c8e951fba9cc0f3547',
    W10 / 'services.tsv': '7e2005fa19c03401155c878f026ab63131843bc7650e5f11b51af5d1996e9952',
    W10 / 'guest_command.hpp': '728e51629ee2257c0568303379d84d0106272921694766d4b01d19ff4121e3f4',
    W10 / 'vfs_bootstrap_catalog.hpp': '8ff4f2cce3c2c678688e9e146d49bcc323541f2d89e4e8e8fe7ace6ad6ca6520',
}
BODIES = {
    0x403570: '2fa2405265b6c82ff04b64e66328a8740b848e9e411349fa18544760ef222e72',
    0x403f70: '5599df3b831ba578971db2db8d65b4c29598c01b48b581f68cb4c67d609846f3',
    0x404190: '57856941fc86f74f20b9477b6dad4e511f33e0f62e0315c606edeef4efc3f8a7',
    0x4046d0: 'a58875a82a35aae9916850110c00c21e3af15ac7ecaa6cb4d3cad102460b8759',
    0x404e00: '7c8b5456a475da49c073b06768a358decda30fe50edf5f552cb306212d8df69c',
}
SLOTS = {0x8a4838: 'SHLWAPI.dll!PathCanonicalizeA', 0x8a4688: 'MSVCR80.dll!getenv',
         0x8a4100: 'KERNEL32.dll!GetFullPathNameA', 0x8a4668: 'MSVCR80.dll!_putenv',
         0x8a47c4: 'MSVCR80.dll!_environ', 0x8a4550: 'MSVCR80.dll!__getmainargs'}
# Literal windows only. No source reconstruction or machine model.
WINDOWS = {
    0x40349a: 'ff1504418a00', 0x4032ff: '688c698a00', 0x40335c: 'e8bff9ffff',
    0x402e06: '80382f740c6a2f', 0x4035aa: '8bb42484010000', 0x4036ba: 'ff1550438a00',
    0x4036ec: 'c64424165cc64424172f', 0x403723: 'e808ebffff83c4188bceff1554438a00',
    0x403733: '508d4c247051ff1538488a0085c00f84b70000008d54246c528bceff15e0438a00',
    0x4038da: 'c3', 0x404078: '8d54244852', 0x404085: 'e8e6f4ffff83c40c',
    0x404e48: '8d4c24305651', 0x404e56: 'e815e7ffff83c40c',
    0x4041d4: '33ed', 0x4041ff: '68b46c8a00ff1588468a008bf083c4043bf5747b',
    0x40433d: '68386c8a00', 0x404371: 'ffd0', 0x4044f5: '68006c8a0056e870faffff',
    0x4046c1: 'c21c00', 0x40484f: '83ec1c8bcc', 0x40485d: 'ff1534438a00',
    0x404880: 'e80bf9ffff8ad8', 0x4048b9: '83c468c3',
}


def digest(data):
    return hashlib.sha256(data).hexdigest()


def inputs():
    for path, expected in PINS.items():
        with path.open('rb') as stream:
            assert hashlib.file_digest(stream, 'sha256').hexdigest() == expected, path
    return {p.as_posix(): pin for p, pin in PINS.items()}


def custody():
    def initializer(file, label):
        body = (W10 / file).read_bytes().split(label + b'{', 1)[1].split(b'};', 1)[0]
        return bytes(int(x, 16) for x in re.findall(rb'0x[0-9a-f]{2}', body))
    descriptor = initializer('vfs_bootstrap_catalog.hpp', b'game_data')
    assert digest(descriptor) == '5764255cafb26fb38955ce052340d7efb500a955f50d1cff72f75e8c6a369fd8'
    roots = re.findall(rb'<Path>\s*([^<\s]+)\s*</Path>', descriptor)
    assert roots == [b'../res', b'../big_res_packed']
    prefix = initializer('guest_command.hpp', b'prefix')
    profiles = {}
    for name in ('cave_track', 'saharr_test_2'):
        plan = json.loads((W5 / f'CommandLine/{name}.json').read_bytes())
        assert plan['launch_clearance'] is plan['observed_execution'] is False
        assert not plan['environment'] and plan['argv'] == [plan['module']] and not plan['winmain_tail']
        assert plan['getmainargs_expected_outputs_only']['envp'] == [0xa6b0d8, 0x30000c]
        assert plan['resource_roots'] == [r'C:\Storm Hawks Sky Race\dev\res', r'C:\Storm Hawks Sky Race\dev\big_res_packed']
        raw = bytes.fromhex(plan['page']['initial_hex'])
        module = rb'C:\Storm Hawks Sky Race\dev\game\sho.exe'
        assert raw == (struct.pack('<4I', 0x300010, 0x30003b, 0, 0) + b'"' + module + b'"\0' +
                       (module + b'\0') * 2 + b'C:\\runs\\offline\\' + name.encode() + b'\0')
        assert (prefix == raw) == (name == 'saharr_test_2')
        profiles[name] = {'bytes': len(raw), 'prefix_sha256': digest(raw), 'W10_selected': prefix == raw}
    return {'profile': profiles, 'descriptor_paths': [v.decode() for v in roots], 'module_descriptor_sha256': digest(descriptor)}


def literal_pe():
    image = next(iter(PINS)).read_bytes()
    nt = struct.unpack_from('<I', image, 0x3c)[0]
    base = struct.unpack_from('<I', image, nt + 52)[0]
    pos = nt + 24 + struct.unpack_from('<H', image, nt + 20)[0]
    assert base == 0x400000
    for expected in (b'.text', b'.rdata'):
        name, length, rva, size, at = struct.unpack_from('<8sIIII', image, pos)
        assert name.rstrip(b'\0') == expected and at == rva and size >= length
        if expected == b'.text':
            text = image[at:at + length]
            text_base = base + rva
        pos += 40
    for pc, value in WINDOWS.items():
        assert image.startswith(bytes.fromhex(value), pc - base), hex(pc)
    assert image.count(b'BW_RES_PATH\0') == 1 and image.startswith(b'BW_RES_PATH\0', 0x8a6cb4 - base)
    assert image.startswith(b'from paths.xml\0', 0x8a6c00 - base) and image.startswith(b'paths.xml\0', 0x8a6c38 - base)
    desc = struct.unpack_from('<I', image, nt + 24 + 104)[0]
    named = {}
    while True:
        lookup, _, _, module, table = struct.unpack_from('<5I', image, desc)
        if not module:
            break
        dll = image[module:image.index(0, module)].decode('ascii')
        while (value := struct.unpack_from('<I', image, lookup)[0]):
            if base + table in SLOTS:
                assert value < 0x80000000
                named[base + table] = dll + '!' + image[value+2:image.index(0, value+2)].decode('ascii')
            lookup += 4
            table += 4
        desc += 20
    assert named == SLOTS
    hits = {}
    for slot in SLOTS:
        for ref in re.finditer(re.escape(struct.pack('<I', slot)), text):
            at = ref.start()
            prefix = text[at-2:at]
            if prefix[-1:] == b'\xa1':
                prefix = prefix[-1:]
            assert prefix in (b'\xff\x15', b'\x8b\x1d', b'\xa1'), (hex(slot), hex(text_base + at))
            hits[text_base + at - len(prefix)] = slot, prefix.hex()
    return hits


def listing():
    ranges = {}
    with (W6 / 'functions.tsv').open(encoding='ascii') as stream:
        for row in csv.DictReader(stream, delimiter='\t'):
            root = int(row['entry_va'], 16)
            if root not in BODIES:
                continue
            assert row['thunk'] == '0'
            ranges[root] = [tuple(int(v, 16) for v in pair.split('-')) for pair in row['inclusive_ranges'].split(';')]
    rows = {root: [] for root in BODIES}
    with gzip.open(W6 / 'indexed/sho.text.jsonl.gz') as stream:
        for line in stream:
            row = json.loads(line)
            if row[0] > 0x404f3b:
                break
            for root, spans in ranges.items():
                if any(a <= row[0] <= b for a, b in spans):
                    rows[root].append(row)
    report = {}
    for root, body in rows.items():
        sha = digest(json.dumps(body, separators=(',', ':')).encode('ascii'))
        assert sha == BODIES[root]
        report[hex(root)] = {'rows': len(body), 'rows_sha256': sha}
    paired = json.loads((W5 / 'ReturnFrame/ledger.json').read_bytes())['pairs']
    paired_owners = [p['owner'] for p in paired]
    assert len(paired_owners) == 8 and not report.keys() & set(paired_owners)
    return {'W6_owners': report, 'paired_owners': paired_owners}


def ledgers(hits):
    with (W10 / 'services.tsv').open(encoding='ascii') as f:
        services = {int(r['va'], 16): r['service'] for r in csv.DictReader(f, delimiter='\t')}
    assert len(services) == 735 and not services.keys() & hits.keys()
    assert {pc for pc, svc in services.items() if svc in ('allocate_array', 'allocate_new', 'module_file_name')} == {
        0x401212, 0x40349a, 0x41f14f, 0x62317e, 0x811b82}
    witnesses = set(WINDOWS) | {0x40372d, 0x40374e, 0x403479, 0x403ff6, 0x4044fb, 0x40485d, 0x694da1, 0x694f65,
                                0x403733, 0x40420c, 0x4037b7, 0x4042b7, 0x40408a, 0x404e5b}
    evidence, incoming = {}, {}
    targets = {b'0x403570', b'0x404190'}
    needed = {hex(pc).encode() for pc in witnesses | hits.keys()}
    with (W10 / 'sites.tsv').open('rb') as f:
        for line in f:
            first = line.partition(b'\t')[0]
            if first not in needed and b'\tcall\t' not in line:
                continue
            pc, size, ops, owner, form, kind, target, why = line.rstrip(b'\r\n').split(b'\t')
            if target in targets and kind == b'call':
                incoming[pc.decode()] = [owner.decode(), target.decode()]
            if first in needed:
                evidence[int(pc, 16)] = (int(size), int(ops), owner.decode(), form.decode(), kind.decode(), why.decode())
    assert incoming == {'0x404085': ['0x403f70', '0x403570'], '0x404e56': ['0x404e00', '0x403570'],
                        '0x404880': ['0x4046d0', '0x404190']}
    assert witnesses <= evidence.keys() and hits.keys() - evidence.keys() == {0x79f91c}
    for pc, (slot, opcode) in hits.items():
        if pc == 0x79f91c:
            continue
        sz, ops, _, form, kind, reason = evidence[pc]
        shape = (6, 4, 'CALL', 'import:') if opcode == 'ff15' else (len(opcode)//2 + 4, 1, 'MOV', 'import-value:')
        assert (sz, ops, form, kind, reason) == (*shape[:3], 'stop', shape[3] + SLOTS[slot])
    for pc in (0x40372d, 0x40374e, 0x403479, 0x403ff6, 0x40485d, 0x404371, 0x4042b7, 0x694da1, 0x694f65):
        assert evidence[pc][4] == 'stop'
    return {'W10_services': dict(Counter(services.values())), 'incoming': incoming,
            'slots': {hex(pc): [hex(slot), opcode, SLOTS[slot]] for pc, (slot, opcode) in sorted(hits.items())},
            'witness_columns': ['size', 'ops', 'owner', 'mnemonic', 'kind', 'reason'],
            'W10_witnesses': {hex(k): v for k, v in sorted(evidence.items())}}


if __name__ == '__main__':
    print(json.dumps({'pins': inputs(), **custody(), **listing(), **ledgers(literal_pe())}, indent=2))
