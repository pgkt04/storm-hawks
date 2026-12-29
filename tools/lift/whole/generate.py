"""Produce an address-complete C++ client. Unknown effects are explicit instruction stops."""
import argparse
import csv
import gzip
import hashlib
import io
import json
import re
import sys
from bisect import bisect_left, bisect_right
from collections import Counter, defaultdict
from functools import lru_cache
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / 'offline'))
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'integer'))
sys.path.insert(0, str(Path(__file__).resolve().parent))
import emit as integer
import gap_packets
import image_data
import abi
import boot
import cpu_view
import flag_pair
import fp_register
import fp_arithmetic
import fp_compare
import status_shape
import lahf_shape
import control_word
import vfs_descriptor
import image_headers
import frame_rules
import module_flow
import carry_shapes
import rotate_shapes
import shift_shapes
import scalar_shape
import compare_shape
import convert_shape
import import_flow
import ldiv_calls
import storage_calls
import scale_call
import typed_windows
import window_calls
import period_calls
import tick_calls
import vector_calls
import limits_calls
import floor_calls
import crt_calls
import mutex_calls
import sync_calls
import thread_calls
import matrix_calls
import product_calls
import switch_calls
import npos_cells
import strchr_flow
import wide_shapes
import sqrt_shape
import store_integer_shape
import cmov_shape
import carry_ring_shape
import fi_shape
import log_constant_shape
import packed_move_shape
import aligned_move
import sparse_tls
import round_shape
import single_string_shape
import lock_shape
import packed_math_shape
import scan_swap_shape
import stamp_shape
import trunc_double_shape
import log_scale_shape
import trig_shape
import repe_cmpsb
import path_scope
import rep_string
import x87_shapes
import return_frame
import sse_lower
import thread_view
from pe_imports import Image
from emit import Refuse, require, stable

REPO = Path(__file__).resolve().parents[3]
METHODS = REPO / 'runs/sho-methods-913311e/approved'
SHUTDOWN = REPO / 'runs/sho-shutdown-913311e'
SCRIPT_OWNERS = REPO / 'runs/sho-script-owners-913311e'
BACKWARD = REPO / 'runs/sho-backward-methods-913311e'
PLAYER = REPO / 'runs/sho-player-method-913311e'
GAP_METHODS = REPO / 'runs/sho-gap-methods-913311e'
EXPORT = GAP_METHODS / 'export'
# Each overlay depends on its original manifest and independent delta receipt.
# These are distinct claims even when they reuse the same immutable listing.
OWNER_EVIDENCE = {
    METHODS / 'proposed.tsv': '01e2e89e5fa53140d91c05e735727f63cd324fa6e1d892e65b498779528ab1e1',
    METHODS / 'checks/verified-owners.json': '5151be54ddce1330960c0d33082ed686c070a6e65f508b8f158a45b5a663c6ec',
    SHUTDOWN / 'proposed.tsv': '18580b42148458a571888a0d1fe38304741e72552b3be8d4136ab6e421811839',
    SHUTDOWN / 'checks/verified-owners.json': '52aadb3bae6950d58972948dbef668cff38b018f874e83c2e5b88f5046efcd00',
    SCRIPT_OWNERS / 'proposed.tsv': '7661256bc2bdfaa731b28d04382c5febfb74b61d5c96310f01e250d2afddf2d0',
    SCRIPT_OWNERS / 'checks/preflight.json': 'c693d4582f8dc7e6d1991261ca41839bec0d2feca1afd2065e8ce054c8252f03',
    SCRIPT_OWNERS / 'checks/verified-owners.json': '03d13713e700be75acf652fd81a49b9d8612b855c058fa603523d4f3377ece3b',
    BACKWARD / 'proposed.tsv': 'f5a6ae7950cdb01c6dddd107125af74c2fdffaeabaf6727af30a4a1158a5d589',
    BACKWARD / 'checks/preflight.json': '35689f71ec386871bbb6091f9a43115a3c6407d9009fce7ab8875eb88f13228c',
    BACKWARD / 'checks/verified-owners.json': '18e6aef28d64a8b0618a354bf4ea6b1b4d77c4cc2a189fa362cf82c270fb6cb6',
    PLAYER / 'proposed.tsv': '0fcb09d9e4391f1089fb7ca1eb1fc44c3bc9010a53339459607cb3b8d816cfd4',
    PLAYER / 'checks/preflight.json': '47fa3dd874f81684806f99b7ccfee50531c8c5796df62dcbf3d8b5c6bc87a77d',
    PLAYER / 'checks/verified-owners.json': 'a5724fb143b09bb5faccb00ba23279df297b4f9e0927391ed6e80a631105adcf',
    GAP_METHODS / 'proposed.tsv': '70b600111846cff7e3b1849e49d911413c8178750607f093513853b24e471b38',
    GAP_METHODS / 'checks/preflight.json': 'ddf727bfb70dfc23ba90c85ec6e9c89083bdc6be4e77e3e709a8c4c8a535d9ba',
    GAP_METHODS / 'checks/verified-owners.json': 'acec80ec21f076856fd07a26756b983d41ad8a7382649bc96d4c701bfb123804',
    GAP_METHODS / 'seeds.tsv': '77b4dcdec2d24f6ce6af7f0ea3e14d5faf2c14579158f0778c26548f0bd2460f',
    GAP_METHODS / 'trial/index.json': '91634d9bc56176f075aa144647e80cca162e040d4ce44cc3210d34a16bf1ff3a',
    GAP_METHODS / 'trial/packets.jsonl': '6a599ebc6b562b6c35652bf8fa9233874650b5c42b3c0dab1767cde54456f1ed',
}
PRECISION = REPO / 'runs/sho-precision-913311e'
LIBRARIES = REPO / 'runs/sho-libraries-913311e'
PLATFORM = REPO / 'runs/sho-crt-edges-913311e'
WINDOWS = REPO / 'runs/sho-window-contracts-913311e'
OUTPUT = REPO / 'runs/sho-current-913311e/generated'
WINDOW_GRANTS = WINDOWS / 'output/CharFlow/grants.tsv'
NUMERIC_GRANTS = REPO / 'runs/sho-numeric-abi-913311e/approved.tsv'
CRT_GRANTS = REPO / 'runs/sho-aligned-storage-913311e/approved.tsv'
CRT_PIN = '5a3e48b7bc5e1a9508e312ceaef81362bbdba924db0b35febf93da2a8f165c84'
MUTEX_GRANTS = REPO / 'runs/sho-mutex-issuance-913311e/approved.tsv'
MUTEX_PIN = 'ebd0c7e905f76b926421661039653fe635c0eddae7e7c58d7c9aafd2426d2e64'
SYNC_GRANTS = REPO / 'runs/sho-sync-roots-913311e/approved.tsv'
SYNC_PIN = '72620b3e36768f735c41cbf772163c88fb5866272fe4e7a67da3a9ab5fa182f2'
THREAD_GRANTS = REPO / 'runs/sho-thread-values-913311e/approved.tsv'
THREAD_PIN = '055598f71787be3d9fe4c4b2e5b77a2ebbeb02a5494f32028f8925b9f65c6d91'
MATRIX_GRANTS = REPO / 'runs/sho-matrix-data-913311e/approved.tsv'
MATRIX_PIN = '77979a6cfa862ec8c6a88ece727e24ae5cec34678508c8e29980dd7871096230'
PRODUCT_GRANTS = REPO / 'runs/sho-matrix-product-913311e/approved.tsv'
PRODUCT_PIN = 'cbbb4c95609b5adf8d18a7b32778599f2c133afc9cbc0775682a323e0560acb8'
SWITCH_GRANTS = REPO / 'runs/sho-switch-data-913311e/approved.tsv'
SWITCH_PIN = 'f1f6d020467566f24c6891fee0a1233b23cdc22ac243a2029c091ce1a9ba6390'
NPOS_GRANTS = REPO / 'runs/sho-string-sentinels-913311e/approved.tsv'
NPOS_PIN = '444c7c8455ee507748b2592ec8fc1ba69fe620ad578bef77750c370bef86b5ba'
TLS_GRANTS = REPO / 'runs/sho-machine-fields-913311e/approved.tsv'
TLS_PIN = '43347ebff667c64209a56a5e1ba1bbd4bd7f43f3870c628a9837e13d97484235'
DIVISION_EVIDENCE = PLATFORM / 'output/LdivCalls/sites.tsv'
STRING_GRANTS = LIBRARIES / 'output/StringSlots/grants.tsv'
ALLOCATION_EVIDENCE = LIBRARIES / 'output/HeapReview/evidence.json'
PRECISION_SITES = PRECISION / 'output/PrecisionSites/receipt.json'
FLAG_EVIDENCE = PRECISION / 'output/FlagPair/receipt.json'
ENTRY = 0x694faa
BODY_LIMIT = 512
# The corrected listing and its owner map are a matched pair. Never accept arbitrary
# input bytes as C++ or trust an edited address manifest to grant new edges.
LISTING_SHA = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
FUNCTION_SHA = 'bf2fcabcbaf852dea279db0ddd1d25f03f2dd2ebfc1c7792e10b220d65610142'
STRING_SLOTS_SHA = 'f6f424a0fd259d54928d6966b61d792d5e57944814e31818f8ebac72dae1c5cb'
HEADER_PCS = frozenset({0x694ec8, 0x694ed7, 0x694edc, 0x694ee8, 0x694f12, 0x694f1d})
CHECKPOINT_SHA = '9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc'
LITERAL = re.compile(r'\b0x[0-9a-f]+u(?:ll)?\b')
SITES = 'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n'
FS_OFFSET = ['register', 0x110, 4]
ALLOWED = integer.ALLOWED | {'LEAVE'} | sse_lower.FORMS

