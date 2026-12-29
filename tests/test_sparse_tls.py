"""Synthetic raw/typed packet comparisons only; no target bytes, execution, or guest state."""
from copy import deepcopy
from hashlib import sha256
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/whole'))
import sparse_tls as tls


OWNER = 0x416120
INDEX = 0xa6b0f4
HEADER = b'pc\towner\tindex\tslot\tvector_reg\tindex_reg\tblock_reg\n'
RAM = ['space', 'ram', 0]


def reg(n, w=4):
    return ['register', n, w]


def temporary(n):
    return ['unique', n, 4]


def const(n):
    return ['const', n, 4]


def idx():
    return ('MOV', bytes.fromhex('a1 f4 b0 a6 00'), b'', [['COPY', reg(0), [['ram', INDEX, 4]]]])


def vector(r=4):
    raw = bytes.fromhex('648b0d2c000000') if r == 4 else bytes.fromhex('648b152c000000')
    addr, value = temporary(40192), temporary(94720)
    return ('MOV', raw, b'\x04', [['INT_ADD', addr, [reg(0x110), const(44)]],
                                  ['LOAD', value, [RAM, addr]], ['COPY', reg(r), [value]]])


def slot(v=4, d=24):
    raw = bytes([0x8b, d*2+4, 0x80+v//4])
    scaled, addr, val = temporary(27136), temporary(27648), temporary(94720)
    return ('MOV', raw, b'\x04', [['INT_MULT', scaled, [reg(0), const(4)]],
                                  ['INT_ADD', addr, [reg(v), scaled]], ['LOAD', val, [RAM, addr]],
                                  ['COPY', reg(d), [val]]])


def push(r):
    t = temporary(267520)
    return ('PUSH', bytes([0x50+r//4]), b'\x08', [['COPY', t, [reg(r)]],
                ['INT_SUB', reg(16), [reg(16), const(4)]], ['STORE', None, [RAM,reg(16),t]]])


def mov(d, s):
    return ('MOV', bytes([0x8b,0xc0+d*2+s//4]), b'', [['COPY',reg(d),[reg(s)]]])


def lea():
    t = temporary(26112)
    return ('LEA', b'\x8d\x78\x05', b'', [['INT_ADD',t,[reg(0),const(5)]],['COPY',reg(28),[t]]])


def packet(*records, first=OWNER):
    result = []
    for form, encoded, width, ops in records:
        result.append(([first, len(encoded), form, deepcopy(ops)], encoded, width))
        first += len(encoded)
    return result


class Layout:
    def __init__(self, packet, owner=OWNER):
        end = packet[-1][0][0]+packet[-1][0][1]
        self.rows = {owner: {'thunk':'0', 'inclusive_ranges':f'{owner:08x}-{end-1:08x}'}}
        self.owners = dict.fromkeys(range(owner, end), owner)
        self.thunks = set()

    def owner(self, pc):
        return self.owners.get(pc, 0)


def proof(window, layout=None, owner=OWNER, imports=None, denied=None):
    return tls.prove(window, owner, layout or Layout(window), imports or {}, denied or {})


def approval(*rows):
    return HEADER + b''.join(('\t'.join(map(hex, row))+'\n').encode('ascii') for row in rows)


class SparseTLSWindow(unittest.TestCase):
    def test_distinct_retirement_sites_both_definition_orders(self):
        cases = [([idx(),vector(),push(24),slot()], 1,0),
                 ([idx(),push(24),push(28),mov(28,4),vector(),slot()],4,0),
                 ([vector(),lea(),idx(),slot(d=0)],0,2),
                 ([idx(),mov(24,8),vector(8),slot(v=8,d=0)],2,0)]
        for parts,v,i in cases:
            w = packet(*parts)
            with self.subTest(first=w[0][0][2],middle=w[1][1]):
                self.assertEqual(proof(w), (w[v][0][0],OWNER,w[i][0][0],w[-1][0][0],
                                            parts[v][3][-1][1][1],0,parts[-1][3][-1][1][1]))

    def test_sparse_only_no_old_grant_or_double_definition(self):
        for parts in ([idx(),vector(),slot()], [vector(),idx(),slot()], [idx(),push(28),vector()],
                      [idx(),idx(),vector(),slot()], [vector(),vector(),idx(),slot()],
                      [idx(),vector(),slot(),slot()], [vector(),slot(),idx(),slot()]):
            with self.subTest(raw=[r[1].hex() for r in parts]):
                self.assertIsNone(proof(packet(*parts)))

    def test_partial_definitions_destroy_register_provenance(self):
        for encoded,d,s,w in [('8ac2',0,8,1),('8ae2',1,8,1),('668bc2',0,8,2),
                               ('8aca',4,8,1),('8aea',5,8,1),('668bca',4,8,2)]:
            # AL, AH, AX, CL, CH and CX are live byte ranges, not distinct SSA names.
            partial = ('MOV',bytes.fromhex(encoded),b'',[['COPY',reg(d,w),[reg(s,w)]]])
            with self.subTest(encoded=encoded):
                self.assertIsNone(proof(packet(idx(),vector(),partial,slot())))
        for d in (0,4):
            self.assertIsNone(proof(packet(idx(),vector(),mov(d,8),slot())))

    def test_intermediate_arbitrary_memory_and_control_never_become_a_stack_save(self):
        tmp = temporary(41728)
        arbitrary = ('MOV',b'\x89\x07',b'\x04', [['COPY',tmp,[reg(0)]],['STORE',None,[RAM,reg(28),tmp]]])
        call = ('CALL',b'\xe8\x00\x00\x00\x00',b'\x08',[
            ['INT_SUB',reg(16),[reg(16),const(4)]], ['STORE',None,[RAM,reg(16),const(OWNER+17)]],
            ['CALL',None,[['ram',OWNER+17,4]]]])
        branch = ('JMP',b'\xeb\x00',b'',[['BRANCH',None,[['ram',OWNER+14,4]]]])
        for middle in (arbitrary, call, branch, mov(16,8)):
            with self.subTest(raw=middle[1]):
                self.assertIsNone(proof(packet(idx(), vector(), middle, slot())))
                self.assertIsNone(proof(packet(vector(), middle, idx(), slot())))

    def test_push_must_use_identical_stack_address_value_width_and_bytes(self):
        def middle(raw=b'\x56', width=b'\x08', edit=None):
            form,_,_,ops = push(24)
            if edit:
                path, new = edit
                target = ops
                for index in path[:-1]:
                    target = target[index]
                target[path[-1]] = new
            return form, raw, width, ops
        for changed in (middle(raw=b'\x55'), middle(width=b'\x04'), middle(width=b''),
                        middle(edit=((0,2,0),reg(28))), middle(edit=((1,0),'INT_ADD')),
                        middle(edit=((1,2,1),const(8))), middle(edit=((1,1),reg(20))),
                        middle(edit=((2,2,1),reg(20))), middle(edit=((2,2,2),temporary(267524))),
                        middle(edit=((2,2,0),['space','register',0]))):
            with self.subTest(raw=changed[1],width=changed[2],ops=changed[3]):
                self.assertIsNone(proof(packet(idx(), vector(), changed, slot())))

    def test_encoding_and_selector_are_independent_witnesses(self):
        w = packet(idx(),vector(),push(24),slot())
        for k,encoded in [(0,bytes.fromhex('a1f5b0a600')), (1,bytes.fromhex('658b0d2c000000')),
                          (1,bytes.fromhex('648b152c000000')), (2,b'\x57'), (3,b'\x8b\x34\x41'),
                          (3,b'\x8b\x34\x82'), (3,b'\x8b\x2c\x81')]:
            changed = deepcopy(w)
            row, _, width = changed[k]
            changed[k] = row, encoded, width
            with self.subTest(raw=encoded):
                self.assertIsNone(proof(changed))
        for k,width in ((0,b'\x04'),(1,b''),(1,b'\x08'),(1,b'\x04\x04'),(2,b'\x04'),(3,b'\x08')):
            changed = deepcopy(w)
            row, encoded, _ = changed[k]
            changed[k] = row, encoded, width
            with self.subTest(site=k,width=width):
                self.assertIsNone(proof(changed))

    def test_nonmemory_interleaves_must_agree_with_their_raw_registers(self):
        for intermediate in (lea(),mov(24,8)):
            for t in ('raw','graph','sidecar'):
                form,raw,width,ops = deepcopy(intermediate)
                if t == 'raw':
                    raw = bytes((*raw[:-1],raw[-1]^1))
                elif t == 'graph':
                    ops[-1][1] = reg(4)
                else:
                    width = b'\x04'
                middle = form,raw,width,ops
                with self.subTest(form=form,corruption=t):
                    self.assertIsNone(proof(packet(vector(),middle,idx(),slot())))

    def test_graph_edges_not_just_opcode_or_mnemonic_counts(self):
        w = packet(idx(),vector(),push(24),slot())
        for k,path,new in [(0,(0,1),reg(0,2)), (0,(0,2,0),['ram',INDEX+4,4]),
                           (1,(0,2,0),reg(0x114)), (1,(0,2,1),const(40)), (1,(1,2,1),temporary(40196)),
                           (1,(2,2,0),temporary(94724)), (1,(2,1),reg(8)),
                           (3,(0,2,0),reg(8)), (3,(0,2,1),const(8)), (3,(1,2,0),reg(8)),
                           (3,(1,2,1),temporary(27140)), (3,(2,2,0),['space','unique',0]),
                           (3,(2,2,1),temporary(27652)), (3,(3,2,0),temporary(94724)), (3,(3,1),reg(24,2))]:
            changed = deepcopy(w)
            target = changed[k][0][3]
            for j in path[:-1]:
                target = target[j]
            target[path[-1]] = new
            with self.subTest(site=k, path=path):
                self.assertIsNone(proof(changed))
        changed = deepcopy(w)
        changed[2][0][3].append(['COPY',reg(0,1),[reg(8,1)]])
        self.assertIsNone(proof(changed))
        # Alias two complete typed temporary intervals, including a nonidentical partial overlap.
        for off in (27136,27138):
            changed = deepcopy(w)
            ops = changed[-1][0][3]
            ops[1][1] = ops[2][2][1] = temporary(off)
            self.assertIsNone(proof(changed))

    def test_no_owner_holes_thunks_gaps_or_policy_overlap(self):
        w = packet(idx(),vector(),push(24),slot())
        end = w[-1][0][0]+w[-1][0][1]
        for a in (OWNER,OWNER+1,w[1][0][0]+2,w[2][0][0],end-1):
            with self.subTest(address=hex(a)):
                layout = Layout(w)
                layout.owners[a] = 0
                self.assertIsNone(proof(w,layout))
                layout.owners[a] = OWNER+32
                self.assertIsNone(proof(w,layout))
                self.assertIsNone(proof(w,denied={a:'offline'}))
        layout = Layout(w)
        layout.thunks.add(OWNER)
        self.assertIsNone(proof(w,layout))
        layout = Layout(w)
        layout.rows[OWNER]['thunk'] = '1'
        self.assertIsNone(proof(w,layout))
        for a in (INDEX, INDEX+3):
            self.assertIsNone(proof(w, denied={a:'reserved'}))
        self.assertIsNone(proof(w, imports={INDEX:'fixture!iat'}))
        for delta in (-1,1):
            changed = deepcopy(w)
            changed[2][0][0] += delta
            self.assertIsNone(proof(changed))


class PrologueAndTLSRanges(unittest.TestCase):
    def test_only_single_verified_entry_save_can_precede_push_window(self):
        w = packet(push(4),idx(),push(24),vector(),slot())
        rows = {item[0][0]:item for item in w}
        first = w[1][0][0]
        self.assertTrue(tls._prefix(OWNER,first,rows,set(),{},{}))
        for targets,imports,denied in (({first},{},{}), (set(),{OWNER-2:'f!iat'},{}), (set(),{},{OWNER:'gate'})):
            self.assertFalse(tls._prefix(OWNER,first,rows,targets,imports,denied))
        self.assertFalse(tls._prefix(OWNER,first+1,rows,set(),{},{}))
        self.assertFalse(tls._prefix(OWNER,first,{},set(),{},{}))
        changed = dict(rows)
        row, encoded, _ = changed[OWNER]
        changed[OWNER] = row,encoded,b'\x04'
        self.assertFalse(tls._prefix(OWNER,first,changed,set(),{},{}))

    def test_existing_tls_object_ranges_are_not_imports_or_denied_addresses(self):
        w = packet(idx(),vector(),push(28),slot())
        for start,n in ((INDEX,4),(0x7ffde02c,4),(0x7ffdb000,4),(0x7ffda000,104)):
            with self.subTest(start=hex(start)):
                self.assertIsNone(proof(w,imports={start-3:'fixture!last-byte-overlaps'}))
                self.assertIsNone(proof(w,denied={start+n-1:'last-byte'}))
                self.assertIsNotNone(proof(w,imports={start-4:'fixture!outside-before'},denied={start+n:'outside-after'}))


class CanonicalTLSApproval(unittest.TestCase):
    def test_exact_seal_and_order_no_normalization(self):
        row1 = (OWNER+5,OWNER,OWNER,OWNER+13,4,0,24)
        row2 = (OWNER+69,OWNER+64,OWNER+64,OWNER+77,4,0,24)
        raw = approval(row1,row2)
        self.assertEqual(tls._selected(raw,sha256(raw).hexdigest()),[row1,row2])
        self.assertEqual(tls._selected(HEADER,sha256(HEADER).hexdigest()),[])
        for bad in (approval(row1,row1),approval(row2,row1),raw[:-1],raw+b'\n',raw.replace(b'\n',b'\r\n'),
                    raw.replace(b'\t',b',',1), raw.replace(b'\t0x18\n',b'\t0x018\n'),
                    raw.replace(b'\t0x0\t',b'\t0X0\t'),raw.replace(b'\t0x0\t',b'\t0\t')):
            with self.subTest(raw=bad), self.assertRaises(ValueError):
                tls._selected(bad,sha256(bad).hexdigest())
        with self.assertRaises(ValueError):
            tls._selected(raw,sha256(approval(row1)).hexdigest())


if __name__ == '__main__':
    unittest.main()
