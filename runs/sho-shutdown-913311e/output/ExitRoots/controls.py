"""Main-only synthetic structural controls. Constructs inert tables/PE; never executes code."""
import gzip
import json
import struct
import sys
from dataclasses import replace
from pathlib import Path

sys.path.insert(0,str(Path(__file__).resolve().parent))
import propose as p

TEXT, ROOT, ENTRY, DEST, EXTRA = 0x694000, 0x694100, 0x694200, 0x694300, 0x694400
RD, DATA = 0x8a4000, 0xa00000
SLOT = p.TABLE+4
CALL=ROOT+15
END=ENTRY+10

def word(n): return struct.pack('<I',n)
def near(op,at,dst): return bytes((op,))+struct.pack('<i',dst-(at+5))

def fixture(change='',plain=False):
    """One unowned start; one genuine nonadjacent PUSH/absolute store/E8 witness."""
    raw=bytearray(0x3400); raw[:2]=b'MZ';struct.pack_into('<I',raw,60,0x80)
    raw[0x80:0x86]=b'PE\0\0L\x01';struct.pack_into('<H',raw,0x86,3);struct.pack_into('<H',raw,0x94,224)
    opt=0x98;struct.pack_into('<H',raw,opt,0x10b);struct.pack_into('<I',raw,opt+28,p.BASE);struct.pack_into('<I',raw,opt+92,16)
    for i,(name,va,off,flags) in enumerate(((b'.text',TEXT,0x400,0x60000020),(b'.rdata',RD,0x1400,0x40000040),(b'.data',DATA,0x2400,0xc0000040))):
        struct.pack_into('<8s4I12xI',raw,opt+224+40*i,name,0x1000,va-p.BASE,0x1000,off,flags)
    raw[0x400:0x1400]=b'\xcc'*0x1000
    struct.pack_into('<I',raw,0x1400+SLOT-RD,ROOT if change!='slot_wrong' else EXTRA)
    own=[(ROOT,ROOT+21,'0',f'FUN_{ROOT:08x}'),(DEST,DEST+1,'1' if change=='thunk' else '0',f'FUN_{DEST:08x}'),(p.ATEXIT,p.ATEXIT+1,'0','_atexit')]
    if change=='owned_byte':own.append((ENTRY+7,ENTRY+8,'0','fragment'))
    fields='entry_va name thunk name_source body_byte_count inclusive_ranges'.split()
    headers='\t'.join(fields);rows=[]
    for a,b,th,name in sorted(own):rows.append(f'{a:08x}\t{name}\t{th}\tDEFAULT\t{b-a}\t{a:08x}-{b-1:08x}')
    old=('\n'.join([headers,*rows])+'\n').encode(); new=('\n'.join([headers+'\tinstructions\tops\tstops',*(r+'\t1\t1\t0' for r in rows)])+'\n').encode()
    owners=p.Owners(old,new)
    arg=ENTRY;tmp=['unique',544512,4]; v=DATA+4
    cells={}
    def row(a,b,m,ops,owner=0,k='native',dst=0,why=''):
        cells[a]=p.Row(a,b,m,ops,owner,k,dst,why)
    row(ROOT,b'\x68'+word(arg),'PUSH',[['COPY',tmp,[p.imm(arg)]],p.DOWN,p.store(tmp)],ROOT)
    row(ROOT+5,b'\xc7\x05'+word(DATA)+word(3),'MOV',[['COPY',p.ram(DATA),[p.imm(3)]]],ROOT)
    row(CALL,near(0xe8,CALL,p.ATEXIT),'CALL',[p.DOWN,p.store(p.imm(CALL+5)),['CALL',None,[p.ram(p.ATEXIT)]]],ROOT,'call',p.ATEXIT)
    row(CALL+5,b'\xc3','RET',p.RET,ROOT,'ret')
    row(ENTRY-4,b'\xc3','RET',p.RET,0,'ret')
    row(ENTRY,b'\xb9'+word(v),'MOV',[['COPY',p.reg(4),[p.imm(v)]]])
    if plain:row(ENTRY+5,b'\xc3','RET',p.RET,0,'ret')
    else:row(ENTRY+5,near(0xe9,ENTRY+5,DEST),'JMP',[['BRANCH',None,[p.ram(DEST)]]],0,'stop',DEST,'out-of-body-branch')
    row(ENTRY+16,b'\xc3','RET',p.RET,0,'ret')
    row(DEST,b'\x90','NOP',[],DEST)
    row(p.ATEXIT,b'\x90','NOP',[],p.ATEXIT)
    def alter(a,**kwargs):cells[a]=replace(cells[a],**kwargs)
    def ext(dest):row(EXTRA,near(0xe9,EXTRA,dest),'JMP',[['BRANCH',None,[p.ram(dest)]]],0,'stop',dest,'out-of-body-branch')
    def pointer(dst):struct.pack_into('<I',raw,0x1400+15,dst)
    if change=='wrong_immediate':alter(ROOT,b=b'\x68'+word(arg+4))
    if change=='wrong_push_ir':alter(ROOT,ir=[['COPY',tmp,[p.imm(arg+4)]],p.DOWN,p.store(tmp)])
    if change=='wrong_push_stack':alter(ROOT,ir=[['COPY',tmp,[p.imm(arg)]],p.UP,p.store(tmp)])
    if change=='wrong_push_tmp':alter(ROOT,ir=[['COPY',tmp,[p.imm(arg)]],p.DOWN,p.store(['unique',544516,4])])
    if change=='wrong_call_disp':alter(CALL,b=near(0xe8,CALL,DEST))
    if change=='wrong_resume_word':alter(CALL,ir=[p.DOWN,p.store(p.imm(CALL+4)),['CALL',None,[p.ram(p.ATEXIT)]]])
    if change=='wrong_ir_target':alter(CALL,ir=[p.DOWN,p.store(p.imm(CALL+5)),['CALL',None,[p.ram(DEST)]]])
    if change=='extra_call_ir':alter(CALL,ir=[*cells[CALL].ir,['COPY',p.reg(0),[p.imm(0)]]])
    if change=='call_ledger':alter(CALL,target=DEST)
    if change=='foreign_caller':alter(ROOT+5,owner=DEST)
    if change=='stack_store':alter(ROOT+5,b=b'\xc7\x05'+word(TEXT+11)+word(3),ir=[['COPY',p.ram(TEXT+11),[p.imm(3)]]])
    if change=='store_width':alter(ROOT+5,ir=[['COPY',p.ram(DATA,1),[p.imm(3)]]])
    if change=='store_extra':alter(ROOT+5,ir=[*cells[ROOT+5].ir,p.UP])
    if change=='store_gate':alter(ROOT+5,kind='stop',why='checkpoint')
    if change=='window_gap':del cells[ROOT+5]
    if change=='branch_over_push':ext(ROOT+5)
    if change=='literal_into_window':pointer(CALL+2)
    if change=='unknown_caller':ext(ENTRY)
    if change=='middle_inbound':ext(ENTRY+3)
    if change=='unlabeled_ir_inbound':row(EXTRA,b'\x90','NOP',[['CBRANCH',None,[p.ram(ENTRY+3),['register',518,1]]]])
    if change=='ir_only_alias':row(EXTRA,b'\x90','NOP',[['COPY',p.reg(0),[p.imm(ENTRY+1)]]])
    if change=='unlabeled_byte_inbound':row(EXTRA,near(0xe9,EXTRA,ENTRY+3),'JMP',[['BRANCH',None,[p.ram(DEST)]]],0,'stop',0,'unresolved')
    if change=='literal_inbound':pointer(ENTRY+2)
    if change=='extra_entry_ptr':pointer(ENTRY)
    if change=='prev_fallthrough':row(ENTRY-4,b'\x90','NOP',[])
    if change=='bad_padding':raw[0x400+ENTRY-TEXT-2]=0x90
    if change=='trailing_gap':raw[0x400+END-TEXT+1]=0x90
    if change=='end_gap':del cells[ENTRY+5]
    if change=='early_gate':alter(ENTRY,kind='stop',why='unknown')
    if change=='bad_move':alter(ENTRY,ir=[['COPY',p.reg(8),[p.imm(v)]]])
    if change=='unresolved_target':
        dst=DEST+1; row(ENTRY+5,near(0xe9,ENTRY+5,dst),'JMP',[['BRANCH',None,[p.ram(dst)]]],0,'stop',dst,'out-of-body-branch')
    if change=='indirect_tail':row(ENTRY+5,b'\xff\xe0','JMP',[['BRANCHIND',None,[p.reg(0)]]],0,'stop',0,'indirect-or-local-branch')
    if change=='tail_extra':alter(ENTRY+5,ir=[*cells[ENTRY+5].ir,p.DOWN])
    if change=='extra_ret':alter(ENTRY+5,ir=[*p.RET,p.DOWN])
    if change=='ret_cleanup':alter(ENTRY+5,b=b'\xc2\x04\x00')
    if change=='service':alter(DEST,kind='service')
    if change=='misaligned_resume':alter(CALL+5,form='NOP')
    handler={ENTRY+2} if change=='handler_interior' else {DEST} if change=='handler_target' else {CALL} if change=='window_handler' else set()
    denied={ENTRY+2} if change=='checkpoint_interior' else {ROOT+5} if change=='checkpoint_window' else set()
    q={'argument':hex(arg),'root':hex(ROOT),'push':hex(ROOT),'registration_call':hex(CALL),'encoded_resume':hex(CALL+5),'slot':hex(SLOT),'index':'1','intervening_stores':'0' if change=='gap_count' else '1','resume_op':'RET','argument_last_class':'orphan-entry','argument_last_va':'','other_owner':''}
    for a,r in cells.items():
        off=0x400+a-TEXT;raw[off:off+len(r.b)]=r.b
    pe=p.PE(bytes(raw)); sl=['va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason'];ir=[]
    for a,r in sorted(cells.items()):
        sl.append('\t'.join((hex(a),str(len(r.b)),str(len(r.ir)),hex(r.owner) if r.owner else '',r.form,r.kind,hex(r.target) if r.target else '',r.why)))
        ir.append(json.dumps([a,len(r.b),r.form,r.ir],separators=(',',':')))
    sc=p.Scan(pe,owners,[q],gzip.compress(('\n'.join(ir)+'\n').encode()),('\n'.join(sl)+'\n').encode(),denied,handler)
    return q,pe,owners,sc,handler,sorted(handler)


