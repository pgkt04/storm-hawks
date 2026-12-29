"""Validate inert BigWorld registration wrappers whose code begins below the entry.

Use collect and publish from separate managed requests. No new listing bytes,
callback registrations or runtime dispatch permissions are supplied here.
"""
import csv
import hashlib
import io
import json
import re

from listing.owner_overlay import IMAGE, Overlay, RUNS, components, pinned, require


BASE = 0x400000
COLUMNS = ['entry', 'name', 'registration', 'slot', 'destination', 'ranges']
PROFILE = Overlay('backward', RUNS / 'sho-script-owners-913311e/export',
                  '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226',
                  '994e8b02d9edd0d809dff16eacdde0218b1c7a52251a51bc8663ad0605de34b9')
ROOT = RUNS / 'sho-backward-methods-913311e'
PROPOSAL = 'f5a6ae7950cdb01c6dddd107125af74c2fdffaeabaf6727af30a4a1158a5d589'
PREFLIGHT = '35689f71ec386871bbb6091f9a43115a3c6407d9009fce7ab8875eb88f13228c'


def candidates(raw, known, read, instruction):
    rows = csv.DictReader(io.StringIO(raw.decode('ascii')), delimiter='\t')
    require(rows.fieldnames == COLUMNS, 'wrong backward-method header')
    result, previous = {}, 0
    for row in rows:
        entry, root, slot, destination = (int(row[k], 16) for k in ('entry', 'registration', 'slot', 'destination'))
        require(entry not in known and root in known and 0x8a4a48 < slot < 0x8a68d0 and not slot % 4 and
                entry % 16 == 0 and previous < destination < entry, 'unconfirmed method origin')
        wrapper = read(entry, 9)
        require(wrapper[:4] in (b'\x8b\x44\x24\x08', b'\x8b\x4c\x24\x08') and wrapper[4:5] == b'\xe9' and
                entry+9+int.from_bytes(wrapper[5:], 'little', signed=True) == destination, 'wrong backward tail')
        prologue = read(root, 25)
        require(read(slot, 4) == root.to_bytes(4, 'little') and prologue[:5] == b'\x68' + entry.to_bytes(4, 'little') and
                prologue[5] == prologue[10] == 0x68 and prologue[15] == 0xb9 and prologue[20:] ==
                b'\xe8' + (0x65a6a0-root-25).to_bytes(4, 'little', signed=True), 'unconfirmed registrar')
        name = row['name'].encode('ascii') + b'\0'
        require(read(int.from_bytes(prologue[6:10], 'little'), len(name)) == name and
                read(int.from_bytes(prologue[11:15], 'little'), 9) == b'BigWorld\0', 'method identity')
        sections = []
        for fragment in row['ranges'].split(';'):
            require(re.fullmatch('[0-9a-f]{8}-[0-9a-f]{8}', fragment), 'invalid fragment')
            first, last = (int(x, 16) for x in fragment.split('-'))
            require(destination <= first <= last < entry+9, 'range beyond owner')
            pc, pieces = first, []
            while pc <= last:
                code = instruction(pc)
                require(code and pc+len(code) <= last+1 and code == read(pc, len(code)), 'unlisted or partial instruction')
                pieces.append(code)
                pc += len(code)
            sections.append((first, pieces))
        bounds = components(entry, sections)
        require(bounds[0][0] == destination and bounds[-1][1] == entry+9 and
                sections[-1][1][-2:] == [wrapper[:4], wrapper[4:]], 'incomplete method or wrong entry partition')
        result[entry] = sections
        previous = entry+9
    require(result, 'empty owner proposal')
    return result


def qualify(program, raw, known):
    return registered(program, raw, known, PROFILE, ROOT, PROPOSAL, PREFLIGHT)


def registered(program, raw, known, profile, root, proposal, preflight):
    report = json.loads(pinned(root / 'checks/preflight.json', preflight))
    require(report['proposal_sha256'] == proposal == hashlib.sha256(raw).hexdigest() and
            report['baseline_owners'] == profile.owners and report['approval'] is False, 'wrong ownership proof')
    with (RUNS.parent / report['baseline'] / 'generated/sites.tsv').open('rb') as sites:
        require(hashlib.file_digest(sites, 'sha256').hexdigest() == report['sites_sha256'], 'wrong baseline ledger')
    image = pinned(RUNS.parent / 'Storm Hawks Sky Race/dev/game/sho.exe', IMAGE)
    address = program.getAddressFactory().getDefaultAddressSpace().getAddress
    listing = program.getListing()

    def read(pc, length):
        require(BASE <= pc and pc+length <= BASE+len(image), 'read outside file-backed image')
        return image[pc-BASE:pc-BASE+length]

    def instruction(pc):
        item = listing.getInstructionAt(address(pc))
        require(item is not None, 'absent listing record')
        return bytes(item.getBytes())

    selection = candidates(raw, known, read, instruction)
    require(list(map(hex, selection)) == report['eligible'], 'approval set differs from review')
    return selection
