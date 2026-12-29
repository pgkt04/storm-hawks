"""Deterministic transport and decoded-row controls; no game execution."""
from copy import deepcopy
import gzip
import hashlib
from io import BytesIO
import json
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
from export_audit import Audit, Rejected, audit_stream


SAMPLE = '9ecaf76a1526d117ed3beef7c3fdccae47d9ebb984c94fd2f3362d27fd078ffb'
HEADER = b'band_va\tfile_offset\tcompressed_bytes\tinstructions\tdecoded_bytes\tops\tempty_ops\n'


def require(test, detail):
    if not test:
        raise AssertionError(detail)


def pack(data, level=6):
    return gzip.compress(data, compresslevel=level, mtime=0)


def encode(rows):
    return b''.join(json.dumps(row, separators=(',', ':')).encode() + b'\n' for row in rows)


def exercise(sample_path, *inputs):
    sample = Path(sample_path).read_bytes()
    require(hashlib.sha256(sample).hexdigest() == SAMPLE, 'sample pin')
    plain = gzip.decompress(sample)
    rows = list(map(json.loads, plain.splitlines()))
    rejected = []

    def run(data, **kwargs):
        return audit_stream(BytesIO(data), Audit(*inputs, sample=kwargs.pop('sample', False)), **kwargs)

    def reject(label, data, why, **kwargs):
        try:
            run(data, **kwargs)
        except Rejected as error:
            require(why in str(error), f'{label}: unexpected failure {error}')
            rejected.append(label)
        else:
            raise AssertionError(f'{label}: accepted')

    seen = []
    report = run(sample, sample=True, expected_rows=29, expected_sha256=SAMPLE,
                 consumer=lambda row: seen.append(row[0]))
    require(seen == [row[0] for row in rows], 'ordered shared scan')
    require(report['covered_bytes'] == 83 and report['ops'] == 184 and report['covered_runs'] == 3,
            'sample coverage')
    require(report['gaps']['bytes'] == 4859812 and report['gaps']['internal_count'] == 2,
            'logical gap accounting')
    require(report['transfer_sites'] == {'RETURN': 3, 'CALL': 1}, 'sample transfer sites')
    require([r['va'] for r in report['pilot_matches']] == seen, 'per-instruction pilot evidence')

    # Reblock the exact sample by start band. Force both compressed-read splits
    # and an inflate output-limit split in the middle of a JSONL row.
    for label, level, padding in [('stored', 0, 7000), ('deflated', 6, 97000)]:
        members = []
        index = HEADER
        offset = 0
        for band, group, length, ops in ((0x600000, rows[:13], 35, 104),
                                         (0x620000, rows[13:17], 17, 28),
                                         (0x660000, rows[17:], 31, 52)):
            member = pack(encode(group).replace(b'\n', b' ' * padding + b'\n'), level)
            members.append(member)
            index += f'{band:#010x}\t{offset}\t{len(member)}\t{len(group)}\t{length}\t{ops}\t0\n'.encode()
            offset += len(member)
        stream = b''.join(members)
        got = run(stream, index=index)
        require(got['transport']['members'] == 3 and got['transport']['gzip_bytes'] == offset, label)
        require(got['pilot_matches'] == report['pilot_matches'] and
                got['pe_run_sha256'] == report['pe_run_sha256'], f'{label}: reblocking')
        reject(f'{label} damaged nonfirst trailer', stream[:-1], 'missing gzip end', index=index)
        reject(f'{label} missing final band', stream[:-len(members[-1])], 'member count', index=index)
        reject(f'{label} changed member count fields', stream, 'band index mismatch',
               index=index.replace(b'\t17\t28\t', b'\t17\t29\t'))
        reject(f'{label} wrong compressed byte range', stream, 'band index mismatch',
               index=index.replace(b'\t0\t', b'\t1\t', 1))
        reject(f'{label} wrong band', stream, 'band index mismatch',
               index=index.replace(b'0x00620000', b'0x00630000'))
    reject('sample spans bands', sample, 'spans start-address bands', index=index)
    reject('malformed index', sample, 'band index header', index=b'wrong\n')
    reject('duplicate band', stream, 'invalid band index', index=index.replace(b'0x00620000', b'0x00600000'))
    reject('reblocked single sample', stream, 'expected one sample member', sample=True)

    for label, data, why in (
        ('no stream', b'', 'gzip end'), ('empty member', pack(b''), 'empty gzip member'),
        ('truncated', sample[:-7], 'gzip end'), ('trailing zero', sample + b'\0', 'gzip end'),
        ('trailing junk', sample + b'junk', 'invalid gzip'),
        ('damaged CRC', sample[:-8] + bytes([sample[-8] ^ 1]) + sample[-7:], 'checksum'),
        ('damaged ISIZE', sample[:-1] + bytes([sample[-1] ^ 1]), 'checksum'),
        ('extra empty member', sample + pack(b''), 'empty gzip member'),
        ('no terminal LF', pack(plain[:-1]), 'missing final LF'),
        ('LF split across members', pack(plain[:-1]) + pack(b'\n'), 'missing final LF'),
        ('invalid UTF-8', pack(b'\xff\n'), 'invalid UTF-8 JSON'),
        ('blank row', pack(plain + b'\n'), 'invalid UTF-8 JSON'),
        ('oversize', pack(b' ' * 262145 + b'\n'), 'oversize JSONL'),
        ('validly recompressed missing pilot', pack(encode(rows[:-1])), 'missing 1 pilot'),
        ('duplicate VA', pack(encode([rows[0]] + rows)), 'overlapping'),
        ('reversed units', pack(encode(rows[13:] + rows[:13])), 'unordered'),
    ):
        reject(label, data, why)
    reject('row count', sample, 'expected 30 rows', expected_rows=30)
    reject('wrong export pin', sample, 'gzip SHA-256 mismatch', expected_sha256='0' * 64)

    for label, path, value, why in (
        ('changed mnemonic', [0, 2], 'COPY', 'pilot mismatch'),
        ('changed length', [0, 1], 3, 'pilot mismatch'),
        ('omitted ops', [0, 3], [], 'op count'),
        ('changed destination', [0, 3, 0, 1, 1], 30209, 'raw op[0]'),
        ('changed address space', [0, 3, 1, 2, 0, 1], 'register', 'raw op[1]'),
        ('unnormalized ID', [0, 3, 1, 2, 0], ['const', 417, 4], 'memory space tag'),
        ('boolean tag width', [0, 3, 1, 2, 0, 2], False, 'memory space tag'),
        ('boolean offset equals zero', [0, 3, 2, 1, 1], False, 'varnode space'),
        ('negative offset', [0, 3, 0, 1, 1], -1, 'varnode space'),
        ('offset overflow', [0, 3, 0, 1, 1], 1 << 64, 'varnode space'),
        ('float width', [0, 3, 0, 1, 2], 4.0, 'varnode space'),
        ('zero width', [0, 3, 0, 1, 2], 0, 'varnode space'),
        ('LOAD lacks output', [0, 3, 1, 1], None, 'memory op shape'),
        ('missing return target', [-1, 3, -1, 2], [], 'control op shape'),
        ('bad op tuple', [0, 3, 0], [], 'op shape'),
        ('missing instruction fields', [0], [], 'instruction shape'),
    ):
        altered = deepcopy(rows)
        target = altered
        for key in path[:-1]:
            target = target[key]
        target[path[-1]] = value
        reject(label, pack(encode(altered)), why)

    for label, va, size, why in (
            ('before text', 0x400fff, 1, 'outside logical'),
            ('raw-only tail', 0x8a37f7, 1, 'outside logical'),
            ('straddles logical end', 0x8a37f6, 2, 'outside logical'),
            ('partial overlap', 0x60279f, 2, 'overlapping'),
            ('zero length', 0x401000, 0, 'instruction length'),
            ('too long', 0x401000, 16, 'instruction length'),
            ('boolean length', 0x401000, True, 'instruction length')):
        reject(label, pack(encode([[va, size, 'NOP', []]] + rows)), why)

    # Syntactic controls only: local and external transfers can share a row.
    local = ['BRANCH', None, [['const', 1, 4]]]
    call = ['CALL', None, [['ram', 0x401008, 4]]]
    branch = ['CBRANCH', None, [['ram', 0x401008, 4], ['register', 0, 1]]]
    extra = [[0x401000, 1, 'NOP', []], [0x401002, 1, 'LOCAL', [local]],
             [0x401004, 1, 'TRANSFER', [local, call, call]], [0x401006, 1, 'COND', [branch]]]
    fixture = pack(encode(extra + rows + [[0x8a37f6, 1, 'NOP', []]]))
    reject('unexpected extra sample row', fixture, 'non-pilot instruction', sample=True)
    result = run(fixture)
    gaps = result['gaps']
    require(gaps['leading_bytes'] == gaps['trailing_bytes'] == 0, 'edge accounting')
    require(gaps['after_control'] == {'none': 1, 'local_only': 1, 'call_present': 1,
                                      'conditional_present': 1, 'unconditional_or_return_present': 3},
            'gap classification')
    require(result['transfer_ops']['CALL'] == 3 and result['transfer_sites']['CALL'] == 2
            and result['transfer_ops']['nonfinal_ops'] == 2 and result['zero_op_sites'] == 2,
            'transfer op vs site counting')
    return {'status': 'passed', 'sample_sha256': SAMPLE, 'rejected_count': len(rejected),
            'rejected': rejected, 'accepted': ['sample', 'stored bands', 'deflated bands', 'synthetic gaps']}


if __name__ == '__main__':
    print(json.dumps(exercise(*sys.argv[1:]), indent=2))
