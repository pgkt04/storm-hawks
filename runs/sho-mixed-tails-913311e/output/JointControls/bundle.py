"""Check unlinked source and manifest as text; never compile or evaluate either."""
from collections import defaultdict
from itertools import groupby
from model import *

BAND='#include "repe_cmpsb.hpp"\n#include "string_step.hpp"\n#include "service.hpp"\n#include "text_calls.hpp"\nnamespace whole {\n'
DEFAULT='default: return stop(pc,"dispatch","unaligned instruction");\n}\n}\n'
SIG=re.compile(r'^(void|bool) (op_([A-Z0-9_]+)_([0-9a-f]{16}))\(Client& m,u32 pc((?:,Word p[0-9]+)*)\) \{\n',re.M)
OP=re.compile(r'(op_([A-Z0-9_]+)_[0-9a-f]{16})\(m,(0x[0-9a-f]+)((?:,0x[0-9a-f]+u(?:ll)?)*)\)')
ALLOWED=set('''add bit_and bit_or bit_xor bool_and bool_negate bool_or carry carry_reg equal if less mul not_equal popcount s.flag s.invalidate s.keep_unknown s.load s.prior_flag s.put s.reg s.retire s.set_flag s.store sborrow scarry shr sless sub u32 zext'''.split())

def layout_key(body):
    # All helper calls, operator spellings, parameter positions in the expression, widths and
    # transfer forms stay as in a signed ordinary W42 function; only slot names vary here.
    return re.sub(r'(?<=s\.reg\()\d+|(?<=s\.put\()\d+|(?<=Step s\(m,pc,)\d+|(?<=\bp)\d+','@',body)

def splitdef(source,m):
    end=source.index('\n}\n',m.end())+3; return source[m.end():end],source[m.start():end]

def witnesses(gen,cat,forms):
    known={}; templates=set(); prologue=None
    for path,pin in cat['files'].items():
        if not path.startswith('operations/'): continue
        s=read(gen/path,pin).decode('ascii'); cur=s[:s.index('namespace whole {\n')+len('namespace whole {\n')]
        need(not prologue or prologue==cur,'changed outer kernel grammar');prologue=cur
        for m in SIG.finditer(s):
            if m[3] not in forms:continue
            body,complete=splitdef(s,m); step=re.match(r'    Step s\(m,pc,(\d+)\);\n',body)
            if not step:continue
            calls=set(re.findall(r'([.a-zA-Z_0-9:]+)(?:<[^;()\n]*>)?\(',body[step.end():]))
            if not calls<=ALLOWED:continue
            known[m[2]]=complete; templates.add((m[1],m[3],layout_key(body)))
    need(prologue and known,'missing signed operation corpus');return prologue,known,templates

def defs(s,known,templates):
    d={}; new={}
    for m in SIG.finditer(s):
        body,complete=splitdef(s,m); name=m[2];need(name not in d,'duplicate operation definition'); argc=m[5].count(',');need(m[5]==''.join(f',Word p{i}' for i in range(argc)),'noncanonical parameter names')
        step=re.match(r'    Step s\(m,pc,(\d+)\);\n',body);need(step,'nonordinary Step');size=int(step[1]); declared=m[0][:-3]+';\n'
        if known.get(name)!=complete:
            need(name not in known and (m[1],m[3],layout_key(body)) in templates,'no signed authority-neutral body template')
            payload=body[step.end()+4:-3];need(sha(f'{size}:Step:{payload}'.encode('ascii'))[:16]==m[4],'operation content ID mismatch');new[name]=sha(complete.encode('ascii'))
        d[name]=(declared,argc,size,complete,m[1],m[3]);
    return d,new

