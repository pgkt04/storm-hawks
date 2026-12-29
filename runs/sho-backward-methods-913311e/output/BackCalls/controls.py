"""Run the trusted negative-only verifier; never launch a candidate or game artifact."""
import argparse
import hashlib
import json
from pathlib import Path
import subprocess
import sys

D = Path(__file__).resolve().parent
VER = D/'contacts.py'
S = '8e4cfc03c6d25f34b5fcc7530146054675343012217a47235569ab65b0ec5f26'
C = '6e0b47dde902b155f39f14c3f5841e185eccb7601e9f9b8733a68137aee45f64'
I = '808177c37fa3fc4c562de60679ae9c38e6076582e05b9a27d458bd00b13b40c5'
H = '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226'
FIXTURES = {
    'proposed':'f5a6ae7950cdb01c6dddd107125af74c2fdffaeabaf6727af30a4a1158a5d589',
    'subset':'b4142afccc9a7c54ec315abf4ea63611e87430ce999cee437914cac48098c4a1',
    'held-control':'0fcb09d9e4391f1089fb7ca1eb1fc44c3bc9010a53339459607cb3b8d816cfd4',
    'empty':'050faa6412d5ed7b9978a64aef6a9aaa7f99b09903ff377addc6a7779ed309f2'
}


def run(args,code):
    p=subprocess.run([sys.executable,'-I','-B',str(VER),*map(str,args)],capture_output=True,timeout=120)
    if p.returncode!=code:raise SystemExit(f'expected {code}, got {p.returncode}: {p.stderr.decode()}')
    if code and (p.stdout or not p.stderr.startswith(b'refused: ')):raise SystemExit('invalid refusal')
    return p.stdout if not code else p.stderr.decode().strip()


def main():
    ap=argparse.ArgumentParser(description=__doc__);ap.add_argument('--root',required=True,type=Path);ap.add_argument('--record',action='store_true',help='retain positive evidence only next to this verifier');a=ap.parse_args();base=a.root/'runs/sho-string-sentinels-913311e/generated';owners=a.root/'runs/sho-script-owners-913311e/export/functions.tsv'
    prefix=['--root',a.root,'--baseline',base,'--baseline-sha',S,'--baseline-catalog-sha',C,'--baseline-index-sha',I];post=['--post',base,'--owners',owners,'--owners-sha',H]
    def approve(which):return ['--approved',D/(which+'.tsv'),'--approved-sha',FIXTURES[which]]
    expected={'proposed':('b32c859c59916e5f642e55587b90a016b1d2eb92be93938f87d20bb60d53394d',18,796358),'subset':('cabd3a09a8d4108503ae77abe650c5ca51ade0c6cdc55351502e61714e2e5da3',3,796261),'empty':(S,0,796243)}
    output={'synthetic':json.loads(run(['--synthetic'],0)),'positive':{},'negative':{}}
    for name,(h,n,r) in expected.items():
        data=run(prefix+approve(name)+(post if name=='empty' else []),0);summary=json.loads(data);found=summary['selected_projection'];
        if (found['site_sha256'],len(found['new_ordinary_calls']),found['returnable_labels'])!=(h,n,r):raise SystemExit('wrong '+name+' projection')
        if name=='empty' and (summary['post']['checked_edges']!=61385 or summary['post']['owners_sha256']!=H):raise SystemExit('empty post mismatch')
        output['positive'][name]={'receipt_sha256':hashlib.sha256(data).hexdigest(),'projection':h,'ordinary_edges_added':n,'returnable_labels':r}
        if a.record:
            dest=D/(('pre' if name=='proposed' else name)+'.json')
            if not dest.exists() or dest.read_bytes()!=data:dest.write_bytes(data)
    # A hash conforming to the input file is not an approval of a held row.
    for name,args in {'different-baseline':prefix[:5]+[C]+prefix[6:]+approve('empty'), 'unbound-manifest':prefix+approve('empty')[:-1]+[I], 'canonical-held-row':prefix+approve('held-control'),'unchanged-nonempty-post':prefix+approve('proposed')+post}.items():
        output['negative'][name]=run(args,2)
    print(json.dumps(output,sort_keys=True,indent=2))

if __name__=='__main__':main()
