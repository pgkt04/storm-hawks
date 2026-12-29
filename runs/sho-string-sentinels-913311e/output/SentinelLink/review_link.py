"""Independent check of DataLink's pre-link census on sealed W36 and W37.

Resolve each selected call destination in .text first, then classify its host
address into a mapped block's unwind extent. All expected PC/ordinal and
PC/mnemonic/reason tuples must match exactly once. No code execution.
"""
import argparse
from bisect import bisect_right
from collections import Counter
import json
from pathlib import Path
import re
import struct
import sys

sys.path.insert(0,str(Path(__file__).resolve().parent/'tools/lift/whole'))
import npos_physical as n

LOCAL=b'whole::local_call(whole::Client&, unsigned int, whole::Service)'
COMMAND=b'whole::load_command_cell'+n.PSIG


def one(root,run,seal,approval_sha=None):
    folder=root/'runs'/run;index=json.loads(n.pinned(folder/'INDEX.json',seal)); paths=index['integrity'];g=folder/'generated'
    cat=json.loads(n.pinned(g/'generated.json',paths['generated/generated.json']));f=cat['files']
    sites=n.pinned(g/'sites.tsv',f['sites.tsv']); region=n.pinned(g/'program.cpp',f['program.cpp']); blocks,_=n.block_index(region,{})
    selected=set();post=approval_sha is not None
    if post:
        folder_out=root/'runs/sho-string-sentinels-913311e'
        selected=n.selection(n.pinned(folder_out/'approved.tsv',approval_sha),n.census(g,cat,sites))
        e=n.Image((folder_out/'build/skyrace-offline.exe').read_bytes());m=(folder_out/'build/skyrace-offline.map').read_bytes()
    else:
        e=n.Image(n.pinned(folder/'build/skyrace-offline.exe',index['link']['sha256']));m=n.pinned(folder/'build/skyrace-offline.map',paths['build/skyrace-offline.map'])
    sy=n.symbols(m,{r[3] for r in blocks}|{n.STOP,LOCAL,COMMAND,b'whole::blocks',b'whole::edges'}|({n.LOAD} if selected else set()))
    spans=sorted((sy[r[3]],e.windows[sy[r[3]]],r[0],r[1]) for r in blocks);keys=[r[0] for r in spans];
    b=sy[b'whole::blocks']; compiled=n.BR.iter_unpack(e.data(b,len(blocks)*n.BR.size,b'.rdata'))
    for (lo,hi,owner,name),record in zip(blocks,compiled,strict=True): n.require((lo,hi,owner,e.base+sy[name])==record,'block pointer differs')
    edge_sha=n.sha(e.data(sy[b'whole::edges'],61385*56,b'.rdata'))
    n.require(edge_sha=='5887e86831f1d3100c0e0c1200a5d580ac66c2ae269a1b981a796d467bcf0a07','changed edge records')
    old={int(x[1],16):(x[2],x[3]) for x in re.finditer(rb'(?m)^(0x[0-9a-f]+)\t\d+\t\d+\t[^\t]*\t([^\t]+)\tstop\t[^\t]*\t([^\n]+)$',sites)}
    hdr='tools/lift/whole/service.hpp';header=n.pinned(folder/'source'/hdr,index['source_snapshot'][hdr]);enum=[s.strip() for s in header.split(b'enum class Service {')[1].split(b'};')[0].split(b',')]
    services={int(pc,16):enum.index(name) for pc,name,symbol in (line.split(b'\t') for line in n.pinned(g/'services.tsv',f['services.tsv']).splitlines()[1:])}
    destinations={sy[q]:q for q in (n.STOP,LOCAL,COMMAND)};commands={0x694de2};defaults=set();counts=Counter();seen_thread=None
    if selected:
        destinations[sy[n.LOAD]]=n.LOAD
        for pc in selected:
            n.require(old.pop(pc)==(b'MOV',next(s for s,slot in n.REASONS.items() if slot==0x8a434c)), 'unexpected original producer')
    text,size,pos,_=e.sections[b'.text']; at=pos;end=pos+size
    while (at:=e.raw.find(b'\xe8',at,end-4))>=0:
        field=at+1;host=text+at-pos;dest=host+5+struct.unpack_from('<i',e.raw,field)[0];at=field
        if dest not in destinations: continue
        i=bisect_right(keys,host)-1
        if i<0: continue
        start,stop,lo,hi=spans[i]
        if host+5>stop:continue
        if dest==sy[n.STOP]:
            setup=e.text(host-19,19)
            n.require(setup[5:8]==b'\x48\x8d\x15' and setup[12:15]==b'\x4c\x8d\x05','unbound stop reasons')
            a=host-7+n.signed(setup[8:12]);b=host+n.signed(setup[15:19]);
            if e.data(a,9,b'.rdata')==b'dispatch\0':
                e.cstring(b,b'unaligned instruction');n.require(start not in defaults,'duplicate default');defaults.add(start);continue
            n.require(setup[0]==185,'nonliteral PC');pc=int.from_bytes(setup[1:5],'little');mnemonic,reason=old.pop(pc)
            e.cstring(a,mnemonic);e.cstring(b,reason);counts['stop']+=1
        else:
            arg=host
            if dest==sy[LOCAL]:
                if e.text(arg-3,3)==b'\x45\x31\xc0':ordinal=0;arg-=3
                else:
                    raw=e.text(arg-6,6);n.require(raw[:2]==b'\x41\xb8','service ordinal not immediate');ordinal=int.from_bytes(raw[2:],'little');arg-=6
            raw=e.text(arg-5,5);n.require(raw[0]==186,'call PC not immediate'); pc=int.from_bytes(raw[1:],'little')
            if dest==sy[LOCAL]:
                n.require(services.pop(pc)==ordinal,'incorrect service ordinal');counts['service']+=1
                if pc==0x626a39: seen_thread=[hex(host),enum[ordinal].decode()]
            elif dest==sy[COMMAND]:commands.remove(pc);counts['command']+=1
            else:selected.remove(pc);counts['npos']+=1
        n.require(lo<=pc<hi,'foreign literal PC in mapped block')
    n.require(not old and not services and not commands and not selected and defaults==set(keys),'missing stops, services, data or defaults')
    return {'index':seal,'pe':n.sha(e.raw),'edge_sha':edge_sha,'mapped_blocks':len(blocks),'defaults':len(defaults),'bound_calls':dict(counts),'thread':seen_thread}


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__);parser.add_argument('root',type=Path);parser.add_argument('--post-approval-sha');args=parser.parse_args()
    if args.post_approval_sha:
        print(json.dumps({'post':one(args.root,n.W37,n.W37_I,args.post_approval_sha)},indent=2))
    else: print(json.dumps({r:one(args.root,r,s) for r,s in ((n.W36,n.W36_I),(n.W37,n.W37_I))},indent=2))
