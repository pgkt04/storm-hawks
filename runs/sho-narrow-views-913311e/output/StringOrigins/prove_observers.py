"""Classify static barriers of non-constructor global-this definitions; never follow an import."""
import argparse
import collections
import csv
import importlib.util
from pathlib import Path

spec = importlib.util.spec_from_file_location('origins', Path(__file__).with_name('prove_origins.py'))
m = importlib.util.module_from_spec(spec); spec.loader.exec_module(m)
USES = 'cb02cfbcd5b7369130bc6e5c2f663ac6ea492c25d7620660979ae290e77639b0'
METHODS = {0x8a4358:('assign-string',10),0x8a43e0:('assign-cstring',5),0x8a43ec:('append-string',1),
           0x8a446c:('begin-iterator',2),0x8a4468:('end-iterator',3),0x8a4478:('find',4),
           0x8a43c8:('index-char-ref',4),0x8a4354:('c-str',1)}
# Only these windows expose a read from an address returned in EAX; distinguish
# the returned reference or iterator from the string object itself.
OBS = {0x61ff58:('char-ref-byte','0fb600'),0x61ff95:('char-ref-byte','0fb600'),
       0x61ffd7:('char-ref-byte','0fb600'),0x62000a:('char-ref-byte','0fb600'),
       0x4c155f:('iterator-result-dwords','8b088b7804'),0x4c1578:('iterator-result-dwords','8b088b7004'),
       0x4c15a7:('iterator-result-dword-plus4','33c93b7004'),
       0x657d6e:('unowned-return-pointer-push-to-nonlogging-target','506810c28a00e88124090083c408')}


def run(root, out, emit):
    usefile = out/'address_uses.tsv'; exe = root/m.EXE; sites = root/m.W31/'generated/sites.tsv'
    m.pinned(usefile,USES); m.pinned(exe,m.PINS[m.EXE]); m.pinned(sites,m.SITES)
    pe = m.PE(exe.read_bytes()); imports = pe.imports()
    with usefile.open(encoding='ascii') as f: uses = [r for r in csv.DictReader(f,delimiter='\t') if r['role'] == 'this-address']
    expected = {}; members = []; counts = collections.Counter(); found = set()
    for row in uses:
        base = int(row['object'],16); pc = int(row['barrier_pc'],16); owner = row['owner']; defined = int(row['pc'],16)
        m.need(row['before_barrier_ecx_mentions'] == '' and pe.bytes(defined,5) == b'\xb9'+m.word(base), 'receiver def-use')
        b = pe.bytes(pc,6); slot = m.u(b[2:]); m.need(b[:2] == b'\xff\x15' and slot in METHODS,'not surveyed FF15')
        name = '!'.join(imports[slot]); method = METHODS[slot][0]; counts[slot] += 1
        m.need(row['barrier_reason'] == 'import:'+name and row['barrier_kind'] == 'stop', 'unsealed member boundary')
        expected[pc] = (6,owner,'CALL','stop','','import:'+name)
        obs, pattern = OBS.get(pc,('unobserved-here','')); anchor = pc+6
        if pattern:
            found.add(pc); bits = bytes.fromhex(pattern); m.need(pe.bytes(anchor,len(bits)) == bits,'observer bytes')
            if obs == 'char-ref-byte': expected[anchor] = (3,owner,'MOVZX','native','','')
            elif obs.startswith('iterator'):
                expected[anchor] = (2,owner,'XOR' if bits[0] == 0x33 else 'MOV','native','','')
                expected[anchor+2] = (3,owner,'CMP' if bits[0] == 0x33 else 'MOV','native','','')
            else:
                m.need(owner == '' and slot == m.CSTR, 'this global getter is unowned')
                expected[anchor] = (1,owner,'PUSH','native','','')
                expected[anchor+1] = (5,owner,'PUSH','native','','')
                expected[anchor+6] = (5,owner,'CALL','stop','0x6ea200','call-unowned-resume')
                expected[anchor+11] = (3,owner,'ADD','native','','')
        members.append((pc,owner,base,defined,slot,method,name,obs,anchor if pattern else None,pattern,'stop'))
    m.need(counts == {s:v[1] for s,v in METHODS.items()} and found == OBS.keys(), 'global-this census changed')
    checked = set()
    with sites.open(encoding='ascii') as f:
        f.readline()
        for line in f:
            a,_,tail = line.partition('\t'); pc = int(a,16)
            if pc not in expected: continue
            size,_,owner,op,kind,target,reason = tail.rstrip('\r\n').split('\t')
            m.need(expected[pc] == (int(size),owner,op,kind,target,reason), f'site window {pc:#x}'); checked.add(pc)
    m.need(checked == set(expected),'incomplete site window')
    ledger = m.tsv('pc owner object ecx_definition slot method import conditional_observer observer_pc observer_bytes disposition',sorted(members))
    if emit: (out/'member_observers.tsv').write_bytes(ledger)
    else: m.need((out/'member_observers.tsv').read_bytes() == ledger,'different member survey')
    print(f'{len(uses)} global-this calls; {len(found)} conditional observer windows; all stopped; sha256 {m.sha(ledger)}')


if __name__ == '__main__':
    p = argparse.ArgumentParser(description=__doc__); p.add_argument('--root',type=Path,required=True)
    p.add_argument('--artifacts',type=Path,default=Path(__file__).resolve().parent); p.add_argument('--emit',action='store_true')
    a = p.parse_args(); run(a.root,a.artifacts,a.emit)
