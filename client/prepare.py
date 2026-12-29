"""Stage a private native client; never load any code from the installation."""
import argparse
from array import array
import ast
from functools import lru_cache
from hashlib import sha256
import json
import math
from pathlib import Path
import re
import struct
import sys
from contextlib import contextmanager
from tempfile import NamedTemporaryFile

HERE = Path(__file__).resolve().parent
REPO = HERE.parent
sys.path[:0] = [str(HERE), str(REPO / 'tools')]
from assets import mesh, sections  # noqa: E402
import skyrace  # noqa: E402

BASE = REPO / 'out'
APP = BASE/'client/app'
BUILD = BASE/'build-client'
VERIFIED = REPO/'runs/sho-python252-913311e/verified'
REPORT = '0dee6cb72e9406ea437974afa02ba1e4c1df40d6931295e53b9262d0387cc412'
DLLS = {'msvcr71.dll': '8094af5ee310714caebccaeee7769ffb08048503ba478b879edfef5f1a24fefe',
        'python25.dll': '4058f7961fbc90d5dfc81c0f9b9e9248f73d619a828383f1cd63897530cfd526'}
SPACES = ('saharr_test_2', 'cave_track')
# Only the local input set. ConnectionManager's offline constructor maps
# the viewer space. The host provides no connect, updater or transport API.
GAME = ('BWPersonality', 'keys', 'Startup', 'Avatar', 'User', 'Vendor', 'Console', 'LoadScreenController',
        'Physics', 'BipedPhysics', 'BikePhysics', 'PlanePhysics', 'DummyPhysics', 'NetInfo', 'Sound',
        'Cameras', 'RaceInfo', 'Race_Boost', 'Race_Crystal', 'AnimationWrapper', 'BWMath', 'Bitcasters',
        'Bitcasters.RepeatedTask', 'Bitcasters.Const', 'Bitcasters.Math', 'Bitcasters.ParticleEffect',
        'Bitcasters.mode.handlers', 'items', 'Util', 'InventoryItem', 'ConnectionManager',
        'Bitcasters.mode.Mode', 'Bitcasters.mode.Prelogin', 'Bitcasters.mode.CharSelection',
        'Bitcasters.mode.chat', 'Bitcasters.mode.ShopMode', 'Bitcasters.CharCreationColours')


def require(ok, message):
    if not ok:
        raise ValueError(message)


def pinned(path, expected):
    require(path.is_file() and path.resolve() == path.absolute(), f'invalid file: {path}')
    data = path.read_bytes()
    require(sha256(data).hexdigest() == expected, f'hash mismatch: {path}')
    return data


@contextmanager
def publishing(path):
    # A private TemporaryDirectory has a protected Windows ACL. Renaming a
    # child of that directory retains it and denies even our AppContainer.
    path.parent.mkdir(exist_ok=True, parents=True)
    require(path.parent.resolve() == path.parent.absolute(), 'redirected staging path')
    stream = NamedTemporaryFile(dir=path.parent, delete=False)
    staged = Path(stream.name)
    try:
        with stream:
            yield stream
        staged.replace(path)
    finally:
        staged.unlink(missing_ok=True)


def output(path, data):
    with publishing(path) as f:
        f.write(data)


def asset_key(key):
    parts = key.replace('\\', '/').split('/')
    require(all(p and p not in ('.', '..') and p[-1] not in '. ' and p.isascii() and
                not re.search(r'[:*?<>|"\x00-\x1f]', p) and not Path(p).is_reserved() for p in parts),
            f'invalid resource key {key!r}')
    return '/'.join(parts).lower()


