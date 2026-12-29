"""Inert PE32 / cached flat-image cross-check. No discovery or resolution on the host."""
import argparse
import csv
import hashlib
import json
import re
import struct
from collections import Counter, defaultdict
from pathlib import Path

REV = '913311e027f30ba27b887cb5a66569b8ffe7329d'
GAME = Path('Storm Hawks Sky Race/dev/game')
PE_HASH = {
    'sho.exe': '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    'fmod_event.dll': '8ce7f1ed5a0dfadbfabeff7827210a6200e597dc41672456a5c0246bba95c1c5',
    'fmodex.dll': 'a63a5d0351bdd626b4c5d4951de39a8d91020b4bef75003d75b412c972c2da53',
    'umbra.dll': '346de4fb3a50ca53c496a912c31593097c62da181d79f25fd7daa93a1ad73937',
    'libeay32.dll': 'ec2f01cf600849e6519bf25756e5aa5370ee720a4849374193cc631583a50dba',
    'ssleay32.dll': 'f93b383ae5009f42203a89d4f50065f492c512e5db92672896c1565846f8f7fa',
}
CACHE_HASH = {
    'fmodex': {
        'image.bin': 'c159b46f7bee75594f6a8c2980c79c866103815f4e59a2475b117ebf8da04a15',
        'imports.tsv': '560b2fbec9411beaa55bd5301216e4c61728030da2f84f3af65d174b41380055',
        'sections.tsv': '171cd63928d0858a98b87875fc16cfe381256f99b2b4dfc8fa09c0a0cd91787a',
    },
    'umbra': {
        'image.bin': '38f29dcdbe74036e008db1a97a307ff8137a62a55f36141e41c6898a87532884',
        'imports.tsv': '72759da1949c5a3990abd1d129543a899796067c713dead5235f98808fc421f3',
        'sections.tsv': '86f9b81ff6c8ff531ca24f5e21586d5ecb01eebb7bafc8cfe2636cdd6e32f00c',
    },
}


def require(ok, note):
    if not ok:
        raise ValueError(note)


def pinned(path, digest):
    data = path.read_bytes()
    require(hashlib.sha256(data).hexdigest() == digest, 'Unexpected input: ' + path.name)
    return data


def u32(b, off):
    return struct.unpack_from('<I', b, off)[0]


def u16(b, off):
    return struct.unpack_from('<H', b, off)[0]


def string(b, k):
    return b[k:b.index(0, k)].decode('ascii')


def locate(b, needle):
    pos = b.find(needle)
    while pos != -1:
        yield pos
        pos = b.find(needle, pos + 1)


