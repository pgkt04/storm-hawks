"""Ledger of helpers that return through a relocated stack slot. Static P-Code algebra only.

A body is summarized as equations over its entry registers and entry memory. Nothing is
executed: a loop, branch, call, unknown opcode or partially overlapping access is refused.
Signatures compare complete summaries. Neither names nor addresses select a signature.
"""
import argparse
import csv
import hashlib
import json
import re
import sys
from pathlib import Path

WORD = 4
MOD = 1 << 32
SITES_SHA = '3375bac60374303ab4e0233cf62c4cd7ffc8e76a4c986cc0448fe5e5ad688ff4'
LISTING_SHA = '714d653dbfe33983bb020ea2dad51eff19ab6b8a7bd4cc4f80f5515d8aca99ef'
REGISTERS = {0: 'EAX', 4: 'ECX', 8: 'EDX', 12: 'EBX', 16: 'ESP', 20: 'EBP', 24: 'ESI', 28: 'EDI', 0x110: 'FS'}
ESP, EBP = 16, 20
FLAGS = range(0x200, 0x215)
RETURN_PC = 0x284
OPAQUE = {'INT_XOR', 'INT_AND', 'INT_LESS', 'INT_SLESS', 'INT_EQUAL', 'INT_SBORROW',
          'INT_CARRY', 'INT_SCARRY', 'POPCOUNT'}


class Refuse(ValueError):
    pass


def require(ok, why):
    if not ok:
        raise Refuse(why)


def const(value):
    return (), value % MOD


def atom(*key):
    return ((key, 1),), 0


def combine(a, b, sign=1):
    terms = dict(a[0])
    for key, factor in b[0]:
        terms[key] = (terms.get(key, 0) + sign * factor) % MOD
    return tuple(sorted(((k, f) for k, f in terms.items() if f), key=repr)), (a[1] + sign * b[1]) % MOD


def signed(value):
    return value - MOD if value >= MOD // 2 else value


def show(value):
    """Canonical text. mem() is entry memory, xor() is an opaque guest value."""
    out = ''
    for key, factor in value[0]:
        if key[0] in ('reg', 'thread'):
            name = key[1]
        elif key[0] == 'mem':
            name = f'mem({show(key[1])})'
        else:
            name = f"{key[1][4:].lower() if key[1].startswith('INT_') else key[1].lower()}({','.join(map(show, key[2:]))})"
        factor = signed(factor)
        out += ('-' if factor < 0 else '+' if out else '') + (f'{abs(factor)}*' if abs(factor) != 1 else '') + name
    number = signed(value[1])
    if not out:
        return hex(value[1])
    return out + (f'{number:+d}' if number else '')


class Body:
    """One straight-line path from entry to its near RETURN."""

    def __init__(self):
        self.nodes, self.writes, self.unproved, self.result = {}, [], set(), None

    def read(self, node):
        require(node is not None, 'missing-operand')
        space, offset, size = node
        if space == 'const':
            return const(offset)
        if space == 'ram':
            require(size == WORD, 'subword-memory')
            return self.load(const(offset))
        require(space in ('register', 'unique'), 'unknown-space')
        for (other, start, width) in self.nodes:
            if other == space and start < offset + size and offset < start + width:
                require((start, width) == (offset, size), 'partial-register')
                return self.nodes[space, offset, size]
        require(space == 'register', 'undefined-temporary')
        if offset in REGISTERS and size == WORD:
            return atom('thread' if REGISTERS[offset] == 'FS' else 'reg', REGISTERS[offset])
        require(offset in FLAGS and size == 1, 'unmodelled-register')
        return atom('reg', f'flag{offset:x}')

    def write(self, node, value):
        space, offset, size = node
        if space == 'ram':
            require(size == WORD, 'subword-memory')
            return self.store(const(offset), value)
        require(space in ('register', 'unique'), 'unknown-space')
        require(space == 'unique' or (offset in REGISTERS and size == WORD and REGISTERS[offset] != 'FS')
                or (offset in FLAGS and size == 1) or (offset, size) == (RETURN_PC, WORD), 'unmodelled-register')
        for key in [k for k in self.nodes if k[0] == space and k[1] < offset + size and offset < k[1] + k[2]]:
            require(space == 'unique' or key == (space, offset, size), 'partial-register')
            del self.nodes[key]
        self.nodes[space, offset, size] = value

    def separate(self, a, b):
        """True only for one identical word. Undecidable separation becomes an obligation."""
        terms, distance = combine(a, b, -1)
        if terms:
            self.unproved.add(tuple(sorted((show(a), show(b)))) + ((terms, distance),))
            return False
        require(distance == 0 or WORD <= distance <= MOD - WORD, 'partial-overlap')
        return distance == 0

    def load(self, where):
        for address, value in reversed(self.writes):
            if self.separate(where, address):
                return value
        return atom('mem', where)

    def store(self, where, value):
        self.writes = [(a, v) for a, v in self.writes if not self.separate(where, a)]
        self.writes.append((where, value))

    def op(self, code, out, inputs):
        require(self.result is None, 'operation-after-return')
        if code == 'STORE':
            require(out is None and len(inputs) == 3 and inputs[2][2] == WORD, 'subword-memory')
            return self.store(self.read(inputs[1]), self.read(inputs[2]))
        if code == 'RETURN':
            require(out is None and len(inputs) == 1, 'return-shape')
            self.result = self.read(inputs[0])
            return
        require(out is not None, 'instruction:' + code)
        if code == 'LOAD':
            require(len(inputs) == 2 and out[2] == WORD, 'subword-memory')
            value = self.load(self.read(inputs[1]))
        elif code == 'COPY':
            value = self.read(inputs[0])
        elif code in ('INT_ADD', 'INT_SUB') and out[2] == WORD:
            require(len(inputs) == 2, 'operand-count')
            value = combine(self.read(inputs[0]), self.read(inputs[1]), 1 if code == 'INT_ADD' else -1)
        else:
            require(code in OPAQUE, 'instruction:' + code)
            value = atom('op', code, *map(self.read, inputs))
        self.write(out, value)


