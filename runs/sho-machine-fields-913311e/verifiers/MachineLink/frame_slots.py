"""Host COFF switch records: compare only after proving their complete frame geometry."""
import struct


H = bytes.fromhex


def need(test, why):
    if not test:
        raise ValueError(why)


def slot(tag, offset):
    short, long = tag
    return H(short) + bytes([offset]) if offset < 128 else H(long) + struct.pack('<I', offset)


def geometry(key, unwind):
    # Both allocation encodings must match the actual Windows unwind record.
    if key.startswith(H('4883ec')) and len(key) >= 4:
        size = key[3]
        need(72 <= size <= 120 and size % 16 == 8, 'short host frame size')
        info = H('0104010004') + bytes([2 + ((size // 8 - 1) << 4)]) + b'\0\0'
        width = 4
    else:
        need(key.startswith(H('4881ec')) and len(key) >= 7, 'host frame tag')
        size = struct.unpack_from('<I', key, 3)[0]
        need(128 < size < 4096 and size % 16 == 8, 'large host frame size')
        info = H('010702000701') + struct.pack('<H', size // 8)
        width = 7
    need(unwind == info, 'frame and unwind disagree')
    client, pc, result = size - 16, size - 20, size - 8
    setup = (key[:width] + slot(('48894c24', '48898c24'), client) +
             slot(('895424', '899424'), pc) + slot(('8b4424', '8b8424'), pc))
    # prefix_key already binds both bounds, the out-of-range destination and the vector.
    # Those four operands, and only those, have been cleared in this key.
    setup += H('050000000089c148894c24')
    need(key.startswith(setup) and len(key) > len(setup), 'selector argument positions')
    spill = key[len(setup)]
    need(32 <= spill <= 120 and spill % 8 == 0 and spill + 8 <= pc, 'overlapping selector spill')
    d = bytes([spill])
    need(key == setup + d + H('2d000000000f8700000000488b4c24') + d +
         H('488d050000000048630c884801c8ffe0'), 'selector reload or transfer differs')
    finish = slot(('488b4424', '488b8424'), result) + key[:2] + b'\xc4' + key[3:width] + b'\xc3'
    return size, spill, finish


def normalize(key, info, arms):
    size, spill, finish = geometry(key, info)
    client = slot(('488b4c24', '488b8c24'), size - 16)
    pc_load = slot(('8b4c24', '8b8c24'), size - 20)
    save = slot(('48894424', '48898424'), size - 8)
    normalized = {}
    roles = {'client': 0, 'result': 0, 'frame_bytes': size, 'selector_spill': spill}
    for pc, (chunks, tail, exit_ref) in arms.items():
        need(chunks, 'empty physical case')
        first, target = chunks[0]
        if pc is None:
            need(first == pc_load + H('488d15') and tail == finish and exit_ref is None,
                 'default or shared result epilogue')
            first, tail = b'<selector>' + H('488d15'), b'<finish>'
        elif first.startswith(client):
            first = b'<client>' + first[len(client):]
            roles['client'] += 1
        if exit_ref is not None:
            need(exit_ref == -len(finish) and tail in (save+b'\xe9', save+b'\xeb'),
                 'result save, return tag or epilogue target')
            tail = b'<result>' + tail[-1:]
            exit_ref = -1
            roles['result'] += 1
        normalized[pc] = ([(first, target), *chunks[1:]], tail, exit_ref)
    need(None in arms and roles['client'] and roles['result'], 'unwitnessed frame role')
    return normalized, roles


def record(pe, start, end):
    base, length = pe.dirs[3]
    refs = [info for first, last, info in pe.records(base, length//12, '<III', '.pdata')
            if first == start and last == end]
    need(len(refs) == 1, 'unmatched frame metadata')
    return pe.span(refs[0], 8, '.rdata')
