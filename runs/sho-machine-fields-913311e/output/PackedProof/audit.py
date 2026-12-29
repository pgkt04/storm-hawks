"""Static original MOVAPS census. Run from repository root with python -I -B."""
import csv
import gzip
import io
from hashlib import sha256
import json
from pathlib import Path
from struct import unpack_from


def checked(path, digest):
    data = Path(path).read_bytes()
    if sha256(data).hexdigest() != digest:
        raise ValueError(f'wrong input: {path}')
    return data


def section(image):
    pe, = unpack_from('<I', image, 0x3c)
    assert image[pe:pe+4] == b'PE\0\0'
    count, = unpack_from('<H', image, pe+6)
    optional_size, = unpack_from('<H', image, pe+20)
    optional = pe + 24
    assert unpack_from('<H', image, optional)[0] == 0x10b
    base, = unpack_from('<I', image, optional+28)
    for i in range(count):
        offset = optional + optional_size + i*40
        if image[offset:offset+8].rstrip(b'\0') == b'.text':
            size, rva, raw_size, ptr = unpack_from('<4I', image, offset+8)
            return base+rva, min(size, raw_size), ptr
    raise ValueError('missing text')


def rows(data):
    return csv.DictReader(io.TextIOWrapper(io.BytesIO(data), encoding='ascii', newline=''), delimiter='\t')


def main():
    original = 'runs/sho-init-913311e/export/indexed/sho.text.jsonl.gz'
    catalog = checked('runs/sho-gap-methods-913311e/generated/sites.tsv', '771f1b074e08983ab314e5b0155e9daae42fd4fd27a9008a1f26aaca881b267b')
    sites = {int(r['va'], 16):r for r in rows(catalog) if r['mnemonic']=='MOVAPS'}
    del catalog
    image = checked('Storm Hawks Sky Race/dev/game/sho.exe', '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd')
    base, size, ptr = section(image)
    regs = {r['name']:(int(r['offset'], 16),int(r['bytes'])) for r in rows(checked(original+'.registers.tsv','f55ddf30dea0278e2e7f678ef31e6e69b61ff152bd1d186a15e299e3696ce489'))}
    widths = checked(original+'.widths', 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f')
    listing = checked(original,'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a')
    cursor = 0
    memory, register = [], 0
    print('pc\tbytes\tform\tbase\tdisplacement\tdst\treg_write_dwords\twidth\towner\tprior')
    with gzip.GzipFile(fileobj=io.BytesIO(listing)) as stream:
        for line in stream:
            count = line.count(b'["space",')
            start, cursor = cursor, cursor + count
            if b',"MOVAPS",' not in line:
                continue
            pc,n,form,ops = json.loads(line)
            row = sites.pop(pc)
            assert (form,n,len(ops)) == (row['mnemonic'],int(row['size']),int(row['ops']))
            assert base <= pc and pc+n <= base+size
            raw = image[ptr+pc-base:ptr+pc-base+n]
            assert raw[:2] in (b'\x0f\x28', b'\x0f\x29')
            if raw[2] >= 192:
                assert n == 3 and count == 0 and row['kind']=='native'
                field, rm = raw[2] >> 3 & 7, raw[2] & 7
                dst, src = (field, rm) if raw[1] == 0x28 else (rm, field)
                expected = [['COPY',['register', *regs[f'XMM{dst}_D{k}']],
                             [['register', *regs[f'XMM{src}_D{k}']]]] for k in 'abcd']
                assert json.dumps(expected)==json.dumps(ops)
                register += 1
                continue
            mod, dst, rm = raw[2] >> 6, (raw[2] >> 3) & 7, raw[2] & 7
            assert raw[:2] == b'\x0f\x28' and ((mod==0 and rm in (0,6) and n==3) or (mod==1 and rm==6 and n==4))
            assert count == 1 and widths[start:cursor] == b'\x04'
            assert row['owner']=='' and row['kind']=='stop' and row['reason']=='sse-packed-memory'
            name = {0:'EAX',6:'ESI'}[rm]
            reg,width = regs[name]
            assert (reg,width)==(rm*4,4)
            addr = ['register',reg,4]
            d = int.from_bytes(raw[3:], 'little', signed=True)
            graph = []
            if mod:
                saved = ['unique',26112,4]
                graph.append(['INT_ADD',saved,[addr,['const',d % (1<<32),4]]]); addr = saved
            tmp, saved = ['unique',42496,16], ['unique',897024,16]
            graph.extend([['LOAD',tmp,[['space','ram',0],addr]], ['COPY',saved,[tmp]]])
            xmm = f'XMM{dst}'
            slot,wide = regs[xmm]
            assert wide == 16
            fields = range(slot,slot+16,4)
            graph.extend(['COPY',['register',field,4],[['unique',897024+field-slot,4]]] for field in fields)
            assert json.dumps(ops)==json.dumps(graph)  # bool and float are not integer nodes
            memory.append(pc)
            print(hex(pc),raw.hex(),form,name,d,xmm,','.join(map(hex,fields)),4,'-','sse-packed-memory',sep='\t')
    assert not sites and cursor==len(widths) and register==1335
    assert memory==[0x7fa999,0x7fa99c,0x7fa9a0,0x7fa9a4,0x7faa30]


if __name__ == '__main__':
    main()
