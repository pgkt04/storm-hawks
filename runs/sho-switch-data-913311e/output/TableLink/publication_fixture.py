"""Replay the complete linked-only API on an invented Ninja graph, case source and PE.

Run from the checkout. Only the SHA-pinned preexisting Python graph validator
and this package's own validators are imported. No toolchain or subprocess.
"""
import hashlib
import importlib.util
from pathlib import Path
import sys
from tempfile import TemporaryDirectory

here = Path(__file__).resolve().parent
logs = here.parents[1]/'logs'/'TableLink'
logs.mkdir(parents=True,exist_ok=True)

def load(name,path):
    sp=importlib.util.spec_from_file_location(name,path)
    m=importlib.util.module_from_spec(sp)
    sys.modules[name]=m
    sp.loader.exec_module(m)
    return m


def put(p,s):
    p.parent.mkdir(parents=True,exist_ok=True)
    p.write_bytes(s.encode('ascii') if isinstance(s,str) else s)


f=load('table_test',here/'tests/test_table_link.py')
raw=(Path.cwd()/'tools/lift/whole/check_local_services.py').read_bytes()
assert hashlib.sha256(raw).hexdigest()=='00225ed855d67930558f17055d2a0a27e92d76c9e1e5ae7a6d939664856ef95e'
with TemporaryDirectory(dir=logs) as d:
    root=Path(d)
    lift,post,build,installed=(root/n for n in ('lift','generated','build','installed'))
    put(installed/'check_local_services.py',raw)
    put(installed/'table_link.py',(here/'tools/lift/whole/table_link.py').read_bytes())
    tool=load('installed_table_link',installed/'table_link.py')
    files=['program.cpp', f.UNIT]
    runtime='whole/main.cpp whole/program.cpp whole/image.cpp whole/loader.cpp whole/local_input.cpp whole/service.cpp'.split()
    put(lift/'CMakeLists.txt','include("${CLIENT_SOURCE}/sources.cmake")\nadd_executable(skyrace-offline '+' '.join(runtime)+' ${WHOLE_SOURCES})\n')
    put(post/'sources.cmake','set(WHOLE_SOURCES\n'+''.join(f'  "${{CMAKE_CURRENT_LIST_DIR}}/{v}"\n' for v in files)+')\n')
    put(post/'program.cpp',f.program())
    proof_rows=f.selected()
    allsites={}
    for row in proof_rows:
        pc=int(row['pc'],16)
        fields=tuple(int(row[k],16) for k in ('cmp','ja','default'))+tuple(map(lambda x:int(x,16),row['targets'].split(',')))
        for w in fields:
            allsites.setdefault(w,'return {0x120010,0x120030};')
        allsites[pc]=f'// guest {pc:#x} size=7 ops=4 kind=switch\nreturn table_branch<{row["targets"]}>(m,{row["pc"]},{row["owner"]},{row["reg"]});'
    source=''
    for lo,hi,owner,n in f.BLOCK_ROWS:
        source+=f'Transfer {n}([[maybe_unused]] Client& m,u32 pc) {{\nswitch(pc) {{\n'
        source+=''.join(f'case {w:#x}:\n{allsites[w]}\n' for w in sorted(allsites) if lo<=w<hi)
        source+='default: return stop(pc,"dispatch","unaligned instruction");\n}\n}\n'
    put(post/f.UNIT,source)
    image,lines,_=f.host()
    put(build/'skyrace-offline.exe',image)
    put(build/'skyrace-offline.map','\n'.join(lines)+'\n')
    objects,listing=[],''
    for v in runtime+files:
        directory=lift if v in runtime else post
        obj=f.OBJS.get(v,'CMakeFiles/skyrace-offline.dir/'+v+'.obj')
        objects.append(obj)
        listing+=(f'build {obj}: CXX {(directory/v).as_posix().replace(":","$:")} || order\n  FLAGS = -O3 -DNDEBUG -O0 -g0 -std=gnu++20\n'
                  +f'  INCLUDES = -I{lift.as_posix()}/whole -I{post.as_posix()} -I{lift.as_posix()}\n\n')
    ninja=listing+'build skyrace-offline.exe: LINK '+' '.join(objects)+' | libs\n'
    put(build/'build.ninja',ninja)
    report=tool.verify(build,lift,post,proof_rows)
    assert report['blocks']==2 and report['edges_sha']==hashlib.sha256(f.EDGE).hexdigest() and len(report['calls'])==2
    print('complete verify: two active cases, one shared specialization, immutable ordinary edge',report['edges_sha'])
    # Reject each independently at the full API, not by mocking parsed records.
    checks=[(build/'build.ninja',ninja.replace('-O0 -g0','-O0 -O3 -g0'),ninja,'effective optimization'),
            (build/'build.ninja',ninja.replace('-O0 -g0','-O0 -Dtable_branch=other -g0'),ninja,'preprocessor override'),
            (build/'build.ninja',ninja.replace(' '.join(objects)+' | libs',' '.join(objects[:-1])+' | libs'),ninja,'omitted active object'),
            (post/f.UNIT,source.replace('return table_branch','return other',1),source,'altered case arm'),
            (post/f.UNIT,source.replace(f'case {f.PACK[0]:#x}:\n',''),source,'missing active case key')]
    for path,bad,good,label in checks:
        put(path,bad)
        try:
            tool.verify(build,lift,post,proof_rows)
        except ValueError as exc:
            print('refused',label,':',exc)
        else:
            raise AssertionError('accepted '+label)
        put(path,good)
