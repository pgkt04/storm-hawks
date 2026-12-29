"""W25: literal graph, image and ledger joins only. Does not run an operation or approve a call."""
import argparse
import collections
import csv
import gzip
import hashlib
import io
import json
from pathlib import Path
import re
import struct

BASE, CTOR, A, B, STUB, IAT = 0x400000, 0x68b550, 0x68b59c, 0x68b5d2, 0x694fd8, 0x8a4690
TABLE, END = 0x8a4a48, 0x8a68d0
W18 = 'runs/sho-lifetime-913311e/'
W22 = 'runs/sho-script-owners-913311e/export/'
W23 = 'runs/sho-data-ops-913311e/'
EXE = 'Storm Hawks Sky Race/dev/game/sho.exe'
TYPED = W22 + 'indexed/sho.text.jsonl.gz'
PINS = {
    EXE: '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    W18+'approved.tsv': '94b761f5ec86df41a4bf26b8ca7be780141e554d0b74f607420091f54eceab25',
    W18+'output/NewGuard/per_site.tsv': '66137a953719ce0a35768eabbf53a756b5f352c33ee07afb342f4ebcd5b03fe2',
    W18+'output/NewWitness/witness.tsv': 'c6bee8e965997148c54956f0a576eae8b8a46bfbbd325df1338dccf74b150a1b',
    W22+'functions.tsv': '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226',
    TYPED: 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
    TYPED+'.tsv': '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665',
    TYPED+'.widths': 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f',
    TYPED+'.registers.tsv': 'f55ddf30dea0278e2e7f678ef31e6e69b61ff152bd1d186a15e299e3696ce489',
    W23+'INDEX.json': '6e05b743e675df93f16c8e36b539f827c3132e6d3956368b00ce36e1588135c8',
    W23+'generated/sites.tsv': '233f6f1b60858d03e059a2cb0ecb6939cab5bbbbe6ed282c67855d3c40f8939d',
    W23+'checks/constructors.tsv': 'feee34e698471ac98f2245678c38608aa89af24c9999eb68bf84d7cdc9896500',
    'tools/lift/whole/scale_storage.hpp': '2b1e115487618fb9220ad561060fa6364b497d502870abb3d9073b00d0814dca',
    'tools/offline/checkpoints.tsv': '9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc',
}
HEADER = 'pc\towner\tresume\ttarget\tslot\tservice\tpush\tsize\tcleanup\n'
PAIR = {pc: f'{pc:#x}\t{CTOR:#x}\t{pc+5:#x}\t{STUB:#x}\t{IAT:#x}\tallocate_new\t{push:#x}\t0x28\t{pc+5:#x}\n'
        for pc, push in [(A,0x68b595), (B,0x68b5cd)]}
BINDINGS_SHA = '41ccb9571dc430f34decbe26d463befd10a917d36fd62932f41cac44a8af9f12'
OWNER_SHA = 'f244eb4671c756ad342469ac6154e97b958d4e715c7b7afc5752bc26a60afd36'
CASES_AND_BODIES = '0491ffcef7a189d100644ad3f11aeea8c38c5082346164c68b2be16607ee472e'
BRANCH = {0x68b5a6:0x68b5cb, 0x68b5c9:0x68b5cd, 0x68b5dc:0x68b601, 0x68b5ff:0x68b603}


def need(ok, what):
    if not ok:
        raise ValueError(what)


def digest(buf):
    return hashlib.sha256(buf).hexdigest()


def check_pin(path, expected):
    with path.open('rb') as f:
        need(hashlib.file_digest(f, 'sha256').hexdigest() == expected, f'input changed: {path}')


def table(path):
    with path.open('r', encoding='ascii', newline='') as f:
        yield from csv.DictReader(f, delimiter='\t')


def historical(repo):
    def pair(name):
        return {int(x['pc'],16): x for x in table(repo/W18/name) if x['pc'] in {hex(A),hex(B)}}
    g = pair('output/NewGuard/per_site.tsv')
    w = pair('output/NewWitness/witness.tsv')
    need(not pair('approved.tsv') and g[A]['verdict']=='proved' and g[B]['verdict']=='held' and
         w[A]['decision']=='outside-proposal-scope' and w[B]['decision']=='not-proven-disjoint-from-size:894620',
         'W18 decisions or prior grant')
    for pc in PAIR:
        for row in (g[pc],w[pc]):
            need((row['owner'],row['target'],row['resume'])==(hex(CTOR),hex(STUB),hex(pc+5)), 'W18 identity')


