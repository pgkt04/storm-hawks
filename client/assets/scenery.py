"""Stage the animations a space plays on its own placed models."""
from pathlib import Path
import struct
import zlib

from . import animation, mesh


RIGID, FACING, SKIN = range(3)
_VERTEX = struct.Struct('<8f3H2B')
_STILL = 1e-4  # metres and basis units


def _placed(store, builder, space):
    """(resource, dyes, world, first instance, animation name, rate) in scene order."""
    found = []
    for key in store.keys('spaces/' + space):
        if not key.endswith('.chunk'):
            continue
        for model in store.section(key).all('model'):
            node = model.find('animation')
            name = node.get('name') if node is not None else ''
            rate = float(node.get('frameRateMultiplier') or 1) if name else 0.
            found += [(part.value.replace('\\', '/').lower(), name, rate) for part in model.all('resource')]
    if [resource for resource, *_ in found] != [resource for resource, *_ in builder.placed]:
        raise ValueError(f'{space}: scene does not follow its chunks')
    first = 0
    for (resource, dyes, world), (_, name, rate) in zip(builder.placed, found):
        yield resource, dyes, world, first, name, rate
        first += len(builder.cache[resource, dyes])


def _decode(store, rig, name):
    """(frames per second, model space transforms of every node by frame)."""
    clips = [a for a in store.section(rig.model).all('animation') if a.get('name') == name]
    if len(clips) != 1:
        raise ValueError(f'{rig.model}: absent or ambiguous animation {name!r}')
    clip = clips[0]
    header, stream = animation.extract(store.read(rig.model.removesuffix('.model') + '.anca'),
                                       clip.get('nodes') + '.animation')
    end = int(struct.unpack_from('<f', header)[0])
    # Some single poses are authored one frame past the end of their track.
    first = min(end, int(clip.get('firstFrame') or 0))
    last = min(end, int(clip.get('lastFrame') or end))
    tracks, morphs = animation.channels(header, stream, first, last, False)
    if morphs:
        raise ValueError(f'{rig.model}: morphing scenery is not supported')
    tracks = {rig.index[joint]: keys for joint, keys in tracks.items() if joint in rig.index}
    return float(clip.get('frameRate') or animation.FPS), [rig.worlds(tracks, f) for f in range(last-first+1)]


class _Clip:
    """One animation of one model: the parts it moves, and the transforms of just their bones."""
    def __init__(self, store, resource, name, rate):
        rig = animation.Rig(animation.Library(store, None), resource, resource)
        speed, frames = _decode(store, rig, name)
        self.rate = speed * rate
        self.parts = {}  # group number -> (kind, bone, or skin vertices without texture coordinates)
        bones = {}
        rest = rig.worlds()
        visual_key = mesh.resolve(store, resource)[1]
        for number, (names, layout, data, _, material, _) in enumerate(
                mesh.groups(store.section(visual_key), mesh.primitives(store, visual_key), rig.index)):
            joints = [rig.index[n] for n in names]
            if all(abs(a-b) <= _STILL*max(1, abs(b)) for world in frames for j in joints for a, b in zip(world[j], rest[j])):
                continue  # stands in its rest pose throughout
            slots = [bones.setdefault(j, len(bones)) for j in joints]
            if layout is not mesh._SKIN:
                facing = material.get('fx').lower().endswith('spintoface_add.fx')
                self.parts[number] = FACING if facing else RIGID, slots[0]
                continue
            vertices = []
            for x, y, z, packed, _, _, i0, i1, i2, w0, w1 in layout.iter_unpack(data):
                if w0+w1 > 255 or any(i % 3 or i//3 >= len(slots) for i in (i0, i1, i2)):
                    raise ValueError(f'{resource}: invalid skin influence')
                normal = mesh._snorm(packed, 11), mesh._snorm(packed >> 11, 11), mesh._snorm(packed >> 22, 10)
                vertices.append(((x, y, z, *normal), (slots[i0//3], slots[i1//3], slots[i2//3], w0, w1)))
            self.parts[number] = SKIN, vertices
        self.bones = len(bones)
        self.frames = [[world[j] for j in bones] for world in frames]

    def pack(self):
        floats = [v for frame in self.frames for bone in frame for v in bone]
        return struct.pack(f'<f2I{len(floats)}f', self.rate, len(self.frames), self.bones, *floats)


def pack(store, builder, space):
    """The scenery packet, and a summary of what moves."""
    clips, order, skins, draws = {}, [], {}, {}
    summary = {}
    for resource, dyes, world, first, name, rate in _placed(store, builder, space):
        if not name:
            continue
        key = resource, name, rate
        if key not in clips:
            clips[key] = clip = _Clip(store, *key)
            if clip.parts:
                order.append(clip)
        clip = clips[key]
        label = f'{resource}|{name}'
        summary[label] = summary.get(label, 0) + bool(clip.parts)
        parts = builder.cache[resource, dyes]
        for number, (kind, value) in clip.parts.items():
            index = parts[number][0]
            texture, color, coords, _, flags = builder.meshes[index]
            if not color >> 24:
                continue
            if kind == SKIN:
                if (key, number) not in skins:
                    if len(value)*8 != len(coords):
                        raise ValueError(f'{resource}: scene mesh does not match its skin')
                    blob = b''.join(_VERTEX.pack(*place, *coords[8*n+6:8*n+8], *bones)
                                    for n, (place, bones) in enumerate(value))
                    skins[key, number] = len(skins), struct.pack('<2I', order.index(clip), len(value)) + blob
                value = skins[key, number][0]
            # Dyes repeat every part of a model in the scene; only the repainted ones need their own draw.
            head, copies = draws.setdefault((key, number, texture, color, flags),
                                            ((index, kind, order.index(clip), value), []))
            copies.append(struct.pack('<I12f', first+number, *world))
    stamp = zlib.adler32(b''.join(struct.pack('<I12f', index, *matrix) for index, matrix in builder.instances))
    out = [b'SKYSCY01', struct.pack('<3I', len(builder.meshes), len(builder.instances), stamp)]
    for records in ([c.pack() for c in order], [blob for _, blob in skins.values()],
                    [struct.pack('<5I', *head, len(copies)) + b''.join(copies) for head, copies in draws.values()]):
        out += [struct.pack('<I', len(records)), *records]
    return b''.join(out), dict(clips=len(order), skins=len(skins), draws=len(draws),
                               instances=sum(len(c) for _, c in draws.values()), models=summary)


def prepare(store, builder, root, space: str) -> dict:
    """Write <space>.scenery beside the scene the builder has just finished."""
    data, summary = pack(store, builder, space)
    path = Path(root)/(space+'.scenery')
    staged = path.with_suffix('.scenery.new')
    staged.write_bytes(data)
    staged.replace(path)
    return dict(scenery=path.name, bytes=len(data), **summary)
