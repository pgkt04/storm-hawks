"""Original in-memory PE/metadata fixtures only; no repository input is needed. No guest semantics run."""
from collections import Counter
from copy import deepcopy
from dataclasses import replace
from pathlib import Path
import struct
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
import delete_calls as dc

B = 0x14000000
OWNER = B+0x1100
THUNK = B+0x1010
ARRAY = THUNK+16
NEW = THUNK+32
STUB = B+0x1040
TARGETS = (THUNK, ARRAY, NEW)
COUNTS = Counter()


def check(test, text):
    if not test:
        raise AssertionError(text)


def span(p, sz, thunk=False):
    return dict(entry_va=f'{p:08x}', inclusive_ranges=f'{p:08x}-{p+sz-1:08x}',
                thunk=str(int(thunk)), name=f'FUN_{p:08x}', body_byte_count=str(sz))


def synthetic_pe():
    # RVA intentionally differs from file offset for both sections.
    raw = bytearray(0xc00)
    def pack(at, fmt, *numbers):
        struct.pack_into('<'+fmt,raw,at,*numbers)
    raw[:2] = b'MZ'
    pack(0x3c,'I',0x80)
    raw[0x80:0x84] = b'PE\0\0'
    pack(0x84,'HH',0x14c,2)
    pack(0x94,'H',0xe0)
    opt = 0x98
    pack(opt,'H',0x10b)
    pack(opt+28,'I',B)
    pack(opt+92,'I',16)
    pack(opt+104,'II',0x3000,40)
    pack(opt+96+8*12,'II',0x30a0,16)
    for i,(rva,off,flags) in enumerate(((0x1000,0x400,0x60000020),(0x3000,0x800,0x40000040))):
        at = opt+0xe0+i*40
        pack(at+8,'IIII',0x400,rva,0x400,off)
        pack(at+36,'I',flags)
    pack(0x800,'IIIII',0x3070,0,0,0x3030,0x30a0)
    raw[0x830:0x83c] = b'MSVCR80.dll\0'
    for i,(symbol,target) in enumerate(zip(dc.NAMES.values(),TARGETS)):
        name_rva = 0x3100+i*0x40
        pack(0x870+i*4,'I',name_rva)
        pack(0x8a0+i*4,'I',name_rva)
        at = name_rva-0x3000+0x800+2
        data = symbol.encode('ascii')+b'\0'
        raw[at:at+len(data)] = data
        at = target-(B+0x1000)+0x400
        raw[at:at+6] = b'\xff\x25'+(B+0x30a0+i*4).to_bytes(4,'little')
    return raw


def pe_tests():
    layout = dc.Layout(span(p,6,True) for p in TARGETS)
    baseline = synthetic_pe()
    real = dc.PE(baseline).providers(layout)
    check(real[THUNK] == (B+0x30a0,'release_new') and real[ARRAY] == (B+0x30a4,'release_array'), 'provider fixture')
    for label,at,value in [
            ('module case',0x830,b'm'),('changed name',0x902,b'!'),('ordinal not name',0x873,b'\x80'),
            ('bound descriptor',0x804,b'\x01'),('IAT disagrees with lookup',0x8a0,b'\x04'),
            ('delay table',0x98+96+13*8,b'\x01'),('indirect CALL not JMP',0x411,b'\x15'),
            ('second literal slot',0x450,(B+0x30a4).to_bytes(4,'little')),
            ('writable IAT',0x98+0xe0+40+39,b'\xc0')]:
        raw = bytearray(baseline)
        raw[at:at+len(value)] = value
        try:
            dc.PE(raw).providers(layout)
        except ValueError:
            COUNTS['PE/refusals'] += 1
        else:
            raise AssertionError(label)


def v(i): return ['register',4*i,4]
def c(i,sz=4): return ['const',i,sz]
def u(i,sz=4): return ['unique',i,sz]
def f(i): return ['register',i,1]
RAM = ['space','ram',0]


