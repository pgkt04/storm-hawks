"""Static CRT issuance exclusion. Never imports the generator or evaluates client code."""
import argparse
import csv
from hashlib import sha256
import io
import json
from pathlib import Path
import struct

W34 = 'runs/sho-switch-data-913311e/generated'
SITES = 'cbca3958a93c3f7e96fba2196b7460948bf6c2a884543ce404bb86ebc13538fc'
CATALOG = '0edcb231753d6911aa38c65f05d5da77ad9d7df4e95a661486d955f06ce4f190'
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
CRT = 'runs/sho-aligned-storage-913311e/approved.tsv'
CRT_SHA = '5a3e48b7bc5e1a9508e312ceaef81362bbdba924db0b35febf93da2a8f165c84'
APPROVED = b'pc\towner\tresume\tslot\tservice\n0x626a39\t0x626a30\t0x626a3f\t0x8a4078\tcurrent_thread\n'
MATRIX = {pc: 'matrix_product\td3dx9_36.dll!D3DXMatrixMultiply' for pc in (0x50cd7f, 0x50cd94, 0x5693a1)}
SYNC = {**{pc: 'semaphore_create\tKERNEL32.dll!CreateSemaphoreA' for pc in (0x89725b, 0x89728b)},
        **{pc: 'mutex_create\tKERNEL32.dll!CreateMutexA' for pc in (0x89a356, 0x89a396)}}
THREAD = {0x626a39: 'current_thread\tKERNEL32.dll!GetCurrentThread'}


def require(value, message):
    if not value:
        raise ValueError(message)


def pinned(path, digest):
    raw = path.read_bytes()
    require(sha256(raw).hexdigest() == digest, f'wrong digest: {path}')
    return raw


def line(sites, pc):
    start = sites.index(f'\n{pc:#x}\t'.encode()) + 1
    end = sites.index(b'\n', start)
    return start, end, sites[start:end].split(b'\t')


def project(sites, extra):
    """Pin all unaffected rows, targets, owners and stop reasons byte for byte."""
    view = memoryview(sites)
    out = sha256()
    last = 0
    for pc in sorted(extra):
        start, end, row = line(sites, pc)
        require(start > last and row[4:6] == [b'CALL', b'stop'], 'unexpected promotion')
        out.update(view[last:start])
        row[5], row[7] = b'service', b''
        out.update(b'\t'.join(row))
        last = end
    out.update(view[last:])
    return out.hexdigest()


