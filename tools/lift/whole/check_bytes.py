"""Compare W5 generated guest-page constants with their linked PE file bytes. No loader."""
from __future__ import annotations

import argparse
from dataclasses import dataclass
import hashlib
import json
from pathlib import Path
import re
import struct
import sys


W5_RECIPE = '529a8e5c0b0bde3511ea8906a2de0778a4d606b0b0f8921873e01cdc6d3a8031'
# Full guest pages from the prior DataIntegrity original-to-source comparison.
W5_MAPPED = {
    '.rdata': 'f0f57e6ed174d8d8e00a7928c1279e50ae18bf5f20bc08a0182c06fbfc5f4c5f',
    '.data': 'b36fd37485fef59037fb03edc6faa3dddfa6ea74954cd3a133e5dbf4ff537bcd',
    '.tls': '83274261329aa2204b223af946fa2744e460b8bc8480f78be7dd685150cc123b',
    '.rsrc': '0c3b062c4e8113494842564eb6fc1ceed32698df26b81fcc4795cca79da3cd64',
}
PAGE = 4096
ZERO = memoryview(bytes(PAGE))
RECORD = struct.Struct('<IIQQ')  # guest VA, rights word, linked pointer VA, span length
RIGHTS = {'read': 1, 'read_write': 3}
NS = b'whole::image_detail::(anonymous namespace)::'
OWNER = re.compile(rb'(?:^|[/\\])image_data\.cpp\.obj:\(\.rdata\)$')
ARRAY = re.compile(rb'constexpr pcode::u8 (page_[0-9a-f]+)\[\] =')
LITERAL = re.compile(rb'"((?:\\x[0-9a-fA-F]{2})+)"(;?)')
ROW = re.compile(rb'\{0x([0-9a-f]+), Rights::(read|read_write), (?:prefix\((page_[0-9a-f]+)\)|(\{\}))\},')


class Invalid(ValueError):
    pass


def require(condition: bool, message: str) -> None:
    if not condition:
        raise Invalid(message)


@dataclass(frozen=True)
class Entry:
    va: int
    rights: str
    symbol: str | None


@dataclass(frozen=True)
class ObjectMap:
    start: int
    size: int
    symbols: dict[str, int]


def recipe_pin(recipe: dict) -> str:
    text = json.dumps(recipe, sort_keys=True, separators=(',', ':'), ensure_ascii=True)
    return hashlib.sha256(text.encode('ascii')).hexdigest()


def parse_source(path: Path, source_hash: str) -> tuple[dict[str, bytes], list[Entry]]:
    arrays: dict[str, bytes] = {}
    rows: list[Entry] = []
    symbol = None
    buf = bytearray()
    state = 'declarations'
    digest = hashlib.sha256()
    with path.open('rb') as src:
        for line in src:
            digest.update(line[:-2] + b'\n' if line.endswith(b'\r\n') else line)
            line = line.strip()
            if symbol is not None:
                m = LITERAL.fullmatch(line)
                require(m is not None, f'bad literal in {symbol}')
                buf.extend(bytes.fromhex(m[1].replace(b'\\x', b'').decode('ascii')))
                require(len(buf) <= PAGE, f'oversize literal {symbol}')
                if m[2]:
                    arrays[symbol] = bytes(buf)
                    buf.clear()
                    symbol = None
            elif line.startswith(b'constexpr pcode::u8 page_'):
                m = ARRAY.fullmatch(line)
                require(m is not None and state == 'declarations', 'bad array declaration')
                symbol = m[1].decode('ascii')
                require(symbol not in arrays, f'duplicate array {symbol}')
            elif line == b'constexpr Page records[] = {':
                require(state == 'declarations', 'duplicate records declaration')
                state = 'records'
            elif state == 'records':
                if line == b'};':
                    state = 'end'
                else:
                    m = ROW.fullmatch(line)
                    require(m is not None, 'malformed page record')
                    rows.append(Entry(int(m[1], 16), m[2].decode(), m[3].decode() if m[3] else None))
    require(symbol is None and state == 'end' and rows, 'missing or incomplete records')
    require(digest.hexdigest() == source_hash, 'generated source digest mismatch')
    names = [r.symbol for r in rows if r.symbol is not None]
    require(len(names) == len(set(names)) and set(names) == arrays.keys(), 'literal/record inventory mismatch')
    return arrays, rows


