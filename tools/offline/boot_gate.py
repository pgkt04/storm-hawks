"""Static, image-qualified checkpoint gate. No guest, host call or trace recorder."""

import argparse
import csv
import hashlib
import io
import json
import re
import struct
import sys
from collections import Counter, defaultdict
from pathlib import Path

import capstone

GAME = "Storm Hawks Sky Race/dev/game/"
W0 = "runs/sho-wave0-913311e/output/"
W1 = "runs/sho-wave1-913311e/output/"
FLAT = "runs/inspection/fmodex/"
FILES = {
    "sho": (GAME + "sho.exe", "9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd"),
    "event": (GAME + "fmod_event.dll", "8ce7f1ed5a0dfadbfabeff7827210a6200e597dc41672456a5c0246bba95c1c5"),
    "core": (FLAT + "image.bin", "c159b46f7bee75594f6a8c2980c79c866103815f4e59a2475b117ebf8da04a15"),
    "slots": (FLAT + "imports.tsv", "560b2fbec9411beaa55bd5301216e4c61728030da2f84f3af65d174b41380055"),
    "sections": (FLAT + "sections.tsv", "171cd63928d0858a98b87875fc16cfe381256f99b2b4dfc8fa09c0a0cd91787a"),
    "config": (
        "Storm Hawks Sky Race/dev/res/engine_config.xml",
        "0bef5bedd2fdb5f630ad3135498f2f699bb839017fc50b8cba7dfd9e9cb06822",
    ),
    "w0": (W0 + "network-paths.json", "47af0ef86236e5dc1e8d8b39c5cfd26101d483d7ebf004ee26bc2419b03653a0"),
    "cold": (
        W1 + "ColdStart/startup-order.json",
        "420dbee9f9facf68617be5ad27d88ee50234c66aafa4020fee752018e2d8ce7a",
    ),
    "login": (
        W1 + "LoginPath/graph.json",
        "85002a077001c64f3ddc888f98239e1aebfb1faa4afb282afdf884d2b07e6671",
    ),
    "discovery": (
        W1 + "DiscoveryNet/evidence.json",
        "5551927f3ef89f09f2455b7c8373ddb488796c65f69bb5e9b5a1b4762f81fb00",
    ),
    "watcher": (
        W1 + "WatcherNet/watcher.json",
        "341eec28c76b70912aea99a287007609c1fdde4e85a0b3534af4eba392c84ee0",
    ),
    "updater": (
        W1 + "ResourceUpdate/resource_update.json",
        "abe805ccc5e87f82c4e0d16fba418a986765458b53299cfad0141d055db0d3f9",
    ),
    "process": (
        W1 + "ProcessBoundary/boundaries.json",
        "f727bfa9703d2102b2d67367a093c9a231013d6bb60d0fbe2bf677e5c01ed50a",
    ),
    "dll": (
        W1 + "DllBoundary/evidence.json",
        "3b430b0b1ab043c15a69f8511e0ffc60e957c7cecf22de0d0d76ab0365afc478",
    ),
    "dll_report": (
        W1 + "DllBoundary/result.md",
        "c3eea19160178c9b80ac417c9686fd00042717c322b3c2c059cf1c225202f7db",
    ),
    "sound_api": (
        W1 + "FmodImports/sho_to_event.tsv",
        "0263151d88ce070fbb50b9347bbb8b41f8d36d1a89fe818c9a7c023394e37595",
    ),
    "sound_net": (
        W1 + "FmodSockets/sockets.json",
        "fb003ba4ac72de824e5464ca8f6fdd17ec5a04de87eb592936d1e8cc7b808488",
    ),
}
HERE = Path(__file__).resolve().parent
POLICY_SHA = "9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc"
EXIT = {"reached": 0, "gated": 3, "unsupported": 2}


def require(condition, message):
    if not condition:
        raise ValueError(message)


def pinned(path, digest):
    data = path.read_bytes()
    require(hashlib.sha256(data).hexdigest() == digest, f"input identity mismatch: {path.name}")
    return data


def table(data):
    return list(csv.DictReader(io.StringIO(data.decode("utf-8-sig")), delimiter="\t"))


def u32(b, pos):
    return struct.unpack_from("<I", b, pos)[0]


