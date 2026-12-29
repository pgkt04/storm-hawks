"""Decode authored joint clips and pack skinned rigs for the runtime animator."""
import math
from pathlib import PurePosixPath
import struct

from . import mesh


FPS = 30
BLEND = .3  # engine default when an action declares no blendInTime
NONE = 0xffffffff
ADDITIVE, FACING = 1, 2


class Reader:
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


def extract(data, resource):
    """ANCA has a trailing directory, padded file extents and unpadded clip headers."""
    data = memoryview(data)
    if not 4 <= len(data) <= 64 << 20:
        raise ValueError('invalid animation cache size')
    end = len(data) - 4
    directory = end - struct.unpack_from('<I', data, end)[0]
    if not 0 <= directory < end or end - directory > 1 << 20:
        raise ValueError('invalid animation directory')
    table = Reader(data[directory:end])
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


def matrix(values):
    """Scale, translation, XYZW quaternion -> local row basis and origin."""
    a,b,c, tx,ty,tz, x,y,z,w = values
    norm = x*x + y*y + z*z + w*w
    if not all(map(math.isfinite, values)) or norm < 1e-12:
        raise ValueError('invalid joint transform')
    k = 2 / norm
    return (a*(1-k*(y*y+z*z)), a*k*(x*y+z*w), a*k*(x*z-y*w),
            b*k*(x*y-z*w), b*(1-k*(x*x+z*z)), b*k*(y*z+x*w),
            c*k*(x*z+y*w), c*k*(y*z-x*w), c*(1-k*(x*x+y*y)), tx,ty,tz)


def decompose(m):
    """Inverse of matrix() for an orthogonal basis; a mirrored one gets a negative X scale."""
    rows = [m[0:3], m[3:6], m[6:9]]
    size = [math.hypot(*row) for row in rows]
    if min(size) < 1e-9:
        raise ValueError('singular joint basis')
    (a,b,c), (d,e,f), (g,h,i) = rows
    if a*(e*i-f*h) - b*(d*i-f*g) + c*(d*h-e*g) < 0:
        size[0] = -size[0]
    r = [[v / s for v in row] for row, s in zip(rows, size)]
    # Pick the largest component first, so no root is taken near zero.
    q = [1+r[0][0]-r[1][1]-r[2][2], 1-r[0][0]+r[1][1]-r[2][2],
         1-r[0][0]-r[1][1]+r[2][2], 1+r[0][0]+r[1][1]+r[2][2]]
    k = max(range(4), key=q.__getitem__)
    s = 2 * math.sqrt(q[k])
    xy, xz, yz = r[0][1]+r[1][0], r[0][2]+r[2][0], r[1][2]+r[2][1]
    wx, wy, wz = r[1][2]-r[2][1], r[2][0]-r[0][2], r[0][1]-r[1][0]
    quat = ((s/4, xy/s, xz/s, wx/s), (xy/s, s/4, yz/s, wy/s),
            (xz/s, yz/s, s/4, wz/s), (wx/s, wy/s, wz/s, s/4))[k]
    result = (*size, *m[9:], *quat)
    if any(abs(p-q) > 1e-3 * max(1, *map(abs, size)) for p, q in zip(matrix(result), m)):
        raise ValueError('sheared joint basis')
    return result


def _keyed(reader, first, last):
    reader.take(12)  # per-curve tolerances
    curves = []
    for width in (3, 3, 4):
        count = reader.uint()
        stride = (width + 1) * 4
        keys = reader.take(count * stride)
        if last >= count:
            raise ValueError('missing integer master key')
        curve = []
        for frame in range(first, last+1):
            time, *value = struct.unpack_from(f'<{width+1}f', keys, frame*stride)
            if time != frame:
                raise ValueError('missing integer master key')
            curve.append(value)
        curves.append(curve)
    for _ in range(3):
        reader.take(reader.uint() * 4)  # time lookup tables
    return [(*s, *t, *q) for s, t, q in zip(*curves)]


