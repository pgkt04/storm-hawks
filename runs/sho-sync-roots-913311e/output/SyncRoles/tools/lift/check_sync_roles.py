"""W36 negative-only cut. No recovered code, producer or historical verifier is imported.

Prove absence of *incoming* edges over every listed row, not a choice of plausible
source owners.  Treat the only two kinds of interior continuation (CALL resumes,
exit-local branches) separately from outside entries.  The four newly reviewed
records do not confer authority, even in the absence of any veto here.
"""
import argparse
import csv
import gzip
import hashlib
import io
import json
import re
import struct
import sys
from collections import Counter
from pathlib import Path
from typing import NamedTuple


W22 = 'runs/sho-script-owners-913311e'
W31 = 'runs/sho-mutex-issuance-913311e'
W34 = 'runs/sho-switch-data-913311e'
W35 = 'runs/sho-matrix-product-913311e'
PRODUCT_INDEX = 'a960491c06f19f61379589d3527d313f2b2b314f41ae3f58a3390220d2c073e4'
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
EXPORT = '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226'
IR = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
INDEX = '66d81cd0a00f2823e88df9552811933fd468d2cafb93f09ceb14846007a11ab0'
BASELINE = ('cbca3958a93c3f7e96fba2196b7460948bf6c2a884543ce404bb86ebc13538fc',
            '0edcb231753d6911aa38c65f05d5da77ad9d7df4e95a661486d955f06ce4f190')
SUCCESSOR = ('11194156b916eaf8f0354bb54b6360bdbf521338f05b40befb2bbc854782ec51',
             '1d8b9ab9043f37119955c572fc0c9b3945f1a01fd31b491d112d6fb8a75bed95')
PRODUCT = 'cbbb4c95609b5adf8d18a7b32778599f2c133afc9cbc0775682a323e0560acb8'
SWITCHES = 'f1f6d020467566f24c6891fee0a1233b23cdc22ac243a2029c091ce1a9ba6390'
CTOR = '6464581b25f65b0f1bc26eb34f8963e7b7b2e4160ac04b43574930c2386d0f16'
OLD = 'ebd0c7e905f76b926421661039653fe635c0eddae7e7c58d7c9aafd2426d2e64'
VETO = '9fc489dd0f9ce8d95eec711fdd5dbbede28a7faa4111553ae4be38c23b6a4207'
POLICY = '9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc'
SCRIPT = {
    'PropertyRoots/anchors': 'a5a858031c9d6aec792c4ca7301155bbee0a32cd989a092a4d4079dfb2cf54ab',
    'PropertyRoots/maps': '26286144ec3aa1038c64b3775829acc88af311ab2093fd04fe46cc89945263ba',
    'PropertyRoots/refusals': 'd02880f1ed1b0b41c299580bf1f44baf320b71e28261e205e2228259a9e00610',
    'ProtocolRoots/anchors': 'c5addbc1a9d203be31945a515024ea05300133de510dc6fce2f8a1f49de8afc9',
    'ProtocolRoots/refusals': '261617ac3702bc095b0d977c657a3ef3b66bd259e7e99ecb327af599fa1d186b',
    'ProtocolRoots/tables': '03eddd97aa6a1caffde4b66e600a6bd8f61b185320d708db81d0ce31420d8943',
}
BASE, TEXT, LIMIT = 0x400000, 0x401000, 0x8a37f7
TABLE, END = 0x8a4a48, 0x8a68d0
DECODE = 'import-value:MSVCR80.dll!_decode_pointer'
CLOSE = 'import:KERNEL32.dll!CloseHandle'
MUTEX, SEM = 'mutex_create', 'semaphore_create'
IMPORT = {MUTEX: 'KERNEL32.dll!CreateMutexA', SEM: 'KERNEL32.dll!CreateSemaphoreA'}
IAT = {MUTEX: 0x8a40fc, SEM: 0x8a40b0}
HEADER = b'pc\towner\tresume\tslot\tservice\tsave\tcell\tregistration\texit\tclose\n'
SCOPE = {1224: SEM, 1225: SEM, 1641: MUTEX, 1643: MUTEX}


def need(ok, reason):
    if not ok:
        raise ValueError(reason)


def digest(data):
    return hashlib.sha256(data).hexdigest()


def pin(path, expected):
    raw = path.read_bytes()
    need(digest(raw) == expected, f'pin mismatch: {path}')
    return raw


def obj(data):
    def unique(pairs):
        d = dict(pairs)
        need(len(d) == len(pairs), 'duplicate JSON member')
        return d
    return json.loads(data, object_pairs_hook=unique)


def tab(raw):
    return csv.DictReader(io.StringIO(raw.decode('utf-8-sig'), newline=''), delimiter='\t')


def u32(raw, offset):
    return struct.unpack_from('<I', raw, offset)[0]


def le(value):
    return struct.pack('<I', value)


def code(image, pc, n):
    # .text and .rdata in this sealed PE use RVA == file offset.
    return image[pc-BASE:pc-BASE+n]


class Rule(NamedTuple):
    index: int
    owner: int
    service: str
    pc: int
    save: int
    cell: int
    reg: int
    exit: int
    close: int

    def record(self):
        fields = (self.pc, self.owner, self.pc+6, IAT[self.service], self.service,
                  self.save, self.cell, self.reg, self.exit, self.close)
        return ('\t'.join(x if isinstance(x, str) else hex(x) for x in fields)+'\n').encode('ascii')


def select(raw, candidates):
    need(raw.startswith(HEADER), 'wrong approval header')
    records = {x.record(): x for x in candidates}
    chosen = {}
    for line in raw[len(HEADER):].splitlines(keepends=True):
        need(line in records, 'unreviewed caller, tuple, family or encoding')
        x = records[line]
        need(x.pc > next(reversed(chosen), 0), 'duplicate or reordered creation')
        chosen[x.pc] = x
    return chosen


