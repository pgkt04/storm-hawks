"""Original invented static row records. The fixture's operands are never run or evaluated."""
from copy import deepcopy
from hashlib import sha256
from importlib.util import spec_from_file_location,module_from_spec
from pathlib import Path
from tempfile import TemporaryDirectory
import argparse,gzip,json,sys

HERE=Path(__file__).resolve().parent

def load(name,p):
    spec=spec_from_file_location(name,p);mod=module_from_spec(spec);spec.loader.exec_module(mod);return mod

def digest(b):return sha256(b).hexdigest()

def run(root,scratch):
    sys.path.insert(0,str(root/'tools/lift/whole'))
    # Isolated module namespace: leave the actual producer and its record set untouched.
    m=load('fixture_matcher',HERE/'tools/lift/whole/matrix_calls.py');m.typed_windows=load('fixture_windows',root/'tools/lift/whole/typed_windows.py')
    m.BASE=0x340000; own=m.BASE+0x103; pc=own+1; end=pc+6;t=m.BASE+0x550;slot=m.BASE+0x880
    symbol='InventedWords';service='matrix_scaling';image=bytearray(0x1000);image[own-m.BASE:end-m.BASE]=b'\x53\xe8'+(t-pc-5).to_bytes(4,'little',signed=True)+b'\x90'
    image[t-m.BASE:t-m.BASE+6]=b'\xff\x25'+slot.to_bytes(4,'little');image=bytes(image);m.IMAGE=digest(image)
    esp=['register',16,4];spc=['space','ram',0];tmp=['unique',0x904,4];sub=['INT_SUB',esp,[esp,['const',4,4]]]
    row=[pc,5,'CALL',[sub,['STORE',None,[spc,esp,['const',pc+5,4]]],['CALL',None,[['ram',t,4]]]]]
    src=[[own,1,'PUSH',[['COPY',tmp,[['register',12,4]]],sub,['STORE',None,[spc,esp,tmp]]]],row,[pc+5,1,'NOP',[]],[t,6,'JMP',[['BRANCHIND',None,[['ram',slot,4]]]]]]
    lines=[(json.dumps(r,separators=(',',':'))+'\n').encode() for r in src];packed=gzip.compress(b''.join(lines),mtime=0)
    m.IMPORTS={t:m.Import(slot,symbol,service,digest(lines[-1]))};rec=m.Record(own,t,own,end,3,digest(image[own-m.BASE:end-m.BASE]),digest(b''.join(lines[:3])),'0808');m.RECORDS={pc:rec};named=(own,t,slot,service)
    raw=m.HEADER+f'{pc:#x}\t{own:#x}\t{pc+5:#x}\t{t:#x}\t{slot:#x}\t{service}\n'.encode();m._LINES={raw.splitlines(keepends=True)[1]:pc};m.BANDS={m.BASE:digest(packed)};m.AUX={}
    class Layout:
        def __init__(self):self.thunks={t};self.rows={own:{'thunk':'0'},t:{'thunk':'1','name':symbol,'inclusive_ranges':f'{t:08x}-{t+5:08x}'}};self.bad=set()
        def owner(self,v):return 0 if v in self.bad else own if own<=v<end else t if t<=v<t+6 else 0
    layout=Layout();names={slot:'d3dx9_36.dll!'+symbol};table={pc:named};bads=[];good=[]
    def matches(r=row,o=own,b=image,lay=layout,w=b'\x08',a=table):return m.match(a,r,o,b,lay,w)
    def no(label,result):
        if result is not None:raise AssertionError(label)
        bads.append(label)
    def fail(label,fn):
        try:fn()
        except ValueError:bads.append(label)
        else:raise AssertionError(label)
    def byteflip(b,off):q=bytearray(b);q[off]^=1;return bytes(q)
    with TemporaryDirectory(dir=scratch) as path:
        d=Path(path);(d/'indexed').mkdir();f=d/'indexed/sho.text.jsonl.gz';f.write_bytes(packed);sel=f.with_suffix('.gz.widths');sel.write_bytes(b'\x08\x08')
        idx=b'band_va\tfile_offset\tcompressed_bytes\twidths_offset\n'+f'{m.BASE:#x}\t0\t{len(packed)}\t0\n'.encode();index=f.with_suffix('.gz.tsv');index.write_bytes(idx);m.typed_windows.INDEX=digest(idx)
        def collect(r=raw,h=None,b=image,lay=layout,imports=names,deny=()):return m.collect(d,b,lay,imports,deny,r,digest(r) if h is None else h)
        assert collect()==table;assert matches()==service;good+=['separate approved record plus typed window','exact call/return/operand graph']
        for label,r in [('duplicate row',raw+raw.splitlines(keepends=True)[1]),('header only',m.HEADER),('CRLF',raw.replace(b'\n',b'\r\n')),('missing final LF',raw[:-1]),('noncanonical hex',raw.replace(b'0x',b'0X')),('wrong family',raw.replace(b'scaling',b'transpose')),('shifted resume',raw.replace(hex(pc+5).encode(),hex(pc+4).encode())),('out of record pool',raw.replace(hex(pc).encode(),hex(pc+8).encode()))]:fail(label,lambda:collect(r=r))
        fail('wrong externally pinned ledger',lambda:collect(h='1'*64));fail('wrong image pin',lambda:collect(b=byteflip(image,0)))
        for v in (own,pc,pc+4,pc+5,t,t+5,slot):fail('denied '+hex(v),lambda:collect(deny={v}))
        for label,im in [('wrong named PE import',{slot:'d3dx9_36.dll!Other'}),('same name at two slots',{**names,slot+4:names[slot]}),('right import wrong slot',{slot-4:names[slot]})]:fail(label,lambda:collect(imports=im))
        index.write_bytes(idx+b' ');fail('different listing index',collect);index.write_bytes(idx)
        f.write_bytes(byteflip(packed,5));fail('different compressed member',collect);f.write_bytes(packed)
        sel.write_bytes(b'\x04\x08');fail('setup space width changed',collect);sel.write_bytes(b'\x08\x04');fail('return store width changed',collect);sel.write_bytes(b'\x08\x08')
    for name,o in [('wrong owner',own+1),('float owner',float(own))]:no(name,matches(o=o))
    for name,r in [('omitted fields',row[:3]),('tuple that is not a row',('x',)),('unhashable PC',[[],*row[1:]]),('float PC',[float(pc),*row[1:]]),('same form unselected PC',[pc+1,*row[1:]]),('bool extent',[pc,True,*row[2:]]),('float extent',[pc,5.,*row[2:]]),('wrong form',[pc,5,'JMP',row[3]]),('short call',[pc,4,'CALL',row[3]])]:no(name,matches(r=r))
    for k,value in [(0,own+1),(1,t+6),(2,slot+4),(3,'matrix_transpose'),(1,float(t))]:
        arg=list(named);arg[k]=value;no('changed permit field '+str((k,value)),matches(a={pc:tuple(arg)}))
    no('empty separate approval',matches(a={}));no('wrong tuple container',matches(a={pc:list(named)}));no('wrong call width',matches(w=b'\x04'))
    for name,change in [('width of ESP',lambda o:o[0][1].__setitem__(2,2)),('float arithmetic constant',lambda o:o[0][2][1].__setitem__(1,4.)),('wrong stored resume',lambda o:o[1][2][2].__setitem__(1,pc+6)),('different memory space',lambda o:o[1][2][0].__setitem__(1,'register')),('bool selector offset',lambda o:o[1][2][0].__setitem__(2,False)),('indirect target',lambda o:o[2].__setitem__(0,'CALLIND')),('wrong ram target',lambda o:o[2][2][0].__setitem__(1,t+6)),('extra op',lambda o:o.append(['COPY',esp,[esp]]))]:
        altered=deepcopy(row);change(altered[3]);no(name,matches(r=altered))
    for v in (own,pc,pc+1,pc+4,pc+5,t,t+2,t+5):no('changed byte '+hex(v),matches(b=byteflip(image,v-m.BASE)))
    for v in (own,pc,pc+3,pc+5,t+5):layout.bad={v};no('ownership hole '+hex(v),matches())
    layout.bad=set();layout.thunks.clear();no('non-thunk provider',matches());layout.thunks.update({own,t});no('caller is thunk',matches());layout.thunks.discard(own);layout.rows[t]['name']='Similar';no('similar thunk name',matches());layout.rows[t]['name']=symbol;layout.rows[t]['inclusive_ranges']=f'{t:08x}-{t+6:08x}';no('oversize stub owner',matches())
    print(json.dumps({'positive':good,'refusals':len(bads),'cases':bads},indent=2))

if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--root',type=Path,default=Path('.'));p.add_argument('--scratch',type=Path,required=True);a=p.parse_args();run(a.root.resolve(),a.scratch.resolve())
