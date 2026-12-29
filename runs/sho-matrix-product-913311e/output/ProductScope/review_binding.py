"""Independent comparison of ProductLink's sealed predecessor projections only.
No verifier import, DLL/module load, image execution, or inference of eligibility.
"""
import argparse
from collections import Counter
import csv
from hashlib import sha256
import io
import json
from pathlib import Path
import re
import struct
import sys


VERSIONS = {32: ('runs/sho-matrix-data-913311e', '1651672dd6aa5d735de275d0900966b0a98c78905a781c296c2f6882888bc4fd'),
            34: ('runs/sho-switch-data-913311e', '66d81cd0a00f2823e88df9552811933fd468d2cafb93f09ceb14846007a11ab0')}
# Two peer diagnostic controls and the three independently isolated local witnesses.
# Literal pre-E8 instruction bytes; no state or data-flow emulator.
LITERALS = {
    0x434c23: ('8d842484010000 50 8d8c24a8000000 51 8bd0 52', (0x190,0xb0,0x190)),
    0x51fab7: ('8d8424d0000000 50 8d4c2454 51 8d942498000000 52', (0x9c,0x5c,0xdc)),
    0x50cd7f: ('8d842494000000 f3a5 50 8d4c2458 51 8bd1 52', (0x60,0x60,0xa0)),
    0x50cd94: ('8d842414010000 50 8d4c2458 51 8bd1 52', (0x60,0x60,0x120)),
    0x5693a1: ('8d942484000000 52 8d442448 50 8bc8 51', (0x50,0x50,0x90)),
}


def require(ok, reason):
    if not ok:
        raise ValueError(reason)


def sha(b): return sha256(b).hexdigest()


def pin(path, digest):
    b = path.read_bytes()
    require(sha(b) == digest, 'pin: '+str(path))
    return b


def rows(b): return csv.DictReader(io.StringIO(b.decode('ascii')), delimiter='\t')
def h(x): return int(x,16)
def signed(b,i): return struct.unpack_from('<i',b,i)[0]


