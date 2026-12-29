"""Read-only W37 publication and linked-image check; never import a generator or run a PE.

Digest arguments are independent review inputs, not values to copy from the candidate.
Only the published W34 -> W35 -> W36 prefix explicitly selected by --baseline exists.
"""
import argparse
import hashlib
import json
import re
import struct
import sys
import types
from dataclasses import dataclass
from pathlib import Path


RUN = {34:'runs/sho-switch-data-913311e', 35:'runs/sho-matrix-product-913311e',
       36:'runs/sho-sync-roots-913311e', 37:'runs/sho-thread-values-913311e'}
INDEX34 = '66d81cd0a00f2823e88df9552811933fd468d2cafb93f09ceb14846007a11ab0'
CAT34 = '0edcb231753d6911aa38c65f05d5da77ad9d7df4e95a661486d955f06ce4f190'
SITES34 = 'cbca3958a93c3f7e96fba2196b7460948bf6c2a884543ce404bb86ebc13538fc'
SWITCH = 'f1f6d020467566f24c6891fee0a1233b23cdc22ac243a2029c091ce1a9ba6390'
PROGRAM = '7a077c0a28426c49264cb9425807ccbc4afee5ad7c718559e3be13a3f2db41de'
EDGES = '5887e86831f1d3100c0e0c1200a5d580ac66c2ae269a1b981a796d467bcf0a07'
A35 = 'cbbb4c95609b5adf8d18a7b32778599f2c133afc9cbc0775682a323e0560acb8'
S35 = '11194156b916eaf8f0354bb54b6360bdbf521338f05b40befb2bbc854782ec51'
CAT35 = '1d8b9ab9043f37119955c572fc0c9b3945f1a01fd31b491d112d6fb8a75bed95'
INDEX35 = 'a960491c06f19f61379589d3527d313f2b2b314f41ae3f58a3390220d2c073e4'
A36 = '72620b3e36768f735c41cbf772163c88fb5866272fe4e7a67da3a9ab5fa182f2'
S36 = 'b938f55a8e543c2971b1b073c5537a696abc7610b454974d62eb0742d5becdca'
CAT36 = '6c9d356ea94d056bbcd25f284c296b4ab91b3187f8d93c7441cd86be40993fec'
INDEX36 = '56a1fa3836a4275a179de95297c1cb134abccd3dd10f1337778c2e5e0c9c9c70'
MATRIX = '93bb839b2213d3b2ea5cffd2855cf3adcb956e2b9d752cb9f6f1e996287b49b9'
TABLE = 'daeeb6a32d3a65d28ba299c2e76e3f83c8243bd318829580f1ca178351bbd21e'
GRAPH = '00225ed855d67930558f17055d2a0a27e92d76c9e1e5ae7a6d939664856ef95e'
SWITCH_PROOF = 'ab262bc11aae240370a330646d0887461c38b3466b105b59a9b19b2382c1f866'
CLIENT = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
GEN = 'tools/lift/whole/generate.py'
PRODUCER = 'tools/lift/whole/thread_calls.py'
APPROVAL = RUN[37]+'/approved.tsv'
MATCHER = '267a94e3236a2e708eb909ded496126582f5ae00a48d94b1ad5e133ffc771377'
HANDLERS = {'thread_value.hpp':'869afee5848cc9e98c8186fa6b652253d9bd3a1a12df515de91edc23c9bfab2c',
            'thread_issuer.hpp':'e6f770e2b2bf0997e537a49cbd661f1a722f6dfa10ab1c1b899109285a925c79'}
HEADERS = {35:'pc owner resume target slot service out_delta left_delta right_delta',
           36:'pc owner resume slot service save cell registration exit close',
           37:'pc owner resume slot service'}
SLOT = {'matrix_product':(0x8a495c,'d3dx9_36.dll!D3DXMatrixMultiply'),
        'semaphore_create':(0x8a40b0,'KERNEL32.dll!CreateSemaphoreA'),
        'mutex_create':(0x8a40fc,'KERNEL32.dll!CreateMutexA'),
        'current_thread':(0x8a4078,'KERNEL32.dll!GetCurrentThread')}
