"""W46 detached reference evidence. Static byte, typed-record and TSV comparisons only."""
import argparse
import csv
import gzip
import hashlib
import io
import json
import struct
from collections import Counter
from dataclasses import dataclass
from pathlib import Path


BASE = 'runs/sho-gap-methods-913311e/generated'
ROSTER = 'runs/sho-mixed-tails-913311e/inspection.tsv'
LABELS = 'runs/sho-source-labels-913311e/labels.tsv'
IMAGE = 'Storm Hawks Sky Race/dev/game/sho.exe'
SITES = '771f1b074e08983ab314e5b0155e9daae42fd4fd27a9008a1f26aaca881b267b'
CAT = '1623e65867968c482ed990ded8114740cea097065fab0ae8fa83279a051855c7'
INDEX = '33c9b150f3cf0bb2c68cb4b6af9a40d6635750dea912327788038e51d9adcd23'
INSPECT = '35f5d38a17d81b3eca6389e2974911fea9246d67bd8cde3e2b3961a460436f04'
SLOTHASH = '18d5680012ec984fce3bee8ea6e88056d14af619cc3fbbce7a43d1d520a48e27'
IMAGEHASH = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
OWNERHASH = 'bf2fcabcbaf852dea279db0ddd1d25f03f2dd2ebfc1c7792e10b220d65610142'
TRIALS = ['91634d9bc56176f075aa144647e80cca162e040d4ce44cc3210d34a16bf1ff3a',
          '035f0f215419f8ab07ab880243dc8469c18f57a951299d5da6dc690c93fa8dc3',
          'ccd0f475cfd6a4e59e7eae14f0bc07a61021cf241fd2000425e78395f7a812c4',
          'bbcb7d8612aecc26f1c057ba2bbd34fc1aa1178d9294c6d03ea83ed3dad10500']
TABLEHEADER = 'pc entry cmp ja default reg table targets'.split()


class Rejected(ValueError):
    pass


def need(ok, message):
    if not ok:
        raise Rejected(message)


def digest(b):
    return hashlib.sha256(b).hexdigest()


def sealed(path, expected):
    data = path.read_bytes()
    need(digest(data) == expected, f'input seal: {path}')
    return data


def tsv(blob, fields=None):
    reader = csv.DictReader(io.StringIO(blob.decode('ascii'), newline=''), delimiter='\t')
    if fields:
        need(reader.fieldnames == fields, f'expected header {fields}')
    return reader


class Image:
    def __init__(self, data):
        need(data[:2] == b'MZ', 'DOS signature')
        pe = struct.unpack_from('<I', data, 60)[0]
        need(data[pe:pe+4] == b'PE\0\0', 'PE signature')
        machine, count = struct.unpack_from('<HH', data, pe+4)
        optional_length, = struct.unpack_from('<H', data, pe+20)
        opt = pe + 24
        need(machine == 0x14c and data[opt:opt+2] == b'\x0b\x01' and optional_length >= 96, 'i386 PE32 header')
        base, = struct.unpack_from('<I', data, opt+28)
        self.data = data
        self.sections = []
        for i in range(count):
            name, size, rva, raw_length, offset = struct.unpack_from('<8sIIII', data, opt + optional_length + 40*i)
            need(offset + raw_length <= len(data), 'raw section exceeds file')
            self.sections.append((base+rva, min(size, raw_length), offset, name.rstrip(b'\0')))

    def offset(self, va, size, section):
        matches = [(off+va-lo, name) for lo, extent, off, name in self.sections
                   if lo <= va and va+size <= lo+extent]
        need(size > 0 and len(matches) == 1 and matches[0][1] == section, f'file-backed {section!r} span {va:#x}+{size}')
        return matches[0][0]

    def at(self, va, size, section=b'.text'):
        start = self.offset(va, size, section)
        return self.data[start:start+size]

    def word(self, va, section):
        return int.from_bytes(self.at(va, 4, section), 'little')


@dataclass
class Row:
    pc: int
    size: int
    mn: str
    ops: list
    raw: bytes
    widths: bytes
    entry: int
    source: str
    origin: int | None