class Host:
    def __init__(self, data, symbols):
        self.raw=data
        pe=struct.unpack_from('<I',data,60)[0]
        require(struct.unpack_from('<4sH',data,pe)==(b'PE\0\0',0x8664) and data[pe+24:pe+26]==b'\x0b\x02','offline PE identity')
        self.s={}
        for i in range(struct.unpack_from('<H',data,pe+6)[0]):
            name,size,rva,span,pos=struct.unpack_from('<8sIIII',data,pe+264+i*40)
            self.s[name.rstrip(b'\0')]=(rva,pos,min(size,span))
        self.symbols={}
        for m in re.finditer(rb'(?m)^([0-9a-f]{8})\s+00000000\s+0\s+(?:pcode::integer::Transfer )?whole::(fn_\w+|stop|local_call|edges|matrix_detail::rules|table_branch<[^>]+>[^\r\n]*)(?:\(|\r?$)',symbols):
            name=m[2].decode('ascii'); addr=h(m[1])
            require(self.symbols.setdefault(name,addr)==addr,'multiple addresses of '+name)

    def offset(self, rva, length=1, name=b'.text'):
        start,pos,size=self.s[name]
        require(start<=rva and rva+length<=start+size,'unbacked PE data')
        return pos+(rva-start)

    def read(self, rva, length, name=b'.text'):
        i=self.offset(rva,length,name)
        return self.raw[i:i+length]

    def check_stop_arms(self, population):
        # Independently discover all physical refusals, not just the peer's list.
        start,pos,size=self.s[b'.text']; hits={}
        pattern=re.compile(rb'\xb9(.{4})\x48\x8d\x15(.{4})\x4c\x8d\x05(.{4})\xe8(.{4})',re.S)
        for m in pattern.finditer(self.raw,pos,pos+size):
            pc=int.from_bytes(m[1],'little')
            if pc not in population: continue
            a=start+m.start()-pos
            words=(b'JMP\0',b'indirect-or-local-branch\0') if pc in (0x696cac,0x696cd6) else (b'CALL\0',b'call-thunk\0')
            for rel,offset,text in zip((12,19),(2,3),words):
                require(self.read(a+rel+signed(m[offset],0),len(text),b'.rdata')==text,'stop literal mismatch')
            require(pc not in hits and a+24+signed(m[4],0)==self.symbols['stop'],'wrong refusal target or duplicate')
            hits[pc]=a+19
        require(hits.keys()==population,'missing host refusals')
        return hits

    def check_dispatch(self, symbol, pc, address, ordinal):
        # Resolve the literal dense PC selector table from the owner's PE symbol.
        start=self.symbols[symbol]; code=self.read(start,88)
        key=code.index(b'\x05'+struct.pack('<i',-int(symbol[3:],16))+b'\x89\xc1')
        jump=code.index(bytes.fromhex('48630c884801c8ffe0'),key)
        require(code[jump-7:jump-4]==b'\x48\x8d\x05','PC table reference')
        table=start+jump+signed(code,jump-4)
        keybase=int(symbol[3:],16)
        addr=lambda p: table+signed(self.read(table+4*(p-keybase),4,b'.rdata'),0)
        entry=addr(pc); end=addr(pc+5)
        require(end==address+5 and self.read(address,1)==b'\xe8','native resume not separate case')
        if ordinal is not None:
            prefix=b'\xba'+struct.pack('<I',pc)+b'\x41\xb8'+struct.pack('<I',ordinal)
            require(self.read(address-len(prefix),len(prefix))==prefix and address-entry in (16,19) and
                    end+signed(self.read(address+1,4),0)==self.symbols['local_call'],'prior active matrix arm')
        else:
            require(address==entry+19,'stop not selected directly')
        return dict(block=symbol,owner=hex(keybase),native_case_rva=hex(entry),call_rva=hex(address),resume_rva=hex(end),pc_table_rva=hex(table))

    def switch(self, row):
        arms=list(map(h,row['targets'].split(',')))
        prefix='table_branch<'+', '.join(str(x)+'u' for x in arms)+'>'
        pair={name.endswith('::targets'):a for name,a in self.symbols.items() if name.startswith(prefix)}
        words=struct.pack('<5I',*arms)
        require(self.read(pair[True],20,b'.rdata')==words,'ordered switch targets')
        pc,owner=map(h,(row['pc'],row['owner'])); symbol=f'fn_{owner:08x}'; start=self.symbols[symbol]
        text=self.read(start,0x4000)
        lit=b'\xba'+struct.pack('<I',pc)+b'\x41\xb8'+struct.pack('<I',owner)+b'\x45\x31\xc9\xe8'
        require(text.count(lit)==1,'switch collar')
        a=start+text.index(lit)+len(lit)-1
        require(a+5+signed(self.read(a+1,4),0)==pair[False],'switch destination')
        return dict(block=symbol,owner=hex(owner),reg='0x0',words=5,targets_rva=hex(pair[True]),targets_sha256=sha(words),specialization_rva=hex(pair[False]),call_rva=hex(a))