def run():
    positives=[]
    for plain,end,why in ((False,END,p.REASONS[1]),(True,ENTRY+6,p.REASONS[0])):
        row,witness=p.candidate(*fixture(plain=plain))
        if row!=(ENTRY,ROOT,ROOT,CALL,end,why) or witness['registration_stores']!=1:raise AssertionError(row)
        positives.append(why)
    cases={
      'wrong_immediate':'push_encoding','wrong_push_ir':'push_ir','wrong_push_stack':'push_ir','wrong_push_tmp':'push_ir',
      'wrong_call_disp':'registration_e8','wrong_resume_word':'registration_call_ir','wrong_ir_target':'registration_call_ir','extra_call_ir':'registration_call_ir','call_ledger':'registration_call_ledger',
      'foreign_caller':'site/range ownership mismatch','stack_store':'store_outside_data','store_width':'store_ir','store_extra':'store_ir','store_gate':'non_native_store','window_gap':'registration_owner','gap_count':'registration_window','slot_wrong':'initializer_slot','misaligned_resume':'registration_resume',
      'branch_over_push':'registration_bypass_reference','literal_into_window':'registration_bypass_literal','unknown_caller':'listed_incoming_transfer','middle_inbound':'listed_incoming_transfer','unlabeled_ir_inbound':'listed_incoming_transfer','unlabeled_byte_inbound':'listed_incoming_transfer','literal_inbound':'competing_absolute_reference','extra_entry_ptr':'competing_absolute_reference',
      'ir_only_alias':'competing_ir_reference',
      'prev_fallthrough':'no_closed_terminal','bad_padding':'ambiguous_padding','trailing_gap':'ambiguous_padding','end_gap':'unlisted_body_byte','early_gate':'non_native_body','bad_move':'body_receiver_ir','owned_byte':'site/range ownership mismatch',
      'unresolved_target':'tail_not_ordinary_entry','thunk':'tail_not_ordinary_entry','indirect_tail':'indirect_or_unsupported_tail','tail_extra':'tail_ir','extra_ret':'return_ir','ret_cleanup':'return_ir','handler_interior':'handler_overlap','handler_target':'handler_target','window_handler':'registration_handler','checkpoint_interior':'checkpoint_overlap','checkpoint_window':'registration_checkpoint','service':'tail_not_ordinary_entry'
    }
    rejected={}
    for change,why in cases.items():
        try:p.candidate(*fixture(change,plain=change in ('extra_ret','ret_cleanup')))
        except p.Refusal as e:
            if str(e)!=why:raise AssertionError((change,str(e),why)) from e
            rejected[change]=str(e)
        else:raise AssertionError('accepted '+change)
    # Three owner hops to an otherwise dormant existing-grant owner; an unrelated
    # existing cycle is not a reason for infinite recursion or a false pass.
    try:p.checked_closure(10,{10:{20},20:{10,30},30:{40}},{40:{'service'}})
    except p.Refusal as e:
        if str(e)!='tail_policy_closure:0x28:service':raise AssertionError(str(e)) from e
        rejected['transitive_service']=str(e)
    else:raise AssertionError('missed transitive service')
    return {'positive_shapes':positives,'negative_count':len(rejected),'rejections':rejected}

if __name__=='__main__':print(json.dumps(run(),indent=2))
