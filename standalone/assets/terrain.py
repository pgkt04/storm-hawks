"""Terrain-v1 height, holes and four painted diffuse layers in outdoor .cdata."""

from array import array
from collections import OrderedDict
from functools import lru_cache
from math import floor, hypot, isfinite
import re
import struct
import sys


_U32 = struct.Struct('<I')
_DIR = struct.Struct('<6I')
_DDS = struct.Struct('<31I')
_MAX_PIXELS = 4096 * 4096


def _dds_layout(data):
    if len(data) < 128 or data[:4] != b'DDS ':
        raise ValueError('invalid DDS signature/header')
    header = _DDS.unpack_from(data, 4)
    h, w = header[2:4]
    levels = header[6] or 1
    if (header[0] != 124 or header[18] != 32 or not header[19] & 4 or
            header[27] or not 1 <= w <= 8192 or not 1 <= h <= 8192 or
            w * h > _MAX_PIXELS or levels > max(w, h).bit_length()):
        raise ValueError('invalid or unsupported 2D DDS header')
    codec = data[84:88]
    if codec not in (b'DXT1', b'DXT3', b'DXT5'):
        raise ValueError(f'unsupported DDS compression {codec!r}')
    block_bytes = 8 if codec == b'DXT1' else 16
    offset = 128
    layout = []
    for _ in range(levels):
        layout.append((w, h, offset))
        offset += ((w + 3) // 4) * ((h + 3) // 4) * block_bytes
        w, h = max(1, w // 2), max(1, h // 2)
    if offset != len(data):
        raise ValueError(f'DDS mip extents require {offset} bytes, found {len(data)}')
    return codec, layout


def _rgb565(v):
    r, g, b = v >> 11, v >> 5 & 63, v & 31
    return ((r << 3) | (r >> 2), (g << 2) | (g >> 4), (b << 3) | (b >> 2))


def _decode_level(data, codec, level):
    w, h, off = level
    out = bytearray(w * h * 4)
    for y in range(0, h, 4):
        for x in range(0, w, 4):
            if codec == b'DXT3':
                alpha = int.from_bytes(data[off:off + 8], 'little')
                off += 8
            elif codec == b'DXT5':
                a, b = data[off:off + 2]
                if a > b:
                    table = [a, b] + [((7-i)*a + i*b)//7 for i in range(1, 7)]
                else:
                    table = [a, b] + [((5-i)*a + i*b)//5 for i in range(1, 5)] + [0, 255]
                alpha = int.from_bytes(data[off + 2:off + 8], 'little')
                off += 8
            c0, c1, selectors = struct.unpack_from('<HHI', data, off)
            off += 8
            rgb0, rgb1 = _rgb565(c0), _rgb565(c1)
            cutout = codec == b'DXT1' and c0 <= c1
            if cutout:
                rgb2 = tuple((a + b)//2 for a, b in zip(rgb0, rgb1))
                rgb3 = (0, 0, 0)
            else:
                rgb2 = tuple((2*a+b)//3 for a, b in zip(rgb0, rgb1))
                rgb3 = tuple((a+2*b)//3 for a, b in zip(rgb0, rgb1))
            palette = rgb0, rgb1, rgb2, rgb3
            for dy in range(min(4, h-y)):
                dst = ((y+dy)*w+x)*4
                for dx in range(min(4, w-x)):
                    p = 4*dy+dx
                    i = selectors >> (p*2) & 3
                    if codec == b'DXT3':
                        a = (alpha >> (4*p) & 15) * 17
                    elif codec == b'DXT5':
                        a = table[alpha >> (3*p) & 7]
                    else:
                        a = 0 if cutout and i == 3 else 255
                    out[dst:dst+4] = bytes((*palette[i], a))
                    dst += 4
    return w, h, bytes(out)


def decode_dds(data: bytes, mip: int = 0) -> tuple[int, int, bytes]:
    """Decode one original BC1/2/3 mip into straight RGBA8, top-down."""
    codec, layout = _dds_layout(data)
    if not 0 <= mip < len(layout):
        raise ValueError(f'DDS mip {mip} out of range')
    return _decode_level(data, codec, layout[mip])


def rgba_dds(width: int, height: int, rgba: bytes) -> bytes:
    """Wrap tightly packed RGBA8 pixels in a legacy, single-level 2D DDS."""
    if (min(width, height) < 1 or max(width, height) > 8192 or width * height > _MAX_PIXELS or
            len(rgba) != width * height * 4):
        raise ValueError('invalid RGBA image extent')
    header = _DDS.pack(124, 0x100f, height, width, width*4, 0, 0, *([0]*11),
                       32, 0x41, 0, 32, 0xff, 0xff00, 0xff0000, 0xff000000,
                       0x1000, 0, 0, 0, 0)
    return b'DDS ' + header + rgba


def _bc1_level(np, pixels):
    # Range-fit along the longest colour range of each 4x4 block. Choose
    # actual endpoint texels (not channel-wise extrema, which lose hue).
    h, w = pixels.shape[:2]
    # A strip boundary on a BC row is also a byte-stream boundary. Keep the
    # integer colour-fitting scratch independent of the size of the full map.
    if h > 64:
        return b''.join(_bc1_level(np, pixels[i:i+64]) for i in range(0,h,64))
    if (w | h) & 3:
        pixels = np.pad(pixels, ((0,-h % 4), (0,-w % 4), (0,0)), mode='edge')
    blocks = pixels.reshape((h+3)//4, 4, (w+3)//4, 4, 4).transpose(0,2,1,3,4).reshape(-1,16,4)
    row = np.arange(len(blocks))
    rgb = blocks[:, :, :3].astype(np.int32)
    live = blocks[:, :, 3] != 0
    # Exclude hole texels when fitting a partially covered block, so an
    # underground/absent texel cannot put a dark rim on a playable slope.
    if not live.all():
        rgb = np.where(live[:, :, None], rgb, rgb[row, live.argmax(axis=1)][:, None, :])
    axis = (rgb.max(axis=1) - rgb.min(axis=1)).argmax(axis=1)
    proj = rgb[row, :, axis]
    def pack565(v):
        a, b, c = v.T
        return ((a*31+127)//255 << 11) | ((b*63+127)//255 << 5) | ((c*31+127)//255)
    def unpack565(v):
        a, b, c = v >> 11, (v >> 5) & 63, v & 31
        return np.stack(((a << 3) | (a >> 2), (b << 2) | (b >> 4), (c << 3) | (c >> 2)), axis=1)
    a = pack565(rgb[row, proj.argmin(axis=1)])
    b = pack565(rgb[row, proj.argmax(axis=1)])
    hi, lo = np.maximum(a,b), np.minimum(a,b)
    c0, c1 = unpack565(hi), unpack565(lo)
    delta = c0-c1
    norm = (delta*delta).sum(axis=1, dtype=np.int32)[:, None]
    dot = ((rgb-c1[:, None, :])*delta[:, None, :]).sum(axis=2, dtype=np.int32)
    steps = np.clip((3*dot+norm//2)//np.maximum(norm,1), 0, 3)
    selectors = np.array([1,3,2,0], dtype=np.uint32)[steps]
    bits = np.bitwise_or.reduce(selectors << np.arange(0,32,2,dtype=np.uint32), axis=1)
    packed = np.empty((len(blocks),2), dtype='<u4')
    packed[:, 0] = hi.astype(np.uint32) | (lo.astype(np.uint32) << 16)
    packed[:, 1] = bits
    return packed.tobytes()


@lru_cache(maxsize=1)
def _optional_numpy():
    # Optional cache packing only: preparation works without packages and
    # the native runtime only receives ordinary DDS in either case.
    try:
        import numpy
    except ModuleNotFoundError as exc:
        if exc.name != 'numpy':
            raise
        return None
    return numpy


def _packed_diffuse(w, h, rgba):
    np = _optional_numpy()
    if np is None:
        return rgba_dds(w, h, rgba)
    pixels = np.frombuffer(rgba, dtype=np.uint8).reshape(h,w,4)
    # Keep full 2D mip tail, with area boxes including odd last rows/columns.
    # Empty cells have zero RGB and zero coverage. Average only covered texels.
    chunks = []
    while True:
        chunks.append(_bc1_level(np, pixels))
        rows, cols = pixels.shape[:2]
        if rows == cols == 1:
            break
        nh, nw = max(1,rows//2), max(1,cols//2)
        ys = np.arange(nh)*rows//nh
        xs = np.arange(nw)*cols//nw
        sums = np.add.reduceat(np.add.reduceat(pixels, xs, axis=1, dtype=np.uint16), ys, axis=0, dtype=np.uint16)
        count = sums[:, :, 3:4] // 255
        pixels = np.empty((nh,nw,4), dtype=np.uint8)
        pixels[:, :, :3] = (sums[:, :, :3] + count//2) // np.maximum(count,1)
        pixels[:, :, 3] = (count[:, :, 0] != 0)*255
    header = _DDS.pack(124, 0xa1007, h, w, len(chunks[0]), 0, len(chunks), *([0]*11),
                       32, 4, int.from_bytes(b'DXT1', 'little'), 0,0,0,0,0, 0x401008, 0,0,0,0)
    return b''.join((b'DDS ', header, *chunks))


def _terrain_section(data):
    if len(data) < 8 or len(data) > 128 << 20 or data[:4] != b'eN\xa1B':
        raise ValueError('invalid .cdata archive signature/extent')
    end = len(data) - 4
    directory = end - _U32.unpack_from(data, end)[0]
    if directory < 4 or directory & 3:
        raise ValueError('invalid .cdata directory extent')
    i, payload, count = directory, 4, 0
    terrain = None
    while i < end:
        if end-i < _DIR.size or count >= 4096:
            raise ValueError('invalid .cdata directory record')
        size, _, _, _, _, n = _DIR.unpack_from(data, i)
        i += _DIR.size
        next_name = i + ((n+3) & ~3)
        next_payload = payload + ((size+3) & ~3)
        if not 1 <= n <= 4096 or next_name > end or next_payload > directory:
            raise ValueError('out-of-bounds .cdata member')
        if data[i:i+n] == b'terrain':
            if terrain is not None:
                raise ValueError('duplicate terrain member')
            terrain = memoryview(data)[payload:payload+size]
        i, payload = next_name, next_payload
        count += 1
    if payload != directory or terrain is None:
        raise ValueError('missing terrain or inconsistent .cdata payload extents')
    return terrain


def _diffuse(slot):
    raw = bytes(slot)
    end = raw.find(b'\0')
    if end < 0:
        raise ValueError('unterminated terrain material name')
    key = raw[:end].decode('utf-8').replace('\\', '/').lower()
    if not key:
        return None
    parts = key.split('/')
    if (':' in key or any(part in ('', '.', '..') for part in parts) or
            not key.endswith('.dds')):
        raise ValueError(f'invalid terrain texture path {key!r}')
    # Empty editor palette slots can retain small residual paint weights.
    # Builder aids are not game terrain; never resolve them outside the content roots.
    if parts[0] == 'helpers':
        return None
    if parts[0] not in ('environments', 'generic_textures', 'spaces', 'exported'):
        raise ValueError(f'unsupported terrain texture root {parts[0]!r}')
    return key


def _block(data):
    if len(data) < 256:
        raise ValueError('short terrain header')
    ver, w, h, spacing, layers, slot, mw, mh = struct.unpack_from('<IIIfIIII', data)
    if (ver != 0x101 or not (4 <= w <= 258 and 4 <= h <= 258) or
            not 0 < spacing <= 4096 or layers != 4 or not 1 <= slot <= 4096 or
            not (1 <= mw <= 4096 and 1 <= mh <= 4096)):
        raise ValueError(f'unsupported terrain header {ver:#x} {w}x{h}, spacing {spacing}')
    n = w*h
    nx, nz = w-3, h-3  # one border pole outside each of the two shared endpoints
    p = 256 + slot*layers
    hole = p + n*10  # F32 height, 4-byte splat, U16 packed horizon; planar arrays
    end = hole + nx*nz
    if end + mw*mh != len(data):
        raise ValueError('inconsistent terrain plane lengths')
    names = [_diffuse(data[i:i+slot]) for i in range(256, p, slot)]
    heights = struct.unpack_from(f'<{n}f', data, p)
    if not all(map(isfinite, heights)):
        raise ValueError('nonfinite terrain height')
    holes = data[hole:end]
    if any(v > 1 for v in holes):
        raise ValueError('invalid terrain hole flag')
    return w, h, spacing, names, heights, data[p+n*4:p+n*8], holes


# The v1 block stores no per-layer UV transform. Keep one metre-based planar
# projection across all chunks, including those drawn directly with a source DDS.
_REPEAT = 10.0
_S = 16  # texels per pole interval in the mixed-layer bake
_EDGE = _S+1
_PATCH_CHANNELS = _EDGE**2*4
# 32-bit lanes keep fixed-point multiplies independent (255 * 256 * 16 < 2**20).
_ROUND = int.from_bytes((2048).to_bytes(4, 'little') * _PATCH_CHANNELS, 'little')


def _coefficients(x, z, main_diagonal):
    if main_diagonal:
        return ((_S-x, x-z, 0, z) if x >= z else (_S-z, 0, z-x, x))
    return ((_S-x-z, x, z, 0) if x+z <= _S else (0, _S-z, _S-x, x+z-_S))


class _Painter:
    def __init__(self, store):
        self.store = store
        self.images = OrderedDict()
        self.image_bytes = 0
        self.basis = lru_cache(maxsize=384)(self._basis)

    def _image(self, key, spacing):
        ident = key, spacing
        if ident not in self.images:
            data = self.store.read(key)
            try:
                codec, levels = _dds_layout(data)
                needed = _S * _REPEAT / spacing
                level = levels[0]
                for mip in levels[1:]:
                    if min(mip[:2]) < needed:
                        break
                    level = mip
                size = level[0]*level[1]*4
                while self.images and self.image_bytes + size > 64 << 20:
                    _, old = self.images.popitem(last=False)
                    self.image_bytes -= len(old[2])
                self.images[ident] = _decode_level(data, codec, level)
                self.image_bytes += size
            except ValueError as exc:
                raise ValueError(f'{key}: {exc}') from exc
        self.images.move_to_end(ident)
        return self.images[ident]

    def _basis(self, key, spacing, phase_x, phase_z, diagonal):
        # A patch depends only on the repeating diffuse phase and the diagonal.
        # Pack its four corner contributions into wide integers: scalar multiplies
        # then apply real per-pole paint to all texels in C, without a numpy dependency.
        w, h, rgba = self._image(key, spacing)
        lanes = [array('I') for _ in range(4)]
        def axis(phase, extent):
            out = []
            for i in range(_EDGE):
                t = (phase + i*spacing/_S) * extent/_REPEAT - .5
                a = floor(t)
                out.append((a % extent, (a+1) % extent, t-a))
            return out
        xs = axis(phase_x, w)
        for z, (z0, z1, fz) in enumerate(axis(phase_z, h)):
            for x, (x0, x1, fx) in enumerate(xs):
                a, b, c, d = (z0*w+x0)*4, (z0*w+x1)*4, (z1*w+x0)*4, (z1*w+x1)*4
                rgb = [round((1-fz)*((1-fx)*rgba[a+i]+fx*rgba[b+i]) +
                             fz*((1-fx)*rgba[c+i]+fx*rgba[d+i])) for i in range(3)]
                rgb.append(255)  # v1 holes control coverage, not splat channels
                for packed, f in zip(lanes, _coefficients(x, z, diagonal)):
                    packed.extend(v*f for v in rgb)
        if sys.byteorder != 'little':
            for packed in lanes:
                packed.byteswap()
        return tuple(int.from_bytes(packed.tobytes(), 'little') for packed in lanes)

    def bake(self, cells, weights, textures, width, bounds, gx, gz, spacing):
        x0, z0, x1, z1 = bounds
        # One shared endpoint texel plus up to three pad texels. D3D11 BC
        # resource top mips must be multiples of four in both dimensions.
        w = (x1-x0)*_S + 4
        h = (z1-z0)*_S + 4
        out = bytearray(w*h*4)
        stride = w*4
        for x, z, p in cells:
            corners = weights[p], weights[p+1], weights[p+width], weights[p+width+1]
            wx, wz = gx+x, gz+z
            phase_x, phase_z = wx*spacing % _REPEAT, wz*spacing % _REPEAT
            acc = _ROUND
            for key, comb in zip(textures, zip(*corners)):
                if any(comb):
                    basis = self.basis(key, spacing, phase_x, phase_z, (wx+wz) % 2 == 0)
                    for q, plane in zip(comb, basis):
                        if q:
                            acc += plane * q
            # Sum of the corner coefficients is 16 and normalized paint sums to 256.
            patch = (acc >> 12).to_bytes(_PATCH_CHANNELS*4, 'little')[::4]
            dst = (z-z0)*_S*stride + (x-x0)*_S*4
            for row in range(0, len(patch), _EDGE*4):
                out[dst:dst+_EDGE*4] = patch[row:row+_EDGE*4]
                dst += stride
        return _packed_diffuse(w, h, out)


def _emit(builder, store, painter, data, name, cx, cz):
    w, h, spacing, names, heights, paint, holes = _block(data)
    nx, nz = w-3, h-3
    cells = [(x, z, (z+1)*w+x+1) for z in range(nz) for x in range(nx) if not holes[z*nx+x]]
    if not cells:
        return 0, len(holes), 0
    poles = set()
    for _, _, p in cells:
        poles.update((p, p+1, p+w, p+w+1))
    textures = tuple(dict.fromkeys(s for s in names if s is not None))
    channels = [(i, textures.index(s)) for i, s in enumerate(names) if s is not None]
    weights = {}
    used = set()
    for p in poles:
        totals = [0] * len(textures)
        for i, k in channels:
            v = paint[4*p+i]
            if i < 3:
                if v < 128:
                    raise ValueError('invalid biased terrain paint channel')
                v = 2*(v-128)
            totals[k] += v
        total = sum(totals)
        if not total:
            raise ValueError(f'no game diffuse weight at visible terrain pole {p}')
        cumulative = prior = 0
        for i, v in enumerate(totals):
            cumulative += v
            boundary = (256*cumulative + total//2)//total
            totals[i] = boundary-prior
            if totals[i]:
                used.add(textures[i])
            prior = boundary
        weights[p] = tuple(totals)
    gx, gz = cx*nx, cz*nz
    direct = len(used) == 1
    if direct:
        texture, = used
        if not store.exists(texture):
            raise FileNotFoundError(texture)
    else:
        x0, x1 = min(x for x, _, _ in cells), max(x for x, _, _ in cells)+1
        z0, z1 = min(z for _, z, _ in cells), max(z for _, z, _ in cells)+1
        texture = name + '.dds'
        builder.texture(texture, painter.bake(cells, weights, textures, w, (x0,z0,x1,z1), gx, gz, spacing))
        tw, th = (x1-x0)*_S+4, (z1-z0)*_S+4

    vertices, indices, index = [], [], {}
    for p in sorted(poles):
        z, x = divmod(p, w)
        x -= 1
        z -= 1
        # Adjacent .cdata includes this chunk's outer poles, so normals at a
        # shared boundary use the same centred difference as interior normals.
        dx, dy, dz = heights[p-1]-heights[p+1], 2*spacing, heights[p-w]-heights[p+w]
        length = hypot(dx, dy, dz)
        if direct:
            u, v = (gx+x)*spacing/_REPEAT, (gz+z)*spacing/_REPEAT
        else:
            u, v = ((x-x0)*_S+.5)/tw, ((z-z0)*_S+.5)/th
        index[p] = len(vertices)
        vertices.append((x*spacing, heights[p], z*spacing, dx/length, dy/length, dz/length, u, v))
    for x, z, p in cells:
        a, b, c, d = index[p], index[p+1], index[p+w], index[p+w+1]
        if (gx+x+gz+z) % 2 == 0:
            indices.extend((a,c,d, a,d,b))
        else:
            indices.extend((a,c,b, b,c,d))
    mesh = builder.add(vertices, indices, texture=texture)
    builder.place(mesh, (1,0,0, 0,1,0, 0,0,1, gx*spacing,0,gz*spacing))
    return len(indices)//3, len(holes)-len(cells), not direct


def build(store, builder, space: str) -> dict:
    """Append all non-hole outdoor terrain; indoor .cdata hold lighting, not ground."""
    match = re.fullmatch(r'(?:spaces/)?([a-z0-9_-]+)', space, re.ASCII | re.IGNORECASE)
    if not match:
        raise ValueError(f'invalid space name: {space!r}')
    space = match[1].lower()
    prefix = 'spaces/' + space
    painter = _Painter(store)
    chunks = placed = triangles = holes = baked = 0
    seen, expected = set(), set()
    try:
        for key in store.keys(prefix):
            leaf = key.rsplit('/', 1)[-1].lower()
            if leaf.endswith('o.chunk'):
                expected.add(leaf[:-6])
            if not leaf.endswith('o.cdata'):
                continue
            m = re.fullmatch(r'([0-9a-f]{4})([0-9a-f]{4})o\.cdata', leaf)
            if not m or leaf[:-6] in seen or chunks >= 65536:
                raise ValueError(f'{key}: invalid/duplicate outdoor terrain chunk')
            seen.add(leaf[:-6])
            cx, cz = (int.from_bytes(bytes.fromhex(s), 'big', signed=True) for s in m.groups())
            try:
                section = _terrain_section(store.read(key))
                t, h, b = _emit(builder, store, painter, section, f'generated/{space}/{leaf[:-6]}', cx, cz)
            except (ValueError, FileNotFoundError) as exc:
                exc.add_note(f'Loading terrain from {key}')
                raise
            chunks += 1
            placed += t != 0
            triangles += t
            holes += h
            baked += b
        if not chunks or expected - seen:
            raise FileNotFoundError(f'{prefix}: missing outdoor terrain: {sorted(expected - seen)[:4]}')
        return dict(terrain_chunks=chunks, terrain_meshes=placed, terrain_triangles=triangles,
                    terrain_holes=holes, terrain_baked=baked)
    finally:
        painter.basis.cache_clear()
        painter.images.clear()
