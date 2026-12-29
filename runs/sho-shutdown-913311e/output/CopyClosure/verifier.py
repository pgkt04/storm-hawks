"""Read-only W14 -> private source export verification. Run from the repository root.

No project imports, CMake invocation, preprocessor, generated code or game access.
The graph is for CLIENT_SOURCE=<export>/generated and empty optional region paths.
"""
import argparse
from collections import Counter
from hashlib import file_digest, sha256
import json
from pathlib import Path
import re
import stat
import sys


SNAPSHOT = Path('runs/sho-crt-edges-913311e')
EXPORT = Path('runs/sho-native-913311e')
INDEX = 'cf5d8920c4878ba195ffcd3d54705e107ca42376d0e32ae894039825e0124f93'
CLIENT = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
LISTING = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
FUNCTIONS = 'c09f51c817ecc91df5a06f6199f1b19700f0ddcf1c6512be8c2cbde896ca868b'
SITES = '9b5ee5e59ed724f9816b6081886bcd0e381ea26a25c4acadfde36c78a68ca41a'
CATALOG = 'generated/generated.json'
MANIFEST = 'source-manifest.json'
LIFT = 'tools/lift/'
WHOLE = LIFT + 'whole/'
INTEGER = LIFT + 'integer/'
TESTS = 'tests/lift/'
SYNTHETIC = TESTS + 'whole/synthetic/'
GENERATED = 'generated/'
CMAKE = LIFT + 'CMakeLists.txt'
SOURCES = GENERATED + 'sources.cmake'
OFFLINE = 'skyrace-offline'
FIELDS = 'observed_header_fields.hpp'
BANDS = [f'bands/{i:08x}.cpp' for i in range(0x400000, 0x8b0000, 0x10000)]
OPERATIONS = [f'operations/{i:x}.cpp' for i in range(16)]
UNITS = BANDS + ['program.cpp'] + OPERATIONS + ['image_data.cpp']
GENERATED_INCLUDES = {
    'bands': 'repe_cmpsb.hpp string_step.hpp service.hpp text_calls.hpp',
    'operations': 'header_access.hpp cpu_view.hpp scalar_service.hpp carry_ops.hpp compare_service.hpp lahf.hpp',
    'program.cpp': 'program.hpp', 'image_data.cpp': 'image.hpp',
    'guest_command.hpp': 'command_guard.hpp', FIELDS: 'header_field_view.hpp',
    'vfs_bootstrap_catalog.hpp': 'vfs_gate.hpp <array> <cstdint> <span>',
}
NATIVE_INCLUDES = {
    'main': 'image.hpp guest_command.hpp vfs_bootstrap_catalog.hpp program.hpp <cstdio>',
    'program': 'program.hpp <algorithm> <iterator> <utility> tls_layout.hpp',
    'image': 'image.hpp <utility>',
    'loader': 'command_guard.hpp core_crt.hpp guest_heap.hpp program.hpp tls_layout.hpp',
    'local_input': 'clock_units.hpp service.hpp <chrono> <windows.h> <unistd.h>',
    'service': ('allocation.hpp atomic_abi.hpp clock_boundary.hpp core_crt.hpp control_precision.hpp '
                'lead_byte_ascii.hpp long_divide.hpp string_services.hpp text_calls.hpp win_paths.hpp '
                'path_rules.hpp getenv_res_path.hpp'),
}
SYSTEM = set(('algorithm array atomic bit bitset chrono concepts cstddef cstdint cstdio cstdlib cstring '
              'initializer_list iomanip iostream iterator limits memory new optional ratio span stdexcept '
              'string string_view type_traits unistd.h unordered_map utility variant vector windows.h').split())
OMITTED = set('functions.tsv gaps.tsv image_data.json link_symbols.txt program.json services.tsv sites.tsv unlisted.bin'.split())


def need(condition, message):
    if not condition:
        raise ValueError(message)


