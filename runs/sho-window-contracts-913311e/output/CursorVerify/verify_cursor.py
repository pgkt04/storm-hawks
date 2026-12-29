"""Read-only cursor/ABI evidence. No input code is imported, evaluated or run.

Print only hashes, typed instruction/selector metadata, offsets and resource
metadata. This checker closes a narrow evidence profile, not a PE loader,
resource fallback policy, handle allocator, dispatch grant, or P-Code engine.
"""
import argparse
import csv
import gzip
import hashlib
import io
import json
import re
import struct
from dataclasses import dataclass
from pathlib import Path

CLIENT = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
INDEX = '87f60946008f9ad6e9f2fcc251bdaae28dd8958ad84f3611c629726fb3ca257e'
EXPORT = 'f4b1e4c2841d2c0109da733a18b7af217058ae1225cc90df31ba1d2d2139d4db'
OWNERS = '77a2c180559b306e4f9a2ab7d7868cfa2be2a86d53078974cef1fb019e21d9bc'
PAGE = 4096


class Refused(ValueError):
    pass


def need(ok, what):
    if not ok:
        raise Refused(what)


def sha(data):
    return hashlib.sha256(data).hexdigest()


def sealed(path, digest):
    data = path.read_bytes()
    need(sha(data) == digest, f'seal: {path.name}')
    return data


def span(data, off, n):
    need(0 <= off <= len(data) and 0 <= n <= len(data) - off, 'span outside declared owner')
    return memoryview(data)[off:off+n]


def fields(data, off, fmt):
    s = struct.Struct('<' + fmt)
    return s.unpack(span(data, off, s.size))


def one(values, what):
    values = list(values)
    need(len(values) == 1, what)
    return values[0]


def exclusive(intervals, what):
    items = sorted((start, start + length) for start, length in intervals if length > 0)
    need(all(a[1] <= b[0] for a, b in zip(items, items[1:])), what)


@dataclass(frozen=True)
class Section:
    name: bytes
    size: int
    rva: int
    raw_size: int
    raw: int
    flags: int


class Image:
    """File-backed spans only, scoped to one section; no loading or relocations."""
    def __init__(self, data, guest):
        self.data = memoryview(data)
        need(span(data, 0, 2) == b'MZ', 'DOS header')
        nt, = fields(data, 60, 'I')
        need(span(data, nt, 4) == b'PE\0\0', 'PE signature')
        machine, n, optlen = fields(data, nt+4, 'HH12xH')
        opt = span(data, nt+24, optlen)
        magic, = fields(opt, 0, 'H')
        need((machine, magic) == ((0x14c, 0x10b) if guest else (0x8664, 0x20b)), 'PE architecture')
        self.base, = fields(opt, 28 if guest else 24, 'I' if guest else 'Q')
        ds = 96 if guest else 112
        nd, = fields(opt, ds-4, 'I')
        need(0 < n <= 96 and 13 <= nd <= 16, 'section/directory count')
        self.dd = [fields(opt, ds+k*8, 'II') for k in range(nd)]
        image_size, headers = fields(opt, 56, 'II')
        st = nt+24+optlen
        need(st+40*n <= headers <= len(data), 'section table')
        self.sections = []
        for k in range(n):
            s = Section(*fields(data, st+40*k, '8sIIII12xI'))
            need(headers <= s.rva and max(s.size, s.raw_size) <= image_size-s.rva, 'virtual section extent')
            if s.raw_size:
                need(s.raw >= headers, 'raw section aliases header')
                span(data, s.raw, s.raw_size)
            self.sections.append(s)
        exclusive(((s.rva, max(s.size, s.raw_size)) for s in self.sections), 'overlapping virtual sections')
        exclusive(((s.raw, s.raw_size) for s in self.sections), 'overlapping raw sections')

    def at(self, rva, n, name=None):
        need(n > 0, 'empty PE access')
        s = one((s for s in self.sections if s.rva <= rva and rva+n <= s.rva+min(s.size,s.raw_size)),
                'missing or ambiguous initialized section')
        need(name is None or s.name.rstrip(b'\0') == name, 'wrong section')
        return s, span(self.data, s.raw+rva-s.rva, n)

    def ascii(self, at):
        s, _ = self.at(at, 1, b'.rdata')
        count = min(256, s.rva+min(s.size,s.raw_size)-at)
        v = self.at(at, count)[1]
        end = next((i for i,x in enumerate(v) if not x), None)
        need(end is not None and end > 0 and all(32 <= x < 127 for x in v[:end]), 'import name')
        return bytes(v[:end]).decode('ascii')

    def named_import(self, slot):
        iat, n = self.dd[12]
        need(n % 4 == 0 and (slot-iat) % 4 == 0 and iat <= slot <= iat+n-4, 'outside IAT')
        d, length = self.dd[1]
        need(0 < length <= 128*20 and length % 20 == 0, 'import directory length')
        descriptors = list(struct.iter_unpack('<IIIII', self.at(d,length,b'.rdata')[1]))
        need(descriptors[-1] == (0,)*5, 'missing descriptor terminator')
        hits = []
        for oft, stamp, forward, name, ft in descriptors[:-1]:
            need(oft and stamp == 0 and forward == 0 and iat <= ft < iat+n and (ft-iat) % 4 == 0, 'import descriptor')
            for off in range(0,iat+n-ft,4):
                v, = fields(self.at(oft+off,4,b'.rdata')[1],0,'I')
                w, = fields(self.at(ft+off,4,b'.rdata')[1],0,'I')
                need(v == w, 'unbound lookup and IAT differ')
                if not v:
                    break
                if ft+off == slot:
                    need(v < (1 << 31), 'ordinal import')
                    hint, = fields(self.at(v,2,b'.rdata')[1],0,'H')
                    hits.append({'module':self.ascii(name), 'name':self.ascii(v+2), 'iat_va':hex(self.base+slot),
                                 'lookup_rva':hex(oft+off), 'name_rva':hex(v), 'hint':hint})
            else:
                raise Refused('unterminated IAT')
        return one(hits, 'missing or ambiguous import owner')


