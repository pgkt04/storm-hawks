"""Derive guarded shadow-frame layouts only from complete analyzed helper pairs."""
import hashlib
import json
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[2]))
from ghidra_listing import Listing
from return_frame import callers, frame_size_domain, match, SIZE, summarize
from emit import bounds, require

# A structural witness set, not executable code or a source of guest values.
EVIDENCE = '0d266cd3c693f43071f527d5e521ba9c0127f2601b02db42b81a13bc11c5c1e1'
LEDGER = Path(__file__).resolve().parents[3] / 'runs/sho-bringup-913311e/output/ReturnFrame/ledger.json'


def collect(export, layout):
    raw = LEDGER.read_bytes()
    require(hashlib.sha256(raw).hexdigest() == EVIDENCE, 'unconfirmed helper evidence')
    ledger = json.loads(raw)
    listing = Listing(export / 'indexed')
    require(listing.index['artifacts']['sho.text.jsonl.gz'] ==
            'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a', 'wrong listing index')

    def region(entry):
        return [record for lo, hi in bounds(layout.rows[entry]) for record in listing.instructions(lo, hi)]

    handlers = {}
    for candidate in ledger['helpers']:
        if candidate['status'] != 'supported':
            continue
        entry = int(candidate['owner'], 16)
        records = region(entry)
        signature, body = summarize(records)
        family, params = match(signature)
        require(family == candidate['signature'] and params == candidate['parameters'], 'changed frame shape')
        require(family not in handlers, 'ambiguous helper family')
        handlers[family] = entry, records[-1][0]
        if family == 'seh4-frame-open':
            minimum = frame_size_domain(body, SIZE)[0]
    opening, close = handlers['seh4-frame-open'], handlers['seh4-frame-close']
    inputs = {}
    for pair in ledger['pairs']:
        owner = int(pair['owner'], 16)
        inputs[owner] = [(*record, 'call' if record[2] == 'CALL' else 'other',
                          record[3][-1][2][0][1] if record[3] and record[3][-1][0] == 'CALL' else None)
                         for record in region(owner)]
    found = callers(inputs, {opening[0]}, {close[0]}, minimum)
    rules = {}
    for pair in found:
        require(not pair['direct_saved_slot_writes'], 'writes to saved frame slot')
        size = int(pair['frame_size'], 16)
        a, b = int(pair['open_site'], 16), int(pair['close_site'], 16)
        rules[a] = (opening[0], 'open', size, opening[1], b)
        rules[b] = (close[0], 'close', size, close[1], a)
    require(len(rules) == 2 * len(ledger['pairs']), 'missing frame pair')
    return rules
