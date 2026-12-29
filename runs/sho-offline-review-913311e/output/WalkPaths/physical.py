"""WalkPaths W49: static label provenance only. No source imports, execution or operand evaluation."""
import csv, hashlib, io, json, re
from collections import Counter
from pathlib import Path

I45='219b71f683477d79fdd43855454ad93cfbcf51dccaffc56c9745d8e2c2664c1b'
H48='d8b3076b0a0e2a749b78ed83f044cf99d8df463af1d5ccd2dc1118b35e4c71ed'
G45='ce5f5b0ce3ccc0e6afb40fa2515c1b25dec194f6c65b27e3144f2a42da5dcc01'
FIELDS='va size ops owner mnemonic kind target reason'.split()

def require(test, note):
    if not test:
        raise ValueError(note)

def digest(raw):
    return hashlib.sha256(raw).hexdigest()

def checked(path, sha):
    raw=path.read_bytes()
    require(digest(raw)==sha,path)
    return raw

def rows(raw):
    return csv.DictReader(io.StringIO(raw.decode('utf-8-sig')),delimiter='\t')

def canonical(obj):
    return (json.dumps(obj,sort_keys=True,separators=(',',':'))+'\n').encode('ascii')

OP=re.compile(r'(op_\w+_[0-9a-f]{16})\(m,(0x[0-9a-f]+)((?:,0x[0-9a-f]+u(?:ll)?)*)\)')
SPECIAL={'CMPSB.REPE':'compare_string_byte','MOVSB.REP':'move_string<1>',
         'MOVSD.REP':'move_string<4>','STOSD.REP':'store_string<4>','STOSW.REP':'store_string<2>'}

def statement(fields,following,line,definitions,services,tables,functions):
    va,size,ops,owner,mn,kind,target,reason=fields
    owner=owner or '0x0'
    if kind in ('native','branch'):
        if kind=='branch':
            dispatch=target if mn=='JMP' and target in functions else owner
            head=f'return branch({dispatch},{target},{following},'
            require(line.startswith(head) and line.endswith(');'),(va,line))
            token=line[len(head):-2]
        else:
            require(line.endswith(';'),va)
            token=line[:-1]
        if mn in SPECIAL:
            require(kind=='branch' and target==va and token==f'{SPECIAL[mn]}(m,{va})',va)
            return SPECIAL[mn]
        match=OP.fullmatch(token)
        require(match,(va,token))
        symbol,addr,args=match.groups()
        require(addr==va and symbol[:-17]=='op_'+mn.replace('.','_') and
                definitions.get(symbol)==(kind=='branch',args.count(',')),(va,symbol,mn))
        return symbol
    if kind in ('call','initializer'):
        op='call' if kind=='call' else 'initialize_c'
        good=line==f'return {op}(m,{owner},{va},{target},{following});'
    elif kind=='ret':
        good=re.fullmatch(rf'return ret\(m,{va},{size},[0-9]+\);',line)
    elif kind=='service':
        good=line==f'local_call(m,{va},Service::{services[va]});'
    elif kind=='data':
        cell='command' if va=='0x694de2' else 'npos'
        good=line==f'load_{cell}_cell(m,{va});'
    elif kind in ('bind','invoke'):
        good=line.startswith(f'text_calls::{kind}(m,{owner},{va},text_calls::')
    elif kind=='stop':
        good=line.startswith(f'return stop({va},"{mn}","{reason}");')
    elif kind=='switch':
        table=tables[va]
        good=line==f"return table_branch<{table['targets']}>(m,{va},{owner},{table['reg']});"
    else:
        raise ValueError(kind)
    require(good,(fields,line[:150]))
    return None

