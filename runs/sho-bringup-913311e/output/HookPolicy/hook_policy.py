"""Exact local service identities and direct-IAT proofs. No host resolution or invocation."""
import argparse
from dataclasses import dataclass
import hashlib
import json
from pathlib import Path
import re


KERNEL = 'KERNEL32.dll'
CRT = 'MSVCR80.dll'
EXPECTED = {
    'system_filetime': (KERNEL, 'GetSystemTimeAsFileTime'),
    'process_id': (KERNEL, 'GetCurrentProcessId'),
    'thread_id': (KERNEL, 'GetCurrentThreadId'),
    'tick_count': (KERNEL, 'GetTickCount'),
    'performance_counter': (KERNEL, 'QueryPerformanceCounter'),
    'performance_frequency': (KERNEL, 'QueryPerformanceFrequency'),
    'startup_info': (KERNEL, 'GetStartupInfoA'),
    'interlocked_compare_exchange': (KERNEL, 'InterlockedCompareExchange'),
    'interlocked_exchange': (KERNEL, 'InterlockedExchange'),
    'command_line': (KERNEL, 'GetCommandLineA'),
    'string_token': (CRT, 'strtok'),
    'memory_move': (CRT, 'memmove'),
}
WORD = 4
CALL_SIZE = 6
RAM_ID = 417
ESP = ['register', 16, WORD]
IAT_START = 0x8a4000
IAT_SIZE = 0xa48
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
W2_SITES = '95fcd62539f1e6bcf51b8edd17527e022d4dfec4c95a639463503ff78d000d63'
W2_POLICY = '2928e896513b01ace793950e0bd7ab41bdee833b35f6b8e9ad96e983fcc0bce4'


class Rejected(ValueError):
    pass


class NoContinuation(Rejected):
    """Exact identity and machine form, but no owned continuation."""


def require(ok, reason):
    if not ok:
        raise Rejected(reason)


@dataclass(frozen=True)
class Identity:
    module: str
    name: str
    slot: int


def parse_slot(text):
    require(re.fullmatch(r'0x[0-9a-f]{8}', text), 'noncanonical IAT address')
    slot = int(text, 16)
    require(IAT_START <= slot < IAT_START + IAT_SIZE and slot % WORD == 0, 'not an IAT word')
    return slot


def bind(declarations, sites):
    """Match only unique sho.exe disk imports; W2 MAPPED is necessary, never sufficient."""
    by_slot = {}
    names = set()
    for row in sites:
        if row['image'] != 'sho.exe':
            continue
        slot = parse_slot(row['iat_va'])
        require(slot not in by_slot, 'duplicate import slot')
        by_slot[slot] = row
        if (row['module'], row['name']) in EXPECTED.values():
            key = (row['module'], row['name'])
            require(key not in names, 'ambiguous named import')
            names.add(key)

    registered = {}
    seen = set()
    for declaration in declarations:
        service = declaration['service']
        module, name = declaration['module'], declaration['name']
        require(EXPECTED.get(service) == (module, name), 'unexpected service identity')
        slot = parse_slot(declaration['slot'])
        require(slot not in registered and service not in seen, 'duplicate declaration')
        row = by_slot.get(slot)
        require(row is not None, 'unregistered slot')
        require((row['view'], row['table'], row['kind']) == ('disk', 'import', 'name'),
                'not a normal named disk import')
        require(row['module'] == module and row['name'] == row['selector'] == name,
                'module, name or slot mismatch')
        require(row['provider'] == 'host' and row['disposition'] == 'MAPPED', 'not mapped')
        require(row['forwarders'] == row['target_rva'] == '', 'forwarded or resolved target')
        registered[slot] = (service, Identity(module, name, slot))
        seen.add(service)
    require(seen == EXPECTED.keys(), 'incomplete service declarations')
    return registered


def direct_call(registered, identity, instruction, encoding, *, lookup_word, disk_word,
                guest_word, read_only, owner, resume, resume_owner):
    """An absolute FF /2 memory operand, not a guessed target of a computed transfer."""
    slot = identity.slot
    require(slot in registered and registered[slot][1] == identity, 'unregistered call identity')
    require(0 < lookup_word < 0x80000000 and disk_word == lookup_word, 'bound or overwritten disk IAT')
    require(read_only is True and guest_word == 0, 'mutable or overwritten guest IAT')
    pc, size, form, ops = instruction
    require(form == 'CALL' and size == CALL_SIZE and encoding == b'\xff\x15' + slot.to_bytes(WORD, 'little'),
            'not an absolute direct IAT call')
    # Exact shape disallows intervening writes, even partial overwrites of the temporary.
    tmp = ['unique', 0x5ef00, WORD]
    require(ops == [
        ['COPY', tmp, [['ram', slot, WORD]]],
        ['INT_SUB', ESP, [ESP, ['const', WORD, WORD]]],
        ['STORE', None, [['const', RAM_ID, 8], ESP, ['const', pc + CALL_SIZE, WORD]]],
        ['CALLIND', None, [tmp]],
    ], 'noncanonical call p-code')
    if not owner or owner != resume_owner or resume != pc + CALL_SIZE:
        raise NoContinuation(f'no same-owner continuation at {pc:#x}')
    return registered[slot][0]


def records(data, columns):
    lines = data.decode('ascii').splitlines()
    header = columns.split()
    require(lines and lines[0].split('\t') == header, 'unexpected TSV schema')
    for line in lines[1:]:
        values = line.split('\t')
        require(len(values) == len(header), 'malformed TSV row')
        yield dict(zip(header, values))


def pinned(path, expected):
    data = path.read_bytes()
    require(hashlib.sha256(data).hexdigest() == expected, f'unpinned {path.name}')
    return data


def validate(declarations, w2):
    policy = json.loads(pinned(w2 / 'policy.json', W2_POLICY))
    require(policy['root_image'] == 'sho.exe' and policy['images']['sho.exe']['sha256'] == IMAGE,
            'wrong policy input')
    rows = list(records(pinned(w2 / 'sites.tsv', W2_SITES),
                        'image view table iat_va module kind selector name provider disposition class forwarders target_rva'))
    registered = bind(records(declarations.read_bytes(), 'service module name slot'), rows)
    for row in rows:
        if row['image'] != 'sho.exe' or int(row['iat_va'], 16) not in registered:
            continue
        # W2's policy keys are uppercase. Both input strings were matched literally above.
        groups = policy['mapped_symbols'].get(row['module'].upper(), {})
        require(row['name'] in groups.get(row['class'], ()), 'not in W2 mapped class')
    return registered


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('declarations', type=Path)
    parser.add_argument('w2', type=Path, help='W2 ImportPolicy directory')
    args = parser.parse_args()
    try:
        result = validate(args.declarations, args.w2)
    except (OSError, ValueError) as error:
        parser.error(str(error))
    print(f'{len(result)} exact service identities; no call or host authorization')
