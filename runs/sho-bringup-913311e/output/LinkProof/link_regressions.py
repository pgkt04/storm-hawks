"""Exercise trusted check_link-compatible parsers with tiny, synthetic metadata only."""
import argparse
from collections import Counter
import importlib.util
import json
from pathlib import Path
import tempfile


KERNEL = 'KERNEL32.dll'
HEAP = 'api-ms-win-crt-heap-l1-1-0.dll'
# Test policy, not a policy for any executable. Never discover this from the candidate.
DIRECT = ((KERNEL, ('Sleep', 'CloseHandle')), (HEAP, ('malloc',)))
APPROVED = dict(DIRECT)
CODE, INIT, EXEC, READ, WRITE = 0x20, 0x40, 0x20000000, 0x40000000, 0x80000000
BITS = ((CODE, 'IMAGE_SCN_CNT_CODE'), (INIT, 'IMAGE_SCN_CNT_INITIALIZED_DATA'),
        (EXEC, 'IMAGE_SCN_MEM_EXECUTE'), (READ, 'IMAGE_SCN_MEM_READ'), (WRITE, 'IMAGE_SCN_MEM_WRITE'))
TEXT = ('.text', 0x1000, 0x600, CODE | READ | EXEC)
RDATA = ('.rdata', 0x3000, 0x600, INIT | READ)
DATA = ('.data', 0x4000, 0x200, INIT | READ | WRITE)
SECTIONS = (TEXT, RDATA, DATA)
ENTRY = 'fn_00401000'
FUNCTION = 'fn_00402000'
PART = 'part_00401020'
ORPHAN = 'orphan_00401100'
OP1, OP2 = 'op_NOP_a000000000000001', 'op_ADD_a000000000000002'
NAMES = (ENTRY, PART, ORPHAN, FUNCTION, OP1, OP2)
BAND, OPS, PROGRAM = 'bands/00400000.cpp', 'operations/a.cpp', 'program.cpp'
SOURCES = (BAND, OPS, PROGRAM)
DELAY_TABLE = ('DelayImport {\n  Name: KERNEL32.dll\n  Attributes: 0x1\n'
               '  Import {\n    Symbol: Sleep (0)\n    Address: 0x3420\n  }\n}\n')


def section(i, name, va, size, flags):
    named_flags = ''.join(f'      {label} (0x{bit:X})\n' for bit, label in BITS if flags & bit)
    return (f'  Section {{\n    Number: {i}\n    Name: {name} ({name.encode().ljust(8, bytes(1)).hex(" ").upper()})\n'
            f'    VirtualSize: 0x{size:X}\n    VirtualAddress: 0x{va:X}\n    RawDataSize: {size}\n'
            f'    Characteristics [ (0x{flags:X})\n{named_flags}    ]\n  }}\n')


def headers(direct=DIRECT, sections=SECTIONS, entry=0x1000, delay=(0, 0), bound=(0, 0), extra='',
            declared=None, directory=None):
    count = len(sections) if declared is None else declared
    import_rva, import_size = directory if directory is not None else (0x3000, 20 * (len(direct) + 1))
    tables = []
    for i, (dll, syms) in enumerate(direct):
        symbols = ''.join(f'  Symbol: {s} ({n})\n' for n, s in enumerate(syms))
        tables.append(f'Import {{\n  Name: {dll}\n  ImportLookupTableRVA: 0x{0x3100 + 0x40 * i:X}\n'
                      f'  ImportAddressTableRVA: 0x{0x3200 + 0x40 * i:X}\n{symbols}}}\n')
    return ('\nFile: synthetic.exe\nFormat: COFF-x86-64\nArch: x86_64\nAddressSize: 64bit\n'
            f'ImageFileHeader {{\n  Machine: IMAGE_FILE_MACHINE_AMD64 (0x8664)\n  SectionCount: {count}\n}}\n'
            f'ImageOptionalHeader {{\n  Magic: 0x20B\n  AddressOfEntryPoint: 0x{entry:X}\n  DataDirectory {{\n'
            f'    ImportTableRVA: 0x{import_rva:X}\n    ImportTableSize: 0x{import_size:X}\n'
            f'    BoundImportRVA: 0x{bound[0]:X}\n    BoundImportSize: 0x{bound[1]:X}\n'
            f'    DelayImportDescriptorRVA: 0x{delay[0]:X}\n    DelayImportDescriptorSize: 0x{delay[1]:X}\n'
            '  }\n}\nSections [\n' + ''.join(section(i, *s) for i, s in enumerate(sections, 1)) + ']\n'
            + ''.join(tables) + extra)


def pair_counts(result):
    return Counter((dll.casefold(), s) for dll, symbols in result.items() for s in symbols)


