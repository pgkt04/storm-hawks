"""Static audit only: inventory, typed record framing, source provenance and two PE slices.

python -I -B audit_evidence.py --repo REPO --output REPORT.json
Needs local pinned Git objects, Wave-0 caches and installed Capstone. Does not
import, compile, deserialize into executable objects, or run any package code.
"""
import argparse
import csv
import hashlib
import io
import json
import os
import re
import struct
import subprocess
from collections import Counter
from dataclasses import dataclass
from pathlib import Path

from capstone import Cs, CS_ARCH_X86, CS_MODE_32

PIN = '913311e027f30ba27b887cb5a66569b8ffe7329d'
HIST = '8c50cf4b7f66793f8f9cbabc1172538b0a606980'
FIRST = '7fdeec9101628ed7d3707bfc28f17f817704d607'
DEV = 'Storm Hawks Sky Race/dev/'
RES = DEV + 'res/'
LIB = DEV + 'big_res_packed/'
CHAR = 'entities/client/Bitcasters/CharacterModel.pyc'
W0 = 'runs/sho-wave0-913311e'
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'


def require(ok, detail):
    if not ok:
        raise ValueError(detail)


def sha(data):
    return hashlib.sha256(data).hexdigest()


def git(repo, *args, data=None):
    env = dict(os.environ, GIT_NO_LAZY_FETCH='1', GIT_NO_REPLACE_OBJECTS='1', GIT_TERMINAL_PROMPT='0')
    return subprocess.run(['git', '--no-optional-locks', '-C', str(repo), *args],
                          env=env, input=data, stdout=subprocess.PIPE, check=True, timeout=60).stdout


def script_tree(repo, rev):
    entries = {}
    for line in git(repo, 'ls-tree', '-rz', rev, '--', DEV).split(b'\0'):
        if not line:
            continue
        fields, name = line.split(b'\t', 1)
        if name.endswith((b'.py', b'.pyc')):
            mode, kind, oid = fields.split()
            require(mode == b'100644' and kind == b'blob', name)
            entries[name.decode('utf-8')] = oid.decode('ascii')
    return entries


def blobs(repo, oids):
    ids = sorted(set(oids))
    raw = io.BytesIO(git(repo, 'cat-file', '--batch', data=('\n'.join(ids) + '\n').encode('ascii')))
    out = {}
    for oid in ids:
        found, kind, size = raw.readline().split()
        require((found.decode('ascii'), kind) == (oid, b'blob'), oid)
        b = raw.read(int(size))
        require(len(b) == int(size) and raw.read(1) == b'\n', oid)
        out[oid] = b
    require(not raw.read(1), 'unexpected batch suffix')
    return out


@dataclass
class Code:
    start: int
    args: int
    flags: int
    byte_count: int
    name: str
    varnames: tuple
    constants: tuple


@dataclass
class Scalar:
    tag: str
    start: int
    value: object


class Records:
    """Inert reader for the record variants used by these pinned 106 files only."""
    def __init__(self, b):
        self.b, self.i, self.refs = b, 8, []

    def take(self, n):
        start = self.i
        require(0 <= n <= len(self.b) - start, f'bad field at {start:#x}')
        self.i += n
        return self.b[start:self.i]

    def i32(self):
        return int.from_bytes(self.take(4), 'little', signed=True)

    def node(self, depth=0):
        require(depth <= 60, 'record depth')
        at = self.i
        t = self.take(1).decode('ascii')
        if t in ('s', 't', 'u'):
            b = self.take(self.i32())
            if t == 't':
                self.refs.append(b)
            return b if t != 'u' else Scalar(t, at, b)
        if t == 'R':
            n = self.i32()
            require(0 <= n < len(self.refs), 'interned string reference')
            return self.refs[n]
        if t == '(':
            n = self.i32()
            require(0 <= n <= len(self.b) - self.i, 'tuple size')
            return tuple(self.node(depth + 1) for _ in range(n))
        if t == 'c':
            args, _, _, flags = struct.unpack('<4i', self.take(16))
            code, consts, _, names, _, _, _, name = (self.node(depth + 1) for _ in range(8))
            self.take(4)
            self.node(depth + 1)  # line table
            return Code(at, args, flags, len(code), name.decode('ascii'), names, consts)
        if t == 'i':
            return Scalar(t, at, self.i32())
        if t == 'l':
            n = self.i32()
            digits = self.take(abs(n) * 2)
            v = sum(x << (15 * i) for i, (x,) in enumerate(struct.iter_unpack('<H', digits)))
            return Scalar(t, at, -v if n < 0 else v)
        if t in ('N', 'T', 'F', '.'):
            return Scalar(t, at, None)
        if t in ('I', 'g', 'y'):
            return Scalar(t, at, self.take(16 if t == 'y' else 8))
        if t in ('f', 'x'):
            return Scalar(t, at, tuple(self.take(self.take(1)[0]) for _ in range(2 if t == 'x' else 1)))
        raise ValueError(f'unsupported record {t!r} at {at:#x}')


