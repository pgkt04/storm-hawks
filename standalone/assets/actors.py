"""Prepare local actor packets from the shipped model, animation and dye resources."""
from functools import lru_cache
from hashlib import sha256
import json
import math
from pathlib import Path, PurePosixPath
import re
import struct
import warnings

from . import mesh
from .terrain import decode_dds, rgba_dds


# The locomotion clip is a 20-frame cycle with four metres of master motion.
_RUN = {'avatar_run': 0, **{f'avatar_run_{i}': i * 2 for i in range(1, 10)}}
KEYS = ('avatar', 'bike', 'plane', 'vendor', 'console', 'boost', 'crystal',
        'vendor_human', 'boost_air', 'boost_2', 'crystal_air', 'crystal_holder', *_RUN)
_SKIMMER = 'vehicles/Air Skimmer III Standard/models/skim_as3-standard_rig.model'
_WALLOP = 'characters/wallop/male/models/body/char_wallop_m_body.model'
_CONSOLE = 'environments/shared/props/machines/lists.model'
_CRYSTAL = 'environments/shared/props/Crystals/bluecrystal.model'
_POWER = 'environments/shared/tracks/power ups/'
_BOOST = {'boost': 'groundboost', 'boost_air': 'airbooster', 'boost_2': 'groundboost002'}


class _Reader:
    def __init__(self, data):
        self.data = data
        self.pos = 0

    def take(self, size):
        start = self.pos
        if size < 0 or size > len(self.data) - start:
            raise ValueError('truncated animation data')
        self.pos += size
        return self.data[start:self.pos]

    def uint(self):
        return struct.unpack('<I', self.take(4))[0]

    def name(self):
        size = self.uint()
        if not 0 < size <= 1024:
            raise ValueError('invalid animation name size')
        return bytes(self.take(size)).decode('utf-8')


def _clip(data, resource):
    """ANCA has a trailing directory, padded file extents and unpadded clip headers."""
    data = memoryview(data)
    if not 4 <= len(data) <= 64 << 20:
        raise ValueError('invalid animation cache size')
    end = len(data) - 4
    directory = end - struct.unpack_from('<I', data, end)[0]
    if not 0 <= directory < end or end - directory > 1 << 20:
        raise ValueError('invalid animation directory')
    table = _Reader(data[directory:end])
    offset = 0
    match = None
    while table.pos < len(table.data):
        length, header = struct.unpack('<II', table.take(8))
        table.take(12)  # version and source timestamp
        name = table.name().replace('\\', '/').casefold()
        table.take(-table.pos & 3)
        if not length & 0x80000000:
            raise ValueError('unsupported animation directory entry')
        length &= 0x7fffffff
        if not 0 < header <= length <= directory - offset:
            raise ValueError('animation extent outside cache')
        if name == resource.casefold():
            if match is not None:
                raise ValueError(f'duplicate animation {name}')
            match = data[offset:offset+header], data[offset+header:offset+length]
        offset += (length + 3) & ~3
    if offset != directory:
        raise ValueError('animation cache extent mismatch')
    if match is None:
        raise ValueError(f'missing animation {resource}')
    return match


def _matrix(values):
    """Scale, translation, XYZW quaternion -> local row basis and origin."""
    a,b,c, tx,ty,tz, x,y,z,w = values
    norm = x*x + y*y + z*z + w*w
    if not all(map(math.isfinite, values)) or norm < 1e-12:
        raise ValueError('invalid joint transform')
    k = 2 / norm
    return (a*(1-k*(y*y+z*z)), a*k*(x*y+z*w), a*k*(x*z-y*w),
            b*k*(x*y-z*w), b*(1-k*(x*x+z*z)), b*k*(y*z+x*w),
            c*k*(x*z+y*w), c*k*(y*z-x*w), c*(1-k*(x*x+y*y)), tx,ty,tz)


def _keyed(reader, frame):
    reader.take(12)  # per-curve tolerances
    values = []
    for width in (3, 3, 4):
        count = reader.uint()
        stride = (width + 1) * 4
        keys = reader.take(count * stride)
        if frame >= count or struct.unpack_from('<f', keys, frame * stride)[0] != frame:
            raise ValueError('missing integer master key')
        values.extend(struct.unpack_from('<3f' if width == 3 else '<4f', keys, frame*stride + 4))
    for _ in range(3):
        reader.take(reader.uint() * 4)  # time lookup tables
    return values


