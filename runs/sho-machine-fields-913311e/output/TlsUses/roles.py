"""Read literal origins; role membership is not permission."""
from collections import Counter
import json
import re
import struct
from common import BASE, need, word, pin, sha, table

CTOR_TSV='1bc9c2fb905f3882a0844921eae3138371b02c566f200457705d0052a85e295e'

def discover(e,g):
    r=g.roles; raw=e.image
    nt=word(raw,BASE+60);op=nt+24
    need(word(raw,BASE+op+28)==BASE,'PE VA'); directory=lambda i:struct.unpack_from('<II',raw,op+96+8*i)
    n=struct.unpack_from('<H',raw,nt+6)[0]; sections=[struct.unpack_from('<8sIIII',raw,op+224+40*i) for i in range(n)]
    _,tv,tvaddr,ts,tf=sections[0]; _,rv,rvaddr,rs,rf=sections[1];need((tvaddr,rvaddr)==(tf,rf),'text/rdata projections')
    def va(a,size):
        for _,v,rva,sz,off in sections:
            if BASE+rva<=a and a+size<=BASE+rva+min(v,sz):return raw[off+a-BASE-rva:off+a-BASE-rva+size]
        raise ValueError('PE unbacked VA')
    def dword(a): return int.from_bytes(va(a,4),'little')
    tls,tn=directory(9);need(tn==24,'TLS directory size');a,b,ix,cb,z,ch=struct.unpack('<6I',va(BASE+tls,24)); template=va(a,b-a)
    need((a,b,ix,cb,z,ch)==(0xa75000,0xa75068,0xa6b0f4,0x8a68e8,0,0) and not dword(cb) and sha(template)=='fabb5f2a56f371d6428b06e42b1105718d1d5fc9f99c5836625c54a38b1c6894','TLS directory/template')
    need(any(BASE+x+sz<=ix and ix+4<=BASE+x+v for _,v,x,sz,_ in sections),'index virtual-only')
    need(b'map_page(site, t::block_page.base.value, Rights::read_write, initial, 0, t::block_size)' in e.frozen('tools/lift/whole/loader.cpp'),'logical block map');need(b'block_size == 104' in e.frozen('tools/lift/whole/tls_layout.hpp'),'private logical bytes')
    r['PE'].add(BASE+word(raw,BASE+op+16));r['C-callback'].update((dword(0x8a68d8),dword(0x8a68dc)));r['window-procedure'].add(0x4012b0);r['initializer-dispatch'].update((0x694d78,0x695734));r['constructor-gate'].add(0x694da1)
    r['activation']=set.union(*(r[k] for k in ('PE','C-callback','window-procedure','initializer-dispatch','constructor-gate')))
    cells={i:(p,dword(p)) for i,p in enumerate(range(0x8a4a48,0x8a68d0,4)) if dword(p)};need(len(cells)==1301 and len(set(p[1] for p in cells.values()))==1301,'distinct constructor roots');r['constructor'].update(v for _,v in cells.values())
    ctor=e.checked('constructors');ctab=list(table(pin(e.base.parent/'checks/constructors.tsv',CTOR_TSV)))
    for row in ctab:
        i=int(row['slot_index']);p,root=cells[i];need((int(row['slot_va'],16),int(row['root'],16))==(p,root),'constructor table');r['constructor:'+row['class']].add(root)
    need(len(ctab)==1301 and all(len(r['constructor:'+k])==v for k,v in ctor['classes'].items()) and not ctor['authorized'] and ctor['dispatch_gate']['reason']==g.terminal[g.ident(0x694da1)],'sealed constructor classes')
    cfg,_=directory(10);tab,num=struct.unpack_from('<II',raw,cfg+64);safe={BASE+t for t in struct.unpack('<%dI'%num,va(tab,4*num))};r['SafeSEH'].update(safe)
    re_args=(raw,tf,tf+min(tv,ts));installer={BASE+m.start():dword(BASE+m.start()+1) for m in re.compile(rb'\x68....\x64\xa1\0\0\0\0',re.S).finditer(*re_args)};need(set(installer.values())==safe and len(installer)==len(safe)==6870,'SafeSEH versus installers');r['installer'].update(installer)
    scopes={dword(BASE+m.start()+3) for m in re.compile(rb'\x6a\xfe\x68....\x68....\x64\xa1\0\0\0\0',re.S).finditer(*re_args)}
    for p,fields in g.frames.items():
        if fields[0]==b'FrameAction::open':need(raw[p-BASE-5]==0x68,'typed frame literal');scopes.add(dword(p-4))
    for s in scopes:
        j=0
        while True:
            parent,guard,body=struct.unpack('<3I',va(s+16+12*j,12))
            if (parent!=0xfffffffe and parent>=j) or not BASE+tf<=body<BASE+tf+min(ts,tv) or guard and not BASE+tf<=guard<BASE+tf+min(ts,tv):break
            r['EH-scope'].add(body)
            if guard:r['EH-scope'].add(guard)
            r['handler-metadata'].update((s,s+16+12*j));j+=1
        need(j,'empty EH scope')
    infos=0
    for i in range(rf,rf+min(rv,rs)-3,4):
        if not 0x19930520<=word(raw,BASE+i)<=0x19930522:continue
        infos+=1;count,uw,tries,tr=struct.unpack_from('<4I',raw,i+4);r['handler-metadata'].update((i+BASE,uw,tr))
        for j in range(count):r['EH-unwind'].add(dword(uw+8*j+4))
        for j in range(tries):
            nc,handlers=struct.unpack('<2I',va(tr+20*j+12,8));r['handler-metadata'].add(handlers)
            for k in range(nc):r['EH-catch'].add(dword(handlers+16*k+12))
    r['handler-metadata'].discard(0);r['EH-unwind'].discard(0);r['handler']=r['SafeSEH']|r['EH-scope']|r['EH-catch']|r['EH-unwind'];need((len(scopes),infos,len(r['handler']))==(9,6869,23116),'EH roles')
    for k in ('installer','handler'):r[k+'-owner'].update(g.owner[g.ident(p)] for p in r[k] if g.owner[g.ident(p)])
    for row in e.checked('startup')['native_review']:r['native-review'].add(int(row['entry'],16))
    for row in table(pin(e.base/'services.tsv',e.pins['services.tsv'])):r['service:'+row['service']].add(int(row['va'],16))
    cp=(e.root/'tools/offline/checkpoints.tsv').read_bytes().replace(b'\r\n',b'\n');need(sha(cp)==e.cat['inputs']['policy'],'checkpoint policy')
    for row in table(cp):
        if row['image']!='sho':continue
        p=row['primary_va'];q={int(x,16) for x in row['additional_evidence_vas'].split() if x!='-'};r['checkpoint-evidence'].update(q)
        if p!='-':r['checkpoint'].add(int(p,16));r['checkpoint:'+row['id']].add(int(p,16))
    for name in e.comp:
        if not (name.startswith('runs/sho-') and name.endswith(('/approved.tsv','/proposed.tsv','/grants.tsv','/sites.tsv','/operands.tsv','/verified-owners.json'))):continue
        data=e.compiled(name);values={int(x,16) for x in re.findall(rb'(?<!\w)0x[0-9a-fA-F]+',data)};r['prior-literals:'+name].update(values);r['prior-literals'].update(values)
        if not name.endswith('/TlsShape/operands.tsv'):r['prior-non-TLS-literals'].update(values)
        if name.endswith('/proposed.tsv'):
            entries={int(row['entry'],16) for row in table(data)}
            r['previous-method-witness' if ('methods-' in name or 'player-method-' in name) else 'other-owner-witness'].update(entries)
            if 'sho-gap-methods-' in name:r['W42-packet-owner'].update(entries)
    for name in e.idx['source_snapshot']:
        if name.startswith(('tools/lift/whole/','tools/lift/integer/')) and name.endswith(('.hpp','.cpp','.py')):
            r['source-literals'].update(int(v,16) for v in re.findall(rb'(?<!\w)0x[0-9a-fA-F]+',e.frozen(name)))
    for row in e.functions:
        p=int(row['entry_va'],16);r['owner-entry'].add(p)
        if row['thunk']=='1':r['thunk'].add(p)
    r['block-start'].update(a for a,b,o in g.blocks if o);r['ownerless-block-start'].update(a for a,b,o in g.blocks if not o)
    r['prior-owned-method']=r['previous-method-witness']&r['owner-entry']
    labels=pin(e.root/'runs/sho-source-labels-913311e/labels.tsv','18d5680012ec984fce3bee8ea6e88056d14af619cc3fbbce7a43d1d520a48e27')
    for row in table(labels):
        for key in ('target','witness'):
            if row[key].startswith('0x'):r['source-label:'+key].add(int(row[key],16))
    script=json.loads(e.compiled('runs/sho-script-owners-913311e/checks/preflight.json'));r['script'].update(int(v,16) for v in script['records']);r['script'].update(int(v,16) for row in script['summary']['clear_destination_closures'].values() for v in row['owners'])
    return ctab,dict(directory=hex(BASE+tls),template=[hex(a),hex(b)],template_sha256=sha(template),nonzero=[(i,v) for i,v in enumerate(template) if v],index=hex(ix),callback_array=hex(cb),callback_count=0,private_block_bytes=b-a,unmapped_padding=True,scope_tables=len(scopes),func_info=infos,constructor_slots=1954,nonzero_constructor_slots=len(cells))
