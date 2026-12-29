"""Synthetic metadata-only controls. No binary, original instruction or service is involved."""
import hashlib
from io import BytesIO
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
import verify_delta as gate


def sha(raw):
    return hashlib.sha256(raw).hexdigest()


OLD = (gate.FUNCTIONS + b'\n00000010\tprior\t0\tDEFAULT\t5\t10-11;18-1a\n'
                        b'00000044\tsecond prior\t1\tDEFAULT\t2\t13-13;44-44\n')
A = b'00000020\tfirst\t0\tDEFAULT\t4\t20-23\n'
B = b'00000030\tsecond\t0\tDEFAULT\t1\t30-30\n'
C = b'00000040\tthird\t0\tDEFAULT\t3\t40-42\n'
AA = b'0x20\t0x24\tgetter\t0x19\t0x10\n'
BB = b'0x30\t0x31\tprotocol\t0xa4\t0xb0\n'
CC = b'0x40\t0x43\tsetter\t0x10\t0x10\n'
PROPOSAL = gate.PROPOSED + b'\n' + AA + BB + CC
MEMBERS = (b'getter_va\tgetter_literal_va\tsetter_va\tsetter_literal_va\twriter_va\tmethod_creator_call_va\n'
           b'0x00000020\t0x00000019\t0x00000040\t0x00000010\t0x00000010\t0x00000050\n')
PROTOCOLS = b'file_offset\tcell_va\ttype_va\ttarget_va\n0x50\t0xa4\t0xb0\t0x30\n'
SOURCES = dict(members=MEMBERS, protocols=PROTOCOLS, types=b'type_va\n0xb0\n', slots=b'target_va\n0x50\n')
SITES = (gate.SITES + b'\n0x10\t2\t0\t0x10\tL\tstatic\t\t\n'
         b'0x13\t1\t0\t0x44\tL\tstatic\t\t\n'
         b'0x18\t1\t0\t0x10\tL\tstatic\t\t\n'
         b'0x19\t2\t0\t0x10\tL\tstatic\t\t\n'
         b'0x20\t2\t0\t\tL\tstatic\t\t\n'
         b'0x22\t2\t0\t\tL\tstop\t\tfictional:hold\n'
         b'0x30\t1\t0\t\tL\tstatic\t\t\n'
         b'0x40\t3\t0\t\tL\tstatic\t\t\n'
         b'0x44\t1\t0\t0x44\tL\tstatic\t\t\n'
         b'0x50\t4\t0\t\tL\tstatic\t\t\n')
PREFIX = b'va\tsize\towner\n'
LAYOUT = sha(PREFIX + b'0x10\t2\t0x10\n0x13\t1\t0x44\n0x18\t1\t0x10\n0x19\t2\t0x10\n'
                      b'0x20\t2\t\n0x22\t2\t\n0x30\t1\t\n0x40\t3\t\n0x44\t1\t0x44\n0x50\t4\t\n')


def measure(new=OLD+A, *, old=OLD, sites=SITES, proposed=PROPOSAL, sources=SOURCES, pins=None):
    expected = {k: sha(v) for k, v in dict(old=old, sites=sites, proposed=proposed, **sources).items()}
    expected.update(pins or {})
    return gate._verify(BytesIO(old), BytesIO(sites), BytesIO(proposed), BytesIO(new),
                        {k: BytesIO(v) for k, v in sources.items()}, pins=expected, layout_sha=LAYOUT)


def refuse(label, message, **kwargs):
    try:
        measure(**kwargs)
    except gate.Refused as exc:
        if message not in str(exc):
            raise AssertionError(f'{label}: wrong refusal: {exc}') from exc
    else:
        raise AssertionError(f'{label}: unexpectedly accepted')