class AssetStore:
    def __init__(self):
        self.tree = skyrace.pinned_files()
        self.paths = {}
        for root in ('big_res_packed/system/', 'res/'):
            for name in self.tree:
                if name.startswith(root) and name.lower().endswith((
                        '.dds', '.model', '.visual', '.mfm', '.primitives', '.anca', '.animation',
                        '.cdata', '.chunk', '.xml', '.settings', '.fev', '.fsb', '.bsd', '.png')):
                    key = name.split('/', 1)[1]
                    self.paths[asset_key(key)] = name
        self.used = set()

    def exists(self, key):
        return asset_key(key) in self.paths

    def keys(self, prefix):
        prefix = asset_key(prefix.rstrip('/'))+'/'
        return sorted(k for k in self.paths if k.startswith(prefix))

    def read(self, key):
        name = self.paths.get(asset_key(key))
        if not name:
            raise FileNotFoundError(key)
        self.used.add(name)
        return skyrace.read_pinned(name, self.tree)

    @lru_cache(maxsize=256)
    def section(self, key):
        return sections.parse(self.read(key))


def write_text(stream, value):
    raw = value.encode('ascii')
    require(len(raw) <= 255, 'resource name too long')
    stream.write(struct.pack('<I', len(raw)))
    stream.write(raw)


