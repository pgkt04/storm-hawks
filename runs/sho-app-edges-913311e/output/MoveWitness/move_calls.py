"""Static W21 witness, never a service registration. No instruction interpretation."""
import argparse
import csv
import gzip
import hashlib
import json
from pathlib import Path
import re
import struct
from collections import Counter

SLOT = 0x8a465c
NAME = 'MSVCR80.dll!memmove_s'
# Whole owner windows and observed parent windows. End exclusive by byte length.
WINDOW = {
    0x7b2800: ('8b4424088b4c24048b54240c2bc1c1f8028d048500000000568d3410740d50515052ff155c468a0083c4108bc65ec20c00', '03dbbdc09e0f1020ed7234a69c7d85ccfc5dbbd1a5c9fd7d18a4575992c4c8ed'),
    0x50aaa0: ('8b4424088b5424042bc2c1f802568b7424108d0c85000000002bf185c07e0d51525156ff155c468a0083c4108bc65ec3', '338d83267da650278cf5d5d0ac964c2d1b749a5e83494e8071edd9de4d1439aa'),
    0x6221ac: ('03c7505557e84a0619008b4608', '38ecc734663066348ac97cb1f63112c9841fb51bbc7661d0dbe736242ca9d148'),
    0x6221fe: ('555357894608e89788eeff8b4c24208d4424285003cf5157e85515e9ff83c418', '809d1e21d91b8fcc1d920a32ba96da21c47c8765540632d53311bbab6a879124'),
}
PAIRS = {0x7b2822: (0x7b2800, 0x6221b1), 0x50aac3: (0x50aaa0, 0x622204)}
GAPS = {0x45cf47:(0x45ce06,0x45d020),0x52b980:(0x52b8fc,0x52ba30),0x7c11c7:(0x7c113d,0x7c11e0)}

def need(ok, reason):
    if not ok:
        raise ValueError(reason)

def digest(data):
    return hashlib.sha256(data).hexdigest()

def typed(rows):
    return digest(json.dumps(rows, separators=(',', ':')).encode())

def records(path):
    with path.open(encoding='ascii', newline='') as f:
        yield from csv.DictReader(f, delimiter='\t')

def window(lo, blob, rows):
    encoding, ir = WINDOW[lo]
    need(blob.hex() == encoding, 'encoding')
    need(typed(rows) == ir, 'typed IR')
    pc = lo
    for va, size, _, _ in rows:
        need(pc == va, 'overlap or missing instruction'); pc += size
    need(pc == lo + len(blob), 'incomplete window')

def consume(items):
    # Reject duplicate even if its descriptor is identical: no set/dict collapse.
    expected = Counter((pc, owner, 0x622070, call, call+5) for pc,(owner,call) in PAIRS.items())
    need(Counter(items) == expected, 'wrong, missing, duplicate or unused selector')

