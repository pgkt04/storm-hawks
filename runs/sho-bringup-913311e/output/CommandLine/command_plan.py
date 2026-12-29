"""Validate a pinned, no-option guest startup fixture. Emit inert JSON or C++ data only."""
import argparse
import csv
import hashlib
import json
from pathlib import Path, PureWindowsPath
import stat
import struct
from xml.etree import ElementTree

DEV = 'Storm Hawks Sky Race/dev'
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
PROFILES = ('cave_track', 'saharr_test_2')
ROOTS = ('res', 'big_res_packed')
GAME_XML = '5764255cafb26fb38955ce052340d7efb500a955f50d1cff72f75e8c6a369fd8'
PROFILE_XML = 'a98657523dd48f84c885d4cf6cdfe1ad024bed1568f130ad154783c6f5f733a7'
HISTORY = 'runs/sho-wave1-913311e/checks/pristine-profiles.json'
IMPORTS = 'runs/sho-wave2-913311e/output/ImportPolicy/sites.tsv'
IMAGE_MAP = 'runs/sho-whole-913311e/generated/image_data.json'
# Policy, not recovered addresses: a guest-only drive and one page in the W4 stack/image gap.
DRIVE = PureWindowsPath('C:/')
PAGE, PAGE_SIZE = 0x00300000, 4096
ARG_VECTOR, ENV_VECTOR, COMMAND = 4, 12, 16
ACMDLN_IAT = 0x8A453C


def need(condition, reason):
    if not condition:
        raise ValueError(reason)


def read(root, name, limit, digest=None, *, normalize=False):
    path = root / name
    need(path.absolute() == path.resolve(strict=True), f'redirected: {name}')
    info = path.lstat()
    need(stat.S_ISREG(info.st_mode) and info.st_nlink == 1 and info.st_size <= limit,
         f'not a bounded unaliased input: {name}')
    with path.open('rb') as source:
        data = source.read(limit + 1)
    need(len(data) == info.st_size, f'size mismatch: {name}')
    if normalize:
        data = data.replace(b'\r\n', b'\n')
    if digest is not None:
        need(hashlib.sha256(data).hexdigest() == digest, f'pin mismatch: {name}')
    return data


def validate(root, space):
    need(space in PROFILES, 'unknown profile')
    profile = 'runs/offline/' + space
    receipt = json.loads(read(root, HISTORY, 4096,
        'f5ebdd289c6b456ec1e9de004a509715f401b1c0551f6c97fa8756962b71118a', normalize=True))
    need(receipt['profiles'][space]['status'] == 'static_match' and receipt['launch_clearance'] is False,
         'missing static profile baseline')
    image = read(root, DEV + '/game/sho.exe', 6651904, IMAGE)
    for address, code in {
        0x694DE2: 'a13c458a008b30', 0x694E24: 'e887c6d6ff', 0x4014E2: 'e899fbffff',
        0x4010C3: 'ff15bc468a00', 0x401262: 'e869340000', 0x404880: 'e80bf9ffff',
        0x404204: 'ff1588468a00', 0x40349A: 'ff1504418a00', 0x40433D: '68386c8a00',
        0x8A4A4C: '9e4c6900', 0x694CBF: '68d8b0a60068dcb0a60068d4b0a600',
        0x694CCE: 'ff1550458a0083c414', 0x420438: 'ff15bc408a00506a00ff15c0408a00',
    }.items():
        need(image.startswith(bytes.fromhex(code), address - 0x400000), f'ABI evidence: {address:#x}')
    ledger = read(root, IMPORTS, 200000, '95fcd62539f1e6bcf51b8edd17527e022d4dfec4c95a639463503ff78d000d63')
    slots = {int(row['iat_va'], 16): row['name'] for row in csv.DictReader(
        ledger.decode('utf-8').splitlines(), delimiter='\t') if row['image'] == 'sho.exe'}
    for slot, name in ((ACMDLN_IAT, '_acmdln'), (0x8A4550, '__getmainargs'), (0x8A46BC, 'strtok'),
                       (0x8A40BC, 'GetCommandLineA'), (0x8A4104, 'GetModuleFileNameA'),
                       (0x8A40C0, 'CreateProcessA'), (0x8A4688, 'getenv')):
        need(slots.get(slot) == name, f'unexpected import {slot:#x}')
    metadata = json.loads(read(root, IMAGE_MAP, 2048,
        'a9d47ed1f6ba3c21ff24174dc4de3de5c4b16e15c80d85da29a4422d68f882f8'))
    need(metadata['image_sha256'] == IMAGE and metadata['page_size'] == PAGE_SIZE and
         metadata['iat'] == {'bytes': 2632, 'policy': 'zeroed, read-only', 'va': '0x8a4000'}, 'wrong image plan')
    need(read(root, profile + '/offline.txt', len(space)) == space.encode('ascii'), 'wrong marker')
    for folder, digest, expected in (
        (DEV + '/game', GAME_XML, ['../' + r for r in ROOTS]),
        (profile, PROFILE_XML, ['../../../' + DEV + '/' + r for r in ROOTS]),
    ):
        data = read(root, folder + '/paths.xml', 512, digest, normalize=folder != profile)
        paths = [p.text.strip() for p in ElementTree.fromstring(data).findall('./Paths/Path')]
        need(paths == expected, 'unexpected root order')
    for r in ROOTS:
        directory = root / DEV / r
        need(directory.is_dir() and directory.absolute() == directory.resolve(strict=True), 'wrong root')
        try:
            (directory / 'res.zip').lstat()
        except FileNotFoundError:
            continue
        raise ValueError('package would change mount selection')
    return profile


