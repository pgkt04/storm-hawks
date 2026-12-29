"""Read-only PyGhidra-side driver. Call export(program, empty_output_directory) on the full analysis."""
import csv
import gzip
import hashlib
import json
import tempfile
from pathlib import Path

IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
LISTING = 'sho.text.jsonl.gz'
TEXT_START = 0x401000
TEXT_END = 0x8a37f7
BAND = 65536


def digest(path):
    with path.open('rb') as fp:
        return hashlib.file_digest(fp, 'sha256').hexdigest()


def seal(directory, counts, language, version, compiler, ram_id):
    path = directory / LISTING
    index = directory / (LISTING + '.tsv')
    registers = directory / (LISTING + '.registers.tsv')
    with index.open(encoding='ascii') as tsv:
        rows = list(csv.DictReader(tsv, delimiter='\t'))
    metrics = ('instructions', 'decoded_bytes', 'ops', 'empty_ops')
    actual = [sum(int(r[name]) for r in rows) for name in metrics] + [len(rows)]
    if actual != list(counts):
        raise ValueError('listing and section counts differ')
    band_hashes = {}
    with path.open('rb') as source:
        for row in rows:
            size = int(row['compressed_bytes'])
            if source.tell() != int(row['file_offset']) or row['band_va'] in band_hashes:
                raise ValueError('overlapping or discontinuous listing index')
            data = source.read(size)
            if size <= 0 or len(data) != size:
                raise ValueError('short compressed member')
            band_hashes[row['band_va']] = hashlib.sha256(data).hexdigest()
        if source.read(1):
            raise ValueError('unindexed listing data')
    widths = directory / (LISTING + '.widths')
    if widths.stat().st_size != sum(int(r['widths_bytes']) for r in rows):
        raise ValueError('invalid widths table')
    report = {'sha256': IMAGE, 'language': language, 'ghidra': version, 'compiler': compiler, 'ram_id': ram_id,
              'export': dict(zip((*metrics, 'bands'), actual)), 'bands': band_hashes,
              'exporter_sha256': digest(Path(__file__).with_name('GhidraListing.java')),
              'artifacts': {p.name: digest(p) for p in (path, index, registers, widths)}}
    (directory / 'index.json').write_text(json.dumps(report, indent=2) + '\n', encoding='utf-8')
    return report


def export(program, directory):
    from ghidra.framework import Application
    from java.io import ByteArrayOutputStream, File
    from java.net import URL, URLClassLoader
    from javax.tools import ToolProvider
    from jpype import JArray, JClass
    import os

    if str(program.getExecutableSHA256()) != IMAGE:
        raise ValueError('not the pinned client')
    directory = Path(directory).resolve()
    directory.mkdir(parents=True, exist_ok=True)
    if any(directory.iterdir()):
        raise ValueError('expected empty export directory')
    source = Path(__file__).with_name('GhidraListing.java').resolve()
    compiler = ToolProvider.getSystemJavaCompiler()
    if compiler is None:
        raise RuntimeError('start Ghidra on a JDK')
    classes = ('ghidra.program.model.listing.Program', 'ghidra.util.task.TaskMonitor',
               'ghidra.framework.model.DomainObject', 'ghidra.framework.Application')
    jars = {str(File(JClass(c).class_.getProtectionDomain().getCodeSource().getLocation().toURI()).getAbsolutePath())
            for c in classes}
    with tempfile.TemporaryDirectory() as build:
        err = ByteArrayOutputStream()
        status = compiler.run(None, None, err, '-proc:none', '-encoding', 'UTF-8', '-classpath',
                              os.pathsep.join(sorted(jars)), '-d', build, str(source))
        if status:
            raise RuntimeError(str(err.toString()))
        urls = JArray(URL)([File(build).toURI().toURL()])
        loader = URLClassLoader(urls, program.getClass().getClassLoader())
        try:
            driver = JClass('GhidraListing', loader=loader)
            counts = list(map(int, driver.write(program, str(directory / LISTING), IMAGE, TEXT_START, TEXT_END)))
        finally:
            loader.close()
    if counts[0] != int(program.getListing().getNumInstructions()):
        raise ValueError('listing extends outside the logical .text range')
    return seal(directory, counts, str(program.getLanguageID()), str(Application.getApplicationVersion()),
                str(program.getCompilerSpec().getCompilerSpecID()),
                int(program.getAddressFactory().getAddressSpace('ram').getSpaceID()))


