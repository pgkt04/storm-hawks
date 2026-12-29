"""Read-only W25 → separately pinned successor: inserted kernel symbols, changed cases and prior service rules."""
from collections import Counter,defaultdict
import re
from numeric_gate_records import need,pinned,object_json

RELEASE_SITES='f7714bc3bcf2873f2e0d470e272f176b3cc2ee4e52710f2da5bdd0b21f6e9e04'
TRANS_SITES='f8672ad92e2534bece855ca34156a01cedcdfa834fb5e3020db3fe76c448be93'
RELEASE_MANIFEST='8d773db8b6b820ed370499874f21198b3769116254d7bb235dd88d9ff059ff25'
RELEASE={0x4294a3,0x4cbf33,0x50bac3,0x50bda3,0x5fab13,0x61d1c3,0x828263}
TRANS={b'FSIN':29,b'FCOS':23,b'FPTAN':2,b'FPATAN':65,b'FYL2X':19,b'FSCALE':7,b'F2XM1':7}
TOKEN=rb'op_[A-Za-z0-9_]+_[0-9a-f]{16}'
DECL=re.compile(rb'^void ('+TOKEN+rb')\(Client& m,u32 pc(?:,Word p[0-9]+)*\);\n',re.M)
DEF=re.compile(rb'^void ('+TOKEN+rb')\(Client& m,u32 pc(?:,Word p[0-9]+)*\) \{\n.*?^\}\n',re.M|re.S)


def symbols(before,after,forms):
    a=before.splitlines(keepends=True);b=after.splitlines(keepends=True);new=set(b)-set(a)
    need(len(set(b))==len(b) and [line for line in b if line not in new]==a,'old block/kernel symbol loss, alias or reorder')
    for line in new:
        need(re.fullmatch(TOKEN+rb'\n',line) and line.rsplit(b'_',1)[0][3:] in forms,'unexpected new linked symbol')
    need([l for l in b if l.startswith(b'op_')]==sorted(l for l in b if l.startswith(b'op_')),'operation symbol order')
    return {x[:-1] for x in new}


def remove_new(source,pattern,authorized):
    found=set();parts=[];end=0
    for m in pattern.finditer(source):
        if m[1] not in authorized:continue
        need(m[1] not in found,'duplicate inserted declaration/definition');found.add(m[1]);parts.append(source[end:m.start()]);end=m.end()
    parts.append(source[end:]);return b''.join(parts),found


def changed_band(old,new,rows,services,symbol_set):
    chunks=[];pos=0;calls=set()
    for pc,(a,b) in sorted(rows.items()):
        address,n,k,owner,form,_,_,why=a.rstrip(b'\n').split(b'\t');kind=b.split(b'\t')[5]
        prefix=b'case '+address+b':\n// guest '+address+b' size='+n+b' ops='+k+b' kind='
        loc=old.index(prefix,pos);at=loc+len(prefix);need(old.startswith(b'stop\nreturn stop('+address+b',"'+form+b'","'+why+b'"); // ',at),'original changed case not stopped')
        end=old.index(b'\n',old.index(b'\n',at)+1)+1
        if kind==b'native':
            j=new.index(prefix)+len(prefix);m=re.match(rb'native\n('+TOKEN+rb')\(m,'+address+rb'(?:,0x[0-9a-f]+u)*\);\n',new[j:j+512])
            need(m and m[1] in symbol_set and m[1].rsplit(b'_',1)[0][3:]==form,'unbound native case');calls.add(m[1]);stmt=m[0]
        else:
            svc=services[pc].split(b'\t')[1];stmt=b'service\nlocal_call(m,'+address+b',Service::'+svc+b');\n'
        resume=hex(pc+int(n)).encode()
        if old.startswith(b'default: return stop(pc,"dispatch","unaligned instruction");\n',end):stmt+=b'return {'+(owner or b'0x0')+b','+resume+b'};\n'
        else:need(old.startswith(b'case '+resume+b':\n',end),'missing successor resume')
        chunks.extend((old[pos:at],stmt));pos=end
    chunks.append(old[pos:]);old_decl={m[1] for m in DECL.finditer(old)};expected=b''.join(chunks);actual,added=remove_new(new,DECL,calls-old_decl)
    need(actual==expected and added==calls-old_decl,'extra successor band declarations, source edits or missing case changes');return calls