def project(g, names, selected, client, population):
    table=bytearray(); placements=[]; homes=Counter(); texts={}; new=[]
    ledger=g('sites.tsv'); services=g('services.tsv').splitlines(keepends=True)
    for r in rows(selected):
        pc,owner,resume,target,slot=map(h,(r[k] for k in ('pc','owner','resume','target','slot')))
        require(pc in population and (resume,target,slot,r['service'])==(pc+5,0x696cac,0x8a495c,'matrix_product'),'literal E8 identity')
        signature,expected=LITERALS[pc]; code=bytes.fromhex(signature); start=pc-0x400000
        require(client[start-len(code):start+5]==code+b'\xe8'+struct.pack('<i',target-resume),'guest producer bytes')
        ds=[r[k] for k in ('out_delta','left_delta','right_delta')]
        require(tuple(map(h,ds))==expected,'diagnostic deltas')
        ordinal=names.index('matrix_product'); table.extend(struct.pack('<5I',pc,ordinal,*expected)); homes[owner]+=1
        placements.append(dict(pc=hex(pc),service='matrix_product',ordinal=ordinal,width=5,deltas=ds))
        lead=f'\n{pc:#x}\t5\t3\t{owner:#x}\tCALL\t'.encode()
        old=lead+b'stop\t0x696cac\tcall-thunk\n'; require(ledger.count(old)==1,'stopped predecessor')
        ledger=ledger.replace(old,lead+b'service\t0x696cac\t\n')
        new.append(f'{pc:#x}\tmatrix_product\td3dx9_36.dll!D3DXMatrixMultiply\n'.encode())
        band=f'bands/{pc&~65535:08x}.cpp'
        if band not in texts: texts[band]=g(band)
        before=f'case {pc:#x}:\n// guest {pc:#x} size=5 ops=3 kind='.encode()
        pattern=re.escape(before)+rb'stop\nreturn stop\([^\n]+\n'
        texts[band],count=re.subn(pattern,before+f'service\nlocal_call(m,{pc:#x},Service::matrix_product);\n'.encode(),texts[band])
        require(count==1,'missing guest case')
    funcs=g('functions.tsv').splitlines(keepends=True); prog=json.loads(g('program.json'))
    for i,line in enumerate(funcs[1:],1):
        owner=h(line[:8]); n=homes.get(owner,0)
        if not n: continue
        body,_,value=line.rpartition(b'\t'); left=int(value)-n; require(left>=0,'no predecessor hold')
        if not left: prog['functions_with_stops']-=1
        funcs[i]=body+b'\t'+str(left).encode()+b'\n'
    n=len(new); prog['local_effects']+=n; prog['kinds']['service']+=n; prog['kinds']['stop']-=n; prog['stops']['call-thunk']-=n
    texts.update({'sites.tsv':ledger,'services.tsv':services[0]+b''.join(sorted(services[1:]+new)),
                  'functions.tsv':b''.join(funcs),'program.json':(json.dumps(prog,indent=2)+'\n').encode('ascii')})
    return {k:sha(v) for k,v in texts.items()},sha(table),placements