def examine(root, controls):
    runs = root/'runs'; w20 = runs/'sho-window-contracts-913311e'; gen = w20/'generated'
    exe = (root/'Storm Hawks Sky Race/dev/game/sho.exe').read_bytes()
    need(digest(exe) == '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd', 'image')
    # Exact PE32 snapshot: preferred base 400000, .text raw offset == RVA 1000.
    pe = struct.unpack_from('<I',exe,60)[0]; opt = pe+24
    sections = opt+struct.unpack_from('<H',exe,pe+20)[0]
    need(exe[sections:sections+8] == b'.text\0\0\0' and struct.unpack_from('<IIII',exe,sections+8)==(4859895,4096,4861952,4096), '.text geometry')
    base = struct.unpack_from('<I',exe,opt+28)[0]; need(base == 0x400000, 'preferred base')
    # Resolve only the reviewed PE import descriptor. Its RVAs are in the
    # file-backed .rdata section (raw pointer equals RVA in this image).
    rd=sections+40; vlen,rva,plen,ptr=struct.unpack_from('<4I',exe,rd+8)
    need(exe[rd:rd+8]==b'.rdata\0\0' and rva==ptr, '.rdata geometry')
    def rdata(addr,size):
        need(rva<=addr and addr+size<=rva+min(vlen,plen),'unmapped import record')
        return exe[addr:addr+size]
    start,length=struct.unpack_from('<2I',exe,opt+104); matches=[]
    for lookup,_,_,module,iat in struct.iter_unpack('<5I',rdata(start,length)):
        if module and rdata(module,len(b'MSVCR80.dll\0'))==b'MSVCR80.dll\0':
            matches.append((lookup,iat))
    need(matches==[(0x60730c,0x4a44c4)],'missing or duplicate CRT descriptor')
    lookup,iat=matches[0]; delta=SLOT-base-iat
    need(delta==0x66*4,'wrong slot index')
    name_rva=int.from_bytes(rdata(lookup+delta,4),'little')
    need(rdata(name_rva+2,10)==b'memmove_s\0','wrong import identity')
    text = exe[4096:4096+4859895]; raw = {}
    for hit in re.finditer(re.escape(SLOT.to_bytes(4,'little')),text):
        idx=hit.start()-2; prefix=text[idx:idx+2].hex(); need(prefix in ('ff15','8b1d','8b3d','8b2d'), 'unknown slot literal shape'); raw[base+4096+idx]='CALL' if prefix=='ff15' else 'MOV'
    ends={lo:lo+len(bytes.fromhex(v[0])) for lo,v in WINDOW.items()}; capture={lo:[] for lo in WINDOW}
    archive = runs/'sho-init-913311e/export/indexed/sho.text.jsonl.gz'
    by_slot={}
    with gzip.open(archive,'rb') as f:
        for line in f:
            va=int(line[1:line.index(b',')]); matched=next((lo for lo,hi in ends.items() if lo<=va<hi),None)
            if matched is None and b'9061980' not in line: continue
            row=json.loads(line)
            if matched is not None: capture[matched].append(row)
            if any(['ram',SLOT,4] in inputs or out==['ram',SLOT,4] for _,out,inputs in row[3]):
                need(va not in by_slot,'duplicate IR slot use'); by_slot[va]=row[2]
    for lo,rows in capture.items(): window(lo,exe[lo-base:ends[lo]-base],rows)
    for va,(owner,_) in PAIRS.items():
        sp=['register',16,4]; tmp=['unique',388864,4]; ir=[['COPY',tmp,[['ram',SLOT,4]]],['INT_SUB',sp,[sp,['const',4,4]]],['STORE',None,[['space','ram',0],sp,['const',va+6,4]]],['CALLIND',None,[tmp]]]
        need([va,6,'CALL',ir] in capture[owner], 'wrong indirect call')
    fn=runs/'sho-shutdown-913311e/export/functions.tsv'; need(digest(fn.read_bytes())=='77a2c180559b306e4f9a2ab7d7868cfa2be2a86d53078974cef1fb019e21d9bc','ownership ledger')
    for lo in WINDOW:
        owners=[]
        for r in records(fn):
            for span in r['inclusive_ranges'].split(';'):
                a,b=(int(v,16) for v in span.split('-'))
                if a<ends[lo] and b>=lo: owners.append((int(r['entry_va'],16),a,b))
        need(len(owners)==1 and owners[0][0]==(lo if lo in (0x7b2800,0x50aaa0) else 0x622070) and owners[0][1]<=lo and owners[0][2]>=ends[lo]-1,'nonunique or partial owner')
    sites=gen/'sites.tsv'; need(digest(sites.read_bytes())=='6a1b64dd4dd371c00408546589f69f739f7b305e42ba81b0273b09a074e1a8c7','W20 sites')
    listed={}; parents={}; edges=Counter(); ownerless=[]
    for r in records(sites):
        va=int(r['va'],16)
        if r['reason'].endswith('!memmove_s'):
            m=r['mnemonic'];need(va not in listed and m in ('CALL','MOV') and (r['size'],r['ops'],r['kind'],r['target'],r['reason'])==('6','4' if m=='CALL' else '1','stop','',('import:' if m=='CALL' else 'import-value:')+NAME),'ledger use');listed[va]=m
            if not r['owner']: ownerless.append(hex(va))
            if va in PAIRS: need(r['owner']==hex(PAIRS[va][0]),'call owner')
        if r['kind']=='call' and r['target'] in ('0x7b2800','0x50aaa0'):
            edges[r['target']]+=1
            if r['owner']=='0x622070': parents[va]=(int(r['target'],16),int(r['size']))
    need(listed==by_slot=={va:m for va,m in raw.items() if va not in GAPS},'raw/typed/ledger disagreement');need(Counter(raw.values())=={'CALL':118,'MOV':10} and Counter(listed.values())=={'CALL':116,'MOV':9},'census')
    actual={}
    for r in records(gen/'gaps.tsv'):
        a,b=int(r['start'],16),int(r['end_exclusive'],16)
        for va in GAPS:
            if a<=va and va+6<=b: actual[va]=(a,b)
    need(actual==GAPS,'unlisted gap mismatch')
    need(parents=={0x62212f:(0x7b2800,5),0x62214e:(0x7b2800,5),0x6221b1:(0x7b2800,5),0x6221f9:(0x7b2800,5),0x622204:(0x50aaa0,5)},'parent xrefs')
    app,=[r for r in json.loads((w20/'checks/startup.json').read_bytes())['native_review'] if r['name']=='app']; items=[]
    for s in app['first_stops']:
        pc=int(s['va'],16)
        if pc not in PAIRS: continue
        resume=int(s['pending_resumes'][-1],16); call=resume-5; owner,size=parents[call]
        need(s['cause']=='emitted-stop' and s['reason']=='import:'+NAME and s['destination'] is None and int(s['owner'],16)==owner and size==5,'startup context')
        items.append((pc,owner,0x622070,call,resume))
    consume(items)
    need(not any(r['import']==NAME or int(r['va'],16) in raw for r in records(gen/'services.tsv')), 'unexpected live grant')
    rejects=[]
    def reject(label, action, *args):
        try: action(*args)
        except ValueError: rejects.append(label)
        else: raise ValueError('accepted negative: '+label)
    if controls:
        first,*others=items
        reject('duplicate',consume,[*items,first]);reject('missing',consume,others)
        for label,i,v in [('other listed lookalike',0,0x7b288a),('gap',0,0x7c11c7),('wrong helper',1,0x7b2840),('wrong parent',2,0x621eb0),('same parent other call',3,0x6221f9),('wrong resume',4,0x6221fe)]:
            changed=list(first);changed[i]=v;reject(label,consume,[tuple(changed),*others])
        for pc,(lo,_) in PAIRS.items():
            blob=bytearray(exe[lo-base:ends[lo]-base]);rows=capture[lo]
            for label,off in [('slot',pc+2),('arg order',pc-2),('cleanup',pc+8),('return overwrite',pc+10),('owner return',ends[lo]-1)]:
                bad=blob.copy();bad[off-lo]^=1;reject(hex(pc)+' '+label,window,lo,bad,rows)
            bad=json.loads(json.dumps(rows));next(r for r in bad if r[0]==pc)[3][2][2][-1][-1]=2;reject(hex(pc)+' return width',window,lo,blob,bad)
    return dict(candidates=[[hex(x) for x in t] for t in items], raw_text_literals=Counter(raw.values()), listed=Counter(listed.values()), unowned_listed=ownerless, gap_literals={hex(v):raw[v] for v in GAPS}, direct_helper_calls=edges, negative_controls=rejects, destination_provenance='unproved', activated=[])

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('--root',type=Path,required=True);p.add_argument('--controls',action='store_true');args=p.parse_args();print(json.dumps(examine(args.root,args.controls),indent=2))
