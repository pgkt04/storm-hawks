"""Adversarial, invented metadata and publication controls. No decoder, machine or guest execution."""
from dataclasses import replace
import json
from pathlib import Path
import struct
import sys
from tempfile import TemporaryDirectory
import unittest

sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'tools/lift/whole'))
import switch_proof as s


BASE=0x100000
LOW=BASE+0x2000
OWNER=LOW+0x10
CMP=LOW+0x30
JA=CMP+3
DEFAULT=LOW+0x28
TABLE=LOW+0xc0
TARGETS=(LOW+0x61,LOW+0x63,LOW+0x61)
OTHER=LOW+0x90
GAP=(LOW+0xb0,LOW+0xe0)


def text_pe(words=TARGETS,flags=0x60000020):
    # File offset != RVA. The raw padding after the virtual .text limit is not part of the section.
    h=0x80; opt=h+24; size=224; sec=opt+size; raw=0x240
    buf=bytearray(raw+0x200); buf[:2]=b'MZ'; struct.pack_into('<I',buf,60,h)
    buf[h:h+4]=b'PE\0\0'; struct.pack_into('<HH',buf,h+4,0x14c,1); struct.pack_into('<H',buf,h+20,size)
    struct.pack_into('<H',buf,opt,0x10b); struct.pack_into('<I',buf,opt+28,BASE)
    struct.pack_into('<8s4I',buf,sec,b'.text',0x180,LOW-BASE,0x200,raw); struct.pack_into('<I',buf,sec+36,flags)
    struct.pack_into('<'+str(len(words))+'I',buf,raw+TABLE-LOW,*words)
    struct.pack_into('<I',buf,raw+0x103,JA+1)
    return bytes(buf)


def ownership(first_stop=LOW+0x7f,thunk=0,second=OTHER):
    hdr='entry_va\tname\tthunk\tname_source\tbody_byte_count\tinclusive_ranges\n'
    data=hdr+f'{OWNER:x}\ta\t{thunk}\tDEFAULT\t{first_stop-OWNER+1}\t{OWNER:x}-{first_stop:x}\n'
    data+=f'{second:x}\tb\t0\tDEFAULT\t16\t{second:x}-{second+15:x}\n'
    return s.Ownership(data.encode('ascii'))


def gaps(im,lo=GAP[0],hi=GAP[1]):
    data=im.text(lo,hi-lo); raw=f'{s.GAP_HDR}\n{lo:#x}\t{hi:#x}\t{hi-lo}\t{s.sha(data)}\n'.encode('ascii')
    return s.Gaps(raw,data,im)


