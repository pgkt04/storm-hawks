"""Synthetic controls only: byte buffers, label inventories and inert source text."""
import json
from pathlib import Path
import struct
import sys
import tempfile

# -I excludes the running script's directory; only import the verifier beside this script.
here=Path(__file__).resolve().parent
sys.path.insert(0,str(here))
import verify as v

refused=[]
def reject(name, fn, *args):
    try:
        fn(*args)
    except ValueError:
        refused.append(name)
    else:
        raise AssertionError('accepted '+name)

def check_labels():
    spans=[(16,20),(24,25)]
    original={16:[16,1,'A',[]],17:[17,3,'B',[]],24:[24,1,'C',[]]}
    active={a:dict(owner='0x10',size=str(n),mnemonic=m,ops='0') for a,(_,n,m,_) in original.items()}
    starts=v.owner_tile(spans,original,active,16)
    v.ensure_labels([24,16,24],17,starts)
    reject('interior table word',v.ensure_labels,[18],17,starts)
    reject('gap default',v.ensure_labels,[24,16],20,starts)
    reject('foreign-owner exact label',v.owner_tile,spans,original,{**active,17:{**active[17],'owner':'0xf'}},16)
    reject('missing original label',v.owner_tile,spans,{a:r for a,r in original.items() if a!=17},active,16)
    reject('overlapping original start',v.owner_tile,spans,{**original,18:[18,2,'X',[]]},active,16)
    reject('extra active owner start',v.owner_tile,spans,original,{**active,21:active[24]},16)

def check_span():
    words=[24,16,24]; opaque=b'\x02\x00\x01'; segment=struct.pack('<3I',*words)+opaque+b'\x99'; stream=b'abc'+segment
    image=b'-'*12+segment+b'!'; gap=[(0x100,0x110,3)]; geom=(0x100,12,16)
    def examine(g=gap,s=stream,i=image,section=geom,mapped=(),listed=()):
        return v.literal_span(0x100,0x10c,2,g,s,i,section,mapped,listed)
    ws,bs,_=examine(); assert ws==words and bs==opaque
    reject('ambiguous gap',examine,gap+gap)
    reject('one byte outside gap',examine,[(0x100,0x10e,3)])
    reject('PE padding is not virtual text',examine,gap,stream,image,(0x100,12,15))
    reject('different restored padding in same gap',examine,gap,stream,image[:27]+b'z'+image[28:])
    reject('mapped last selector byte',examine,gap,stream,image,geom,[(0x10e,0x110)])
    reject('overlapping instruction interior',examine,gap,stream,image,geom,(),[(0xff,0x101)])
    reject('partial dword table',v.literal_span,0x100,0x10b,2,gap,stream,image,geom,[],[])
    header=b'start\tend_exclusive\tbytes\tsha256\n'; line=b'0x100\t0x110\t16\t'+v.digest(segment).encode()+b'\n'
    assert v.read_gap_stream(header+line,segment)==[(0x100,0x110,0)]
    reject('misordered gap stream',v.read_gap_stream,header+line,segment[::-1]);reject('unrecorded stream tail',v.read_gap_stream,header+line,segment+b'0')