def status(x):
    return [['INT_SLESS',f(519),[x,c(0)]],['INT_EQUAL',f(518),[x,c(0)]],
            ['INT_AND',u(301056),[x,c(255)]],['POPCOUNT',u(301312,1),[u(301056)]],
            ['INT_AND',u(301568,1),[u(301312,1),c(1,1)]],['INT_EQUAL',f(514),[u(301568,1),c(0,1)]]]


def fixture(array=False):
    rows, ids = {}, {}
    pc = OWNER
    def row(label,form,data,ops,widths=(),kind='native',dst=0,reason=''):
        nonlocal pc
        ids[label] = pc
        rows[pc] = dc.Row(pc,len(data),len(ops),OWNER,form,kind,dst,reason,data,ops,widths)
        pc += len(data)
    def call(label,t):
        return row(label,'CALL',b'\xe8'+(t-pc-5).to_bytes(4,'little',signed=True),
                   [['INT_SUB',v(4),[v(4),c(4)]], ['STORE',None,[RAM,v(4),c(pc+5)]],
                    ['CALL',None,[['ram',t,4]]]], (8,),'stop',t,'call-thunk')
    def load(label,dst,base):
        row(label,'MOV',bytes([0x8b,8*dst+base]),[['LOAD',u(94720),[RAM,v(base)]],
                                                   ['COPY',v(dst),[u(94720)]]], (4,))
    def cleanup():
        row('cleanup','ADD',b'\x83\xc4\x04',[['INT_CARRY',f(512),[v(4),c(4)]],
            ['INT_SCARRY',f(523),[v(4),c(4)]],['INT_ADD',v(4),[v(4),c(4)]],*status(v(4))])
    arg = 3 if array else 0
    if array:
        call('new',STUB)
        row('source','MOV',b'\x8b\xd8',[['COPY',v(3),[v(0)]]])
    else:
        load('source',0,3)
    row('push','PUSH',bytes([0x50+arg]),[['COPY',u(267520),[v(arg)]],['INT_SUB',v(4),[v(4),c(4)]],
                                         ['STORE',None,[RAM,v(4),u(267520)]]], (8,))
    if array:
        row('sub','SUB',b'\x2b\xf9',[['INT_LESS',f(512),[v(7),v(1)]],['INT_SBORROW',f(523),[v(7),v(1)]],
                                     ['INT_SUB',v(7),[v(7),v(1)]],*status(v(7))])
    call('release',ARRAY if array else THUNK)
    if not array:
        cleanup()
    load('def0',0,6)
    load('def1',1,0)
    load('def2',2,1)
    if array:
        cleanup()
    layout = dc.Layout([span(OWNER,pc-OWNER),*(span(p,6,True) for p in TARGETS)])
    return rows,ids,layout


def candidate(rows,ids,layout,incoming,providers):
    return dc.witness(rows[ids['release']], rows, {r.end:r for r in rows.values()},incoming,layout,providers,STUB)