class Builder:
    def __init__(self, store):
        self.store = store
        self.meshes = []
        self.instances = []
        self.cache = {}
        self.textures = set()
        self.triangles = 0

    def texture(self, key, data):
        key = asset_key(key)
        require(key.endswith('.dds') and data.startswith(b'DDS ') and len(data) <= 32 << 20, 'not a DDS image')
        output(APP/'data/textures'/key, data)
        self.textures.add(key)

    def add(self, vertices, indices, texture='', color=0xffffffff, *, additive=False, solid=True):
        key = asset_key(texture) if texture else ''
        if key and key not in self.textures:
            self.texture(key, self.store.read(key))
        coords = array('f')
        for vertex in vertices:
            require(len(vertex) == 8 and all(map(math.isfinite, vertex)), 'invalid vertex')
            coords.extend(vertex)
        faces = array('I', indices)
        require(0 < len(coords) <= 8_000_000 and len(faces) and len(faces) % 3 == 0 and
                max(faces) < len(coords)//8, 'invalid geometry topology')
        self.triangles += len(faces)//3
        self.meshes.append((key, color, coords, faces, int(additive) | int(solid) << 1))
        return len(self.meshes)-1

    def place(self, index, transform):
        require(0 <= index < len(self.meshes) and len(transform) == 12 and
                all(math.isfinite(x) and abs(x) < 1e7 for x in transform), 'invalid world transform')
        self.instances.append((index, transform))

    def model(self, key, transform, *, dyes=None):
        cache_key = asset_key(key), tuple(sorted((dyes or {}).items()))
        if cache_key not in self.cache:
            self.cache[cache_key] = mesh.load(self.store, self, key, dyes=dyes)
        for part, matrix in self.cache[cache_key]:
            self.place(part, mesh.compose(matrix, transform))

    def finish(self, name):
        require(self.meshes and self.instances and sys.byteorder == 'little' and array('I').itemsize == 4,
                'no geometry or unsupported packing')
        root = APP/'data'
        root.mkdir(parents=True, exist_ok=True)
        path = root/(name+'.scene')
        with publishing(path) as f:
            f.write(struct.pack('<8sII', b'SKYSCN01', len(self.meshes), len(self.instances)))
            for key, color, vertices, indices, flags in self.meshes:
                write_text(f, key)
                f.write(struct.pack('<IIII', color, flags, len(vertices)//8, len(indices)))
                vertices.tofile(f)
                indices.tofile(f)
            for index, matrix in self.instances:
                f.write(struct.pack('<I12f', index, *matrix))
        return dict(key=name, meshes=len(self.meshes), instances=len(self.instances), triangles=self.triangles,
                    bytes=path.stat().st_size, textures=len(self.textures))


def resources(what):
    store = AssetStore()
    profile = skyrace.initial_pilot()
    output(APP/'data/initial.dat', profile)
    script = store.section('scripts_config.xml')
    require(script.get('player/entityType') == 'Avatar', 'unconfirmed player type')
    for key in SPACES:
        if what not in ('all', key):
            continue
        from assets import world, terrain
        builder = Builder(store)
        detail = world.build(store, builder, key)
        ground = terrain.build(store, builder, key)
        print(json.dumps(dict(builder.finish(key), world=detail, ground=ground)), flush=True)
        world.write_catalog(builder, APP/'data', key)
        from assets import lighting, scenery
        print(json.dumps(lighting.prepare(store, APP/'data', key)), flush=True)
        print(json.dumps(scenery.prepare(store, builder, APP/'data', key)), flush=True)
        del builder
    if what in ('all', 'actors'):
        from assets import actors
        record = ast.literal_eval(profile.decode('ascii'))
        for name in actors.KEYS:
            require(re.fullmatch('[a-z0-9_]+', name), 'invalid actor key')
            builder = Builder(store)
            actors.build(store, builder, name, {**record['data'], **record})
            print(json.dumps(builder.finish(name)), flush=True)
        print(json.dumps(actors.prepare_animation(store, Builder, APP/'data')), flush=True)
        output(APP/'data/actors.txt', ('\n'.join(actors.KEYS)+'\n').encode('ascii'))
    if what in ('all', 'artwork'):
        from assets import artwork
        print(json.dumps(artwork.prepare(store, APP/'data')), flush=True)
    if what in ('all', 'sounds'):
        from assets import sounds
        print(json.dumps(sounds.prepare(store, APP/'data')), flush=True)
    print(json.dumps(dict(resources_read=len(store.used), tree=skyrace.TREE)))


def scripts():
    report = json.loads(pinned(VERIFIED/'report.json', REPORT))
    modules = {}
    for item in report['rows']:
        path = item['module']
        if not path.startswith(('entities/client/', 'entities/common/')):
            continue
        name = path.split('/', 2)[2].replace('/', '.').removesuffix('.__init__')
        if name in GAME:
            require(name not in modules, 'ambiguous import: '+name)
            modules[name] = pinned(VERIFIED/'sources'/(path+'.py.txt'), item['source_sha256'])
    require(set(modules) == set(GAME), 'missing recovered sources: '+repr(set(GAME)-modules.keys()))
    for name in ('bootstrap', 'compat', 'actors', 'racing', 'profile', 'pilots', 'wardrobe', 'town', 'track', 'social'):
        modules[name] = (HERE/'bridge'/(name+'.py')).read_bytes()
    modules['actor_check'] = (REPO/'tests/client/actor_check.py').read_bytes()
    data = bytearray()
    index = []
    for name, source in sorted(modules.items()):
        require(source.isascii() and b'\0' not in source, 'non-ASCII source: '+name)
        text = source.replace(b'\r\n', b'\n').replace(b'\r', b'\n')
        index.append(f'    {{"{name}", {len(data)}}},\n')
        data += text if text.endswith(b'\n') else text+b'\n'
        data.append(0)
    config = AssetStore().section('scripts_config.xml')
    require(config.get('player/entityType') == 'Avatar', 'unconfirmed player role')
    start = [float(x) for x in config.get('player/startDirection').split()]
    require(len(start) == 3 and all(map(math.isfinite, start)), 'invalid start direction')
    header = 'static constexpr double initialDirection[] = {'+', '.join(map(repr, start))+'};\n'
    header += 'static const char sources[] = {\n'
    header += ''.join(','.join(map(str, data[i:i+48]))+',\n' for i in range(0, len(data), 48))
    header += '};\nstatic const Source scripts[] = {\n'+''.join(index)+'};\n'
    output(BUILD/'generated/scripts.inc', header.encode('ascii'))
    print(f'{len(GAME)} verified offline modules, {len(modules)-len(GAME)} adapters, {len(data)} source bytes')


def runtime():
    home = REPO/'runtime/win32'
    for lib, pin in DLLS.items():
        output(APP/lib, pinned(home/lib, pin))


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('stage', choices=('runtime', 'scripts', 'actors', 'sounds', 'artwork', 'all', *SPACES))
    stage = cli.parse_args().stage
    if stage in ('all', 'runtime'):
        runtime()
    if stage in ('all', 'scripts'):
        scripts()
    if stage not in ('runtime', 'scripts'):
        resources(stage)
