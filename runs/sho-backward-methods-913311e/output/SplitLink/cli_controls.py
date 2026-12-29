"""Run only the trusted static Python checker. Scratch approval text is invented or corrupted metadata."""
import argparse
import hashlib
import json
from pathlib import Path
import subprocess
import sys
import tempfile


def main():
    p=argparse.ArgumentParser();p.add_argument('--root',required=True,type=Path);p.add_argument('--scratch',required=True,type=Path);a=p.parse_args();d=Path(__file__).resolve().parent;sys.path.insert(0,str(d));import check as c
    def pre(path,digest):return [sys.executable,'-I','-B',str(d/'check.py'),'--root',str(a.root),'--baseline',str(a.root/'runs'/c.OLD/'generated'),'--baseline-sha',c.SITES,'--baseline-catalog-sha',c.CAT,'--baseline-index-sha',c.INDEX,'--approved',str(path),'--approved-sha',digest]
    result={}
    def denied(name,cmd,why):
        r=subprocess.run(cmd,stdout=subprocess.PIPE,stderr=subprocess.PIPE,timeout=20,check=False);text=r.stderr.decode('utf-8','replace');
        if not r.returncode or r.stdout or why not in text:raise ValueError(name+': unexpected CLI outcome: '+text[-200:])
        result[name]={'status':r.returncode,'refusal':why}
    row=(d/'proposed.tsv').read_bytes().splitlines(keepends=True)[1];saved=json.loads((d/'baseline.json').read_bytes());
    with tempfile.TemporaryDirectory(dir=a.scratch) as temp:
        m=Path(temp)/'authority.tsv';held=(saved['candidate_rows']['0x43d430']+'\n').encode();
        for name,data,why in [('whole-held-interior',c.HEADER+held,'unauthorized or held approval row'),('external-alias-entry',c.HEADER+row.replace(b'0x41fe40',b'0x41fd70',1),'unauthorized or held approval row'),('bridged-gap',c.HEADER+row.replace(b'0041fda6;0041fdb0-',b''),'unauthorized or held approval row'),('duplicated-authority',c.HEADER+row+row,'approval duplicate/order'),('CRLF-authority',(c.HEADER+row).replace(b'\n',b'\r\n'),'bad approval header/encoding')]:
            m.write_bytes(data);denied(name,pre(m,c.sha(data)),why)
        m.write_bytes(c.HEADER);cmd=pre(m,c.sha(c.HEADER));denied('wrong-authority-pin',pre(m,'0'*64),'digest mismatch');wrong=cmd[:];wrong[wrong.index('--baseline-sha')+1]='0'*64;denied('wrong-baseline-pin',wrong,'unsigned W38 control')
        denied('post-without-physical-owners',cmd+['--post',str(a.root/'runs'/c.NEW/'generated')],'post requires --owners --owners-sha --build');denied('orphan-generator-pin',cmd+['--generator-sha','0'*64],'generator pin requires post')
    print(json.dumps(result,indent=2))


if __name__=='__main__':main()
