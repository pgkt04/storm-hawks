"""Synthetic controls. Every image here is built from bytes in this file; no game input is read."""

import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools/offline"))
import import_policy as ip
from pe_imports import Image, PEError

BASE, RVA, SIZE = 0x400000, 0x1000, 0x4000


class Build:
    """One-section PE32. Tables are appended at known RVAs."""

    def __init__(self):
        self.body, self.dirs = bytearray(), [(0, 0)] * 16

    def put(self, data):
        while len(self.body) % 4:
            self.body.append(0)
        at = RVA + len(self.body)
        self.body += data
        return at

    def text(self, s):
        return self.put(s.encode() + b"\0")

    def thunks(self, items, bias=0):
        return [
            0x80000000 | i if isinstance(i, int) else self.put(b"\0\0" + i.encode() + b"\0") + bias
            for i in items
        ]

    def words(self, values):
        return self.put(struct.pack(f"<{len(values)}I", *values))

    def imports(self, table, stamp=0, slots=None, ilt=True, end=True):
        rows = []
        for module, items in table:
            t = self.thunks(items)
            lookup, name = self.words([*t, 0]), self.text(module)
            iat = self.words([*(self.thunks(slots) if slots else t), 0])
            rows += [lookup if ilt else 0, stamp, 0, name, iat]
        self.dirs[1] = (self.words(rows + [0] * 5 * end), 20)
        return self

    def delay(self, module, items, attrs=1, bias=0):
        names = self.words([*self.thunks(items, bias), 0])
        iat, name = self.words([0] * (len(items) + 1)), self.text(module)
        self.dirs[13] = (
            self.words([attrs, name + bias, 0, iat + bias, names + bias, 0, 0, 0] + [0] * 8),
            64,
        )
        return self

    def exports(self, module, table):
        """table: name -> int RVA or forwarder text. Forwarder text must sit inside the directory."""
        names = sorted(table)
        size = 40 + 10 * len(names)
        blob, strings, at = bytearray(size), bytearray(), RVA + len(self.body) + (-len(self.body) % 4)

        def add(s):
            strings.extend(s.encode() + b"\0")
            return at + size + len(strings) - len(s) - 1

        funcs = [v if isinstance(v, int) else add(v) for v in (table[n] for n in names)]
        ptrs, mod, n = [add(x) for x in names], add(module), len(names)
        struct.pack_into(
            "<IIHHIIIIIII", blob, 0, 0, 0, 0, 0, mod, 1, n, n, at + 40, at + 40 + 4 * n, at + 40 + 8 * n
        )
        struct.pack_into(f"<{n}I{n}I{n}H", blob, 40, *funcs, *ptrs, *range(n))
        self.put(bytes(blob + strings))
        self.dirs[0] = (at, size + len(strings))
        return self

    def bytes(self, machine=0x14C, raw_size=None):
        out = bytearray(0x200)
        out[:2] = b"MZ"
        struct.pack_into("<I", out, 60, 0x40)
        out[0x40:0x44] = b"PE\0\0"
        struct.pack_into("<HHIIIHH", out, 0x44, machine, 1, 0, 0, 0, 224, 0x102)
        opt = 0x58
        struct.pack_into("<H", out, opt, 0x10B)
        struct.pack_into("<I", out, opt + 28, BASE)
        struct.pack_into("<II", out, opt + 56, RVA + SIZE, 0x200)
        struct.pack_into("<I", out, opt + 92, 16)
        for i, d in enumerate(self.dirs):
            struct.pack_into("<II", out, opt + 96 + i * 8, *d)
        body = bytes(self.body).ljust(SIZE, b"\0")
        struct.pack_into("<8sIIII", out, opt + 224, b".text", SIZE, RVA, raw_size or SIZE, 0x200)
        return bytes(out) + body

    def image(self):
        return Image(self.bytes())


def policy(**change):
    raw = {
        "deny_modules": {
            "network": ["WS2_32.DLL"],
            "process_shell": ["SHELL32.DLL"],
            "updater": ["UNZIP32.DLL"],
        },
        "deny_symbols": {
            "KERNEL32.DLL": {"plugin_dynamic_load": ["LoadLibraryA"], "process_shell": ["CreateProcessA"]},
            "ENGINE.DLL": {"plugin_dynamic_load": ["loadPlugin"]},
        },
        "mapped_symbols": {"KERNEL32.DLL": {"time": ["GetTickCount"]}},
        "dynamic_name_watch": {"network": ["getaddrinfo"]},
        "ordinal_annotations": {"WS2_32.DLL": {"4": "connect"}},
    }
    return ip.Policy({**raw, **change})


def exports(**modules):
    return {
        f"{k.upper()}.DLL": Build().exports(f"{k}.dll", v).image().exports() for k, v in modules.items()
    }


