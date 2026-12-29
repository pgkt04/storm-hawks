"""Invented host/map data only. No instruction execution, compiler or guest image."""
from pathlib import Path
from types import SimpleNamespace
import runpy
import struct
import tempfile
import unittest

S = SimpleNamespace(**runpy.run_path(str(Path(__file__).resolve().parents[1]/'tools/lift/whole/sync_link.py')))
I = struct.Struct('<i')
U = struct.Struct('<I')


class Image:
    def __init__(self):
        self.raw=bytearray(4096)

    def data(self,a,n,section):
        lo,hi = {b'.text':(0x100,0x680),b'.rdata':(0x800,0xc00)}[section]
        if not lo<=a<=a+n<=hi: raise ValueError('outside synthetic section')
        return bytes(self.raw[a:a+n])

    def put(self,a,data): self.raw[a:a+len(data)]=data


def helper():
    def target(pe,pc):
        raw=pe.data(pc,5,b'.text')
        if raw[:1]!=b'\xe8': raise ValueError('not a direct host call')
        return pc+5+I.unpack_from(raw,1)[0]
    return SimpleNamespace(s32=lambda b,at=0:I.unpack_from(b,at)[0], dword=U.pack, target=target)


class Binding(unittest.TestCase):
    def test_import_service_pair_and_exact_tuple_ceiling(self):
        header=S.HEADER; a=S.CEILING[0].tsv(); b=S.CEILING[-1].tsv()
        self.assertEqual(S.selection((header+a+b).encode()),[S.CEILING[0],S.CEILING[-1]])
        for bad in (b+a,a+a,a.replace('semaphore_create','mutex_create'),a.replace('0xa67558','0xa6755c'),
                    b.replace('0x8a2bad','0x8a2b86'),a.replace('0x8a40b0','0x8a40fc'),a.rstrip('\n')):
            with self.subTest(bad=bad),self.assertRaises(ValueError): S.selection((header+bad).encode())

    def test_exact_owner_arm_and_ordinary_save_continuation(self):
        e=S.Effect(0x1500,0x1400,'semaphore_create','KERNEL32.dll!CreateSemaphoreA')
        src=b'\ncase 0x1500:\n// guest 0x1500 size=6 ops=4 kind=stop\nreturn stop(0x1500,"CALL","import:KERNEL32.dll!CreateSemaphoreA"); // sealed metadata\ncase 0x1506:\n'
        old,new=e.band_edit(src)
        self.assertEqual(src.replace(old,new),b'\ncase 0x1500:\n// guest 0x1500 size=6 ops=4 kind=service\nlocal_call(m,0x1500,Service::semaphore_create);\ncase 0x1506:\n')
        for bad in (src+src,src.replace(b'0x1506',b'0x1507'),src.replace(b'Semaphore',b'Mutex'),src.replace(b'case 0x1506:',b'default:')):
            with self.subTest(bad=bad),self.assertRaises(ValueError): e.band_edit(bad)

    def test_independent_pins_and_canonical_catalog(self):
        with tempfile.TemporaryDirectory() as tmp:
            root=Path(tmp)
            before={S.GEN:'0'*64,'old/stop.py':'1'*64}
            g=b'reviewed-generator'; p=b'reviewed-producer'; a=b'reviewed-approval'
            for name,data in ((S.GEN,g),(S.PROD,p),(S.W36+'/approved.tsv',a)):
                f=root/name; f.parent.mkdir(parents=True,exist_ok=True); f.write_bytes(data)
            gs,ps=S.sha(g),S.sha(p)
            with self.assertRaisesRegex(ValueError,'reviewed W36 producer'):
                S.compiler_inputs(root,before,a,gs,ps)
            # Separate fixture pin; no candidate artifact or CLI can change it.
            from unittest.mock import patch
            trust=patch.dict(S.compiler_inputs.__globals__,{'PRODUCER_SHA':ps})
            trust.start(); self.addCleanup(trust.stop)
            pins=S.compiler_inputs(root,before,a,gs,ps)
            self.assertEqual(pins['old/stop.py'],before['old/stop.py'])
            for wrongg,wrongp in ((None,ps),(gs,None),(gs,gs),(before[S.GEN],ps),(gs,gs[::-1])):
                with self.subTest(wrongg=wrongg,wrongp=wrongp),self.assertRaises(ValueError):
                    S.compiler_inputs(root,before,a,wrongg,wrongp)
            (root/S.PROD).write_bytes(b'replaced producer')
            with self.assertRaises(ValueError): S.compiler_inputs(root,before,a,gs,ps)
            post=root/'post'; post.mkdir(); (post/'controls.tsv').write_bytes(b'guarded')
            files={'controls.tsv':S.sha(b'guarded')}; catalog={'space':'fixture','files':{},'inputs':{'compiler':before}}
            published={**catalog,'files':files,'inputs':{'compiler':pins}}
            (post/'generated.json').write_bytes((S.json.dumps(published,sort_keys=True,indent=2)+'\n').encode())
            self.assertEqual(S.publication(post,catalog,files,pins),S.sha((post/'generated.json').read_bytes()))
            published['inputs']['compiler']={**pins,S.PROD:S.sha(b'replaced producer')}
            (post/'generated.json').write_bytes((S.json.dumps(published,sort_keys=True,indent=2)+'\n').encode())
            with self.assertRaises(ValueError): S.publication(post,catalog,files,pins)
            (post/'hidden.hpp').write_text('foreign')
            with self.assertRaises(ValueError): S.inventory(post,files)

    def test_separate_complete_typed_contribution(self):
        img=Image(); rows=[SimpleNamespace(pc=0x18,save=0x22,cell=0x660), SimpleNamespace(pc=0x28,save=0x32,cell=0x664)]
        packed=b''.join(struct.pack('<III',r.pc,r.save,r.cell) for r in rows); img.put(0x808,packed)
        line=b'00000808 00000018     4 CMakeFiles/skyrace-offline.dir/whole/service.cpp.obj:(.rdata$_ZN5whole15semaphore_guest5rulesE)\n'
        self.assertEqual(S.rules_object(helper(),img,line,0x808,S.SEM,rows)['bytes'],24)
        for bad in (line.replace(b'00000018',b'00000024'),line.replace(b'15semaphore',b'11mutex'),line.replace(b'/service.cpp',b'/main.cpp'),line+line.replace(b'00000808',b'00000818')):
            with self.subTest(bad=bad),self.assertRaises(ValueError): S.rules_object(helper(),img,bad,0x808,S.SEM,rows)
        img.put(0x808,packed[12:]+packed[:12]);
        with self.assertRaises(ValueError): S.rules_object(helper(),img,line,0x808,S.SEM,rows)

    def test_other_keys_cannot_enter_live_chain_interiors(self):
        # With and without the single ordinary exit push. The next genuine
        # source case, one byte after the final E8, remains a legal destination.
        for resume,save in ((0x125,0x140),(0x125,0x125)):
            allowed={1:0x110,2:resume}; allowed.update({3:save} if resume!=save else {})
            cases=[0x90,0x110,resume,save if resume!=save else 0x90,save+21]
            S.no_interior_keys(cases,0x90,0x110,save+21,allowed)
            for addr in (0x110,0x120,resume+5,save+5,save+20):
                with self.subTest(addr=addr,save=save),self.assertRaises(ValueError):
                    S.no_interior_keys([addr,*cases[1:]],0x90,0x110,save+21,allowed)
                with self.subTest(default=addr,save=save),self.assertRaises(ValueError):
                    S.no_interior_keys(cases,addr,0x110,save+21,allowed)

    def test_no_foreign_native_guard_or_interior_entry(self):
        code=bytearray(0x100); base=0x1000; target=base+0x80; windows={target:target+0x18}
        code[0x10:0x15]=b'\xe8'+I.pack(target-base-0x15)
        graph={target:base+0x10}
        S.native_ingress(code,base,windows,graph)
        for op,delta in ((b'\xe8',0),(b'\xe9',0),(b'\x0f\x85',1),(b'\xe8',0x17)):
            at=0x30; size=len(op)+4
            code[at:at+size]=op+I.pack(target+delta-base-at-size)
            with self.subTest(op=op,delta=delta),self.assertRaises(ValueError): S.native_ingress(code,base,windows,graph)
            code[at:at+size]=bytes(size)
        code[0x10:0x15]=bytes(5)
        with self.assertRaises(ValueError): S.native_ingress(code,base,windows,graph)

    def test_physical_signature_not_declaration(self):
        pe=Image(); a=0x100; table=0x800; enum={S.MUTEX:0,S.SEM:1}; h=helper()
        start=bytes.fromhex('4883ec4848894c24204889c8488944242848894c24408954243c44894424388b44243848894424304883e8010f87')
        at=a+len(start); start+=I.pack(0x2c0-(at+4))+bytes.fromhex('488b4c2430488d05')
        at=a+len(start); start+=I.pack(table-at-4)+bytes.fromhex('48630c884801c8ffe0')
        pe.put(a,start); pe.put(table,I.pack(0x180-table)+I.pack(0x1b0-table))
        for case,n in ((0x180,3),(0x1b0,4)):
            data=bytes.fromhex('488b442420c700')+U.pack(n)+bytes.fromhex('c6400400c6400501c6400600c7400804000000e9')
            pe.put(case,data+I.pack(0x270-case-len(data)-4))
        pe.put(0x270,bytes.fromhex('488b4424284883c448c3'))
        S.signatures(h,pe,a,0x300,enum)
        for ptr,byte in ((0x1b0+7,3),(0x1b0+14,1),(0x1b0+18,0),(0x1b0+29,8),(0x270+4,0x29)):
            original=pe.raw[ptr];pe.raw[ptr]=byte
            with self.subTest(ptr=ptr),self.assertRaises(ValueError): S.signatures(h,pe,a,0x300,enum)
            pe.raw[ptr]=original
        pe.put(table+4,I.pack(0x180-table))
        with self.assertRaises(ValueError): S.signatures(h,pe,a,0x300,enum)

    def test_ordinal_targets_and_common_retirement(self):
        # These are invented AMD64 byte windows and LLD labels, not guest bytes.
        import re
        pe=Image(); h=helper(); body=0x100; tbl=0x900
        h.BODY=b'body';h.MOVE=b'move';h.PRECISION=b'precision'
        h.BODY_PROLOGUE=re.compile(rb'\x48\x81\xec....\x4c\x89\x84\x24....\x48\x89\x8c\x24(?P<client>....)\x48\x89\x94\x24....\x44\x89\x8c\x24(?P<ordinal>....)',re.S)
        h.BODY_SWITCH=re.compile(rb'\x8b\x84\x24(?P<ordinal>....)\x83\xc0(?P<neg>.)\x89\xc1\x48\x89\x4c\x24(?P<idx>.)\x83\xe8(?P<max>.)\x0f\x87(?P<default>....)\x48\x8b\x4c\x24(?P=idx)\x48\x8d\x05(?P<table>....)\x48\x63\x0c\x88\x48\x01\xc8\xff\xe0',re.S)
        frame=U.pack(0x24); client=U.pack(0x30); ordinal=U.pack(0x38)
        data=b'\x48\x81\xec'+U.pack(0x88)+b'\x4c\x89\x84\x24'+U.pack(0x50)+b'\x48\x89\x8c\x24'+client+b'\x48\x89\x94\x24'+U.pack(0x40)+b'\x44\x89\x8c\x24'+ordinal
        data+=b'\x8b\x84\x24'+ordinal+bytes.fromhex('83c00089c148894c242083e8030f87')
        default_at=body+len(data); data+=I.pack(0x310-default_at-4)+bytes.fromhex('488b4c2420488d05');data+=I.pack(tbl-body-len(data)-4)+bytes.fromhex('48630c884801c8ffe0');pe.put(body,data)
        names=['move_secure','control_precision',S.MUTEX,S.SEM]; sy={h.BODY:body}; family={S.MUTEX:b'mutex',S.SEM:b'semaphore'}; cases=[0x1c0,0x200,0x240,0x280]
        for i,(case,label) in enumerate(zip(cases,[h.MOVE,h.PRECISION,*family.values()])):
            sy[label]=0x400+i*0x20; pe.put(tbl+i*4,I.pack(case-tbl));pe.put(case,b'\x48\x8b\x8c\x24'+client+b'\x48\x8d\x94\x24'+frame+b'\xe8'+I.pack(sy[label]-case-21)+b'\xe9'+I.pack(0x320-case-26))
        args=(h,pe,sy,{body:0x370},dict(zip(names,range(4))),family)
        self.assertEqual(S.frame_dispatch(*args),'0x320')
        for at,value in ((tbl+12,I.pack(cases[2]-tbl)),(default_at,I.pack(cases[3]+5-default_at-4)),(cases[3]+17,I.pack(sy[b'mutex']-cases[3]-21)),(cases[3]+12,U.pack(0x20)),(cases[3]+22,I.pack(0x322-cases[3]-26))):
            old=bytes(pe.raw[at:at+4]);pe.put(at,value)
            with self.subTest(at=at),self.assertRaises(ValueError): S.frame_dispatch(*args)
            pe.put(at,old)


if __name__=='__main__': unittest.main()