class Listing:
    """Seek individual regions without inflating the full program or trusting mutable offsets."""

    def __init__(self, directory):
        path = Path(directory)
        self.file = path / LISTING
        self.index = json.loads((path / 'index.json').read_bytes())
        if self.index['sha256'] != IMAGE or self.index['language'] != 'x86:LE:32:default':
            raise ValueError('wrong input identity or language')

        def table(name):
            file = path / (LISTING + name)
            if digest(file) != self.index['artifacts'][file.name]:
                raise ValueError('modified listing metadata')
            with file.open(encoding='ascii') as src:
                return list(csv.DictReader(src, delimiter='\t'))

        widths = path / (LISTING + '.widths')
        self.widths = widths.read_bytes()
        if hashlib.sha256(self.widths).hexdigest() != self.index['artifacts'][widths.name]:
            raise ValueError('modified memory operand widths')
        self.bands = {int(r['band_va'], 16): r for r in table('.tsv')}
        self.names = {(int(r['offset'], 16), int(r['bytes'])): r['name'] for r in table('.registers.tsv')}

    def instructions(self, start, end):
        if not TEXT_START <= start < end <= TEXT_END:
            raise ValueError('outside logical code section')
        cursor = start
        with self.file.open('rb') as src:
            for band in range(start // BAND * BAND, end, BAND):
                row = self.bands.get(band)
                if not row:
                    raise ValueError('missing listing band')
                src.seek(int(row['file_offset']))
                compressed = src.read(int(row['compressed_bytes']))
                if hashlib.sha256(compressed).hexdigest() != self.index['bands'][row['band_va']]:
                    raise ValueError('modified instruction band')
                offset = int(row['widths_offset'])
                limit = offset + int(row['widths_bytes'])
                for line in gzip.decompress(compressed).splitlines():
                    # Skip irrelevant rows without deserializing their operands.
                    va = int(line[1:line.index(b',')])
                    if va < start:
                        offset += line.count(b'["space",')
                        continue
                    if va >= end:
                        break
                    record = json.loads(line)
                    if cursor != va or not 1 <= record[1] <= 15 or cursor + record[1] > end:
                        raise ValueError(f'gap, overlap or partial instruction at {va:#x}')
                    cursor += record[1]
                    for op, _, inputs in record[3]:
                        if op in ('LOAD', 'STORE'):
                            if offset >= limit or inputs[0] != ['space', 'ram', 0]:
                                raise ValueError('unsupported space or truncated operand metadata')
                            inputs[0] = ['const', self.index['ram_id'], self.widths[offset]]
                            offset += 1
                    yield record
                    if cursor == end:
                        return
        if cursor != end:
            raise ValueError(f'no complete instruction at {cursor:#x}')

    def select(self, image, regions):
        if hashlib.sha256(image).hexdigest() != IMAGE:
            raise ValueError('wrong client image')
        registers = set()

        def decode(node):
            if node is None:
                return None
            space, offset, width = node
            if space == 'register':
                registers.add((offset, width))
            return [space, hex(offset), width]

        def fingerprint(start, end):
            # Only .text in this pinned PE has this identity mapping.
            return hashlib.sha256(memoryview(image)[start - 0x400000:end - 0x400000]).hexdigest()

        units = []
        for owner, start, end in regions:
            if not TEXT_START <= owner <= start:
                raise ValueError('invalid owner address')
            insns = []
            for va, length, name, raw_ops in self.instructions(start, end):
                ops = []
                for opcode, out, inputs in raw_ops:
                    item = {'op': opcode, 'out': decode(out)}
                    if opcode in ('LOAD', 'STORE'):
                        item['space'] = 'ram'
                    item['inputs'] = [decode(v) for v in inputs]
                    ops.append(item)
                insns.append({'va': hex(va), 'bytes': length, 'mnemonic': name,
                              'sha256': fingerprint(va, va + length), 'ops': ops})
            units.append({'function_va': f'{owner:08x}', 'start': hex(start), 'end_exclusive': hex(end),
                          'sha256': fingerprint(start, end), 'instructions': insns})
        names = [[self.names[key], hex(key[0]), key[1]] for key in sorted(registers)]
        if not all(row[0] for row in names):
            raise ValueError('unnamed register')
        return {'input': {k: self.index[k] for k in ('sha256', 'language', 'ghidra', 'compiler')},
                'registers': names, 'units': units}
