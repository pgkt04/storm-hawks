"""Independent W6 register-site check. Reads bytes/JSON/TSV as data; imports no project code."""
import collections
import csv
import gzip
import hashlib
import json
from pathlib import Path
import struct
import sys


ROOT = Path('C:/Users/z/fun/Storm-Hawks-Skyrace')
IMAGE = ROOT / 'Storm Hawks Sky Race/dev/game/sho.exe'
LISTING = ROOT / 'runs/sho-init-913311e/export/indexed/sho.text.jsonl.gz'
PEER = Path(__file__).resolve().parent.parent / 'FpRegShape/sites.tsv'
IMAGE_SHA = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
LISTING_SHA = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'


def need(cond, msg):
    if not cond:
        raise ValueError(msg)


def text_mapping(image):
    nt, = struct.unpack_from('<I', image, 60)
    need(image[nt:nt+4] == b'PE\0\0', 'PE identity')
    sections, = struct.unpack_from('<H', image, nt+6)
    opt_size, = struct.unpack_from('<H', image, nt+20)
    magic, = struct.unpack_from('<H', image, nt+24)
    base, = struct.unpack_from('<I', image, nt+52)
    need(magic == 0x10b, 'PE32 required')
    for n in range(sections):
        off = nt + 24 + opt_size + 40*n
        if image[off:off+8].rstrip(b'\0') == b'.text':
            extent, rva, size, raw = struct.unpack_from('<4I', image, off+8)
            need(raw+size <= len(image), 'raw .text extent')
            return base+rva, base+rva+min(size, extent), raw
    raise ValueError('missing .text section')


# Map from fixed documented register encodings, independently of any mnemonic in the listing.
forms = {bytes([0xd9, 0xe0]): ('FCHS', 'fchs', None), bytes([0xd9, 0xe1]): ('FABS', 'fabs', None)}
for first, second, name, method in ((0xd9, 0xc0, 'FLD', 'fld_st'), (0xd9, 0xc8, 'FXCH', 'fxch'),
                                    (0xdd, 0xd0, 'FST', 'fst_st'), (0xdd, 0xd8, 'FSTP', 'fstp_st')):
    for i in range(8):
        forms[bytes([first, second+i])] = name, method, i


def witness(va, method, i, ops):
    lanes = [['register', 0x1100 + 16*k, 10] for k in range(8)]
    fip = ['COPY', ['register', 0x10ac, 4], [['const', va, 4]]]
    # No execution or evaluation of P-Code: construct a literal expected record.
    explicit = ops and ops[0] == fip
    need(explicit or method == 'fld_st', f'missing FIP at {va:#x}')
    want = [fip] if explicit else []
    def cp(out, src):
        want.append(['COPY', out, [src]])
    if method in ('fxch', 'fld_st'):
        tmp = ops[len(want)][1]
        need(type(tmp) is list and len(tmp) == 3 and tmp[0] == 'unique' and tmp[2] == 10
             and type(tmp[1]) is int and 0 <= tmp[1] <= 2**32 - 10, f'temporary at {va:#x}')
        if method == 'fxch':
            cp(tmp, lanes[0]); cp(lanes[0], lanes[i]); cp(lanes[i], tmp)
        else:
            cp(tmp, lanes[i]);
            for j in reversed(range(7)):
                cp(lanes[j+1], lanes[j])
            cp(lanes[0], tmp)
    elif method in ('fst_st', 'fstp_st'):
        cp(lanes[i], lanes[0])
        if method == 'fstp_st':
            for j in range(7):
                cp(lanes[j], lanes[j+1])
    else:
        want.append(['FLOAT_ABS' if method == 'fabs' else 'FLOAT_NEG', lanes[0], [lanes[0]]])
    need(ops == want, f'complete shape mismatch {va:#x}')
    return '0' if explicit else '-'


def check():
    image = IMAGE.read_bytes()
    need(hashlib.sha256(image).hexdigest() == IMAGE_SHA, 'image changed')
    with LISTING.open('rb') as f:
        need(hashlib.file_digest(f, 'sha256').hexdigest() == LISTING_SHA, 'listing changed')
    lo, hi, raw = text_mapping(image)
    sites = {}
    counts = collections.Counter()
    rows = 0
    with gzip.open(LISTING, 'rb') as f:
        for row in f:
            rows += 1
            pc, length, _ = row.split(b',', 2)
            if length != b'2':
                continue
            va = int(pc[1:]); need(lo <= va <= hi-2, 'two-byte row outside .text')
            start = raw + va - lo
            opcode = image[start:start+2]
            if opcode not in forms:
                continue
            name, method, i = forms[opcode]
            v, size, mnemonic, ops = json.loads(row)
            need(v == va and size == 2 and mnemonic == name and va not in sites, f'row at {va:#x}')
            fip = witness(va, method, i, ops)
            reads = (1 << i) if method == 'fld_st' else (1 | (1 << i) if method == 'fxch' else 1)
            delta = {'fld_st': 1, 'fstp_st': -1}.get(method, 0)
            sites[va] = (opcode.hex(), method, '-' if i is None else str(i), fip, reads, delta)
            counts[method] += 1
    need(rows == 1422697, 'listing extent')
    observed = {'fld_st': 609, 'fxch': 998, 'fstp_st': 1063, 'fchs': 120, 'fabs': 111}
    need(counts == observed, f'form census {counts}')
    report = {'instructions': rows, 'register_sites': len(sites), 'by_method': counts,
              'explicit_fip_copy': sum(site[3] == '0' for site in sites.values()),
              'instruction_fip': sum(site[3] == '-' for site in sites.values()),
              'compressed_listing_sha256': LISTING_SHA, 'image_sha256': IMAGE_SHA}
    if sys.argv[1:] == ['--compare-peer']:
        peer = {}
        with PEER.open(encoding='ascii', newline='') as f:
            for row in csv.DictReader(f, delimiter='\t'):
                va = int(row['va'], 16)
                need(va not in peer, f'duplicate peer row {va:#x}')
                peer[va] = row['bytes'], row['method'], row['i'], row['fip_op'], int(row['st_read'], 16), int(row['delta'])
        need(sites == peer, 'peer VA/bytes/method/operand/FIP/read mask/delta mismatch')
        report['matched_peer_rows'] = len(peer)
    else:
        need(not sys.argv[1:], 'expected no options or --compare-peer')
    print(json.dumps(report, sort_keys=True, indent=2))


if __name__ == '__main__':
    check()
