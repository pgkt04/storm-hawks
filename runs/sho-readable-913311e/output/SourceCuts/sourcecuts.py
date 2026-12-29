"""Pinned static W47 source cuts. No project module or client material is executed."""
import argparse
import csv
import hashlib
import io
import json
import re
from collections import Counter, defaultdict
from pathlib import Path

INDEX = '219b71f683477d79fdd43855454ad93cfbcf51dccaffc56c9745d8e2c2664c1b'
CAT = 'ce5f5b0ce3ccc0e6afb40fa2515c1b25dec194f6c65b27e3144f2a42da5dcc01'
SITES = '50afa59df0828cb3e28829b9f4a0720a8f43682e48beec0584f023c84229320d'
MANIFEST = 'ffe6b1b37a86064cd09a48f2a82e5b552b313a392e6a6b7a8b9f2adcb9d7ecdc'
SLOTS = '1bc9c2fb905f3882a0844921eae3138371b02c566f200457705d0052a85e295e'
FIELDS = 'va size ops owner mnemonic kind target reason'.split()
HEADER = '\t'.join(FIELDS).encode()
SCOPE = 'static source positions only; no runtime authority or observed gameplay'


def need(ok, why):
    if not ok:
        raise ValueError(why)


def digest(b):
    return hashlib.sha256(b).hexdigest()


def pinned(path, sha):
    b = path.read_bytes()
    need(digest(b) == sha, 'pin mismatch ' + str(path))
    return b


def records(b):
    return csv.DictReader(io.StringIO(b.decode('utf-8')), delimiter='\t')


def encode(o):
    return (json.dumps(o, sort_keys=True, separators=(',', ':')) + '\n').encode()


def band(va):
    return f'{int(va, 16) & ~65535:08x}'


def physical(site, scope, case, tag, statement):
    va, owner, kind = site['va'], site['owner'], site['kind']
    need(case == 'case ' + va + ':', 'case ' + va)
    need(tag == f"// guest {va} size={site['size']} ops={site['ops']} kind={kind}", 'tag ' + va)
    need(scope == owner, 'owner ' + va)
    if kind == 'stop':
        expected = f"return stop({va},\"{site['mnemonic']}\",\"{site['reason']}\");"
        need(statement.partition(' //')[0] == expected, 'stop ' + va)
    elif kind in ('call', 'initializer'):
        name = 'call' if kind == 'call' else 'initialize_c'
        resume = hex(int(va, 16) + int(site['size']))
        need(statement == f"return {name}(m,{owner},{va},{site['target']},{resume});", 'direct ' + va)
    elif kind == 'service':
        need(statement == f"local_call(m,{va},Service::{site['service']});", 'service ' + va)
    elif kind == 'bind':
        need(statement.startswith(f'text_calls::bind(m,{owner},{va},'), 'bind ' + va)


def locate(source, selected, path):
    lines = source.decode('ascii').splitlines()
    scope = None
    for n, text in enumerate(lines):
        if text.startswith('Transfer '):
            if text.startswith('Transfer orphan_'):
                scope = ''
            else:
                m = re.search(r'\(entry (0x[\da-f]+)\)$', lines[n - 1])
                scope = m[1] if m else None
        elif text.startswith('case ') and (va := text[5:-1]) in selected:
            r = selected[va]
            need('line' not in r, 'duplicate case ' + va)
            physical(r, scope, text, lines[n + 1], lines[n + 2])
            r.update(path=path, line=n + 1, statement=lines[n + 2].partition(' //')[0])
    for va, r in selected.items():
        need('line' in r, 'missing case ' + va)