# Each matcher consumes either the exact instruction slice or the pinned image.
# Keep the dispatch and warm-cache dependencies in one place.
SLICE_MATCHERS = (control_word, status_shape, fp_compare, fp_arithmetic, sqrt_shape, store_integer_shape,
                  wide_shapes, cmov_shape, carry_ring_shape, fi_shape, log_constant_shape, packed_move_shape,
                  round_shape, single_string_shape, lock_shape, packed_math_shape, scan_swap_shape, stamp_shape,
                  trunc_double_shape, log_scale_shape, trig_shape)
IMAGE_MATCHERS = (lahf_shape, carry_shapes, rotate_shapes, shift_shapes, scalar_shape, compare_shape, convert_shape)
SLICE_LOWER = {form: module.lower for module in SLICE_MATCHERS for form in module.FORMS}
IMAGE_LOWER = {form: module.lower for module in IMAGE_MATCHERS for form in module.FORMS}
require(len(SLICE_LOWER.keys() | IMAGE_LOWER.keys()) ==
        sum(len(module.FORMS) for module in (*SLICE_MATCHERS, *IMAGE_MATCHERS)), 'ambiguous instruction matcher')


def digest(data):
    return hashlib.sha256(data).hexdigest()


class Layout:
    def __init__(self, rows):
        self.rows = {}
        intervals = []
        self.thunks = set()
        for row in rows:
            owner = int(row['entry_va'], 16)
            spans = integer.bounds(row)
            require(owner not in self.rows and any(a <= owner < b for a, b in spans), 'invalid-entry')
            require(sum(b - a for a, b in spans) == int(row['body_byte_count']), 'invalid-owner-size')
            intervals.extend((a, b, owner) for a, b in spans)
            self.rows[owner] = row
            if row['thunk'] == '1':
                self.thunks.add(owner)
        self.intervals = sorted(intervals)
        self.starts = [a for a, _, _ in self.intervals]
        end = integer.TEXT[0]
        for lo, hi, _ in self.intervals:
            require(end <= lo < hi <= integer.TEXT[1], 'overlapping-or-invalid-extent')
            end = hi

    def owner(self, pc):
        i = bisect_right(self.starts, pc) - 1
        if i < 0 or pc >= self.intervals[i][1]:
            return 0
        return self.intervals[i][2]


def direct_target(ops):
    if ops and ops[-1][0] in ('CALL', 'BRANCH', 'CBRANCH'):
        inputs = ops[-1][2]
        if inputs and inputs[0][0] == 'ram':
            return inputs[0][1]
    return None


class Instruction(integer.Lower):
    def read(self, node):
        if node == FS_OFFSET:
            return 'exception_list_address'
        return super().read(node)



def import_names(image):
    pe = Image(image)
    require(pe.base + pe.entry_rva == ENTRY, 'PE-entry-mismatch')
    return {pe.base + item['iat_rva']: f"{item['module']}!{item['symbol']}" for item in pe.imports()}


def static_import(ops, slots):
    if len(ops) < 2 or ops[-1][0] not in ('CALLIND', 'BRANCHIND'):
        return None
    # The linked program never resolves the pointer. Naming a constant IAT
    # reference is a diagnostic only, not permission to call through it.
    opcode, out, inputs = ops[0]
    if (opcode == 'COPY' and out and out[0] == 'unique' and len(inputs) == 1
            and inputs[0][0] == 'ram' and inputs[0][2] == 4 and ops[-1][2] == [out]
            and not any(dest == out for _, dest, _ in ops[1:-1])):
        return slots.get(inputs[0][1])
    return None


def import_value(ops, slots):
    # Guest IAT words are zero, not addresses. An ordinary load would retire
    # successfully with a value that the import never had.
    for opcode, out, inputs in ops:
        nodes = [(node[1], node[2]) for node in inputs if node[0] == 'ram']
        if opcode == 'LOAD' and inputs[1][0] == 'const':
            nodes.append((inputs[1][1], out[2]))
        for address, size in nodes:
            for slot in range(address & -4, address + size, 4):
                if slot in slots:
                    return slots[slot]
    return None


def flag_masks(export, layout, image, focus):
    raw = FLAG_EVIDENCE.read_bytes()
    require(digest(raw) == 'f677061103bd32f23c502a10fc75449c74fa29143a805dd5940881ba85fd6797', 'flag proof identity')
    entries = [int(r['owner'], 16) for r in json.loads(raw)['bodies'] if r['status'] == 'proved']
    ranges = {va: integer.bounds(layout.rows[va]) for va in entries if focus is None or focus == va}
    masks = {}
    for entry, rows in integer.gather(export / 'indexed', ranges):
        # The dispatcher admits no computed transfers. Direct external entry into
        # the middle of a proof is separately rejected during site emission.
        known, why = flag_pair.plan(entry, rows, lambda pc, n: image[pc-integer.BASE:pc-integer.BASE+n])
        require(known and not why, 'flag proof failed: ' + why)
        masks.update(known)
    return ranges.keys(), masks