def verify(args, version, peer_file, digest):
    root=args.root; name,seal=VERSIONS[version]; base=root/name
    idx=json.loads(pin(base/'INDEX.json',seal)); integrity=idx['integrity']
    meta=json.loads(pin(base/'generated/generated.json',integrity['generated/generated.json']))
    def g(k): return pin(base/'generated'/k,meta['files'][k])
    data=pin(base/'build/skyrace-offline.exe',idx['link']['sha256']); symbols=pin(base/'build/skyrace-offline.map',integrity['build/skyrace-offline.map'])
    image=Host(data,symbols); peer=json.loads(pin(peer_file,digest)); b=peer['baseline']
    require((peer['authorized'],peer['mode'],peer['approved_sha'],peer['baseline_sites'],peer['baseline_catalog'],b['pe_sha256'],b['map_sha256'])==
            (False,'preflight',args.approved_sha,meta['files']['sites.tsv'],integrity['generated/generated.json'],sha(data),sha(symbols)),'peer projection scope')
    client=pin(root/'Storm Hawks Sky Race/dev/game/sho.exe',meta['inputs']['client'])
    selected=pin(args.review_only,args.approved_sha)
    header='tools/lift/whole/service.hpp'; src=pin(base/'source'/header,idx['source_snapshot'][header])
    names=[s.strip() for s in src.decode().split('enum class Service {')[1].split('};')[0].split(',')]
    require(len(names)==46,'old enum count')
    ledger=g('sites.tsv')
    population={h(m[1]) for m in re.finditer(rb'(?m)^(0x\w+)\t5\t3\t\w*\tCALL\tstop\t0x696c(?:ac|d6)\tcall-thunk$',ledger)}
    require(len(population)==293,'listed E8 population')
    stops=image.check_stop_arms(population|{0x696cac,0x696cd6})
    projected,rule_hash,placements=project(g,names+['matrix_product','normal_product'],selected,client,population)
    require((peer['product_table_sha256'],peer['placements'])==(rule_hash,placements),'peer rule projection')
    require(projected==peer['projected'],'peer generated projection differs: '+str({k:v for k,v in projected.items() if peer['projected'].get(k)!=v}))
    n=len(placements); count=59304 if version==32 else 59302
    require((b['services'],b['stops'],peer['services'],peer['stops'])==(1961,count,1961+n,count-n),'effect or stop counts')
    blocks={}; edges=bytearray()
    for line in g('program.cpp').splitlines():
        if not line.startswith(b'{0x'): continue
        p,t,z,*fields=line[1:-2].split(b','); a,y,q=map(h,(p,t,z))
        if len(fields)==1:
            blocks[a]=(y,q,fields[0][1:].decode('ascii')); continue
        words=[0,0,0,0] if not fields else [{b'FrameAction::open':1,b'FrameAction::close':2}[fields[0]],int(fields[1]),h(fields[2]),h(fields[3])]
        edges.extend(struct.pack('<7Q',a,y,q,*words))
    require((len(blocks),len(edges)//56,sha(edges))==(b['blocks'],b['edges'],b['edges_sha256']) and image.read(image.symbols['edges'],len(edges),b'.rdata')==edges,'peer dispatch topology')
    service={h(r['va']):names.index(r['service']) for r in rows(g('services.tsv'))}
    widths={h(m[1]):int(m[2]) for m in re.finditer(rb'(?m)^(0x\w+)\t(\d+)\t\d+\t\w*\tCALL\tservice\t',ledger)}
    require(widths.keys()==service.keys() and sha(b''.join(struct.pack('<III',pc,i,widths[pc]) for pc,i in sorted(service.items())))==b['pc_ordinal_width_sha256'],'peer complete width projection')
    matrix={h(r['pc']):(h(r['out_delta']),h(r['in_delta'])) for r in rows(pin(root/VERSIONS[32][0]/'deltas.tsv','2370cf743967fdbe41f9054cf240d0d6c1717302c638fb3bb8472f42fb727860'))}
    text=image.s[b'.text']; addr=image.symbols['matrix_detail::rules']; old=bytearray(); arms={}
    track=sorted(set(matrix)|{h(r['pc']) for r in placements})
    for pc in track:
        i=None
        if pc in matrix:
            i=service[pc]; old.extend(struct.pack('<4I',pc,i,*matrix[pc]))
            pattern=b'\xba'+struct.pack('<I',pc)+b'\x41\xb8'+struct.pack('<I',i)+b'\xe8'
            loc=data.index(pattern,text[1],text[1]+text[2]); call=text[0]+loc-text[1]+len(pattern)-1
        else: call=stops[pc]
        first=max(x for x in blocks if x<=pc); limit,owner,sym=blocks[first]
        require(first==owner and pc+5<limit,'diagnostic PC in split block')
        arms[hex(pc)]=image.check_dispatch(sym,pc,call,i)
    require(image.read(addr,len(old),b'.rdata')==old and b['controls']['matrix']==dict(bytes=len(old),rva=hex(addr),sha256=sha(old)),'old matrix guard table')
    require(arms==b['native_arms'] and {k:v['call_rva'] for k,v in arms.items()}==b['selected'],'peer native arm coordinates')
    switches={}
    if version==34:
        switches={r['pc']:image.switch(r) for r in rows(g('switches.tsv'))}
        require(switches==b['switch']['calls'] and h(b['switch']['edges_rva'])==image.symbols['edges'],'peer W34 physical arm or edges')
    return dict(version=version,authorized=False,peer_sha256=digest,pe_sha256=sha(data),map_sha256=sha(symbols),
                generated=projected,rule_sha256=rule_hash,placements=placements,edges_sha256=sha(edges),
                physical_stops={hex(k):hex(v) for k,v in sorted(stops.items())},active=arms,switches=switches,
                old_matrix_sha256=sha(old),old_widths_sha256=b['pc_ordinal_width_sha256'])


if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__,allow_abbrev=False)
    p.add_argument('--root',type=Path,default=Path('.')); p.add_argument('--review-only',type=Path,required=True); p.add_argument('--approved-sha',required=True)
    for v in (32,34):
        p.add_argument(f'--peer{v}',type=Path,required=True); p.add_argument(f'--peer{v}-sha',required=True)
    a=p.parse_args()
    try:
        result=[verify(a,v,getattr(a,f'peer{v}'),getattr(a,f'peer{v}_sha')) for v in (32,34)]
        print(json.dumps(result,indent=2,sort_keys=True))
    except (OSError,KeyError,ValueError,struct.error) as e: sys.exit('REFUSED: '+str(e))
