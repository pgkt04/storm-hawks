"""Check small typed provenance windows in pinned, independently compressed listing bands."""
import csv
import gzip
import hashlib


INDEX = '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665'


def digest(data):
    return hashlib.sha256(data).hexdigest()


def verify(export, windows):
    """First and last are instruction starts (inclusive). The operand slice is never executed."""
    listing = export / 'indexed/sho.text.jsonl.gz'
    index = listing.with_suffix('.gz.tsv').read_bytes()
    if digest(index) != INDEX:
        raise ValueError('wrong band and selector index')
    members = {int(row['band_va'], 16): row for row in csv.DictReader(index.decode('ascii').splitlines(), delimiter='\t')}
    with listing.open('rb') as stream, listing.with_suffix('.gz.widths').open('rb') as selectors:
        previous = None
        for first, last, count, rows_sha, widths, band_sha in sorted(windows):
            band = first & ~65535
            if band != previous:
                member = members[band]
                stream.seek(int(member['file_offset']))
                packed = stream.read(int(member['compressed_bytes']))
                actual = digest(packed)
                if actual != band_sha:
                    raise ValueError('wrong compressed listing member')
                data = gzip.decompress(packed)
                previous = band
            elif band_sha != actual:
                raise ValueError('inconsistent member pins')
            start = 0 if data.startswith(f'[{first},'.encode('ascii')) else data.index(f'\n[{first},'.encode('ascii')) + 1
            final = start if first == last else data.index(f'\n[{last},'.encode('ascii'), start) + 1
            end = data.index(b'\n', final) + 1
            if digest(memoryview(data)[start:end]) != rows_sha or data.count(b'\n', start, end) != count:
                raise ValueError(f'wrong typed operands at {first:#x}')
            selectors.seek(int(member['widths_offset']) + data.count(b'["space",', 0, start))
            if data.count(b'["space",', start, end) != len(widths) or selectors.read(len(widths)) != widths:
                raise ValueError(f'wrong selector widths at {first:#x}')
