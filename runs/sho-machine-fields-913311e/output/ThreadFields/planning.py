"""Detached planning census and independent literal contact checks; no authorization."""
from collections import Counter, defaultdict
import json
import re
import struct

from flow import BASE, CAT, INDEX, H, addr, hx, need, pinned, rows

CTOR='1bc9c2fb905f3882a0844921eae3138371b02c566f200457705d0052a85e295e'


def anchors(g,root,base):
    def literals(data):
        return {addr(v) for v in re.findall(rb'(?<!\w)0x[0-9a-fA-F]+',data)}
    files=json.loads(pinned(base/'generated.json',CAT))['inputs']['compiler']
    for key,sig in files.items():
        if key.startswith('runs/sho-') and key.endswith(('/approved.tsv','/proposed.tsv','/grants.tsv','/sites.tsv','/operands.tsv','/verified-owners.json')):
            pcs=literals(pinned(root/key,sig))
            g.roles['prior-literals'].update(pcs)
            if not key.endswith('/TlsShape/operands.tsv'):
                g.roles['non-TLS-literals'].update(pcs)
    snapshot=json.loads(pinned(base.parent/'INDEX.json',INDEX))['source_snapshot']
    for key,sig in snapshot.items():
        if key.startswith(('tools/lift/whole/','tools/lift/integer/')) and key.endswith(('.py','.cpp','.hpp')):
            g.roles['source-literals'].update(literals(pinned(base.parent/'source'/key,sig)))


def detached(g,base,pe):
    # Union of original constructor body inventory, including labels after missing
    # effects. This diagnostic does not change any active successor or stop.
    classes=Counter()
    for r in rows(pinned(base.parent/'checks/constructors.tsv',CTOR)):
        owner=addr(r['root']); cell=addr(r['slot_va'])
        need(cell==0x8a4a48+4*int(r['slot_index']) and struct.unpack_from('<I',pe,cell-BASE)[0]==owner,'constructor identity')
        g.roles['ctor:'+r['class']].add(owner);classes[r['class']]+=1
    need(sum(classes.values())==len(g.roles['constructor'])==1301,'constructor count')
    with (base/'sites.tsv').open('rb') as f:
        # Collect only stop records. The parent Graph already sealed this file.
        stops={}
        for l in f:
            if b'\tstop\t' not in l:
                continue
            p,n,_,o,m,_,t,reason=l[:-1].split(b'\t')
            if o:
                stops[addr(p)]=(int(n),m,addr(t) if t else 0,reason)
    # On this signed image the two terminating direct thunks have literal FF25
    # records and IAT slots. Match their named imports without loading anything.
    opt=struct.unpack_from('<I',pe,60)[0]+24
    directory=struct.unpack_from('<I',pe,opt+104)[0]
    imports={}
    for descriptor in range(directory,len(pe)-20,20):
        first,_,_,dll,iat=struct.unpack_from('<5I',pe,descriptor)
        if not dll:
            break
        for j in range(0,len(pe)-first,4):
            value=struct.unpack_from('<I',pe,first+j)[0]
            if not value:
                break
            if value<0x80000000:
                imports[BASE+iat+j]=pe[value+2:pe.index(b'\0',value+2)]
    thunks={p:imports[struct.unpack_from('<I',pe,p-BASE+2)[0]] for p,(n,m,_,_) in stops.items() if m==b'JMP' and n==6 and pe[p-BASE:p-BASE+2]==b'\xff\x25' and struct.unpack_from('<I',pe,p-BASE+2)[0] in imports}
    terminals={b'_CxxThrowException',b'_amsg_exit',b'exit',b'?_Xlen@_String_base@std@@SAXXZ',b'?_Xran@_String_base@std@@SAXXZ'}
    def walk(broad):
        work=list(g.labels(g.roles['constructor']));seen=set();barriers=set();imports_seen=set()
        while work:
            i=work.pop()
            if i in seen:
                continue
            seen.add(i);p=g.pc[i];owner=g.own[i]
            if p in stops:
                barriers.add(p);n,m,t,why=stops[p]
                if m==b'CALL':
                    sym=thunks.get(t,why.rsplit(b'!',1)[-1])
                    if sym in terminals:
                        imports_seen.add(sym.decode())
                        if not broad:
                            continue
                    if t in g.roles['owner'] and t not in thunks:
                        work.append(g.index[t-BASE])
                elif m==b'JMP':
                    if t in g.roles['owner']:
                        work.append(g.index[t-BASE])
                    continue
                elif m in (b'INT3',b'HLT',b'UD2',b'RET'):
                    continue
                if g.pc[i+1]==p+n and g.own[i+1]==owner:
                    work.append(i+1)
            else:
                if g.linear[i]:
                    work.append(i+1)
                if g.jmp[i]:
                    work.append(g.jmp[i])
                work.extend(g.fans.get(i,()))
        owners={g.own[i] for i in seen}
        return seen,dict(labels=len(seen),owners=len(owners),barriers=len(barriers),named_terminals=sorted(imports_seen),candidate_owners=hx(owners&{g.own[x] for x in g.candidates}),candidate_hits=hx(g.addresses(g.candidates&seen)))
    exact,stats=walk(False);broad,wide=walk(True)
    need((stats['owners'],stats['labels'],stats['barriers'])==(3567,209039,5225),'original constructor dimensions')
    need(exact<=broad and not wide['candidate_owners'],'optional impact')
    return dict(classes=classes,original=stats,including_terminal_fallthrough=wide,extra_labels=hx(g.addresses(broad-exact)))


def contacts(g,pe,pre,after,cut):
    # Raw file words and exact relative operand correspondences are geometry,
    # not a discovery or grant of control flow. Distinguish a typed call's own
    # return witness from other arcs naming the same physical coordinate.
    interesting=(0x5e9760,0x5e9840)
    raw=defaultdict(list)
    for m in re.compile(rb'[\xe8\xe9]').finditer(pe,0x1000,H-BASE-4):
        field=pe[m.start()+1:m.start()+5];site=m.start()+BASE
        for entry in interesting:
            if field==struct.pack('<i',entry-site-5):
                raw[entry].append((hex(site),m[0].hex()))
    need(dict(raw)=={0x5e9760:[('0x5e9881','e8')],0x5e9840:[('0x829733','e8')]},'original caller geometry')
    records={}
    for entry in interesting:
        need(struct.pack('<I',entry) not in pe,'literal alias')
        need([hex(x) for x in g.inbound[entry]]==[p for p,_ in raw[entry]],'original caller table')
        site=g.inbound[entry][0];i=g.index[site-BASE];owner=g.own[i]
        resume=g.pc[i+1]
        records[hex(entry)]={'near':raw[entry],'word_count':0,'caller':hex(owner),'resume':hex(resume),
            'resume_other_arcs':hx(g.pc[j] for j in g.rev[i+1] if j!=i),
            'entry_return_proof':[bool(x[g.index[entry-BASE]]) for x in (pre,after)],
            'caller_to_site':{label:i in g.walk(g.labels([owner]),after,cut,liberal) for label,liberal in [('matched',False),('liberal',True)]}}
    return records
