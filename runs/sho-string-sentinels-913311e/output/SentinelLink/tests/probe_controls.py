"""Static checks on the parent's sealed *invented* object; no PE is executed.

Run python -I -B probe_controls.py path/to/probe-directory. All isolated
negative controls change only an in-memory copy of that synthetic fixture.
"""
from pathlib import Path
import json
import struct
import sys

sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'tools/lift/whole'))
import npos_physical as proof

PINS={proof.W37:('fa60b2f0b2983ec8768cbf24ece2f0ba1348d01c03b6129f7d80f5e741e90c17','a583a33639fbc1666e4e5d42136238fe0d99e627fcded96060ba48d1a93bf077'),
      proof.W36:('3ab4364acad611f4f6f9a58f9f134d8999114ea4bcec1502aef26a1e3917431e','a925feb5ad20a280cf772642d75b8ebf0bfc441707b9412a4deb43bfd3b8cae8')}
BAND=b'whole::probe_band'+proof.PSIG
PCS=(0x100,0x105,0x10b)


def verify(folder,baseline):
    EXE,MAP=PINS[baseline]
    memory=bytearray(proof.pinned(folder/'band.exe',EXE)); m=proof.pinned(folder/'band.map',MAP)
    e=proof.Image(memory); sy=proof.symbols(m,{proof.LOAD,proof.FIND,proof.RULES,BAND}); l,f,t,b=[sy[k] for k in (proof.LOAD,proof.FIND,proof.RULES,BAND)]
    rows=[proof.Site(p,0,0,s,r,b'',None) for p,s,r in zip(PCS,(0x8a434c,0x8a4258,0x8a434c),(0,4,8),strict=True)]
    def inspect():
        sel=proof.dispatch(e,b,PCS[0],0x111); calls={}
        for i,p in enumerate(PCS):
            start=sel.key(p); branch=proof.load(e,start,p,sel,l)
            sel.interior(start,branch+5,{p:start});calls[p]=branch
            if i<2: proof.require(sel.key(PCS[i+1])==branch+5,'changed synthetic fallthrough')
        proof.domain(sel,list(PCS))
        rom=proof.rule_consumer(e,m,sy,rows,baseline=baseline,probe=True)
        proof.linked_ingress(e,{l:set(calls.values()),f:{rom['lookup_call_rva']}})
        return sel,calls,rom
    sel,calls,rom=inspect(); failures={}
    h=proof.pinned(folder/'npos_sites.hpp','65c016ac63115ba9bfb7482fef7891dc256a39f03996210bad87d29d2096d7a8')
    proof.source_rules(h,rows)
    for label,wrong in [('extra_runtime_statement',h+b'\nint extra(){return 1;}\n'),
                        ('duplicate_rule_source',h.replace(b'{0x105u',b'{0x100u')),
                        ('wrong_source_reg',h.replace(b'4u}',b'0u}',1))]:
        try: proof.source_rules(wrong,rows)
        except ValueError as err: failures[label]=str(err)
        else: raise AssertionError('accepted '+label)
    def control(label,at,new,section,expected):
        pos=e.offset(at,len(new),section);before=memory[pos:pos+len(new)]
        proof.require(before!=new,'ineffective mutation '+label);memory[pos:pos+len(new)]=new
        try:
            try: inspect()
            except ValueError as err:
                proof.require(expected in str(err),'unexpected refusal '+label+': '+str(err));failures[label]=str(err)
            else: raise AssertionError('accepted '+label)
        finally: memory[pos:pos+len(new)]=before
    T=b'.text'; R=b'.rdata'
    # Exact generated short selector, from *incoming* EDX. The third JE and
    # final default JMP are independent of the first and second case arms.
    short=proof.SHORT.match(e.body(b)); proof.require(short,'unexpected synthetic selector')
    def redirect(label,field,dest,why):
        p=b+short.start(field);control(label,p,(dest-p-1).to_bytes(1,'little',signed=True),T,why)
    control('incoming_client_overlaps_pc',b+short.start('c'),short['p'],T,'overlapping incoming selector spills')
    control('client_spill_crosses_stack_end',b+short.start('c'),bytes([short['stack'][0]-4]),T,'overlapping incoming selector spills')
    control('spills_outside_allocated_frame',b+short.start('stack'),bytes([0x20]),T,'overlapping incoming selector spills')
    redirect('default_enters_selected', 'dd',sel.key(PCS[0])+1,'foreign PC/default')
    redirect('foreign_key_enters_selected_interior','df',sel.key(PCS[0])+1,'foreign PC/default')
    redirect('second_key_skips_consumer','db',sel.default,'changed synthetic fallthrough')
    p=PCS[0]; start=sel.key(p);branch=calls[p]
    control('wrong_client_spill',start+4,b'\x18',T,'wrong selected Client/pc')
    control('wrong_argument_pc',branch-4,proof.word(PCS[1]),T,'wrong selected Client/pc')
    control('call_redirect_to_lookup',branch+1,struct.pack('<i',f-branch-5),T,'incorrect direct transfer')
    # Redirection into the *interior* of the helper. Use padding already
    # present in this synthetic image, not a mutation to a game or live PE.
    pad=e.windows[l]; control('foreign_jump_to_helper_interior',pad,b'\xe9'+struct.pack('<i',l+7-pad-5),T,'unexplained direct transfer')
    # Rule rows and effective array base/end are separate checks; intact bytes
    # elsewhere cannot rescue a stale/decoy lookup.
    control('wrong_slot',t+4,proof.word(0x8a4258),R,'wrong active data rule records')
    control('wrong_reg',t+8,proof.word(8),R,'wrong active data rule records')
    control('wrong_pc',t,proof.word(0x99),R,'wrong active data rule records')
    for off in (8,20,32):
        control('swapped_table_ref_'+hex(off),f+off+3,struct.pack('<i',t+12-(f+off+7)),T,'redirected rule loop')
    control('shortened_rule_end',f+42,b'\x18',T,'incorrect active rule end')
    control('reverse_lookup_equality',f+0x4f,b'\x74',T,'changed lookup')
    control('wrong_lookup_stride',f+0x66,b'\x08',T,'changed lookup')
    control('non_null_default',f+0x73,b'\x01',T,'changed lookup')
    control('unknown_pc_acceptance',l+0x33,b'\x74',T,'changed selected helper')
    control('wrong_size_source',l+0x8d,b'\x04',T,'changed selected helper')
    control('wrong_slot_field',l+0x148,b'\x08',T,'changed selected helper')
    control('write_width_one',l+0x169,b'\x01',T,'changed selected helper')
    control('absent_storage_accepted',l+0xf3,b'\x74',T,'changed selected helper')
    control('retire_redirect',l+0x178,struct.pack('<i',f-(l+0x17c)),T,'redirected runtime step')
    other=proof.W37 if baseline==proof.W36 else proof.W36
    try: proof.rule_consumer(e,m,sy,rows,baseline=other,probe=True)
    except ValueError as err:
        proof.require('changed selected helper' in str(err),'wrong ABI refusal'); failures['cross_baseline_field']=str(err)
    else: raise AssertionError('accepted wrong baseline field')
    alternate=proof.Dispatch(sel.origin,sel.end,(sel.cases[0],sel.cases[0],*sel.cases[2:]),sel.default,sel.client,sel.pc_reload)
    try: proof.domain(alternate,list(PCS))
    except ValueError as err: failures['hole_redirect_to_earlier_fallthrough']=str(err)
    else: raise AssertionError('accepted hole redirected to earlier legal fallthrough')
    proof.require(proof.sha(memory)==EXE,'control fixture changed')
    return {'invented_host_sha256':EXE,'invented_map_sha256':MAP,'executed':False,'positive':rom,
            'selected_calls':{hex(k):hex(v) for k,v in calls.items()},'denials':failures}


if __name__=='__main__':
    folder=Path(sys.argv[1]);print(json.dumps({proof.W37:verify(folder,proof.W37),proof.W36:verify(folder/'w36',proof.W36)},indent=2))