PCS = {35:{0x50cd7f:'matrix_product',0x50cd94:'matrix_product',0x5693a1:'matrix_product'},
       36:{0x89725b:'semaphore_create',0x89728b:'semaphore_create',0x89a356:'mutex_create',0x89a396:'mutex_create'},
       37:{0x626a39:'current_thread'}}
TAIL = {35:['matrix_product','normal_product'],36:['semaphore_create'],37:['current_thread']}


def need(ok, message):
    if not ok:
        raise ValueError('thread link: '+message)


def sha(raw):
    return hashlib.sha256(raw).hexdigest()


def pinned(path, pin):
    need(isinstance(pin,str) and re.fullmatch('[0-9a-f]{64}',pin), 'missing/invalid independent pin: '+str(path))
    data = path.read_bytes()
    need(sha(data) == pin, 'wrong pin: '+str(path))
    return data


def module(path, pin, name):
    # Compile only these fixed, byte-pinned historical static verifiers. No untrusted
    # source lookup or cached bytecode, and no candidate module import.
    data = pinned(path, pin)
    mod = types.ModuleType(name); mod.__file__ = str(path); sys.modules[name] = mod
    exec(compile(data, str(path), 'exec'), mod.__dict__)
    return mod


@dataclass(frozen=True)
class Rule:
    pc: int
    owner: int
    resume: int
    target: int
    slot: int
    service: str

    @property
    def label(self): return SLOT[self.service][1]
    @property
    def width(self): return self.resume-self.pc
    @property
    def reason(self): return 'call-thunk' if self.target else 'import:'+self.label


def rows(raw, stage):
    columns = HEADERS[stage].split()
    lines = raw.decode('ascii').split('\n')
    need(lines[0] == '\t'.join(columns) and lines[-1] == '', 'wrong manifest header/framing')
    result = {}; prev = -1
    for line in lines[1:-1]:
        r = dict(zip(columns,line.split('\t'),strict=True)); name = r.pop('service')
        need(all(re.fullmatch(r'0x(?:0|[1-9a-f][0-9a-f]{0,7})',s) for s in r.values()), 'noncanonical manifest value')
        x = {k:int(s,16) for k,s in r.items()}; pc = x['pc']; target = x.get('target',0)
        need(pc > prev and PCS[stage].get(pc) == name and x['slot'] == SLOT[name][0] and x['owner'] and
             x['resume'] == pc+(5 if stage==35 else 6) and target == (0x696cac if stage==35 else 0) and
             (stage != 37 or x['owner']==0x626a30), f'out-of-scope selection {pc:#x}')
        result[pc] = Rule(pc,x['owner'],x['resume'],target,x['slot'],name); prev = pc
    need(stage==37 or result.keys()==PCS[stage].keys(), 'not the complete named predecessor delta')
    return result


def check_guest(image, rules, gen):
    # This PE and section geometry are pinned, not guessed for arbitrary executables.
    for r in rules.values():
        i = r.pc-0x400000
        if r.target:
            need(image[i:i+5]==b'\xe8'+struct.pack('<i',r.target-r.resume) and
                 image[r.target-0x400000:r.target-0x400000+6]==b'\xff\x25'+struct.pack('<I',r.slot), 'wrong E8/FF25')
        else:
            need(image[i:i+6] == b'\xff\x15'+struct.pack('<I',r.slot), 'wrong FF15/slot')
            unit = (gen/f'bands/{r.pc&~65535:08x}.cpp').read_bytes()
            operands = [['COPY',['unique',388864,4],[['ram',r.slot,4]]],['INT_SUB',['register',16,4],[['register',16,4],['const',4,4]]],
                        ['STORE',None,[['space','ram',0],['register',16,4],['const',r.resume,4]]],['CALLIND',None,[['unique',388864,4]]]]
            body = (f'case {r.pc:#x}:\n// guest {r.pc:#x} size=6 ops=4 kind=stop\nreturn stop({r.pc:#x},"CALL","{r.reason}"); // '
                    + json.dumps(operands,separators=(',',':'))+'\n').encode()
            need(unit.count(body)==1,'wrong stopped typed direct-import record')