class View:
    """Read only file-backed bytes. No OS module loader, relocations or thunk binding."""

    def __init__(self, image, data, sections=None, slots=None):
        self.image, self.data = image, data
        self.sections = []
        self.iat = {}
        if image == "core":
            self.base = 0x10000000
            # This is an inspection product, NOT a second PE. Only its .text is decoded.
            text = next(r for r in table(sections) if r["section"] == ".text")
            self.flat_start = self.base + int(text["rva"], 0)
            self.sections.append((self.flat_start, int(text["virtual_size"]), 0, True))
            for row in table(slots):
                self.iat[self.base + int(row["iat_rva"], 0)] = row["module"] + "!" + row["symbol"]
            return
        nt = u32(data, 60)
        machine, nsec = struct.unpack_from("<HH", data, nt + 4)
        opt = nt + 24
        require(
            data[nt : nt + 4] == b"PE\0\0" and machine == 0x14C and data[opt : opt + 2] == b"\x0b\x01",
            "not x86 PE32",
        )
        self.base = u32(data, opt + 28)
        self.entry = self.base + u32(data, opt + 16)
        sec = opt + struct.unpack_from("<H", data, nt + 20)[0]
        for i in range(nsec):
            pos = sec + 40 * i
            vsize, rva, rsize, off = struct.unpack_from("<4I", data, pos + 8)
            self.sections.append(
                (self.base + rva, min(vsize, rsize), off, bool(u32(data, pos + 36) & 0x20000000))
            )
        desc_rva, desc_size = struct.unpack_from("<2I", data, opt + 104)
        self.descriptors = []
        for offs in range(0, desc_size - 19, 20):
            pos = self.offset(self.base + desc_rva + offs, 20)
            ilt, timestamp, chain, dll, iat = struct.unpack_from("<5I", data, pos)
            if not any((ilt, timestamp, chain, dll, iat)):
                break
            module = self.string(self.base + dll)
            self.descriptors.append(module)
            j = 0
            while val := self.word(self.base + (ilt or iat) + j * 4):
                symbol = "#" + str(val & 0xFFFF) if val & 0x80000000 else self.string(self.base + val + 2)
                self.iat[self.base + iat + 4 * j] = f"{module}!{symbol}"
                j += 1

    def offset(self, va, size=1, code=False):
        for start, length, pos, executable in self.sections:
            if start <= va and va + size <= start + length and (not code or executable):
                return pos + va - start
        raise ValueError(f"{self.image}:{va:#x} is not in a matching file-backed section")

    def word(self, va):
        return u32(self.data, self.offset(va, 4))

    def string(self, va):
        pos = self.offset(va)
        return self.data[pos : self.data.index(0, pos, pos + 4096)].decode("ascii")

    def decode(self, decoder, va):
        pos = self.offset(va, code=True)
        i = next(decoder.disasm(self.data[pos : pos + 15], va, 1), None)
        require(i is not None and i.size > 0, f"no instruction: {self.image}:{va:#x}")
        self.offset(va, i.size, code=True)
        return i

    def slot_of(self, i):
        raw = bytes(i.bytes)
        if len(raw) != 6 or raw[:2] not in (b"\xff\x15", b"\xff\x25"):
            return None
        if self.image == "core":
            # Only for known recovered IAT matches, not a reinterpretation of arbitrary flat data.
            slot = self.flat_start + int.from_bytes(raw[2:], "big")
            return slot if slot in self.iat else None
        slot = u32(raw, 2)
        return slot if slot in self.iat else None


