"""Sealed caller-specific matrix data effects. Thunks and imports are never entry grants."""
from hashlib import sha256
from typing import NamedTuple

import typed_windows

BASE = 0x400000
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
HEADER = b'pc\towner\tresume\ttarget\tslot\tservice\n'
T, S, P = 0x696cfa, 0x696d18, 0x696d0c


class Import(NamedTuple):
    slot: int
    name: str
    service: str
    graph: str


IMPORTS = {
    T: Import(0x8a49c0, 'D3DXMatrixTranslation', 'matrix_translation', '779814d0c8756e4a6474e89d9c462288a16af3ff86a7e4494465d9435b23d3d8'),
    S: Import(0x8a49ac, 'D3DXMatrixScaling', 'matrix_scaling', '1aca670ff937f5ffadfe72fbe2dca3df51dc8450af346052fc42631c2eef9251'),
    P: Import(0x8a49b4, 'D3DXMatrixTranspose', 'matrix_transpose', '875dff28b3cb4f5e7a056e670ef6f710c709aefb0325ca24233e7aded27b836d'),
}


class Record(NamedTuple):
    owner: int
    target: int
    first: int  # start of the establishing caller window
    end: int    # exclusive end of the instruction at resume
    count: int
    raw: str
    graph: str
    selectors: str


