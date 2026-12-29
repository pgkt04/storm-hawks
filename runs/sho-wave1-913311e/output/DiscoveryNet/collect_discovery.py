"""Offline evidence collector. Reads a pinned PE, selected Git blobs and cached W0 tables as data."""
import argparse
import csv
import hashlib
import io
import json
import os
from pathlib import Path
import struct
import subprocess

from capstone import Cs, CS_ARCH_X86, CS_MODE_32

REV = '913311e027f30ba27b887cb5a66569b8ffe7329d'
SHA = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
DEV = 'Storm Hawks Sky Race/dev/'
EXE = DEV + 'game/sho.exe'
W0 = 'runs/sho-wave0-913311e/output'

# Instruction boundaries from targeted forward disassembly. Only relevant sites, not function bodies.
SITES = {
    'crt_and_property_map': '694d97 694d9c 694da1 69572e 891900 891905 490140 48fcac 48fcb8 48fd1f 48fd24 48fd2d 48fd5e 48fd6e 48fd95 48fda3',
    'script_init_job': '891920 891925 89192a 89192f 891934 65a6f1 65a6f5 65a709 65a712 65a506 65a513 65a59e 65a5a5 42f899 42f8a6 44cbcb 44cc2c 65ab79 65a771 65a789 65a791 65a7bc 65a7bf 657383 657387 6573b7 6573c0',
    'construction_inert_default': '48fb31 48fb4b 48fb52 48fb5b 48f92e 48f93d 48f949 48f94f 48f981 48f984 48f988 48f98d 48f998 48f99e 623fb5',
    'attribute_dispatch_and_gate': '48e78c 48e350 48e35d 48e380 48e38e 81a171 48fc43 48fc59 48fc63 48fc65 48fc6e 48f9c7 48f9ca 48f9d0 48f9d3 48f9d6',
    'endpoint': '48fa4f 48fa56 43dfb7 43dfb9 43dfba 43dfbe 43dfe6 43dfed 43dff7 7bfbcd 48fa5e 48fa5f 48fa60 43e02e 43e04b 43e071 43e0ad 48fa6a 48fa71 48fa73 48fa79 48fa7e 48fa8d 48fa93 48fa9b 48faa3 48faa6 48fadb 48fae0 48fae3 48faf7',
    'initial_broadcast': '48c4a7 48c4ca 48c4cc 48c4d1 48c4df 7cbd46 7cbd52 7cbd61 7cbd68 7cbd77 7b3906 7b390b 7b39b8',
    'tick_receive': '4016a4 42ae3d 42ae50 42ae53 621be1 621be8 490453 490457 490472 490477 490479 4901cd 4901d1 48c841 48c848 48c8c9 48c8d0 48c8d2 48c8d7 48c903 4901d6 4901d8 4901e5 490222 490236 4902a5',
    'details_and_probe': '4902e3 4902ea 49037c 48d159 4903a8 4903ad 4903c0 4903c6 4903d7 7be58b 7be792 7be097 7be0ad 7be0b3 7bc066 7bbc75 48d5ad 48d5b4 48d610 49048a 49048c 49048e 490492 49049f 4904b0',
    'disable_cleanup': '48f9db 48f9e5 48f9ea 48fa17 490023 49002d 490040 49006c 48ff34 48ff56 48ff85 48ff92',
    'probe_registration': '8903d6 8903e0 8903e5 490399 4903a0 4903a8',
    'different_startup_logger_same_sinks': '4267b3 43efd5 43efdb 43eff0 43ee9a 43eea3 43ef3c 7c24f8 7c2182 7c2193 7c05b7 7c05ec 7c05f8 7c0608 7cbfa5 7cbfbb 7cbfd3 7cc049 7cc052 7cc05d 7cc0de',
    'watcher_peer_check': '7b3b91 7b3d30',
}
POINTERS = '8a5528 8a552c 8cabe4 a0e11c a0e120 a0e15c a0e1dc 8b1c10 8b1c14 8c6500 8b1b24 8a86d4'
STRINGS = '8b1ce8 8ab228 8b1894 8b1878 8b1bec 8b1c04 8b1c4c 8b1c58 8b18a8 8b1c20 8b1c60 8b1c94 8b1cc4 8b1b70 8b1b30 8ae2a4 8cabf0 8cab48 8c6598 8ab088 8ac5c0 98a680 8abf78 98b1f8 98b708 98b1a8'
RELS = (0x48fb10, 0x48f900, 0x48fc40, 0x48f9c0, 0x48c460, 0x490450, 0x490170, 0x48d2d0)
# WS2_32 ordinal aliases reflect the conventional Winsock ABI, separate from actual import evidence.
THUNKS = {0x6958ee:'socket', 0x6958f4:'bind', 0x695900:'closesocket', 0x695906:'htons',
          0x69590c:'ioctlsocket', 0x695912:'setsockopt', 0x695918:'recvfrom',
          0x69591e:'WSASetLastError', 0x82ad9e:'sendto', 0x82adbc:'WSAStartup'}


