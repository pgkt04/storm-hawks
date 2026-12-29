"""Independent, read-only W12 -> approved W13/W14 registration metadata gate."""
import argparse
import csv
import gzip
import hashlib
import io
import json
import re
import struct
import sys
from bisect import bisect_left
from collections import Counter, defaultdict
from pathlib import Path

W13 = Path('runs/sho-methods-913311e/approved/export')
W14 = Path('runs/sho-crt-edges-913311e')
PINS = {
    'registrations': (Path('runs/sho-effects-913311e/output/CtorProof/registrations.tsv'), '7fbd825aa980f7b4f53d5a196978f73b2e29d123b052143bd92cffa2cd517aa2'),
    'owners': (W13 / 'functions.tsv', 'c09f51c817ecc91df5a06f6199f1b19700f0ddcf1c6512be8c2cbde896ca868b'),
    'ir': (W13 / 'indexed/sho.text.jsonl.gz', 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'),
    'bands': (W13 / 'indexed/sho.text.jsonl.gz.tsv', '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665'),
    'image': (Path('Storm Hawks Sky Race/dev/game/sho.exe'), '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'),
    'index': (W14 / 'INDEX.json', 'cf5d8920c4878ba195ffcd3d54705e107ca42376d0e32ae894039825e0124f93'),
    'sites': (W14 / 'generated/sites.tsv', '9b5ee5e59ed724f9816b6081886bcd0e381ea26a25c4acadfde36c78a68ca41a'),
}
HEADER = 'entry\troot\tpush\tregistration_call\tend_exclusive\treason'
FUNCTIONS = 'entry_va\tname\tthunk\tname_source\tbody_byte_count\tinclusive_ranges'
REGISTER = 0x694c8c
TABLE, LIMIT = 0x8a4a48, 0x8a68d0
RET = 'registered_plain_return'
TAIL = 'registered_direct_tail'


class Refusal(ValueError):
    pass


def need(condition, message):
    if not condition:
        raise Refusal(message)


def sha(data):
    return hashlib.sha256(data).hexdigest()


def pinned(key):
    path, digest = PINS[key]
    data = path.read_bytes()
    need(sha(data) == digest, f'pin mismatch: {path}')
    return data


def u32(data, offset=0):
    return struct.unpack_from('<I', data, offset)[0]


class Image:
    def __init__(self, data):
        self.data = data
        pe = u32(data, 60)
        opt = pe + 24
        need(data[pe:pe+6] == b'PE\0\0L\x01' and data[opt:opt+2] == b'\x0b\x01', 'not PE32 i386')
        self.base = u32(data, opt+28)
        self.sections = {}
        table = opt + struct.unpack_from('<H', data, pe+20)[0]
        for j in range(struct.unpack_from('<H', data, pe+6)[0]):
            name, size, rva, raw, off = struct.unpack_from('<8s4I', data, table+40*j)
            self.sections[name.rstrip(b'\0').decode()] = (self.base+rva, size, raw, off)
        directory = opt + 96
        need(data[directory+24:directory+32] == bytes(8), 'unexpected exception directory')
        load = self.base + u32(data, directory+80)
        cfg = self.get(load, 72, '.rdata')
        # This PE has a 64-byte directory hint but a 72-byte load config record.
        need(u32(cfg) == len(cfg), 'wrong load configuration extent')
        va, count = struct.unpack_from('<II', cfg, 64)
        words = struct.iter_unpack('<I', self.get(va, 4*count, '.rdata'))
        self.handlers = {self.base+rva for rva, in words}
        need(len(self.handlers) == count == 6870, 'SafeSEH count')
        table = self.get(TABLE, LIMIT-TABLE, '.rdata')
        need(sha(table) == '2366551a7e04c4201aa087eb37916c0cc9e9ab27ed8b026ac93d87e3752ca477', 'initializer table')
        self.slots = struct.unpack(f'<{len(table)//4}I', table)

    def get(self, va, n, section='.text'):
        start, virtual, raw, offset = self.sections[section]
        need(n > 0 and start <= va and va+n <= start+min(raw, virtual), f'{va:#x}: not backed by {section}')
        i = offset+va-start
        return self.data[i:i+n]

    def variable(self, va, size):
        start, length, _, _ = self.sections['.data']
        need(start <= va and va+size <= start+length, f'{va:#x}: outside .data')


def lines(data, header):
    need(data.endswith(b'\n'), 'missing terminal newline')
    data = data.replace(b'\r\n', b'\n')
    need(b'\r' not in data and b'\0' not in data, 'invalid TSV control')
    parts = data.decode('utf-8').split('\n')
    need(parts[0] == header, 'wrong TSV schema')
    return parts[1:-1]


def owners(data):
    rows, ranges = {}, []
    previous = -1
    for line in lines(data, FUNCTIONS):
        va, name, thunk, source, count, spans = line.split('\t')
        entry = int(va, 16)
        need(va == f'{entry:08x}' and previous < entry, f'{va}: duplicate, malformed or unsorted owner')
        previous = entry
        length = 0
        contains = False
        for span in spans.split(';'):
            lo, hi = (int(x, 16) for x in span.split('-'))
            need(lo <= hi and span == f'{lo:08x}-{hi:08x}', f'{va}: malformed range')
            ranges.append((lo, hi+1, entry))
            length += hi+1-lo
            contains |= lo <= entry <= hi
        need(contains and str(length) == count, f'{va}: owner bounds or byte count')
        rows[entry] = (name, thunk, source, length, spans)
    ranges.sort()
    for (_, end, left), (start, _, right) in zip(ranges, ranges[1:]):
        need(end <= start, f'{left:#x}/{right:#x}: owner overlap')
    return rows, ranges


def additions(data, old, allowed):
    new, _ = owners(data)
    for entry, row in old.items():
        need(new.get(entry) == row, f'{entry:#x}: changed or missing prior owner')
    extra = new.keys()-old.keys()
    old_names = {r[0] for r in old.values()}
    for entry in sorted(extra):
        need(entry in allowed, f'{entry:#x}: unproposed new owner')
        end = allowed[entry][4]
        expected = (f'FUN_{entry:08x}', '0', 'DEFAULT', end-entry, f'{entry:08x}-{end-1:08x}')
        need(new[entry] == expected and expected[0] not in old_names, f'{entry:#x}: unexpected metadata, thunk/alias or inexact extent')
    return {'sha256': sha(data), 'added': list(map(hex, sorted(extra))),
            'skipped': list(map(hex, sorted(allowed.keys()-extra)))}


def proposal(data, expected, refused):
    seen, last = set(), -1
    for line in lines(data, HEADER):
        fields = line.split('\t')
        need(len(fields) == 6 and re.fullmatch('[a-zA-Z_][a-zA-Z_0-9]*', fields[5]), 'malformed proposal')
        need(all(re.fullmatch('0x[1-9a-f][0-9a-f]{0,7}', v) for v in fields[:5]), 'noncanonical VA')
        row = (*[int(v, 16) for v in fields[:5]], fields[5])
        entry = row[0]
        need(entry > last, f'{entry:#x}: duplicate or out of order')
        last = entry
        seen.add(entry)
        need(entry in expected, f'{entry:#x}: {refused.get(entry, "not an orphan registration entry")}')
        for col, got, want in zip(HEADER.split('\t'), row, expected[entry]):
            need(got == want, f'{entry:#x}: unproved {col}')
    missing = expected.keys()-seen
    if missing:
        raise Refusal(f'omitted {len(missing)} eligible entries, first {min(missing):#x}')


def ledger(ranges, watched, low, program):
    # Linear merge, including old body fragments before the declared entry.
    stream = io.BytesIO(pinned('sites'))
    need(stream.readline().rstrip() == b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason', 'site schema')
    hot, inbound, parents, blocked = {}, defaultdict(list), defaultdict(set), defaultdict(set)
    blocked[REGISTER].add('route_registration')
    ix = decoded = previous = 0
    cursor = ranges[0][0]
    for number, line in enumerate(stream, 1):
        va, size, count, owner, m, kind, target, reason = line.rstrip(b'\r\n').split(b'\t')
        a, n = int(va, 16), int(size)
        o = int(owner, 16) if owner else None
        if n <= 0 or a < previous:
            raise Refusal(f'{a:#x}: overlapping listing')
        previous = a+n
        decoded += n
        if cursor is not None and a+n > cursor:
            _, end, expected = ranges[ix]
            if cursor != a or a+n > end or o != expected:
                raise Refusal(f'{a:#x}: site not exactly covered by approved owner')
            cursor += n
            if cursor == end:
                ix += 1
                cursor = ranges[ix][0] if ix < len(ranges) else None
        elif o is not None:
            raise Refusal(f'{a:#x}: unproved site owner')
        t = int(target, 16) if target else None
        if t is not None:
            if t >= low:
                inbound[t].append(a)
            if o and kind in (b'call', b'branch', b'initializer'):
                parents[t].add(o)
        if o and (kind not in (b'native', b'ret', b'call', b'branch', b'stop') or reason.startswith(b'offline:')):
            blocked[o].add('route_'+kind.decode())
        if a >= low or a in watched or a == REGISTER:
            hot[a] = (n, int(count), m.decode(), o, kind.decode(), t, reason.decode())
    need(cursor is None and number == program['instructions'] and decoded == program['decoded_bytes'], 'listing coverage')
    # Conservative reverse closure; no path feasibility or call-return claims.
    work = list(blocked)
    while work:
        child = work.pop()
        for parent in parents.get(child, ()):
            if not blocked[child] <= blocked[parent]:
                blocked[parent].update(blocked[child])
                work.append(parent)
    return hot, inbound, blocked


def listing(low, sites, target_bytes):
    data = pinned('ir')
    ir, aliases = {}, defaultdict(list)
    prefix = b'|'.join(sorted({str(v).encode()[:-5] for v in target_bytes}))
    references = re.compile(rb'\["(?:ram|const)",((?:'+prefix+rb')[0-9]{5}),')
    end = 0
    for band in csv.DictReader(io.StringIO(pinned('bands').decode()), delimiter='\t'):
        need(end == int(band['file_offset']), 'band discontinuity')
        start, end = end, end + int(band['compressed_bytes'])
        block = gzip.decompress(data[start:end])
        for hit in references.finditer(block):
            address = int(hit[1])
            if address in target_bytes:
                i = block.rfind(b'\n', 0, hit.start())+1
                src = int(block[i+1:block.index(b',', i)])
                aliases[address].append(src)
        if int(band['band_va'], 16) >= low:
            for a, n, op, ops in map(json.loads, io.BytesIO(block)):
                need(a not in ir and sites[a][:3] == (n, len(ops), op), f'{a:#x}: listing/site mismatch')
                ir[a] = ops
    need(end == len(data) and len(ir) == sum(a >= low for a in sites), 'incomplete high-band listing')
    return ir, aliases


def raw_refs(image, target_bytes):
    # Search all unaligned four-byte windows, not just aligned .rdata cells.
    high = {struct.pack('<I', v)[2:] for v in target_bytes}
    refs = defaultdict(list)
    for match in re.finditer(b'|'.join(map(re.escape, high)), image.data):
        offset = match.start()-2
        if offset >= 0 and (value := u32(image.data, offset)) in target_bytes:
            refs[value].append(offset)
    return refs


ESP = ['register', 16, 4]
RAM = ['space', 'ram', 0]
STEP = ['INT_SUB', ESP, [ESP, ['const', 4, 4]]]
IP = ['register', 644, 4]
PLAIN = [['LOAD', IP, [RAM, ESP]], ['INT_ADD', ESP, [ESP, ['const', 4, 4]]], ['RETURN', None, [IP]]]


def push_ops(value):
    tmp = ['unique', 544512, 4]
    return [['COPY', tmp, [['const', value, 4]]], STEP, ['STORE', None, [RAM, ESP, tmp]]]


def direct_ops(target, resume):
    return [STEP, ['STORE', None, [RAM, ESP, ['const', resume, 4]]], ['CALL', None, [['ram', target, 4]]]]


def absolute_store(raw, ops):
    if len(raw) == 10 and raw.startswith(b'\xc7\x05'):
        dest, width, src = u32(raw, 2), 4, ['const', u32(raw, 6), 4]
    elif len(raw) == 5 and raw[0] in (0xa2, 0xa3):
        width = 1 if raw[0] == 0xa2 else 4
        dest, src = u32(raw, 1), ['register', 0, width]
    elif len(raw) == 6 and raw[0] == 0x89 and raw[1] & 0xc7 == 5:
        dest, width, src = u32(raw, 2), 4, ['register', (raw[1] >> 3)*4, 4]
    else:
        raise Refusal('not an absolute immediate/register store')
    need(ops == [['COPY', ['ram', dest, width], [src]]], 'absolute store IR mismatch')
    return dest, width


def witness(record, image, funcs, sites, ir, inbound):
    entry, root, push, call, resume = (int(record[k], 16) for k in ('argument', 'root', 'push', 'registration_call', 'encoded_resume'))
    anchor = f'{entry:#x}'
    _, thunk, _, length, extent = funcs[root]
    need(thunk == '0' and extent == f'{root:08x}-{root+length-1:08x}', anchor+': fragmented or thunk root')
    need(root < push < call and call+5 == resume < root+length, anchor+': witness order')
    hdr = image.get(root, 7)
    need(hdr[:3] == b'\x6a\xff\x68' and u32(hdr, 3) in image.handlers and ir[root+2] == push_ops(u32(hdr, 3)), anchor+': handler evidence')
    before, stores = set(), []
    pos = root
    while pos < root+length:
        n, _, op, owner, kind, target, why = sites[pos]
        raw = image.get(pos, n)
        ops = ir[pos]
        need(owner == root and all(sites[src][3] == root for src in inbound.get(pos, ())), anchor+': foreign root edge')
        if pos < push and n == 5:
            if raw[0] == 0xb9 and ops == [['COPY', ['register', 4, 4], [['const', u32(raw, 1), 4]]]]:
                before.add(u32(raw, 1))
            if raw[0] == 0x68 and ops == push_ops(u32(raw, 1)):
                before.add(u32(raw, 1))
        if op.startswith('J'):
            need(kind == 'branch' and target is not None and pos < target <= push and sites[target][3] == root, anchor+': ambiguous registration branch')
        elif op == 'RET':
            need(raw == b'\xc3' and pos+1 == root+length and ops == PLAIN and kind == 'ret', anchor+': early return')
        elif op == 'CALL' and pos != call:
            direct = n == 5 and raw[0] == 0xe8 and target in funcs and kind in ('call', 'stop')
            imported = n == 6 and raw[:2] == b'\xff\x15' and kind == 'stop' and why.startswith('import:')
            need(pos < push and (direct or imported), anchor+': unclassified caller transfer')
        elif pos != call:
            need(kind == 'native', anchor+': caller gate')
        if pos == push:
            need(op == 'PUSH' and raw == b'\x68'+struct.pack('<I', entry) and ops == push_ops(entry), anchor+': PUSH mismatch')
        elif push < pos < call:
            need(op == 'MOV' and not inbound.get(pos), anchor+': transfer into store interval')
            dest, width = absolute_store(raw, ops)
            image.variable(dest, width)
            stores.append([hex(pos), hex(dest), width])
        elif pos == call:
            need(not inbound.get(pos) and (op, kind, target, why) == ('CALL', 'call', REGISTER, ''), anchor+': registration edge')
            need(raw == b'\xe8'+struct.pack('<i', REGISTER-resume) and ops == direct_ops(REGISTER, resume), anchor+': E8/IR mismatch')
        elif pos == resume:
            cleanup = int(record['immediate_cleanup_bytes'])
            need(record['resume_op'] == op == 'ADD' and cleanup in (4, 8) and raw == b'\x83\xc4'+bytes([cleanup]), anchor+': resume mismatch')
        pos += n
    need(pos == root+length and op == 'RET' and len(stores) == int(record['intervening_stores']), anchor+': incomplete caller')
    return root, push, call, before, stores


def envelope(entry, starts, sites, image):
    i = bisect_left(starts, entry)
    need(0 < i < len(starts) and starts[i] == entry and entry % 16 == 0, f'{entry:#x}: missing/alignment')
    prev = starts[i-1]
    n, _, op, *_ = sites[prev]
    need(op in ('JMP', 'RET'), f'{entry:#x}: fallthrough predecessor')
    end = entry
    while i < len(starts) and starts[i] == end:
        nsite, _, _, owner, *_ = sites[end]
        need(owner is None, f'{entry:#x}: owned byte')
        end += nsite
        i += 1
    need(i < len(starts) and starts[i] % 16 == 0, f'{entry:#x}: open boundary')
    for left, right in ((prev+n, entry), (end, starts[i])):
        need(0 < right-left < 16 and image.get(left, right-left) == b'\xcc'*(right-left), f'{entry:#x}: unproved padding')
    need(sites[starts[i-1]][2] in ('JMP', 'RET'), f'{entry:#x}: unlisted body continuation')
    return end


def inspect(entry, end, before, image, sites, ir, funcs, blocked):
    n, _, m, _, k, _, _ = sites[entry]
    last = entry+n
    if last >= end or last+sites[last][0] != end:
        return 'complex', None, None, ['non_simple_extent']
    size, _, term, _, kind, target, reason = sites[last]
    first, final = image.get(entry, n), image.get(last, size)
    need((m, k) == ('MOV', 'native'), f'{entry:#x}: unsupported start')
    if term == 'JMP' and final.startswith(b'\xff'):
        return 'indirect', None, None, ['indirect_tail']
    if term == 'RET':
        need(first.startswith(b'\xc7\x05') and final == b'\xc3' and ir[last] == PLAIN and kind == 'ret', f'{entry:#x}: nonplain return')
        receiver, width = absolute_store(first, ir[entry])
        image.get(u32(first, 6), 4, '.rdata')
        shape, flags = RET, []
    else:
        need(term == 'JMP' and target in funcs and funcs[target][1] == '0' and sites[target][3:5] == (target, 'native'), f'{entry:#x}: not an exact non-thunk destination')
        need((kind, reason) == ('stop', 'out-of-body-branch') and final == b'\xe9'+struct.pack('<i', target-end), f'{entry:#x}: unproved tail')
        need(ir[last] == [['BRANCH', None, [['ram', target, 4]]]], f'{entry:#x}: tail operand')
        receiver, width = u32(first, 1), 4
        need(n == 5 and first[0] == 0xb9 and ir[entry] == [['COPY', ['register', 4, 4], [['const', receiver, 4]]]], f'{entry:#x}: receiver operand')
        shape, flags = TAIL, sorted(blocked.get(target, ()))
    need(receiver in before, f'{entry:#x}: receiver not corroborated in root')
    image.variable(receiver, width)
    return shape, receiver, target, flags


def verify(proposed=None, functions=None):
    index = json.loads(pinned('index'))
    program = index['program']
    need(index['export'] == W13.as_posix() and program['image'] == PINS['image'][1] and program['listing'] == PINS['ir'][1]
         and index['integrity']['generated/sites.tsv'] == PINS['sites'][1], 'index provenance')
    image = Image(pinned('image'))
    funcs, ranges = owners(pinned('owners'))
    regs = list(csv.DictReader(io.StringIO(pinned('registrations').decode()), delimiter='\t'))
    need(len(funcs) == program['functions'] and len(regs) == 855, 'source counts')
    watched, orphans = set(), {}
    for r in regs:
        i, root, entry = int(r['index']), int(r['root'], 16), int(r['argument'], 16)
        need(int(r['slot'], 16) == TABLE+4*i and image.slots[i] == root, 'wrong constructor slot')
        need(root in funcs and entry not in watched, 'ambiguous W12 registration')
        watched.add(entry)
        need((entry not in funcs) == (r['argument_last_class'] == 'orphan-entry'), 'registration reclassification')
        if entry not in funcs:
            orphans[entry] = r
    need(len(orphans) == 127, 'orphan count')
    low = min(int(r['root'], 16) for r in orphans.values()) & ~0xffff
    dispatch = 0x694da1
    sites, inbound, blocked = ledger(ranges, watched | funcs.keys() | {dispatch}, low, program)
    need(sites[dispatch][2:] == ('CALL', 0x694ce9, 'stop', 0x69572e, 'offline:crt.constructor_dispatch'), 'constructor dispatch guard')
    need(sites[REGISTER][3:5] == (REGISTER, 'native') and funcs[REGISTER][1] == '0', 'registration owner')
    for entry in watched:
        need(sites[entry][3] == (None if entry in orphans else entry), f'{entry:#x}: argument owner')
    starts = sorted(a for a in sites if a >= low)
    bounds, covered = {}, set()
    for entry in sorted(orphans):
        end = envelope(entry, starts, sites, image)
        need(covered.isdisjoint(range(entry, end)), f'{entry:#x}: envelope overlap')
        covered.update(range(entry, end))
        bounds[entry] = end
    # Branches to the PUSH itself are checked at the root. No landing inside
    # the immediate, stores, or registration CALL, even off instruction starts.
    windows = {va for r in orphans.values() for va in range(int(r['push'], 16)+1, int(r['encoded_resume'], 16))}
    need(covered.isdisjoint(windows), 'argument overlaps registration')
    covered.update(windows)
    ir, literals = listing(low, sites, covered)
    pe = raw_refs(image, covered)
    for va in windows:
        need(va not in inbound and va not in pe and va not in literals and va not in image.handlers,
             f'{va:#x}: alias inside registration')
    allowed, refused, records, receivers = {}, {}, [], set()
    for entry, end in bounds.items():
        r = orphans[entry]
        root, push, call, before, stores = witness(r, image, funcs, sites, ir, inbound)
        shape, receiver, target, flags = inspect(entry, end, before, image, sites, ir, funcs, blocked)
        if receiver is not None:
            need(receiver not in receivers, f'{entry:#x}: receiver alias')
            receivers.add(receiver)
        text, _, _, off = image.sections['.text']
        need(pe[entry] == [off+push+1-text] and literals[entry] == [push], f'{entry:#x}: entry alias')
        interior = []
        stops = []
        for va in range(entry, end):
            if va in image.handlers:
                flags.append('handler_overlap')
            if any(not entry <= src < end for src in inbound.get(va, ())):
                flags.append('incoming_edge')
            if va != entry:
                interior.extend([hex(va), hex(i)] for i in pe.get(va, ()))
                if any(not entry <= src < end for src in literals.get(va, ())):
                    flags.append('external_ir_alias')
            if va in sites and sites[va][4] == 'stop':
                stops.append([hex(va), sites[va][6]])
        if interior:
            flags.append('interior_literal')
        if flags:
            refused[entry] = ','.join(sorted(set(flags)))
        else:
            allowed[entry] = (entry, root, push, call, end, shape)
        records.append(dict(index=int(r['index']), root=hex(root), push=hex(push), stores=stores, call=hex(call),
                            entry=hex(entry), end_exclusive=hex(end), shape=shape, receiver=hex(receiver) if receiver else None,
                            tail=hex(target) if target else None, stops=stops, interior_va_file_offsets=interior,
                            rejected=refused.get(entry)))
    result = dict(mode='STATIC_METADATA_ONLY', pins={k: v[1] for k, v in PINS.items()},
                  registrations=len(regs), owned=len(regs)-len(orphans), orphans=len(orphans), window_bytes=len(windows),
                  eligible=len(allowed), eligible_bytes=sum(v[4]-v[0] for v in allowed.values()),
                  eligible_shapes=Counter(v[5] for v in allowed.values()), rejected=Counter(refused.values()), records=records)
    if proposed is not None:
        proposal(proposed, allowed, refused)
        result['proposed_sha256'] = sha(proposed)
    if functions is not None:
        need(proposed is not None, '--functions requires --proposed')
        result['functions'] = additions(functions, funcs, allowed)
    return result


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--proposed', type=Path)
    p.add_argument('--functions', type=Path)
    args = p.parse_args()
    if args.functions and not args.proposed:
        p.error('--functions requires --proposed')
    try:
        report = verify(args.proposed.read_bytes() if args.proposed else None,
                        args.functions.read_bytes() if args.functions else None)
    except (OSError, ValueError, KeyError, IndexError, struct.error) as error:
        sys.exit(f'refused: {error}')
    print(json.dumps(report, indent=2))


if __name__ == '__main__':
    main()
