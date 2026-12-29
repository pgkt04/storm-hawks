"""Read-only address-local inspector for generated/sites.tsv and bands/*.cpp.

Build a sparse sidecar once. Inspector verifies all inputs at open by default;
local=True checks the input inventory/sizes and only the blocks actually read.
A preview describes adjacent source records, not guest execution. No game imports.
"""
import argparse
from bisect import bisect_right
from hashlib import file_digest, sha256
import io
import json
from pathlib import Path
import re
import sys
import tempfile

sys.path.insert(0, str(Path(__file__).resolve().parent))
import data_cells
import switch_table

FIELDS = ('va', 'size', 'ops', 'owner', 'mnemonic', 'kind', 'target', 'reason')
HEADER = '\t'.join(FIELDS).encode('ascii')
MAGIC = b'SiteFast/1 '
LIMIT = 1 << 32
BAND = re.compile(r'[0-9a-f]{4}0000\.cpp\Z')
TOKEN = re.compile(rb'^(?:case\b|// guest\b)', re.M)
RECORD = re.compile(rb'case (0x[0-9a-f]+):\r?\n// guest \1 size=([0-9]+) ops=([0-9]+) '
                    rb'kind=(native|service|data|bind|invoke|initializer|call|branch|switch|ret|stop)\r?\n([^\r\n]+)(?:\r?\n|\Z)')
# Statement checks bind the reported PC/transfer to the kind without parsing or executing C++.
ADDR = rb'(0x[0-9a-f]+)'
OP = rb'(?:op_\w+|compare_string_byte)\(m,' + ADDR + rb'(?:,0x[0-9a-f]+u(?:ll)?)*\)'
NATIVE = re.compile(OP + rb';')
SERVICE = re.compile(rb'local_call\(m,' + ADDR + rb',Service::[a-z_]+\);')
RET = re.compile(rb'return ret\(m,' + ADDR + rb',([0-9]+),[0-9]+\);')
BRANCH = re.compile(rb'return branch\(0x[0-9a-f]+,' + ADDR + b',' + ADDR + b',' + OP + rb'\);')
REP_STRING = {b'MOVSB.REP': b'move_string<1>', b'MOVSD.REP': b'move_string<4>',
              b'STOSW.REP': b'store_string<2>', b'STOSD.REP': b'store_string<4>'}


def inventory(root):
    paths = sorted((root / 'bands').glob('*.cpp'))
    if not paths or any(not BAND.fullmatch(p.name) for p in paths):
        raise ValueError('missing bands or unexpected band filename')
    names = ['sites.tsv', *('bands/' + p.name for p in paths)]
    if (root/'switches.tsv').is_file():
        names.append('switches.tsv')
    return names


def records(data):
    pos = 0
    while token := TOKEN.search(data, pos):
        match = RECORD.match(data, token.start())
        if not match:
            raise ValueError(f'unpaired case/guest marker at source byte {token.start()}')
        yield match
        pos = match.end()


