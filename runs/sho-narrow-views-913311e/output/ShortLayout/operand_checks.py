"""Check literal def/use chains, not the values of guest operands."""
RAM = ['space', 'ram', 0]
CF, ZF = ['register', 512, 1], ['register', 518, 1]


def check(ok, message):
    if not ok:
        raise ValueError(message)


def reg(n, size=4):
    return ['register', n, size]


def c(n, size=4):
    return ['const', n, size]


def u(node, size):
    return node[0] == 'unique' and node[2] == size


def added(op, base, disp):
    k, dest, ins = op
    return k == 'INT_ADD' and u(dest, 4) and ins in ([base,c(disp)], [c(disp),base])


def unsigned_selector(ops, base, displacement, limit):
    check(len(ops) >= 4, 'incomplete selector')
    add, load, cp, cf = ops[:4]
    check(added(add, base, displacement), 'selector base/offset')
    check(load[0]=='LOAD' and u(load[1],4) and load[2]==[RAM,add[1]], 'not a dword selector load')
    check(cp[0]=='COPY' and u(cp[1],4) and cp[2]==[load[1]], 'selector value not carried')
    check(cf==['INT_LESS',CF,[cp[1],c(limit)]], 'not the observed unsigned threshold')
    check(all(op[1] not in (CF,base) and op[0] not in ('CALL','CALLIND','STORE') for op in ops[4:]), 'selector has extra effects')


def branch(ops, flag, target, inverted):
    v = ['ram',target,4]
    if inverted:
        check(len(ops)==2 and ops[0][0]=='BOOL_NEGATE' and u(ops[0][1],1) and ops[0][2]==[flag], 'wrong inverted condition')
        flag = ops[0][1]
    else:
        check(len(ops)==1, 'wrong branch shape')
    check(ops[-1]==['CBRANCH',None,[v,flag]], 'wrong flag or target')


def selected_load(ops, base, displacement, output):
    check(len(ops)==3 and added(ops[0],base,displacement), 'wrong external slot')
    load = ops[1]
    check(load[0]=='LOAD' and u(load[1],4) and load[2]==[RAM,ops[0][1]] and ops[2]==['COPY',output,[load[1]]], 'not a 32-bit pointer read')


def selected_lea(ops, base, displacement, output):
    check(len(ops)==2 and added(ops[0],base,displacement) and ops[1]==['COPY',output,[ops[0][1]]], 'not the same inline address')


def inline_add(ops, base, displacement):
    check([o for o in ops if o[1]==base] == [['INT_ADD',base,[base,c(displacement)]]], 'incorrect inline pointer increment')
    check(not any(o[0] in ('LOAD','STORE','CALL','CALLIND') for o in ops), 'inline arm touched memory')


def copy_until_zero(load, store, src_next, dst_next, test, back, src, dst, byte, onset):
    check(len(load)==2 and load[0][0]=='LOAD' and u(load[0][1],1) and load[0][2]==[RAM,src] and load[1]==['COPY',byte,[load[0][1]]], 'not a byte from the result register')
    check(len(store)==2 and store[0][0]=='COPY' and u(store[0][1],1) and store[0][2]==[byte] and store[1]==['STORE',None,[RAM,dst,store[0][1]]], 'wrong destination or stored byte')
    inline_add(src_next, src, 1)
    inline_add(dst_next, dst, 1)
    z = [x for x in test if x[1]==ZF]
    check(len(z)==1 and z[0][0]=='INT_EQUAL' and z[0][2][1]==c(0,1), 'not zero test')
    value = z[0][2][0]
    check(u(value,1) and [x for x in test if x[1]==value]==[['INT_AND',value,[byte,byte]]], 'wrong byte tested')
    branch(back,ZF,onset,True)


def certify(rows):
    def ops(a):
        return rows[a][0][3]
    for compare, jc, external, jump, inline, join in ((0x8137d5,0x8137d9,0x8137db,0x8137de,0x8137e0,0x8137e3),
            (0x81384c,0x813850,0x813852,0x813855,0x813857,0x81385a),(0x81390c,0x813910,0x813912,0x813915,0x813917,0x81391a)):
        base = reg(24)
        unsigned_selector(ops(compare),base,24,16)
        branch(ops(jc),CF,inline,False)
        selected_load(ops(external),base,4,base)
        check(ops(jump)==[['BRANCH',None,[['ram',join,4]]]], 'wrong selector join')
        inline_add(ops(inline),base,4)
    for cmp, read, jnc, lea, join, dest, baseoff in ((0x81148a,0x81148f,0x81149b,0x81149d,0x8114a1,4,0x1c),
            (0x8114b3,0x8114b8,0x8114bc,0x8114be,0x8114c2,4,0x1c),(0x813cc3,0x813ccb,0x813ccf,0x813cd1,0x813cd5,0,0x6c)):
        base, out = reg(16),reg(dest)
        unsigned_selector(ops(cmp),base,baseoff+24,16)
        selected_load(ops(read),base,baseoff+4,out)
        branch(ops(jnc),CF,join,True)
        selected_lea(ops(lea),base,baseoff+4,out)
    for start in (0x40a4b4,0x7bfd44):
        copy_until_zero(*(ops(start+d) for d in (0,2,4,7,10,12)), reg(0),reg(8),reg(4,1),start)
    check(ops(0x4018b2) == ops(0x813252), 'different imported/selected byte observation')
