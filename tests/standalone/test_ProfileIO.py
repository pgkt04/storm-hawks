"""Synthetic edge cases for the restricted profile format (no client or host)."""

import unittest

from standalone.bridge import profile


def item(slot, socket=1):
    return {'inventoryLocation': slot, 'socketCode': socket, 'prototype_id': 62,
            'colour1': 0, 'colour2': 255, 'condition': 65535}


def pilot(name, bag=()):
    return {'name': name, 'class': 4, 'data': {'name': name, 'class': 3, 'hair': 1},
            'offline': {'gold': 410, 'inventory_equipped': [item(0)],
                        'inventory_bag': list(bag)}}


class ProfileIO(unittest.TestCase):
    def test_repr_and_flattening(self):
        one = pilot("A'B\\C", [item(16), item(255)])
        two = pilot('Rider')
        raw = repr(one) + '\r\n\r\n' + repr(two).replace('410', '4294967295L')
        first, second = profile._characters(raw)
        self.assertEqual(first['name'], "A'B\\C")
        self.assertEqual((first['hair'], first['class'], first['data']['class']), (1, 4, 3))
        self.assertEqual(first['offline'], one['offline'])
        self.assertEqual(second['offline']['gold'], 4294967295)
        self.assertEqual(second['skinColour'], 128)
        self.assertEqual(profile.literal(r"u'\u00e9\x21'", {}, {}), '\u00e9!')
        self.assertEqual(profile.literal('0xF0'), 240)

    def test_not_an_expression_language(self):
        self.assertEqual(profile.literal("{'name': 'P',}"), {'name': 'P'})
        for text in ("{'gold': 1, 'gold': 0}", "'P' + 'Q'",
                     "'P'.upper()", "{'name': name}", '[x for x in []]',
                     "r'path'", "'\\x4'", "u'\\ud800'", '1e9', '010', '0x',
                     '[' * 32 + '0' + ']' * 32, '9' * 64, '1' + ' ' * 262144):
            with self.subTest(text=text[:48]), self.assertRaises(ValueError):
                profile.literal(text, {'name': 'Rider'}, {})

    def test_iteration_and_readlines_share_cursor(self):
        first, second = repr(pilot('A')), repr(pilot('B'))
        stream = profile._Reader(first + '\n' + second)
        self.assertEqual(stream.next(), first + '\n')
        self.assertEqual(stream.readlines(), [second])
        with self.assertRaises(StopIteration):
            stream.next()
        stream.close()
        with self.assertRaises(ValueError):
            stream.read()

    def test_inventory_low_bit_first(self):
        # InventoryItem.insert descends socket bits from the low end. Order of
        # the descriptions is not significant, but every ancestor must exist.
        good = pilot('V', [item(16, 5), item(16, 3), item(16)])
        self.assertEqual(profile._characters(repr(good))[0]['offline'], good['offline'])
        for bag in ([item(16, 5), item(16, 2), item(16)], [item(16), item(16)],
                    [item(16), item(17, 2)], [item(15)], [item(256)], [item(16, 0)],
                    [dict(item(16), colour1=256)], [dict(item(16), condition=-1)],
                    [dict(item(16), prototype_id=101)]):
            with self.subTest(bag=bag), self.assertRaises(ValueError):
                profile._characters(repr(pilot('V', bag)))

    def test_invalid_replacement_never_reaches_host(self):
        original = repr(pilot('A'))
        for bad in ('', ' ', original, "{'name': 'B', 'offline': {'gold': -1}}",
                    "{'name': 'B', 'offline': {'gold': 4294967296}}",
                    "{'name': 'B', 'data': {'name': 'A'}}", "{'name': 'B', 'gender': 2}",
                    "{'name': 'B', 'data': {'id': 17}}", "{'name':\r'B'}", "{'name': 'B'"):
            stream = profile._Save(original, False)
            if bad.strip():
                stream.write(original + '\n')
            stream.write(bad)
            with self.subTest(record=bad), self.assertRaises(ValueError):
                stream.close()
        stream = profile._Save(original, True)
        with self.assertRaises(ValueError):
            stream.write('x' * 262144)
        with self.assertRaises(ValueError):
            stream.write(repr(pilot('B')))

    def test_restricted_names_and_modes(self):
        for name, mode in (('../player.dat', 'r'), ('player.dat\0', 'w'),
                           ('player.dat:stream', 'w'), ('player.dat', 'r+'),
                           ('offline.txt', 'a'), ('python.log', 'r'), ('NetInfo.txt', 'w')):
            with self.subTest(name=name, mode=mode), self.assertRaises(IOError):
                profile.open(name, mode)


if __name__ == '__main__':
    unittest.main()
