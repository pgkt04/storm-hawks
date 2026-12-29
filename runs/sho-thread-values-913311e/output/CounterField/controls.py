"""Synthetic record controls for verify.py; no image, decoder execution or guest operation."""
import copy
import json
import runpy
import struct
from pathlib import Path

v=runpy.run_path(str(Path(__file__).with_name('verify.py')))
R,K,A,V,SUBSP,SP,MEM=(v[x] for x in ('R','K','A','V','SUBSP','SP','MEM'))
typed,pushed,field,origins,predecessors,branch,cuts=(v[x] for x in ('typed_call','pushed','ref','origins','predecessors','branch_value','cuts'))
success=[]

def require(cond, name):
    if not cond: raise ValueError(name)
    success.append(name)

def refuses(fn):
    try: fn()
    except ValueError: return True
    return False

# Matched synthetic explicit operand plus pending return. Distinct refusal modes
# prevent confusing an address, truncated address, old resume, or register call with this record.
pc,slot=0x21200,0x53a8
u=V('unique',19); b=b'\xff\x15'+struct.pack('<I',slot)
call=[pc,6,'CALL',[['COPY',u,[A(slot)]],SUBSP,['STORE',None,[MEM,SP,K(pc+6)]],['CALLIND',None,[u]]]]
require(typed(call,b,slot,True),'exact-typed-call')
alt=copy.deepcopy(call);alt[3][2][2][2]=K(pc+5)
require(not typed(alt,b,slot,True),'changed-pending-return')
alt=copy.deepcopy(call);alt[3][0][2][0][2]=2
require(not typed(alt,b,slot,True),'truncated-source-slot')
alt=copy.deepcopy(call);alt[3][-1][2]=[R(0)]
require(not typed(alt,b,slot,True),'redirected-call-register')
require(not typed(call,b[:2]+struct.pack('<I',slot+4),slot,True),'neighboring-physical-slot')

# The feed is a full-width dword from [outer+8], not an address, neighboring
# word or a store to a register with the same numeric offset in another space.
a=V('unique',8);t=V('unique',24)
load=[0x301,3,'MOV',[['INT_ADD',a,[R(12),K(8)]],['LOAD',t,[MEM,a]],['COPY',R(4),[t]]]]
require(field(load,R(12),8,R(4),False),'loaded-field-not-effective-address')
alt=copy.deepcopy(load);alt[3][-1][-1]=[a]
require(not field(alt,R(12),8,R(4),False),'effective-address-instead-of-load')
require(not field(load,R(12),4,R(4),False),'wrong-field-offset')
alt=copy.deepcopy(load);alt[3][1][1][2]=1
require(not field(alt,R(12),8,R(4),False),'partial-operand')
push=[0x304,1,'PUSH',[['COPY',t,[R(4)]],SUBSP,['STORE',None,[MEM,SP,t]]]]
require(pushed(push)==R(4),'full-source-on-stack')
alt=copy.deepcopy(push);alt[3][-1][2][-1]=R(0)
require(refuses(lambda:pushed(alt)),'mutated-pushed-word')

# Two incoming ordinary structures disagree about which dword supplies the
# same live register. A single last textual MOV is not evidence of identity.
def site(owner,mn,kind,target=None,why=''):
    return (1,1,owner,mn,kind,target,why)
def row(pc,mn,ops):return [pc,1,mn,ops]
owner=0x100
sites={0x100:site(owner,'JZ','branch',0x104),0x101:site(owner,'MOV','native'),
       0x102:site(owner,'JMP','branch',0x105),0x104:site(owner,'MOV','native'),0x105:site(owner,'PUSH','native')}
ls={0x101:row(0x101,'MOV',[['COPY',R(4),[A(0x2400)]]]),
    0x102:row(0x102,'JMP',[['BRANCH',None,[A(0x105)]]]),
    0x104:row(0x104,'MOV',[['COPY',R(4),[A(0x2900)]]])}
require(origins(0x105,R(4),predecessors(sites),ls,sites)=={0x101,0x104},'both-reaching-definitions')
ls[0x104]=row(0x104,'MOV',[['COPY',V('register',5,1),[V('const',6,1)]]])
require(refuses(lambda:origins(0x105,R(4),predecessors(sites),ls,sites)),'overlapping-register-lane')
ls[0x104]=row(0x104,'CALL',[]);sites[0x104]=site(owner,'CALL','call',0x260)
require(origins(0x105,R(4),predecessors(sites),ls,sites)=={0x101,0x104},'call-is-unknown-volatile-producer')
sites[0x104]=site(owner,'CALL','stop',None,'denied')
require(predecessors(sites)[0x105]=={0x102},'no-resume-through-mandatory-stop')
sites[0x104]=site(0x104,'MOV','native')
require(predecessors(sites)[0x105]=={0x102},'no-cross-owner-fallthrough')

# Value predicate requires the published tested result, TEST-defined flags,
# and the actual signed branch's target. Both sides are inspected independently.
u=V('unique',58);f=V('unique',88,1);o,s,z=(V('register',i,1) for i in (523,519,518));k=V('const',0,1)
ls={0x900:[0x900,2,'TEST',[['COPY',o,[k]],['INT_AND',u,[R(0),R(0)]],['INT_SLESS',s,[u,K(0)]],['INT_EQUAL',z,[u,K(0)]]]],
    0x902:[0x902,2,'JL',[['INT_NOTEQUAL',f,[o,s]],['CBRANCH',None,[A(0x920),f]]]]}
require(branch(ls,0x900,0x920),'signed-result-branch')
alt=copy.deepcopy(ls);alt[0x902][3][0][2]=[o,z]
require(not branch(alt,0x900,0x920),'sign-versus-zero-predicate')
alt=copy.deepcopy(ls);alt[0x900][3][1][2]=[R(24),R(24)]
require(not branch(alt,0x900,0x920),'stale-non-result-register')
alt=copy.deepcopy(ls);alt[0x900][3].pop(0)
require(not branch(alt,0x900,0x920),'unknown-overflow-definition')
require(not branch(ls,0x900,0x924),'altered-ret-target')
sites={0x30:site(0x30,'JZ','branch',0x34),0x31:site(0x30,'CALL','stop',None,'guarded'),0x32:site(0x30,'RET','ret'),0x34:site(0x30,'RET','ret')}
ends,sv=cuts(sites,0x30,0x30)
require(ends==[['0x31','stop','guarded'],['0x34','ret','']] and not sv,'first-stop-vs-private-return')
sites[0x34]=site(0x34,'RET','ret')
require(refuses(lambda:cuts(sites,0x30,0x30)),'ret-must-share-owner')
print(json.dumps({'synthetic_controls':len(success),'passed':success},indent=2))