def unique(pairs):
    out = {}
    for key, value in pairs:
        need(key not in out, 'duplicate JSON member: ' + key)
        out[key] = value
    return out


def digest(data):
    return sha256(data).hexdigest()


def record(data, expected):
    need(digest(data) == expected, 'metadata pin mismatch')
    return json.loads(data, object_pairs_hook=unique)


def layout(names):
    """Build an exact children map, including case aliases of intermediate dirs."""
    dirs = {'': set()}
    spellings = {}
    for name in names:
        parts = name.split('/')
        parent = ''
        for i, part in enumerate(parts):
            need(re.fullmatch(r'[A-Za-z0-9_-]+(?:\.[A-Za-z0-9_-]+)*', part) and
                 not re.fullmatch(r'CON|PRN|AUX|NUL|COM[0-9]|LPT[0-9]', part.split('.')[0].upper()),
                 'noncanonical component in ' + name)
            path = parent + part
            directory = i + 1 < len(parts)
            entry = (path, directory)
            need(spellings.setdefault(path.lower(), entry) == entry, 'aliased name: ' + path)
            need(directory or part not in dirs[parent], 'duplicate path: ' + name)
            dirs[parent].add(part)
            if directory:
                parent = path + '/'
                dirs.setdefault(parent, set())
    return dirs


def ordinary(mode, attrs, links, directory):
    need(not attrs & stat.FILE_ATTRIBUTE_REPARSE_POINT, 'reparse point')
    need(stat.S_ISDIR(mode) if directory else stat.S_ISREG(mode) and links == 1,
         'nonordinary directory/file or file alias')


def inspect(path, directory, identities):
    meta = path.lstat()
    ordinary(meta.st_mode, getattr(meta, 'st_file_attributes', 0), meta.st_nlink, directory)
    need(str(path.resolve(strict=True)) == str(path.absolute()), 'noncanonical physical path: ' + str(path))
    key = meta.st_dev, meta.st_ino
    need(meta.st_ino and identities.setdefault(key, path) == path, 'duplicate identity: ' + str(path))


def check_tree(root, files, identities):
    # layout() inserts ancestors before children. Do not descend into unapproved entries.
    for prefix, children in layout(files).items():
        directory = root / prefix
        actual = {entry.name for entry in directory.iterdir()}
        need(actual == children, f'physical inventory differs under {directory}: {actual ^ children}')
        for child in children:
            inspect(directory / child, prefix + child not in files, identities)


def pins(index, catalog):
    audit, program, link = index['source_audit'], index['program'], index['link']
    inputs = catalog['inputs']
    need(index['no_guest_execution'] is True and index['observed_gameplay'] is False and
         index['live_clearance'] is False and audit['ok'] is True, 'offline audit flags')
    need(index['input_sha256'] == program['image'] == inputs['client'] == CLIENT and
         inputs['functions'] == FUNCTIONS and inputs['listing'] == program['listing'] == LISTING and
         catalog['files']['sites.tsv'] == SITES, 'review lineage')
    need(audit['kinds'] == program['kinds'] and audit['functions'] == program['functions'] == link['functions']
         and audit['export']['instructions'] == program['instructions'] == sum(program['kinds'].values())
         and program['entry'] == link['entry'] and program['blocks'] == link['blocks'] and
         program['instruction_bodies'] == link['operation_bodies'], 'inconsistent review')
    sources, generated = index['source_snapshot'], catalog['files']
    for name, value in index['integrity'].items():
        if name.startswith(GENERATED) and name != CATALOG:
            need(generated[name[len(GENERATED):]] == value, 'generated metadata conflict: ' + name)
    for name, value in inputs['compiler'].items():
        if name.startswith('tools/'):
            need(sources[name] == value, 'compiler source pin conflict: ' + name)
    build = set(UNITS) | {'sources.cmake', FIELDS, 'guest_command.hpp', 'vfs_bootstrap_catalog.hpp'}
    need(set(generated) == build | OMITTED, 'generated inventory')
    files = {GENERATED + name: generated[name] for name in sorted(build)}
    for name, value in sources.items():
        if name.endswith('.py') or name in ('tools/lift/whole/host_imports.json', 'tools/lift/whole/services.tsv',
                                            'tools/offline/checkpoints.tsv'):
            continue
        need(name == CMAKE or re.fullmatch(r'(?:tools|tests)/lift/(?:\w+/)*\w+\.(?:hpp|cpp|inc)', name),
             'unknown native asset: ' + name)
        files[name] = value
    return files