def issuance(root, sites, services):
    image = pinned(root / 'Storm Hawks Sky Race/dev/game/sho.exe', IMAGE)
    # The pinned PE32 has raw offset == RVA throughout .text; no loader or mapping.
    require(struct.unpack_from('<8sIIII', image, 0x200) ==
            (b'.text\0\0\0', 4859895, 4096, 4861952, 4096), 'text range')
    text = memoryview(image)[4096:4096 + 4859895]
    def at(pc, expected):
        start = pc - 0x401000
        require(start >= 0 and text[start:start + len(expected)] == expected, f'bytes at {pc:#x}')

    # Same malloc slot, but no admitted site or initialization service.
    at(0x74f6b4, bytes.fromhex('6a0c ff15bc458a00'))
    at(0x74f6c6, bytes.fromhex('e855fdffff'))
    at(0x74f464, bytes.fromhex('c706ffffffff c7460400000000 ff1534418a00'))
    at(0x74f47e, bytes.fromhex('894608'))
    at(0x74f7a9, bytes.fromhex('e8f2feffff a38ce4a600'))
    held = {0x74f6b6: 'MSVCR80.dll!malloc', 0x74f471: 'KERNEL32.dll!CreateEventA',
            0x74f6d3: 'MSVCR80.dll!free', 0x74f51d: 'KERNEL32.dll!CloseHandle',
            0x74f52b: 'MSVCR80.dll!free', 0x74f4c6: 'KERNEL32.dll!WaitForSingleObject',
            0x74f4b6: 'KERNEL32.dll!InterlockedIncrement'}
    for pc in (0x74f581, 0x74f640, 0x74f781, 0x74f88e):
        held[pc] = 'KERNEL32.dll!InterlockedDecrement'
        held[pc + 14] = 'KERNEL32.dll!SetEvent'
    for pc, name in held.items():
        row = line(sites, pc)[2]
        require(row[1] == b'6' and row[4:] == [b'CALL', b'stop', b'', b'import:' + name.encode()]
                and pc not in services, f'non-stop {pc:#x}')

    records = csv.DictReader(io.StringIO(pinned(root / CRT, CRT_SHA).decode('ascii')), delimiter='\t')
    rules = {}
    for record in records:
        pc, push, slot, size = (int(record[k], 16) for k in ('pc', 'push', 'slot', 'size'))
        alignment = int(record['alignment'] or '0', 16)
        name, target = ('aligned_allocate', '_aligned_malloc') if alignment else ('c_allocate', 'malloc')
        require(slot == (0x8a4624 if alignment else 0x8a45bc) and record['service'] == name, 'family')
        require(alignment in (0, 16) and pc not in rules, 'alignment or duplicate')
        if alignment:
            at(push - 2, b'\x6a\x10')
        literal = b'\x6a' + bytes([size]) if size <= 127 else b'\x68' + size.to_bytes(4, 'little')
        require(push + len(literal) == pc, 'nonadjacent size')
        at(push, literal + b'\xff\x15' + slot.to_bytes(4, 'little'))
        row = line(sites, pc)[2]
        require(row[3:6] == [record['owner'].encode(), b'CALL', b'service'], 'allocation service site')
        require(services[pc] == name + '\tMSVCR80.dll!' + target, 'allocation import')
        rules[pc] = size, alignment
    actual = {pc for pc, name in services.items() if name.split('\t')[0] in ('c_allocate', 'aligned_allocate')
              or name.endswith(('!malloc', '!_aligned_malloc'))}
    require(actual == rules.keys() and 0x74f6b6 not in actual, 'CRT projection')
    return {'held': {hex(k): v for k, v in sorted(held.items())},
            'crt_ordinary_bytes': {hex(k): n for k, (n, a) in rules.items() if not a},
            'crt_aligned_sites': sum(a != 0 for _, a in rules.values()), 'counter_grants': []}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for key in ('root', 'baseline', 'approved'):
        parser.add_argument('--' + key, type=Path, required=True)
    for key in ('baseline-sha', 'baseline-catalog-sha', 'approved-sha'):
        parser.add_argument('--' + key, required=True)
    parser.add_argument('--post', type=Path)
    args = parser.parse_args()
    require(pinned(args.approved, args.approved_sha) == APPROVED, 'only current_thread approved')
    base = args.root / W34
    catalog = json.loads(pinned(base / 'generated.json', CATALOG))
    sites = pinned(base / 'sites.tsv', SITES)
    old = pinned(base / 'services.tsv', catalog['files']['services.tsv']).decode('ascii').splitlines()
    services = {int(row.split('\t')[0], 16): row.split('\t', 1)[1] for row in old[1:]}
    require(len(services) == 1961, 'prior services')
    report = issuance(args.root, sites, services)
    for name, pin in {'crt_reserve_sites.hpp': '692c1b112baea7c09317f7b2e412669bd7263a741de6519f8dfbb8820c9453cc',
                      'crt_reserve.hpp': 'b105637a7cc929d51b717983dc031cf289fa261b92e3e242765c72c4df868219',
                      'atomic_abi.hpp': '9554290c786149ab0f5a224e9d119ea72f038b51a8f050c41e332fdc460ab621'}.items():
        pinned(args.root / 'tools/lift/whole' / name, pin)

    def audit(folder, manifest, extra):
        files = manifest['files']
        require(manifest['inputs']['compiler'][CRT] == CRT_SHA, 'changed CRT approvals')
        for name in ('program.cpp', 'switches.tsv'):
            require(files[name] == catalog['files'][name], 'changed ' + name)
            pinned(folder / name, files[name])
        digest = project(sites, extra)
        require(files['sites.tsv'] == digest, 'unexpected site delta')
        if folder.resolve() != base.resolve():
            pinned(folder / 'sites.tsv', digest)
        rows = services | extra
        expected = old[0] + '\n' + ''.join(f'{pc:#x}\t{rows[pc]}\n' for pc in sorted(rows))
        require(pinned(folder / 'services.tsv', files['services.tsv']) == expected.encode(), 'service delta')
        return {'sites': digest, 'services': len(rows)}

    approved_bases = {SITES: {}, project(sites, MATRIX): MATRIX, project(sites, MATRIX | SYNC): MATRIX | SYNC}
    require(args.baseline_sha in approved_bases, 'not exact W34/35/36')
    extra = approved_bases[args.baseline_sha]
    baseline = json.loads(pinned(args.baseline / 'generated.json', args.baseline_catalog_sha))
    report['baseline'] = audit(args.baseline, baseline, extra)
    if args.post:
        report['post'] = audit(args.post, json.loads((args.post / 'generated.json').read_bytes()), extra | THREAD)
    print(json.dumps(report, sort_keys=True, indent=2))


if __name__ == '__main__':
    main()
