"""Synthetic controls for the interface art packet. No game files are read."""
import struct
import unittest

from tools.importers import artwork

SHEET = 'maps/sheet1'
SIZE = 64


def _dds(width, height, pixel, *, bits=32):
    header = struct.pack('<31I', 124, 0x1007, height, width, width*4, 0, 1, *[0]*11, 32, 0x41, 0, bits,
                         0xff0000, 0xff00, 0xff, 0xff000000, 0x1000, 0, 0, 0, 0)
    return b'DDS ' + header + b''.join(bytes(pixel(x, y)) for y in range(height) for x in range(width))


def _sheet(x, y):
    # BGRA with the position in blue and green; clear magenta on every eighth column.
    return (255, 0, 255, 0) if x % 8 == 7 else (x, y, 200, 255)


class Store:
    def __init__(self, sheet=None, **rects):
        sprites = {name: dict(rect=(0, 0, 8, 8), sheet=SHEET, tiles=(1, 1)) for name in ('map', 'dot', 'window')}
        for name, (rect, tiles) in rects.items():
            sprites[name] = dict(rect=rect, sheet=SHEET, tiles=tiles)
        self.files = {
            'gui/common.bsd': repr(dict(sheets={SHEET: (SIZE, SIZE)}, sprites=sprites)).encode('ascii'),
            f'gui/{SHEET}.dds': sheet or _dds(SIZE, SIZE, _sheet),
            artwork.SPLASH: _dds(4, 4, _sheet)}
        for name in artwork.EXTRA:
            self.files['gui/'+name+'.dds'] = _dds(4, 4, _sheet)

    def read(self, key):
        return self.files[key]


def _parse(data):
    magic, count, words = struct.unpack_from('<8s2I', data)
    assert magic == b'SKYART02'
    sprites = {}
    for i in range(count):
        name, w, h, cols, rows, start, turns = struct.unpack_from('<24s4H2I', data, 16+40*i)
        sprites[name.rstrip(b'\0').decode()] = start, w, h, cols, rows
    at, pixels = 16 + 40*count, bytearray()
    while at < len(data):
        control = data[at]
        at += 1
        n = 4*(control+1) if control < 128 else 4
        pixels.extend(data[at:at+n]*(1 if control < 128 else control-126))
        at += n
    assert len(pixels) == words*4

    def pixel(name, x, y):
        base, width, *_ = sprites[name]
        b, g, r, a = pixels[4*(base+y*width+x):4*(base+y*width+x+1)]
        return r, g, b, a

    return words, sprites, pixel


class ArtworkTests(unittest.TestCase):
    def setUp(self):
        rect = artwork.SPLASH_RECT
        self.addCleanup(setattr, artwork, 'SPLASH_RECT', rect)
        artwork.SPLASH_RECT = 0, 0, 4, 4

    def test_sprites_keep_pixels_and_do_not_overlap(self):
        store = Store(map=((8, 16, 24, 8), (3, 1)), dot=((40, 40, 6, 6), (1, 1)))
        words, sprites, pixel = _parse(artwork.packet(store))
        self.assertEqual(set(sprites), {'dot', 'map', 'window', 'splash', *artwork.EXTRA})
        self.assertEqual(sprites['map'][1:], (24, 8, 3, 1))
        self.assertEqual(pixel('map', 2, 3), (200, 19, 10, 255))
        self.assertEqual(pixel('dot', 5, 1), (200, 41, 45, 255))
        end = 0
        for base, w, h, *_ in sorted(sprites.values()):
            self.assertEqual(base, end)
            end += w*h
        self.assertEqual(end, words)

    def test_loading_window_is_turned_upright(self):
        store = Store(window=((8, 0, 6, 4), (1, 1)))
        _, sprites, pixel = _parse(artwork.packet(store))
        _, w, h, *_ = sprites['window']
        self.assertEqual((w, h), (4, 6))
        # The right end of the sheet's top row becomes the top left corner.
        self.assertEqual(pixel('window', 0, 0), (200, 0, 13, 255))
        self.assertEqual(pixel('window', 3, 5), (200, 3, 8, 255))

    def test_clear_pixels_lose_the_sheet_colour_but_stay_clear(self):
        store = Store(dot=((4, 8, 12, 4), (1, 1)))
        _, _, pixel = _parse(artwork.packet(store))
        red, _, blue, alpha = pixel('dot', 3, 1)
        self.assertEqual((red, blue, alpha), (200, 7, 0))
        isolated = _dds(SIZE, SIZE, lambda x, y: (255, 0, 255, 0))
        _, _, pixel = _parse(artwork.packet(Store(isolated)))
        self.assertEqual(pixel('dot', 0, 0), (0, 0, 0, 0))

    def test_damaged_layouts_are_refused(self):
        for store in (Store(map=((56, 0, 16, 8), (1, 1))), Store(map=((0, 0, 8, 8), (3, 1))),
                      Store(_dds(SIZE, SIZE//2, _sheet)), Store(_dds(SIZE, SIZE, _sheet, bits=24)),
                      Store(_dds(SIZE, SIZE, _sheet)[:-1])):
            with self.assertRaises(ValueError):
                artwork.packet(store)


if __name__ == '__main__':
    unittest.main()