def verify(repo,old_dir,new_dir,old_cat,cat,changes,services,old_rules,rules,im,imports):
    oldf=old_cat['files'];files=cat['files'];need(oldf.keys()==files.keys() and old_cat['space']==cat['space'],'successor generated file inventory drift')
    def old(k):return pinned(old_dir/k,oldf[k])
    def new(k):return pinned(new_dir/k,files[k])
    kinds=Counter();forms=Counter();services_added=set();areas=defaultdict(dict);delta_stops=Counter();owners=Counter()
    for pc,(a,b) in changes.items():
        _,n,_,owner,form,kind,target,why=b.rstrip(b'\n').split(b'\t');kinds[kind]+=1;delta_stops[a.rstrip(b'\n').split(b'\t')[-1].decode()]+=1;owners[int(owner,16) if owner else 0]+=1
        if kind==b'native':forms[form]+=1
        elif kind==b'service':
            services_added.add(pc);t=int(target,16) if target else 0
            code=im.at(pc,int(n));sym=services[pc].split(b'\t')[2].strip().decode('ascii')
            if t:
                need(n==b'5' and code[0]==232 and pc+5+int.from_bytes(code[1:],'little',signed=True)==t and im.at(t,2)==b'\xff\x25','successor thunk identity');slot=im.words(t+2,1)[0]
            else:
                need(n==b'6' and code[:2]==b'\xff\x15','successor direct binding');slot=int.from_bytes(code[2:],'little')
            need(imports.get(slot)==sym,'wrong successor import label')
        else:raise ValueError('unexpected successor role')
        areas[f'bands/{pc & ~65535:08x}.cpp'][pc]=(a,b)
    os=old('link_symbols.txt');ns=new('link_symbols.txt');added=symbols(os,ns,forms);all_symbols=set(ns.splitlines());defined=set();used=set()
    for path in sorted(files):
        if path.startswith('bands/') and path in areas:
            used.update(changed_band(old(path),new(path),areas[path],services,all_symbols))
        elif path.startswith('operations/') and oldf[path]!=files[path]:
            stripped,found=remove_new(new(path),DEF,added);need(stripped==old(path) and not found&defined,'old operation kernel / preamble altered');defined.update(found)
        elif path not in ('functions.tsv','program.cpp','program.json','services.tsv','sites.tsv','link_symbols.txt'):
            need(files[path]==oldf[path],'unrelated successor file changed: '+path);new(path)
    need(defined==added and added<=used,'orphan or absent inserted kernel')
    sig=files['sites.tsv']
    if sig in (RELEASE_SITES,TRANS_SITES):
        need(services_added==RELEASE==rules.keys()-old_rules.keys() and all(rules[a]==(0,'release_new') for a in RELEASE),'W27 exact rule set')
        rel=pinned(repo/'runs/sho-release-sites-913311e/approved.tsv',RELEASE_MANIFEST);proof={int(v.split(b'\t')[0],16):v.split(b'\t') for v in rel.splitlines()[1:]}
        need(proof.keys()==RELEASE and cat['inputs']['compiler'].get('runs/sho-release-sites-913311e/approved.tsv')==RELEASE_MANIFEST,'W27 approval provenance')
        for pc in RELEASE:
            f=proof[pc];fields=changes[pc][0].rstrip(b'\n').split(b'\t');need(fields[3]==f[1] and fields[6]==f[3]==b'0x694fc6' and f[4:6]==[b'0x8a46a0',b'release_new'] and int(f[2],16)==pc+5,'W27 source tuple drift')
        want=TRANS if sig==TRANS_SITES else {}
        need(forms==want and len(added)==len(want),'W28 exact operation-family census')
    op=object_json(old('program.json'));p=object_json(new('program.json'));op['instruction_bodies']+=len(added)
    for k,count in kinds.items():op['kinds'][k.decode()]+=count;op['kinds']['stop']-=count
    op['local_effects']+=len(services_added)
    for reason,n in delta_stops.items():
        op['stops'][reason]-=n
        if not op['stops'][reason]:del op['stops'][reason]
    fh=old('functions.tsv');op['functions_with_stops']-=sum(1 for line in fh.splitlines()[1:] if (o:=int(line.partition(b'\t')[0],16)) in owners and int(line.rpartition(b'\t')[2])==owners[o]);need(op==p,'successor summary/count drift')
    return {'release_or_other_authority':[hex(x) for x in sorted(services_added)],'arithmetic':{k.decode():n for k,n in forms.items()},'new_kernels':[s.decode() for s in sorted(added)],'new_storage_rules':len(rules)-len(old_rules),'old_symbols_retained':len(os.splitlines()),'old_kernel_bodies_retained':len(os.splitlines())-45790}