def stage_cut(x, r, policy):
    va = x['va']
    need(all(x[k] == r[k] for k in FIELDS if k != 'reason'), 'cut site ' + va)
    cause = x['cause']
    if cause.startswith('policy-'):
        p = policy[va]
        need(cause == 'policy-' + p['if_presented'] and x['checkpoint'] == p['id'] and
             x['reason'] == 'offline:' + p['id'] == r['reason'] and r['kind'] == 'stop', 'policy ' + va)
    elif cause == 'emitted-stop':
        need(r['kind'] == 'stop' and x['reason'] == r['reason'] and not r['reason'].startswith('offline:'), 'emitted ' + va)
    elif cause in ('missing-parent', 'wrong-parent'):
        need(r['kind'] in ('bind', 'service') and not r['reason'] and x['reason'].startswith('requires caller ')
             and bool(x['pending_resumes']) == (cause == 'wrong-parent'), 'parent ' + va)
    else:
        need(cause == 'missing-cpu-feature' and r['kind'] == 'native' and not r['reason'], 'feature ' + va)


def checkpoint(x, r):
    if x['image'] != 'sho':
        need(x['mapping'] == 'other-image' and 'site' not in x and r is None, 'foreign ' + x['id'])
        return
    need(x['mapping'] == 'listed' and x['site'] == {k: r[k] for k in FIELDS} and
         '0x' + x['primary_va'] == r['va'], 'point ' + x['id'])
    if x['if_presented'] == 'reached':
        need(r['kind'] != 'stop', 'point status ' + x['id'])
    else:
        need(x['if_presented'] in ('unsupported', 'gated') and r['kind'] == 'stop' and
             r['reason'] == 'offline:' + x['id'], 'point policy ' + x['id'])


def slot_path(slot, sites):
    owner = slot['root']
    need(sites[owner]['owner'] == owner, 'root ' + owner)
    path = slot['call_path'].split('>') if slot['call_path'] else []
    need(int(slot['depth']) == len(path), 'depth ' + owner)
    for va in path:
        call = sites[va]
        need(call['kind'] == 'call' and call['owner'] == owner, 'path ' + va)
        owner = call['target']
    first = slot['first_site']
    need(slot['class'].startswith('blocked-') == bool(first), 'first position ' + owner)
    if not first:
        need(not (path or slot['first_owner'] or slot['first_effect'] or slot['first_mnemonic']), 'spurious effect ' + owner)
        return False
    r = sites[first]
    need(owner == slot['first_owner'] == r['owner'] and r['kind'] == 'stop' and
         r['mnemonic'] == slot['first_mnemonic'], 'first stop ' + first)
    if slot['first_effect'] != r['reason']:
        need(r['reason'] == 'call-thunk' and r['target'] and slot['first_effect'].startswith('import:'), 'effect ' + first)
        return True
    return False