def source_index(data):
    """Each entry comes from a selected static source; optional independent comparison constraints."""
    refs = defaultdict(list)

    def put(source, locator, va, *, image="sho", **checks):
        refs[image, int(va, 16)].append((source + ":" + locator, checks))

    def load(k):
        return json.loads(data[k])

    w0 = load("w0")
    # W0's decompiler excerpt identifies the wrapper, flag and API, not these exact
    # instruction starts. Obtain starts by decoding from the cited function entry.
    wsa = w0["excerpts"]["0x7bfba0"]["match"]
    require("DAT_00a6ecb0" in wsa and "WSAStartup(0x202" in wsa, "missing W0 wrapper evidence")
    for delta, asm in (
        (0x14, "cmp byte ptr [0xa6ecb0], 0"),
        (0x1B, "jne 0x7bfbd2"),
        (0x21, "push 0x202"),
        (0x26, "mov byte ptr [0xa6ecb0], 1"),
    ):
        put(
            "w0",
            f"excerpts.0x7bfba0 + {delta:#x} (derived instruction boundary)",
            hex(0x7BFBA0 + delta),
            asm=asm,
            origin=0x7BFBA0,
        )
    for group in w0["xrefs"]:
        for r in group["cross_references"]:
            if r["type"] == "UNCONDITIONAL_CALL":
                put(
                    "w0",
                    "xrefs->" + group["target"],
                    r["from_address"],
                    edge=r["to_address"],
                    mnemonic="call",
                )
    cold = load("cold")
    put("cold", "entry", cold["entry"])
    for j, r in enumerate(cold["order"]):
        for side in ("before", "after"):
            put("cold", f"order[{j}].{side}", r[side])
    device = next(r for r in cold["tasks"] if r["task"] == "Device/App")
    put("cold", "tasks.Device/App.init", device["init"])
    for sink, path in device["init_host_sinks"].items():
        if not sink.startswith(("WS2_32.", "DINPUT8.", "fmod_event.")):
            continue
        tokens = path.split()
        for j in range(1, len(tokens), 2):
            put("cold", "Device/App.init_host_sinks." + sink, tokens[j][1:], edge="0x" + tokens[j + 1])
        put("cold", "Device/App.init_host_sinks." + sink + ".endpoint", tokens[-1])
    for j, edge in enumerate(load("login")["edges"]):
        for va in edge["evidence"]:
            if re.fullmatch(r"0x[0-9a-fA-F]+", va):
                put("login", f"edges[{j}]:{edge['from']}->{edge['to']}", va)
    disc = load("discovery")["pe"]
    for group, rows in disc["sites"].items():
        for va, off, asm in rows:
            put("discovery", "pe.sites." + group, va, offset=int(off, 0), asm=asm)
            literal_va = asm.removeprefix("push ")
            if literal_va in disc["selected_strings_by_va"]:
                put(
                    "discovery",
                    "pe.selected_strings_by_va." + literal_va,
                    va,
                    literal=disc["selected_strings_by_va"][literal_va],
                )
    for va, slot, dll, ordinal, alias in disc["imports"]:
        put("discovery", "pe.imports." + alias, va, slot=int(slot, 0), api=dll + "!#" + str(ordinal))
    for group, records in load("watcher")["sites"].items():
        for va, r in records.items():
            put("watcher", "sites." + group, va, asm=r["insn"])
    for j, r in enumerate(load("updater")["anchors"]):
        put("updater", f"anchors[{j}]:{r['role']}", r["va"], asm=r["expected"])
        if "ebx=0 since 0x4771a8" in r["role"]:
            put("updater", f"anchors[{j}].role: default originates at", "0x4771a8", asm="xor ebx, ebx")
    for group, rows in load("process")["instruction_landmarks"].items():
        if group in ("debug_state", "middleware_handoff", "relaunch_or_close"):
            for r in rows:
                put(
                    "process",
                    "instruction_landmarks." + group,
                    r["va"],
                    offset=int(r["file_offset"], 0),
                    asm=r["op"],
                )
    dll = load("dll")
    path = dll["plugin_path"]
    for k, dst in path["call_rel32"].items():
        image, va = k.split(":")
        put("dll", "plugin_path.call_rel32", va, image=image, edge=dst, mnemonic="call")
    for r in path["joins"]:
        image, va = r["site"].split(":")
        put("dll", "plugin_path.joins.site", va, image=image, edge=r["thunk"])
        put(
            "dll",
            "plugin_path.joins.thunk",
            r["thunk"],
            image=image,
            slot=int(r["import_slot"], 0),
            api=r["module"] + "!" + r["symbol"],
        )
    for va, literal in path["event_literals"].items():
        put("dll", "plugin_path.event_literals", va, image="event", literal=literal)
    for va, name in path["event_import_uses"].items():
        put("dll", "plugin_path.event_import_uses", va, image="event", symbol=name)
    # These two indirect sites are individually named in the pinned event-init paragraph.
    for va in ("0x10015e93", "0x10015eb0"):
        lines = [j for j, line in enumerate(data["dll_report"].decode("utf-8").splitlines(), 1) if va in line]
        require(len(lines) == 1, f"dll report locator ambiguous or absent: {va}")
        put("dll_report", f"line {lines[0]}", va, image="event")
    for r in dll["flat"]["fmodex"]["reviewed_loader_calls"]:
        if r["site"] == "0x10002efe":
            put("dll", "flat.fmodex.reviewed_loader_calls", r["site"], image="core", symbol=r["api"])
    for j, r in enumerate(table(data["sound_api"]), 2):
        for va in r["sites"].split(";"):
            put("sound_api", f"line {j}:{r['api']}", va)
    sound = load("sound_net")
    window = sound["bounded_decode_windows"]["0x10002fb6"]
    require(window["end_exclusive"] == "0x10002fe1", "wrong FMOD cleanup window")
    put(
        "sound_net",
        "bounded_decode_windows.0x10002fb6",
        "0x10002fb6",
        image="core",
        asm="cmp byte ptr [0x9c2e0a00], 0",
    )
    put(
        "sound_net",
        "bounded_decode_windows.0x10002fb6 + 7 (derived instruction boundary)",
        "0x10002fbd",
        image="core",
        asm="je 0x10002fde",
        origin=0x10002FB6,
    )
    for r in sound["decoded_transfers"]:
        put("sound_net", "decoded_transfers", r["site"], image="core", edge=r["thunk"])
        put(
            "sound_net",
            "decoded_transfers.thunk",
            r["thunk"],
            image="core",
            slot=int(r["iat_va"], 0),
            api="WSOCK32.dll!#" + str(r["ordinal"]),
        )
    return refs


