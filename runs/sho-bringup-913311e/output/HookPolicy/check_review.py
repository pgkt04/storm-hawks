"""Independently count W3 exact sites and compare the ImportReview ledger. Static reads only."""
import argparse
from bisect import bisect_left
from collections import Counter
import hashlib
import json
from pathlib import Path
import re
from struct import iter_unpack, unpack_from
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
import hook_policy as hp
from hook_policy import require

CALLS = 'f5d332357f883a7bd8c02e34a502151a958327877554b29a30e973527e76b904'
FUNCTIONS = 'd965f63dfb9c6eb93283b077f582240ae50d845d8a3a96c2cefdf9eab9b40d62'
INDEX = 'e340bc38f9365eaf7c36f22e82daf9087bb686f8992fc500b2ef3ee746ee7ab6'
BASE = 0x400000
MAX_INSTRUCTION = 15
# Only these four additional declarations are relevant for the zero-site cross-check.
EXCLUDED = {'string_length': ('strlen', '-'), 'string_compare': ('strcmp', '-'),
            'memory_copy': ('memcpy', '0x8a460c'), 'memory_set': ('memset', '0x8a4638')}
ALL = hp.EXPECTED | {service: (hp.CRT, name) for service, (name, _) in EXCLUDED.items()}


def discover(table, registered):
    """CallFacts is the scoped all-calls table, not a scan of the code or generated sources."""
    digest = hashlib.sha256()
    by_name = {name: service for service, name in ALL.items()}
    selected, indirect = {}, Counter()
    with table.open('rb') as source:
        for line in source:
            digest.update(line)
            if b'\tKERNEL32.dll\t' not in line and b'\tMSVCR80.dll\t' not in line:
                continue
            fields = line.decode('ascii').split('\t')
            module, name = fields[10:12]
            service = by_name.get((module, name))
            if not service:
                continue
            decision = fields[3]
            if decision in ('DIRECT_IMPORT_STUB', 'REG_FLOW_IAT', 'REG_ABI_IAT'):
                indirect[service, decision] += 1
                continue
            require(fields[2:5] == ['abs-mem', 'IAT', '1'] and fields[8] == '-' and fields[13] == 'MAPPED',
                    'unexpected call classification')
            pc = int(fields[0], 16)
            identity = hp.Identity(module, name, int(fields[9], 16))
            require(registered.get(identity.slot) == (service, identity), f'unregistered direct call {pc:#x}')
            require(pc not in selected, 'duplicate direct site')
            selected[pc] = identity
    require(digest.hexdigest() == CALLS, 'wrong CallFacts table')
    require({i.slot for i in selected.values()} == registered.keys(), 'declaration lacks a direct CALL')
    return selected, indirect


def owners(table, sites):
    points = sorted({a for pc in sites for a in (pc, pc + hp.CALL_SIZE)})
    found = {}
    for row in hp.records(hp.pinned(table, FUNCTIONS),
                          'entry_va name thunk name_source body_byte_count inclusive_ranges'):
        for interval in row['inclusive_ranges'].split(';'):
            lo, hi = (int(s, 16) for s in interval.split('-'))
            pos = bisect_left(points, lo)
            while pos < len(points) and points[pos] <= hi:
                addr = points[pos]
                require(addr not in found, 'ambiguous ownership')
                found[addr] = int(row['entry_va'], 16)
                pos += 1
    return found


def disk_slots(image, registered):
    # Pinned PE32 only. The .text and .rdata RVAs equal their file offsets in this image.
    opt = unpack_from('<I', image, 0x3c)[0] + 24
    directory = opt + 96
    address, length = unpack_from('<II', image, directory + 8)
    require(unpack_from('<6I', image, directory + 11 * 8) ==
            (0, 0, hp.IAT_START - BASE, hp.IAT_SIZE, 0, 0), 'bound, delay or changed IAT directory')
    descriptors = {}
    for lookup, stamp, chain, name, first in iter_unpack('<5I', memoryview(image)[address:address + length]):
        if not first:
            break
        module = image[name:image.index(0, name)].decode('ascii')
        if module in (hp.CRT, hp.KERNEL):
            require(module not in descriptors and lookup and not stamp and not chain, 'bound or ambiguous import')
            descriptors[module] = lookup, first
    words = {}
    for slot, (_, identity) in registered.items():
        lookup, first = descriptors[identity.module]
        offset = slot - BASE - first
        require(offset >= 0, 'outside module IAT')
        entry, = unpack_from('<I', image, lookup + offset)
        require(image.startswith(identity.name.encode('ascii') + b'\0', entry + 2), 'lookup name mismatch')
        word, = unpack_from('<I', image, slot - BASE)
        words[slot] = entry, word
    return words