def walk(code, path=(), names=()):
    yield path, names + (code.name,), code
    for k, c in enumerate(code.constants):
        if isinstance(c, Code):
            yield from walk(c, path + (k,), names + (code.name,))


def name_counts(paths):
    py = {p for p in paths if p.endswith('.py')}
    pyc = {p[:-1] for p in paths if p.endswith('.pyc')}
    return dict(py=len(py), pyc=len(pyc), exact_sibling_pairs=len(py & pyc),
                py_only=sorted(py - pyc), pyc_only=len(pyc - py))


def audit_scripts(repo, cache):
    trees = {r: script_tree(repo, r) for r in [PIN, HIST, FIRST]}
    current = trees[PIN]
    pycs = {p[len(RES):]: oid for p, oid in current.items() if p.startswith(RES) and p.endswith('.pyc')}
    selection = list(csv.DictReader((cache/'source-selection.tsv').read_text('utf-8').splitlines(), delimiter='\t'))
    rows = {r['pyc_relative_to_dev_res']: r for r in selection}
    require(len(rows) == len(selection) and set(pycs) == set(rows), 'selected path set differs')
    # Inventory key-named files by tree identity only: do not open their bodies.
    excluded = {p for p in pycs if Path(p).stem.casefold() in {'key', 'keys'}}
    ids = [oid for p, oid in pycs.items() if p not in excluded]
    for p, row in rows.items():
        rev = {PIN[:7]: PIN, HIST[:7]: HIST}[row['source_revision']]
        oid = trees[rev][RES + p[:-1]]
        require(oid == row['source_blob'], 'source not at claimed tree/path: ' + p)
        if p not in excluded:
            ids.append(oid)
    data = blobs(repo, ids)
    inventory = json.loads((cache/'PythonO_modules.json').read_bytes())
    inv = {m['pyc']: m for m in inventory['modules']}
    require(inventory['revision'] == PIN and set(inv) == set(rows) and len(inv) == len(inventory['modules']), 'inventory set')
    object_counts, selection_counts = Counter(), Counter()
    scope_duplicates, proof_human, doc_control, control_constant = [], {}, {}, None
    ignored_docstring_counts = {}
    for p in sorted(rows):
        row, m = rows[p], inv[p]
        require(m['git_blob'] == pycs[p], 'cached inventory references another revision: ' + p)
        if p in excluded:
            source = m['source']['compare'] if row['source_revision'] == PIN[:7] else m['best_historical_source']
            require(source['verdict'] == row['static_comparison'], 'cached projection differs: ' + p)
            selection_counts[(row['source_revision'], row['static_comparison'], row['bytecode_equivalence'])] += 1
            if source['n_docstrings_whitespace_only_difference']:
                ignored_docstring_counts[p] = source['n_docstrings_whitespace_only_difference']
            continue
        pyc, src = data[pycs[p]], data[row['source_blob']]
        require(sha(src) == row['source_sha256'] and sha(pyc) == row['pyc_sha256'] == m['sha256'], p)
        require(pyc[:4] == bytes.fromhex('b3f20d0a'), 'unexpected magic: ' + p)
        reader = Records(pyc)
        root = reader.node()
        require(isinstance(root, Code) and reader.i == len(pyc), 'incomplete root: ' + p)
        n = size = 0
        named = Counter()
        for path, ancestry, c in walk(root):
            n += 1
            size += c.byte_count
            if c.name == '<module>':
                kind = 'module'
            elif c.name.startswith('<'):
                kind = 'anonymous'
            else:
                kind = 'function' if c.flags & 1 else 'class'
            object_counts[kind] += 1
            if kind != 'anonymous':
                named[ancestry] += 1
            if p == CHAR and c.name == 'HumanCharacter':
                decl = re.search(rb'(?m)^ *def HumanCharacter\s*\(([^)\r\n]*)\)', src)
                require(decl, 'source declaration')
                argnames = [q.strip().split(b'=')[0].decode('ascii') for q in decl[1].split(b',')]
                proof_human = dict(pyc_code_object_offset=hex(c.start), co_consts_index_path=list(path),
                                   pyc_argcount=c.args, pyc_parameter_names=[v.decode('ascii') for v in c.varnames[:c.args]],
                                   selected_source_parameter_count=len(argnames), selected_source_parameter_names=argnames,
                                   selected_source_blob=row['source_blob'], pyc_blob=pycs[p],
                                   source_line=src.count(b'\n', 0, decl.start()) + 1)
            if p == 'entities/client/Bitcasters/GUI/Button.pyc' and ancestry == ('<module>', 'Button', '__init__'):
                text = src.replace(b'\r\n', b'\n').replace(b'\r', b'\n')
                # Scope by class, then its first unprefixed, unescaped ASCII docstring
                # below __init__. Interior indentation of a triple literal is data.
                start = text.index(b'\nclass Button(') + 1
                end = text.index(b'\nclass ', start)
                match = re.search(rb'(?m)^    def __init__\([^\n]+\):\n        """([\s\S]*?)"""', text[start:end])
                require(match is not None, 'Button constructor source docstring')
                actual, literal = c.constants[0], match[1]
                require(isinstance(actual, bytes) and literal.isascii() and b'\\' not in literal, 'unsupported literal')
                require(actual != literal and actual.split() == literal.split(), 'docstring control changed')
                first = next(i for i in range(min(len(actual), len(literal))) if actual[i] != literal[i])
                doc_control = dict(pyc=p, selected_source_blob=row['source_blob'], pyc_blob=pycs[p],
                                   code_object_index_path=list(path), code_object_offset=hex(c.start), co_consts_index=0,
                                   source_line=text.count(b'\n', 0, start + match.start(1)) + 1,
                                   source_length=len(literal), original_constant_length=len(actual),
                                   source_sha256=sha(literal), original_constant_sha256=sha(actual),
                                   first_different_byte_index=first, source_byte=literal[first], original_byte=actual[first],
                                   whitespace_token_sequence_equal=True, exact_constant_equal=False,
                                   label=row['static_comparison'])
            if not control_constant:
                for k, v in enumerate(c.constants):
                    if isinstance(v, Scalar) and v.tag == 'i' and 0 <= v.value < 32768:
                        control_constant = dict(pyc=p, code_object_index_path=list(path), co_consts_index=k,
                                                field_offset=hex(v.start), value=v.value, input_tag='i', synthetic_alternate_tag='l')
                        break
        require((n, size) == (m['code_objects'], m['code_bytes']), 'per-file framing mismatch: ' + p)
        object_counts['bytecode_bytes'] += size
        object_counts['distinct_named_scopes_including_root'] += len(named)
        scope_duplicates.extend([dict(pyc=p, scope='.'.join(name), occurrences=v) for name, v in named.items() if v > 1])
        verdict = row['static_comparison']
        selected_current = row['source_revision'] == PIN[:7]
        rec = m['source'] if selected_current else m['best_historical_source']
        require(rec['git_blob'] == row['source_blob'] and (rec['sha256_blob'] if selected_current else rec['sha256']) == sha(src),
                'comparison label not bound to selected source: ' + p)
        source = rec['compare'] if selected_current else rec
        require(source['verdict'] == verdict, 'cache comparison label disagreement: ' + p)
        if source['n_docstrings_whitespace_only_difference']:
            ignored_docstring_counts[p] = source['n_docstrings_whitespace_only_difference']
        selection_counts[(row['source_revision'], verdict, row['bytecode_equivalence'])] += 1
    require(proof_human and proof_human['pyc_argcount'] != proof_human['selected_source_parameter_count'], 'stale arity control not detected')
    require(doc_control and control_constant, 'missing parity insensitivity controls')
    val = control_constant['value']
    i = Records(b'\0'*8 + b'i' + struct.pack('<i', val)).node()
    l = Records(b'\0'*8 + b'l' + struct.pack('<iH', 1, val)).node()
    projected = lambda atom: (type(atom.value).__name__, repr(atom.value))
    require(i.tag != l.tag and projected(i) == projected(l), 'typed literal control')
    control_constant.update(type_projection_equal=True, typed_constant_equal=False,
                            authority='synthetic scalar records only; not a package code edit or a compiler comparison')
    harvest = {}
    for rev, tree in trees.items():
        found = {p: tree[RES + p[:-1]] for p in pycs if RES + p[:-1] in tree}
        wrong = [dict(pyc=p, observed=found[p], selected=rows[p]['source_blob']) for p in sorted(found) if found[p] != rows[p]['source_blob']]
        harvest[rev] = dict(path_hits=len(found), selected_blob_at_path=len(found) - len(wrong),
                            missing=sorted(set(pycs) - found.keys()) if rev != PIN else None,
                            different_blob=wrong)
    return dict(tree_counts={root: name_counts([p[len(root):] for p in current if p.startswith(root)]) for root in [RES, LIB]},
                other_dev_loose_paths=sorted(p for p in current if not p.startswith((RES, LIB))),
                selection_paths=len(rows), verified_selected_source_tree_path_blob=len(rows), verified_pyc_tree_path_blob=len(rows),
                verified_pyc_body_sha256=len(rows)-len(excluded), verified_source_body_sha256=len(rows)-len(excluded),
                excluded_body_paths={p:{k:inv[p][k] for k in ('code_objects','code_bytes','functions','classes')} for p in sorted(excluded)},
                selection_matrix=[dict(revision=r, projection=s, compiler_comparison=b, n=n) for (r, s, b), n in sorted(selection_counts.items())],
                per_snapshot_against_pinned_selection=harvest, independently_framed_objects=object_counts,
                duplicate_named_scopes=scope_duplicates, stale_arity_control=proof_human,
                exact_docstring_control=doc_control, cached_ignored_docstring_counts=ignored_docstring_counts,
                type_normalization_control_anchor=control_constant)


