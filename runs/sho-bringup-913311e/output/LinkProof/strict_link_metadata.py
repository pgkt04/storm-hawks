"""Proposed W4 verifier for LLVM COFF readobj text and LLD map text. No execution or PE loading."""
import csv
import json
import re


LIBRARY = re.compile(r'(?:KERNEL32\.dll|api-ms-win-crt-[a-z0-9-]+\.dll)', re.ASCII | re.I)
FORBIDDEN = re.compile(r'^(?:CreateProcess|ShellExecute|WinExec|LoadLibrary|GetProcAddress|LdrLoadDll|WSA|socket$|'
                       r'connect$|Internet|WinHttp|URLDownload|system$|_wsystem|_popen|_w?exec|_w?spawn)', re.I)
# The pinned build profile expects exactly one executable section: non-writable .text.
CODE, EXEC, READ, WRITE = 0x20, 0x20000000, 0x40000000, 0x80000000
CHARACTERISTICS = ((CODE, 'IMAGE_SCN_CNT_CODE'), (EXEC, 'IMAGE_SCN_MEM_EXECUTE'),
                   (READ, 'IMAGE_SCN_MEM_READ'), (WRITE, 'IMAGE_SCN_MEM_WRITE'))
SYMBOL_NAME = re.compile(r'(?:(?:fn|part|orphan)_[0-9a-f]{8}|op_[A-Za-z0-9_]+_[0-9a-f]{16})')
SYMBOL_ROW = re.compile(r'whole::((?:fn|part|orphan|op)_[^\s(]+)\(')
MAP_ROW = re.compile(r'^([0-9a-fA-F]+)\s+([0-9a-fA-F]+)\s+\d+\s+(\S.*)$')
SECTION_ROW = re.compile(r'\.[\w$.-]+')
OBJECT_TEXT = '.cpp.obj:(.text)'


def values(lines, label):
    prefix = label + ':'
    for line in lines:
        stripped = line.lstrip()
        if stripped.startswith(prefix):
            yield stripped[len(prefix):].strip()


def one(lines, label):
    matches = list(values(lines, label))
    if len(matches) != 1:
        raise ValueError(f'expected exactly one {label} field')
    return matches[0]


def number(lines, label):
    value = one(lines, label)
    if not re.fullmatch(r'(?:0x[0-9A-Fa-f]+|[0-9]+)', value):
        raise ValueError(f'invalid {label}')
    return int(value, 16 if value.startswith('0x') else 10)


def records(lines, label):
    opening = label + ' {'
    start = None
    close = None
    for i, line in enumerate(lines):
        if line.strip() == opening:
            if start is not None:
                raise ValueError(f'nested {label} record')
            start = i + 1
            close = line[:len(line) - len(line.lstrip())] + '}'
        elif start is not None and line.rstrip() == close:
            yield lines[start:i]
            start = None
    if start is not None:
        raise ValueError(f'unterminated {label} record')


def executable_section(lines):
    count, text = 0, None
    for section in records(lines, 'Section'):
        count += 1
        name = one(section, 'Name').split(maxsplit=1)
        if not name:
            raise ValueError('missing section name')
        flags = [m[1] for line in section if (m := re.fullmatch(r'Characteristics \[ \((0x[0-9A-Fa-f]+)\)', line.strip()))]
        if len(flags) != 1:
            raise ValueError('missing or duplicate section characteristics')
        mask = int(flags[0], 16)
        for bit, label in CHARACTERISTICS:
            listed = any(line.lstrip().startswith(label + ' (') for line in section)
            if listed != bool(mask & bit):
                raise ValueError('inconsistent section characteristics')
        if name[0] == '.text' or mask & EXEC:
            if (text is not None or name[0] != '.text' or
                    mask & (CODE | EXEC | READ | WRITE) != (CODE | EXEC | READ)):
                raise ValueError('expected only read-execute .text')
            lo = number(section, 'VirtualAddress')
            size = min(number(section, 'VirtualSize'), number(section, 'RawDataSize'))
            if not size or lo + size > 1 << 32:
                raise ValueError('invalid executable extent')
            text = lo, lo + size
    if count != number(lines, 'SectionCount') or text is None:
        raise ValueError('missing section evidence')
    if not text[0] <= number(lines, 'AddressOfEntryPoint') < text[1]:
        raise ValueError('PE entry outside file-backed executable section')
    return text


