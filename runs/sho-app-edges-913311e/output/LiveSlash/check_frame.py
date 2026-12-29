"""Inert W20 evidence only. Exact rows, table membership and adjacency, never guest evaluation."""
import argparse
import csv
import gzip
import hashlib
import json
from pathlib import Path
import re


def need(ok, label):
    if not ok:
        raise ValueError(label)


def sha(data):
    return hashlib.sha256(data).hexdigest()


def pin(path, expected):
    data = path.read_bytes()
    need(sha(data) == expected, str(path))
    return data


# Compare the independent generator witness format and the two distinct
# checker witnesses. End positions are exclusive, not instruction counts.
spans = (
    (0x4015f3, 0x401616, 0x4014b0, 'baebe9da6d04f545872fd32ab968ca57243a659e771b6b887dda1203c4457619'),
    (0x42f170, 0x42f1ab, 0x42f170, 'd91ffd1a335452e02331ff956843b9e773805c15958b81a0aeb67c6c8dd64dc0'),
    (0x6233b0, 0x623417, 0x6233b0, 'c1bb96edd329b31696ab9871da790fbbb4b8b28ff8f2ef40c66f188ae2460abd'),
)


def join(export, image):
    path = export / 'indexed/sho.text.jsonl.gz'
    source = pin(path, 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a')
    side = pin(path.with_suffix('.gz.widths'), 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f')
    index = pin(path.with_suffix('.gz.tsv'), '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665')
    rows = {}
    for item in csv.DictReader(index.decode('ascii').splitlines(), delimiter='\t'):
        base = int(item['band_va'], 16)
        if base not in (0x400000, 0x420000, 0x620000):
            continue
        start, length, first, count = (int(item[k]) for k in ('file_offset', 'compressed_bytes', 'widths_offset', 'widths_bytes'))
        offset = first
        for raw in gzip.decompress(source[start:start+length]).splitlines():
            pc = int(raw[1:raw.index(b',')])
            n = raw.count(b'["space",')
            if any(lo <= pc < hi for lo, hi, *_ in spans) or 0x623e00 <= pc < 0x624125:
                row = json.loads(raw)
                need(pc not in rows, 'duplicate start')
                code = image[pc - 0x400000:pc - 0x400000 + row[1]]
                rows[pc] = [row, code.hex(), list(side[offset:offset+n]), offset]
            offset += n
        need(offset == first + count, 'selector coverage')
    return rows


def check_rows(rows):
    serial = lambda obj: sha(json.dumps(obj, separators=(',', ':')).encode('ascii'))
    evidence = []
    for lo, hi, _, expected in (*spans, (0x623e00, 0x624125, 0x623e00,
                                       '8b7df088a06eef65ab2f5b28c8063d08c4a917b3fc21859adb752efe4f8c6725')):
        body = [rows[a] for a in sorted(rows) if lo <= a < hi]
        ends = [row[0]+row[1] for row, *_ in body]
        need([lo, *ends] == [*[row[0] for row, *_ in body], hi], 'gap or overlap')
        joined = serial(body if lo != 0x623e00 else [item[:3] for item in body])
        need(joined == expected, 'byte/operand/selector join')
        evidence.append(dict(start=hex(lo), rows=len(body), joined=joined,
                             raw=sha(bytes.fromhex(''.join(r[1] for r in body))),
                             typed=serial([r[0] for r in body])))
    return evidence


def arrivals(program):
    pattern = rb'^\{(0x[\da-f]+),(0x[\da-f]+),(0x[\da-f]+)(?:,FrameAction::[^\n]+)?\},$'
    edges = [tuple(int(t, 16) for t in row) for row in re.findall(pattern, program, re.M)]
    need(len(edges) == 61347, 'policy edge coverage')
    need(b'{0x694cf0,0x69557c,0x694cf5,FrameAction::open,88,0x6955c0,0x694ec2},' in program, 'CRT reservation')
    expected = [(0x401611, 0x42f170, 0x401616), (0x42f19d, 0x6233b0, 0x42f1a2),
                (0x42f1a3, 0x623e00, 0x42f1a8), (0x6233f0, 0x623340, 0x6233f5),
                (0x6233fa, 0x694c8c, 0x6233ff), (0x694e24, 0x4014b0, 0x694e29)]
    def inside(a):
        return 0x42f170 < a < 0x42f1ab or 0x6233b0 < a < 0x623417 or 0x623e00 < a < 0x623e56
    need(not any(inside(t) for _, t, _ in edges), 'unexpected call into prefix')
    need(sorted(edge for edge in edges if inside(edge[2]) or edge[1] in (0x4014b0, 0x42f170)) == expected,
         'alternate policy edge or resume')
    return len(edges)


def literal(page, image):
    need(b'{0x8ab000, Rights::read, prefix(page_8ab000)},' in page, 'image rights')
    lines = page.split(b'constexpr pcode::u8 page_8ab000[] =', 1)[1].split(b';', 1)[0]
    body = bytes.fromhex(b''.join(re.findall(rb'\\x([\da-fA-F]{2})', lines)).decode('ascii'))
    # The mapper has an explicit prefix and a zero tail, not a 4096-byte
    # array. Require the literal including its NUL inside that real prefix.
    need(len(body) == 4091 and body == image[0x4ab000:0x4ac000].rstrip(b'\0'), 'mapped page prefix')
    need(body[16:23] == b'Device\0', 'literal extent')
    return sha(body[16:23])


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--root', type=Path, required=True)
    parser.add_argument('--controls', action='store_true')
    args = parser.parse_args()
    root = args.root
    frozen = root / 'runs/sho-window-contracts-913311e'
    generated = frozen / 'generated'
    export = root / 'runs/sho-shutdown-913311e/export'
    pin(frozen / 'INDEX.json', '287953566e07e0acb30d3f7885dfba909a0d9a49a8e5db771d99e2962338304e')
    pin(export / 'functions.tsv', '77a2c180559b306e4f9a2ab7d7868cfa2be2a86d53078974cef1fb019e21d9bc')
    image = pin(root / 'Storm Hawks Sky Race/dev/game/sho.exe', '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd')
    program = pin(generated / 'program.cpp', 'adad4cd7282e295e66682cbcee82bcbaba3e05c8724098ef004d0749820155fc')
    page = pin(generated / 'image_data.cpp', 'a7dbfbab21a64d6cd4de0adff8018f000f62f8f2d1dfc009ee5c4e35d4435c19')
    fixture = pin(generated / 'guest_command.hpp', '728e51629ee2257c0568303379d84d0106272921694766d4b01d19ff4121e3f4')
    need(b'Profile::saharr_test_2;' in fixture, 'W20 profile')
    report = json.loads(pin(frozen / 'checks/startup.json', 'eb31ba4df5d9e692f1a852a7bfe540b30d9989a1641f5a895198a3a3c37d8f1a'))
    app, = [r for r in report['native_review'] if r['name'] == 'app']
    stop = app['first_stops'][0]
    need((stop['cause'], stop['va'], stop['pending_resumes']) == ('wrong-parent', '0x623e3e', ['0x42f1a8']), 'seed')
    sites = pin(generated / 'sites.tsv', '6a1b64dd4dd371c00408546589f69f739f7b305e42ba81b0273b09a074e1a8c7')
    window = b''.join(line + b'\n' for line in sites.splitlines() if line.startswith((b'0x42f1', b'0x6233', b'0x6234'))
                      and any(lo <= int(line[:8], 16) < hi for lo, hi, *_ in spans[1:]))
    need(sha(window) == '6584851f71bbcbe5dfbd8c59693a1b6a4e35fe65e54227165957e0424056d4f3', 'alternate sites')
    rows = join(export, image)
    result = dict(policy_edges=arrivals(program), literal=literal(page, image), sites=sha(window), spans=check_rows(rows))
    if args.controls:
        cases = []
        def refused(reason, check, *params):
            try:
                check(*params)
            except ValueError:
                cases.append(reason)
                return
            raise ValueError('accepted mutation: ' + reason)
        for old, new in ((b'0x42f1a8', b'0x42f1a2'), (b'0x42f170', b'0x42f184'), (b'0x401611', b'0x401610'),
                         (b'FrameAction::open,88,0x6955c0', b'FrameAction::open,84,0x6955c0')):
            refused(old.decode(), arrivals, program.replace(old, new))
        refused('rights', literal, page.replace(b'0x8ab000, Rights::read,', b'0x8ab000, Rights::read_write,'), image)
        refused('NUL', literal, page, image[:0x4ab016] + b'/' + image[0x4ab017:])
        for pc in (0x401607, 0x42f184, 0x42f19d, 0x42f1a2, 0x623402, 0x623416, 0x623e4f):
            row, raw, side, i = rows[pc]
            refused(hex(pc), check_rows, {**rows, pc: [row, raw, [*side, 4], i]})
        result['rejected'] = cases
    print(json.dumps(result, indent=2))


if __name__ == '__main__':
    main()
