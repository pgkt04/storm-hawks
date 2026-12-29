"""Literal W44 source proof; imports only a local static matcher and Python stdlib."""
import argparse
from bisect import bisect_right
from collections import Counter, defaultdict
import hashlib
import itertools
import json
from pathlib import Path
import re
import sys

HERE = Path(__file__).resolve().parent
sys.path.append(str(HERE))
import witness as w
from witness import require, pin

INDEX = '33c9b150f3cf0bb2c68cb4b6af9a40d6635750dea912327788038e51d9adcd23'
SITES = '771f1b074e08983ab314e5b0155e9daae42fd4fd27a9008a1f26aaca881b267b'
OWNERS = 'bf2fcabcbaf852dea279db0ddd1d25f03f2dd2ebfc1c7792e10b220d65610142'
GAPS = 'b9724355e34aaaa057cb9af40c3ca1c67c66e45767e842d021e8d328644d7435'
PARENT = '011be44195516df659936d14cf998c8802f325ac6aedc153c9b761be17793c8c'
ROSTER = '2ef674c37a07f9a6603bcd3e6dd65886ed81d910f8ebb416258b7cb26968e98a'
POST = '961cedf3b3bacfcf9f1927f2c8c67929d13d66a83665eb8789f535c17d380d8e'
INDICES = [('trial', 'seeds.tsv', 'b8d9ad80f049ddb78eba5f9386aa2aa1866b453816a7ea331d7e3f96a920c741', w.TRIAL),
           ('second', 'secondary.tsv', 'e45d3684864ebfcce805ae9970a1c78a594af1f41cda383c3a30203d35063c9b', w.SECOND)]
SHEAD = 'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason'
LHEAD = 'entry\tend\tpc\tline'
BHEAD = ['#include "repe_cmpsb.hpp"', '#include "string_step.hpp"', '#include "service.hpp"', '#include "text_calls.hpp"', 'namespace whole {']
SIG = re.compile(r'^(?:bool|void) (op_\w+_\w{16})\(Client& m,u32 pc(?:,Word p\d+)*\) \{\n.*?^\}\n', re.S | re.M)


def sha(data):
    return hashlib.sha256(data).hexdigest()


def lines(data, header):
    rows = data.decode('ascii').splitlines()
    require(rows[0] == header, 'header')
    return (line.split('\t') for line in rows[1:])


def check_bytes(label, actual, expected):
    if actual != expected:
        at = next((i for i,(a,b) in enumerate(zip(actual,expected)) if a != b), min(len(actual),len(expected)))
        raise ValueError(f'{label} mismatch at physical line {expected.count(bytes([10]),0,at)+1}, byte {at}')


def boundaries(g, roster, wave, packets):
    idx = json.loads(pin(g.parent/'INDEX.json', INDEX))
    catalog = json.loads(pin(g/'generated.json', w.CATALOG))
    files = catalog['files']
    require(idx['integrity']['generated/generated.json'] == w.CATALOG and idx['live_clearance'] is False
            and idx['observed_gameplay'] is False and files['sites.tsv'] == SITES and files['gaps.tsv'] == GAPS
            and catalog['inputs']['functions'] == OWNERS, 'W42 boundary')
    for file,digest in files.items():
        with (g/file).open('rb') as fh:
            require(hashlib.file_digest(fh,'sha256').hexdigest() == digest, 'sealed W42 '+file)
    program = json.loads(pin(g/'program.json',files['program.json']))
    require(set(program['sources']) == {n for n in files if n.endswith('.cpp')} and 'review.cpp' not in files, 'linked source')
    for folder,seed,ix,pk in INDICES:
        meta = json.loads(pin(wave/folder/'index.json',ix))
        require(meta['gaps']==GAPS and meta['packets']==pk and meta['image']==catalog['inputs']['client']
                and meta['authorized'] is False and meta['rollback_verified'] is True, 'trial authority')
        pin(wave/seed,meta['seeds'])
    spans = {}
    for first, interval in lines(pin(roster,ROSTER),'entry\tranges'):
        lo,last = (int(x,16) for x in interval.split('-'))
        require(int(first,16)==lo and lo<=last and lo not in spans, 'roster')
        spans[lo] = last+1
    owners = {}
    starts = sorted(spans)
    for f in pin(g.parent/'export/functions.tsv',OWNERS).decode().splitlines()[1:]:
        a,_,thunk,_,_,intervals = f.split('\t')
        owners[int(a,16)] = thunk == '1'
        for span in intervals.split(';'):
            lo,last = (int(x,16) for x in span.split('-'))
            j = bisect_right(starts,last)
            require(j == 0 or spans[starts[j-1]]<=lo, 'W42 owner overlap')
    gaps = {}
    packed = pin(g/'unlisted.bin',files['unlisted.bin'])
    offset = 0
    for a,b,n,digest in lines(pin(g/'gaps.tsv',GAPS),'start\tend_exclusive\tbytes\tsha256'):
        lo,hi = int(a,16),int(b,16)
        require(hi-lo == int(n),'gap length')
        gaps[lo] = (hi,offset)
        offset += hi-lo
    require(offset == len(packed), 'unlisted extent')
    gaps_lo = sorted(gaps)
    cursor = dict(zip(spans,spans))
    used = set()
    for entry,(pc,size,form,ops),selectors,raw in packets:
        require(cursor[entry]==pc and len(raw)==2*size and pc+size<=spans[entry], 'trial coverage')
        cursor[entry] += size
        start = gaps_lo[bisect_right(gaps_lo,pc)-1]
        stop,offset = gaps[start]
        i = offset+pc-start
        require(start<=pc and pc+size<=stop and packed[i:i+size].hex()==raw, 'outside exact W42 gap')
        used.add(start)
    require(cursor==spans and len(used)==23 and len(spans)==27, 'entry completeness')
    return files,spans,owners