# Independent W22 compressed bands, W22 graph windows/widths and original PE
# bytes. These are local upper bounds, not a permit; also require the selected
# canonical tuples and their separately sealed producer-supplied digest.
BANDS = {
    0x460000: '0f3e84130666e17afa9e12b748475e6cd49abd8352587161daa5a74431362bf8',
    0x470000: 'bbde2ed6ad93bfe3da1bf7e813d0b9f7edb5d1d3750561ca0838490fd675c65c',
    0x490000: '9a9c2b8829b5c7cc55c2240ca63baec8dac1bf17352f30e6a5f26ce8e7ad3e77',
    0x4a0000: '2adc54cc5778cc9f65bc039a6cc63434ea7ec0722f8fbccc46e19a2a60949fd2',
    0x4c0000: '794177a93471e156f73749215d2183e26261edaf09e0b6b4348fa924389f7941',
    0x4d0000: 'bf557c6ebb5c2e1a085df9d361a58ed20fdf825dd4203e7ceaaa28bcd6bfcd62',
    0x4f0000: 'f42d86a3b9c190438948290e767bdd520621a140e23a69f9e8f72eaeeb22a56d',
    0x500000: '4c90a785665350f84ce4cb2f7888460ffee1e0a7cfc36ef259bd77d7358050dd',
    0x510000: '4ceb323aea2cc9d9a2af30316ccb956a567792af59d595356507813b3f9de977',
    0x520000: 'c1f63159bb453fd96865b9f1b33e1dca8518b3eb06366e7cd8fd47a6d11cf13c',
    0x5b0000: '75e699ddbb639d029e2d5233192c95aa1e2d18b3c4b672c98bfeb4ddecc8ec44',
    0x5e0000: '0b6e0df08942451530723e4d06f4442136c0d8d0aeb6632f7724625c3a267450',
    0x600000: 'a2e05211b1fa174b4f2c2de18783aa6879af2fdbd255da36502152ce9af51722',
    0x690000: '5499e3ae112763d6a01e5fb343b2eaf46a29fc4ab89bae9f53074ee6b301b63c',
    0x6c0000: '4eb3ce3a46804ebcea1f036d381934f50ed3e7429607a5943c2a59d2bc7180c8',
    0x7c0000: '61e4e876506750fd9825c316d3891ab0c4dfdd49bd9805ad4db2f7884ccfc71b',
}
RECORDS = {
    0x46a9f3: Record(0x46a9b0, T, 0x46a9dc, 0x46a9fa, 9,
        'ba7e956d7d6ac2395b64a7496308d25352d5b49946ced8f49bd7972289178129',
        'e20384aa0d069a7615da8612cc77bd945d8f501a0fa8d5f2ce3971f2644a0f43', '040404080808'),
    0x47faec: Record(0x47f9f0, T, 0x47fad0, 0x47faf4, 11,
        '94eda777aef3d1a7694460aff801d3544df67a782c61bbbfa311a633d0950253',
        'c5ce91428999cbe067542a855c72a7cefe20f534082702bf28b62e3658df0b44', '040404040404080804'),
    0x49f996: Record(0x49f8e0, T, 0x49f92b, 0x49f99e, 32,
        'c4dc2887e6022323ca020657371d36b9a7ba4733dae485d5478296332de541c2',
        '0221eda53947421e6d9a2abda8f952c550ae70c6b8b9611ce4297ece27fe8b03', '080404080408040404040408040404040404080804'),
    0x49facb: Record(0x49fa20, T, 0x49fa6b, 0x49fad3, 27,
        '61710e772567657f40af54cbe004fe97493506ea5968cb625641f97aa7e8f475',
        'f083a0f0fb643c8b8369ef02642651438f4110e23e85031e592d279bcb478f8f', '0804040804080404040408040404040404080804'),
    0x4a28c5: Record(0x4a2400, T, 0x4a2888, 0x4a28cc, 22,
        'cda04b13fa422dfe9af7ba0d726d83ec3f447bec556e8c8e126cd970559ed5d0',
        'bd4b508fee7d86147899ccc478f99d1c9c359b8cc52d10a2d515bdedda648e0f', '080404080804040408040404040404080808'),
    0x4af60d: Record(0x4af2d0, T, 0x4af5d9, 0x4af61a, 15,
        '93c81c241f59c97d7105be563eff943c8864211d1b63671d9b98e6e7a7becb74',
        '47ac3aa8aa068b8d263c32b8db17fb10174a09e8fc70e229e2d0643f2f6a644d', '08080808040404040808'),
    0x4afa4a: Record(0x4af2d0, P, 0x4afa3f, 0x4afa56, 6,
        '3266157c5e50f67ef60a68b5ec46682cbeb4c1f4fd6198d1cf910c534bd55857',
        '98d6ed94582f2fecc5dd6c24da86a3b64b58c46c5b6fe91c3604e3e08af0e528', '080808'),
    0x4c7fdb: Record(0x4c7fc0, S, 0x4c7fc0, 0x4c7fe3, 10,
        '264cc410d24e3fd7c6b7b985085463599b3279e2aba26906929b6bdc6fa5fae2',
        '5a9d3369550505c9e6ece288d095dc2d3f0941373b50543174cf35c69fb0c51e', '040404040404080808'),
    0x4d05cb: Record(0x4cf760, S, 0x4d05a1, 0x4d05d7, 13,
        'e008dbc6b8ea1be3599f266ebdcc655b634e08e6e66331395b7063507fc3f684',
        '39451c0f2ec2decc85ec508dd598c8aaf6c87a2ef0e4e67b49760f87765116b1', '080808080404040808'),
    0x4f0fdd: Record(0x4f0e30, T, 0x4f0faf, 0x4f0fe7, 12,
        'ca0cadfeb1bf511d310b60a5a81c27aebdf16b67c6b709eaca8ada0275a4c40f',
        'b2530dad25757de9d5f9de9a5ab5e09330785dc6e36c36627bea6de7a105478c', '04040404080808'),
    0x5023f7: Record(0x501ad0, S, 0x5023b8, 0x502404, 17,
        '4781ee35178ce16d26512e2097b871bda17da678e84d0f18269c437888e18c0f',
        '58648a0fab9dda85842c0c0ae4bddd759a032c9d2e0ed17b27feae61ad658f88', '040404040404040404080804'),
    0x502cb1: Record(0x502c60, T, 0x502c8b, 0x502cb9, 15,
        'a7621bf129b56254af02f2e10598e0c3b3863ee9707ec8cc0c20c6289b15f125',
        '37b645497ffdca4db236bee37ed811d6d93081c95300f887f1e2d7f01009b4b2', '08080808040404040404080804'),
    0x50cc7a: Record(0x50cae0, S, 0x50cc15, 0x50cc84, 23,
        '8300e44949f8bf1cfe31139f255ad34afcaf339fc79a9875e01f0a809c882df0',
        '203f9a3820bfb0e173aad3dd0f8fe096f39eb93f96d1be04bc76f3ddb5479be3', '080404040404080804040408040404080808'),
    0x50cda1: Record(0x50cae0, P, 0x50cd99, 0x50cdab, 6,
        'f404935dca07688e28ab3c8967dd54521995738f7b864e3811a9daeafe5b8a86',
        '315c550c3efccec518dde6668d48987051d5acc8963dfb9b54608a867e7c0a56', '08080808'),
    0x510f8e: Record(0x510ec0, P, 0x510f86, 0x510f98, 6,
        'f93dfcd076194543fec39d1fc6fa74dc5e67a2487ee73eb4027c7caa1e12ef1b',
        '68fbf5fb72c1f17883a31f2d187710025143eb51d72fdff2cdea880b43cdb8b3', '08080808'),
    0x5181a9: Record(0x5180f0, S, 0x518194, 0x5181b4, 9,
        '4fa2045eafed025227f82b4a87e43f76a8b629d39a170384fe6b2a334c48ade8',
        '1735b549102f99a3887e91af3816b6c26209c31eaa3203ac5e2968adca66b24f', '040404080804'),
    0x5226c1: Record(0x5225c0, S, 0x52269f, 0x5226c9, 12,
        'f820a0f2da58ec6794d6d5a5ddc12743fd1189455ea5d43310ad2f8eec6ffd24',
        '314fccf725ef49e047d38b3db550ceb8c38786326e4eab6d39a4c444e5e46212', '0404040404080804'),
    0x5226ee: Record(0x5225c0, S, 0x5226d7, 0x5226f6, 9,
        '9dc7ca3b2bf7951f6f17a1c52b6f5530ecb348b29e5f6356687576ad2f8eb064',
        '848359e01e7dd6cb7ca37799b43a590277aef822acab6d8b3e4fa5ec056a136a', '04040404080804'),
    0x52861d: Record(0x528540, S, 0x528598, 0x528626, 47,
        'd0fcde82c38e0726673e8fca83b2c48e5977d1bac566cdafd5b8d48a8881d9ad',
        'f5ff720e556748aa822dab8e58e2b6d89ab3cd15d05cb4b83a8e35e8f1767a6a', '0808040804040404040404040404080404040404040404040808'),
    0x528771: Record(0x528710, T, 0x52873b, 0x52877a, 18,
        'fead0bbdb9b9675f40992aed08e1d8fd6f2baf78d5c5f66105d5139e92b13b22',
        'c73bd3ae619bcc408619d652402bee7e9f85271b80388224b147618d17e0b666', '08040808040408040404040404080804'),
    0x528f2b: Record(0x528e50, S, 0x528ee9, 0x528f32, 17,
        '3d7470507f8f71b071dd71c7c23d1a0f2a58cfa2faa153e6f8fc2e752b614948',
        '31c74335ce33e895bb8baeaa302f414f624773283c9c86987caa42772daeb53b', '0808080408040404040404080808'),
    0x528fbe: Record(0x528e50, T, 0x528f30, 0x528fca, 34,
        '775cfd7f762909a233b7db92dbc26d1abf1dcb9f48c7e807b609dd7508857187',
        '9310213a0c0576ac66633ada45e4bfa1be1a217818152360bc75fceebc4bd3f0', '080808080404040404040404040404040404040808'),
    0x5b42e6: Record(0x5b4270, S, 0x5b42c2, 0x5b42ef, 13,
        '8d543be8b44e92ef1c21553e2fcc19749665c5508b877b887cc39749043f8738',
        '55de7927b5ae4858578f0bfd009b6be138651c51f183ef43e5c242d9dcb7705e', '080808080404040808'),
    0x5e89e8: Record(0x5e89b0, P, 0x5e89e0, 0x5e89f0, 6,
        '4e25c81d30a77d8a0884d62007425c5aa0656bc5851aea28b3b868ad3ee971ff',
        'b239cad97573c33706cfe7807930334b2446ff1cfe1b25f267d117ee7a26fb82', '08080804'),
    0x60dd8b: Record(0x60dd50, P, 0x60dd83, 0x60dd92, 6,
        'c9e22e33958c14b80bc09b810488c0ca33d77bbfaa2ccb3b7136d83d9999cbf8',
        '67f93d147ea79d8e4530de96d0b0688efc89f42325e428f93f7f5e2de62e76a2', '080808'),
    0x6c3f7f: Record(0x6c3ed0, T, 0x6c3f37, 0x6c3f85, 18,
        '3ccfc4c363b616e1662836fd9daf17bf478f452cc2aabf93804ca2fab0545205',
        '9165f7ae90a7bc4eb79239fa57f0491006daf656cdfcfae952a290cf1b785e36', '0404040404040404040404080808'),
    0x6c3fa4: Record(0x6c3ed0, T, 0x6c3f8c, 0x6c3faa, 9,
        '9b7637dee0e06ad865746dc20518c08d9e9074a1cc2a1b57e0f8d9ef11b17c40',
        '72d8b79c52361ae026538d68e2d142fbdab01a6101db8dd5777963732f951747', '04040404080808'),
    0x7cedc3: Record(0x7cec90, S, 0x7ced3f, 0x7cedcd, 45,
        '4a131cc5d0404213737f47ea274f3e80d59444aba55c39fe8659ed58c43eb3c5',
        '0498f0f8bd73af4ed472aed1fea036a971d12477749dc36e81288cab270e4198', '08080808040404080808'),
}

