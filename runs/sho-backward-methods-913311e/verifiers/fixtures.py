"""Negative controls for the static CRT slice. Mutate only private in-memory evidence copies.

Use the same CLI as cold_slice.py. The baseline controls expect W9's reviewed prefix,
not a fixed digest, so they also test another generation with that prefix intact.
"""
import copy
import json
import sys
from dataclasses import replace
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))  # the adjacent trusted checker only
import cold_slice as c


def fixture_receipt(e):
    results = {}
    def check(name, ok):
        if not ok: raise AssertionError(name)
        results[name] = 'passed'
    def change(part, field, key, value):
        return replace(part, **{field:getattr(part, field) | {key:value}})
    def row(va, **fields): return change(e, 'rows', va, replace(e.rows[va], **fields))
    def site(va, **fields): return change(e, 'sites', va, replace(e.sites[va], **fields))
    def patch_section(name, **parts):
        p=copy.copy(e.pe); section=list(p.sections[name]); indexes={'vsize':1,'rsize':2,'rights':4}
        for k,v in parts.items(): section[indexes[k]]=v
        p.sections = p.sections | {name:tuple(section)}
        return replace(e,pe=p)
    def reject(name, mutated, message):
        try: c.analyze(mutated)
        except c.Rejected as err:
            if message not in str(err): raise AssertionError((name,str(err))) from err
            results[name] = str(err); return
        raise AssertionError('accepted mutation: '+name)
    def stops(projection): return {int(s['va'],16):s for s in projection['frontier']}

    baseline=c.analyze(e); cold=baseline['conditional_cold']; structural=baseline['structural']
    w=stops(cold); stop_va=0x694f37
    check('only denied encode_pointer with held outer resume', set(w)=={stop_va} and w[stop_va]['import']=='MSVCR80.dll!_encode_pointer' and w[stop_va]['pending_resumes']==['0x694d7d'] and not cold['entered_second_callback_in_graph'])
    mandatory={int(k,16) for k in w[stop_va]['required_prior_sites']}
    cookie_calls={0x69579b,0x6957a7,0x6957af,0x6957b7,0x6957c3}
    check('all five input calls dominate only under cold default', cookie_calls <= mandatory and cookie_calls.isdisjoint(int(k,16) for k in stops(structural)[stop_va]['required_prior_sites']))
    check('entropy-value branches stay unresolved', set(cold['unpruned_branches'])=={'0x6957d3','0x6957de'})
    check('ordinary and typed return plus C admission are necessary', {c.ENTRY,c.COOKIE,0x6957f9,0x694cf0,0x6955c0,0x694d01,0x694d27,0x694d68,c.C_CALL,c.C1,0x694f2f} <= mandatory)
    # Withdraw one premise at a time, not particular register samples.
    def without(premise): return c.frontier(e, c.PREMISES.keys()-{premise})
    lock=without('lock-fresh')
    check('unknown previous lock restores both reentry and Sleep arms', 0x694d41 in stops(lock) and set(lock['unpruned_branches']['0x694d33'])=={'0x694d35','0x694d3c'})
    state=without('state-fresh')
    check('unknown state restores fatal, C-skip, denied C++ and scope-exit alternatives', {0x694d57,c.CPP_CALL,0x694db2} <= stops(state).keys() and '0x694d66' in state['unpruned_branches'])
    check('unknown file word cannot skip the security call itself', '0x695787' in without('cookie-fresh')['unpruned_branches'] and hex(c.COOKIE) in stops(without('cookie-fresh'))[stop_va]['required_prior_sites'])
    check('no substitution of a generic header page', 0x694eff in stops(without('header-view')))

    # Earlier emitted stops must win: no assumed service success, helper return, or callback.
    pc=0x694db2; why='unreviewed body'; changed=change(site(pc,kind='stop',reason=why),'cases',pc,f'return stop({pc:#x},"{e.rows[pc].form}","{why}");')
    check('actual emitted stop takes precedence over scope cutoff',stops(c.analyze(changed)['structural'])[pc]['kind']=='emitted-stop')
    for pc,label in [(0x69579b,'first clock import'),(0x6957af,'thread ID'),(0x694d01,'startup record'),(0x694d27,'compare exchange'),(0x694f2f,'CRT app type')]:
        imp=c.call_import(e,pc); why='import:'+imp
        changed=site(pc,kind='stop',reason=why)
        changed=change(changed,'cases',pc,f'return stop({pc:#x},"CALL","{why}");')
        changed=replace(changed,services={v:s for v,s in e.services.items() if v!=pc})
        report=c.analyze(changed)['conditional_cold']; first=stops(report)
        check('new generation stops earlier at '+label,set(first)=={pc} and first[pc]['import']==imp and pc not in {int(s,16) for s in report['services_if_their_guards_pass']})
    why='call-thunk'; changed=change(site(c.C_CALL,kind='stop',reason=why),'cases',c.C_CALL,f'return stop({c.C_CALL:#x},"CALL","{why}");')
    changed=replace(changed, edges=changed.edges-{'{0x694d78,0x695734,0x694d7d},'})
    cut=c.analyze(changed)['conditional_cold']
    check('withdrawn C admission stops at _initterm_e before either callback', set(stops(cut))=={c.C_CALL} and stops(cut)[c.C_CALL]['import']==c.MS+'_initterm_e' and not cut['entered_first_callback_in_graph'])

    for va,r in [(c.ENTRY,c.CRT),(0x694d2f,0x694d31)]:
        reject('retarget matched control '+hex(va),site(va,target=r),'edge' if va==c.ENTRY else 'branch ledger target')
    reject('generated program seeded at CRT after security initialization',replace(e,program_entry=c.CRT),'entry or constructor policy')
    reject('omit security shadow edge', replace(e, edges=e.edges-{'{0x694faa,0x695766,0x694faf},'}),'call/frame edge')
    reject('incorrect SEH frame size',replace(e, edges={s.replace('::open,88,','::open,84,') if s.startswith('{0x694cf0,') else s for s in e.edges}),'call/frame edge')
    reject('C++ policy lifted',change(e,'policy',c.CPP_CALL,('crt.constructor_dispatch','reached')),'constructor policy')
    reject('C++ table given an ordinary call edge',replace(e,edges=e.edges|{'{0x694da1,0x69572e,0x694da6},'}),'constructor edge')
    reject('C++ dispatch relabelled as initializer',site(c.CPP_CALL,kind='initializer',reason=''),'hard denial')
    reject('direct jump to C thunk admitted',site(c.CSLOT,kind='branch'),'no direct thunk admission')
    reject('opaque pointer import given a synthetic success',change(site(stop_va,kind='service',reason=''),'services',stop_va,('invented',c.MS+'_encode_pointer')),'hard denial')
    reject('stale service remains at a stopped input',site(0x69579b,kind='stop',reason='blocked'),'service ledger/site disagreement')
    reject('wrong service at valid IAT slot',change(e,'services',0x694d27,('interlocked_exchange',c.K32+'InterlockedExchange')),'service binding')
    reject('generated branch arms reversed',change(e,'cases',0x694d2f,e.cases[0x694d2f].replace('0x694d49,0x694d31','0x694d31,0x694d49')),'branch statement')
    reject('invented C callback entry',change(e,'cases',c.C_CALL,e.cases[c.C_CALL].replace('0x695734','0x694ec8')),'call/source edge')
    reject('file padding mistaken for zero-fill',patch_section('.data',rsize=e.pe.sections['.data'][1]),'virtual-only')
    reject('only first byte of zero word mapped',patch_section('.data',vsize=c.LOCK-e.pe.sections['.data'][0]+1),'virtual-only')
    reject('writable C table',patch_section('.rdata',rights=0xc0000040),'table is not read only')
    reject('header read replayed at other address',replace(e,headers=e.headers[:-1]+((e.headers[-1][0],c.LOCK,4,0),)),'header fields')
    p=copy.copy(e.pe); slot=0x8a4534; p.imports=p.imports|{slot:c.MS+'_initterm'}
    reject('C and C++ helper import names swapped',replace(e,pe=p),'thunk import')
    for addr,off,message in [(0x694d1b,2,'byte witness'),(0x694d23,1,'byte witness'),(0x694d68,2,'byte witness')]:
        r=e.rows[addr]; mutated=bytearray(r.raw); mutated[off]^=1
        reject('changed TIB/atomic/state witness '+hex(addr),row(addr,raw=bytes(mutated)),message)
    for addr,index,operand,value,message in [(0x694d15,0,1,c.con(0x1c),'base/field load'),(0x694d25,0,0,c.reg(28),'PUSH'),
            (0x694d4c,0,0,c.ram(c.LOCK),'typed COPY'),(0x694d64,2,0,c.reg(4),'TEST/ZF'),(0x694d53,-1,0,c.ram(0x694d55),'raw/IR transfer')]:
        ops=copy.deepcopy(e.rows[addr].ops); ops[index][2][operand]=value
        reject('operand-only IR drift '+hex(addr),row(addr,ops=ops),message)
    reject('later write clobbers compared ZF',row(0x694d51,ops=e.rows[0x694d51].ops+[['COPY',c.reg(518,1),[c.con(0,1)]]]),'comparison/ZF')
    # Change real table words in a private raw-view overlay. All other input bytes stay intact.
    for i in range(3):
        p=copy.copy(e.pe); blob=bytearray(p.raw(0x8a68d4,12)); blob[i*4]^=4
        p.raw=lambda va,n,blob=bytes(blob): blob if (va,n)==(0x8a68d4,12) else e.pe.raw(va,n)
        reject('C slot mutation '+str(i),replace(e,pe=p),'slot order')
    p=copy.copy(e.pe); p.raw=lambda va,n: b'\x01\0\0\0' if (va,n)==(0x8a68e8,4) else e.pe.raw(va,n)
    reject('non-null TLS callback first slot',replace(e,pe=p),'TLS callback array')
    return {'scope':'Synthetic in-memory evidence mutations and graph controls; no guest or generated code executed.',
            'sites_sha256':e.digests['sites.tsv'],'controls':len(results),'results':results}


if __name__=='__main__':
    print(json.dumps(fixture_receipt(c.from_args(c.arguments())),indent=2))
