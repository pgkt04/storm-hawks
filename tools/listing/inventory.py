"""Single ordered pass over the pinned listing. No native game code is loaded or invoked."""
import argparse
import json
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
sys.path.insert(1, str(Path(__file__).resolve().parents[1]))
import export_audit
import flow_graph
import ghidra_listing
import register_schema
import region_gate


def inventory(root, directory, output):
    w0 = root / 'runs/sho-wave0-913311e/output'
    w1 = root / 'runs/sho-wave1-913311e'
    functions = w0 / 'client-functions.tsv'
    info = ghidra_listing.Listing(directory)
    if output.exists() and any(output.iterdir()):
        raise ValueError('use a new destination')
    audit = export_audit.Audit(root / 'Storm Hawks Sky Race/dev/game/sho.exe',
                               w1 / 'shared/integer-pilot.json', w0 / 'x87-static-pilot.json')
    gate = region_gate.RegionGate(functions)
    table = [[name, offset, width] for (offset, width), name in info.names.items()]
    regs = register_schema.Scan(register_schema.Schema([('ghidra', table)]))
    path = directory / ghidra_listing.LISTING
    expected = info.index['artifacts'][path.name]
    # The independent auditor checks the original seven transport columns. Extra
    # columns address the per-LOAD/STORE width sidecar and are checked below.
    index = b'\n'.join(b'\t'.join(row.split(b'\t')[:7]) for row in
                       (directory / (path.name + '.tsv')).read_bytes().splitlines()) + b'\n'
    width_cursor = 0
    active_band = None
    with flow_graph.inventory(functions, w1 / 'shared', output) as flow:
        def accept(row):
            nonlocal width_cursor, active_band
            band = row[0] & -ghidra_listing.BAND
            if active_band != band:
                if width_cursor != int(info.bands[band]['widths_offset']):
                    raise ValueError('space width index out of order')
                active_band = band
            for op, _, _ in row[3]:
                if op in ('LOAD', 'STORE'):
                    if info.widths[width_cursor] not in (4, 8):
                        raise ValueError('unexpected space operand width')
                    width_cursor += 1
            flow(row)
            regs.accept(row, 'listing')
            gate.accept(row)

        with path.open('rb') as stream:
            report = export_audit.audit_stream(stream, audit, expected_rows=info.index['export']['instructions'],
                                               expected_sha256=expected, consumer=accept, index=index)
        if width_cursor != len(info.widths):
            raise ValueError('unreferenced memory operand widths')
    summary = gate.finish(output, expected)
    registers = regs.finish()
    for name, data in (('transport', report), ('registers', registers)):
        (output / (name + '.json')).write_text(json.dumps(data, indent=1) + '\n', encoding='utf-8')
    return {'sha256': expected, 'listing': summary['listing'], 'bodies': summary['bodies'],
            'registers': registers['totals'], 'pilot_matches': len(report['pilot_matches'])}


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('directory', type=Path)
    parser.add_argument('output', type=Path)
    args = parser.parse_args()
    print(json.dumps(inventory(Path(__file__).resolve().parents[2], args.directory, args.output)))
