"""Static startup-order map for the pinned sho.exe. Reads bytes only; never executes them.

usage: python -I -B coldstart.py --exe sho.exe --out DIR
Needs Capstone. Direct CALL/JMP edges only: reachability is an over-approximation on
branches and an under-approximation on indirect calls.
"""
import argparse, collections, csv, hashlib, json, re, struct, sys
from pathlib import Path
from capstone import CS_ARCH_X86, CS_GRP_CALL, CS_GRP_JUMP, CS_MODE_32, Cs
from capstone.x86 import X86_OP_IMM, X86_OP_MEM, X86_OP_REG

SHA = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
CRT = (0x8a4a48, 0x8a68d0)
ROOT_INIT, ADD, ROOT = 0x623010, 0x623e00, 0x6233b0
GROUPS = 'Device Script Camera Canvas World Flora Facade Lens GUI Debug Finale'.split()
# name, function that calls MainLoopTasks::add, vtable
TASKS = [
    ('Device/App', 0x88f100, 0x8a8694), ('Script/App', 0x88f180, 0x8a86d4),
    ('Camera/App', 0x88f1b0, 0x8a8700), ('Canvas/App', 0x42bb10, 0x8aa5fc),
    ('World/App', 0x88f330, 0x8a8754), ('Flora/FootPrints', 0x533140, 0x8bb02c),
    ('Flora/FootPrintsPloter', 0x534290, 0x8bb06c), ('Flora/Splodges', 0x541db0, 0x8bbca0),
    ('Flora/Decal', 0x55db10, 0x8bcd4c), ('Facade/App', 0x423630, 0x8a8cd8),
    ('Lens/App', 0x425c90, 0x8a9370), ('GUI/App', 0x88f430, 0x8a87b4),
    ('GUI/Alerts', 0x46e3a0, 0x8af89c), ('Debug/App', 0x41fa40, 0x8a86c0),
    ('Finale/App', 0x426060, 0x8a93c4), ('Profiler/App', 0x891bb0, 0x8b2038),
    ('Pots', 0x491740, 0x8b1d1c), ('Device/ServerDiscovery', 0x48f900, 0x8b1c0c)]
# function, [(call site, expected direct target or import, label)...] in claimed order
CHAINS = [
    (0x694ce9, [(0x694d78, '_initterm_e', 'C initialisers'), (0x694da1, '_initterm', 'C++ initialisers'),
                (0x694e24, 0x4014b0, 'WinMain')]),
    (0x4014b0, [(0x4014e2, 0x401080, 'command line -> BWResource::init'), (0x401585, 'CreateWindowExA', 'main window'),
                (0x401600, 0x42b310, 'App::App'), (0x401611, 0x42f170, 'App::init'),
                (0x4016a4, 0x42acf0, 'per-frame App update')]),
    (0x401080, [(0x401262, 0x4046d0, 'BWResource::init(argc, argv)')]),
    (0x4046d0, [(0x40486e, 0x4048c0, 'BWResource instance')]),
    (0x42b310, [(0x42b3f7, 0x7b2d10, 'resources.xml'), (0x42b43d, 0x402a20, 'open config through VFS'),
                (0x42b5ab, 0x626b20, 'timestamp calibration')]),
    (0x42f170, [(0x42f1a3, ADD, 'group Device'), (0x42f1bf, ADD, 'group Script >Device'),
                (0x42f1db, ADD, 'group Camera >Script'), (0x42f2bb, ADD, 'group Finale >Debug'),
                (0x42f2c3, ROOT, 'root task group'), (0x42f2ce, 'eax', 'virtual root init'),
                (0x42f322, 0x42de90, 'post-init console')]),
    (0x426650, [(0x426754, 0x650ab0, 'DirectInput devices'), (0x42679c, 0x7bfba0, 'WSAStartup wrapper'),
                (0x4267a1, 0x4772c0, 'ResUpdateHandler first use'), (0x4267a8, 0x46ef00, 'optional dyn/ removal, updaterEnabled gate'),
                (0x4267b3, 0x43efb0, 'ConnectionControl first use'), (0x426816, 0x5a74f0, 'render context / Direct3D')]),
    (0x43ede0, [(0x43ee2e, 0x457a80, 'ServerConnection + Mercury Nub socket'), (0x43ee9a, 0x43dfb0, 'logger UDP socket'),
                (0x43eea3, 0x43e020, 'logger bind')]),
    (0x43ede0, [(0x43eea3, 0x43e020, 'logger bind'), (0x43ef3c, 0x7c2410, 'LoggerMessageForwarder')]),
    (0x7c2410, [(0x7c24f8, 0x7c2180, 'forwarder init')]),
    (0x7c2180, [(0x7c2193, 0x7c0570, 'find loggers'), (0x7c23f9, 0x7bbd50, 'register 1 s timer')]),
    (0x7c0570, [(0x7c05f8, 0x7cbf60, 'machine-guard sendAndRecv, address -1')]),
    (0x7cbf60, [(0x7cc05d, 0x7cbc90, 'send query'), (0x7cc0b9, 'select', 'wait up to 1 s per try'),
                (0x7cc0de, 0x48c840, 'receive reply')]),
    (0x42f830, [(0x42f8a6, 0x44cb90, 'BigWorldClientScript::init'), (0x42fc92, 0x4772c0, 'ResUpdateHandler instance'), (0x42fc99, 0x47cd20, 'resource census, updaterEnabled gate')]),
    (0x44cb90, [(0x44cc2c, 0x65a950, 'Script::init'), (0x44ccee, 'sprintf', 'banner'),
                (0x44cd5e, 0x68bd70, 'log writer, opens python.log'), (0x44cd8a, 0x6df800, 'replace stderr'), (0x44cde8, 0x6df800, 'replace stdout'),
                (0x44ce2a, 0x47eb70, 'entity types')]),
    (0x65a950, [(0x65a9bc, 0x4048c0, 'use existing VFS'), (0x65ab64, 0x6e9600, 'initialise interpreter'), (0x65ab74, 0x716970, 'set module search path'),
                (0x65ab79, 0x65a770, 'run InitTimeJobs'), (0x65ab83, 0x6f92b0, 'import gc')]),
    (0x47eb70, [(0x47ebd3, 0x402a20, 'entities.xml through VFS'), (0x47ed47, 0x62ed00, 'entity type count'),
                (0x47ee19, 0x6f92b0, 'import each entity module')]),
    (0x42c040, [(0x42c82a, 0x40dea0, 'read personality setting')]),
]
PERSONALITY = [(0x42c88e, 0x6f92b0, 'import personality'), (0x42cd90, 0x657140, 'personality.init'),
               (0x42ce07, 0x6e92e0, 'run import statement'), (0x42ce30, 0x657140, 'personality.start')]
