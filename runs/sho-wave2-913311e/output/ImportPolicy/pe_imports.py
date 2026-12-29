"""Strict, inert PE32 import/export/delay table reader. Bytes in, records out. Never loads anything."""
import hashlib
import struct

MAX_THUNKS = 65536
MAX_DESCRIPTORS = 1024
MAX_NAME = 4096


class PEError(ValueError):
    """The image cannot be read without guessing."""


class Image:
    """PE32 i386 file view. Every RVA must map to file bytes through exactly one region."""

    def __init__(self, data):
        self.data = data
        if len(data) < 64 or data[:2] != b"MZ":
            raise PEError("no MZ header")
        pe = self._file("<I", 60)[0]
        if data[pe:pe + 4] != b"PE\0\0":
            raise PEError("no PE signature")
        machine, count, self.timestamp, _, _, opt_size, self.characteristics = self._file("<HHIIIHH", pe + 4)
        opt = pe + 24
        magic = self._file("<H", opt)[0]
        if machine != 0x14C or magic != 0x10B:
            raise PEError(f"not PE32 i386 (machine {machine:#x}, magic {magic:#x})")
        self.entry_rva = self._file("<I", opt + 16)[0]
        self.base = self._file("<I", opt + 28)[0]
        self.image_size, self.header_size = self._file("<II", opt + 56)
        dir_count = self._file("<I", opt + 92)[0]
        if dir_count > 16 or 96 + dir_count * 8 > opt_size:
            raise PEError(f"data directory count {dir_count} does not fit the optional header")
        self.dirs = [self._file("<II", opt + 96 + i * 8) for i in range(dir_count)]
        self.dirs += [(0, 0)] * (16 - dir_count)
        if not 1 <= count <= 96:
            raise PEError(f"section count {count}")
        self.sections = []
        self._map = [(0, min(self.header_size, len(data)), 0)]
        for i in range(count):
            at = opt + opt_size + i * 40
            name = self._slice(at, 8).rstrip(b"\0").decode("latin-1")
            vsize, rva, rawsize, raw = self._file("<IIII", at + 8)
            if rawsize and raw + rawsize > len(data):
                raise PEError(f"section {name!r} raw data runs past end of file")
            self.sections.append({"name": name, "rva": rva, "virtual_size": vsize, "raw": raw, "raw_size": rawsize})
            # Keep the full raw size: a table in the raw tail is still visible to a page-granular loader.
            self._map.append((rva, rva + rawsize, raw))

    def _file(self, fmt, at):
        try:
            return struct.unpack_from(fmt, self.data, at)
        except struct.error:
            raise PEError(f"read past end of file at {at:#x}") from None

    def _slice(self, at, size):
        if at < 0 or at + size > len(self.data):
            raise PEError(f"read past end of file at {at:#x}")
        return self.data[at:at + size]

    def offset(self, rva, size=1):
        hits = [raw + rva - lo for lo, hi, raw in self._map if lo <= rva and rva + size <= hi]
        if len(hits) != 1:
            raise PEError(f"RVA {rva:#x}+{size} maps to {len(hits)} file regions")
        return hits[0]

    def u32(self, rva):
        return self._file("<I", self.offset(rva, 4))[0]

    def cstr(self, rva):
        at = self.offset(rva)
        end = self.data.find(b"\0", at, at + MAX_NAME)
        if end < 0:
            raise PEError(f"unterminated name at RVA {rva:#x}")
        self.offset(rva, end - at + 1)
        text = self.data[at:end]
        if not text or any(c < 0x21 or c > 0x7E for c in text):
            raise PEError(f"empty or non-printable name at RVA {rva:#x}")
        return text.decode("ascii")

    def _thunks(self, rva, what):
        out = []
        for i in range(MAX_THUNKS):
            value = self.u32(rva + i * 4)
            if not value:
                return out
            out.append(value)
        raise PEError(f"{what} thunk list has no terminator")

    def _entry(self, value, to_rva):
        """One lookup thunk -> (kind, symbol, hint)."""
        if value & 0x80000000:
            if value & 0x7FFF0000:
                raise PEError(f"reserved bits set in ordinal thunk {value:#010x}")
            return "ordinal", value & 0xFFFF, None
        rva = to_rva(value)
        return "name", self.cstr(rva + 2), self._file("<H", self.offset(rva, 2))[0]

    def imports(self):
        rva, size = self.dirs[1]
        if not rva:
            if size:
                raise PEError("import directory has a size but no address")
            return []
        out = []
        for d in range(MAX_DESCRIPTORS):
            at = self.offset(rva + d * 20, 20)
            ilt, stamp, chain, name, iat = self._file("<IIIII", at)
            if not (ilt or stamp or chain or name or iat):
                return out
            if not name or not iat:
                # The loader stops here; a non-zero remainder is not a clean terminator.
                raise PEError(f"import descriptor {d} is partly zero")
            bound = stamp != 0
            if not ilt and bound:
                raise PEError(f"import descriptor {d} is bound but has no lookup table; names are unrecoverable")
            module = self.cstr(name)
            source = ilt or iat
            thunks = self._thunks(source, f"{module} lookup")
            slots = self._thunks(iat, f"{module} IAT") if ilt else thunks
            if len(slots) != len(thunks):
                raise PEError(f"{module}: lookup table has {len(thunks)} entries, IAT has {len(slots)}")
            if not bound and slots != thunks:
                # Same slot, two different names: which one binds depends on the loader.
                raise PEError(f"{module}: lookup table and unbound IAT disagree")
            for i, value in enumerate(thunks):
                kind, symbol, hint = self._entry(value, lambda v: v)
                out.append({"table": "import", "module": module, "kind": kind, "symbol": symbol,
                            "hint": hint, "iat_rva": iat + i * 4, "bound": bound})
            if not thunks:
                out.append({"table": "import", "module": module, "kind": "module", "symbol": "",
                            "hint": None, "iat_rva": iat, "bound": bound})
        raise PEError("import descriptors have no terminator")

    def bound_modules(self):
        """Bound-import directory: file offsets relative to the table, including forwarder modules."""
        rva, size = self.dirs[11]
        if not rva:
            return []
        start, at, out = self.offset(rva, size or 8), 0, []

        def name(off):
            pos = start + off
            end = self.data.find(b"\0", pos, pos + MAX_NAME)
            if end <= pos:
                raise PEError("bad bound-import name")
            return self.data[pos:end].decode("latin-1")

        while at + 8 <= (size or 8):
            stamp, off, forwards = self._file("<IHH", start + at)
            at += 8
            if not stamp and not off:
                return out
            refs = []
            for _ in range(forwards):
                refs.append(name(self._file("<IHH", start + at)[1]))
                at += 8
            out.append({"module": name(off), "forwarder_modules": refs})
        raise PEError("bound-import directory has no terminator")

    def delay_imports(self):
        rva, size = self.dirs[13]
        if not rva:
            if size:
                raise PEError("delay directory has a size but no address")
            return []
        out = []
        for d in range(MAX_DESCRIPTORS):
            words = self._file("<8I", self.offset(rva + d * 32, 32))
            if not any(words):
                return out
            attrs, name, _, iat, names, _, _, _ = words
            if attrs & ~1:
                raise PEError(f"delay descriptor {d} has unknown attributes {attrs:#x}")
            if not name or not iat or not names:
                raise PEError(f"delay descriptor {d} is partly zero")
            # Attribute bit 0: fields are RVAs. Clear: pre-VC7 absolute VAs.
            def to_rva(value, old=not attrs & 1):
                if old and value < self.base:
                    raise PEError(f"delay descriptor {d} VA {value:#x} is below the image base")
                return value - self.base if old else value
            module = self.cstr(to_rva(name))
            thunks = self._thunks(to_rva(names), f"{module} delay name")
            if not thunks:
                raise PEError(f"delay descriptor {d} has no entries")
            for i, value in enumerate(thunks):
                kind, symbol, hint = self._entry(value, to_rva)
                out.append({"table": "delay", "module": module, "kind": kind, "symbol": symbol,
                            "hint": hint, "iat_rva": to_rva(iat) + i * 4, "bound": False})
        raise PEError("delay descriptors have no terminator")

    def exports(self):
        """-> {"module", "by_name": {name: ordinal}, "by_ordinal": {ordinal: {"rva"} | {"forward"}}} or None"""
        rva, size = self.dirs[0]
        if not rva:
            return None
        head = self._file("<IIHHIIIIIII", self.offset(rva, 40))
        module = self.cstr(head[4]) if head[4] else None
        base, n_func, n_name, funcs, names, ords = head[5:]
        if n_func > MAX_THUNKS or n_name > MAX_THUNKS:
            raise PEError("export counts out of range")
        by_ordinal = {}
        for i in range(n_func):
            target = self.u32(funcs + i * 4)
            if not target:
                continue
            if rva <= target < rva + size:
                by_ordinal[base + i] = {"forward": self.cstr(target)}
            else:
                by_ordinal[base + i] = {"rva": target}
        by_name = {}
        for i in range(n_name):
            name = self.cstr(self.u32(names + i * 4))
            index = self._file("<H", self.offset(ords + i * 2, 2))[0]
            if name in by_name:
                raise PEError(f"export {name} listed twice")
            if base + index not in by_ordinal:
                raise PEError(f"export {name} has an empty or invalid address index {index}")
            by_name[name] = base + index
        return {"module": module, "by_name": by_name, "by_ordinal": by_ordinal}

    def tls_callbacks(self):
        rva, _ = self.dirs[9]
        if not rva:
            return []
        table = self.u32(rva + 12)
        if not table:
            return []
        if table < self.base:
            raise PEError("TLS callback table is below the image base")
        return self._thunks(table - self.base, "TLS callback")


def sha256(data):
    return hashlib.sha256(data).hexdigest()