class Operations:
    """Share generated instruction semantics across addresses; immediates stay at each call site."""
    def __init__(self):
        self.functions = {}
        self.declarations = {}

    def lower(self, row, target, header=False):
        va, size, form, ops = row
        branch = form in integer.CONDITIONS or form == 'JMP'
        if branch:
            expect = 'BRANCH' if form == 'JMP' else 'CBRANCH'
            require(target is not None and ops[-1][0] == expect, 'indirect-or-local-branch')
        if form in sse_lower.FORMS:
            statements = sse_lower.lower(form, ops)
        else:
            if any(FS_OFFSET in inputs for _, _, inputs in ops):
                field = thread_view.thread_operand(size, form, ops)
                require(field and field.supported, 'unknown-thread-field')
            lower = Instruction(va, size, form)
            integer.lower_ops(lower, ops, target if branch else None)
            lower.retire()
            statements = lower.code[3:]
            if branch:
                statements.append('return taken;' if lower.condition else 'return true;')
        return self.intern(size, form, statements, branch, header)

    def intern(self, size, form, statements, branch=False, header=False, *, owns_step=False):
        params = {}

        def parameter(m):
            return params.setdefault(m[0], 'p' + str(len(params)))

        body = LITERAL.sub(parameter, '\n    '.join(statements))
        step = '' if owns_step else ('HeaderStep' if header else 'Step')
        # Preserve dotted instruction names in the ledger, not in C++ identifiers.
        token = form.replace('.', '_')
        name = f'op_{token}_{digest(f"{size}:{step}:{body}".encode())[:16]}'
        result = 'bool' if branch else 'void'
        sign = f'{result} {name}(Client& m,u32 pc' + ''.join(f',Word {n}' for n in params.values()) + ')'
        setup = f'{step} s(m,pc,{size});\n    ' if step else ''
        source = f'{sign} {{\n    {setup}{body}\n}}\n'
        require(self.functions.setdefault(name, source) == source, 'instruction-symbol-collision')
        self.declarations[name] = sign + ';\n'
        return name, ''.join(',' + value for value in params)