def anchor(view, decoder, va, references):
    key = f"{view.image}:{va:#x}"
    require(references, f"no static evidence for {key}")
    ins = view.decode(decoder, va)
    raw = bytes(ins.bytes)
    asm = (ins.mnemonic + " " + ins.op_str).rstrip()
    off = view.offset(va)
    edge = None
    if len(raw) == 5 and raw[0] in (0xE8, 0xE9):
        edge = (va + 5 + int.from_bytes(raw[1:], "little", signed=True)) & 0xFFFFFFFF
    slot = view.slot_of(ins)
    api = view.iat.get(slot)
    row = {
        "file_offset": hex(off),
        "bytes": raw.hex(),
        "instruction": asm,
        "sources": sorted({loc for loc, _ in references}),
    }
    if edge is not None:
        row["direct_target_va"] = hex(edge)
        # Resolve at most one FF25 thunk, without following branches, loading any module or calling the target.
        target = view.decode(decoder, edge)
        if bytes(target.bytes).startswith(b"\xff\x25"):
            thunk_slot = view.slot_of(target)
            if thunk_slot is not None:
                row["import_via_thunk"] = {
                    "thunk_va": hex(edge),
                    "file_offset": hex(view.offset(edge)),
                    "bytes": bytes(target.bytes).hex(),
                    "instruction": (target.mnemonic + " " + target.op_str),
                    "slot_va": hex(thunk_slot),
                    "identity": view.iat[thunk_slot],
                }
    if api:
        row.update(slot_va=hex(slot), import_identity=api)
    for loc, expected in references:
        valid = True
        for k, val in expected.items():
            if k == "edge":
                valid &= edge == int(val, 0)
            elif k == "offset":
                valid &= val == off
            elif k == "asm":
                valid &= val == asm
            elif k == "mnemonic":
                valid &= val == ins.mnemonic
            elif k == "slot":
                valid &= slot == val
            elif k == "api":
                dll, _, name = val.partition("!")
                actual_dll, _, actual_name = (api or "").partition("!")
                valid &= actual_dll.lower() == dll.lower() and actual_name == name
            elif k == "symbol":
                valid &= api is not None and api.split("!", 1)[1] == val
            elif k == "literal":
                matched = len(raw) == 5 and raw[0] == 0x68 and view.string(u32(raw, 1)) == val
                valid &= matched
                if matched:
                    row["pushed_literal"] = {"data_va": hex(u32(raw, 1)), "value": val}
            elif k == "origin":
                pos = view.offset(val, va - val + len(raw), code=True)
                visited = [i.address for i in decoder.disasm(view.data[pos : off + len(raw)], val)]
                valid &= bool(visited) and visited[-1] == va
                row["boundary_from_static_entry"] = hex(val)
            else:
                raise ValueError("unknown evidence constraint")
        require(valid, f"{key} disagrees with {loc}: decoded {asm}; expectation {expected}")
    if view.image == "core" and (api or "import_via_thunk" in row):
        row["slot_interpretation"] = (
            "For this known IAT match only: operand bytes encode a big-endian offset from flat image start; displayed Capstone absolute operand is the raw LE decode."
        )
    return row