def _sample(packet, defaults, frame):
    # A channel contains three four-byte descriptors. Each points into a byte
    # span table and a float array, both relative to the end of the descriptors.
    # A span with bit 7 set reuses the clip's initial value without consuming data.
    if len(packet) < 12:
        raise ValueError('short animation channel')
    values = list(defaults)
    curve_base = 12 + packet[3] * 4
    for i, (start, width) in enumerate(((0, 3), (3, 3), (6, 4))):
        spans = 12 + (packet[4*i+2] & 127)
        pos = 12 + packet[4*i+3] * 4
        end = len(packet) if i == 2 else 12 + packet[4*i+7] * 4
        if not spans < curve_base <= pos <= end <= len(packet):
            raise ValueError('invalid animation curve offsets')
        time = 0
        while spans < curve_base:
            marker = packet[spans]
            duration = marker & 127
            if not duration or (not marker & 128 and pos + width*4 > end):
                raise ValueError('invalid animation span')
            if time == frame:
                if not marker & 128:
                    values[start:start+width] = struct.unpack_from('<3f' if width == 3 else '<4f', packet, pos)
                break
            if not marker & 128:
                pos += width * 4
            time += duration
            spans += 1
        else:
            raise ValueError('missing streamed frame key')
    return values


def _channels(header, stream, frame, in_place):
    reader = _Reader(header)
    duration = struct.unpack('<f', reader.take(4))[0]
    if not 0 <= frame <= duration <= 65536:
        raise ValueError('frame outside animation')
    reader.name()
    reader.name()
    count = reader.uint()
    if not 0 < count <= 2048:
        raise ValueError('invalid animation channel count')
    transforms = {}
    streamed = []
    for _ in range(count):
        kind, name = reader.uint(), reader.name()
        if name in transforms:
            raise ValueError(f'duplicate channel {name}')
        if kind == 4:
            # The full-rate master track advances the entity. Actual movement
            # already comes from physics, so leave it at the origin for gait poses.
            values = _keyed(reader, 0 if in_place else frame)
        elif kind == 5:
            values = struct.unpack('<10f', reader.take(40))
            streamed.append(name)
        else:
            raise ValueError(f'unknown animation channel type {kind}')
        transforms[name] = values

    # The header ends in the byte size of each 16-frame block. Only unpack the
    # selected block; its prefix gives the packet sizes in words, in channel order.
    blocks = _Reader(stream)
    selected = None
    for block in range(math.ceil(duration / 16)):
        payload = blocks.take(reader.uint())
        if block == frame // 16:
            selected = payload
    if selected is None or reader.pos != len(header) or blocks.pos != len(stream):
        raise ValueError('animation block count or length mismatch')
    block = _Reader(selected)
    sizes = block.take((len(streamed) + 3) & ~3)
    for i, name in enumerate(streamed):
        if sizes[i]:
            packet = block.take(4 * sizes[i])
            transforms[name] = _sample(packet, transforms[name], frame % 16)
    if block.pos != len(selected):
        raise ValueError('animation packet length mismatch')
    return {name: _matrix(v) for name, v in transforms.items()}


def _pose(store, model, action, sample=0):
    doc = store.section(model)
    act = next((a for a in doc.all('action') if a.get('name') == action), None)
    if act is None:
        raise ValueError(f'{model}: absent action {action}')
    animation = next((a for a in doc.all('animation') if a.get('name') == act.get('animation')), None)
    if animation is None:
        raise ValueError(f'{model}: absent animation for {action}')
    resource = animation.get('nodes') + '.animation'
    frame = int(animation.get('firstFrame', '0')) + sample
    try:
        header, stream = _clip(store.read(model.removesuffix('.model') + '.anca'), resource)
        return _channels(header, stream, frame, act.get('isMovement') == 'true')
    except ValueError as exc:
        raise ValueError(f'{resource} frame {frame}: {exc}') from exc


