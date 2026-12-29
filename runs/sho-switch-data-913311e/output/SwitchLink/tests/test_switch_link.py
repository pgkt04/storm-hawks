"""Invented switch-publication controls. No client, compiler or linked image required."""
import hashlib
import json
from pathlib import Path
import struct
import sys
from tempfile import TemporaryDirectory
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/whole'))
import switch_link as link


HEADER = b'pc\towner\tcmp\tja\tdefault\treg\ttable\ttargets\n'
ROW = b'0x412305\t0x412300\t0x412300\t0x412303\t0x412330\t0x8\t0x412350\t0x41230c,0x412320,0x41230c\n'
G = link.Grant(0x412305, 0x412300, 0x412300, 0x412303, 0x412330, 8, 0x412350,
               (0x41230c, 0x412320, 0x41230c))
TRIO = (b'0x412300\t3\t10\t0x412300\tCMP\tnative\t\t\n'
        b'0x412303\t2\t3\t0x412300\tJA\tbranch\t0x412330\t\n'
        b'0x412305\t7\t4\t0x412300\tJMP\tstop\t\tindirect-or-local-branch\n')
SITES = (b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n' + TRIO +
         b'0x41230c\t4\t1\t0x412300\tADD\tnative\t\t\n'
         b'0x412320\t5\t2\t0x412300\tCALL\tservice\t\t\n'
         b'0x412330\t7\t4\t0x412300\tJMP\tstop\t\tindirect-or-local-branch\n')
ARRAY = struct.pack('<III', 0x41230c, 0x412320, 0x41230c)
GAPS = b'start\tend_exclusive\tbytes\tsha256\n0x412342\t0x412343\t1\tx\n0x41234e\t0x41235c\t14\ty\n'


def digest(data):
    return hashlib.sha256(data).hexdigest()


def image():
    raw = bytearray(0x12380)
    struct.pack_into('<I', raw, 60, 0x80)
    struct.pack_into('<H', raw, 0x80 + 20, 224)
    struct.pack_into('<I', raw, 0x80 + 52, 0x400000)
    struct.pack_into('<8sIIII12xI', raw, 0x80 + 24 + 224, b'.text', 0x4a27f7, 0x1000, 0x4a3000, 0x1000, 0x60000020)
    raw[0x12300:0x1230c] = bytes.fromhex('83 fa 02 77 2b ff 24 95 50 23 41 00')
    raw[0x12350:0x1235c] = ARRAY
    return raw


