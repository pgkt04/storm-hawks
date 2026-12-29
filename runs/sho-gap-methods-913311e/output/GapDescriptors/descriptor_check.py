"""W42: a cold PE field and W39 source-identity ceiling, never an activation list."""
import argparse
from bisect import bisect_right
from collections import Counter, defaultdict
from hashlib import sha256
import json
from pathlib import Path
import struct


IMAGE = 'Storm Hawks Sky Race/dev/game/sho.exe'
W1 = 'runs/sho-wave1-913311e/output/EngineTypes/'
W39 = 'runs/sho-source-labels-913311e/'
W40 = 'runs/sho-backward-methods-913311e/'
W42 = 'runs/sho-gap-methods-913311e/'
PINS = {
    IMAGE: '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    W1+'members.tsv': 'c134e036694a55250ebd0e2582e4d8107243906cba8330958d5f970829da8397',
    W1+'types.tsv': 'ec31ff9a3e5826559cb15f911febc3fa3ea1aca65e0642a1a12296e55d350cc7',
    W1+'slots.tsv': '74905a3d326c64f6b24c5cb517b24e803c51ace5322cf6bb2f85ff0de87c25b5',
    W1+'protocols.tsv': 'd8d81e537d9ecb8e067f9ffd91f24beb300e906b88d87ecdbc5042e2d3af9c6c',
    W1+'dispatch.tsv': '5701f8fc2da3a532c8722fd0dcc84928cc829fa8ec4dc03d82b8190e008608aa',
    W39+'labels.tsv': '18d5680012ec984fce3bee8ea6e88056d14af619cc3fbbce7a43d1d520a48e27',
    W39+'checks/locations38.tsv': '185ca3c937f6293521ec198af12a0c037d0f008f45e6aef4518cb1950187586a',
    W40+'generated/gaps.tsv': '2a2a6b047ccc9b3c2fd4cea52257c0690393c09d92de3f1a981b073511b02b87',
    W40+'generated/sites.tsv': 'b32c859c59916e5f642e55587b90a016b1d2eb92be93938f87d20bb60d53394d',
    W42+'trial/index.json': '91634d9bc56176f075aa144647e80cca162e040d4ce44cc3210d34a16bf1ff3a',
    W42+'trial/packets.jsonl': '6a599ebc6b562b6c35652bf8fa9233874650b5c42b3c0dab1767cde54456f1ed',
    W42+'seeds.tsv': '77b4dcdec2d24f6ce6af7f0ea3e14d5faf2c14579158f0778c26548f0bd2460f',
}
DATA = ('.rdata', '.data')
TEXT = ('.text',)
DIRECT = {s: 4*i for i,s in enumerate('''- - - - - - tp_dealloc tp_print tp_getattr tp_setattr tp_compare tp_repr - - - tp_hash tp_call tp_str tp_getattro tp_setattro - - - tp_traverse tp_clear tp_richcompare - tp_iter tp_iternext - - - - - tp_descr_get tp_descr_set - tp_init tp_alloc tp_new tp_free tp_is_gc - - - - - tp_del'''.split()) if s != '-'}
PROTOCOL = {
    'tp_as_mapping': (0x38, 'mp_', 'length subscript ass_subscript'),
    'tp_as_sequence': (0x34, 'sq_', 'length concat repeat item slice ass_item ass_slice contains inplace_concat inplace_repeat'),
    'tp_as_number': (0x30, 'nb_', 'add subtract multiply divide remainder divmod power negative positive absolute nonzero invert lshift rshift and xor or coerce int long float oct hex inplace_add inplace_subtract inplace_multiply inplace_divide inplace_remainder inplace_power inplace_lshift inplace_rshift inplace_and inplace_xor inplace_or floor_divide true_divide inplace_floor_divide inplace_true_divide index'),
    'tp_as_buffer': (0x50, 'bf_', 'getreadbuffer getwritebuffer getsegcount getcharbuffer'),
}