def check_manifest(data, space, files):
    expected = {'snapshot_index_sha256': INDEX, 'space': space, 'files': files, 'live_clearance': False,
                'scope': 'Private compile inputs only; no client launch or redistribution.'}
    need(json.loads(data, object_pairs_hook=unique) == expected, 'wrong publication receipt')
    lf = (json.dumps(expected, indent=2) + '\n').encode('ascii')
    need(data == lf.replace(b'\n', b'\r\n'), 'receipt is not the exact Windows serialization')
    return digest(data)


def generated_sources(raw):
    lines = ['set(WHOLE_SOURCES', *(f'  "${{CMAKE_CURRENT_LIST_DIR}}/{n}"' for n in UNITS), ')']
    need(raw == ('\n'.join(lines) + '\n').encode('ascii'), 'generated CMake entries/order')
    return [GENERATED + n for n in UNITS]


def cmake_plan(raw, generated):
    """Accept only the reviewed declaration grammar. No CMake evaluation."""
    commands = []
    pending = ''
    for line in raw.decode('ascii').split('\n'):
        line = line.strip(' \t')
        if not line or line.startswith('# '):
            continue
        pending = (pending + ' ' + line).lstrip()
        if line.endswith(')'):
            commands.append(pending)
            pending = ''
    need(not pending, 'unfinished CMake command')
    it = iter(commands)

    def expect(*declarations):
        for declaration in declarations:
            need(next(it, None) == declaration, 'unexpected CMake; expected ' + declaration)

    def cases():
        m = re.fullmatch(r'foreach\(case ([a-zA-Z0-9_]+(?: [a-zA-Z0-9_]+)*)\)', next(it, ''))
        need(m, 'invalid CMake case names')
        names = m[1].split()
        need(len(names) == len(set(names)), 'duplicate fixture case')
        return names

    expect('cmake_minimum_required(VERSION 3.20)', 'project(skyrace_lift LANGUAGES CXX)', 'include(CTest)',
           'add_library(lift INTERFACE)', 'target_compile_features(lift INTERFACE cxx_std_20)',
           'target_include_directories(lift INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}")', 'if(MSVC)',
           'target_compile_options(lift INTERFACE /W4 /WX /fp:strict)', 'else()',
           'target_compile_options(lift INTERFACE -Wall -Wextra -Wpedantic -Werror -ffp-contract=off)',
           'endif()', 'if(BUILD_TESTING)')
    targets = {}

    def fixtures(group, dirs, paired=False):
        names = cases()
        if group == '${group}/':
            expect('if(case STREQUAL "GprSse")', 'set(group integer)', 'else()', 'set(group whole)', 'endif()')
        extra = ' "whole/${case}.cpp"' if paired else ''
        expect('add_executable(test_${case} "../../tests/lift/' + group + 'test_${case}.cpp"' + extra + ')')
        if dirs:
            values = ' '.join('"${CMAKE_CURRENT_SOURCE_DIR}/' + d + '"' for d in dirs)
            expect('target_include_directories(test_${case} PRIVATE ' + values + ')')
        expect('target_link_libraries(test_${case} PRIVATE lift)', 'add_test(NAME ${case} COMMAND test_${case})',
               'endforeach()')
        for case in names:
            need(case not in targets, 'repeated CTest target: ' + case)
            folder = group.replace('${group}', 'integer' if case == 'GprSse' else 'whole')
            roots = [TESTS + folder + 'test_' + case + '.cpp']
            if paired:
                need(case in ('image', 'program'), 'unapproved paired unit')
                roots.append(WHOLE + case + '.cpp')
            targets[case] = roots, [LIFT + d + '/' for d in dirs] + [LIFT]

    def support(case, names):
        units = ['whole/' + n + '.cpp' for n in names.split()]
        selected = [case] if case else cases()
        expect('target_sources(test_' + (case or '${case}') + ' PRIVATE ' + ' '.join(units) + ')')
        if not case:
            expect('endforeach()')
        for name in selected:
            targets[name][0].extend(LIFT + u for u in units)

    fixtures('', [])
    fixtures('integer/', ['integer'])
    fixtures('${group}/', ['whole', 'integer'])
    support('CommandGuard', 'program loader')
    support('FrameIntegration', 'program')
    support('PathMirror', 'service loader program')
    support(None, 'service')
    expect('target_include_directories(test_ByteControl PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../../tests/lift/whole/synthetic")')
    targets['ByteControl'][1].insert(-1, SYNTHETIC)
    support(None, 'service program')
    support(None, 'local_input')
    fixtures('whole/', ['whole'], True)
    host = ['whole/' + name + '.cpp' for name in NATIVE_INCLUDES]
    expect('endif()', 'set(CLIENT_SOURCE "" CACHE PATH "Private whole-client C++ output from whole/generate.py")',
           'if(CLIENT_SOURCE)', 'include("${CLIENT_SOURCE}/sources.cmake")',
           'add_executable(skyrace-offline ' + ' '.join(host) + ' ${WHOLE_SOURCES})',
           'target_include_directories(skyrace-offline PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/whole" "${CLIENT_SOURCE}")',
           'target_link_libraries(skyrace-offline PRIVATE lift)', 'if(MSVC)',
           'target_compile_options(skyrace-offline PRIVATE /Od /bigobj)',
           'target_link_options(skyrace-offline PRIVATE /MAP)', 'else()',
           'target_compile_options(skyrace-offline PRIVATE -O0 -g0)',
           'target_link_options(skyrace-offline PRIVATE "-Wl,-Map,${CMAKE_CURRENT_BINARY_DIR}/skyrace-offline.map")',
           'endif()', 'if(MINGW)', 'target_link_options(skyrace-offline PRIVATE -static -Wl,--no-insert-timestamp)',
           'endif()', 'endif()',
           'set(INTEGER_REGIONS "" CACHE PATH "Integer shard directory produced by integer/emit.py")',
           'if(INTEGER_REGIONS)', 'include("${INTEGER_REGIONS}/sources.cmake")',
           'add_library(integer_regions OBJECT ${GUEST_SOURCES})',
           'target_include_directories(integer_regions PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/integer")',
           'target_link_libraries(integer_regions PRIVATE lift)', 'if(MSVC)',
           'target_compile_options(integer_regions PRIVATE /Od /bigobj)', 'else()',
           'target_compile_options(integer_regions PRIVATE -O0 -g0)', 'endif()', 'endif()',
           'set(LIFT_REGIONS "" CACHE PATH "Directory containing machine-generated compile-only probes")',
           'if(LIFT_REGIONS)', 'foreach(unit integer x87 selected)',
           'add_library(${unit}_probe OBJECT "${LIFT_REGIONS}/${unit}/checked_probe.cpp")',
           'target_link_libraries(${unit}_probe PRIVATE lift)', 'endforeach()', 'endif()')
    need(next(it, None) is None, 'additional CMake commands')
    targets[OFFLINE] = [LIFT + unit for unit in host] + generated, [WHOLE, GENERATED, LIFT]
    return targets


