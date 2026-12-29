"""Static census + negative controls for shift_shapes. Never execute generated C++ or evaluate any IR."""
import argparse
import csv
import gzip
import hashlib
import json
import sys
from collections import Counter
from copy import deepcopy
from pathlib import Path


HASHES = {
    'image': '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    'listing': 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
    'widths': 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f',
    'owners': 'c09f51c817ecc91df5a06f6199f1b19700f0ddcf1c6512be8c2cbde896ca868b',
    'sites': '9b5ee5e59ed724f9816b6081886bcd0e381ea26a25c4acadfde36c78a68ca41a',
}


def check(ok, message):
    if not ok:
        raise AssertionError(message)


def digest(path):
    with path.open('rb') as stream:
        return hashlib.file_digest(stream, 'sha256').hexdigest()


def raw_statement(form, raw):
    """Independent field extraction used to compare only emitted source text, never its effects."""
    modrm = raw[2]
    direction = {'SHLD': 'left', 'SHRD': 'right'}[form]
    return [f'double_shift_reg<DoubleShift::{direction}>(s,{4 * (modrm % 8)},{4 * ((modrm // 8) % 8)},0x{raw[3]:x}u);',
            's.retire();']


def controls(shape, emit, examples):
    rejected, accepted = Counter(), Counter()
    pc = emit.TEXT[0]
    prefix = bytes(pc - emit.BASE)
    for form, (example, raw) in sorted(examples.items()):
        # Use the actual inert JSON arrays. The only changes below are to *metadata*.
        # No register values, status flag values, or interpreter are involved.
        ops = deepcopy(example[3])
        row = [pc, 4, form, ops]
        image = prefix + raw

        def reject(label, row=row, image=image, widths=b''):
            try:
                shape.lower(row, image, widths)
            except emit.Refuse:
                rejected[label] += 1
            else:
                raise AssertionError((form, label))

        def field(label, seq, i, value):
            old = seq[i]
            seq[i] = value
            try:
                reject(label)
            finally:
                seq[i] = old

        check(shape.lower(row, image, b'') == raw_statement(form, raw), 'relocated register signature')
        accepted['relocated'] += 1
        for i in range(4):
            for bit in range(8):
                changed = bytearray(raw)
                changed[i] ^= 1 << bit
                reject('single_raw_bit', image=prefix + changed)
        for byte in (0x66, 0x67, 0xf0, 0xf2, 0xf3, 0x26, 0x2e, 0x36, 0x3e, 0x64, 0x65):
            reject('prefix', row=[pc, 5, form, ops], image=prefix + bytes([byte]) + raw)
        reject('cl', row=[pc, 3, form, ops], image=prefix + bytes([0x0f, raw[1] | 1, raw[2]]))
        for mod in (0, 1, 2):
            reject('memory_mod', image=prefix + raw[:2] + bytes([(raw[2] & 63) | mod << 6, raw[3]]))
        for value in (b'\x04', b'\x00', b'\x04\x04', None, False, bytearray(), memoryview(b'')):
            reject('selector_or_type', widths=value)
        for value in (None, bytearray(image), memoryview(image), image[:-1], b''):
            reject('missing_or_wrong_image', image=value)
        for name in ('SHL', 'SHR', 'SHRD' if form == 'SHLD' else 'SHLD', form.lower(), None, {}):
            field('mnemonic', row, 2, name)
        for value in (0, 3, 5, True, 4.0, None):
            field('extent', row, 1, value)
        for value in (pc - 1, emit.TEXT[1] - 3, -1, True, float(pc), None):
            field('extent', row, 0, value)
        for value in (None, {}, b'', row[1:], row + [None]):
            reject('record', row=value)
        for value in (None, {}, True, b'', []):
            field('malformed_graph', row, 3, value)

        # Each opcode, operation order, input order, arity, output, and EVERY varnode
        # space/offset/width participates. Include a float equal to the integer to
        # exercise the typed JSON check. Restore before testing another change.
        for i, item in enumerate(ops):
            code, out, ins = item
            field('opcode', item, 0, 'INT_SUB' if code == 'INT_ADD' else 'INT_ADD')
            field('operation_length', ops, i, item + [None])
            field('null_output', item, 1, None)
            field('input_arity', item, 2, ins[:-1])
            field('input_arity', item, 2, ins + [out])
            reject('missing_effect', row=[pc, 4, form, ops[:i] + ops[i+1:]])
            reject('inserted_effect', row=[pc, 4, form, ops[:i] + [item] + ops[i:]])
            if i + 1 < len(ops):
                ops[i], ops[i + 1] = ops[i + 1], ops[i]
                reject('effect_order')
                ops[i], ops[i + 1] = ops[i + 1], ops[i]
            if len(ins) == 2 and ins[0] != ins[1]:
                field('operand_order', item, 2, list(reversed(ins)))
            for node in (out, *ins):
                space, off, size = node
                field('node_space', node, 0, 'ram' if space != 'ram' else 'register')
                field('node_offset', node, 1, off ^ 1)
                field('node_width', node, 2, 1 if size == 4 else 4)
                field('numeric_offset_type', node, 1, float(off))
                field('numeric_width_type', node, 2, float(size))
                if size == 1:
                    field('numeric_width_type', node, 2, True)
                if off in (0, 1):
                    field('numeric_offset_type', node, 1, bool(off))

        # Consistent renames of all references (not just broken use/def) are still
        # not the pinned graph. The two select fragments intentionally reuse slots.
        for label, before, after in (('renamed_scratch', ['unique', 0x100, 1], ['unique', 0x101, 1]),
                                     ('renamed_flag', ['register', 512, 1], ['register', 516, 1])):
            changed = deepcopy(ops)
            touched = 0
            for _, out, ins in changed:
                for node in (out, *ins):
                    if node == before:
                        node[:] = after
                        touched += 1
            check(touched >= 2, label)
            reject(label, row=[pc, 4, form, changed])
        # Plausible but not literal SHRD OF arm repair must *not* be admitted.
        if form == 'SHRD':
            changed = deepcopy(ops)
            first, second = changed[22][2], changed[25][2]
            check(first[1] == ['const', 0, 1] and second[1][0] == 'unique', 'SHRD OF fixture')
            first[1], second[1] = second[1], first[1]
            reject('different_overflow_graph', row=[pc, 4, form, changed])

        # Positive structural controls outside the observed per-site literals.
        # These vary ModRM/imm8 and their matching varnode labels, not any guest state.
        old_dst = 4 * (raw[2] & 7)
        old_src = 4 * ((raw[2] >> 3) & 7)
        check(old_dst != old_src, 'two independently named operands required by test')
        for j, imm8 in enumerate((0, 1, 31, 32, 63, 127, 128, 255)):
            dst, src = j, (7 - j if j % 2 else j)
            cc = deepcopy(ops)
            for _, out, ins in cc:
                for node in (out, *ins):
                    if node[0] == 'register' and node[2] == 4:
                        node[1] = {old_dst: dst * 4, old_src: src * 4}[node[1]]
            cc[0][2][0] = ['const', imm8, 4]
            encoding = raw[:2] + bytes([0xc0 | (src << 3) | dst, imm8])
            check(shape.lower([pc, 4, form, cc], prefix + encoding, b'') == raw_statement(form, encoding),
                  'rebound register or immediate not honored')
            accepted['paired_metadata'] += 1
    return {'refused': dict(sorted(rejected.items())), 'refused_total': sum(rejected.values()),
            'accepted': dict(sorted(accepted.items())), 'accepted_total': sum(accepted.values())}


