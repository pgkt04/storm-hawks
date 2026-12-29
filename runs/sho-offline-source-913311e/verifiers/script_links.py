"""Join candidate *filenames* to signed script metadata. Never parse or run script text."""
import argparse
from collections import defaultdict
import csv
import hashlib
import io
import json
from pathlib import Path
import sys

sys.path.insert(0,str(Path('tools/lift/whole').resolve()))
from query_source import Project,checked,need,rows


ROOT=Path(__file__).resolve().parents[1]
REVIEW='382afc76b53d38a94123154d26bb0b9f456c97423236d80ae2dd58f3963ceca5'
SCRIPTS='b6fe9497e97930e354e22c58c2ed07ca97c44d7220664c978fd873f260c8d325'


def project():
    kit=Project(ROOT/'project',REVIEW)
    directory=ROOT/'script-candidates'
    script_index=json.loads(checked(directory,'catalog.json',SCRIPTS))
    need(script_index['compiler_status']=='NOT_TESTED' and script_index['runtime_authority'] is False,'not inert candidates')
    members=script_index['files']
    for path,record in members.items():
        checked(directory,path,record['sha256'])
    exports=defaultdict(list)
    for item in rows(kit.read('labels.tsv')):
        if item['source']=='exports':
            exports[item['line']].append(item)
    out=io.StringIO()
    dest=csv.writer(out,delimiter='\t',lineterminator='\n')
    dest.writerow('use_row candidate qualified_scope original_line original_record original_member_offset original_call_offset spelling export_row role target mapping source case_line'.split())
    files=set();roles=set();lines=set();targets=set();missing=[]
    source=rows(kit.read('uses.tsv'))
    references=rows(kit.read('refs.tsv'))
    n=0
    for ordinal,(use,ref) in enumerate(zip(source,references,strict=True),2):
        name=use['script'].removesuffix('.pyc')+'.py.txt'
        need(use['script'].endswith('.pyc') and name in members and ref['source_line']==str(ordinal),'unbound source reference')
        files.add(name)
        export=ref['export_line']
        prefix=[ordinal,'script-candidates/'+name,use['qualified_scope'],use['line'],use['record_file_offset'],
                use['member_offset'],use['call_offset'],use['spelling'],export]
        if not export:
            dest.writerow([*prefix,'','','unresolved','',''])
            missing.append(ordinal);n+=1
            continue
        need(export in exports,'missing export record')
        lines.add(export)
        for match in exports[export]:
            target=match['target']
            need((match['scope'],match['name'])==(use['module'],use['member']),'different export name')
            record=kit.locators[target]
            status=record['status']
            need(status in ('entry','unowned','data'),'unexpected candidate domain')
            need((status=='data')==(match['role']=='type'),'type and code roles differ')
            line=record['active']
            path=''
            if status!='data':
                path=f"generated/bands/{int(target,16)&~65535:08x}.cpp"
                need(kit.code(path)[int(line)-1]=='case '+target+':','physical case mismatch')
                path='project/'+path
            else:
                need(not line,'type has a code line')
            roles.add((export,match['role'],target))
            targets.add(target)
            dest.writerow([*prefix,match['role'],target,status,path,line]);n+=1
    need((ordinal-1,len(files),len(lines),len(roles),len(targets),missing)==(426,57,67,91,91,[45]),'unexpected reference join')
    return out.getvalue().encode('utf8'),dict(references=ordinal-1,script_files=len(files),exports=len(lines),
        role_targets=len(roles),unresolved_use_rows=missing,rows=n,compiler_status='NOT_TESTED',runtime_authority=False)


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--write',action='store_true')
    options=parser.parse_args()
    data,report=project();dest=ROOT/'script-links.tsv'
    if options.write:
        with dest.open('xb') as f:f.write(data)
    need(dest.read_bytes()==data,'stale script-to-source projection')
    print(json.dumps(dict(report,sha256=hashlib.sha256(data).hexdigest()),sort_keys=True,indent=2))