def includes(name, raw):
    # Literal-only directive grammar for this sealed corpus. Include both OS arms.
    need(not any(token in raw for token in (b'/*', b'??=', b'??/', b'%:', b'\0', b'\r', b'\x1a', b'\xef\xbb\xbf',
                                           b'__has_include', b'__pragma', b'_Pragma', b'##')), 'unsupported syntax: ' + name)
    if b'\\\n' in raw:
        raw = raw.replace(b'\\\n', b'')
    if b'import' in raw:
        need(not re.search(rb'(?m)^[ \t]*(?:export[ \t]+)?import\b', raw), 'module import: ' + name)
    out = []
    start = raw.find(b'#')
    while start >= 0:
        end = raw.find(b'\n', start)
        if end < 0:
            end = len(raw)
        line = raw[raw.rfind(b'\n', 0, start) + 1:end].strip()
        start = raw.find(b'#', end)
        if line.startswith(b'//') or line == b'#pragma once':
            continue
        if name == WHOLE + 'local_input.cpp' and line in (b'#ifdef _WIN32', b'#else', b'#endif',
                                                          b'#define WIN32_LEAN_AND_MEAN', b'#define NOMINMAX'):
            continue
        if name.startswith(TESTS) and re.match(rb'#(?:define|undef) [A-Z_]+\b', line):
            continue
        directive = re.fullmatch(rb'#include (?:"((?:\w+/)*\w+\.(?:inc|hpp))"|<([a-z_.0-9]+)>)', line)
        need(directive, 'nonliteral or unsupported directive: ' + name)
        if directive[1]:
            out.append(directive[1].decode('ascii'))
        else:
            header = directive[2].decode('ascii')
            need(header in SYSTEM, 'undeclared system header: ' + name)
            out.append('<' + header + '>')
    if name.startswith(GENERATED):
        shape = name[len(GENERATED):].split('/')[0]
        need(out == GENERATED_INCLUDES[shape].split(), 'generated include drift: ' + name)
    elif name.startswith(WHOLE) and name.endswith('.cpp'):
        need(out == NATIVE_INCLUDES[name[len(WHOLE):-4]].split(), 'host include drift: ' + name)
    return out


