"""Write generate.patch against the current generator and check interning; edits nothing in the repo."""
import difflib, hashlib, sys
from pathlib import Path
O = Path(__file__).resolve().parent
R = Path('C:/Users/z/fun/Storm-Hawks-Skyrace')
G = R / 'tools/lift/whole/generate.py'
raw = G.read_bytes()
old = raw.decode('utf-8').replace('\r\n', '\n')
new = old
for a, b in (('import compare_shape\n', 'import compare_shape\nimport convert_shape\n'),
             ("            elif (form in fp_register.FORMS and size == 2 and\n",
              "            elif form in convert_shape.FORMS:\n"
              "                name, args = self.ops.intern(size, form, convert_shape.lower(row, self.image, widths))\n"
              "            elif (form in fp_register.FORMS and size == 2 and\n"),
             ('#include "compare_service.hpp"\\n', '#include "compare_service.hpp"\\n#include "float_convert.hpp"\\n'),
             ('fp_register, compare_shape, fp_arithmetic,', 'fp_register, compare_shape, convert_shape, fp_arithmetic,')):
    assert new.count(a) == 1, a
    new = new.replace(a, b)
compile(new, 'generate.py', 'exec')     # syntax only
name = 'tools/lift/whole/generate.py'
(O / 'generate.patch').write_text(''.join(difflib.unified_diff(
    old.splitlines(True), new.splitlines(True), 'a/' + name, 'b/' + name)), newline='\n')
print('base generate.py', hashlib.sha256(raw).hexdigest(), 'crlf' if b'\r\n' in raw else 'lf')

sys.path[:0] = [str(O), str(R / 'tools'), str(R / 'tools/lift/whole'), str(R / 'tools/lift/integer'), str(R / 'tools/offline')]
import generate
ops = generate.Operations()
calls = {}
for line in (O / 'sites.tsv').read_text().splitlines()[1:]:
    va, _, size, form, _, _, body = line.split('\t')
    fn, args = ops.intern(int(size), form, [body])
    calls[va] = fn, args
print('interned sites', len(calls), 'functions', len(ops.functions))
for form in ('CVTSI2SS', 'CVTTSS2SI'):
    for part in ('_reg(', '_mem('):
        print(next(s for s in ops.functions.values() if form in s and part in s))
