"""Pack the original interface art used by the native client into one RGBA atlas.

common.bsd names rectangles on three sheets. A sprite is a grid of tiles, each with a one pixel
border around its visible part. The order of SPRITES is shared with artwork.cpp.
"""
import ast
from pathlib import Path
from struct import Struct, unpack_from
from tempfile import NamedTemporaryFile

MAGIC = b'SKYART01'
WIDTH = 1024
SPRITES = ('map', 'dot', 'dot2', 'cc_holder', 'cc_connector', 'object',
           'leftgui_main', 'leftgui_inventory', 'leftgui_chat', 'leftgui_actions', 'leftgui_help',
           'loading', 'window', 'progress', 'banner', 'logos_abc', 'logos_bell', 'logos_bigworld',
           'logos_bitcasters', 'logos_nerdcorps', 'logos_telefilm', 'splash')
# Loading.py draws its window at orientation 3; the packet holds it upright.
TURNED = ('window',)
# The key art is a file of its own, painted on the top left of a square texture.
SPLASH, SPLASH_RECT = 'gui/loading.dds', (0, 0, 800, 600)

_HEADER = Struct('<8s3I')
_RECORD = Struct('<20s6H')
_BGRA = (32, 0xff0000, 0xff00, 0xff, 0xff000000)


def _require(ok, message):
    if not ok:
        raise ValueError('interface art: ' + message)


def pixels(data, size=None):
    """(width, height, BGRA bytes) of the largest level of an uncompressed DDS file."""
    _require(len(data) >= 128 and data[:8] == b'DDS \x7c\0\0\0', 'not a DDS image')
    height, width = unpack_from('<2I', data, 12)
    _require(size in (None, (width, height)), 'sheet size differs from common.bsd')
    _require(unpack_from('<I', data, 80)[0] & 0x44 == 0x40 and unpack_from('<5I', data, 88) == _BGRA,
             'expected 32 bit BGRA')
    end = 128 + width*height*4
    _require(width and height and len(data) >= end, 'truncated image')
    return width, height, memoryview(data)[128:end]


def crop(image, rect):
    """RGBA rows of a rectangle."""
    width, height, data = image
    x, y, w, h = rect
    _require(min(x, y) >= 0 < min(w, h) and x+w <= width and y+h <= height, 'sprite outside its sheet')
    rows = []
    for line in range(y, y+h):
        start = (line*width + x)*4
        row = bytearray(data[start:start + w*4])
        row[0::4], row[2::4] = row[2::4], row[0::4]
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
    edges = []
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
            edges.append((y, x*4, bytes(c//count for c in total) if count else b'\0\0\0'))
            x = alpha.find(0, x+1)
    for y, x, color in edges:
        rows[y][x:x+3] = color


def pack(images):
    """Place (width, height) boxes on shelves. Returns their corners and the total height."""
    corners = [None]*len(images)
    x = y = shelf = 0
    for i in sorted(range(len(images)), key=lambda i: (-images[i][1], i)):
        w, h = images[i]
        _require(w <= WIDTH, 'sprite wider than the atlas')
        if x+w > WIDTH:
            x, y, shelf = 0, y+shelf, 0
        corners[i] = x, y
        x += w
        shelf = max(shelf, h)
    return corners, y+shelf


def packet(store):
    layout = ast.literal_eval(store.read('gui/common.bsd').decode('ascii'))
    sheets = {}
    art = []
    for name in SPRITES:
        if name == 'splash':
            image, rect, tiles = pixels(store.read(SPLASH)), SPLASH_RECT, (1, 1)
        else:
            sprite = layout['sprites'][name]
            sheet, rect, tiles = sprite['sheet'], sprite['rect'], sprite['tiles']
            if sheet not in sheets:
                sheets[sheet] = pixels(store.read(f'gui/{sheet}.dds'), tuple(layout['sheets'][sheet]))
            image = sheets[sheet]
            _require(min(tiles) > 0 and not rect[2] % tiles[0] and not rect[3] % tiles[1], f'uneven tiles: {name}')
        rows = crop(image, rect)
        if name in TURNED:
            rows, tiles = upright(rows), tiles[::-1]
        bleed(rows)
        art.append((name, rows, tiles))
    corners, height = pack([(len(rows[0])//4, len(rows)) for _, rows, _ in art])
    atlas = bytearray(WIDTH*height*4)
    index = bytearray()
    for (name, rows, tiles), (x, y) in zip(art, corners):
        for line, row in enumerate(rows, y):
            start = (line*WIDTH + x)*4
            atlas[start:start+len(row)] = row
        index += _RECORD.pack(name.encode('ascii'), x, y, len(rows[0])//4, len(rows), *tiles)
    return _HEADER.pack(MAGIC, WIDTH, height, len(art)) + index + atlas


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
    return dict(artwork=path.name, sprites=len(SPRITES), bytes=len(content))