def closure(target, roots, dirs, directives):
    fixture = target != OFFLINE
    need(len(set(roots)) == len(roots), 'duplicate translation unit: ' + target)
    edges = {}
    pending = roots.copy()
    while pending:
        name = pending.pop()
        if name in edges:
            continue
        need(name in directives, 'missing build input: ' + name)
        need(not name.startswith(GENERATED if fixture else TESTS), 'cross-target input: ' + name)
        edges[name] = []
        search = [name.rpartition('/')[0] + '/', *dirs]
        for header in directives[name]:
            if header.startswith('<'):
                need(not any(d + header[1:-1] in directives for d in search), 'shadowed system header')
                continue
            matches = {d + header for d in search if d + header in directives}
            need(len(matches) == 1, f'{target}: absent or shadowed {name} -> {header}')
            child = matches.pop()
            edges[name].append(child)
            pending.append(child)
    return edges


def graph(targets, directives, count, detail):
    need(len(targets) - 1 == count, 'CTest count mismatch')
    fixture_paths, supporters, field_consumers = set(), set(), []
    plan = {}
    for case, (roots, dirs) in targets.items():
        edges = closure(case, roots, dirs, directives)
        plan[case] = {'sources': roots, 'directories': dirs, 'includes': edges}
        if case != OFFLINE:
            fixture_paths.update(edges)
            supporters.update(roots[1:])
            need((SYNTHETIC + FIELDS in edges) == (case == 'ByteControl'), 'wrong fixture header binding')
    runtime = plan[OFFLINE]
    used = set(runtime['includes'])
    for unit in runtime['sources']:
        reachable, pending = set(), [unit]
        while pending:
            path = pending.pop()
            if path not in reachable:
                reachable.add(path)
                pending.extend(runtime['includes'][path])
        if GENERATED + FIELDS in reachable:
            field_consumers.append(unit)
    need(field_consumers == [GENERATED + n for n in OPERATIONS], 'wrong runtime header binding')
    need(used | fixture_paths == directives.keys(), 'unreferenced compile input')
    need(WHOLE + 'main.cpp' not in supporters, 'fixture links runtime main')
    need({name for name in used if name.startswith(GENERATED)} ==
         {GENERATED + n for n in UNITS + [FIELDS, 'guest_command.hpp', 'vfs_bootstrap_catalog.hpp']},
         'incomplete generated closure')
    report = {
        'target_graph_sha256': digest(json.dumps(plan, sort_keys=True, separators=(',', ':')).encode('ascii')),
        'fixture_targets': count, 'fixture_paths': len(fixture_paths), 'fixture_generated_inputs': 0,
        'fixture_support_cpp': sorted(supporters), 'shared_paths': len(used & fixture_paths),
        'bytecontrol_paths': len(plan['ByteControl']['includes']), 'generated_field_consumers': len(field_consumers),
        'runtime_units': len(runtime['sources']), 'generated_units': len(UNITS), 'runtime_paths': len(used),
        'runtime_native_paths': sorted(name for name in used if not name.startswith(GENERATED)),
    }
    if detail:
        report['targets'] = plan
    return report


