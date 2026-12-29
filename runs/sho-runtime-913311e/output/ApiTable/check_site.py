"""Static proof for the single _ismbblead site. Reads pinned bytes and prior ledgers; runs no guest code."""
import csv, hashlib, json, struct, sys
from pathlib import Path

CLIENT = "9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd"
SITES = "8d2b4eac64d5c39018acab053120ce5ec38c52b862f3644f55f682311d986b98"
POLICY = "95fcd62539f1e6bcf51b8edd17527e022d4dfec4c95a639463503ff78d000d63"
SITE, SLOT, OWNER, SCAN = 0x694E51, 0x8A4540, 0x694CE9, 0x694DE9
# movzx eax,al; push eax; call [slot]; pop ecx; test eax,eax; jz +4; inc esi; mov [ebp-20],esi; inc esi; jmp scan
SHAPE = bytes.fromhex("0fb6c0 50 ff1540458a00 59 85c0 7404 46 8975e0 46 eb86")
# Windows ANSI-capable double-byte code pages, by Python codec.
CODECS = {932: "cp932", 936: "gbk", 949: "cp949", 950: "cp950", 1361: "johab"}


def require(ok, what):
    if not ok:
        raise ValueError(what)


def sections(pe):
    head = struct.unpack_from("<I", pe, 0x3C)[0]
    require(pe[head:head + 4] == b"PE\0\0", "PE signature")
    count, optional = struct.unpack_from("<H12xH", pe, head + 6)
    base = struct.unpack_from("<I", pe, head + 24 + 28)[0]
    for i in range(count):
        name, _, rva, size, raw = struct.unpack_from("<8sIIII", pe, head + 24 + optional + 40 * i)
        yield name.rstrip(b"\0").decode("ascii"), base + rva, pe[raw:raw + size]


def find_all(data, needle):
    at = data.find(needle)
    while at >= 0:
        yield at
        at = data.find(needle, at + 1)


def check_shape(text_va, text):
    start = SITE - 4 - text_va
    require(text[start:start + len(SHAPE)] == SHAPE, "call-site bytes")
    end = SITE - 4 + len(SHAPE)
    require(end + struct.unpack("b", SHAPE[-1:])[0] == SCAN, "back edge")
    refs = [text_va + i for i in find_all(text, struct.pack("<I", SLOT))]
    require(refs == [SITE + 2], f"other slot references {[hex(r) for r in refs]}")


def lead_bytes(codec):
    """Single bytes that Python's decoder cannot finish: the lead-byte candidates."""
    found = []
    for value in range(256):
        try:
            bytes([value]).decode(codec)
        except UnicodeDecodeError as error:
            if error.reason == "incomplete multibyte sequence":
                found.append(value)
    return found


def main(repo, plans):
    repo = Path(repo)
    pe = (repo / "Storm Hawks Sky Race/dev/game/sho.exe").read_bytes()
    require(hashlib.sha256(pe).hexdigest() == CLIENT, "client digest")
    text_va, text = next((va, data) for name, va, data in sections(pe) if name == ".text")
    check_shape(text_va, text)

    policy = (repo / "runs/sho-wave2-913311e/output/ImportPolicy/sites.tsv").read_bytes()
    require(hashlib.sha256(policy).hexdigest() == POLICY, "import policy digest")
    named = [r for r in policy.decode("ascii").splitlines()
             if r.startswith("sho.exe\t") and f"0x{SLOT:08x}" in r.split("\t")]
    require(len(named) == 1 and named[0].split("\t")[4:7] == ["MSVCR80.dll", "name", "_ismbblead"], "import identity")

    sites = (repo / "runs/sho-bringup-913311e/generated/sites.tsv").read_bytes()
    require(hashlib.sha256(sites).hexdigest() == SITES, "W5 sites digest")
    rows = [r for r in csv.DictReader(sites.decode("ascii").splitlines(), delimiter="\t")
            if r["reason"].endswith("!_ismbblead")]
    require([(int(r["va"], 16), int(r["owner"], 16), r["kind"]) for r in rows] == [(SITE, OWNER, "stop")], "W5 row")

    pages = {}
    for number, codec in CODECS.items():
        found = lead_bytes(codec)
        require(found and min(found) >= 0x80, f"code page {number} has an ASCII lead byte")
        pages[number] = f"{min(found):02x}..{max(found):02x}"

    # The fixtures' bytes only. This does not walk the guest scan loop.
    fixtures = {}
    for path in plans:
        prefix = bytes.fromhex(find_key(json.loads(Path(path).read_bytes()), "initial_hex"))
        line = prefix[16:prefix.index(0, 16)]
        require(line and all(0 < b < 0x80 for b in line), "fixture command line is not ASCII")
        fixtures[Path(path).stem] = line.decode("ascii")
    return {"site": hex(SITE), "slot": hex(SLOT), "slot_references_in_text": 1, "lowest_highest_lead": pages,
            "fixture_command_lines": fixtures, "observed_execution": False}


def find_key(value, key):
    if isinstance(value, dict):
        if key in value:
            return value[key]
        value = list(value.values())
    if isinstance(value, list):
        for item in value:
            found = find_key(item, key)
            if found is not None:
                return found
    return None


if __name__ == "__main__":
    json.dump(main(sys.argv[1], sys.argv[2:]), sys.stdout, indent=1)
    print()