def analyze(repo):
    inputs = {k: pinned(repo / path, digest) for k, (path, digest) in FILES.items()}
    views = {k: View(k, inputs[k], inputs["sections"], inputs["slots"]) for k in ("sho", "event", "core")}
    refs = source_index(inputs)
    require(views["sho"].entry == int(json.loads(inputs["cold"])["entry"], 0), "wrong preferred entry")
    # Shipped engine_config.xml is BigWorld's packed DataSection, not textual XML.
    # Every component name is an index into the NUL-separated dictionary after its header.
    cfg = inputs["config"]
    require(cfg.startswith(b"EN\xa1\x62\0"), "not the expected packed config")
    names = cfg[5 : cfg.index(b"\0\0", 5)].split(b"\0")
    config_ref = json.loads(inputs["updater"])["config"]
    require(
        b"updaterEnabled" not in names
        and config_ref["key_present"] is False
        and config_ref["sha256"] == FILES["config"][1],
        "shipped updater config disagrees with W1",
    )
    policy = pinned(HERE / "checkpoints.tsv", POLICY_SHA)
    records = table(policy)
    decoder = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    decoded = {}
    checkpoints = {}
    ids = set()
    for r in records:
        image = r["image"]
        primary = int(r["primary_va"], 16)
        key = f"{image}:{primary:#x}"
        require(
            key not in checkpoints and r["id"] not in ids and r["if_presented"] in EXIT,
            "duplicate or invalid checkpoint",
        )
        ids.add(r["id"])
        evidence = []
        for va in [primary] + [int(t, 16) for t in r["additional_evidence_vas"].split() if t != "-"]:
            k = f"{image}:{va:#x}"
            if k not in decoded:
                decoded[k] = anchor(views[image], decoder, va, refs.get((image, va)))
            evidence.append(k)
        checkpoints[key] = {
            "id": r["id"],
            "phase": r["phase"],
            "if_presented": r["if_presented"],
            "path_condition": r["path_condition_and_scope"],
            "instruction_evidence": evidence,
        }
    # Check the two explicit slot cells as data, never as code or a live object.
    plugin = json.loads(inputs["dll"])["plugin_path"]
    event = views["event"]
    base = int(plugin["event_vtable"], 0)
    pointer_data = []
    for delta in ("0x0", "0x94"):
        va = base + int(delta, 0)
        target = event.word(va)
        require(target == int(plugin["event_vtable_targets"][delta], 0), "event static vtable cell mismatch")
        pointer_data.append(
            {
                "image": "event",
                "data_va": hex(va),
                "file_offset": hex(event.offset(va, 4)),
                "value_va": hex(target),
                "source": "dll:plugin_path.event_vtable_targets." + delta,
            }
        )
    order_constraints = []
    for j, edge in enumerate(json.loads(inputs["cold"])["order"]):
        a, b = ("sho:" + edge[side] for side in ("before", "after"))
        if a in decoded and b in decoded:
            order_constraints.append(
                {
                    "before": a,
                    "after": b,
                    "before_dominates_after": edge["before_dominates_after"],
                    "source": f"cold:order[{j}]",
                    "basis": "W1 within-function CFG; not a runtime observation",
                }
            )
    win = [s for s in views["sho"].iat.values() if s.lower().startswith("ws2_32.dll!")]
    return {
        "schema": "sho.boot-gate/1",
        "basis": "pinned static checkpoints, not runtime events or sequential trace",
        "runtime_reached": None,
        "launch_authorized": False,
        "host_dispatch_allowed": False,
        "scope": "Selected markers only. Absence is unsupported, never permission. No caller context implied at shared sinks.",
        "inputs": {k: {"path": path, "sha256": digest} for k, (path, digest) in FILES.items()},
        "policy_sha256": POLICY_SHA,
        "decoder": f"capstone {capstone.__version__} x86-32 Intel",
        "event_static_vtable_cells": pointer_data,
        "selected_local_order": order_constraints,
        "normal_imports_cross_check": {"sho_descriptors": len(views["sho"].descriptors), "ws2_32": win},
        "shipped_config": {"updaterEnabled_present": False, "default_false_evidence": "updater.construct"},
        "counts": dict(Counter(r["if_presented"] for r in checkpoints.values())),
        "unique_instruction_sites": len(decoded),
        "checkpoints": checkpoints,
        "instructions": decoded,
    }