def verify(detail=False):
    identities = {}
    for directory in (SNAPSHOT.parent, SNAPSHOT, SNAPSHOT / 'source', SNAPSHOT / GENERATED, EXPORT):
        inspect(directory, True, identities)
    for name in ('INDEX.json', CATALOG):
        inspect(SNAPSHOT / name, False, identities)
    index = record((SNAPSHOT / 'INDEX.json').read_bytes(), INDEX)
    pin = index['integrity'][CATALOG]
    catalog = record((SNAPSHOT / CATALOG).read_bytes(), pin)
    files = pins(index, catalog)
    check_tree(SNAPSHOT / 'source', set(index['source_snapshot']), identities)
    check_tree(SNAPSHOT / GENERATED, set(catalog['files']) | {'generated.json'}, identities)
    check_tree(EXPORT, set(files) | {MANIFEST}, identities)
    receipt = check_manifest((EXPORT / MANIFEST).read_bytes(), catalog['space'], files)
    directives, cmake, sizes = {}, {}, Counter()
    for name, expected in files.items():
        original = SNAPSHOT / name if name.startswith(GENERATED) else SNAPSHOT / 'source' / name
        with original.open('rb') as src:
            need(file_digest(src, 'sha256').hexdigest() == expected, 'changed original: ' + name)
        raw = (EXPORT / name).read_bytes()
        need(digest(raw) == expected, 'changed copy: ' + name)
        sizes[name.split('/')[0]] += len(raw)
        if name in (SOURCES, CMAKE):
            cmake[name] = raw
        else:
            directives[name] = includes(name, raw)
    targets = cmake_plan(cmake[CMAKE], generated_sources(cmake[SOURCES]))
    report = graph(targets, directives, index['tests']['synthetic_cpp'], detail)
    angles = sum(h.startswith('<') for values in directives.values() for h in values)
    report.update(index_sha256=INDEX, catalog_sha256=pin, manifest_sha256=receipt, space=catalog['space'],
                  files=len(files), bytes=sum(sizes.values()), sizes=sizes, distinct_nodes=len(identities),
                  cmake_sha256=files[CMAKE], generated_sources_sha256=files[SOURCES],
                  quoted_includes=sum(map(len, directives.values())) - angles, system_includes=angles,
                  generated_files=sum(n.startswith(GENERATED) for n in files), live_clearance=False)
    return report


