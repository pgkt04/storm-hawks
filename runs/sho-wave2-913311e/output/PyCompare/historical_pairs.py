"""Local, read-only controls: compare known archived .pyc blobs to pinned .pyc blobs.
No source compilation. No game modules are imported. Stdout: JSON; exit 1 on control conflict.
"""
import argparse
from collections import Counter
import hashlib
import json
import os
from pathlib import Path
import re
import subprocess
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))  # trusted tool sibling only
import pyc_compare as cmp


MANIFEST_SHA = 'd69b5cad8637da96ae9383ff52f8a2948bfd1a2bb33f57fe6fe250d85eb471cb'
REV = '913311e027f30ba27b887cb5a66569b8ffe7329d'
# First archived vs pinned: known controls, not guesses from SHA inequality.
FIRST_EXPECT = {
  'entities/client/Account':'IDENTICAL',
  'entities/client/Bitcasters/CharacterModel':'SEMANTIC_DIFFERENCE',
  'entities/client/BWPersonality':'SEMANTIC_DIFFERENCE',
  'entities/client/Bitcasters/OfflineSave':'SEMANTIC_DIFFERENCE',
  'entities/client/Bitcasters/mode/Loading':'METADATA_ONLY',
  'entities/client/Bitcasters/mode/RaceMode':'METADATA_ONLY',
  'entities/client/Vendor':'METADATA_ONLY',
  'entities/common/items':'METADATA_ONLY',
}


def run(repo, manifest):
    raw = manifest.read_bytes()
    if cmp.digest(raw) != MANIFEST_SHA: raise cmp.Invalid('W0 manifest hash mismatch')
    source = json.loads(raw)
    if source['revision'] != REV: raise cmp.Invalid('revision mismatch')
    mods = {m['module']:m for m in source['modules'] if m['module'] in FIRST_EXPECT}
    if mods.keys() != FIRST_EXPECT.keys(): raise cmp.Invalid('incomplete control selection')
    env = {**os.environ, 'GIT_NO_REPLACE_OBJECTS':'1','GIT_NO_LAZY_FETCH':'1','GIT_OPTIONAL_LOCKS':'0',
           'GIT_ALLOW_PROTOCOL':'', 'GIT_TERMINAL_PROMPT':'0'}
    def get(oid):
        if not re.fullmatch('[0-9a-f]{40}', oid): raise cmp.Invalid('not a local blob identifier')
        raw = subprocess.run(['git','--no-optional-locks','-C',str(repo),'cat-file','blob',oid],
                             stdout=subprocess.PIPE, check=True, timeout=10, env=env).stdout
        if hashlib.sha1(b'blob '+str(len(raw)).encode()+b'\0'+raw).hexdigest() != oid:
            raise cmp.Invalid('local Git blob identity mismatch')
        return raw
    comparisons = []
    failures = []
    for name, expected in FIRST_EXPECT.items():
        m = mods[name]; current = get(m['git_blob'])
        if cmp.digest(current) != m['sha256']: raise cmp.Invalid('pinned SHA-256 mismatch')
        seen = set()
        for index,v in enumerate(m['pyc_history']):
            oid = v['blob']
            if oid in seen: continue
            seen.add(oid)
            old = current if oid == m['git_blob'] else get(oid)
            result = cmp.compare_bytes(old,current,2)
            target = 'IDENTICAL' if oid == m['git_blob'] else expected if index == 0 else None
            if target and result['verdict'] != target:
                failures.append([name,oid,target,result['verdict']])
            comparisons.append({'module':name,'old_first_commit':v['commit'],'left_blob':oid,
                                'right_blob':m['git_blob'],'first_pair':index==0,'expected_verdict':target,
                                'w0_projection_equal':v['same_normalized_code_as_current'], **result})
        if m['git_blob'] not in seen: raise cmp.Invalid('history lacks current control')
    return {'schema':'py25-history/1','revision':REV,'manifest_sha256':MANIFEST_SHA,
            'control_failures':failures,'modules':len(mods),'count':len(comparisons),
            'verdicts':dict(Counter(row['verdict'] for row in comparisons)), 'pairs':comparisons}


def main():
    ap=argparse.ArgumentParser(description=__doc__); ap.add_argument('--repo',required=True,type=Path)
    ap.add_argument('--manifest',required=True,type=Path); a=ap.parse_args()
    try: out=run(a.repo,a.manifest)
    except (OSError,subprocess.SubprocessError,cmp.Invalid) as exc:
        print(json.dumps({'error':str(exc)})); return 2
    print(json.dumps(out,indent=2)); return int(bool(out['control_failures']))


if __name__=='__main__': sys.exit(main())
