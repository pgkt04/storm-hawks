"""Read-only preamble/retirement-context companion to balance.py; no compilation or code execution."""
import argparse
import ast
import hashlib
import json
import re
from pathlib import Path

W23='runs/sho-data-ops-913311e'
BAND=('repe_cmpsb.hpp','string_step.hpp','service.hpp','text_calls.hpp')
COMMON=tuple((n+'.hpp') for n in 'header_access cpu_view scalar_service carry_ops integer_rotate double_shift float_convert wide_integer conditional_move window_store string_step packed_move carry_ring'.split())
TAIL=('compare_service.hpp','lahf.hpp')
ADDED=('locked_word.hpp','scan_swap.hpp','time_stamp.hpp','trunc_double.hpp','packed_math.hpp')
CONTEXTS={COMMON+TAIL:(60,'323edfe29309ac7326e25db622b8df5c4ac268efdcc5a13aca4d48f148b91e7c'),COMMON+ADDED+TAIL:(66,'98a50542f60eaabc4e4772a79432874cf9108a757bd706b74b85961be073ce64')}
RETIRE_BODY='ed7b2bfabd4a888d2940ddc3178c0bcf5814c97dbfad77dea23b50fc9cf29fd0'
BRANCH_BODY='e0b490a31b9c822bea23502dafa8ae2c26a74bdfbbea06d5fa54d1a4a5616aac'

def need(v,msg):
    if not v: raise ValueError(msg)

def sha(b):return hashlib.sha256(b).hexdigest()

def include_list(src):
    prefix,sep,rest=src.partition(b'namespace whole {\n'); need(sep,'missing literal namespace boundary')
    need(not re.search(rb'^\s*#',rest,re.M),'unexpected post-preamble directive')
    names=[]
    for line in prefix.splitlines():
        if not line.strip():continue
        m=re.fullmatch(rb'#include "([A-Za-z0-9_/.]+)"',line);need(m,'unreviewed preamble directive or declaration')
        names.append(m[1].decode('ascii'))
    return tuple(names)

def template(root,starts):
    # Read literal constants in the emitter only; do not import or run it.
    text=(root/'whole/generate.py').read_text('utf8'); tree=ast.parse(text)
    candidates={n.value.encode('ascii') for n in ast.walk(tree) if isinstance(n,ast.Constant) and isinstance(n.value,str) and n.value.startswith(starts)}
    need(len(candidates)==1,'ambiguous preamble literal in emitter');return include_list(candidates.pop())

def check(g,root,templates=False):
    g,root=g.resolve(),root.resolve()
    if templates:
        band=template(root,'#include "repe_cmpsb.hpp"');ops=template(root,'#include "header_access.hpp"')
    else:
        band=include_list((g/'bands/00680000.cpp').read_bytes())
        # derive buckets from the reviewed actual kernels in normal-arm case records, not build flags
        text=(g/'bands/00680000.cpp').read_bytes(); window=text.split(b'case 0x68b5a1:\n',1)[1].split(b'case 0x68b5d2:\n',1)[0]
        window=re.sub(rb'case 0x68b5cb:.*?(?=case 0x68b5cd:)',b'',window,flags=re.S)
        buckets={m.decode('ascii') for m in re.findall(rb'\bop_[A-Z]+_([0-9a-f])[0-9a-f]{15}\(m,',window)}
        configs={include_list((g/'operations'/(b+'.cpp')).read_bytes()) for b in buckets}
        need(len(configs)==1,'inconsistent kernel include configurations');ops=configs.pop()
    need(band==BAND and ops in CONTEXTS,'unreviewed source preamble; unchanged kernel text alone is not sufficient')
    files={}
    def walk(name,relative_to):
        need(not Path(name).is_absolute(),'absolute project include')
        choices={q.resolve() for q in (relative_to/name,root/name,root/'whole'/name,g/name) if q.is_file()}
        need(len(choices)==1, 'absent or shadowed quoted include '+name)
        p=choices.pop();need(p.is_relative_to(root) or p.is_relative_to(g),'outside reviewed source trees')
        key=('@gen/'+p.relative_to(g).as_posix()) if p.is_relative_to(g) else p.relative_to(root).as_posix()
        if key in files:return
        content=p.read_bytes();files[key]=sha(content)
        for n in re.findall(rb'^\s*#\s*include\s*"([^"\n]+)"',content,re.M): walk(n.decode('ascii'),p.parent)
    for subdir,names in (('bands',band),('operations',ops)):
        for n in names:walk(n,g/subdir)
    digest=sha(''.join(f'{k}\t{files[k]}\n' for k in sorted(files)).encode('ascii'))
    need((len(files),digest)==CONTEXTS[ops],'unreviewed transitive project include bytes')
    for source,pat,h in (('integer/machine.hpp',rb'\n    void retire\(\) \{.*?\n    \}',RETIRE_BODY),('whole/program.cpp',rb'\nTransfer branch\([^)]*\) \{.*?\n\}',BRANCH_BODY)):
        rows=re.findall(pat,(root/source).read_bytes(),re.S);need(len(rows)==1 and sha(rows[0])==h,'changed retirement/control function '+source)
    return {'mode':'source template only, not a generated successor' if templates else 'generated constructor and selected operation source files',
            'project_header_count':len(files),'project_header_forest_sha256':digest,'step_retire_body_sha256':RETIRE_BODY,
            'branch_body_sha256':BRANCH_BODY,'op_preamble_extra':list(ADDED) if ops==COMMON+ADDED+TAIL else [],
            'scope':'Static source matching, assumed project include roots; not compilation, binary attestation, or grant.'}

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('--repo',type=Path,default=Path.cwd());p.add_argument('--baseline',type=Path);p.add_argument('--runtime-source',type=Path,help='snapshot tools/lift directory used for the baseline');p.add_argument('--template-only',action='store_true',help='read emitter constants from --runtime-source without generating an output');a=p.parse_args();g=a.baseline or a.repo/W23/'generated';source=a.runtime_source or g.parent/'source/tools/lift'
    print(json.dumps(check(g,source,a.template_only),sort_keys=True))