def census(root, destination):
    scripts = Path(__file__).resolve().parent
    whole = root / 'tools/lift/whole'
    sys.path[:0] = [str(scripts), str(whole), str(whole.parent / 'integer')]
    import emit
    import shift_shapes as shape

    export = root / 'runs/sho-methods-913311e/approved/export'
    listing = export / 'indexed/sho.text.jsonl.gz'
    paths = {'image': root / 'Storm Hawks Sky Race/dev/game/sho.exe', 'owners': export / 'functions.tsv',
             'listing': listing, 'widths': listing.with_suffix('.gz.widths'),
             'sites': root / 'runs/sho-crt-edges-913311e/generated/sites.tsv'}
    actual = {name: digest(path) for name, path in paths.items()}
    check(actual == HASHES, f'baseline identities differ: {actual}')
    image = paths['image'].read_bytes()
    widths = paths['widths'].read_bytes()

    sites = {}
    with paths['sites'].open('rb') as source:
        heading = next(source).decode('ascii').rstrip('\r\n').split('\t')
        for line in source:
            if b'\tSHLD\t' not in line and b'\tSHRD\t' not in line:
                continue
            site = dict(zip(heading, line.decode('ascii').rstrip('\r\n').split('\t'), strict=True))
            va = int(site['va'], 16)
            check(va not in sites and site['kind'] == 'stop' and not site['target']
                  and site['reason'] == 'instruction:' + site['mnemonic'], 'unexpected W14 baseline')
            sites[va] = site
    owner_ids = {int(s['owner'], 16) for s in sites.values()}
    with paths['owners'].open(encoding='ascii', newline='') as src:
        owner_ranges = {entry: emit.bounds(r) for r in csv.DictReader(src, delimiter='\t')
                        if (entry := int(r['entry_va'], 16)) in owner_ids and r['thunk'] == '0'}
    check(owner_ranges.keys() == owner_ids, 'unowned record or thunk')

    examples, counts, raw_forms, by_owner, immediates = {}, Counter(), Counter(), Counter(), Counter()
    seen = set()
    cursor = 0
    rows = ['va\towner\tform\tencoding\tops\twidths_offset\twidths_hex\tdst_gpr_off\tsrc_gpr_off\timm8\n']
    with gzip.open(listing, 'rb') as stream:
        for line in stream:
            # Same selector cursor as generate.emit, including rows not in our census.
            end = cursor + line.count(b'["space",')
            if b',"SHLD",' in line or b',"SHRD",' in line:
                row = json.loads(line)
                va, size, form, ops = row
                site = sites[va]
                check(va not in seen and (size, form, len(ops)) == (int(site['size']), site['mnemonic'], int(site['ops'])),
                      'listing/ledger disagreement')
                seen.add(va)
                owner = int(site['owner'], 16)
                check(any(lo <= va and va + size <= hi for lo, hi in owner_ranges[owner]), 'outside approved owner')
                raw = image[va - emit.BASE:va - emit.BASE + size]
                selectors = widths[cursor:end]
                check(end <= len(widths), 'selector cursor past EOF')
                check(shape.lower(row, image, selectors) == raw_statement(form, raw), 'wrong emitted source')
                counts[form] += 1
                raw_forms[raw.hex()] += 1
                by_owner[f'{owner:#x}:{form}'] += 1
                immediates[f'{form}:{raw[3]}'] += 1
                dst, src = 4*(raw[2] & 7), 4*((raw[2] >> 3) & 7)
                if dst != src and form not in examples:
                    examples[form] = row, raw
                rows.append(f'{va:#x}\t{owner:#x}\t{form}\t{raw.hex()}\t{len(ops)}\t{cursor}\t{selectors.hex()}\t{dst}\t{src}\t{raw[3]}\n')
            cursor = end
    check(cursor == len(widths) and seen == sites.keys() and set(examples) == {'SHLD', 'SHRD'},
          'census did not close')
    check(counts == {'SHLD': 244, 'SHRD': 271}, f'unexpected candidate count: {counts}')
    report = {'mode': 'structural-only; no client IR or machine instructions executed', 'inputs_sha256': actual,
              'module_sha256': digest(Path(shape.__file__)), 'check_sha256': digest(Path(__file__)),
              'sites': dict(counts), 'total': len(sites), 'owners': len(owner_ids),
              'by_owner_form': dict(sorted(by_owner.items())), 'by_form_imm8': dict(sorted(immediates.items())),
              'distinct_encodings': len(raw_forms), 'selector_sidecar_bytes_consumed': cursor,
              'target_selector_bytes': 0, 'controls': controls(shape, emit, examples)}
    receipt = ''.join(rows).encode('ascii')
    report['census_tsv_sha256'] = hashlib.sha256(receipt).hexdigest()
    if destination is not None:
        destination.write_bytes(receipt)
    return report


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('repo', type=Path)
    parser.add_argument('--sites', type=Path, help='write the structural witness table (not a dispatch whitelist)')
    cli = parser.parse_args()
    print(json.dumps(census(cli.repo.resolve(), cli.sites), indent=2, sort_keys=True))
