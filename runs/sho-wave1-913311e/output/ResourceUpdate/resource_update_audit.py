"""Offline static check of the client's built-in resource updater (sho.exe).

Usage: python -I -B resource_update_audit.py REPO OUTPUT_DIR
Reads bytes only: no import, load, launch or network. Needs Capstone.
Exit 0: all recorded anchors and controls hold. Exit 1: something differs.
"""
import argparse, hashlib, json, re, struct, sys
from pathlib import Path
from capstone import CS_ARCH_X86, CS_MODE_32, Cs

GAME = Path("Storm Hawks Sky Race")
EXE = GAME / "dev/game/sho.exe"
SHA = "9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd"
KEY = "updaterEnabled"
# (VA, mnemonic, operands, role). Operands are Capstone text for the pinned image.
ANCHORS = [
 (0x42b43d,"call","0x402a20","startup opens the engine config named by resources.xml"),
 (0x42b4a7,"call","0x46e280","installs it as AppConfig"),
 (0x4267a1,"call","0x4772c0","DeviceApp::init: first static singleton use"),
 (0x4267a8,"call","0x46ef00","prepends dyn/ resource root (gated)"),
 (0x42fc99,"call","0x47cd20","ScriptApp::init: resource stocktake (gated)"),
 (0x4771f3,"push","0x8b0338","config key updaterEnabled"),
 (0x477232,"push","ebx","default argument; ebx=0 since 0x4771a8"),
 (0x47723f,"call","0x40eea0","read boolean with default"),
 (0x47724a,"mov","byte ptr [esi + 0x1c], al","enabled byte"),
 (0x46ef30,"cmp","byte ptr [ecx + 0x1c], 0","gate: dyn/ root"),
 (0x46ef34,"je","0x46f024","disabled: return"),
 (0x47cd5f,"cmp","byte ptr [edi + 0x1c], bl","gate: stocktake"),
 (0x47cd66,"je","0x47d678","disabled: return"),
 (0x47c67b,"cmp","byte ptr [ecx + 0x1c], 0","gate: login/disconnect traversal"),
 (0x47c683,"je","0x47cc06","disabled: return"),
 (0x43eb38,"call","0x47c640","after successful logon"),
 (0x43eb5c,"call","0x45c9c0","enableEntities; independent of config"),
 (0x45ca15,"mov","byte ptr [esi + 0x6a2], 1","connection accepts version tags"),
 (0x45c4f6,"cmp","byte ptr [esi + 0x6a2], 0","version-tag gate, not updaterEnabled"),
 (0x45216b,"mov","edx, dword ptr [eax + 0x44]","server status -> handler slot 0x44"),
 (0x44296c,"call","0x47bfd0","handler slot body"),
 (0x47c0b6,"call","0x470130","server order 0: starts download thread"),
 (0x47c188,"call","0x475cc0","server order 2: install"),
 (0x479058,"push","esi","download path, before table lookup"),
 (0x47905e,"call","0x4716c0","table lookup, this=[handler+0xc]"),
 (0x475d3a,"mov","ecx, dword ptr [ebx + 0xc]","install: table pointer"),
 (0x475d46,"call","0x4716c0","install: table lookup"),
 (0x46ffe0,"mov","eax, dword ptr [ecx + 4]","lookup dereferences table pointer"),
 (0x47d3d8,"mov","dword ptr [edx + 0xc], esi","table set only in gated stocktake"),
 (0x479433,"call","0x45d3d0","server version-point summary request"),
 (0x47c400,"call","0x45d220","server version-point identity request"),
 (0x470eaa,"call","0x45cb50","server file transfer"),
 (0x45cd54,"call","dword ptr [0x8a4648]","fwrite of received data"),
 (0x47bf06,"mov","dword ptr [edi + 0x20], eax","worker finished -> relaunch pending"),
 (0x478406,"je","0x478486","tick: no pending worker, no relaunch"),
 (0x47847f,"call","0x4203f0","tick relaunch"),
 (0x47c4bd,"call","0x476550","clear-dyn relaunch"),
 (0x477bca,"call","0x476550","script binding"),
 (0x4765c3,"call","0x475cc0","install before script relaunch"),
 (0x4765f1,"call","0x4203f0","relaunch"),
 (0x44c429,"call","0x4203f0","restartGame binding, no updater gate"),
 (0x496708,"push","0","quit-only caller"),
 (0x49670a,"call","0x4203f0","quit-only caller"),
 (0x420438,"call","dword ptr [0x8a40bc]","GetCommandLineA"),
 (0x42043f,"push","0","no application name"),
 (0x420441,"call","dword ptr [0x8a40c0]","CreateProcessA"),
 (0x420454,"call","dword ptr [0x8a4860]","PostMessageA WM_CLOSE"),
]
CALLS = {0x4203f0:[0x44c429,0x4765f1,0x47847f,0x49670a], 0x476550:[0x477bca,0x47c4bd],
 0x47c1d0:[0x47cb70,0x47cc3e], 0x47c640:[0x43e460,0x43eb38], 0x47cd20:[0x42fc99],
 0x46ef00:[0x4267a8], 0x4783d0:[0x43ebfc], 0x475cc0:[0x4765c3,0x47beeb,0x47c188,0x47c393,0x47c5d6]}
