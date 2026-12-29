"""Independent static review of NestedLink baseline table records and forecast.
The only binary inputs are inert, INDEX-bound offline analysis evidence.
"""
import argparse
from hashlib import sha256
import json
from pathlib import Path
import re
import struct


def need(ok, what):
    if not ok:
        raise ValueError(what)


def signed(path, pin):
    data = path.read_bytes()
    need(sha256(data).hexdigest() == pin, 'wrong pin: '+str(path))
    return data


def read_only_section(pe):
    nt = struct.unpack_from('<I',pe,60)[0]
    need(pe[nt:nt+4]==b'PE\0\0' and struct.unpack_from('<H',pe,nt+24)[0]==0x20b, 'PE32+ header')
    count = struct.unpack_from('<H',pe,nt+6)[0]
    base = struct.unpack_from('<Q',pe,nt+48)[0]
    first = nt+24+struct.unpack_from('<H',pe,nt+20)[0]
    sections = [struct.unpack_from('<8sIIII',pe,first+n*40) for n in range(count)]
    [(section,virtual,addr,num,ptr)] = [s for s in sections if s[0]==b'.rdata\0\0']
    need(virtual <= num and ptr+num <= len(pe), 'not file-backed')
    return base,addr,pe[ptr:ptr+virtual]


def tables(program, names, image_base, addr, data, observed):
    raw = program.split(b'static constinit const Block blocks[] = {\n')[1]
    desc,tail = raw.split(b'};\nstatic constinit const std::array<CallEdge,')
    count,tail = tail.split(b'> edges{{\n')
    edges = tail.split(b'}};\n')[0].splitlines()
    desc = desc.splitlines()
    need(len(edges)==int(count)==observed['edges'] and len(desc)==observed['blocks'],'source counts')
    # Find a unique client by its entry/count/pointer layout, not by the sibling RVAs.
    first = struct.pack('<Q',0x694faa)
    matches = []
    pos = data.find(first)
    while pos != -1:
        if pos+40 <= len(data):
            entry,blocks,n,links,m = struct.unpack_from('<5Q',data,pos)
            if n==len(desc) and m==len(edges):
                matches.append((pos,blocks-image_base,links-image_base))
        pos = data.find(first,pos+1)
    [(offset,blocks,links)] = matches
    need([offset+addr,blocks,links]==[int(observed[k],16) for k in ['client_rva','blocks_rva','edges_rva']], 'client addresses')
    need(addr <= blocks and blocks+24*len(desc) <= links and links+56*len(edges) <= addr+len(data),'table extents')
    for i,line in enumerate(desc):
        lo,hi,owner,name = line[1:-2].split(b',')
        found = struct.unpack_from('<IIIIQ',data,blocks-addr+i*24)
        need(found == (int(lo,16),int(hi,16),int(owner,16),0,names[name[1:]]+image_base), 'block '+str(i))
    nframes = 0
    for i,line in enumerate(edges):
        parts = line[1:-2].split(b',')
        triple = tuple(int(v,16) for v in parts[:3])
        extra = (0,0,0,0)
        if len(parts) != 3:
            kind = {b'FrameAction::open':1,b'FrameAction::close':2}[parts[3]]
            extra = kind,int(parts[4]),int(parts[5],16),int(parts[6],16)
            nframes += 1
        need(struct.unpack_from('<7Q',data,links-addr+i*56)==triple+extra,'edge '+str(i))
    need(nframes==observed['frame_actions']==16,'frame count')
    return {'client':hex(offset+addr),'blocks':len(desc),'edges':len(edges),'frames':nframes}