def page_words(data, start, end, expected):
    """Compare C++ byte escapes, not the literal's compiler-added terminator. Record absent suffixes."""
    pages = {}
    lines = data.splitlines()
    for j, text in enumerate(lines, 1):
        m = re.fullmatch(rb'constexpr pcode::u8 page_([a-f0-9]+)\[\] =', text)
        if not m:
            continue
        page = int(m[1], 16)
        if not (start < page + 4096 and page < end):
            continue
        need(page not in pages and f'{{{hex(page)}, Rights::read, prefix(page_{page:x})}},'.encode() in data, 'page link')
        b = bytearray()
        for line in lines[j:j + 64]:
            q = re.fullmatch(rb'    "((?:\\x[0-9a-f]{2})+)"(;?)', line)
            need(q and len(q[1]) <= 64 * 4 and (q[2] or len(q[1]) == 64 * 4), 'page format')
            b.extend(bytes.fromhex(q[1].replace(b'\\x', b'').decode()))
            if q[2]:
                break
        need(q[2], 'unterminated page')
        pages[page] = j, b
    positions = {}
    for address in range(start, end, 4):
        page, offset = address & ~4095, address & 4095
        decl, b = pages[page]
        visible = b[offset:offset + 4]
        wanted = expected.get(address, 0)
        need(visible == wanted.to_bytes(4, 'little')[:len(visible)] and wanted < (1 << (8 * len(visible))),
             'slot literal ' + hex(address))
        positions[hex(address)] = dict(value=hex(wanted), page_line=decl, explicit_bytes=len(visible),
            line=decl + 1 + offset // 64 if visible else None, column=6 + (offset % 64)*4 if visible else None)
    return positions


def projected(table, wanted):
    f = io.BytesIO(table)
    need(f.readline() == HEADER + b'\tline\n', 'review band header')
    seen = set()
    for raw in f:
        va = raw.partition(b'\t')[0]
        if va in wanted:
            need(va not in seen and raw == wanted[va], 'review line ' + str(va))
            seen.add(va)
    need(seen == wanted.keys(), 'missing review coordinate')


def controls():
    failures = []
    def reject(name, fn, *args):
        try:
            fn(*args)
        except ValueError:
            failures.append(name)
        else:
            raise ValueError('control admitted: ' + name)
    s = dict(zip(FIELDS, ['0x1234', '1', '1', '0x1200', 'TEST', 'stop', '', 'offline:fixture']))
    case = 'case 0x1234:'
    tag = '// guest 0x1234 size=1 ops=1 kind=stop'
    stmt = 'return stop(0x1234,"TEST","offline:fixture");'
    physical(s, '0x1200', case, tag, stmt)
    reject('shifted-case', physical, s, '0x1200', 'case 0x1235:', tag, stmt)
    reject('wrong-owner', physical, s, '', case, tag, stmt)
    reject('changed-statement', physical, s, '0x1200', case, tag, stmt.replace('fixture', 'other'))
    reject('changed-tag', physical, s, '0x1200', case, tag.replace('stop', 'native'), stmt)
    p = dict(id='fixture', image='sho', mapping='listed', if_presented='gated', site=s, primary_va='1234')
    checkpoint(p, s)
    reject('foreign-as-linked', checkpoint, dict(p, image='external'), s)
    reject('gate-as-reached', checkpoint, dict(p, if_presented='reached'), s)
    policy = {'0x1234':p}
    x = dict(s, cause='policy-gated', checkpoint='fixture', pending_resumes=[])
    stage_cut(x, s, policy)
    reject('policy-as-emitted', stage_cut, dict(x, cause='emitted-stop'), s, policy)
    service = dict(s, reason='', kind='service')
    parent = dict(service, cause='missing-parent', reason='requires caller 0x20', pending_resumes=[])
    stage_cut(parent, service, policy)
    reject('service-as-stop', stage_cut, dict(parent, cause='emitted-stop'), service, policy)
    reject('wrong-as-missing', stage_cut, dict(parent, pending_resumes=['0x21']), service, policy)
    path = dict(root='0x11', call_path='0x12', depth='1', first_site='0x1234', first_owner='0x1200',
                first_mnemonic='TEST', first_effect=s['reason'], **{'class':'blocked-certain'})
    sites = {'0x11':{'owner':'0x11'}, '0x12':dict(kind='call', owner='0x11', target='0x1200'), '0x1234':s}
    slot_path(path, sites)
    reject('broken-path', slot_path, path, {**sites, '0x12':dict(sites['0x12'], target='0x1210')})
    page = b'constexpr pcode::u8 page_1000[] =\n    "\\x01\\x02\\x00";\n    {0x1000, Rights::read, prefix(page_1000)},\n'
    page_words(page, 4096, 4104, {4096:513})
    reject('wrong-byte-order', page_words, page, 4096, 4104, {4096:258})
    reject('missing-nonzero-suffix', page_words, page, 4096, 4104, {4100:1})
    raw = ('\t'.join(s.values()) + '\t73\n').encode()
    table = HEADER + b'\tline\n' + raw
    expected = {b'0x1234':raw}
    projected(table, expected)
    reject('stale-line', projected, table.replace(b'73', b'74'), expected)
    reject('duplicate-line', projected, table + raw, expected)
    reject('absent-line', projected, table[:-len(raw)], expected)
    return failures


def gather(s, cold, constructors, slots):
    refs = []
    def add(context, va, role='code', image='sho'):
        need(va == hex(int(va, 16)), 'noncanonical VA ' + va)
        refs.append((context, image, va, role))
    add('startup/entry', s['entry_va'])
    for stage in [s['frontier'], *s['native_review']]:
        prefix = 'startup/' + stage.get('name', 'frontier')
        if 'entry' in stage:
            add(prefix + '/entry', stage['entry'])
        for x in stage['first_stops']:
            key = prefix + '/' + str(x['rank']) + '/' + x['cause']
            add(key, x['va'])
            for i, resume in enumerate(x['pending_resumes']):
                add(key + '/resume/' + str(i), resume)
            for i, caller in enumerate(re.findall('0x[0-9a-f]+', x['reason'])):
                add(key + '/parent/' + str(i), caller)
    for x in s['checkpoint_review']:
        image = x['image']
        key = 'point/' + str(x['rank']) + '/' + x['id'] + '/' + x['if_presented']
        add(key, '0x' + x['primary_va'], 'code' if image == 'sho' else 'foreign', image)
        if x['additional_evidence_vas'] != '-':
            for i, va in enumerate(x['additional_evidence_vas'].split()):
                add(key + '/extra/' + str(i), '0x' + va, 'context' if image == 'sho' else 'foreign', image)
    for profile in ('structural', 'conditional_cold'):
        graph = cold[profile]
        prefix = 'cold/' + profile + '/'
        for va in graph['services_if_their_guards_pass']:
            add(prefix + 'service/' + va, va)
        for va, ends in graph['unpruned_branches'].items():
            for i, endpoint in enumerate([va, *ends]):
                add(prefix + va + '/' + str(i), endpoint)
        for va, cut in graph['pruned'].items():
            add(prefix + va, va)
            for side in ('kept', 'excluded'):
                add(prefix + va + '/' + side, cut[side])
        for i, cut in enumerate(graph['frontier']):
            key = prefix + str(i) + '/' + cut['kind']
            add(key, cut['va'])
            for role in ('pending_resumes', 'required_prior_sites'):
                for n, va in enumerate(cut[role]):
                    add(key + '/' + role + '/' + str(n), va)
    facts = cold['facts']
    table = facts['c_table']
    for k in ('begin', 'end_exclusive', 'outer_resume'):
        add('cold/' + k, table[k], 'code' if k == 'outer_resume' else 'data')
    for i, va in enumerate(table['slots']):
        add('cold/slot/' + str(i), va, 'null' if va == '0x0' else 'code')
    for i, va in enumerate(table['callback_rets_not_reached']):
        add('cold/ret/' + str(i), va)
    for va, dest in facts['thunk_iat_slots'].items():
        add('cold/thunk/' + va, va)
        add('cold/thunk/slot/' + va, dest, 'data')
    for i, va in enumerate(facts['header_read_sites']):
        add('cold/header/' + str(i), va)
    for i, word in enumerate(facts['zero_words']):
        add('cold/zero/' + str(i), word['va'], 'data')
    for k in ('directory', 'array'):
        add('cold/tls/' + k, facts['pe_tls'][k], 'data')
    add('cold/downstream_inventory_only', facts['downstream_inventory_only']['va'])
    add('constructor/gate', constructors['dispatch_gate']['site'])
    for x in slots:
        key = 'constructor/' + x['slot_index'] + '/' + x['class']
        add(key + '/slot', x['slot_va'], 'data')
        add(key + '/root', x['root'])
        if x['first_site']:
            add(key + '/first', x['first_site'])
            add(key + '/owner', x['first_owner'])
        for i, va in enumerate(filter(None, x['call_path'].split('>'))):
            add(key + '/path/' + str(i), va)
        for i, item in enumerate(filter(None, x['candidates'].split(';'))):
            token, flag = item.split(':')
            add(key + '/candidate/' + str(i) + '/' + flag, '0x' + token, 'candidate')
    for row in constructors['closed_inputs']:
        for i, writer in enumerate(row['earlier_writers']):
            prefix = f"constructor/{row['index']}/writer/{i}/"
            add(prefix + 'root', writer['root'], 'writer')
            add(prefix + 'cell', writer['cell'], 'data')
    return refs


def collect(generated, catalog, compiler, deps, refs, facts):
    selected = {v.encode() for _, _, v, role in refs if role in ('code', 'context', 'candidate', 'writer')}
    sites, gaps = {}, {}
    services = {r['va']:r for r in records(deps['services.tsv'])}
    def scan(wanted):
        with (generated / 'sites.tsv').open('rb') as stream:
            need(stream.readline() == HEADER + b'\n', 'sites header')
            for n, line in enumerate(stream, 2):
                if line.partition(b'\t')[0] not in wanted:
                    continue
                r = dict(zip(FIELDS, line[:-1].decode().split('\t'), strict=True))
                va = r['va']
                need(va not in sites, 'duplicate site ' + va)
                if r['kind'] == 'service':
                    r.update(services[va])
                sites[va] = dict(r, row=n)
    scan(selected)
    missing = {v.decode() for v in selected if v.decode() not in sites}
    for n, row in enumerate(records(deps['gaps.tsv']), 2):
        for va in missing:
            if int(row['start'],16) <= int(va,16) < int(row['end_exclusive'],16):
                need(va not in gaps, 'overlapping gap ' + va)
                gaps[va] = dict(row, row=n)
    need(missing == gaps.keys(), 'unassigned coordinates ' + str(missing - gaps.keys()))
    for _, _, va, role in refs:
        if role in ('code', 'candidate', 'writer'):
            need(va in sites, 'expected active ' + va)
        elif role != 'context':
            need(va not in sites, 'data or foreign as active ' + va)
    # Bind addresses not expressly present in the profiles: two C bound operands and actual thunk entries.
    extras = {r['target'] for r in sites.values() if r['reason'] == 'call-thunk' or r['va'] in facts['thunk_iat_slots']}
    init = next(r for r in sites.values() if r['kind'] == 'initializer')
    extras.update((hex(int(init['va'],16)-5), hex(int(init['va'],16)-10)))
    absent = extras - sites.keys()
    if absent:
        scan({v.encode() for v in absent})
    need(extras <= sites.keys(), 'absent linked thunk or bound')
    grouped = defaultdict(dict)
    for va, site in sites.items():
        grouped[band(va)][va] = site
    for b, group in grouped.items():
        key = 'bands/' + b + '.cpp'
        path = 'generated/' + key
        need(compiler[path] == catalog[key], 'source receipt ' + key)
        locate(pinned(generated / key, catalog[key]), group, path)
    return sites, gaps, grouped


def verify_profiles(s, cold, sites, gaps, index):
    points = s['checkpoint_review']
    policy = {'0x' + p['primary_va']:p for p in points if p['image'] == 'sho'}
    need(len(points) == 52 and len(s['native_review']) == 9, 'review counts')
    need(s['entry_va'] == index['program']['entry'] and
         index['startup'] == {k:s['frontier'][k] for k in index['startup']}, 'entry receipt')
    for n, p in enumerate(points, 1):
        need(p['rank'] == n, 'point order')
        checkpoint(p, sites.get('0x' + p['primary_va']))
    phases = {}
    for stage in [s['frontier'], *s['native_review']]:
        name = stage.get('name', 'frontier')
        shown = stage['first_stops']
        if 'entry' in stage:
            need(stage['review_only'] is True and sites[stage['entry']]['owner'] == stage['entry'], 'seed ' + name)
        need(not stage['truncated'] and stage.get('stop_count', len(shown)) >= len(shown), 'stage totals')
        for n, x in enumerate(shown, 1):
            need(n == x['rank'], 'cut rank')
            stage_cut(x, sites[x['va']], policy)
            for caller in re.findall('0x[0-9a-f]+', x['reason']):
                need(sites[caller]['kind'] == 'call' and sites[caller]['target'] == x['owner'], 'caller ' + caller)
        phases[name] = dict(entry=stage.get('entry',s['entry_va']), states=stage['states'], shown=len(shown),
            total=stage.get('stop_count', len(shown)), causes=Counter(x['cause'] for x in shown))
    frontiers = {}
    for name in ('structural','conditional_cold'):
        graph = cold[name]
        frontiers[name] = Counter(x['kind'] for x in graph['frontier'])
        for va, imp in graph['services_if_their_guards_pass'].items():
            need(sites[va]['kind'] == 'service' and sites[va]['import'] == imp, 'cold service ' + va)
        for va, x in graph['pruned'].items():
            need(x['premise'] in graph['premises'] and {x['kept'], x['excluded']} ==
                 set(cold['structural']['unpruned_branches'][va]), 'premise ' + va)
        for va, arms in graph['unpruned_branches'].items():
            need(sites[va]['kind'] == 'branch' and arms == cold['structural']['unpruned_branches'][va], 'branch ' + va)
        for x in graph['frontier']:
            r = sites[x['va']]
            need(x['owner'] == r['owner'], 'cold owner')
            if x['kind'] in ('emitted-stop','policy-stop'):
                need(r['kind'] == 'stop' and r['reason'] == x['reason'] and
                     (x['kind'] == 'policy-stop') == r['reason'].startswith('offline:'), 'cold stop')
            else:
                need(x['kind'] in ('scope-exit','unproven-header-read') and r['kind'] != 'stop', 'nonstop')
    facts = cold['facts']
    inv = facts['downstream_inventory_only']
    need(all(sites[inv['va']][k] == inv[k] for k in ('kind','reason')), 'inventory-only site')
    for va, cell in facts['thunk_iat_slots'].items():
        thunk = sites[sites[va]['target']]
        need(thunk['kind'] == 'stop' and thunk['mnemonic'] == 'JMP', 'thunk position ' + cell)
    return dict(phases=phases, cold=frontiers, points=Counter(p['image'] for p in points),
        primary_conditions=Counter(x['if_presented'] for x in policy.values()),
        unowned_primary=[x['id'] for x in policy.values() if not x['site']['owner']], gap_context=gaps)


def verify_slots(s, c, cold, slots, sites, data):
    need(c['authorized'] is False and len(slots) == c['roots'], 'constructor scope')
    gate = c['dispatch_gate']
    point = next(x for x in s['checkpoint_review'] if x.get('site', {}).get('va') == gate['site'])
    need(point['site']['reason'] == gate['reason'] and point['if_presented'] == 'unsupported', 'constructor gate')
    def bounds(vas):
        hi, lo = [int(re.fullmatch(r'op_PUSH_[a-f0-9]+\(m,0x[a-f0-9]+,(0x[a-f0-9]+)u,0x4u\);',
                   sites[va]['statement'])[1], 16) for va in vas]
        need(lo < hi and lo % 4 == hi % 4 == 0, 'table bounds')
        return lo, hi
    start, end = bounds(['0x' + u for u in point['additional_evidence_vas'].split()])
    seen = {}
    previous = -1
    effects = Counter()
    differences = []
    for n, x in enumerate(slots, 2):
        i = int(x['slot_index'])
        need(i > previous and start + i * 4 == int(x['slot_va'],16) < end, 'slot address ' + str(n))
        previous = i
        seen[i] = x['root']
        if slot_path(x, sites):
            differences.append(dict(index=i, site=x['first_site'], effect=x['first_effect'], emitted=sites[x['first_site']]['reason']))
        if x['first_site']:
            effects[x['first_effect']] += 1
        for token in filter(None, x['candidates'].split(';')):
            va, flag = token.split(':')
            need(flag in ('n','r','o') and sites['0x' + va]['kind'] == 'stop', 'candidate ' + token)
    classes = Counter(x['class'] for x in slots)
    need(classes == Counter(c['classes']) and effects == c['first_required_effects'], 'slot summary')
    for k, label in [('closed_roots','closed'), ('open_path_roots','open-path')]:
        need(Counter(c[k]) == Counter(x['root'] for x in slots if x['class'] == label), 'roots ' + k)
    for row in c['closed_inputs']:
        need(seen[row['index']] == row['root'], 'closed input')
        for writer in row['earlier_writers']:
            need(writer['slot'] < row['index'] and seen[writer['slot']] == writer['root'], 'earlier writer')
    words = page_words(data, start, end, {start + i*4:int(root,16) for i,root in seen.items()})
    table = cold['facts']['c_table']
    init = next(r for r in sites.values() if r['kind'] == 'initializer')
    call = int(init['va'],16)
    lo, hi = bounds([hex(call-10), hex(call-5)])
    need((hex(lo),hex(hi)) == (table['begin'],table['end_exclusive']) and hi-lo == 4*len(table['slots']) and
         hex(call + int(init['size'])) == table['outer_resume'], 'C table')
    words.update(page_words(data, lo, hi, {lo+i*4:int(va,16) for i,va in enumerate(table['slots'])}))
    for va, ret in zip(filter(lambda a:a != '0x0', table['slots']), table['callback_rets_not_reached'], strict=True):
        need(sites[ret]['kind'] == 'ret' and va == sites[ret]['owner'], 'callback return')
    return words, dict(classes=classes, first_effects=sum(effects.values()), differing_reasons=differences,
        physical_cpp_bounds=[hex(start),hex(end)], cpp_slots=(end-start)//4, nonempty=len(slots),
        c_bounds=[hex(lo),hex(hi)], explicit_bytes=Counter(x['explicit_bytes'] for x in words.values()))


def compare_peer(path, refs, sites, gaps):
    pin = 'a7885eaf64410ab30ccd426cd507b77924cfcb52fb1fd7860f3563f8e1eb146a'
    # The shared projection names the earlier writer's cell. Writer-root repeat uses
    # and constructor candidate lists are independently bound extensions here.
    wanted = Counter((image, va, role) for _, image, va, role in refs if role not in ('candidate', 'writer'))
    found = Counter()
    for line in pinned(path, pin).splitlines():
        x = json.loads(line)
        va = x['va']
        found[x['image'], va, x['role']] += 1
        if va in sites:
            r = sites[va]
            need(x['source'] == r['path'] and x['line'] == r['line'] and x['site'] == {k:r[k] for k in FIELDS} and
                 x['status'] == ('linked-owned' if r['owner'] else 'linked-unowned'), 'peer active ' + va)
        else:
            need(x['site'] is None and x['line'] is None and not x['source'], 'peer spurious source ' + va)
            if va in gaps:
                need(x['status'] == 'gap' and x['gap'] == [gaps[va]['start'],gaps[va]['end_exclusive']], 'peer gap ' + va)
            else:
                need(x['status'] == x['role'] and x['role'] in ('null','data','foreign'), 'peer non-case ' + va)
    need(found == wanted, 'peer counts only ours=' + str(wanted - found)[:400] + ' only peer=' + str(found - wanted)[:400])
    return dict(sha256=pin, matched_occurrences=found.total(), distinct_cases=len({v for _,v,_ in found if v in sites}))


def post(project, sha, files, deps, grouped, gaps):
    review = project / 'review'
    pinned(project / 'source-manifest.json', MANIFEST)
    manifest = json.loads(pinned(review / 'catalog.json', sha))
    need(manifest['schema'] == 1 and manifest['scope'] == 'static-source-review' and
         manifest['linked_index'] == INDEX and manifest['source_manifest'] == MANIFEST and
         manifest['runtime_authority'] is False and manifest['observed_gameplay'] is False, 'review lineage')
    for name, b in deps.items():
        need(pinned(review / name, manifest['files'][name]) == b, 'review evidence ' + name)
    pinned(project / 'generated/image_data.cpp', files['image_data.cpp'])
    for stem in set(grouped) | {band(va) for va in gaps}:
        key = 'bands/' + stem + '.cpp'
        pinned(project / 'generated' / key, files[key])
        tsv = 'bands/' + stem + '.tsv'
        table = pinned(review / tsv, manifest['files'][tsv])
        wanted = {va.encode(): ('\t'.join(r[k] for k in FIELDS) + '\t' + str(r['line']) + '\n').encode()
                  for va, r in grouped.get(stem, {}).items()}
        projected(table, wanted)
        for va in gaps:
            if band(va) == stem:
                need(b'\n' + va.encode() + b'\t' not in table, 'gap assigned a case ' + va)
    return sha


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root', type=Path, default=Path('.'))
    parser.add_argument('--baseline', type=Path, default=Path('runs/sho-machine-fields-913311e/generated'))
    parser.add_argument('--baseline-sha', default=SITES)
    parser.add_argument('--baseline-catalog-sha', default=CAT)
    parser.add_argument('--baseline-index-sha', default=INDEX)
    parser.add_argument('--post', type=Path)
    parser.add_argument('--post-sha')
    parser.add_argument('--peer', type=Path, help='Optional completed StageProof coordinates.jsonl')
    parser.add_argument('--out', type=Path, help='Write standalone evidence in this private directory')
    a = parser.parse_args()
    need((a.post is None) == (a.post_sha is None), '--post and external --post-sha required together')
    need((a.baseline_sha, a.baseline_catalog_sha, a.baseline_index_sha) == (SITES, CAT, INDEX), 'fixed W45 pins')
    synthetic = controls()
    generated = a.root / a.baseline
    baseline = generated.parent
    index = json.loads(pinned(baseline / 'INDEX.json', INDEX))
    integrity = index['integrity']
    need(index['live_clearance'] is False and index['observed_gameplay'] is False and
         integrity['generated/generated.json'] == CAT and integrity['generated/sites.tsv'] == SITES, 'index')
    files = json.loads(pinned(generated / 'generated.json', CAT))['files']
    source = json.loads(pinned(a.root / 'runs/sho-native-fields-913311e/source-manifest.json', MANIFEST))
    need(source['snapshot_index_sha256'] == INDEX and source['live_clearance'] is False and
         source['files']['generated/image_data.cpp'] == files['image_data.cpp'], 'compiler manifest')
    need(files['sites.tsv'] == SITES, 'catalog sites')
    with (generated / 'sites.tsv').open('rb') as f:
        need(hashlib.file_digest(f, 'sha256').hexdigest() == SITES, 'sites pin')
    deps = {k:pinned(baseline / 'checks' / k, integrity['checks/' + k])
            for k in ('cold.json', 'startup.json', 'constructors.json')}
    deps['constructors.tsv'] = pinned(baseline / 'checks/constructors.tsv', SLOTS)
    for k in ('services.tsv','gaps.tsv','switches.tsv'):
        deps[k] = pinned(generated / k, files[k])
    s, cold, c = (json.loads(deps[k]) for k in ('startup.json','cold.json','constructors.json'))
    need(c['sites_sha256'] == cold['digests']['sites.tsv'] == SITES and c['switches_sha256'] == files['switches.tsv']
         and cold['digests']['services.tsv'] == files['services.tsv'] and
         cold['digests']['image'] == c['image'] == index['input_sha256'], 'evidence lineage')
    slots = list(records(deps['constructors.tsv']))
    refs = gather(s, cold, c, slots)
    sites, gaps, grouped = collect(generated, files, source['files'], deps, refs, cold['facts'])
    summary = verify_profiles(s, cold, sites, gaps, index)
    words, constructor = verify_slots(s, c, cold, slots, sites, pinned(generated / 'image_data.cpp', files['image_data.cpp']))
    artifacts = {'positions.json':encode(sites), 'table.json':encode(words),
                 'references.tsv':('context\timage\tva\trole\n' + ''.join('\t'.join(x) + '\n' for x in refs)).encode(),
                 'controls.json':encode(dict(refused=synthetic, synthetic=True))}
    summary.update(scope=SCOPE, constructors=constructor, distinct_active=len(sites), bands=len(grouped),
                   occurrences=Counter(r[-1] for r in refs), adverse_controls=len(synthetic),
                   artifact_sha256={k:digest(v) for k,v in artifacts.items()})
    if a.peer:
        summary['peer'] = compare_peer(a.peer, refs, sites, gaps)
    if a.post:
        summary['post'] = post(a.root / a.post, a.post_sha, files, deps, grouped, gaps)
    if a.out:
        a.out.mkdir(parents=True, exist_ok=True)
        for name, raw in artifacts.items():
            (a.out / name).write_bytes(raw)
        (a.out / ('post.json' if a.post else 'pre.json')).write_bytes(encode(summary))
    print(json.dumps(summary, sort_keys=True, indent=2))


if __name__ == '__main__':
    main()
