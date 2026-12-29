"""Read Main's pinned, unexecuted and wholly invented code-generation specimen."""
from pathlib import Path
from importlib.util import module_from_spec, spec_from_file_location
import hashlib
import sys
import re

here=Path(__file__).resolve().parent
sp=spec_from_file_location('table_link',here/'tools/lift/whole/table_link.py')
a=module_from_spec(sp); sys.modules[sp.name]=a; sp.loader.exec_module(a)
base=here.parent/'Main'
raw=(base/'band.exe').read_bytes()
assert hashlib.sha256(raw).hexdigest() == 'e16bc0123f198c7d4694bda2b5c4c527f96f466c1b6383ac0c020d9aa674ffe0'
image=a.Image(raw)
lines=(base/'band.map').read_text().splitlines()
source=(base/'band.cpp').read_text()
unit='band.cpp'; sym='fn_00001320'
obj=next(m[4].split(':(')[0] for l in lines if (m:=a.MAP.fullmatch(l)) and ':(.text$' in m[4] and 'table_branch' in m[4])
sites=[]
for m in re.finditer(r'case (0x[0-9a-f]+): return table_branch<([^<>]+)>\(m,\1,(0x[0-9a-f]+),(0x[0-9a-f]+)\);',source):
    sites.append(a.Site(a.word(m[1]),a.word(m[3]),a.word(m[4]),tuple(map(a.word,m[2].split(','))),sym,unit))
assert len(sites)==3
labels=a.map_labels(lines,image,{a.block_symbol(sym):('.text',{obj})},sites,{unit:obj})
start=labels[a.block_symbol(sym)].rva
text=image.at('.text',start,image.unwind[start]-start)
print('block RVA',hex(start),'extent',len(text),'prologue',text[:40].hex(' '))
for s in sites:
    r=labels[a.spec(s.targets)].rva
    body=image.at('.text',r,image.unwind[r]-r)
    call=next(m.start() for m in re.finditer(b'\xe8',text) if m.start()+5<=len(text) and start+m.start()+5+a.I32.unpack_from(text,m.start()+1)[0]==r)
    slot,frame=a.machine_slot(text)
    assert a.setup(text,call,0,slot,s), 'unbound case literals or machine'
    a.return_arm(text,call+5,slot,frame)
    print('case',hex(s.pc),'call',hex(start+call),'bound argument setup and returned Transfer')
    print('spec',hex(r),len(body),'array',hex(labels[a.spec(s.targets)+'::targets'].rva))
bound=a.arrays(image,labels,[s.targets for s in sites],[(start,image.unwind[start])])
assert a.linked_calls(image,labels,bound,sites)=={0x1320:0x13a4,0x1330:0x13c9,0x1340:0x13ee}
print('global rel32 census and immutable code/data:',bound)
