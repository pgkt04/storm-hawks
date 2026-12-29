"""Run the test module detached from the repository layout, with the repo modules on the path."""
import sys, unittest
from pathlib import Path
O = Path(__file__).resolve().parent
R = Path('C:/Users/z/fun/Storm-Hawks-Skyrace')
sys.path[:0] = [str(O), str(R / 'tools/lift/integer'), str(R / 'tools/lift/whole')]
import test_convert_shape
r = unittest.TextTestRunner(verbosity=2).run(unittest.defaultTestLoader.loadTestsFromModule(test_convert_shape))
sys.exit(not r.wasSuccessful())
