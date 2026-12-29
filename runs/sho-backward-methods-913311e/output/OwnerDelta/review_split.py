"""Read SplitLink data, never import or run its scripts. Independent signed W38 cross-check."""
from collections import Counter
from pathlib import Path
import hashlib
import io
import json
import re
import struct
import sys

INDEX = '808177c37fa3fc4c562de60679ae9c38e6076582e05b9a27d458bd00b13b40c5'
CAT = '6e0b47dde902b155f39f14c3f5841e185eccb7601e9f9b8733a68137aee45f64'
CEILING = 'f5a6ae7950cdb01c6dddd107125af74c2fdffaeabaf6727af30a4a1158a5d589'


def require(ok, reason):
    if not ok:
        raise ValueError(reason)


def sha(x):
    return hashlib.sha256(x).hexdigest()


def signed(p, h):
    b = p.read_bytes()
    require(sha(b)==h, str(p))
    return b


def read_rdata(host):
    pe = struct.unpack_from('<I', host, 60)[0]
    image_base = struct.unpack_from('<Q',host,pe+48)[0]
    count = struct.unpack_from('<H',host,pe+6)[0]
    offsets = [pe+264+40*n for n in range(count)]
    [section] = [pos for pos in offsets if host[pos:pos+8]==b'.rdata\0\0']
    size, start, raw_size, offset = struct.unpack_from('<4I', host, section+8)
    def locate(rva,length):
        require(start<=rva<rva+length<=start+min(size,raw_size),'rdata extent')
        pos=offset+rva-start
        return memoryview(host)[pos:pos+length]
    return image_base, locate


