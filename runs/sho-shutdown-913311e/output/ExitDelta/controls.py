"""In-memory structural controls only, using invented TSV rows and no executable input."""
import hashlib
from io import BytesIO
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
import verify_exit_delta as gate


def sha(raw):
    return hashlib.sha256(raw).hexdigest()


OLD = gate.FUNCTIONS + b'\n10\tprior\t0\tDEFAULT\t4\t10-13\n'
A = b'20\tfirst\t0\tDEFAULT\t3\t20-22\n'
B = b'30\tsecond\t0\tDEFAULT\t2\t30-31\n'
SITES = gate.SITES + b'\n' + b''.join(
    b'%#x\t%d\t0\t%s\tLABEL\tnative\t\t\n' % (v, n, b'0x10' if v < 0x20 else b'')
    for v, n in [(16, 1), (17, 1), (18, 1), (19, 1), (32, 2), (34, 1), (48, 2)])
REG = (gate.REG + b'\n1\t\t0x10\t0x10\t0x20\t0\t0x11\t\t\t\t\torphan-entry\t\n'
                  b'2\t\t0x10\t0x12\t0x30\t0\t0x13\t\t\t\t\torphan-entry\t\n')
ROOTS = (gate.PROPOSED + b'\n0x20\t0x10\t0x10\t0x11\t0x23\tfirst\n'
                         b'0x30\t0x10\t0x12\t0x13\t0x32\tsecond\n')


def measure(new=OLD + A, sites=SITES, roots=ROOTS, reg=REG, **overrides):
    pins = dict(old_sha=sha(OLD), sites_sha=sha(sites), proposed_sha=sha(roots), registrations_sha=sha(reg))
    pins.update(overrides)
    return gate.verify(*map(BytesIO, (OLD, sites, roots, new, reg)), **pins)


def refuse(label, expect, **changes):
    try:
        measure(**changes)
    except gate.Refused as exc:
        if expect not in str(exc):
            raise AssertionError(f'{label}: unrelated refusal: {exc}') from exc
    else:
        raise AssertionError(f'{label}: unexpectedly accepted')


def main():
    prefix = b'va\tsize\towner\n'
    da = b'0x20\t2\t0x20\n0x22\t1\t0x20\n'
    db = b'0x30\t2\t0x30\n'
    for added, delta, skips in [(b'', b'', ['0x20', '0x30']), (A, da, ['0x30']),
                                (B, db, ['0x20']), (B+A, da+db, [])]:
        out = measure(OLD + added)
        expected = {'old': sha(OLD), 'new': sha(OLD + added), 'proposed': sha(ROOTS),
                    'registrations': sha(REG), 'sites': sha(SITES)}
        if (out['expected_owner_delta_sha256'] != sha(prefix + delta) or out['sha256'] != expected
                or out['skipped_entries'] != skips or out['added_sites'] != delta.count(b'\n')
                or out['status'] != 'PASS_OWNER_METADATA_ONLY' or out['authorization'] != 'none'):
            raise AssertionError(out)
    for pin in ('old_sha', 'sites_sha', 'proposed_sha', 'registrations_sha'):
        refuse(pin, 'SHA-256 mismatch', **{pin: '0'*64})
    for before, after in [(b'prior', b'other'), (b'DEFAULT', b'USER'), (b'\t0\t', b'\t1\t'), (b'10-13', b'f-12')]:
        refuse('changed prior metadata', 'old owner', new=OLD.replace(before, after) + A)
    refuse('lost prior', 'old owner', new=gate.FUNCTIONS + b'\n' + A)
    refuse('thunk', 'marked thunk', new=OLD + A.replace(b'\t0\t', b'\t1\t'))
    refuse('unreviewed', 'absent from reviewed', new=OLD + A + B, roots=ROOTS.rsplit(b'\n', 2)[0]+b'\n')
    for extent in (b'2\t20-21', b'4\t20-23', b'4\t1f-22', b'3\t20-21;22-22'):
        refuse('inexact delta', 'expected exactly', new=OLD + A.replace(b'3\t20-22', extent))
    refuse('missing instruction', 'unlisted byte', sites=SITES.replace(b'0x22\t1\t0\t\tLABEL\tnative\t\t\n', b''))
    refuse('interior entry', 'gap or partial', new=OLD, roots=ROOTS.replace(b'0x20', b'0x21'), reg=REG.replace(b'0x20', b'0x21'))
    refuse('skipped partial end', 'gap or partial', roots=ROOTS.replace(b'0x32', b'0x31'))
    refuse('skipped missing site', 'unlisted byte', sites=SITES.rsplit(b'\n', 2)[0]+b'\n')
    refuse('owned interior', 'already owns', sites=SITES.replace(b'0x22\t1\t0\t\t', b'0x22\t1\t0\t0x10\t'))
    refuse('overlap', 'overlapping', roots=ROOTS.replace(b'0x23', b'0x31'))
    refuse('wrong witness', 'missing W12', roots=ROOTS.replace(b'0x13', b'0x11'))
    refuse('nonidentifier', 'invalid reason', roots=ROOTS.replace(b'first', b'first second'))
    refuse('hyphen', 'invalid reason', roots=ROOTS.replace(b'first', b'a-b'))
    refuse('padded VA', 'malformed integer', roots=ROOTS.replace(b'0x20', b'0x020'))
    refuse('unterminated row', 'missing final newline', roots=ROOTS[:-1])
    print('PASS: synthetic owner metadata controls only')


if __name__ == '__main__':
    main()