def need(condition, message):
    if not condition:
        raise ValueError(message)


def signed(root, rel):
    raw = (root/rel).read_bytes()
    need(sha256(raw).hexdigest() == PINS[rel], 'pin: '+rel)
    return raw


def records(raw):
    need(raw.endswith(b'\n') and b'\r' not in raw, 'TSV line endings')
    lines = raw.decode('ascii').split('\n')
    head = lines[0].split('\t')
    need(len(head) == len(set(head)), 'TSV header duplicate')
    return [dict(zip(head, s.split('\t'), strict=True)) for s in lines[1:-1]]


def make_tsv(header, rows):
    out = bytearray(('\t'.join(header.split())+'\n').encode('ascii'))
    for row in rows:
        need(len(row) == len(header.split()), 'report width')
        out.extend(('\t'.join(map(str,row))+'\n').encode('ascii'))
    return bytes(out)


def h(x): return int(x,16)

def ptr(x): return struct.pack('<I',x)


class Image:
    def __init__(self, raw):
        self.raw = raw
        pe = struct.unpack_from('<I',raw,60)[0]
        need(raw[:2]==b'MZ' and raw[pe:pe+4]==b'PE\0\0','PE signature')
        mach,num = struct.unpack_from('<HH',raw,pe+4)
        opt = pe+24
        size = struct.unpack_from('<H',raw,pe+20)[0]
        need(mach==0x14c and struct.unpack_from('<H',raw,opt)[0]==0x10b, 'PE32/i386')
        base = struct.unpack_from('<I',raw,opt+28)[0]
        self.sects = []
        for j in range(num):
            name,vs,rva,rs,off = struct.unpack_from('<8s4I',raw,opt+size+j*40)
            need(off+rs <= len(raw), 'PE raw extent')
            self.sects.append((name.rstrip(b'\0').decode('ascii'), base+rva, min(rs,vs), off))

    def offset(self, va, n, kinds):
        for name,base,size,off in self.sects:
            if name in kinds and base<=va and va+n<=base+size:
                return off+va-base
        raise ValueError(f'not backed {va:#x}+{n} in {kinds}')

    def read(self, va, n, kinds):
        at = self.offset(va,n,kinds)
        return self.raw[at:at+n]

    def exact(self, va, raw, kinds):
        need(self.read(va,len(raw),kinds)==raw, f'bytes at {va:#x}')

    def word(self, va, kinds=DATA): return struct.unpack('<I',self.read(va,4,kinds))[0]

    def string(self, va, s): self.exact(va,s.encode('ascii')+b'\0',DATA)


class Spans:
    """Disjoint half-open spans. Neither split holes nor right edges are included."""
    def __init__(self, spans):
        self.r = sorted(spans)
        self.a = [lo for lo,hi,owner in self.r]
        need(all(a<b and (i==0 or self.r[i-1][1]<=a) for i,(a,b,_) in enumerate(self.r)), 'overlapping or empty intervals')
        self.lo = self.r[0][0] if self.r else 0
        self.hi = self.r[-1][1] if self.r else 0

    def at(self, value):
        if not self.lo<=value<self.hi: return None
        a,b,owner = self.r[bisect_right(self.a,value)-1]
        return (a,owner) if value<b else None