# Character-creation colour stops, in sRGB, from the local palette data.
_PALETTES = {
    'eyeColour': (0xff0000, 0xff00ff, 0x0000ff, 0x00ffff, 0x00ff00, 0xffff00, 0xff0000),
    'skinColour': (0xead5b0, 0x9e664e, 0xbdaa5e, 0xead5b0),
    'hairColour1': (0xf4b55e, 0x943f1b, 0x111111, 0xdf0000, 0xffa700, 0x0aaf3c,
                    0x0091bb, 0x283693, 0x792695, 0xdf0000),
    'hairColour2': (0xf9cd73, 0xac562d, 0x3f3f5b, 0xfc280a, 0xffee1a, 0x37d51c,
                    0x1bd1d1, 0x1b60d1, 0xc138ef, 0xdf0000),
    'clothesColour1': (0x85533a, 0x857538, 0xebf9fa, 0x626262, 0xc64a4a, 0xc6c64a,
                       0x4ac64a, 0x4ac6c6, 0x4a4ac6, 0xc64ac6, 0xc64a4a),
    'clothesColour2': (0x6b2c2c, 0x6b492a, 0xb6e3e8, 0x282828, 0x841717, 0x838316,
                       0x168316, 0x168383, 0x272772, 0x831683, 0x841717),
}


def _setting(profile, key, default, maximum):
    value = profile.get(key, default)
    if type(value) is not int or not 0 <= value <= maximum:
        raise ValueError(f'invalid character setting {key}')
    return value


def _colours(profile):
    result = {}
    for field, stops in _PALETTES.items():
        index, fraction = divmod(_setting(profile, field, 128, 255) * (len(stops)-1), 256)
        left, right = stops[index], stops[index+1]
        name = field.replace('clothesColour', 'clothesColour0')
        result[name] = tuple((((left >> shift & 255) * (256-fraction) +
                               (right >> shift & 255) * fraction + 128) >> 8) for shift in (16, 8, 0))
    return result


