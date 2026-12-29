"""Stage each space's authored sun, sky, lamps, baked light and placed effects."""

import math
from pathlib import Path
import struct
import sys
from tempfile import NamedTemporaryFile
from zlib import crc32

from . import mesh
from .world import _transform

MAGIC = b'SKYLIT01'
UNLIT, GROUND = 1, 2
UNBAKED = 0xffffffff  # names a bake that was not shipped: use the static lamps
STATIC, DYNAMIC, PULSE, SPOT = 1, 2, 4, 8
# The dome's MULTIPLYADD stage; resources.xml names the material that binds this map.
_MIE = 'system/maps/mie_gradient.dds'
_PULSE = 'system/data/pulse_light.xml'
_SUN_FLARE = 'environments/fx/sun.xml'


def _numbers(text, count, source):
    values = tuple(map(float, text.split()))
    if len(values) != count or not all(math.isfinite(v) and abs(v) < 1e7 for v in values):
        raise ValueError(f'{source}: expected {count} finite numbers, got {text!r}')
    return values


def _number(node, name, source):
    return _numbers(node.get(name), 1, f'{source}/{name}')[0]


def _point(p, m):
    x, y, z = mesh._vec(m, *p)
    return x+m[9], y+m[10], z+m[11]


def _unit(v, source):
    length = math.hypot(*v)
    if not length:
        raise ValueError(f'{source}: zero direction')
    return tuple(x/length for x in v)


def key_colour(keys, time):
    """Interpolate a 24 hour colour track, which wraps at midnight."""
    keys = sorted(keys)
    if not keys or not 0 <= keys[0][0] <= keys[-1][0] <= 24:
        raise ValueError('invalid day colour keys')
    after = next((k for k in keys if k[0] > time), (keys[0][0]+24, keys[0][1]))
    before = next((k for k in reversed(keys) if k[0] <= time), (keys[-1][0]-24, keys[-1][1]))
    t = (time-before[0])/(after[0]-before[0])
    return tuple((a+(b-a)*t)/255 for a, b in zip(before[1], after[1]))


def sun_direction(time, angle):
    """Direction to the sun. It crosses from +X at 6:00 to -X at 18:00, `angle` degrees high at noon."""
    hour = (time-12)*math.pi/12
    tilt = math.radians(angle)
    return -math.sin(hour), math.cos(hour)*math.sin(tilt), math.cos(hour)*math.cos(tilt)


def _pixels(store, key):
    data = store.read(key)
    if data[:4] != b'DDS ' or struct.unpack_from('<I', data, 88)[0] != 32 or data[84:88] != b'\0'*4 \
            or struct.unpack_from('<4I', data, 92) != (0xff0000, 0xff00, 0xff, 0xff000000):
        raise ValueError(f'{key}: expected a BGRA8 image')
    height, width = struct.unpack_from('<2I', data, 12)
    if len(data) < 128+width*height*4:
        raise ValueError(f'{key}: truncated image')

    def at(x, y):
        x, y = x*width-.5, min(max(y*height-.5, 0), height-1)
        x0, y0 = math.floor(x), int(y)
        fx, fy = x-x0, y-y0
        y1 = min(y0+1, height-1)
        out = []
        for channel in (2, 1, 0, 3):
            a, b, c, d = (data[128+4*(row*width+col % width)+channel]
                          for row, col in ((y0, x0), (y0, x0+1), (y1, x0), (y1, x0+1)))
            out.append(((a*(1-fx)+b*fx)*(1-fy)+(c*(1-fx)+d*fx)*fy)/255)
        return out
    return at


