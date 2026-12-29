"""Invented Win64 metadata; no compiler, loader, process, client, or P-Code execution."""
from importlib.util import module_from_spec, spec_from_file_location
from pathlib import Path
import hashlib
import struct
import sys
import unittest

sp = spec_from_file_location('table_link', Path(__file__).resolve().parents[1]/'tools/lift/whole/table_link.py')
a = module_from_spec(sp)
sys.modules[sp.name] = a
sp.loader.exec_module(a)

BASE = 0x180000000
GUEST = 0x120010
FN = 'fn_00120010'
PART = 'part_00120060'
UNIT = 'bands/00120000.cpp'
OBJS = {'program.cpp':'CMakeFiles/skyrace-offline.dir/generated/program.cpp.obj',
        UNIT:'CMakeFiles/skyrace-offline.dir/generated/'+UNIT+'.obj'}
PACK = (GUEST+0x22,GUEST+0x28,GUEST+0x22)
PC1, PC2 = GUEST+8, GUEST+0x52
H1,H2,HELP,INDEX,ROOT,SIZE = 0x1020,0x1080,0x1200,0x1390,0x1160,0x13d0
# Contents of the reviewed, wholly invented Clang fixture's helper. The fake
# link below resolves every displacement at a different address from the sample.
HELPER_BYTES = bytes.fromhex('''
48 81 ec c8 00 00 00 48 89 8c 24 b8 00 00 00 89 94 24 b4 00 00 00 44 89 84 24 b0 00 00 00 44 89 8c 24 ac 00 00 00
48 8b 94 24 b8 00 00 00 44 8b 84 24 b4 00 00 00 48 8d 4c 24 40 41 b9 07 00 00 00 e8 0a 04 00 00 83 bc 24 ac 00 00 00 1c
77 19 8b 84 24 ac 00 00 00 83 e0 03 83 f8 00 75 0a 83 bc 24 ac 00 00 00 10 75 3c b9 10 00 00 00 e8 8d 46 00 00 48 89 c1
c7 01 06 00 00 00 8b 84 24 b4 00 00 00 89 41 04 c7 41 08 00 00 00 00 c7 41 0c 00 00 00 00 48 8d 15 f5 0a 03 00 31 c0 41
89 c0 e8 7b 48 00 00 8b 94 24 ac 00 00 00 48 8d 4c 24 40 41 b8 04 00 00 00 e8 54 04 00 00 48 89 44 24 38 48 8b 44 24 38
48 89 44 24 28 48 8d 0d e6 0a 03 00 e8 09 06 00 00 48 89 c1 48 8b 44 24 28 48 39 c8 72 3c b9 10 00 00 00 e8 12 46 00 00 48
89 c1 c7 01 06 00 00 00 8b 84 24 b4 00 00 00 89 41 04 c7 41 08 00 00 00 00 c7 41 0c 00 00 00 00 48 8d 15 7a 0a 03 00 31 c0
41 89 c0 e8 00 48 00 00 48 8b 54 24 38 48 8d 0d 8c 0a 03 00 e8 bf 05 00 00 8b 00 89 44 24 34 48 8d 4c 24 40 e8 df 05 00 00
8b 84 24 b0 00 00 00 89 84 24 c0 00 00 00 8b 44 24 34 89 84 24 c4 00 00 00 48 8b 84 24 c0 00 00 00 48 81 c4 c8 00 00 00 c3
''')
ACCESS = bytes.fromhex('48 83 ec 10 48 89 4c 24 08 48 89 14 24 48 8b 44 24 08 48 8b 0c 24 48 c1 e1 02 48 01 c8 48 83 c4 10 c3')
RUNTIME = {0x1400:'pcode::integer::Step::Step(pcode::integer::Machine&, unsigned int, unsigned char)',
           0x1410:'__cxa_allocate_exception', 0x1420:'__cxa_throw', 0x1430:'pcode::integer::Step::reg(unsigned int, unsigned int) const',
           0x1440:'pcode::integer::Step::retire()'}
ARRAY,BLOCKS,EDGES,PROG = 0x3020,0x3040,0x3090,0x30f0
EDGE = struct.pack('<QQQI4xQQQ',0x9304,0x9508,0x9309,0,0,0,0)
BLOCK_ROWS = [(GUEST,GUEST+0x50,GUEST,FN),(GUEST+0x50,GUEST+0x80,GUEST,PART)]
P4 = lambda x: struct.pack('<I',x)
REL = lambda op, dest, here: op+struct.pack('<i', dest-here-len(op)-4)

