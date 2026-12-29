"""Literal text joins of the W18 native flag writers, never evaluation of emitted C++."""
from collections import Counter
import csv
from hashlib import sha256
import json
from pathlib import Path
import re
import sys


def main(repo, census):
    gen = repo / 'runs/sho-lifetime-913311e/generated'
    meta = (gen/'generated.json').read_bytes()
    assert sha256(meta).hexdigest() == 'a48aebeb752fa3bc7bbbc39fcb08425bb7b6c1af4a727c456045a01a92348414'
    files = json.loads(meta)['files']
    cache = {}

    def data(rel):
        if rel not in cache:
            blob = (gen/rel).read_bytes()
            assert sha256(blob).hexdigest() == files[rel]
            cache[rel] = blob
        return cache[rel]

    symbols = set(); kinds = Counter()
    with census.open(encoding='ascii') as f:
        for site in csv.DictReader(f, delimiter='\t'):
            pc = int(site['writer_pc'],16); form = site['lexical_writer'].encode('ascii')
            assert form in (b'CMP',b'TEST')
            band = data(f'bands/{pc & -65536:08x}.cpp')
            marker = f'case {pc:#x}:\n'.encode('ascii'); assert band.count(marker) == 1
            pos = band.index(marker) + len(marker)
            entry = re.match(rb'// guest '+hex(pc).encode()+rb' size=\d+ ops=\d+ kind=native\n(op_'+form+rb'_[0-9a-f]{16})\(m,'+hex(pc).encode()+rb',([^\n;]+)\);\n',band[pos:pos+200])
            assert entry, site
            symbol, call = entry.groups(); params = call.split(b',')
            symbols.add(symbol); kinds[form.decode()] += 1
            kernel = data(f'operations/{chr(symbol[-16])}.cpp')
            marker = b'void '+symbol+b'('; assert kernel.count(marker) == 1
            start = kernel.index(marker); body = kernel[start:kernel.index(b'\n}',start)]
            assert body.count(b's.retire();') == 1
            assert b's.invalidate(512)' not in body and b's.invalidate(523)' not in body
            # Both flag expressions bind the same 32-bit intermediate and actual zero literal.
            sf = re.search(rb's\.set_flag\(519,sless\((t\d+),p(\d+),32\)\);',body)
            assert sf and params[int(sf[2])] == b'0x0u'
            assert b's.set_flag(518,equal('+sf[1]+b',p'+sf[2]+b',32));' in body
            if form == b'CMP':
                cf = re.search(rb's\.set_flag\(512,less\(([^;]+),32\)\);',body)
                assert cf and b's.set_flag(523,sborrow('+cf[1]+b',32));' in body
                assert b'const Word '+sf[1]+b'=sub('+cf[1]+b',32);' in body
            else:
                assert b's.set_flag(512,p'+sf[2]+b');' in body
                assert b's.set_flag(523,p'+sf[2]+b');' in body
                assert b'const Word '+sf[1]+b'=bit_and(' in body
            for off in (512,518,519,523):
                assert body.count(f's.set_flag({off},'.encode()) == 1
                assert f's.invalidate({off})'.encode() not in body
    print(json.dumps(dict(lexical_writers=kinds,distinct_native_bodies=len(symbols),pinned_generated_files=len(cache)),sort_keys=True))


if __name__ == '__main__':
    main(Path(sys.argv[1]),Path(sys.argv[2]))
