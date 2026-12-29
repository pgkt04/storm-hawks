"""Pinned W39 static member witnesses. No instruction decoding or guest execution."""
import argparse
from collections import Counter
import csv
import hashlib
from pathlib import Path
import struct

ENGINE = Path('runs/sho-wave1-913311e/output/EngineTypes')
EXE = Path('Storm Hawks Sky Race/dev/game/sho.exe')
FUNCTIONS = Path('runs/sho-script-owners-913311e/export/functions.tsv')
PINS = {
    FUNCTIONS: '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226',
    ENGINE/'dispatch.tsv': '5701f8fc2da3a532c8722fd0dcc84928cc829fa8ec4dc03d82b8190e008608aa',
    EXE: '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    ENGINE/'members.tsv': 'c134e036694a55250ebd0e2582e4d8107243906cba8330958d5f970829da8397',
    ENGINE/'types.tsv': 'ec31ff9a3e5826559cb15f911febc3fa3ea1aca65e0642a1a12296e55d350cc7',
}
HEADER = b'source\tline\tscope\tname\trole\ttarget\twitness\n'


def require(condition, reason):
    if not condition:
        raise ValueError(reason)


def pinned(root, path):
    data = (root/path).read_bytes()
    require(hashlib.sha256(data).hexdigest() == PINS[path], f'pin mismatch: {path}')
    return data


def records(root, file):
    lines = pinned(root, ENGINE/file).decode('ascii').splitlines()
    return csv.DictReader(lines, delimiter='\t', quoting=csv.QUOTE_NONE)


class Image:
    def __init__(self, image):
        self.data = image
        pe, = struct.unpack_from('<I', image, 60)
        count, = struct.unpack_from('<H', image, pe+6)
        size, = struct.unpack_from('<H', image, pe+20)
        base, = struct.unpack_from('<I', image, pe+52)
        self.sections = {}
        for i in range(count):
            name, length, rva, rawsize, start = struct.unpack_from('<8s4I', image, pe+24+size+40*i)
            self.sections[name.rstrip(b'\0')] = base+rva, length, rawsize, start

    def at(self, va, size, section=b'.text'):
        address, length, rawsize, start = self.sections[section]
        offset = va-address
        require(0 <= offset and offset+size <= min(length, rawsize), f'not file-backed {section!r}: {va:#x}')
        return self.data[start+offset:start+offset+size]

    def word(self, va):
        return int.from_bytes(self.at(va, 4, b'.data'), 'little')

    def string(self, va, text):
        value = text.encode('ascii') + b'\0'
        require(self.at(va, len(value), b'.rdata') == value, f'spelling at {va:#x}')

    def literal(self, va, value):
        require(self.at(va, len(value)) == value, f'literal at {va:#x}')

    def edge(self, va, target):
        self.literal(va, b'\xe8' + struct.pack('<i', target-va-5))
        self.at(target, 1)


def word(n):
    return struct.pack('<I', n)


def check_key(pe, r, a):
    pe.string(a['name_va'], r['name'])
    key = b'\x68' + word(a['name_va'])
    map_load = a['map_load_va']
    pe.literal(a['key_push_va'], key)
    pe.literal(a['key_ctor_call_va'], bytes.fromhex('ff1534438a00'))
    pe.literal(map_load, b'\xb9' + word(a['map_va']))
    pe.edge(a['writer_call_va'], a['writer_va'])
    pe.edge(a['insert_call_va'], a['insert_target_va'])
    category = r['registry_class']
    if category == 'no_duplicate_name_witness':
        require(not r['name_helper_call_va'] and r['name'] in {'__members__', '__methods__'}, 'missing secondary key')
    else:
        helper = a['name_helper_call_va']
        require(a['insert_call_va'] < helper, 'secondary key order')
        pe.literal(helper-10, key + b'\xb9' + word(a['map_va']+40))
        pe.edge(helper, {'attribute_registry': 0x68b6a0, 'method_registry': 0x68b710}[category])


def check_pair(pe, r, a):
    g, s = a['getter_literal_va'], a['setter_literal_va']
    gs, ss = a['getter_pair_store_va'], a['setter_pair_store_va']
    key, ctor = a['key_push_va'], a['key_ctor_call_va']
    require(a['writer_va'] <= min(key, s) and max(key, g, s) < ctor < gs < ss < a['map_load_va'] < a['insert_call_va'], 'pair order')
    gstore, sstore = pe.at(gs, 4), pe.at(ss, 4)
    adjusted = r['pair_kind'] == 'pointer_with_adjustment'
    if adjusted:
        require(g < key and g-s in (5, 7), 'adjusted literal order')
        if g-s == 7:
            pe.literal(s+5, b'\x33\xc9')
        require((gstore[1], sstore[1]) in {(0x5c, 0x6c), (0x7c, 0x5c)}, 'adjusted stores')
        prefixes = 0xba, 0xb8
    else:
        require(r['pair_kind'] == 'plain_pointer' and key < g and s == g+5, 'plain literal order')
        prefixes = {(0x7c, 0x5c): (0xbf, 0xbb), (0x74, 0x7c): (0xbe, 0xbf)}.get((gstore[1], sstore[1]))
        require(prefixes, 'plain stores')
    require(gstore[::2] == sstore[::2] == b'\x89\x24' and sstore[3]-gstore[3] == (8 if adjusted else 4), 'store layout')
    for role, prefix in zip(('getter', 'setter'), prefixes):
        target = a[role+'_va']
        pe.at(target, 1)
        pe.literal(a[role+'_literal_va'], bytes([prefix]) + word(target))