def references(g, files, wave, rows):
    samples = w.discover(g,wave)
    check_bytes('witness.tsv',(HERE/'witness.tsv').read_bytes(),samples)
    invocations = {int(pc,16):(name,args) for pc,_,name,args in lines(samples,w.FIELDS.strip())}
    require(len(invocations)==1264, 'literal shape count')
    bodies = {}
    header = None
    for letter in '0123456789abcdef':
        rel = f'operations/{letter}.cpp'
        text = pin(g/rel,files[rel]).decode('ascii')
        prefix = text[:text.index('namespace whole {\n')+len('namespace whole {\n')]
        if header is None:
            header = prefix
        require(prefix == header, 'kernel includes')
        for match in SIG.finditer(text):
            bodies[match[1]] = match[0]
    # Two shapes differ from an existing sealed source example only by typed
    # register labels and immediate parameters. No change of operations or widths.
    listing = w.indexes(g)
    for pc,other,renames in [(0x49b015,0x4c2480,{12:8,20:12}),(0x49b029,0x4a2338,{24:28,8:4})]:
        stream, source = w.band_view(g,listing,other & 0xffff0000)
        old = next(line.partition(b',')[2] for line in stream.splitlines() if line.startswith(f'[{other},'.encode()))
        same = re.sub(rb'\["register",(\d+),4\]', lambda m:f'["register",{renames.get(int(m[1]),int(m[1]))},4]'.encode(),old)
        row = rows[pc][1]
        name,args = w.invocation(w.statement(source,other),other,row[2],same,w.fields(row))
        body = re.sub(r's\.reg\((\d+),4\)',lambda m:f's.reg({renames.get(int(m[1]),int(m[1]))},4)',bodies[name])
        suffix = kernel_hash(body,row[1])
        key = name[:-16]+suffix
        require(key not in bodies,'unexpected variant')
        bodies[key] = body.replace(name,key)
        invocations[pc] = key,args
    for pc,other,slot in [(0x46db36,0x40a569,w.CALL_SLOT),(0x52b980,0x4275b5,w.MOV_SLOT)]:
        rel = f'bands/{other & 0xffff0000:08x}.cpp'
        donor = w.statement(pin(g/rel,files[rel]),other).decode('ascii')
        reason = w.held_slot(rows[pc][1])
        require(reason and f',"{reason}"); // ' in donor and json.loads(donor.split('// ')[1])[0][2]==[slot], 'slot witness')
    names = {key for key,args in invocations.values()}
    require(len(names)==249, 'kernel count')
    for pc,(key,args) in invocations.items():
        _,size,form,ops = rows[pc][1]
        result = 'bool' if form.startswith('J') else 'void'
        params = ''.join(f',Word p{i}' for i in range(args.count(',')))
        head = f'{result} {key}(Client& m,u32 pc{params})'
        require(bodies[key].startswith(head+' {\n') and key==f'op_{form}_{kernel_hash(bodies[key],size)}', 'kernel identity')
    return invocations, {key:bodies[key] for key in names},header.splitlines()


def kernel_hash(body,size):
    prefix = f' {{\n    Step s(m,pc,{size});\n    '
    require(prefix in body and body.endswith('\n}\n'), 'kernel shape')
    payload = body.split(prefix,1)[1][:-3]
    return sha(f'{size}:Step:{payload}'.encode('ascii'))[:16]


