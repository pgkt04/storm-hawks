"""Static, pinned PE32 + Wave-0 TSV classifier. No loading or executing target code."""
import argparse
import csv
import hashlib
import json
import re
import struct
from collections import Counter, defaultdict
from pathlib import Path

import capstone

BASE = 0x400000
SHA = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
CLIENT = 'Storm Hawks Sky Race/dev/game/sho.exe'
CACHE = 'runs/sho-wave0-913311e/output'
START, END = 0x8a4a48, 0x8a68d0
EXIT = 0x694c8c
NUMBER = re.compile(r'(?<!\w)-?(?:0x[0-9a-f]+|[0-9]+)')
LABEL = re.compile(rb'[a-zA-Z0-9_][a-zA-Z0-9_ .:/+<>-]{0,119}')
IDENT = re.compile(r'[a-zA-Z_]\w*')


def require(ok, where):
    if not ok:
        raise ValueError(where)


def hx(n):
    return '' if n is None else hex(n)


def imm(s):
    return int(s, 16) if s.startswith('0x') else None


def addr(s):
    return int(s.split('[')[1].split(']')[0], 16)


def target(s):
    if s.startswith('dword ptr [0x'):
        return addr(s)  # IAT slot VA, not its run-time contents
    return imm(s) if s.startswith('0x') else s


def calls(ins):
    return tuple(target(o) for _, m, o in ins if m == 'call')


def normalized(ins):
    return '; '.join((m + ' ' + NUMBER.sub('#', o)).rstrip() for _, m, o in ins)


def tsv(path):
    with path.open(encoding='utf-8-sig', newline='') as f:
        yield from csv.DictReader(f, delimiter='\t')


def save(path, header, rows):
    with path.open('w', encoding='utf-8', newline='') as f:
        writer = csv.writer(f, delimiter='\t', lineterminator='\n')
        writer.writerow(header.split())
        writer.writerows(rows)