def contacts(im, spans, kinds):
    buf = memoryview(im.raw)
    for section,start,size,off in im.sects:
        if section not in kinds: continue
        for mod in range(min(4,size)):
            pos = off+mod
            for j,(value,) in enumerate(struct.iter_unpack('<I',buf[pos:pos+((size-mod)//4)*4])):
                if not spans.lo<=value<spans.hi: continue
                found = spans.at(value)
                if found:
                    yield found[1], found[0], value, start+mod+j*4, section


def member_label(r, expected, label):
    scope,name,target,witness,role = expected
    need((label['scope'],label['name'],h(label['target']),h(label['witness']),label['role']) == (scope,name,target,witness,role), 'W1/W39 label identity '+str(r))


def check_type(im, t):
    va = h(t['type_va']); name=h(t['name_va'])
    need(im.offset(va,0xc0,DATA)==h(t['file_offset']), 'type file offset')
    need(im.word(va+4)==0xa15380 and im.word(va+12)==name and im.word(va+16)==int(t['basic_size']) and im.word(va+20)==int(t['item_size']) and im.word(va+84)==h(t['flags']), 'type header '+t['type'])
    im.string(name,t['type'])


def match_slot(im, source,r,t):
    base=h(t['type_va']); cell=h(r['cell_va']); target=h(r['target_va']); name=r['slot']
    need(r['type']==t['type'] and h(r['type_va'])==base, 'source type record')
    if source=='slots':
        off=DIRECT[name]
        need(h(r['offset'])==off and cell==base+off and h(t[name])==target and im.offset(target,1,TEXT)==h(r['target_file_offset']), 'direct ABI position or target')
        root=''; table=''; expected_file=h(r['cell_file_offset']); history=r['w0_coverage']
    else:
        f=r['table_field']; off,prefix,slots=PROTOCOL[f]
        need(name.startswith(prefix) and name[len(prefix):] in slots.split(), 'protocol family')
        index=slots.split().index(name[len(prefix):]); table_va=h(r['table_va'])
        need(t['focus']=='1' and h(t[f])==table_va==im.word(base+off) and cell==table_va+4*index, 'protocol table chain or index')
        root=hex(base+off); table=hex(table_va); expected_file=h(r['file_offset']); history='entry='+r['w0_entry']
    need(im.offset(cell,4,DATA)==expected_file and im.word(cell)==target,'slot cell word/source offset')
    im.offset(target,1,TEXT)
    return root,table,history


def method_def(im, desc, target, flags, native_name):
    im.offset(desc,16,DATA)
    im.offset(target,1,TEXT)
    name_va=im.word(desc)
    im.string(name_va,native_name)
    need(im.word(desc+4)==target and im.word(desc+8)==flags,'descriptor callback or flags')
    return name_va


def body_ok(body,entry,limit):
    ranges=body['ranges']
    need(ranges and ranges[0][0]==entry and all(type(a) is int and type(b) is int and a<b for a,b in ranges), 'range origins')
    need(all(x[1]<y[0] for x,y in zip(ranges,ranges[1:])), 'unsorted/uncollapsed ranges')
    return body['complete'] is True and body['contained'] is True and all(entry<=a<b<=limit for a,b in ranges)


def ranges_wire(rs): return ';'.join(f'{a:08x}-{(b-1):08x}' for a,b in rs)


def verify_subset(raw, expected, eligible):
    need(sha256(raw).hexdigest()==expected, 'roster SHA')
    rows=records(raw); entries=[h(r['entry']) for r in rows]
    need(entries==sorted(set(entries)) and all(t in eligible for t in entries),'unapproved or out-of-order roster')
    need(raw==make_tsv('entry ranges',[(hex(t),eligible[t]) for t in entries]), 'noncanonical or changed ranges')


def site_witnesses(root, expected):
    """Hash while streaming W40, comparing only the helper/getter literal source records."""
    dig=sha256(); found={}
    keys={hex(pc).encode():pc for pc in expected}
    with (root/(W40+'generated/sites.tsv')).open('rb') as fp:
        header=fp.readline(); dig.update(header)
        need(header==b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n','sites header')
        for line in fp:
            dig.update(line); pc=keys.get(line[:line.index(b'\t')])
            if pc is not None:
                v,n,ops,owner,mnem,kind,target,reason=line[:-1].decode('ascii').split('\t')
                need(pc not in found and (int(n),mnem)==expected[pc],'prior source selector')
                prior=(owner,kind,target,reason)
                need(prior==({'PUSH':('','native','',''),'CALL':('','stop','0x6f94a0','call-unowned-resume')}[mnem]), 'prior getter source classification')
                found[pc]=prior
    need(dig.hexdigest()==PINS[W40+'generated/sites.tsv'] and found.keys()==expected.keys(),'predecessor site closure')
    return found


def derive(root):
    im=Image(signed(root,IMAGE)); source={n:records(signed(root,W1+n+'.tsv')) for n in ('members','protocols','slots','types','dispatch')}
    labels=records(signed(root,W39+'labels.tsv')); locs=records(signed(root,W39+'checks/locations38.tsv')); loc={h(r['target']):r for r in locs}; need(len(loc)==len(locs),'duplicate historic locations')
    seeds={h(r['entry']):r for r in records(signed(root,W42+'seeds.tsv'))}; idx=json.loads(signed(root,W42+'trial/index.json')); bodies={h(k):v for k,v in idx['bodies'].items()}; need(idx['authorized'] is False and idx['rollback_verified'] is True and idx['image']==PINS[IMAGE] and idx['seeds']==PINS[W42+'seeds.tsv'] and idx['packets']==PINS[W42+'trial/packets.jsonl'] and idx['gaps']==PINS[W40+'generated/gaps.tsv'],'trial relationships')
    need(set(bodies)==set(seeds)=={v for v,r in loc.items() if r['status']=='gap'}, 'W39 gap / W42 identity')
    gap_starts={h(s['gap']) for s in seeds.values()}
    live={h(r['start']):r for r in records(signed(root,W40+'generated/gaps.tsv')) if h(r['start']) in gap_starts}
    # Compare raw packet byte fragments, not their instructions or effects.
    pieces=defaultdict(list); packets=signed(root,W42+'trial/packets.jsonl')
    for line in packets.splitlines():
        t,(pc,n,_mn,_ops),_width,raw=json.loads(line); need(t in bodies and n>0 and len(raw)==n*2, 'packet extent'); im.exact(pc,bytes.fromhex(raw),TEXT); pieces[t].append((pc,pc+n))
    need(sum(map(len,pieces.values()))==idx['rows'],'packet count')
    for t,sp in pieces.items():
        merged=[]
        for a,b in sorted(sp):
            need(not merged or a>=merged[-1][1],'duplicate packet or overlap')
            if merged and a==merged[-1][1]: merged[-1][1]=b
            else: merged.append([a,b])
        v=bodies[t]; limit=h(seeds[t]['limit'])
        backed=[r for r in v['ranges'] if t<=r[0]<r[1]<=limit]
        need(merged==backed, 'transported packet/index spans')
        need(merged==v['ranges'] or (v['complete'] is False and v['contained'] is False), 'untransported range in claimed complete body')
    need(pieces.keys()==bodies.keys(),'missing packets')
    body_spans=Spans((a,b,t) for t,v in bodies.items() for a,b in v['ranges'])
    grouped=defaultdict(list); data_cells=defaultdict(set); type_rows={r['type']:r for r in source['types']}; need(len(type_rows)==len(source['types']), 'duplicate type spelling')
    for t in type_rows.values(): check_type(im,t)
    corroborated_maps={}
    for row in source['dispatch']:
        if not row['map_va']: continue
        t=type_rows[row['type']]; off={'get':72,'set':76}[row['operation']]; base=h(t['type_va']); mapva=h(row['map_va']); wrapper=h(row['wrapper_va'])
        need(base==h(row['type_va']) and base+off==h(row['slot_cell_va']) and im.word(base+off)==wrapper and im.word(h(row['map_load_va'])+1,TEXT)==mapva, 'map selector source')
        corroborated_maps[row['type'],mapva,row['operation']]=(base+off,wrapper,h(row['map_load_va']))
    labels_at={}; holds=defaultdict(set); diagnostics=[]; origins=[]; members=[]; selected_sites={}; touch_rows=[]; contacts_by_meta=defaultdict(set); metadata_spans={}; w1_protocol_roots=defaultdict(set)
    for row in source['types']:
        for f,(off,_,_) in PROTOCOL.items():
            if row[f]:
                addr=h(row['type_va'])+off; table=h(row[f]); need(im.word(addr)==table,'other protocol type field')
                w1_protocol_roots[table].add(addr)
    for w39lin,L in enumerate(labels,2):
        src,n,role=L['source'],int(L['line']),L['role']; t=h(L['target']); witness=h(L['witness']); key=(src,n,role); need(key not in labels_at,'duplicate W39 identity');labels_at[key]=L
        hit=body_spans.at(t)
        if hit and hit[1]!=t: holds[hit[1]].add('interior_W39_label:'+str(w39lin))
        if role=='setter_diagnostic':
            r=source['members'][n-2]; need(src=='members' and r['setter_evidence']=='read_only_diagnostic','diagnostic role')
            member_label(n,(r['map_anchor'],r['name'],h(r['setter_va']),h(r['setter_literal_va']),role),L)
            im.exact(witness+1,ptr(t),TEXT); d=h(r['diagnostic_va']); msg='that method attribute' if r['registry_class']=='method_registry' else 'the attribute '+(r['name'] if r['registry_class']=='attribute_registry' else '__members__')
            im.string(d,'Sorry, '+msg+' in %s is read-only'); im.exact(t+14,ptr(d),TEXT)
            historic=loc[t]; own=(r['map_anchor'],h(r['map_va']),'set') in corroborated_maps
            diagnostics.append((w39lin,n,L['scope'],L['name'],hex(witness),hex(t),hex(d),historic['status'],historic['owner'],historic['band'],historic['line'],int(own),'diagnostic_only'))
        if t not in seeds: continue
        grouped[t].append((src,n,role)); r=source[src][n-2]; scope=L['scope']; sname=L['name']; ty=type_rows[scope]; tva=h(ty['type_va']); im.offset(t,1,TEXT)
        if (src,role)==('members','method'):
            desc=h(r['methoddef_va']); cell=desc+4; g=h(r['getter_va']); s=h(r['setter_va']); creator=h(r['method_creator_call_va']); mapva=h(r['map_va']); keyva=h(r['name_va']); gsite=h(r['getter_literal_va']); ssite=h(r['setter_literal_va']); diag=h(r['diagnostic_va'])
            member_label(n,(r['map_anchor'],r['name'],h(r['method_va']),desc,'method'),L)
            need(r['registry_class']=='method_registry' and r['setter_evidence']=='read_only_diagnostic' and len({t,g,s})==3 and (scope,mapva,'get') in corroborated_maps,'member source role')
            im.exact(h(r['key_push_va'])+1,ptr(keyva),TEXT); im.string(keyva,sname); im.exact(h(r['map_load_va'])+1,ptr(mapva),TEXT);im.exact(h(r['name_helper_call_va'])-9,ptr(keyva),TEXT);im.exact(h(r['name_helper_call_va'])-4,ptr(mapva+40),TEXT)
            im.exact(gsite+1,ptr(g),TEXT); im.exact(ssite+1,ptr(s),TEXT); im.exact(creator-4,ptr(desc),TEXT)
            flags=h(r['method_flags']);native=method_def(im,desc,t,flags,r['native_name'])
            # Only recognize the complete literal envelope at an already registered getter. Equal words elsewhere are NOT getters.
            def helper_field(pc): return b'\xe8'+struct.pack('<i',0x6f94a0-pc-5)
            im.exact(creator,helper_field(creator),TEXT); contacts_by_meta[desc].add((desc,creator-4,'w39_primary_descriptor')); selected_sites[creator-5]=(5,'PUSH');selected_sites[creator]=(5,'CALL'); second=''
            if r['pair_kind']=='pointer_with_adjustment':
                need(creator==g+15,'adjusted getter source');im.exact(g,bytes.fromhex('85c974148d41046a005068')+ptr(desc)+helper_field(creator)+bytes.fromhex('83c40cc333c0505068')+ptr(desc)+helper_field(g+33)+bytes.fromhex('83c40cc3'),TEXT)
                second=g+29; contacts_by_meta[desc].add((desc,second,'same_getter_second_descriptor'));selected_sites[second-1]=(5,'PUSH');selected_sites[second+4]=(5,'CALL')
            else:
                need(r['pair_kind']=='plain_pointer' and creator==g+8,'plain getter source');im.exact(g,bytes.fromhex('6a005168')+ptr(desc)+helper_field(creator)+bytes.fromhex('83c40cc3'),TEXT)
            metadata_spans[desc]=(desc,desc+16,t); type_field=hex(tva+72);table=hex(mapva);history='method_registry'; members.append((hex(t),n,scope,sname,hex(keyva),hex(mapva),hex(gsite),hex(g),hex(creator-4),hex(second) if second else '',hex(desc),hex(native),r['native_name'],hex(flags),hex(im.word(desc+12)),hex(ssite),hex(s),hex(diag),int((scope,mapva,'set') in corroborated_maps)))
        elif (src,role) in {('protocols','protocol'),('slots','slot')}:
            cell=h(r['cell_va']);member_label(n,(r['type'],r['slot'],h(r['target_va']),cell,role),L);type_field,table,history=match_slot(im,src,r,ty);metadata_spans[cell]=(cell,cell+4,t)
            if src=='protocols':
                tab=h(table); expect={h(type_field)}; need(expect<=w1_protocol_roots[tab],'absent table origin')
                if expect!=w1_protocol_roots[tab]: holds[t].add('unresolved_shared_protocol_table')
                if cell==tab: contacts_by_meta[cell].add((tab,h(type_field),'recorded_protocol_root'))
        else:
            holds[t].add('unresolved_source_role:'+src+'/'+role);continue
        data_cells[t].add(cell); origins.append((hex(t),src,n,w39lin,scope,sname,role,hex(tva),hex(h(ty['name_va'])),type_field,table,hex(witness),hex(cell),hex(im.offset(cell,4,DATA)),im.read(cell,4,DATA).hex(),history))
    for t,r in seeds.items():
        expected={h(c) for c in r['cells'].split(',')};need(t in grouped and expected==data_cells[t], 'missing/extra registration cell')
        l=loc[t];need((l['status'],l['owner'],l['band'],l['line'])==('gap','','',''),'old gap must remain historical')
        gap=h(r['gap']);end=h(r['end']);limit=h(r['limit']);gl=live[gap];need(h(gl['end_exclusive'])==end and gap<=t<limit<=end and sha256(im.read(gap,end-gap,TEXT)).hexdigest()==gl['sha256'], 'predecessor gap/source bytes')
        if not body_ok(bodies[t],t,limit): holds[t].add('incomplete_or_uncontained_do_not_clip')
    # Require historical W39 getter/diagnostic role and physical source even when a method target is shared across scopes.
    for t,keys in grouped.items():
        for src,n,role in keys:
            if (src,role)==('members','method'):
                r=source[src][n-2]
                for role_,origin,target in (('getter','getter_literal_va','getter_va'),('setter_diagnostic','setter_literal_va','setter_va')):
                    L=labels_at[src,n,role_]; member_label(n,(r['map_anchor'],r['name'],h(r[target]),h(r[origin]),role_),L)
    site_records=site_witnesses(root,selected_sites)
    meta=Spans(metadata_spans.values()); seen=defaultdict(set)
    for t,base,value,at,sect in contacts(im,meta,{name for name,*_ in im.sects}):
        matches=[s for v,loc_,s in contacts_by_meta[base] if (v,loc_)==(value,at)]
        if matches:
            desc,=matches;seen[base].add((value,at,desc))
        else: desc='unresolved_metadata_word';holds[t].add(desc)
        touch_rows.append((hex(t),'metadata',hex(base),hex(value),hex(at),sect,desc))
    need(all(seen[k]==v for k,v in contacts_by_meta.items()),'missing exact metadata reference')
    for t,start,value,at,sect in contacts(im,body_spans,DATA):
        label='signed_registration_cell' if value==t and at in data_cells[t] else 'unresolved_data_body_word'
        if label!='signed_registration_cell': holds[t].add(label)
        touch_rows.append((hex(t),'body',hex(start),hex(value),hex(at),sect,label))
    resource_contacts=[]
    for t,start,value,at,sect in contacts(im,body_spans,{name for name,*_ in im.sects}-set(DATA+TEXT)):
        holds[t].add('unresolved_data_body_word')
        resource_contacts.append((hex(t),hex(start),hex(value),hex(at),sect,'unresolved_data_body_word'))
    eligible={t:ranges_wire(bodies[t]['ranges']) for t in sorted(seeds) if not holds.get(t)}
    src_ceiling={t:ranges_wire(bodies[t]['ranges']) for t in sorted(seeds) if body_ok(bodies[t],t,h(seeds[t]['limit']))}
    catalogs={
        'proposed.tsv':make_tsv('entry ranges',[(hex(t),rs) for t,rs in eligible.items()]),
        'source-only.tsv':make_tsv('entry ranges',[(hex(t),rs) for t,rs in src_ceiling.items()]),
        'holds.tsv':make_tsv('entry ranges reason',[(hex(t),ranges_wire(bodies[t]['ranges']),';'.join(sorted(reasons))) for t,reasons in sorted(holds.items()) if reasons]),
        'origins.tsv':make_tsv('entry source w1_line w39_line scope name role type_va type_name_va type_field_va table_or_map_va w39_witness cell_va cell_file_offset cell_bytes historical_source',sorted(origins,key=lambda row:(h(row[0]),row[1],row[2]))),
        'method-details.tsv':make_tsv('entry w1_line scope script_name key_name_va map getter_origin getter descriptor_field second_descriptor_field descriptor native_name_va native_name flags doc_word setter_origin setter diagnostic_va has_own_set_selector',sorted(members,key=lambda x:(h(x[0]),x[1]))),
        'diagnostics.tsv':make_tsv('w39_line w1_line scope name source_va target diagnostic_va w39_status historical_owner historical_band historical_line has_own_set_selector role',diagnostics),
        'contacts.tsv':make_tsv('entry domain domain_start word source section decision',sorted(touch_rows,key=lambda row:(h(row[0]),row[1],h(row[4])))),
        'getter-sites.tsv':make_tsv('site size mnemonic w40_owner w40_kind w40_target w40_reason',[(hex(pc),*selected_sites[pc],*site_records[pc]) for pc in sorted(site_records)]),
        'resource-contacts.tsv':make_tsv('entry domain_start word source section decision',sorted(resource_contacts,key=lambda row:(h(row[0]),h(row[3])))),
    }
    return eligible,catalogs


def main():
    ap=argparse.ArgumentParser(__doc__);ap.add_argument('--root',type=Path,required=True);ap.add_argument('--emit',type=Path);ap.add_argument('--verify',type=Path);ap.add_argument('--sha');a=ap.parse_args();need(bool(a.verify)==bool(a.sha),'use --verify plus --sha');eligible,files=derive(a.root)
    if a.verify: verify_subset(a.verify.read_bytes(),a.sha,eligible)
    for name,raw in files.items():
        print(f'{name}\t{raw.count(bytes([10]))-1}\t{sha256(raw).hexdigest()}')
        if a.emit:
            p=a.emit/name
            if p.exists(): need(p.read_bytes()==raw,'refusing replacement: '+str(p))
            else:
                with p.open('xb') as fp: fp.write(raw)


if __name__=='__main__': main()
