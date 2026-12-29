"""Non-executing W40 provenance CLI controls; fixtures contain no original target addresses."""
import argparse
import hashlib
from pathlib import Path
import subprocess
import sys
import tempfile


def main():
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--root',type=Path,required=True)
    ap.add_argument('--scratch',type=Path,required=True)
    a=ap.parse_args()
    script=Path(__file__).resolve().with_name('verify.py')
    sha=lambda b:hashlib.sha256(b).hexdigest()
    baseline=['--baseline','runs/sho-string-sentinels-913311e/generated','--baseline-sha','8e4cfc03c6d25f34b5fcc7530146054675343012217a47235569ab65b0ec5f26','--baseline-catalog-sha','6e0b47dde902b155f39f14c3f5841e185eccb7601e9f9b8733a68137aee45f64','--baseline-index-sha','808177c37fa3fc4c562de60679ae9c38e6076582e05b9a27d458bd00b13b40c5']
    def run(name,args,expected,*,no_output=False):
        r=subprocess.run([sys.executable,'-I','-B',str(script),'--root',str(a.root),*args],capture_output=True,timeout=25,check=False)
        if (r.returncode==0) != (expected is None) or (expected and expected.encode() not in r.stderr) or (no_output and r.stdout):
            raise ValueError(f'{name}: unexpected outcome {r.returncode}, {r.stderr!r}')
        print(name,'PASS' if not r.returncode else 'REFUSED',r.returncode,expected or '')
    with tempfile.TemporaryDirectory(dir=a.scratch) as tmp:
        empty=b'entry\tname\tregistration\tslot\tdestination\tranges\n';p=Path(tmp)/'synthetic.tsv';p.write_bytes(empty)
        args=['--approved',str(p),'--approved-sha',sha(empty)]
        run('header-only subset',baseline+args,None)
        run('no implicit approval',baseline,'select external approval',no_output=True)
        run('approval without hash',baseline+args[:2],'select external approval',no_output=True)
        run('conflicting inputs',baseline+args+['--inventory'],'select external approval',no_output=True)
        run('stale baseline pin',baseline[:3]+['0'*64]+baseline[4:]+args,'unreviewed baseline pin',no_output=True)
        run('post without owner seal',baseline+args+['--post','unused'],'partial post pins',no_output=True)
        run('stale approval pin',baseline+args[:-1]+['0'*64],'SHA-256 mismatch',no_output=True)
        run('cannot self-authorize from output',baseline+args+['--write-evidence'],'write only structural evidence',no_output=True)
        run('no grants switch',baseline+args+['--grants','unused'],'unrecognized arguments',no_output=True)
        fake=empty+b'0x52\texample\t0x70\t0xc4\t0x30\t00000030-00000032;00000052-00000053\n';p.write_bytes(fake)
        run('unproved invented candidate',baseline+args[:-1]+[sha(fake)],'unproved/held/noncanonical',no_output=True)
        if p.read_bytes()!=fake:raise ValueError('verifier mutated candidate input')

if __name__=='__main__':main()