def roots(image, ledger, functions):
    slots = [(i, TABLE+4*i, a) for i, (a,) in enumerate(struct.iter_unpack('<I', code(image, TABLE, END-TABLE))) if a]
    need(len(slots) == len({a for _, _, a in slots}) == 1301, 'dormant root census')
    need(slots == [(int(r['slot_index']), int(r['slot_va'], 16), int(r['root'], 16)) for r in ledger], 'slot mismatch')
    need([x[2] for x in slots[:3]] == [0x694c9e, 0x88e820, 0x88e840], 'earlier constructors')
    need(code(image, 0x694d97, 10) == b'\x68'+le(END)+b'\x68'+le(TABLE), 'table bounds')
    need(code(image, END+4, 12) == le(0)+le(0x694ec8)+le(0x6958aa), 'C initializer pair')
    candidates = []
    for r in ledger:
        if r['first_effect'] not in ('import:'+IMPORT[MUTEX], 'import:'+IMPORT[SEM]):
            continue
        i, a, pc = int(r['slot_index']), int(r['root'], 16), int(r['first_site'], 16)
        family = SCOPE[i]
        need(r['class'] == 'blocked-certain' and not r['call_path'] and r['first_owner'] == r['root']
             and r['first_effect'] == 'import:'+IMPORT[family], 'not a first local denial')
        exit_pc, cell = u32(image, pc+7-BASE), u32(image, pc+12-BASE)
        need(0xa54000 <= cell <= 0xa74b20 and not cell % 4, 'not a full zero-fill word')
        reg = pc+16+(7 if family == MUTEX else 0)
        candidates.append(Rule(i, a, family, pc, pc+11, cell, reg, exit_pc, exit_pc+(45 if family == MUTEX else 6)))
    need([x.index for x in candidates] == list(SCOPE) and len({x.cell for x in candidates}) == 4, 'review set')
    protected = {}
    for x in candidates:
        for a, end in ((x.owner, x.reg+7), (x.exit, x.close+7)):
            f = functions[a]
            need(f['name'] == f'FUN_{a:08x}' and f['thunk'] == '0' and f['name_source'] == 'DEFAULT'
                 and f['inclusive_ranges'] == f'{a:08x}-{end-1:08x}' and int(f['body_byte_count']) == end-a,
                 f'split/handler/thunk role {a:#x}')
            for v in range(a, end):
                need(v not in protected, 'overlap')
                protected[v] = a
    # Check every range (including Unwind, Catch_All and secondary fragments),
    # not only exact matches for the eight entries in the owner dictionary.
    limits = {a:a+n for a,n in Counter(protected.values()).items()}
    first,finish = min(limits),max(limits.values())
    for owner,f in functions.items():
        for region in f['inclusive_ranges'].split(';'):
            start,last = (int(v,16) for v in region.split('-'))
            if start >= finish or last < first:
                continue
            for a,end in limits.items():
                if start < end and a <= last:
                    need((owner,start,last) == (a,a,end-1), 'overlapping owner or handler range')
    need({a for _, _, a in slots if a in protected} == {x.owner for x in candidates}, 'other ctor entry')
    return candidates, protected


def history(root, candidates, services):
    old = list(tab(pin(root/W31/'approved.tsv', OLD)))
    veto = obj(pin(root/W31/'output/MutexScope/receipt.json', VETO))
    need(len(old) == 17 and veto['selected'] == [r['pc'] for r in old] and not veto['activation_grants']
         and not veto['root_returns'] and veto['dormant_roots'] == 1301, 'W31 roles')
    need({int(r['pc'], 16) for r in old} == {pc for pc, v in services.items() if v[0] in IMPORT}, 'prior issue set')
    for r in old:
        need(services[int(r['pc'], 16)] == (MUTEX, IMPORT[MUTEX]) and r['service'] == MUTEX, 'prior issue binding')
        need(all(abs(int(r['cell'], 16)-x.cell) >= 4 for x in candidates), 'prior word collision')
    rejected = {r['slot_index']: r for r in veto['roots'] if not r['selected']}
    need(set(rejected) == {x.index for x in candidates if x.service == MUTEX}, 'different W31 veto')
    for x in candidates:
        if x.index not in rejected:
            continue
        r = rejected[x.index]
        need(r['role'] == 'veto: cell-8 TEST/JZ before CloseHandle' and r['projected_registration'] is None
             and [int(r[k], 16) for k in ('root','create','push','save','cell','exit','close','projected_stop')]
             == [x.owner,x.pc,x.pc+6,x.save,x.cell,x.exit,x.close,x.pc], 'changed veto identity')
    return {int(r['pc'], 16): int(r['owner'], 16) for r in old}


def outside(values, forbidden, source):
    for value in values:
        if value in forbidden:
            raise ValueError(f'foreign {source}: {value:#x}')


def role_files(root, idx, compiler, forbidden):
    # No historical code import. All numeric VA literals in these records are negative observations.
    def screen(raw, name):
        outside((int(m[1], 16) for m in re.finditer(rb'(?<!\w)0[xX]([0-9A-Fa-f]+)', raw)), forbidden, name)
    policy = pin(root/'tools/offline/checkpoints.tsv', POLICY)
    screen(policy, 'checkpoint or evidence')
    for r in tab(policy):
        if r['image'] == 'sho':
            outside((int(t,16) for t in [r['primary_va'], *r['additional_evidence_vas'].split()] if t != '-'), forbidden, 'policy')
    for name, h in SCRIPT.items():
        screen(pin(root/W22/'output'/(name+'.tsv'), h), name)
    old = ['methods-913311e/approved/proposed.tsv', 'shutdown-913311e/proposed.tsv', 'script-owners-913311e/proposed.tsv',
           'script-owners-913311e/checks/preflight.json', 'window-contracts-913311e/output/CharFlow/grants.tsv']
    old.extend(k+'-913311e/approved.tsv' for k in ('allocation-sites','release-sites','aligned-storage','numeric-abi','matrix-data','mutex-issuance'))
    for path in old:
        rel = 'runs/sho-'+path
        screen(pin(root/rel, compiler[rel]), path)
    startup = obj(pin(root/W34/'checks/startup.json', idx['integrity']['checks/startup.json']))
    need(len(startup['native_review']) == 9 and all(r['review_only'] for r in startup['native_review']), 'native review')
    outside((int(r['entry'],16) for r in startup['native_review']), forbidden, 'native or callback root')
    snapshots = idx['source_snapshot']
    count = 0
    for rel, h in snapshots.items():
        if (rel.startswith(('tools/lift/whole/','tools/lift/integer/')) and rel.endswith(('.hpp','.cpp','.py'))
                and not Path(rel).name.startswith(('audit_', 'check_'))):
            screen(pin(root/W34/'source'/rel, h), rel)
            count += 1
    for name in ('integer/call_policy.hpp','whole/main.cpp','whole/program.cpp','whole/program.hpp',
                 'whole/init_order.hpp','whole/startup_c.hpp','whole/mutex_calls.py','whole/switch_calls.py'):
        rel = 'tools/lift/'+name
        pin(root/rel, snapshots[rel])
    return {'frozen_contracts':count, 'native_review':9, 'prior_ledgers':len(old), 'script_tables':len(SCRIPT)}


