"""Pack out/import/data into the target directory after running import_assets.py all."""
from concurrent.futures import ProcessPoolExecutor
import hashlib
import io
import json
import lzma
from pathlib import Path
import re
import sys
import tarfile

REPO = Path(__file__).resolve().parents[1]
DATA = REPO/'out/import/data'
EXCLUDED = {'artwork.bin', 'initial.dat'}
SPACES = ('saharr_test_2', 'cave_track')
STAMP = 1577836800
SAFE = re.compile(r'[A-Za-z0-9_ ./-]+')


def require(ok, message):
    if not ok:
        raise ValueError(message)


def sha256(data):
    return hashlib.sha256(data).hexdigest()


def blob_sha1(data):
    return hashlib.sha1(b'blob %d\0' % len(data)+data).hexdigest()


def group(name):
    for space in SPACES:
        if name.startswith((space+'.', f'textures/generated/{space}/')):
            return space
    return 'sounds' if name == 'sounds.bank' else 'actors'


def archive(job):
    key, names = job
    raw = io.BytesIO()
    with tarfile.open(fileobj=raw, mode='w', format=tarfile.USTAR_FORMAT) as tar:
        for name in names:
            data = (DATA/name).read_bytes()
            info = tarfile.TarInfo(name)
            info.size, info.mtime, info.mode = len(data), STAMP, 0o644
            tar.addfile(info, io.BytesIO(data))
    return key, lzma.compress(raw.getvalue(), format=lzma.FORMAT_XZ, check=lzma.CHECK_CRC64, preset=9)


def main(target):
    pinned = json.loads((REPO/'runtime/resources.json').read_bytes())['files']
    stock = {}
    for path in pinned:
        for root in ('big_res_packed/system/', 'res/'):
            if path.startswith(root) and path.lower().endswith('.dds'):
                key = 'textures/'+path.split('/', 1)[1].lower()
                require(key not in stock, 'ambiguous texture: '+key)
                stock[key] = path
    names = sorted(p.relative_to(DATA).as_posix() for p in DATA.rglob('*') if p.is_file())
    rows, packed = [], {}
    for name in names:
        if name in EXCLUDED:
            continue
        require(SAFE.fullmatch(name) and name == name.lower(), 'unsafe name: '+name)
        data = (DATA/name).read_bytes()
        if name.startswith('textures/') and not name.startswith('textures/generated/'):
            source = stock[name]
            require(SAFE.fullmatch(source) and (REPO/'assets'/source).read_bytes() == data and
                    blob_sha1(data) == pinned[source], 'not a pinned original: '+name)
            rows.append(f'stock|{sha256(data)}|{name}|{source}')
        else:
            key = group(name)
            packed.setdefault(key, []).append(name)
            rows.append(f'packed|{sha256(data)}|{name}|{key}.tar.xz')
    target.mkdir(parents=True, exist_ok=True)
    (target/'artwork.bin').write_bytes((DATA/'artwork.bin').read_bytes())
    with ProcessPoolExecutor() as pool:
        for key, data in pool.map(archive, sorted(packed.items())):
            (target/f'{key}.tar.xz').write_bytes(data)
            rows.append(f'archive|{sha256(data)}|-|{key}.tar.xz')
            print(key, len(data), flush=True)
    rows.sort(key=lambda row: (row.split('|')[0], row.split('|')[2], row.split('|')[3]))
    (target/'manifest.txt').write_bytes(('\n'.join(rows)+'\n').encode('ascii'))
    print(len(rows), 'rows')


if __name__ == '__main__':
    main(Path(sys.argv[1]))