def selected():
    return [dict(pc=hex(pc), owner=hex(GUEST), cmp=hex(pc-5), ja=hex(pc-2), default=hex(GUEST+0x20),
                 reg=hex(reg), table='0x130000', targets=','.join(map(hex,PACK))) for pc, reg in [(PC1,0),(PC2,28)]]


def program():
    return ('static constinit const Block blocks[] = {\n'+''.join(f'{{{lo:#x},{hi:#x},{owner:#x},&{n}}},\n'
            for lo,hi,owner,n in BLOCK_ROWS)+'};\nstatic constinit const std::array<CallEdge,1> edges{{\n{0x9304,0x9508,0x9309},\n}};\n'
            +f'static constinit const Program client{{{GUEST:#x},blocks,edges}};\nconst Program& program() {{ return client; }}\n}}\n')


def layout_mutation(img, sec, offset, data):
    at = {'.text':0x400,'.rdata':0xc00,'.pdata':0xe00,'.reloc':0x1000}[sec]+offset
    img[at:at+len(data)] = data


def row(va,size,align,name):
    return f'{va:08x} {size:08x}   {align}   {name}'


def host():
    data = bytearray(0x1200)
    data[:2] = b'MZ'
    struct.pack_into('<I',data,0x3c,0x80)
    data[0x80:0x86] = b'PE\0\0\x64\x86'
    struct.pack_into('<H',data,0x86,4)
    struct.pack_into('<H',data,0x94,240)
    p = 0x98
    struct.pack_into('<H',data,p,0x20b)
    struct.pack_into('<Q',data,p+24,BASE)
    struct.pack_into('<II',data,p+56,0x6000,0x400)
    struct.pack_into('<I',data,p+108,16)
    struct.pack_into('<II',data,p+112+3*8,0x4000,60)
    struct.pack_into('<II',data,p+112+5*8,0x5000,12)
    for i,s in enumerate([('.text',0x1000,0x60000020),('.rdata',0x3000,0x40000040),('.pdata',0x4000,0x40000040),
                          ('.reloc',0x5000,0x42000040)]):
        n,va,flags=s
        size, off = ((0x800,0x400),(0x200,0xc00),(0x200,0xe00),(0x200,0x1000))[i]
        struct.pack_into('<8sIIII12xI',data,p+240+i*40,n.encode(),size,va,size,off,flags)
    def text(va,x):
        layout_mutation(data,'.text',va-0x1000,x)
    def rdata(va,x):
        layout_mutation(data,'.rdata',va-0x3000,x)
    calls, ends = [], []
    for h, pc, reg in ((H1,PC1,0),(H2,PC2,28)):
        # One short frame, one long: use the incoming RCX saved by this particular block.
        s = 0x20 if h==H1 else 0xd0
        save = b'\x48\x89\x4c\x24'+bytes([s]) if s<128 else b'\x48\x89\x8c\x24'+P4(s)
        take = b'\x48\x8b\x4c\x24'+bytes([s]) if s<128 else b'\x48\x8b\x8c\x24'+P4(s)
        prologue = (b'\x48\x83\xec\x40' if h==H1 else b'\x48\x81\xec'+P4(0x100))+save
        args = [take,b'\xba'+P4(pc),b'\x41\xb8'+P4(GUEST),b'\x45\x31\xc9' if reg==0 else b'\x41\xb9'+P4(reg)]
        code=prologue+b'\x90'*3+b''.join(args if h==H1 else reversed(args))
        call = h+len(code)
        calls.append(call)
        store = b'\x48\x89\x44\x24\x30'
        epilogue = b'\x48\x8b\x44\x24\x30'+(b'\x48\x83\xc4\x40' if h==H1 else b'\x48\x81\xc4'+P4(0x100))+b'\xc3'
        arm = code+REL(b'\xe8',HELP,call)+store+b'\xeb\x02'+b'\x90\x90'+epilogue
        text(h,arm)
        ends.append(h+len(arm))
    helper = bytearray(HELPER_BYTES)
    for disp,addr in ((0x42,0x1400),(0x6f,0x1410),(0x97,0x3170),(0xa1,0x1420),(0xb8,0x1430),(0xce,ARRAY),
                      (0xd3,SIZE),(0xea,0x1410),(0x112,0x3170),(0x11c,0x1420),(0x128,ARRAY),(0x12d,INDEX),(0x13d,0x1440)):
        struct.pack_into('<i',helper,disp,addr-(HELP+disp+4))
    text(HELP,helper)
    text(INDEX,ACCESS)
    text(SIZE,b'\x50\x48\x89\x0c\x24\xb8'+P4(3)+b'\x59\xc3')
    text(ROOT,REL(b'\x48\x8d\x05',PROG,ROOT)+b'\xc3')
    rdata(ARRAY,struct.pack('<3I',*PACK))
    rdata(BLOCKS,b''.join(a.BLOCK.pack(lo,hi,owner,BASE+h) for (lo,hi,owner,_),h in zip(BLOCK_ROWS,(H1,H2))))
    rdata(EDGES,EDGE)
    rdata(0x31b8,bytes.fromhex('0107020007011900'))
    rdata(PROG,a.CLIENT.pack(GUEST,BASE+BLOCKS,2,BASE+EDGES,1))
    bounds = [(H1,ends[0],0x31a0),(H2,ends[1],0x31ac),(HELP,HELP+len(helper),0x31b8),
              (INDEX,INDEX+len(ACCESS),0x31c0),(SIZE,SIZE+12,0x31c8)]
    layout_mutation(data,'.pdata',0,b''.join(struct.pack('<III',*r) for r in bounds))
    layout_mutation(data,'.reloc',0,struct.pack('<IIHH',0x3000,12,0xa000|(PROG-0x3000+8),0))
    band,prog=OBJS[UNIT],OBJS['program.cpp']
    mangle='_ZN5whole12table_branchIJ'+''.join('Lj%dE'%value for value in PACK)+'EEEN5pcode7integer8TransferERNS2_7MachineEjjj'
    rseg='.rdata$_ZZ'+mangle[2:]+'E7targets'
    linkmap = [row(0x1000,0x800,4096,'.text'),row(H1,H2+0x50-H1,16,band+':(.text)'),
               row(H1,0,0,a.block_symbol(FN)),row(H2,0,0,a.block_symbol(PART)),
               row(HELP,len(helper),16,band+':(.text$'+mangle+')'),row(HELP,0,0,a.spec(PACK)),
               row(INDEX,len(ACCESS),16,band+':(.text$index)'),
               row(INDEX,0,0,'std::__1::array<unsigned int, 3ull>::operator[][abi:nqe230108](unsigned long long) const'),
               row(ROOT,16,16,prog+':(.text)'),row(ROOT,0,0,'whole::program()'),
               row(0x3000,0x200,4096,'.rdata'),row(ARRAY,12,4,band+':('+rseg+')'),
               row(ARRAY,0,0,a.spec(PACK)+'::targets'),row(BLOCKS,0x100,16,prog+':(.rdata)'),
               row(BLOCKS,0,0,'whole::blocks'),row(EDGES,0,0,'whole::edges'),row(PROG,0,0,'whole::client')]
    extra = [row(SIZE,12,16,band+':(.text$size)'),row(SIZE,0,0,'std::__1::array<unsigned int, 3ull>::size[abi:nqe230108]() const'),
             row(0x1400,0x50,16,band+':(.text$runtime)'),*(row(v,0,0,n) for v,n in RUNTIME.items())]
    linkmap[10:10] = extra
    linkmap += [row(0x3170,0x10,8,band+':(.rdata$info)'),row(0x3170,0,0,'typeinfo for pcode::integer::Fault'),
                row(0x31b8,8,4,band+':(.xdata$'+mangle+')'),row(0x4000,0x200,4096,'.pdata'),
                row(0x4018,12,4,band+':(.pdata$'+mangle+')')]
    return data,linkmap,calls