class Compiler:
    def __init__(self, layout, image, denied, imports, *, services=None, frames=None, stubs=None, command=None, slots=None):
        self.layout, self.image, self.denied = layout, image, denied
        self.policy, self.guarded = sorted(denied), set()
        self.imports = imports
        self.services = services or {}
        self.frames = frames or {}
        self.effects = []
        self.stubs = stubs or {}
        self.tls = {}
        self.no_return = {}
        self.flag_owners, self.flag_masks = (), {}
        self.tls_covered = set()
        self.command = command
        self.slots = slots or {}
        self.slots_used = set()
        self.module_uses = None
        self.scoped_imports = {}
        self.bound_calls = {}
        self.switches = {}
        self.npos = {}
        self.divisions = {}
        self.path_scope = None
        self.mapped_header = set()
        self.ops = Operations()
        self.calls = []
        self.kinds, self.stops = Counter(), Counter()
        self.owners = defaultdict(lambda: [0, 0, 0, 0])
        self.blocks, self.gaps = [], []
        self.code, self.prototypes = [], set()
        self.used = set()
        self.next_pc, self.open_owner, self.length = integer.TEXT[0], None, 0
        self.terminated = False
        self.sites = io.StringIO()
        self.sites.write(SITES)
        self.lower_cached = lru_cache(maxsize=32768)(self._lower)

    def _lower(self, shape, header):
        # This key excludes the PC. Site-relative transfers are emitted separately.
        size, form, ops = json.loads(shape)
        target = direct_target(ops)
        try:
            require(form in ALLOWED, 'instruction:' + form)
            require(bool(ops) or form == 'NOP', 'no-pcode')
            name, args = self.ops.lower((0, size, form, ops), target, header)
            return name, args, ''
        except Refuse as exc:
            return '', '', str(exc)

    def stop(self, va, size, form, ops, why):
        self.stops[why] += 1
        # All operations, including operands that cannot yet be represented by
        # integer::Step, remain on the stopped instruction's generated line.
        raw = json.dumps(ops, ensure_ascii=True, separators=(',', ':'))
        return 'stop', f'return stop({va:#x},{json.dumps(form)},{json.dumps(why)}); // {raw}', why

    def instruction(self, row, owner, target, shape, widths):
        va, size, form, ops = row
        resume = va + size
        try:
            require(va not in self.denied, self.denied.get(va, 'offline-policy'))
            if va in self.slots:
                grant = self.slots[va]
                line = import_flow.lower(row, self.image[va - integer.BASE:resume - integer.BASE], grant, integer.RAM)
                self.slots_used.add(va)
                return grant['role'], line, ''
            if va in self.switches:
                jump = switch_calls.match(self.switches, row, owner, self.image, self.layout, widths)
                require(jump is not None, 'unverified indexed branch')
                return 'switch', jump, ''
            if va in self.bound_calls:
                match, selected, effect, symbol = self.bound_calls[va]
                require(match(selected, row, owner, self.image, self.layout, widths) == effect,
                        'unverified scoped call identity')
                self.effects.append((va, effect, symbol))
                return 'service', f'local_call(m,{va:#x},Service::{effect});', ''
            if form in ('CALL', 'JMP'):
                external = static_import(ops, self.imports)
                if external is not None:
                    effect = abi.match(self.image, row, self.layout, self.services)
                    if external == module_flow.FILENAME and module_flow.match(self.module_uses, row, owner, self.image):
                        effect = 'module_file_name'
                    if effect is None and va in self.scoped_imports:
                        match, sites = self.scoped_imports[va]
                        effect = match(sites, row, owner, self.image, self.layout, widths)
                    if effect is None and va in path_scope.USES:
                        effect = path_scope.match(self.path_scope, row, owner, self.image)
                    if effect is None and external == ldiv_calls.IMPORT:
                        effect = ldiv_calls.service(row, owner, self.divisions, integer.RAM)
                    if effect:
                        self.effects.append((va, effect, external))
                        return 'service', f'local_call(m,{va:#x},Service::{effect});', ''
                    raise Refuse('import:' + external)
            elif va == self.command:
                require(size == 5 and form == 'MOV' and
                        ops == [['COPY', ['register', 0, 4], [['ram', abi.COMMAND_SLOT, 4]]]], 'wrong-data-load')
                return 'data', f'load_command_cell(m,{va:#x});', ''
            elif va in self.npos:
                require(npos_cells.match(self.npos, row, owner, self.image, self.layout, widths),
                        'unverified npos data load')
                return 'data', f'load_npos_cell(m,{va:#x});', ''
            elif (value := import_value(ops, self.imports)) is not None:
                raise Refuse('import-value:' + value)
            if form in ('CALL', 'RET'):
                _, edge = integer.transfer(va, size, form, ops, owner, self.image)
                if edge is None:
                    amount = int.from_bytes(self.image[va - integer.BASE + 1:resume - integer.BASE], 'little') if size == 3 else 0
                    return 'ret', f'return ret(m,{va:#x},{size},{amount});', ''
                require(target in self.layout.rows, 'call-unresolved-entry')
                if target in self.no_return:
                    raise Refuse(self.no_return[target])
                require(target not in self.denied, 'call-offline-boundary')
                if va in self.stubs:
                    thunk, effect, external = self.stubs[va]
                    require(target == thunk, 'mismatched-thunk')
                    self.effects.append((va, effect, external))
                    return 'service', f'local_call(m,{va:#x},Service::{effect});', ''
                if abi.initializer(self.image, owner, edge, self.imports, self.layout):
                    self.calls.append(edge)
                    return 'initializer', f'return initialize_c(m,{owner:#x},{va:#x},{target:#x},{resume:#x});', ''
                require(target not in self.layout.thunks, 'call-thunk')
                require(self.layout.owner(resume) == owner and owner != 0, 'call-unowned-resume')
                self.calls.append(edge)
                return 'call', f'return call(m,{owner:#x},{va:#x},{target:#x},{resume:#x});', ''
            if form == repe_cmpsb.FORM:
                return 'branch', repe_cmpsb.lower(row, owner, self.image), ''
            if form in rep_string.FORMS:
                require(self.layout.owner(resume) == owner, 'rep-string-cross-owner-exit')
                raw = self.image[va-integer.BASE:resume-integer.BASE]
                return 'branch', rep_string.lower(row, raw, widths, owner), ''
            if form in flag_pair.FORMS:
                try:
                    stmt = flag_pair.lower(row, self.image[va-integer.BASE:resume-integer.BASE], widths, self.flag_masks)
                except flag_pair.Refuse as error:
                    raise Refuse(str(error)) from error
                name, args = self.ops.intern(size, form, [stmt], owns_step=True)
            elif form == cpu_view.FORM:
                require(cpu_view.match(row, self.image, integer.BASE, widths), 'cpu-signature')
                stmt = 'guest_cpuid(m,pc,m.flag_profile);'
                name, args = self.ops.intern(size, form, [stmt], owns_step=True)
            elif va in self.tls:
                name, args = self.ops.intern(size, form, boot.tls_ops(row, self.image, widths, self.tls[va]))
                self.tls_covered.add(va)
            elif va == 0x401527 and 0x4014fb in self.scoped_imports:
                # Retain the generated dword store; carry its independently
                # validated resource receipt only on successful retirement.
                require(owner == window_calls.OWNER and form == 'MOV' and size == 3 and widths == b'\x04',
                        'cursor-store-shape')
                lower = Instruction(va, size, form)
                integer.lower_ops(lower, ops, None)
                lower.retire()
                statements = ['window_store::validate(m,s,pc);', *lower.code[3:], 'm.window->field_stored=true;']
                name, args = self.ops.intern(size, form, statements)
            elif form == 'MOVAPS' and widths:
                # Register copies have no RAM selector and keep their existing lowering.
                raw = self.image[va-integer.BASE:resume-integer.BASE]
                name, args = self.ops.intern(size, form, aligned_move.lower(row, raw, widths))
            elif form in SLICE_LOWER:
                raw = self.image[va-integer.BASE:resume-integer.BASE]
                name, args = self.ops.intern(size, form, SLICE_LOWER[form](row, raw, widths))
            elif form in IMAGE_LOWER:
                name, args = self.ops.intern(size, form, IMAGE_LOWER[form](row, self.image, widths))
            elif (form in fp_register.FORMS and size == 2 and
                  fp_register.applies(form, raw := self.image[va-integer.BASE:resume-integer.BASE])):
                name, args = self.ops.intern(size, form, fp_register.lower(row, raw, widths))
            elif form in boot.X87:
                name, args = self.ops.intern(size, form, boot.scalar_ops(row, self.image, widths))
            else:
                name, args, why = self.lower_cached(shape, va in HEADER_PCS)
                require(not why, why)
                if va in HEADER_PCS:
                    self.mapped_header.add(va)
            call = f'{name}(m,{va:#x}{args})'
            if form in integer.CONDITIONS or form == 'JMP':
                destination = self.layout.owner(target)
                if destination != owner:
                    require(form == 'JMP' and owner and destination == target and target not in self.layout.thunks
                            and target not in self.denied, 'out-of-body-branch')
                self.prototypes.add(name)
                return 'branch', f'return branch({destination:#x},{target:#x},{resume:#x},{call});', ''
            self.prototypes.add(name)
            return 'native', call + ';', ''
        except Refuse as exc:
            return self.stop(*row, str(exc))

    def close_block(self):
        if self.open_owner is None:
            return
        if not self.terminated:
            self.code.append(f'return {{{self.open_owner:#x},{self.next_pc:#x}}};\n')
        self.code.append('default: return stop(pc,"dispatch","unaligned instruction");\n}\n}\n')
        self.blocks[-1][1] = self.next_pc
        self.open_owner = None

    def add(self, va, line, widths=None):
        comma = line.index(b',')
        shape = b'[' + line[comma + 1:].rstrip()
        size, form, ops = json.loads(shape)
        require(integer.TEXT[0] <= self.next_pc <= va and 1 <= size <= 15 and
                va + size <= integer.TEXT[1], 'instruction-overlap')
        require(all(0x20 <= ord(c) <= 0x7e for c in form), 'invalid-mnemonic')
        owner = self.layout.owner(va)
        require(self.layout.owner(va + size - 1) == owner, 'instruction-straddles-owner')
        first = bisect_left(self.policy, va)
        for checkpoint in self.policy[first:bisect_left(self.policy, va + size, first)]:
            require(checkpoint == va, f'offline-policy-inside-instruction:{checkpoint:#x}')
            self.guarded.add(va)
        if self.next_pc != va:
            self.close_block()
            self.gaps.append((self.next_pc, va))
        if self.open_owner != owner or va == owner or self.length == BODY_LIMIT:
            self.close_block()
            role = 'fn' if va == owner else ('part' if owner else 'orphan')
            symbol = f'{role}_{va:08x}'
            self.blocks.append([va, 0, owner, symbol])
            self.open_owner, self.length = owner, 0
            if owner:
                label = re.sub(r'[^A-Za-z0-9_.:@?$-]', '_', self.layout.rows[owner]['name'])
                self.code.append(f'// {label} (entry {owner:#x})\n')
            self.code.append(f'Transfer {symbol}([[maybe_unused]] Client& m,u32 pc) {{\nswitch(pc) {{\n')
        target = direct_target(ops)
        kind, statement, reason = self.instruction((va, size, form, ops), owner, target, shape, widths)
        if kind in ('call', 'branch') and target != owner:
            destination = self.layout.owner(target)
            require(destination not in self.flag_owners or destination in (owner, target), 'entry into flag proof')
        va_str = hex(va)
        self.code.append(f'case {va_str}:\n// guest {va_str} size={size} ops={len(ops)} kind={kind}\n{statement}\n')
        self.sites.write(f'{va_str}\t{size}\t{len(ops)}\t{hex(owner) if owner else ""}\t{form}\t{kind}\t'
                         f'{hex(target) if target is not None else ""}\t{reason}\n')
        self.kinds[kind] += 1
        values = self.owners[owner]
        values[0] += 1
        values[1] += len(ops)
        values[2] += int(kind == 'stop')
        values[3] += size
        self.terminated = kind not in ('native', 'service', 'data', 'bind', 'invoke')
        self.length += 1
        self.next_pc = va + size

    def end_band(self):
        self.close_block()
        self.used.update(self.prototypes)
        decls = ''.join(self.ops.declarations[s] for s in sorted(self.prototypes))
        text = '#include "repe_cmpsb.hpp"\n#include "string_step.hpp"\n#include "service.hpp"\n#include "text_calls.hpp"\nnamespace whole {\n' + decls + ''.join(self.code) + '}\n'
        self.prototypes.clear()
        self.code.clear()
        return text.encode('ascii')

    def functions(self):
        fields = [*next(iter(self.layout.rows.values())), 'instructions', 'ops', 'stops']
        buf = io.StringIO()
        writer = csv.writer(buf, delimiter='\t', lineterminator='\n')
        writer.writerow(fields)
        starts = {a for a, _, owner, _ in self.blocks if a == owner}
        for va, row in self.layout.rows.items():
            n, ops, stops, size = self.owners[va]
            require(va in starts and n and size == int(row['body_byte_count']), f'incomplete-body:{va:#x}')
            writer.writerow([*row.values(), n, ops, stops])
        return buf.getvalue().encode()

    def program(self, entry, storage):
        require(entry in self.layout.rows, 'unknown PE entry')
        text = ['#include "service.hpp"', 'namespace whole {']
        text.extend(storage_calls.emit_rules(storage))
        text.extend(f'Transfer {name}(Client&,u32);' for _, _, _, name in self.blocks)
        text.append('static constinit const Block blocks[] = {')
        text.extend(f'{{{lo:#x},{hi:#x},{owner:#x},&{name}}},' for lo, hi, owner, name in self.blocks)
        text.append('};')
        text.append(f'static constinit const std::array<CallEdge,{len(self.calls)}> edges{{{{')
        attached = set()
        helpers = {rule[0] for rule in self.frames.values()}
        for a, b, c in self.calls:
            spec = ''
            if a in self.frames:
                target, kind, count, site, partner = self.frames[a]
                require(b == target, 'frame-helper-binding')
                spec = f',FrameAction::{kind},{count},{site:#x},{partner:#x}'
                attached.add(a)
            else:
                require(b not in helpers, 'unpaired-frame-helper-call')
            text.append(f'{{{a:#x},{b:#x},{c:#x}{spec}}},')
        require(attached == set(self.frames), 'frame-call-not-generated')
        text.extend(['}};', f'static constinit const Program client{{{entry:#x},blocks,edges}};',
                     'const Program& program() { return client; }', '}'])
        return ('\n'.join(text) + '\n').encode('ascii')

    def kernels(self):
        groups = defaultdict(list)
        for name in sorted(self.used):
            groups[name[-16]].append(self.ops.functions[name])
        for key, bodies in sorted(groups.items()):
            yield key, ('#include "header_access.hpp"\n#include "cpu_view.hpp"\n#include "scalar_service.hpp"\n'
                        '#include "carry_ops.hpp"\n#include "integer_rotate.hpp"\n#include "double_shift.hpp"\n'
                        '#include "float_convert.hpp"\n#include "wide_integer.hpp"\n#include "conditional_move.hpp"\n'
                        '#include "window_store.hpp"\n#include "string_step.hpp"\n'
                        '#include "packed_move.hpp"\n#include "carry_ring.hpp"\n'
                        '#include "locked_word.hpp"\n#include "scan_swap.hpp"\n#include "time_stamp.hpp"\n'
                        '#include "trunc_double.hpp"\n#include "packed_math.hpp"\n'
                        '#include "compare_service.hpp"\n#include "lahf.hpp"\nnamespace whole {\n'
                        + ''.join(bodies) + '}\n').encode('ascii')

    def unlisted_policy(self):
        return [va for va in self.policy if va not in self.guarded]

    def finish_gaps(self):
        if self.next_pc < integer.TEXT[1]:
            self.gaps.append((self.next_pc, integer.TEXT[1]))
        for va in self.unlisted_policy():
            require(any(a <= va < b for a, b in self.gaps), f'offline-policy-not-enforced:{va:#x}')
        rows = ['start\tend_exclusive\tbytes\tsha256']
        data = bytearray()
        for a, b in self.gaps:
            raw = memoryview(self.image)[a-integer.BASE:b-integer.BASE]
            rows.append(f'{a:#x}\t{b:#x}\t{len(raw)}\t{digest(raw)}')
            data.extend(raw)
        return ('\n'.join(rows) + '\n').encode('ascii'), data