def statement(r,site,line,definitions):
    pc=hex(r.pc);end=hex(r.pc+r.size);kind,dst,why=site[5:]
    if kind=='stop':
        expected=f'return stop({pc},{json.dumps(r.m)},{json.dumps(why)}); // '+json.dumps(r.ops,separators=(',',':'))
        need(line==expected,'different stop or signed diagnostic at '+pc);return None
    if kind=='ret': need(line==f'return ret(m,{pc},{r.size},0);','changed return '+pc);return None
    if kind=='branch':
        prefix=f'return branch(0x0,{dst},{end},'; need(line.startswith(prefix) and line.endswith(');'),'different branch cut '+pc); expr=line[len(prefix):-2];result='bool'
    else:
        need(kind=='native' and line.endswith(';'),'nonordinary transfer '+pc);expr=line[:-1];result='void'
    match=OP.fullmatch(expr);need(match and match[2]==r.m and match[3]==pc and match[1] in definitions,'unbound operation at '+pc)
    decl,argc,size,_,typ,_=definitions[match[1]];values=match[4].split(',')[1:];need(typ==result and size==r.size and argc==len(values),'different case signature '+pc)
    operands={0}|{n for _,_,args in r.ops for t,n,w in args if t in ('const','ram')}
    permitted={hex(n)+('ull' if n>0xffffffff else 'u') for n in operands}
    need(len(set(values))==len(values) and set(values)<=permitted,'case literal is not a signed operand '+pc)
    return match[1]

def case_text(s,rows,ends,sites,prologue,definitions):
    p=0; line=1; loc=[];used=set();bands=0
    def eat(l):
        nonlocal p,line
        need(s.startswith(l,p),'unexpected source text at line '+str(line));p+=len(l);line+=l.count('\n')
    for band,stream in groupby(rows.values(),key=lambda r:r.pc>>16):
        bands+=1;eat(BAND);decls=[];local=set()
        while s.startswith(('bool op_','void op_'),p):
            q=re.match(r'(?:bool|void) (op_[A-Z0-9_]+_[0-9a-f]{16})\(',s[p:]);need(q and q[1] in definitions,'unknown prototype');decls.append(q[1]);eat(definitions[q[1]][0]);
        for ent,body in groupby(stream,key=lambda r:r.entry):
            eat(f'Transfer orphan_{ent:08x}([[maybe_unused]] Client& m,u32 pc) {{\nswitch(pc) {{\n');last=None
            for r in body:
                q=sites[r.pc];last=r;loc.append((hex(ent),hex(ends[ent]),hex(r.pc),str(line)));eat(f'case {r.pc:#x}:\n// guest {r.pc:#x} size={r.size} ops={len(r.ops)} kind={q[5]}\n');stmt=s[p:s.index('\n',p)];k=statement(r,q,stmt,definitions)
                if k:local.add(k)
                eat(stmt+'\n')
            if sites[last.pc][5]=='native':eat(f'return {{0x0,{last.pc+last.size:#x}}};\n')
            eat(DEFAULT)
        need(decls==sorted(local),'definition/case binding mismatch');used.update(local);eat('}\n')
    need(used==set(definitions),'unused or missing helper'); groups=defaultdict(list)
    for name in sorted(used):groups[name[-16]].append(name)
    for prefix in sorted(groups):
        eat(prologue)
        for name in groups[prefix]:eat(definitions[name][3])
        eat('}\n')
    need(p==len(s),'trailing source or registration');return text(['entry','end','pc','line'],loc),{'kernels':len(used),'bands':bands,'source_lines':line-1,'scopes':len(ends)}

def manifest_check(raw,payload,rows,ends,sites,kernels):
    actual=obj(raw.decode('ascii'))
    expected=dict(schema=1,scope='detached-mixed-only',runtime_authority=False,linked=False,predecessor_index=INDEX,roster=ROSTER,owners=OWNERS,trials=list(TRIALS),files={k:sha(v) for k,v in payload.items()},entries=len(ends),rows=len(rows),kinds=Counter(q[5] for q in sites.values()),stops=Counter(q[7] for q in sites.values() if q[7]),kernels=kernels)
    need(json.dumps(actual,sort_keys=True)==json.dumps(expected,sort_keys=True),'manifest adds or changes grant/schema/identity')

def validate(files,rows,ends,sites,expected,prologue,known,templates):
    need(set(files)=={'manifest.json','review.cpp','sites.tsv','locations.tsv','provenance.tsv','tables.tsv'},'extra/missing file')
    for name,b in expected.items():need(files[name]==b,f'changed detached {name}')
    s=files['review.cpp'].decode('ascii');d,new=defs(s,known,templates); loc,counts=case_text(s,rows,ends,sites,prologue,d);need(files['locations.tsv']==loc,'case/source coordinates changed')
    manifest_check(files['manifest.json'],{k:v for k,v in files.items() if k!='manifest.json'},rows,ends,sites,counts['kernels']);return {**counts,'new_operation_body_hashes':new,'files':{k:sha(v) for k,v in files.items()}}