class PE:
    """Only the six pinned, file-backed PE32 views, never a loaded module."""
    def __init__(self, b):
        self.b = b
        h = u32(b, 60)
        opt = h + 24
        require(b[h:h + 4] == b'PE\0\0' and u16(b, h + 4) == 332 and u16(b, opt) == 267, 'not x86 PE32')
        self.base = u32(b, opt + 28)
        start = opt + u16(b, h + 20)
        self.sections = [struct.unpack_from('<III', b, start + i * 40 + 12) for i in range(u16(b, h + 6))]
        self.imports = {}
        self.descriptors = []
        r = u32(b, opt + 104)
        while True:
            ilt, _, _, dll, iat = struct.unpack_from('<5I', b, self.file(r))
            if not dll:
                break
            module = string(b, self.file(dll))
            index = self.file(ilt or iat)
            j = 0
            while (v := u32(b, index + j)):
                symbol = '#' + str(v & 65535) if v >> 31 else string(b, self.file(v) + 2)
                require(iat + j not in self.imports, 'duplicate packed IAT slot')
                self.imports[iat + j] = (module, symbol)
                j += 4
            self.descriptors.append(dict(descriptor_rva=hex(r), module=module, iat_va=hex(self.base + iat), slots=j // 4))
            r += 20
        self.exports = {}
        self.name = None
        ed = u32(b, opt + 96)
        if ed:
            e = self.file(ed)
            self.name_rva = u32(b, e + 12)
            self.name = string(b, self.file(self.name_rva))
            eat, names, indexes = [self.file(u32(b, e + delta)) for delta in (28, 32, 36)]
            for j in range(u32(b, e + 24)):
                symbol = string(b, self.file(u32(b, names + j * 4)))
                self.exports[symbol] = u32(b, eat + u16(b, indexes + j * 2) * 4)

    def file(self, rva):
        return next(raw + rva - start for start, size, raw in self.sections if start <= rva < start + size)

    def summary(self):
        out = dict(base=hex(self.base), ordinary=self.descriptors, named_exports=len(self.exports),
                   distinct_named_target_rvas=len(set(self.exports.values())))
        if self.name:
            out.update(export_dll=self.name, export_dll_rva=hex(self.name_rva), export_dll_file=hex(self.file(self.name_rva)))
        return out


def compare_flat(root, stem, pe):
    folder = root / 'runs/inspection' / stem
    files = {n: pinned(folder / n, h) for n, h in CACHE_HASH[stem].items()}
    b = files['image.bin']
    sections = {row['section']: row for row in csv.DictReader(files['sections.tsv'].decode().splitlines(), delimiter='\t')}
    first = int(sections['.text']['rva'], 0)
    base = pe.base + first
    end = int(sections['.text']['virtual_size'])
    rd = int(sections['.rdata']['rva'], 0) - first
    require(len(b) == int(sections['.reloc']['rva'], 0) + int(sections['.reloc']['raw_size']) - first, 'flat extent')
    slots = {}
    for row in csv.DictReader(files['imports.tsv'].decode().splitlines(), delimiter='\t'):
        offset = int(row['iat_rva'], 0) - first
        require(offset not in slots and rd <= offset < rd + int(sections['.rdata']['virtual_size']), 'IAT slot location')
        slots[offset] = row['module'], row['symbol']
    groups = Counter(mod for mod, sym in slots.values())
    top = max(slots) + 8
    gaps = [hex(base + k) for k in range(rd, top, 4) if k not in slots]
    require(not any(b[rd:top]), 'nonempty flat IAT')
    keys = Counter((mod.lower(), sym) for mod, sym in slots.values())
    packed = [dict(slot_va=hex(pe.base + r), module=mod, symbol=sym, in_flat=(mod.lower(), sym) in keys)
              for r, (mod, sym) in pe.imports.items()]
    packed_modules = {m.lower() for m, s in pe.imports.values()}
    flat_modules = {m.lower() for m in groups}
    # Independent byte-pattern scan, including overlap. Keep data coincidences and non-IAT FF15/25 separate.
    refs = defaultdict(lambda: defaultdict(list))
    outside = []
    for off, (module, symbol) in sorted(slots.items()):
        needle = struct.pack('>I', off)
        for k in locate(b, needle):
            if k + 4 > end:
                outside.append(dict(flat_off=hex(k), match=symbol))
                continue
            prefix = b[k-2:k]
            if prefix == b'\xff\x15':
                label = 'call_mem'
            elif prefix == b'\xff\x25':
                label = 'jmp_mem'
            elif prefix[0] in (0x8b, 0x3b) and prefix[1] & 0xc7 == 5:
                label = 'mov_reg_mem' if prefix[0] == 0x8b else 'cmp_reg_mem'
            elif prefix[1] == 0xa1:
                label = 'mov_eax_mem'
                k += 1
            else:
                raise ValueError('unclassified operand at ' + hex(k))
            refs[off][label].append(hex(base + k - 2))
    totals = Counter()
    for forms in refs.values():
        for kind, vas in forms.items():
            totals[kind] += len(vas)
    census = [dict(iat_va=hex(base+k), iat_rva=hex(first+k), flat_off=hex(k), module=m, symbol=s, sites=refs.get(k, {}))
              for k, (m, s) in sorted(slots.items())]
    controls = Counter({n: 0 for n in ('BE_flat', 'BE_rva', 'LE_flat', 'LE_rva', 'LE_preferred_va')})
    others = []
    for hit in re.compile(rb'\xff[\x15\x25]').finditer(b, 0, end):
        pos = hit.end()
        be = struct.unpack_from('>I', b, pos)[0]
        le = u32(b, pos)
        for label, value in [('BE_flat', be), ('BE_rva', be-first), ('LE_flat', le), ('LE_rva', le-first), ('LE_preferred_va', le-base)]:
            controls[label] += value in slots
        if be not in slots:
            others.append(dict(site=hex(base+hit.start()), form='call' if hit[0][1] == 0x15 else 'jmp',
                               candidate_va=hex(base+be) if be < len(b) else None))
    strings = []
    for hit in re.finditer(rb'(?i)[a-z0-9_\\-]*\.dll\x00', b):
        pos = hit.start()
        strings.append(dict(literal=string(b, pos), va=hex(base+pos),
                            operand_vas=[hex(base+k) for k in locate(b, struct.pack('>I', pos)) if k < end]))
    return dict(flat_base=hex(base), length=len(b), text_end_exclusive=hex(base+end),
                modules=groups, slot_count=len(slots), packed_slots=packed,
                duplicate_module_symbols=[list(k) for k, v in keys.items() if v > 1],
                packed_only_modules=sorted(packed_modules-flat_modules), flat_only_modules=sorted(flat_modules-packed_modules),
                iat_all_zero_span=[hex(rd), hex(top)], unlisted_iat_dwords_va=gaps,
                ff15_ff25_controls=controls, ff15_ff25_not_iat=others, match_forms=totals,
                slots_without_call_or_jmp=[x['symbol'] for x in census if not {'jmp_mem','call_mem'}.intersection(x['sites'])],
                slots_without_match=[x['symbol'] for x in census if not x['sites']],
                multiple_jmp_sites={x['symbol']: x['sites']['jmp_mem'] for x in census if len(x['sites'].get('jmp_mem', ())) > 1},
                non_text_coincidences=outside, dll_strings=strings, slots=census), b


def link(importer, provider):
    names = [sym for mod, sym in importer.imports.values() if mod.lower() == provider.name.lower()]
    targets = {provider.exports[n] for n in names if n in provider.exports}
    return dict(requested=len(names), unique=len(set(names)), absent=sorted(set(names)-provider.exports.keys()),
                distinct_target_rvas=len(targets))


def path_evidence(sho, event, core, flat):
    """Check selected call edges, constants, vt and slot joins; this is not a CFG interpreter."""
    calls = {}
    for n, b, origin, sites in [
        ('sho', sho.b, sho.base, [0x813d16]),
        ('event', event.b, event.base, [0x2d87, 0x132c3, 0x132e9, 0x162ae, 0x162d2, 0x16320, 0x16344, 0x163aa]),
        ('core', flat, core.base, [0x1d477, 0x708f9, 0x653bb, 0x653cd, 0x65404, 0x6543f, 0x6547a, 0x654b5, 0x654e8, 0x65523, 0x65552, 0x65753, 0x2d51])]:
        for site in sites:
            r = site - origin if n == 'sho' else site
            off = sho.file(r) if n == 'sho' else event.file(r) if n == 'event' else r-4096
            require(b[off] == 0xe8, 'expected rel32 call')
            calls[n + ':' + hex(origin+r)] = hex(origin+r+5+struct.unpack_from('<i', b, off+1)[0])
    joins = []
    for pe, provider, thunk, site in [(sho, event, 0x817958, 'sho:0x813d16'), (event, core, 0x1001a2c0, 'event:0x10016320')]:
        p = pe.file(thunk-pe.base)
        require(int(calls[site], 0) == thunk and pe.b[p:p+2] == b'\xff\x25', 'import thunk')
        iat = u32(pe.b, p+2)
        module, name = pe.imports[iat-pe.base]
        require(module.lower() == provider.name.lower(), 'provider name')
        joins.append(dict(site=site, thunk=hex(thunk), import_slot=hex(iat), module=module, symbol=name,
                          provider_va=hex(provider.base + provider.exports[name])))
    e = event.b
    vt = u32(e, event.file(0x15925))
    table = {hex(delta): hex(u32(e, event.file(vt-event.base+delta))) for delta in (0, 12, 16, 0x94)}
    literals = {}
    for r in (0x132e4, 0x1626c, 0x16279, 0x162bf, 0x162ff):
        k = event.file(r)
        require(e[k] == 0x68, 'event literal')
        literals[hex(event.base+r)] = string(e, event.file(u32(e, k+1)-event.base))
    evidence = {}
    for r in (0x1628e, 0x162a3, 0x16266):
        evidence[hex(event.base+r)] = event.imports[u32(e, event.file(r)+2)-event.base][1]
    extra = {}
    for name in ('wnaspi32.dll', 'WSOCK32.dll'):
        start = e.index(name.encode() + b'\0')
        # This image's .rdata RVA and raw offset coincide.
        require(event.file(start) == start, 'event string offset')
        extra[name] = dict(file_offset=hex(start), pointer_offsets=[hex(k) for k in locate(e, struct.pack('<I', event.base+start))])
    return dict(call_rel32=calls, joins=joins, event_vtable=hex(vt), event_vtable_targets=table,
                event_literals=literals, event_import_uses=evidence, event_non_descriptor_strings=extra,
                sho_cwd_slots={name:hex(sho.base+rva) for rva, (_, name) in sho.imports.items() if name.startswith('SetCurrentDirectory')})


def plugin_names(pes, b):
    # Read the six sprintf templates and two direct names from their push operands.
    def literal(rva, opcode):
        off = rva - 4096
        require(b[off] == opcode, 'plugin literal at ' + hex(rva))
        return string(b, struct.unpack_from('>I', b, off+1)[0])

    affixes = (literal(0x653e7, 0xbe), literal(0x653e2, 0xbf))
    names = {}
    for r in (0x653f1, 0x6542c, 0x65467, 0x654a2, 0x654d5, 0x65510, 0x6554a, 0x6574b):
        value = literal(r, 0x68)
        if value.startswith('%s') and value.endswith('%s'):
            value = affixes[0] + value[2:-2] + affixes[1]
        names[hex(0x10000000 + r)] = value
    return dict(lookup_name_by_push_va=names, named_export_overlap_by_packaged_dll={
        n: sorted(set(names.values()) & pe.exports.keys()) for n, pe in pes.items() if n.endswith('.dll')})


def loaders(info, b):
    # Reviewed loader use sites; MOV-to-register followed by CALL reg is not an FF15.
    base = int(info['flat_base'], 0)
    out = []
    for slot in info['slots']:
        if slot['symbol'] not in ('LoadLibraryA', 'GetModuleHandleA'):
            continue
        for site in slot['sites'].get('call_mem', []):
            off = int(site, 0) - base
            if b[off-5] == 0x68:
                value = string(b, struct.unpack_from('>I', b, off-4)[0])
            elif int(site, 0) == 0x1008157a:
                value = 'NULL (current executable)'
            elif int(site, 0) == 0x10002efe:
                value = 'wrapper argument (avrt.dll or computed plugin path)'
            else:
                raise ValueError('unclassified loader site ' + site)
            out.append(dict(api=slot['symbol'], site=site, argument=value))
        for site in slot['sites'].get('mov_reg_mem', []):
            if site == '0x100010fd':
                for call, prefix in ((0x1000110c, ''), (0x10001156, '<system>\\'), (0x10001197, '<windows>\\')):
                    require(b[call-base:call-base+2] == b'\xff\xd6', 'call esi')
                    name = string(b, struct.unpack_from('>I', b, 0x100010ec-base)[0])
                    out.append(dict(api=slot['symbol'], site=hex(call), register_source=site, argument=prefix+name))
            elif site == '0x1000bfc1':
                for call in (0x1000bfda, 0x1000bff0):
                    require(b[call-base:call-base+2] == b'\xff\xd7', 'call edi')
                    name = string(b, struct.unpack_from('>I', b, call-base-4)[0])
                    out.append(dict(api=slot['symbol'], site=hex(call), register_source=site, argument=name))
            else:
                raise ValueError('unclassified register loader at ' + site)
    return sorted(out, key=lambda x: x['site'])

def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('repo', type=Path)
    p.add_argument('output_json', type=Path)
    args = p.parse_args()
    pes = {name: PE(pinned(args.repo / GAME / name, h)) for name, h in PE_HASH.items()}
    sho, event, core = (pes[k] for k in ('sho.exe','fmod_event.dll','fmodex.dll'))
    f, fb = compare_flat(args.repo, 'fmodex', core)
    u, ub = compare_flat(args.repo, 'umbra', pes['umbra.dll'])
    f['reviewed_loader_calls'] = loaders(f, fb)
    u['reviewed_loader_calls'] = loaders(u, ub)
    report = dict(revision=REV, input_sha256=dict(game=PE_HASH, inspection=CACHE_HASH),
                  pe={n: pe.summary() for n, pe in pes.items()}, flat=dict(fmodex=f, umbra=u),
                  sho_imports_event=link(sho, event), event_imports_core=link(event, core),
                  plugin_path=path_evidence(sho, event, core, fb), plugin_names=plugin_names(pes, fb),
                  runtime_observation='none')
    args.output_json.write_text(json.dumps(report, indent=2, sort_keys=True) + '\n', encoding='utf-8', newline='\n')
    for name, x in report['flat'].items():
        print(name, {k: x[k] for k in ('modules','match_forms','ff15_ff25_controls','slots_without_match','multiple_jmp_sites')})
    print(report['sho_imports_event'], report['event_imports_core'], report['plugin_names'])


if __name__ == '__main__':
    main()