def candidates():
    providers = {THUNK:(B+0x30a0,'release_new'), ARRAY:(B+0x30a4,'release_array')}
    for array in (False,True):
        base,ids,layout = fixture(array)
        good = candidate(base,ids,layout,{},providers)
        check(good and good[0][-1] == ('release_array' if array else 'release_new'), 'positive source fixture')
        COUNTS['original positive fixtures'] += 1
        mutants = [
            ('W16 stop reason','release',dict(reason='call-offline-boundary')),
            ('handled already','release',dict(kind='service')),
            ('JMP not call','release',dict(form='JMP')),
            ('wrong return-slot space width','release',dict(widths=(4,))),
            ('wrong push width','push',dict(widths=(4,))),
            ('ESP as pointer','push',dict(raw=b'\x54')),
            ('push register mismatch','push',dict(raw=b'\x52')),
            ('missing stack store','push',dict(ops=base[ids['push']].ops[:-1])),
            ('bad stack cleanup','cleanup',dict(raw=b'\x83\xc4\x08')),
            ('incomplete flag data','cleanup',dict(ops=base[ids['cleanup']].ops[:-1])),
            ('cross owner resume','def0',dict(owner=OWNER+1)),
            ('intervening stop','def1',dict(kind='stop')),
            ('missing last redefinition','def2',dict(form='RET',kind='ret',raw=b'\xc3')),
            ('stale EAX address','def0',dict(raw=b'\x8b\x00',ops=[['LOAD',u(94720),[RAM,v(0)]],['COPY',v(0),[u(94720)]]])),
            ('stale EDX address','def1',dict(raw=b'\x8b\x0a',ops=[['LOAD',u(94720),[RAM,v(2)]],['COPY',v(1),[u(94720)]]])),
            ('partial AL definition','def0',dict(raw=b'\x8a\x06',ops=[['COPY',['register',0,1],[c(4,1)]]])),
            ('self XOR not full reset','def0',dict(form='XOR',raw=b'\x33\xc0',ops=[['INT_XOR',v(0),[v(0),v(0)]]])),
            ('source register mismatch','source',dict(raw=b'\x8b\x39')),
        ]
        if array:
            mutants.extend([('unproven new[] target','new',dict(target=NEW)),('stack changed after PUSH','sub',dict(raw=b'\x2b\xe1')),
                            ('memory write before cleanup','def2',dict(raw=b'\x89\x11',ops=[['STORE',None,[RAM,v(1),v(2)]]]))])
        else:
            mutants.append(('w8 source not dword','source',dict(widths=(1,))))
        bad = deepcopy(base[ids['release']].ops)
        bad[1][2][2][1] += 1
        mutants.append(('incorrect resume word','release',dict(ops=bad)))
        for label,key,changed in mutants:
            rows = dict(base)
            rows[ids[key]] = replace(rows[ids[key]],**changed)
            check(not candidate(rows,ids,layout,{},providers), label)
            COUNTS['row/refusals'] += 1
        for at in (ids['push'],ids['release'],ids['release']+1,ids['cleanup'], *([ids['sub']] if array else [])):
            check(not candidate(base,ids,layout,{at:{OWNER+0x400}},providers),'bypass '+hex(at))
            COUNTS['arrival/refusals'] += 1
        for policy in (dict(providers,**{}),{}):
            if policy:
                policy[base[ids['release']].target] = (B+0x30a0,'allocate_new')
            check(not candidate(base,ids,layout,{},policy),'wrong family')
            COUNTS['family/refusals'] += 1
        layout.thunks.add(OWNER)
        check(not candidate(base,ids,layout,{},providers),'thunk owner')
        COUNTS['owner/refusals'] += 1


def manifests():
    gs = {16:(16,15,21,112,256,'release_new'),48:(48,47,53,118,260,'release_array')}
    m = dc.manifest(gs).encode('ascii')
    check(dc.subset(m,gs) == gs,'manifest')
    h,a,b = m.splitlines(keepends=True)
    for bad in (h, h+a+a, h+b+a, m[:-1], b'\xef\xbb\xbf'+m, m.replace(b'\n',b'\r\n'),
                m.replace(b'0x10\t',b'0x010\t'), m.replace(b'0x100\t',b'0x104\t'),
                m.replace(b'release_new',b'release_array'), m.replace(b'0x15\t',b'0x17\t'),
                m.replace(b'0x10\t',b'0x11\t'), m+b'\n'):
        try:
            dc.subset(bad,gs)
        except ValueError:
            COUNTS['manifest/refusals'] += 1
        else:
            raise AssertionError('accepted noncanonical manifest')


if __name__ == '__main__':
    pe_tests()
    candidates()
    manifests()
    print('; '.join(f'{k}: {v}' for k,v in sorted(COUNTS.items())))