def spans(blob):
    out = {}
    for r in tsv(blob, ['entry', 'ranges']):
        e = int(r['entry'], 16)
        start, end = (int(x, 16) for x in r['ranges'].split('-'))
        need(start == e and e <= end and (not out or e >= next(reversed(out.values()))), 'ordered contiguous roster spans')
        out[e] = end+1
    return out


def put(rows, e, rec, blob, widths, source, origin, pe, ends):
    pc, size, mn, ops = rec
    need(pc not in rows and size > 0 and pc+size <= ends[e], f'ambiguous or crossing row {pc:#x}')
    need(len(blob) == size and pe.at(pc, size) == blob, f'physical row {pc:#x}')
    need(len(widths) == sum(op[0] in ('LOAD', 'STORE') for op in ops), f'width count {pc:#x}')
    rows[pc] = Row(pc, size, mn, ops, blob, widths, e, source, origin)


def rows_from_inputs(base, mixed, spans_by_entry, pe, cat):
    old = base.parent
    origins = [('w42-trial', old, 'trial', 'seeds.tsv'), ('w46-trial', mixed, 'trial', 'seeds.tsv'),
               ('w46-second', mixed, 'second', 'secondary.tsv'), ('w46-last', mixed, 'last', 'last.tsv')]
    rows = {}
    def entry(pc):
        return next((lo for lo, end in spans_by_entry.items() if lo <= pc < end), None)
    for (source, prefix, sub, seed_file), index_seal in zip(origins, TRIALS, strict=True):
        folder = prefix/sub
        ix = json.loads(sealed(folder/'index.json', index_seal))
        # The W42 rollback trial predates the published W42 gap subtraction.
        gap_seal = ('2a2a6b047ccc9b3c2fd4cea52257c0690393c09d92de3f1a981b073511b02b87'
                    if source == 'w42-trial' else cat['files']['gaps.tsv'])
        need(ix['authorized'] is False and ix['rollback_verified'] is True and ix['image'] == IMAGEHASH
             and ix['gaps'] == gap_seal, f'rollback index {source}')
        seeds = {int(r['entry'], 16): int(r['limit'], 16) for r in tsv(sealed(prefix/seed_file, ix['seeds']))}
        lines = sealed(folder/'packets.jsonl', ix['packets']).splitlines()
        need(len(lines) == ix['rows'], f'packet count {source}')
        for line in lines:
            origin, rec, tape, raw = json.loads(line)
            pc, size = rec[:2]
            e = entry(pc)
            if e is None:
                continue
            need(origin <= pc < pc+size <= seeds[origin] and any(lo <= pc < pc+size <= hi for lo, hi in ix['bodies'][hex(origin)]['ranges']), f'packet range {pc:#x}')
            put(rows, e, rec, bytes.fromhex(raw), bytes.fromhex(tape), source, origin, pe, spans_by_entry)
    indexed = old/'export/indexed'
    # Bind directory and stream start/length rules to the sealed W42 catalog.
    ix = json.loads(sealed(indexed/'index.json', cat['inputs']['compiler']['runs/sho-gap-methods-913311e/export/indexed/index.json']))
    name = 'sho.text.jsonl.gz'
    seals = ix['artifacts']
    need(ix['sha256'] == IMAGEHASH and seals[name] == cat['inputs']['listing'], 'indexed stream identity')
    compressed = sealed(indexed/name, seals[name]); widths = sealed(indexed/(name+'.widths'), seals[name+'.widths'])
    bands = {pc & ~0xffff for pc in spans_by_entry}
    for b in tsv(sealed(indexed/(name+'.tsv'), seals[name+'.tsv'])):
        if int(b['band_va'], 16) not in bands:
            continue
        off, length, cursor, tape_length = (int(b[x]) for x in ('file_offset', 'compressed_bytes', 'widths_offset', 'widths_bytes'))
        block = memoryview(compressed)[off:off+length]
        need(digest(block) == ix['bands'][b['band_va']], 'indexed compressed band seal')
        end = cursor+tape_length
        for line in gzip.decompress(block).splitlines():
            rec = json.loads(line)
            count = sum(op[0] in ('LOAD','STORE') for op in rec[3])
            e = entry(rec[0]); after = cursor+count
            if e is not None:
                put(rows, e, rec, pe.at(rec[0], rec[1]), widths[cursor:after], 'w42-listed', None, pe, spans_by_entry)
            cursor = after
        need(cursor == end, 'indexed width endpoint')
    cursor = dict((e,e) for e in spans_by_entry)
    for pc, r in sorted(rows.items()):
        need(cursor[r.entry] == pc, f'non-contiguous footprint before {pc:#x}')
        cursor[r.entry] += r.size
    need(cursor == spans_by_entry, 'entry endpoint disagreement')
    return rows