def commit_output(path, contents):
    path.parent.mkdir(parents=True, exist_ok=True)
    return stable(path, contents)


def security_stops(path):
    data = path.read_bytes().replace(b'\r\n', b'\n')
    require(digest(data) == CHECKPOINT_SHA, 'offline policy does not match the reviewed checkpoint set')
    return {int(r['primary_va'], 16): 'offline:' + r['id']
            for r in csv.DictReader(io.StringIO(data.decode('ascii')), delimiter='\t')
            if r['image'] == 'sho' and r['if_presented'] in ('gated', 'unsupported')}


def hash_file(path):
    with path.open('rb') as f:
        return hashlib.file_digest(f, 'sha256').hexdigest()


def generation_inputs(export, image, policy):
    # Runtime headers are ordinary CMake dependencies. Only re-emit when a
    # translator input changes, never just because the host implementation did.
    modules = [integer, image_data, abi, frame_rules, sse_lower, thread_view, return_frame, import_flow,
               boot, x87_shapes, image_headers, repe_cmpsb, rep_string, boot.tls_shape, flag_pair, cpu_view, vfs_descriptor,
               module_flow, fp_register, *SLICE_MATCHERS, *IMAGE_MATCHERS, path_scope, ldiv_calls, storage_calls,
               scale_call, typed_windows, window_calls, period_calls, tick_calls, vector_calls, strchr_flow,
               limits_calls, floor_calls, crt_calls, mutex_calls, sync_calls, thread_calls,
               matrix_calls, product_calls, switch_calls, npos_cells, gap_packets, aligned_move, sparse_tls]
    tools = [Path(__file__), DIVISION_EVIDENCE, *storage_calls.LEDGERS, WINDOW_GRANTS, NUMERIC_GRANTS,
             CRT_GRANTS, MUTEX_GRANTS, SYNC_GRANTS, THREAD_GRANTS, MATRIX_GRANTS, PRODUCT_GRANTS, SWITCH_GRANTS, NPOS_GRANTS,
             TLS_GRANTS, *(Path(m.__file__) for m in modules),
             Path(integer.__file__).with_name('dup_load.py'), *OWNER_EVIDENCE, METHODS / 'export/method_outcomes.tsv',
             Path(__file__).resolve().parents[2] / 'offline/pe_imports.py', abi.SERVICES,
             frame_rules.LEDGER, PRECISION_SITES, FLAG_EVIDENCE, ALLOCATION_EVIDENCE,
             export.parent / 'output/ImportStubs/sites.tsv',
             export.parent / 'output/DataImport/receipt.json', STRING_GRANTS,
             export / 'indexed/sho.text.jsonl.gz.widths',
             export / 'indexed/sho.text.jsonl.gz.tsv', export / 'indexed/index.json',
             export.parent / 'output/TlsShape/operands.tsv', REPO / 'tools/ghidra_listing.py']
    return {'client': digest(image), 'functions': hash_file(export / 'functions.tsv'),
            'listing': hash_file(export / 'indexed/sho.text.jsonl.gz'), 'policy': hash_file(policy),
            'compiler': {p.relative_to(REPO).as_posix(): hash_file(p) for p in tools}}


