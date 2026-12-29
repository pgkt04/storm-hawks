"""Independent invented PE32-shaped bytes, typed lists and detached sidecars. No execution."""
import json
import struct
import sys
from pathlib import Path

# -I ignores the script directory, so allow only this verifier's trusted sibling.
sys.path.insert(0, str(Path(__file__).resolve().parent))
import literals as proof


class Fixture:
    def __init__(self, *, near=False, bridge=True, reg=8):
        base = 0x18000000
        data = bytearray(0xc00)
        data[:2] = b'MZ';struct.pack_into('<I',data,60,0x80)
        data[0x80:0x84] = b'PE\0\0';struct.pack_into('<HH12xH',data,0x84,0x14c,3,224)
        opt = 0x98;struct.pack_into('<H',data,opt,0x10b);struct.pack_into('<I',data,opt+28,base)
        for i,(nm,rva,raw) in enumerate([(b'.text',0x1000,0x400),(b'.data',0x3000,0x800),(b'.rdata',0x5000,0xa00)]):
            struct.pack_into('<8sIIII',data,opt+224+40*i,nm,0x200,rva,0x200,raw)
        self.pe = proof.Image(data);self.rows = {};self.reg = reg
        self.e = base+0x1040;self.other = base+0x10c0;self.table = base+0x1140
        self.header = base+0x3000;self.cell = self.header+0x64;name = base+0x5040;meta = base+0x30c0
        self.poke(self.header,struct.pack('<4I',1,meta,0,name),b'.data');self.poke(meta+4,struct.pack('<I',meta),b'.data')
        self.poke(name,b'widget\0',b'.rdata');self.poke(self.cell,struct.pack('<I',self.e),b'.data')
        self.labels = (f'source\tline\tscope\tname\trole\ttarget\twitness\nslots\t43\twidget\ttp_richcompare\tslot\t{self.e:#x}\t{self.cell:#x}\n').encode()
        self.cmp = self.e;self.pop = self.cmp+3 if bridge else None;self.ja = self.cmp+3+int(bridge)
        self.jump = self.ja+(6 if near else 2);first = self.jump+7
        self.arms = [first+i*2 for i in (3,0,0,2,5,3)];self.default = first+12
        self.ends = {self.e:self.default+2,self.other:self.other+2}
        def R(i,n=4):return ['register',i,n]
        def U(i,n=4):return ['unique',i,n]
        def K(i,n=4):return ['const',i,n]
        ram = ['space','ram',0]
        # Literal fixture records use temporary offsets unlike the actual export.
        self.add(self.cmp, bytes((0x83,0xf8+(reg//4),5)),'CMP',[
            ['COPY',U(16),[R(reg)]],['INT_LESS',R(512,1),[U(16),K(5)]],['INT_SBORROW',R(523,1),[U(16),K(5)]],
            ['INT_SUB',U(24),[U(16),K(5)]],['INT_SLESS',R(519,1),[U(24),K(0)]],['INT_EQUAL',R(518,1),[U(24),K(0)]],
            ['INT_AND',U(32),[U(24),K(255)]],['POPCOUNT',U(40,1),[U(32)]],['INT_AND',U(48,1),[U(40,1),K(1,1)]],
            ['INT_EQUAL',R(514,1),[U(48,1),K(0,1)]]])
        if bridge:
            self.add(self.pop,b'\x5f','POP',[
                ['COPY',U(128),[K(0)]],['LOAD',U(128),[ram,R(16)]],['INT_ADD',R(16),[R(16),K(4)]],
                ['COPY',R(28),[U(128)]]],b'\x08')
        disp = self.default-self.jump
        self.add(self.ja,(b'\x0f\x87'+struct.pack('<i',disp) if near else b'\x77'+struct.pack('<b',disp)),'JA',[
            ['BOOL_OR',U(60,1),[R(512,1),R(518,1)]],['BOOL_NEGATE',U(61,1),[U(60,1)]],
            ['CBRANCH',None,[['ram',self.default,4],U(61,1)]]])
        self.add(self.jump,bytes((0xff,0x24,0x85+8*(reg//4)))+struct.pack('<I',self.table),'JMP',[
            ['INT_MULT',U(72),[R(reg),K(4)]],['INT_ADD',U(76),[K(self.table),U(72)]],
            ['LOAD',U(84),[ram,U(76)]],['BRANCHIND',None,[U(84)]]],b'\x04')
        for pc in [*range(first,self.default+1,2), self.other]:
            self.add(pc,b'\x66\x90','NOP',[],entry=self.other if pc==self.other else self.e)
        self.poke(self.table,struct.pack('<6I',*self.arms))

    def poke(self,pc,data,section=b'.text'):
        off = self.pe.offset(pc,len(data),section);self.pe.data[off:off+len(data)] = data

    def add(self,pc,data,mn,ops,widths=b'',entry=None):
        self.poke(pc,data);e = entry if entry is not None else self.e
        self.rows[pc] = proof.Row(pc,len(data),mn,ops,data,widths,e,'fixture',e)

    def raw(self,pc,data):
        self.rows[pc].raw=data;self.poke(pc,data)

    def prove(self):
        rows = {}
        for r in self.rows.values():
            proof.put(rows,r.entry,[r.pc,r.size,r.mn,r.ops],r.raw,r.widths,r.source,r.origin,self.pe,self.ends)
        t = proof.derive(rows,self.ends,self.pe)
        proof.need(len(t)==1, 'one fixture table')
        slot = proof.slot_evidence(self.pe,self.labels,{self.e})[self.e]
        proof.need(slot['scope']=='widget','fixture label')
        return t


class MemoryFiles(dict):
    """In-memory independent sidecars; no real --post CLI and no temporary files."""
    def __truediv__(self,name):
        class File:
            def read_bytes(_):return self[name]
        return File()


def sidecars(f,t):
    files = MemoryFiles()
    files['tables.tsv'] = proof.tables_tsv(t)
    sites=['va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason'];loc=['entry\tend\tpc\tline'];pr=['pc\tentry\tsource\torigin\tbytes\twidths']
    for n,(pc,r) in enumerate(sorted(f.rows.items()),1):
        kind,target,reason = 'native','',''
        if pc == f.jump:kind,reason='stop','indirect-or-local-branch'
        if pc == f.ja:kind,target='branch',hex(f.default)
        sites.append('\t'.join([hex(pc),str(r.size),str(len(r.ops)),'',r.mn,kind,target,reason]))
        loc.append('\t'.join([hex(r.entry),hex(f.ends[r.entry]),hex(pc),str(n)]))
        pr.append('\t'.join([hex(pc),hex(r.entry),r.source,hex(r.origin),r.raw.hex(),r.widths.hex()]))
    for filename,data in [('sites.tsv',sites),('locations.tsv',loc),('provenance.tsv',pr)]:
        files[filename] = ('\n'.join(data)+'\n').encode()
    files['review.cpp'] = b''  # The table-specific static projector never needs source text.
    return files


def manifest(files, change=None):
    pins = {k:proof.digest(v) for k,v in files.items() if k!='manifest.json'}
    obj=dict(schema=1,scope='detached-mixed-only',runtime_authority=False,linked=False,
             predecessor_index=proof.INDEX,roster=proof.INSPECT,owners=proof.OWNERHASH,trials=proof.TRIALS,files=pins)
    if change:obj.update(change)
    files['manifest.json']=json.dumps(obj).encode()


def main():
    cases=[]; positive=[]
    for near,bridge,reg in [(False,True,8),(True,False,20)]:
        f=Fixture(near=near,bridge=bridge,reg=reg);t=f.prove()
        expected=(f'{f.jump:#x}\t{f.e:#x}\t{f.cmp:#x}\t{f.ja:#x}\t{f.default:#x}\t{reg:#x}\t{f.table:#x}\t'+','.join(map(hex,f.arms))+'\n').encode()
        proof.need(proof.tables_tsv(t).splitlines(keepends=True)[1]==expected,'positive ordered dword projection')
        files=sidecars(f,t);manifest(files);proof.check_post(files,t,f.rows,f.ends,proof.tables_tsv(t))
        positive.append('near-no-bridge' if near else 'short-with-bridge')

    def rejected(label, message, test):
        try:test()
        except proof.Rejected as err:
            if message not in str(err):raise AssertionError(f'{label}: wrong rejection: {err}') from err
            cases.append(label);return
        raise AssertionError(f'{label}: accepted')

    def change(label,msg,fn):
        f=Fixture();fn(f);rejected(label,msg,f.prove)
    def rop(f,pc,i):return f.rows[pc].ops[i]
    def setinput(f,pc,i,j,value):rop(f,pc,i)[2][j]=value
    def wrong_bridge(f):
        f.raw(f.pop,bytes([0x58+f.reg//4]));rop(f,f.pop,3)[1][1]=f.reg
    def change_disp(f):
        r=f.rows[f.ja];f.raw(f.ja,bytes((0x77,r.raw[1]+1)))
    def change_base(f,new):
        f.raw(f.jump,f.rows[f.jump].raw[:3]+struct.pack('<I',new));setinput(f,f.jump,1,0,['const',new,4])
    def forget(f):del f.rows[f.default]
    def move_default(f,to):
        dest=to(f);f.raw(f.ja,bytes((0x77,dest-f.jump)));setinput(f,f.ja,2,0,['ram',dest,4])

    change('unequal physical packet bytes','physical row',lambda f:f.poke(f.jump,b'\xfe'))
    change('wrong compare register','CMP immediate/register',lambda f:f.raw(f.cmp,b'\x83\xf8\x05'))
    change('wrong bound','CMP immediate/register',lambda f:f.raw(f.cmp,b'\x83\xfa\x06'))
    change('wrong compare operand width','CMP typed',lambda f:setinput(f,f.cmp,1,1,['const',5,1]))
    change('swapped compare flag','CMP typed',lambda f:rop(f,f.cmp,5)[1].__setitem__(1,519))
    change('boolean instead of flag width','non-integer typed guard slot',lambda f:rop(f,f.cmp,5)[1].__setitem__(2,True))
    change('interposed selector write','POP typed bridge',wrong_bridge)
    change('interposed flag write','POP typed bridge',lambda f:rop(f,f.pop,3).__setitem__(1,['register',518,1]))
    change('wrong POP width byte','interposed POP byte',lambda f:setattr(f.rows[f.pop],'widths',b'\x04'))
    change('missing bridge row','guard record adjacency',lambda f:f.rows.pop(f.pop))
    change('JA physical destination moved','JA typed flags/physical reference',change_disp)
    change('JA signedness encoding','JA encoding',lambda f:f.raw(f.ja,bytes((0x7f,f.rows[f.ja].raw[1]))))
    change('JA flag source changed','JA typed flags',lambda f:setinput(f,f.ja,0,1,['register',519,1]))
    change('interior default address','same-scope row landing',lambda f:move_default(f,lambda x:x.default+1))
    change('cross-entry default address','same-scope row landing',lambda f:move_default(f,lambda x:x.other))
    change('missing default row','same-scope row landing',forget)
    change('wrong load width selector','FF24 encoding/width',lambda f:setattr(f.rows[f.jump],'widths',b'\x08'))
    change('missing load width selector','width count',lambda f:setattr(f.rows[f.jump],'widths',b''))
    change('baseful SIB','FF24 scale/index/base',lambda f:f.raw(f.jump,b'\xff\x24\x94'+f.rows[f.jump].raw[3:]))
    change('scale two SIB','FF24 scale/index/base',lambda f:f.raw(f.jump,b'\xff\x24\x55'+f.rows[f.jump].raw[3:]))
    change('SIB no index','FF24 scale/index/base',lambda f:f.raw(f.jump,b'\xff\x24\xa5'+f.rows[f.jump].raw[3:]))
    change('selector register rebound','FF24 typed',lambda f:setinput(f,f.jump,0,0,['register',20,4]))
    change('typed stride differs','FF24 typed',lambda f:setinput(f,f.jump,0,1,['const',8,4]))
    change('different LOAD selector','FF24 typed',lambda f:setinput(f,f.jump,2,0,['space','register',0]))
    change('indirect sink detached','FF24 typed',lambda f:setinput(f,f.jump,3,0,['unique',72,4]))
    change('table base rebound','FF24 typed',lambda f:setinput(f,f.jump,1,0,['const',f.table+4,4]))
    change('unaligned table','table alignment',lambda f:change_base(f,f.table+1))
    change('table overlapping cases','disjoint from cases',lambda f:change_base(f,f.e))
    change('partial file-backed table','file-backed',lambda f:change_base(f,(f.e & ~0xfff)+0x1f0))
    change('one interior arm','same-scope row landing',lambda f:f.poke(f.table+8,struct.pack('<I',f.arms[2]+1)))
    change('one cross-entry arm','same-scope row landing',lambda f:f.poke(f.table+16,struct.pack('<I',f.other)))
    change('slot cell retargeted','physical slot target',lambda f:f.poke(f.cell,struct.pack('<I',f.other),b'.data'))
    change('slot name pointer disagrees','slot type name',lambda f:f.poke((f.e & ~0xfff)+0x4040,b'widger\0',b'.rdata'))
    change('wrong type header','local type header',lambda f:f.poke(f.header,struct.pack('<I',9),b'.data'))
    change('wrong slot alias','all table entries require exact slot',lambda f:setattr(f,'labels',f.labels.replace(b'tp_richcompare',b'tp_repr')))

    # Mutate only synthetic post artifacts, recomputing their local hashes so the
    # structural checks, not an incidental stale manifest, must reject each one.
    f=Fixture();t=f.prove();expected=proof.tables_tsv(t)
    gap_head=b'start\tend_exclusive\tbytes\tsha256\n'
    sw_head=b'pc\towner\tcmp\tja\tdefault\treg\ttable\ttargets\n'
    lo=f.table-8;data=f.pe.at(lo,40)
    def gap(lo,data):
        return gap_head+f'{lo:#x}\t{lo+len(data):#x}\t{len(data)}\t{proof.digest(data)}\n'.encode()
    def switch(pc,base):
        return sw_head+(f'{pc:#x}\t{f.other:#x}\t0x1\t0x2\t0x3\t0x0\t{base:#x}\t0x4,0x5\n').encode()
    proof.check_held(gap(lo,data),data,switch(f.other,f.table+24),f.pe,t)
    corrupt=bytearray(data);corrupt[9]^=1
    rejected('resealed gap word differs from PE','gap-pack/PE evidence',lambda:proof.check_held(gap(lo,corrupt),corrupt,sw_head,f.pe,t))
    rejected('only five dwords in signed gap','partial or duplicate table',lambda:proof.check_held(gap(lo,data[:28]),data[:28],sw_head,f.pe,t))
    rejected('FF24 already present in switch catalog','registered switch',lambda:proof.check_held(gap(lo,data),data,switch(f.jump,f.table+24),f.pe,t))
    rejected('table cell used by another switch','registered switch',lambda:proof.check_held(gap(lo,data),data,switch(f.other,f.table-4),f.pe,t))
    def badpost(label,msg,fn,meta=None):
        files=sidecars(f,t);fn(files);manifest(files,meta)
        rejected(label,msg,lambda:proof.check_post(files,t,f.rows,f.ends,expected))
    def field(files,name,pc,col,new):
        lines=files[name].decode().splitlines();header=lines[0].split('\t');pk=header.index('va' if name=='sites.tsv' else 'pc')
        for i,line in enumerate(lines[1:],1):
            a=line.split('\t')
            if a[pk]==hex(pc):a[header.index(col)]=new;lines[i]='\t'.join(a);break
        else:raise AssertionError('fixture pc not found')
        files[name]=('\n'.join(lines)+'\n').encode()
    def arm_order(files):
        a=f.arms;field(files,'tables.tsv',f.jump,'targets',','.join(map(hex,[a[1],a[0],*a[2:]])))
    badpost('same multiset wrong arm order','ordered literal table',arm_order)
    badpost('collapsed repeated arm','ordered literal table',lambda s:field(s,'tables.tsv',f.jump,'targets',','.join(map(hex,dict.fromkeys(f.arms)))))
    badpost('wrong owner column in table ledger','ordered literal table',lambda s:s.__setitem__('tables.tsv',s['tables.tsv'].replace(b'entry',b'owner',1)))
    badpost('table given a branch grant','post guard stop/reference',lambda s:field(s,'sites.tsv',f.jump,'kind','branch'))
    badpost('table stop given target','post guard stop/reference',lambda s:field(s,'sites.tsv',f.jump,'target',hex(f.arms[0])))
    badpost('JA target differs','post guard stop/reference',lambda s:field(s,'sites.tsv',f.ja,'target',hex(f.arms[0])))
    badpost('landing owner appeared','post typed site',lambda s:field(s,'sites.tsv',f.arms[0],'owner',hex(f.e)))
    badpost('landing changed scope','post exact location',lambda s:field(s,'locations.tsv',f.arms[0],'entry',hex(f.other)))
    badpost('landing packet origin changed','post provenance',lambda s:field(s,'provenance.tsv',f.default,'origin',hex(f.other)))
    badpost('runtime authority promoted','manifest authority',lambda s:None,{'runtime_authority':True})
    badpost('linked promoted','manifest authority',lambda s:None,{'linked':True})
    badpost('rollback index rebound','manifest input identities',lambda s:None,{'trials':list(reversed(proof.TRIALS))})
    print(json.dumps(dict(invented=True,positive=positive,rejected_count=len(cases),rejected=cases),indent=2))


if __name__=='__main__':main()