@dataclass(frozen=True)
class Leaf:
    path: tuple
    dir_offsets: tuple
    entry: int
    off: int
    size: int
    codepage: int


def ownership(data, root_rva):
    """Closed numeric three-level directory profile. Prove no byte of either
    selected leaf aliases *any* other payload or directory, even unrelated types.
    No decoding, re-export, image rendering or language fallback.
    """
    leaves, areas, visited = {}, [], set()

    def visit(off, path, chain):
        need(off % 4 == 0 and off not in visited and len(visited) < 4096, 'directory alias/cycle/budget')
        visited.add(off)
        flags, _, _, _, named, n = fields(data, off, 'IIHHHH')
        need(flags == 0 and named == 0 and 0 < n <= 4096, 'non-numeric/empty/oversized directory')
        entries = span(data,off+16,8*n)
        areas.append((off,16+8*n))
        last = -1
        for ident, dest in struct.iter_unpack('<II',entries):
            need(last < ident <= 0xffff, 'non-canonical/duplicate resource id')
            last = ident
            subdir = bool(dest & 0x80000000)
            dest &= 0x7fffffff
            need(dest % 4 == 0 and subdir == (len(path) < 2), 'directory depth/type/alignment')
            key = path+(ident,)
            if subdir:
                visit(dest,key,chain+(dest,))
            else:
                need(len(leaves) < 4096 and key not in leaves, 'duplicate leaf/budget')
                rva, size, cp, reserved = fields(data,dest,'IIII')
                need(reserved == 0 and size > 0, 'invalid data entry')
                at = rva-root_rva
                span(data,at,size)
                areas.extend(((dest,16),(at,size)))
                leaves[key] = Leaf(key,chain,dest,at,size,cp)

    visit(0,(),(0,))
    exclusive(areas, 'aliased directory, entry, or resource payload')
    return leaves