class PublicationTests(unittest.TestCase):
    def test_canonical_order_and_shape(self):
        self.assertEqual(link.selection(HEADER + ROW), [G])
        for bad in (b'', ROW * 2, ROW.rstrip(), ROW.replace(b'\n', b'\r\n'), ROW.replace(b'0x8', b'0x08'),
                    ROW.replace(b'0x8', b'0x10'), ROW.replace(b'0x412350', b'0x412351'),
                    ROW.replace(b'0x41230c', b'0x412305'), ROW.replace(b'0x412303', b'0x412302')):
            with self.subTest(row=bad), self.assertRaises(ValueError):
                link.selection(HEADER + bad)

    def test_gap_byte_order_width_and_occupancy(self):
        raw = image()
        evidence = link.check_literals(raw, GAPS, b'abc' + ARRAY, [G])['0x412305']
        self.assertEqual((evidence['rva'], evidence['unlisted_offset'], evidence['words']), ('0x12350', 3, 3))
        for offset in (0x12301, 0x12302, 0x12303, 0x12304, 0x12307, 0x12308, 0x1235b):
            changed = raw.copy()
            changed[offset] ^= 1
            with self.subTest(offset=offset), self.assertRaises(ValueError):
                link.check_literals(changed, GAPS, b'abc' + ARRAY, [G])
        for gap, blob, g in ((GAPS, b'abc' + ARRAY[::-1], G),
                             (GAPS.replace(b'0x41235c', b'0x412358'), b'abc' + ARRAY, G),
                             (GAPS, b'abc' + ARRAY, G._replace(targets=(0x412320, 0x41230c, 0x41230c)))):
            with self.assertRaises(ValueError):
                link.check_literals(raw, gap, blob, [g])

    def test_only_selected_jmp_loses_stop(self):
        expected = SITES.replace(b'JMP\tstop\t\tindirect-or-local-branch', b'JMP\tswitch\t\t', 1)
        pin, counts, stops = link.sites(SITES, [G])
        self.assertEqual(pin, digest(expected))
        self.assertEqual(counts, {'native': 2, 'branch': 1, 'switch': 1, 'service': 1, 'stop': 1})
        self.assertEqual(stops, {'indirect-or-local-branch': 1})
        for old, new in ((b'\tbranch\t0x412330', b'\tbranch\t0x412320'), (b'0x412320\t5', b'0x412321\t5'),
                         (b'0x412300\tADD', b'0x413000\tADD'), (b'JMP\tstop', b'JMP\tbranch')):
            with self.subTest(old=old), self.assertRaises(ValueError):
                link.sites(SITES.replace(old, new), [G])

    def test_multiple_sites_clear_one_owner(self):
        data = (b'entry_va\tname\tthunk\tname_source\tbody_byte_count\tinclusive_ranges\tinstructions\tops\tstops\n'
                b'00412300\tFUN_00412300\t0\tDEFAULT\t128\t00412300-0041237f\t40\t124\t2\n'
                b'00412400\tFUN_00412400\t0\tDEFAULT\t32\t00412400-0041241f\t9\t55\t3\n')
        pair = [G, G._replace(pc=0x412370)]
        self.assertEqual(link.functions(data, pair), (digest(data.replace(b'\t2\n', b'\t0\n')), 1))
        with self.assertRaises(ValueError):
            link.functions(data.replace(b'\t0\tDEFAULT', b'\t1\tDEFAULT'), pair)

    def test_single_return_with_ordered_repeats(self):
        prefix = b'case 0x412305:\n// guest 0x412305 size=7 ops=4 kind='
        stop = (prefix + b'stop\nreturn stop(0x412305,"JMP","indirect-or-local-branch"); // ' +
                link.jump_graph(G).encode() + b'\n')
        switch = prefix + b'switch\nreturn table_branch<0x41230c,0x412320,0x41230c>(m,0x412305,0x412300,0x8);\n'
        tail = b'case 0x41230c:\nreturn ret(m,0x41230c,1,0);\n'
        self.assertEqual(link.band_hash(stop + tail, [G]), digest(switch + tail))
        for bad in (stop + stop, stop.replace(b'"LOAD"', b'"COPY"'), stop.replace(b'kind=stop', b'kind=switch')):
            with self.assertRaises(ValueError):
                link.band_hash(bad, [G])

    def test_post_cannot_invent_producer_pins(self):
        with TemporaryDirectory() as temp:
            root = Path(temp)
            directory = root / 'tools/lift/whole'
            directory.mkdir(parents=True)
            (directory / 'generate.py').write_bytes(b'candidate generator')
            (directory / 'switch_calls.py').write_bytes(b'candidate matcher')
            old = {'tools/lift/whole/generate.py': digest(b'old generator')}
            for generator, matcher in ((None, link.MATCHER), (digest(b'old generator'), link.MATCHER),
                                       (digest(b'approved generator'), link.MATCHER),
                                       (digest(b'candidate generator'), digest(b'candidate matcher'))):
                with self.subTest(generator=generator), self.assertRaises(ValueError):
                    link.compiler_inputs(root, old, HEADER + ROW, generator, matcher)

    def test_self_receipted_post_changes_still_fail(self):
        files = {'services.tsv': b'old service', 'program.cpp': b'old edges', 'bands/b.cpp': b'exact switches',
                 'switches.tsv': HEADER + ROW,
                 'sites.tsv': SITES.replace(b'JMP\tstop\t\tindirect-or-local-branch', b'JMP\tswitch\t\t', 1)}
        expected = {k: digest(v) for k, v in files.items()}
        catalog = {'inputs': {'compiler': {'producer': 'old'}}}

        def publish(path, values, meta):
            for key, value in values.items():
                (path / key).write_bytes(value)
            receipt = {**meta, 'files': {k: digest(v) for k, v in values.items()}}
            raw = (json.dumps(receipt, indent=2, sort_keys=True) + '\n').encode()
            (path / 'generated.json').write_bytes(raw)
            return digest(raw)

        with TemporaryDirectory() as temp:
            root = Path(temp)
            (root / 'bands').mkdir()
            pin = publish(root, files, catalog)
            self.assertEqual(link.publication(root, catalog, expected, HEADER + ROW), pin)
            mutations = {k: v + b'!' for k, v in files.items()}
            mutations['bands/service.hpp'] = b'shadow'
            for key, value in mutations.items():
                publish(root, {**files, key: value}, catalog)
                with self.subTest(key=key), self.assertRaises(ValueError):
                    link.publication(root, catalog, expected, HEADER + ROW)
                if key not in files:
                    (root / key).unlink()
            publish(root, files, {'inputs': {'compiler': {'producer': 'different'}}})
            with self.assertRaises(ValueError):
                link.publication(root, catalog, expected, HEADER + ROW)


if __name__ == '__main__':
    unittest.main()
