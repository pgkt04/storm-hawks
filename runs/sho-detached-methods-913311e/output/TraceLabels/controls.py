"""Literal-only fixtures, unrelated to the actual image, catalog, source or instructions."""
from pathlib import Path
import json
import sys
sys.path.insert(0, str(Path(__file__).resolve().parent))
from trace_labels import DetachedLookup, groups, post_locations, seed_links


HEADER = b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n'
LH = b'entry\tend\tpc\tline\n'
CASES = {0x100:(0x100,0x104,2,1,'AX'),0x102:(0x100,0x104,2,2,'BY'),0x104:(0x104,0x105,1,0,'CZ')}
SITES = HEADER+b'0x100\t2\t1\t\tAX\tnative\t\t\n0x102\t2\t2\t\tBY\tstop\t\tdenied\n0x104\t1\t0\t\tCZ\tstop\t\tdenied\n'
LOC = LH+b'0x100\t0x104\t0x100\t4\n0x100\t0x104\t0x102\t7\n0x104\t0x105\t0x104\t15\n'
CLOSE = b'default: return stop(pc,"dispatch","unaligned instruction");\n}\n}\n'
OPEN = b'Transfer orphan_00000104([[maybe_unused]] Client& m,u32 pc) {\nswitch(pc) {\n'
SRC = b'#include "fixture.hpp"\nTransfer orphan_00000100([[maybe_unused]] Client& m,u32 pc) {\nswitch(pc) {\ncase 0x100:\n// guest 0x100 size=2 ops=1 kind=native\n// synthetic fixture A\ncase 0x102:\n// guest 0x102 size=2 ops=2 kind=stop\n// synthetic fixture B\n'+CLOSE+OPEN+b'case 0x104:\n// guest 0x104 size=1 ops=0 kind=stop\n// synthetic fixture C\n'+CLOSE


def check(ok, why):
    if not ok:
        raise AssertionError(why)


rejects = []
def rejected(name, f):
    try:
        f()
    except ValueError:
        rejects.append(name)
    else:
        raise AssertionError(f'undetected: {name}')


def decode(sites=SITES, source=SRC, locations=LOC):
    return post_locations(CASES, sites, source, locations)


