"""Synthetic source coordinates only; a held caller is not a runnable edge."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/whole'))
from helper_views import references


class HelperOrigins(unittest.TestCase):
    parent = {'0x103': ('0x100', 4), '0x108': ('0x100', 5), '0x208': ('0x200', 12)}
    helpers = {'0x300': ('0x300', 34), '0x307': ('0x300', 42), '0x400': ('0x400', 110)}
    edges = [dict(layer='43', entry='0x100', pc='0x103', target='0x300'),
             dict(layer='43', entry='0x100', pc='0x108', target='0x300'),
             dict(layer='43', entry='0x200', pc='0x208', target='0x400'),
             dict(layer='44', entry='0x300', pc='0x307', target='0x400')]

    def test_two_callers_and_a_nested_reference_keep_exact_line_numbers(self):
        targets, links = references({'0x100'}, self.edges, self.parent, self.helpers)
        self.assertEqual(targets, {'0x300', '0x400'})
        self.assertEqual([(x['source_line'], x['target_line']) for x in links], [(4, 34), (5, 34), (42, 110)])
        _, single = references({'0x200'}, self.edges, self.parent, self.helpers)
        self.assertEqual([x['pc'] for x in single], ['0x208'])

    def test_foreign_or_interior_keys_do_not_acquire_a_source(self):
        with self.assertRaisesRegex(ValueError, 'no detached'):
            references({'0x300'}, self.edges, self.parent, self.helpers)
        for bad in (dict(pc='0x208'), dict(target='0x307'), dict(layer='42')):
            with self.subTest(change=bad), self.assertRaises(ValueError):
                references({'0x100'}, [self.edges[0] | bad], self.parent, self.helpers)


if __name__ == '__main__':
    unittest.main()
