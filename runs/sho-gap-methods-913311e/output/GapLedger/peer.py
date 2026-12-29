"""Independent cross-read of W41 physical table bytes, not a target runner."""
import json
import re
import struct
import sys
from pathlib import Path

here = Path(__file__).resolve().parent
sys.path.insert(0,str(here))
from ledger import W41, INDEX, PACKETS, IMAGE, RUN, GAPS, parse, sha, pinned, need, shrink, roster


def verify(root,peer):
    base = root / 'runs/sho-player-method-913311e'
    idx = parse(pinned(base/'INDEX.json',W41[2]))
    catalog = parse(pinned(base/'generated/generated.json',W41[1]))
    program = pinned(base/'generated/program.cpp', catalog['files']['program.cpp'])
    host = pinned(base/'build/skyrace-offline.exe',idx['link']['sha256'])
    link = pinned(base/'build/skyrace-offline.map',idx['integrity']['build/skyrace-offline.map'])
    report = parse(peer.read_bytes())
    need((report['baseline_sites_sha256'],report['baseline_catalog_sha256'],report['baseline_index_sha256']) == W41[:3], 'peer predecessor')
    need(report['predecessor_link_sha256'] == sha(host) and report['permission'] is False, 'peer host')
    pe = struct.unpack_from('<I',host,60)[0]
    need(host[pe:pe+4] == b'PE\0\0' and struct.unpack_from('<H',host,pe+24)[0] == 0x20b, 'host PE header')
    base_va = struct.unpack_from('<Q',host,pe+48)[0]
    n = struct.unpack_from('<H',host,pe+6)[0]
    table = pe+24+struct.unpack_from('<H',host,pe+20)[0]
    sections = {host[i:i+8].rstrip(b'\0'):struct.unpack_from('<4I',host,i+8) for i in range(table,table+n*40,40)}
    def read(rva,size):
        length,start,rawlen,ptr = sections[b'.rdata']
        off = rva-start
        need(0 <= off and off+size <= min(length,rawlen), 'host .rdata range')
        return memoryview(host)[ptr+off:ptr+off+size]
    rvas = {}
    for m in re.finditer(rb'(?m)^([0-9a-f]{8}) 00000000 +0 +whole::(client|blocks|edges|(?:fn|part|orphan)_[0-9a-f]{8})(?:\(|\r?$)',link):
        value = int(m[1],16)
        need(rvas.setdefault(m[2],value) == value, 'map collision')
    block_count, edge_count = report['prior_blocks'],report['prior_edges']
    descriptor = struct.unpack('<5Q',read(rvas[b'client'],40))
    need(descriptor == (0x694faa,base_va+rvas[b'blocks'],block_count,base_va+rvas[b'edges'],edge_count), 'PE descriptor')
    blocks = read(rvas[b'blocks'],24*block_count)
    seen = set()
    for i,(lo,hi,owner,pad,ptr) in enumerate(struct.iter_unpack('<4IQ',blocks)):
        stem = 'fn' if owner==lo else ('part' if owner else 'orphan')
        name = f'{stem}_{lo:08x}'.encode()
        need(not pad and ptr == base_va+rvas[name] and ptr not in seen,'block pointer')
        seen.add(ptr)
    need(len(seen) == len(rvas)-3 == 45791,'symbol inventory')
    source_blocks = re.findall(rb'(?m)^\{(0x\w+),(0x\w+),(0x\w+),&(\w+)\},$',program)
    need(len(source_blocks) == block_count, 'source block inventory')
    for i,(a,b,c,sym) in enumerate(source_blocks):
        need(struct.unpack_from('<4IQ',blocks,i*24) == (int(a,16),int(b,16),int(c,16),0,base_va+rvas[sym]),'ordered physical block')
    edges = read(rvas[b'edges'],56*edge_count)
    source_edges = program.split(b'> edges{{\n',1)[1].split(b'}};\n',1)[0].splitlines()
    need(len(source_edges)==edge_count==61410,'edge inventory')
    helpers = 0
    for (pc,dst,after,action,count,site,partner),line in zip(struct.iter_unpack('<7Q',edges),source_edges):
        ext = ''
        if action:
            helpers += 1
            ext = f',FrameAction::{ {1:"open",2:"close"}[action]},{count},{site:#x},{partner:#x}'
        else:
            need(not(count or site or partner), 'unexpected frame payload')
        need(line == f'{{{pc:#x},{dst:#x},{after:#x}{ext}}},'.encode(),'ordered physical edge')
    need(helpers==report['prior_frame_edges']==16, 'frame count')
    trial = root / RUN
    bodies = parse(pinned(trial/'trial/index.json',INDEX))['bodies']
    selected = {int(e,16):body['ranges'] for e,body in bodies.items() if body['complete'] and body['contained']}
    need(sha(roster(selected)) == report['approved_sha256'] and list(map(hex,selected)) == report['approved_entries'], 'physical coverage')
    count,parts,last,prev,band = 0,0,None,None,None
    for line in pinned(trial/'trial/packets.jsonl',PACKETS).splitlines():
        e,(pc,n,_,_),_,_ = json.loads(line)
        if e in selected:
            count += 1
            if e!=prev or pc!=last or pc>>16!=band:
                parts += 1
            prev,last,band = e,pc+n,pc>>16
    image = memoryview(pinned(root/'Storm Hawks Sky Race/dev/game/sho.exe',IMAGE))
    residual, unlisted = shrink(image,pinned(base/'generated/gaps.tsv',GAPS),selected)
    need((count,parts,residual.count(b'\n')-1) == (report['added_packet_rows'],report['added_blocks'],report['expected_gap_count']), 'trial forecast')
    return dict(peer=sha(peer.read_bytes()),blocks=block_count,blocks_sha256=sha(blocks),edges=edge_count,
                edges_sha256=sha(edges),helpers=helpers,trial_rows=count,trial_parts=parts,
                residual_count=residual.count(b'\n')-1,residual_sha256=sha(residual),unlisted_sha256=sha(unlisted),
                permission=False)


if __name__ == '__main__':
    print(json.dumps(verify(Path('.'),Path(sys.argv[1])),indent=2))
