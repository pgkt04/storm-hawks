"""Read legacy binary and text resource sections without evaluating their contents."""

from base64 import b64encode
from dataclasses import dataclass, field
from math import isfinite
from struct import Struct
from xml.parsers import expat


@dataclass(slots=True)
class Node:
    name: str
    value: str = ""
    children: list["Node"] = field(default_factory=list)

    def _matches(self, path: str):
        if not path:
            yield self
            return
        head, _, tail = path.partition("/")
        for child in self.children:
            if child.name == head:
                if tail:
                    yield from child._matches(tail)
                else:
                    yield child

    def find(self, path: str) -> "Node | None":
        return next(self._matches(path), None)

    def get(self, path: str, default: str = "") -> str:
        node = self.find(path)
        return default if node is None else node.value

    def all(self, path: str) -> list["Node"]:
        return list(self._matches(path))


_MAX_BYTES = 4 * 1024 * 1024
_MAX_NODES = 100_000
_MAX_DEPTH = 64
_MAGIC = b"EN\xa1b"
_ENTRY = Struct("<HI")
_OFFSET = 0x0fffffff
_FLOATS = {4 * n: Struct(f"<{n}f") for n in (1, 2, 3, 4, 12)}


def _scalar(data: bytes, kind: int, start: int, end: int) -> str:
    size = end - start
    if kind == 1:
        text = data[start:end].decode("utf-8")
        if "\0" in text:
            raise ValueError(f"NUL in packed text at {start}")
        return text.strip()
    if kind == 2 and size in (0, 1, 2, 4, 8):
        return str(int.from_bytes(data[start:end], "little", signed=True))
    if kind == 3 and size in _FLOATS:
        # A 4x3 transform is one packed vector, in basis/translation row order.
        values = _FLOATS[size].unpack_from(data, start)
        if not all(map(isfinite, values)):
            raise ValueError(f"Non-finite packed float at {start}")
        return " ".join(map(str, values))
    if kind == 4:
        if not size:
            return "false"
        if size == 1 and data[start] in (0, 1):
            return "true" if data[start] else "false"
    if kind == 5:
        # The packer stores even ordinary identifiers this way when their
        # original spelling happens to be valid base64 (e.g. 'vertices').
        return b64encode(memoryview(data)[start:end]).decode("ascii")
    raise ValueError(f"Invalid packed type {kind} / width {size} at {start}")


class _Packed:
    def __init__(self, data: bytes):
        self.data = data
        self.nodes = 1
        if len(data) < 12 or data[4] != 0:
            raise ValueError("Truncated or unsupported packed section header")
        # A childless document has just the table terminator. Otherwise the
        # first name itself may be empty, as in exported primitive metadata.
        if data.startswith(b"\0\0\0", 5) and _ENTRY.unpack_from(data, 6)[1] & _OFFSET == len(data) - 12:
            self.names = []
            self.root = 6
        else:
            last = data.find(b"\0\0", 5)
            if last < 0 or data.count(b"\0", 5, last) >= 65536:
                raise ValueError("Invalid packed section name table")
            self.names = data[5:last].decode("utf-8").split("\0")
            self.root = last + 2

    def section(self, name: str, start: int, end: int, depth: int) -> Node:
        # Each directory starts with (child count, own typed value end), then
        # (name index, typed child end). Ends are cumulative from payload.
        if start + _ENTRY.size > end:
            raise ValueError(f"Truncated packed directory at {start}")
        count, word = _ENTRY.unpack_from(self.data, start)
        self.nodes += count
        if self.nodes > _MAX_NODES or (count and depth >= _MAX_DEPTH):
            raise ValueError(f"Packed section tree exceeds limits at {start}")
        payload = start + (count + 1) * _ENTRY.size
        cursor = payload + (word & _OFFSET)
        if cursor > end:
            raise ValueError(f"Packed directory or value exceeds section at {start}")
        node = Node(name, _scalar(self.data, word >> 28, payload, cursor))
        for pos in range(start + _ENTRY.size, payload, _ENTRY.size):
            index, word = _ENTRY.unpack_from(self.data, pos)
            limit = payload + (word & _OFFSET)
            if index >= len(self.names) or not cursor <= limit <= end:
                raise ValueError(f"Invalid packed child index or extent at {pos}")
            key = self.names[index]
            kind = word >> 28
            if kind:
                child = Node(key, _scalar(self.data, kind, cursor, limit))
            else:
                child = self.section(key, cursor, limit, depth + 1)
            node.children.append(child)
            cursor = limit
        if cursor != end:
            raise ValueError(f"Unclaimed packed bytes at {cursor}")
        return node


def _xml(data: bytes) -> Node:
    stack = []
    count = 0
    root = None

    def start(name, attributes):
        nonlocal count, root
        count += 1
        if count > _MAX_NODES or len(stack) > _MAX_DEPTH:
            raise ValueError("XML section tree exceeds limits")
        node = Node(name)
        if stack:
            stack[-1][0].children.append(node)
        else:
            root = node
        stack.append((node, []))

    def text(chunk):
        stack[-1][1].append(chunk)

    def end(name):
        node, chunks = stack.pop()
        node.value = "".join(chunks).strip()

    def reject_doctype(*args):
        raise ValueError("Document types are not allowed in resource XML")

    parser = expat.ParserCreate("UTF-8")
    parser.buffer_text = True
    parser.StartDoctypeDeclHandler = reject_doctype
    parser.StartElementHandler = start
    parser.CharacterDataHandler = text
    parser.EndElementHandler = end
    try:
        parser.Parse(data, True)
    except expat.ExpatError as exc:
        raise ValueError(f"Invalid resource XML: {exc}") from exc
    return root


def parse(data: bytes) -> Node:
    """Return a resource tree, or raise ValueError for invalid section data."""
    if not 0 < len(data) <= _MAX_BYTES:
        raise ValueError(f"Invalid section size: {len(data)}")
    if data.startswith(_MAGIC):
        reader = _Packed(data)
        return reader.section("", reader.root, len(data), 0)
    return _xml(data)