def _expand(packet, defaults, last):
    """Frames 0..last of one 16-frame block of a streamed channel."""
    # A channel contains three four-byte descriptors. Each points into a byte
    # span table and a float array, both relative to the end of the descriptors.
    # A span with bit 7 set reuses the clip's initial value without consuming data.
    if len(packet) < 12:
        raise ValueError('short animation channel')
    frames = [list(defaults) for _ in range(last+1)]
    curve_base = 12 + packet[3] * 4
    for i, (start, width) in enumerate(((0, 3), (3, 3), (6, 4))):
        spans = 12 + (packet[4*i+2] & 127)
        pos = 12 + packet[4*i+3] * 4
        end = len(packet) if i == 2 else 12 + packet[4*i+7] * 4
        if not spans < curve_base <= pos <= end <= len(packet):
            raise ValueError('invalid animation curve offsets')
        time = 0
        while time <= last:
            if time == 16:
                # The key that closes a clip lies on the end of its final block, or is
                # left out when it repeats the one before.
                if pos + width*4 <= end:
                    frames[16][start:start+width] = struct.unpack_from(f'<{width}f', packet, pos)
                else:
                    frames[16][start:start+width] = frames[15][start:start+width]
                break
            if spans >= curve_base:
                raise ValueError('missing streamed frame key')
            marker = packet[spans]
            duration = marker & 127
            if not duration or time + duration > 16 or (not marker & 128 and pos + width*4 > end):
                raise ValueError('invalid animation span')
            if duration > 1 and time < last:
                raise ValueError('missing streamed frame key')
            if not marker & 128:
                frames[time][start:start+width] = struct.unpack_from(f'<{width}f', packet, pos)
                pos += width * 4
            time += duration
            spans += 1
    return frames


def channels(header, stream, first, last, in_place):
    """Two maps over first..last: joint name -> (scale, translation, quaternion) per frame,
    and morph target name -> influence per frame."""
    reader = Reader(header)
    duration = struct.unpack('<f', reader.take(4))[0]
    if not 0 <= first <= last <= duration <= 65536 or duration != int(duration):
        raise ValueError('frame outside animation')
    reader.name()
    reader.name()
    count = reader.uint()
    if not 0 < count <= 2048:
        raise ValueError('invalid animation channel count')
    span = last - first + 1
    result = {}
    influences = {}
    streamed = []
    for _ in range(count):
        kind, name = reader.uint(), reader.name()
        if name in result or name in influences:
            raise ValueError(f'duplicate channel {name}')
        if kind == 4:
            # The full-rate master track advances the entity. Actual movement
            # already comes from physics, so leave it at the origin for gait poses.
            result[name] = _keyed(reader, 0, 0)*span if in_place else _keyed(reader, first, last)
        elif kind == 5:
            initial = struct.unpack('<10f', reader.take(40))
            result[name] = [initial]*span
            streamed.append((name, initial))
        elif kind == 2:
            keys = reader.uint()
            values = struct.unpack(f'<{keys}f', reader.take(keys*4))
            if keys <= last:
                raise ValueError('missing morph influence')
            influences[name] = values[first:last+1]
        else:
            raise ValueError(f'unknown animation channel type {kind}')

    # The header ends in the byte size of each 16-frame block. A block's prefix
    # gives the packet sizes in words, in channel order.
    blocks = Reader(stream)
    total = max(1, math.ceil(duration / 16))
    for number in range(total):
        block = Reader(blocks.take(reader.uint()))
        begin = number * 16
        top = min(int(duration) - begin, 16 if number == total-1 else 15)
        sizes = block.take((len(streamed) + 3) & ~3)
        for size, (name, initial) in zip(sizes, streamed):
            if not size:
                continue
            packet = block.take(4 * size)
            if begin > last or begin + top < first:
                continue
            for t, value in enumerate(_expand(packet, initial, top), begin):
                if first <= t <= last:
                    result[name][t-first] = tuple(value)
        if block.pos != len(block.data):
            raise ValueError('animation packet length mismatch')
    if reader.pos != len(header) or blocks.pos != len(stream):
        raise ValueError('animation block count or length mismatch')
    return result, influences


