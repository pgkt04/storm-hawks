"""Independent cross-review. NormalCalls/ProductScope artifacts are read only as data.
Use the W35 output directory containing all three receipts; never import peer code.
"""
import csv
from collections import Counter
import importlib.util
import json
from pathlib import Path

HERE = Path(__file__).resolve().parent
spec = importlib.util.spec_from_file_location('normal_witness', HERE / 'tests/lift/verify_normal_frames.py')
v = importlib.util.module_from_spec(spec)
spec.loader.exec_module(v)
need = v.need
OUT = HERE.parent
PEER = OUT / 'NormalCalls'
ROOT = Path('.')
EV = v.Evidence(ROOT, ROOT / 'runs/sho-switch-data-913311e/generated', v.NEW, v.CAT[v.NEW])


def row(p):
    return EV.typed(p)[0]


def pushed(p):
    return v.check_push(EV.code(p), *EV.typed(p))


def between(first, end):
    pc = first
    owner = EV.site(first).owner
    while pc < end:
        r = EV.site(pc)
        need(r.owner == owner, 'nonlocal packet')
        yield r
        pc = r.next()
    need(pc == end, 'instruction gap')


def stack_load(p, dst):
    ops, widths = EV.typed(p)
    d = v.stack_disp(EV.code(p), ops)
    tmp = ['unique', 94720, 4]
    need(d and widths == b'\x04' and ops[1:] == [['LOAD', tmp, [v.RAM, ops[0][1]]],
          ['COPY', v.reg(dst), [tmp]]], 'typed ESP load')
    return d


def stack_lea(p, dst):
    ops, widths = EV.typed(p)
    d = v.stack_disp(EV.code(p), ops)
    need(d and not widths and ops[1:] == [['COPY', v.reg(dst), [ops[0][1]]]], 'typed ESP LEA')
    return d


def at_field(p, dst, base):
    code = EV.code(p)
    d = v.integer(code, 2, 1, signed=True)
    temp = ['unique', 26112, 4]
    need(code[:2] == bytes((141, 64 + 8 * dst + base)) and row(p) == [
        ['INT_ADD', temp, [v.reg(base), ['const', d, 4]]], ['COPY', v.reg(dst), [temp]]], 'field LEA')
    return d


def increment(p, reg):
    code = EV.code(p)
    d = v.integer(code, 2, 1, signed=True)
    need(code[:2] == bytes((131, 192 + reg)) and ['INT_ADD', v.reg(reg),
         [v.reg(reg), ['const', d, 4]]] in row(p), 'field ADD')
    return d


def outgoing(pc):
    pushes = []
    for _ in range(48):
        r = EV.previous(pc)
        need(r.kind == 'native', 'control before third PUSH')
        if r.mnemonic == 'PUSH':
            pushes.append((r.pc, pushed(r.pc)))
            if len(pushes) == 3:
                return pushes
        else:
            need(not any(dst == v.ESP for _, dst, _ in row(r.pc)), 'unmodeled ESP write')
        pc = r.pc
    raise ValueError('setup not proved')


def changed(ops, r):
    return any(set(v.aliases(dst)).intersection(v.aliases(v.reg(r))) for _, dst, _ in ops)