def controls():
    """In-memory invented path, receipt and include records; never touch a project tree."""
    refused = []

    def negative(label, fn, *args):
        try:
            fn(*args)
        except ValueError:
            refused.append(label)
        else:
            raise AssertionError('control was accepted: ' + label)

    for label, path in [('case', 'a/B.hpp'), ('directory-case', 'A/c.hpp'), ('traversal', 'a/../b.hpp'),
                        ('drive', 'C:/a.hpp'), ('device', 'a/CON.hpp'), ('stream', 'a/b.hpp:data'),
                        ('short-alias', 'a/AB~1.hpp'), ('slash', 'a//c.hpp'), ('file-dir', 'a/b.hpp/c.hpp')]:
        negative(label, layout, ['a/b.hpp', path])
    negative('hardlink', ordinary, stat.S_IFREG, 0, 2, False)
    negative('symlink', ordinary, stat.S_IFLNK, 0, 1, False)
    negative('junction', ordinary, stat.S_IFDIR, stat.FILE_ATTRIBUTE_REPARSE_POINT, 1, True)
    duplicate = b'{"name":1,"name":1}'
    negative('duplicate-json', record, duplicate, digest(duplicate))
    negative('wrong-pin', record, b'{}', '0' * 64)
    files = {'a.hpp': '1' * 64}
    receipt = {'snapshot_index_sha256': INDEX, 'space': 'sample', 'files': files, 'live_clearance': False,
               'scope': 'Private compile inputs only; no client launch or redistribution.'}
    sealed = (json.dumps(receipt, indent=2) + '\n').replace('\n', '\r\n').encode('ascii')
    check_manifest(sealed, 'sample', files)
    negative('detached-receipt', check_manifest, sealed.replace(INDEX.encode(), b'0' * 64), 'sample', files)
    negative('receipt-file-drift', check_manifest, sealed, 'sample', {'a.hpp': '2' * 64})
    negative('receipt-flag-type', check_manifest, sealed.replace(b'false', b'0'), 'sample', files)
    entries = ''.join('  "${CMAKE_CURRENT_LIST_DIR}/' + unit + '"\n' for unit in UNITS)
    script = ('set(WHOLE_SOURCES\n' + entries + ')\n').encode('ascii')
    generated_sources(script)
    negative('foreign-list-entry', generated_sources, script.replace(b'/program.cpp', b'/../other.cpp'))
    negative('duplicate-unit', generated_sources, script.replace(b'/program.cpp', b'/image_data.cpp'))
    fixture = TESTS + 'sample.cpp'
    negative('macro-include', includes, fixture, b'#include FILE\n')
    negative('include-body', includes, fixture, b'#include "other.cpp"\n')
    negative('include-escape', includes, fixture, b'#include "../other.hpp"\n')
    negative('generated-in-test', closure, 'Sample', [GENERATED + 'x.cpp'], [], {GENERATED + 'x.cpp': []})
    data = {fixture: ['a.hpp'], WHOLE + 'a.hpp': [FIELDS], GENERATED + FIELDS: [], SYNTHETIC + FIELDS: []}
    good = closure('Sample', [fixture], [WHOLE, SYNTHETIC], data)
    need(SYNTHETIC + FIELDS in good and GENERATED + FIELDS not in good, 'synthetic header control')
    negative('indirect-generated', closure, 'Sample', [fixture], [WHOLE, GENERATED], data)
    negative('shadowed-header', closure, 'Sample', [fixture], [WHOLE, SYNTHETIC, GENERATED], data)
    negative('missing-header', closure, 'Sample', [fixture], [WHOLE], data)
    negative('fixture-in-runtime', closure, OFFLINE, [WHOLE + 'a.hpp'], [SYNTHETIC], data)
    return {'refused': refused, 'count': len(refused)}


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    mode = cli.add_mutually_exclusive_group()
    mode.add_argument('--controls', action='store_true', help='only exercise in-memory synthetic controls')
    mode.add_argument('--detail', action='store_true', help='include the complete per-target quoted include graph')
    args = cli.parse_args()
    try:
        print(json.dumps(controls() if args.controls else verify(args.detail), indent=2))
    except (OSError, ValueError, KeyError, TypeError) as err:
        sys.exit(f'private source verification refused: {err}')
