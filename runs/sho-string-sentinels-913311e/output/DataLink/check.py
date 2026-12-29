"""W38 static delta. Read signed generated text and mapped PE bytes as data only."""
import argparse
from collections import Counter, defaultdict
import hashlib
import io
import json
from pathlib import Path
import re
import struct


W36 = 'sho-sync-roots-913311e'
W37 = 'sho-thread-values-913311e'
W38 = 'sho-string-sentinels-913311e'
CATALOGS = {
    W36: ('b938f55a8e543c2971b1b073c5537a696abc7610b454974d62eb0742d5becdca',
          '6c9d356ea94d056bbcd25f284c296b4ab91b3187f8d93c7441cd86be40993fec'),
    W37: ('8da3aedcff244e4652aa0db7315cbc64e37cea3c9d36fff0afbaeed1202d9d7f',
          'ccfcca3df89eb47d31988ef31caf30e96353e8c1520ed5917278ec50c1dd2899')}
GENERATOR = 'tools/lift/whole/generate.py'
PRODUCER = 'tools/lift/whole/npos_cells.py'
AUTHORITY = f'runs/{W38}/approved.tsv'
SWITCH = 'f1f6d020467566f24c6891fee0a1233b23cdc22ac243a2029c091ce1a9ba6390'
PROFILE = {0x401751: 0x401750, 0x4017c1: 0x4017c0, 0x401821: 0x401820, 0x8974b0: 0x8974b0}
NARROW = b'import-value:MSVCP80.dll!?npos@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@2IB'
WIDE = NARROW.replace(b'@D', b'@_W')
HEADER = b'pc\towner\tresume\tslot\treg\n'
MOV = b'op_MOV_f6b94869d8e0e5b9'


def require(condition, failure):
    if not condition:
        raise ValueError(failure)


def sha(blob):
    return hashlib.sha256(blob).hexdigest()


def pinned(path, digest):
    data = path.read_bytes()
    require(sha(data) == digest, f'wrong digest: {path}')
    return data


def canonical(value, sort=False):
    return (json.dumps(value, sort_keys=sort, indent=2) + '\n').encode()


def authority(raw):
    require(raw.startswith(HEADER) and raw.endswith(b'\n'), 'manifest framing')
    selected = {}
    last = 0
    for line in raw[len(HEADER):].splitlines(keepends=True):
        pc = int(line.partition(b'\t')[0], 16)
        require(pc in PROFILE and pc > last, 'non-first-effect, unordered or duplicate pc')
        owner = PROFILE[pc]
        require(line == f'{pc:#x}\t{owner:#x}\t{pc+5:#x}\t0x8a434c\t0x0\n'.encode(), 'noncanonical or wrong tuple')
        selected[pc] = owner
        last = pc
    return selected


def baseline(args):
    d = args.baseline.resolve()
    run = d.parent.name
    require(run in CATALOGS and d == (args.root / 'runs' / run / 'generated').resolve(), 'baseline root')
    require((args.baseline_sha, args.baseline_catalog_sha) == CATALOGS[run], 'not reviewed generated base')
    seals = {W36: '56a1fa3836a4275a179de95297c1cb134abccd3dd10f1337778c2e5e0c9c9c70',
             W37: '1309cc1515235ba174efa8a04098c1d3d73418b48c172e5661a59743cfaf034f'}
    require(args.baseline_index_sha == seals[run], 'unreviewed index seal')
    index = json.loads(pinned(d.parent / 'INDEX.json', args.baseline_index_sha))
    receipt = json.loads(pinned(d / 'generated.json', args.baseline_catalog_sha))
    require(index['live_clearance'] is False and index['observed_gameplay'] is False and
            index['integrity']['generated/generated.json'] == args.baseline_catalog_sha and
            receipt['files']['sites.tsv'] == args.baseline_sha and receipt['files']['switches.tsv'] == SWITCH,
            'wrong base seal')
    for k in ('program.json', 'services.tsv', 'sites.tsv', 'switches.tsv'):
        require(receipt['files'][k] == index['integrity']['generated/' + k], 'seal/catalog disagreement')
    inputs = receipt['inputs']
    files = {'Storm Hawks Sky Race/dev/game/sho.exe': inputs['client'], 'tools/offline/checkpoints.tsv': inputs['policy'],
             'runs/sho-script-owners-913311e/export/functions.tsv': inputs['functions'],
             'runs/sho-script-owners-913311e/export/indexed/sho.text.jsonl.gz': inputs['listing']}
    for name, digest in inputs['compiler'].items():
        if name.startswith('tools/'):
            require(index['source_snapshot'][name] == digest, 'unsealed generator dependency: ' + name)
            pinned(d.parent / 'source' / name, digest)
        else:
            files[name] = digest
    for name, digest in files.items():
        pinned(args.root / name, digest)
    return d, index, receipt


