"""All fixtures are invented in memory; no client, run directory or post CLI is used."""
from copy import deepcopy
from dataclasses import replace
import json
from pathlib import Path
import struct
import sys

# The sibling verifier is authored, trusted Python, not a data input.
sys.path.insert(0,str(Path(__file__).resolve().parent))
import spans as s


def main():
    rejected=[]
    def reject(label,reason,f,*args):
        try:
            f(*args)
        except ValueError as ex:
            if str(ex)!=reason:
                raise RuntimeError(label+': wrong rejection: '+str(ex)) from ex
            rejected.append(label)
        else:
            raise RuntimeError(label+': accepted')
    # Unrelated imaginary file and virtual geometry. The raw section starts at a DIFFERENT
    # offset from its RVA; its final four virtual bytes have no corresponding file bytes.
    blob=bytearray(0x208); pe=0x40; opt=pe+24; section=opt+0xe0; base=0x120000; e=base+0x3000
    blob[:2]=b'MZ'; struct.pack_into('<I',blob,60,pe);blob[pe:pe+4]=b'PE\0\0'
    struct.pack_into('<HH',blob,pe+4,0x14c,1);struct.pack_into('<H',blob,pe+20,0xe0)
    struct.pack_into('<H',blob,opt,0x10b);struct.pack_into('<I',blob,opt+28,base)
    blob[section:section+8]=b'.text\0\0\0';struct.pack_into('<4I',blob,section+8,12,0x3000,8,0x200)
    struct.pack_into('<I',blob,section+36,0x60000020)
    blob[0x200:]=bytes.fromhex('aabbc5dc48fc3355'); peview=s.PEView(bytes(blob))
    mem=['LOAD',['unique',3,4],[['space','ram',0],['register',12,4]]]
    packets=[[e,[e,2,'FIRST',[mem]],'04','aabb'],[e+3,[e+3,2,'THIRD',[]],'','dc48']]
    first,last=[s.packet(q,'w46-trial',peview) for q in packets]
    old=s.Record([e+2,1,'MIDDLE',[mem]],'w42-listed',None,b'\xc5',b'\x08',0x202,17)
    spans=s.Spans([(e,e+5)]); rows=[first,old,last]; groups=s.union(spans,rows)
    data=s.provenance(groups); expected=(s.HEADER+f'{e:#x}\t{e:#x}\tw46-trial\t{e:#x}\taabb\t04\n{e+2:#x}\t{e:#x}\tw42-listed\t\tc5\t08\n{e+3:#x}\t{e:#x}\tw46-trial\t{e+3:#x}\tdc48\t\n'.encode('ascii'))
    s.require(data==expected and (first.physical,old.physical,last.physical)==(0x200,0x202,0x203),'synthetic geometry')
    reject('virtual tail incorrectly treated as raw bytes','ambiguous, virtual-only or cross-section PE interval',peview.slice,e+7,e+9)
    bad=deepcopy(packets[0]); bad[3]='aaba'; reject('altered packet literal','packet/PE literal mismatch',s.packet,bad,'w46-trial',peview)
    bad=deepcopy(packets[0]); bad[2]=''; reject('omitted width','wrong width tape extent',s.packet,bad,'w46-trial',peview)
    bad=deepcopy(packets[0]); bad[1][3][0][2][0][1]='register';reject('memory token replacement','memory operation/selector',s.packet,bad,'w46-trial',peview)
    reject('interior byte hole','not exact whole review span: '+hex(e),s.union,spans,[first,last])
    reject('overlap with a duplicate origin','overlap or empty row',s.union,spans,[first,old,replace(old,source='w46-trial',origin=e+2),last])
    reject('row crosses review end','partial span contact',s.union,s.Spans([(e,e+4)]),rows)
    reject('interval reaches into first row from before roster','partial span contact',spans.scope,e-1,e+1)
    spec={'ranges':[[e,e+3],[e+4,e+7]],'complete':False,'contained':False}
    clipped=[(e,e+2)]
    s.require(s.clip_body(e,e+2,spec,clipped)==[(e,e+3),(e+4,e+7)],'synthetic clipped body')
    reject('clipped footprint relabeled complete','signed clipped body/held distinction',s.clip_body,e,e+2,dict(spec,complete=True),clipped)
    reject('silent extension through omitted continuation','signed clipped body/held distinction',s.clip_body,e,e+2,spec,[(e,e+3)])
    reject('partial signed exterior contact','claimed outside-window footprint not fully reconciled',s.spill_rows,rows,e+2,e+4)
    before=s.Record([e,2,'BEFORE',[mem]],'w42-listed',None,b'\xaa\xbb',b'\x04',0x200,16)
    s.require(s.fragments([before,old])[0]['widths_offset']==16,'synthetic selector coordinates')
    reject('one-byte displacement in original sidecar','selector span discontinuity',s.fragments,[before,replace(old,tape=18)])
    unrelated=[e+5,1,'OUTSIDE',[mem,mem]]
    bandrows=b''.join(json.dumps(r).encode('ascii')+b'\n' for r in (first.row,old.row,last.row,unrelated))
    sidecar=b'\x07\x04\x08\x02\x06\x07'
    def reverse(total):
        return list(s.reverse_slices(bandrows,sidecar,1,total,e & ~65535,spans))
    offsets=[(r[0],w.hex(),pos) for r,w,pos in reverse(4)]
    s.require(offsets==[(e+3,'',3),(e+2,'08',2),(e,'04',1)],'right-anchored sidecar with two skipped suffix tags')
    reject('truncated signed band width extent','member tape underflow',reverse,3)
    reject('extra signed band width byte','member tape remainder',reverse,5)
    point=0x1600; dest=0x1515
    extra=s.Record([point,5,'CALL',[['CALL',None,[['ram',dest,4]]]]],'w42-trial',point,b'\xe8'+(dest-point-5).to_bytes(4,'little',signed=True),b'',0x800)
    s.require(s.branch_contact(extra,dest)=='CALL','synthetic literal contact')
    reject('altered displacement','request displacement',s.branch_contact,replace(extra,data=extra.data[:4]+b'\x00'),dest)
    reject('literal intact but typed target differs','request typed target',s.branch_contact,replace(extra,row=[point,5,'CALL',[['CALL',None,[['ram',dest+1,4]]]]]),dest)
    # Authenticated, but mutable, invented publication compared with the independent fixture.
    sites=('\t'.join(s.SITE_HEADER.split())+'\n'+''.join(f'{r.pc:#x}\t{len(r.data)}\t{len(r.row[3])}\t\t{r.row[2]}\tnative\t\t\n' for r in rows)).encode('ascii')
    loc=('entry\tend\tpc\tline\n'+''.join(f'{e:#x}\t{e+5:#x}\t{r.pc:#x}\t{10*i+1}\n' for i,r in enumerate(rows))).encode('ascii')
    m=dict(schema=1,scope='detached-mixed-only',runtime_authority=False,linked=False,predecessor_index=s.INDEX,roster=s.ROSTER,owners=s.OWNERS,trials=[x[-1] for x in s.TRANSACTIONS],entries=1,rows=3,files={'review.cpp':s.digest(b'fixt'), 'tables.tsv':s.digest(b'nil')})
    def compare(p=data,v=sites,l=loc,**change):
        fields=deepcopy(m);fields['files'].update({'provenance.tsv':s.digest(p),'sites.tsv':s.digest(v),'locations.tsv':s.digest(l)}); fields.update(change)
        s.validate_publication(p,v,l,json.dumps(fields).encode('ascii'),expected,groups,spans)
    compare()
    for label,wrong in [('unchanged count but swapped rows',b''.join([data.splitlines(True)[i] for i in (0,2,1,3)])),('invented listed owner',data.replace(b'w42-listed\t\t',b'w42-listed\t0x1\t')),('assigned to semantic entry rather than packet origin',data.replace(f'w46-trial\t{e+3:#x}'.encode(),f'w46-trial\t{e:#x}'.encode())),('same-cardinality valid but wrong selector',data.replace(b'\tc5\t08',b'\tc5\t04')),('CRLF instead of canonical LF',data.replace(b'\n',b'\r\n')),('changed instruction literal',data.replace(b'dc48',b'dc47'))]:
        reject(label,'ordered post provenance bytes',compare,wrong)
    reject('old site granted ownership','post site or group differs',compare,data,sites.replace(b'\t\tMIDDLE',b'\t0x1\tMIDDLE'))
    reject('location silently truncated','post site/location count',compare,data,sites,b''.join(loc.splitlines(True)[:-1]))
    for key,value in [('linked',True),('runtime_authority',True),('trials',list(reversed(m['trials'])))]:
        reject('manifest altered '+key,'post authority or provenance metadata',lambda: compare(**{key:value}))
    print(json.dumps({'accepted':['PE-to-row map','canonical independent provenance','clipped split footprint','original selector coordinates','typed/literal request contact','synthetic publication'],'rejected':rejected,'negative_count':len(rejected)},indent=2))


if __name__=='__main__':
    main()
