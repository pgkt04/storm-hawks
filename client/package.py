"""Static release check: the shipped programs need Windows alone. Reads bytes; never loads an image."""
from hashlib import sha256
from itertools import chain
from pathlib import Path
import re
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1]/'tools'))
from offline.pe_imports import Image  # noqa: E402

PROGRAMS = ('SkyRace.exe', 'app/SkyClient.exe', 'app/SkyGuard.exe')
# Anything else must be linked in. A C runtime, Python and every network library are absent on purpose.
WINDOWS = frozenset(name+'.dll' for name in (
    'advapi32', 'd3d11', 'd3dcompiler_47', 'dwmapi', 'gdi32', 'gdiplus', 'kernel32', 'user32', 'userenv', 'winmm'))
# A name given to LoadLibrary never reaches the import table.
RUNTIME = re.compile(r'(?:python\d|msvc[rp]|vcruntime|ucrtbase|concrt|api-ms-win-crt-)[\w-]{0,40}\.dll',
                     re.ASCII | re.IGNORECASE)


def imports(name, data):
    image = Image(data)
    if any(image.dirs[0]):
        raise ValueError(f'{name} exports symbols; the linked-in Python API must stay private')
    used = {row['module'].lower() for row in image.imports()+image.delay_imports()}
    named = {match.group().lower() for text in (data.decode('latin-1'), data.decode('utf-16-le', 'replace'))
             for match in RUNTIME.finditer(text)}
    foreign = (used | named)-WINDOWS
    if foreign:
        raise ValueError(f'{name} depends on a DLL outside Windows: {", ".join(sorted(foreign))}')
    return sorted(used)


def verify_sources(core):
    records = (core/'PROVENANCE.txt').read_text(encoding='utf-8')
    selected = re.findall(r'^([0-9a-f]{64})  (?:identical|modified) +([\w./-]+)$', records, re.M)
    if len(selected) != 163 or len({name for _, name in selected}) != len(selected):
        raise ValueError('incomplete CPython source manifest')
    for digest, name in selected:
        path = core/name
        if (not path.is_relative_to(core) or path.resolve() != path.absolute() or
                sha256(path.read_bytes()).hexdigest() != digest):
            raise ValueError('CPython source differs from its manifest: '+name)


def verify(package):
    return {name: imports(name, (package/name).read_bytes()) for name in PROGRAMS}


def leftovers(package):
    """Executable files that this build does not produce. Never looks inside a profile."""
    files = chain(package.glob('*'), (package/'app').rglob('*'))
    extensions = ('.dll', '.exe', '.pyd', '.py', '.pyc', '.pyo', '.pyw', '.py.txt', '.pyc.bin')
    return sorted(path.relative_to(package).as_posix() for path in files
                  if path.name.lower().endswith(extensions) and path.relative_to(package).as_posix() not in PROGRAMS)