NAMES = ["resUpdateInstallAndRelaunch","restartGame","onResUpdateDownloadBegin","onResUpdateDownloadEnd",
 "onResUpdateAutoRelaunch","onResUpdateLoadin",KEY]


class Image:
    def __init__(self, b):
        self.b = b; self.cs = Cs(CS_ARCH_X86, CS_MODE_32)
        pe = struct.unpack_from("<I", b, 0x3c)[0]; opt = pe + 24
        self.base = struct.unpack_from("<I", b, opt + 28)[0]
        sh = opt + struct.unpack_from("<H", b, pe + 20)[0]; self.sec = []
        for i in range(struct.unpack_from("<H", b, pe + 6)[0]):
            vs, rva, rs, raw = struct.unpack_from("<4I", b, sh + 40*i + 8)
            self.sec.append((self.base + rva, raw, rs))
    def off(self, va):
        return next(r + va - v for v, r, n in self.sec if v <= va < v + n)
    def insn(self, va):
        o = self.off(va)
        i = next(self.cs.disasm(self.b[o:o+15], va, 1), None)
        return (i.mnemonic, i.op_str) if i else None
    def callers(self, target):
        v, r, n = self.sec[0]; out = []
        for m in re.finditer(rb"[\xe8\xe9]", self.b[r:r+n-4]):
            p = m.start()
            if (v + p + 5 + struct.unpack_from("<i", self.b, r + p + 1)[0]) & 0xffffffff == target: out.append(v + p)
        return out


def anchors(im):
    return [{"va": hex(v), "expected": f"{m} {o}", "role": r, "ok": im.insn(v) == (m, o)} for v, m, o, r in ANCHORS]


def packed(b):
    """Read BigWorld packed XML as (value, [(name, value or section)]). Bounded, inert."""
    if b[:5] != b"EN\xa1\x62\0": raise ValueError("not packed XML")
    i = 5; names = []
    while b[i]:
        j = b.index(b"\0", i); names.append(b[i:j].decode("latin1")); i = j + 1
    def value(t, d):
        if t == 1: return d.decode("latin1")
        if t == 2: return int.from_bytes(d, "little", signed=True)
        if t == 4: return bool(d)
        return {"type": t, "bytes": len(d)}
    def section(d, depth):
        if depth > 32: raise ValueError("nested too deeply")
        n, own = struct.unpack_from("<HI", d); p = 6 + 6*n; rows = [struct.unpack_from("<HI", d, 6 + 6*k) for k in range(n)]
        body = d[p:]; prev = own & 0xfffffff; out = []
        for name, end in rows:
            t, end = end >> 28, end & 0xfffffff
            if not prev <= end <= len(body): raise ValueError("bad range")
            out.append((names[name], section(body[prev:end], depth+1) if t == 0 else value(t, body[prev:end]))); prev = end
        if prev != len(body): raise ValueError("trailing data")
        return value(own >> 28, body[:own & 0xfffffff]) if own & 0xfffffff else None, out
    return section(b[i+1:], 0)


