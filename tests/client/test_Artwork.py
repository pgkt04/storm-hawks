"""Synthetic controls for the interface art packet. No game files are read."""
import struct
import unittest

from client.assets import artwork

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
        sprites = {name: dict(rect=(0, 0, 8, 8), sheet=SHEET, tiles=(1, 1)) for name in artwork.SPRITES
                   if name != 'splash'}
        for name, (rect, tiles) in rects.items():
            sprites[name] = dict(rect=rect, sheet=SHEET, tiles=tiles)
        self.files = {
            'gui/common.bsd': repr(dict(sheets={SHEET: (SIZE, SIZE)}, sprites=sprites)).encode('ascii'),
            f'gui/{SHEET}.dds': sheet or _dds(SIZE, SIZE, _sheet),
            artwork.SPLASH: _dds(4, 4, _sheet)}

    def read(self, key):
        return self.files[key]


def _parse(data):
    magic, width, height, count = struct.unpack_from('<8s3I', data)
    sprites = {}
    for i in range(count):
        name, *box = struct.unpack_from('<20s6H', data, 20 + 32*i)
        sprites[name.rstrip(b'\0').decode()] = box
    pixels = data[20 + 32*count:]
    assert magic == b'SKYART01' and len(pixels) == width*height*4
    return width, height, sprites, lambda x, y: tuple(pixels[(y*width + x)*4:][:4])


class ArtworkTests(unittest.TestCase):
    def setUp(self):
        rect = artwork.SPLASH_RECT
        self.addCleanup(setattr, artwork, 'SPLASH_RECT', rect)
        artwork.SPLASH_RECT = 0, 0, 4, 4

    def test_sprites_keep_pixels_and_do_not_overlap(self):
        store = Store(map=((8, 16, 24, 8), (3, 1)), dot=((40, 40, 6, 6), (1, 1)))
        width, height, sprites, pixel = _parse(artwork.packet(store))
        self.assertEqual(tuple(sprites), artwork.SPRITES)
        x, y, w, h, columns, rows = sprites['map']
        self.assertEqual((w, h, columns, rows), (24, 8, 3, 1))
        self.assertEqual(pixel(x+2, y+3), (200, 19, 10, 255))
        x, y, *_ = sprites['dot']
        self.assertEqual(pixel(x+5, y+1), (200, 41, 45, 255))
        used = set()
        for x, y, w, h, *_ in sprites.values():
            cells = {(i, j) for i in range(x, x+w) for j in range(y, y+h)}
            self.assertTrue(x+w <= width and y+h <= height and used.isdisjoint(cells))
            used |= cells

    def test_loading_window_is_turned_upright(self):
        store = Store(window=((8, 0, 6, 4), (1, 1)))
        _, _, sprites, pixel = _parse(artwork.packet(store))
        x, y, w, h, *_ = sprites['window']
        self.assertEqual((w, h), (4, 6))
        # The right end of the sheet's top row becomes the top left corner.
        self.assertEqual(pixel(x, y), (200, 0, 13, 255))
        self.assertEqual(pixel(x+3, y+5), (200, 3, 8, 255))

    def test_clear_pixels_lose_the_sheet_colour_but_stay_clear(self):
        store = Store(dot=((4, 8, 12, 4), (1, 1)))
        _, _, sprites, pixel = _parse(artwork.packet(store))
        x, y, *_ = sprites['dot']
        red, _, blue, alpha = pixel(x+3, y+1)
        self.assertEqual((red, blue, alpha), (200, 7, 0))
        isolated = _dds(SIZE, SIZE, lambda x, y: (255, 0, 255, 0))
        _, _, sprites, pixel = _parse(artwork.packet(Store(isolated)))
        self.assertEqual(pixel(*sprites['dot'][:2]), (0, 0, 0, 0))

    def test_damaged_layouts_are_refused(self):
        for store in (Store(map=((56, 0, 16, 8), (1, 1))), Store(map=((0, 0, 8, 8), (3, 1))),
                      Store(_dds(SIZE, SIZE//2, _sheet)), Store(_dds(SIZE, SIZE, _sheet, bits=24)),
                      Store(_dds(SIZE, SIZE, _sheet)[:-1])):
            with self.assertRaises(ValueError):
                artwork.packet(store)


if __name__ == '__main__':
    unittest.main()