def main():
    h = gate.PROPOSED + b'\n'
    da = b'0x20\t2\t0x20\n0x22\t2\t0x20\n'
    db = b'0x30\t1\t0x30\n'
    dc = b'0x40\t3\t0x40\n'
    for extra, proposed, delta, accepted, skipped, byte_count in (
            (b'', h, b'', [], [], 0),
            (b'', PROPOSAL, b'', [], [0x20, 0x30, 0x40], 0),
            (B, PROPOSAL, db, [0x30], [0x20, 0x40], 1),
            (C+A, PROPOSAL, da+dc, [0x20, 0x40], [0x30], 7),
            (C+B+A, PROPOSAL, da+db+dc, [0x20, 0x30, 0x40], [], 8)):
        new = OLD + extra
        out = measure(new, proposed=proposed)
        checks = {'status': 'PASS_OWNER_METADATA_ONLY', 'authorization': 'none',
                  'sha256': {k: sha(v) for k, v in dict(new=new, old=OLD, sites=SITES, proposed=proposed, **SOURCES).items()},
                  'old_owners': 2, 'old_thunks': 1, 'proposed_entries': len(accepted)+len(skipped),
                  'added_entries': list(map(hex, accepted)), 'skipped_entries': list(map(hex, skipped)),
                  'added_sites': delta.count(b'\n'), 'added_body_bytes': byte_count,
                  'expected_owner_delta_sha256': sha(PREFIX + delta)}
        for key, expected in checks.items():
            if out[key] != expected:
                raise AssertionError((key, out[key], expected))
    # Only the baseline content hash may move for an approved successor. The
    # ordered layout covers all sites, even those outside old/proposed spans.
    successor = SITES.replace(b'fictional:hold', b'fictional:successor')
    revised = measure(sites=successor)
    assert revised['sha256']['sites'] == sha(successor) and revised['baseline_layout_sha256'] == LAYOUT
    assert revised['expected_owner_delta_sha256'] == sha(PREFIX + da)
    assert revised['added_baseline_stop_classes'] == {'fictional': 1}
    for pin in ('old', 'sites', 'proposed', *SOURCES):
        refuse(pin, f'{pin}: SHA-256 mismatch', pins={pin: '0'*64})
    refuse('unpinned successor', 'sites: SHA-256 mismatch', sites=successor, pins={'sites': sha(SITES)})
    for field, alt in ((b'\tprior\t', b'\tchanged\t'), (b'00000010', b'10'),
                       (b'DEFAULT', b'USER'), (b'prior\t0', b'prior\t1'),
                       (b'10-11;18-1a', b'10-12;18-19'), (b'\t5\t', b'\t05\t')):
        refuse('altered prior', 'changed or duplicate prior', new=OLD.replace(field, alt)+A)
    refuse('missing prior', 'missing prior owner', new=gate.FUNCTIONS+b'\n'+A)
    refuse('duplicate prior', 'duplicate prior owner', new=OLD+OLD.splitlines(keepends=True)[1]+A)
    refuse('extra new', 'unproposed new entry', new=OLD+A+B, proposed=h+AA)
    refuse('duplicate new', 'duplicate or unproposed', new=OLD+A+A)
    refuse('thunk', 'non-thunk exact single', new=OLD+A.replace(b'\t0\t', b'\t1\t'))
    for alt in (b'3\t20-22', b'5\t20-24', b'4\t1f-22', b'4\t20-21;22-23'):
        refuse('inexact geometry', 'non-thunk exact single', new=OLD+A.replace(b'4\t20-23', alt))
    refuse('wrong count', 'incorrect body byte count', new=OLD+A.replace(b'4\t20', b'9\t20'))
    refuse('half instruction', 'partial instruction', new=OLD, proposed=PROPOSAL.replace(b'0x24', b'0x23'))
    refuse('hole in skipped span', 'gap or partial', new=OLD, sites=SITES.replace(b'0x22\t2', b'0x23\t1'))
    refuse('completely absent skipped span', 'unlisted byte', new=OLD, sites=SITES.replace(b'0x30\t1\t0\t\tL\tstatic\t\t\n', b''))
    refuse('interior entry', 'partial instruction', new=OLD, proposed=PROPOSAL.replace(b'0x20', b'0x21'),
           sources={**SOURCES, 'members': MEMBERS.replace(b'00000020', b'00000021')})
    refuse('prior island overlap', 'overlapping prior/proposed', new=OLD, proposed=PROPOSAL.replace(b'0x43', b'0x46'))
    refuse('missing prior listing', 'gap or partial', new=OLD, sites=SITES.replace(b'0x18\t1\t0\t0x10\tL\tstatic\t\t\n', b''))
    refuse('prior owner moved', 'baseline owner differs', sites=SITES.replace(b'0x13\t1\t0\t0x44', b'0x13\t1\t0\t0x10'))
    refuse('owned new interior', 'baseline already owns', sites=SITES.replace(b'0x22\t2\t0\t\t', b'0x22\t2\t0\t0x10\t'))
    refuse('stray owner', 'outside W17 ranges', sites=SITES.replace(b'0x50\t4\t0\t\t', b'0x50\t4\t0\t0x10\t'))
    refuse('substituted successor listing', 'different W20 instruction/owner layout', sites=successor.replace(b'0x50\t4', b'0x51\t3'))
    # The two witness domains stay disjoint. Never accept a convenient third
    # address from the same row, or stitch one correct field to a different role.
    for before, after in ((b'getter', b'setter'), (b'getter', b'method'), (b'0x19\t0x10', b'0x10\t0x10'),
                          (b'0xa4\t0xb0', b'0xb0\t0xa4'), (b'0x20\t0x24', b'0x14\t0x18'),
                          (b'0x40\t0x43', b'0x50\t0x54')):
        refuse('unbound source tuple', 'no exact W1', proposed=PROPOSAL.replace(before, after))
    refuse('file offset is not cell', 'no exact W1', proposed=PROPOSAL.replace(b'0xa4', b'0x50'))
    refuse('writer owns wrong listed literal', 'literal not owned',
           sources={**SOURCES, 'members': MEMBERS.replace(b'00000019', b'00000013')}, proposed=PROPOSAL.replace(b'0x19', b'0x13'))
    refuse('literal not a start', 'not a listed instruction start',
           sources={**SOURCES, 'members': MEMBERS.replace(b'00000019', b'0000001a')}, proposed=PROPOSAL.replace(b'0x19', b'0x1a'))
    for problem in (h+AA+AA, h+BB+AA, h+AA.replace(b'0x24', b'0x20'), h+AA.replace(b'0x24', b'0x31')+BB):
        refuse('proposal geometry', 'unsorted, duplicate, overlapping or empty', proposed=problem)
    for bad in (b'0x020', b'0X20', b'0x2A', b'32', b'0x100000000'):
        refuse('noncanonical proposal VA', 'malformed number', proposed=PROPOSAL.replace(b'0x20', bad))
    refuse('header', 'unexpected header', proposed=PROPOSAL.replace(b'end_exclusive', b'end'))
    refuse('truncated', 'invalid line ending', proposed=PROPOSAL[:-1])
    refuse('CRLF manifest', 'invalid line ending', proposed=PROPOSAL.replace(b'\n', b'\r\n'))
    print('PASS synthetic W22 owner metadata controls; no runtime authority')


if __name__ == '__main__':
    main()