def catalog(path, raw, inventory, files=None):
    obj = json.loads(raw)
    need(raw==(json.dumps(obj,sort_keys=True,indent=2)+'\n').encode() and set(obj)=={'inputs','files','space'},'noncanonical catalog')
    if files is not None: need(obj['files']==files,'not the exact projected generated payload')
    inventory(path,obj['files'])
    for name, pin in obj['files'].items():
        with (path/name).open('rb') as f:
            need(hashlib.file_digest(f,'sha256').hexdigest()==pin, 'generated payload drift: '+name)
    return obj


def index(root, stage, pin):
    seal = json.loads(pinned(root/RUN[stage]/'INDEX.json',pin))
    need(seal['input_sha256']==CLIENT and seal['live_clearance'] is False and seal['observed_gameplay'] is False,
         'not an inert sealed publication')
    return seal


def previous(a, root, mx, inventory, image):
    gen = root/RUN[34]/'generated'
    level = next((s for s in (34,35,36) if a.baseline.resolve()==(root/RUN[s]/'generated').resolve()),None)
    need(level is not None, 'only the canonical W34, W35 or W36 generated publication can be a predecessor')
    need(bool(a.w35_index_sha)==(level>=35) and bool(a.w36_index_sha)==bool(a.w36_approved_sha)==(level==36),
         'successor needs exactly its independent INDEX/approval pins, never discovery/latest')
    need(level<35 or a.w35_index_sha==INDEX35, 'wrong W35 INDEX')
    need(level<36 or (a.w36_approved_sha,a.w36_index_sha)==(A36,INDEX36), 'wrong W36 four-site decision or published INDEX')
    idx = index(root,34,INDEX34)
    cat = catalog(gen,pinned(gen/'generated.json',CAT34),inventory)
    need(cat['files']['sites.tsv']==SITES34 and cat['files']['switches.tsv']==SWITCH and cat['files']['program.cpp']==PROGRAM,
         'historical dispatch/switch/sites mismatch')
    names = mx.enum(mx.snapshot(gen.parent,idx,'service.hpp'))
    blocks, starts, edges = mx.dispatch((gen/'program.cpp').read_bytes())
    need(sha(edges)==EDGES, 'ordinary edge record seal')
    chain = [{'stage':34,'index':INDEX34,'catalog':CAT34,'sites':SITES34}]
    for s in range(35,level+1):
        dest = root/RUN[s]/'generated'; tag = a.w35_index_sha if s==35 else a.w36_index_sha
        pub = index(root,s,tag); cap = A35 if s==35 else a.w36_approved_sha
        rules = rows(pinned(dest.parent/'approved.tsv',cap),s)
        check_guest(image,rules,gen)
        exact, _, _, _ = mx.project(gen,cat['files'],rules,blocks,starts,inspect=False)
        receipt = pub['integrity']; next_catalog = receipt['generated/generated.json']
        need(next_catalog=={35:CAT35,36:CAT36}[s], 'not the separately reviewed predecessor catalog')
        nxt = catalog(dest,pinned(dest/'generated.json',next_catalog),inventory,exact)
        new = nxt['inputs']['compiler']; old = cat['inputs']['compiler']
        need(nxt['space']==cat['space'] and nxt['inputs']==cat['inputs']|{'compiler':new} and
             new.get(RUN[s]+'/approved.tsv')==cap and
             all(new.get(k)==v for k,v in old.items() if k.startswith('runs/')) and
             new.get('tools/lift/whole/switch_calls.py')==old['tools/lift/whole/switch_calls.py'], 'predecessor evidence drift')
        need(pub['link']['imports']==idx['link']['imports'] and
             receipt['generated/sites.tsv']==exact['sites.tsv'] and receipt['generated/services.tsv']==exact['services.tsv'] and
             exact['sites.tsv']=={35:S35,36:S36}[s], 'successor index/host/import/ledger mismatch')
        names += TAIL[s]
        need(mx.enum(mx.snapshot(dest.parent,pub,'service.hpp'))==names, 'predecessor renumbered enum')
        chain.append(dict(stage=s,index=tag,catalog=next_catalog,approved=cap,sites=exact['sites.tsv'],pcs=list(map(hex,rules))))
        idx, gen, cat = pub, dest, nxt
    need((a.baseline_sha,a.baseline_catalog_sha)==(chain[-1]['sites'],chain[-1]['catalog']), 'wrong explicit baseline pins')
    return gen,cat,idx,names,blocks,starts,chain