def _inverse(m):
    a,b,c, d,e,f, g,h,i, x,y,z = m
    inverse = (e*i-f*h, c*h-b*i, b*f-c*e, f*g-d*i, a*i-c*g, c*d-a*f,
               d*h-e*g, b*g-a*h, a*e-b*d)
    det = a*inverse[0] + b*inverse[3] + c*inverse[6]
    if not math.isfinite(det) or abs(det) < 1e-12:
        raise ValueError('singular attachment point')
    basis = tuple(v / det for v in inverse)
    return (*basis, *(-x*basis[j] - y*basis[j+3] - z*basis[j+6] for j in range(3)))


def qmul(a, b):
    """Rotation a followed by b, for row vectors."""
    ax,ay,az,aw = a
    bx,by,bz,bw = b
    return (bw*ax + bx*aw + by*az - bz*ay, bw*ay - bx*az + by*aw + bz*ax,
            bw*az + bx*ay - by*ax + bz*aw, bw*aw - bx*ax - by*ay - bz*az)


class Library:
    """Shared materials; textures keep their authored DDS pixels and are dyed by the renderer."""
    def __init__(self, store, texture):
        self.store = store
        self.texture = texture
        self.materials = []
        self.index = {}

    def _image(self, key):
        self.texture(key, self.store.read(key))
        return key

    def material(self, element, dyes):
        """Return (index, uv transform). dyes(element) gives the three mask channel colours."""
        texture, color, uv, additive = mesh._material(self.store, element, None)
        if not color >> 24:
            return NONE, uv
        mask, colours = '', (0, 0, 0)
        prop = next((p for p in element.all('property') if p.value == 'maskMap'), None)
        if prop is not None:
            mask = prop.get('Texture').replace('\\', '/')
            if not mask or not texture:
                raise ValueError('incomplete colourised material')
            mask = str(PurePosixPath(mask).with_suffix('.dds')).lower()
            colours = dyes(element)
        # Glow quads name their billboard shader in the material itself.
        facing = element.get('fx').lower().endswith('spintoface_add.fx')
        record = texture, mask, color, additive*ADDITIVE | facing*FACING, *colours
        if record not in self.index:
            for key in (texture, mask):
                if key:
                    self._image(key)
            self.index[record] = len(self.materials)
            self.materials.append(record)
        return self.index[record], uv