def addresses(image, candidates, protected):
    # All PE headers and initialized section words, at every alignment. The .tls/.rsrc
    # file offsets are NOT RVAs. No exception for words crossing instruction boundaries.
    pe = u32(image, 60)
    need(u32(image, pe+40)+BASE == 0x694faa and u32(image, pe+52) == BASE, 'entry/base')
    segments = [(BASE, 0, u32(image, pe+84))]
    sh = pe+24+struct.unpack_from('<H', image, pe+20)[0]
    for i in range(struct.unpack_from('<H', image, pe+6)[0]):
        rva, n, off = struct.unpack_from('<3I', image, sh+40*i+12)
        segments.append((BASE+rva,off,n))
    need(sum(n for _,_,n in segments) == len(image), 'PE coverage')
    expected = {TABLE+4*x.index:x.owner for x in candidates} | {x.pc+7:x.exit for x in candidates}
    cells = {x.cell+j for x in candidates for j in range(4)}
    slots = {TABLE+4*x.index+j for x in candidates for j in range(4)}
    direct, bounds = {}, {}
    for va, off, n in segments:
        for m in re.compile(rb'(?=..[\x89\x8a\xa6]\x00)',re.S).finditer(image,off,off+n):
            src, dest = va+m.start()-off, u32(image,m.start())
            if dest in protected or dest in slots:
                need(expected.pop(src,None) == dest, f'foreign address {src:#x}->{dest:#x}')
            if dest in cells:
                direct[src] = dest
            if TABLE <= dest <= END:
                bounds[src] = dest
    need(not expected and len(direct) == 29, 'role windows')
    need(bounds == {0x694d98:END, 0x694d9d:TABLE, 0x6d8566:0x8a55e8, 0x6d8b7a:0x8a51e8,
                    0x7251fd:0x8a6817, 0x7bc6fa:0x8a51e8, 0x928713:0x8a5200, 0x9443f6:0x8a4e5a}, 'table alias')
    for m in re.compile(rb'(?=(\xe8|\xe9|\x0f[\x80-\x8f]))').finditer(image, TEXT-BASE, LIMIT-BASE):
        p = m.end(1)
        if (BASE+p+4+u32(image,p)) & 0xffffffff in protected:
            raise ValueError(f'near ingress {BASE+m.start():#x}')
    short = {}
    for m in re.compile(rb'[\x70-\x7f\xe0-\xe3\xeb]').finditer(image, min(protected)-BASE-130, max(protected)-BASE+129):
        a = BASE+m.start()
        dest = a+2+struct.unpack_from('b',image,m.end())[0]
        if dest in protected:
            short[a] = dest
    return direct, short


class Site(NamedTuple):
    size: int
    owner: int
    mnemonic: str
    kind: str
    target: int = 0
    reason: str = ''


def arrival(pc, size, owner, kind, target, protected, local):
    if target in protected:
        need(kind == b'branch' and local.get(pc) == target and protected.get(pc) == owner == protected[target],
             f'foreign or wrong-role edge {pc:#x}->{target:#x}')
    if pc+size in protected and protected.get(pc) != protected[pc+size]:
        need(kind == b'ret', f'foreign resume or adjacent next {pc:#x}')
    if pc in protected:
        need(protected[pc] == owner == protected.get(pc+size-1), f'owner cut {pc:#x}')


def dispatch(program, protected):
    body = program.split(b'static constinit const Block blocks[] = {\n',1)[1].split(b'};\n',1)[0]
    owners = Counter(protected.values())
    for line in body.splitlines():
        a,b,o,sym = line[1:-2].split(b',')
        start,end,owner = int(a,16),int(b,16),int(o,16)
        if start in protected or owner in owners:
            need(start == owner and end-start == owners.pop(owner) and sym == f'&fn_{owner:08x}'.encode(), 'dispatch partition')
    need(not owners, 'absent protected block')
    count, body = program.split(b'static constinit const std::array<CallEdge,',1)[1].split(b'> edges{{\n',1)
    edges, frames = {}, {}
    for line in body.split(b'}};\n',1)[0].splitlines():
        a,b,c,*frame = line[1:-2].split(b',')
        pc,target,resume = int(a,16),int(b,16),int(c,16)
        need(target not in protected and (resume not in protected or protected.get(pc) == protected[resume]), 'foreign edge or return')
        if frame:
            action,n,ret,pair = frame
            frames[pc] = (action, int(n), int(ret,16), int(pair,16))
            outside((pc,target,resume,int(ret,16),int(pair,16)), protected, 'typed frame')
        edges[pc] = target,resume
    need(int(count) == len(edges) == 61385 and len(frames) == 16, 'edge census')
    need(frames[0x694bf4] == (b'FrameAction::open',20,0x6955c0,0x694c7d)
         and frames[0x694c7d] == (b'FrameAction::close',20,0x6955d4,0x694bf4), 'unpaired registration helper')
    return edges, frames


def handlers(image, frames, installs, forbidden):
    pe = u32(image,60)
    cfg = u32(image, pe+24+96+10*8)
    need(u32(image, cfg) >= 72, 'load configuration')
    table, n = struct.unpack_from('<II', image, cfg+64)
    need(n == 6870, 'SafeSEH count')
    outside((BASE+a for (a,) in struct.iter_unpack('<I',code(image,table,n*4))), forbidden, 'SafeSEH')
    scopes = set()
    for a, (action, _, _, _) in frames.items():
        if action == b'FrameAction::open':
            need(code(image,a-5,1) == b'\x68', 'scope literal')
            scopes.add(u32(image,a-4-BASE))
    for a, handler, scope in installs:
        outside((a,handler), forbidden, 'FS installer or handler')
        if scope:
            scopes.add(scope)
    targets = set()
    for s in scopes:
        j = 0
        while True:
            level,filt,body = struct.unpack_from('<III',image,s+16+12*j-BASE)
            if not ((level == 0xfffffffe or level < j) and TEXT <= body < LIMIT and (not filt or TEXT <= filt < LIMIT)):
                break
            targets.add(body)
            if filt:
                targets.add(filt)
            j += 1
        need(j, 'empty scope')
    need(len(scopes) == 9 and len(targets) == 16, 'scope census')
    outside(targets, forbidden, 'EH scope')
    return dict(safe_seh=n, fs_installers=len(installs), scope_tables=len(scopes), scope_destinations=len(targets))