def summarize(rows):
    """Every architectural effect except flags, whose raw values are listed only as clobbered."""
    body = Body()
    return_slot = None
    for va, size, form, ops in rows:
        require(body.result is None, 'instruction-after-return')
        require(form == 'RET' or not any(o[0] == 'RETURN' for o in ops), 'return-shape')
        if form == 'RET':
            # Exact near-return shape; the slot is the pre-RET stack pointer.
            require(len(ops) == 3 and [o[0] for o in ops] == ['LOAD', 'INT_ADD', 'RETURN'], 'return-shape')
            return_slot = body.read(['register', ESP, WORD])
        for code, out, inputs in ops:
            body.op(code, out, inputs)
    require(body.result is not None and return_slot is not None, 'no-return')
    registers = {REGISTERS[o]: show(v) for (s, o, w), v in sorted(body.nodes.items())
                 if s == 'register' and o in REGISTERS and v != atom('reg', REGISTERS[o])}
    return {
        'return_slot': show(return_slot), 'return_word': show(body.result), 'registers': registers,
        'memory': {show(a): show(v) for a, v in body.writes},
        'flags_clobbered': any(s == 'register' and o in FLAGS for s, o, _ in body.nodes),
    }, body


def frame_size_domain(body, size_key):
    """Discharge stack/stack obligations for size s: return smallest s0 so every s>=s0 separates.

    Remaining obligations compare storage regions and are returned verbatim, never assumed.
    """
    overlap, regions = set(), []
    for left, right, (terms, distance) in sorted(body.unproved, key=repr):
        if len(terms) == 1 and terms[0][0] == size_key and terms[0][1] in (1, MOD - 1):
            center = signed(-distance % MOD if terms[0][1] == 1 else distance)
            overlap.update(range(center - WORD + 1, center + WORD))
        else:
            regions.append([left, right])
    minimum = max((n for n in overlap if n >= 0), default=-1) + 1
    return (minimum + WORD - 1) // WORD * WORD, regions


SIZE = ('mem', combine(atom('reg', 'ESP'), const(8)))

# The handler and cookie-storage addresses are data parameters, listed per witness and not vetted here.
# mem(ESP+8) is the caller-pushed frame size. The encoded words stay opaque.
OPEN = {
    'return_slot': '-mem(ESP+8)+ESP-28', 'return_word': 'mem(ESP)',
    'registers': {'EAX': 'ESP-8', 'ESP': '-mem(ESP+8)+ESP-24', 'EBP': 'ESP+8'},
    'memory': {
        'ESP-4': '{handler}', 'ESP-8': 'mem(FS)', 'ESP+8': 'EBP',
        '-mem(ESP+8)+ESP-12': 'EBX', '-mem(ESP+8)+ESP-16': 'ESI', '-mem(ESP+8)+ESP-20': 'EDI',
        '-mem(ESP+8)+ESP-24': 'xor(mem({key}),ESP+8)', 'ESP-16': '-mem(ESP+8)+ESP-24',
        '-mem(ESP+8)+ESP-28': 'mem(ESP)', 'ESP+4': '0xfffffffe',
        'ESP': 'xor(mem(ESP+4),mem({key}))', 'FS': 'ESP-8',
    },
    'flags_clobbered': True,
}
CLOSE = {
    'return_slot': 'EBP', 'return_word': 'mem(ESP)',
    'registers': {'ECX': 'mem(ESP)', 'EBX': 'mem(ESP+16)', 'ESP': 'EBP+4', 'EBP': 'mem(EBP)',
                  'ESI': 'mem(ESP+12)', 'EDI': 'mem(ESP+8)'},
    'memory': {'FS': 'mem(EBP-16)', 'EBP': 'mem(ESP)'},
    'flags_clobbered': False,
}
SIGNATURES = {'seh4-frame-open': OPEN, 'seh4-frame-close': CLOSE}
ADDRESS = re.compile(r'0x[0-9a-f]+')
ENCODED = re.compile(r'xor\(mem\(ESP\+4\),mem\((0x[0-9a-f]+)\)\)')


