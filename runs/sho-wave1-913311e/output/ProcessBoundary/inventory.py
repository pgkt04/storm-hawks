"""Offline, read-only evidence inventory for the pinned PE32 client. Python 3 + Capstone.
Usage: python -I -B inventory.py REPO OUTPUT_DIR
No module from REPO is imported; .py/.pyc are scanned as inert bytes, not parsed or executed.
"""
import argparse
from bisect import bisect_right
import csv
import hashlib
import json
from pathlib import Path
import re
import struct

from capstone import CS_ARCH_X86, CS_MODE_32, Cs

REV = '913311e027f30ba27b887cb5a66569b8ffe7329d'
DIGEST = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
PE_PATH = Path('Storm Hawks Sky Race/dev/game/sho.exe')
W0 = Path('runs/sho-wave0-913311e/output/client-functions.tsv')
IMPORTS = set('CreateProcessA CreateProcessW WinExec ShellExecuteA ShellExecuteW ShellExecuteExA ShellExecuteExW _execv _execve _spawnv _spawnve system _popen LoadLibraryA LoadLibraryW LoadLibraryExA LoadLibraryExW GetProcAddress FreeLibrary GetModuleHandleA GetModuleHandleW'.split())
METHODS = {
    'nt': ('system execv execve spawnv spawnve popen popen2 popen3 popen4 startfile'.split(), 0xa4d0c0, 0xa2ea68),
    '_subprocess': (['CreateProcess'], 0xa45990, 0xa2ead8),
    'imp': (['load_dynamic'], 0xa1c420, 0xa2ebc8),
}
TOKENS = 'restartGame resUpdateInstallAndRelaunch onResUpdateAutoRelaunch onResUpdateRelaunch startfile webbrowser subprocess _subprocess Popen CreateProcess ShellExecute ShellExecuteA ShellExecuteW load_dynamic ctypes os.system os.popen execl execle execlp execlpe execv execve execvp execvpe spawnl spawnle spawnlp spawnlpe spawnv spawnve spawnvp spawnvpe popen popen2 popen3 popen4 openURL openBrowser system'.split()
# Entry-level direct call/jump targets for the selected native path index, not a full graph.
TARGETS = {0x4203f0, 0x476550, 0x477bb0, 0x44c410, 0x47c1d0, 0x45de30,
           0x45e010, 0x657290, 0x7234d0, 0x723540, 0x74f9e0, 0x6f7470,
           0x7a0dd0, 0x7a25c0, 0x782ca0, 0x7a1f30, 0x79fce0, 0x74f420,
           0x79ea80, 0x79eb30, 0x4783d0, 0x6f82c0, 0x627c60, 0x41fa40,
           0x813bc0, 0x817958}
# Inspected bounded windows covering sites outside initial W0 function ranges (including interior gaps).
EXTRA = [(0x44c410,0x44c44c),(0x477bb0,0x477bef),(0x88fdb0,0x88fdc8),
         (0x891560,0x891578),(0x6f76a0,0x6f76cd),(0x7a2460,0x7a247b),
         (0x783160,0x78318b),(0x4783d0,0x47865a),(0x7a20c0,0x7a2215),
         (0x79fce0,0x79fd25),(0x7a0180,0x7a0351),(0x7a0750,0x7a0977),(0x88f140,0x88f155)]
# Short instruction index for predicates, invocation and return-value use; not generated game code.
LANDMARKS = {
    'relaunch_or_close': [0x4203f3,0x4203fb,0x420438,0x42043e,0x42043f,0x420441,0x420451,0x420454,0x44c427,0x44c429,0x4765ef,0x4765f1,0x478404,0x478406,0x47842f,0x47847d,0x47847f,0x496708,0x49670a,0x43ebf5,0x43ebfc,0x47c4b9,0x47c4bd],
    'debug_state': [0x88f140,0x88f145,0x41fa72,0x41fa78,0x4276ae,0x4276be,0x4276d8,0x4276eb,0x45dc86,0x45dc8c,0x4266ac,0x4266b4,0x4266ba,0x42f892,0x42c701,0x45e01d,0x45de33,0x45de3a,0x45de3c,0x45de41,0x45de47,0x45de53,0x45de59,0x45debd,0x45ded5,0x45dd2b],
    'extension_load': [0x6f749c,0x6f74da,0x6f82ee,0x6f82fa,0x6f831b,0x74f9ec,0x74f9f6,0x74fa23,0x74fa36,0x74fa62,0x723564,0x72357e,0x6572c9,0x6572d7,0x6572da,0x6572f1,0x657313,0x65732b,0x7234fc,0x723504,0x72351c,0x723520,0x723521,0x7236f1,0x723719],
    'builtins': [0x7a2477,0x783187,0x6f76cc],
    'middleware_handoff': [0x4273ea,0x813d16,0x813d1d,0x813d21,0x813d23,0x813d2b,0x817958],
    'existing_module_lookups': [0x74f42e,0x74f438,0x74f43e,0x79eaa1,0x79eaaf,0x79eac0,0x79eb52,0x79eb58,0x79eb66,0x79eb73,0x7a210e,0x7a211a,0x7a2126,0x7a214d],
}