def baseline_sites(blob, rows):
    # Only W42-listed rows are sites. A signed trial row must not be a W42 site.
    expected = {hex(pc).encode(): r for pc,r in rows.items()}
    found = set()
    for line in io.BytesIO(blob):
        pc, _, rest = line.partition(b'\t')
        if pc not in expected:
            continue
        r = expected[pc]
        size, ops, owner, mn, _, _, _ = rest.rstrip(b'\r\n').split(b'\t')
        need(r.source == 'w42-listed' and r.pc not in found and owner == b'' and int(size) == r.size
             and int(ops) == len(r.ops) and mn.decode() == r.mn, f'W42 ownerless landing metadata {r.pc:#x}')
        found.add(r.pc)
    need(found == {pc for pc,r in rows.items() if r.source == 'w42-listed'}, 'W42 listed footprint')


def slot_evidence(pe, label_blob, entries):
    result = {}
    for row in tsv(label_blob):
        if row['source'] != 'slots' or row['name'] != 'tp_richcompare' or row['role'] != 'slot':
            continue
        e = int(row['target'],16)
        if e not in entries:
            continue
        witness = int(row['witness'], 16); header = witness - 0x64
        name = row['scope'].encode('ascii') + b'\0'
        need(witness % 4 == 0 and pe.word(witness,b'.data') == e, f'physical slot target {witness:#x}')
        count, metatype, ob_size, string = struct.unpack('<IIII', pe.at(header, 16, b'.data'))
        need(count == 1 and ob_size == 0 and pe.word(metatype+4,b'.data') == metatype, 'local type header')
        need(pe.at(string,len(name),b'.rdata') == name, 'slot type name')
        need(e not in result, 'ambiguous slot-to-entry association')
        result[e] = dict(scope=row['scope'], field=row['name'], slot_line=int(row['line']), header=hex(header),
                         name_pointer=hex(string), cell=hex(witness), file_offset=hex(pe.offset(witness,4,b'.data')),
                         bytes=pe.at(witness,4,b'.data').hex(), target=hex(e))
    need(set(result) == entries, 'all table entries require exact slot witnesses')
    return result


def v(space, value, size=4):
    return [space,value,size]


def tmp(row, i, size):
    node = row.ops[i][1]
    need(isinstance(node,list) and len(node) == 3 and node[0] == 'unique' and type(node[1]) is int
         and node[1] >= 0 and node[2] == size, f'temporary shape {row.pc:#x}:{i}')
    return node


def op(code, dst, *src):
    return [code, dst, list(src)]


