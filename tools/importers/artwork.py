"""Import the interface sprites from the supplied DDS sheets as a SKYART02 packet."""
import ast
from pathlib import Path
from struct import Struct, unpack_from
from tempfile import NamedTemporaryFile

_HEADER = Struct('<8s2I')
_RECORD = Struct('<24s4H2I')
_BGRA = (32, 0xff0000, 0xff00, 0xff, 0xff000000)
TURNED = ('window', 'shop', 'prelogin', 'world_topleft')
EXTRA = ('cursor_point', 'loadingbar_backing', 'loadingbar_bar', 'aid_null', 'target_select')
SPLASH, SPLASH_RECT = 'gui/loading.dds', (0, 0, 800, 600)


def _require(ok, message):
    if not ok:
        raise ValueError('interface art: ' + message)


def dxt3(data, width, height):
    _require(width % 4 == height % 4 == 0 and len(data) >= 128 + width*height, 'truncated DXT3 sheet')
    out = bytearray(4*width*height)
    at = 128
    for y in range(0, height, 4):
        for x in range(0, width, 4):
            alpha, first, second, bits = unpack_from('<Q2HI', data, at)
            at += 16
            palette = [(v % 32*255//31, (v >> 5 & 63)*255//63, (v >> 11)*255//31) for v in (first, second)]
            palette.extend(tuple(((3-j)*a+j*b)//3 for a, b in zip(*palette[:2])) for j in (1, 2))
            for i in range(16):
                p = 4*((y+i//4)*width+x+i%4)
                out[p:p+4] = bytes((*palette[bits >> (2*i) & 3], (alpha >> (4*i) & 15)*17))
    return out


def pixels(data, size=None):
    """(width, height, BGRA bytes) of the largest level of a DDS file."""
    _require(len(data) >= 128 and data[:8] == b'DDS \x7c\0\0\0', 'not a DDS image')
    height, width = unpack_from('<2I', data, 12)
    _require(size in (None, (width, height)), 'sheet size differs from common.bsd')
    if data[84:88] == b'DXT3':
        return width, height, dxt3(data, width, height)
    _require(unpack_from('<I', data, 80)[0] & 0x44 == 0x40 and unpack_from('<5I', data, 88) == _BGRA,
             'expected 32 bit BGRA')
    end = 128 + width*height*4
    _require(width and height and len(data) >= end, 'truncated image')
    return width, height, memoryview(data)[128:end]


def crop(image, rect):
    """BGRA rows of a rectangle."""
    width, height, data = image
    x, y, w, h = rect
    _require(min(x, y) >= 0 < min(w, h) and x+w <= width and y+h <= height, 'sprite outside its sheet')
    rows = []
    for line in range(y, y+h):
        start = (line*width + x)*4
        row = bytearray(data[start:start + w*4])
        rows.append(row)
    return rows


def upright(rows):
    """A quarter turn counterclockwise."""
    width = len(rows[0])//4
    return [bytearray(b''.join(row[x*4:x*4+4] for row in rows)) for x in reversed(range(width))]


def bleed(rows):
    """Give clear pixels the colour of their neighbours.

    The sheets are white or magenta where they are clear, which would show as a fringe once the
    art is scaled with a linear filter.
    """
    height, width = len(rows), len(rows[0])//4
    for y, row in enumerate(rows):
        alpha = row[3::4]
        x = alpha.find(0)
        while x >= 0:
            total = [0, 0, 0]
            count = 0
            for j in range(max(y-1, 0), min(y+2, height)):
                near = rows[j]
                for i in range(max(x-1, 0)*4, min(x+2, width)*4, 4):
                    if near[i+3]:
                        count += 1
                        for c in range(3):
                            total[c] += near[i+c]
            row[x*4:x*4+3] = bytes(c//count for c in total) if count else b'\0\0\0'
            x = alpha.find(0, x+1)


def compress(raw):
    words = memoryview(raw).cast('I')
    out = bytearray()
    start = 0
    while start < len(words):
        end = start+1
        while end < min(start+129, len(words)) and words[end] == words[start]:
            end += 1
        if end > start+1:
            out.append(end-start+126)
            out.extend(raw[4*start:4*start+4])
        else:
            while end < min(start+128, len(words)):
                if end+1 < len(words) and words[end] == words[end+1]:
                    break
                end += 1
            out.append(end-start-1)
            out.extend(raw[start*4:end*4])
        start = end
    return out


def packet(store):
    layout = ast.literal_eval(store.read('gui/common.bsd').decode('ascii'))
    sheets, sprites = {}, {}
    for name, sprite in layout['sprites'].items():
        sheet, rect, tiles = sprite['sheet'], sprite['rect'], sprite['tiles']
        if not name or not all(rect[2:]):
            continue
        if sheet not in sheets:
            sheets[sheet] = pixels(store.read(f'gui/{sheet}.dds'), tuple(layout['sheets'][sheet]))
        _require(min(tiles) > 0 and not rect[2] % tiles[0] and not rect[3] % tiles[1], f'uneven tiles: {name}')
        sprites[name] = crop(sheets[sheet], rect), tiles
    sprites['splash'] = crop(pixels(store.read(SPLASH)), SPLASH_RECT), (1, 1)
    for name in EXTRA:
        image = pixels(store.read('gui/'+name+'.dds'))
        sprites[name] = crop(image, (0, 0, *image[:2])), (1, 1)
    index, raw = bytearray(), bytearray()
    for name, (rows, tiles) in sorted(sprites.items()):
        _require(len(name) < 24, 'sprite name too long')
        if name in TURNED:
            rows, tiles = upright(rows), tiles[::-1]
        bleed(rows)
        index += _RECORD.pack(name.encode('ascii'), len(rows[0])//4, len(rows), *tiles, len(raw)//4, name in TURNED)
        raw.extend(b''.join(rows))
    return _HEADER.pack(b'SKYART02', len(sprites), len(raw)//4) + index + compress(raw)


def prepare(store, data):
    """Write data/artwork.bin from the pinned interface files."""
    content = packet(store)
    path = Path(data)/'artwork.bin'
    # Stage beside the target: a private temp directory's ACL would survive the
    # rename and deny the AppContainer.
    stream = NamedTemporaryFile(dir=path.parent, delete=False)
    staged = Path(stream.name)
    try:
        with stream:
            stream.write(content)
        staged.replace(path)
    finally:
        staged.unlink(missing_ok=True)
    return dict(artwork=path.name, sprites=_HEADER.unpack_from(content)[1], bytes=len(content))