def provenance(cat, files, approval, root, lift, a, rules):
    old = cat['inputs']['compiler']
    if not rules:
        need(not a.generator_sha and not a.producer_sha,'identity publication cannot change producers')
        return cat
    need(a.generator_sha!=old[GEN], 'generator must be an independently reviewed successor')
    need(a.producer_sha==MATCHER,'thread producer differs from the reviewed exact selector')
    pinned(lift/'whole/generate.py',a.generator_sha); pinned(lift/'whole/thread_calls.py',a.producer_sha)
    need(pinned(root/APPROVAL,a.approved_sha)==approval,'compiler approval differs')
    new = old | {GEN:a.generator_sha,PRODUCER:a.producer_sha,APPROVAL:a.approved_sha}
    return cat | {'files':files,'inputs':cat['inputs']|{'compiler':new}}


def source_projection(lift, previous, index, active):
    """Unchanged translation units/headers plus only the reviewed W37 runtime insertion.

    Existing service/source changes from W35/W36 belong to the independently sealed
    selected predecessor. Never compare its matrix or dormant issuance code to W34.
    """
    norm=lambda p:p.read_bytes().replace(b'\r\n',b'\n')
    keys=index['source_snapshot']; changed={'whole/'+k for k in ('service.cpp','service.hpp','program.hpp','main.cpp','mutex_guest.hpp')}
    def prior(rel):
        key='tools/lift/'+rel
        return pinned(previous/'source'/key,keys[key]).replace(b'\r\n',b'\n')
    # A new nearer header (including an extensionless standard header name) can
    # shadow an unchanged include without touching its recorded source digest.
    suffixes=('', '.hpp','.cpp','.h','.hh','.hxx','.inc','.inl','.tpp','.ipp')
    allowed={k[len('tools/lift/'):] for k in keys if k.startswith('tools/lift/') and Path(k).suffix in suffixes}
    if active:allowed.update('whole/'+name for name in HANDLERS)
    found=set()
    for p in lift.rglob('*'):
        need(not p.is_symlink() and not p.is_junction(),'redirected lift input: '+str(p))
        if p.is_file() and p.suffix in suffixes:found.add(p.relative_to(lift).as_posix())
    need(found==allowed,'unsealed or missing C++ header/source')
    for key in ('whole/host_imports.json','whole/services.tsv'):
        need(norm(lift/key)==prior(key), 'widened import policy: '+key)
    for key in keys:
        if key.startswith('tools/lift/') and Path(key).suffix in suffixes:
            rel=key[len('tools/lift/'):]; need('..' not in rel.split('/'),'invalid source inventory')
            if active and rel in changed:continue
            need(norm(lift/rel)==prior(rel), 'unexpected active runtime change: '+rel)
    if not active:return
    for file,pin in HANDLERS.items():need(sha(norm(lift/'whole'/file))==pin,'unreviewed current-thread handler: '+file)
    def remove(data,pattern):
        result,n=re.subn(pattern,b'',data,flags=re.M); need(n==1,'missing/repeated reviewed runtime insertion: '+repr(pattern[:55]));return result
    def lines(data):return [s.strip() for s in data.splitlines() if s.strip()]
    def unchanged(rel,data):need(lines(data)==lines(prior('whole/'+rel)), 'runtime diff exceeds W37: '+rel)
    def include(s):return rb'^[ \t]*#include "'+re.escape(s)+rb'"[ \t]*\n'
    main=norm(lift/'whole/main.cpp')
    added=rb'^[ \t]*machine\.thread_ref\.emplace\(machine\.ram\);[ \t]*\n'
    need(main.index(b'machine.mutexes.emplace(machine.ram);')<main.index(b'machine.thread_ref.emplace(machine.ram);')<main.index(b'for (;;) next = dispatch('), 'issuer bootstrap outside admitted placement')
    unchanged('main.cpp',remove(main,added))
    program=norm(lift/'whole/program.hpp'); pos=program.index(b'std::optional<thread_value::Issuer> thread_ref')
    need(program.index(b'struct Client : Machine {')<pos<program.index(b'void forget_external_fp()') and
         program.index(b'#include "thread_issuer.hpp"')<program.index(b'namespace whole {'), 'issuer not in active Client')
    unchanged('program.hpp',remove(remove(program,include(b'thread_issuer.hpp')),rb'^\s*std::optional<thread_value::Issuer> thread_ref(?:\{\})?;[ \t]*\n'))
    h=norm(lift/'whole/service.hpp'); old=prior('whole/service.hpp'); pattern=rb'enum class Service\s*\{[\w,\s]+\};'
    enum=re.findall(pattern,old); need(len(enum)==1,'predecessor service enum'); h,count=re.subn(pattern,enum[0],h)
    need(count==1,'ambiguous active enum');unchanged('service.hpp',h)
    src=remove(norm(lift/'whole/service.cpp'),include(b'thread_value.hpp'))
    sig,body=src.split(b'void local_call_body(',1)
    old_sig,old_body=prior('whole/service.cpp').split(b'void local_call_body(',1)
    # A grouped zero-argument case may move only its return to the new last label.
    label=rb'case Service::current_thread:'
    need(len(re.findall(label,sig))==1,'nonunique signature insertion')
    variants=(re.sub(label+rb'\s*return\s*\{\s*0\s*,\s*false\s*,\s*true\s*\};',b'',sig),re.sub(label,b'',sig))
    def group(s):return re.sub(rb':\s*return \{',b': return {',b'\n'.join(lines(s)))
    need(any(group(x)==group(old_sig) for x in variants),'changed signature/unknown fallback')
    body=remove(body,rb'^[ \t]*case Service::current_thread:\s*current_thread\(m,\s*frame\);\s*break;[ \t]*\n')
    need(lines(body)==lines(old_body),'changed prior service gateway, handler or sample path')
    guest=norm(lift/'whole/mutex_guest.hpp'); guest=remove(guest,rb'^namespace whole::thread_value \{ class Issuer; \}\n')
    guest=remove(guest,rb'^    friend class thread_value::Issuer; // shares the single established thread ID, never a handle lookup\n'
                      rb'    \[\[nodiscard\]\] bool accepts_thread\(const Ram& ram, u32 id\) const noexcept \{\n'
                      rb'        return ready\(ram\) && id && \(!thread_ \|\| thread_ == id\);\n    \}\n')
    unchanged('mutex_guest.hpp',guest)