def census(raw, pe, rules, protected, direct, short, edges, old, services, negatives, switches):
    # Even orphan rows, stopped targets, unadmitted CALL resumes and exterior next
    # labels are included. A switch has ONLY its ordered case vector as successors.
    local = {x.exit+j:x.exit+k for x in rules if x.service == MUTEX for j,k in ((7,39),(36,16))}
    regs, positions, rows, held, kinds = {}, {}, {}, Counter(), Counter()
    roots = {x.owner for x in rules}
    touches, installs, seen, found_switches = {}, [], set(), set()
    next_reg, next_probe, last, prev, older = None, None, None, None, None
    extra = set(short) | set(direct)
    lo,hi = min(extra),max(extra)
    effect_pc = {x.pc for x in rules}
    stream = io.BytesIO(raw)
    need(next(stream) == b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n', 'ledger header')
    for line in stream:
        av,n,ops,ow,m,k,t,why = line[:-1].split(b'\t')
        pc,size = int(av,16),int(n)
        end = pc+size
        target = int(t,16) if t else 0
        kinds[k] += 1
        if pc in protected or target in protected or end in protected:
            arrival(pc,size,int(ow,16) if ow else 0,k,target,protected,local)
            if pc not in protected:
                need(pc == 0x89a34f and m == b'RET', 'unexpected adjacency')
            if target in protected:
                need(short.get(pc) == target, 'missing direct short branch')
        if pc in effect_pc:
            need(ops == b'4' and k == b'stop' and not t, 'not a stopped imported CALL')
            positions[pc] = stream.tell()-len(line),line
        if k in (b'call', b'initializer'):
            need(edges.pop(pc) == (target,end), 'mismatched call, target or shadow return')
        if k == b'switch':
            need(m == b'JMP' and pc in switches and not t and not why, 'unknown switch')
            outside(switches[pc],protected,'switch target')
            found_switches.add(pc)
        if k == b'service':
            need(pc in services and pc not in protected, 'unknown or overlapping old effect')
            seen.add(pc)
            if pc in old:
                need(old[pc] == int(ow,16) and (n,ops,m,t,why) == (b'6',b'4',b'CALL',b'',b''), 'altered W31 effect')
        if pc in negatives:
            need(k == b'stop' and why.decode() == negatives.pop(pc), 'lost W34 denial')
        if k == b'stop' and b'KERNEL32.dll!' in why and any(x in why for x in (b'Mutex',b'Semaphore',b'WaitFor',b'CloseHandle')):
            held[why.decode()] += 1
        if last != (pc,ow):
            next_reg = None
            need(next_probe is None, 'cell read flows into a gap or different owner')
        if target == 0x694c8c:
            need(k == b'call' and next_reg, 'unmatched exit registration')
            regs[pc] = next_reg
        if m == b'PUSH':
            next_reg = (pc,u32(pe,pc+1-BASE)) if size == 5 and pe[pc-BASE] == 0x68 else None
        elif m not in (b'MOV',b'MOVSS'):
            next_reg = None
        if (size == 6 and code(pe,pc,6) == b'\x64\xa1\0\0\0\0' and prev == (pc-5,5)
                and pe[pc-5-BASE] == 0x68 and TEXT <= u32(pe,pc-4-BASE) < LIMIT):
            scope = 0
            if older == (pc-10,5) and code(pe,pc-12,3) == b'\x6a\xfe\x68':
                scope = u32(pe,pc-9-BASE)
            installs.append((pc-5,u32(pe,pc-4-BASE),scope))
        if lo < end and pc <= hi:
            for v in range(pc,end):
                if v not in extra:
                    continue
                extra.remove(v)
                if v in short and v == pc:
                    need(local.get(pc) == target == short[v], 'unaccounted short ingress')
                if v in direct:
                    need(k == b'native' and m == b'MOV' and end == v+4 and ops == b'1', 'wrong cell operand')
                    touches[pc] = [direct[v]]
                    if pc not in protected:
                        need(next_probe is None, 'ambiguous read sequence')
                        next_probe = pc
        if next_probe is not None and k != b'native':
            need(k == b'stop' and m == b'CALL', 'external read reaches an admitted effect')
            touches[next_probe].extend((pc,why.decode()))
            next_probe = None
        if (pc in protected or 0x694bed <= pc < 0x695800 or 0x88e820 <= pc < 0x88e860
                or 0x72a740 <= pc < 0x72ac10):
            rows[pc] = Site(size,int(ow,16) if ow else 0,m.decode(),k.decode(),target,why.decode())
        older,prev,last = prev,(pc,size),(end,ow)
    need(not edges and seen == set(services) and found_switches == set(switches), 'unmatched service, edge or switch')
    need(set(negatives.values()) == {'undecoded bytes'}, 'unmatched prior negative controls')
    need(not extra and not next_probe and len(touches) == 29 and set(positions) == effect_pc, 'unmatched literal or creation')
    need(sum(s.size for pc,s in rows.items() if pc in protected) == len(protected), 'missing protected row')
    need(len(regs) == 1084 and len({v for _,v in regs.values()}) == 1080, 'registration census')
    need({r:pair for r,pair in regs.items() if pair[1] in protected or r in protected} ==
         {x.reg:(x.pc+6,x.exit) for x in rules}, 'foreign exit/setup alias')
    need(all(a not in roots for _,a in regs.values()), 'constructor used as exit')
    reads = {hex(a):[hex(v[0]),hex(v[1]),v[2]] for a,v in touches.items() if len(v) == 3}
    need(Counter(v[2] for v in reads.values()) == {'import:KERNEL32.dll!WaitForSingleObject':9,
         'import:KERNEL32.dll!ReleaseMutex':8, 'import:KERNEL32.dll!ReleaseSemaphore':3,
         'not-near-direct-call':1}, 'external cell denial changed')
    summary = dict(registrations=len(regs), registration_literals=len(set(v for _,v in regs.values())),
                   external_reads=reads, held_before=held, external_direct_edges=0,
                   local_exit_branches={hex(k):hex(v) for k,v in local.items()}, short_interiors=len(short)-len(local))
    return rows, positions, touches, installs, {k.decode():n for k,n in kinds.items()}, summary


def operand(role, a, name, ops):
    # Schema/identity comparison only. Never evaluate an operation or a predicate.
    if role == 'resume':
        return (name == 'CALL' and ops[-2] == ['STORE',None,[['space','ram',0],['register',16,4],['const',a,4]]]
                and ops[-1][0] in ('CALL','CALLIND'))
    if role in ('exit','bound'):
        return name == 'PUSH' and ops[0][0] == 'COPY' and ops[0][2] == [['const',a,4]]
    if role == 'branch':
        return name in ('JZ','JNZ') and ops[-1][0] == 'CBRANCH' and ops[-1][2][0] == ['ram',a,4]
    if role == 'save':
        return name == 'MOV' and ops == [['COPY',['ram',a,4],[['register',0,4]]]]
    return (role == 'read' and name == 'MOV' and len(ops) == 1 and ops[0][0] == 'COPY'
            and ops[0][1] in (['register',0,4],['register',4,4],['register',8,4]) and ops[0][2] == [['ram',a,4]])


def typed(root, compiler, candidates, rows, touches, protected):
    expected = {(x.pc+6,x.exit):'exit' for x in candidates}
    expected.update({(0x694d97,END):'bound',(0x694d9c,TABLE):'bound'})
    saves = {x.save for x in candidates}
    cells = {x.cell+j for x in candidates for j in range(4)}
    near = {x.cell-j for x in candidates for j in range(1,17)}-cells
    for a,v in touches.items():
        expected[a,v[0]] = 'save' if a in saves else 'read'
    for pc,s in rows.items():
        if pc in protected:
            if s.mnemonic == 'CALL':
                expected[pc,pc+s.size] = 'resume'
            if s.kind == 'branch':
                expected[pc,s.target] = 'branch'
    rel = W22+'/export/indexed/sho.text.jsonl.gz'
    blob = memoryview(pin(root/rel, IR))
    pin(root/(rel+'.widths'), compiler[rel+'.widths'])
    need(9000000 <= min(protected) < max(protected) < TABLE < END < 9100000 and
         10900000 <= min(cells) < max(cells) < 11000000, 'typed alias filter')
    pattern = re.compile(rb',(?:90|109)\d{5},')
    counts = Counter()
    for b in tab(pin(root/(rel+'.tsv'),compiler[rel+'.tsv'])):
        off = int(b['file_offset'])
        raw = gzip.decompress(blob[off:off+int(b['compressed_bytes'])])
        for hit in pattern.finditer(raw):
            val = int(hit[0][1:-1])
            if val not in protected and val not in cells and val not in near and not TABLE <= val <= END:
                continue
            start = raw.rfind(b'\n',0,hit.start())+1
            pc,n,name,ops = json.loads(raw[start:raw.find(b'\n',hit.end())])
            if val in near:
                for _,out,inputs in ops:
                    for node in (out,*inputs):
                        if node and node[:2] == ['ram',val]:
                            outside(range(val,val+node[2]),cells,'overlapping static RAM operand')
                continue
            role = expected.pop((pc,val),None)
            need(role and operand(role,val,name,ops), f'foreign typed literal {pc:#x}->{val:#x}')
            if pc in rows:
                need((n,name) == (rows[pc].size, rows[pc].mnemonic), 'unmatched source role')
            counts[role] += 1
    need(not expected, 'unmatched operand role')
    return counts


def linear(rows, owner, start, end, names):
    while start < end:
        s = rows[start]
        need(s.size > 0 and s.owner == owner and s.kind == 'native' and s.mnemonic in names and not s.target and not s.reason,
             f'nonlinear or unowned prefix {start:#x}')
        start += s.size
    need(start == end, 'interior boundary')


def mandatory(rows):
    # Only the matched helper RET can precede this MOV denial. A CALL resume
    # is not independently available just because a RET exists after a stop.
    for owner,pc,target in ((0x694c9e,0x694ca3,0x694c8c),(0x694c8c,0x694c90,0x694bed),(0x694bed,0x694bf4,0x69557c)):
        linear(rows,owner,owner,pc,{'PUSH'})
        need(rows[pc] == Site(5,owner,'CALL','call',target), 'wrong registration dependency')
    linear(rows,0x69557c,0x69557c,0x6955c0,{'PUSH','MOV','LEA','SUB','XOR'})
    required = {
        0x6955c0:Site(1,0x69557c,'RET','ret'), 0x694bf9:Site(6,0x694bed,'PUSH','native'),
        0x694bff:Site(6,0x694bed,'MOV','stop',0,DECODE),
        0x694c05:Site(2,0x694bed,'CALL','stop',0,'not-near-direct-call'),
        0x694c13:Site(6,0x694bed,'CALL','stop',0,'import:MSVCR80.dll!_onexit'),
        0x694c7d:Site(5,0x694bed,'CALL','call',0x6955c1),
        0x694d78:Site(5,0x694ce9,'CALL','initializer',0x695734),
        0x694d97:Site(5,0x694ce9,'PUSH','native'), 0x694d9c:Site(5,0x694ce9,'PUSH','native'),
        0x694da1:Site(5,0x694ce9,'CALL','stop',0x69572e,'offline:crt.constructor_dispatch'),
        0x69501a:Site(6,0x69501a,'JMP','stop',0,'indirect-or-local-branch'),
        0x69572e:Site(6,0x69572e,'JMP','stop',0,'indirect-or-local-branch'),
    }
    for owner,pc,suffix in ((0x88e820,0x88e82a,'PBD@Z'),(0x88e840,0x88e845,'XZ')):
        linear(rows,owner,owner,pc,{'MOV','PUSH'})
        required[pc] = Site(6,owner,'CALL','stop',0,'import:MSVCP80.dll!??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@'+suffix)
    for pc,s in required.items():
        need(rows[pc] == s, f'prior stop or dependency changed {pc:#x}')


def cut(rows, owner, starts, switches, stops):
    # Acyclic terminal cut: no admitted calls, services, unknown transfers,
    # early RETs, exterior labels or implicit switch fallthroughs.
    pending, visited, active, found = [(a,False) for a in starts],set(),set(),set()
    while pending:
        pc, leaving = pending.pop()
        if leaving:
            visited.add(pc)
            active.remove(pc)
            continue
        if pc in visited:
            continue
        need(pc not in active, 'cycle before mandatory denial')
        s = rows[pc]
        need(s.owner == owner, 'foreign arm')
        active.add(pc)
        pending.append((pc,True))
        if s.kind == 'stop':
            need(stops.get(pc) == s.reason, 'unexpected terminal')
            found.add(pc)
        elif s.kind == 'switch':
            need(s.mnemonic == 'JMP' and not s.target and switches.get(pc), 'missing cases')
            pending.extend((v,False) for v in switches[pc])
        elif s.kind == 'branch':
            pending.append((s.target,False))
            if s.mnemonic != 'JMP':
                pending.append((pc+s.size,False))
        else:
            need(s.kind == 'native', f'new return/effect {pc:#x}')
            pending.append((pc+s.size,False))
    need(found == set(stops), 'lost terminal')
    return visited


def switches(raw):
    need(digest(raw) == SWITCHES, 'W34 sidecar changed')
    return {int(r['pc'],16):tuple(int(v,16) for v in r['targets'].split(',')) for r in tab(raw)}


def islands(rows, sidecar, cases, image):
    lengths = {}
    for r in tab(sidecar):
        pc,owner,ja,default,table = (int(r[k],16) for k in ('pc','owner','ja','default','table'))
        need(rows[ja] == Site(2,owner,'JA','branch',default) and rows[pc] == Site(7,owner,'JMP','switch'), 'switch role')
        need(cases[pc] == struct.unpack_from('<5I',image,table-BASE), 'table order')
        visited = cut(rows,owner,[ja],cases,{default:'indirect-or-local-branch'})
        need(len(visited) == 26, 'switch cut changed')
        lengths[hex(pc)] = len(visited)-2
    return lengths


def closure(image, rows, x):
    a,p,e = x.owner,x.pc,x.exit
    args = bytes.fromhex('6a006a006a00' if x.service == MUTEX else '6a0068ff7f00006a006a00')
    need(p == a+len(args) and code(image,a,len(args)) == args, 'constructor literal prefix')
    linear(rows,a,a,p,{'PUSH'})
    need(rows[p] == Site(6,a,'CALL','stop',0,'import:'+IMPORT[x.service]), 'wrong issue role')
    linear(rows,a,p+6,x.reg,{'PUSH','MOV'})
    need(rows[p+6] == Site(5,a,'PUSH','native') and rows[x.save] == Site(5,a,'MOV','native')
         and rows[x.reg] == Site(5,a,'CALL','call',0x694c8c) and rows[x.reg+5] == Site(1,a,'POP','native')
         and rows[x.reg+6] == Site(1,a,'RET','ret'), 'issue continuation')
    suffix = b'\xff\x15'+le(IAT[x.service])+b'\x68'+le(e)+b'\xa3'+le(x.cell)
    if x.service == MUTEX:
        suffix += b'\xc6\x05'+le(x.cell+4)+b'\0'
    suffix += b'\xe8'+struct.pack('<i',0x694c8c-x.reg-5)+b'\x59\xc3'
    need(code(image,p,x.reg+7-p) == suffix, 'changed save or registration')
    exit_bytes = b'\xa1'+le(x.cell)+bytes.fromhex('50ff15f8408a00c3')
    stops = {x.close:CLOSE}
    if x.service == MUTEX:
        # W31 explicitly rejected this prefix. Authenticate the entire relationship,
        # including the blocked CALL, its *inaccessible* continuation and backedge.
        head = le(x.cell-8)
        prefix = (b'\xa1'+head+bytes.fromhex('85c0741e568d9b000000008b3050e8')+struct.pack('<i',0x69501a-e-24)
                  +bytes.fromhex('83c40485f68bc6a3')+head+bytes.fromhex('75ea5e'))
        exit_bytes = prefix+exit_bytes
        need(code(image,0x69501a,6) == bytes.fromhex('ff2558468a00'), 'wrong stopped thunk')
        need(rows[e] == Site(5,e,'MOV','native') and rows[e+5] == Site(2,e,'TEST','native')
             and rows[e+7] == Site(2,e,'JZ','branch',e+39) and rows[e+19] == Site(5,e,'CALL','stop',0x69501a,'call-thunk')
             and rows[e+36] == Site(2,e,'JNZ','branch',e+16) and rows[e+38] == Site(1,e,'POP','native'), 'conditional exit')
        linear(rows,e,e+9,e+19,{'PUSH','LEA','MOV'})
        linear(rows,e,e+24,e+36,{'ADD','TEST','MOV'})
        stops[e+19] = 'call-thunk'
    need(code(image,e,x.close+7-e) == exit_bytes and rows[x.close-6] == Site(5,e,'MOV','native')
         and rows[x.close-1] == Site(1,e,'PUSH','native') and rows[x.close] == Site(6,e,'CALL','stop',0,CLOSE)
         and rows[x.close+6] == Site(1,e,'RET','ret'), 'wrong cell/close pairing')
    visited = cut(rows,e,[e],{},stops)
    need(x.close+6 not in visited and (x.service != MUTEX or not set(range(e+24,e+39)) & visited), 'escaped denial')
    return sorted(map(hex,stops))


class Snapshot:
    def __init__(self, path, pair):
        self.path = path
        self.catalog = obj(pin(path/'generated.json',pair[1]))
        self.files = self.catalog['files']
        self.compiler = self.catalog['inputs']['compiler']
        need(self.files['sites.tsv'] == pair[0] and self.files['switches.tsv'] == SWITCHES
             and self.compiler[W31+'/approved.tsv'] == OLD and self.compiler[W34+'/approved.tsv'] == SWITCHES,
             'catalog provenance')
        need(self.catalog['inputs'] == dict(client=IMAGE, compiler=self.compiler, functions=EXPORT, listing=IR, policy=POLICY), 'catalog inputs')
        self.sites = self.get('sites.tsv')
        self.stats = obj(self.get('program.json'))
        self.services = {int(r['va'],16):(r['service'],r['import']) for r in tab(self.get('services.tsv'))}
        self.functions = self.get('functions.tsv')
        self.program = self.get('program.cpp')
        self.sidecar = self.get('switches.tsv')
        self.gaps = self.get('gaps.tsv')
        self.get('unlisted.bin')

    def get(self, name):
        return pin(self.path/name,self.files[name])


def product_baseline(root, before, current, image, negatives, forbidden):
    # A W35 catalog is only identified by independently supplied pins. Even then,
    # the only admissible ledger delta is its explicit product E8 manifest.
    need(current.path.resolve() == (root/W35/'generated').resolve(), 'unreviewed predecessor')
    rel = W35+'/approved.tsv'
    new = current.compiler
    gen = 'tools/lift/whole/generate.py'
    need(new == {**before.compiler,rel:PRODUCT,gen:'f646b6c9e4b60f179ea30932a02ad0ebf13392bcc7d1791f3fcd833b4786e8a7',
                 'tools/lift/whole/product_calls.py':'1a99def24f882150d069307cb25291a07de01676574dbb542a1a4a64f3356067'},
         'unrelated W35 compiler input')
    raw = pin(root/rel,new[rel])
    header = b'pc\towner\tresume\ttarget\tslot\tservice\tout_delta\tleft_delta\tright_delta\n'
    need(raw.startswith(header) and raw.endswith(b'\n') and b'\r' not in raw, 'W35 schema')
    products = {'matrix_product':(0x696cac,0x8a495c,'D3DXMatrixMultiply')}
    effects = {}
    for line in raw[len(header):].decode('ascii').splitlines():
        fields = line.split('\t')
        need(len(fields) == 9 and fields[5] in products, 'unsupported W35 delta')
        pc,owner,resume,target,slot = (int(v,16) for v in fields[:5])
        family = fields[5]
        t,s,label = products[family]
        need(all(v == hex(int(v,16)) for v in fields[:5]+fields[6:]) and (target,slot,resume)==(t,s,pc+5)
             and pc > next(reversed(effects),0), 'product tuple')
        outside((pc,owner,resume,target,slot),forbidden,'W35 caller or target')
        need(code(image,pc,5) == b'\xe8'+struct.pack('<i',target-resume) and code(image,target,6) == b'\xff\x25'+le(slot), 'W35 source')
        need(pc not in negatives, 'W35 crossed historical negative controls')
        effects[pc] = owner,family,'d3dx9_36.dll!'+label,target
    changes, stop_counts = {},Counter()
    need(set(effects) == {0x50cd7f,0x50cd94,0x5693a1}, 'unrecognized W35 issuance')
    for name in ('program.cpp','switches.tsv','gaps.tsv','unlisted.bin','image_data.cpp','image_data.json'):
        need(before.files[name] == current.files[name], 'foreign W35 control or mapped data')
    stream = io.BytesIO(before.sites)
    for line in stream:
        if b'\tstop\t' in line:
            pc = int(line.split(b'\t',1)[0],16)
            if pc in effects:
                owner,family,label,target = effects[pc]
                need(line == f'{pc:#x}\t5\t3\t{owner:#x}\tCALL\tstop\t{target:#x}\tcall-thunk\n'.encode(), 'non-thunk W35 edit')
                changes[pc] = stream.tell()-len(line),line
            else:
                stop_counts[line[:-1].rsplit(b'\t',1)[1].decode()] += 1
    need(changes.keys() == effects.keys() and projected_sites(before.sites,changes) == current.files['sites.tsv'], 'unrelated W35 row change')
    need(current.services == before.services | {pc:(s,l) for pc,(_,s,l,_) in effects.items()}, 'W35 bindings')
    owners,cleared = projected_functions(before.functions,Counter(v[0] for v in effects.values()))
    need(current.files['functions.tsv'] == owners, 'W35 owner drift')
    need(current.stats == projected_stats(before.stats,len(effects),cleared,stop_counts), 'W35 aggregates')
    return len(effects)


def additional_controls(root, index, forbidden, old):
    successor = obj(pin(root/W35/'INDEX.json',PRODUCT_INDEX))
    integrity = successor['integrity']
    need(integrity['generated/generated.json'] == SUCCESSOR[1] and successor['live_clearance'] is False
         and successor['observed_gameplay'] is False, 'W35 clearance or catalog')
    pin(root/W35/'checks/constructors.tsv',CTOR)
    ctor = obj(pin(root/W35/'checks/constructors.json',integrity['checks/constructors.json']))
    need(ctor['authorized'] is False and ctor['roots'] == 1301 and ctor['sites_sha256'] == SUCCESSOR[0]
         and ctor['switches_sha256'] == SWITCHES and ctor['first_blocked_slot']['site'] == '0x694bff', 'W35 dormancy')
    for rel,h in successor['source_snapshot'].items():
        if (rel.startswith(('tools/lift/whole/','tools/lift/integer/')) and rel.endswith(('.hpp','.cpp','.py'))
                and not Path(rel).name.startswith(('audit_', 'check_')) and index['source_snapshot'].get(rel) != h):
            raw = pin(root/W35/'source'/rel,h)
            outside((int(m[1],16) for m in re.finditer(rb'(?<!\w)0[xX]([0-9A-Fa-f]+)',raw)),forbidden,rel)
    controls = obj(pin(root/W35/'checks/service-bindings.json',integrity['checks/service-bindings.json']))
    need(all(controls[k] == old[k] for k in ('callbacks','initializer','cpp_stopped','edges','typed_edges')),
         'W35 callback or control change')
    # Old denials are a selective list, not all thunk calls. In particular none of
    # the E8s projected above was in it. W35 adds 290 denials and two gap records.
    negatives = controls['not_services']
    need(old['not_services'].items() <= negatives.items() and len(negatives) == 5593, 'lost W34 negative')
    return {int(k,16):v for k,v in negatives.items()}


def gap_roles(raw, remaining):
    # Undecoded observations are data even if they happen to resemble a CALL.
    pending = sorted(remaining,reverse=True)
    for r in tab(raw):
        a,b = int(r['start'],16),int(r['end_exclusive'],16)
        while pending and pending[-1] < b:
            need(a <= pending.pop(), 'negative outside an authenticated gap')
        if not pending:
            return
    need(not pending, 'negative after last authenticated gap')


def projected_sites(raw, changes):
    # Hash the complete ledger, retaining exact row ordering and every unrelated
    # byte including ownerless/stopped targets, empty fields and line endings.
    h, at, view = hashlib.sha256(), 0, memoryview(raw)
    for pc,(offset,line) in sorted(changes.items()):
        need(at <= offset and raw.startswith(line,offset) and line.startswith(f'{pc:#x}\t'.encode()), 'row offset')
        left,kind,target,reason = line.rsplit(b'\t',3)
        need(kind == b'stop' and len(reason) > 1, 'not a denial')
        h.update(view[at:offset])
        h.update(left+b'\tservice\t'+target+b'\t\n')
        at = offset+len(line)
    h.update(view[at:])
    return h.hexdigest()


def projected_functions(raw, decreases):
    h = hashlib.sha256()
    stream = io.BytesIO(raw)
    h.update(next(stream))
    cleared = 0
    for line in stream:
        owner = int(line.split(b'\t',1)[0],16)
        if owner in decreases:
            head,count = line.rsplit(b'\t',1)
            after = int(count)-decreases.pop(owner)
            need(after >= 0, 'negative owner stop count')
            cleared += int(after == 0)
            line = head+f'\t{after}\n'.encode()
        h.update(line)
    need(not decreases, 'no owner for approved caller')
    return h.hexdigest(),cleared


def projected_stats(stats, n, cleared, stops):
    kinds = dict(stats['kinds'])
    kinds['stop'] -= n
    kinds['service'] += n
    need(sum(stops.values()) == kinds['stop'] and min(stops.values()) > 0, 'unknown stop accounting')
    return {**stats,'kinds':kinds,'stops':dict(stops),'local_effects':stats['local_effects']+n,
            'functions_with_stops':stats['functions_with_stops']-cleared}


def projection(base, selected, positions):
    changes = {pc:positions[pc] for pc in selected}
    services = dict(base.services)
    stops = Counter(base.stats['stops'])
    for x in selected.values():
        need(x.pc not in services, 'duplicate prior service')
        services[x.pc] = (x.service,IMPORT[x.service])
        stops['import:'+IMPORT[x.service]] -= 1
    encoded = b'va\tservice\timport\n'+b''.join(f'{pc:#x}\t{s}\t{imp}\n'.encode() for pc,(s,imp) in sorted(services.items()))
    functions, cleared = projected_functions(base.functions,Counter(x.owner for x in selected.values()))
    need(cleared == len(selected), 'additional owner stop')
    stats = projected_stats(base.stats,len(selected),cleared,stops)
    return {'sites.tsv':projected_sites(base.sites,changes),'functions.tsv':functions,'services.tsv':digest(encoded)},stats


def postflight(base, post, expected, stats, selected):
    raw = (post/'generated.json').read_bytes()
    cat = obj(raw)
    files = cat['files']
    need(cat.keys() == base.catalog.keys() and cat['space'] == base.catalog['space'] and files.keys() == base.files.keys(), 'catalog membership')
    compiler = cat['inputs']['compiler']
    need(cat['inputs'] == {**base.catalog['inputs'],'compiler':compiler} and
         all(k == 'tools/lift/whole/generate.py' or compiler.get(k) == v for k,v in base.compiler.items()), 'prior input substitution')
    gen = 'tools/lift/whole/generate.py'
    manifest = 'runs/sho-sync-roots-913311e/approved.tsv'
    matcher = 'tools/lift/whole/sync_calls.py'
    if selected or compiler != base.compiler:
        need(compiler.keys() == base.compiler.keys() | {manifest,matcher} and compiler[gen] != base.compiler[gen]
             and compiler[manifest] == digest(HEADER+b''.join(x.record() for x in selected.values())),
             'wrong approval binding or unrelated producer')
    changed = {f'bands/{pc & ~65535:08x}.cpp' for pc in selected}
    for name, old in base.files.items():
        if name in changed:
            continue  # The independent SyncBinding publication/link proof owns these bodies.
        if name == 'program.json':
            need(obj(pin(post/name,files[name])) == stats, 'changed aggregate program facts')
            continue
        need(files[name] == expected.get(name,old), 'extra/missing transition: '+name)
        if not name.startswith(('bands/','operations/')):
            pin(post/name,files[name])
    return digest(raw)


def audit(args):
    root = args.root
    index = obj(pin(root/W34/'INDEX.json',INDEX))
    need(index['live_clearance'] is False and index['observed_gameplay'] is False and
         index['integrity']['generated/generated.json'] == BASELINE[1], 'reference clearance')
    image = pin(root/'Storm Hawks Sky Race/dev/game/sho.exe',IMAGE)
    baseline = (args.baseline_sha,args.baseline_catalog_sha)
    need(baseline in (BASELINE,SUCCESSOR), 'unreviewed baseline pair')
    base = Snapshot(args.baseline,baseline)
    prior = base if baseline == BASELINE else Snapshot(root/W34/'generated',BASELINE)
    controls = obj(pin(root/W34/'checks/service-bindings.json',index['integrity']['checks/service-bindings.json']))
    need(controls['callbacks'] == ['0x694ec8','0x6958aa'] and controls['cpp_stopped'] == '0x694da1'
         and controls['initializer'] == '0x694d78' and len(controls['not_services']) == 5301, 'old call authority')
    negatives = {int(k,16):v for k,v in controls['not_services'].items()}
    ctor = obj(pin(root/W34/'checks/constructors.json',index['integrity']['checks/constructors.json']))
    need(ctor['authorized'] is False and ctor['roots'] == 1301 and ctor['sites_sha256'] == BASELINE[0]
         and ctor['switches_sha256'] == SWITCHES and ctor['first_blocked_slot']['site'] == '0x694bff', 'dormancy proof')
    ledger = list(tab(pin(root/W34/'checks/constructors.tsv',CTOR)))
    pin(root/W31/'checks/constructors.tsv',CTOR)
    functions = {int(r['entry_va'],16):r for r in tab(pin(root/W22/'export/functions.tsv',EXPORT))}
    candidates, protected = roots(image,ledger,functions)
    chosen = select(pin(args.approved,args.approved_sha), candidates)
    old = history(root,candidates,base.services)
    forbidden = set(protected) | {a+j for x in candidates for a in (TABLE+4*x.index,x.cell) for j in range(4)}
    roles = role_files(root,index,prior.compiler,forbidden)
    products = 0 if prior is base else product_baseline(root,prior,base,image,negatives,forbidden)
    if products:
        negatives = additional_controls(root,index,forbidden,controls)
    roles['historical_denials'] = len(negatives)
    need(len(base.services) == 1961+products, 'unexpected predecessor services')
    direct,short = addresses(image,candidates,protected)
    cases = switches(base.sidecar)
    edges,frames = dispatch(base.program,protected)
    rows,positions,touches,installs,kinds,summary = census(base.sites,image,candidates,protected,direct,short,edges,
                                                         old,base.services,negatives,cases)
    need(kinds == base.stats['kinds'] and sum(kinds.values()) == 1422697 and kinds['stop'] == 59302-products, 'site ledger')
    need(len(negatives) == (57 if products else 55), 'changed number of undecoded controls')
    gap_roles(base.gaps,negatives)
    roles['undecoded_controls'] = len(negatives)
    roles.update(handlers(image,frames,installs,forbidden))
    roles['named_unwind_catch'] = sum(r['name'].startswith(('Unwind@','Catch@','Catch_All@')) for r in functions.values())
    roles['typed_literals'] = typed(root,prior.compiler,candidates,rows,touches,protected)
    summary['switch_cuts'] = islands(rows,base.sidecar,cases,image)
    mandatory(rows)
    records = []
    for x in candidates:
        stops = closure(image,rows,x)
        records.append({'slot':x.index,'root':hex(x.owner),'pc':hex(x.pc),'service':x.service,'exit':hex(x.exit),
                        'exit_stops':stops,'save':hex(x.save),'cell':hex(x.cell),'registration':hex(x.reg),
                        'projected_first_stop':hex(0x694bff if x.pc in chosen else x.pc),'ordinary_return':False,
                        'selected':x.pc in chosen, 'previous_conditional_veto':x.service == MUTEX})
    projected,stats = projection(base,chosen,positions)
    post = postflight(base,args.post,projected,stats,chosen) if args.post else None
    return {'ok':True,'authority':'none','mode':'post' if args.post else 'pre','post_catalog_sha':post,
            'activated':[], 'dormant_roots':1301,'crt_dispatch_stop':'0x694da1','decode_stop':'0x694bff',
            'baseline_sha':baseline[0],'baseline_catalog_sha':baseline[1],'approved_sha':args.approved_sha,
            'old_mutexes':len(old),'w35_effects':products,'rows':records,'cut':summary,'roles':roles,'switches_sha':SWITCHES,
            'projected':projected,'projected_kinds':stats['kinds'],'projected_held':{k:stats['stops'][k] for k in summary['held_before']}}


def main():
    p = argparse.ArgumentParser(description=__doc__,allow_abbrev=False)
    p.add_argument('--root',type=Path,default=Path.cwd())
    for key in ('baseline','approved'):
        p.add_argument('--'+key,type=Path,required=True)
    for key in ('baseline-sha','baseline-catalog-sha','approved-sha'):
        p.add_argument('--'+key,required=True)
    p.add_argument('--post',type=Path)
    try:
        report = audit(p.parse_args())
    except (ValueError,KeyError,IndexError,OSError,TypeError,struct.error,StopIteration) as exc:
        sys.exit('refused: '+str(exc))
    print(json.dumps(report,indent=2,sort_keys=True))


if __name__ == '__main__':
    main()
