"""Prepare model-space triangle groups from the local .model/.visual/.primitives resources."""
import math
import struct
import warnings
from pathlib import PurePosixPath

from .sections import parse


IDENTITY = (1., 0., 0., 0., 1., 0., 0., 0., 1., 0., 0., 0.)
_F32_MAX = float.fromhex('0x1.fffffep127')
_U32 = struct.Struct('<I')
_ENTRY = struct.Struct('<I16xI')
_GROUP = struct.Struct('<4I')
_VERTEX = struct.Struct('<8f')
_SKIN = struct.Struct('<3fI2f5B')
_DELTA = struct.Struct('<3fI')
_BSP_FACE = struct.Struct('<9fI')
_BSP_NODE = struct.Struct('<B4fH')
_U16 = struct.Struct('<H')
_INDEX = {'list': struct.Struct('<H'), 'list32': _U32}


class MeshError(ValueError):
    """Invalid or unsupported geometry/material metadata."""


def _require(ok, message):
    if not ok:
        raise MeshError(message)


def _floats(values, count, label):
    vals = tuple(map(float, values.split() if isinstance(values, str) else values))
    _require(len(vals) == count and all(abs(v) <= _F32_MAX for v in vals),
             f'invalid {label} (expected {count} finite floats)')
    return vals


def _resource(key):
    key = key.strip().replace('\\', '/')
    _require(0 < len(key) <= 1024 and not any(c in key for c in ':\x00')
             and not any(part in ('', '.', '..') for part in key.split('/')),
             f'invalid relative resource key: {key!r}')
    return key


def _vec(m, x, y, z):
    return (x*m[0] + y*m[3] + z*m[6], x*m[1] + y*m[4] + z*m[7], x*m[2] + y*m[5] + z*m[8])


def compose(local, parent):
    """Compose row-major 4x3 transforms: local coordinates -> parent -> world."""
    local = _floats(local, 12, 'local transform')
    parent = _floats(parent, 12, 'parent transform')
    if parent == IDENTITY:
        return local
    if local == IDENTITY:
        return parent
    x, y, z = _vec(parent, *local[9:])
    return _floats((*_vec(parent, *local[:3]), *_vec(parent, *local[3:6]),
                    *_vec(parent, *local[6:9]), x+parent[9], y+parent[10], z+parent[11]),
                   12, 'composed transform')


def node_worlds(visual, node_transforms=None):
    """Return absolute model-space transforms; pose overrides are absolute *local* rows."""
    overrides = node_transforms or {}
    worlds = {}
    stack = [(n, IDENTITY) for n in visual.all('node')]
    while stack:
        n, parent = stack.pop()
        name = n.get('identifier')
        _require(name and name not in worlds and len(worlds) < 16384,
                 f'missing, duplicate or excessive visual node: {name!r}')
        if name in overrides:
            local = overrides[name]
        else:
            tn = n.find('transform')
            _require(tn is not None, f'node {name!r} has no transform')
            local = tn.value or ' '.join(tn.get(f'row{k}') for k in range(4))
        world = compose(local, parent)
        worlds[name] = world
        stack.extend((c, world) for c in n.all('node'))
    return worlds


def _directory(blob):
    _require(8 <= len(blob) <= 64 << 20 and blob[:4] == b'eN\xa1B',
             'invalid primitives container (magic or size)')
    view = memoryview(blob)
    end = len(view) - 4
    pos = end - _U32.unpack_from(view, end)[0]
    limit = pos
    _require(4 <= pos <= end and pos % 4 == 0, 'invalid primitives directory offset')
    payload = 4
    chunks = {}
    while pos < end:
        _require(pos + _ENTRY.size <= end and len(chunks) < 16384, 'invalid primitives directory')
        size, n = _ENTRY.unpack_from(view, pos)
        pos += _ENTRY.size
        _require(0 < n <= 1024 and pos + ((n + 3) & ~3) <= end, 'invalid primitives member name')
        name = bytes(view[pos:pos+n]).decode('utf-8')
        _require('\x00' not in name and name not in chunks, f'invalid/duplicate primitives member {name!r}')
        pos += (n + 3) & ~3
        _require(payload + size <= limit, f'truncated primitives member {name!r}')
        chunks[name] = view[payload:payload+size]
        payload += (size + 3) & ~3
    _require(payload == limit, 'primitives directory does not cover payload')
    return chunks