def physical(read,files,generated,sites,roots,tables,wanted):
    # All files used for label/statement identity are independently sealed against W48 and W45.
    def source(rel):
        require(files[rel]==generated[rel[10:]],rel)
        return read(rel)
    for header,names in [('string_step',('move_string','store_string')),('repe_cmpsb',('compare_string_byte',))]:
        body=read(f'tools/lift/whole/{header}.hpp')
        for name in names:
            require(body.count(f'bool {name}(pcode::integer::Machine& m, pcode::u32 pc) {{'.encode())==1,name)
    receipt=hashlib.sha256(); touched=Counter(); symbols=set(); ownerless=0
    services={row['va']:row['service'] for row in rows(read('review/services.tsv'))}
    program=source('generated/program.cpp')
    functions={hex(int(v,16)) for v in re.findall(rb'&fn_(\w+)\}',program)}
    spans=iter(re.findall(rb'^\{(0x\w+),(0x\w+),(0x\w+),&(\w+)\},$',program,re.M))
    byfile={}
    for r in rows(read('review/kernels.tsv')):
        if r['domain']=='active':
            byfile.setdefault(r['path'],[]).append(r)
    signatures={}
    for file,refs in byfile.items():
        lines=source(file).decode().splitlines()
        starts={i for i,l in enumerate(lines,1) if l.startswith(('bool op_','void op_'))}
        for ref in refs:
            sym=ref['symbol']; start=int(ref['line']); end=int(ref['end'])
            starts.remove(start)
            sig=lines[start-1]
            require(sym not in signatures and sig.startswith(('bool '+sym+'(','void '+sym+'('))
                    and sig.endswith(' {') and lines[end-1]=='}',(file,start,sym))
            signatures[sym]=sig[:-2]+';'
        require(not starts,file)
    remaining=set(signatures)
    kinds=Counter(); nspan=nops=nstring=0
    raw=io.BytesIO(sites)
    require(raw.readline().decode().split()==FIELDS,'columns')
    cursor=end=0; entries=set(); checked_roots=set()
    for band in sorted(f for f in files if f.startswith('generated/bands/')):
        code=source(band).decode().splitlines()
        records=read('review/bands/'+Path(band).stem+'.tsv').splitlines()
        require(records[0].decode().split()==FIELDS+['line'],band)
        defs={}
        cases=iter(i for i,l in enumerate(code,1) if l.startswith('case '))
        for decl in code:
            if decl.startswith(('bool op_','void op_')):
                sym=decl.split('(',1)[0].split()[1]
                require(signatures[sym]==decl and sym not in defs,sym)
                defs[sym]=(decl.startswith('bool'),decl.count('Word p'))
        used=set()
        for row in records[1:]:
            rawrow,num=row.rsplit(b'\t',1)
            require(raw.readline()==rawrow+b'\n',row)
            fields=rawrow.decode().split('\t'); va,size,ops,owner,mn,kind,target,reason=fields
            pc=int(va,16); n=int(num); kinds[kind]+=1
            require(n==next(cases) and code[n-1]==f'case {va}:' and
                    code[n]==f'// guest {va} size={size} ops={ops} kind={kind}',(band,n,va))
            if cursor==end:
                lo,hi,auth,label=next(spans); nspan+=1
                cursor=int(lo,16); end=int(hi,16); origin=auth.decode(); label=label.decode()
                require(code[n-3]==f'Transfer {label}([[maybe_unused]] Client& m,u32 pc) {{' and
                        code[n-2]=='switch(pc) {' and cursor==pc and label.endswith(f'_{pc:08x}'),(band,n,label))
                if label.startswith('fn_'):
                    require(owner==va,va); entries.add(va)
            require(pc==cursor and (owner or '0x0')==origin and pc<end,(va,origin,hex(cursor)))
            cursor=pc+int(size)
            require(cursor<=end,va)
            if va in roots:
                require(roots[va]==n and va in entries,va); checked_roots.add(va)
            sym=statement(fields,hex(cursor),code[n+1],defs,services,tables,functions)
            ownerless+=not owner
            if pc in wanted:
                wanted.remove(pc); touched[kind]+=1
                if sym: symbols.add(sym)
                receipt.update((band[10:-4]+':'+str(n)+'\n'+'\n'.join(code[n-1:n+2])+'\n').encode())
            if sym and not sym.startswith('op_'): nstring+=1
            elif sym:
                used.add(sym); nops+=1
        require(next(cases,None) is None and used==defs.keys(),(band,len(used),len(defs)))
        remaining.difference_update(used)
    require(not wanted and not remaining and not raw.read(1) and next(spans,None) is None and cursor==end
            and entries==functions and checked_roots==roots.keys(),'incomplete case coverage')
    return dict(kinds=kinds,spans=nspan,functions=len(entries),operations=len(signatures),
                operation_calls=nops,special_strings=nstring,ownerless=ownerless,cases=sum(kinds.values()),
                lookup_kinds=touched,lookup_symbols=len(symbols),receipt=receipt.hexdigest()),entries