def match(summary):
    """Whole-summary equality. A missing or extra effect is an unknown shape, never a near match."""
    # Parameters are absolute addresses only; a register or stack expression here is another shape.
    handler = ADDRESS.fullmatch(summary['memory'].get('ESP-4', ''))
    key = ENCODED.fullmatch(summary['memory'].get('ESP', ''))
    parameters = {'handler': handler[0], 'key': key[1]} if handler and key else {}
    text = json.dumps(summary, sort_keys=True)
    for name, template in SIGNATURES.items():
        want = json.dumps(template, sort_keys=True)
        for key, value in parameters.items():
            want = want.replace('{' + key + '}', value)
        if text == want:
            return name, parameters if name == 'seh4-frame-open' else {}
    return None, {}


def digest(data):
    return hashlib.sha256(data).hexdigest()


def stack_neutral(ops):
    return not any(out and out[0] == 'register' and out[1] in (ESP, EBP) for _, out, _ in ops)


def pushed_constant(row):
    va, size, form, ops = row
    require(form == 'PUSH' and [o[0] for o in ops] == ['COPY', 'INT_SUB', 'STORE'] and ops[0][2][0][0] == 'const',
            f'frame-argument-not-constant:{va:#x}')
    return ops[0][2][0][1]


def saved_slot_writes(rows):
    """Direct [EBP+constant] stores reaching saved EBP, old chain or ESP words. Computed pointers are not covered."""
    bad = []
    for va, _, _, ops in rows:
        where = {}
        for code, out, inputs in ops:
            if code == 'INT_ADD' and inputs[0] == ['register', EBP, WORD] and inputs[1][0] == 'const':
                where[tuple(out)] = signed(inputs[1][1])
            elif code == 'STORE':
                at = where.get(tuple(inputs[1]))
                if inputs[1] == ['register', EBP, WORD]:
                    at = 0
                size = inputs[2][2]
                if at is not None and any(at < slot + WORD and slot < at + size for slot in (0, -8, -12, -16, -24)):
                    bad.append(hex(va))
    return bad


def callers(rows, openers, closers, minimum):
    """Pair one opener and one closer in the same body and check that the composition is stack neutral."""
    out = []
    for owner, body in rows.items():
        opens = [i for i, r in enumerate(body) if r[4] == 'call' and r[5] in openers]
        closes = [i for i, r in enumerate(body) if r[4] == 'call' and r[5] in closers]
        require(len(opens) == len(closes) == 1 and opens[0] == 2 and body[0][0] == owner, f'unpaired-frame:{owner:#x}')
        plain = [r[:4] for r in body]
        size, table = pushed_constant(plain[0]), pushed_constant(plain[1])
        require(size >= minimum and size % WORD == 0, f'frame-size-outside-domain:{owner:#x}')
        start, end = opens[0], closes[0]
        last = body[end + 1]
        require(last[2] == 'RET' and last[0] == body[end][0] + body[end][1], f'close-not-followed-by-return:{owner:#x}')
        require(sum(r[2] == 'RET' for r in body) == 1, f'multiple-returns:{owner:#x}')
        inside = plain[start + 1:end]
        changes = [hex(r[0]) for r in inside if any(o[1] == ['register', EBP, WORD] for o in r[3])]
        require(not changes, f'frame-base-rewritten:{owner:#x}')
        blocked = [r for r in body[start + 1:end] if r[4] == 'stop']
        # C: caller entry ESP. PUSH, PUSH, CALL -> opener entry C-12; base C-4; closer returns with ESP=C.
        esp = atom('reg', 'ESP')
        entry = combine(esp, const(-12))
        base = combine(entry, const(8))
        require(combine(base, const(WORD)) == esp, 'composition-not-neutral')
        out.append({
            'owner': hex(owner), 'frame_size': hex(size), 'scope_table': hex(table),
            'open_site': hex(body[start][0]), 'open_relocation': -(28 + size),
            'close_site': hex(body[end][0]), 'close_slot': 'caller_entry_esp-4',
            'caller_return': hex(last[0]), 'caller_return_slot': 'caller_entry_esp',
            'direct_saved_slot_writes': saved_slot_writes(inside),
            'stops_between': len(blocked), 'first_stop_between': hex(blocked[0][0]) if blocked else None,
        })
    return out