def _format(buf, minimum):
    _require(len(buf) >= minimum, 'truncated geometry stream header')
    name, nul, _ = bytes(buf[:64]).partition(b'\x00')
    _require(bool(nul) and name.isascii(), 'unterminated or non-ASCII stream format')
    return name.decode('ascii')


def _check_morph(buf, nv):
    # Bind pose uses the base stream; each following target contains sparse position deltas.
    _require(len(buf) >= 8, 'missing morph target header')
    version, nt = struct.unpack_from('<2I', buf)
    _require(version == 0x100 and nt <= 1024, 'unsupported morph target table')
    pos = 8
    targets = []
    for _ in range(nt):
        _require(pos + 72 <= len(buf), 'truncated morph target header')
        name = _format(buf[pos:pos+64], 64)
        deltas = {}
        n = _U32.unpack_from(buf, pos+68)[0]
        pos += 72
        end = pos + n * _DELTA.size
        _require(n <= nv and end <= len(buf), 'invalid morph delta count')
        for dx, dy, dz, index in _DELTA.iter_unpack(buf[pos:end]):
            _require(index < nv and all(map(math.isfinite, (dx, dy, dz))), 'invalid morph vertex delta')
            deltas[index] = dx, dy, dz
        targets.append((name, deltas))
        pos = end
    _require(pos == len(buf), 'trailing morph target bytes')
    return targets


def morph_targets(buf):
    """(target name, {vertex index: position delta}) for a validated mvertices stream."""
    _, layout, nv = _vertex_stream(buf, True)
    return _check_morph(buf[68 + nv*layout.size:], nv)


def _vertex_stream(buf, morph):
    fmt = _format(buf, 68)
    layout = {'xyznuv': _VERTEX, 'xyznuviiiww': _SKIN}.get(fmt)
    _require(layout is not None, f'unsupported vertex layout {fmt!r}')
    nv = _U32.unpack_from(buf, 64)[0]
    end = 68 + nv * layout.size
    _require(0 < nv <= 1_000_000 and end <= len(buf), 'invalid vertex count')
    if morph:
        _check_morph(buf[end:], nv)
    else:
        _require(end == len(buf), 'vertex count/stride does not match payload')
    return buf[68:end], layout, nv


def _index_stream(buf, nv):
    fmt = _format(buf, 72)
    entry = _INDEX.get(fmt)
    _require(entry is not None, f'unsupported index topology/width {fmt!r}')
    ni, ng = struct.unpack_from('<2I', buf, 64)
    end = 72 + ni * entry.size
    _require(0 < ni <= 3_000_000 and ni % 3 == 0 and 0 < ng <= 16384
             and end + ng * _GROUP.size == len(buf), 'invalid index/group counts or stream size')
    groups = list(_GROUP.iter_unpack(buf[end:]))
    for si, nt, sv, count in groups:
        _require(nt and count and si % 3 == 0 and si + nt*3 <= ni and sv + count <= nv,
                 'primitive group outside vertex/index streams')
    return buf[72:end], entry, groups