def check_diagnostic(pe, r, a):
    if r['setter_evidence'] == 'not_established':
        require(not r['diagnostic_va'] and r['registry_class'] == 'attribute_registry', 'diagnostic omission')
        return 'setter'
    require(r['setter_evidence'] == 'read_only_diagnostic', 'unknown diagnostic')
    start = a['setter_va']
    prefix = pe.at(start, 3)
    require(prefix in {b'\x8b\x41\x04', b'\x8b\x41\x08'}, 'diagnostic prefix')
    pe.literal(start+3, bytes.fromhex('8b480c8b157c6ba1005168') + word(a['diagnostic_va']) + b'\x52\xe8')
    if r['registry_class'] == 'method_registry':
        subject = 'that method attribute'
    else:
        name = r['name'] if r['registry_class'] == 'attribute_registry' else '__members__'
        subject = 'the attribute ' + name
    pe.string(a['diagnostic_va'], f'Sorry, {subject} in %s is read-only')
    return 'setter_diagnostic'


def check_method(pe, r, a):
    if r['registry_class'] != 'method_registry':
        require(not any(r[k] for k in ('method_va', 'method_flags', 'native_name', 'methoddef_va', 'method_creator_call_va')), 'stray method')
        return
    descriptor = a['methoddef_va']
    pe.string(pe.word(descriptor), r['native_name'])
    require(pe.word(descriptor+4) == a['method_va'] and pe.word(descriptor+8) == int(r['method_flags'], 16), 'method descriptor')
    pe.at(a['method_va'], 1)
    start, creator = a['getter_va'], a['method_creator_call_va']
    signature = {8: '6a005168', 15: '85c974148d41046a005068'}.get(creator-start)
    require(signature, 'method creator offset')
    pe.literal(start, bytes.fromhex(signature) + word(descriptor))
    pe.edge(creator, 0x6f94a0)


def labels(line, r, a, setter):
    for cell in (r['map_anchor'], r['name']):
        require(cell and cell.isascii() and cell.isprintable() and not set('/\\\t').intersection(cell), 'invalid label')
    prefix = f"members\t{line}\t{r['map_anchor']}\t{r['name']}\t"
    for role, target, origin in (('getter', 'getter_va', 'getter_literal_va'), ('method', 'method_va', 'methoddef_va'), (setter, 'setter_va', 'setter_literal_va')):
        if target in a:
            yield role, a[target], f'{prefix}{role}\t{a[target]:#x}\t{a[origin]:#x}\n'.encode('ascii')


def selectors(root, pe, types):
    result = set()
    for r in records(root, 'dispatch.tsv'):
        if not r['map_va']:
            continue
        name, op, anchor = r['type'], r['operation'], int(r['map_va'], 16)
        t = types[name]
        field, offset = {'get': ('tp_getattro', 72), 'set': ('tp_setattro', 76)}[op]
        cell = int(t['type_va'], 16)+offset
        require(t['type_va'] == r['type_va'] and int(r['slot_cell_va'], 16) == cell, 'selector identity')
        require(pe.word(cell) == int(t[field], 16) == int(r['wrapper_va'], 16), 'selector wrapper')
        pe.literal(int(r['map_load_va'], 16), b'\xb9'+word(anchor))
        result.add((name, anchor, op))
    return result


def derive(root):
    pe = Image(pinned(root, EXE))
    types = {r['type']: r for r in records(root, 'types.tsv') if r['focus'] == '1'}
    selected = selectors(root, pe, types)
    owners = {int(line.partition(b'\t')[0], 16) for line in pinned(root, FUNCTIONS).splitlines()[1:]}
    held, entries = Counter(), Counter()
    scopes, maps = {}, {}
    result = bytearray(HEADER)
    roles, targets = Counter(), Counter()
    for line, r in enumerate(records(root, 'members.tsv'), 2):
        try:
            a = {k: int(v, 16) for k, v in r.items() if k.endswith('_va') and v}
            scope, anchor = r['map_anchor'], a['map_va']
            if scope not in scopes:
                t = types[scope]
                n = int(t['name_va'], 16)
                require(pe.word(int(t['type_va'], 16)+12) == n, 'type name pointer')
                pe.string(n, scope)
            require(scopes.setdefault(scope, anchor) == anchor and maps.setdefault(anchor, scope) == scope, 'map anchor conflict')
            check_key(pe, r, a)
            check_pair(pe, r, a)
            setter = check_diagnostic(pe, r, a)
            check_method(pe, r, a)
            for role, target, output in labels(line, r, a, setter):
                operation = 'set' if role.startswith('setter') else 'get'
                if (scope, anchor, operation) not in selected:
                    held[scope, role] += 1
                if target in owners and target not in targets:
                    entries[role] += 1
                roles[role] += 1
                targets[target] += 1
                result.extend(output)
        except (KeyError, ValueError) as err:
            raise ValueError(f'members.tsv:{line}: {err}') from err
    print(f'maps={len(maps)} roles={dict(roles)} targets={len(targets)} shared={sum(n>1 for n in targets.values())} sha256={hashlib.sha256(result).hexdigest()}')
    print(f'missing own-map selector rows={dict(held)}; distinct W22 exact entries by role={dict(entries)}')
    return result


