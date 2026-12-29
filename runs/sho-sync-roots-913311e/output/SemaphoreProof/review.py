"""Check the submitted producer's literal rules without importing it."""
import argparse
import ast
import gzip
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
import check as c


SUBMITTED = 'a68768943f25825f6e92e7eb322ec370ce898de1724aa5aee7b9d25d385e976e'
PAIR_SHA = '684609313943aacee6b246bbd3a9ee35be140ba871d7c6253a3601b4816a1df5'
MUTEX_SHA = 'c29d53bcccf773c8a2c7dfb011e16a2f1ab2e7de490d1744901005ac5d7c11a1'


def main():
    cli = argparse.ArgumentParser()
    cli.add_argument('--root', type=Path, required=True)
    cli.add_argument('--peer', type=Path, required=True)
    args = cli.parse_args()
    peer = args.peer
    script = c.pinned(peer/'tools/lift/whole/sync_calls.py', SUBMITTED)
    pair = c.pinned(peer/'proposed.tsv', PAIR_SHA)
    c.require(pair == c.pinned(Path(__file__).with_name('proposed.tsv'), PAIR_SHA), 'pair divergence')
    other = c.pinned(peer.parent/'FinalMutex/proposed.tsv', MUTEX_SHA)
    c.require(c.pinned(peer.parent/'CleanupChain/proposed.tsv', MUTEX_SHA) == other, 'mutex disagreement')
    joint = pair + other[len(c.HEADER):]
    chosen = c.approval(joint)
    tree = ast.parse(script)
    assignments = {node.targets[0].id: node.value for node in tree.body if isinstance(node, ast.Assign)
                   and isinstance(node.targets[0], ast.Name)}
    rules = assignments['RULES'].elts
    c.require(len(rules) == len(chosen) == 4, 'candidate cardinality')
    for row, (index, owner, cell, exit_pc), source in zip(rules, c.PAIR+c.MUTEX, c.rows(joint), strict=True):
        c.require(row.func.id == 'Rule', 'rule')
        actual = [node.value for node in row.args[:8]]
        expected = [index] + [source[k] if k == 'service' else int(source[k], 0)
                              for k in ('pc', 'slot', 'service', 'save', 'cell', 'registration', 'close')]
        c.require(actual == expected and row.args[8].args[0].value == owner and
                  row.args[9].args[0].value == exit_pc and actual[5] == cell, 'role divergence')
    image = c.pinned(args.root/'Storm Hawks Sky Race/dev/game/sho.exe', c.IMAGE)
    export = args.root/'runs/sho-script-owners-913311e/export'
    listing = c.pinned(export/'indexed/sho.text.jsonl.gz', c.LISTING)
    widths = c.pinned(export/'indexed/sho.text.jsonl.gz.widths', c.WIDTHS)
    members = c.pinned(export/'indexed/sho.text.jsonl.gz.tsv',
                       '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665')
    bands = {int(k.value): v.value for k, v in zip(assignments['BANDS'].keys, assignments['BANDS'].values)}
    bodies = [node for node in ast.walk(tree) if isinstance(node, ast.Call) and
              isinstance(node.func, ast.Name) and node.func.id == 'Body']
    c.require(len(bodies) == 9, 'body cardinality')
    checked = set()
    for member in c.rows(members):
        band = int(member['band_va'], 0)
        if band not in bands:
            continue
        offset, size = int(member['file_offset']), int(member['compressed_bytes'])
        data = memoryview(listing)[offset:offset+size]
        c.require(c.digest(data) == bands[band], 'compressed band')
        raw = gzip.decompress(data)
        for body in bodies:
            addr, literal, n, pin, _ = body.args
            pc = addr.value
            if pc & ~65535 != band:
                continue
            buf = bytes.fromhex(literal.args[0].value)
            c.require(image.startswith(buf, pc-c.BASE), 'PE bytes')
            lo = raw.index(f'\n[{pc},'.encode())+1
            last = raw.index(f'\n[{pc+len(buf)-1},'.encode(), lo)
            hi = raw.index(b'\n', last+1)+1
            c.require(c.digest(memoryview(raw)[lo:hi]) == pin.value and raw.count(b'\n', lo, hi) == n.value, 'W22 rows')
            at = int(member['widths_offset']) + raw.count(b'["space",', 0, lo)
            tape = widths[at:at+raw.count(b'["space",', lo, hi)]
            if pc in c.WINDOWS:
                c.require((pc+len(buf), pin.value, tape) == c.WINDOWS[pc], 'independent typed window')
            else:
                c.require(tape == (b'\x08'*8 if pc < 0x8a0000 else bytes.fromhex('0804080808080808')), 'long pair tape')
            checked.add(pc)
        if band == 0x690000:
            at = raw.index(f'\n[{0x69501a},'.encode())+1
            end = raw.index(b'\n', at)+1
            c.require(image.startswith(bytes.fromhex('ff2558468a00'), 0x69501a-c.BASE) and
                      c.digest(raw[at:end]) == assignments['_DELETE_WINDOW'].elts[3].value, 'held delete thunk')
    c.require(checked == {0x694c8c, *(o for _, o, _, _ in c.PAIR+c.MUTEX),
                          *(e for _, _, _, e in c.PAIR+c.MUTEX)}, 'body coverage')
    ledger = c.pinned(args.root/'runs/sho-switch-data-913311e/generated/sites.tsv', c.SITES)
    print('PASS producer', SUBMITTED, 'peer tuple/PE/W22 equality:', len(rules), 'rules,', len(checked), 'bodies, 1 thunk')
    print('joint proposal SHA', c.digest(joint), 'projected ledger SHA', c.overlay(ledger, chosen))


if __name__ == '__main__':
    main()