def plan(profile):
    module = str(DRIVE / DEV / 'game/sho.exe')
    cwd = str(DRIVE / profile)
    command = '"' + module + '"'
    need(PAGE % PAGE_SIZE == 0 and 0x200000 <= PAGE <= 0x400000 - PAGE_SIZE, 'page collision')
    need(len(module) < 260 and len(cwd) < 260, 'path truncation')
    # RW prefix: char* _acmdln, argv[2], envp[1], command, distinct argv[0], module name, CWD.
    prefix = bytearray(COMMAND)
    fields = {'acmdln_cell': PAGE, 'argv': PAGE + ARG_VECTOR, 'envp': PAGE + ENV_VECTOR}
    for key, value in (('command_line_address', command), ('argv0', module), ('module_name', module), ('cwd', cwd)):
        fields[key] = PAGE + len(prefix)
        prefix.extend(value.encode('ascii') + b'\0')
    fields['winmain_tail'] = fields['argv0'] - 1
    struct.pack_into('<IIII', prefix, 0, fields['command_line_address'], fields['argv0'], 0, 0)
    need(len(prefix) <= PAGE_SIZE and prefix[fields['winmain_tail'] - PAGE] == 0, 'bad page layout')
    return {'schema': 1, 'image_sha256': IMAGE, 'fixture': profile, 'status': 'static_plan_only',
            'launch_clearance': False, 'observed_execution': False, 'module': module, 'cwd': cwd,
            'command': command, 'winmain_tail': '', 'argv': [module], 'environment': [],
            'module_xml': str(DRIVE / DEV / 'game/paths.xml'),
            'resource_roots': [str(DRIVE / DEV / r) for r in ROOTS], 'profile_overlay': False,
            'page': {'base': PAGE, 'rights': 'read_write', 'size': PAGE_SIZE,
                     'initial_hex': prefix.hex(), 'rest': 'zero', 'addresses': fields},
            'requires_typed_data_read_not_iat_write': {'site': 0x694DE2, 'slot': ACMDLN_IAT,
                                                       'value': fields['acmdln_cell']},
            'getmainargs_expected_outputs_only': {'argc': [0xA6B0D4, 1], 'argv': [0xA6B0DC, fields['argv']],
                                                   'envp': [0xA6B0D8, fields['envp']]}}


def header(page):
    data = bytes.fromhex(page['initial_hex'])
    print('#pragma once\n#include <array>\n#include <cstdint>\nnamespace whole::command_fixture {')
    for name, address in page['addresses'].items():
        print(f'inline constexpr std::uint32_t {name} = {address:#010x};')
    print(f'inline constexpr std::array<std::uint8_t, {len(data)}> prefix{{')
    for i in range(0, len(data), 16):
        print('    ' + ', '.join(f'0x{n:02x}' for n in data[i:i+16]) + ',')
    print('};\n} // namespace whole::command_fixture')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__, allow_abbrev=False)
    parser.add_argument('--repo', type=Path, required=True)
    parser.add_argument('--space', choices=PROFILES, required=True)
    parser.add_argument('--header', action='store_true')
    args = parser.parse_args()
    try:
        result = plan(validate(args.repo.absolute(), args.space))
    except (OSError, ValueError) as error:
        parser.error(str(error))
    if args.header:
        header(result['page'])
    else:
        print(json.dumps(result, indent=2))