def parse_map(path: Path) -> ObjectMap:
    bounds = None
    syms: dict[str, int] = {}
    active = False
    with path.open('rb') as src:
        for line in src:
            if not active and NS not in line and b'image_data.cpp.obj:(.rdata)' not in line:
                continue
            fields = line.split(None, 3)
            if len(fields) != 4:
                active = False
                continue
            rva, size, align, name = fields
            name = name.rstrip()
            if align != b'0':
                active = bool(OWNER.search(name))
                if active:
                    require(bounds is None, 'duplicate image_data read-only contribution')
                    bounds = int(rva, 16), int(size, 16)
            elif name.startswith(NS):
                short = name[len(NS):]
                if short == b'records' or short.startswith(b'page_'):
                    require(active and int(size, 16) == 0, 'unexpected page symbol owner or map format')
                    label = short.decode('ascii')
                    require(label not in syms, f'duplicate map symbol {label}')
                    syms[label] = int(rva, 16)
    require(bounds is not None and bounds[1] > 0, 'missing image_data read-only contribution')
    return ObjectMap(*bounds, syms)


def pe_contribution(path: Path, obj: ObjectMap) -> tuple[int, memoryview]:
    """Read only file headers and one .rdata contribution, by RVA; never map executable code."""
    start, size = obj.start, obj.size
    with path.open('rb') as f:
        length = f.seek(0, 2)

        def take(at: int, n: int) -> bytes:
            require(0 <= at <= at+n <= length, 'PE file range missing')
            f.seek(at)
            value = f.read(n)
            require(len(value) == n, 'short PE file read')
            return value

        dos = take(0, 64)
        require(dos[:2] == b'MZ', 'not a PE')
        pe = int.from_bytes(dos[60:64], 'little')
        coff = take(pe, 24)
        require(coff[:6] == b'PE\0\0\x64\x86', 'not AMD64 PE')
        nsect, = struct.unpack_from('<H', coff, 6)
        optlen, = struct.unpack_from('<H', coff, 20)
        require(0 < nsect <= 96 and optlen >= 112, 'bad PE32+ headers')
        opt = take(pe+24, optlen)
        require(opt[:2] == b'\x0b\x02', 'not PE32+')
        base, = struct.unpack_from('<Q', opt, 24)
        image_len, header_len = struct.unpack_from('<II', opt, 56)
        end_headers = pe + 24 + optlen + 40*nsect
        require(end_headers <= header_len <= length, 'invalid PE header size')
        require(0 < size and start < start+size <= image_len, 'map contribution outside PE image')
        sections = list(struct.iter_unpack('<8sIIII12xI', take(end_headers-40*nsect, 40*nsect)))
        candidates = [s for s in sections if s[0].rstrip(b'\0') == b'.rdata']
        require(len(candidates) == 1, 'missing or ambiguous .rdata')
        target = candidates[0]
        _, vs, va, rs, raw, flags = target
        require(flags & 0xe0000040 == 0x40000040, '.rdata is not non-executable read-only initialized data')
        require(va <= start and start+size <= va + min(vs, rs), 'contribution lacks file-backed .rdata range')
        at = raw + start - va
        require(at >= header_len, 'contribution aliases PE headers')
        for section in sections:
            if section is target:
                continue
            _, v, a, s, p, _ = section
            require(not (max(v, s) and start < a+max(v, s) and a < start+size), 'ambiguous PE RVA range')
            require(not (s and at < p+s and p < at+size), 'ambiguous PE file range')
        return base, memoryview(take(at, size))