def classify(item, invocations, owners, rows):
    entry,row,selectors,raw = item
    pc,size,form,ops = row
    target = ''
    if ops[-1][0] in ('BRANCH','CBRANCH','CALL'):
        node = ops[-1][2][0]
        require(node[0]=='ram' and node[2]==4, 'typed target')
        target = hex(node[1])
    held = w.held_slot(row)
    if form=='CALL' and not held:
        if not target:
            require(raw.startswith('ff') and ops[-1][0]=='CALLIND','non-direct call')
            held = 'not-near-direct-call'
        else:
            require(raw.startswith('e8') and size==5,'call shape')
            destination = int(target,16)
            held = 'call-unresolved-entry' if destination not in owners else 'call-thunk' if owners[destination] else 'call-unowned-resume'
    if held:
        tape = json.dumps(ops,separators=(',',':'))
        return 'stop',target,held,f'return stop({pc:#x},"{form}","{held}"); // {tape}'
    if form == 'RET':
        amount = {'c3':0,'c20400':4,'c20800':8,'c20c00':12,'c21000':16}[raw]
        require(ops[-1][0]=='RETURN' and (not amount or ops[-2][2][-1]==['const',amount,4]), 'return literal')
        return 'ret','','',f'return ret(m,{pc:#x},{size},{amount});'
    if form == 'MOVSD.REP':
        require((raw,selectors,target)==('f3a5','0404',hex(pc)) and ops[1][2][0]==['ram',pc+size,4], 'REP operands')
        call = f'move_string<4>(m,{pc:#x})'
    else:
        name,args = invocations[pc]
        call = f'{name}(m,{pc:#x}{args})'
    if target:
        require(rows[int(target,16)][0]==entry, 'cross-packet branch')
        return 'branch',target,'',f'return branch(0x0,{target},{pc+size:#x},{call});'
    return 'native','','',call+';'


def origin_bytes(root,rows,spans,owners):
    directory = root/'runs/sho-detached-methods-913311e/sources'
    parent = json.loads(pin(directory/'manifest.json',PARENT))
    require(parent['linked'] is False and parent['runtime_authority'] is False and parent['predecessor_index']==INDEX, 'W43 permissions')
    old = {f:pin(directory/f,d) for f,d in parent['files'].items()}
    source = old['review.cpp'].decode('ascii').splitlines()
    output = ['layer\tentry\tpc\ttarget']
    for loc,site in zip(lines(old['locations.tsv'],LHEAD),lines(old['sites.tsv'],SHEAD),strict=True):
        entry,end,pc,line = loc
        require(site[0]==pc and not site[3] and source[int(line)-1]==f'case {pc}:' and int(pc,16) not in rows, 'W43 case')
        if site[7]=='call-unresolved-entry':
            require(site[4:6]==['CALL','stop'] and int(site[6],16) in spans, 'parent origin')
            output.append(f'43\t{entry}\t{pc}\t{site[6]}')
    for pc,(entry,row,sel,raw) in rows.items():
        if row[2]=='CALL' and row[3][-1][0]=='CALL':
            to = row[3][-1][2][0][1]
            if to not in owners:
                require(to in spans, 'unknown secondary origin')
                output.append(f'44\t{entry:#x}\t{pc:#x}\t{to:#x}')
    require(len(output)==47, 'origin count')
    return encoded(output)


def encoded(items):
    return ('\n'.join(items)+'\n').encode('ascii')


