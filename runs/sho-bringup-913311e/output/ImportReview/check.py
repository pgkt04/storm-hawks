"""Join inert import evidence. Writes no guest state and invokes no target code."""
import argparse
import csv
import hashlib
import sys
from collections import Counter
from pathlib import Path

KERNEL = 'KERNEL32.dll'
CRT = 'MSVCR80.dll'
# symbol, service, argument words. ABI cleanup follows module for this exact list only.
SPEC = {mod + '!' + name: (service, n) for mod, rows in [
    (KERNEL, [('GetSystemTimeAsFileTime','system_filetime',1),('GetCurrentProcessId','process_id',0),('GetCurrentThreadId','thread_id',0),('GetTickCount','tick_count',0),('QueryPerformanceCounter','performance_counter',1),('QueryPerformanceFrequency','performance_frequency',1),('GetStartupInfoA','startup_info',1),('InterlockedCompareExchange','interlocked_compare_exchange',3),('InterlockedExchange','interlocked_exchange',2),('GetCommandLineA','command_line',0)]),
    (CRT, [('strlen','string_length',1),('strcmp','string_compare',2),('strtok','string_token',2),('memcpy','memory_copy',3),('memmove','memory_move',3),('memset','memory_set',3)])] for name,service,n in rows}

def require(ok, msg):
    if not ok:
        raise ValueError(msg)

def tsv(path):
    with path.open(encoding='utf8', newline='') as src:
        yield from csv.DictReader(src, delimiter='\t')

def table(path, columns, rows):
    with path.open('w', encoding='ascii', newline='') as out:
        writer = csv.writer(out, delimiter='\t', lineterminator='\n')
        writer.writerow(columns.split()); writer.writerows(rows)

def main(repo, out):
    sys.path[:0] = [str(repo/'tools'), str(repo/'tools/offline')]
    from ghidra_listing import Listing, IMAGE
    from pe_imports import Image
    w2 = repo/'runs/sho-wave2-913311e/output/ImportPolicy'
    w3 = repo/'runs/sho-wave3-913311e'
    w4 = repo/'runs/sho-whole-913311e/generated'
    data = (repo/'Storm Hawks Sky Race/dev/game/sho.exe').read_bytes()
    require(hashlib.sha256(data).hexdigest() == IMAGE, 'wrong PE')
    pe = Image(data)
    slots = {}
    for item in pe.imports():
        key = f"{item['module']}!{item['symbol']}"
        if key in SPEC:
            require(key not in slots and item['kind']=='name' and not item['bound'], key)
            slots[key] = pe.base + item['iat_rva']
    policy = {}
    for r in tsv(w2/'sites.tsv'):
        key = r['module']+'!'+r['name']
        if r['image']=='sho.exe' and key in SPEC:
            require(key not in policy and (r['view'],r['table'],r['kind'],r['provider'],r['disposition'],r['forwarders']) == ('disk','import','name','host','MAPPED',''),key)
            policy[key] = int(r['iat_va'],16)
    require(policy == slots, 'policy/PE mismatch')
    direct = {}; excluded=Counter()
    for r in tsv(w3/'output/CallFacts/call_targets.tsv'):
        key=r['module']+'!'+r['symbol']
        if key not in SPEC: continue
        require(int(r['iat_va'],16)==slots[key],key)
        if r['decision']=='IAT':
            pc=int(r['site_va'],16)
            require(r['form']=='abs-mem' and r['resolved']=='1' and pc not in direct, hex(pc))
            direct[pc]=key
        else: excluded[key,r['decision']]+=1
    sites=w4/'sites.tsv'
    with sites.open('rb') as src:
        require(hashlib.file_digest(src,'sha256').hexdigest()=='3375bac60374303ab4e0233cf62c4cd7ffc8e76a4c986cc0448fe5e5ad688ff4','unpinned W4 sites')
    picked={}; resumes={}; requested={pc+6 for pc in direct}
    with sites.open(encoding='ascii') as src:
        fields=next(src).split()
        for line in src:
            reason=line.rstrip('\r\n').rsplit('\t',1)[-1]
            addr=int(line[:line.index('\t')],16)
            if addr not in requested and not (reason.startswith('import:') and reason[7:] in SPEC): continue
            r=dict(zip(fields,line.rstrip('\r\n').split('\t'),strict=True))
            if addr in requested: resumes[addr]=r['owner']
            if reason.startswith('import:') and reason[7:] in SPEC:
                require((r['size'],r['ops'],r['mnemonic'],r['kind'],r['target'])==('6','4','CALL','stop',''),hex(addr)); picked[addr]=r
    require({pc:r['reason'][7:] for pc,r in picked.items()}==direct,'W3/W4 candidate mismatch')
    listing=Listing(w3/'export/indexed'); esp=['register',16,4]
    require(listing.names[(16,4)]=='ESP','unexpected ESP offset')
    rows=[]; counts=Counter(); owned=Counter()
    for pc,r in sorted(picked.items()):
        key=direct[pc]; slot=slots[key]; service,n=SPEC[key]; pop=n*4 if key.startswith(KERNEL+'!') else 0
        off=pe.offset(pc-pe.base,6); code=data[off:off+6]
        require(code==b'\xff\x15'+slot.to_bytes(4,'little'),hex(pc))
        (rec,)=listing.instructions(pc,pc+6); va,size,form,ops=rec
        tmp=ops[0][1]; require((va,size,form)==(pc,6,'CALL') and tmp[0]=='unique' and tmp[2]==4,hex(pc))
        expected=[['COPY',tmp,[['ram',slot,4]]],['INT_SUB',esp,[esp,['const',4,4]]],['STORE',None,[['const',listing.index['ram_id'],8],esp,['const',pc+6,4]]],['CALLIND',None,[tmp]]]
        require(ops==expected,'p-code '+hex(pc)); owner=r['owner']; resume_owner=resumes[pc+6]
        verdict='exact_same_owner' if owner and owner==resume_owner else 'reject_owner'
        counts[key]+=1; owned[key]+=verdict=='exact_same_owner'
        rows.append((hex(pc),owner or '-',hex(pc+6),resume_owner or '-',service,key,hex(slot),code.hex(),hex(tmp[1]),'stdcall' if key.startswith(KERNEL+'!') else 'cdecl',n,pop,verdict))
    table(out/'sites.tsv','pc owner resume resume_owner service import slot encoding copy_unique abi arg_words pre_call_esp_delta eligibility',rows)
    table(out/'services.tsv','service import slot abi arg_words pre_call_esp_delta exact_sites same_owner_sites other_resolved_calls',[(svc,key,hex(slots[key]) if key in slots else '-', 'stdcall' if key.startswith(KERNEL+'!') else 'cdecl',n,n*4 if key.startswith(KERNEL+'!') else 0,counts[key],owned[key],','.join(f'{k}:{c}' for (s,k),c in sorted(excluded.items()) if s==key) or '-') for key,(svc,n) in SPEC.items()])
    print(f'{len(rows)} exact sites; {sum(owned.values())} with nonempty matching owner/resume; {sum(excluded.values())} non-direct known edges excluded')

if __name__=='__main__':
    parser=argparse.ArgumentParser(); parser.add_argument('repo',type=Path); parser.add_argument('out',type=Path); args=parser.parse_args(); main(args.repo.resolve(),args.out)