def _environment(store, space):
    source = f'spaces/{space}/space.settings'
    settings = store.section(source)
    key = settings.get('timeOfDay')
    if key != settings.get('skyGradientDome'):
        raise ValueError(f'{source}: separate day and sky files are not supported')
    sky = store.section(key)
    day = sky.find('day_night_cycle')
    if day is None or _number(day, 'hourlength', key):
        raise ValueError(f'{key}: only a held time of day is supported')
    time = _number(day, 'starttime', key)

    def colour(name):
        return key_colour([(_number(k, 'time', key), _numbers(k.get('colour'), 3, key)) for k in day.all(name)], time)

    gradient = str(Path(sky.get('texture')).with_suffix('.dds')).replace('\\', '/')
    rayleigh, mie = _pixels(store, gradient), _pixels(store, _MIE)
    # The dome reads one column of the gradient, and the scattering map on its diagonal.
    ramp = [rayleigh(time/24, (i+.5)/256) for i in range(256)]
    if any(c[3] != 1 for c in ramp):
        raise ValueError(f'{gradient}: stars would show at {time}, but no star map is supplied')
    glow = [mie(min(t, 1-.5/32), t) for t in ((i+.5)/256 for i in range(256))]
    head = struct.pack('<3f3f3f6f', *sun_direction(time, _number(day, 'angle', key)), *colour('lightkey'),
                       *colour('ambientkey'), _number(settings, 'farPlane', source), _number(sky, 'mieAmount', key),
                       _number(sky, 'turbidityOffset', key), _number(sky, 'power', key),
                       _number(sky, 'sunHeightEffect', key), _number(sky, 'vertexHeightEffect', key))
    texels = bytes(round(v*255) for row in (ramp, glow) for c in row for v in c)
    pulse = store.section(_PULSE)
    frames = [_numbers(f.value, 2, _PULSE) for f in pulse.all('frame')]
    if not frames or frames != sorted(frames):
        raise ValueError(f'{_PULSE}: invalid frames')
    head += texels + struct.pack('<2fI', _number(pulse, 'timeScale', _PULSE), _number(pulse, 'duration', _PULSE),
                                 len(frames))
    return head + b''.join(struct.pack('<2f', *f) for f in frames)


def _lamp(node, parent, room, source):
    kind = node.name
    position = _point(_numbers(node.get('position'), 3, source), parent)
    level = _number(node, 'multiplier', source)/255
    colour = tuple(c*level for c in _numbers(node.get('colour'), 3, source))
    inner, outer = _number(node, 'innerRadius', source), _number(node, 'outerRadius', source)
    if not 0 <= inner <= outer or not outer:
        raise ValueError(f'{source}: invalid lamp radii')
    flags = 0
    if kind == 'pulseLight':
        flags = DYNAMIC | PULSE
    else:
        for name, bit in (('static', STATIC), ('dynamic', DYNAMIC)):
            if node.get(name) not in ('true', 'false'):
                raise ValueError(f'{source}: missing {name} flag')
            flags |= bit*(node.get(name) == 'true')
    direction, cone = (0., 0., 0.), 0.
    if kind == 'spotLight':
        flags |= SPOT
        direction = _unit(mesh._vec(parent, *_numbers(node.get('direction'), 3, source)), source)
        cone = _number(node, 'cosConeAngle', source)
        if not -1 <= cone < 1:
            raise ValueError(f'{source}: invalid cone')
    return struct.pack('<iI3f3f2f3ff', room, flags, *position, *colour, inner, outer, *direction, cone)


class _Textures:
    def __init__(self, store, root):
        self.store, self.root, self.index = store, root, {}

    def add(self, source):
        key = str(Path(source.replace('\\', '/').lower()).with_suffix('.dds')).replace('\\', '/')
        if key not in self.index:
            _publish(self.root/'textures'/key, self.store.read(key))
            self.index[key] = len(self.index)
        return self.index[key]


