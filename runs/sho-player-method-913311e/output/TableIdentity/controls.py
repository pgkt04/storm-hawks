"""Wholly invented structural falsifiers plus the canonical zero/one selection grammar.
Tests the same record predicates as identity.py; no executable/package input and no IR interpretation.
"""
import json
from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parent))
from identity import aligned_runs, approval, bijection, check_no_handler_owner, corroborate_extension, focal_verdict, fullhits, HEADER, PLAYER


def main():
    checks={}
    def rejects(key,fn,*a):
        try: fn(*a)
        except ValueError as e: checks[key]=str(e)
        else: raise ValueError('accepted adverse case: '+key)
    w=[0,13,17,22,31,0,19,0]; ids=(2,3,4)
    assert aligned_runs(w,10,45,ids)==(1,5)
    rejects('split_run_between_slots',aligned_runs,[0,13,17,3,31,0,19,0],10,45,ids)
    rejects('one_word_reordered',aligned_runs,[0,13,22,17,31,0,19,0],10,45,ids)
    rejects('duplicate_slot_values',aligned_runs,[0,13,17,17,31,0,19,0],10,45,ids)
    assert fullhits(b'aaaa',b'aa')==[0,1,2]
    dirs=((400,64),(472,24)); a=(2000,7,464,dirs,72,2000,2028);corroborate_extension(*a)
    for key,i,val in [('incorrect_pointer',0,2004),('short_count',1,6),('other_duplicate_pair_origin',2,460),('self_declared_only',3,((400,64),(480,24))),('wrong_internal_size',4,68),('truncated_backed_interval',6,2024),('published_range_changed',3,((400,72),(472,24)))]:
        q=list(a);q[i]=val; rejects(key,corroborate_extension,*q)
    a=([833],[[97,0,'COPY','in0','const',4]],833,97); focal_verdict(*a)
    for key,i,val in [('extra_raw_equal_numeral',0,[11,833]),('other_raw_field',0,[834]),('no_typed_source',1,[]),('another_typed_consumer',1,[[97,0,'COPY','in0','const',4],[123,0,'COPY','in0','const',4]]),('wrong_role',1,[[97,0,'CALL','in0','ram',4]]),('wrong_width',1,[[97,0,'COPY','in0','const',2]]),('wrong_input_coordinate',1,[[97,0,'COPY','in1','const',4]])]:
        q=list(a);q[i]=val;rejects(key,focal_verdict,*q)
    bijection([11,39,70],[39,70,11]);rejects('drop_one_typed_descriptor',bijection,[11,39,70],[70,11]);rejects('same_tag_two_records',bijection,[11,39,70],[70,11,39,39]);rejects('replace_by_nonmember_tag',bijection,[11,39,70],[70,11,77]);
    check_no_handler_owner([(4,6,'A'),(13,15,'B')],{9:(13,)})
    rejects('owner_intersects_last_record_byte',check_no_handler_owner,[(12,15,'B')],{9:(13,)})
    rejects('owner_intersects_first_record_byte',check_no_handler_owner,[(4,9,'A')],{9:(13,)})
    assert approval(HEADER) is False and approval(HEADER+PLAYER) is True
    rejects('noncanonical_missing_LF',approval,HEADER+PLAYER.rstrip(b'\n'));rejects('duplicate_approval',approval,HEADER+PLAYER*2);rejects('unexpected_entry',approval,HEADER+b'0xf00\tinvented\t0x123\t0x345\t0x222\t00000222-00000231\n');rejects('CRLF_approval',approval,(HEADER+PLAYER).replace(b'\n',b'\r\n'))
    print(json.dumps({'positive':['maximal backed run','overlapping full-image words','bounded extension corroborated separately','singleton typed field','bijective tags','empty and one structural packets'],'rejected':checks},sort_keys=True))

if __name__=='__main__':main()