def lookup(sec, path):
    for part in path.split("/"):
        sec = next((v for k, v in sec[1] if k == part), None) if isinstance(sec, tuple) else None
    return sec


def enabled(cfg):
    v = lookup(cfg, KEY)
    if v is None: return False      # native default pushed at 0x477232
    if type(v) is bool: return v
    raise ValueError("unmodelled value type")   # do not guess native coercion


def main():
    ap = argparse.ArgumentParser(); ap.add_argument("repo", type=Path); ap.add_argument("out", type=Path); a = ap.parse_args()
    raw = (a.repo / EXE).read_bytes()
    if hashlib.sha256(raw).hexdigest() != SHA: sys.exit("unexpected client image")
    im = Image(raw); rows = anchors(im); dev = a.repo / GAME / "dev"
    calls = {hex(t): {"found": [hex(x) for x in im.callers(t)], "ok": im.callers(t) == w} for t, w in CALLS.items()}
    key = raw.count(KEY.encode()); kv = 0x8b0338
    keyrefs = [m.start() for m in re.finditer(re.escape(struct.pack("<I", kv)), raw)]
    paths = re.findall(r"<Path>\s*(.*?)\s*</Path>", (dev / "game/paths.xml").read_text("latin1"))
    res = packed((dev / "big_res_packed/resources.xml").read_bytes()); name = lookup(res, "system/engineConfigXML")
    found = [r for r in paths if (dev / "game" / r / name).is_file()]
    cfgraw = (dev / "game" / found[0] / name).read_bytes(); cfg = packed(cfgraw)
    hits = {n: [] for n in NAMES}; files = 0; traces = []
    for p in sorted(dev.rglob("*")):
        if p.name in ("dyn", "upd", "catalogue.md5", "version.point"): traces.append(p.relative_to(dev).as_posix())
        if not p.is_file() or p.suffix.lower() == ".pubkey": continue
        files += 1; d = p.read_bytes()
        for n in NAMES:
            if n.encode() in d: hits[n].append(p.relative_to(dev).as_posix())
    # Negative controls: a removed gate and an enabling config must both be noticed.
    bad = bytearray(raw); bad[im.off(0x47c683):im.off(0x47c683)+6] = b"\x90"*6
    gate_control = any(not r["ok"] for r in anchors(Image(bytes(bad))))
    on = b"EN\xa1\x62\0" + KEY.encode() + b"\0\0" + struct.pack("<HIHI", 1, 0, 0, 4 << 28 | 1) + b"\x01"
    off = b"EN\xa1\x62\0" + KEY.encode() + b"\0\0" + struct.pack("<HIHI", 1, 0, 0, 4 << 28)
    controls = {"removed_gate_detected": gate_control, "enabled_config_detected": enabled(packed(on)) is True,
                "explicit_false_read": enabled(packed(off)) is False}
    out = {"client_sha256": SHA, "anchors": rows, "direct_callers": calls,
      "config": {"resource_roots": paths, "engine_config": name, "found_in": found, "sha256": hashlib.sha256(cfgraw).hexdigest(),
                 "key_present": lookup(cfg, KEY) is not None, "effective_enabled": enabled(cfg)},
      "key_occurrences_in_client": key, "key_pointer_file_offsets": [hex(x) for x in keyrefs],
      "package_files_scanned": files, "name_hits": hits, "cache_traces": traces, "controls": controls}
    ok = all(r["ok"] for r in rows) and all(c["ok"] for c in calls.values()) and all(controls.values()) and key == 1 and len(keyrefs) == 1
    out["ok"] = ok; a.out.mkdir(parents=True, exist_ok=True)
    (a.out / "resource_update.json").write_text(json.dumps(out, indent=1) + "\n", encoding="utf-8", newline="\n")
    print(json.dumps({"ok": ok, "anchors": len(rows), "failed": [r for r in rows if not r["ok"]], "bad_calls": {k: c for k, c in calls.items() if not c["ok"]},
      "config": out["config"], "files": files, "hits": hits, "traces": traces, "controls": controls}, indent=1))
    return 0 if ok else 1


if __name__ == "__main__": sys.exit(main())