def check_sources():
    meta=dict(image_sha256=v.IMG,page_size=4096,pages=1,sections=[dict(name='.data',va='0x3000',virtual_size=13,rights='read_write')]); entry='    {0x3000, Rights::read_write, prefix(page_3000)},'
    def arr(s):return 'constexpr Page records[] = {\n'+s+'\n};\nstd::span<const Page> pages() noexcept { return records; }'
    assert v.page_table(arr(entry),meta)==[(0x3000,0x4000)]
    reject('unexpected physical page',v.page_table,arr(entry+'\n'+entry.replace('3000','1000')),meta)
    reject('page prefix address alias',v.page_table,arr(entry.replace('page_3000','page_1000')),meta)
    reject('duplicate physical page record',v.page_table,arr(entry+'\n'+entry),meta)
    stop='return stop(0x21,"JMP","indirect-or-local-branch"); // []';v.checked_stop(stop,33,[])
    reject('indexed dispatch instead of stop',v.checked_stop,stop.replace('return stop','return table_branch'),33,[])
    reject('altered source annotation',v.checked_stop,stop[:-2]+'[1]',33,[])
    lines=['void op_MOVZX_fixture(Client& m,u32 pc,Word p0) {','Step s(m,pc,7);','[[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);','[[maybe_unused]] const Word t1=s.load(t0,1);','s.put(4,4,zext(t1,8,32));','s.retire();','}']
    v.physical_load(lines,'op_MOVZX_fixture',0,4)
    reject('unchecked fake byte source',v.physical_load,[x.replace('s.load(t0,1)','Word(0)') for x in lines],'op_MOVZX_fixture',0,4)
    reject('load after retire',v.physical_load,lines[:3]+[lines[5],lines[3],lines[4],lines[6]],'op_MOVZX_fixture',0,4)

def check_package(root):
    review=root/'review';review.mkdir(); snap=b'inert data, not compiled';(root/'input').write_bytes(snap)
    man={'files':{'input':v.digest(snap)}}; data=json.dumps(man).encode();(root/'source-manifest.json').write_bytes(data)
    record=dict(zip(v.FIELDS,'0x21 0x10 0x11 0x12 0x17 0x19 0x0 0x4 0x2 0x100 0x10c 0x18,0x10,0x18 020001 0x10'.split(),strict=True)); expected=v.canon([record]); earlier=b'prior opaque review query'; later=b'new opaque review query'; same=b'unchanged inert payload';
    base={'runtime_authority':False,'source_manifest':v.digest(data),'files':{'query.py':v.digest(earlier),'prior':v.digest(same)}}
    (review/'query.py').write_bytes(later);(review/'prior').write_bytes(same)
    def publish(body=expected,authority=False,extra=None):
        (review/'remaps.tsv').write_bytes(body)
        files={**base['files'],'query.py':v.digest(later),'remaps.tsv':v.digest(body)}
        if extra:files.update(extra)
        b=json.dumps({**base,'runtime_authority':authority,'files':files}).encode();(review/'catalog.json').write_bytes(b);return v.digest(b)
    def check(*args):v.check_post(root,publish(*args),base,man,expected)
    check()
    for name,changed in [('reordered original dwords',dict(targets='0x10,0x18,0x18')),('deduplicated original dwords',dict(targets='0x18,0x10')),('fabricated original default',dict(default='0x18')),('selector permutation',dict(selectors='010002')),('invented root',dict(roots='0x16'))]:
        reject(name,check,v.canon([{**record,**changed}]))
    reject('noncanonical line endings',check,expected.replace(b'\n',b'\r\n'))
    reject('grant authority',check,expected,True)
    reject('changed prior review manifest entry',check,expected,False,{'prior':v.digest(b'other')})
    (root/'extra').write_bytes(b'data'); reject('unmanifested extra input',check); (root/'extra').unlink()
    (root/'input').write_bytes(b'altered mapping or dispatch input'); reject('changed build input',check)
    (root/'input').write_bytes(snap); sig=publish(); cat=review/'catalog.json'; ambiguous=cat.read_bytes().replace(b'"runtime_authority": false',b'"runtime_authority": true, "runtime_authority": false')
    cat.write_bytes(ambiguous);reject('ambiguous authority field',v.check_post,root,v.digest(ambiguous),base,man,expected)
    cat.write_bytes(b'{"files":{}}');reject('wrong post anchor',v.check_post,root,sig,base,man,expected)

def main():
    check_labels();check_span();check_sources()
    with tempfile.TemporaryDirectory(prefix='synthetic-',dir=here) as td:check_package(Path(td))
    print(json.dumps({'status':'OK','synthetic_only':True,'negative_count':len(refused),'refused':refused}))

if __name__=='__main__':main()