def guest_iat(path):
    # Only the first page and its record are required. No generated C++ is run.
    with path.open('rb') as source:
        head = source.read(24 * 1024)
        source.seek(-32 * 1024, 2)
        tail = source.read().split(b'constexpr Page records[] = {', 1)
    require(len(tail) == 2 and tail[1].count(b'{0x8a4000,') == 1 and
            b'{0x8a4000, Rights::read, prefix(page_8a4000)}' in tail[1], 'missing read-only IAT page')
    page = re.search(rb'constexpr pcode::u8 page_8a4000\[\] =\s*((?:"(?:\\x[\da-f]{2})+"\s*)+);', head)
    require(page, 'malformed IAT literal')
    data = bytes.fromhex(re.sub(rb'[\s"\\x]', b'', page[1]).decode('ascii'))
    require(len(data) >= hp.IAT_SIZE, 'short IAT page')
    return data


def collect(repo, services):
    w3 = repo / 'runs/sho-wave3-913311e'
    export = w3 / 'export'
    registered = hp.validate(services, repo / 'runs/sho-wave2-913311e/output/ImportPolicy')
    sites, indirect = discover(w3 / 'output/CallFacts/call_targets.tsv', registered)
    owner = owners(export / 'functions.tsv', sites)
    image = hp.pinned(repo / 'Storm Hawks Sky Race/dev/game/sho.exe', hp.IMAGE)
    disk = disk_slots(image, registered)
    guest = guest_iat(repo / 'runs/sho-whole-913311e/generated/image_data.cpp')
    sys.path.insert(0, str(repo / 'tools'))
    from ghidra_listing import Listing
    hp.pinned(export / 'indexed/index.json', INDEX)
    listing = Listing(export / 'indexed')
    require(listing.index['ram_id'] == hp.RAM_ID and listing.names[(16, 4)] == 'ESP', 'wrong listing ABI')
    results = {}
    for pc, identity in sites.items():
        probe = listing.instructions(pc, pc + hp.CALL_SIZE + MAX_INSTRUCTION)
        insn = next(probe)
        resume = next(probe)[0]
        probe.close()
        slot = identity.slot
        code = image[pc - BASE:pc - BASE + hp.CALL_SIZE]
        lookup, word = disk[slot]
        current, = unpack_from('<I', guest, slot - hp.IAT_START)
        try:
            service = hp.direct_call(registered, identity, insn, code, lookup_word=lookup, disk_word=word,
                                     guest_word=current, read_only=True, owner=owner.get(pc), resume=resume,
                                     resume_owner=owner.get(resume))
            outcome = 'exact_same_owner'
        except hp.NoContinuation:
            service = registered[slot][0]
            outcome = 'reject_owner'
        results[pc] = (service, f'{identity.module}!{identity.name}', hex(slot), code.hex(),
                       hex(owner[pc]) if pc in owner else '-', hex(resume),
                       hex(owner[resume]) if resume in owner else '-', outcome)
    return results, indirect


def compare(review, results, indirect):
    columns = 'pc owner resume resume_owner service import slot encoding copy_unique abi arg_words pre_call_esp_delta eligibility'
    ledger = {}
    for row in hp.records((review / 'sites.tsv').read_bytes(), columns):
        pc = int(row['pc'], 16)
        require(pc not in ledger, 'duplicate peer site')
        ledger[pc] = tuple(row[k] for k in 'service import slot encoding owner resume resume_owner eligibility'.split())
    require(ledger == results, 'site identity, bytes, ownership or disposition disagreement')
    slots = {r[0]: r[2] for r in results.values()}
    slots.update({service: slot for service, (_, slot) in EXCLUDED.items()})
    exact = Counter(r[0] for r in results.values())
    accepted = Counter(r[0] for r in results.values() if r[-1] == 'exact_same_owner')
    columns = 'service import slot abi arg_words pre_call_esp_delta exact_sites same_owner_sites other_resolved_calls'
    seen = set()
    for row in hp.records((review / 'services.tsv').read_bytes(), columns):
        key = row['service']
        require(key in ALL and key not in seen and row['import'] == '!'.join(ALL[key]) and
                row['slot'] == slots[key], 'peer service mismatch')
        seen.add(key)
        counts = ','.join(f'{k}:{n}' for (s, k), n in sorted(indirect.items()) if s == key) or '-'
        require((int(row['exact_sites']), int(row['same_owner_sites']), row['other_resolved_calls']) ==
                (exact[key], accepted[key], counts), f'peer count mismatch: {key}')
    require(seen == ALL.keys(), 'incomplete peer census')
    return {'exact_forms': sum(exact.values()), 'same_owner': sum(accepted.values()),
            'reject_owner': {hex(pc): row[0] for pc, row in results.items() if row[-1] == 'reject_owner'},
            'excluded_other_forms': sum(indirect.values()), 'same_owner_by_service': dict(accepted),
            'review_agrees': True, 'host_calls_granted': 0}


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('repo', type=Path)
    parser.add_argument('declarations', type=Path)
    parser.add_argument('review', type=Path)
    args = parser.parse_args()
    try:
        print(json.dumps(compare(args.review, *collect(args.repo.resolve(), args.declarations)), indent=2, sort_keys=True))
    except (OSError, ValueError) as error:
        parser.error(str(error))