def join(raw, m, base, prev_end, switches):
    f = raw.rstrip(b'\r\n').split(b'\t')
    if len(f) != len(FIELDS) or (f[0], f[1], f[2], f[5]) != m.group(1, 2, 3, 4):
        raise ValueError(f'sites row and case/guest marker differ at {m[1]!r}')
    va, size = int(f[0], 16), int(f[1])
    if not (prev_end <= va and va & ~0xffff == base and 1 <= size <= 15 and va + size <= LIMIT):
        raise ValueError(f'unsorted, overlapping, invalid or wrong-band site: {f[0]!r}')
    for col in (f[3], f[6]):
        if col and (not re.fullmatch(rb'0x[0-9a-f]+', col) or int(col, 16) >= LIMIT):
            raise ValueError(f'invalid owner or target: {col!r}')
    if (not f[4] or (f[5] == b'stop') != bool(f[7].strip()) or
            (f[5] in (b'call', b'branch') and not f[6])):
        raise ValueError(f'inconsistent site fields at {f[0]!r}')
    pc, kind = f[0], f[5]
    src, a, b = m.string, m.start(5), m.end(5)
    if kind == b'stop':
        args = b','.join([pc, *(json.dumps(f[i].decode('ascii')).encode('ascii') for i in (4, 7))])
        ok = src.startswith(b'return stop(' + args + b'); // ', a, b)
    elif kind in (b'native', b'service'):
        op = (NATIVE if kind == b'native' else SERVICE).fullmatch(src, a, b)
        ok = op and op[1] == pc
    elif kind == b'ret':
        op = RET.fullmatch(src, a, b)
        ok = op and op[1] == pc and op[2] == f[1]
    elif kind == b'call':
        ok = m[5] == b'return call(m,%s,%s,%s,0x%x);' % (f[3], pc, f[6], va+size)
    elif kind in (b'bind', b'invoke'):
        begin = b'text_calls::%s(m,%s,%s,' % (kind, f[3], pc)
        desc = rb'text_calls::Definition\{' + f[3] + b',' + (pc if kind == b'bind' else ADDR) + b',' + ADDR + rb',\d+\}'
        if kind == b'invoke':
            desc = rb'text_calls::Use\{' + desc + b',' + pc + rb'\}'
        ok = m[5].startswith(begin) and re.fullmatch(desc + rb'\);', m[5][len(begin):])
    elif kind == b'data':
        cell = data_cells.CELLS.get(va)
        ok = (cell and f[3] == hex(cell[0]).encode() and size == 5 and f[2] == b'1' and
              f[4] == b'MOV' and not f[6] and m[5] == data_cells.statement(va).encode('ascii'))
    elif kind == b'initializer':
        ok = m[5] == b'return initialize_c(m,%s,%s,%s,0x%x);' % (f[3], pc, f[6], va+size)
    elif kind == b'switch':
        rule = switches.get(va)
        ok = (rule and size == 7 and f[2] == b'4' and f[3] == hex(rule.owner).encode() and
              f[4] == b'JMP' and not f[6] and rule.statement().encode() == m[5])
    elif kind == b'branch' and f[4] in REP_STRING:
        expected = b'return branch(%s,%s,0x%x,%s(m,%s));' % (
            f[3] or b'0x0', pc, va+size, REP_STRING[f[4]], pc)
        ok = f[6] == pc and m[5] == expected
    else:  # branch; the first operand names the destination owner, not necessarily this owner.
        op = BRANCH.fullmatch(src, a, b)
        ok = op and op[1] == f[6] and int(op[2], 16) == va+size and op[3] == pc
    if not ok:
        raise ValueError(f'{kind.decode()} statement differs at {pc!r}')
    return f, va, va + size


def build(root, sidecar, *, stride=64, manifest=None):
    """Single streaming join. The only full source buffer is the current 64 KiB VA band."""
    root, sidecar = Path(root), Path(sidecar)
    if sidecar.resolve().is_relative_to(root.resolve()):
        raise ValueError('write the sidecar outside the generated input directory')
    if not 1 <= stride <= 1024:
        raise ValueError('stride must be in [1,1024]')
    names = inventory(root)
    files, blocks = {}, []
    total = prev_end = 0
    switches = {}
    if names[-1] == 'switches.tsv':
        raw = (root/names.pop()).read_bytes()
        switches = switch_table.parse(raw)
        files['switches.tsv'] = [len(raw), sha256(raw).hexdigest()]
    needed = {va for row in switches.values() for va in (row.cmp, row.ja, row.pc, row.default, *row.targets)}
    witnesses = {}
    with (root / 'sites.tsv').open('rb') as s:
        header = s.readline()
        if header.rstrip(b'\r\n') != HEADER:
            raise ValueError('unexpected sites.tsv header')
        site_hash, site_pos = sha256(header), len(header)
        for name in names[1:]:
            source = (root / name).read_bytes()
            files[name] = [len(source), sha256(source).hexdigest()]
            base = int(Path(name).stem, 16)
            n = 0

            def flush():
                block_hash.update(memoryview(source)[src_start:src_end])
                blocks.append([start, prev_end, n, site_start, site_pos - site_start,
                               src_start, src_end - src_start, block_hash.hexdigest()])

            for m in records(source):
                raw = s.readline()
                fields, va, end = join(raw, m, base, prev_end, switches)
                if va in needed:
                    witnesses[va] = dict(zip(FIELDS, (v.decode('ascii') for v in fields), strict=True))
                if n == stride:
                    flush()
                    n = 0
                if not n:
                    start, site_start, src_start, block_hash = va, site_pos, m.start(), sha256()
                site_hash.update(raw)
                block_hash.update(raw)
                site_pos += len(raw)
                src_end, prev_end = m.end(), end
                n += 1
                total += 1
            if not n:
                raise ValueError(f'no guest records in {name}')
            flush()
        if s.read(1):
            raise ValueError('sites.tsv has extra rows without source')
    for row in switches.values():
        row.validate(witnesses.get)
    files['sites.tsv'] = [site_pos, site_hash.hexdigest()]
    if manifest is not None:
        expected = json.loads(Path(manifest).read_bytes())['files']
        expected = {k: v for k, v in expected.items() if k in ('sites.tsv', 'switches.tsv') or k.startswith('bands/')}
        if expected != {k: v[1] for k, v in files.items()}:
            raise ValueError('input digest or band set differs from supplied generation manifest')
    payload = json.dumps(dict(stride=stride, rows=total, files=files, blocks=blocks),
                         separators=(',', ':')).encode('ascii')
    sealed = MAGIC + sha256(payload).hexdigest().encode() + b'\n' + payload
    if not sidecar.is_file() or sidecar.stat().st_size != len(sealed) or sidecar.read_bytes() != sealed:
        with tempfile.NamedTemporaryFile(dir=sidecar.parent, delete=False) as out:
            temp = Path(out.name)
            try:
                out.write(sealed)
                out.close()  # Windows requires close before rename.
                temp.replace(sidecar)
            finally:
                out.close()
                temp.unlink(missing_ok=True)
    report = dict(rows=total, blocks=len(blocks), stride=stride, bands=len(names)-1,
                  sites_sha256=files['sites.tsv'][1], sidecar_bytes=sidecar.stat().st_size)
    if switches:
        report['switches_sha256'] = files['switches.tsv'][1]
    return report


