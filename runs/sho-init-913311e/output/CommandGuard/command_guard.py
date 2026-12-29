"""Attest one inert CommandLine JSON against a separately selected guest profile.

No paths from the plan are opened, normalized, resolved or returned to a host API.
The only output of validation is the exact, bounded guest page prefix.
"""
import hashlib
import json
import struct
import sys


SPACES = ('cave_track', 'saharr_test_2')
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
MAX_JSON = 4096
DEV = r'C:\Storm Hawks Sky Race\dev'
MODULE = DEV + r'\game\sho.exe'
COMMAND = '"' + MODULE + '"'


def _fixture(space):
    if type(space) is not str or space not in SPACES:
        raise ValueError('unknown expected profile')
    cwd = 'C:\\runs\\offline\\' + space
    # Exact guest LE32 cell, argv[0], argv[1] and envp[0]. The other three
    # strings must not alias the mutable command buffer or each other.
    header = struct.pack('<4I', 0x300010, 0x30003B, 0, 0)
    prefix = header + f'{COMMAND}\0{MODULE}\0{MODULE}\0{cwd}\0'.encode('ascii')
    plan = {
        'schema': 1, 'image_sha256': IMAGE, 'fixture': 'runs/offline/' + space,
        'status': 'static_plan_only', 'launch_clearance': False, 'observed_execution': False,
        'module': MODULE, 'cwd': cwd, 'command': COMMAND, 'winmain_tail': '',
        'argv': [MODULE], 'environment': [], 'module_xml': DEV + r'\game\paths.xml',
        'resource_roots': [DEV + r'\res', DEV + r'\big_res_packed'], 'profile_overlay': False,
        'page': {
            'base': 0x300000, 'rights': 'read_write', 'size': 4096,
            'initial_hex': prefix.hex(), 'rest': 'zero',
            'addresses': {
                'acmdln_cell': 0x300000, 'argv': 0x300004, 'envp': 0x30000C,
                'command_line_address': 0x300010, 'argv0': 0x30003B,
                'module_name': 0x300064, 'cwd': 0x30008D, 'winmain_tail': 0x30003A,
            },
        },
        'requires_typed_data_read_not_iat_write': {
            'site': 0x694DE2, 'slot': 0x8A453C, 'value': 0x300000,
        },
        'getmainargs_expected_outputs_only': {
            'argc': [0xA6B0D4, 1], 'argv': [0xA6B0DC, 0x300004], 'envp': [0xA6B0D8, 0x30000C],
        },
    }
    return plan, prefix


def _unique(pairs):
    result = {}
    for key, value in pairs:
        if key in result:
            raise ValueError('duplicate command plan field')
        result[key] = value
    return result


def _match(value, expected, field):
    # Python's ordinary container equality treats true, 1 and 1.0 as equal.
    if type(value) is type(expected):
        if isinstance(expected, dict):
            if value.keys() == expected.keys():
                for name, item in expected.items():
                    _match(value[name], item, name)
                return
        elif isinstance(expected, list):
            if len(value) == len(expected):
                for actual, item in zip(value, expected):
                    _match(actual, item, field)
                return
        elif value == expected:
            return
    raise ValueError('unexpected command plan field or value: ' + field)


def validate_command_plan(encoded: bytes, *, space: str) -> bytes:
    """Require the complete schema, exactly typed, including all serialized bytes."""
    if type(encoded) is not bytes or len(encoded) > MAX_JSON:
        raise ValueError('expected bounded JSON bytes')
    expected, prefix = _fixture(space)
    try:
        plan = json.loads(encoded.decode('ascii'), object_pairs_hook=_unique)
    except RecursionError as error:
        raise ValueError('excessive JSON nesting') from error
    _match(plan, expected, 'plan')
    return prefix


def main():
    if len(sys.argv) != 2 or sys.argv[1] not in SPACES:
        raise SystemExit('usage: command_guard.py {cave_track|saharr_test_2} < plan.json')
    space = sys.argv[1]
    try:
        prefix = validate_command_plan(sys.stdin.buffer.read(MAX_JSON + 1), space=space)
    except ValueError as error:
        raise SystemExit(str(error)) from error
    print(json.dumps({'space': space, 'status': 'static_plan_only', 'launch_clearance': False,
                      'observed_execution': False, 'prefix_bytes': len(prefix),
                      'prefix_sha256': hashlib.sha256(prefix).hexdigest()}))


if __name__ == '__main__':
    main()
