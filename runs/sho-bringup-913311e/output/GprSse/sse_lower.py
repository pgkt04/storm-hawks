"""Lower bit-only SSE moves from exact raw P-Code; everything else raises Refuse."""
from dataclasses import dataclass

from emit import RAM, constant, require

XMM_BASE, XMM_STRIDE, XMM_COUNT = 0x1200, 64, 8
XMM_BYTES, DWORD, QWORD = 16, 4, 8
GPR_END = 32
ADDRESS_LIMIT = 1 << 32
SCALES = {1, 2, 4, 8}
ZERO = ['const', 0, DWORD]
# Width of each lane-wise operation in the packed register-to-register forms.
PACKED = {'MOVAPS': ('COPY', DWORD), 'MOVAPD': ('COPY', QWORD), 'XORPS': ('INT_XOR', DWORD)}
FORMS = frozenset(PACKED) | {'MOVSS'}
# g = 32-bit GPR, c = displacement, s = scaled index.
ADDRESS_SHAPES = {'g', '(c+g)', '(g+c)', '(g+s)', '(c+s)', '((c+g)+s)'}


@dataclass(frozen=True)
class Load:
    target: int
    address: str


@dataclass(frozen=True)
class Store:
    source: int
    address: str


@dataclass(frozen=True)
class Merge:
    target: int
    source: int


@dataclass(frozen=True)
class Copy:
    target: int
    source: int


@dataclass(frozen=True)
class Xor:
    target: int
    source: int


def register(node, offset, width):
    """Index of the XMM register holding node at exactly this byte offset."""
    require(node is not None and node[0] == 'register' and node[2] == width, 'sse-register')
    index, rest = divmod(node[1] - XMM_BASE - offset, XMM_STRIDE)
    require(rest == 0 and 0 <= index < XMM_COUNT, 'sse-register')
    return index


def temporary(node, width, seen):
    require(node is not None and node[0] == 'unique' and node[2] == width, 'sse-temporary')
    start, end = node[1], node[1] + width
    require(all(end <= a or b <= start for a, b in seen), 'sse-temporary-overlap')
    seen.append((start, end))


def term(node, values):
    """Consume one address operand; a temporary is usable exactly once."""
    space, offset, width = node
    require(width == DWORD, 'sse-address-width')
    if space == 'const':
        require(0 <= offset < ADDRESS_LIMIT, 'sse-address-constant')
        return 'c', constant(offset)
    if space == 'register':
        require(0 <= offset < GPR_END and offset % DWORD == 0, 'sse-address-register')
        return 'g', f's.reg({offset},{DWORD})'
    require(space == 'unique' and offset in values, 'sse-address-operand')
    return values.pop(offset)


def effective_address(ops, pointer, seen):
    values = {}
    for opcode, out, inputs in ops:
        require(opcode in ('INT_ADD', 'INT_MULT') and len(inputs) == 2, 'sse-address-op')
        (left, a), (right, b) = (term(node, values) for node in inputs)
        temporary(out, DWORD, seen)
        if opcode == 'INT_MULT':
            require(left == 'g' and right == 'c' and inputs[1][1] in SCALES, 'sse-address-scale')
            values[out[1]] = 's', f'mul({a},{b},32)'
        else:
            values[out[1]] = f'({left}+{right})', f'add({a},{b},32)'
    shape, text = term(pointer, values)
    require(not values and shape in ADDRESS_SHAPES, 'sse-address-shape')
    return text


def absolute(node):
    require(node[2] == DWORD and 0 <= node[1] < ADDRESS_LIMIT, 'sse-address-absolute')
    return constant(node[1])


def load(ops):
    require(len(ops) >= 4, 'sse-load-shape')
    *prefix, low, second, third, fourth = ops
    require(low[0] == 'COPY' and len(low[2]) == 1, 'sse-load-shape')
    target = register(low[1], 0, DWORD)
    for lane, row in enumerate((second, third, fourth), 1):
        require(row[0] == 'COPY' and row[2] == [ZERO], 'sse-load-upper')
        require(register(row[1], lane * DWORD, DWORD) == target, 'sse-load-upper')
    source = low[2][0]
    if source[0] == 'ram':
        require(not prefix, 'sse-load-shape')
        return Load(target, absolute(source))
    require(prefix, 'sse-load-shape')
    opcode, out, inputs = prefix.pop()
    require(opcode == 'LOAD' and len(inputs) == 2 and inputs[0] == RAM and source == out, 'sse-load-shape')
    seen = []
    address = effective_address(prefix, inputs[1], seen)
    temporary(out, DWORD, seen)
    return Load(target, address)


def store(ops):
    require(len(ops) >= 2, 'sse-store-shape')
    *prefix, copy, last = ops
    opcode, out, inputs = last
    require(opcode == 'STORE' and out is None and len(inputs) == 3 and inputs[0] == RAM, 'sse-store-shape')
    require(copy[0] == 'COPY' and len(copy[2]) == 1 and copy[1] == inputs[2], 'sse-store-shape')
    source = register(copy[2][0], 0, DWORD)
    seen = []
    address = effective_address(prefix, inputs[1], seen)
    temporary(copy[1], DWORD, seen)
    return Store(source, address)


def scalar(ops):
    if len(ops) != 1:
        return store(ops) if ops and ops[-1][0] == 'STORE' else load(ops)
    opcode, out, inputs = ops[0]
    require(opcode == 'COPY' and out is not None and len(inputs) == 1, 'sse-scalar-shape')
    source = register(inputs[0], 0, DWORD)
    if out[0] == 'ram':
        return Store(source, absolute(out))
    return Merge(register(out, 0, DWORD), source)


def packed(form, ops):
    opcode, width = PACKED[form]
    require(not any(node[0] in ('unique', 'ram', 'space') for _, _, inputs in ops for node in inputs),
            'sse-packed-memory')
    require(len(ops) == XMM_BYTES // width, 'sse-packed-shape')
    pairs = set()
    for lane, (actual, out, inputs) in enumerate(ops):
        offset = lane * width
        require(actual == opcode, 'sse-packed-shape')
        target = register(out, offset, width)
        if opcode == 'INT_XOR':
            require(len(inputs) == 2 and register(inputs[0], offset, width) == target, 'sse-packed-shape')
        else:
            require(len(inputs) == 1, 'sse-packed-shape')
        pairs.add((target, register(inputs[-1], offset, width)))
    require(len(pairs) == 1, 'sse-packed-registers')
    return (Xor if opcode == 'INT_XOR' else Copy)(*pairs.pop())


def decode(form, ops):
    require(form in FORMS, 'sse-form')
    return scalar(ops) if form == 'MOVSS' else packed(form, ops)


def lower(form, ops):
    """Body after `Step s(m,pc,size);`. Machine& m must carry `XmmFile xmm`.

    s.retire() is the last call that can fail, so XMM state is written after it.
    """
    match decode(form, ops):
        case Load(target, address):
            return [f'const XmmRegister loaded=xmm_load_scalar(u32(s.load({address},{DWORD})));',
                    's.retire();', f'm.xmm[{target}]=loaded;']
        case Store(source, address):
            return [f's.store({address},{DWORD},xmm_scalar(m.xmm[{source}],pc));', 's.retire();']
        case Merge(target, source):
            result = f'xmm_merge_scalar(m.xmm[{target}],m.xmm[{source}])'
        case Copy(target, source):
            result = f'm.xmm[{source}]'
        case Xor(target, source):
            result = 'xmm_zero' if target == source else f'xmm_xor(m.xmm[{target}],m.xmm[{source}])'
    return ['s.retire();', f'm.xmm[{target}]={result};']
