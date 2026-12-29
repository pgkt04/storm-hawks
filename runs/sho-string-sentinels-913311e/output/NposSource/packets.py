"""Reproduce the exact listing/selector/byte signatures of W38 positive proof packets."""
import csv
import gzip
import json
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
from evidence import EXPORT, ROOT, BASE, read, H, I, L, W, X, F

APP = [(0x401750, 0x40176e), (0x4017c0, 0x4017de), (0x401820, 0x40183d)]
START = [(0x8974b0,0x8974bd),(0x8974c0,0x8974ca),(0x8974d0,0x8974da),(0x8974f0,0x8978b5)]

def packets():
    image=read(ROOT/'Storm Hawks Sky Race/dev/game/sho.exe',I)
    listing=EXPORT/'indexed/sho.text.jsonl.gz'
    blob=read(listing,L); indices=read(listing.with_suffix('.gz.tsv'),X); widths=read(listing.with_suffix('.gz.widths'),W)
    bands={int(r['band_va'],16): r for r in csv.DictReader(indices.decode().splitlines(),delimiter='\t')}
    owners={int(r['entry_va'],16):r for r in csv.DictReader(read(EXPORT/'functions.tsv',F).decode().splitlines(),delimiter='\t')}
    out=[]
    for first,last in (*APP,*START):
        owner=owners[first]; assert owner['thunk']=='0'
        band=bands[first & ~65535]; at=int(band['file_offset']); packed=blob[at:at+int(band['compressed_bytes'])]; data=gzip.decompress(packed)
        begin=data.index(f'\n[{first},'.encode())+1
        stop=data.index(b'\n',data.index(f'\n[{last},'.encode(),begin)+1)+1
        lines=data[begin:stop]; rows=[json.loads(line) for line in lines.splitlines()]
        end=first; ranges=[[int(x,16) for x in rr.split('-')] for rr in owner['inclusive_ranges'].split(';')]
        for pc,n,form,ops in rows:
            assert pc==end and any(a<=pc and pc+n-1<=b for a,b in ranges);end=pc+n
        offset=int(band['widths_offset'])+data.count(b'["space",',0,begin);selectors=widths[offset:offset+lines.count(b'["space",')]
        if first in dict(APP) or first==0x8974b0:
            src=0 if first==0x8974b0 else 1
            pc=rows[src][0]; assert rows[src]==[pc,5,'MOV',[['COPY',['register',0,4],[['ram',0x8a434c,4]]]]]
            assert rows[src+1]==[pc+5,2,'MOV',[['LOAD',['unique',94720,4],[['space','ram',0],['register',0,4]]],['COPY',['register',4,4],[['unique',94720,4]]]]]
            if first in dict(APP):
                assert rows[-1][2]=='CALL' and rows[-1][3][0][2]==[['ram',0x8a4348,4]]
                assert any(row[2]=='PUSH' and row[3][0][2]==[['register',4,4]] for row in rows[src+2:-1])
        out.append([hex(first),hex(last),hex(end),len(rows),H(image[first-BASE:end-BASE]),H(lines),selectors.hex(),H(packed)])
    return out

if __name__=='__main__':
    print('first\tlast\tend\trows\traw_sha\tgraph_sha\tselectors\tband_sha')
    for row in packets(): print(*row,sep='\t')