def _collision(chunks):
    """Read the explicitly authored model-space triangle soup (not the render buffer)."""
    has_bsp = 'bsp2' in chunks
    _require(has_bsp == ('bsp2_materials' in chunks), 'incomplete BSP/material pair')
    if not has_bsp:
        return None
    b = chunks['bsp2']
    _require(len(b) >= 16 and b[:4] == b'BSP\x00', 'invalid BSP header')
    count, nodes, max_per_node = struct.unpack_from('<3I', b, 4)
    end = 16 + count * _BSP_FACE.size
    _require(count <= 65536 and 0 < nodes <= 262144 and max_per_node <= count
             and end + nodes * _BSP_NODE.size <= len(b), 'invalid BSP face/node counts')
    materials = chunks['bsp2_materials']
    _require(len(materials) <= 65536, 'oversized BSP material table')
    nmaterials = len(parse(bytes(materials)).all('id'))

    # Validate the serialized tree, but do not copy it or follow offsets into native
    # memory. Collision builds its own spatial index from the validated triangles.
    pos, pending, largest = end, 1, 0
    referenced = bytearray(count)
    for _ in range(nodes):
        _require(pending and pos + _BSP_NODE.size <= len(b), 'truncated or extra BSP node')
        tag,nx,ny,nz,dist,n = _BSP_NODE.unpack_from(b, pos)
        pos += _BSP_NODE.size
        _require(tag in (0xa0,0xa1,0xa3,0xa5,0xa7) and all(map(math.isfinite, (nx,ny,nz,dist)))
                 and n <= max_per_node and pos + n*2 <= len(b), 'invalid BSP node')
        pending += bool(tag & 2) + bool(tag & 4) - 1
        largest = max(largest, n)
        stop = pos + n*2
        for (i,) in _U16.iter_unpack(b[pos:stop]):
            _require(i < count, 'BSP node references absent triangle')
            referenced[i] = 1
        pos = stop
    _require(pos == len(b) and not pending and largest == max_per_node and all(referenced),
             'incomplete BSP tree or unclaimed geometry')

    vertices, indices, unique = [], [], {}
    for *coords, material in _BSP_FACE.iter_unpack(b[16:end]):
        _require(material < nmaterials and all(map(math.isfinite, coords)), 'invalid BSP triangle/material')
        p,q,r = coords[:3], coords[3:6], coords[6:]
        ax,ay,az = (v-u for u,v in zip(p,q))
        bx,by,bz = (v-u for u,v in zip(p,r))
        nx,ny,nz = ay*bz-az*by, az*bx-ax*bz, ax*by-ay*bx
        length = math.hypot(nx,ny,nz)
        if not length:
            continue
        normal = (nx/length,ny/length,nz/length)
        for point in (p,q,r):
            v = (*point, *normal, 0., 0.)
            index = unique.get(v)
            if index is None:
                index = len(vertices)
                unique[v] = index
                vertices.append(v)
            indices.append(index)
    return vertices, indices


def _normal_matrix(m):
    a,b,c, d,e,f, g,h,i = m[:9]
    cof = (e*i-f*h, f*g-d*i, d*h-e*g, c*h-b*i, a*i-c*g, b*g-a*h, b*f-c*e, c*d-a*f, a*e-b*d)
    det = a*cof[0] + b*cof[1] + c*cof[2]
    _require(det != 0, 'singular skin bind/pose transform')
    return tuple(x / det for x in cof)


def _snorm(value, width):
    sign = 1 << (width-1)
    value &= sign*2-1
    return max(-1., (value-sign*2 if value & sign else value)/(sign-1))


def _skin_vertex(v, palette, normals):
    x,y,z, packed,u,t, i0,i1,i2,w0,w1 = v
    nx, ny, nz = _snorm(packed, 11), _snorm(packed >> 11, 11), _snorm(packed >> 22, 10)
    _require(w0+w1 <= 255, 'negative remainder skin weight')
    px = py = pz = rx = ry = rz = 0.
    for reg, byte_weight in ((i0,w0), (i1,w1), (i2,255-w0-w1)):
        bone, remainder = divmod(reg, 3)
        _require(not remainder and bone < len(palette), 'skin index outside render-set palette')
        if not byte_weight:
            continue
        m = palette[bone]
        w = byte_weight / 255.
        a,b,c = _vec(m, x,y,z)
        px += (a+m[9])*w
        py += (b+m[10])*w
        pz += (c+m[11])*w
        a,b,c = _vec(normals[bone], nx,ny,nz)
        rx += a*w
        ry += b*w
        rz += c*w
    length = math.hypot(rx, ry, rz)
    _require(length > 0 and math.isfinite(length), 'invalid blended skin normal')
    return (px, py, pz, rx/length, ry/length, rz/length, u, t)


def _dyes(doc, requested):
    selected = {}
    if not requested:
        return selected
    wants = {name.casefold(): tint.casefold() for name,tint in requested.items()}
    for dye in doc.all('dye'):
        wanted = wants.get(dye.get('matter').casefold())
        if not wanted or wanted == 'default':
            continue
        material = next((t.find('material') for t in dye.all('tint')
                         if t.get('name').casefold() == wanted), None)
        _require(material is not None, f'unknown tint {wanted!r} in {dye.get("matter")!r}')
        selected[dye.get('replaces').casefold()] = material
    return selected


