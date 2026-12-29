"""Bounded, static x86-32 address-edge cross-check. Never executes image code."""
import argparse
import csv
import gzip
import json
import struct
from collections import Counter, defaultdict
from pathlib import Path

import capstone as cs
from capstone.x86_const import X86_OP_IMM

LO, HI = 0x401000, 0x405000
BASE = 0x400000
FLOW = {'BRANCH', 'CBRANCH', 'BRANCHIND', 'CALL', 'CALLIND', 'RETURN', 'CALLOTHER'}
# Only explicitly named ordinary instructions; do not infer sequencing just from non-jump membership.
ORDINARY = set('mov movzx movsx lea push pop cmp test add sub adc sbb and or xor inc dec neg not shl shr sar imul mul nop'.split())
ALIASES = {'je':'jz', 'jne':'jnz', 'jae':'jnc', 'jb':'jc', 'jbe':'jbe', 'ja':'ja', 'jge':'jge', 'jl':'jl', 'jle':'jle', 'jg':'jg', 'js':'js', 'jns':'jns', 'jo':'jo', 'jno':'jno', 'jp':'jp', 'jnp':'jnp', 'jmp':'jmp'}


def pe_window(path):
    with path.open('rb') as f:
        if f.read(2) != b'MZ':
            raise ValueError('not PE')
        f.seek(60); f.seek(struct.unpack('<I', f.read(4))[0]); h = f.read(24)
        o = f.read(struct.unpack_from('<H', h, 20)[0]); imagebase = struct.unpack_from('<I',o,28)[0]
        if h[:6] != b'PE\0\0\x4c\x01' or o[:2] != b'\x0b\x01' or imagebase != BASE:
            raise ValueError('expected preferred i386 PE32')
        for _ in range(struct.unpack_from('<H', h, 6)[0]):
            name, size, rva, raw_size, offset = struct.unpack_from('<8sIIII', f.read(40))
            if name.rstrip(b'\0') != b'.text': continue
            start = imagebase+rva
            if not start <= LO < HI+15 <= start+min(size, raw_size): raise ValueError('window not file-backed')
            f.seek(offset + LO-start); data = f.read(HI+15-LO)
            if len(data) != HI+15-LO: raise ValueError('short PE read')
            return data
    raise ValueError('no .text')


def member_rows(indexed):
    with (indexed/'sho.text.jsonl.gz.tsv').open() as f:
        b = next(csv.DictReader(f, delimiter='\t'))
    with (indexed/'sho.text.jsonl.gz').open('rb') as f:
        f.seek(int(b['file_offset'])); data = gzip.decompress(f.read(int(b['compressed_bytes'])))
    rows = list(map(json.loads, data.splitlines()))
    if int(b['band_va'],0) != BASE or len(rows) != int(b['instructions']): raise ValueError('wrong band')
    prev_end = BASE
    for va, n, _, _ in rows:
        if not prev_end <= va < BASE+65536 or not 1 <= n <= 15: raise ValueError('bad indexed row')
        prev_end = va+n
    return rows


def h(va): return f'{va:08x}'


def classify(va, n, m, ops, inv, i):
    """Return (site class, W2 and native edge pairs); a mismatch never emits edges."""
    if not i or i.size != n: return 'mismatch_decode_length', []
    ctrl = [(j, k, out, a) for j,(k,out,a) in enumerate(ops) if k in FLOW]
    jump = i.group(cs.CS_GRP_JUMP)
    if jump and len(i.operands) == 1 and i.operands[0].type == X86_OP_IMM and i.mnemonic in ALIASES:
        conditional = i.mnemonic != 'jmp'; op = 'CBRANCH' if conditional else 'BRANCH'
        if m.lower() != ALIASES[i.mnemonic] or len(ctrl) != 1 or len(inv) != 1:
            return 'mismatch_direct_form', []
        j,k,out,a = ctrl[0]; r = inv[0]
        if (j != len(ops)-1 or k != op or out is not None or len(a) != 1+conditional
            or len(a[0]) != 3 or a[0][0] != 'ram' or a[0][2] != 4
            or (r['insn'],r['op'],int(r['op_index']),r['target_class']) != (m,op,j,'direct-ram')):
            return 'mismatch_direct_form', []
        native = i.operands[0].imm & 0xffffffff
        if a[0][1] != native or r['target_va'] != h(native) or json.loads(r['operand']) != a[0]:
            return 'mismatch_taken', []
        false = i.address+i.size
        if r['false_successor'] != ('va:'+h(false) if conditional else '-'):
            return 'mismatch_fallthrough', []
        es = [('conditional_taken' if conditional else 'direct_jump', a[0][1], native, r['target_backing'])]
        if conditional: es.append(('conditional_fallthrough',va+n,false,r['false_backing']))
        return ('direct_conditional' if conditional else 'direct_unconditional'), es
    if jump:
        if m.lower() in ALIASES.values() and any(k in ('BRANCH','CBRANCH') and a[0][0]=='ram' for _,k,_,a in ctrl):
            return 'mismatch_w2_only_branch', []
        return 'excluded_indirect_or_other_jump', []
    if i.mnemonic.startswith(('rep ', 'repe ', 'repne ')):
        return 'excluded_repeat', []
    if any(k in ('BRANCH','CBRANCH') and a[0][0]=='ram' for _,k,_,a in ctrl):
        return 'mismatch_w2_only_branch', []
    if i.mnemonic in ORDINARY and m.lower()==i.mnemonic and ops and not ctrl and not inv:
        return 'ordinary_completion', [('ordinary_fallthrough',va+n,i.address+i.size,'-')]
    if i.group(cs.CS_GRP_CALL): return 'excluded_call', []
    if i.group(cs.CS_GRP_RET): return 'excluded_return', []
    return 'excluded_other', []