def image_cases():
    baseline = headers()
    yield 'direct-reviewed-pairs-and-rx-text-rw-data', baseline, APPROVED
    yield 'dll-case-insensitive-symbol-case-sensitive', headers(direct=((KERNEL.lower(), DIRECT[0][1]), DIRECT[1])), APPROVED
    yield 'descriptor-order-does-not-change-imports', headers(direct=tuple(reversed(DIRECT))), APPROVED
    yield 'text-entry-last-byte', headers(entry=0x15ff), APPROVED
    yield 'unknown-library', baseline.replace(KERNEL, 'WS2_32.dll'), None
    yield 'unknown-api-set-minor-version', baseline.replace('heap-l1-1-0', 'heap-l1-1-9'), None
    for forbidden in ('LoadLibraryW', 'GetProcAddress', 'CreateProcessA'):
        yield 'known-forbidden-' + forbidden, baseline.replace('Sleep (0)', forbidden + ' (0)'), None
    yield 'ordinary-symbol-misspelling-same-hint', baseline.replace('CloseHandle (1)', 'CloseHandel (1)'), None
    yield 'ordinary-symbol-wrong-case', baseline.replace('Sleep (0)', 'sleep (0)'), None
    yield 'reviewed-symbols-swapped-between-dlls', headers(direct=((KERNEL, ('malloc', 'CloseHandle')), (HEAP, ('Sleep',)))), None
    yield 'ordinal-only-among-named-imports', baseline.replace('CloseHandle (1)', '(17)'), None
    yield 'duplicate-descriptor-no-silent-overwrite', headers(direct=((KERNEL, ('Sleep',)), (KERNEL, ('CloseHandle',)), DIRECT[1])), None
    yield 'direct-record-without-directory', headers(directory=(0, 0)), None
    yield 'direct-directory-without-records', headers(direct=(), directory=(0x3000, 0x28)), None
    yield 'delay-directory-present', headers(delay=(0x3400, 0x40), extra=DELAY_TABLE), None
    yield 'delay-rva-only', headers(delay=(0x3400, 0)), None
    yield 'delay-size-only', headers(delay=(0, 0x40)), None
    yield 'delay-descriptor-contradicts-zero-directory', headers(extra=DELAY_TABLE), None
    yield 'delay-field-missing', baseline.replace('    DelayImportDescriptorSize: 0x0\n', ''), None
    yield 'contradictory-delay-fields', baseline.replace('    DelayImportDescriptorRVA: 0x0\n',
          '    DelayImportDescriptorRVA: 0x0\n    DelayImportDescriptorRVA: 0x3400\n'), None
    yield 'bound-directory-present', headers(bound=(0x3400, 0x28)), None
    yield 'bound-size-only', headers(bound=(0, 0x28)), None
    yield 'writable-executable-text', headers(sections=((*TEXT[:3], TEXT[3] | WRITE), RDATA, DATA)), None
    yield 'writable-executable-later-section', headers(sections=(TEXT, RDATA, (*DATA[:3], DATA[3] | EXEC))), None
    yield 'additional-rx-section', headers(sections=(*SECTIONS, ('.extra', 0x5000, 0x200, TEXT[3]))), None
    yield 'text-not-executable', headers(sections=((*TEXT[:3], TEXT[3] & ~EXEC), RDATA, DATA)), None
    yield 'omitted-section-record', headers(sections=(TEXT, DATA), declared=3), None
    yield 'entry-at-exclusive-text-end', headers(entry=0x1600), None
    yield 'entry-in-read-only-data', headers(entry=RDATA[1]), None
    yield 'wrong-architecture', baseline.replace('Arch: x86_64', 'Arch: i386'), None


def map_row(rva, size, alignment, payload):
    return f'{rva:08x} {size:08x} {alignment:5d} {payload}\n'


def symbol_row(rva, name):
    return map_row(rva, 0, 0, f'                whole::{name}(pcode::integer::Machine&, unsigned int)')


def link_map():
    def unit(addr, size, path):
        return map_row(addr, size, 16, '        CMakeFiles/skyrace-offline.dir/generated/' + path + '.obj:(.text)')
    return ('Address  Size     Align Out     In      Symbol\n' + map_row(0x1000, 0x600, 4096, '.text')
            + unit(0x1000, 0x80, BAND)
            + ''.join(symbol_row(0x1010 + i * 16, n) for i, n in enumerate(NAMES[:4]))
            + unit(0x1080, 0x40, OPS) + symbol_row(0x1080, OP1) + symbol_row(0x1090, OP2)
            + unit(0x10c0, 0x20, PROGRAM) + map_row(0x3000, 0x600, 4096, '.rdata'))