def _flares(store, textures, key, position, tint):
    """Corona sprites: (sun, position, depth, size, rgba, range, texture). Position is unused for the sun."""
    out = []

    def add(node):
        material = store.section(node.get('type').replace('materials/fx/', 'system/materials/fx_'))
        texture = next(p for p in material.all('property') if p.value == 'diffuseMap').get('Texture')
        colour = _numbers(node.get('rgba', '255 255 255 255'), 4, key)
        colour = tuple(c*t/255/255 for c, t in zip(colour, (*tint, 255.)))
        out.append(struct.pack('<I3f2f4ffI', position is None, *(position or (0., 0., 0.)),
                               float(node.get('depth', '1')), _number(node, 'size', key), *colour,
                               float(node.get('maxDistance', '0')), textures.add(texture)))
        for child in node.all('secondaries/Flare'):
            add(child)
    for flare in store.section(key).all('Flare'):
        add(flare)
    return out


def _emitter(store, textures, key, transform):
    systems = store.section(key).children
    if len(systems) != 1:
        raise ValueError(f'{key}: expected one particle system')
    actions = systems[0].find('Actions')
    source, sink, tint, force, scaler = (actions.find(n) for n in ('Source', 'Sink', 'TintShader', 'Force', 'Scaler'))
    if source.get('timeTriggered_') != 'true':
        # Emits per metre travelled, and a placed source never travels.
        return None
    offset = source.find('pPositionSrc/PointVectorGenerator')
    speed = source.find('pVelocitySrc/SphereVectorGenerator')
    sprite = systems[0].find('Renderer/SpriteParticleRenderer')
    if None in (sink, tint, force, scaler, offset, speed, sprite) or sprite.get('materialFX_') != '2' or \
            _number(source, 'sleepPeriod_', key) > 0:
        raise ValueError(f'{key}: unsupported particle system')
    tints = [(_number(t, 'time', key), *_numbers(t.get('color'), 4, key)) for t in tint.all('tints_/Tint')]
    head = struct.pack('<12f', *transform)
    head += struct.pack('<3f3f2f3f', *_numbers(offset.get('position_'), 3, key), *_numbers(speed.get('centre_'), 3, key),
                        _number(speed, 'minRadius_', key), _number(speed, 'maxRadius_', key),
                        *_numbers(force.get('vector_'), 3, key))
    head += struct.pack('<9f2I', _number(source, 'rate_', key), _number(sink, 'maximumAge_', key),
                        _number(source, 'minimumSize_', key), _number(source, 'maximumSize_', key),
                        _number(scaler, 'rate_', key), _number(scaler, 'size_', key),
                        *_numbers(source.get('randomInitialRotation_'), 2, key), _number(sprite, 'frameRate_', key),
                        int(sprite.get('frameCount_')), textures.add(sprite.get('textureName_')))
    return head + struct.pack('<I', len(tints)) + b''.join(struct.pack('<5f', *t) for t in tints)


def _light_fields(store, material):
    """Self illumination and whether lighting is off, merged like mesh._material merges a material."""
    props = {}
    if material.get('mfm') and store.exists(material.get('mfm')):
        props.update((p.value, p) for p in store.section(material.get('mfm')).all('property'))
    props.update((p.value, p) for p in material.all('property'))
    value = {name: props[name].children[0].value for name in ('selfIllumination', 'lightEnable')
             if name in props and props[name].children}
    return min(max(float(value.get('selfIllumination', 0)), 0), 1), value.get('lightEnable') == 'false'