def main():
    _, lines = decode()
    check(lines == {0x100:4,0x102:7,0x104:15}, 'wrong physical lines')
    # A new row before all source shifts all three physical lines. This is a valid positive control.
    shifted = LOC.replace(b'\t4\n', b'\t5\n').replace(b'\t7\n', b'\t8\n').replace(b'\t15\n', b'\t16\n')
    check(decode(source=b'// extra fixture line\n'+SRC, locations=shifted)[1][0x100]==5, 'valid shifted source')
    rejected('stale-location-on-moved-source', lambda:decode(source=b'// extra line\n'+SRC))
    rejected('line-points-to-guest-comment', lambda:decode(locations=LOC.replace(b'\t4\n',b'\t5\n')))
    rejected('source-omits-exact-case', lambda:decode(source=SRC.replace(b'case 0x102:',b'// removed case')))
    rejected('case-in-wrong-switch', lambda:decode(source=SRC.replace(CLOSE+OPEN,b'')))
    rejected('case-with-no-orphan-function',lambda:decode(source=SRC.replace(b'orphan_00000104',b'not_review_scope')))
    rejected('case-inside-disabled-source', lambda:decode(source=b'#if 0\n'+SRC+b'#endif\n',locations=shifted))
    rejected('case-inside-comment', lambda:decode(source=b'/*\n'+SRC+b'*/\n',locations=shifted))
    rejected('extra-unknown-case', lambda:decode(source=SRC.replace(b'// synthetic fixture A',b'case 0x101:')))
    rejected('repeated-case', lambda:decode(source=SRC.replace(b'case 0x102:',b'case 0x100:')))
    rejected('stale-guest-address', lambda:decode(source=SRC.replace(b'// guest 0x102 ',b'// guest 0x100 ')))
    rejected('stale-guest-kind', lambda:decode(source=SRC.replace(b'ops=1 kind=native',b'ops=1 kind=stop')))
    rejected('case-wrong-width', lambda:decode(sites=SITES.replace(b'0x100\t2',b'0x100\t1')))
    rejected('deformed-mnemonic', lambda:decode(sites=SITES.replace(b'\tAX\t',b'\tBY\t')))
    rejected('claimed-owner', lambda:decode(sites=SITES.replace(b'\t\tAX\t',b'\t0x100\tAX\t')))
    rejected('substituted-body-label-key', lambda:decode(locations=LOC.replace(b'0x100\t0x104\t0x102',b'0x102\t0x104\t0x102')))
    rejected('inclusive-end', lambda:decode(locations=LOC.replace(b'0x100\t0x104',b'0x100\t0x103')))
    rejected('partial-site-table', lambda:decode(sites=b'\n'.join(SITES.splitlines()[:-1])+b'\n'))
    rejected('CRLF-location', lambda:decode(locations=LOC.replace(b'\n',b'\r\n')))
    cell = {0x204:0x100, 0x214:0x100, 0x220:0x80, 0x230:0x84}
    aliases = [dict(scope='Two', name='ident', role='method', source='members', witness='0x200',target='0x100'),dict(scope='Four',name='ident',role='method',source='members',witness='0x210',target='0x100'),dict(scope='Other',name='field',role='slot',source='slots',witness='0x220',target='0x80'),dict(scope='Other',name='op',role='protocol',source='protocols',witness='0x230',target='0x84')]
    seeds = {0x100:{'cells':'0x204,0x214'},0x80:{'cells':'0x220'},0x84:{'cells':'0x230'}}
    word = lambda va:cell.get(va,0)
    check(seed_links(aliases,seeds,word)[0x100]==[0x204,0x214], 'aliases or method field offset')
    check([r['scope'] for r in groups(aliases)[0x100]]==['Two','Four'], 'lost shared target names')
    rejected('collapsed-alias',lambda:seed_links(aliases[1:],seeds,word))
    rejected('witness-instead-of-pointer-field',lambda:seed_links([dict(aliases[0],witness='0x204'),*aliases[1:]],seeds,word))
    rejected('diagnostic-renamed-as-method',lambda:seed_links([dict(aliases[0],role='setter_diagnostic'),*aliases[1:]],seeds,word))
    rejected('wrong-source-table',lambda:seed_links([dict(aliases[0],source='slots'),*aliases[1:]],seeds,word))
    rejected('wrong-physical-target',lambda:seed_links(aliases,seeds,lambda va:0x42 if va==0x214 else word(va)))
    selected = {0x80:[(0x80,0x82),(0x85,0x86)],0x86:[(0x86,0x87)]}
    cases = {0x80:(0x80,0x86,2,0,'P'),0x85:(0x80,0x86,1,0,'Q'),0x86:(0x86,0x87,1,0,'R')}
    issued, held = {0x20:[(0x20,0x22),(0x25,0x26)]}, [(0x30,0x33),(0x39,0x3a)]
    query = DetachedLookup(cases, selected, issued, held, {0x80:4,0x85:8,0x86:11})
    pending = DetachedLookup(cases, selected, issued, held, None)
    controls={0x20:'already-W42-not-detached',0x21:'already-W42-not-detached',0x22:'outside-view',0x25:'already-W42-not-detached',0x26:'outside-view',0x30:'incomplete-wholly-omitted',0x32:'incomplete-wholly-omitted',0x33:'outside-view',0x39:'incomplete-wholly-omitted',0x80:'inspection-start',0x81:'offcut-no-case',0x82:'span-hole-no-case',0x84:'span-hole-no-case',0x85:'inspection-start',0x86:'inspection-start',0x87:'outside-view'}
    for a,mode in controls.items():
        out=query(a)
        check(out[0]==mode and bool(out[3])==(mode=='inspection-start'), f'wrong case/navigation outcome {a:#x}: {out}')
    check(query(0x85)[1:] == ('0x80','0x86','review.cpp:8') and query(0x86)[1:] == ('0x86','0x87','review.cpp:11'), 'scope/end collapse')
    check(pending(0x80) == ('selected-pending-source','0x80','0x86',''), 'pre-source gave a coordinate')
    print(json.dumps(dict(result='pass',rejected=rejects,negative_count=len(rejects),boundary_query_count=len(controls),positive='case-line shifts, role-specific cells and repeated aliases, split ranges, adjacent scopes, explicit pre/post'),sort_keys=True))


if __name__=='__main__':
    main()