NET = re.compile(r'WS2_32')
HOST = re.compile(r'WS2_32|WSOCK|CreateProcess|LoadLibrary|CreateFile|CreateThread|_beginthread|Direct3DCreate|'
                  r'DirectInput8|ShellExec|!system|!_?w?fopen|!_open|_sopen|fmod_event|FindFirstFile|CreateWindow|Reg(Open|Set|Create)|LIBEAY', re.I)
ORD = {1: 'accept', 2: 'bind', 3: 'closesocket', 6: 'getsockname', 8: 'htonl', 9: 'htons', 10: 'ioctlsocket', 11: 'inet_addr',
       12: 'inet_ntoa', 14: 'ntohl', 15: 'ntohs', 16: 'recv', 17: 'recvfrom', 18: 'select', 19: 'send', 20: 'sendto',
       21: 'setsockopt', 23: 'socket', 52: 'gethostbyname', 57: 'gethostname', 111: 'WSAGetLastError', 112: 'WSASetLastError',
       115: 'WSAStartup', 151: '__WSAFDIsSet'}


class Image:
    def __init__(self, exe):
        d = self.d = Path(exe).read_bytes()
        if hashlib.sha256(d).hexdigest() != SHA:
            sys.exit('input is not the pinned sho.exe')
        e = struct.unpack_from('<I', d, 0x3c)[0]
        n, = struct.unpack_from('<H', d, e + 6)
        o, = struct.unpack_from('<H', d, e + 20)
        self.entry, = struct.unpack_from('<I', d, e + 40)
        self.base, = struct.unpack_from('<I', d, e + 52)
        self.dirs = e + 120
        self.secs = []
        for i in range(n):
            q = e + 24 + o + 40 * i
            vs, va, rs, rp = struct.unpack_from('<4I', d, q + 8)
            self.secs.append((d[q:q + 8].rstrip(b'\0').decode(), self.base + va, vs, rp, rs))
        self.md = Cs(CS_ARCH_X86, CS_MODE_32)
        self.md.detail = True
        self.imp, self.cache, self.sums = {}, {}, {}
        a = self.base + struct.unpack_from('<I', d, self.dirs + 8)[0]
        while self.u32(a + 12):
            names, _, _, dll, iat = (self.u32(a + 4 * k) for k in range(5))
            i = 0
            while v := self.u32(self.base + (names or iat) + 4 * i):
                dn = self.text(self.base + dll)
                nm = '#%d' % (v & 0xffff) if v >> 31 else self.text(self.base + v + 2)
                if dn.upper().startswith('WS2_32'):
                    nm += ' ' + ORD.get(v & 0xffff, '?')
                self.imp[self.base + iat + 4 * i] = dn + '!' + nm
                i += 1
            a += 20

    def off(self, va):
        for _, a, _, rp, rs in self.secs:
            if a <= va < a + rs:
                return rp + va - a

    def u32(self, va):
        o = self.off(va)
        return None if o is None else struct.unpack_from('<I', self.d, o)[0]

    def text(self, va):
        o = self.off(va)
        return self.d[o:self.d.index(b'\0', o)].decode('latin1')

    def code(self, va):
        return self.secs[0][1] <= va < self.secs[0][1] + self.secs[0][2]

    def func(self, a):
        """address -> (instruction, successors), following direct jumps including tail jumps."""
        if a in self.cache:
            return self.cache[a]
        seen, todo = {}, [a]
        while todo:
            p = todo.pop()
            while p not in seen:
                o = self.off(p) if self.code(p) else None
                i = next(self.md.disasm(self.d[o:o + 16], p), None) if o is not None else None
                if i is None:
                    break
                nxt = p + i.size
                if i.mnemonic == 'jmp':
                    op, succ = i.operands[0], []
                    if op.type == X86_OP_IMM:
                        succ = [op.imm & 0xffffffff]
                    elif op.type == X86_OP_MEM and op.mem.scale == 4 and op.mem.disp:
                        t = op.mem.disp & 0xffffffff
                        for k in range(256):
                            v = self.u32(t + 4 * k)
                            if not v or not self.code(v) or abs(v - p) > 0x4000:
                                break
                            succ.append(v)
                elif i.mnemonic in ('ret', 'retf', 'int3'):
                    succ = []
                elif i.group(CS_GRP_JUMP):
                    succ = [nxt, i.operands[0].imm & 0xffffffff]
                else:
                    succ = [nxt]
                seen[p] = (i, succ)
                todo += [s for s in succ if s != nxt]
                if nxt not in succ:
                    break
                p = nxt
        self.cache[a] = seen
        return seen

    def summary(self, a):
        if a not in self.sums:
            calls, imps, ind = [], [], 0
            for va, (i, _) in self.func(a).items():
                for op in i.operands:
                    if op.type == X86_OP_MEM and (op.mem.disp & 0xffffffff) in self.imp:
                        imps.append((va, self.imp[op.mem.disp & 0xffffffff]))
                if i.group(CS_GRP_CALL):
                    op = i.operands[0]
                    if op.type == X86_OP_IMM:
                        calls.append((va, op.imm & 0xffffffff))
                    elif op.type == X86_OP_REG or (op.mem.disp & 0xffffffff) not in self.imp:
                        ind += 1
            self.sums[a] = calls, imps, ind
        return self.sums[a]

    def closure(self, root):
        par, q = {root: None}, collections.deque([root])
        while q:
            f = q.popleft()
            for site, t in self.summary(f)[0]:
                if t not in par and self.code(t):
                    par[t] = f, site
                    q.append(t)
        return par

    def path(self, par, f):
        r = []
        while f is not None:
            r.append('%x' % f)
            f, site = par[f] or (None, None)
            if site:
                r.append('@%x' % site)
        return ' '.join(r[::-1])

    def sinks(self, root, rx):
        par, out = self.closure(root), {}
        for f in par:
            for _, name in self.summary(f)[1]:
                if rx.search(name) and name not in out:
                    out[name] = self.path(par, f)
        return len(par), dict(sorted(out.items())), par

    def dominates(self, fn, a, b):
        """every decoded path from fn to b passes a."""
        g = self.func(fn)
        if a not in g or b not in g:
            return False
        seen, todo = {a}, [fn]
        while todo:
            p = todo.pop()
            if p == b:
                return False
            if p in seen or p not in g:
                continue
            seen.add(p)
            todo += g[p][1]
        return True

    def reaches(self, fn, a, b):
        g, seen, todo = self.func(fn), set(), list(self.func(fn)[a][1])
        while todo:
            p = todo.pop()
            if p == b:
                return True
            if p not in seen and p in g:
                seen.add(p)
                todo += g[p][1]
        return False

    def target(self, site):
        i = next(self.md.disasm(self.d[self.off(site):self.off(site) + 16], site))
        if not i.group(CS_GRP_CALL):
            return None
        op = i.operands[0]
        if op.type == X86_OP_IMM:
            t = op.imm & 0xffffffff
            j = next(self.md.disasm(self.d[self.off(t):self.off(t) + 16], t))
            if j.mnemonic == 'jmp' and j.operands[0].type == X86_OP_MEM and (j.operands[0].mem.disp & 0xffffffff) in self.imp:
                return self.imp[j.operands[0].mem.disp & 0xffffffff]
            return t
        if op.type == X86_OP_REG:
            return i.op_str
        return self.imp.get(op.mem.disp & 0xffffffff, '?')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--exe', required=True)
    ap.add_argument('--out', required=True, type=Path)
    a = ap.parse_args()
    im = Image(a.exe)
    fails = []

    def ok(cond, what):
        if not cond:
            fails.append(what)
        return bool(cond)

    ok(im.base + im.entry == 0x694faa, 'entry')
    ok(im.u32(im.u32(im.base + struct.unpack_from('<I', im.d, im.dirs + 72)[0] + 12)) == 0, 'TLS callback array empty')

    edges = []
    for fn, chain in CHAINS + [(0x42c040, PERSONALITY)]:
        for site, want, label in chain:
            got = im.target(site)
            ok(got == want or (isinstance(want, str) and isinstance(got, str) and re.search('[! ]' + re.escape(want) + '$', got)) or
               (want == 'eax' and got == 'eax'), f'target {site:x} {label}: {got}')
        for (s, _, l), (t, _, m) in zip(chain, chain[1:]):
            row = dict(function=f'{fn:#x}', before=f'{s:#x}', before_label=l, after=f'{t:#x}', after_label=m,
                       before_dominates_after=im.dominates(fn, s, t),
                       reverse_dominates=im.dominates(fn, t, s), after_can_return_to_before=im.reaches(fn, t, s))
            ok(not row['reverse_dominates'], f'reverse order accepted {s:x} {t:x}')
            edges.append(row)

    slots = {im.u32(v): v for v in range(CRT[0], CRT[1], 4) if im.u32(v)}
    ok(len(slots) == 1301, 'CRT root count')
    crt, union, indirect = [], set(), 0
    for root, slot in slots.items():
        n, s, par = im.sinks(root, HOST)
        union |= set(par)
        ind = sum(im.summary(f)[2] for f in par)
        indirect += bool(ind)
        crt.append((f'{slot:#x}', f'{root:#x}', n, ind, int(ADD in par), int(0x65a6a0 in par or 0x65a6f0 in par),
                    ';'.join(f'{k}: {v}' for k, v in s.items())))
    for f, w in ((ROOT_INIT, 'root init'), (0x4048c0, 'VFS'), (0x43efb0, 'ConnectionControl'), (0x4772c0, 'ResUpdateHandler'),
                 (0x7b3fd0, 'watcher nub'), (0x48f900, 'ServerDiscovery'), (0x65a770, 'InitTimeJobs')):
        ok(f not in union, f'CRT direct closure contains {w}')

    tasks = []
    for name, reg, vt in TASKS:
        init, _, tick = (im.u32(vt + 4 * k) for k in range(3))
        ok(any(t == ADD for _, t in im.summary(reg)[0]), f'{name} add')
        n, s, _ = im.sinks(init, HOST)
        _, ts, _ = im.sinks(tick, NET)
        g = name.split('/')[0]
        tasks.append(dict(task=name, group_rank=GROUPS.index(g) if g in GROUPS else None, registering_function=f'{reg:#x}',
                          crt_slot=f'{slots[reg]:#x}' if reg in slots else None, vtable=f'{vt:#x}', init=f'{init:#x}', tick=f'{tick:#x}',
                          init_direct_functions=n, init_host_sinks=s, tick_network_sinks=ts))

    a.out.mkdir(parents=True, exist_ok=True)
    (a.out / 'startup-order.json').write_text(json.dumps(dict(
        image_sha256=SHA, entry='0x694faa', scope='Static direct edges. Presence is not an observation.',
        crt=dict(roots=len(slots), direct_closure_union=len(union), roots_with_indirect_calls=indirect,
                 host_sinks=sorted({x.split(': ')[0] for r in crt for x in r[6].split(';') if x})),
        order=edges, tasks=tasks, failures=fails), indent=1) + '\n', encoding='utf-8', newline='\n')
    with open(a.out / 'crt-effects.tsv', 'w', encoding='utf-8', newline='') as f:
        w = csv.writer(f, delimiter='\t', lineterminator='\n')
        w.writerow('slot root direct_functions indirect_call_sites adds_task registers_script_job host_sinks'.split())
        w.writerows(crt)
    weak = [e for e in edges if not e['before_dominates_after']]
    print(f'{len(edges)} ordered pairs, {len(weak)} not dominance-proven, {len(fails)} failures; '
          f'{len(slots)} CRT roots, union {len(union)}, {indirect} with indirect calls')
    for x in weak:
        print('NOT DOMINATED', x['before'], x['before_label'], '->', x['after'], x['after_label'])
    for x in fails:
        print('FAIL', x)
    return bool(fails)


if __name__ == '__main__':
    sys.exit(main())