def _parts(store, key, dyes):
    """Vertex count, stream offset, light fields and transform of each part mesh.load produces."""
    model, visual_key = mesh.resolve(store, key)
    selected = {} if model is None else mesh._dyes(model, dyes)
    visual = store.section(visual_key)
    worlds = mesh.node_worlds(visual)
    chunks = mesh.primitives(store, visual_key)
    collision = mesh._collision(chunks)
    out, streams = [], set()
    for names, layout, vertices, _, material, (stream, first) in mesh.groups(visual, chunks, worlds):
        material = selected.get(material.get('identifier').casefold(), material)
        streams.add(stream)
        transform = worlds[names[0]] if names and layout is not mesh._SKIN else mesh.IDENTITY
        out.append((len(vertices)//layout.size, first, *_light_fields(store, material), transform))
    if collision is not None and collision[1]:
        out.append((len(collision[0]), None, 0, False, mesh.IDENTITY))
    return out, len(streams) == 1


def _scene(path):
    data = path.read_bytes()
    magic, meshes, instances = struct.unpack_from('<8sII', data)
    if magic != b'SKYSCN01':
        raise ValueError(f'{path}: not a staged scene')
    pos, table = 16, []
    for _ in range(meshes):
        size, = struct.unpack_from('<I', data, pos)
        texture = data[pos+4:pos+4+size]
        _, _, vertices, indices = struct.unpack_from('<4I', data, pos+4+size)
        pos += 20+size
        # Enough to recognise a mesh again after the map kit has renumbered it.
        table.append((crc32(data[pos:pos+32*min(vertices, 64)], crc32(texture)), vertices, indices))
        pos += vertices*32+indices*4
    if len(data) != pos+instances*52:
        raise ValueError(f'{path}: truncated scene')
    return table, [(struct.unpack_from('<I', data, p)[0], data[p+4:p+52]) for p in range(pos, len(data), 52)]


def _bakes(store, key, chunk):
    if not any(m.find('lighting') for m in chunk.all('model')):
        return {}
    data = mesh._directory(store.read(key.removesuffix('.chunk')+'.cdata'))
    if 'lighting' not in data:
        return {}
    out = {}
    for name, stream in mesh._directory(data['lighting']).items():
        parts = mesh._directory(stream)
        if len(parts) != 1 or bytes(next(iter(parts.values()))[:4]) != b'lgh\0':
            raise ValueError(f'{key}: unknown baked light layout in {name}')
        out[name] = bytes(next(iter(parts.values()))[4:])
    return out


def _publish(path, data):
    path.parent.mkdir(parents=True, exist_ok=True)
    # Stage beside the target: a private temp directory's ACL would survive the
    # rename and deny the AppContainer.
    stream = NamedTemporaryFile(dir=path.parent, delete=False)
    staged = Path(stream.name)
    try:
        with stream:
            stream.write(data)
        staged.replace(path)
    finally:
        staged.unlink(missing_ok=True)


def prepare(store, root, space: str) -> dict:
    """Write <root>/<space>.light for the scene already staged there."""
    root = Path(root)
    meshes, instances = _scene(root/(space+'.scene'))
    textures = _Textures(store, root)
    prefix = 'spaces/'+space
    chunks = [(k, store.section(k)) for k in store.keys(prefix) if k.endswith('.chunk')]
    rooms = {k.rsplit('/', 1)[-1][:-6]: i for i, (k, _) in
             enumerate(e for e in chunks if e[0].endswith('i.chunk'))}
    glow = [None]*len(meshes)
    lamps, flares, emitters, placements, walls = [], [], [], [], []
    bake = bytearray()
    known, models, inert, cursor = {}, 0, 0, 0
    for key, chunk in chunks:
        parent = _transform(chunk, key)
        room = rooms.get(key.rsplit('/', 1)[-1][:-6], -1)
        baked = _bakes(store, key, chunk)
        for model in chunk.all('model'):
            world = mesh.compose(_transform(model, key), parent)
            dyes = tuple(sorted((d.get('name'), d.get('tint')) for d in model.all('dye')))
            for resource in model.all('resource'):
                resource = resource.value.replace('\\', '/')
                models += 1
                if (resource.lower(), dyes) not in known:
                    known[resource.lower(), dyes] = _parts(store, resource, dict(dyes))
                parts, single = known[resource.lower(), dyes]
                named = model.find('lighting') is not None
                colours = baked.get(model.get('lighting').rsplit('/', 1)[-1], b'')
                if colours:
                    total = max(first+count for count, first, *_ in parts if first is not None)
                    if not single or len(colours) != total*4:
                        raise ValueError(f'{key}: baked light of {resource} has {len(colours)//4} colours, not {total}')
                for count, first, self_light, unlit, transform in parts:
                    if cursor >= len(instances):
                        raise ValueError(f'{space}: the staged scene lacks {resource}')
                    index, matrix = instances[cursor]
                    cursor += 1
                    if meshes[index][1] != count or matrix != struct.pack('<12f', *mesh.compose(transform, world)):
                        raise ValueError(f'{space}: the staged scene does not match {resource} in {key}')
                    glow[index] = self_light, UNLIT*unlit
                    if first is None:  # the unseen collision shell
                        continue
                    start = UNBAKED*named
                    if colours:
                        start = len(bake)//4+1
                        bake += colours[first*4:(first+count)*4]
                    placements.append((index, matrix, struct.pack('<IiI', index, room, start)+matrix))
        for kind in ('omniLight', 'pulseLight', 'spotLight'):
            lamps.extend(_lamp(n, parent, room, f'{key} {kind}') for n in chunk.all(kind))
        for node in chunk.all('flare'):
            flares += _flares(store, textures, node.get('resource'), _point(_numbers(node.get('position'), 3, key), parent),
                              _numbers(node.get('colour', '255 255 255'), 3, key))
        for node in chunk.all('particles'):
            packed = _emitter(store, textures, node.get('resource'), mesh.compose(_transform(node, key), parent))
            if packed is None:
                inert += 1
            else:
                emitters.append(packed)
        if room >= 0:
            sides, near = [], []
            for side in chunk.all('boundary'):
                normal = _numbers(side.get('normal'), 3, key)
                distance = _number(side, 'd', key)
                world = _unit(mesh._vec(parent, *normal), key)
                at = _point([n*distance for n in normal], parent)
                doors = [p.get('chunk').lower() for p in side.all('portal')]
                near += [rooms[d] for d in doors if d in rooms]
                sides.append(struct.pack('<4fI', *world, sum(a*b for a, b in zip(world, at)),
                                         any(d.endswith('o') and d not in rooms for d in doors)))
            walls.append(struct.pack('<I', len(sides))+b''.join(sides) +
                         struct.pack(f'<I{len(set(near))}I', len(set(near)), *sorted(set(near))))
    placed_ground = len(instances)-cursor
    for index, matrix in instances[cursor:]:
        glow[index] = 0, GROUND
        placements.append((index, matrix, struct.pack('<IiI', index, -1, 0)+matrix))
    placements.sort(key=lambda p: (p[0], struct.unpack_from('<f', p[1], 36)[0]))
    flares += _flares(store, textures, _SUN_FLARE, None, (255, 255, 255))
    # D3DCOLOR to R8G8B8A8: typed buffers have no guaranteed BGRA format.
    bake[0::4], bake[2::4] = bake[2::4], bake[0::4]

    table = [struct.pack('<3IfI', *m, *(g or (0, 0))) for m, g in zip(meshes, glow)]
    names = [struct.pack('<I', len(k))+k.encode('ascii') for k in textures.index]
    data = b''.join((MAGIC, _environment(store, space),
                     *(struct.pack('<I', len(rows))+b''.join(rows) for rows in
                       (walls, lamps, table, [p[2] for p in placements], names, flares, emitters)),
                     struct.pack('<I', len(bake)//4), bytes(bake)))
    if sys.byteorder != 'little' or len(data) > 16 << 20:
        raise ValueError(f'{space}: cannot stage lighting')
    _publish(root/(space+'.light'), data)
    return dict(light=space, rooms=len(walls), lamps=len(lamps), models=models, ground=placed_ground,
                baked=sum(p[2][8:12] not in (b'\0'*4, b'\xff'*4) for p in placements),
                unbaked=sum(p[2][8:12] == b'\xff'*4 for p in placements), vertices=len(bake)//4,
                flares=len(flares), emitters=len(emitters), still_emitters=inert, bytes=len(data))