def verify(expected, actual):
    require(expected == actual, 'labels mismatch')


def self_test():
    # Isolated invented fragments; no real rows or image bytes are mutated.
    pe = object.__new__(Image)
    pe.sections = {b'.text': (100, 200, 200, 0), b'.rdata': (300, 100, 100, 200), b'.data': (400, 16, 16, 300)}
    buf = bytearray(316)
    r = dict(name='sample', map_anchor='Widget', pair_kind='plain_pointer',
             registry_class='attribute_registry', setter_evidence='read_only_diagnostic', diagnostic_va='0x12c')
    a = dict(writer_va=100, key_push_va=110, getter_literal_va=120, setter_literal_va=125,
             key_ctor_call_va=130, getter_pair_store_va=140, setter_pair_store_va=144,
             map_load_va=150, insert_call_va=160, getter_va=180, setter_va=200, diagnostic_va=300)
    buf[20:30] = bytes.fromhex('bfb4000000bbc8000000')
    buf[40:48] = bytes.fromhex('897c2418895c241c')
    buf[100:120] = bytes.fromhex('8b41048b480c8b157c6ba10051682c01000052e8')
    text = b'Sorry, the attribute sample in %s is read-only\0'
    buf[200:200+len(text)] = text
    buf[300:312] = struct.pack('<III', 360, 190, 1)
    buf[260:268] = b'nativeX\0'
    pe.data = bytes(buf)
    check_pair(pe, r, a)
    role = check_diagnostic(pe, r, a)
    expected = (HEADER + b'members\t7\tWidget\tsample\tgetter\t0xb4\t0x78\n'
                b'members\t7\tWidget\tsample\tsetter_diagnostic\t0xc8\t0x7d\n')
    verify(expected, HEADER + b''.join(row for _, _, row in labels(7, r, a, role)))
    # A method descriptor with a valid name/flags but no matching getter must fail too.
    method = dict(r, registry_class='method_registry', native_name='nativeX', method_flags='0x1')
    desc = dict(a, method_va=190, methoddef_va=400, method_creator_call_va=188)
    cases = {
        'getter offcut': lambda: check_pair(pe, r, dict(a, getter_va=181)),
        'setter witness swap': lambda: check_pair(pe, r, dict(a, setter_literal_va=120)),
        'literal order': lambda: check_pair(pe, r, dict(a, key_push_va=127)),
        'store mismatch': lambda: check_pair(pe, r, dict(a, setter_pair_store_va=145)),
        'unknown layout': lambda: check_pair(pe, dict(r, pair_kind='other'), a),
        'wrong diagnostic key': lambda: check_diagnostic(pe, dict(r, name='samples'), a),
        'diagnostic pointer': lambda: check_diagnostic(pe, r, dict(a, diagnostic_va=301)),
        'diagnostic downgraded': lambda: check_diagnostic(pe, dict(r, setter_evidence='not_established'), a),
        'descriptor disconnected': lambda: check_method(pe, method, desc),
        'descriptor retargeted': lambda: check_method(pe, method, dict(desc, method_va=191)),
        'unbacked word': lambda: pe.word(413),
        'embedded delimiter': lambda: list(labels(7, dict(r, name='x\ty'), a, role)),
        'line identity': lambda: verify(expected, expected.replace(b'\t7\t', b'\t8\t')),
        'setter promotion': lambda: verify(expected, expected.replace(b'setter_diagnostic', b'setter')),
        'duplicate': lambda: verify(expected, expected + expected[len(HEADER):]),
        'crlf': lambda: verify(expected, expected.replace(b'\n', b'\r\n')),
    }
    for reason, test in cases.items():
        try:
            test()
        except ValueError as error:
            if reason == 'descriptor retargeted':
                require(str(error) == 'method descriptor', 'descriptor check missed')
            if reason == 'descriptor disconnected':
                require(str(error) == 'literal at 0xb4', 'disconnected check missed')
        else:
            raise ValueError(f'accepted {reason}')
    print('synthetic negatives rejected:', len(cases))


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--root', type=Path, required=True)
    parser.add_argument('--emit', type=Path)
    parser.add_argument('--verify', type=Path)
    args = parser.parse_args()
    self_test()
    result = derive(args.root)
    if args.verify:
        verify(result, args.verify.read_bytes())
        print('verified', args.verify)
    if args.emit:
        with args.emit.open('xb') as stream:
            stream.write(result)


if __name__ == '__main__':
    main()