def main():
    p = argparse.ArgumentParser(); p.add_argument('--pe',required=True,type=Path); p.add_argument('--indexed',required=True,type=Path); p.add_argument('--flows',required=True,type=Path); p.add_argument('--out',required=True,type=Path); args=p.parse_args()
    data=pe_window(args.pe); rows=member_rows(args.indexed); starts={r[0] for r in rows}; inv=defaultdict(list)
    with args.flows.open(newline='') as f:
        prev=-1
        for r in csv.DictReader(f,delimiter='\t'):
            va=int(r['site_va'],16)
            if va < prev: raise ValueError('unsorted flow prefix')
            if va >= HI: break
            if va >= LO: inv[va].append(r)
            prev=va
    if set(inv)-starts: raise ValueError('inventory VA missing from band')
    d=cs.Cs(cs.CS_ARCH_X86,cs.CS_MODE_32); d.detail=True
    out=args.out; out.mkdir(exist_ok=True,parents=True); sc=Counter(); ec=Counter(); bc=Counter()
    with (out/'sites.tsv').open('w',newline='') as sf, (out/'edges.tsv').open('w',newline='') as ef:
        s=csv.writer(sf,delimiter='\t',lineterminator='\n'); e=csv.writer(ef,delimiter='\t',lineterminator='\n')
        s.writerow(['site_va','w2_width','raw_bytes','w2_mnemonic','capstone_mnemonic','class'])
        e.writerow(['site_va','edge_class','w2_dest_va','capstone_dest_va','dest_in_source_window','w2_inventory_backing','indexed_band_backing'])
        for va,n,m,ops in rows:
            if not LO <= va < HI: continue
            raw=data[va-LO:va-LO+15]; i=next(d.disasm(raw,va,count=1),None); cls,es=classify(va,n,m,ops,inv.get(va,[]),i)
            checked=[]
            for kind,target,native,ib in es:
                backing=('listed-start' if target in starts else 'not-listed-start') if BASE <= target < BASE+65536 else 'outside-index-band'
                if ib != '-' and backing != 'outside-index-band' and (ib=='listed-start') != (backing=='listed-start'):
                    cls='mismatch_backing'; checked=[]; break
                checked.append((kind,target,native,ib,backing))
            for kind,target,native,ib,backing in checked:
                e.writerow([h(va),kind,h(target),h(native),int(LO <= target < HI),ib,backing]); ec[kind]+=1; bc[backing]+=1
            s.writerow([h(va),n,raw[:n].hex(),m,i.mnemonic if i else '-',cls]); sc[cls]+=1
    report={'source_va_half_open':[h(LO),h(HI)],'index_band_start':h(BASE),'index_band_rows':len(rows),'capstone_version':cs.__version__,'site_count':sum(sc.values()),'edge_count':sum(ec.values()),'site_classes':sc,'edge_classes':ec,'indexed_target_backing':bc,'mismatched_sites':sum(v for k,v in sc.items() if k.startswith('mismatch'))}
    text=json.dumps(report,sort_keys=True,indent=2)+'\n'; (out/'summary.json').write_text(text); print(text,end=''); return bool(report['mismatched_sites'])

if __name__=='__main__': raise SystemExit(main())
