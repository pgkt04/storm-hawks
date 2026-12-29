"""Read only the specified W3 owner spans; report direct FS operands and adjacent Self uses."""
import argparse
import csv
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
from thread_view import FS_OFFSET, Field, stack_base_use, thread_operand


def spans(path, owners):
    pending = set(owners)
    with path.open(encoding='utf-8', newline='') as source:
        for row in csv.DictReader(source, delimiter='\t'):
            owner = int(row['entry_va'], 16)
            if owner not in pending:
                continue
            pending.remove(owner)
            for pair in row['inclusive_ranges'].split(';'):
                start, end = pair.split('-')
                yield owner, int(start, 16), int(end, 16) + 1
            if not pending:
                return
    raise ValueError(f'missing owners: {sorted(map(hex, pending))}')


def report(listing, regions):
    ram_id = listing.index['ram_id']
    if listing.names.get(tuple(FS_OFFSET[1:])) != 'FS_OFFSET':
        raise ValueError('unexpected FS register layout')
    rows = csv.writer(sys.stdout, delimiter='\t', lineterminator='\n')
    rows.writerow(('owner', 'va', 'base', 'offset', 'field', 'action', 'gpr', 'status'))
    sites = direct = dependent = refused = 0
    for owner, start, end in regions:
        previous = None
        for record in listing.instructions(start, end):
            sites += 1
            va, size, form, ops = record
            if previous is not None:
                derived = stack_base_use(previous, record, ram_id=ram_id)
                if derived is None:
                    raise ValueError(f'unclassified immediate Self use after {previous[0]:#x}')
                dependent += 1
                rows.writerow((hex(owner), hex(va), hex(previous[0]), hex(derived.field), derived.field.name,
                               derived.action, listing.names[derived.register, 4], 'dependent'))
                previous = None
            if not any(out == FS_OFFSET or FS_OFFSET in inputs for _, out, inputs in ops):
                continue
            direct += 1
            operand = thread_operand(size, form, ops, ram_id=ram_id)
            if operand is None:
                raise ValueError(f'unclassified FS operand at {va:#x}')
            if operand.field == Field.SELF:
                previous = record
            if not operand.supported:
                refused += 1
            gpr = listing.names[operand.register, 4] if operand.register is not None else ''
            rows.writerow((hex(owner), hex(va), 'FS', hex(operand.field), operand.field.name,
                           operand.action, gpr, 'recognized' if operand.supported else 'refused'))
        if previous is not None:
            raise ValueError(f'Self read at end of fragment {previous[0]:#x}')
    print(f'{sites} instructions; {direct} FS operands ({refused} refused); {dependent} adjacent uses',
          file=sys.stderr)


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('tools', type=Path)
    cli.add_argument('export', type=Path)
    cli.add_argument('owners', nargs='+', type=lambda s: int(s, 16))
    options = cli.parse_args()
    sys.path.insert(0, str(options.tools.resolve()))
    from ghidra_listing import Listing
    report(Listing(options.export / 'indexed'), spans(options.export / 'functions.tsv', options.owners))