def adverse(peer, candidates):
    # Negative witnesses only: these offsets cannot produce an admission.
    borrowed = (0x5e86c0, 0x5e86f9, 0x5e8726)
    need(candidates == {*borrowed, 0x5f3e84}, 'unexpected nonlocal residual')
    need(EV.parents[0x5e8680] == [0x5e8a0d] and v.edge(EV, 0x5e8a0d) == 0x5e8a12, 'published parent')
    parent = list(between(0x5e8a01, 0x5e8a0d))
    pushseq = [pushed(r.pc) for r in parent if r.mnemonic == 'PUSH']
    need(pushseq == [2, 0, 1, 2] and [r.mnemonic for r in parent] ==
         ['LEA', 'PUSH', 'PUSH', 'PUSH', 'LEA', 'PUSH'], 'fourth argument carrier')
    parent_delta = stack_lea(parent[0].pc, 2) + 4 * len(pushseq)
    reserve = EV.code(0x5e8684)
    need(reserve[:2] == b'\x83\xec' and ['INT_SUB', v.ESP, [v.ESP, ['const', reserve[2], 4]]]
         in row(0x5e8684), 'callee reserve')
    saves = [pushed(r.pc) for r in between(0x5e8687, 0x5e868a)]
    need(saves == [3, 6, 7], 'saved nonvolatiles')
    entry = stack_load(0x5e86a6, 3) - reserve[2] - 4 * len(saves)
    need(entry == 16 and parent_delta == 0x60, 'nominal stack slots')
    need(EV.site(0x5e8695).kind == 'stop' and EV.site(0x5e8695).target == 0x696cd0,
         'earlier opaque call')
    need(not any(changed(row(r.pc), 3) for r in between(0x5e86aa, borrowed[-1])), 'EBX overwritten')
    vectors = {}
    for p in borrowed:
        a, b, c = outgoing(p)
        need(c[1] == 3, 'matrix register')
        producer = EV.previous(a[0])
        disp = stack_lea(producer.pc, a[1]) + 4
        src = EV.previous(b[0])
        left = increment(src.pc, 7) if b[1] == 7 else at_field(src.pc, b[1], 7)
        need(disp == peer['frames'][str(p)]['args'][0] and peer['nonlocal_holds']['counterexamples'][str(p)]
             ['parent_F_delta'] == parent_delta, 'peer borrowed witness')
        vectors[hex(p)] = dict(out=hex(disp), left_from_edi=hex(left), matrix_push=hex(c[0]))
    need(stack_load(0x5e868a, 7) == 32, 'borrowed vector root')
    v.check_return(EV, EV.site(0x5e8751))
    need(EV.code(0x5e8751) == b'\xc3', 'outer RET')
    # Constrained relations are proof against generic independent heap flags.
    fields = {}
    for p, copier, base, out, lea, add, right in (
            (0x5f3e84, 0x5f3e47, 6, 3, 0x5f3e5c, 0x5f3e65, 7),
            (0x60ddaa, 0x60dd65, 3, 6, 0x60dda1, 0x60dda5, 1)):
        need(row(copier) == [['COPY', v.reg(base), [v.reg(1)]]], 'receiver copy')
        need([r for _, r in outgoing(p)] == [out, base, right], 'receiver arguments')
        out_at, left_at = at_field(lea, out, base), increment(add, base)
        need(not any(changed(row(r.pc), base) for r in between(EV.site(copier).next(), add)),
             'receiver lost before ADD')
        need(not any(changed(row(r.pc), out) for r in between(EV.site(lea).next(), p)),
             'output lost before call')
        fields[hex(p)] = dict(output=hex(out_at), input=hex(left_at), separation=hex(out_at - left_at),
                               suffix=v.suffix(EV, p + 5))
    need(stack_load(0x5f3e43, 7) - 12 == 4 and [pushed(p) for p in (0x5f3e40, 0x5f3e41, 0x5f3e42)]
         == [3, 6, 7], '0x5f3e84 borrowed matrix')
    need(EV.parents[0x5f3e40] == [0x45e696, 0x45e6a6, 0x45eaf8], 'matrix issuer set')
    for call, load, push in ((0x45e6a6, 0x45e69d, 0x45e6a5), (0x45eaf8, 0x45eaee, 0x45eaf4)):
        v.edge(EV, call)
        need(row(load) == [['COPY', v.reg(pushed(push)), [['ram', 0xa538f0, 4]]]], 'global cell')
    need(EV.site(0x60dd8b).kind == 'service' and EV.site(0x60dd8b).target == 0x696d0c,
         'prior transpose contact')
    need(v.successors(EV.site(0x60dd90), EV.arms) == (0x60dd9d,) and
         set(v.successors(EV.site(0x60dd9b), EV.arms)) == {0x60dd9b, 0x60dd9d}, 'closed join')
    need(stack_lea(0x60dd9d, 1) + 12 == peer['adjacent_held']['right'] and
         [pushed(0x60ddaf), pushed(0x60ddb0)] == [6, 6] and EV.site(0x60ddb1).kind == 'stop',
         'adjacent vectors and retained cut')
    return dict(borrowed=vectors, nominal_parent_F=hex(parent_delta), nominal_callee_entry=hex(entry),
                conditional='Only under the declared intervening stdcall profiles; actual intervening calls remain stopped.',
                relations=fields)