def _texture(store, source):
    if not source:
        return ''
    source = _resource(source).lower()
    key = str(PurePosixPath(source).with_suffix('.dds'))
    if store.exists(key):
        return key
    # Some cave sections reference the editor thumbnail of the original map.
    if source.endswith('.thumbnail.bmp'):
        original = str(PurePosixPath(source.removesuffix('.thumbnail.bmp')).with_suffix('.dds'))
        if store.exists(original):
            return original
    warnings.warn(f'mesh texture not available: {key}', RuntimeWarning, stacklevel=3)
    return ''


def _material(store, mat, override):
    external = mat.get('mfm')
    props = {}
    fx = ''
    if external:
        key = _resource(external)
        if store.exists(key):
            mfm = store.section(key)
            props.update((p.value,p) for p in mfm.all('property'))
            fx = mfm.get('fx')
        else:
            warnings.warn(f'mesh material not available: {key}', RuntimeWarning, stacklevel=3)
    props.update((p.value,p) for p in mat.all('property'))
    fx = mat.get('fx', fx).replace('\\','/').rsplit('/',1)[-1].lower()
    # The UV-transform two-map add materials in this release use a black base and
    # an emitting detail map. Evaluate that layer at time zero for the static packet.
    detail = fx == 'lightonly_uvtransform_add.fx' and 'otherMap' in props
    prop = props.get('otherMap' if detail else 'diffuseMap')
    texture = _texture(store, prop.get('Texture')) if prop is not None else ''
    if override is not None:
        texture = override(mat, texture)
        if texture:
            texture = _resource(texture)
    color = 0xffffffff
    if 'colour' in props:
        r,g,b,a = _floats(props['colour'].get('Vector4'), 4, 'material colour')
        rb,gb,bb,ab = (round(255*max(0,min(1,x))) for x in (r,g,b,a))
        color = (ab << 24) | (rb << 16) | (gb << 8) | bb
    if ((not fx and not external and mat.get('collisionFlags') in ('2','255'))
            or (fx.endswith('_add.fx') and prop is not None and not texture)):
        color = 0
    uv = None
    if detail:
        ut = _floats(props['uTransform'].get('Vector4'),4,'U transform') if 'uTransform' in props else (1,0,0,0)
        vt = _floats(props['vTransform'].get('Vector4'),4,'V transform') if 'vTransform' in props else (0,1,0,0)
        uv = (ut, vt)
    return texture, color, uv, fx.endswith('_add.fx')


def resolve(store, key):
    """Return the model section, if any, and the visual key it draws."""
    model = None
    if key.lower().endswith('.model'):
        model = store.section(key)
        ref = model.get('nodefullVisual') or model.get('nodelessVisual')
        _require(ref, 'model does not declare a visual')
        ref = _resource(ref)
        if not ref.lower().endswith('.visual'):
            ref += '.visual'
        if '/' not in ref and not store.exists(ref):
            ref = str(PurePosixPath(key).parent / ref)
        key = ref
    _require(key.lower().endswith('.visual'), 'expected .model or .visual key')
    return model, key


def primitives(store, key):
    """Named streams stored beside a visual."""
    base = key[:-7]
    return _directory(store.read(base if base.lower().endswith('.primitives') else base+'.primitives'))