def check_vectors(generated, files, observed, addr, data, names):
    domains = observed['case_domains']
    need([int(d['block'],16) for d in domains] == [0x43d3b0,0x44fe20,0x88f750,0x890070], 'review scope')
    arm_rows = observed['arms']
    arms = {int(k,16):(int(v,16),s) for k,v,s in arm_rows}
    need(len(arms)==len(arm_rows)==149, 'arm domain')
    # Each contiguous vector stores offsets from *one* table base. Independently
    # recover each location by an exhaustive aligned first-word equality test.
    starts = {arms[int(d['block'],16)][0]:[] for d in domains}
    for i,(disp,) in enumerate(struct.iter_unpack('<i',data)):
        if (label:=addr+i*4+disp) in starts:
            starts[label].append(addr+i*4)
    checks = []
    for dom in domains:
        start,end = int(dom['block'],16),int(dom['end'],16)
        symbol = dom['symbol'].encode()
        need(names[symbol]==int(dom['rva'],16),'dispatch symbol')
        filename = f'bands/{start & ~65535:08x}.cpp'
        band = signed(generated/filename,files[filename])
        block = band.split(b'Transfer '+symbol+b'(')[1].split(b'default: return stop(')[0]
        cases = re.findall(rb'^case (0x[0-9a-f]+):\n// guest [^\n]+ kind=(\w+)\n([^\n]+)',block,re.M)
        keys = [int(k,16) for k,_,_ in cases]
        need(keys==sorted(k for k in arms if start<=k<end) and len(keys)==dom['keys'],'source arm domain')
        for k,kind,line in cases:
            ops = [m.decode() for m in re.findall(rb'\b(op_\w+)\(',line)]
            if kind != b'native':
                ops.append(kind.decode())
            need(arms[int(k,16)][1]==','.join(ops),'helper name or case class at '+k.decode())
        [table] = starts[arms[start][0]]
        length = keys[-1]-start+1
        need(length-len(keys)==dom['unaligned_holes'],'hole count')
        default = int(dom['default_rva'],16)
        for i,word in enumerate(struct.unpack_from(f'<{length}i',data,table-addr)):
            want = arms[start+i][0] if start+i in arms else default
            need(table+word==want,'selector mismatch at '+hex(start+i))
        checks.append({'domain':hex(start),'rva':hex(table),'keys':len(keys),'unaligned':length-len(keys)})
    return checks


def augmented(generated, files, label, expected, actual):
    if label == 'empty':
        need(actual['physical_identity_checked'] is True and actual['post']==actual['baseline'], 'empty identity changed')
    witness = actual['original_observations']
    cells = {r['cell']:r for r in witness['six_retained_cells']}
    need(witness['loader_or_handler_authority'] is False and len(cells)==len(witness['six_retained_cells'])==6,
         'original evidence roster')
    for item in expected['preserved_raw_observations']:
        cell = cells.pop(item['cell'])
        need(cell['file_offset']==item['file_offset'],'raw file offset')
        if 'unchanged_ordinary_triple' in item:
            need(cell['method_entry_authorized'] is False and cell['original_five_bytes']==item['original_bytes'] and
                 cell['overlapping_le32']==item['raw_word'] and cell['listed_ordinary_triple']==item['unchanged_ordinary_triple'],
                 'ordinary record alias')
        else:
            need(cell['authorized'] is False and cell['resolved_owner'] is None and cell['stop_reason']=='call-unowned-resume' and
                 cell['resolved_va_distinct']==item['separate_resolved_va'] and cell['bytes']==item['original_bytes'] and
                 cell['stored_numeric']==item['raw_word'] and cell['stopped_site']==item['retained_unowned_stop'],
                 'resolved label alias')
    need(not cells, 'missed original observations')
    by_va = {row['pc']:row for row in expected['source_cases']}
    source = signed(generated/'bands/00430000.cpp',files['bands/00430000.cpp'])
    seen = set()
    for pc,rva,helper in actual['baseline']['arms']:
        if not (0x43d3b0 <= int(pc,16) < 0x43d439):
            continue
        start = source.index(b'case '+pc.encode()+b':\n')
        last = source.index(b'\n',source.index(b'\n',source.index(b'\n',start)+1)+1)+1
        need(pc not in seen and sha256(source[start:last]).hexdigest()==by_va[pc]['before_case_sha256'],
             'source line hash at '+pc)
        seen.add(pc)
    need(len(seen)==len(by_va)==48,'missing source key')
    stats = json.loads(signed(generated/'program.json',files['program.json']))['kinds']
    roles = {'branch':stats['branch'],'call':stats['call'],'initialize_c':stats['initializer'],
             'local_call':stats['service'],'stop':stats['stop'],'text_calls::bind':stats['bind'],
             'text_calls::invoke':stats['invoke'],'load_command_cell':0,'load_npos_cell':0}
    for name,pin in files.items():
        if name.startswith('bands/'):
            body = signed(generated/name,pin)
            for key in ('load_command_cell','load_npos_cell'):
                roles[key] += body.count(b'\n'+key.encode()+b'(m,')
    need(roles['load_command_cell']+roles['load_npos_cell']==stats['data'],'data role coverage')
    tables = {}
    for line in signed(generated/'switches.tsv',files['switches.tsv']).splitlines()[1:]:
        vector = ', '.join(str(int(v,16))+'u' for v in line.split(b'\t')[-1].split(b','))
        tables['table_branch<'+vector+'>']=1
    need({**roles,**tables}==actual['baseline']['roles'],'baseline physical role attribution')
    roles['switch'] = stats['switch']
    roles['call'] += len(expected['inserted_triples'])
    roles['stop'] -= len(expected['inserted_triples'])
    need(roles==actual['projected_roles'],'projected physical role attribution')