def run(a):
    root = a.root.resolve(); lift = (root/'tools/lift').resolve()
    need(not a.lift or a.lift.resolve()==lift, 'wrong active lift root')
    need(bool(a.build)==bool(a.lift) and (not a.build or a.post), '--build and --lift together require --post')
    need(a.post or not (a.generator_sha or a.producer_sha), 'unexpected producer pins in preflight')
    ver = root/RUN[34]/'verifiers/tools/lift/whole'
    mx = module(root/'runs/sho-matrix-data-913311e/output/MatrixBinding/tools/lift/whole/check_matrix_binding.py',MATRIX,'_w37_matrix')
    sw = module(ver/'switch_link.py',SWITCH_PROOF,'_w37_switch')
    image = pinned(root/'Storm Hawks Sky Race/dev/game/sho.exe',CLIENT)
    need(image[0x226a30:0x226a46]==bytes.fromhex('83ec28535556576a01ff1578408a0050ff157c408a00'), 'wrong original current-thread collar')
    gen,cat,idx,names,blocks,starts,chain = previous(a,root,mx,sw.inventory,image)
    raw = pinned(a.approved,a.approved_sha); rules = rows(raw,37)
    check_guest(image,rules,gen)
    files, before, after, held = mx.project(gen,cat['files'],rules,blocks,starts,inspect=False)
    need(0x6269e1 in held and 0x626a40 in held and all(x in held for x in (0x74f4b6,0x74f581,0x74f640,0x74f781,0x74f88e)), 'mandatory stops')
    remaining = {k:v for k,v in held.items() if k not in rules}
    report = dict(mode='preflight',chain=chain,approved_sha=a.approved_sha,approved=list(map(hex,rules)),
                  services_before=len(before),services_after=len(after),stops_after=len(remaining),
                  projected={k:v for k,v in files.items() if v!=cat['files'][k]},switches_sha=SWITCH,ordinary_edges_sha=EDGES)
    if a.baseline_physical or a.build:
        sys.path.insert(0,str(Path(__file__).resolve().parent))
        import thread_physical as phys
        tab = module(ver/'table_link.py',TABLE,'_w37_table')
        graph = module(ver/'check_local_services.py',GRAPH,'_w37_graph')
    if a.baseline_physical:
        need(not a.post, 'historical control must be separate from an actual post')
        directory=gen.parent/'build'
        sealed=phys.physical(mx,tab,graph,root,gen,lift,directory,idx,blocks,starts,before,held,names,False)
        need(sealed['host_sha']==idx['link']['sha256'] and sealed['map_sha']==idx['integrity']['build/skyrace-offline.map'],
             'not the sealed historical build/map')
        report['baseline_linked']=sealed
    if not a.post: return report
    want = provenance(cat,files,raw,root,lift,a,rules)
    post = a.post.resolve(); post_raw = (post/'generated.json').read_bytes()
    need(post_raw==(json.dumps(want,sort_keys=True,indent=2)+'\n').encode(), 'post catalog/producer provenance differs')
    catalog(post,post_raw,sw.inventory,files)
    final = names+(TAIL[37] if rules else [])
    need(mx.enum((lift/'whole/service.hpp').read_bytes())==final, 'wrong live enum; no counter service is permitted')
    source_projection(lift,gen.parent,idx,bool(rules))
    report.update(mode='generated-only',post_catalog=sha(post_raw),generator_sha=a.generator_sha,producer_sha=a.producer_sha)
    if a.build:
        report['linked'] = phys.physical(mx,tab,graph,root,post,lift,a.build.resolve(),idx,blocks,starts,after,remaining,final,bool(rules))
        report['mode'] = 'physical'
    return report


def main():
    p = argparse.ArgumentParser(description=__doc__,allow_abbrev=False)
    p.add_argument('--baseline-physical',action='store_true',help='also read the immutable predecessor PE, never a post attestation')
    for name in ('root','baseline','approved','post','lift','build'):
        p.add_argument('--'+name,type=Path,required=name in ('root','baseline','approved'))
    for name in ('baseline-sha','baseline-catalog-sha','approved-sha','generator-sha','producer-sha',
                 'w35-index-sha','w36-index-sha','w36-approved-sha'):
        p.add_argument('--'+name,required=name in ('baseline-sha','baseline-catalog-sha','approved-sha'))
    try:
        print(json.dumps(run(p.parse_args()),indent=2,sort_keys=True))
    except (KeyError,IndexError,OSError,ValueError,TypeError,struct.error,OverflowError) as exc:
        p.exit(1,f'refused: {exc}\n')


if __name__=='__main__': main()