def compare():
    one = json.loads((HERE / 'w32.json').read_bytes())
    two = json.loads((HERE / 'w34.json').read_bytes())
    peerfile = (PEER / 'w34.json').read_bytes()
    peer = json.loads(peerfile)
    need({k: x for k, x in one.items() if k != 'summary'} ==
         {k: x for k, x in two.items() if k != 'summary'}, 'W32 to W34 normal drift')
    need((HERE / 'proposed.tsv').read_bytes() == (PEER / 'proposed.tsv').read_bytes() and
         two['summary']['proposed'] == peer['proposal_sha'] and not peer['normal_after_owner_words'] and
         not two['summary']['residual'], 'local projection or final veto')
    roles = OUT / 'ProductScope/w34/veto.tsv'
    veto_sha = 'aa4150741bfd178ad8d32ed409d0b9a502f17d5ca0c59a44ba80b744b9b40e94'
    need(v.sealed(roles, veto_sha) == v.sealed(OUT / 'ProductScope/w32/veto.tsv', veto_sha), 'role drift')
    with roles.open(encoding='ascii', newline='') as f:
        all_rows = [r for r in csv.DictReader(f, delimiter='\t') if r['service'] == 'normal_product']
    scope = {int(r['pc'], 16) for r in all_rows if r['veto'] == 'none-observed-NOT-authority'}
    need({int(r['pc'], 16) for r in all_rows} == EV.pe.calls, 'raw call set')
    need(set(map(int, peer['frames'])) == {int(k, 16) for k in two['calls']} and
         set(peer['raw_only']) == {int(k, 16) for k in two['gap']}, 'typed calls or gap')
    binding = two['binding']
    need([v.SLOT, int(binding['descriptor'], 16) - v.BASE, int(binding['lookup'], 16),
          int(binding['name'], 16)] == peer['import_evidence'], 'PE import identity')
    stats = Counter()
    for pc, t in two['calls'].items():
        p = int(pc, 16)
        i = str(p)
        f = peer['frames'][i]
        need((f['owner'], f['resume']) == (int(t['owner'], 16), p + 5), 'site owner or resume')
        stats['typed_identities'] += 1
        if 'offsets' not in t:
            need(f['hold'], 'unresolved frame not held')
            continue
        nominal, flow, sig = peer['nominal_frames'][i], peer['continuations'][i], peer['signatures'][i]
        need([int(x, 16) for x in t['offsets']] == f['args'] and
             [int(x, 16) for x in t['pushes']] == f['pushes'] and int(t['first'], 16) == f['first'] and
             [int(x, 16) for x in t['local']] == [nominal['F_local_lower'], nominal['F_local_end']],
             'nominal frame ' + pc)
        stats['local_frames'] += 1
        packet = t['packet']
        lines = b''.join(EV.listing(int(q, 16) & ~65535)[int(q, 16)][0] for q, *_ in packet)
        need(sig['typed'] == v.digest(lines) and sig['raw'] == v.digest(bytes.fromhex(''.join(x[1] for x in packet)))
             and sig['selectors'] == ''.join(x[3] for x in packet) and sig['count'] == len(packet), 'typed seal ' + pc)
        stats['packet_instruction_incidence'] += len(packet)
        contacts = t['first_use']['contacts']
        need({k: [int(q, 16), op, int(d, 16), n] for k, (q, op, d, n) in contacts.items()} ==
             peer['operand_uses'][i]['first_operand_contacts'], 'first contact ' + pc)
        stats['first_contacts'] += len(contacts)
        continuation = t['continuation']
        if flow['hold']:
            address = next(x for x in flow['hold'].split() if x.startswith('0x'))
            hazard, = continuation['hazards']
            if flow['hold'].startswith('cross-owner/unclosed'):
                need(hazard.startswith('exterior ' + address + '->'), 'exterior source ' + pc)
            else:
                need(flow['hold'] == f'stale-read {address} PUSH 0x4,0x5,0x6,0x7' and
                     hazard == f"{address} volatile ['register', 4, 4]", 'stale source ' + pc)
            stats['common_hazard'] += 1
        else:
            need(not continuation['hazards'], 'peer missed adverse suffix ' + pc)
        if i in peer['owner_word_holds']:
            words = [[int(a, 16), int(b, 16)] for a, b in t['owner_words']]
            need(words == peer['owner_word_holds'][i], 'owner contacts ' + pc)
            stats['owner_word_incidence'] += len(words)
        for witness in peer['ingress_holds'].get(i, []):
            need('word@file ' + witness.split()[-1] in t['holds'], 'ingress veto ' + pc)
            stats['interior_aliased'] += 1
    return dict(peer_sha=v.digest(peerfile), scope_sha=veto_sha, stats=dict(stats),
                residual=adverse(peer, scope), intersection=[])


if __name__ == '__main__':
    print(json.dumps(compare(), indent=2))