class Inspector:
    """Reusable, single-threaded. Keep generated inputs immutable during a session."""

    def __init__(self, root, sidecar, *, local=False):
        self.root = Path(root)
        seal, sep, payload = Path(sidecar).read_bytes().partition(b'\n')
        if not sep or seal != MAGIC + sha256(payload).hexdigest().encode():
            raise ValueError('invalid sidecar version or checksum')
        index = json.loads(payload)
        self.blocks, self.files = index['blocks'], index['files']
        self.starts = [b[0] for b in self.blocks]
        self.check_mode = 'consulted-blocks' if local else 'all-inputs-at-open+consulted-blocks'
        self._cache = None
        self.switches = {}
        self.verify(full=not local)

    def verify(self, *, full=True):
        names = inventory(self.root)
        if set(names) != self.files.keys():
            raise ValueError('band inventory changed; rebuild sidecar')
        for name in names:
            path = self.root / name
            size, digest = self.files[name]
            if path.stat().st_size != size:
                raise ValueError(f'input size changed: {name}')
            if name == 'switches.tsv':
                raw = path.read_bytes()
                if sha256(raw).hexdigest() != digest:
                    raise ValueError('input digest changed: switches.tsv')
                self.switches = switch_table.parse(raw)
            elif full:
                with path.open('rb') as f:
                    if file_digest(f, 'sha256').hexdigest() != digest:
                        raise ValueError(f'input digest changed: {name}')

    def _read(self, name, offset, length):
        with (self.root / name).open('rb') as f:
            f.seek(offset)
            return f.read(length)

    def _page(self, i):
        first, last, n, off, length, src_off, src_len, digest = self.blocks[i]
        base = first & ~0xffff
        name = f'bands/{base:08x}.cpp'
        raw = self._read('sites.tsv', off, length)
        src = self._read(name, src_off, src_len)
        h = sha256(raw)
        h.update(src)
        if len(raw) != length or len(src) != src_len or h.hexdigest() != digest:
            raise ValueError(f'input block changed at {first:#x}; rebuild sidecar')
        if self._cache is not None and self._cache[0] == i:
            return self._cache[1]
        stream, starts, rows, end = io.BytesIO(raw), [], [], first
        for m in records(src):
            pos = stream.tell()
            f, va, end = join(stream.readline(), m, base, end, self.switches)
            starts.append(va)
            rows.append((f, name, off + pos, src_off + m.start(), m[5]))
        if stream.read(1) or len(rows) != n or not rows or starts[0] != first or end != last:
            raise ValueError(f'inconsistent sidecar offsets at {first:#x}')
        page = starts, rows
        self._cache = i, page
        return page

    def _site(self, row):
        fields, band, site_offset, case_offset, statement = row
        site = dict(zip(FIELDS, (s.decode('ascii') for s in fields), strict=True))
        site.update(size=int(site['size']), ops=int(site['ops']), band=band, sites_offset=site_offset,
                    case_offset=case_offset, statement=statement.decode('ascii'))
        if site['kind'] == 'switch':
            data = self.switches[int(site['va'], 16)]
            site.update(table=hex(data.table), targets=list(map(hex, data.targets)), default=hex(data.default))
        return site

    def _index(self, va):
        if type(va) is not int or not 0 <= va < LIMIT:
            raise ValueError('VA must be an unsigned 32-bit integer')
        return max(0, bisect_right(self.starts, va) - 1)

    def _locate(self, va, i, page):
        starts, rows = page
        j = bisect_right(starts, va) - 1
        result = dict(query=hex(va), check=self.check_mode, evidence='static-source-only')
        if j >= 0 and va < starts[j] + int(rows[j][0][1]):
            delta = va - starts[j]
            result.update(mapping='interior' if delta else 'start', offset=delta, site=self._site(rows[j]))
        else:
            next_va = None
            if j+1 < len(starts):
                next_va = starts[j+1]
            elif i+1 < len(self.starts):
                next_va = self._page(i+1)[0][0]
            result.update(mapping='unlisted', previous_start=hex(starts[j]) if j >= 0 else None,
                          next_start=hex(next_va) if next_va is not None else None)
        return result

    def explain(self, va):
        """Distinguish exact starts, interiors (even across a band), and unlisted VAs."""
        i = self._index(va)
        result = self._locate(va, i, self._page(i))
        if result['mapping'] == 'interior':
            text = 'Interior byte, not an instruction start; the enclosing row is context only.'
        elif result['mapping'] == 'unlisted':
            text = 'No listed instruction covers this VA; no source or successor inferred.'
        else:
            site = result['site']
            match site['kind']:
                case 'stop':
                    text = 'Emits a stop: ' + site['reason'] + '. No successor inferred.'
                case 'call' | 'branch' | 'initializer':
                    text = 'Emits a ' + site['kind'] + ' naming ' + site['target'] + '; no path is followed.'
                case 'switch':
                    text = 'Names an ordered same-owner case table; no index or destination is inferred.'
                case 'ret':
                    text = 'Emits a return; no dynamic destination inferred.'
                case 'data' | 'service' | 'bind' | 'invoke':
                    text = 'Emits a local service statement; no host effect or success implied.'
                case 'native':
                    text = 'Emits the quoted operation; its presence does not establish retirement.'
        result['explanation'] = text
        return result

    def preview(self, va, *, limit=12):
        """Only adjacent, same-owner native/service rows can extend the static window."""
        if type(limit) is not int or not 1 <= limit <= 256:
            raise ValueError('preview limit must be in [1,256]')
        i = self._index(va)
        page = self._page(i)
        answer = dict(query=hex(va), check=self.check_mode, evidence='static-source-only', sites=[])
        owner = None
        while True:
            match = self._locate(va, i, page)
            if match['mapping'] != 'start':
                answer.update(boundary=match['mapping'], at=hex(va), detail=match)
                break
            site = match['site']
            if owner is not None and site['owner'] != owner:
                answer.update(boundary='owner-change', at=hex(va))
                break
            answer['sites'].append(site)
            owner = site['owner']
            if site['kind'] not in ('native', 'service', 'data', 'bind', 'invoke'):
                answer.update(boundary='emitted-' + site['kind'], at=site['va'])
                break
            if not owner:
                answer.update(boundary='unowned', at=site['va'])
                break
            if len(answer['sites']) == limit:
                answer.update(boundary='row-limit', at=site['va'])
                break
            va += site['size']
            if va == LIMIT:
                answer.update(boundary='address-end', at=site['va'])
                break
            if i+1 < len(self.starts) and va >= self.starts[i+1]:
                i += 1
                page = self._page(i)
        return answer


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    sub = cli.add_subparsers(dest='cmd', required=True)
    for cmd in ('build', 'verify', 'explain', 'preview'):
        p = sub.add_parser(cmd)
        p.add_argument('generated', type=Path)
        p.add_argument('sidecar', type=Path)
        if cmd == 'build':
            p.add_argument('--manifest', type=Path, help='check the generator file digests before publishing')
            p.add_argument('--stride', type=int, default=64)
        if cmd in ('explain', 'preview'):
            p.add_argument('va', nargs='+', type=lambda v: int(v, 0))
            p.add_argument('--local', action='store_true', help='validate inventory, sizes and consulted blocks only')
        if cmd == 'preview':
            p.add_argument('--limit', type=int, default=12)
    a = cli.parse_args()
    try:
        if a.cmd == 'build':
            result = build(a.generated, a.sidecar, stride=a.stride, manifest=a.manifest)
        else:
            inspector = Inspector(a.generated, a.sidecar, local=getattr(a, 'local', False))
            if a.cmd == 'verify':
                result = {'verified': len(inspector.files), 'check': 'all-input-digests'}
            else:
                result = [inspector.explain(v) if a.cmd == 'explain' else inspector.preview(v, limit=a.limit)
                          for v in a.va]
    except (OSError, ValueError) as exc:
        cli.exit(2, f'{cli.prog}: {exc}\n')
    print(json.dumps(result, indent=2))


if __name__ == '__main__':
    main()
