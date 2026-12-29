"""Invented records, graph and canonical selection controls. No input program is run."""
import copy
import json
from pathlib import Path
import struct
import subprocess
import sys
sys.path.insert(0,str(Path(__file__).resolve().parent))
import verify as v

passed=[]
def denied(name,fn,*args):
    try:fn(*args)
    except ValueError as ex:passed.append((name,str(ex)));return
    raise AssertionError('accepted '+name)

def static_controls():
    # Finite graph records alone: relative numerical position cannot create a root.
    v.check_graph(19,{19:(23,),23:(9,),9:(10,12),10:(),12:()},[10,12])
    denied('clipped lower row',v.check_graph,19,{19:(23,),23:(9,),9:(10,12),10:()},[10])
    denied('offcut successor',v.check_graph,19,{19:(23,),23:(8,),9:()},[9])
    denied('unconnected included tail',v.check_graph,19,{19:(7,),7:(),8:()},[7,8])
    denied('cycle without any path to an exit',v.check_graph,19,{19:(7,20),7:(),20:(21,),21:(20,)},[7])
    denied('lower-coordinate false entry',v.check_graph,9,{19:(23,),23:(9,),9:()},[9])
    assert v.check_graph(12,{12:(14,),14:(),16:(18,),18:()},[14,18],{16,18})=={12,14}
    denied('stopped coordinate turned into an edge',v.check_graph,12,{12:(14,),14:(16,),16:(18,),18:()},[14,18],{16,18})
    pc=701;t=919;n=pc+5;raw=b'\xe8'+struct.pack('<i',t-n);ops=[['INT_SUB',v.SP,[v.SP,v.C(4)]],['STORE',None,[v.SPACE,v.SP,v.C(n)]],['CALL',None,[v.RAM(t)]]]
    assert v.direct_call(pc,raw,ops)==t
    for name,i,node in [('computed instead of ordinary',2,['CALLIND',None,[v.RAM(t)]]),('literal instead of target',2,['CALL',None,[v.C(t)]]),('wrong target width',2,['CALL',None,[['ram',t,2]]]),('shifted stored continuation',1,['STORE',None,[v.SPACE,v.SP,v.C(n+1)]]),('wrong store slot',1,['STORE',None,[v.SPACE,v.R(4),v.C(n)]]),('wrong adjustment',0,['INT_ADD',v.SP,[v.SP,v.C(4)]])]:
        edited=copy.deepcopy(ops);edited[i]=node;denied(name,v.direct_call,pc,raw,edited)
    denied('different relative literal',v.direct_call,pc,raw[:-1]+b'\x01',ops)
    denied('interior word masquerading as full row',v.direct_call,pc,raw[:4],ops)
    ptr=10771;tmp=['unique',56,4];raw=b'\x68'+struct.pack('<I',ptr);ops=[['COPY',tmp,[v.C(ptr)]],['INT_SUB',v.SP,[v.SP,v.C(4)]],['STORE',None,[v.SPACE,v.SP,tmp]]];v.push(8101,raw,ops,ptr)
    for name,i,row in [('copied RAM not a pointer literal',0,['COPY',tmp,[v.RAM(ptr)]]),('stored a different field',2,['STORE',None,[v.SPACE,v.SP,v.C(ptr)]]),('forgot origin assignment',0,['COPY',['unique',57,4],[v.C(ptr)]] )]:
        o=copy.deepcopy(ops);o[i]=row;denied(name,v.push,8101,raw,o,ptr)
    toy=b'0x20\tengineCall\t0x50\t0x80\t0x14\t00000014-00000028\n';assert v.approval(v.H+toy,toy) and not v.approval(v.H,toy)
    for name,b in [('duplicate selected row',v.H+toy+toy),('foreign selection',v.H+toy.replace(b'engineCall',b'invoke')),('clipped selected range',v.H+toy.replace(b'00000028',b'00000027')),('CRLF selection',(v.H+toy).replace(b'\n',b'\r\n')),('omitted LF',(v.H+toy)[:-1]),('false minimum as entry',v.H+toy.replace(b'0x20\t',b'0x14\t')),('duplicate header',v.H+v.H)]:denied(name,v.approval,b,toy)
    rows=[911,912,918];v.exactly_one(set(rows),rows,'invented');denied('second caller not in source table',v.exactly_one,set(rows+[921]),rows,'invented');denied('same count but wrong caller',v.exactly_one,set(rows),[911,912,919],'invented');denied('two source rows to same caller',v.exactly_one,set(rows),rows+[912],'invented')
    # A symbol and an arbitrary case-like line are not a physical source location.
    block=b'Transfer part_00000014([[maybe_unused]] Client& m,u32 pc) {\nswitch(pc) {\ncase 0x14:\n// guest 0x14 size=2 ops=1 kind=native\nconstant_record;\ndefault: return stop(pc,"dispatch","unaligned instruction");\n}\n}\n';assert v.locations(block,{20})=={20:(3,'part_00000014')}
    for name,b in [('no containing function',block[block.index(b'switch'):]),('different switch',block.replace(b'switch(pc)',b'switch(other)')),('different site comment',block.replace(b'guest 0x14',b'guest 0x15')),('different case target',block.replace(b'case 0x14',b'case 0x15')),('duplicate case',block+block),('truncated source',block[:block.index(b'default:')])]:denied(name,v.locations,b,{20})
    poly=b'static constinit const Block blocks[] = {\n{0x14,0x20,0x20,&part_00000014},\n{0x20,0x29,0x20,&fn_00000020},\n};\n';want=[(20,32,32,'part_00000014'),(32,41,32,'fn_00000020')];assert v.block_fields(poly,19,42,want)==want
    for name,b in [('wrong lower owner',poly.replace(b'0x14,0x20,0x20',b'0x14,0x20,0x14')),('extra entry in envelope',poly.replace(b'\n};',b'\n{0x18,0x19,0x18,&fn_00000018},\n};')),('clipped last byte',poly.replace(b'0x29',b'0x28')),('lower promoted to fn',poly.replace(b'part_00000014',b'fn_00000014')),('unrecognized block record',poly.replace(b'part_00000014',b'other_00000014')),('duplicate block roster',poly+poly)]:denied(name,v.block_fields,b,19,42,want)
    roster=b'static constinit const std::array<CallEdge,2> edges{{\n{0x31,0xb1,0x36},\n{0x51,0xb1,0x56,FrameAction::open,3,0x57,0x75},\n}};\n';readback=v.edge_records(roster);assert readback[0x31]==(0xb1,0x36,b'') and readback[0x51][2].startswith(b',FrameAction')
    denied('wrong edge roster cardinality',v.edge_records,roster.replace(b'Edge,2',b'Edge,1'));denied('duplicate published call site',v.edge_records,roster.replace(b'0x51',b'0x31'));denied('unparsed roster attribute',v.edge_records,roster.replace(b'FrameAction::open',b'other'))
    assert v.focal_edges(readback,{0x31,0x36},{0x31:(0xb1,0x36,b'')})=={0x31:(0xb1,0x36,b'')}
    for name,watch,expect in [('foreign call target entering body',{0xb1},{}),('foreign return coordinate into body',{0x56},{}),('nonordinary frame spec mistaken for ordinary',{0x51},{0x51:(0xb1,0x56,b'')}),('trial held callee received a call',{0x31,0x36},{})]:denied(name,v.focal_edges,readback,watch,expect)
    # Invented file bytes mapped at a deliberately different VA/file offset; raw and relative fields must remain distinguishable.
    class Toy:
        def location(self,off):return '.text',4096+off-3
    im=Toy();im.data=b'abc'+b'\xcc'*5+b'\xe8'+struct.pack('<i',9000-(4101+5))+b'\xcc'*5;im.sections=[('.text',4096,len(im.data)-3,3,len(im.data)-3)]
    assert v.raw_calls_to(im,9000)=={4101};assert v.raw_calls_to(im,9001)==set()
    for off in range(4):
        im.data=b'\x17'*off+struct.pack('<I',0x01234567)+b'\x17';assert v.allwords(im,{0x01234567})==[(off,'.text',4096+off-3,0x01234567)]
    print(json.dumps({'synthetic_refusals':passed,'count':len(passed),'positives':['connected nonminimum body','ordinary source/target/continuation fields','typed registration store','empty and one exact selection','caller census','nested physical case','two-block true entry','mapped relative-vs-absolute file fields','all four raw word alignment phases']},indent=2))