# Discontiguous producers: external output word, getter, x87 load before split,
# x87-returning call and full single-return producer. No generic callee binding.
ZERO_SPLIT = (0x6c3f33, 0x6c3f35, 0x6c3f37, 2, '0abe1e399c6de8f488030d36da325f009acb87c9a90246ab3315e7a407c71853', '')
AUX = {
    0x46a9f3: ((0x46a9ca, 0x46a9ca, 0x46a9cd, 1, 'b4e35144cedc364955877c26e5cfb901962b63716dd140005460892a1668021e', '04'),),
    0x4f0fdd: ((0x4f0faa, 0x4f0faa, 0x4f0faf, 1, 'afe41ed43ecdc6602cc72712fccd950ecbb4266804abb683c2de2deaf0acf94f', '08'),),
    0x5181a9: ((0x518188, 0x51818e, 0x518194, 2, '9708ef55cfbacf2f149967f2f6808f568e9f8892f3fb60ed47050db34a6458fb', ''),),
    0x5226c1: ((0x52269a, 0x52269a, 0x52269f, 1, '7e29f3320e0bfd4f1e7aef711f7723c8d3c0a75ab11175dd693f8a8fa7b15c2d', '08'),
               (0x4d7b70, 0x4d7b90, 0x4d7b91, 10, '5131569e9a75fe3f7088174c929b20e193b3ee5f4e2d4c0f0a569684ec43b522', '040808040408')),
    0x6c3f7f: (ZERO_SPLIT,), 0x6c3fa4: (ZERO_SPLIT,),
}