class Rig:
    """One joint tree with every clip and every interchangeable piece drawn on it."""
    def __init__(self, library, name, model):
        self.library = library
        self.store = library.store
        self.name = name
        self.model = model
        self.nodes = []       # (name, parent index, local matrix)
        self.index = {}
        self.clips = []       # (name, blend, frame count, {node index: keys})
        self.pieces = {}      # (option, selector, materials) -> (vertices, indices)
        self.outfits = []     # (item, options)
        self.morphs = []      # (node index, rest position, [(target, delta)])
        self.extend(model)

    def extend(self, model):
        """Add the joints that only this part's own visual names."""
        visual = self.store.section(mesh.resolve(self.store, model)[1])
        stack = [(n, -1) for n in reversed(visual.all('node'))]
        while stack:
            node, parent = stack.pop()
            name = node.get('identifier')
            if name not in self.index:
                transform = node.find('transform')
                rows = transform.value or ' '.join(transform.get(f'row{k}') for k in range(4))
                self.index[name] = len(self.nodes)
                self.nodes.append((name, parent, mesh._floats(rows, 12, 'joint transform')))
            stack.extend((c, self.index[name]) for c in reversed(node.all('node')))

    def worlds(self, tracks=None, frame=0):
        result = []
        for i, (_, parent, local) in enumerate(self.nodes):
            keys = (tracks or {}).get(i)
            if keys:
                local = matrix(keys[min(frame, len(keys)-1)])
            result.append(local if parent < 0 else mesh.compose(local, result[parent]))
        return result

    def tracks(self, action, model=None):
        """One decoded action: (blend, frame count, {joint name: keys}, {morph target: influences})."""
        model = model or self.model
        doc = self.store.section(model)
        act = next((a for a in doc.all('action') if a.get('name') == action), None)
        if act is None:
            raise ValueError(f'{model}: absent action {action}')
        clip = next((a for a in doc.all('animation') if a.get('name') == act.get('animation')), None)
        if clip is None:
            raise ValueError(f'{model}: absent animation for {action}')
        resource = clip.get('nodes') + '.animation'
        try:
            header, stream = extract(self.store.read(model.removesuffix('.model') + '.anca'), resource)
            end = int(struct.unpack_from('<f', header)[0])
            first = int(clip.get('firstFrame') or 0)
            last = min(end, int(clip.get('lastFrame') or end))
            keys, influences = channels(header, stream, first, last, act.get('isMovement') == 'true')
        except ValueError as exc:
            raise ValueError(f'{resource}: {exc}') from exc
        return float(act.get('blendInTime') or BLEND), last-first+1, keys, influences

    def clip(self, name, blend, frames, tracks, influences=()):
        """Store a clip by joint, dropping joints this rig lacks and repeated keys."""
        packed = {}
        tracks = dict(tracks)
        for node, rest, deltas in self.morphs:
            if any(target in influences for target, _ in deltas):
                tracks[self.nodes[node][0]] = [
                    (1,1,1, *(rest[k] + sum(influences[t][f]*d[k] for t, d in deltas if t in influences)
                              for k in range(3)), 0,0,0,1) for f in range(frames)]
        for joint, keys in tracks.items():
            node = self.index.get(joint)
            if node is None:
                continue
            unit = []
            for key in keys:
                norm = math.sqrt(sum(v*v for v in key[6:]))
                if not all(map(math.isfinite, key)) or norm < 1e-6:
                    raise ValueError(f'{name}: invalid joint transform for {joint}')
                # Neighbouring keys stay in one hemisphere, so blending takes the short way.
                if unit and sum(a*b for a, b in zip(key[6:], unit[-1][6:])) < 0:
                    norm = -norm
                unit.append((*key[:6], *(v/norm for v in key[6:])))
            if all(max(abs(a-b) for a, b in zip(key, unit[0])) < 1e-6 for key in unit):
                del unit[1:]
            packed[node] = unit
        if not packed:
            raise ValueError(f'{name}: no joint of this rig is animated')
        self.clips.append((name, blend, frames, packed))

    def actions(self):
        return [a.get('name') for a in self.store.section(self.model).all('action')]

    def part(self, model, variants, dyes, *, option=0, selector=0, hardpoint=None, anchor=None):
        """Add a part's geometry. variants are the runtime choices of {matter: tint}: first an
        NPC's, whose masks take dyes[0](material), then the pilot's, taking dyes[1](material).

        hardpoint seats a separate static model on a joint of this rig; anchor is the
        matching hardpoint of the model itself, or None to seat its origin."""
        doc, visual_key = mesh.resolve(self.store, model)
        visual = self.store.section(visual_key)
        static = hardpoint is not None
        if static:
            worlds = mesh.node_worlds(visual)
            offset = mesh.IDENTITY if anchor is None else _inverse(worlds[anchor])
        choices = [mesh._dyes(doc, tints) for tints in variants]
        choices += choices[-1:] * (4-len(choices))
        chunks = mesh.primitives(self.store, visual_key)
        for names, layout, data, indices, base, (stream, first) in mesh.groups(
                visual, chunks, worlds if static else self.index):
            matter = base.get('identifier').casefold()
            found = [self.library.material(c.get(matter, base), dyes[n > 0]) for n, c in enumerate(choices)]
            materials = tuple(index for index, _ in found)
            uv = found[0][1]
            if set(materials) == {NONE}:
                continue
            skinned = layout is mesh._SKIN
            if not names or (skinned and static):
                raise ValueError(f'{model}: unsupported attachment geometry')
            joints = [self.index[hardpoint]] if static else [self.index[n] for n in names]
            morphed = {}
            if stream.lower().endswith('mvertices') and not static:
                # Few authored vertices morph, so each becomes a joint moving along its deltas.
                for target, deltas in mesh.morph_targets(chunks[stream]):
                    for index, delta in deltas.items():
                        morphed.setdefault(index, []).append((target, delta))
            facing = None
            if self.library.materials[next(i for i in materials if i != NONE)][3] & FACING:
                points = [v[:3] for v in layout.iter_unpack(data)]
                low, high = map(min, zip(*points)), map(max, zip(*points))
                box = list(zip(low, high))
                flat = min(range(3), key=lambda k: box[k][1]-box[k][0])
                facing = [sum(edge)/2 for edge in box], *(k for k in range(3) if k != flat)
            if static:
                seat = mesh.compose(worlds[names[0]], offset)
                normal = mesh._normal_matrix(seat)
            vertices, faces = self.pieces.setdefault((option, selector, materials), ([], []))
            start = len(vertices)
            for number, vertex in enumerate(layout.iter_unpack(data), first):
                if skinned:
                    x,y,z, packed,u,v, i0,i1,i2, w0,w1 = vertex
                    if w0+w1 > 255 or any(i % 3 or i//3 >= len(joints) for i in (i0,i1,i2)):
                        raise ValueError(f'{model}: invalid skin influence')
                    place = [x,y,z, mesh._snorm(packed,11), mesh._snorm(packed >> 11,11), mesh._snorm(packed >> 22,10)]
                    bones = joints[i0//3], joints[i1//3], joints[i2//3], w0, w1
                else:
                    x,y,z, nx,ny,nz, u,v = vertex
                    if static:
                        x,y,z = (a+b for a, b in zip(mesh._vec(seat, x,y,z), seat[9:]))
                        nx,ny,nz = mesh._vec(normal, nx,ny,nz)
                    place = [x,y,z, nx,ny,nz]
                    bones = joints[0], joints[0], joints[0], 255, 0
                    if number in morphed:
                        joint = len(self.nodes)
                        self.nodes.append((f'{stream}:{number}', joints[0], (*mesh.IDENTITY[:9], x,y,z)))
                        self.index[f'{stream}:{number}'] = joint
                        self.morphs.append((joint, (x,y,z), morphed[number]))
                        place[:3] = 0., 0., 0.
                        bones = joint, joint, joint, 255, 0
                    elif facing:
                        # The renderer turns these quads to the camera about their centre:
                        # keep the corner offset in the normal and name its two axes.
                        centre, across, up = facing
                        place = [*centre, *(a-b for a, b in zip((x,y,z), centre))]
                        bones = joints[0], across, up, 255, 0
                if uv is not None:
                    u, v = mesh._map_uv(uv, u, v)
                if not all(abs(c) <= 1e6 for c in (*place, u, v)):
                    raise ValueError(f'{model}: invalid vertex components')
                vertices.append((*place, u, v, *bones))
            faces.extend(start+i for i in indices)


_VERTEX = struct.Struct('<8f3H2B')


def _text(value):
    raw = value.encode('ascii')
    if len(raw) > 255:
        raise ValueError('packet name too long')
    return struct.pack('<I', len(raw)) + raw


def pack(palettes, library, rigs):
    """palettes are six 256-entry RGB tables in Appearance field order."""
    out = bytearray(b'SKYANM01')
    for table in palettes:
        if len(table) != 256:
            raise ValueError('incomplete colour table')
        for colour in table:
            out += bytes(colour)
    out += struct.pack('<I', len(library.materials))
    for texture, mask, *values in library.materials:
        out += _text(texture) + _text(mask) + struct.pack('<5I', *values)
    out += struct.pack('<I', len(rigs))
    for rig in rigs:
        if len(rig.nodes) > 65535:
            raise ValueError('too many joints')
        out += _text(rig.name) + struct.pack('<I', len(rig.nodes))
        for name, parent, local in rig.nodes:
            out += _text(name) + struct.pack('<i10f', parent, *decompose(local))
        out += struct.pack('<I', len(rig.clips))
        for name, blend, frames, tracks in rig.clips:
            out += _text(name) + struct.pack('<f2I', blend, frames, len(tracks))
            for node, keys in tracks.items():
                out += struct.pack('<2I', node, len(keys))
                out += b''.join(struct.pack('<10f', *key) for key in keys)
        out += struct.pack('<I', len(rig.pieces))
        for (option, selector, materials), (vertices, indices) in rig.pieces.items():
            out += struct.pack('<8I', option, selector, *materials, len(vertices), len(indices))
            out += b''.join(_VERTEX.pack(*v) for v in vertices)
            out += struct.pack(f'<{len(indices)}I', *indices)
        out += struct.pack('<I', len(rig.outfits))
        for item, options in rig.outfits:
            out += struct.pack(f'<{2+len(options)}I', item, len(options), *options)
    return bytes(out)