def check_cmp(row, reg):
    r = v('register',reg); cf = v('register',512,1); of = v('register',523,1)
    sf = v('register',519,1); zf = v('register',518,1); pf = v('register',514,1)
    five = v('const',5); zero = v('const',0)
    need(row.mn == 'CMP' and row.size == 3 and row.widths == b'' and row.raw == bytes((0x83,0xf8+reg//4,5)), 'CMP immediate/register field')
    need(len(row.ops) == 10, 'CMP typed cardinality')
    x, d, masked, bits, parity = [tmp(row,k,w) for k,w in [(0,4),(3,4),(6,4),(7,1),(8,1)]]
    need(row.ops == [op('COPY',x,r),op('INT_LESS',cf,x,five),op('INT_SBORROW',of,x,five),op('INT_SUB',d,x,five),
                     op('INT_SLESS',sf,d,zero),op('INT_EQUAL',zf,d,zero),op('INT_AND',masked,d,v('const',255)),
                     op('POPCOUNT',bits,masked),op('INT_AND',parity,bits,v('const',1,1)),op('INT_EQUAL',pf,parity,v('const',0,1))],
         'CMP typed selector/bound/flag record')


def check_pop(row, reg):
    need(row.mn == 'POP' and row.size == 1 and len(row.raw) == 1 and 0x58 <= row.raw[0] <= 0x5f
         and row.widths == b'\x08' and len(row.ops) == 4, 'interposed POP byte/width')
    dest = (row.raw[0]-0x58)*4; sp = v('register',16); temp = tmp(row,0,4)
    need(dest not in (16,reg) and row.ops == [op('COPY',temp,v('const',0)),op('LOAD',temp,v('space','ram',0),sp),
         op('INT_ADD',sp,sp,v('const',4)),op('COPY',v('register',dest),temp)], 'POP typed bridge')


def check_ja(row):
    need(row.mn == 'JA' and len(row.ops) == 3 and row.widths == b'', 'JA kind/width')
    joined, negated = tmp(row,0,1), tmp(row,1,1)
    prefix, width = (b'\x77',1) if row.size == 2 else (b'\x0f\x87',4)
    need(len(row.raw) == row.size == len(prefix)+width and row.raw.startswith(prefix), 'JA encoding')
    default = row.pc+row.size+int.from_bytes(row.raw[len(prefix):],'little',signed=True)
    need(row.ops == [op('BOOL_OR',joined,v('register',512,1),v('register',518,1)),op('BOOL_NEGATE',negated,joined),
                     op('CBRANCH',None,v('ram',default),negated)], 'JA typed flags/physical reference')
    return default


def projection(r, pe):
    return dict(pc=hex(r.pc), source=r.source, origin='' if r.origin is None else hex(r.origin),
                entry=hex(r.entry), size=r.size, mnemonic=r.mn, pe_offset=hex(pe.offset(r.pc,r.size,b'.text')),
                bytes=r.raw.hex(), widths=r.widths.hex(), opcodes=[x[0] for x in r.ops])


def one_table(r, rows, ends, ends_at, pe):
    need(r.mn == 'JMP' and r.size == len(r.raw) == 7 and r.raw[:2] == b'\xff\x24'
         and r.widths == b'\x04' and len(r.ops) == 4, 'FF24 encoding/width')
    sib = r.raw[2]; index = (sib >> 3) & 7; reg = 4*index
    need(sib & 0xc7 == 0x85 and index != 4, 'FF24 scale/index/base')
    base = int.from_bytes(r.raw[3:7],'little')
    mul, addr, word = [tmp(r,k,4) for k in (0,1,2)]
    need(r.ops == [op('INT_MULT',mul,v('register',reg),v('const',4)),op('INT_ADD',addr,v('const',base),mul),
                   op('LOAD',word,v('space','ram',0),addr),op('BRANCHIND',None,word)], 'FF24 typed multiply/base/load/indirect chain')
    def prior(at):
        p = ends_at.get(at)
        need(p is not None and p.entry == r.entry and p.pc+p.size == at, 'guard record adjacency')
        return p
    ja = prior(r.pc); default = check_ja(ja); cmp = prior(ja.pc); guard = [ja,r]
    if cmp.mn == 'POP':
        check_pop(cmp,reg);guard.insert(0,cmp);cmp = prior(cmp.pc)
    check_cmp(cmp,reg);guard.insert(0,cmp)
    # JSON booleans compare equal to 0/1 in Python; these are typed integer
    # fields. A textual match of the operation names alone is insufficient.
    for row in guard:
        for _,dst,inputs in row.ops:
            for node in ([dst] if dst is not None else []) + inputs:
                need(type(node[2]) is int and (node[0] == 'space' or type(node[1]) is int), 'non-integer typed guard slot')
    need(base % 4 == 0 and all(base+24 <= lo or base >= hi for lo,hi in ends.items()), 'table alignment / data disjoint from cases')
    data = pe.at(base,24); targets = struct.unpack('<6I',data)
    def landing(pc):
        landed = rows.get(pc)
        need(landed is not None and landed.entry == r.entry and landed.pc == pc and pc+landed.size <= ends[r.entry],
             f'exact same-scope row landing {pc:#x}')
        return projection(landed,pe)
    arms = [dict(index=i,cell=hex(base+4*i),file_offset=hex(pe.offset(base+4*i,4,b'.text')),
                 bytes=data[i*4:i*4+4].hex(),landing=landing(pc)) for i,pc in enumerate(targets)]
    vals = [hex(x) for x in (r.pc,r.entry,cmp.pc,ja.pc,default,reg,base)] + [','.join(map(hex,targets))]
    ref = dict(zip(TABLEHEADER,vals,strict=True))
    return dict(reference=ref, table_offset=hex(pe.offset(base,24,b'.text')), table_bytes=data.hex(),
                guard=[dict(**projection(p,pe),typed=p.ops) for p in guard], default=landing(default), arms=arms)


def derive(rows, ends, pe):
    ends_at = {r.pc+r.size:r for r in rows.values()}
    out = []
    for pc,r in sorted(rows.items()):
        if r.raw.startswith(b'\xff\x24'):
            out.append(one_table(r,rows,ends,ends_at,pe))
        elif r.mn == 'JMP' and [x[0] for x in r.ops] == ['INT_MULT','INT_ADD','LOAD','BRANCHIND']:
            raise Rejected(f'typed table lacks FF24 bytes at {pc:#x}')
    bases = sorted(int(t['reference']['table'],16) for t in out)
    need(all(a+24 <= b for a,b in zip(bases,bases[1:])), 'overlapping table data')
    return out


def check_held(gaps, packed, switches, pe, tables):
    """The six original dwords are gap data, not W42 registered switch cells."""
    wanted = {int(t['reference']['table'],16) for t in tables}
    pcs = {int(t['reference']['pc'],16) for t in tables}
    seen = set(); offset = 0
    for r in tsv(gaps, ['start','end_exclusive','bytes','sha256']):
        lo, hi = int(r['start'],16), int(r['end_exclusive'],16)
        n = int(r['bytes'])
        need(hi-lo == n > 0, 'gap length')
        covered = {p for p in wanted if lo <= p < hi}
        if covered:
            data = memoryview(packed)[offset:offset+n]
            need(len(data) == n and digest(data) == r['sha256'] and data == pe.at(lo,n), 'gap-pack/PE evidence mismatch')
            need(covered.isdisjoint(seen) and all(p+24<=hi for p in covered), 'partial or duplicate table gap')
            seen.update(covered)
        offset += n
    need(offset == len(packed) and seen == wanted, 'missing held table data')
    for r in tsv(switches, ['pc','owner','cmp','ja','default','reg','table','targets']):
        base = int(r['table'],16); end = base+4*len(r['targets'].split(','))
        need(int(r['pc'],16) not in pcs and all(p+24<=base or p>=end for p in wanted), 'table already used by registered switch')


def tables_tsv(tables):
    lines = ['\t'.join(TABLEHEADER)] + ['\t'.join(t['reference'][key] for key in TABLEHEADER) for t in tables]
    return ('\n'.join(lines)+'\n').encode('ascii')


def compare_tables(expected, actual):
    need(actual == expected, 'ordered literal table TSV mismatch')


def indexed_tsv(blob, key, fields):
    out = {}
    for r in tsv(blob,fields):
        pc = int(r[key],16)
        need(pc not in out, 'duplicate post record')
        out[pc] = r
    return out


def check_post(post, tables, rows, ends, catalog):
    manifest = json.loads((post/'manifest.json').read_bytes())
    need(type(manifest['schema']) is int and manifest['schema'] == 1 and manifest['scope'] == 'detached-mixed-only'
         and manifest['runtime_authority'] is False and manifest['linked'] is False, 'manifest authority boundary')
    need((manifest['predecessor_index'],manifest['roster'],manifest['owners'],manifest['trials']) == (INDEX,INSPECT,OWNERHASH,TRIALS), 'manifest input identities')
    need(set(manifest['files']) == {'tables.tsv','sites.tsv','locations.tsv','provenance.tsv','review.cpp'}, 'manifest payload set')
    def file(name): return sealed(post/name,manifest['files'][name])
    compare_tables(catalog,file('tables.tsv'))
    sites = indexed_tsv(file('sites.tsv'),'va','va size ops owner mnemonic kind target reason'.split())
    locations = indexed_tsv(file('locations.tsv'),'pc','entry end pc line'.split())
    prov = indexed_tsv(file('provenance.tsv'),'pc','pc entry source origin bytes widths'.split())
    for table in tables:
        vals = table['reference']; entry = int(vals['entry'],16)
        for w in [*table['guard'],table['default'],*(a['landing'] for a in table['arms'])]:
            pc = int(w['pc'],16); r = rows[pc]; s = sites[pc]; l = locations[pc]
            need((s['size'],s['ops'],s['owner'],s['mnemonic']) == (str(r.size),str(len(r.ops)),'',r.mn),f'post typed site {pc:#x}')
            need((l['entry'],l['end']) == (hex(entry),hex(ends[entry])) and int(l['line']) > 0, f'post exact location {pc:#x}')
            need(prov[pc] == dict(pc=hex(pc),entry=hex(entry),source=r.source,origin=w['origin'],bytes=r.raw.hex(),widths=r.widths.hex()),f'post provenance {pc:#x}')
        for w in table['guard']:
            s = sites[int(w['pc'],16)]
            if w['pc'] == vals['pc']: expected = ('stop','','indirect-or-local-branch')
            elif w['pc'] == vals['ja']: expected = ('branch',vals['default'],'')
            else: expected = ('native','','')
            need((s['kind'],s['target'],s['reason']) == expected, f'post guard stop/reference {w["pc"]}')


def main():
    p = argparse.ArgumentParser(description=__doc__)
    for key,default in [('root','.'),('baseline',BASE),('baseline-sha',SITES),('baseline-catalog-sha',CAT),('baseline-index-sha',INDEX),('roster',ROSTER),('roster-sha',INSPECT)]:
        p.add_argument('--'+key,default=default)
    p.add_argument('--post');p.add_argument('--emit',type=Path,help='exclusive-create independent tables.tsv');p.add_argument('--evidence',type=Path,help='exclusive-create table witness JSON')
    a = p.parse_args(); root = Path(a.root); base = root/a.baseline; roster = root/a.roster
    need((a.baseline_sha,a.baseline_catalog_sha,a.baseline_index_sha,a.roster_sha)==(SITES,CAT,INDEX,INSPECT),'supplied input pins differ from W46 contract')
    ix = json.loads(sealed(base.parent/'INDEX.json',INDEX)); c = json.loads(sealed(base/'generated.json',CAT))
    need(ix['input_sha256'] == c['inputs']['client'] == IMAGEHASH and ix['live_clearance'] is False and ix['observed_gameplay'] is False
         and ix['integrity']['generated/generated.json'] == CAT and ix['integrity']['generated/sites.tsv'] == c['files']['sites.tsv'] == SITES
         and c['inputs']['functions'] == OWNERHASH, 'W42 binding')
    sealed(base.parent/'export/functions.tsv',OWNERHASH)
    pe = Image(sealed(root/IMAGE,IMAGEHASH)); ends = spans(sealed(roster,INSPECT)); rows = rows_from_inputs(base,roster.parent,ends,pe,c)
    baseline_sites(sealed(base/'sites.tsv',SITES),rows)
    tables = derive(rows,ends,pe); entries = {int(t['reference']['entry'],16) for t in tables}
    check_held(*(sealed(base/name,c['files'][name]) for name in ('gaps.tsv','unlisted.bin','switches.tsv')),pe,tables)
    slots = slot_evidence(pe,sealed(root/LABELS,SLOTHASH),entries)
    for t in tables: t['slot'] = slots[int(t['reference']['entry'],16)]
    need(Counter(t['slot']['scope'] for t in tables) == {'tuple':1,'str':2,'unicode':1}, 'named slot table coverage')
    catalog = tables_tsv(tables)
    if a.post: check_post(root/a.post,tables,rows,ends,catalog)
    result = dict(scope='reference-only', runtime_authority=False, linked=False, post=a.post is not None,
                  tables_sha256=digest(catalog), references=len(tables), dwords=sum(len(t['arms']) for t in tables),
                  distinct_arm_pcs=len({a['landing']['pc'] for t in tables for a in t['arms']}),
                  defaults=[t['reference']['default'] for t in tables])
    if a.emit:
        with a.emit.open('xb') as f:f.write(catalog)
    if a.evidence:
        with a.evidence.open('xb') as f:f.write((json.dumps(dict(**result,tables=tables),indent=2)+'\n').encode('ascii'))
    print(json.dumps(result,sort_keys=True))


if __name__ == '__main__':
    main()