class Image:
    def __init__(self, path):
        self.b = path.read_bytes()
        if hashlib.sha256(self.b).hexdigest() != SHA:
            raise ValueError('sho.exe identity mismatch; do not use these VAs')
        h = self.word(0x3c)
        op = h + 24
        self.base = self.word(op + 28)
        count = struct.unpack_from('<H', self.b, h + 6)[0]
        s = op + struct.unpack_from('<H', self.b, h + 20)[0]
        self.sections = {}
        for i in range(s, s + 40 * count, 40):
            name = self.b[i:i+8].split(b'\0')[0].decode()
            _, rva, size, raw = struct.unpack_from('<4I', self.b, i + 8)
            self.sections[name] = (self.base+rva, raw, size)
        self.imports = {}
        i = self.off(self.base + self.word(op + 104))
        while self.word(i + 12):
            ilt, _, _, name, iat = struct.unpack_from('<5I', self.b, i)
            dll = self.cstr(self.base + name)
            k = 0
            ptr = self.off(self.base + (ilt or iat))
            while (val := self.word(ptr + 4*k)):
                self.imports[self.base + iat + 4*k] = (dll, val & 65535 if val >> 31 else self.cstr(self.base + val + 2))
                k += 1
            i += 20
        self.cs = Cs(CS_ARCH_X86, CS_MODE_32)

    def off(self, va):
        return next(start + va - lo for lo,start,size in self.sections.values() if lo <= va < lo+size)

    def word(self, off):
        return struct.unpack_from('<I', self.b, off)[0]

    def cstr(self, va):
        i = self.off(va)
        return self.b[i:self.b.index(b'\x00', i, i + 512)].decode('ascii')

    def insn(self, va):
        i = self.off(va)
        _, _, m, a = next(self.cs.disasm_lite(self.b[i:i+15], va, 1))
        return [hex(va), hex(i), (m + ' ' + a).strip()]

    def evidence(self):
        sites = {g:[self.insn(int(x,16)) for x in xs.split()] for g,xs in SITES.items()}
        pointers = {hex(v): hex(self.word(self.off(v))) for v in map(lambda x:int(x,16), POINTERS.split())}
        strings = {hex(v):self.cstr(v) for v in map(lambda x:int(x,16), STRINGS.split())}
        imports = []
        for va, alias in THUNKS.items():
            i = self.off(va)
            if self.b[i:i+2] != b'\xff\x25':
                raise ValueError('not an absolute import thunk at ' + hex(va))
            slot = self.word(i+2)
            dll, ordinal = self.imports[slot]
            imports.append([hex(va), hex(slot), dll, ordinal, alias])
        lo, start, size = self.sections['.text']
        rels = {t:[] for t in RELS}
        for op, name in ((b'\xe8','call'), (b'\xe9','jmp')):
            i = start - 1
            while (i := self.b.find(op, i+1, start+size-4)) != -1:
                site = lo + i - start
                dest = (site + 5 + self.word(i+1)) & 0xffffffff
                if dest in rels:
                    rels[dest].append([hex(site), name])
        return {'sha256':SHA, 'base':hex(self.base), 'site_columns':['preferred_va','file_offset','instruction'],
                'sites':sites, 'dwords_by_va':pointers, 'selected_strings_by_va':strings,
                'import_columns':['thunk_va','iat_va','dll','observed_ordinal','conventional_alias'], 'imports':imports,
                'raw_text_rel32_candidates_by_target_not_all_callers':{hex(k):v for k,v in rels.items()}}


def scripts(repo):
    def git(*args, stdin=None):
        return subprocess.run(['git','--no-replace-objects','-C',str(repo),*args],input=stdin,stdout=subprocess.PIPE,
                              env={**os.environ,'GIT_NO_LAZY_FETCH':'1','GIT_OPTIONAL_LOCKS':'0','GIT_TERMINAL_PROMPT':'0'},
                              check=True, timeout=30).stdout
    tree = git('ls-tree','-rz','--full-tree',REV,'--',DEV+'res',DEV+'big_res_packed')
    rows = []
    for line in tree.split(b'\0'):
        if not line:
            continue
        head, path = line.split(b'\t',1)
        if path.endswith((b'.py', b'.pyc')):
            rows.append((head.split()[2],path.decode().removeprefix(DEV)))
    counts = {}
    hits = {'serverDiscovery':[], 'ServerDiscovery':[], 'changeNotifier':[]}
    controls = []
    for k in range(0,len(rows),32):
        group = rows[k:k+32]
        response = io.BytesIO(git('cat-file','--batch',stdin=b''.join(oid+b'\n' for oid,_ in group)))
        for oid,path in group:
            check, typ, size = response.readline().split()
            if check != oid or typ != b'blob':
                raise ValueError('missing pinned script blob')
            data = response.read(int(size))
            if len(data) != int(size) or response.read(1) != b'\n':
                raise ValueError('truncated pinned script blob')
            key = path.split('/')[0] + ':' + Path(path).suffix
            counts[key] = counts.get(key,0)+1
            for s, matched in hits.items():
                if (off := data.find(s.encode())) >= 0:
                    matched.append([path,hex(off)])
            if path in ('res/entities/client/Bitcasters/mode/Login.pyc','res/entities/client/ConnectionManager.pyc'):
                off = data.find(b'connectToBigWorld')
                controls.append({'path':path,'needle':'connectToBigWorld','first_raw_offset':hex(off) if off>=0 else None})
    return {'method':'Exact raw byte search in tracked .py and .pyc; not execution, dynamic names or proof of caller absence.',
            'counts_by_root_and_suffix':counts,'hits_path_first_offset':hits,'login_controls':controls}


def w0(repo):
    rows = {}
    for name, column in (('native-bindings.tsv','member'),('script-host-sites.tsv','attribute')):
        with (repo/W0/name).open(encoding='utf-8',newline='') as f:
            rows[name] = [row for row in csv.DictReader(f,delimiter='\t')
                          if row['module']=='BigWorld' and row[column]=='serverDiscovery']
    return rows


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('repo',type=Path)
    p.add_argument('output_json',type=Path)
    a = p.parse_args()
    result = {'revision':REV, 'client':EXE, 'pe':Image(a.repo/EXE).evidence(), 'script_scan':scripts(a.repo),
              'w0_exact_member_rows':w0(a.repo)}
    a.output_json.write_text(json.dumps(result,indent=2,sort_keys=True)+'\n',encoding='utf-8',newline='\n')


if __name__=='__main__':
    main()