def cursor(data, root_rva, root_file, base, ident):
    need(0 < ident <= 0xffff and root_file >= 0 and 0 <= base < 1 << 32 and 0 < root_rva and
         base+root_rva+len(data) <= 1 << 32, 'integer group id or PE32 address range')
    leaves = ownership(data,root_rva)
    def unique_leaf(kind, name):
        return one((leaf for key,leaf in leaves.items() if key[:2] == (kind,name)), 'missing/ambiguous resource or language')
    group = unique_leaf(12,ident)
    g = span(data,group.off,group.size)
    need(len(g) == 20 and fields(g,0,'HHH') == (0,2,1), 'not a singleton cursor group')
    width, combined_height, planes, bits, declared_size, child = fields(g,6,'HHHHIH')
    image = unique_leaf(1,child)
    need(image.path[2] == group.path[2] and image.size == declared_size, 'cursor language or size mismatch')
    # This specimen also has a unique group reference (not merely a unique
    # IMAGE_RESOURCE_DATA_ENTRY). Never infer private pixel ownership when
    # another same-language group borrows the same child.
    references=[]
    for key, other in leaves.items():
        if key[0]!=12 or key[2]!=image.path[2]:
            continue
        payload=span(data,other.off,other.size)
        reserved,kind,count=fields(payload,0,'HHH')
        need(reserved==0 and kind==2 and 0<count<=4096 and other.size==6+14*count, 'other cursor group extent')
        for i in range(count):
            ref,=fields(payload,6+14*i+12,'H')
            if ref==child:
                references.append((key[1],key[2],i))
    need(references==[(ident,image.path[2],0)],'shared cursor-group reference')
    img = span(data,image.off,image.size)
    hx, hy, hs, w, h, p, bpp, compression, image_size, _, _, colors, important = fields(img,0,'HHIiiHHIIiiII')
    need((width,combined_height,planes,bits) == (w,h,p,bpp), 'group and cursor geometry differ')
    # Scope deliberately excludes PNG, BITFIELDS, truecolor, multi-resolution
    # selection, and top-down or unbounded allocations; no pixel reads here.
    need(hs == 40 and 0 < w <= 1024 and 0 < h <= 2048 and h % 2 == 0 and
         p == 1 and bpp == 1 and compression == 0, 'unsupported monochrome DIB')
    logical_height = h//2
    need(hx < w and hy < logical_height, 'hotspot out of bounds')
    need(colors in (0,2) and important <= 2, 'palette size')
    stride = ((w*bpp+31)//32)*4
    plane = stride*logical_height
    need(image_size in (0,plane), 'DIB biSizeImage')
    layout = [('hotspot',4),('BITMAPINFOHEADER',hs),('color_table',8),('xor',plane),('and',plane)]
    need(sum(n for _,n in layout) == image.size, 'plane lengths do not close cursor extent')
    def location(off, size):
        return {'file':hex(root_file+off), 'rva':hex(root_rva+off), 'va':hex(base+root_rva+off),
                'end_va':hex(base+root_rva+off+size), 'size':size}
    def describe(leaf):
        return {'path':leaf.path, 'directory_offsets':[hex(x) for x in leaf.dir_offsets],
                'data_entry_offset':hex(leaf.entry), 'codepage':leaf.codepage, **location(leaf.off,leaf.size),
                'sha256':sha(span(data,leaf.off,leaf.size))}
    components, pos = {}, image.off
    for name,n in layout:
        components[name] = location(pos,n)
        pos += n
    return {'group':describe(group), 'cursor':describe(image), 'leaf_count':len(leaves),
            'same_language_group_references':references,
            'geometry':{'width':w,'combined_height':h,'height':logical_height,'planes':p,'bits':bpp,
                        'hotspot':[hx,hy], 'biSizeImage':image_size, 'stride':stride}, 'parts':components}


def parse_tsv(data):
    return csv.DictReader(io.StringIO(data.decode('ascii')), delimiter='\t')


def sealed_tsv(path, digest):
    # The complete sites table establishes direct arrivals. Stream it once;
    # verify its seal before returning any report.
    h = hashlib.sha256()
    with path.open('rb') as f:
        def lines():
            for line in f:
                h.update(line)
                yield line.decode('ascii')
        yield from csv.DictReader(lines(),delimiter='\t')
    need(h.hexdigest()==digest,'TSV seal: '+path.name)


# These are evidence windows, not runtime grants. Check all instructions in each
# window against raw encodings + complete W17 rows + per-space selector width
# bytes + W17 inclusive body ownership + W18 sites. Hash is over original JSONL
# rows, including LF. No arithmetic/execution on exported operations.
WINDOWS = (
 (0x4014b0,0x4014f2,0x4014b0,'558bec6aff684bae820064a1000000005081ec9c050000535657a18841a10033c5508d45f464a3000000008965f08b451050e899fbffff83c40485c00f843e010000',
  'd2d4e7d372f648160216d21f185f2b4166aec5c1c899ecb85f65c17a17476f91','0808080408080808080404040808'),
 (0x4014f2,0x401501,0x4014b0,'8b5d0868ea03000053ff1544488a00',
  'dd51ceeeffc531b7dc639fd7de6cae4405aaada9fea1ae29cc38f5988288ac7a','04080808'),
 (0x401501,0x401537,0x4014b0,'33c9894dd0894dd4894ddc894de4894de88d4dc851c745c803000000c745ccb0124000895dd88945e0c745ec4c698a00ff154c488a00',
  'f62274438c07b4ba31059ced62940bf332b0ccd1828fc2c26d1faa2e9399a228','040404040408040404040408'),
 (0x694e1b,0x694e29,0x694ce9,'50566a006800004000e887c6d6ff',
  '38297f91c0a9d62a5fb97e18fb3c9541ac4f8fc1c8457ce987dcdf47fb1eeb02','0808080808'),
)


def owner_join(pc, wanted, owners, instruction, site):
    need(instruction[0] == pc and int(site['va'],0)==pc and owners==[wanted] and int(site['owner'],0)==wanted and
         (instruction[1],len(instruction[3]),instruction[2]) == (int(site['size']),int(site['ops']),site['mnemonic']),
         'W17/W18 instruction ownership/extent join')


def checked_rows(image, export, owner_rows, sites, export_index):
    indexed = export/'indexed'
    files = {k:sealed(indexed/k,v) for k,v in export_index['artifacts'].items() if k in
             ('sho.text.jsonl.gz','sho.text.jsonl.gz.tsv','sho.text.jsonl.gz.widths','sho.text.jsonl.gz.registers.tsv')}
    prefix = 'sho.text.jsonl.gz'
    registers = {(int(r['offset'],0),int(r['bytes'])):r['name'] for r in parse_tsv(files[prefix+'.registers.tsv'])}
    need([registers[x,4] for x in (0,4,12,16,20,24)] == ['EAX','ECX','EBX','ESP','EBP','ESI'], 'register map')
    need(export_index['ram_id'] == 417 and export_index['sha256'] == CLIENT, 'selector space/image')
    evidence, rows = [], {}
    by_band = {int(r['band_va'],0):r for r in parse_tsv(files[prefix+'.tsv'])}
    for band in {lo & ~65535 for lo,*_ in WINDOWS}:
        b = by_band[band]
        packed = span(files[prefix],int(b['file_offset']),int(b['compressed_bytes']))
        need(sha(packed) == export_index['bands'][f'0x{band:08x}'], 'band seal')
        start = int(b['widths_offset'])
        k = start
        for line in gzip.decompress(packed).splitlines(keepends=True):
            pc = int(line[1:line.index(b',')])
            count = line.count(b'["space",')
            if any(lo<=pc<hi for lo,hi,*_ in WINDOWS):
                need(pc not in rows, 'duplicate W17 instruction')
                rows[pc] = (json.loads(line),line,k,span(files[prefix+'.widths'],k,count))
            k += count
        need(k == start+int(b['widths_bytes']), 'selector consumption')
    owners = {pc:[] for pc in rows}
    intervals = {}
    for r in parse_tsv(owner_rows):
        entry = int(r['entry_va'],16)
        parts = [tuple(int(x,16) for x in p.split('-')) for p in r['inclusive_ranges'].split(';')]
        if entry in {x[2] for x in WINDOWS}:
            intervals[entry]=r['inclusive_ranges']
        for a,b in parts:
            if any(a<hi and lo<=b for lo,hi,*_ in WINDOWS):
                for pc,(row,*_) in rows.items():
                    if a < pc+row[1] and pc <= b:
                        need(a<=pc<=pc+row[1]-1<=b,'instruction straddles owner')
                        owners[pc].append(entry)
    for lo,hi,owner,encoding,row_sha,widths in WINDOWS:
        actual = image.at(lo-image.base,hi-lo,b'.text')[1]
        need(actual == bytes.fromhex(encoding),'raw site window')
        h = hashlib.sha256()
        selected = bytearray()
        next_pc = lo
        for pc,(row,line,offset,side) in sorted(rows.items()):
            if not lo<=pc<hi:
                continue
            s = sites[pc]
            need(next_pc == pc,'non-contiguous W17/W18 window')
            owner_join(pc,owner,owners[pc],row,s)
            next_pc += row[1]
            h.update(line)
            selected.extend(side)
        need(next_pc==hi and h.hexdigest()==row_sha and selected.hex()==widths,'window gap/typed listing/selectors')
        evidence.append({'range':[hex(lo),hex(hi)],'owner':hex(owner),'typed_rows_sha256':row_sha,
                         'selector_file_offset':rows[lo][2],'selectors_hex':widths,'encoding_sha256':sha(actual)})
    return rows, evidence, intervals


def typed_push(ops, widths, source):
    need(len(ops)==3 and len(ops[0])==3 and bytes(widths)==b'\x08', 'push shape/selector')
    t=ops[0][1]
    need(isinstance(t,list) and len(t)==3 and t[0]=='unique' and type(t[1]) is int and t[2]==4,
         'push operand temporary')
    sp=['register',16,4]
    need(ops==[['COPY',t,[source]],['INT_SUB',sp,[sp,['const',4,4]]],
               ['STORE',None,[['space','ram',0],sp,t]]],'push source/order/width/stack slot')


def typed_call(ops, widths, pc, target, length, indirect):
    """Literal type/def-use comparisons only. No evaluation of operations."""
    need(length == (6 if indirect else 5) and 0 < pc <= 0xffffffff-length,
         'call encoding length/range')
    sp, ram = ['register',16,4], ['space','ram',0]
    dest = ['ram',target,4]
    expected = []
    if indirect:
        need(len(ops)==4 and len(ops[0])==3, 'indirect call operand count')
        t=ops[0][1]
        need(isinstance(t,list) and len(t)==3 and t[0]=='unique' and type(t[1]) is int and t[2]==4,
             'indirect target temporary')
        expected.append(['COPY',t,[dest]])
        dest=t
    expected += [['INT_SUB',sp,[sp,['const',4,4]]],
                 ['STORE',None,[ram,sp,['const',pc+length,4]]],
                 ['CALLIND' if indirect else 'CALL',None,[dest]]]
    need(bytes(widths)==b'\x08' and ops==expected,'call operands, return, or selector')


def linked_prefix(initialized, encoded, rights, pointer, symbol_va):
    """Compare owned literal plus implicit zero tail, without building a page."""
    need(rights==1 and pointer==symbol_va,'resource page rights/symbol')
    need(0 < len(encoded)-1 <= len(initialized) <= PAGE and encoded[-1]==0,
         'resource literal length/terminator')
    n=len(encoded)-1
    need(encoded[:n]==initialized[:n] and not any(initialized[n:]),'resource literal or implicit zero tail differs')


def frame_forms(rows, image, group_id):
    """Dataflow *shape equality* for argument pushes, frame loads/stores,
    IAT/direct CALL encodings and their stored return words. Compressed space
    width 8 is a selector varnode width, never an 8-byte stack operand.
    """
    def v(kind,value,width=4):
        return [kind,value,width]
    sp, bp, eax, ebx, esi = [v('register',x) for x in (16,20,0,12,24)]
    ram = ['space','ram',0]
    def c(x): return v('const',x)
    def store(at,val): return ['STORE',None,[ram,at,val]]
    def temp(op):
        t=op[1]
        need(isinstance(t,list) and len(t)==3 and t[0]=='unique' and isinstance(t[1],int) and t[2]==4, 'typed temporary')
        return t
    def row(pc): return rows[pc][0][3]
    def exact(pc,ops,widths):
        need(row(pc)==ops and bytes(rows[pc][3])==bytes(widths),'typed operand/selector join at '+hex(pc))
    def push(pc,src):
        typed_push(row(pc),rows[pc][3],src)
    def frame_load(pc,reg,offset):
        t=temp(row(pc)[0]); u=temp(row(pc)[1]);need(t!=u,'frame load temporaries')
        exact(pc,[['INT_ADD',t,[bp,c(offset)]],['LOAD',u,[ram,t]],['COPY',reg,[u]]],[4])
    def frame_store(pc,reg,offset):
        t=temp(row(pc)[0]);u=temp(row(pc)[1]);need(t!=u,'frame store temporaries')
        exact(pc,[['INT_ADD',t,[bp,c(offset & 0xffffffff)]],['COPY',u,[reg]],store(t,u)],[4])
    def call(pc,target,size,indirect=False):
        typed_call(row(pc),rows[pc][3],pc,target,size,indirect)
    push(0x694e1b,eax);push(0x694e1c,esi);push(0x694e1d,c(0));push(0x694e1f,c(image.base))
    call(0x694e24,0x4014b0,5)
    push(0x4014b0,bp);exact(0x4014b1,[['COPY',bp,[sp]]],[])
    frame_load(0x4014de,eax,16);push(0x4014e1,eax);call(0x4014e2,0x401080,5)
    exact(0x4014ec,[['CBRANCH',None,[v('ram',0x401630),v('register',518,1)]]],[])
    frame_load(0x4014f2,ebx,8);push(0x4014f5,c(group_id));push(0x4014fa,ebx)
    mod = {}
    for pc,expected in ((0x4014fb,'LoadCursorA'),(0x401531,'RegisterClassA')):
        raw = image.at(pc-image.base,6,b'.text')[1]
        need(raw[:2] == b'\xff\x15','not FF15 absolute IAT operand')
        slot, = fields(raw,2,'I')
        imp = image.named_import(slot-image.base)
        need((imp['module'],imp['name'])==('USER32.dll',expected),'import identity')
        call(pc,slot,6,True)
        mod[hex(pc)]=imp
    # Store of EAX into WNDCLASSA at -0x38 + 0x18. Ensure that the
    # intervening rows contain no EAX result/write and no intervening call.
    for pc,(ins,*_) in rows.items():
        if 0x401501 <= pc < 0x401527:
            need(all(not (out and out[0]=='register' and out[1]<4 and out[1]+out[2]>0)
                     and op not in ('CALL','CALLIND','RETURN','BRANCH','CBRANCH','BRANCHIND')
                     for op,out,_ in ins[3]),'result overwritten or alternate control transfer')
    frame_store(0x401524,ebx,-40);frame_store(0x401527,eax,-32)
    return mod


def linked_check(w, image, sec, expected, manifest):
    """Read W18 binary as inert PE32+ bytes; no link/load/execute or asset output.
    Check actual Page records, literal symbol RVAs, bounds/rights and digest;
    use original guest memoryviews + implicit zero tail, not exported images.
    """
    ix = expected['integrity']
    report = json.loads(sealed(w/'checks/linked-pages.json',ix['checks/linked-pages.json']))
    recipe = json.loads(sealed(w/'generated/image_data.json',manifest['files']['image_data.json']))
    source_hash = manifest['files']['image_data.cpp']
    need(recipe['image_sha256']==CLIENT and recipe['source_sha256']==report['source_sha256']==source_hash,
         'linked source seal')
    sealed(w/'generated/image_data.cpp',source_hash)
    origin = span(image.data,sec.raw,sec.size)
    whole = sha(origin)
    rec = one((s for s in recipe['sections'] if s['name']=='.rsrc'),'linked resource section')
    va = image.base+sec.rva
    need(recipe['page_size']==PAGE and va%PAGE==0 and rec['va']==hex(va) and
         rec['virtual_size']==rec['initialized_bytes']==sec.size and rec['raw_size']==sec.raw_size and
         rec['rights']=='read' and whole==rec['initialized_sha256']==report['initialized_sha256']['.rsrc'],
         'linked recipe vs source resources')
    checked_link = json.loads(sealed(w/'checks/link.json',ix['checks/link.json']))
    need(checked_link['sha256']==expected['link']['sha256'], 'linked executable seal')
    binary = Image(sealed(w/'build/skyrace-offline.exe',checked_link['sha256']),False)
    linkmap = sealed(w/'build/skyrace-offline.map',ix['build/skyrace-offline.map'])
    def symbol(name):
        p = rb'(?m)^([0-9a-fA-F]+)\s+0+\s+0\s+whole::image_detail::\(anonymous namespace\)::'+name.encode()+rb'\r?$'
        return int(one(re.findall(p,linkmap),'missing/ambiguous linked symbol '+name),16)
    address = symbol('records')
    need(address==int(report['records_rva'],0) and recipe['pages']==report['records']<=65536,'page table anchor')
    rs, table = binary.at(address,24*report['records'],b'.rdata')
    need(rs.flags==0x40000040,'writeable/executable page table')
    expected_pages = set(range(va,va+sec.size,PAGE))
    resource_pages = {}
    mapped = hashlib.sha256()
    intervals=[(address,len(table))]
    it = recipe['iat']; iat_start=int(it['va'],0); iat_end=iat_start+it['bytes']
    need(it['policy']=='zeroed, read-only' and (iat_start-image.base,it['bytes'])==image.dd[12], 'linked IAT policy')
    iat_covered = 0
    iat_pages = set()
    for i,(page,rights,pointer,size) in enumerate(struct.iter_unpack('<IIQQ',table)):
        if page not in expected_pages and not (page < iat_end and iat_start < page+PAGE):
            continue
        need(rights==1 and 0 < size <= PAGE,'page record rights/length')
        lit = symbol(f'page_{page:x}')
        need(pointer==binary.base+lit,'literal pointer not bound to symbol')
        ls, encoded = binary.at(lit,size+1,b'.rdata')
        need(ls==rs and encoded[size]==0, 'literal owner/terminator')
        intervals.append((lit,size+1))
        if page in expected_pages:
            off = page-va
            used=min(sec.size-off,PAGE)
            need(page not in resource_pages,'duplicate linked resource page')
            linked_prefix(origin[off:off+used],encoded,rights,pointer,binary.base+lit)
            mapped.update(encoded[:size]);mapped.update(bytes(PAGE-size))
            resource_pages[page]={'guest_va':hex(page),'rights':rights,'record_rva':hex(address+i*24),
                                  'literal_rva':hex(lit),'explicit_bytes':size,'initialized':used}
        else:
            lo,hi=max(page,iat_start),min(page+PAGE,iat_end)
            need(page%PAGE==0 and page not in iat_pages and hi<=page+size and not any(encoded[lo-page:hi-page]),
                 'nonzero/uninitialized/aliased IAT')
            iat_pages.add(page)
            iat_covered+=hi-lo
    exclusive(intervals,'linked data overlap')
    need(resource_pages.keys()==expected_pages and list(resource_pages)==sorted(expected_pages) and
         mapped.hexdigest()==report['full_pages_sha256']['.rsrc'] and iat_covered==it['bytes'], 'linked section/IAT coverage')
    return {'linked_binary_sha256':checked_link['sha256'],'map_sha256':ix['build/skyrace-offline.map'],
            'linked_receipt_sha256':ix['checks/linked-pages.json'],'rsrc_initialized_sha256':whole,
            'rsrc_full_pages_sha256':mapped.hexdigest(),'pages':list(resource_pages.values()),
            'iat_readonly_zero_bytes':iat_covered,'literal_source_sha256':source_hash}


def run(root):
    w = root/'runs/sho-lifetime-913311e'
    exp = root/'runs/sho-shutdown-913311e/export'
    ix = json.loads(sealed(w/'INDEX.json',INDEX)); hashes=ix['integrity']
    need(ix['input_sha256']==CLIENT,'index/client')
    manifest = json.loads(sealed(w/'generated/generated.json',hashes['generated/generated.json']))
    idx = json.loads(sealed(exp/'indexed/index.json',EXPORT))
    need(manifest['inputs']['client']==CLIENT and manifest['inputs']['functions']==OWNERS and
         manifest['inputs']['listing']==idx['artifacts']['sho.text.jsonl.gz'], 'W17/W18 input join')
    image=Image(sealed(root/'Storm Hawks Sky Race/dev/game/sho.exe',CLIENT),True)
    rva,n=image.dd[2]
    s,res=image.at(rva,n,b'.rsrc')
    need(s.flags==0x40000040 and s.rva==rva and s.size==n, 'resource directory ownership')
    owner_rows=sealed(exp/'functions.tsv',OWNERS)
    sites,entered={},[]
    # A target table describes explicit static edges only, not dynamic reachability.
    for r in sealed_tsv(w/'generated/sites.tsv',hashes['generated/sites.tsv']):
        pc=int(r['va'],0)
        if any(lo<=pc<hi for lo,hi,*_ in WINDOWS) or pc in (0x401540,0x401585,0x694e29):
            need(pc not in sites,'duplicate site'); sites[pc]=r
        if r['target']:
            target=int(r['target'],0)
            if 0x4014b0<=target<0x401537 or 0x694e1b<=target<=0x694e24:
                entered.append((pc,target))
    need(entered==[(0x694e16,0x694e1b),(0x694e24,0x4014b0)], 'alternate direct arrival')
    for pc,name in [(0x4014fb,'import:USER32.dll!LoadCursorA'),(0x401531,'import:USER32.dll!RegisterClassA'),
                    (0x401540,'import-value:USER32.dll!GetSystemMetrics'),(0x401585,'import:USER32.dll!CreateWindowExA')]:
        need((sites[pc]['kind'],sites[pc]['reason'])==('stop',name), 'W18 stop boundary')
    need((sites[0x4014e2]['kind'],sites[0x4014e2]['target'])==('call','0x401080') and
         (sites[0x4014ec]['kind'],sites[0x4014ec]['target'])==('branch','0x401630') and
         sites[0x694e29]['owner']=='0x694ce9','caller prerequisites/outer continuation')
    services = sealed(w/'generated/services.tsv',hashes['generated/services.tsv'])
    need(not any(int(r['va'],0) in (0x4014fb,0x401531) for r in parse_tsv(services)),'unexpected existing service')
    rows,evidence,intervals = checked_rows(image,exp,owner_rows,sites,idx)
    # Derive ID from actual imm32 instruction; require integer resource (not a pointer).
    push=image.at(0x4014f5-image.base,5,b'.text')[1];ident,=fields(push,1,'I')
    need(push[0]==0x68 and 0<ident<=0xffff,'resource ID push')
    resources=cursor(res,rva,s.raw,image.base,ident)
    imports=frame_forms(rows,image,ident)
    linked=linked_check(w,image,s,ix,manifest)
    return {'scope':'static evidence only; no return/handle/dispatch/reachability grant',
            'seals':{'image':CLIENT,'W17_functions':OWNERS,'W17_index':EXPORT,'W17_listing':idx['artifacts']['sho.text.jsonl.gz'],
                     'W17_widths':idx['artifacts']['sho.text.jsonl.gz.widths'],'W18_index':INDEX,'W18_sites':hashes['generated/sites.tsv']},
            'rsrc':{'base_va':hex(image.base+rva),'file':hex(s.raw),'size':n,**resources},'linked':linked,
            'abi':{'owner_ranges':{hex(k):v for k,v in intervals.items()},'windows':evidence,'imports':imports,
                   'explicit_arrivals':[[hex(a),hex(b)] for a,b in entered], 'caller':'0x694e24 -> 0x4014b0 / 0x694e29',
                   'service_site':'0x4014fb','precall_arguments':['[SP+0] = EBX <- [EBP+8], CRT literal PE base',
                                                                 '[SP+4] = 16-bit numeric group id in DWORD'],
                   'required_entry_to_precall_bytes':0x5c4,'pending_return_slot':'[SP-4] = 0x401501',
                   'stdcall_resume_esp':'SP+8, relative to pre-CALL SP; no caller ADD',
                   'result_use':'0x401527 EAX -> [EBP-0x20] = WNDCLASSA + 0x18; not a pixel pointer',
                   'stops':['0x4014fb','0x401531','0x401540','0x401585']}}


def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('project',type=Path)
    args=p.parse_args()
    try:
        print(json.dumps(run(args.project),indent=2))
    except (OSError,Refused,KeyError,ValueError) as e:
        p.exit(1,'refused: '+str(e)+'\n')


if __name__=='__main__':
    main()