def pe(image):
    def word(a):
        return struct.unpack_from('<I',image,a-BASE)[0]
    def raw(a,n):
        return image[a-BASE:a-BASE+n]
    def call(a):
        need(raw(a,1)==b'\xe8', f'not E8: {a:#x}')
        return a+5+struct.unpack_from('<i',image,a+1-BASE)[0]
    nt = BASE + word(BASE+60)
    opt = nt + 24
    sec = opt + int.from_bytes(raw(nt+20,2),'little')
    need(raw(nt,8)==b'PE\0\0L\x01\x05\0' and raw(opt,2)==b'\x0b\x01' and word(opt+28)==BASE,'PE32 layout')
    for off,name,rva,size,raw_size,rights in [(0,b'.text',0x1000,0x4a27f7,0x4a3000,0x60000020),
            (40,b'.rdata',0x4a4000,0x168d02,0x169000,0x40000040),
            (80,b'.data',0x60d000,0x67b24,0x47000,0xc0000040)]:
        p = sec+off
        need(raw(p,8).rstrip(b'\0')==name and (word(p+8),word(p+12),word(p+16),word(p+20),word(p+36))==
             (size,rva,raw_size,rva,rights),'data/text projection')
    d = 0xa06d44
    start = BASE+word(opt+104)
    need(start<=d and (d-start)%20==0 and d+20<=start+word(opt+108) and
         raw(BASE+word(d+12),12)==b'MSVCR80.dll\0' and word(d+16)==0x4a44c4 and word(d)==0x60730c,
         'MSVCR80 descriptor')
    skip = IAT-BASE-word(d+16)
    need(skip%4==0 and all(word(BASE+word(d)+i) for i in range(0,skip,4)) and
         word(BASE+word(d)+skip)==word(IAT)==0x60ac82 and raw(0xa0ac84,13)==b'??2@YAPAXI@Z\0' and
         raw(STUB,6)==bytes.fromhex('ff2590468a00'),'operator new import/thunk')
    need(raw(0x694d97,10)==bytes.fromhex('68d0688a0068484a8a00') and call(0x694da1)==0x69572e,
         'offline constructor table bounds')
    need(digest(raw(CTOR,206))=='4a0ee75be583584d0bfc9121f1c16794afb5858636c49fb3a02238ac73d89ae4','constructor image')
    for pc,window in [(A,'6a28c644242001e8379a000083c4043bc37423'), (B,'6a28894620e8019a000083c4043bc37423')]:
        bs = bytes.fromhex(window)
        need(call(pc)==STUB and raw(pc+12-len(bs),len(bs))==bs, 'pair raw window')
    # Start at the PE table itself, not at the W23 frontier annotations. Each
    # relation is an inseparable tuple: never accept the product of three sets.
    rows = []
    for slot in range(TABLE, END, 4):
        root = word(slot)
        if not root or raw(root,1)!=b'\xb9' or raw(root+5,1)!=b'\xe8':
            continue
        wrapper = call(root+5)
        if raw(wrapper+70,1)!=b'\xe8' or call(wrapper+70)!=CTOR:
            continue
        base = word(root+1)
        need(base%4==0 and 0xa54000<=base and base+84<=0xa74b24, 'writable virtual data tail')
        need(raw(root+10,1)==b'\x68' and call(root+15)==0x694c8c and raw(root+20,2)==b'\x59\xc3',
             'registration suffix must remain separate')
        helper = call(wrapper+54)
        early,nested = call(helper+54),call(helper+88)
        for owner,parts in [(wrapper,[(7,'64a1000000005083ec0856a18841a10033c4508d44241064a3000000008bf18974240c8d44240b508d4c240f518bce'),
                                       (59,'8d4e28c744241800000000')]),
                            (helper,[(7,'64a10000000050515657a18841a10033c4508d44241064a3000000008bf18974240c8b4424208a08880e8d7e048bcf'),
                                     (59,'89470433c08947088b5608894424188d442420506a098d4e1089542428'),
                                     (93,'b8010000008946208946248bc68b4c241064890d00000000595f5e83c410c20800')])]:
            need(raw(owner,3)==b'\x6a\xff\x68','caller prologue')
            for off,encoded in parts:
                need(raw(owner+off,len(encoded)//2).hex()==encoded, f'caller operand drift at {owner+off:#x}')
        need(call(nested+81)==0x7b2480 and nested+81!=0x622119, 'scaled service is restricted to another caller')
        rows.append((slot,wrapper,root,base,helper,early,nested))
    rows.sort(key=lambda r:r[1])
    need(len(rows)==146 and all(len({r[i] for r in rows})==146 for i in (0,1,2,3,4,6)), 'non-unique caller profile')
    need(collections.Counter(r[5] for r in rows)=={0x6bd6d0:126,0x6903b0:20},'earlier allocation families')
    need(digest(b''.join(struct.pack('<4I',*r[:4]) for r in rows))==BINDINGS_SHA,'source tuple digest')
    return rows


def roots(repo, rows):
    expected = {(slot,root,f'{root+5:#x}>{wrapper+70:#x}') for slot,wrapper,root,*_ in rows}
    found = []
    for x in table(repo/W23/'checks/constructors.tsv'):
        if x['first_site']==hex(A):
            need(x['class']=='blocked-unless-error' and x['depth']=='2' and x['first_owner']==hex(CTOR)
                 and x['earlier_never_return']=='2' and x['family']=='import:MSVCR80.dll!??2@YAPAXI@Z', 'root role')
            slot = int(x['slot_va'],16)
            need(slot==TABLE+int(x['slot_index'])*4,'slot index')
            found.append((slot,int(x['root'],16),x['call_path']))
    need(len(found)==146 and set(found)==expected,'W23 structural root set')


def spans(repo, rows):
    # End-exclusive intervals. Include the full prior helper, not just its RET.
    wanted = {CTOR:(CTOR,206), STUB:(STUB,6), 0x694da1:(0x694ce9,5), 0x7b2495:(0x7b2480,5)}
    for _,w,r,_,h,e,n in rows:
        wanted.update({r:(r,22),w:(w,75),h:(h,126),e+2:(e,5),n+81:(n,5)})
    byte_owner = {p:owner for a,(owner,n) in wanted.items() for p in range(a,a+n)}
    need(len(byte_owner)==sum(n for _,n in wanted.values()),'overlap in selected spans')
    # Verify unique ownership of every selected byte, not just instruction starts.
    seen = set()
    for x in table(repo/W22/'functions.tsv'):
        home = int(x['entry_va'],16)
        for pair in x['inclusive_ranges'].split(';'):
            a,b = (int(n,16) for n in pair.split('-'))
            for p in range(a,b+1):
                if p in byte_owner:
                    need(p not in seen and byte_owner[p]==home and x['thunk']==('1' if home==STUB else '0'),
                         f'W22 extent {p:#x}')
                    seen.add(p)
    need(seen==byte_owner.keys(),'missing ownership')
    return wanted, byte_owner


def typed(repo, selected):
    items = {}
    owner_pin = hashlib.sha256()
    bands = {x>>16 for x in selected}
    with (repo/TYPED).open('rb') as f, (repo/(TYPED+'.widths')).open('rb') as widths:
        for band in table(repo/(TYPED+'.tsv')):
            if int(band['band_va'],16)>>16 not in bands:
                continue
            f.seek(int(band['file_offset']))
            widths.seek(int(band['widths_offset']))
            side = widths.read(int(band['widths_bytes']))
            block = gzip.decompress(f.read(int(band['compressed_bytes'])))
            pos = 0
            for line in io.BytesIO(block):
                pc = int(line[1:line.index(b',')])
                count = line.count(b'["space",')
                if pc in selected:
                    need(pc not in items,'duplicate graph row')
                    width = side[pos:pos+count]
                    items[pc] = (*json.loads(line)[1:], width)
                    if CTOR<=pc<CTOR+206:
                        owner_pin.update(line)
                        owner_pin.update(width)
                pos += count
            need(pos==len(side),'sidecar framing')
    need(owner_pin.hexdigest()==OWNER_SHA,'owner graph and space widths')
    return items


# Literal operand constructors; these never consume or calculate guest values.
def r(o,n=4): return ['register',o,n]
def u(o,n=4): return ['unique',o,n]
def c(v,n=4): return ['const',v,n]
def ram(a): return ['ram',a,4]
def op(k,out,*args): return [k,out,list(args)]
def copy(dest,src): return op('COPY',dest,src)
def store(at,value): return op('STORE',None,['space','ram',0],at,value)

def e8(pc,dst):
    return (5,'CALL',[op('INT_SUB',r(16),r(16),c(4)),store(r(16),c(pc+5)),op('CALL',None,ram(dst))],b'\x08')


def mem(base,offset,src):
    addr = u(30208 if base==16 else 26112)
    arg = u(41728) if src[2]==4 else u(41216,1)
    terms = (c(offset),r(base)) if base==16 else (r(base),c(offset))
    return [op('INT_ADD',addr,*terms),copy(arg,src),store(addr,arg)]


def review_graph(items, rows, wanted):
    def exact(at,form):
        need(items[at]==form, f'operand or width at {at:#x}')
    for start,(_,length) in wanted.items():
        p = start
        while p<start+length:
            p += items[p][0]
        need(p==start+length,'partial row')
    exact(STUB,(6,'JMP',[op('BRANCHIND',None,ram(IAT))],b''))
    exact(0x694da1,e8(0x694da1,0x69572e))
    for _,w,t,base,h,early,n in rows:
        exact(t,(5,'MOV',[copy(r(4),c(base))],b''))
        for site,target in [(t+5,w),(t+15,0x694c8c),(w+54,h),(w+70,CTOR),(h+54,early),(h+88,n),
                            (early+2,STUB),(n+81,0x7b2480)]:
            exact(site,e8(site,target))
        exact(w+36,(2,'MOV',[copy(r(24),r(4))],b''))
        exact(w+38,(4,'MOV',mem(16,12,r(24)),b'\x04'))
        exact(w+59,(3,'LEA',[op('INT_ADD',u(26112),r(24),c(40)),copy(r(4),u(26112))],b''))
        exact(w+62,(8,'MOV',mem(16,24,c(0)),b'\x04'))
        exact(h+119,(1,'POP',[copy(u(541440),c(0)),op('LOAD',u(541440),['space','ram',0],r(16)),
                           op('INT_ADD',r(16),r(16),c(4)),copy(r(24),u(541440))],b'\x08'))
        exact(h+123,(3,'RET',[op('LOAD',r(644),['space','ram',0],r(16)),op('INT_ADD',r(16),r(16),c(4)),
                           op('INT_ADD',r(16),r(16),c(8)),op('RETURN',None,r(644))],b'\x08'))
    exact(0x68b560,(1,'PUSH',[copy(u(267520),r(24)),op('INT_SUB',r(16),r(16),c(4)),store(r(16),u(267520))],b'\x08'))
    exact(0x68b574,(2,'MOV',[copy(r(24),r(4))],b''))
    exact(0x68b576,(4,'MOV',mem(16,16,r(24)),b'\x04'))
    exact(0x68b585,(3,'LEA',[op('INT_ADD',u(26112),r(24),c(16)),copy(r(28),u(26112))],b''))
    exact(0x68b588,(4,'MOV',mem(16,28,r(12)),b'\x04'))
    need(items[0x68b57a][2][2]==op('INT_XOR',r(12),r(12),r(12)),'EBX definition')
    for site,push,at,length,intervening,member in [(A,0x68b595,0x68b597,5,mem(16,32,c(1,1)),24),
                                                   (B,0x68b5cd,0x68b5cf,3,mem(24,32,r(0)),28)]:
        exact(push,(2,'PUSH',[copy(u(543488),c(40)),op('INT_SUB',r(16),r(16),c(4)),store(r(16),u(543488))],b'\x08'))
        exact(at,(length,'MOV',intervening,b'\x04'))
        exact(site,e8(site,STUB))
        add,cmp = items[site+5],items[site+8]
        need(add[:2]==(3,'ADD') and add[2][2]==op('INT_ADD',r(16),r(16),c(4)) and cmp[:2]==(2,'CMP')
             and cmp[2][0]==copy(u(404736),r(12)) and cmp[2][3]==op('INT_SUB',u(405248),r(0),u(404736))
             and cmp[2][5]==op('INT_EQUAL',r(518,1),u(405248),c(0)), 'cleanup or comparison')
        exact(site+10,(2,'JZ',[op('CBRANCH',None,ram(BRANCH[site+10]),r(518,1))],b''))
        exact(site+12,(3,'MOV',mem(0,4,r(12)),b'\x04'))
        exact(site+15,(3,'MOV',mem(0,8,r(12,1)),b'\x04'))
        exact(site+18,(6,'MOV',[copy(u(41728),c(0x8ac4b8)),store(r(0),u(41728))],b'\x04'))
        exact(site+24,(3,'MOV',mem(0,12,r(member)),b'\x04'))
        for i in range(6):
            exact(site+27+3*i,(3,'MOV',mem(0,16+4*i,r(12)),b'\x04'))
        exact(site+45,(2,'JMP',[op('BRANCH',None,ram(BRANCH[site+45]))],b''))
        need(items[site+47][2][2]==op('INT_XOR',r(0),r(0),r(0)),'structural alternate definition')
    exact(0x68b603,(3,'MOV',mem(24,36,r(0)),b'\x04'))
    exact(0x68b606,(3,'MOV',mem(24,40,r(12)),b'\x04'))
    normal = sorted(p for p in items if A+5<=p<B and p!=0x68b5cb)
    alternate = [A+5,A+8,A+10,0x68b5cb,0x68b5cd,0x68b5cf]
    need(len(normal)==16 and len(set(alternate)&items.keys())==6,'two structural intervals')
    return normal,alternate


def review_sites(path, items, selected, rows):
    edges = dict(BRANCH)
    for _,w,root,*_ in rows:
        edges.update({root+5:w,w+70:CTOR})
    restricted = {a for a,k in selected.items() if k==CTOR}
    for _,w,t,_,h,*_ in rows:
        restricted.update(range(w,w+75))
        restricted.update(range(t,t+10))
        restricted.update(range(h+1,h+126))
    incoming = {}
    seen = set()
    with path.open('rb') as f:
        need(next(f).rstrip()==b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason','ledger header')
        last_end = 0
        for line in f:
            va,size,ops,home,name,kind,dest,why = line.rstrip(b'\r\n').split(b'\t')
            pc = int(va,16)
            length = int(size)
            need(pc>=last_end and 0<length<=15, 'unordered, invalid or overlapping ledger row')
            last_end = pc+length
            target = int(dest,16) if dest else None
            if target in restricted:
                need(pc not in incoming,'duplicate target')
                incoming[pc] = target
            if pc not in selected:
                continue
            need(pc in items and pc not in seen, f'unexpected start {pc:#x}')
            seen.add(pc)
            n,mn,graph,_ = items[pc]
            need((length,int(ops),int(home,16),name.decode())==(n,len(graph),selected[pc],mn),f'site identity {pc:#x}')
            if pc in PAIR:
                expected = (b'stop',STUB,b'call-thunk')
            elif pc==STUB:
                expected = (b'stop',None,b'indirect-or-local-branch')
            elif pc==0x694da1:
                expected = (b'stop',0x69572e,b'offline:crt.constructor_dispatch')
            elif pc in (0x7b2495,0x6bd6d2,0x6903b2):
                expected = (b'service',STUB,b'')
            elif pc in BRANCH:
                expected = (b'branch',BRANCH[pc],b'')
            elif mn=='CALL':
                expected = (b'call',graph[-1][-1][0][1],b'')
            else:
                expected = (b'ret' if mn=='RET' else b'native',None,b'')
            need((kind,target,why)==expected, f'ledger role {pc:#x}: {(kind,target,why)!r}')
    need(seen==items.keys() and incoming==edges,'ledger coverage or unexpected direct entry')


def retirement_text(generated, normal, alternate):
    # Independently seal BOTH branch arms and all literal kernel definitions.
    # No evaluating operations, compiling bodies or inferring a guest path.
    band = (generated/'bands/00680000.cpp').read_bytes()
    start, end = b'case 0x68b5a1:', b'case 0x68b5d2:'
    need(band.count(start)==1 and band.count(end)==1,'ambiguous interval labels')
    interval = band[band.index(start):band.index(end)]
    expected = sorted(set(normal)|set(alternate))
    need([int(a,16) for a in re.findall(rb'^case (0x[0-9a-f]+):',interval,re.M)]==expected,'interval cases')
    calls = re.findall(rb'(op_\w+)\(m,(0x68b5[0-9a-f]{2})',interval)
    need([int(a,16) for _,a in calls]==expected,'retired row identities')
    pin = hashlib.sha256(interval)
    for tag in sorted({k for k,_ in calls}):
        need(re.fullmatch(rb'op_[A-Z]+_[0-9a-f]{16}',tag),'unrecognized kernel')
        src = (generated/'operations'/(tag[-16:-15].decode()+'.cpp')).read_bytes()
        bodies = re.findall(rb'^(?:void|bool) '+tag+rb'\(Client& .*?\n\}\n',src,re.M|re.S)
        need(len(bodies)==1 and bodies[0].count(b's.retire();')==1 and
             b'.call(' not in bodies[0] and b'.ret(' not in bodies[0], 'non-unit retirement')
        pin.update(bodies[0])
    need(pin.hexdigest()==CASES_AND_BODIES,'publication, branch or kernel drift')


def sources(rows):
    text = ['#pragma once','','#include "integer/machine.hpp"','','namespace whole::ctor_pair::detail {',
            '// PE initializer literals bound to both enclosing owners. No dispatch entries.',
            'struct Source { pcode::u32 wrapper, root, base; };','inline constexpr Source sources[] = {']
    text.extend(f'    {{{w:#x}, {t:#x}, {base:#x}}},' for _,w,t,base,*_ in rows)
    text.extend(['};','} // namespace whole::ctor_pair::detail',''])
    return '\n'.join(text).encode('ascii')


def approved(data):
    lines = data.decode('ascii').splitlines(keepends=True)
    need(lines and lines[0]==HEADER,'approval header')
    last = 0
    seen = set()
    for line in lines[1:]:
        pc = int(line.split('\t',1)[0],16)
        need(pc>last,'unordered approval rows')
        last = pc
        if pc in PAIR:
            need(line==PAIR[pc],'approval field mismatch')
            seen.add(pc)
    need(B not in seen or A in seen, 'second without producer')
    return [hex(x) for x in sorted(seen)]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--repo',type=Path,default=Path.cwd())
    parser.add_argument('--baseline',type=Path)
    parser.add_argument('--baseline-sha')
    parser.add_argument('--approved',type=Path)
    parser.add_argument('--approved-sha')
    parser.add_argument('--emit-dir',type=Path,help='write proposed.tsv, ctor_sources.hpp and evidence.json')
    parser.add_argument('--check-sources',type=Path,help='require exact source tuple header')
    parser.add_argument('--proposal',type=Path,help='require exact conditional second row')
    parser.add_argument('--postflight',type=Path,help='also compare post-generation inter-call cases and bodies')
    args = parser.parse_args()
    need(bool(args.baseline)==bool(args.baseline_sha) and bool(args.approved)==bool(args.approved_sha),'digest required')
    repo = args.repo
    for rel,pin in PINS.items():
        check_pin(repo/rel,pin)
    historical(repo)
    rows = pe((repo/EXE).read_bytes())
    roots(repo,rows)
    wanted,selected = spans(repo,rows)
    items = typed(repo,selected)
    normal,alternate = review_graph(items,rows,wanted)
    review_sites(repo/W23/'generated/sites.tsv',items,selected,rows)
    retirement_text(repo/W23/'generated',normal,alternate)
    if args.baseline:
        path = args.baseline/'sites.tsv'
        check_pin(path,args.baseline_sha)
        review_sites(path,items,selected,rows)
        retirement_text(args.baseline,normal,alternate)
    if args.postflight:
        retirement_text(args.postflight,normal,alternate)
    proposal = (HEADER+PAIR[B]).encode('ascii')
    header = sources(rows)
    if args.check_sources:
        need(args.check_sources.read_bytes()==header,'source profile drift')
    if args.proposal:
        need(args.proposal.read_bytes()==proposal,'proposal drift')
    subset = None
    if args.approved:
        data = args.approved.read_bytes()
        need(digest(data)==args.approved_sha,'approval pin')
        subset = approved(data)
    evidence = {'pins':PINS,'successor_sites_sha':args.baseline_sha,'approved_sha':args.approved_sha,'selected_pair':subset,
                'proposal_sha':digest(proposal),'sources_sha':digest(header),'binding_tuple_sha':BINDINGS_SHA,
                'cases_and_bodies_sha':CASES_AND_BODIES,'postflight_interval_checked':args.postflight is not None,
                'owner_jsonl_interleaved_widths_sha':OWNER_SHA,'profile_count':len(rows),'graph_rows':len(items),
                'checked_bytes':len(selected),'data_base_bounds':[hex(fn(x[3] for x in rows)) for fn in (min,max)],
                'retired_distance_rows':[hex(x) for x in normal],'structural_other_rows':[hex(x) for x in alternate],
                'held':['694da1 offline constructor dispatch','7b2495: 146 earlier scaled callers differ from 622119',
                        'no traversal, normal return, exception, registration or object lifetime proved',
                        'second prohibited as generic literal; requires first plus dedicated receipt and live guard']}
    if args.emit_dir:
        args.emit_dir.mkdir(exist_ok=True,parents=True)
        (args.emit_dir/'ctor_sources.hpp').write_bytes(header)
        (args.emit_dir/'proposed.tsv').write_bytes(proposal)
        (args.emit_dir/'evidence.json').write_bytes((json.dumps(evidence,sort_keys=True,indent=2)+'\n').encode('ascii'))
    print(json.dumps({k:v for k,v in evidence.items() if k!='pins'},sort_keys=True))


if __name__=='__main__':
    main()