def build(repo):
    sys.path.insert(0, str(repo / 'tools'))
    from ghidra_listing import Listing
    data = (repo / 'runs/sho-whole-913311e/generated/sites.tsv').read_bytes()
    require(digest(data) == SITES_SHA, 'sites-identity')
    listing_dir = repo / 'runs/sho-wave3-913311e/export/indexed'
    require(digest((listing_dir / 'sho.text.jsonl.gz').read_bytes()) == LISTING_SHA, 'listing-identity')
    listing = Listing(listing_dir)

    def instruction(row):
        va, size = int(row['va'], 16), int(row['size'])
        return next(listing.instructions(va, va + size))

    def full(rows):
        return [(*instruction(r), r['kind'], int(r['target'], 16) if r['target'] else None) for r in rows]

    # Necessary syntax only: a relocated return must store or exchange its word/ESP late, or publish FS:[0]
    # immediately before RET. This selects candidates, not permission; every candidate is summarized below.
    by_owner, previous, candidates = {}, None, {}
    sites = list(csv.DictReader(data.decode('ascii').splitlines(), delimiter='\t'))
    for row in sites:
        by_owner.setdefault(row['owner'], []).append(row)
        if row['mnemonic'] == 'RET' and previous and row['owner'] == previous['owner'] != '':
            if previous['mnemonic'] in ('PUSH', 'XCHG') or (
                    previous['mnemonic'] == 'MOV' and previous['size'] == '6' and
                    any(['register', 0x110, WORD] in o[2] for o in instruction(previous)[3])):
                candidates[row['owner']] = 'late-link-write'
        if row['mnemonic'] == 'XCHG' and row['owner'] and \
                any(o[1] == ['register', ESP, WORD] for o in instruction(row)[3]):
            candidates[row['owner']] = 'exchanges-esp'
        previous = row

    helpers, minimum = [], None
    for owner, why in candidates.items():
        rows = [instruction(r) for r in by_owner[owner]]
        item = {'owner': owner, 'selected_by': why, 'instructions': len(rows),
                'pcode_sha256': digest(json.dumps(rows, separators=(',', ':')).encode())}
        try:
            summary, body = summarize(rows)
            name, parameters = match(summary)
            item.update(signature=name, parameters=parameters, effects=summary)
            require(name is not None, 'unsupported-shape')
            low, regions = frame_size_domain(body, SIZE)
            if name == 'seh4-frame-open':
                minimum = item['minimum_frame_size'] = low
            item['region_obligations'] = regions
            item['status'] = 'supported'
        except Refuse as exc:
            item.update(status='unresolved', reason=str(exc))
        item['callers'] = [r['va'] for r in sites if r['kind'] in ('call', 'branch') and r['target'] == owner
                           and r['owner'] != owner]
        helpers.append(item)

    def owned(signature):
        return {int(h['owner'], 16) for h in helpers if h.get('signature') == signature}

    openers, closers = owned('seh4-frame-open'), owned('seh4-frame-close')
    require(openers and closers and minimum is not None, 'missing-supported-pair')
    users = {r['owner'] for r in sites if r['kind'] == 'call' and int(r['target'], 16) in openers | closers}
    pairs = callers({int(o, 16): full(by_owner[o]) for o in sorted(users)}, openers, closers, minimum)
    return {'inputs': {'sites_sha256': SITES_SHA, 'listing_sha256': LISTING_SHA},
            'notation': 'Registers and mem() are values at helper entry; arithmetic is modulo 2^32.',
            'helpers': helpers, 'pairs': pairs}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--repo', type=Path, required=True)
    parser.add_argument('--out', type=Path, required=True)
    args = parser.parse_args()
    report = build(args.repo.resolve())
    args.out.write_text(json.dumps(report, indent=1) + '\n', encoding='utf-8')
    for h in report['helpers']:
        print(h['owner'], h['status'], h.get('signature') or h.get('reason'), len(h['callers']), 'incoming')
    print(len(report['pairs']), 'paired callers')


if __name__ == '__main__':
    main()