def _image_metadata(text, approved):
    """approved: a separately reviewed {DLL: [case-sensitive names]} upper bound, never candidate metadata."""
    lines = text.splitlines()
    if one(lines, 'Arch') != 'x86_64' or one(lines, 'Format') != 'COFF-x86-64':
        raise ValueError('unexpected file architecture or format')
    for directory in ('BoundImport', 'DelayImportDescriptor'):
        if number(lines, directory + 'RVA') != 0 or number(lines, directory + 'Size') != 0:
            raise ValueError('unexpected bound or delay import directory')
    blocked_records = {'BoundImport {', 'BoundImportDescriptor {', 'DelayImport {', 'DelayImportDescriptor {'}
    if any(line.strip() in blocked_records for line in lines):
        raise ValueError('unexpected bound or delay import records')
    if not number(lines, 'ImportTableRVA') or not number(lines, 'ImportTableSize'):
        raise ValueError('missing direct import directory')
    text_extent = executable_section(lines)

    if not isinstance(approved, dict):
        raise ValueError('reviewed imports must be a mapping')
    allowed = {}
    for dll, names in approved.items():
        if (not isinstance(dll, str) or not LIBRARY.fullmatch(dll) or dll.lower() in allowed or
                not isinstance(names, (tuple, list, set, frozenset)) or not names or
                not all(isinstance(s, str) and s for s in names)):
            raise ValueError('invalid reviewed import inventory')
        allowed[dll.lower()] = frozenset(names)
    imports, seen = {}, set()
    for descriptor in records(lines, 'Import'):
        dll = one(descriptor, 'Name')
        key = dll.lower()
        if key not in allowed or key in seen:
            raise ValueError('unexpected or repeated direct import module')
        seen.add(key)
        symbols = []
        for raw in values(descriptor, 'Symbol'):
            m = re.fullmatch(r'([^()#\s]+) \([0-9]+\)', raw)
            if not m or m[1] not in allowed[key] or FORBIDDEN.match(m[1]):
                raise ValueError(f'unapproved named import for {dll}')
            symbols.append(m[1])
        if not symbols:
            raise ValueError('missing named imports')
        imports[dll] = symbols
    if not imports:
        raise ValueError('missing direct import records')
    return imports, text_extent


def inspect_imports(text, approved):
    return _image_metadata(text, approved)[0]


def manifest(directory, stats):
    # Independent of the linker map: written from compiler.blocks and compiler.used during generation.
    symbols = {}
    with (directory / 'link_symbols.txt').open(encoding='ascii') as file:
        for line in file:
            name = line.rstrip('\n')
            if not SYMBOL_NAME.fullmatch(name) or name in symbols:
                raise ValueError('invalid or duplicate generated symbol')
            symbols[name] = None
    with (directory / 'functions.tsv').open(encoding='utf-8') as file:
        entries = set()
        for row in csv.DictReader(file, delimiter='\t'):
            name = 'fn_' + row['entry_va']
            if name not in symbols or name in entries:
                raise ValueError('unknown or repeated function manifest entry')
            entries.add(name)
    functions = sum(n.startswith('fn_') for n in symbols)
    ops = sum(n.startswith('op_') for n in symbols)
    if (len(entries) != functions or functions != stats['functions'] or ops != stats['instruction_bodies'] or
            len(symbols) - ops != stats['blocks']):
        raise ValueError('inconsistent generated inventory counts')
    return symbols


def inspect_map(directory, link_map, *, expected_text=None):
    stats = json.loads((directory / 'program.json').read_bytes())
    symbols = manifest(directory, stats)
    text = None
    in_text = False
    linked = 0
    missing_units = {p + '.obj' for p in stats['sources']}
    generated_dir = '/' + directory.name + '/'
    with link_map.open(encoding='utf-8') as file:
        for line in file:
            row = MAP_ROW.match(line)
            if not row:
                continue
            payload = row[3]
            if payload.startswith('.') and SECTION_ROW.fullmatch(payload):
                in_text = payload == '.text'
                if in_text:
                    if text is not None:
                        raise ValueError('duplicate .text map output section')
                    lo, size = int(row[1], 16), int(row[2], 16)
                    text = lo, lo + size
            elif in_text and payload.endswith(OBJECT_TEXT):
                # CMake emits the output directory's path before generated/<source>.cpp.obj.
                path = payload.removesuffix(':(.text)').replace('\\', '/')
                _, sep, rel = ('/' + path).rpartition(generated_dir)
                if sep:
                    missing_units.discard(rel)
            elif payload.startswith('whole::') and (m := SYMBOL_ROW.match(payload)):
                name, rva = m[1], int(row[1], 16)
                if name not in symbols:
                    raise ValueError(f'unexpected generated symbol: {name}')
                if not in_text or not text[0] <= rva < text[1]:
                    raise ValueError(f'generated symbol outside map .text: {name}')
                if symbols[name] is None:
                    symbols[name] = rva
                    linked += 1
                elif symbols[name] != rva:
                    raise ValueError(f'ambiguous generated symbol: {name}')
    if expected_text is not None and text != expected_text:
        raise ValueError('map .text extent differs from PE file-backed .text')
    if linked != len(symbols):
        missing = next(s for s, rva in symbols.items() if rva is None)
        raise ValueError(f'missing generated symbol: {missing}')
    if missing_units:
        raise ValueError(f'missing generated input unit: {min(missing_units)}')
    entry = f"fn_{int(stats['entry'], 16):08x}"
    if entry not in symbols:
        raise ValueError('unknown guest entry')
    return {'functions': stats['functions'], 'blocks': stats['blocks'], 'operation_bodies': stats['instruction_bodies'],
            'entry': stats['entry'], 'entry_symbol_rva': f'0x{symbols[entry]:08x}'}


def inspect_link(directory, link_map, readobj_text, approved):
    imports, extent = _image_metadata(readobj_text, approved)
    return {**inspect_map(directory, link_map, expected_text=extent), 'imports': imports}
