"""Isolated process controls for this trusted verifier, no candidate code."""
from hashlib import sha256
import json
from pathlib import Path
import subprocess
import sys
from tempfile import TemporaryDirectory

HERE = Path(__file__).parent
VERIFY = [sys.executable, '-I', '-B', str(HERE/'verify.py')]
BASE = ['--root', '.', '--baseline','runs/sho-string-sentinels-913311e/generated',
        '--baseline-sha','8e4cfc03c6d25f34b5fcc7530146054675343012217a47235569ab65b0ec5f26',
        '--baseline-catalog-sha','6e0b47dde902b155f39f14c3f5841e185eccb7601e9f9b8733a68137aee45f64',
        '--baseline-index-sha','808177c37fa3fc4c562de60679ae9c38e6076582e05b9a27d458bd00b13b40c5']
PEER = HERE.parent/'NameOrigins/proposed.tsv'
SEAL = 'f5a6ae7950cdb01c6dddd107125af74c2fdffaeabaf6727af30a4a1158a5d589'


def check(label, args, expected, reason=''):
    p = subprocess.run(VERIFY+args, capture_output=True, text=True, timeout=25, check=False)
    if p.returncode != expected or reason not in p.stderr:
        raise ValueError(f'{label}: unexpected disposition {p.returncode} {p.stderr}')
    print(label, p.returncode, reason)
    return p.stdout


def main():
    raw = PEER.read_bytes()
    if sha256(raw).hexdigest() != SEAL:
        raise ValueError('peer fixture seal')
    controls = check('synthetic',['--controls'],0)
    print(controls.strip())
    header,*eligible = raw.splitlines(keepends=True)
    with TemporaryDirectory(dir=HERE, prefix='controls-') as d:
        p = Path(d)/'input.tsv'
        for label, selected in [('empty',[]),('subset',[eligible[1],eligible[-1]]),('ceiling',eligible)]:
            blob = header+b''.join(selected)
            p.write_bytes(blob)
            expected = [line.split(b'\t')[0].decode() for line in selected]
            args = BASE+['--approved',str(p),'--approved-sha',sha256(blob).hexdigest()]
            result = json.loads(check(label,args,0))
            if result['matched'] != expected or result['authorization'] != 'none' or result['ceiling_sha']!=SEAL:
                raise ValueError('unexpected approval outcome')
        check('missing-approval',BASE,1,'incomplete approval/post')
        check('stale-baseline',args+['--baseline-index-sha','0'*64],1,'baseline pins')
        check('conflicting-modes',args+['--discover'],1,'discovery cannot approve')
        check('incomplete-post',args+['--post',str(p.parent)],1,'incomplete approval/post')
        check('no-grants',args+['--grants'],2,'unrecognized arguments')
        check('stale-approval',args[:-1]+['0'*64],1,'bad seal')
        invented = header+b'0x20\texample\t0x30\t0x40\t0x10\t00000010-00000028\n'
        p.write_bytes(invented)
        check('unknown-even-with-matching-sha',args[:-1]+[sha256(invented).hexdigest()],1,'not an exact eligible row')


if __name__=='__main__':
    main()