def groups(visual, chunks, nodes):
    """Yield every material group: palette names, vertex layout, vertices, local indices,
    material, and the stream name and first vertex they came from.

    Rigid groups have one palette name, or none when they are authored in model space."""
    total_vertices = total_indices = 0
    for rs in visual.all('renderSet'):
        names = tuple(node.value for node in rs.all('node'))
        for name in names:
            _require(name in nodes, f'unknown render-set node {name!r}')
        world_space = rs.get('treatAsWorldSpaceObject', 'false').strip().lower()
        _require(world_space in ('true','false','0','1'), 'invalid render-set world-space flag')
        for geometry in rs.all('geometry'):
            vk, ik = geometry.get('vertices'), geometry.get('primitive')
            _require(vk in chunks and ik in chunks, f'missing geometry member {vk!r} or {ik!r}')
            vertices, layout, nv = _vertex_stream(chunks[vk], vk.lower().endswith('mvertices'))
            indices, entry, table = _index_stream(chunks[ik], nv)
            palette = names
            if layout is _SKIN:
                _require(0 < len(names) <= 86, 'invalid skinning palette length')
            elif world_space in ('false','0'):
                _require(len(names) <= 1, 'rigid group uses multiple transform nodes')
            else:
                palette = ()
            used = set()
            for pg in geometry.all('primitiveGroup'):
                number = int(pg.value, 10)
                _require(0 <= number < len(table) and number not in used, 'invalid/duplicate primitive group number')
                used.add(number)
                si, nt, sv, count = table[number]
                total_vertices += count
                total_indices += nt*3
                _require(total_vertices <= 1_000_000 and total_indices <= 3_000_000,
                         'visual exceeds model expansion limits')
                mat = pg.find('material')
                _require(mat is not None, 'primitive group does not declare material')
                stream = indices[si*entry.size:(si+nt*3)*entry.size]
                # Groups contain absolute indices into the original vertex buffer.
                subindices = [i-sv for (i,) in entry.iter_unpack(stream)]
                _require(min(subindices) >= 0 and max(subindices) < count, 'index outside its material group')
                yield (palette, layout, vertices[sv*layout.size:(sv+count)*layout.size],
                       subindices, mat, (vk, sv))
            _require(len(used) == len(table), 'missing primitive group material assignment')


def _map_uv(uv, u, v):
    ut, vt = uv
    return u*ut[0]+v*ut[1]+ut[3], u*vt[0]+v*vt[1]+vt[3]


def _load(store, builder, key, dyes, node_transforms, texture_override):
    model, key = resolve(store, key)
    selected = {} if model is None else _dyes(model, dyes)
    visual = store.section(key)
    worlds = node_worlds(visual, node_transforms)
    chunks = primitives(store, key)
    collision = _collision(chunks)
    flags = {} if collision is None else {'solid': False}
    default_bake = None
    normals = {}
    out = []
    for names, layout, vertices, indices, mat, _ in groups(visual, chunks, worlds):
        group_transform = IDENTITY
        if layout is _SKIN:
            palette = [worlds[name] for name in names]
            if names not in normals:
                normals[names] = [_normal_matrix(m) for m in palette]
        elif names:
            group_transform = worlds[names[0]]
        mat = selected.get(mat.get('identifier').casefold(), mat)
        bake = texture_override
        if bake is None and any(p.value == 'maskMap' for p in mat.all('property')):
            if default_bake is None:
                # Share the mask/diffuse compositor with the profile-driven actor path.
                from .actors import material_override
                default_bake = material_override(store, builder)
            bake = default_bake
        texture, color, uv, additive = _material(store, mat, bake)
        subvertices = []
        for vertex in layout.iter_unpack(vertices):
            if layout is _SKIN:
                vertex = _skin_vertex(vertex, palette, normals[names])
            if uv is not None:
                vertex = (*vertex[:6], *_map_uv(uv, *vertex[6:]))
            _require(all(abs(x) <= _F32_MAX for x in vertex), 'invalid vertex components')
            subvertices.append(vertex)
        if additive:
            index = builder.add(subvertices, indices, texture, color, additive=True, **flags)
        else:
            index = builder.add(subvertices, indices, texture, color, **flags)
        out.append((index, group_transform))
    _require(out, 'visual has no drawable geometry groups')
    if collision is not None and collision[1]:
        # No render-node transform: BSP positions already use the model's coordinate space.
        out.append((builder.add(*collision, '', 0), IDENTITY))
    return out


def load(store, builder, key: str, *, dyes=None, node_transforms=None, texture_override=None) -> list[tuple[int, tuple]]:
    """Add true material submeshes, without placing them. Returned matrices map each into model space."""
    key = _resource(key)
    try:
        return _load(store, builder, key, dyes, node_transforms, texture_override)
    except ValueError as exc:
        raise MeshError(f'{key}: {exc}') from exc
