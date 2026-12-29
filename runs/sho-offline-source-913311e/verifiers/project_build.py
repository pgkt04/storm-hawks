"""Static proof for a portable W45-equivalent project plus the separate W50 inspection directory."""
from pathlib import Path
import json
import re
import sys
sys.path.insert(0,str(Path('tools/lift/whole').resolve()))
import query_source
import seal_snapshot as seal
import source_tree as tree

ROOT=Path(__file__).resolve().parents[1]
OLD=Path('runs/sho-machine-fields-913311e').resolve()
SOURCE=ROOT/'project'
BUILD=ROOT/'build'
PIN='219b71f683477d79fdd43855454ad93cfbcf51dccaffc56c9745d8e2c2664c1b'
REVIEW='382afc76b53d38a94123154d26bb0b9f456c97423236d80ae2dd58f3963ceca5'


def report():
    idx=tree.read_record(OLD/'INDEX.json',PIN)
    cat=tree.read_record(OLD/'generated/generated.json',idx['integrity']['generated/generated.json'])
    expected={rel:sha for _,rel,sha in tree.inventory(idx,cat)}
    kit=query_source.Project(SOURCE,REVIEW)
    assert kit.index==PIN and kit.sources==expected and len(expected)==408
    counts=kit.verify()
    assert counts=={'project_files':518,'compiler_inputs':408,'review_inputs':108}
    total=sum((SOURCE/file).stat().st_size for file in expected)
    assert total==195402100
    cache=set((BUILD/'CMakeCache.txt').read_text().replace('\\','/').splitlines())
    assert 'CLIENT_SOURCE:PATH='+SOURCE.as_posix()+'/generated' in cache
    assert 'CMAKE_HOME_DIRECTORY:INTERNAL='+SOURCE.as_posix()+'/tools/lift' in cache
    ninja=(BUILD/'build.ninja').read_text(encoding='utf8')
    rules=re.findall(r'^build (CMakeFiles/[^:]+?\.cpp\.obj): CXX_COMPILER__\S+ (.*?) \|\| ',ninja,re.M)
    assert len(rules)==317 and len(dict(rules))==317
    units={}
    for obj,file in rules:
        source=Path(file.replace('$:',':').replace('$ ',' ')).resolve(strict=True)
        rel=source.relative_to(SOURCE).as_posix()
        assert rel in expected and (BUILD/obj).is_file()
        units[obj]=rel
    target,=re.findall(r'^build skyrace-offline\.exe: CXX_EXECUTABLE_LINKER__\S+ (.+)$',ninja,re.M)
    objects=target.split()
    assert len(objects)==len(set(objects))==99 and all(o.startswith('CMakeFiles/skyrace-offline.dir/') for o in objects)
    exact={'generated/'+p for p in tree.GENERATED if p.endswith('.cpp')}
    exact.update('tools/lift/whole/'+q+'.cpp' for q in ('main','program','loader','image','local_input','service'))
    assert {units[o] for o in objects}==exact
    log=ROOT/'checks/ctest.log'
    fixtures=seal.ctest(log.read_text(),seal.fixtures(expected))
    assert fixtures==idx['tests']['synthetic_cpp']==172
    link=ROOT/'checks/link.json'
    assert json.loads(link.read_bytes())==idx['link']
    old=OLD/'build'/seal.EXE
    rebuilt=BUILD/seal.EXE
    assert not old.samefile(rebuilt) and seal.digest(old)==seal.digest(rebuilt)==idx['link']['sha256']
    return dict(counts,linked_index=PIN,review_catalog=REVIEW,compiler_bytes=total,compiler_edges=len(units),
                linked_units=len(exact),test_cases=fixtures,ctest_log=seal.digest(log),link_receipt=seal.digest(link),
                exe_sha256=seal.digest(rebuilt),byte_length=rebuilt.stat().st_size,independent_build_matched=True,
                live_clearance=False,observed_gameplay=False)


if __name__=='__main__':
    print(json.dumps(report(),indent=2,sort_keys=True))