def _key(r):
    i = IMPORTS[r.target]
    return r.owner, r.target, i.slot, i.service


def _line(pc, r):
    owner, target, slot, service = _key(r)
    return f'{pc:#x}\t{owner:#x}\t{pc+5:#x}\t{target:#x}\t{slot:#x}\t{service}\n'.encode('ascii')


_LINES = {_line(pc, r): pc for pc, r in RECORDS.items()}


def _selected(raw, expected):
    if sha256(raw).hexdigest() != expected or not raw.startswith(HEADER):
        raise ValueError('matrix approval pin or columns')
    selected = []
    for line in raw[len(HEADER):].splitlines(keepends=True):
        pc = _LINES.get(line)
        if pc is None or (selected and pc <= selected[-1]):
            raise ValueError('unconfirmed, duplicate or unordered matrix caller')
        selected.append(pc)
    if not selected:
        raise ValueError('empty matrix selection')
    return selected


def _thunk(image, layout, target):
    i = IMPORTS[target]
    row = layout.rows.get(target)
    return (row is not None and target in layout.thunks and row['thunk'] == '1' and row['name'] == i.name and
            row['inclusive_ranges'] == f'{target:08x}-{target+5:08x}' and
            all(layout.owner(v) == target for v in range(target, target+6)) and
            image.startswith(b'\xff\x25' + i.slot.to_bytes(4, 'little'), target-BASE))


