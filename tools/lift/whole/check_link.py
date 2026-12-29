"""Verify the linked Clang/MinGW client against generated and reviewed metadata. Never run the target."""
import argparse
import hashlib
import json
from pathlib import Path
import subprocess
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
from strict_link_metadata import inspect_link


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('generated', type=Path)
    cli.add_argument('build', type=Path)
    cli.add_argument('--readobj', type=Path, required=True, help='trusted llvm-readobj from the build toolchain')
    cli.add_argument('--reviewed-imports', type=Path, default=Path(__file__).with_name('host_imports.json'),
                     help='independently reviewed JSON object mapping host DLL names to allowed named symbols')
    args = cli.parse_args()
    image = (args.build / 'skyrace-offline.exe').resolve(strict=True)
    approved = json.loads(args.reviewed_imports.read_bytes())
    headers = subprocess.run([args.readobj.resolve(strict=True), '--file-headers', '--sections', '--coff-imports',
                              image], check=True, timeout=20, capture_output=True, text=True)
    result = inspect_link(args.generated, image.with_suffix('.map'), headers.stdout, approved)
    with image.open('rb') as file:
        result['sha256'] = hashlib.file_digest(file, 'sha256').hexdigest()
    result['bytes'] = image.stat().st_size
    result['scope'] = 'Static link and import check only; not runtime equivalence or network isolation.'
    print(json.dumps(result, indent=2))


if __name__ == '__main__':
    main()