def map_cases():
    original = link_map()
    yield 'complete-generations-and-entry', original, True
    yield 'repeated-same-address-symbol', original.replace(symbol_row(0x1010, ENTRY), symbol_row(0x1010, ENTRY) * 2), True
    for name, addr in ((ENTRY, 0x1010), (PART, 0x1020), (ORPHAN, 0x1030), (FUNCTION, 0x1040), (OP2, 0x1090)):
        yield 'missing-' + name.split('_')[0] + f'-{addr:x}', original.replace(symbol_row(addr, name), ''), False
    for description, old, new in (
        ('wrong-fn-same-count', FUNCTION, 'fn_00402001'),
        ('wrong-part-address-same-count', PART, 'part_00401021'),
        ('wrong-orphan-role-same-count-and-address', ORPHAN, 'part_00401100'),
        ('wrong-op-body-name-same-count', OP2, 'op_ADD_a000000000000003'),
        ('wrong-op-mnemonic-same-body-suffix', OP2, 'op_SUB_a000000000000002'),
        ('ordinary-nongenerated-symbol-replaces-part', PART, 'ordinary_helper'),
        ('missing-translation-unit', 'generated/' + BAND, 'generated/bands/00410000.cpp'),
        ('host-unit-shares-generated-basename', 'generated/' + PROGRAM, 'whole/program.cpp'),
    ):
        yield description, original.replace(old, new), False
    yield 'same-symbol-two-rvas', original.replace(symbol_row(0x1010, ENTRY), symbol_row(0x1010, ENTRY) + symbol_row(0x1018, ENTRY)), False
    yield 'generated-symbol-landed-in-rdata', original.replace(symbol_row(0x1080, OP1), '') + symbol_row(0x3000, OP1), False
    yield 'generated-symbol-rva-outside-text', original.replace(symbol_row(0x1080, OP1), symbol_row(0x1600, OP1)), False


def write_manifest(directory):
    directory.mkdir()
    stats = {'entry': '0x401000', 'functions': 2, 'blocks': 4, 'instruction_bodies': 2, 'sources': SOURCES}
    (directory / 'program.json').write_text(json.dumps(stats), encoding='ascii')
    (directory / 'functions.tsv').write_text('entry_va\tname\n00401000\tfirst\n00402000\tsecond\n', encoding='ascii')
    (directory / 'link_symbols.txt').write_text('\n'.join(NAMES) + '\n', encoding='ascii')


def run(checker, scratch, pass_policy):
    observations = []

    def exercise(group, name, inspect, accepts, equivalent):
        try:
            actual = inspect()
        except ValueError as exc:
            outcome = 'rejected'
            ok = not accepts
            detail = str(exc)
        else:
            outcome = 'accepted'
            ok = accepts and equivalent(actual)
            detail = '' if ok or not accepts else 'wrong result fields'
        observations.append({'group': group, 'case': name, 'expected': 'accept' if accepts else 'reject',
                             'observed': outcome, 'pass': ok, 'detail': detail})

    for name, text, expected in image_cases():
        args = (text, APPROVED) if pass_policy else (text,)
        exercise('image', name, lambda: checker.inspect_imports(*args), expected is not None,
                 lambda result: pair_counts(result) == pair_counts(expected))

    with tempfile.TemporaryDirectory(dir=scratch) as tmp:
        directory, link = Path(tmp) / 'generated', Path(tmp) / 'synthetic.map'
        write_manifest(directory)
        for name, text, expected in map_cases():
            link.write_text(text, encoding='ascii')
            exercise('map', name, lambda: checker.inspect_map(directory, link), expected,
                     lambda r: (r['functions'], r['blocks'], r['operation_bodies'], int(r['entry'], 16),
                                int(r['entry_symbol_rva'], 16)) == (2, 4, 2, 0x401000, 0x1010))
        link.write_text(link_map(), encoding='ascii')
        for name, text, valid in (
            ('matching-map-and-pe-text-extents', headers(), True),
            ('valid-separate-extents-but-map-and-pe-disagree', headers(sections=((TEXT[0], TEXT[1], 0x800, TEXT[3]), RDATA, DATA)), False),
        ):
            def inspect():
                if pass_policy:
                    return checker.inspect_link(directory, link, text, APPROVED)
                # Same composition as W4 main, using only metadata and no subprocess or binary.
                return {**checker.inspect_map(directory, link), 'imports': checker.inspect_imports(text)}
            exercise('joint', name, inspect, valid,
                     lambda result: int(result['entry_symbol_rva'], 16) == 0x1010 and
                     pair_counts(result['imports']) == pair_counts(APPROVED))
    return observations


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--checker', type=Path, required=True, help='trusted local parser .py (not a binary)')
    cli.add_argument('--scratch', type=Path, required=True, help='existing scratch directory for synthetic text files')
    cli.add_argument('--pass-policy', action='store_true', help='use explicit policy and the joint inspect_link API')
    cli.add_argument('--report', type=Path, help='write a JSON observation for each case')
    args = cli.parse_args()
    spec = importlib.util.spec_from_file_location('candidate_checker', args.checker.resolve(strict=True))
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)  # Load user-selected trusted parser source; metadata is always data.
    observations = run(module, args.scratch, args.pass_policy)
    if args.report:
        args.report.write_text(json.dumps(observations, indent=2) + '\n', encoding='utf-8')
    failed = [r['case'] for r in observations if not r['pass']]
    print(json.dumps({'cases': len(observations), 'passed': len(observations) - len(failed), 'failed': failed}))
    return int(bool(failed))


if __name__ == '__main__':
    raise SystemExit(main())