def band_delta(data, pc):
    p = f'{pc:#x}'.encode()
    q = f'{pc + 5:#x}'.encode()
    label = b'case ' + p + b':\n// guest ' + p + b' size=5 ops=1 kind='
    stop = (b'stop\nreturn stop(' + p + b',"MOV","' + NARROW +
            b'"); // [["COPY",["register",0,4],[["ram",9061196,4]]]]\n')
    resume = b'case ' + q + b':\n// guest ' + q + b' size=2 ops=2 kind=native\n' + MOV + b'(m,' + q + b');\n'
    before = label + stop + resume
    require(data.count(before) == 1, f'noncontiguous or changed predecessor {pc:#x}')
    return data.replace(before, label + b'data\nload_npos_cell(m,' + p + b');\n' + resume, 1)


def owner_delta(data, selected):
    remaining = Counter(selected.values())
    cleared = 0
    rows = data.splitlines(keepends=True)
    for i in range(1, len(rows)):
        owner = int(rows[i][:8], 16)
        if owner in remaining:
            head, stops = rows[i].rsplit(b'\t', 1)
            n = int(stops) - remaining.pop(owner)
            require(n >= 0 and head.split(b'\t')[2] == b'0', 'unknown stop or thunk')
            cleared += n == 0
            rows[i] = head + f'\t{n}\n'.encode()
    require(not remaining, 'missing selected function')
    return b''.join(rows), cleared