def inspect(data,linkmap,rows=None):
    evidence = a.active_cpp(program(), selected() if rows is None else rows)
    return a.physical(a.Image(data),linkmap,*evidence,OBJS)


class TableLink(unittest.TestCase):
    def test_binds_distinct_calls_and_shared_specialization_with_duplicate_words(self):
        data,linkmap,calls=host()
        proof=inspect(data,linkmap)
        self.assertEqual(proof['specializations'],1)
        self.assertEqual((proof['edges'],proof['edges_rva'],proof['edges_sha']), (1,hex(EDGES),hashlib.sha256(EDGE).hexdigest()))
        array_sha = hashlib.sha256(struct.pack('<3I',*PACK)).hexdigest()
        for pc,call,n,reg in zip((PC1,PC2),calls,(FN,PART),(0,28)):
            self.assertEqual(proof['calls'][hex(pc)],dict(call_rva=hex(call),block=n,owner=hex(GUEST),reg=hex(reg),
                specialization_rva=hex(HELP),targets_rva=hex(ARRAY),words=3,targets_sha256=array_sha))

    def test_coincident_identical_lld_rows_are_not_a_second_symbol(self):
        data,linkmap,_ = host()
        for i in (9,7,5,2):
            linkmap.insert(i,linkmap[i])
        self.assertEqual(inspect(data,linkmap)['specializations'],1)

    def test_refuses_changed_sources_members_and_array(self):
        for key,replacement in [('pc',hex(PC1+1)),('owner',hex(GUEST+1)),('reg','0x4'),('default','0x76540'),
                                ('targets', ','.join(map(hex,reversed((PACK[1],PACK[0],PACK[2])))))]:
            with self.subTest(key=key):
                data,linkmap,_=host(); rows=selected(); rows[0][key]=replacement
                with self.assertRaises(a.Refused): inspect(data,linkmap,rows)
        for title,sec,where,raw in [
            ('declaration only, active client replaced','.text',ROOT-0x1000+3,P4(0)),
            ('active owner wrong','.rdata',BLOCKS-0x3000+8,P4(GUEST+1)),
            ('active fn points to a different region','.rdata',BLOCKS-0x3000+16,struct.pack('<Q',BASE+H2)),
            ('right target multiset, wrong order','.rdata',ARRAY-0x3000,struct.pack('<3I',PACK[1],PACK[0],PACK[2])),
            ('decoy words/array; active LEA elsewhere','.text',HELP-0x1000+0x128,P4(ARRAY+12-HELP-0x12c)),
            ('bound check removed','.text',HELP-0x1000+0xe2,b'\x90\x90'),
            ('stale read-only extent','.text',SIZE-0x1000+6,P4(5)),
            ('element accessor uses wrong scale','.text',INDEX-0x1000+24,b'\x03'),
            ('array relocates despite read-only section','.reloc',8,struct.pack('<H',0xa000|(ARRAY-0x3000-6))),
            ('wrong element accessor','.text',HELP-0x1000+0x12d,P4(INDEX+1-(HELP+0x131))),
            ('dormant .text after end of actual function','.pdata',4,P4(H1+12)),
            ('unwind info belongs to different specialization','.pdata',24+8,P4(0x31a0)),
            ('specialization unwind body is not the reviewed frame','.rdata',0x1b8,b'\x02'),
        ]:
            with self.subTest(title=title):
                data,linkmap,_=host(); layout_mutation(data,sec,where,raw)
                with self.assertRaises(a.Refused): inspect(data,linkmap)

    def test_refuses_foreign_or_repeated_control_transfers(self):
        for kind in ['jmp','extra','interior call','interior jcc','missing','wrong spill','wrong owner','folded host','not a host','discard result','wrong result slot','epilogue bypass']:
            with self.subTest(kind=kind):
                data,linkmap,calls=host()
                at=calls[0]-0x1000
                if kind=='jmp': layout_mutation(data,'.text',at,b'\xe9')
                elif kind=='extra': layout_mutation(data,'.text',0x1c0,REL(b'\xe8',HELP,0x11c0))
                elif kind=='interior call': layout_mutation(data,'.text',0x1c0,REL(b'\xe8',HELP+0x125,0x11c0))
                elif kind=='interior jcc': layout_mutation(data,'.text',0x1c0,REL(b'\x0f\x85',HELP+0x125,0x11c0))
                elif kind=='missing': layout_mutation(data,'.text',at,b'\x90'*5)
                elif kind=='wrong spill': layout_mutation(data,'.text',at-3-6-5-1,b'\x28')
                elif kind=='wrong owner': layout_mutation(data,'.text',at-3-4,P4(GUEST+1))
                elif kind=='discard result': layout_mutation(data,'.text',at+5,b'\x90'*5)
                elif kind=='wrong result slot': layout_mutation(data,'.text',at+9,b'\x38')
                elif kind=='epilogue bypass': layout_mutation(data,'.text',at+11,b'\x03')
                elif kind=='folded host': linkmap.insert(3,row(H1,0,0,'another(whole::Client&, unsigned int)'))
                else: linkmap[1]=linkmap[1].replace(OBJS[UNIT],'not-the-active-object.obj')
                with self.assertRaises(a.Refused): inspect(data,linkmap)

    def test_excludes_separate_loader_written_slots_in_immutable_data(self):
        for name in ('import thunk', 'TLS index', 'edge relocation', 'caller relocation', 'hidden load-config fields'):
            with self.subTest(name=name):
                data,linkmap,_=host()
                if name == 'import thunk':
                    struct.pack_into('<II',data,0x98+112+8,0x3180,40)
                    layout_mutation(data,'.rdata',0x180,struct.pack('<IIIII',0x31c0,0,0,0x31d0,ARRAY))
                    layout_mutation(data,'.rdata',0x1c0,struct.pack('<QQ',0x31e0,0))
                elif name == 'TLS index':
                    struct.pack_into('<II',data,0x98+112+9*8,0x3180,40)
                    layout_mutation(data,'.rdata',0x190,struct.pack('<Q',BASE+ARRAY+4))
                elif name == 'edge relocation':
                    layout_mutation(data,'.reloc',8,struct.pack('<H',0xa000|(EDGES-0x3000)))
                elif name == 'caller relocation':
                    layout_mutation(data,'.reloc',0,struct.pack('<IIHH',0x1000,12,0xa000|(H1-0x1000),0))
                else:
                    struct.pack_into('<II',data,0x98+112+10*8,0x3180,40)
                with self.assertRaises(a.Refused): inspect(data,linkmap)

    def test_target_cases_are_active_in_the_named_function(self):
        site = a.Site(PC1,GUEST,0,PACK,FN,UNIT)
        wanted = {PC1:(FN,site), GUEST+0x22:(FN,None), GUEST+0x28:(FN,None)}
        before = f'Transfer {FN}([[maybe_unused]] Client& m,u32 pc) {{\nswitch(pc) {{\n'
        cases = (f'case {PC1:#x}:\n// guest {PC1:#x} size=7 ops=4 kind=switch\nreturn table_branch<'
                 + ','.join(map(hex,PACK))+f'>(m,{PC1:#x},{GUEST:#x},0x0);\n'
                 +f'case {GUEST+0x22:#x}:\ncase {GUEST+0x28:#x}:\n')
        end = 'default: return stop(pc,"dispatch","unaligned instruction");\n}\n}\n'
        a.bind_band((before+cases+end).encode(),wanted)
        for bad in (before.replace(FN,PART)+cases+end, before+end+cases, before+cases.replace('0x0);','0x4);')+end,
                    before+cases.replace(f'case {GUEST+0x22:#x}:\n','')+end):
            with self.assertRaises(a.Refused): a.bind_band(bad.encode(),wanted)

    def test_refuses_writable_unbacked_or_aliased_array(self):
        for kind in ['writable','raw alias','truncated','foreign contribution','substituted signature','unknown helper','conflicting duplicate']:
            with self.subTest(kind=kind):
                data,linkmap,_=host()
                if kind=='writable': struct.pack_into('<I',data,0x98+240+40+36,0xc0000040)
                elif kind=='raw alias': struct.pack_into('<I',data,0x98+240+40+20,0x400)
                elif kind=='truncated': linkmap[19]=linkmap[19].replace('0000000c','00000008',1)
                elif kind=='foreign contribution': linkmap[19]=linkmap[19].replace(OBJS[UNIT],OBJS['program.cpp'])
                elif kind=='substituted signature': linkmap[5]=linkmap[5].replace('Machine&','Machine const&')
                elif kind=='unknown helper': linkmap.insert(6,row(HELP+32,0,0,a.spec((3,2))))
                else: linkmap.insert(21,row(ARRAY+4,0,0,a.spec(PACK)+'::targets'))
                with self.assertRaises(a.Refused): inspect(data,linkmap)

if __name__=='__main__':
    unittest.main()