def _classify(checkpoints, addresses):
    """Internal: checkpoints must come from analyze(), never from a supplied report or trace."""
    decisions = []
    for token in addresses:
        match = re.fullmatch(r"(sho|event|core):(?:0[xX])?([\da-fA-F]{1,8})", token, flags=re.ASCII)
        key = f"{match[1]}:{int(match[2], 16):#x}" if match else None
        row = checkpoints.get(key)
        if row:
            state, reason = row["if_presented"], row["path_condition"]
        else:
            state, reason = (
                "unsupported",
                "unknown image/VA or not a primary checkpoint (including evidence-only addresses)",
            )
        decisions.append(
            {"at": key or token, "id": row["id"] if row else None, "decision": state, "reason": reason}
        )
        if state != "reached":
            break
    require(decisions, "no checkpoints requested")
    return {
        "basis": "static marker inquiry; not an execution, trace, or CFG/path verification",
        "decisions": decisions,
        "unexamined": len(addresses) - len(decisions),
        "runtime_reached": None,
        "launch_authorized": False,
        "host_dispatch_allowed": False,
        "decision": decisions[-1]["decision"],
    }


def crosscheck_imports(report, path):
    """Join independent selected instruction/IAT decodes to ImportPolicy's inert final TSV."""
    digest = "95fcd62539f1e6bcf51b8edd17527e022d4dfec4c95a639463503ff78d000d63"
    images = {
        "sho": ("sho.exe", "disk"),
        "event": ("fmod_event.dll", "disk"),
        "core": ("fmodex.dll", "recovered"),
    }
    slots = {}
    for at, ins in report["instructions"].items():
        slot = ins.get("slot_va")
        identity = ins.get("import_identity")
        if not slot and "import_via_thunk" in ins:
            ref = ins["import_via_thunk"]
            slot, identity = ref["slot_va"], ref["identity"]
        if not slot:
            continue
        image, view = images[at.split(":", 1)[0]]
        entry = slots.setdefault(
            (image, view, int(slot, 0)),
            {"slot": slot, "image": image, "view": view, "identity": identity, "sites": []},
        )
        require(entry["identity"] == identity, "conflicting identities for an import slot")
        entry["sites"].append(at)
    for line, r in enumerate(table(pinned(path, digest)), 2):
        entry = slots.get((r["image"], r["view"], int(r["iat_va"], 0)))
        if entry is None:
            continue
        dll, symbol = entry["identity"].split("!", 1)
        require(
            "line" not in entry and dll.lower() == r["module"].lower() and symbol == r["selector"],
            "peer selector disagrees at " + entry["slot"],
        )
        proven_denial = (
            dll.lower() in ("ws2_32.dll", "wsock32.dll")
            or symbol in ("LoadLibraryA", "GetProcAddress", "CreateProcessA")
            or symbol.startswith("?loadPlugin@")
        )
        require(
            not proven_denial or r["disposition"] == "DENY", "explicit denial not found at " + entry["slot"]
        )
        require(r["disposition"] in ("MAPPED", "INTERNAL", "REFUSE", "DENY"), "unknown import disposition")
        entry.update(line=line, disposition=r["disposition"], category=r["class"])
    require(all("line" in v for v in slots.values()), "peer inventory missing selected slot")
    return {
        "comparison": "selected instruction-derived slots vs ImportPolicy/sites.tsv, image + view + slot + selector",
        "peer_sha256": digest,
        "host_dispatch_allowed": False,
        "launch_authorized": False,
        "qualification": "MAPPED and INTERNAL do not grant a host call. Both recovered-core joins rely on the same imports.tsv for identities.",
        "counts": dict(Counter(v["disposition"] for v in slots.values())),
        "slots": list(slots.values()),
    }


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("repo", type=Path)
    mode = ap.add_mutually_exclusive_group()
    mode.add_argument(
        "--at",
        action="append",
        metavar="IMAGE:HEXVA",
        help="classify primary marker; stop at first gated/unsupported",
    )
    mode.add_argument(
        "--import-sites",
        type=Path,
        help="cross-check selected IAT identities with final pinned ImportPolicy/sites.tsv",
    )
    args = ap.parse_args()
    try:
        result = analyze(args.repo)
        if args.at:
            result = _classify(result["checkpoints"], args.at)
        elif args.import_sites:
            result = crosscheck_imports(result, args.import_sites)
    except (ValueError, OSError, KeyError, IndexError, struct.error, StopIteration) as exc:
        result = {
            "decision": "unsupported",
            "error": str(exc),
            "runtime_reached": None,
            "host_dispatch_allowed": False,
            "launch_authorized": False,
        }
    print(json.dumps(result, indent=2, ensure_ascii=True))
    return EXIT[result["decision"]] if "decision" in result else 0


if __name__ == "__main__":
    sys.exit(main())
