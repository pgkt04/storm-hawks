"""Exact W29 manifest/ledger comparisons. No code generation or execution."""
from collections import Counter
from dataclasses import dataclass
from hashlib import sha256
from itertools import zip_longest
import io
import json
import re

INDEX = 'f685de12bcea06f61f4ac4a25112f11057b59accd98239a25b07878400e6758c'
SITES = 'ce00c25a3f64b917cbce040a4770b99fe5ebd826b4d27338aeb01958a92442c5'
OWNER = '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226'
LISTING = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
WIDTHS = 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f'
POLICY = '9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc'
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
APP = b'pc\towner\tresume\ttarget\tslot\tservice\n'
SH = b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n'
SV = b'va\tservice\timport\n'
FH = b'entry_va\tname\tthunk\tname_source\tbody_byte_count\tinclusive_ranges'
# target, IAT slot, import, byte count, typed node count
FAMILIES = {'limits_max': (0,0x8a4284,'MSVCP80.dll!?max@?$numeric_limits@M@std@@SAMXZ',6,4),
            'limits_epsilon': (0,0x8a42c8,'MSVCP80.dll!?epsilon@?$numeric_limits@M@std@@SAMXZ',6,4),
            'floor_value': (0x69521e,0x8a45f8,'MSVCR80.dll!floor',5,3),
            'ceil_value': (0,0x8a45ac,'MSVCR80.dll!ceil',6,4)}


def need(ok, message):
    if not ok: raise ValueError(message)


def digest(raw): return sha256(raw).hexdigest()


def pinned(path, expected):
    raw = path.read_bytes(); need(digest(raw)==expected, 'digest mismatch: '+str(path)); return raw


def object_json(raw):
    def unique(pairs):
        out=dict(pairs); need(len(out)==len(pairs),'duplicate JSON field'); return out
    return json.loads(raw,object_pairs_hook=unique)


def lines(raw, header):
    f=io.BytesIO(raw); need(f.readline()==header,'wrong ledger schema'); return f


def positive(x):
    need(re.fullmatch(r'0x[1-9a-f][0-9a-f]{0,7}',x),f'not a canonical positive VA: {x!r}'); return int(x,16)


@dataclass(frozen=True)
class Row:
    pc: int
    owner: int
    family: str

    @property
    def spec(self): return FAMILIES[self.family]
    @property
    def resume(self): return self.pc+self.spec[3]
    @property
    def reason(self): return 'call-thunk' if self.spec[0] else 'import:'+self.spec[2]

    def manifest(self):
        t,s,_,_,_=self.spec
        return f'{self.pc:#x}\t{self.owner:#x}\t{self.resume:#x}\t{hex(t) if t else ""}\t{s:#x}\t{self.family}\n'.encode()

    def site(self, active=False):
        t,_,_,n,k=self.spec
        return f'{self.pc:#x}\t{n}\t{k}\t{self.owner:#x}\tCALL\t{"service" if active else "stop"}\t{hex(t) if t else ""}\t{"" if active else self.reason}\n'.encode()

    def service(self): return f'{self.pc:#x}\t{self.family}\t{self.spec[2]}\n'.encode()


def approval(raw):
    rows={}; last=0
    for line in lines(raw,APP):
        fields=line.decode('ascii').rstrip('\n').split('\t'); need(len(fields)==6,'approval field count')
        pc,owner=map(positive,fields[:2]); family=fields[-1]; need(family in FAMILIES,'unreviewed service')
        row=Row(pc,owner,family); need(pc>last and line==row.manifest(),'noncanonical or wrong tuple at '+hex(pc))
        rows[pc]=row;last=pc
    return rows


def service_map(raw):
    out={}; last=0
    for line in lines(raw,SV):
        fields=line.decode('ascii').split('\t'); need(len(fields)==3 and fields[-1].endswith('\n') and '\r' not in fields[-1], 'malformed service row')
        pc=positive(fields[0]);need(pc>last and fields[1] and fields[2].strip(),'unordered/ambiguous service binding')
        out[pc]=line; last=pc
    return out


def exact_services(before, after, rows):
    want=service_map(before); need(not rows.keys() & want.keys(),'already bound')
    want.update((pc,r.service()) for pc,r in rows.items())
    need(after==SV+b''.join(want[k] for k in sorted(want)),'unexpected service map delta')