def hx(n): return f'0x{n:x}'
def u32(b,p): return struct.unpack_from('<I',b,p)[0]
def u16(b,p): return struct.unpack_from('<H',b,p)[0]
def digest(b): return hashlib.sha256(b).hexdigest()


class Image:
    def __init__(self,b):
        self.b=b
        if digest(b)!=DIGEST: raise ValueError('Only the pinned client image is supported')
        p=u32(b,0x3c); opt=p+24; self.base=u32(b,opt+28)
        sh=opt+u16(b,p+20); self.sections={}
        for i in range(u16(b,p+6)):
            x=sh+40*i; name=b[x:x+8].rstrip(b'\0').decode('ascii'); _,rva,sz,raw=struct.unpack_from('<4I',b,x+8)
            self.sections[name]=(self.base+rva,raw,sz)
        self.import_dir=self.base+u32(b,opt+104)
        self.delay_dir=struct.unpack_from('<2I',b,opt+96+13*8)

    def off(self,v):
        return next(f+v-v0 for v0,f,n in self.sections.values() if v0<=v<v0+n)

    def z(self,v):
        x=self.off(v); return self.b[x:self.b.index(b'\0',x)].decode('ascii')

    def imports(self):
        b=self.b; d=self.off(self.import_dir); result={}
        while u32(b,d+12):
            oft,_,_,nm,iat=struct.unpack_from('<5I',b,d); dll=self.z(self.base+nm); x=self.off(self.base+(oft or iat)); i=0
            while (val:=u32(b,x+4*i)):
                if val<0x80000000:
                    name=self.z(self.base+val+2)
                    result[self.base+iat+4*i]=(dll,name)
                i+=1
            d+=20
        return result


class Ranges:
    def __init__(self,im,tsv):
        self.im=im; self.cs=Cs(CS_ARCH_X86,CS_MODE_32); self.cache={}; rr=[]
        for row in csv.DictReader(tsv.splitlines(),delimiter='\t'):
            entry=int(row['entry_va'],16)
            for rg in row['inclusive_ranges'].split(';'):
                a,b=map(lambda x:int(x,16),rg.split('-')); rr.append((a,b,entry,'W0'))
        self.rr=sorted(rr); self.starts=[r[0] for r in self.rr]

    def at(self,p):
        idx=bisect_right(self.starts,p)-1
        if idx>=0 and p<=self.rr[idx][1]:
            a,b,own,source=self.rr[idx]
        else:
            window=next((r for r in EXTRA if r[0]<=p<=r[1]),None)
            if window is None: return None
            a,b=window; own=a; source='selected-window'
        key=(a,b)
        if key not in self.cache:
            off=self.im.off(a); self.cache[key]=list(self.cs.disasm_lite(self.im.b[off:off+b-a+1],a))
        return next(((ad,n,m,o,own,source) for ad,n,m,o in self.cache[key] if ad<=p<ad+n),None)


def script_scan(root):
    files=sorted(p for p in root.rglob('*') if p.suffix.lower() in ('.py','.pyc') and p.stem.casefold()!='keys' and p.is_file()); hits=[]
    for p in files:
        data=p.read_bytes(); kind=p.suffix.lower()
        for name in TOKENS:
            token=name.encode('ascii'); marks=[]
            for m in re.finditer(re.escape(token),data):
                pos=m.start()
                if kind=='.pyc':
                    # CPython 2.5 length + bytes is positive evidence for a sized token, not proof of a call.
                    if pos>=5 and data[pos-5:pos-4] in (b's',b't',b'u') and u32(data,pos-4)==len(token): marks.append(hx(pos))
                elif (not pos or not re.match(rb'[\w]',data[pos-1:pos])) and not re.match(rb'[\w]',data[m.end():m.end()+1]):
                    marks.append(data.count(b'\n',0,pos)+1)
            if marks: hits.append({'path':p.relative_to(root).as_posix(),'name':name,'lines_or_file_offsets':marks})
    return {'files':{s:sum(p.suffix.lower()==s for p in files) for s in ('.py','.pyc')},'hits':hits}


