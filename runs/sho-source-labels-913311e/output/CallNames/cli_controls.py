"""Non-clobber and pin-failure controls for the isolated W39 line-map checker."""
import argparse
from pathlib import Path
import subprocess
import sys
import tempfile


def controls(root, scratch):
    checker = Path(__file__).with_name('check_refs.py')
    with tempfile.TemporaryDirectory(dir=scratch) as work:
        here = Path(work)
        kept = here / 'kept.tsv'
        payload = b'source_line\texport_line\n9\t21\n'
        kept.write_bytes(payload)
        absent = here / 'not-produced.tsv'
        fake = here / 'runs/sho-wave1-913311e/output/ApiReach/sites.tsv'
        fake.parent.mkdir(parents=True)
        fake.write_bytes(b'script\tspelling\nfiction\tDemo.Thing\n')
        for title, args, reason in [
            ('stale refs do not verify or emit', ['--root', root, '--verify', kept, '--emit', absent], 'not the exact ordered line map'),
            ('preexisting output is not truncated', ['--root', root, '--emit', kept], 'File exists'),
            ('unpinned invented sites do not emit', ['--root', here, '--emit', absent], 'expected b313d0ca620b4f'),
        ]:
            run = subprocess.run([sys.executable, '-I', '-B', str(checker), *map(str, args)],
                                 capture_output=True, text=True, timeout=15)
            if run.returncode == 0 or reason not in run.stderr or kept.read_bytes() != payload or absent.exists():
                raise AssertionError(f'{title}: incorrect failure or side effect: {run.stderr}')
            print(f'OK: {title}')


if __name__ == '__main__':
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--root', type=Path, default=Path('.'))
    p.add_argument('--scratch', type=Path, required=True, help='existing permitted temporary parent')
    a = p.parse_args()
    controls(a.root, a.scratch)
