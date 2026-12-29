"""Invented owner maps and graph records. No executable or instruction evaluation."""
from hashlib import sha256
from io import BytesIO
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
import verify_delta as gate


def sha(raw):
    return sha256(raw).hexdigest()


P = b'00000010\tprior\t0\tDEFAULT\t5\t00000010-00000011;00000018-0000001a'
Q = b'00000044\tother\t1\tANALYSIS\t2\t00000013-00000013;00000044-00000044'
OLD = gate.FUNCTIONS + b'\n' + P + b'\n' + Q + b'\n'
GENERATED = gate.GENERATED + b'\n' + P + b'\t2\t5\t0\n' + Q + b'\t2\t2\t1\n'
A = b'00000020\tfirst\t0\tDEFAULT\t5\t00000020-00000024\n'
B = b'00000030\tsecond\t0\tDEFAULT\t1\t00000030-00000030\n'
AA = b'0x20\t0x25\t0x80\t0x80\t0x90\n'
BB = b'0x30\t0x31\t0x84\t0x80\t0x90\n'
HEADER = gate.PROPOSED + b'\n'
PROPOSED = HEADER + AA + BB
CONFIDENCE = (gate.SOURCE + b'\n'
              b'1-frozen-intersect\t0x50\t0x94\t0x90\t0xa0\t2\t0x10\t0x10\t2\t0\t0x94\n'
              b'2-repeated-store\t0x20\t0x80\t0x80\t0x90\t2\t0x10\t0x10\t2\t0\t\n'
              b'2-repeated-store\t0x30\t0x84\t0x80\t0x90\t2\t0x10\t0x10\t2\t0\t\n')
SITES = (gate.SITES + b'\n'
         b'0x10\t2\t1\t0x10\tMOV\tnative\t\t\n'
         b'0x13\t1\t1\t0x44\tNOP\tnative\t\t\n'
         b'0x18\t3\t4\t0x10\tADD\tnative\t\t\n'
         b'0x20\t2\t3\t\tJZ\tbranch\t0x24\t\n'
         b'0x22\t2\t1\t\tMOV\tnative\t\t\n'
         b'0x24\t1\t2\t\tRET\tret\t\t\n'
         b'0x30\t1\t2\t\tRET\tret\t\t\n'
         b'0x44\t1\t1\t0x44\tJMP\tstop\t\tfictional\n'
         b'0x50\t2\t1\t\tNOP\tnative\t\t\n')
PREFIX = b'va\tsize\towner\n'
LAYOUT = sha(PREFIX + b'0x10\t2\t0x10\n0x13\t1\t0x44\n0x18\t3\t0x10\n0x20\t2\t\n'
                      b'0x22\t2\t\n0x24\t1\t\n0x30\t1\t\n0x44\t1\t0x44\n0x50\t2\t\n')


def measure(new=OLD+A, *, old=OLD, baseline_functions=GENERATED, sites=SITES,
            confidence=CONFIDENCE, proposed=PROPOSED, pins=None, successor=False):
    files = dict(old=old, baseline_functions=baseline_functions, sites=sites,
                 confidence=confidence, proposed=proposed)
    expected = {k: sha(raw) for k, raw in files.items()}
    expected.update(pins or {})
    return gate.verify(**{k: BytesIO(raw) for k, raw in files.items()}, new=BytesIO(new),
                       pins=expected, layout_sha=LAYOUT,
                       sealed=(BytesIO(SITES), sha(SITES)) if successor else None)