class Decisions(unittest.TestCase):
    def verdict(self, module, symbol, table=None):
        out = policy().classify(module, symbol, table or {})
        return out["disposition"], out["class"]

    def test_explicit_denials_by_name_and_ordinal(self):
        self.assertEqual(self.verdict("ws2_32", 4), ("DENY", "network"))
        self.assertEqual(self.verdict("WS2_32.dll", "NoSuchName"), ("DENY", "network"))
        self.assertEqual(self.verdict("Shell32.dll", "ShellExecuteA"), ("DENY", "process_shell"))
        self.assertEqual(self.verdict("unzip32.dll", "x"), ("DENY", "updater"))
        self.assertEqual(self.verdict("KERNEL32.dll", "LoadLibraryA"), ("DENY", "plugin_dynamic_load"))
        self.assertEqual(self.verdict("KERNEL32.dll", "CreateProcessA"), ("DENY", "process_shell"))

    def test_mapping_is_exact_and_everything_else_is_refused(self):
        self.assertEqual(self.verdict("kernel32.DLL", "GetTickCount"), ("MAPPED", "time"))
        for module, symbol, reason in (
            ("kernel32.dll", "GetTickCount64", "unknown_symbol"),
            ("kernel32.dll", "gettickcount", "unknown_symbol"),
            ("kernel32.dll", 100, "host_ordinal_unmapped"),
            ("mystery.dll", "GetTickCount", "unknown_module"),
            ("kernel32.dll.", "GetTickCount", "module_name_not_plain"),
            ("..\\kernel32.dll", "GetTickCount", "module_name_not_plain"),
            ("C:kernel32.dll", "GetTickCount", "module_name_not_plain"),
            ("kernel32.exe", "GetTickCount", "unknown_module"),
            ("api-ms-win-core-sysinfo-l1-1-0.dll", "GetTickCount", "api_set_provider_unknown"),
        ):
            with self.subTest(module=module, symbol=symbol):
                self.assertEqual(self.verdict(module, symbol), ("REFUSE", reason))

    def test_shipped_provider(self):
        table = exports(engine={"loadPlugin": 0x1500, "play": 0x1600})
        self.assertEqual(self.verdict("engine.dll", "play", table), ("INTERNAL", "shipped:ENGINE.DLL"))
        self.assertEqual(self.verdict("engine.dll", "gone", table), ("REFUSE", "shipped_export_missing"))
        self.assertEqual(self.verdict("engine.dll", 99, table), ("REFUSE", "shipped_export_missing"))
        ordinal = table["ENGINE.DLL"]["by_name"]["loadPlugin"]
        self.assertEqual(self.verdict("engine.dll", ordinal, table), ("DENY", "plugin_dynamic_load"))

    def test_forwarders_follow_to_the_real_target(self):
        table = exports(
            a={
                "net": "WS2_32.#4",
                "time": "KERNEL32.GetTickCount",
                "load": "KERNEL32.LoadLibraryA",
                "hop": "b.hop",
                "loop": "b.loop",
                "bad": "nodot",
                "ord": "KERNEL32.#7",
                "far": "zzz.f",
                "over": "b.#70000",
            },
            b={"hop": "WS2_32.connect", "loop": "a.loop"},
        )
        for symbol, want in (
            ("net", ("DENY", "network")),
            ("hop", ("DENY", "network")),
            ("load", ("DENY", "plugin_dynamic_load")),
            ("time", ("MAPPED", "time")),
            ("loop", ("REFUSE", "forwarder_cycle")),
            ("bad", ("REFUSE", "forwarder_malformed")),
            ("ord", ("REFUSE", "host_ordinal_unmapped")),
            ("far", ("REFUSE", "unknown_module")),
            ("over", ("REFUSE", "forwarder_malformed")),
        ):
            with self.subTest(symbol=symbol):
                self.assertEqual(self.verdict("a.dll", symbol, table), want)
        self.assertEqual(
            policy().classify("a.dll", "hop", table)["forwarders"], ["b.hop", "WS2_32.connect"]
        )

    def test_policy_conflicts_are_rejected(self):
        for change in (
            {"mapped_symbols": {"KERNEL32.DLL": {"x": ["LoadLibraryA"]}}},
            {"mapped_symbols": {"WS2_32.DLL": {"x": ["connect"]}}},
            {"mapped_symbols": {"kernel32": {"x": ["GetTickCount"]}}},
            {"mapped_symbols": {"KERNEL32.DLL": {"x": ["A"], "y": ["A"]}}},
        ):
            with self.subTest(change=change), self.assertRaises(ip.InputError):
                policy(**change)