def review(a):
    base = a.baseline.parent
    idx = json.loads(signed(base/'INDEX.json',a.baseline_index_sha))
    cat_pin = idx['integrity']['generated/generated.json']
    cat = json.loads(signed(a.baseline/'generated.json',cat_pin))
    old = None
    reviewed = {}
    for label,mine,peer in [('one',a.forecast,a.peer_forecast),('empty',a.empty,a.peer_empty)]:
        expected = json.loads(mine.read_bytes())
        raw = peer.read_bytes()
        actual = json.loads(raw)
        need(expected['baseline_index']==a.baseline_index_sha and expected['baseline_catalog']==cat_pin,'baseline identity')
        need(not actual['post_checked'] and actual['actual_post_authority'] is False,'preview scope')
        for x,y in [('blocks','projected_blocks'),('edges','projected_edges'),('projected_sites','projected_sites_sha'),
                    ('projected_owners','projected_owners_sha'),('approved_sha256','approved_sha')]:
            need(expected[x]==actual[y],y)
        need([row+['0x0']*4 for row in expected['inserted_triples']]==actual['new_outgoing'],'seven-field triple join')
        need(sorted([k,v] for k,v in expected['inbound_targets'].items())==actual['all_incoming_explicit_branch'],'incoming')
        if old is not None:
            need(old==actual['baseline'],'same physical baseline')
        old = actual['baseline']
        if a.augmented:
            augmented(a.baseline,cat['files'],label,expected,actual)
        reviewed[label]=sha256(raw).hexdigest()
    link = idx['link']
    map_pin = idx['integrity']['build/skyrace-offline.map']
    need(old['image']==link['sha256'] and old['map']==map_pin,'physical seals')
    image_base,addr,data = read_only_section(signed(base/'build/skyrace-offline.exe',link['sha256']))
    roster = signed(base/'build/skyrace-offline.map',map_pin)
    names = {}
    for va,name in re.findall(rb'^([0-9a-f]+) +0+ +0 +whole::((?:fn|part|orphan)_[0-9a-f]{8})\(',roster,re.M):
        need(names.setdefault(name,int(va,16))==int(va,16),'conflicting source linkage')
    need(len(names)==old['blocks'],'link symbol coverage')
    program = signed(a.baseline/'program.cpp',cat['files']['program.cpp'])
    return {'authority':False,'peer_receipts':reviewed,'index':a.baseline_index_sha,
            **({'retained_cells':6,'physical_identity':True,'source_case_hashes':48,'all_role_counts':True}
               if a.augmented else {}),
            'tables':tables(program,names,image_base,addr,data,old),
            'vectors':check_vectors(a.baseline,cat['files'],old,addr,data,names)}


if __name__ == '__main__':
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--baseline-index-sha',required=True)
    p.add_argument('--augmented',action='store_true')
    for key in ('baseline','forecast','empty','peer-forecast','peer-empty'):
        p.add_argument('--'+key,type=Path,required=True)
    print(json.dumps(review(p.parse_args()),sort_keys=True,indent=2))