def _caller(image, layout, pc, r):
    row = layout.rows.get(r.owner)
    return (row is not None and row['thunk'] == '0' and r.owner not in layout.thunks and
            all(layout.owner(v) == r.owner for v in range(r.first, r.end)) and
            image.startswith(b'\xe8' + (r.target-pc-5).to_bytes(4, 'little', signed=True), pc-BASE) and
            sha256(memoryview(image)[r.first-BASE:r.end-BASE]).hexdigest() == r.raw)


def collect(export, image, layout, imports, denied, raw, expected):
    selected = _selected(raw, expected)
    if sha256(image).hexdigest() != IMAGE:
        raise ValueError('wrong matrix PE')
    windows = []
    for target in {RECORDS[p].target for p in selected}:
        i = IMPORTS[target]
        name = 'd3dx9_36.dll!' + i.name
        if ([v for v, s in imports.items() if s == name] != [i.slot] or not _thunk(image, layout, target) or
                i.slot in denied or any(v in denied for v in range(target, target+6))):
            raise ValueError('matrix import or thunk identity')
        windows.append((target, target, 1, i.graph, b'', BANDS[target & ~65535]))
    for pc in selected:
        r = RECORDS[pc]
        if (not _caller(image, layout, pc, r) or r.owner in denied or
                any(v in denied for v in range(r.first, r.end))):
            raise ValueError('matrix caller ownership, bytes or policy')
        windows.append((r.first, pc+5, r.count, r.graph, bytes.fromhex(r.selectors), BANDS[r.first & ~65535]))
        for first, last, end, count, graph, selectors in AUX.get(pc, ()):
            owner = 0x4d7b70 if first == 0x4d7b70 else r.owner
            if (owner in layout.thunks or owner in denied or
                    any(v in denied or layout.owner(v) != owner for v in range(first, end))):
                raise ValueError('matrix producer ownership or policy')
            windows.append((first, last, count, graph, bytes.fromhex(selectors), BANDS[first & ~65535]))
    typed_windows.verify(export, windows)
    return {pc: _key(RECORDS[pc]) for pc in selected}


def _same(actual, expected):
    if type(actual) is not type(expected):
        return False
    if isinstance(expected, (list, tuple)):
        return len(actual) == len(expected) and all(map(_same, actual, expected))
    return actual == expected


def match(approved, row, owner, image, layout, widths):
    if type(row) not in (list, tuple) or len(row) != 4 or type(row[0]) is not int:
        return None
    pc, size, form, ops = row
    r = RECORDS.get(pc)
    if (r is None or type(owner) is not int or owner != r.owner or not _same(approved.get(pc), _key(r)) or
            type(size) is not int or size != 5 or form != 'CALL' or widths != b'\x08' or
            not _caller(image, layout, pc, r) or not _thunk(image, layout, r.target)):
        return None
    esp = ['register', 16, 4]
    expected = [['INT_SUB', esp, [esp, ['const', 4, 4]]],
                ['STORE', None, [['space', 'ram', 0], esp, ['const', pc+5, 4]]],
                ['CALL', None, [['ram', r.target, 4]]]]
    return IMPORTS[r.target].service if _same(ops, expected) else None