def cli_controls(root):
    here=Path(__file__).resolve().parent;cmd=[sys.executable,'-I','-B',str(here/'verify.py'),'--root',str(root),'--baseline','runs/sho-string-sentinels-913311e/generated','--baseline-sha',v.W38[0],'--baseline-catalog-sha',v.W38[1],'--baseline-index-sha',v.W38[2],'--approved',str(here/'empty.tsv'),'--approved-sha','050faa6412d5ed7b9978a64aef6a9aaa7f99b09903ff377addc6a7779ed309f2'];result=[]
    for name,key,expected in [('wrong sites seal','--baseline-sha','not named sealed W40'),('wrong catalog seal','--baseline-catalog-sha','not sealed W38'),('wrong index seal','--baseline-index-sha','not sealed W38'),('wrong selection seal','--approved-sha','bad external digest')]:
        q=list(cmd);q[q.index(key)+1]='0'*64;result.append((name,q,expected))
    result.extend([('incomplete post tuple',cmd+['--post','x'],'partial post tuple'),('no grants option',cmd+['--grants','x'],'unrecognized arguments')])
    def use(q,key,value):q[q.index(key)+1]=str(value)
    primary=list(cmd)
    for key,value in [('--baseline','runs/sho-backward-methods-913311e/generated'),('--baseline-sha',v.W40_S),('--baseline-catalog-sha',v.W40_C),('--baseline-index-sha',v.W40_I)]:use(primary,key,value)
    for flag in ('--baseline-catalog-sha','--baseline-index-sha'):
        bad=list(primary);use(bad,flag,'1'*64);result.append(('missealed W40 '+flag,bad,'not named sealed W40'))
    held=list(primary);use(held,'--approved',here/'rejected-control.tsv');use(held,'--approved-sha','340e0fb26f3c93a01b5109cb0cd97c3be28556fb06106ae0703351bcba34d485');result.append(('held-only correctly sealed selection',held,'not an exact canonical empty/player subset'))
    early=list(cmd);use(early,'--approved',here/'proposed.tsv');use(early,'--approved-sha','0fcb09d9e4391f1089fb7ca1eb1fc44c3bc9010a53339459607cb3b8d816cfd4');early+=['--post','runs/sho-string-sentinels-913311e/generated','--owners','runs/sho-script-owners-913311e/export/functions.tsv','--owners-sha',v.W38[3]];result.append(('active post directly from W38',early,'an active post requires actual W40'))
    bad=list(primary);use(bad,'--approved',here/'proposed.tsv');use(bad,'--approved-sha','0fcb09d9e4391f1089fb7ca1eb1fc44c3bc9010a53339459607cb3b8d816cfd4');bad+=['--post','runs/sho-backward-methods-913311e/generated','--owners','runs/sho-backward-methods-913311e/export/functions.tsv','--owners-sha',v.W40_O];result.append(('one W40-as-itself pretending to be active',bad,'post must be actual W41 or empty actual W40 identity'))
    for name,q,expected in result:
        r=subprocess.run(q,capture_output=True,text=True,timeout=45);assert r.returncode!=0 and expected in r.stderr,(name,r.returncode,r.stderr)
    print(json.dumps({'cli_refusals':[name for name,q,expected in result]},indent=2))

if __name__=='__main__':
    if len(sys.argv)==1:static_controls()
    elif len(sys.argv)==3 and sys.argv[1]=='--root':cli_controls(Path(sys.argv[2]))
    else:raise SystemExit('usage: controls.py [--root PROJECT_ROOT]')
