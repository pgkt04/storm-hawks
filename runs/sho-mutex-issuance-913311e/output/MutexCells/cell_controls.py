"""Adversarial variations of static provenance inputs; no operations are interpreted."""
from copy import copy, deepcopy
from hashlib import sha256


def check_controls(m, export, pe, layout, denied, records, proposed, local):
    cases = []

    def record(label, ok):
        if not ok:
            raise ValueError('failed control: ' + label)
        cases.append(label)

    def refuse(label, function, reason):
        try:
            function()
        except ValueError as error:
            record(label, reason in str(error))
        else:
            record(label, False)

    def collect(raw, *, image=pe.data, home=layout, imports=pe.imports, policy=denied, pin=None):
        return m.collect(export, image, home, imports, policy, raw, pin or sha256(raw).hexdigest())

    hdr, *lines = proposed.splitlines(keepends=True)
    one = hdr+lines[0]
    pc, owner, resume, slot, _, save, cell, registration, exit_, close = records[0]
    permit = collect(one)
    record('strict single-row intersection', permit == {pc:(owner,save,cell)})
    record('header-only grants nothing', collect(hdr) == {})
    refuse('missing header', lambda:collect(b''), 'unreviewed')
    refuse('wrong digest', lambda:collect(one, pin='0'*64), 'unreviewed')
    refuse('untrusted image', lambda:collect(one,image=b'artificial truncated image'), 'wrong PE')
    refuse('CRLF header', lambda:collect(one.replace(b'\n',b'\r\n')), 'unreviewed')
    tampered = {'blank row':hdr+b'\n', 'duplicate approved row':one+lines[0], 'reversed rows':hdr+lines[1]+lines[0],
                'missing final LF':one[:-1], 'partial row':one[:one.index(b'mutex_create')+5],
                'forged close row':hdr+lines[0].replace(b'mutex_create',b'mutex_close')}
    fields = lines[0].rstrip(b'\n').split(b'\t')
    for i, name in enumerate(('pc','owner','resume','slot','service','save','cell','registration','exit','close')):
        fake = fields.copy()
        fake[i] = b'0x7654' if i != 4 else b'create_mutex'
        tampered['wrong tuple '+name] = hdr+b'\t'.join(fake)+b'\n'
    # True code address and otherwise plausible values are not authority.
    for addr in (0x89a356, 0x89a396, close, registration, slot):
        tampered[f'unapproved PC {addr:#x}'] = hdr+lines[0].replace(hex(pc).encode(),hex(addr).encode(),1)
    for label, raw in tampered.items():
        refuse(label, lambda:collect(raw), 'mutex row')
    for label, imp in [('spelling alias', {slot:'KERNELBASE.dll!CreateMutexA'}),
                       ('duplicate create provider', {0xff0000:m.SYMBOL}),
                       ('wrong close provider', {m.CLOSE:m.SYMBOL})]:
        refuse(label, lambda:collect(one,imports=pe.imports|imp), 'import identity')
    refuse('removed absolute checkpoint', lambda:collect(one, policy=set(denied)-{m.DISPATCH}), 'constructor-dispatch')
    for label, va in [('owner entry',owner),('call interior',pc+3),('save end',save+4),
                      ('exit byte',close+4),('registration byte',m.REGISTER+9)]:
        refuse('denied '+label, lambda:collect(one,policy=set(denied)|{va}), 'ownership or policy')
    wrong = copy(layout)
    wrong.rows = layout.rows | {m.REGISTER:layout.rows[m.REGISTER]|{'name':'artificial'}}
    refuse('misidentified registrar', lambda:collect(one,home=wrong), 'registration owner')
    wrong.rows = layout.rows | {owner:layout.rows[owner]|{'inclusive_ranges': f'{owner:08x}-{pc:08x}'}}
    refuse('split owner', lambda:collect(one,home=wrong), 'ownership or policy')
    wrong.rows = layout.rows; wrong.thunks = layout.thunks | {exit_}
    refuse('exit is thunk', lambda:collect(one,home=wrong), 'ownership or policy')

    row, widths = local[pc]
    def matches(current=row, grants=permit, who=owner, image=pe.data, home=layout, side=widths):
        return m.match(grants, current, who, image, home, side)
    record('unselected current PC', matches(grants={}) is None)
    for i in range(3):
        tup = list(permit[pc]); tup[i] += 4
        record(f'mismatched receipt metadata {i}', matches(grants={pc:tuple(tup)}) is None)
    record('numerically equal noninteger metadata',matches(grants={pc:(float(owner),save,cell)}) is None)
    record('misattributed caller', matches(who=owner+1) is None)
    record('wrong live exit owner', matches(home=wrong) is None)
    for val in (b'', b'\x04', b'\x08\x08'):
        record('wrong selector '+val.hex(), matches(side=val) is None)
    for i,v in [(0,save),(0,float(pc)),(1,5),(1,6.0),(2,'JMP')]:
        fake = row.copy(); fake[i] = v
        record(f'current field {i}:{v!r}', matches(current=fake) is None)
    def mutation(label, path, value):
        fake = deepcopy(row)
        node = fake
        for idx in path[:-1]: node = node[idx]
        node[path[-1]] = value
        record(label, matches(current=fake) is None)
    mutation('wrong operand import', (3,0,2,0,1),m.CLOSE)
    mutation('wrong import read width', (3,0,2,0,2),1)
    mutation('alternate def-use identity', (3,3,2,0,1),0xff00)
    mutation('wrong stack adjustment', (3,1,2,1,1),8)
    mutation('stack word uses wrong register', (3,2,2,1,1),12)
    mutation('return address points to store', (3,2,2,2,1),save)
    mutation('zero selector index disguised as False', (3,2,2,0,2),False)
    mutation('live node width disguised as float', (3,0,2,0,2),4.0)
    record('extra typed effect',matches(current=[*row[:3],row[3]+[row[3][0]]]) is None)
    record('omitted typed stack store',matches(current=[*row[:3],[*row[3][:2],row[3][3]]]) is None)
    fake_image = bytearray(pe.data)
    for label,va in [('first literal',owner+1),('third literal',owner+5),('call opcode',pc),('IAT high byte',pc+5),
                     ('interposed exit literal',resume+2),('partial/non-EAX save',save),('crossed global destination',save+1),
                     ('registration E8 displacement',registration+2),('cleanup',registration+5),
                     ('exit prior load',exit_+1),('close IAT',close+2),('root table entry',m.TABLE+4*4)]:
        off = va-m.BASE
        fake_image[off] ^= 1
        record(label, matches(image=fake_image) is None)
        fake_image[off] ^= 1
    short = hdr+lines[2]
    second = collect(short)
    pc2, owner2, resume2, _, _, save2, _, _, _, _ = records[2]
    record('immediate-save direct verification', save2 == resume2 and m.match(second,local[pc2][0],owner2,
                                                                             pe.data,layout,local[pc2][1]) == 'mutex_create')
    off = save2+11-m.BASE; fake_image[off] ^= 1
    record('subsequent exit literal in immediate-save form',m.match(second,local[pc2][0],owner2,
                                                                  fake_image,layout,local[pc2][1]) is None)
    # Exercise the actual band/row/selector checks on independently pinned
    # bytes. Deliberately inconsistent *expected* metadata; inputs not changed.
    root = m.ROOTS[0]
    for label, index, value, reason in [('row count',2,1,'typed operands'),('row digest',3,'0'*64,'typed operands'),
                                       ('selector count',4,b'','selector widths'),('selector width',4,b'\x04'*8,'selector widths'),
                                       ('member identity',5,'0'*64,'listing member')]:
        window = list(next(m._windows(root))); window[index] = value
        refuse('typed '+label,lambda:m.typed_windows.verify(export,[window]),reason)
    return {'pass':len(cases),'cases':cases}