def rne_integer(x, precision):
    """Nearest-even for integers in the finite binary domain of this one vector."""
    mag = abs(x)
    unit = 1 << max(0, mag.bit_length() - precision)
    q, rem = divmod(mag, unit)
    q += rem * 2 > unit or (rem * 2 == unit and q % 2 == 1)
    return (-1 if x < 0 else 1) * q * unit


def fold_terms(values, precision):
    n = values[0]
    for x in values[1:]:
        n = rne_integer(n + x, precision)
    return n


def audit_pilot(repo, cache):
    image = (repo / DEV / 'game/sho.exe').read_bytes()
    require(sha(image) == IMAGE, 'wrong working PE image')
    pe = struct.unpack_from('<I', image, 60)[0]
    machine, count = struct.unpack_from('<HH', image, pe + 4)
    opt_size = struct.unpack_from('<H', image, pe + 20)[0]
    base = struct.unpack_from('<I', image, pe + 52)[0]
    require(image[pe:pe+4] == b'PE\0\0' and machine == 0x14c and struct.unpack_from('<H', image, pe+24)[0] == 0x10b, 'expected PE32 i386')
    table = pe + 24 + opt_size
    sections = [(v, min(vs, fs), off) for name, vs, v, fs, off in
                (struct.unpack_from('<8s4I', image, table + 40*i) for i in range(count)) if name.rstrip(b'\0') == b'.text']
    export = json.loads((cache/'x87-static-pilot.json').read_bytes())
    require(export['input']['sha256'] == IMAGE, 'export image identity')
    registers = {int(addr.split(':')[1], 16): name for name, addr, _ in json.loads((cache/'x87-registers.json').read_bytes())}
    decoder, units, fp_regs = Cs(CS_ARCH_X86, CS_MODE_32), [], set()
    add_esp = {}
    for u in export['units']:
        a, b = int(u['start'], 16), int(u['end_exclusive'], 16)
        offsets = [off + a - base - v for v, n, off in sections if v <= a-base < b-base <= v+n]
        require(len(offsets) == 1, 'not backed by exactly one raw text slice')
        off = offsets[0]
        piece = image[off:off+b-a]
        require(sha(piece) == u['sha256'], 'unit digest')
        ins = list(decoder.disasm(piece, a))
        require(len(ins) == len(u['instructions']) and sum(i.size for i in ins) == len(piece), 'decode coverage')
        ops, mnemonics = Counter(), Counter()
        for i, exported in zip(ins, u['instructions']):
            require((i.address, i.size, sha(i.bytes), i.mnemonic.upper()) ==
                    (int(exported['va'],16), exported['bytes'], exported['sha256'], exported['mnemonic']), f'instruction identity: {i.address:#x}')
            mnemonics[i.mnemonic] += 1
            if i.address == 0x6634eb:
                require(i.mnemonic == 'add' and i.op_str == 'esp, 0x10', 'ADD ESP control operand')
                outs = [op['out'] for op in exported['ops'] if op.get('out') and op['out'][0] == 'register']
                writes = sorted(registers[int(e[1],16)] for e in outs)
                require(writes == ['CF', 'ESP', 'OF', 'PF', 'SF', 'ZF'], 'update side-effect control for new export')
                add_esp = dict(va=hex(i.address), instruction='ADD ESP,0x10', raw_ir_explicit_register_writes=writes,
                               x86_defined_arithmetic_flags=['CF','PF','AF','ZF','SF','OF'], incoming_AF=1,
                               x86_spec_outgoing_AF=0, unmodeled_preserve_outgoing_AF=1,
                               authority='SPEC_VECTOR: adding zero in low nibble cannot carry to bit 4')
            for op in exported['ops']:
                ops[op['op']] += 1
                if i.mnemonic.startswith('f'):
                    for e in [op.get('out'), *op['inputs']]:
                        if e and e[0] == 'register':
                            fp_regs.add(registers[int(e[1],16)])
        units.append(dict(start=hex(a), end_exclusive=hex(b), file_offset=hex(off), span_sha256=sha(piece),
                          containing_function=u['function_va'], bytes=b-a, instructions=len(ins), mnemonics=mnemonics,
                          raw_ir_ops=sum(ops.values()), raw_ir_op_classes=ops))
    require([u['start'] for u in units] == ['0x6027a0','0x6634d2'], 'unexpected pilot set')
    pseudo = (cache.parent/'pseudocode/006027a0.pseudo.c').read_bytes()
    # These orders are read from the pinned disassembly and displayed C expression,
    # respectively. This is specification arithmetic, not an emulator or compiled C.
    require(sha(pseudo) == 'b72ae35d00f908b965cc22a301a15e10d6af96fef2b283b42a8c1c6507777df5', 'pseudocode changed')
    terms = [1 << 68, -(1 << 68), 1, 1]
    predictions = {str(pc): dict(descending=fold_terms(terms[::-1], pc), ascending=fold_terms(terms, pc)) for pc in (24,53,64)}
    require(all(v == dict(descending=0, ascending=2) for v in predictions.values()), 'order discriminator')
    return dict(image_sha256=IMAGE, image_base=hex(base), units=units, fp_site_ir_registers=sorted(fp_regs),
                add_af_control=add_esp,
                order_control=dict(authority='SPEC_VECTOR; not an observation', b32_A=['2^68','-2^68','1','1'],
                                   b32_B=['1']*4, rounding='nearest-even, masked exceptions', per_precision=predictions,
                                   pseudocode_sha256=sha(pseudo)))


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--repo', required=True, type=Path)
    p.add_argument('--output', required=True, type=Path)
    a = p.parse_args()
    cache = a.repo / W0 / 'output'
    report = dict(revision=PIN, script=audit_scripts(a.repo, cache), pilot=audit_pilot(a.repo, cache),
                  inputs={n:sha((cache/n).read_bytes()) for n in ['source-selection.tsv','PythonO_modules.json','x87-static-pilot.json','x87-registers.json']})
    a.output.write_text(json.dumps(report, indent=2, sort_keys=True) + '\n', encoding='utf-8', newline='\n')


if __name__ == '__main__':
    main()