def current(destination, inputs):
    cache = destination / 'generated.json'
    if not cache.is_file():
        return False
    try:
        receipt = json.loads(cache.read_bytes())
    except (json.JSONDecodeError, UnicodeDecodeError):
        return False
    if not isinstance(receipt, dict) or receipt.get('inputs') != inputs:
        return False
    files = receipt.get('files')
    required = {'program.json', 'sources.cmake', 'image_data.cpp', 'link_symbols.txt', 'program.cpp',
                'functions.tsv', 'sites.tsv', 'gaps.tsv', 'services.tsv', 'switches.tsv', 'image_data.json', 'unlisted.bin',
                'guest_command.hpp', 'observed_header_fields.hpp', 'vfs_bootstrap_catalog.hpp'}
    if not isinstance(files, dict) or not required <= files.keys():
        return False
    for name, expected in files.items():
        path = destination / name
        if (not path.is_file() or not path.resolve().is_relative_to(destination.resolve())
                or hash_file(path) != expected):
            return False
    program = json.loads((destination / 'program.json').read_bytes())
    return set(program['sources']) == {name for name in files if name.endswith('.cpp')}


def select_command(destination, files, space):
    # The command profile is the only input to this header. A profile switch
    # must not relower a million instructions or rewrite any shared band.
    header = boot.command_header(space)
    name = 'guest_command.hpp'
    files[name] = digest(header)
    return commit_output(destination / name, header)


def bind_selected(compiler, module, ledger, pin, export, focus):
    # Keep focused generation local. Never infer a grant from the import or
    # owner alone; collect() verifies every selected literal window and width.
    raw = ledger.read_bytes()
    require(digest(raw) == pin, 'unreviewed site-specific service ledger')
    rows = {int(row['pc'], 16): row for row in csv.DictReader(io.StringIO(raw.decode('ascii')), delimiter='\t')}
    if focus is not None:
        rows = {pc: row for pc, row in rows.items() if int(row['owner'], 16) == focus}
        if not rows:
            return
    sites = module.collect(export, compiler.image, compiler.layout, compiler.imports, compiler.denied, raw, pin)
    require(rows.keys() <= sites.keys() and (focus is not None or sites.keys() == rows.keys()),
            'selected service windows differ from ledger')
    require(rows.keys().isdisjoint(compiler.bound_calls), 'overlapping selected import calls')
    for pc, row in rows.items():
        symbol = compiler.imports[int(row['slot'], 16)]
        compiler.bound_calls[pc] = module.match, sites, row['service'], symbol


def numeric_bindings(export, image, layout, imports, denied, focus):
    # Successful window recognition is not authority. Intersect it with the
    # independently screened caller tuples; no ceil or initializer is approved.
    if focus is not None and focus not in limits_calls.OWNERS and focus not in floor_calls.OWNERS:
        return {}
    raw = NUMERIC_GRANTS.read_bytes()
    require(digest(raw) == 'a12a3568a4d15535e82b725ae31365e1ca1b9a4f34c2281505e0462b017d2ab1',
            'unreviewed scalar return callers')
    evidence, selected, bindings = {}, {}, {}
    for row in csv.DictReader(io.StringIO(raw.decode('ascii')), delimiter='\t'):
        pc, owner, resume, slot = (int(row[k], 16) for k in ('pc', 'owner', 'resume', 'slot'))
        if focus is not None and owner != focus:
            continue
        module = floor_calls if row['target'] else limits_calls
        if module not in evidence:
            evidence[module] = module.collect(export, image, layout, imports, denied)
            selected[module] = {}
        item = evidence[module].get(pc)
        if module is floor_calls:
            require(item and item.target == int(row['target'], 16) and resume == pc+5, 'floor provider')
            name, symbol = item.service, item.symbol
        else:
            require(item and resume == pc+6, 'limits provider')
            symbol, name = limits_calls.PROVIDERS[slot]
        require(item[:2] == (owner, slot) and row['service'] == name and imports.get(slot) == symbol and
                pc not in bindings and pc not in denied and layout.owner(resume) == owner, 'numeric caller')
        selected[module][pc] = item
        bindings[pc] = module.match, selected[module], name, symbol
    return bindings


def merge_packets(stream, widths, extra):
    """Merge by VA, consuming original selectors only for original records."""
    inserts = iter(extra)
    pending = next(inserts, None)
    cursor = 0
    for line in stream:
        pc = int(line[1:line.index(b',')])
        while pending is not None and pending[0] < pc:
            yield pending
            pending = next(inserts, None)
        end = cursor + line.count(b'["space",')
        yield pc, line, widths[cursor:end]
        cursor = end
    require(cursor == len(widths), 'wrong selector count')
    # Every approved gap lies strictly before the final base record. The
    # compiler independently rejects overlapping, duplicate or split sites.
    require(pending is None, 'unconsumed supplemental instruction')