def exact_sites(before,after,rows):
    seen=set()
    for old,new in zip_longest(lines(before,SH),lines(after,SH)):
        need(old is not None and new is not None,'site cardinality changed')
        if old!=new:
            pc=int(old.partition(b'\t')[0],16); r=rows.get(pc)
            need(r and pc not in seen and old==r.site() and new==r.site(True),f'unexpected site delta at {pc:#x}')
            seen.add(pc)
    need(seen==rows.keys(),'missing reviewed stop→service delta: '+str(sorted(rows.keys()-seen)))


def successor_site(old,new):
    # A successor is separately pinned. Keep every old control + policy stop. Only unrelated
    # stopped calls and local arithmetic can advance; the numeric cohort is checked separately.
    a=old[:-1].split(b'\t'); b=new[:-1].split(b'\t')
    need(len(a)==len(b)==8 and old.endswith(b'\n') and new.endswith(b'\n') and a[:5]==b[:5] and a[6]==b[6] and a[5]==b'stop' and not b[7], 'successor changed a control or layout')
    if b[5]==b'service':
        need(a[4]==b'CALL' and (a[7]==b'call-thunk' or a[7].startswith(b'import:')),'unexpected successor binding')
    else:
        need(b[5]==b'native' and not a[4].startswith((b'J',b'CALL',b'RET')) and not a[6] and a[7].split(b':')[0] in (b'instruction',b'register-class',b'sse-packed-memory'), 'unexpected successor substrate')


def function_counts(raw,export,stops=None):
    counts={}
    for line,source in zip_longest(lines(raw,FH+b'\tinstructions\tops\tstops\n'),lines(export,FH+b'\n')):
        need(source is not None and line is not None,'owner cardinality changed')
        fields=line[:-1].split(b'\t'); need(line.endswith(b'\n') and len(fields)==9 and source==b'\t'.join(fields[:6])+b'\n','owner/range/role drift')
        owner=int(fields[0],16); count=int(fields[-1]);need(owner not in counts and (stops is None or count==stops[owner]), 'owner stops mismatch')
        counts[owner]=count
    return counts


def exact_functions(before,after,rows):
    drops=Counter(r.owner for r in rows.values()); closed=0
    for a,b in zip_longest(lines(before,FH+b'\tinstructions\tops\tstops\n'),lines(after,FH+b'\tinstructions\tops\tstops\n')):
        need(a and b,'function cardinality mismatch'); addr=int(a.partition(b'\t')[0],16); n=drops.pop(addr,0)
        if not n: need(a==b,'unrelated owner changed'); continue
        prefix,_,v=a.rpartition(b'\t');remaining=int(v)-n
        need(remaining>=0 and b==prefix+b'\t'+str(remaining).encode()+b'\n','wrong owner stop decrement'); closed+=not remaining
    need(not drops,'unlisted selected owner');return closed


def exact_band(old,new,rows):
    # Form expected replacements from independently identified case boundaries. All other bytes,
    # including preceding statements and any explicit end-of-block continuation, must agree.
    pos=0; expected=[]
    for r in sorted(rows,key=lambda rr:rr.pc):
        pc=r.pc; _,_,_,n,k=r.spec; prefix=f'case {pc:#x}:\n// guest {pc:#x} size={n} ops={k} kind='.encode()
        at=old.find(prefix,pos);need(at>=pos and old.find(prefix,at+1)<0,'missing/duplicate selected band case')
        stmt=f'stop\nreturn stop({pc:#x},"CALL","{r.reason}"); // '.encode(); body=at+len(prefix)
        need(old.startswith(stmt,body),'wrong stopped body');end=old.index(b'\n',body+len(stmt))+1
        expected.extend((old[pos:body],f'service\nlocal_call(m,{pc:#x},Service::{r.family});\n'.encode()))
        if old.startswith(b'default: return stop(pc,"dispatch","unaligned instruction");\n',end):
            expected.append(f'return {{{r.owner:#x},{r.resume:#x}}};\n'.encode())
        else: need(old.startswith(f'case {r.resume:#x}:\n'.encode(),end),'lost same-owner resume')
        pos=end
    expected.append(old[pos:]);need(new==b''.join(expected),'unexpected band body / dispatch / clobber / continuation delta')