def evidence(ja_size=2,reg=4,limit=2,default=DEFAULT):
    pc=JA+ja_size
    c=s.Site(CMP,3,10,OWNER,'CMP','native'); j=s.Site(JA,ja_size,3,OWNER,'JA','branch',default)
    t=s.Site(pc,7,4,OWNER,'JMP','stop',0,'indirect-or-local-branch')
    raw_cmp=bytes((0x83,0xf8+reg//4,limit)); disp=(default-pc).to_bytes(1 if ja_size==2 else 4,'little',signed=True)
    raw_ja=(b'\x77' if ja_size==2 else b'\x0f\x87')+disp
    raw_jmp=bytes((0xff,0x24,0x85+2*reg))+TABLE.to_bytes(4,'little')
    return c,j,t,raw_cmp,raw_ja,raw_jmp


def listing(c):
    # Authored separately from the checker's graph builder; locations, selector and table all invented.
    cmp='''["COPY",["unique",400128,4],[["register",4,4]]];["INT_LESS",["register",512,1],[["unique",400128,4],["const",2,4]]];["INT_SBORROW",["register",523,1],[["unique",400128,4],["const",2,4]]];["INT_SUB",["unique",400640,4],[["unique",400128,4],["const",2,4]]];["INT_SLESS",["register",519,1],[["unique",400640,4],["const",0,4]]];["INT_EQUAL",["register",518,1],[["unique",400640,4],["const",0,4]]];["INT_AND",["unique",301056,4],[["unique",400640,4],["const",255,4]]];["POPCOUNT",["unique",301312,1],[["unique",301056,4]]];["INT_AND",["unique",301568,1],[["unique",301312,1],["const",1,1]]];["INT_EQUAL",["register",514,1],[["unique",301568,1],["const",0,1]]]'''
    ja='''["BOOL_OR",["unique",98048,1],[["register",512,1],["register",518,1]]];["BOOL_NEGATE",["unique",98560,1],[["unique",98048,1]]];["CBRANCH",null,[["ram",DEFAULT,4],["unique",98560,1]]]'''.replace('DEFAULT',str(DEFAULT))
    jmp='''["INT_MULT",["unique",27904,4],[["register",4,4],["const",4,4]]];["INT_ADD",["unique",28416,4],[["const",TABLE,4],["unique",27904,4]]];["LOAD",["unique",94720,4],[["space","ram",0],["unique",28416,4]]];["BRANCHIND",null,[["unique",94720,4]]]'''.replace('TABLE',str(TABLE))
    def row(pc,n,m,ops): return json.dumps([pc,n,m,[json.loads(x) for x in ops.split(';')]],separators=(',',':')).encode('ascii')
    return {CMP:(row(CMP,3,'CMP',cmp),b'',8),JA:(row(JA,2,'JA',ja),b'',8),c.pc:(row(c.pc,7,'JMP',jmp),b'\x04',8)}


def landing(c,sites,expected=None):
    lookup={p:s.Site(p,2,0,c.owner,'MOCK','native') for p in sites}
    actual={p:(s.encode([p,2,'MOCK',[]]),b'',0) for p in sites}
    if expected is not None: actual[sites[-1]]=expected
    return lookup,actual


class ByteAndOperandControls(unittest.TestCase):
    def test_signed_immediate_and_ja(self):
        for size in (2,6):
            for reg in (0,4,8,12,20,24,28):
                c=s.trio(*evidence(size,reg,127)); self.assertEqual((c.count,c.reg,c.default,c.table),(128,reg,DEFAULT,TABLE))
        for limit in (0,128,255):
            with self.subTest(limit=limit), self.assertRaisesRegex(s.Held,'signed-limit'): s.trio(*evidence(limit=limit))

    def test_substituted_flag_width_owner_and_target(self):
        c,j,t,a,b,z=evidence()
        for sample in ((c,j,t,a,b,b'\xff\x24\xa5'+z[3:]),(c,j,t,a,b,b'\xff\x24\x4d'+z[3:]),
                       (c,j,t,a[:1]+b'\xfa'+a[2:],b,z),(c,j,t,a,b'\x73'+b[1:],z),
                       (c,replace(j,target=j.target+256),t,a,b,z),(replace(c,pc=c.pc-1),j,t,a,b,z),
                       (c,j,replace(t,owner=OTHER),a,b,z),(c,j,replace(t,reason='gated'),a,b,z),
                       (c,j,t,a,b,z+b'\0'),(replace(c,size=2),j,t,a,b,z)):
            with self.subTest(sample=sample[-3:]), self.assertRaises(s.Held): s.trio(*sample)

    def test_graph_mutations_and_selector_separation(self):
        c=s.trio(*evidence()); a=listing(c); s.check_graph(c,a)
        for pc,before,after in ((CMP,b'INT_LESS',b'INT_SLESS'),(CMP,b'["register",4,4]',b'["register",4,1]'),
                               (CMP,b'["const",2,4]',b'["const",2,1]'),(JA,b'BOOL_OR',b'BOOL_AND'),
                               (JA,str(DEFAULT).encode(),str(DEFAULT+1).encode()),(JA,b'98560,1]]]]',b'98048,1]]]]'),
                               (c.pc,b'["const",4,4]',b'["const",2,4]'),(c.pc,b'94720,4]',b'94720,8]'),
                               (c.pc,b'"space","ram",0',b'"space","stack",0'),(c.pc,b'BRANCHIND',b'BRANCH'),
                               (c.pc,b'28416,4]',b'27904,4]')):
            raw,w,i=a[pc]; self.assertIn(before,raw); bad={**a,pc:(raw.replace(before,after,1),w,i)}
            with self.subTest(pc=pc,before=before), self.assertRaisesRegex(s.Held,'typed-'): s.check_graph(c,bad)
        raw,_,i=a[c.pc]
        for width in (b'',b'\x08',b'\x04\x04'):
            with self.subTest(width=width), self.assertRaisesRegex(s.Held,'selector-width-JMP'):
                s.check_graph(c,{**a,c.pc:(raw,width,i)})

    def test_width_offset_not_load_or_word_width(self):
        c=s.trio(*evidence()); a=listing(c)
        prior=b'[40,1,"X",[["STORE",null,[["space","ram",0]]],["STORE",null,[["space","ram",0]]]]]\n'
        rows=prior+b''.join(v[0]+b'\n' for v in a.values())
        # Other band bytes [8,8] precede this member; two local markers precede the JMP.
        side=bytes((8,8,4,8,4,8)); caught=s.select_band(rows,[39,*sorted(a),c.pc+1],side,2,3)
        self.assertEqual(caught[c.pc][1:],(b'\x04',4)); self.assertNotIn(39,caught); s.check_graph(c,caught)
        drift=s.select_band(rows,sorted(a),side,3,3)
        with self.assertRaisesRegex(s.Held,'selector-width-JMP'): s.check_graph(c,drift)
        with self.assertRaisesRegex(ValueError,'selector count'): s.select_band(rows,sorted(a),side,2,2)


class ExtentAndDestinationControls(unittest.TestCase):
    def test_original_extent_and_order_including_duplicates(self):
        c=s.trio(*evidence()); im=s.Original(text_pe()); o=ownership(); g=gaps(im)
        self.assertEqual(s.table(c,im,g,o),TARGETS); self.assertEqual(im.absolute_words({JA+1}),{JA+1:[LOW+0x103]})
        for change in ({'table':TABLE+1},{'count':129},{'count':1},{'table':LOW+0x180-8},{'table':2**32-4}):
            with self.subTest(change=change),self.assertRaises(s.Held): s.table(replace(c,**change),im,g,o)
        with self.assertRaisesRegex(s.Held,'unlisted-unowned'): s.table(c,im,gaps(im,hi=TABLE+11),o)
        with self.assertRaisesRegex(s.Held,'unlisted-unowned'): s.table(c,im,g,ownership(first_stop=TABLE+1,second=LOW+0x110))
        with self.assertRaisesRegex(ValueError,'readonly'): s.Original(text_pe(flags=0xe0000020))
        with self.assertRaisesRegex(ValueError,'outside initialized'): im.text(im.high,4)

    def test_next_word_is_other_table_not_permission(self):
        c=s.trio(*evidence()); im=s.Original(text_pe((*TARGETS,JA,OTHER))); o=ownership(); g=gaps(im)
        self.assertEqual(s.table(c,im,g,o),TARGETS)
        self.assertEqual(s.table(replace(c,table=TABLE+12,count=2),im,g,o),(JA,OTHER))
        self.assertNotIn(hex(JA).encode()+b',',c.row(TARGETS).rsplit(b'\t',1)[1])

    def test_active_case_cannot_borrow_another_dispatch_block(self):
        site=s.Site(OWNER,2,0,OWNER,'MOCK','native'); name=f'fn_{OWNER:08x}'
        program=('static constinit const Block blocks[] = {\n'+f'{{{OWNER:#x},{OWNER+2:#x},{OWNER:#x},&{name}}},\n'+
                 '};\nstatic constinit const std::array<CallEdge,0> edges{{\n').encode()
        path=f'bands/{OWNER & ~65535:08x}.cpp'; head=f'Transfer {name}([[maybe_unused]] Client& m,u32 pc) {{\nswitch(pc) {{\n'.encode()
        point=f'case {OWNER:#x}:\n// guest {OWNER:#x} size=2 ops=0 kind=native\n'.encode(); tail=b'default: return stop(pc,"dispatch","unaligned instruction");\n}\n}\n'
        with TemporaryDirectory(dir=Path(__file__).resolve().parent) as td:
            p=Path(td); (p/'bands').mkdir(); file=p/path
            file.write_bytes(head+point+tail)
            self.assertEqual(s.active_cases(program,p,{path:s.sha(file.read_bytes())},{OWNER:site}),{OWNER:name})
            file.write_bytes(head+tail+b'Transfer decoy {\n'+point+tail)
            with self.assertRaisesRegex(ValueError,'active case mismatch'):
                s.active_cases(program,p,{path:s.sha(file.read_bytes())},{OWNER:site})

    def test_targets_are_instruction_starts_in_complete_body(self):
        c=s.trio(*evidence()); o=ownership(); addrs=(c.default,*TARGETS); lookup,actual=landing(c,addrs)
        s.destinations(c,TARGETS,lookup,o,actual,{c.pc,JA,CMP},set())
        for t in ((TARGETS[0]+1,*TARGETS[1:]),(TABLE,*TARGETS[1:]),(OWNER,*TARGETS[1:]),(OTHER,*TARGETS[1:]),(JA,*TARGETS[1:])):
            ext_lookup,ext_actual=landing(c,(c.default,*t)); merged={**lookup,**ext_lookup}; rows={**actual,**ext_actual}
            if t[0] in (TARGETS[0]+1,TABLE): merged.pop(t[0])
            with self.subTest(target=t[0]),self.assertRaises(s.Held): s.destinations(c,t,merged,o,rows,{JA},set())
        with self.assertRaisesRegex(s.Held,'destination-owner'): s.destinations(c,TARGETS,lookup,ownership(first_stop=TARGETS[1]),actual,set(),set())
        with self.assertRaisesRegex(s.Held,'protected-destination'): s.destinations(c,TARGETS,lookup,o,actual,set(),{c.default+1})
        with self.assertRaisesRegex(s.Held,'destination-owner'): s.destinations(c,TARGETS,lookup,ownership(thunk=1),actual,set(),set())
        b={**lookup,TARGETS[0]:replace(lookup[TARGETS[0]],owner=OTHER)}
        with self.assertRaisesRegex(s.Held,'destination-owner'): s.destinations(c,TARGETS,b,o,actual,set(),set())
        b={**actual,TARGETS[0]:(s.encode([TARGETS[0],3,'MOCK',[]]),b'',0)}
        with self.assertRaisesRegex(s.Held,'destination-listing-ledger'): s.destinations(c,TARGETS,lookup,o,b,set(),set())


class PublicationControls(unittest.TestCase):
    def setUp(self):
        self.c=c=s.trio(*evidence()); self.row=c.row(TARGETS); self.keep={c.pc:self.row}
        self.generator=s.sha(b'invented generator two'); self.matcher=s.sha(b'invented matcher')
        self.raw=s.HDR+self.row; self.name=f'bands/{c.pc & ~65535:08x}.cpp'
        self.orig=s.SITE_HDR+f'{c.pc:#x}\t7\t4\t{c.owner:#x}\tJMP\tstop\t\tindirect-or-local-branch\n'.encode()
        self.old=(f'case {c.ja:#x}:\nreturn existing_ja();\ncase {c.pc:#x}:\n// guest {c.pc:#x} size=7 ops=4 kind=stop\n'
                  f'return stop({c.pc:#x},"JMP","indirect-or-local-branch"); // invented witness\ncase {DEFAULT:#x}:\nreturn later_stop();\n').encode()
        self.want=(f'case {c.ja:#x}:\nreturn existing_ja();\ncase {c.pc:#x}:\n// guest {c.pc:#x} size=7 ops=4 kind=switch\n'
                   f'return table_branch<{",".join(map(hex,TARGETS))}>(m,{c.pc:#x},{c.owner:#x},0x4);\ncase {DEFAULT:#x}:\nreturn later_stop();\n').encode()
        self.before={self.name:self.old,'sites.tsv':self.orig,'functions.tsv':f'entry_va\tstops\n{c.owner:x}\t1\n'.encode(),
                     'program.cpp':b'unchanged fake dispatcher\n','program.json':json.dumps({'kinds':{'stop':4},'stops':{'indirect-or-local-branch':2},'functions_with_stops':2}).encode()}
        self.after={**self.before,self.name:self.want,'sites.tsv':self.orig.replace(b'stop\t\tindirect-or-local-branch',b'switch\t\t'),
                    'functions.tsv':f'entry_va\tstops\n{c.owner:x}\t0\n'.encode(),'switches.tsv':self.raw,
                    'program.json':json.dumps({'kinds':{'stop':3,'switch':1},'stops':{'indirect-or-local-branch':1},'functions_with_stops':1}).encode()}

    def test_no_header_only_or_retyped_tuples(self):
        self.assertEqual(s.manifest(self.keep,self.raw),self.keep)
        for raw in (s.HDR,self.raw+self.row,self.raw.replace(b'\n',b'\r\n'),self.raw[:-1],self.raw.replace(b'0x4\t',b'0x04\t'),
                    self.raw.replace(b','.join(map(lambda p:hex(p).encode(),TARGETS)),b','.join(map(lambda p:hex(p).encode(),sorted(TARGETS))))):
            with self.subTest(raw=raw[:55]),self.assertRaises(ValueError): s.manifest(self.keep,raw)

    def write_set(self,p,files):
        p.mkdir(exist_ok=True); cat={}
        for n,v in files.items():
            path=p/n; path.parent.mkdir(parents=True,exist_ok=True); path.write_bytes(v); cat[n]=s.sha(v)
        gen='tools/lift/whole/generate.py'; src={gen:s.sha(b'invented generator one'),'other':s.sha(b'old control')}
        if 'switches.tsv' in files:
            src.update({gen:self.generator,'tools/lift/whole/switch_calls.py':self.matcher,'runs/sho-switch-data-913311e/approved.tsv':s.sha(self.raw)})
        catalog={'files':cat,'space':'invented','inputs':{'policy':s.sha(b'invented policy'),'compiler':src}}
        (p/'generated.json').write_text(json.dumps(catalog),encoding='ascii'); return catalog

    def test_projection_with_mutated_resealed_output(self):
        with TemporaryDirectory(dir=Path(__file__).resolve().parent) as tmp:
            base=Path(tmp)/'before'; post=Path(tmp)/'after'; files=self.write_set(base,self.before)
            expect=s.project(self.orig,self.keep); self.assertEqual(expect,s.sha(self.after['sites.tsv']))
            self.write_set(post,self.after)
            self.assertEqual(s.check_post(base,post,self.raw,expect,files,self.keep,self.generator,self.matcher)['switches'],1)
            with self.assertRaisesRegex(ValueError,'generator pin'):
                s.check_post(base,post,self.raw,expect,files,self.keep,s.sha(b'wrong generator'),self.matcher)
            with self.assertRaisesRegex(ValueError,'source/input pin'):
                s.check_post(base,post,self.raw,expect,files,self.keep,self.generator,s.sha(b'wrong matcher'))
            extra=post/'spurious.cpp'; extra.write_bytes(b'new unlisted source');
            with self.assertRaisesRegex(ValueError,'extra or missing post file'):
                s.check_post(base,post,self.raw,expect,files,self.keep,self.generator,self.matcher)
            extra.unlink()
            flips=[('sites.tsv',self.orig),('switches.tsv',s.HDR),('functions.tsv',self.before['functions.tsv']),
                   ('program.cpp',b'other dispatch\n'),('program.json',self.before['program.json']),
                   ('program.json',self.after['program.json'].replace(b'"switch": 1',b'"switch": true')),
                   ('program.json',self.after['program.json'].replace(b'"switch": 1',b'"switch": 2, "switch": 1')),
                   (self.name,self.want.replace(b'existing_ja()',b'skip_check()')),
                   (self.name,self.want.replace(b'later_stop()',b'grant()')),
                   (self.name,self.want.replace(hex(TARGETS[1]).encode()+b',',hex(DEFAULT).encode()+b',')),
                   (self.name,self.want.replace(b',0x4);',b',0x8);'))]
            for name,data in flips:
                with self.subTest(name=name,data=data[:25]):
                    self.write_set(post,{**self.after,name:data})
                    with self.assertRaises(ValueError): s.check_post(base,post,self.raw,expect,files,self.keep,self.generator,self.matcher)


if __name__=='__main__': unittest.main(verbosity=2)