@lru_cache(maxsize=8)
def _paint(diffuse, mask, dyes):
    # Actor variants share the same painted textures. Cache by source bytes,
    # not by filenames, so switching a local resource pack cannot reuse stale art.
    width, height, base = decode_dds(diffuse)
    mw, mh, weights = decode_dds(mask)
    pixels = bytearray(base)
    red, green, blue = dyes
    # Some gloves have 512-square cloth shading and only a 256-square mask.
    columns = [4 * (x * mw // width) for x in range(width)]
    i = 0
    for y in range(height):
        row = 4 * (y * mh // height) * mw
        for col in columns:
            j = row + col
            r,g,b = weights[j], weights[j+1], weights[j+2]
            # Black regions keep the unmodified details. Normalize overlapping
            # weights at compressed edges rather than brightening the seam.
            total = r + g + b
            background = max(0, 255-total) * 255
            scale = max(255, total) * 255
            for channel in range(3):
                tint = background + r*red[channel] + g*green[channel] + b*blue[channel]
                pixels[i+channel] = (base[i+channel]*tint + scale//2) // scale
            pixels[i+3] = 255  # the colourise shaders use opaque diffuse, not DXT3 alpha
            i += 4
    data = rgba_dds(width, height, bytes(pixels))
    return 'generated/actors/' + sha256(data).hexdigest() + '.dds', data


def material_override(store, builder, profile_colors=None):
    """Resolve masked actor materials, including the placed NPCs' authored tints."""
    def texture(material, diffuse):
        props = {p.value: p for p in material.all('property')}
        if 'maskMap' not in props:
            return diffuse
        mask = props['maskMap'].get('Texture').replace('\\', '/')
        if not mask or not diffuse:
            raise ValueError('incomplete colourised material')
        mask = str(PurePosixPath(mask).with_suffix('.dds')).casefold()
        shader = material.get('fx').casefold()
        if shader.endswith('_body.fx'):
            fields = ('skinColour', 'clothesColour01', 'clothesColour02')
        elif shader.endswith('_head.fx'):
            # The two green arches on the face atlas are brows; blue covers the irises.
            fields = ('skinColour', 'hairColour1', 'eyeColour')
        else:
            fields = ('skinColour', 'hairColour1', 'hairColour2')
        dyes = []
        for name in fields:
            if profile_colors is not None and name in profile_colors:
                dyes.append(profile_colors[name])
            elif name in props:
                vector = tuple(map(float, props[name].get('Vector4').split()))
                if len(vector) != 4 or not all(map(math.isfinite, vector)):
                    raise ValueError(f'invalid material colour {name}')
                dyes.append(tuple(round(255 * max(0., min(v, 1.))) for v in vector[:3]))
            else:
                dyes.append((255, 255, 255))  # unused mask channel
        key, data = _paint(store.read(diffuse), store.read(mask), tuple(dyes))
        builder.texture(key, data)
        return key
    return texture


def _anchors(store, model, pose=None):
    doc = store.section(model)
    visual = doc.get('nodefullVisual') or doc.get('nodelessVisual')
    return mesh.node_worlds(store.section(visual + '.visual'), pose)


def _align(child, parent):
    """Map child hardpoint to the posed parent hardpoint, not to its origin."""
    a,b,c, d,e,f, g,h,i, x,y,z = child
    inverse = (e*i-f*h, c*h-b*i, b*f-c*e, f*g-d*i, a*i-c*g, c*d-a*f,
               d*h-e*g, b*g-a*h, a*e-b*d)
    det = a*inverse[0] + b*inverse[3] + c*inverse[6]
    if not math.isfinite(det) or abs(det) < 1e-12:
        raise ValueError('singular attachment point')
    basis = tuple(v / det for v in inverse)
    offset = tuple(-x*basis[j] - y*basis[j+3] - z*basis[j+6] for j in range(3))
    return mesh.compose(basis + offset, parent)


def _place(builder, groups, transform):
    for index, local in groups:
        builder.place(index, mesh.compose(local, transform))


def _vehicle(store, builder, key):
    pose = _pose(store, _SKIMMER, 'bike' if key == 'bike' else 'fly')
    anchors = _anchors(store, _SKIMMER, pose)
    _place(builder, mesh.load(store, builder, _SKIMMER, node_transforms=pose), mesh.IDENTITY)
    for jet in ('pipejet', 'thrustjet'):
        model = f'vehicles/vfx/vfx-skim-{jet}001.model'
        jet_pose = _pose(store, model, 'mediumspeed')
        nozzles = _anchors(store, model, jet_pose)
        groups = mesh.load(store, builder, model, node_transforms=jet_pose)
        for side in ('L', 'R'):
            name = f'HP_{jet}_{side}'
            _place(builder, groups, _align(nozzles[name], anchors[name]))
    return anchors['HP_base']


# Only a saved, equipped shirt needs catalogue data. The prep process never
# loads the items module: the selected record has only string keys, integer
# values, and flat hardpoint-to-metal objects, all representable as JSON.
_ITEMS = 'runs/sho-python252-913311e/verified/sources/entities/common/items.py.txt'
_ITEMS_SHA = 'f85e35bdbac7e57caf6be90ec84e021fb1f1cf075544f74f172d44f478013292'


def _shirt_record(text, prototype):
    table = text.partition('ITEM_MAP = {')[2].partition('\nCLOTHES_DESC =')[0]
    match = re.search(r'(?:^|,\s*)' + str(prototype) + r':\s*(\{[^{}]*(?:\{[^{}]*\}[^{}]*)*\})', table)
    if match is None:
        raise ValueError(f'no shirt description for item {prototype}')
    return json.loads(match[1].replace("'", '"'))


@lru_cache(maxsize=1)
def _shirt(prototype):
    if type(prototype) is not int or not 1 <= prototype <= 100:
        raise ValueError('invalid shirt prototype')
    with (Path(__file__).resolve().parents[2] / _ITEMS).open('rb') as file:
        data = file.read(32769)
    if len(data) > 32768 or sha256(data).hexdigest() != _ITEMS_SHA:
        raise ValueError('unverified wardrobe catalogue')
    return _shirt_record(data.decode('ascii'), prototype)


def _appearance(profile):
    equipped = profile.get('offline', {}).get('inventory_equipped', ())
    if not equipped:
        return profile, ()
    roots = [item for item in equipped if item['socketCode'] == 1 and item['inventoryLocation'] == 0]
    if len(roots) != 1:
        raise ValueError('expected one equipped shirt')
    root = roots[0]
    entry = _shirt(root['prototype_id'])
    trim = [(slot, part, tint) for slot in ('gloves', 'pants', 'shirt', 'shoes')
            for part, tint in entry.get(slot, {}).items()]
    return dict(profile, clothes=entry['clothes_setting'], clothesColour1=root['colour1'],
                clothesColour2=root['colour2']), trim


def _human(store, builder, key, profile):
    npc = key == 'vendor_human'
    gender = 'male' if npc or _setting(profile, 'gender', 1, 1) else 'female'
    hair = 1 if npc else _setting(profile, 'hair', 0, 2)
    mounted = key in ('bike', 'plane')
    action = 'onbike_idle001' if mounted else 'sprint001' if key in _RUN else 'idle001'

    def model(folder, part):
        return f'characters/human/{gender}/models/{folder}/char_human_{gender[0]}_{part}.model'

    body = model('body', 'body')
    pose = _pose(store, body, action, _RUN.get(key, 0))
    anchors = _anchors(store, body, pose)
    origin = _align(anchors['HP_base'], _vehicle(store, builder, key)) if mounted else mesh.IDENTITY
    dyes = {}
    paint = None
    trim = ()
    if not npc:
        profile, trim = _appearance(profile)
        outfit = _setting(profile, 'clothes', 0, 2) + 1
        if gender == 'male':
            dyes['bodytext_skinned'] = f'outfit{outfit:03d}'
        else:
            dyes = {piece: f'{piece} {outfit:03d}' for piece in ('shirt', 'pants', 'gloves', 'boots')}
        dyes.update(headtext_skinned='Normal', hair_texture='custom')
        paint = material_override(store, builder, _colours(profile))
    for part in (body, model('body', 'head')):
        groups = mesh.load(store, builder, part, dyes=dyes, node_transforms=pose, texture_override=paint)
        _place(builder, groups, origin)

    def attach(part, hardpoint, tints, override=None):
        local = _align(_anchors(store, part)[hardpoint], anchors[hardpoint])
        groups = mesh.load(store, builder, part, dyes=tints, texture_override=override)
        _place(builder, groups, mesh.compose(local, origin))

    if hair:
        attach(model('hair', f'hair{hair:03d}'), 'HP_head', dyes, paint)
    for slot, location, tint in trim:
        part = model('armour', 'armr001_' + location)
        # The female set has fewer authored pieces than the shared catalogue.
        if not store.exists(part):
            warnings.warn(f'armour part not supplied: {part}', RuntimeWarning, stacklevel=2)
            continue
        attach(part, 'HP_' + location, {slot: tint})


def build(store, builder, key: str, profile: dict) -> None:
    """Append one actor in local metres. Entity/world placement belongs to the host."""
    if key in ('avatar', 'bike', 'plane', 'vendor_human') or key in _RUN:
        _human(store, builder, key, profile)
        return
    if key in ('boost', 'boost_2'):
        builder.model(_POWER + _BOOST[key] + '.model', mesh.IDENTITY)
        return
    if key == 'vendor':
        model, action = _WALLOP, 'anim_wallop_m_idleaction001'
    elif key == 'console':
        model, action = _CONSOLE, 'cycle_flippers'
    elif key == 'boost_air':
        model, action = _POWER + _BOOST[key] + '.model', 'idle'
    elif key == 'crystal':
        model, action = _CRYSTAL, 'crystal_rotate'
    elif key in ('crystal_air', 'crystal_holder'):
        model, action = _POWER + 'crystalholder_air.model', 'idle'
    else:
        raise ValueError(f'unknown actor {key!r}')
    pose = _pose(store, model, action)
    _place(builder, mesh.load(store, builder, model, node_transforms=pose), mesh.IDENTITY)
    if key == 'crystal_air':
        builder.model(_CRYSTAL, _anchors(store, model, pose)['HP_crystal'])