def compare(recipe: dict, arrays: dict[str, bytes], rows: list[Entry], obj: ObjectMap,
            base: int, blob: memoryview, full_pages: dict[str, str]) -> dict:
    require(recipe['page_size'] == PAGE, 'unsupported guest page size')
    require(obj.symbols.keys() == arrays.keys() | {'records'}, 'missing or extra map symbol')
    spans: list[tuple[int, int]] = []

    def lookup(name: str, length: int) -> memoryview:
        off = obj.symbols[name] - obj.start
        require(0 <= off < off+length <= len(blob), f'missing linked range for {name}')
        spans.append((off, off+length))
        return blob[off:off+length]

    table = lookup('records', len(rows)*RECORD.size)
    at = int(recipe['iat']['va'], 16)
    end = at + recipe['iat']['bytes']
    require(at < end <= 2**32 and recipe['iat']['policy'] == 'zeroed, read-only', 'invalid IAT recipe')
    covered = explicit = initialized = 0
    i = 0
    previous_end = 0
    section_results = {}
    mapped_results = {}
    for sec in recipe['sections']:
        va = int(sec['va'], 16)
        vsize, n = sec['virtual_size'], sec['initialized_bytes']
        require(va % PAGE == 0 and va >= previous_end and 0 < vsize <= 2**32-va
                and 0 <= n <= vsize, 'invalid guest section range')
        previous_end = va + vsize
        initialized += n
        h = hashlib.sha256()
        for offset in range(0, vsize, PAGE):
            page = va + offset
            require(i < len(rows) and rows[i].va == page, f'missing guest page 0x{page:x}')
            row = rows[i]
            gva, rights, ptr, count = RECORD.unpack_from(table, i*RECORD.size)
            i += 1
            require(row.rights == sec['rights'] and (gva, rights) == (page, RIGHTS[row.rights]),
                    f'guest record VA/rights mismatch at 0x{page:x}')
            symbol = row.symbol
            if symbol is not None:
                require(symbol == f'page_{page:x}', 'source page references another page')
                literal = arrays[symbol]
                require(count == len(literal) and ptr == base + obj.symbols[symbol],
                        f'linked pointer/length mismatch at 0x{page:x}')
                encoded = lookup(symbol, count+1)
                require(encoded[count] == 0, f'missing literal terminator for {symbol}')
                payload = encoded[:count]
                require(payload == literal, f'linked literal mismatch at 0x{page:x}')
            else:
                require((ptr, count) == (0, 0), f'nonempty binding for empty page 0x{page:x}')
                payload = ZERO[:0]
            explicit += count
            used = max(0, min(PAGE, n-offset))
            require(count <= used, f'payload outside initialized guest range at 0x{page:x}')
            h.update(payload)
            h.update(ZERO[:used-count])
            lo, hi = max(page, at), min(page+PAGE, end)
            if lo < hi:
                require(row.rights == 'read' and hi-page <= count, 'IAT not explicitly backed and read-only')
                require(not any(payload[lo-page:hi-page]), 'linked IAT has nonzero bytes')
                covered += hi-lo
        require(h.hexdigest() == sec['initialized_sha256'], f"initialized digest mismatch: {sec['name']}")
        section_results[sec['name']] = h.hexdigest()
        tail = ((vsize + PAGE - 1) // PAGE) * PAGE - n
        for off in range(0, tail, PAGE):
            h.update(ZERO[:min(PAGE, tail-off)])
        mapped_results[sec['name']] = h.hexdigest()
    require(mapped_results == full_pages, 'full mapped page digest mismatch')
    require(i == len(rows) == recipe['pages'], 'unexpected guest page count')
    require(covered == end-at, 'missing IAT range')
    spans.sort()
    require(all(a[1] <= b[0] for a, b in zip(spans, spans[1:])), 'linked constant ranges overlap')
    return {'records': i, 'linked_literals': len(arrays), 'empty_spans': i-len(arrays),
            'explicit_prefix_bytes': explicit, 'initialized_bytes': initialized,
            'non_iat_initialized_bytes': initialized-covered, 'iat_start': hex(at),
            'iat_end_exclusive': hex(end), 'explicit_readonly_zero_iat_bytes': covered,
            'source_sha256': recipe['source_sha256'], 'initialized_sha256': section_results,
            'full_pages_sha256': mapped_results,
            'records_rva': hex(obj.symbols['records']), 'map_contribution_bytes': obj.size}


def verify(root: Path, expected_recipe: str = W5_RECIPE, full_pages: dict[str, str] = W5_MAPPED) -> dict:
    gen, build = root/'generated', root/'build'
    recipe = json.loads((gen/'image_data.json').read_bytes())
    require(recipe_pin(recipe) == expected_recipe, 'unexpected guest image recipe')
    arrays, rows = parse_source(gen/'image_data.cpp', recipe['source_sha256'])
    obj = parse_map(build/'skyrace-offline.map')
    base, blob = pe_contribution(build/'skyrace-offline.exe', obj)
    return compare(recipe, arrays, rows, obj, base, blob, full_pages)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('w5', type=Path, help='W5 directory containing generated/ and build/')
    try:
        print(json.dumps(verify(parser.parse_args().w5), indent=2, sort_keys=True))
    except (OSError, ValueError) as exc:
        sys.exit(f'FAIL: {exc}')