def site_delta(raw, selected, stats):
    require(raw.startswith(b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n'), 'site framing')
    old_stops, reasons, kinds = {}, Counter(), Counter()
    services, command, spans = set(), [], []
    counts = Counter()
    cursor = 0
    lines = io.BytesIO(raw)
    next(lines)
    for line in lines:
        pc_text, _, _, _, mnemonic, kind, _, reason = line[:-1].split(b'\t')
        if kind == b'stop':
            pc = int(pc_text, 16)
            old_stops[pc] = mnemonic, reason
            if reason in (NARROW, WIDE):
                counts[reason] += 1
            if pc in selected:
                prefix = f'{pc:#x}\t5\t1\t{selected[pc]:#x}\tMOV\t'.encode()
                require(line == prefix + b'stop\t\t' + NARROW + b'\n', 'wrong selected site')
                pos = lines.tell() - len(line)
                spans.extend((memoryview(raw)[cursor:pos], prefix + b'data\t\t\n'))
                cursor = pos + len(line)
                kind = b'data'
            else:
                reasons[reason.decode()] += 1
        elif kind == b'service':
            services.add(int(pc_text, 16))
        elif kind == b'data':
            command.append(int(pc_text, 16))
        kinds[kind] += 1
    require(counts == {NARROW: 76, WIDE: 8} and selected.keys() <= old_stops.keys(), 'candidate or stop mismatch')
    require(command == [0x694de2] and len(services) == stats['local_effects'] and len(old_stops) == stats['kinds']['stop'],
            'service, command or refusal inventory')
    require(sum(kinds.values()) == stats['instructions'], 'incomplete site inventory')
    stats['kinds'] = {k.decode(): v for k, v in kinds.items()}
    stats['stops'] = dict(reasons.most_common())
    spans.append(memoryview(raw)[cursor:])
    digest = hashlib.sha256()
    for span in spans:
        digest.update(span)
    return digest.hexdigest(), old_stops, services


def inventory(d, expected):
    for folder in ('', 'bands', 'operations'):
        children = {n.rsplit('/', 1)[-1] for n in expected if n.rpartition('/')[0] == folder}
        if not folder:
            children.update(('generated.json', 'bands', 'operations'))
        require({p.name for p in (d / folder).iterdir()} == children, 'extraneous or missing generated output: ' + folder)


def plan(d, receipt, selected):
    old = receipt['files']
    inventory(d, old)
    expected = dict(old)
    bands = defaultdict(list)
    for pc in selected:
        bands[f'bands/{pc & ~65535:08x}.cpp'].append(pc)
    keep = {}
    for name, digest in old.items():
        data = pinned(d / name, digest)
        if name in ('functions.tsv', 'sites.tsv', 'program.json', 'program.cpp', 'services.tsv', 'link_symbols.txt'):
            keep[name] = data
        if name in bands:
            for pc in bands[name]:
                data = band_delta(data, pc)
            expected[name] = sha(data)
    stats = json.loads(keep['program.json'])
    require(canonical(stats) == keep['program.json'], 'noncanonical statistics')
    funcs, cleared = owner_delta(keep.pop('functions.tsv'), selected)
    stats['functions_with_stops'] -= cleared
    expected['functions.tsv'] = sha(funcs)
    sites = keep.pop('sites.tsv')
    expected['sites.tsv'], stops, service_pcs = site_delta(sites, selected, stats)
    keep['domains'] = domains(keep['program.cpp'], sites, stops)
    expected['program.json'] = sha(canonical(stats))
    require(not selected or {n for n in expected if expected[n] != old[n]} ==
            {'sites.tsv', 'program.json', 'functions.tsv', *bands}, 'unexpected changed set')
    services = {}
    for row in keep['services.tsv'].splitlines()[1:]:
        pc, effect, symbol = row.split(b'\t')
        require(int(pc, 16) not in services and symbol, 'missing import or duplicate service')
        services[int(pc, 16)] = effect
    require(services.keys() == service_pcs, 'service set drift')
    return expected, stats, keep, stops, services


def domains(program, sites, stops):
    # Derive the REAL keys (and consequently all holes) from the signed listing
    # independently of host jump-table destinations and generated case labels.
    pcs = [pc for pc, (_, why) in stops.items() if why in (NARROW, WIDE)]
    keys = {}
    i = cursor = 0
    for m in re.finditer(rb'^\{(0x\w+),(0x\w+),0x\w+,&\w+\},$', program, re.M):
        if i == len(pcs):
            break
        hi = int(m[2], 16)
        if hi <= pcs[i]:
            continue
        lo = int(m[1], 16)
        cursor = sites.index(b'\n' + m[1] + b'\t', cursor) + 1
        labels = keys[lo] = []
        pc = lo
        while pc < hi:
            split = sites.index(b'\t', cursor)
            require(int(sites[cursor:split], 16) == pc, 'invalid site extent')
            labels.append(pc)
            pc += int(sites[split+1:sites.index(b'\t', split+1)])
            cursor = sites.index(b'\n', split)
            if pc < hi:
                cursor += 1
        require(pc == hi, 'wrong block extent')
        while i < len(pcs) and pcs[i] < hi:
            require(pcs[i] in labels, 'missing real key')
            i += 1
    require(i == 84 and len(keys) == 53, 'npos selector domains')
    return keys


def installed_sources(args, index, selected):
    whole = args.lift / 'whole'
    pinned(whole / 'npos_page.hpp', '6f4c60e918f726b9251be91b8e2cf917f41764c118ef04e54e4010785a7e811b')
    pinned(whole / 'npos_load.hpp', '98e1876fee34ceab6ba5319d32a8c22bfcf000992302e4593641a4a847921a59')
    # Independent Client layout, fixed by the corresponding invented-only probe.
    layout = {W36: 'b3169c8ed8fc76ccc28e8a802ec30b7eb676dd9c23b67908fb0d3105e9761db3',
              W37: '6346d8d4bc0ea5a239b299210495e4f10fa2d99a6f9ff349c186f1d09ad4b66a'}
    pinned(whole / 'program.hpp', layout[args.baseline.parent.name])
    name = 'tools/lift/whole/loader.cpp'
    old = pinned(args.baseline.parent / 'source' / name, index['source_snapshot'][name])
    loader = (whole / 'loader.cpp').read_bytes()
    setup = b'    m.npos.emplace(m.ram, site);\n'
    tls = b'    require(m.ram.store(site, t::teb_vector.location.value, t::teb_vector.value.value));\n'
    require(loader.count(setup) == 1 and loader.index(tls) < loader.index(setup) < loader.index(b'\n}\n') and
            loader.replace(setup, b'') == old, 'unauthorized loader change or data map ordering')
    header = (whole / 'npos_sites.hpp').read_bytes()
    rows = b''.join(f'    {{{pc:#x}u, 0x8a434cu, 0x0u}},\n'.encode() for pc in selected)
    prefix = (b'#pragma once\n\n#include "pcode_runtime.hpp"\n\n// Projection of ' + AUTHORITY.encode() + b', SHA-256\n// '
              + args.approved_sha.encode() + b'. Only literal caller metadata.\nnamespace whole::npos_guest {\n'
                b'using pcode::u32;\nstruct Rule { u32 pc, slot, reg; };\ninline constexpr Rule rules[] = {\n')
    require(header == prefix + rows + b'};\n} // namespace whole::npos_guest\n', 'runtime Rule source drift')


def post_catalog(args, index, receipt, expected, selected):
    require(args.generator_sha and args.producer_sha, 'independent active producer and generator pins required')
    compiler = receipt['inputs']['compiler'] | {AUTHORITY: args.approved_sha, GENERATOR: args.generator_sha,
                                                PRODUCER: args.producer_sha}
    require(GENERATOR in receipt['inputs']['compiler'] and len(compiler) == len(receipt['inputs']['compiler']) + 2,
            'unexpected new compiler keys')
    projected = canonical(receipt | {'files': expected, 'inputs': receipt['inputs'] | {'compiler': compiler}}, sort=True)
    if args.post:
        require(args.lift.resolve() == (args.root / 'tools/lift').resolve(), 'wrong active lift root')
        require(args.post.resolve() == (args.root / 'runs' / W38 / 'generated').resolve(), 'wrong post root')
        inventory(args.post, expected)
        require((args.post / 'generated.json').read_bytes() == projected, 'post producer, input or output catalog mismatch')
        for name, digest in expected.items():
            pinned(args.post / name, digest)
        for name, digest in compiler.items():
            if name.startswith('tools/') or name == AUTHORITY:
                pinned(args.root / name, digest)
        if selected:
            installed_sources(args, index, selected)
        for name, digest in index['source_snapshot'].items():
            if name.startswith('tools/lift/') and name.endswith(('.hpp', '.cpp')) and not name.endswith(('/loader.cpp', '/program.hpp')):
                pinned(args.root / name, digest)
    return sha(projected)


class Image:
    """Exactly the x64 LLD profile. No OS loading, decoding or guest state."""

    def __init__(self, raw, imports):
        self.raw = raw
        pe = struct.unpack_from('<I', raw, 60)[0]
        opt = pe + 24
        require(raw[:2] == b'MZ' and raw[pe:pe+6] == b'PE\0\0d\x86' and
                struct.unpack_from('<H', raw, pe+20)[0] == 240 and
                struct.unpack_from('<H', raw, opt)[0] == 0x20b and
                struct.unpack_from('<I', raw, opt+108)[0] == 16, 'non-LLD PE32+ profile')
        self.base = struct.unpack_from('<Q', raw, opt+24)[0]
        self.sections = {}
        end, raw_end = 0, 0
        for i in range(struct.unpack_from('<H', raw, pe+6)[0]):
            name, size, va, available, offset, flags = struct.unpack_from('<8s4I12xI', raw, opt+240+i*40)
            name = name.rstrip(b'\0')
            require(name not in self.sections and end <= va and raw_end <= offset and offset+available <= len(raw), 'PE overlap')
            require(bool(flags & 0x20000000) == (name == b'.text'), 'extra executable section')
            if name in (b'.text', b'.rdata', b'.pdata'):
                require(flags == (0x60000020 if name == b'.text' else 0x40000040) and 0 < size <= available, 'section rights/size')
            end, raw_end = va + size, offset + available
            self.sections[name] = va, end, va - offset
        directories = [struct.unpack_from('<II', raw, opt+112+8*i) for i in range(16)]
        require(directories[13] == directories[11] == (0, 0), 'delay or bound import')
        self.imports(directories[1], directories[12], imports)
        rva, size = directories[3]
        a = self.at(rva, size, b'.pdata')
        self.ends = {}
        end = 0
        for lo, hi, xdata in struct.iter_unpack('<III', memoryview(raw)[a:a+size]):
            self.at(lo, hi-lo, b'.text')
            self.at(xdata, 4)
            require(end <= lo, 'overlapping unwind records')
            self.ends[lo] = end = hi

    def at(self, rva, count=1, section=b'.rdata'):
        lo, hi, shift = self.sections[section]
        require(count > 0 and lo <= rva <= hi-count, f'unbacked {section!r}: {rva:#x}')
        return rva - shift

    def string(self, rva):
        start = self.at(rva)
        end = self.raw.index(b'\0', start, start+4096)
        self.at(rva, end-start+1)
        return self.raw[start:end]

    def imports(self, directory, iat, expected):
        va, size = directory
        cursor, total = iat
        require(size == 20*(len(expected)+1), 'import descriptor count')
        pos = self.at(va, size)
        actual = {}
        for i in range(len(expected)):
            ilt, stamp, forward, name, target = struct.unpack_from('<IIIII', self.raw, pos+20*i)
            dll = self.string(name).decode('ascii')
            require(dll in expected and dll not in actual and not stamp and not forward and cursor == target, 'import mismatch')
            symbols = []
            for j in range(len(expected[dll])+1):
                value = struct.unpack_from('<Q', self.raw, self.at(ilt+8*j, 8))[0]
                require(value == struct.unpack_from('<Q', self.raw, self.at(cursor, 8))[0], 'ILT/IAT drift')
                cursor += 8
                if j == len(expected[dll]):
                    require(value == 0, 'thunk count')
                else:
                    require(0 < value < 2**32, 'non-name import')
                    symbols.append(self.string(value+2).decode('ascii'))
            actual[dll] = symbols
        require(cursor == iat[0]+total and self.raw[pos+size-20:pos+size] == bytes(20) and actual == expected,
                'host import drift')


MAP = re.compile(rb'^([0-9a-f]+)\s+([0-9a-f]+)\s+\d+\s+(.+)$')
NEW = {b'load_npos_cell', b'npos_guest::find', b'npos_guest::rules'}
SPECIAL = {b'client', b'blocks', b'edges', b'program', b'local_call', b'stop', b'load_command_cell'} | NEW


def linked(image, raw, generated, stats, names, has_data):
    symbols, objects = {}, {}
    wanted = set(names) | SPECIAL
    if not has_data:
        wanted.difference_update(NEW)
    text = False
    for line in io.BytesIO(raw):
        if b'whole::' not in line and b'.cpp.obj:(.text)' not in line and not line.rstrip().endswith(b' .text'):
            continue
        m = MAP.match(line.rstrip())
        if not m:
            continue
        payload = m[3]
        if payload == b'.text':
            require(not text and (int(m[1], 16), int(m[1], 16)+int(m[2], 16)) == image.sections[b'.text'][:2], 'link .text')
            text = True
        elif payload.endswith(b'.cpp.obj:(.text)'):
            path = payload.removesuffix(b'.obj:(.text)').replace(b'\\', b'/')
            if b'/generated/' in path:
                source = path.rsplit(b'/generated/', 1)[1]
                require(source not in objects and path.endswith(b'/' + generated.parent.name.encode() + b'/generated/' + source),
                        'ambiguous or wrong linked unit')
                va, size = int(m[1], 16), int(m[2], 16)
                image.at(va, size, b'.text')
                objects[source] = va, va+size
        elif payload.startswith(b'whole::'):
            name = payload[7:].partition(b'(')[0]
            if name in SPECIAL or name.startswith((b'fn_', b'part_', b'orphan_', b'op_')):
                va = int(m[1], 16)
                require(name in wanted and symbols.setdefault(name, va) == va, f'extra/ambiguous linked symbol {name!r}')
    require(text and symbols.keys() == wanted and len(set(symbols.values())) == len(wanted), 'link inventory or address aliases')
    require(objects.keys() == {s.encode() for s in stats['sources']}, 'generated object set')
    for name in names:
        if name.startswith(b'op_'):
            source = b'operations/' + name[-16:-15] + b'.cpp'
        else:
            source = b'bands/' + name[-8:-4] + b'0000.cpp'
        a, b = objects[source]
        rva = symbols[name]
        require(a <= rva < image.ends[rva] <= b, f'unwind/unit mismatch: {name!r}')
    return symbols


def active_tables(image, symbols, source, stats):
    accessor = symbols[b'program']
    a = image.at(accessor, 8, b'.text')
    require(image.raw[a:a+8] == b'\x48\x8d\x05' + struct.pack('<i', symbols[b'client']-accessor-7) + b'\xc3',
            'program accessor not bound to client')
    client = image.at(symbols[b'client'], 40)
    edges = stats['kinds']['call'] + stats['kinds']['initializer']
    require(struct.unpack_from('<I4x4Q', image.raw, client) == (int(stats['entry'], 16), image.base+symbols[b'blocks'],
            stats['blocks'], image.base+symbols[b'edges'], edges), 'wrong active Program spans')
    blocks = []
    p = image.at(symbols[b'blocks'], 24*stats['blocks'])
    for lo, hi, owner, name in re.findall(rb'^\{(0x\w+),(0x\w+),(0x\w+),&(\w+)\},$', source, re.M):
        first, last, entry = int(lo, 16), int(hi, 16), int(owner, 16)
        require(struct.unpack_from('<III4xQ', image.raw, p) == (first, last, entry, image.base+symbols[name]),
                f'block table {name!r}')
        blocks.append((first, last, entry, symbols[name]))
        p += 24
    require(len(blocks) == stats['blocks'], 'block count')
    rows = source.split(f'CallEdge,{edges}> edges{{{{\n'.encode(), 1)[1].split(b'}};', 1)[0].splitlines()
    require(len(rows) == edges, 'edge count')
    p = image.at(symbols[b'edges'], 56*edges)
    for line in rows:
        parts = line[1:-2].split(b',')
        triple = tuple(int(x, 16) for x in parts[:3])
        frame = (0, 0, 0, 0) if len(parts) == 3 else ({b'FrameAction::open': 1, b'FrameAction::close': 2}[parts[3]],
                                                    *(int(x, 0) for x in parts[4:]))
        require(struct.unpack_from('<QQQI4xQQQ', image.raw, p) == triple + frame, f'edge drift {parts[0]!r}')
        p += 56
    return blocks


def target(raw, p, delta):
    return struct.unpack_from('<i', raw, p)[0] + p + 4 + delta


def immediate(raw, i, service):
    if service:
        if raw[i-3:i] == b'\x45\x31\xc0':
            ordinal, i = 0, i-3
        else:
            require(raw[i-6:i-4] == b'\x41\xb8', 'service ordinal form')
            ordinal = struct.unpack_from('<I', raw, i-4)[0]
            i -= 6
    else:
        ordinal = None
    require(raw[i-5] == 0xba, 'missing site literal')
    return struct.unpack_from('<I', raw, i-4)[0], ordinal


def active_rules(image, symbols, records):
    # Probe-only independent layout: parent band.exe fa60b2f0...90c17.
    # A lookup must receive the selected PC, then use this exact array for all
    # three RIP-relative references and its precise one-past end. No search
    # for matching data in an otherwise unrelated .rdata segment.
    helper, find, rules = (symbols[n] for n in (b'load_npos_cell', b'npos_guest::find', b'npos_guest::rules'))
    expected = b''.join(struct.pack('<III', *r) for r in records)
    table = image.at(rules, len(expected))
    require(rules % 4 == 0 and image.raw[table:table+len(expected)] == expected, 'active npos data rows')
    start = image.at(helper, 34, b'.text')
    prefix = image.raw[start:start+34]
    require(image.ends[helper] == helper + 389 and
            sha(prefix[:29]) == 'f565a912a0c36fbb1074302d8cfd8ce878bcebeef0b49b4414b3ea2f8ad70b79' and
            prefix[29:] == b'\xe8' + struct.pack('<i', find-helper-34), 'PC not forwarded to lookup')
    start = image.at(find, 129, b'.text')
    body = image.raw[start:start+129]
    require(image.ends[find] == find+129 and body[:8] == bytes.fromhex('48 83 ec 30 89 4c 24 24'), 'wrong lookup extent/argument')
    for at, spill in ((8, 0x18), (20, 0x10), (32, None)):
        ref = b'\x48\x8d\x05' + struct.pack('<i', rules-find-at-7)
        require(body[at:at+7] == ref, 'inactive rule base')
        if spill is not None:
            require(body[at+7:at+12] == b'\x48\x89\x44\x24' + bytes([spill]), 'wrong lookup spill')
    require(body[39:43] == b'\x48\x83\xc0' + bytes([len(expected)]) and
            sha(body[43:]) == '6bd7d8fed7fffce2f642e077a9d8057e5975989b92ca9d505c74e5d6c8bd1899', 'wrong lookup end, predicate or stride')
    return {'helper': hex(helper), 'find': hex(find), 'rules': hex(rules), 'bytes': len(expected), 'sha256': sha(expected)}


def continuation(raw, p, end, va, pc, off, mov):
    # Both data and original dereference require the same Client argument,
    # from the matching incoming spill, not merely two valid PC immediates.
    start = va - off
    header = re.match(rb'(?:\x48\x83\xec.|\x48\x81\xec.{4})(\x48\x89(?:\x4c\x24.|\x8c\x24.{4}))',
                      raw[start:start+15], re.S)
    require(header, 'no incoming Client spill')
    reload = b'\x48\x8b' + header[1][2:]
    tail = p+5+len(reload)
    require(p-5-len(reload) >= start and raw[p-5-len(reload):p-5] == reload and
            tail+10 <= end and raw[p+5:tail] == reload, 'missing or mismatched Client reload')
    require(raw[tail:tail+6] == b'\xba' + struct.pack('<I', pc+5) + b'\xe8' and
            target(raw, tail+6, off) == mov, 'nonadjacent or redirected original LOAD')


def dispatch(image, va, labels):
    # All original npos producers are in dense Win64 selectors. Compare literal
    # encodings against the signed key extent and against incoming frame slots.
    start = image.at(va, 96, b'.text')
    data = image.raw[start:start+96]
    if data.startswith(b'\x48\x83\xec'):
        size, i = struct.unpack_from('<b', data, 3)[0], 4
    else:
        require(data.startswith(b'\x48\x81\xec'), 'unknown selector frame')
        size, i = struct.unpack_from('<i', data, 3)[0], 7
    if data[i:i+4] == b'\x48\x89\x4c\x24':
        arg, key = data[i+4:i+5], data[i+8:i+9]
        params = b'\x48\x89\x4c\x24'+arg + b'\x89\x54\x24'+key + b'\x8b\x44\x24'+key
        reload_pc = b'\x8b\x4c\x24'+key
        client = b'\x48\x8b\x4c\x24'+arg
    else:
        arg, key = data[i+4:i+8], data[i+11:i+15]
        params = b'\x48\x89\x8c\x24'+arg + b'\x89\x94\x24'+key + b'\x8b\x84\x24'+key
        reload_pc = b'\x8b\x8c\x24'+key
        client = b'\x48\x8b\x8c\x24'+arg
    j = i + len(params)
    slot = data[j+11:j+12]
    a, k, s = (int.from_bytes(b, 'little', signed=True) for b in (arg, key, slot))
    require(32 <= s <= s+8 <= k and k+4 <= a and a+8 <= size, 'overlapping dispatch spills')
    count = labels[-1] - labels[0]
    bound = b'\x83\xe8' + bytes([count]) if count < 128 else b'\x2d' + struct.pack('<I', count)
    prefix = params + b'\x05' + struct.pack('<i', -labels[0]) + b'\x89\xc1\x48\x89\x4c\x24' + slot + bound
    require(data.startswith(prefix, i), 'changed incoming PC origin or bound')
    i += len(prefix)
    if data[i] == 0x77:
        default = va + i + 2 + struct.unpack_from('<b', data, i+1)[0]
        i += 2
    else:
        require(data[i:i+2] == b'\x0f\x87', 'missing unsigned dispatch bound')
        default = target(data, i+2, va)
        i += 6
    require(data[i:i+8] == b'\x48\x8b\x4c\x24' + slot + b'\x48\x8d\x05' and
            data[i+12:i+21] == bytes.fromhex('48 63 0c 88 48 01 c8 ff e0'), 'wrong active selector')
    table = target(data, i+8, va)
    pos = image.at(table, (count+1)*4)
    first, end = va+i+21, image.ends[va]
    require(first <= default < end and image.raw.startswith(reload_pc, image.at(default, len(reload_pc), b'.text')),
            'missing default PC reload')
    arms = {}
    for index, disp in enumerate(struct.unpack_from(f'<{count+1}i', image.raw, pos)):
        dest = table + disp
        require(first <= dest < end, 'key outside active block')
        if dest != default:
            arms[labels[0]+index] = dest
    require(list(arms) == labels and len(set(arms.values())) == len(arms), 'invalid key/hole or shared dispatch target')
    return arms, default + len(reload_pc), client


def call_sites(image, symbols, blocks, stops, services, selected, enum, domains):
    raw = image.raw
    off = image.sections[b'.text'][2]
    expected = {pc: (b'stop', *detail) for pc, detail in stops.items() if pc not in selected}
    expected.update((pc, (b'local_call', enum.index(name))) for pc, name in services.items())
    expected[0x694de2] = (b'load_command_cell', None)
    expected.update((pc, (b'load_npos_cell', None)) for pc in selected)
    wanted = {symbols[n]: n for n in (b'local_call', b'stop', b'load_command_cell', b'load_npos_cell') if n in symbols}
    counts = Counter()
    proved = set()
    for lo, hi, owner, va in blocks:
        end = image.ends[va] - off
        i = va-off
        arms, fallback, client = dispatch(image, va, domains[lo]) if lo in domains else ({}, None, None)
        defaults = 0
        while (i := raw.find(b'\xe8', i, end-4)) != -1:
            i += 1
            name = wanted.get(target(raw, i, off))
            if not name:
                continue
            p = i-1
            if name == b'stop':
                require(raw[p-14:p-11] == b'\x48\x8d\x15' and raw[p-7:p-4] == b'\x4c\x8d\x05', 'stop literal form')
                mnemonic = image.string(target(raw, p-11, off))
                reason = image.string(target(raw, p-4, off))
                if (mnemonic, reason) == (b'dispatch', b'unaligned instruction'):
                    if fallback is not None:
                        require(fallback == p-14+off, 'wrong npos dispatch default')
                    defaults += 1
                    continue
                require(raw[p-19] == 0xb9, 'missing stop PC')
                pc = struct.unpack_from('<I', raw, p-18)[0]
                detail = name, mnemonic, reason
                if arms:
                    require(arms[pc] == p-19+off, f'disconnected active stop {pc:#x}')
                    if reason in (NARROW, WIDE):
                        proved.add(pc)
            else:
                pc, ordinal = immediate(raw, p, name == b'local_call')
                detail = name, ordinal
                if name == b'load_npos_cell':
                    require(selected.get(pc) == owner and arms[pc] == p-5-len(client)+off and arms[pc+5] == p+5+off,
                            'wrong data owner, PC or resume')
                    require(not any(arms[pc] < at < arms[pc+5]+len(client)+10 for key, at in arms.items() if key != pc+5),
                            'foreign key in data/consumer span')
                    proved.add(pc)
                    continuation(raw, p, end, va, pc, off, symbols[MOV])
            require(lo <= pc < hi and expected.pop(pc, None) == detail, f'wrong/repeated mapped site {pc:#x}')
            counts[name.decode()] += 1
        require(defaults == 1, f'wrong dispatch default count at {lo:#x}')
    require(not expected, 'missing mapped site')
    require(len(proved) == 84, 'unbound npos arm')
    return counts


def physical(generated, build, index, keep, stats, stops, services, selected, old):
    exe = (build / 'skyrace-offline.exe').read_bytes()
    raw_map = (build / 'skyrace-offline.map').read_bytes()
    exe_sha, map_sha = sha(exe), sha(raw_map)
    if old:
        require(exe_sha == index['link']['sha256'] and map_sha == index['integrity']['build/skyrace-offline.map'], 'unsealed map or PE')
    image = Image(exe, index['link']['imports'])
    names = keep['link_symbols.txt'].splitlines()
    require(len(set(names)) == len(names) == stats['blocks']+stats['instruction_bodies'], 'name count')
    symbols = linked(image, raw_map, generated, stats, names, bool(selected))
    blocks = active_tables(image, symbols, keep['program.cpp'], stats)
    counts = call_sites(image, symbols, blocks, stops, services, selected, keep['enum'], keep['domains'])
    rules = active_rules(image, symbols, ((pc, 0x8a434c, 0) for pc in selected)) if selected else None
    return {'pe': exe_sha, 'map': map_sha, 'bound_calls': counts, 'blocks': len(blocks), 'generated_symbols': len(names),
            'active_npos': rules, 'npos_selectors': len(keep['domains']),
            'npos_domain_keys': sum(map(len, keep['domains'].values())), 'active_npos_stops': 84-len(selected),
            'edges': stats['kinds']['call'] + stats['kinds']['initializer'],
            'named_imports': sum(map(len, index['link']['imports'].values()))}


def main():
    p = argparse.ArgumentParser(description=__doc__)
    for flag in ('root', 'baseline', 'approved', 'post', 'build', 'lift'):
        p.add_argument('--'+flag, type=Path, required=flag in ('baseline', 'approved'),
                       default={'root': Path('.'), 'lift': Path('tools/lift')}.get(flag))
    for flag in ('baseline-sha', 'baseline-catalog-sha', 'baseline-index-sha', 'approved-sha', 'generator-sha', 'producer-sha'):
        p.add_argument('--'+flag, required=flag not in ('generator-sha', 'producer-sha'))
    args = p.parse_args()
    require(not args.build or args.post, 'build requires post')
    selected = authority(pinned(args.approved, args.approved_sha))
    d, index, receipt = baseline(args)
    expected, stats, keep, stops, services = plan(d, receipt, selected)
    name = 'tools/lift/whole/service.hpp'
    header = pinned(d.parent / 'source' / name, index['source_snapshot'][name])
    keep['enum'] = [n.strip() for n in header.split(b'enum class Service {', 1)[1].split(b'};', 1)[0].split(b',')]
    result = {'baseline_index': args.baseline_index_sha, 'approved': args.approved_sha, 'selected': list(map(hex, selected)),
              'old': physical(d, d.parent / 'build', index, keep, stats, stops, services, {}, True),
              'expected_changes': {k: v for k, v in expected.items() if receipt['files'][k] != v},
              'retained_npos': [hex(pc) for pc, (_, why) in stops.items() if why in (NARROW, WIDE) and pc not in selected],
              'retained_stops': stats['kinds']['stop'], 'owners_with_stops': stats['functions_with_stops'],
              'data': stats['kinds']['data'], 'files': len(expected), 'post_checked': bool(args.post)}
    if args.post or args.generator_sha or args.producer_sha:
        result['expected_catalog'] = post_catalog(args, index, receipt, expected, selected)
    if args.build:
        result['post'] = physical(args.post, args.build, index, keep, stats, stops, services, selected, False)
    print(json.dumps(result, indent=2, sort_keys=True))


if __name__ == '__main__':
    main()