class Image:
    def __init__(self, repo):
        cache = repo / CACHE
        self.data = (repo / CLIENT).read_bytes()
        require(hashlib.sha256(self.data).hexdigest() == SHA, 'wrong client')
        # Only .text/.rdata/.data are used. All three have raw offsets = RVAs.
        pe = self.u32(BASE + 60)
        f = self.data
        require(f[pe:pe+6] == b'PE\0\0L\x01' and self.u32(BASE + pe + 52) == BASE, 'PE32')
        start = pe + 24 + struct.unpack_from('<H', f, pe + 20)[0]
        for i, name in enumerate((b'.text', b'.rdata', b'.data')):
            sec, size, rva, raw_size, off = struct.unpack_from('<8s4I', f, start + i * 40)
            require(sec.rstrip(b'\0') == name and off == rva, name)
            if i == 0:
                self.text_end = BASE + rva + size
            if i == 2:
                self.raw_end = BASE + rva + raw_size
        self.cs = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
        self.func = {}
        owned = bytearray(self.text_end - BASE)
        for row in tsv(cache / 'client-functions.tsv'):
            ranges = [tuple(int(s, 16) for s in item.split('-')) for item in row['inclusive_ranges'].split(';')]
            self.func[int(row['entry_va'], 16)] = ranges
            for lo, hi in ranges:
                owned[lo-BASE:hi+1-BASE] = b'\1' * (hi - lo + 1)
        self.slots = {self.u32(v): v for v in range(START, END, 4) if self.u32(v)}
        require(len(self.slots) == sum(bool(self.u32(v)) for v in range(START, END, 4)), 'duplicate target')
        roots = sorted(self.slots)
        # Last initializer ends before the first cleanup candidate. The CRT args
        # initializer ends just before __tmainCRTStartup, not at the next slot.
        self.limits = dict(zip(roots, roots[1:] + [0x89cba0]))
        self.limits[0x694c9e] = 0x694ce9
        flags = {}
        for r in tsv(cache / 'startup-roots.tsv'):
            va = int(r['target_va'], 16)
            require(self.slots[va] == int(r['slot_va'], 16) and va not in flags, hx(va))
            require((r['function_coverage'] == 'absent') == (not owned[va-BASE]), hx(va))
            flags[va] = int(r['decoded_instruction'])
        require(flags.keys() == self.slots.keys(), 'slot coverage')
        self.unowned = {v: flags[v] for v in roots if not owned[v-BASE]}
        self.owned = owned
        self.iat = {}
        descriptor = BASE + self.u32(BASE + pe + 128)
        while self.u32(descriptor + 12):
            lookup = BASE + self.u32(descriptor)
            slot = BASE + self.u32(descriptor + 16)
            dll = self.cstr(BASE + self.u32(descriptor + 12)).decode('ascii')
            while (name := self.u32(lookup)):
                sym = f'#{name & 65535}' if name >> 31 else self.cstr(BASE + name + 2).decode('ascii')
                self.iat[slot] = dll + '!' + sym
                lookup += 4
                slot += 4
            descriptor += 20

    def u32(self, v):
        return struct.unpack_from('<I', self.data, v - BASE)[0]

    def cstr(self, v):
        require(0x8a4000 <= v < self.raw_end, hx(v))
        start = v - BASE
        return self.data[start:self.data.index(b'\0', start, start + 512)]

    def decode(self, v, end, pad=False):
        require(BASE + 0x1000 <= v < end <= self.text_end, hx(v))
        ins = []
        until = v
        for a, size, m, o in self.cs.disasm_lite(self.data[v-BASE:end-BASE], v):
            if pad and m == 'int3':
                break
            ins.append((a, m, o))
            until = a + size
        require(until == end or (pad and self.data.count(b'\xcc', until-BASE, end-BASE) == end-until), hx(v))
        if pad:
            by_va = {a: (m, o) for a, m, o in ins}
            follow = {a: b for (a, _, _), (b, _, _) in zip(ins, ins[1:])}
            todo, seen = [v], set()
            while todo:
                pc = todo.pop()
                if pc in seen:
                    continue
                seen.add(pc)
                m, o = by_va[pc]
                if m.startswith('j'):
                    dest = imm(o)
                    if v <= dest < until:
                        todo.append(dest)
                    else:
                        require(m == 'jmp' and pc == ins[-1][0], hx(pc))
                if m not in ('jmp', 'ret'):
                    todo.append(follow[pc])
            require(seen == by_va.keys(), hx(v))
        return ins, until

    def helper(self, v):
        ((lo, hi),) = self.func[v]
        require(lo == v, hx(v))
        return self.decode(v, hi + 1)[0]


