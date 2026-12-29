"""Mutate invented dataflow records only. Do not run any x86/native or guest operations."""
import copy
import json
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
from operand_checks import CF, RAM, ZF, branch, c, copy_until_zero, reg, selected_lea, selected_load, unsigned_selector
from verify import HEADER, selection, validate_row


def unique(tag,n=4):
    return ['unique',tag,n]


def vary(args,indexes,value):
    result = copy.deepcopy(list(args))
    parent = result
    for i in indexes[:-1]:
        parent = parent[i]
    parent[indexes[-1]] = value
    return result


def controls():
    refused = []
    def reject(reason, fn, args):
        try:
            fn(*args)
        except ValueError:
            refused.append(reason)
            return
        raise RuntimeError('accepted invalid '+reason)
    base, dst, src, ch = reg(32),reg(36),reg(40),reg(44,1)
    p,v,t = unique(789),unique(992),unique(888)
    address = ['INT_ADD',p,[base,c(36)]]
    shape = [address,['LOAD',v,[RAM,p]],['COPY',t,[v]],['INT_LESS',CF,[t,c(23)]]]
    unsigned = (shape,base,36,23)
    unsigned_selector(*unsigned)
    for name,idx,val in (
            ('different-base',(0,0,2,0),dst),('other-offset',(0,0,2,1),c(32)),
            ('narrow-selector',(0,1,1),unique(992,2)),('different-source',(0,2,2,0),p),
            ('signed-selector',(0,3,0),'INT_SLESS'),('off-by-one-threshold',(0,3,2,1),c(24)),
            ('different-flag',(0,3,1),ZF)):
        reject(name,unsigned_selector,vary(unsigned,idx,val))
    reject('subsequent-flag-overwrite',unsigned_selector,(shape+[['COPY',CF,[c(0,1)]]],base,36,23))
    std = ([['INT_ADD',p,[base,c(12)]],['LOAD',v,[RAM,p]],['COPY',dst,[v]]],base,12,dst)
    selected_load(*std)
    reject('other-external-arm',selected_load,vary(std,(0,1,2,1),t))
    lea = ([['INT_ADD',p,[base,c(12)]],['COPY',dst,[p]]],base,12,dst)
    selected_lea(*lea)
    reject('inline-is-a-load',selected_lea, (std[0],*lea[1:]))
    target = 2037
    cbr = ([['CBRANCH',None,[['ram',target,4],CF]]],CF,target,False)
    branch(*cbr)
    reject('swapped-target',branch,vary(cbr,(0,0,2,0,1),target+2))
    reject('wrong-condition',branch,vary(cbr,(0,0,2,1),ZF))

    byte,taken,ztv = unique(382,1),unique(498,1),unique(956,1)
    rw = ([['LOAD',byte,[RAM,src]],['COPY',ch,[byte]]],
          [['COPY',byte,[ch]],['STORE',None,[RAM,dst,byte]]],
          [['INT_ADD',src,[src,c(1)]]], [['INT_ADD',dst,[dst,c(1)]]],
          [['INT_AND',ztv,[ch,ch]],['INT_EQUAL',ZF,[ztv,c(0,1)]]],
          [['BOOL_NEGATE',taken,[ZF]],['CBRANCH',None,[['ram',target,4],taken]]], src,dst,ch,target)
    copy_until_zero(*rw)
    for name, idx, val in (
            ('reads-wrong-register',(0,0,2,1),dst),('reads-dword-instead-of-char',(0,0,1),v),
            ('writes-source-instead-of-destination',(1,1,2,1),src),('copies-wrong-char',(1,0,2,0),reg(48,1)),
            ('skips-source-byte',(2,0,2,1),c(2)),('different-nul-tested',(4,0,2,1),reg(48,1)),
            ('nonzero-sentinel',(4,1,2,1),c(32,1)),('reversed-loop',(5,0,0),'COPY'),
            ('loop-skips-first-read',(5,1,2,0,1),target+2)):
        reject(name,copy_until_zero,vary(rw,idx,val))
    # A literal instruction with a graph/code bound and owner range, not a function or synthetic guest.
    ident = (312,3,'NOP',[]); site=['0x138','3','0','0x123','NOP','native','','']
    args=[ident,site,0x123,b'\x0f\x1f\x00',b'\x0f\x1f\x00',[(0x123,0x13b)]]
    validate_row(*args)
    reject('literal-byte-drift',validate_row,[*args[:3],b'\x90\x00\x90',*args[4:]])
    reject('crosses-owner-end',validate_row,[*args[:5],[(0x123,0x138)]])
    reject('same-bytes-other-owner',validate_row,[ident,[*site[:3],'0x124',*site[4:]],*args[2:]])
    selection(HEADER)
    reject('nonempty-grant-even-with-a-plausible-shape',selection,[HEADER+b'0x7\t0x1\t0xd\t0x9\tnarrow_view\t0x3\t0x4\t0x13\t0x18\n'])
    reject('ambiguous-crlf-header',selection,[HEADER.replace(b'\n',b'\r\n')])
    return {'invented_static_controls':'pass','refused':refused,'count':len(refused),'executes_guest_operations':False}

if __name__ == '__main__':
    print(json.dumps(controls(),indent=2))
