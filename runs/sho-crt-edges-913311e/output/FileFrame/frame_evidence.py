"""Verify selected frame anchors as literal PE bytes + frozen ledgers. No instruction processing."""
import csv
import hashlib
import io
import json
from pathlib import Path
import struct
import sys


IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
MANIFEST = 'bed6a70d965d72d5c6f6b84740f42701e22885be06dac8316dbe2930eedad2e0'
SITES = '62738a69afb48174ea38128af439b2f31772a0d85388d504dbdc72a9817f0ff0'
OWNERS = '6ad64025814a80a6416749c2a557eb5bca113faadf3cdc3f86beab4ae132e759'
# Additional anchors for the object, outer frame and disabled diary contracts.
# The peer witness checks exact typed collars including all output references.
ANCHORS = {
    0x403d10: {0x403d8c:'89460c'},
    0x403e60: {0x403e84:'6a40', 0x403ead:'8906'},
    0x404190: {0x40419e:'81ecb4000000', 0x4041be:'8d8424c8000000', 0x4041cb:'8bf9',
               0x4041d4:'33ed', 0x404358:'8b4f0c', 0x404360:'55', 0x404361:'8d942490000000',
               0x404369:'c68424d800000005', 0x404371:'ffd0', 0x4046c1:'c21c00'},
    0x4046d0: {0x40484f:'83ec1c', 0x40487e:'8b08', 0x404880:'e80bf9ffff'},
    0x4048c0: {0x404946:'b9103fa500', 0x404953:'e808f5ffff', 0x404965:'c78608000000103fa500',
               0x40496f:'8b8608000000'},
    0x408fb0: {0x408fd1:'6a20', 0x408ff2:'e8390d0100'},
    0x419d20: {0x419d20:'0f31', 0x419d22:'894108', 0x419d25:'89510c'},
    0x419d30: {0x419d68:'c706747e8a00'},
    0x419df0: {0x419dfe:'83ec5c', 0x419e0c:'8d44246c', 0x419e16:'8bd9', 0x419e27:'8b7c247c',
               0x419e53:'837f1400', 0x419e80:'e85b6d2000', 0x419e89:'8bf0', 0x419e9a:'83c304',
               0x419eac:'8d4c2448', 0x419eb1:'6a00', 0x419eb5:'c744247c02000000',
               0x419ebd:'ff1554438a00', 0x419ec3:'50', 0x419ec4:'ff15d8408a00',
               0x419ed8:'ff1538438a00', 0x419ee0:'e83bfeffff', 0x419ee9:'8b442448',
               0x419ef2:'8b8c2480000000', 0x419efb:'743f', 0x419f3c:'2410', 0x419f57:'c20800'},
    0x620be0: {0x620c07:'803da87ba60000', 0x620c10:'b8b07ba600'},
}
STOPS = {0x404371:'not-near-direct-call', 0x419ec4:'import:KERNEL32.dll!GetFileAttributesExA',
         0x419d20:'instruction:RDTSC'}


def require(condition, label):
    if not condition:
        raise ValueError('unreviewed ' + label)


def read(path, digest):
    data = path.read_bytes()
    require(hashlib.sha256(data).hexdigest() == digest, path.name)
    return data


def receipt(root):
    build = root / 'runs/sho-effects-913311e/generated'
    report = json.loads(read(build / 'generated.json', MANIFEST))
    files = report['files']
    require(report['space'] == 'saharr_test_2' and report['inputs']['client'] == IMAGE and
            files['sites.tsv'] == SITES, 'build identity')
    read(build / 'guest_command.hpp', files['guest_command.hpp'])
    producer = 'tools/lift/whole/vfs_descriptor.py'
    read(root / producer, report['inputs']['compiler'][producer])
    image = read(root / 'Storm Hawks Sky Race/dev/game/sho.exe', IMAGE)
    pe = struct.unpack_from('<I', image, 60)[0]
    optional = pe + 24
    text = optional + struct.unpack_from('<H', image, pe + 20)[0]
    require(image[text:text+8] == b'.text\0\0\0' and struct.unpack_from('<I', image, optional+28)[0] == 0x400000
            and struct.unpack_from('<III', image, text+12) == (0x1000, 0x4a3000, 0x1000), 'text layout')
    expected = {va: (owner, bytes.fromhex(raw)) for owner, nodes in ANCHORS.items() for va, raw in nodes.items()}
    # W13 supplies only ownership. Read no other listing or generated body.
    owner_map = read(root / 'runs/sho-methods-913311e/export/functions.tsv', OWNERS)
    covered = set()
    for row in csv.DictReader(io.StringIO(owner_map.decode('ascii')), delimiter='\t'):
        entry = int(row['entry_va'], 16)
        if entry not in ANCHORS:
            continue
        require(entry not in covered and row['thunk'] == '0', 'owner')
        covered.add(entry)
        spans = [tuple(int(x, 16) for x in s.split('-')) for s in row['inclusive_ranges'].split(';')]
        for label in ANCHORS[entry]:
            raw = expected[label][1]
            require(any(a <= label and label + len(raw) - 1 <= b for a, b in spans), 'owner extent')
            offset = label - 0x400000
            require(0x1000 <= offset and offset + len(raw) <= 0x4a4000 and image[offset:offset+len(raw)] == raw,
                    f'literal bytes {label:x}')
    require(covered == ANCHORS.keys(), 'owner coverage')
    wanted = {hex(label).encode('ascii') for label in expected}
    found = set()
    for line in io.BytesIO(read(build / 'sites.tsv', SITES)):
        key = line.partition(b'\t')[0]
        if key not in wanted:
            continue
        label = int(key, 16)
        _, size, _, owner, _, kind, target, reason = line.decode('ascii').rstrip('\r\n').split('\t')
        require(label not in found and int(owner, 16) == expected[label][0] and
                int(size) == len(expected[label][1]), 'site extent')
        if label in STOPS:
            require((kind, target, reason) == ('stop', '', STOPS[label]), 'changed denial')
        found.add(label)
    require(found == expected.keys(), 'site coverage')
    return {'anchors':len(found), 'w13_owners':len(covered), 'w12_stops':{hex(k):v for k,v in STOPS.items()},
            'build_profile':report['space'], 'command_sha256':files['guest_command.hpp'],
            'producer_sha256':report['inputs']['compiler'][producer],
            'catalog_sha256_from_manifest_only':files['vfs_bootstrap_catalog.hpp'],
            'grants':[]}


if __name__ == '__main__':
    print(json.dumps(receipt(Path(sys.argv[1])), indent=2))