def physical(rows,spans,owners,refs,bodies,header,origins):
    # Compare every physical line, including prologues, orphan closures, headers,
    # declaration sets, non-kernel cases, definitions and final byte.
    source,sites,locations = [],[SHEAD],[LHEAD]
    kinds,stops = Counter(),Counter()
    blocks = []
    for band, pcs in itertools.groupby(rows, key=lambda pc:pc>>16):
        pcs = list(pcs)
        names = sorted({refs[pc][0] for pc in pcs if pc in refs})
        source.extend(BHEAD)
        source.extend(bodies[n].split(' {\n')[0]+';' for n in names)
        for entry, group in itertools.groupby(pcs, key=lambda pc:rows[pc][0]):
            source.extend([f'Transfer orphan_{entry:08x}([[maybe_unused]] Client& m,u32 pc) {{','switch(pc) {'])
            first = len(source)+1
            tally = Counter()
            for pc in group:
                _,(_,size,form,ops),_,_ = rows[pc]
                kind,target,why,line = classify(rows[pc],refs,owners,rows)
                sites.append(f'{pc:#x}\t{size}\t{len(ops)}\t\t{form}\t{kind}\t{target}\t{why}')
                locations.append(f'{entry:#x}\t{spans[entry]:#x}\t{pc:#x}\t{len(source)+1}')
                source.extend([f'case {pc:#x}:',f'// guest {pc:#x} size={size} ops={len(ops)} kind={kind}',line])
                kinds[kind]+=1
                tally[kind]+=1
                if why:
                    stops[why]+=1
            require(kind in ('ret','branch','stop') and pc+size==spans[entry], 'nonterminal end')
            blocks.append((hex(entry),hex(spans[entry]),first,len(source)-2,sum(tally.values()),tally['stop']))
            source.extend(['default: return stop(pc,"dispatch","unaligned instruction");','}','}'])
        source.append('}')
    for letter in '0123456789abcdef':
        group = sorted(n for n in bodies if n[-16]==letter)
        if group:
            source.extend(header)
            for key in group:
                source.extend(bodies[key].splitlines())
            source.append('}')
    require(len(blocks)==len(spans) and sum(kinds.values())==1440,'physical shape')
    data = {'review.cpp':encoded(source),'sites.tsv':encoded(sites),'locations.tsv':encoded(locations),'origins.tsv':origins}
    manifest = dict(schema=1,scope='detached-helpers-only',runtime_authority=False,linked=False,predecessor_index=INDEX,
                    roster=ROSTER,parent_manifest=PARENT,trial=w.TRIAL,second=w.SECOND,owners=OWNERS,
                    files={k:sha(v) for k,v in data.items()},entries=len(blocks),rows=len(rows),kinds=kinds,stops=stops,kernels=len(bodies))
    data['manifest.json'] = (json.dumps(manifest,sort_keys=True,indent=2)+'\n').encode('ascii')
    return data,dict(manifest,blocks=blocks,lines=len(source),manifest_sha256=sha(data['manifest.json']))


def controls():
    # Completely invented structured strings; no operations are executed.
    base = b'Transfer orphan_00000100\ncase 0x100:\n// guest 0x100 size=1 ops=1 kind=stop\nreturn stop(0x100,"X","held"); // []\n}\n'
    wrong = {'owned':base.replace(b'orphan',b'fn'), 'duplicate':base+base, 'wrong_pc':base.replace(b'0x100',b'0x101',1),
             'active':base.replace(b'stop(',b'call('),'missing_tape':base.replace(b' // []',b''),
             'new_entry':base+b'int main();\n','CRLF':base.replace(b'\n',b'\r\n'),'line_shift':b'\n'+base}
    rejected = []
    for label,other in wrong.items():
        try:
            check_bytes(label,other,base)
        except ValueError:
            rejected.append(label)
    synthetic = b'1,"X",[["X",null,[["const",2,4],["register",4,4],["const",2,4]]]]]'
    for label,other in [('alias',synthetic.replace(b'2,4',b'7,4',1)),('width',synthetic.replace(b'2,4',b'2,1')),
                        ('register',synthetic.replace(b'4,4',b'0,4')),('form',synthetic.replace(b'X',b'Y'))]:
        try:
            w.invocation(b'op_X_1111111111111111(m,0x100,0x2u);',256,'X',synthetic,other)
        except ValueError:
            rejected.append(label)
    require(len(rejected)==12,'negative controls')
    return rejected


def main():
    cli = argparse.ArgumentParser()
    for key in ['root','baseline','roster','post']:
        cli.add_argument('--'+key,type=Path,required=key!='post')
    for key in ['baseline-sha','baseline-catalog-sha','baseline-index-sha','roster-sha']:
        cli.add_argument('--'+key,required=True)
    args = cli.parse_args()
    require((args.baseline_sha,args.baseline_catalog_sha,args.baseline_index_sha,args.roster_sha)==(SITES,w.CATALOG,INDEX,ROSTER),'supplied pins')
    root,g,roster = args.root,args.root/args.baseline,args.root/args.roster
    wave = roster.parent
    packets = w.trials(wave)
    rows = {x[1][0]:x for x in packets}
    files,spans,owners = boundaries(g,roster,wave,packets)
    refs,bodies,header = references(g,files,wave,rows)
    origins = origin_bytes(root,rows,spans,owners)
    data,report = physical(rows,spans,owners,refs,bodies,header,origins)
    report['synthetic_rejections'] = controls()
    report['sealed_files'] = len(files)
    report['post_verified'] = args.post is not None
    if args.post is not None:
        post = root/args.post
        require(set(f.name for f in post.iterdir()) == set(data),'unexpected post files')
        for name,expected in data.items():
            check_bytes(name,(post/name).read_bytes(),expected)
        require(report['manifest_sha256']==POST,'post pin')
    print(json.dumps(report,sort_keys=True,indent=2))


if __name__ == '__main__':
    main()