def collect(repo):
    im=Image((repo/PE_PATH).read_bytes()); b=im.b; tsv=(repo/W0).read_bytes(); ranges=Ranges(im,tsv.decode('utf-8-sig'))
    start,raw,n=im.sections['.text']; end=raw+n; imports=im.imports(); host=[]; targets=set(TARGETS)
    for slot,(dll,name) in sorted(imports.items()):
        if name not in IMPORTS: continue
        refs=[]; pat=struct.pack('<I',slot)
        for m in re.compile(re.escape(pat)).finditer(b,raw,end):
            p=m.start(); v=start+p-raw; ins=ranges.at(v); row={'operand_va':hx(v),'file_offset':hx(p)}
            if ins:
                ad,_,mn,op,owner,src=ins; row.update(insn=hx(ad),op=mn+' '+op,owner=hx(owner),alignment=src)
                if mn=='jmp' and ad==owner and '['+hx(slot)+']' in op: targets.add(owner)
            elif b[p-2:p] in (b'\xff\x15',b'\xff\x25'):
                row.update(insn=hx(v-2),op=('call' if b[p-1]==21 else 'jmp')+' ['+hx(slot)+']',alignment='encoding only')
            else: row['alignment']='unresolved literal'
            refs.append(row)
        host.append({'dll':dll,'name':name,'iat_va':hx(slot),'references':refs})
    edges=[]
    for m in re.compile(rb'[\xe8\xe9]').finditer(b,raw,end-4):
        p=m.start(); v=start+p-raw; dest=(v+5+u32(b,p+1))&0xffffffff
        if dest not in targets: continue
        ins=ranges.at(v); row={'va':hx(v),'file_offset':hx(p),'target':hx(dest),'op':'call' if b[p]==232 else 'jmp'}
        if ins and ins[0]==v and ins[2]==row['op']: row.update(alignment=ins[5],owner=hx(ins[4]))
        else: row['alignment']='encoding only'
        edges.append(row)
    tables=[]
    for mod,(names,mtab,itab) in METHODS.items():
        rawtab=im.off(itab); modname,init=struct.unpack_from('<2I',b,rawtab)
        if im.z(modname)!=mod: raise ValueError(mod+' init table mismatch')
        data={'module':mod,'builtin_row':hx(itab),'init':hx(init),'table':hx(mtab),'methods':[]}
        for ad,k in ((mtab,'table'),(modname,'module')):
            off=im.off(init); v=b.index(b'\x68'+struct.pack('<I',ad),off,off+0x70)-off+init
            data[k+'_push_va']=hx(v)
        p=im.off(mtab)
        while u32(b,p):
            name_va,fn,flags,doc=struct.unpack_from('<4I',b,p); name=im.z(name_va)
            if name in names: data['methods'].append({'method':name,'row':hx(mtab+p-im.off(mtab)),'callback':hx(fn),'flags':hx(flags)})
            p+=16
        tables.append(data)
    mw=[]
    for attr,slot in [('restartGame',0x8a4fd8),('resUpdateInstallAndRelaunch',0x8a549c)]:
        ctor=u32(b,im.off(slot)); p=im.off(ctor); target,lit,mod=[u32(b,p+a) for a in (1,6,11)]; name=im.z(lit)
        if name!=attr or im.z(mod)!='BigWorld' or b[p:p+21:5]!=b'\x68\x68\x68\xb9\xe8': raise ValueError('ctor mismatch')
        mw.append({'module':'BigWorld','name':name,'crt_slot':hx(slot),'ctor':hx(ctor),'callback':hx(target),'register_call_va':hx(ctor+20),'register_target':hx((ctor+25+u32(b,p+21))&0xffffffff)})
    dev=repo/PE_PATH.parents[1]; lib=dev/'big_res_packed/entities/common/Lib'; selected_stdlib={}
    for mod,tokens in [('webbrowser',['startfile','os','open','WindowsDefault']),('subprocess',['_subprocess','CreateProcess','Popen']),('os',['nt','startfile','popen','system'])]:
        file=lib/(mod+'.pyc'); data=file.read_bytes(); selected_stdlib[mod]={t:[hx(m.start()) for m in re.finditer(re.escape(t.encode()),data) if m.start()>=5 and data[m.start()-5:m.start()-4] in (b't',b's',b'u') and u32(data,m.start()-4)==len(t)] for t in tokens}
    landmarks={}
    for group,sites in LANDMARKS.items():
        landmarks[group]=[]
        for va in sites:
            pos=im.off(va); _,_,mn,op=next(ranges.cs.disasm_lite(b[pos:pos+15],va,count=1))
            landmarks[group].append({'va':hx(va),'file_offset':hx(pos),'op':mn+' '+op})
    literals={hx(va):im.z(va) for va in (0x8a86b4,0x8a94ec,0x8aeac0,0x8aeaa8,0x8ca7c0,0x8c6690,0x8d9bc8,0x8b03f0,0x8deb54,0x8d5abc,0x8debac,0x8dec08,0x8debec,0x986558,0x986540,0x986d4c)}
    browser=(lib/'webbrowser.pyc').read_bytes(); at=0x3b55
    # Fixed-offset observations, not unmarshalling: CPython 2.5 code-string pattern, then an inline attribute name in its three-name tuple.
    opcode_window=bytes.fromhex('7400006901007c01008301000174020053')
    if not (browser[:4]==bytes.fromhex('b3f20d0a') and browser[at-5:at]==b's'+struct.pack('<I',len(opcode_window)) and browser[at:at+17]==opcode_window and browser[0x3b6c:0x3b75]==bytes.fromhex('280300000052230000') and browser[0x3b76:0x3b84]==b't\x09\x00\x00\x00startfile'):
        raise ValueError('packed browser record window changed')
    result={'revision':REV,'image':PE_PATH.as_posix(),'sha256':DIGEST,'image_base':hx(im.base),'range_index_sha256':digest(tsv),'ranges_source':W0.as_posix(),'notation':'Preferred image VAs (file offsets where specified). Encoding-only rows have no W0 boundary validation. Register loads are not calls; rel32 includes tails and is not exhaustive. Method rows and string hits do not imply invocation.','imports':host,'selected_rel32_edges':edges,'builtin_methods':tables,'BigWorld_CRT_patterns':mw,'instruction_landmarks':landmarks,'selected_literals':literals,'application_scope':'Storm Hawks Sky Race/dev/res; .py lexical token hits include comments, .pyc only exact sized s/t/u byte-patterns (not instructions). No dynamic-name exclusion.','application_tokens':TOKENS,'application':script_scan(dev/'res'),'packed_script_scope':(dev/'big_res_packed').relative_to(repo).as_posix(),'packed_scripts':script_scan(dev/'big_res_packed'),'packed_stdlib_scope':lib.relative_to(repo).as_posix(),'packed_stdlib_exact_sized_tokens':selected_stdlib,'loose_pyd_paths':sorted(p.relative_to(repo).as_posix() for p in dev.rglob('*') if p.suffix.lower()=='.pyd' and p.is_file())}
    result['token_scan_exclusion']='keys.py / keys.pyc excluded by filename; other file types are not scanned.'
    d=im.off(im.import_dir); descriptors=[]
    while (name_rva:=u32(b,d+12)):
        descriptors.append({'descriptor_va':hx(im.import_dir+d-im.off(im.import_dir)),'name':im.z(im.base+name_rva)})
        d+=20
    result['ordinary_import_descriptors']=descriptors
    result['delay_directory_rva_and_size']=[hx(x) for x in im.delay_dir]
    result['extension_dispatch']={'suffix_row_va':'0x8d9b24','suffix':im.z(u32(b,im.off(0x8d9b24))),'type':u32(b,im.off(0x8d9b2c)),'type3_case_va':hx(u32(b,im.off(0x6f8418+2*4)))}
    result['packed_browser_call']={'file':(lib/'webbrowser.pyc').relative_to(repo).as_posix(),'sha256':digest(browser),'magic':browser[:4].hex(),'code_file_offset':hx(at),'call_file_offset':hx(at+9),'attribute_name_file_offset':'0x3b7b','argument_count':1,'ops':'LOAD_GLOBAL 0; LOAD_ATTR 1 (startfile); LOAD_FAST 1; CALL_FUNCTION 1; POP_TOP; LOAD_GLOBAL 2; RETURN_VALUE','bounds':'Class name token WindowsDefault at 0x3af5; runtime binding of global #0 and selected browser not proven.'}
    return result


def main():
    ap=argparse.ArgumentParser(description=__doc__); ap.add_argument('repo',type=Path); ap.add_argument('output',type=Path); a=ap.parse_args()
    result=collect(a.repo); a.output.mkdir(parents=True,exist_ok=True)
    (a.output/'boundaries.json').write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8')
    print('Collected',len(result['imports']),'named imports and',len(result['selected_rel32_edges']),'selected direct rel32 encodings')


if __name__=='__main__': main()
