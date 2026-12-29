"""Independent W6/W9 read-only receipt for the compare host's six flag effects.

Reads pinned data, not the production recognizer. Not a decoder, lowering grant,
EA validator, or guest runner. Run: python -I -B shape_receipt.py REPO_ROOT
"""
from collections import Counter, defaultdict
import gzip
import hashlib
import json
from pathlib import Path
import sys


FORMS = {'COMISS': 0x2f, 'UCOMISS': 0x2e}
PINS = {
    'image': '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    'indexed': 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
    'widths': 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f',
    'regs': 'f55ddf30dea0278e2e7f678ef31e6e69b61ff152bd1d186a15e299e3696ce489',
    'w6': 'be33506f6d394e3ffdaecf958d3ffe174bc66e99c4ae833b3432c3c345191c20',
    'w9': '6f6c986db0c7b4bdf11b35db8a252070791fe011e0a70ec79895a06b1ccffacd',
}


def check(truth, why):
    if not truth:
        raise ValueError(why)


def stops(path):
    found = {}
    with path.open('rb') as src:
        for line in src:
            if b'COMISS' not in line:
                continue
            va, size, n, owner, form, kind, target, reason = line.decode('ascii').rstrip('\r\n').split('\t')
            if form not in FORMS:
                continue
            pc = int(va, 16)
            check(pc not in found and (kind, target, reason) == ('stop', '', 'instruction:' + form), va)
            found[pc] = (int(size), int(n), owner, form)
    return found


def receipt(root):
    w6 = root / 'runs/sho-init-913311e'
    paths = {
        'image': root / 'Storm Hawks Sky Race/dev/game/sho.exe',
        'indexed': w6 / 'export/indexed/sho.text.jsonl.gz',
        'widths': w6 / 'export/indexed/sho.text.jsonl.gz.widths',
        'regs': w6 / 'export/indexed/sho.text.jsonl.gz.registers.tsv',
        'w6': w6 / 'generated/sites.tsv',
        'w9': root / 'runs/sho-precision-913311e/generated/sites.tsv',
    }
    for name, path in paths.items():
        with path.open('rb') as f:
            check(hashlib.file_digest(f, 'sha256').hexdigest() == PINS[name], name)
    image, widths = paths['image'].read_bytes(), paths['widths'].read_bytes()
    expected = stops(paths['w6'])
    check(expected == stops(paths['w9']), 'two control tables differ on compare rows')
    regs = {}
    for line in paths['regs'].read_text(encoding='ascii').splitlines()[1:]:
        offset, size, name = line.split('\t')
        regs[name] = ['register', int(offset, 16), int(size)]
    count, examples, owners = defaultdict(Counter), {}, set()
    no_owner = selectors = cursor = 0
    with gzip.open(paths['indexed'], 'rb') as source:
        for line in source:
            start = cursor
            cursor += line.count(b'["space",')
            if b'COMISS' not in line:
                continue
            pc, size, form, ops = json.loads(line)
            if form not in FORMS:
                continue
            size0, n, owner, form0 = expected.pop(pc)
            check((size, len(ops), form) == (size0, n, form0), hex(pc))
            if owner:
                owners.add(owner)
            else:
                no_owner += 1
            # Pinned PE32: ImageBase=0x400000, .text RVA and file offset both 0x1000.
            ins = image[pc - 0x400000:pc - 0x400000 + size]
            check(0x401000 <= pc and pc + size <= 0x8a37f7 and len(ins) == size, hex(pc))
            check(ins[:2] == bytes((0x0f, FORMS[form])), hex(pc))
            mod, dst, rm = ins[2] >> 6, ins[2] >> 3 & 7, ins[2] & 7
            a = regs[f'XMM{dst}_Da']
            selector = widths[start:cursor]
            selectors += len(selector)
            prefix_end = next(i for i, op in enumerate(ops) if op[0] == 'FLOAT_NAN')
            prefix, body = ops[:prefix_end], ops[prefix_end:]
            check(all(op[0] in ('INT_ADD', 'INT_MULT') and op[1][0] == 'unique' for op in prefix), hex(pc))
            loads = [op for op in body if op[0] == 'LOAD']
            if mod == 3:
                check(len(ins) == 3 and not prefix and not loads and not selector, hex(pc))
                mode, b = 'reg', regs[f'XMM{rm}_Da']
            elif loads:
                check(len(loads) == 3 and loads[0] == loads[1] == loads[2], hex(pc))
                load = loads[0]
                check(load[1][0] == 'unique' and load[1][2] == 4 and load[2][0] == ['space', 'ram', 0], hex(pc))
                check(len(load[2]) == 2 and selector == b'\x04\x04\x04', hex(pc))
                check([i for i, op in enumerate(body) if op[0] == 'LOAD'] == [1, 4, 7], hex(pc))
                mode, b = 'indirect', load[1]
            else:
                check(not selector and not prefix and mod == 0 and
                      (rm == 5 or (rm == 4 and (ins[3] & 0x3f) == 0x25)), hex(pc))
                mode, b = 'absolute', ['ram', int.from_bytes(ins[-4:], 'little'), 4]
            core = [item for item in body if item[0] != 'LOAD']
            check(len(core) == 10, hex(pc))
            x, y, z, c = [core[i][1] for i in (0, 1, 3, 5)]
            check(all(t[0] == 'unique' and t[2] == 1 for t in (x, y, z, c)), hex(pc))
            pf = regs['PF']
            check(core == [
                ['FLOAT_NAN', x, [a]], ['FLOAT_NAN', y, [b]], ['BOOL_OR', pf, [x, y]],
                ['FLOAT_EQUAL', z, [a, b]], ['INT_OR', regs['ZF'], [pf, z]],
                ['FLOAT_LESS', c, [a, b]], ['INT_OR', regs['CF'], [pf, c]],
                *[['COPY', regs[flag], [['const', 0, 1]]] for flag in ('OF', 'AF', 'SF')],
            ], hex(pc))
            # No temporary alias, except the three loads defining the same RHS.
            defs = [op[1] for op in ops if op[1] and op[1][0] == 'unique']
            intervals = sorted(set((off, off + width) for _, off, width in defs))
            check(len(intervals) == len(defs) - (2 if loads else 0) and
                  all(end <= nxt for (_, end), (nxt, _) in zip(intervals, intervals[1:])), hex(pc))
            count[form][mode] += 1
            examples.setdefault(f'{form}/{mode}', {'pc': hex(pc), 'bytes': ins.hex(), 'owner': owner})
    check(cursor == len(widths) and not expected, 'unconsumed selectors/sites')
    return dict(sha256=PINS, all_selector_bytes=cursor, compare_selector_bytes=selectors,
                control_compare_stops=sum(sum(n.values()) for n in count.values()),
                distinct_owners=len(owners), unowned=no_owner, shapes=count, first=examples)


if __name__ == '__main__':
    print(json.dumps(receipt(Path(sys.argv[1])), sort_keys=True, indent=2))
