"""Plan or publish one private pilot. Never invoke the emitter, compiler or probe."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import platform
import re
import sys
import tempfile
from dataclasses import dataclass


def sha(data):
    return hashlib.sha256(data).hexdigest()


def canonical(data):
    return json.dumps(data, sort_keys=True, separators=(",", ":"), allow_nan=False).encode()


def is_sha(value):
    return isinstance(value, str) and re.fullmatch(r"[0-9a-f]{64}", value) is not None


def read_json(path):
    return json.loads(path.read_bytes())


def replace_changed(path, data):
    """One writer. Replace a whole file, never truncate the previous good copy."""
    if path.is_file() and path.read_bytes() == data:
        return False
    tmp = tempfile.NamedTemporaryFile(dir=path.parent, delete=False)
    try:
        with tmp:
            tmp.write(data)
        os.replace(tmp.name, path)
    finally:
        Path(tmp.name).unlink(missing_ok=True)
    return True


def record(path):
    if not path.is_file():
        return None
    try:
        stamp = read_json(path)
        if isinstance(stamp, dict):
            checksum = stamp.pop("sha256", None)
            if (checksum == sha(canonical(stamp)) and isinstance(stamp.get("dependencies"), dict)
                    and isinstance(stamp.get("artifacts"), dict)):
                return stamp
    except ValueError:
        pass  # An unreadable local cache entry is a miss, not a trusted receipt.
    return None


def recipe(step, deps, names):
    job = {"schema": 1, "stage": step, "dependencies": deps, "outputs": sorted(names)}
    job["key"] = sha(canonical(job))
    return job


def inspect(out, job, sources=None):
    deps = job["dependencies"]
    stamp = record(out / f".pilot-{job['stage']}.json")
    reasons = []
    if not stamp:
        reasons.append("missing or corrupt record")
    elif stamp.get("key") != job["key"]:
        old = stamp["dependencies"]
        reasons.extend(f"dependency: {k}" for k in sorted(old.keys() | deps.keys())
                       if old.get(k) != deps.get(k))
        if not reasons:
            reasons.append("recipe changed")
    else:
        for name in job["outputs"]:
            try:
                body = (out / name).read_bytes()
            except FileNotFoundError:
                reasons.append(f"missing: {name}")
                continue
            digest = sha(body)
            if digest != stamp["artifacts"].get(name):
                reasons.append(f"stale: {name}")
            elif sources is not None and name != "coverage.json":
                sources[name] = body, digest
    return {**job, "action": "rebuild" if reasons else "reuse", "reasons": reasons}


@dataclass(frozen=True)
class Pilot:
    emitter: Path
    pilot: Path
    registers: Path | None
    out: Path
    stem: str
    bundled: bool = False
    toolchain: Path | None = None
    headers: tuple[str, ...] = ()
    emit_options: tuple[str, ...] = ()

    def __post_init__(self):
        if not re.fullmatch(r"[A-Za-z_][A-Za-z0-9_]*", self.stem):
            raise ValueError("expected a pilot basename without extension")
        if any(not re.fullmatch(r"[A-Za-z0-9_-]+\.hpp", h) for h in self.headers):
            raise ValueError("extra headers must be .hpp basenames next to the output directory")

    def emission(self):
        raw = self.pilot.read_bytes()
        data = json.loads(raw)
        image = data["input"]["sha256"]
        if not is_sha(image):
            raise ValueError("missing image identity")
        regs = (self.registers.read_bytes() if self.registers else canonical(data["registers"]))
        deps = {"pilot": sha(raw), "image": image, "registers": sha(regs),
                "inline": self.registers is None, "emitter": sha(self.emitter.read_bytes()),
                "python": [platform.python_implementation(), platform.python_version()],
                "options": list(self.emit_options)}
        names = [self.stem + ".hpp", self.stem + "_probe.cpp", "coverage.json"]
        if self.bundled:
            names.append("pcode_runtime.hpp")
            deps["bundled_runtime"] = sha(self.emitter.with_name("pcode_runtime.hpp").read_bytes())
        return recipe("emit", deps, names)

    def compilation(self, emit, sources):
        if emit["action"] != "reuse":
            return {"action": "defer", "reasons": ["publish verified emission first"]}
        profile = read_json(self.toolchain) if self.toolchain else {}
        if not isinstance(profile, dict):
            raise ValueError("expected a toolchain profile object")
        missing = [name for name in ("compiler_sha256", "environment_sha256")
                   if not is_sha(profile.get(name))]
        if missing:
            return {"action": "blocked", "reasons": ["unbound: " + name for name in missing]}
        if set(profile) != {"compiler", "compiler_sha256", "environment_sha256", "options"}:
            raise ValueError("expected only compiler, compiler_sha256, environment_sha256, options")
        options = profile["options"]
        if (not isinstance(profile["compiler"], str) or not profile["compiler"].strip()
                or not isinstance(options, list) or not all(isinstance(s, str) for s in options)):
            raise ValueError("expected compiler identity and ordered option strings")
        # This is the complete declared local include set, not a C++ preprocessor.
        base = self.out.resolve()
        local = {base / name: entry for name, entry in sources.items()}
        external = set(self.headers)
        if not self.bundled:
            external.update(("pcode_runtime.hpp", "int_ops.hpp"))
        for name in sorted(external):
            path = base.parent / name
            body = path.read_bytes()
            local[path] = body, sha(body)
        deps = {**profile, "directory": str(base)}
        for path, (body, digest) in local.items():
            deps[os.path.relpath(path, base).replace(os.sep, "/")] = digest
            # Catch accidental additions outside the declared pilot header contract.
            for directive in re.findall(rb"(?m)^[ \t]*#[ \t]*include\b(.*)", body):
                arg = directive.strip()
                if arg.startswith(b"<"):
                    continue  # system headers are covered by environment_sha256
                match = re.fullmatch(rb'"((?:\.\./)?[\w-]+\.hpp)"(?:\s*//.*)?', arg)
                if not match or Path(os.path.normpath(path.parent / match[1].decode("ascii"))) not in local:
                    raise ValueError(f"undeclared local include in {path.name}: {arg!r}")
        return recipe("object", deps, [self.stem + ".obj"])

    def _jobs(self):
        sources = {}
        emit = inspect(self.out, self.emission(), sources)
        return emit, self.compilation(emit, sources)

    def plan(self):
        emit, obj = self._jobs()
        return {"emit": emit, "object": inspect(self.out, obj) if "key" in obj else obj}

    def publish(self, step, stage, receipt):
        """Use only a successful producer's independent receipt, never self-sign cache contents."""
        if step not in ("emit", "object") or stage.resolve() == self.out.resolve():
            raise ValueError("use a separate staging directory and emit or object step")
        job = self.emission() if step == "emit" else self._jobs()[1]
        if "key" not in job or receipt["key"] != job["key"]:
            raise ValueError("blocked job or stale producer key")
        expected = receipt["artifacts"]
        if not isinstance(expected, dict) or sorted(expected) != job["outputs"]:
            raise ValueError("receipt must cover exactly the planned outputs")
        artifacts = {}
        for name in job["outputs"]:
            data = (stage / name).read_bytes()
            if not data or sha(data) != expected[name]:
                raise ValueError(f"stale or empty staged artifact: {name}")
            artifacts[name] = data
        if step == "emit":
            info = json.loads(artifacts["coverage.json"])
            deps = job["dependencies"]
            if (info["pilot_sha256"] != deps["pilot"] or info["image_sha256"] != deps["image"]
                    or info["registers_sha256"] != (None if deps["inline"] else deps["registers"])):
                raise ValueError("coverage does not identify this pilot and register input")
            if self.bundled and expected["pcode_runtime.hpp"] != deps["bundled_runtime"]:
                raise ValueError("staged runtime is not the emitter's current copy")
            previous = record(self.out / ".pilot-emit.json")
            if previous and previous.get("key") == job["key"] and previous["artifacts"] != expected:
                raise ValueError("conflicting emission for the same key; check generator dependencies")
        # All bytes checked before the first write. Commit the record last so a
        # partial update will be detected by the next plan's full hash comparison.
        stamp = {"key": job["key"], "dependencies": job["dependencies"], "artifacts": expected}
        stamp["sha256"] = sha(canonical(stamp))
        artifacts[f".pilot-{step}.json"] = canonical(stamp) + b"\n"
        self.out.mkdir(parents=True, exist_ok=True)
        result = {"written": [], "unchanged": []}
        for name, data in artifacts.items():
            changed = replace_changed(self.out / name, data)
            result["written" if changed else "unchanged"].append(name)
        return result


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("command", choices=("plan", "publish-emit", "publish-object"))
    ap.add_argument("emitter", type=Path)
    ap.add_argument("pilot", type=Path)
    ap.add_argument("registers", help="register file, or - for inline")
    ap.add_argument("out", type=Path)
    ap.add_argument("--stem", help="default: integer_pilot, or x87_pilot with --bundled")
    ap.add_argument("--bundled", action="store_true", help="W1: emitter copies pcode_runtime.hpp")
    ap.add_argument("--toolchain", type=Path)
    ap.add_argument("--header", action="append", default=[], help="additional parent header basename")
    ap.add_argument("--emit-option", action="append", default=[])
    ap.add_argument("--from-dir", type=Path)
    ap.add_argument("--receipt", type=Path)
    a = ap.parse_args(argv)
    try:
        stem = a.stem or ("x87_pilot" if a.bundled else "integer_pilot")
        cache = Pilot(a.emitter, a.pilot, None if a.registers == "-" else Path(a.registers),
                      a.out, stem, a.bundled, a.toolchain, tuple(a.header), tuple(a.emit_option))
        if a.command == "plan":
            result = cache.plan()
            status = int(result["object"]["action"] != "reuse")
        else:
            if not a.from_dir or not a.receipt:
                ap.error("publication requires --from-dir and --receipt")
            result = cache.publish(a.command.removeprefix("publish-"), a.from_dir, read_json(a.receipt))
            status = 0
        print(json.dumps(result, indent=2, sort_keys=True))
        return status
    except (OSError, ValueError, TypeError, KeyError) as exc:
        print(json.dumps({"error": str(exc)}), file=sys.stderr)
        return 2


if __name__ == "__main__":
    sys.exit(main())
