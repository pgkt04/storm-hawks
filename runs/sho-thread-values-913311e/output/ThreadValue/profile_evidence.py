"""W37 supplemental profile/namespace evidence; no loader, target execution or call-permit producer."""
import argparse
import hashlib
import json
from pathlib import Path
import struct

SDK = Path('C:/Users/z/src/gta-chinatown-pc/output/win/clang64/include/ddk/wdm.h')
SDK_SHA = 'e0cff7f80d403ad20f04a33a1f1e5f6d5f7b190bb0474e80902a84583292c1ae'
IMAGE = 'Storm Hawks Sky Race/dev/game/sho.exe'
IMAGE_SHA = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
W34 = 'runs/sho-switch-data-913311e/'
HISTORIC = {
    'runs/sho-mutex-issuance-913311e/INDEX.json': '0c194ceeb50928dd90d82fbbd665d01ba089f5ef8702a2ec912d8cf1e94aad10',
    W34 + 'INDEX.json': '66d81cd0a00f2823e88df9552811933fd468d2cafb93f09ceb14846007a11ab0',
    W34 + 'source/tools/lift/whole/mutex_guest.hpp': '7129db0a284d20032eded36484881fb04c9c9743f80c05c13aa32b73499ef90b',
    W34 + 'source/tools/lift/guest_memory.hpp': 'd457f469b478d474974bb1c760c580b0bca1b97f728f55a3d0dfde1d3280822c',
    W34 + 'source/tools/lift/guest_heap.hpp': 'f443f40592a817b776a19d2ae238e8308e897e83de9b1ad1c6bf059497f5a742',
}


def require(ok, message):
    if not ok:
        raise ValueError(message)


def pinned(path, expected):
    contents = path.read_bytes()
    require(hashlib.sha256(contents).hexdigest() == expected, f'changed evidence: {path}')
    return contents


def sdk_word(lines):
    # Report only these two literal, pinned NT SDK declarations, not a theorem
    # about what an arbitrary implementation of a Win32 import returns.
    require(lines == [b'#define NtCurrentThread() ( (HANDLE)(LONG_PTR) -2 )',
                      b'#define ZwCurrentThread() NtCurrentThread()'], 'NT guest convention absent')
    return (-2) & 0xffffffff


def report(root):
    for path, sha in HISTORIC.items():
        pinned(root / path, sha)
    lines = pinned(SDK, SDK_SHA).splitlines()[15542:15544]
    word = sdk_word(lines)
    d = pinned(root / IMAGE, IMAGE_SHA)
    pe, = struct.unpack_from('<I', d, 60)
    machine, n = struct.unpack_from('<HH', d, pe + 4)
    cb, = struct.unpack_from('<H', d, pe + 20)
    opt = pe + 24
    coff, = struct.unpack_from('<H', d, opt)
    base, = struct.unpack_from('<I', d, opt + 28)
    size, = struct.unpack_from('<I', d, opt + 56)
    require(d[:2] == b'MZ' and d[pe:pe+4] == b'PE\0\0' and (machine, coff) == (0x14c, 0x10b),
            'not the pinned i386 PE32')
    page = word & ~4095
    require(base + size <= page, 'image covers reserved virtual labels')
    sections = []
    for i in range(n):
        p = opt + cb + i * 40
        name = d[p:p+8].rstrip(b'\0').decode('ascii')
        virtual, rva, raw, offset = struct.unpack_from('<4I', d, p+8)
        require(base <= base+rva < base+rva+virtual <= base+size and offset + raw <= len(d),
                f'invalid image extent: {name}')
        sections.append((name, base+rva, virtual, raw, offset))
    text, = [s for s in sections if s[0] == '.text']
    def text_bytes(va, width):
        delta = va - text[1]
        require(0 <= delta and delta + width <= min(text[2:4]), 'outside .text bytes')
        return d[text[4]+delta:text[4]+delta+width]
    # Storage disjointness rather than a permission lookup. A zero-filled
    # virtual tail does not prove a live branch, caller or initialized bit.
    cells = [0xa67cb8, 0xa67cc8]
    data, = [s for s in sections if s[0] == '.data']
    require(all(data[1] <= a and a+4 <= data[1]+data[2] for a in cells), 'caller cells outside data')
    parents = []
    for start, e8, locals_above in ((0x626b20, 0x626b33, 0), (0x626b50, 0x626b74, 8)):
        call = text_bytes(e8, 5)
        dest = e8 + 5 + int.from_bytes(call[1:], 'little', signed=True)
        require(call[0] == 0xe8 and dest == 0x626a30, 'not direct entry')
        parents.append(dict(owner=hex(start), e8=hex(e8), resume=hex(e8+5), target=hex(dest),
                            prefix=text_bytes(start, e8+5-start).hex(' '), room=locals_above))
    return dict(sdk_sha256=SDK_SHA, sdk_lines=[x.decode('ascii') for x in lines],
                defined_guest_word=hex(word), reserved_page=hex(page), pe_sha256=IMAGE_SHA,
                image_interval=[hex(base), hex(base+size)], history_cells=[hex(x) for x in cells],
                owner_prefix_to_first_denial=text_bytes(0x626a30, 0x16).hex(' '),
                orphan_not_entry=text_bytes(0x6269e1, 6).hex(' '), parents=parents, historic=HISTORIC,
                exclusion='No observed Win32 result; no call/entry permission or reachable path follows from these bytes.')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root', required=True, type=Path)
    print(json.dumps(report(parser.parse_args().root.resolve()), indent=2, sort_keys=True))