class Grouping:
    def __init__(self, im):
        self.im = im
        self.literals = []
        self.maps = {}
        self.members = []
        self.scalars = {}
        self.py = []

    def label(self, root, owner, kind, site, ptr, cell=None):
        value = self.im.cstr(ptr)
        if kind == 'task' and value in (b'>App', b'<App'):
            text, kind = value.decode('ascii'), 'task_order'
        else:
            text = value.decode('ascii') if LABEL.fullmatch(value) else ''
        self.literals.append((hx(root), hx(owner), kind, hx(site), hx(cell), hx(ptr), text))
        return text

    def labels(self, v, owner, d, kind, path_only=False):
        for a, m, o in d:
            if m == 'push' and 0x8a4000 <= (p := imm(o) or 0) < 0xa0d000:
                if not path_only or b'/' in self.im.cstr(p):
                    self.label(v, owner, kind, a, p)

    def descriptor(self, v, h, d, receiver):
        seq = calls(d)
        linked = 0x68a900 in seq
        parent = None
        if linked:
            i = next(i for i, x in enumerate(d) if x[1:] == ('call', '0x68a900'))
            require(d[i-1][1:] == ('mov', 'ecx, ' + hx(receiver + 40)) and d[i-2][1] == 'push', hx(h))
            parent = imm(d[i-2][2]) - 40
        # Children strictly between the common setup and optional link helper.
        children = seq[seq.index(0x68b550) + 1:seq.index(0x68a900) if linked else None]
        names = Counter()
        for child in children:
            body = self.im.helper(child)
            pending = None
            writer = None
            for i, (site, m, o) in enumerate(body):
                if m == 'push' and 0x8a4000 <= (p := imm(o) or 0) < 0xa0d000:
                    require(pending is None, hx(site))
                    pending = (p, site)
                if m != 'call':
                    continue
                if target(o) == 0x8a4334:
                    # First name push -> basic_string construction -> next call
                    # with this map in ECX. Do not infer getter signatures.
                    require(pending and not writer, hx(site))
                    ptr, first_push = pending
                    text = self.im.cstr(ptr).decode('ascii')
                    require(IDENT.fullmatch(text), hx(site))
                    j = next(j for j in range(i + 1, len(body)) if body[j][1] == 'call')
                    put, _, callee = body[j]
                    ecx_site, = (a for a, op, arg in body[i+1:j] if op == 'mov' and arg == 'ecx, ' + hx(receiver))
                    require(imm(callee) in self.im.func, hx(put))
                    row = (hx(first_push), hx(ptr), text, hx(site), hx(ecx_site), hx(put), callee)
                    if text in ('__members__', '__methods__'):
                        names[text] += 1
                        self.members.append((hx(v), hx(h), hx(child), 'meta', *row, '', ''))
                    else:
                        writer = (ptr, row)
                    pending = None
                elif o in ('0x68b6a0', '0x68b710'):
                    require(writer and pending == (writer[0], body[i-2][0]), hx(site))
                    require(body[i-1][1:] == ('mov', 'ecx, ' + hx(receiver + 40)), hx(site))
                    kind = 'list0' if o == '0x68b6a0' else 'list10'
                    names[kind] += 1
                    self.members.append((hx(v), hx(h), hx(child), kind, *writer[1], hx(pending[1]), hx(site)))
                    pending = writer = None
            require(not pending and not writer, hx(child))
        require(names['__members__'] == names['__methods__'] == 1 and receiver not in self.maps, hx(v))
        names['meta'] = names['__members__'] + names['__methods__']
        self.maps[receiver] = (v, h, parent, names)
        return 'descriptor.linked' if linked else 'descriptor.base'

    def helper_group(self, v, h, ecx):
        body = self.im.helper(h)
        sub = calls(body)
        if 0x68b550 in sub:
            return self.descriptor(v, h, body, ecx)
        if 0x6233b0 in sub and 0x623e00 in sub:
            self.labels(v, h, body, 'task')
            return 'task.via_helper'
        if 0x422a90 in sub:
            self.labels(v, h, body, 'setting', True)
            return 'setting.via_helper'
        if 0x6534d0 in sub:
            self.labels(v, h, body, 'input_label')
            return 'input.label_table'
        if 0x65a4e0 in sub:
            return 'job.init_and_fini' if 0x65a5c0 in sub else 'job.init_plus_string'
        if sub == (0x81ddf0, 0x81dfa0, 0x81ddf0):
            return 'object.chain_81ddf0'
        if len(sub) == 2 and sub[0] == 0x663ed0:
            return 'object.chain_663ed0'
        return 'opaque.ecx_helper'

    def classify(self, v, d, ecx):
        seq = calls(d)
        ops = tuple(m for _, m, _ in d)
        if not seq:
            if ops[-1] == 'jmp':
                return 'opaque.tail_jump'
            if ops[0] == 'movss':
                require(ops in [('movss', k, 'movss', 'ret') for k in ('divss', 'mulss')], hx(v))
                self.scalars[v] = (ops[1], *(addr(o) for _, _, o in d[:3]))
                return 'scalar.' + ops[1]
            if 'or' in ops:
                return 'data.or_fold'
            if 'cmp' in ops:
                return 'data.compare_latch'
            if 'jne' in ops:
                return 'data.nul_scan'
            if 'sub' in ops:
                return 'data.subtract'
            if any('fs:' in o for _, _, o in d):
                return 'tls.byte_set'
            if set(ops) == {'mov', 'ret'}:
                return 'data.broadcast' if len(d) > 4 else 'data.copy'
            return 'opaque.no_call'
        first = seq[0]
        if first in (0x65a6a0, 0x65a6f0, 0x65a720):
            cls = {0x65a6a0:'method', 0x65a6f0:'provider', 0x65a720:'type'}[first]
            pushes = [(a, o) for a, m, o in d if m == 'push']
            payload = imm(pushes[0][1])
            module = self.label(v, v, 'module', pushes[2][0], imm(pushes[2][1]))
            if pushes[1][1] == 'eax':
                cell = addr(d[0][2])
                require(cell == payload + 12 and cls == 'type', hx(v))
                name = self.label(v, v, cls, d[0][0], self.im.u32(cell), cell)
            else:
                name = self.label(v, v, cls, pushes[1][0], imm(pushes[1][1]))
            require(module and name and seq == (first, EXIT), hx(v))
            self.py.append((hx(v), module, name, cls, hx(first), hx(payload)))
            return 'python.' + cls
        if first == 0x7c4ff0:
            require(ops[:5] == ('push',)*4 + ('mov',), hx(v))
            self.labels(v, v, d, 'message')
            return 'message.four_push'
        if 0x6233b0 in seq and 0x623e00 in seq:
            self.labels(v, v, d, 'task')
            return 'task.direct'
        if first in (0x6264c0, 0x41f120, 0x8a4334, 0x7b2c90, 0x422a90):
            family = {0x6264c0:'named.helper_6264c0', 0x41f120:'named.zero_helper', 0x8a4334:'string.literal',
                      0x7b2c90:'named.config_pair', 0x422a90:'setting.direct'}[first]
            self.labels(v, v, d, family, first == 0x422a90)
            return family
        if ops == ('mov','call','push','call','pop','ret') and first != 0x8a43b0:
            return self.helper_group(v, first, ecx)
        if ops == ('push','mov','call','push','call','pop','ret'):
            if calls(self.im.helper(first)) == (0x8a4334, 0x62eb60):
                self.labels(v, v, d, 'data_type')
                return 'type.named_ctor'
        if first == EXIT:
            if 0x8a4550 in seq:
                return 'crt.getmainargs'
            return 'opaque.exit_only' if len(d) == 4 else 'opaque.exit_plus_store'
        if len(d) == 15 and [d[i][2] for i in (5, 7, 9)] == [
                'dword ptr [eax + 4], eax', 'dword ptr [eax], eax', 'dword ptr [eax + 8], eax']:
            return 'container.self_link'
        if ops[:5] == ('push','lea','push','lea','push'):
            return 'opaque.stack_pair'
        if ops == ('call','mov','ret'):
            return 'opaque.store_result'
        return {0x8a43b0:'string.default', 0x8a40fc:'sync.mutex', 0x8a40b0:'sync.semaphore',
                0x8a4284:'scalar.numeric_limits', 0x626b50:'scalar.x87', 0x695230:'array.ctor_loop',
                0x694fd8:'object.alloc_ref', 0x65a4e0:'job.init', 0x65a5c0:'job.fini',
                0x619d20:'callback.pointer_index', 0x594a60:'callback.pointer_store',
                0x56f0d0:'callback.pointer_only', 0x81ddf0:'object.chain_81ddf0',
                0x7b2b40:'object.chain_7b2b40', 0x4c8820:'object.chain_4c8820'}.get(first, 'opaque.other')

    def write_maps(self, out):
        rows = []
        for receiver, (v, h, parent, counts) in self.maps.items():
            chain = []
            cur = receiver
            while cur is not None:
                require(cur in self.maps and cur not in chain, hx(cur))
                chain.append(cur)
                cur = self.maps[cur][2]
            rows.append((hx(v), hx(h), hx(receiver), hx(receiver+40), hx(parent),
                         hx(self.maps[parent][0]) if parent else '', len(chain)-1,
                         counts['meta'], counts['list0'], counts['list10']))
        save(out/'maps.tsv', 'root ctor receiver subobject parent_receiver parent_root link_depth meta list0 list10', rows)
        save(out/'members.tsv', 'root ctor builder kind first_push label_va label string_ctor_site map_load_site insert_site insert_target second_push list_call_site', self.members)
        return {'maps':len(rows), 'parent_links':sum(bool(r[4]) for r in rows),
                'max_depth':max(r[6] for r in rows), 'meta_only':sum(not (r[8] or r[9]) for r in rows),
                'rows':dict(Counter(r[3] for r in self.members)),
                'distinct_nonmeta_names':len({r[6] for r in self.members if r[3] != 'meta'}),
                'distinct_nonmeta_pairs':len({(r[0], r[6]) for r in self.members if r[3] != 'meta'})}

    def write_scalars(self, out):
        rows, bits = [], Counter()
        for v, (op, left, right, dest) in self.scalars.items():
            if op != 'divss':
                continue
            mul, source, factor, other = self.scalars[v+32]
            require(mul == 'mulss' and source == right and other == dest+4, hx(v))
            raw = tuple(hx(self.im.u32(p)) for p in (left, right, factor))
            bits['/'.join(raw)] += 1
            rows.append((*map(hx, (v, v+32, left, right, factor, dest, other)), *raw))
        require(2*len(rows) == len(self.scalars), 'unpaired scalar')
        save(out/'scalars.tsv', 'div_root mul_root numerator source factor div_dest mul_dest numerator_bits source_bits factor_bits', rows)
        return dict(bits)

    def run(self, out):
        im = self.im
        families, shapes = defaultdict(list), defaultdict(list)
        cleanup, calls_by_kind, unresolved = {}, Counter(), []
        roots, edges, terminals = [], [], Counter()
        for v, flag in im.unowned.items():
            ins, end = im.decode(v, im.limits[v], True)
            seq = calls(ins)
            ecx = next((imm(o[5:]) for _, m, o in ins if m == 'mov' and o.startswith('ecx, 0x')), None)
            family = self.classify(v, ins, ecx)
            shape = normalized(ins)
            shape_id = hx(v) if shape not in shapes else hx(shapes[shape][0][0])
            shapes[shape].append((v, family))
            families[family].append((v, shape_id, flag, EXIT in seq))
            exit_ptr = None
            pushed = []
            for a, m, o in ins:
                if m == 'push':
                    pushed.append(o)
                if m == 'call' or (m == 'jmp' and not v <= imm(o) < end):
                    k = target(o)
                    if imm(o) is not None:
                        mode = 'direct'
                    elif k in im.iat:
                        mode = 'iat'
                    else:
                        mode = 'unresolved'
                        unresolved.append(hx(a))
                    calls_by_kind[m + '_' + mode] += 1
                    edges.append((hx(v), hx(a), m, mode, hx(k) if isinstance(k, int) else k,
                                  im.iat.get(k, ''), int(k in im.func)))
                    if k == EXIT:
                        exit_ptr = imm(pushed[-1])
                        require(BASE+4096 <= exit_ptr < im.text_end, hx(a))
                        push_site = next(b for b, op, value in ins if op == 'push' and imm(value) == exit_ptr)
                        require(push_site < a and not any(bm not in ('mov', 'movss') or bo.startswith('esp,')
                                for b, bm, bo in ins if push_site < b < a), hx(a))
                        coverage = 'entry' if exit_ptr in im.func else 'body' if im.owned[exit_ptr-BASE] else 'absent'
                        require(exit_ptr not in cleanup, hx(exit_ptr))
                        cleanup[exit_ptr] = (hx(v), flag, family, hx(push_site), hx(a), hx(exit_ptr), coverage)
            terminals[ins[-1][1]] += 1
            roots.append((hx(im.slots[v]), hx(v), hx(end), flag, len(ins), shape_id, family, hx(ecx),
                          ','.join(hx(k) if isinstance(k, int) else k for k in seq), hx(exit_ptr),
                          ','.join(pushed), ins[-1][2] if ins[-1][1]=='jmp' else ''))
        out.mkdir(exist_ok=True, parents=True)
        save(out/'roots.tsv', 'slot root end_exclusive w0_decoded instructions shape family ecx_immediate calls_or_slots exit_candidate pushes_in_order tail_target', roots)
        save(out/'edges.tsv', 'root site op mode target_or_slot import w0_entry', edges)
        save(out/'cleanup.tsv', 'root w0_root_decoded family push_site call_site candidate w0_coverage', cleanup.values())
        save(out/'labels.tsv', 'root owner role reference_site pointer_cell string_va selected_ascii', self.literals)
        save(out/'python.tsv', 'root module member role registrar payload', self.py)
        save(out/'families.tsv', 'family count sample_root shapes w0_undecoded exit_overlap',
             ((name, len(g), hx(g[0][0]), len({s for _,s,_,_ in g}), sum(not flag for _,_,flag,_ in g),
               sum(ex for _,_,_,ex in g)) for name,g in sorted(families.items(), key=lambda kv:(-len(kv[1]), kv[0]))))
        save(out/'shapes.tsv', 'shape_sample_root count families numeric_operands_masked',
             ((hx(g[0][0]),len(g),','.join(sorted({name for _,name in g})),s) for s,g in shapes.items()))
        report = {
            'client_sha256':SHA, 'capstone':capstone.__version__, 'slots':len(im.slots),
            'w0_unowned':len(roots), 'w0_undecoded':sum(not r[3] for r in roots),
            'instructions':sum(r[4] for r in roots), 'terminal':dict(terminals),
            'control_sites':dict(calls_by_kind), 'unresolved_register_calls':unresolved,
            'distinct_direct_callees':len({e[4] for e in edges if e[2:4]==('call','direct')}),
            'distinct_iat_slots':len({e[4] for e in edges if e[3]=='iat'}),
            'cleanup_roots':sum(bool(r[9]) for r in roots), 'distinct_cleanup_candidates':len(cleanup),
            'cleanup_w0':dict(Counter(c[-1] for c in cleanup.values())),
            'cleanup_not_owned': [c[5] for c in cleanup.values() if c[-1] == 'absent'],
            'cleanup_overlaps_table': len(cleanup.keys() & im.slots.keys()),
            'shapes':len(shapes), 'singleton_shapes':sum(len(g)==1 for g in shapes.values()),
            'multi_family_shapes':sum(len({name for _,name in g})>1 for g in shapes.values()),
            'families':len(families), 'opaque_roots':sum(r[6].startswith('opaque.') for r in roots),
            'label_reference_roots':len({r[0] for r in self.literals}),
            'selected_label_roots':len({r[0] for r in self.literals if r[6]}),
            'python_modules':dict(Counter(r[1] for r in self.py)),
            'python_targets':{role:len({r[5] for r in self.py if r[3]==role}) for role in ('method','provider','type')},
            'scalar_pair_bits':self.write_scalars(out), 'descriptors':self.write_maps(out),
        }
        raw = json.dumps(report, sort_keys=True, indent=2) + '\n'
        (out/'counts.json').write_text(raw, encoding='utf-8', newline='\n')
        print(raw, end='')


if __name__ == '__main__':
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('repo', type=Path)
    ap.add_argument('output', type=Path)
    args = ap.parse_args()
    Grouping(Image(args.repo)).run(args.output)
