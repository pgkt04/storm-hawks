"""Prepare local actor packets from the shipped model, animation and dye resources."""
import ast
from functools import lru_cache
from hashlib import sha256
import math
from pathlib import Path, PurePosixPath
import warnings

from . import animation, mesh
from .terrain import decode_dds, rgba_dds


# Families without joints stay ordinary static scenes. Every other actor lives in actors.anim.
_POWER = 'environments/shared/tracks/power ups/'
_STATIC = {'boost': 'groundboost', 'boost_2': 'groundboost002'}
KEYS = tuple(_STATIC)
_CRYSTAL = 'environments/shared/props/Crystals/bluecrystal.model'
_RIGS = {
    'skimmer': 'vehicles/Air Skimmer III Standard/models/skim_as3-standard_rig.model',
    'pipejet': 'vehicles/vfx/vfx-skim-pipejet001.model',
    'thrustjet': 'vehicles/vfx/vfx-skim-thrustjet001.model',
    'vendor': 'characters/wallop/male/models/body/char_wallop_m_body.model',
    'console': 'environments/shared/props/machines/lists.model',
    'crystal': _CRYSTAL,
    'crystal_holder': _POWER + 'crystalholder_air.model',
    'boost_air': _POWER + 'airbooster.model',
    'fx_crystal': 'vfx/vfx-crystalpickup.model',
    'fx_boost': 'vfx/vfx-groundboost-posts.model',
    'fx_boost_air': _POWER + 'vfx-airbooster.model',
    'fx_boost_2': _POWER + 'vfx-groundboost002.model',
}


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


def _channel(stops, value):
    index, fraction = divmod(value * (len(stops)-1), 256)
    left, right = stops[index], stops[index+1]
    return tuple((((left >> shift & 255) * (256-fraction) +
                   (right >> shift & 255) * fraction + 128) >> 8) for shift in (16, 8, 0))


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


def _mask_fields(material):
    """Red, green and blue mask channels of the colourise shaders."""
    shader = material.get('fx').casefold()
    if shader.endswith('_body.fx'):
        return 'skinColour', 'clothesColour01', 'clothesColour02'
    if shader.endswith('_head.fx'):
        # The two green arches on the face atlas are brows; blue covers the irises.
        return 'skinColour', 'hairColour1', 'eyeColour'
    return 'skinColour', 'hairColour1', 'hairColour2'


def _authored(material):
    """The tints a material itself declares for its mask channels, in sRGB."""
    props = {p.value: p for p in material.all('property')}
    dyes = []
    for name in _mask_fields(material):
        if name not in props:
            dyes.append((255, 255, 255))  # unused mask channel
            continue
        vector = tuple(map(float, props[name].get('Vector4').split()))
        if len(vector) != 4 or not all(map(math.isfinite, vector)):
            raise ValueError(f'invalid material colour {name}')
        dyes.append(tuple(round(255 * max(0., min(v, 1.))) for v in vector[:3]))
    return tuple(dyes)


def material_override(store, builder):
    """Bake masked materials of static scenes with their authored tints."""
    def texture(material, diffuse):
        props = {p.value: p for p in material.all('property')}
        if 'maskMap' not in props:
            return diffuse
        mask = props['maskMap'].get('Texture').replace('\\', '/')
        if not mask or not diffuse:
            raise ValueError('incomplete colourised material')
        mask = str(PurePosixPath(mask).with_suffix('.dds')).casefold()
        key, data = _paint(store.read(diffuse), store.read(mask), _authored(material))
        builder.texture(key, data)
        return key
    return texture


# Trim is authored on the shirts of the original item catalogue.
_ITEMS = 'runs/sho-python252-913311e/verified/sources/entities/common/items.py.txt'
_ITEMS_SHA = 'f85e35bdbac7e57caf6be90ec84e021fb1f1cf075544f74f172d44f478013292'