def main():
    refusals = 0

    def refuse(reason, **args):
        nonlocal refusals
        try:
            measure(**args)
        except gate.Refused as exc:
            if reason not in str(exc):
                raise AssertionError(f'{reason!r} expected, got {exc}') from exc
            refusals += 1
        else:
            raise AssertionError(f'accepted instead of {reason!r}')

    da = b'0x20\t2\t0x20\n0x22\t2\t0x20\n0x24\t1\t0x20\n'
    db = b'0x30\t1\t0x30\n'
    for extra, proposal, delta, bounds, skipped, kinds in (
            (b'', HEADER, b'', {}, [], {}),
            (b'', PROPOSED, b'', {}, ['0x20','0x30'], {}),
            (A, PROPOSED, da, {'0x20':'0x25'}, ['0x30'], dict(branch=1,native=1,ret=1)),
            (B, PROPOSED, db, {'0x30':'0x31'}, ['0x20'], dict(ret=1)),
            (B+A, PROPOSED, da+db, {'0x20':'0x25','0x30':'0x31'}, [], dict(branch=1,native=1,ret=2))):
        result = measure(OLD+extra, proposed=proposal)
        expect = dict(status='PASS_OWNER_METADATA_ONLY', authorization='none',
                      sha256=dict(old=sha(OLD),new=sha(OLD+extra),sites=sha(SITES),proposed=sha(proposal),
                                  baseline_functions=sha(GENERATED),confidence=sha(CONFIDENCE)),
                      baseline_layout_sha256=LAYOUT, old_owners=2, old_thunks=1, listed_sites=9,
                      proposed_entries=len(bounds)+len(skipped), added_owners=len(bounds),
                      added_entries=list(bounds), added_bounds_exclusive=bounds, skipped_entries=skipped,
                      added_sites=delta.count(b'\n'), added_body_bytes=sum(int(z,16)-int(a,16) for a,z in bounds.items()),
                      added_baseline_kinds=kinds, added_baseline_stop_classes={},
                      expected_owner_delta_sha256=sha(PREFIX + delta))
        if result != expect:
            raise AssertionError((result, expect))

    for role in ('old', 'sites', 'confidence', 'proposed', 'baseline_functions'):
        refuse(role+': SHA-256 mismatch', pins={role:'0'*64})
    for bad in (b'0X20', b'0x020', b'0x2A', b'32', b'0x100000000'):
        refuse('malformed number', proposed=PROPOSED.replace(b'0x20',bad))
    refuse('unexpected header', proposed=PROPOSED.replace(b'cell',b'witness'))
    refuse('expected LF', proposed=PROPOSED[:-1])
    refuse('expected LF', proposed=PROPOSED.replace(AA,AA.replace(b'\n',b'\r\n')))
    refuse('expected 5 fields', proposed=PROPOSED.replace(AA,AA[:-1]+b'\textra\n'))
    for rows in (BB+AA, AA+AA, AA.replace(b'0x25',b'0x20'), AA.replace(b'0x25',b'0x31')+BB):
        refuse('unsorted, duplicate', proposed=HEADER+rows)
    for row in (AA.replace(b'0x80',b'0x84',1), AA.replace(b'0x90',b'0x94'),
                BB.replace(b'0x80',b'0x7c'), b'0x50\t0x52\t0x94\t0x90\t0xa0\n'):
        refuse('no exact W13', proposed=HEADER+row, new=OLD)
    refuse('no exact W13', proposed=PROPOSED.replace(BB,BB.replace(b'0x84',b'0x88')))
    refuse('prior non-thunk', confidence=CONFIDENCE.replace(b'0x10\t0x10',b'0x10\t0x44'))
    refuse('store witness', confidence=CONFIDENCE.replace(b'0x10\t0x10',b'0x18\t0x10'))
    refuse('unlisted body byte', confidence=CONFIDENCE.replace(b'0x10\t0x10',b'0x11\t0x10'))
    for before, after in ((b'prior',b'changed'),(b'DEFAULT',b'USER'),(b'00000010',b'10'),
                          (b'prior\t0',b'prior\t1'),(b'00000011',b'00000012'),(b'\t5\t',b'\t05\t')):
        refuse('duplicate prior row',new=OLD.replace(before,after)+A)
    refuse('duplicate prior row',new=OLD+P+b'\n'+A)
    refuse('reordered',new=gate.FUNCTIONS+b'\n'+Q+b'\n'+P+b'\n')
    refuse('missing prior',new=OLD.replace(Q+b'\n',b''))
    refuse('expected LF',new=OLD.replace(P+b'\n',P+b'\r\n'))
    refuse('baseline_functions:2',baseline_functions=GENERATED.replace(b'prior',b'changed'))
    for counts in (b'1\t5\t0', b'2\t6\t0', b'2\t5\t1'):
        refuse('count drift',baseline_functions=GENERATED.replace(b'2\t5\t0',counts))
    refuse('unproposed',new=OLD+A+B,proposed=HEADER+AA)
    refuse('unproposed',new=OLD+A+A)
    for before, after in ((b'first\t0',b'first\t1'),(b'00000024',b'00000025'),(b'00000024',b'00000023'),
                          (b'00000024',b'00000021;00000022-00000024'),(b'00000020-',b'20-')):
        refuse('non-thunk single exact',new=OLD+A.replace(before,after))
    refuse('body byte count',new=OLD+A.replace(b'\t5\t',b'\t4\t'))
    refuse('invalid function metadata',new=OLD+A.replace(b'first',b' '))
    refuse('overlapping prior',proposed=PROPOSED.replace(b'0x31',b'0x45'))
    refuse('gap or partial',new=OLD,proposed=PROPOSED.replace(b'0x25',b'0x23'))
    refuse('gap or partial',sites=SITES.replace(b'0x30\t1',b'0x31\t1'))
    refuse('owner differs',sites=SITES.replace(b'0x44\tNOP',b'0x10\tNOP'))
    refuse('already owned',sites=SITES.replace(b'0x22\t2\t1\t\t',b'0x22\t2\t1\t0x10\t'))
    refuse('outside prior',sites=SITES.replace(b'0x50\t2\t1\t\t',b'0x50\t2\t1\t0x10\t'))
    refuse('different W23',sites=SITES.replace(b'0x50\t2',b'0x51\t1'))
    refuse('possible fallthrough',sites=SITES.replace(b'0x18\t3',b'0x1d\t3'),
           old=OLD.replace(b'00000018-0000001a',b'0000001d-0000001f'),
           new=OLD.replace(b'00000018-0000001a',b'0000001d-0000001f')+A,
           baseline_functions=GENERATED.replace(b'00000018-0000001a',b'0000001d-0000001f'))
    refuse('exterior arrival',sites=SITES.replace(b'\t\tNOP\tnative\t\t',b'\t\tJMP\tbranch\t0x23\t'))
    for target, reason in ((b'0x23','non-start'),(b'0x50','exterior or non-start'),
                           (b'0x30','exterior arrival'),(b'0x20','cycle')):
        refuse(reason,sites=SITES.replace(b'branch\t0x24',b'branch\t'+target))
    refuse('unreachable',sites=SITES.replace(b'JZ\tbranch',b'JMP\tbranch'))
    refuse('last row not RET',sites=SITES.replace(b'0x30\t1\t2\t\tRET\tret',b'0x30\t1\t2\t\tADD\tnative'))
    for problem in (b'CALL\tcall\t0x24\t', b'CALL\tnative\t\t', b'MOV\tstop\t\theld', b'JMP\tbranch\t\t',
                    b'JUNKNOWN\tbranch\t0x24\t', b'RDTSC\tnative\t\t', b'MOV\tservice\t\t',b'RET\tret\t\t'):
        refuse('not a native',sites=SITES.replace(b'JZ\tbranch\t0x24\t',problem))
    outside = SITES.replace(b'fictional',b'other')
    if measure(sites=outside,successor=True)['sha256']['sites'] != sha(outside):
        raise AssertionError('successor not bound')
    refuse('sites: SHA-256 mismatch',sites=outside,pins={'sites':sha(SITES)})
    refuse('successor changed fixed',sites=SITES.replace(b'0x50\t2',b'0x51\t2'),successor=True)
    refuse('successor drift',sites=SITES.replace(b'\t\tMOV\tnative',b'\t\tMOV\tstop'),successor=True)
    print(f'PASS: 6 invented metadata admissions/partitions, {refusals} refusals; no authority')


if __name__ == '__main__':
    main()
