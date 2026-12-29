"""Private backup: only the exact portable review and compiler inputs. No linked program."""
import argparse
from hashlib import file_digest,sha256
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys
from tempfile import TemporaryDirectory
from zipfile import ZIP_DEFLATED,ZipFile,ZipInfo

sys.path.insert(0, str(Path('tools/lift/whole').resolve()))
from query_source import Project,need


ROOT=Path(__file__).resolve().parents[1]
TREE=ROOT/'project'
CATALOG='382afc76b53d38a94123154d26bb0b9f456c97423236d80ae2dd58f3963ceca5'
SOURCE='ffe6b1b37a86064cd09a48f2a82e5b552b313a392e6a6b7a8b9f2adcb9d7ecdc'
READER='9d1cd9305e0c6ab47305934f6cefef8dcfe150b2a704f61fb6cbc7496d3be215'
ARCHIVE=ROOT/'private-source.zip'


def closure():
    project=Project(TREE,CATALOG)
    project.verify()
    pins={**project.sources, **{'review/'+k:v for k,v in project.data.items()},
          'review/catalog.json':CATALOG,'source-manifest.json':SOURCE}
    need(len(pins)==518 and pins['review/query.py']==READER,'unconfirmed source roster')
    need(all(Path(name).suffix in ('.cpp','.hpp','.cmake','.inc','.tsv','.json','.txt') or
             name=='review/query.py' for name in pins),'non-source input')
    return dict(sorted(pins.items()))


def pack(path,pins):
    with ZipFile(path,'x',compression=ZIP_DEFLATED) as z:
        for name,expected in pins.items():
            info=ZipInfo('project/'+name)
            info.create_system=3
            info.external_attr=0o100644<<16
            info.compress_type=ZIP_DEFLATED
            h=sha256()
            with (TREE/name).open('rb') as src,z.open(info,'w') as dst:
                while chunk:=src.read(262144):
                    dst.write(chunk)
                    h.update(chunk)
            need(h.hexdigest()==expected,'input changed '+name)


def digest(p):
    with p.open('rb') as f:return file_digest(f,'sha256').hexdigest()


def verify(path,directory,pins):
    tree=directory/'project'
    total=0
    with ZipFile(path) as z:
        need(z.namelist()==['project/'+name for name in pins],'archive name or order')
        for rel,expected in pins.items():
            member=z.getinfo('project/'+rel)
            need(member.file_size==(TREE/rel).stat().st_size and member.external_attr==0o100644<<16,'member size or type')
            dest=tree/rel
            dest.parent.mkdir(parents=True,exist_ok=True)
            with z.open(member) as src,dest.open('xb') as dst:shutil.copyfileobj(src,dst,262144)
            need(digest(dest)==expected,'recovered byte discrepancy '+rel)
            total+=member.file_size
    need(total==280286194 and digest(tree/'review/query.py')==READER,'wrong physical tree')
    # Only the signed, authored inspection program runs, from a new directory
    # with a space in its name. No game executable, module or script is present.
    def inspect(*args):
        return json.loads(subprocess.check_output([sys.executable,'-I','-B','review/query.py',
                          '--sha256',CATALOG,*args],cwd=tree,timeout=15))
    check=inspect('--verify')
    scene=inspect('--scope','EnterOfflineWorld','--frontier','--expand')
    callback=inspect('--name','BigWorld.cancelCallback','--frontier','--expand')
    cold=inspect('--stage','cold')
    need(check['project_files']==518 and not check['runtime_authority'] and not check['observed_gameplay'],'review authority')
    need(scene['references']==22 and len(scene['cases'])==343 and len(scene['frontiers'])==7,'scene coordinates')
    need([r['pc']for r in scene['remaps']]==['0x6e76d6','0x6f1b10'],'lost held table metadata')
    need(len(callback['cases'])==83 and callback['excluded']=={'0x44ff10':'unowned'} and not callback['frontiers'],
         'unowned role changed')
    need(cold['conditional_cold']['frontier'][0]['va']=='0x694f37','cold barrier')
    return dict(archive=ARCHIVE.name,archive_sha256=digest(path),compressed_bytes=path.stat().st_size,
                original_bytes=total,review_catalog=CATALOG,reader=READER,files=check['project_files'],
                byte_exact=True,relocated_cli=True,compiler_inputs=check['compiler_inputs'],
                runtime_authority=False,observed_gameplay=False)


def main():
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--check',action='store_true')
    args=cli.parse_args()
    pins=closure()
    with TemporaryDirectory(dir=ROOT,prefix='Private recovery ')as tmp:
        directory=Path(tmp)
        if args.check:
            path=ARCHIVE
        else:
            need(not os.path.lexists(ARCHIVE),'backup already exists')
            path=directory/ARCHIVE.name
            pack(path,pins)
        result=verify(path,directory,pins)
        if not args.check:path.rename(ARCHIVE)
        print(json.dumps(result,indent=2,sort_keys=True))


if __name__=='__main__':main()