def _catalogue(text):
    """Item -> (body part, slot, tint) pieces. The table is a literal and is never executed."""
    table = text.partition('ITEM_MAP = ')[2].partition('\nCLOTHES_DESC =')[0]
    return {item: [(part, slot, tint) for slot in ('gloves', 'pants', 'shirt', 'shoes')
                   for part, tint in entry.get(slot, {}).items()]
            for item, entry in ast.literal_eval(table).items()}


def _items():
    with (Path(__file__).resolve().parents[2] / _ITEMS).open('rb') as file:
        data = file.read(32769)
    if len(data) > 32768 or sha256(data).hexdigest() != _ITEMS_SHA:
        raise ValueError('unverified wardrobe catalogue')
    return _catalogue(data.decode('ascii'))


def _live(material):
    """Mask channels the pilot recolours: an Appearance palette number, below any opaque colour."""
    fields = [name.replace('clothesColour0', 'clothesColour') for name in _mask_fields(material)]
    return tuple(list(_PALETTES).index(name) for name in fields)


def _fixed(material):
    return tuple(0xff000000 | r << 16 | g << 8 | b for r, g, b in _authored(material))


def _ground(rig, tracks, frames, rest):
    """Lower each jump frame onto its lower foot: physics already lifts the entity."""
    keys = {rig.index[name]: value for name, value in tracks.items() if name in rig.index}
    hips = list(tracks['JNT_ROOT'])
    feet = rig.index['HP_foot_L'], rig.index['HP_foot_R']
    for frame in range(frames):
        worlds = rig.worlds(keys, frame)
        lift = min(worlds[foot][10] for foot in feet) - rest
        parent = worlds[rig.nodes[rig.index['JNT_ROOT']][1]]
        drop = mesh._vec(animation._inverse(parent), 0, -lift, 0)
        key = hips[min(frame, len(hips)-1)]
        hips[frame] = (*key[:3], *(a+b for a, b in zip(key[3:6], drop)), *key[6:])
    return {**tracks, 'JNT_ROOT': hips}


def _retarget(source, target, clip, frames):
    """Carry a male clip onto the female joints, whose axes differ but whose rest stance agrees."""
    def rotations(rig, keys, frame=0):
        named = {rig.index[name]: value for name, value in keys.items() if name in rig.index}
        return {name: animation.decompose(world)[6:]
                for (name, *_), world in zip(rig.nodes, rig.worlds(named, frame))}

    def conjugate(q):
        return (-q[0], -q[1], -q[2], q[3])
    bind, rest = rotations(source, {}), rotations(target, {})
    stance, own = source.tracks('idle001')[2], target.tracks('idle001')[2]
    joints = {name for name, *_ in target.nodes if name in clip and name in own}
    stretch = own['JNT_ROOT'][0][4] / stance['JNT_ROOT'][0][4]
    result = {name: [] if name in joints else own[name][:1] for name in own}
    for frame in range(frames):
        moved = rotations(source, clip, frame)
        worlds = {}
        for name, parent, local in target.nodes:
            above = worlds[target.nodes[parent][0]] if parent >= 0 else (0, 0, 0, 1)
            if name in joints:
                offset = animation.qmul(rest[name], conjugate(bind[name]))
                worlds[name] = animation.qmul(offset, moved[name])
                position = own[name][0][3:6]
                if name == 'JNT_ROOT':
                    now = clip[name][min(frame, len(clip[name])-1)][3:6]
                    position = [p + stretch*(a-b) for p, a, b in zip(position, now, stance[name][0][3:6])]
                result[name].append((*own[name][0][:3], *position,
                                     *animation.qmul(worlds[name], conjugate(above))))
            else:
                key = own[name][0] if name in own else animation.decompose(local)
                worlds[name] = animation.qmul(key[6:], above)
    return result


_JUMPS = ('jump001A', 'jump001B')
_LEAP = .1  # these are driven by the jump itself, so the default fade would lag behind it


