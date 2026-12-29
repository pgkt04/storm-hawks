"""Trusted static comparator embedded (not imported) by recognition.patch."""
import hashlib
import json


ALT_LITERAL = 0x8ab010
# (inclusive start, exclusive end, ordinary owner, SHA of [IR, bytes, selectors,
# absolute selector index] for every row). The WinMain snippet identifies an
# address producer, not a grant of its App constructor, call or return.
ALT_SPANS = (
    (0x4015f3, 0x401616, 0x4014b0, 'baebe9da6d04f545872fd32ab968ca57243a659e771b6b887dda1203c4457619'),
    (0x42f170, 0x42f1ab, 0x42f170, 'd91ffd1a335452e02331ff956843b9e773805c15958b81a0aeb67c6c8dd64dc0'),
    (0x6233b0, 0x623417, 0x6233b0, 'c1bb96edd329b31696ab9871da790fbbb4b8b28ff8f2ef40c66f188ae2460abd'),
)


def certify_alternate(rows, literal):
    """Static origin of the alternate first use; does not assert a helper return."""
    def check(ok, label):
        if not ok:
            raise ValueError('strchr alternate: ' + label)

    check(literal == b'Device\0', 'exact seven-byte literal')
    eax, ecx, esp = (['register', i, 4] for i in (0, 4, 16))
    ram, four = ['space', 'ram', 0], ['const', 4, 4]
    down = ['INT_SUB', esp, [esp, four]]
    for pc, tmp, src in (
        (0x42f174, 267520, ['register', 12, 4]), (0x42f175, 267520, ['register', 24, 4]),
        (0x42f176, 543488, ['const', 0, 4]), (0x42f184, 544512, ['const', ALT_LITERAL, 4]),
        (0x42f189, 543488, ['const', 0, 4]), (0x42f1a2, 267520, eax),
    ):
        value = ['unique', tmp, 4]
        check(rows[pc][0][3] == [['COPY', value, [src]], down, ['STORE', None, [ram, esp, value]]] and
              rows[pc][2] == [8], f'push source or selector at {pc:#x}')
    for pc, target in ((0x401600, 0x42b310), (0x401611, 0x42f170), (0x42f19d, 0x6233b0),
                       (0x42f1a3, 0x623e00)):
        check(rows[pc][0] == [pc, 5, 'CALL', [down, ['STORE', None, [ram, esp, ['const', pc + 5, 4]]],
                                               ['CALL', None, [['ram', target, 4]]]]] and rows[pc][2] == [8],
              f'call, resume or selector at {pc:#x}')
    tmp = ['unique', 26624, 4]
    local = [['INT_ADD', tmp, [['register', 20, 4], ['const', 0xfffffa58, 4]]], ['COPY', ecx, [tmp]]]
    check(rows[0x4015f3][0][3] == rows[0x401607][0][3] == local, 'WinMain local address')
    check(rows[0x623402][0] == [0x623402, 5, 'MOV', [['COPY', eax, [['const', 0xa67c08, 4]]]]],
          'normal-tail EAX object')
    def overlaps_eax(node):
        return node is not None and node[0] == 'register' and node[2] > 0 and node[1] < 4 and node[1] + node[2] > 0
    for pc, (row, _, _, _) in rows.items():
        if 0x623402 < pc <= 0x623416:
            check(not any(overlaps_eax(v) for _, out, ins in row[3] for v in (out, *ins)),
                  f'normal-tail EAX alias at {pc:#x}')
    controls = [(pc, op, src[0]) for pc, (row, _, _, _) in sorted(rows.items()) if 0x6233b0 <= pc <= 0x623416
                for op, _, src in row[3] if op in ('CALL', 'CALLIND', 'CALLOTHER', 'BRANCH', 'BRANCHIND', 'CBRANCH', 'RETURN')]
    check(controls == [(0x6233db, 'CBRANCH', ['ram', 0x623402, 4]), (0x6233f0, 'CALL', ['ram', 0x623340, 4]),
                       (0x6233fa, 'CALL', ['ram', 0x694c8c, 4]), (0x623416, 'RETURN', ['register', 644, 4])],
          'normal helper exits; calls are not presumed to return')
    for lo, hi, _, expected in ALT_SPANS:
        body = [v for pc, v in sorted(rows.items()) if lo <= pc < hi]
        check(hashlib.sha256(json.dumps(body, separators=(',', ':')).encode('ascii')).hexdigest() == expected,
              f'byte/IR/selector/offset witness {lo:#x}')
