"""Static byte/IR/selector comparison for the alternate parent. No input imports."""
import argparse
import copy
import csv
import gzip
import hashlib
import io
import json
import struct
from pathlib import Path
import sys

# Only our own trusted comparator, never a module from the package or snapshot.
sys.path.insert(0, str(Path(__file__).resolve().parent))
from alternate_parent import certify_alternate

ROOT = Path('C:/Users/z/fun/Storm-Hawks-Skyrace')
SPANS = ((0x4015f3, 0x401616), (0x42f170, 0x42f1ab), (0x6233b0, 0x623417), (0x623e00, 0x623e56))
OWNERS = (0x4014b0, 0x42f170, 0x6233b0, 0x623e00)
sha = lambda data: hashlib.sha256(data).hexdigest()
serial = lambda data: sha(json.dumps(data, separators=(',', ':')).encode('ascii'))


def require(b, message):
    if not b:
        raise ValueError(message)


def pinned(path, expected):
    data = path.read_bytes()
    require(sha(data) == expected, str(path))
    return data


def inside(va):
    return any(lo <= va < hi for lo, hi in SPANS)


def evidence(root):
    w20 = root / 'runs/sho-window-contracts-913311e'
    w6 = root / 'runs/sho-init-913311e/export/indexed'
    path = w6 / 'sho.text.jsonl.gz'
    pinned(w20 / 'INDEX.json', '287953566e07e0acb30d3f7885dfba909a0d9a49a8e5db771d99e2962338304e')
    image = pinned(root / 'Storm Hawks Sky Race/dev/game/sho.exe', '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd')
    listing = pinned(path, 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a')
    widths = pinned(Path(str(path) + '.widths'), 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f')
    ix = pinned(Path(str(path) + '.tsv'), '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665')
    pe, = struct.unpack_from('<I', image, 60)
    n, = struct.unpack_from('<H', image, pe + 6)
    opt, = struct.unpack_from('<H', image, pe + 20)
    base, = struct.unpack_from('<I', image, pe + 24 + 28)
    sections = [(image[o:o+8].rstrip(b'\0').decode('ascii'), *struct.unpack_from('<4I', image, o+8), struct.unpack_from('<I', image, o+36)[0]) for o in range(pe+24+opt, pe+24+opt+40*n, 40)]

    def raw(va, size, expected_section):
        home = [(off + va-base-rva, flags, name) for name, vsize, rva, stored, off, flags in sections if base+rva <= va and va+size <= base+rva+min(vsize,stored)]
        require(len(home) == 1 and home[0][2] == expected_section and (home[0][1] & 0xc0000000) == 0x40000000, 'not uniquely RO: '+hex(va))
        off = home[0][0]
        return image[off:off+size]

    literal = raw(0x8ab010, 7, '.rdata')
    require(literal == b'Device\0' and raw(0x8ab009, 7, '.rdata') == literal and raw(0x8ab017, 1, '.rdata') == b'\0', 'literal, duplicate substring and pad')
    rows = {}
    for r in csv.DictReader(ix.decode('ascii').splitlines(), delimiter='\t'):
        band = int(r['band_va'], 16)
        if not any(lo < band+65536 and hi > band for lo, hi in SPANS):
            continue
        off, length = int(r['file_offset']), int(r['compressed_bytes'])
        start = pos = int(r['widths_offset'])
        for line in gzip.decompress(listing[off:off+length]).splitlines():
            end = pos + line.count(b'["space",')
            pc = int(line[1:line.index(b',')])
            if inside(pc):
                row = json.loads(line)
                require(pc not in rows, 'duplicate row')
                rows[pc] = [row, raw(pc,row[1],'.text').hex(), list(widths[pos:end]), pos]
            pos = end
        require(pos - start == int(r['widths_bytes']), 'selector length')
    for lo, hi in SPANS:
        q = lo
        for pc in sorted(p for p in rows if lo <= p < hi):
            require(pc == q, 'body hole'); q += rows[pc][0][1]
        require(q == hi, 'coverage')
    functions = pinned(root/'runs/sho-shutdown-913311e/export/functions.tsv', '77a2c180559b306e4f9a2ab7d7868cfa2be2a86d53078974cef1fb019e21d9bc')
    for (lo,hi), owner in zip(SPANS,OWNERS):
        home=[]
        for fn in csv.DictReader(io.StringIO(functions.decode('utf-8')),delimiter='\t'):
            for pair in filter(None,fn['inclusive_ranges'].split(';')):
                a,b=(int(k,16) for k in pair.split('-'))
                if a < hi and b >= lo: home.append((int(fn['entry_va'],16),a,b,fn['thunk']))
        require(len(home)==1 and home[0][0]==owner and home[0][1]<=lo and home[0][2]>=hi-1 and home[0][3]=='0', 'owner coverage')
    pinned(w20/'output/CharFlow/grants.tsv','0248174e09b6efc488ee1da0fdde7c4aff9d6b7cd415d00e30f9d0cdb972bf55')
    sites = pinned(w20/'generated/sites.tsv','6a1b64dd4dd371c00408546589f69f739f7b305e42ba81b0273b09a074e1a8c7')
    return rows, literal, sites


def ledger(sites, rows):
    site_digest, incoming = hashlib.sha256(), []
    original, bindings, special, ancestry = [], [], {}, []
    for line in io.BytesIO(sites):
        if not line.startswith(b'0x'): continue
        addr,n,_,owner,form,kind,target,reason=line.rstrip(b'\r\n').split(b'\t'); pc=int(addr,16)
        if 0x623e00 <= pc <= 0x623f11 or 0x88f100 <= pc <= 0x88f124:
            original.append(line.rstrip(b'\r\n')+b'\n')
        if owner==b'0x623e00' and kind in (b'bind', b'invoke'):
            bindings.append((pc,kind.decode()))
        if pc==0x623f00: special[pc]=(kind,reason)
        if target in (b'0x4014b0',b'0x42f170'):
            ancestry.append((pc,owner.decode(),int(n),kind.decode(),target.decode()))
        if inside(pc):
            require(rows[pc][0][1:3]==[int(n),form.decode()], 'sites/IR')
            if SPANS[1][0]<=pc<SPANS[1][1] or SPANS[2][0]<=pc<SPANS[2][1]: site_digest.update(line.rstrip(b'\r\n')+b'\n')
        if target and any(lo < int(target,16) < hi for lo,hi in SPANS[1:]):
            incoming.append((hex(pc),target.decode(),kind.decode()))
    return (site_digest.hexdigest(),incoming,sha(b''.join(original)),bindings,special,ancestry)


def check_ledger(x):
    alternate, incoming, original, bindings, special, ancestry=x
    require(alternate=='6584851f71bbcbe5dfbd8c59693a1b6a4e35fe65e54227165957e0424056d4f3','alternate ledger')
    require(incoming==[('0x6233db','0x623402','branch')],'alternate interior entry')
    require(original=='c12c55ec503ca0ab56065437e30d9d43316836a5fd87d12be0c37c145fc97206','original prefix')
    require(bindings==[(0x623e3e,'bind'),(0x623e4f,'invoke')] and special=={0x623f00:(b'stop',b'not-near-direct-call')}, 'slot authority')
    require(ancestry==[(0x401611,'0x4014b0',5,'call','0x42f170'),(0x694e24,'0x694ce9',5,'call','0x4014b0')], 'ordinary ancestor edges')


def ledger_controls(x):
    for i, label, replacement in [
        (0, 'altered caller kinds', '0'*64),
        (1, 'jump to PUSH EAX', x[1]+[('0x42f189','0x42f1a2','branch')]),
        (2, 'changed original allowed path', '0'*64),
        (3, 'second invoke', x[3]+[(0x623f00,'invoke')]),
        (3, 'other owner use', [(0x623e3e,'bind'),(0x623f00,'invoke')]),
        (4, 'directed second service', {0x623f00:(b'service',b'')}),
        (5, 'same owner, wrong ancestor site', [(0x401600,*x[5][0][1:]),x[5][1]]),
    ]:
        mutation=list(x);mutation[i]=replacement
        try:check_ledger(mutation)
        except ValueError as e: print('REJECT',label,'|',e)
        else:raise ValueError('accepted '+label)


def controls(rows, literal):
    """Mutate copies of static records, never machine state, operands or memory."""
    def change(pc, path, value):
        def apply(r):
            cell = r[pc]
            for key in path[:-1]: cell = cell[key]
            cell[path[-1]] = value
        return apply

    cases = [
        ('saved EBX/source', change(0x42f174, (0,3,0,2,0,1), 24)),
        ('null/higher arg', change(0x42f176, (0,3,0,2,0,1), 1)),
        ('neighboring literal', change(0x42f184, (0,3,0,2,0,1), 0x8ab011)),
        ('identical adjacent Device substring', change(0x42f184, (0,3,0,2,0,1), 0x8ab009)),
        ('null/lower arg', change(0x42f189, (0,3,0,2,0,1), 0xa0d160)),
        ('EAX partial push', change(0x42f1a2, (0,3,0,2,0,2), 2)),
        ('helper target', change(0x42f19d, (0,3,2,2,0,1), 0x623402)),
        ('caller resume', change(0x42f1a3, (0,3,1,2,2,1), 0x42f1a2)),
        ('alternate inner caller',change(0x42f1a3, (0,0),0x42f1bf)),
        ('WinMain local', change(0x401607, (0,3,0,2,1,1), 0xfffffa5c)),
        ('callee cleanup', change(0x42f1a8, (1,), '83c418')),
        ('literal producer selector', change(0x42f184, (2,), [4])),
        ('selector origin shift', change(0x42f19d, (3,), 38687)),
        ('typed global store width', change(0x42f196, (0,3,0,1,2), 4)),
        ('helper conditional bypass', change(0x6233db, (0,3,1,2,0,1), 0x623407)),
        ('helper result', change(0x623402, (0,3,0,2,0,1), 0xa67c0c)),
        ('EAX overlap AH', change(0x623407,(0,3,2,1), ['register',1,1])),
        ('EAX overlap AX', change(0x623412,(0,3,3,1), ['register',0,2])),
        ('EAX overlap AL read', change(0x62340b,(0,3,1,2,0), ['register',0,1])),
        ('helper RET byte', change(0x623416,(1,), 'cb')),
        ('helper RET selector', change(0x623416,(2,), [4])),
        ('local vs writable clone', change(0x4015f3,(1,), '8d8d5cfaffff')),
    ]
    for label, mutate in cases:
        mutant=copy.deepcopy(rows); mutate(mutant)
        try: certify_alternate(mutant,literal)
        except ValueError as error: print('REJECT',label,'|',error)
        else: raise ValueError('accepted '+label)
    for value in (b'Device', b'Devic\0\0', b'Device\0\0', b'Device/App\0', b'device\0'):
        try: certify_alternate(rows,value)
        except ValueError as error: print('REJECT',repr(value),'|',error)
        else: raise ValueError('accepted a changed literal')

def main():
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--root',type=Path,default=ROOT)
    cli.add_argument('--rows',action='store_true')
    cli.add_argument('--controls',action='store_true')
    cli.add_argument('--generated',type=Path,help='also check the candidate generated/sites.tsv, without executing it')
    a=cli.parse_args()
    rows,literal,sites=evidence(a.root)
    certify_alternate(rows,literal)
    facts=ledger(sites,rows);check_ledger(facts);site,incoming=facts[:2]
    if a.controls: controls(rows,literal);ledger_controls(facts)
    if a.generated: check_ledger(ledger((a.generated/'sites.tsv').read_bytes(),rows));print('candidate: static ledger matches')
    for (lo,hi),owner in zip(SPANS,OWNERS):
        body=[r for pc,r in sorted(rows.items()) if lo<=pc<hi]
        print(f'{lo:x}-{hi:x} owner={owner:x} instructions={len(body)} joined={serial(body)} IR={serial([r[0] for r in body])}');
        if a.rows:
            for row,raw,widths,offset in body: print(hex(row[0]),raw,widths,offset,row[2],json.dumps(row[3],separators=(',',':')))
    print('literal',literal.hex(),sha(literal),'caller/helper sites',site,'targeted interiors',incoming)


if __name__=='__main__':main()
