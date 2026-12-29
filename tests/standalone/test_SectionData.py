import unittest
from struct import pack

from standalone.assets.sections import parse


MAGIC = b"EN\xa1b\x00"


def directory(*children, value=b"", kind=1):
    table = bytearray(pack("<HI", len(children), (kind << 28) | len(value)))
    payload = bytearray(value)
    for index, tag, data in children:
        payload.extend(data)
        table.extend(pack("<HI", index, (tag << 28) | len(payload)))
    return table + payload


class SectionDataTests(unittest.TestCase):
    def test_repeated_branches_and_typed_parent_values(self):
        names = b"group\0label\0flag\0\0"
        a = directory((2, 4, b""), kind=2)
        b = directory((1, 5, b"\xbd\xea\xed\x89\xc7\xac"), (2, 4, b"\1"), kind=2, value=b"\xff")
        root = parse(MAGIC + names + directory((0, 0, a), (0, 0, b), (1, 1, b"")))
        self.assertEqual([n.value for n in root.all("group")], ["0", "-1"])
        self.assertEqual([n.value for n in root.all("group/flag")], ["false", "true"])
        self.assertEqual(root.get("group/label"), "vertices")
        self.assertEqual(root.get("label", "absent"), "")
        self.assertEqual(root.get("missing", "absent"), "absent")
        self.assertIs(root.find(""), root)

    def test_matrix_rows_and_empty_first_name(self):
        matrix = (1, 0, 0, 0, 1, 0, 0, 0, 1, 12.5, -7, 800)
        root = parse(MAGIC + b"\0transform\0\0" + directory(
            (0, 1, b"unnamed"), (1, 3, pack("<12f", *matrix))))
        self.assertEqual(root.children[0].name, "")
        self.assertEqual(tuple(map(float, root.get("transform").split())), matrix)
        self.assertEqual(parse(MAGIC + b"\0" + directory(kind=2, value=b"\xf9")).value, "-7")

    def test_invalid_child_extents_and_primitive_types(self):
        prefix = MAGIC + b"key\0\0"
        valid = directory((0, 1, b"abc"))
        # The nested length is larger than its own slice but not the file.
        crossing = directory((0, 0, valid[:-1]), (0, 1, b"xyz"))
        backwards = pack("<HIHI", 1, 0x10000002, 0, 0x10000001) + b"xy"
        for invalid in (crossing, backwards, valid[:-1], valid + b"x",
                        directory((1, 1, b"abc")), directory((0, 3, pack("<f", float("inf")))),
                        directory((0, 2, b"abc")), directory((0, 4, b"x")), directory((0, 7, b""))):
            with self.subTest(invalid=invalid), self.assertRaises(ValueError):
                parse(prefix + invalid)

    def test_text_sections_retain_own_values_and_repeats(self):
        root = parse(b"<model><part> head &amp; neck <type>A</type></part>"
                     b"<part>arm<type>B</type></part></model>")
        self.assertEqual(root.name, "model")
        self.assertEqual(root.get("part"), "head & neck")
        self.assertEqual([n.value for n in root.all("part/type")], ["A", "B"])

    def test_disallow_doctype_and_excess_depth(self):
        nested = directory()
        for _ in range(80):
            nested = directory((0, 0, nested))
        for invalid in (b'<!DOCTYPE a [<!ENTITY x "external">]><a>&x;</a>',
                        b"<a>" * 80 + b"</a>" * 80, MAGIC + b"a\0\0" + nested):
            with self.assertRaises(ValueError):
                parse(invalid)