def review(base, d, other):
    peer_raw=(other/'baseline.json').read_bytes()
    peer=json.loads(peer_raw)
    physical=peer['baseline']
    ours=json.loads((d/'projection.json').read_bytes())
    proposal=signed(d/'proposed.tsv',CEILING)
    require(signed(other/'proposed.tsv',CEILING)==proposal and ours['approved']==peer['approved_sha256']==CEILING,'proposal')
    require(ours['projected_sites']==peer['post_sites_sha256'] and peer['new_inbound']==0 and not peer['post_checked'],'projection')
    require(sorted([x['site'],x['callee'],x['resume']] for r in ours['graph']['new_entries'].values() for x in r['calls'])==peer['outgoing_delta'], 'all added edge triples')
    require(ours['program']['edges']==peer['expected_edges'] and ours['program']['blocks']==peer['expected_blocks'], 'active counts')
    require(set(ours['held'])==set(peer['refusals']) and set(ours['graph']['new_entries'])==set(peer['selected']), 'ceiling and holds')
    a,b=ours['graph'],peer['graph']
    require(a['previous_returns']==b['old_may_return'] and a['post_returns']==b['projected_may_return'] and
            a['new_may_return_labels']==b['on_only_approved_labels'], 'may-return labels')
    require(a['seed_closures_unchanged']==b['root_closures_unchanged'], 'seed closure hashes')
    for e,report in a['new_entries'].items():
        require([dict(site=r['site'],callee=r['callee'],resume=r['resume'],source_reached=r['matched_source'],
                      callee_has_return=r['callee_may_return']) for r in report['calls']]==b['isolated_outgoing_calls'][e], 'call cuts')
    for e,row in a['candidate_ledger'].items():
        evidence=peer['original'][e]
        require(row['registration']==evidence['registered_by'] and row['ranges']==peer['candidate_rows'][e].split('\t')[-1], 'extent geometry')
        require(evidence['exterior_words']==ours['held'].get(e,{}).get('unresolved_words',{}), 'alias words')
        fields=[old.split('\t') for old,new in row['before_after_tsv']]
        require({f[0] for f in fields if f[-1]=='call-unowned-resume'}==evidence['original_direct_call_bytes'].keys(),'near call domain')
    index=json.loads(signed(base/'INDEX.json',INDEX))
    catalog=json.loads(signed(base/'generated/generated.json',CAT))
    data=lambda name:signed(base/'generated'/name,catalog['files'][name])
    for row in data('switches.tsv').decode().splitlines()[1:]:
        cells=row.split('\t')
        require(physical['signed_vectors'][cells[0]]['vector']==cells[-1].split(','),'active ordered switch vector')
    bindings={}
    npos=[]
    returns=hashlib.sha256()
    image=signed(base.parent.parent/'Storm Hawks Sky Race/dev/game/sho.exe',index['input_sha256'])
    for line in io.BytesIO(data('sites.tsv')):
        if b'\tbind\t' in line or b'\tinvoke\t' in line:
            f=line.decode().split('\t')
            bindings[f[0]]=f[3]
        elif b'\tdata\t' in line and not line.startswith(b'0x694de2\t'):
            npos.append(line.split(b'\t')[0].decode())
        elif b'\tret\t' in line:
            p,size,_=line.split(b'\t',2)
            pc=int(p,16)
            n=int(size)
            cleanup=struct.unpack_from('<H',image,pc-0x400000+1)[0] if n==3 else 0
            returns.update(struct.pack('<III',pc,n,cleanup))
    descriptors=physical['bound_descriptors'].copy()
    require(descriptors.pop('return_tuples_sha256')==returns.hexdigest(),'linked return length/cleanup tuples')
    require(bindings=={pc:desc[0] for pc,desc in descriptors.items()} and
            npos==physical['signed_vectors']['npos']['pc'],'bound descriptors/npos owners')
    host=signed(base/'build/skyrace-offline.exe',index['link']['sha256'])
    mapping=signed(base/'build/skyrace-offline.map',index['integrity']['build/skyrace-offline.map'])
    require(physical['host_sha256']==index['link']['sha256'] and physical['map_sha256']==index['integrity']['build/skyrace-offline.map'], 'host/map binding')
    require(physical['imports']==sum(map(len,index['link']['imports'].values())), 'import count')
    base_addr, locate=read_rdata(host)
    symbols={}
    for m in re.finditer(rb'(?m)^([0-9a-f]+) [0-9a-f]+ +\d+ +whole::((?:(?:fn|part|orphan)_[0-9a-f]{8}|client|blocks|edges|program))(?:\([^\n]*\))?\r?$',mapping):
        name,loc=m[2].decode(),int(m[1],16)
        require(symbols.setdefault(name,loc)==loc,'ambiguous MAP')
    for key,name in [('accessor','program'),('client','client'),('blocks','blocks'),('edges','edges')]:
        require(physical[key+'_rva']==hex(symbols[name]),'physical '+name)
    entry, blocks_rva, nb, edges_rva, ne=struct.unpack('<I4x4Q',locate(symbols['client'],40))
    require((hex(entry),blocks_rva-base_addr,nb,edges_rva-base_addr,ne)==(physical['entry'],symbols['blocks'],physical['blocks'],symbols['edges'],physical['edges']), 'Program fields')
    src=data('program.cpp')
    source_blocks=[]
    for m in re.finditer(rb'(?m)^\{(0x\w+),(0x\w+),(0x\w+),&(\w+)\},$',src):
        source_blocks.append((*[int(field,16) for field in m.groups()[:3]],m[4].decode()))
    require(len(source_blocks)==nb,'source block count')
    for block, raw in zip(source_blocks, struct.iter_unpack('<4IQ',locate(symbols['blocks'],24*nb)),strict=True):
        lo,hi,o,fn=block
        require(raw==(lo,hi,o,0,base_addr+symbols[fn]),'active body '+fn)
    edge_header=src.index(b'> edges{{\n')+10
    edge_source=src[edge_header:src.index(b'}};\n',edge_header)].splitlines()
    frames=0
    for line,raw in zip(edge_source, struct.iter_unpack('<7Q',locate(symbols['edges'],56*ne)),strict=True):
        fields=line[1:-2].split(b',')
        trip=tuple(int(x,16) for x in fields[:3]); extra=(0,0,0,0)
        if len(fields)==7:
            frames+=1
            extra=({b'FrameAction::open':1,b'FrameAction::close':2}[fields[3]],int(fields[4]),int(fields[5],16),int(fields[6],16))
        require(len(fields) in (3,7) and raw==trip+extra, 'active edge '+line.decode())
    require(frames==physical['frame_actions']==16, 'frames')
    regs={int(r['root'],16):int(r['slot_va'],16) for r in peer['registration_holds']}
    require(all(r['class']=='blocked-after-optional' and r['first_site']=='0x694bff' for r in peer['registration_holds']), 'registration boundary')
    require(len(regs)==6, 'registration count')
    expected={}
    for text in peer['candidate_rows'].values():
        entry,name,registration,slot,destination,ranges=text.split('\t')
        require(regs[int(registration,16)]==int(slot,16), 'registration slot')
        for component in ranges.split(';'):
            lo,hi=(int(f,16) for f in component.split('-'))
            expected[lo]=(lo,hi+1,0,f'orphan_{lo:08x}')
    for reg in regs:
        expected[reg]=(reg,reg+37,reg,f'fn_{reg:08x}')
    require(set(expected.values())<=set(source_blocks),'six literal bodies and registrations')
    domains=physical['selected_and_held_domains']
    require(len(domains)==len(expected) and {int(r['block'],16) for r in domains}==expected.keys(),'domain roster')
    arms={int(k,16):(int(va,16),name) for k,va,name in physical['arm_records']}
    require(len(arms)==len(physical['arm_records'])==329,'signed arm cardinality')
    by_band={}
    for band in {a>>16 for a in expected}:
        by_band[band]=data(f'bands/{band:04x}0000.cpp')
    arm_sources={}
    for row in domains:
        lo,hi,o,fn=expected[int(row['block'],16)]
        require((int(row['end'],16),int(row['owner'],16),row['symbol'],int(row['rva'],16))==(hi,o,fn,symbols[fn]), 'selector identity')
        src=by_band[lo>>16].split(f'Transfer {fn}('.encode(),1)[1].split(b'default: return stop(',1)[0]
        keys=[]
        for m in re.finditer(rb'(?m)^case (0x\w+):\n// guest \S+ size=\d+ ops=\d+ kind=(\w+)\n([^\n]+)',src):
            pc=int(m[1],16); kind=m[2].decode(); body=m[3]
            keys.append(pc)
            helpers=re.findall(rb'(op_\w+)\(m,',body)
            if kind!='native':helpers.append(m[2])
            require(arms[pc][1]==b','.join(helpers).decode(), 'helper spelling '+hex(pc))
            arm_sources[pc]=kind
        locations=[arms[p][0] for p in keys]
        require(locations==sorted(set(locations)) and symbols[fn]<locations[0]<locations[-1]<int(row['default_rva'],16), 'selector arm geometry')
        require(len(keys)==row['keys'] and keys[-1]-lo+1-len(keys)==row['unaligned_holes'], 'sparse keys')
    require(arms.keys()==arm_sources.keys(), 'missing or extra selector PC')
    for report,stats in [(peer['expected_roles'],ours['program']['kinds']), (physical['roles'],json.loads(data('program.json'))['kinds'])]:
        kinds=Counter()
        for role,n in report.items():
            kind={'initialize_c':'initializer','local_call':'service','load_npos_cell':'data','load_command_cell':'data',
                  'text_calls::bind':'bind','text_calls::invoke':'invoke'}.get(role,'switch' if role.startswith('table_branch<') else role)
            kinds[kind]+=n
        require(kinds=={k:n for k,n in stats.items() if k!='native'},'role mismatch')
    return {'peer_receipt_sha256':sha(peer_raw),'approval':CEILING,'physical_control':'W38 only', 'matched_host_and_map':True,
            'active_blocks':nb,'active_edges':ne,'frame_actions':frames,'domains':len(domains),'arm_labels':len(arms),
            'arm_categories':dict(Counter(arm_sources.values())),'added_triples':len(peer['outgoing_delta']),
            'same_projected_sites':ours['projected_sites'],'held':sorted(ours['held']),
            'same_may_return_gain':len(a['new_may_return_labels']), 'same_seed_closures':sorted(a['seed_closures_unchanged']),
            'switch_vectors':2,'bound_descriptor_owners':len(bindings),'npos_sites':len(npos),
            'return_tuples_sha256':returns.hexdigest()}


if __name__=='__main__':
    d=Path(__file__).resolve().parent
    print(json.dumps(review(Path(sys.argv[1]),d,Path(sys.argv[2])),sort_keys=True,indent=2))