def emit(destination, export, image, denied, focus=None, *, space=boot.DEFAULT_SPACE):
    require(digest(image) == integer.IMAGE, 'incorrect image')
    table = (export / 'functions.tsv').read_bytes()
    require(digest(table) == FUNCTION_SHA, 'incorrect body map')
    for source, expected in OWNER_EVIDENCE.items():
        require(hash_file(source) == expected, f'unreviewed owner evidence: {source}')
    layout = Layout(csv.DictReader(io.StringIO(table.decode('utf-8')), delimiter='\t'))
    imports = import_names(image)
    rules = frame_rules.collect(export, layout) if focus is None else {}
    stubs = abi.memory_sites(export.parent / 'output/ImportStubs/sites.tsv', image, layout, imports)
    precision, terminal = abi.precision_sites(PRECISION_SITES, image, layout, imports)
    stubs.update(precision)
    stubs.update(abi.allocation_sites(ALLOCATION_EVIDENCE, image, layout, imports))
    storage = storage_calls.load(image, layout, imports, denied, stubs)
    if focus is None or focus == scale_call.OWNER:
        scale_call.bind(export, image, layout, imports, denied, stubs)
    command = abi.command_load(export.parent / 'output/DataImport/receipt.json', image, layout, imports)
    services = abi.table(imports)
    slots = import_flow.plan((STRING_GRANTS).read_bytes(), STRING_SLOTS_SHA,
                             image, layout, imports, services)
    if focus is None or focus == strchr_flow.ENTRY:
        slash = strchr_flow.collect(export, image, layout, imports, denied, WINDOW_GRANTS.read_bytes())
        require(slots.keys().isdisjoint(slash), 'duplicate sealed service site')
        slots.update(slash)
    compiler = Compiler(layout, image, denied, imports, services=services, frames=rules, stubs=stubs,
                        command=command, slots=slots)
    for module, owners in ((window_calls, (window_calls.OWNER,)), (vector_calls, (vector_calls.OWNER,)),
                           (period_calls, (period_calls.WINMAIN, period_calls.CONFIG)), (tick_calls, (tick_calls.CONFIG,))):
        if focus is None or focus in owners:
            sites = module.collect(export, image, layout, imports, denied)
            require(compiler.scoped_imports.keys().isdisjoint(sites), 'conflicting site-specific contracts')
            compiler.scoped_imports.update((pc, (module.match, sites)) for pc in sites)
    compiler.bound_calls = numeric_bindings(export, image, layout, imports, denied, focus)
    for module, ledger, pin in ((crt_calls, CRT_GRANTS, CRT_PIN), (mutex_calls, MUTEX_GRANTS, MUTEX_PIN),
                                (sync_calls, SYNC_GRANTS, SYNC_PIN), (thread_calls, THREAD_GRANTS, THREAD_PIN),
                                (matrix_calls, MATRIX_GRANTS, MATRIX_PIN), (product_calls, PRODUCT_GRANTS, PRODUCT_PIN)):
        bind_selected(compiler, module, ledger, pin, export, focus)
    bound = compiler.bound_calls.keys()
    require(bound.isdisjoint(compiler.scoped_imports) and bound.isdisjoint(stubs) and bound.isdisjoint(slots),
            'conflicting site-specific service')
    selected = {pc: item[2] for pc, item in compiler.bound_calls.items()}
    compiler.tls = boot.tls_sites(export.parent / 'output/TlsShape/operands.tsv', layout)
    tls_rows = TLS_GRANTS.read_bytes()
    require(digest(tls_rows) == TLS_PIN, 'unreviewed sparse TLS windows')
    if focus is None or any(int(r['owner'], 16) == focus for r in
                            csv.DictReader(tls_rows.decode('ascii').splitlines(), delimiter='\t')):
        sparse = sparse_tls.collect(export, image, layout, imports, denied, tls_rows, TLS_PIN)
        require(compiler.tls.keys().isdisjoint(sparse), 'conflicting TLS windows')
        compiler.tls.update(sparse)
    if focus is not None:
        compiler.tls = {pc: site for pc, site in compiler.tls.items() if layout.owner(pc) == focus}
    compiler.no_return = terminal
    compiler.divisions = ldiv_calls.approved(DIVISION_EVIDENCE.read_bytes(), image, layout, imports)
    if focus is None or any(use.owner == focus for use in module_flow.USES):
        compiler.module_uses = module_flow.collect(export, image, layout, imports, denied)
    if focus is None or any(use.owner == focus for use in path_scope.USES.values()):
        compiler.path_scope = path_scope.collect(export, image, layout, imports, denied)
    compiler.flag_owners, compiler.flag_masks = flag_masks(export, layout, image, focus)
    npos_rows = NPOS_GRANTS.read_bytes()
    require(digest(npos_rows) == NPOS_PIN, 'unreviewed npos cells')
    if focus is None or any(p.owner == focus for p in npos_cells.PACKETS.values()):
        cells = npos_cells.collect(export, image, layout, imports, denied, npos_rows, NPOS_PIN)
        compiler.npos = cells if focus is None else {pc: r for pc, r in cells.items() if r[0] == focus}
        require(all(pc != command and pc not in slots and pc not in bound and owner not in compiler.flag_owners
                    for pc, (owner, _, _) in compiler.npos.items()), 'conflicting npos data load')
    # These are literal data records in immutable, unlisted gaps. No text page
    # is mapped; even a valid index may only select a recorded same-owner case.
    switch_rows = SWITCH_GRANTS.read_bytes()
    require(digest(switch_rows) == SWITCH_PIN, 'unreviewed switch manifest')
    if focus is None or any(int(r['owner'], 16) == focus for r in
                            csv.DictReader(switch_rows.decode('ascii').splitlines(), delimiter='\t')):
        switches = switch_calls.collect(export, image, layout, imports, denied, switch_rows, SWITCH_PIN)
        compiler.switches = switches if focus is None else {pc: r for pc, r in switches.items() if r[0] == focus}
        require(all(owner not in compiler.flag_owners for owner, _, _ in compiler.switches.values()),
                'indexed transfer conflicts with a linear flag proof')
    # No changes to the indexed original listing, band hashes or selector
    # offsets. An entire supplemental body, never a partial range, is selected.
    roster = GAP_METHODS / 'proposed.tsv'
    raw = roster.read_bytes()
    extra = ()
    if focus is None or any(int(r['entry'], 16) == focus for r in
                            csv.DictReader(raw.decode('ascii').splitlines(), delimiter='\t')):
        extra = gap_packets.load(GAP_METHODS, raw, OWNER_EVIDENCE[roster], image, focus=focus)
    source = export / 'indexed/sho.text.jsonl.gz'
    widths = (export / 'indexed/sho.text.jsonl.gz.widths').read_bytes()
    require(digest(widths) == boot.WIDTH_SHA, 'memory-selector-widths')
    cursor = 0
    writes, paths, hashes = 0, [], {}

    def put(rel, contents):
        nonlocal writes
        writes += commit_output(destination / rel, contents)
        hashes[rel] = digest(contents)
        if rel.endswith('.cpp'):
            paths.append(rel)

    if focus is not None:
        require(focus in layout.rows, 'focus must be a known function entry VA')
        row = layout.rows[focus]
        bands = {key * integer.BAND for start, end in integer.bounds(row)
                 for key in range(start // integer.BAND, (end - 1) // integer.BAND + 1)}
        with source.open('rb') as data:
            require(hashlib.file_digest(data, 'sha256').hexdigest() == LISTING_SHA, 'incorrect P-Code')
        if extra:
            for pc, line, selectors in extra:
                require(layout.owner(pc) == focus, 'supplemental preview owner mismatch')
                compiler.add(pc, line, selectors)
        else:
            with (export / 'indexed/sho.text.jsonl.gz.tsv').open(encoding='ascii') as src:
                offsets = {int(r['band_va'], 16) // integer.BAND: int(r['widths_offset'])
                           for r in csv.DictReader(src, delimiter='\t')}
            active = None
            for pc, line in integer.listing(export / 'indexed', bands):
                if pc // integer.BAND != active:
                    active = pc // integer.BAND
                    cursor = offsets[active]
                end = cursor + line.count(b'["space",')
                if layout.owner(pc) == focus:
                    compiler.add(pc, line, widths[cursor:end])
                cursor = end
        require({pc: name for pc, name, _ in compiler.effects if pc in selected} == selected,
                'incomplete focused caller proof')
        count, ops, stops, size = compiler.owners[focus]
        require(size == int(row['body_byte_count']), 'incomplete preview')
        require(compiler.tls_covered == compiler.tls.keys(), 'incomplete TLS preview')
        require(compiler.kinds['switch'] == len(compiler.switches), 'incomplete indexed branch preview')
        require(compiler.kinds['data'] == len(compiler.npos) + (layout.owner(command) == focus),
                'incomplete data import preview')
        writes += commit_output(destination / 'observed_header_fields.hpp', image_headers.generate(image).encode('ascii'))
        sample = compiler.end_band() + b''.join(blob for _, blob in compiler.kernels())
        writes += commit_output(destination / f'{focus:08x}.cpp', sample)
        return dict(entry=hex(focus), instructions=count, ops=ops, explicit_stops=stops,
                    reasons=compiler.stops, preview_only=True), writes

    with source.open('rb') as data:
        require(hashlib.file_digest(data, 'sha256').hexdigest() == LISTING_SHA, 'incorrect P-Code')
        data.seek(0)
        band = None
        with gzip.GzipFile(fileobj=data, mode='rb') as stream:
            for pc, line, selectors in merge_packets(stream, widths, extra):
                key = pc & -integer.BAND
                if key != band and band is not None:
                    put(f'bands/{band:08x}.cpp', compiler.end_band())
                band = key
                compiler.add(pc, line, selectors)
        require(band is not None, 'empty listing')
        put(f'bands/{band:08x}.cpp', compiler.end_band())
    require(compiler.kinds['switch'] == len(compiler.switches), 'missing indexed branch')
    put('switches.tsv', switch_rows)
    put('sites.tsv', compiler.sites.getvalue().encode('ascii'))
    put('functions.tsv', compiler.functions())
    with io.StringIO() as names:
        names.writelines(f'{block[3]}\n' for block in compiler.blocks)
        names.writelines(f'{name}\n' for name in sorted(compiler.used))
        put('link_symbols.txt', names.getvalue().encode('ascii'))
    put('program.cpp', compiler.program(ENTRY, storage))
    require(compiler.mapped_header == HEADER_PCS, 'missing PE header sites')
    require(compiler.tls_covered == compiler.tls.keys(), 'incomplete TLS lowering')
    require(compiler.kinds['initializer'] == 1 and compiler.kinds['data'] == 1 + len(compiler.npos),
            'missing initializer or data import')
    require(all(compiler.stops[reason] == 1 for reason in terminal.values()), 'unaccounted non-returning call')
    require(compiler.slots_used == slots.keys(), 'incomplete string slot coverage')
    require({pc for pc, name, _ in compiler.effects if name == 'long_divide'} == compiler.divisions.keys(),
            'incomplete division contract coverage')
    require({pc for pc, name, _ in compiler.effects if name == 'module_file_name'} == module_flow.BY_PC.keys(),
            'module path closed proof missing')
    require(stubs.keys() <= {pc for pc, _, _ in compiler.effects}, 'incomplete thunk coverage')
    scoped = {pc: item[2] for pc, item in window_calls.CALLS.items()}
    scoped.update((pc, item.service) for pc, item in (period_calls.CALLS | tick_calls.CALLS).items())
    scoped[vector_calls.SITE] = 'move_secure'
    scoped.update(selected)
    require({pc: name for pc, name, _ in compiler.effects if pc in scoped} == scoped,
            'incomplete scoped service proof')
    require({pc: name for pc, name, _ in compiler.effects if pc in path_scope.USES} ==
            {pc: use.service for pc, use in path_scope.USES.items()}, 'path flow proof missing')
    put('observed_header_fields.hpp', image_headers.generate(image).encode('ascii'))
    writes += select_command(destination, hashes, space)
    catalog = vfs_descriptor.produce('header', vfs_descriptor.LocalGit()).encode('ascii')
    require(digest(catalog) == '8ff4f2cce3c2c678688e9e146d49bcc323541f2d89e4e8e8fe7ace6ad6ca6520', 'catalog mismatch')
    put('vfs_bootstrap_catalog.hpp', catalog)
    service_rows = ['va\tservice\timport'] + [f'{pc:#x}\t{effect}\t{name}' for pc, effect, name in compiler.effects]
    put('services.tsv', ('\n'.join(service_rows) + '\n').encode('ascii'))
    metadata = image_data.generate(image, destination)
    hashes['image_data.cpp'] = metadata['source_sha256']
    hashes['image_data.json'] = hash_file(destination / 'image_data.json')
    for key, contents in compiler.kernels():
        put('operations/' + key + '.cpp', contents)
    gaps, raw_gaps = compiler.finish_gaps()
    put('gaps.tsv', gaps)
    put('unlisted.bin', raw_gaps)
    counts = list(compiler.owners.values())
    stats = dict(image=integer.IMAGE, listing=LISTING_SHA, entry=hex(ENTRY), functions=len(layout.rows),
                 instructions=sum(compiler.kinds.values()), ops=sum(r[1] for r in counts),
                 decoded_bytes=sum(r[3] for r in counts), unlisted_bytes=len(raw_gaps), gaps=len(compiler.gaps),
                 orphan_instructions=compiler.owners[0][0], blocks=len(compiler.blocks),
                 instruction_bodies=len(compiler.used), kinds=compiler.kinds,
                 verified_frame_edges=len(compiler.frames), local_effects=len(compiler.effects),
                 offline_unlisted=[hex(va) for va in compiler.unlisted_policy()],
                 functions_with_stops=sum(bool(compiler.owners[a][2]) for a in layout.rows),
                 stops=dict(compiler.stops.most_common()), sources=paths + ['image_data.cpp'])
    require(stats['decoded_bytes'] + len(raw_gaps) == integer.TEXT[1] - integer.TEXT[0], 'coverage hole')
    put('program.json', (json.dumps(stats, indent=2) + '\n').encode())
    cmake = ['set(WHOLE_SOURCES'] + [f'  "${{CMAKE_CURRENT_LIST_DIR}}/{p}"' for p in stats['sources']]
    put('sources.cmake', ('\n'.join(cmake + [')']) + '\n').encode())
    return stats, writes, hashes


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--output', type=Path)
    parser.add_argument('--space', choices=tuple(boot.PROFILES), default=boot.DEFAULT_SPACE,
                        help='compile-time guest working-directory profile; no host command arguments')
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument('--function', type=lambda text: int(text, 0), help='preview only one entry, outside the full build')
    mode.add_argument('--force', action='store_true', help='re-lower all sites even if input and output hashes match')
    args = parser.parse_args()
    binary = (REPO / 'Storm Hawks Sky Race/dev/game/sho.exe').read_bytes()
    output = args.output or (OUTPUT if args.function is None else OUTPUT.parent / 'preview')
    policy = REPO / 'tools/offline/checkpoints.tsv'
    denied = security_stops(policy)
    if args.function is not None:
        result, modified = emit(output, EXPORT, binary, denied, args.function)
    else:
        inputs = generation_inputs(EXPORT, binary, policy)
        require((inputs['client'], inputs['listing'], inputs['functions']) == (integer.IMAGE, LISTING_SHA, FUNCTION_SHA),
                'client or listing differs from the reviewed export')
        if not args.force and current(output, inputs):
            result = json.loads((output / 'program.json').read_bytes())
            files = json.loads((output / 'generated.json').read_bytes())['files']
            modified = select_command(output, files, args.space)
        else:
            result, modified, files = emit(output, EXPORT, binary, denied, space=args.space)
        receipt = json.dumps({'inputs': inputs, 'files': files, 'space': args.space}, sort_keys=True, indent=2)
        modified += commit_output(output / 'generated.json', (receipt + '\n').encode())
    print(json.dumps({k: v for k, v in result.items() if k not in ('sources', 'stops')}, indent=2))
    print(f'Changed files: {modified}')