def _human(library, gender, items, male=None):
    def model(folder, part):
        return f'characters/human/{gender}/models/{folder}/char_human_{gender[0]}_{part}.model'

    rig = animation.Rig(library, 'human_'+gender[0], model('body', 'body'))
    rig.extend(model('body', 'head'))
    outfits = [{}] + [({'bodytext_skinned': f'outfit{n:03d}'} if gender == 'male' else
                       {piece: f'{piece} {n:03d}' for piece in ('shirt', 'pants', 'gloves', 'boots')})
                      for n in (1, 2, 3)]

    # The first of the four choices is an NPC wearing the model's own materials.
    def dress(part, variants, **options):
        rig.part(part, variants, (_fixed, _live), **options)

    dress(model('body', 'body'), outfits)
    dress(model('body', 'head'), [{}] + [{'headtext_skinned': mood} for mood in ('Normal', 'Happy', 'Sad')],
          selector=1)
    for hair in (1, 2):
        dress(model('hair', f'hair{hair:03d}'), [{}, {'hair_texture': 'custom'}], option=hair,
              hardpoint='HP_head', anchor='HP_head')
    pieces = {}
    for item, trim in sorted(items.items()):
        options = []
        for piece in trim:
            if piece not in pieces:
                location, slot, tint = piece
                part = model('armour', 'armr001_' + location)
                # The female set has fewer authored pieces than the shared catalogue.
                pieces[piece] = 16 + len(pieces) if library.store.exists(part) else None
                if pieces[piece] is not None:
                    dress(part, [{slot: tint}], option=pieces[piece],
                          hardpoint='HP_'+location, anchor='HP_'+location)
                else:
                    warnings.warn(f'armour part not supplied: {part}', RuntimeWarning, stacklevel=2)
            if pieces[piece] is not None:
                options.append(pieces[piece])
        rig.outfits.append((item, options))

    stance = {rig.index[name]: keys for name, keys in rig.tracks('idle001')[2].items() if name in rig.index}
    rest = min(rig.worlds(stance)[rig.index[foot]][10] for foot in ('HP_foot_L', 'HP_foot_R'))
    for action in rig.actions():
        blend, frames, tracks, _ = rig.tracks(action)
        if action in _JUMPS:
            tracks, blend = _ground(rig, tracks, frames, rest), _LEAP
        rig.clip(action, blend, frames, tracks)
    if male is not None:
        # Only the male set ships jumps, mounts and sidesteps. Carry the motion
        # across the differing rest axes, keeping translation under physics.
        for action in _JUMPS + ('sidestepleft001', 'sidestepright001', 'getonbike001'):
            blend, frames, tracks, _ = male.tracks(action)
            tracks = _retarget(male, rig, tracks, frames)
            if action in _JUMPS:
                tracks, blend = _ground(rig, tracks, frames, rest), _LEAP
            rig.clip(action, blend, frames, tracks)
    return rig


def prepare_animation(store, Builder, data):
    """Write data/actors.anim: every jointed actor, its clips and its recolourable materials."""
    library = animation.Library(store, Builder(store).texture)
    male = _human(library, 'male', _items())
    rigs = [male, _human(library, 'female', _items(), male)]
    for name, model in _RIGS.items():
        rig = animation.Rig(library, name, model)
        rig.part(model, ({},), (_fixed, _fixed))
        if name == 'crystal_holder':
            rig.part(_CRYSTAL, ({},), (_fixed, _fixed), option=1, hardpoint='HP_crystal')
        for action in rig.actions():
            rig.clip(action, *rig.tracks(action))
        rigs.append(rig)
    palettes = [[_channel(stops, value) for value in range(256)] for stops in _PALETTES.values()]
    packet = animation.pack(palettes, library, rigs)
    data = Path(data)
    staged = data/'actors.anim.new'
    staged.write_bytes(packet)
    staged.replace(data/'actors.anim')
    return dict(key='actors.anim', bytes=len(packet), rigs=len(rigs), materials=len(library.materials),
                clips=sum(len(rig.clips) for rig in rigs))


def build(store, builder, key: str, profile: dict) -> None:
    """Append one static actor in local metres. Entity/world placement belongs to the host."""
    if key not in _STATIC:
        raise ValueError(f'unknown actor {key!r}')
    builder.model(_POWER + _STATIC[key] + '.model', mesh.IDENTITY)