class Tables(unittest.TestCase):
    def edges(self, image):
        return [
            {"image": "app.exe", "view": "disk", **policy().edge(r, {})}
            for r in image.imports() + image.delay_imports()
        ]

    def test_names_ordinals_and_slots(self):
        image = Build().imports([("KERNEL32.dll", ["GetTickCount", "Nope"]), ("WS2_32.dll", [4])]).image()
        rows = self.edges(image)
        self.assertEqual(
            [(r["symbol"], r["disposition"]) for r in rows],
            [("GetTickCount", "MAPPED"), ("Nope", "REFUSE"), (4, "DENY")],
        )
        self.assertEqual(rows[1]["iat_rva"] - rows[0]["iat_rva"], 4)
        self.assertEqual({r["host_forwarding"] for r in rows}, {"UNEXAMINED"})
        self.assertEqual(ip.summarize(rows)["verdict"], "BLOCKED")
        self.assertEqual(ip.summarize(rows[:1])["verdict"], "IDENTITIES_MAPPED")
        self.assertFalse(ip.summarize(rows[:1])["launch_clearance"])

    def test_delay_edges_never_map(self):
        for attrs, bias in ((1, 0), (0, BASE)):
            with self.subTest(attrs=attrs):
                rows = self.edges(
                    Build().delay("KERNEL32.dll", ["GetTickCount", "LoadLibraryA"], attrs, bias).image()
                )
                self.assertEqual(
                    [(r["symbol"], r["disposition"], r["class"]) for r in rows],
                    [
                        ("GetTickCount", "REFUSE", "delay_binding_uncertain"),
                        ("LoadLibraryA", "DENY", "plugin_dynamic_load"),
                    ],
                )

    def test_symbol_free_descriptor_still_loads_a_module(self):
        rows = self.edges(Build().imports([("KERNEL32.dll", []), ("SHELL32.dll", [])]).image())
        self.assertEqual(
            [(r["disposition"], r["class"]) for r in rows],
            [("REFUSE", "module_load_without_symbols"), ("DENY", "process_shell")],
        )

    def test_ambiguous_tables_raise(self):
        one = [("KERNEL32.dll", ["GetTickCount"])]
        cases = {
            "table disagrees with IAT": Build().imports(one, slots=["LoadLibraryA"]),
            "bound without lookup": Build().imports(one, stamp=5, ilt=False),
            "reserved ordinal bits": Build().imports([("KERNEL32.dll", [0x10004])]),
            "space in name": Build().imports([("KERNEL32.dll", ["Get Tick"])]),
        }
        for name, build in cases.items():
            with self.subTest(name), self.assertRaises(PEError):
                build.image().imports()
        for attrs, bias in ((0, 0), (3, 0)):
            with self.subTest(attrs=attrs), self.assertRaises(PEError):
                Build().delay("KERNEL32.dll", ["GetTickCount"], attrs, bias).image().delay_imports()
        build = Build()
        build.dirs[1] = (RVA + SIZE, 20)
        with self.assertRaises(PEError):
            build.image().imports()

    def test_bad_containers_raise(self):
        good = Build().bytes()
        for data in (
            b"",
            b"MZ",
            good[:0x100],
            good[:-1],
            Build().bytes(machine=0x8664),
            Build().bytes(raw_size=SIZE + 1),
        ):
            with self.subTest(size=len(data)), self.assertRaises(PEError):
                Image(data)

    def test_recovered_list(self):
        head = "iat_rva\tmodule\tsymbol\n"
        rows = ip.recovered_imports(head + "0x10\tWS2_32.dll\t#4\n0x14\tKERNEL32.DLL\tGetTickCount\n")
        self.assertEqual(
            [(r["kind"], r["symbol"]) for r in rows], [("ordinal", 4), ("name", "GetTickCount")]
        )
        for text in ("", "x\n", head + "0x10\ta\n", head + "0x10\ta\tb\n0x10\ta\tc\n", head + "16\ta\tb\n"):
            with self.subTest(text=text), self.assertRaises(ip.InputError):
                ip.recovered_imports(text)


class Queries(unittest.TestCase):
    def test_request_needs_a_pinned_edge(self):
        rows = [
            {"image": "app.exe", "view": "disk", "iat_va": 1, **policy().edge(r, {})}
            for r in Build()
            .imports([("KERNEL32.dll", ["GetTickCount"]), ("WS2_32.dll", [4])])
            .image()
            .imports()
        ]
        ask = lambda *a: ip.query(policy(), rows, *a)["disposition"]  # noqa: E731
        self.assertEqual(ask("APP.EXE", "kernel32", "GetTickCount"), "MAPPED")
        self.assertEqual(ask("other.dll", "kernel32", "GetTickCount"), "REFUSE")
        self.assertEqual(ask("app.exe", "WS2_32.dll", 4), "DENY")
        self.assertEqual(ask("app.exe", "WS2_32.dll", 5), "DENY")
        self.assertEqual(ask("app.exe", "a\\b", "GetTickCount"), "REFUSE")
        self.assertFalse(
            ip.query(policy(), rows, "app.exe", "kernel32", "GetTickCount")["host_call_granted"]
        )


if __name__ == "__main__":
    unittest.main()
