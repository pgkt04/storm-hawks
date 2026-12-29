"""Static W26 negative screen: complete mapped LE32 words and immutable table metadata only."""
import argparse
from bisect import bisect_right
from collections import Counter, defaultdict
import csv
from contextlib import ExitStack
from dataclasses import dataclass
from hashlib import sha256
import io
import json
from pathlib import Path
import re
import struct
import sys

HERE = Path(__file__).resolve().parent
RUNS = Path('runs')
W13 = RUNS / 'sho-methods-913311e/output/TableEvidence'
W22 = RUNS / 'sho-script-owners-913311e/export'
W23 = RUNS / 'sho-data-ops-913311e'
IMAGE = Path('Storm Hawks Sky Race/dev/game/sho.exe')
PINS = {'image': '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
        'index': '6e05b743e675df93f16c8e36b539f827c3132e6d3956368b00ce36e1588135c8',
        'sites': '233f6f1b60858d03e059a2cb0ecb6939cab5bbbbe6ed282c67855d3c40f8939d',
        'layout': 'bf7b95ae70479679006599c6627a3d6967d21f5155d0c7b3df0bd7ccc0d11251',
        'owners': '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226',
        'confidence': '746cca59ca1138aa504461cac7ab91fd3632ad9e53395dbb188cce15cb2d2649',
        'ranked': '34fafe040f5b191f271f2473b6f6984c5ddebd53d370d3f90c2b407527c55be0',
        'cells': 'f61cb8bc59dd051d7dc8c97ff4d387a308ac73d1389d87d4782ccc95ac74d7ac',
        'installers': '2437a5cfe364c69ff7dff003f457fc2eedbe866b4fdcd374391e077425ba6e9e'}
TIER = '2-repeated-store'
FIELDS = 'entry end_exclusive cell run_start run_end'.split()
VA = re.compile(r'0x[1-9a-f][0-9a-f]{0,7}\Z')


def need(ok, why):
    if not ok:
        raise ValueError(why)


def pinned(path, digest):
    data = path.read_bytes()
    need(sha256(data).hexdigest() == digest, f'{path}: wrong SHA-256')
    return data


def tsv(data):
    return list(csv.DictReader(io.StringIO(data.decode('ascii')), delimiter='\t'))


def num(x):
    return int(x, 16)


def table(name):
    return tsv(pinned(W13 / (name + '.tsv'), PINS[name]))


def proposal(data, selected):
    need(data.endswith(b'\n') and b'\r' not in data, 'proposal not LF')
    lines = data.decode('ascii').split('\n')[:-1]
    need(lines and lines[0] == '\t'.join(FIELDS), 'proposal header')
    result, prev = {}, 0
    for line in lines[1:]:
        p = line.split('\t')
        need(len(p) == 5 and all(VA.fullmatch(s) for s in p), 'proposal field count/canonical VA')
        a, z, c, b, e = map(num, p)
        need(prev <= a < z, 'proposal unsorted/duplicate/overlap/empty')
        need(selected.get(a) == (c, b, e), 'not the exact W13 tier-2 selected tuple')
        result[a], prev = z, z
    return result


@dataclass(frozen=True)
class Section:
    name: str
    va: int
    end: int
    off: int


class Image:
    def __init__(self, raw):
        self.raw = raw
        p = struct.unpack_from('<I', raw, 60)[0]
        u16 = lambda i: struct.unpack_from('<H', raw, i)[0]
        u32 = lambda i: struct.unpack_from('<I', raw, i)[0]
        o = p + 24
        need(raw[p:p+4] == b'PE\0\0' and u16(o) == 0x10b, 'not PE32')
        image = u32(o+28)
        self.sections = [Section('headers', image, image+u32(o+60), 0)]
        i = o+u16(p+20)
        for j in range(u16(p+6)):
            name, vs, rva, rs, off = struct.unpack_from('<8s4I', raw, i+j*40)
            count = min(vs, rs)
            if count:
                need(off+count <= len(raw), 'incomplete raw section')
                self.sections.append(Section(name.rstrip(b'\0').decode('ascii'), image+rva, image+rva+count, off))
        self.sections.sort(key=lambda s:s.va)
        need(all(l.end <= r.va for l,r in zip(self.sections, self.sections[1:])), 'overlapping sections')
        self.named = {s.name:s for s in self.sections}
        self.directories = []
        for j in range(u32(o+92)):
            a,n = struct.unpack_from('<2I', raw, o+96+8*j)
            if a and n and j != 4:  # certificate table uses file offsets, not RVAs
                self.directories.append((image+a, image+a+n))

    def slice(self, name, a, n):
        s = self.named[name]
        need(s.va <= a and a+n <= s.end, f'incomplete {name} bytes at {a:#x}')
        return self.raw[s.off+a-s.va:s.off+a-s.va+n]

    def word(self, name, a):
        return int.from_bytes(self.slice(name, a, 4), 'little')


def scan_words(raw, sections, wanted):
    """All starting offsets, including windows crossing *contiguous* initialized sections."""
    hits = defaultdict(list)
    for i, s in enumerate(sections):
        length = s.end-s.va
        for k in range(4):
            count = (length-k)//4
            if count <= 0:
                continue
            v = memoryview(raw)[s.off+k:s.off+k+4*count]
            for j, (word,) in enumerate(struct.iter_unpack('<I', v)):
                if word in wanted:
                    hits[word].append((s.name, s.va+k+4*j))
        for a in range(max(s.va, s.end-3), s.end):
            n = s.end-a
            value = raw[s.off+a-s.va:s.off+length]
            cursor = s.end
            for nxt in sections[i+1:]:
                if cursor != nxt.va:
                    break
                step = min(4-n, nxt.end-nxt.va)
                value += raw[nxt.off:nxt.off+step]
                n += step
                cursor += step
                if n == 4:
                    word = int.from_bytes(value, 'little')
                    if word in wanted:
                        hits[word].append((s.name, a))
                    break
    for locations in hits.values():
        locations.sort(key=lambda x:x[1])
    return hits


def string_word(v):
    a,b,c,d = v.to_bytes(4,'little')
    return d == 0 and 32 <= a < 127 and 32 <= c < 127 and (32 <= b < 127 or b == 0)


def owner_map(data):
    owners, spans = {}, []
    for r in tsv(data):
        a = num(r['entry_va']); owners[a] = r['thunk'] == '0'
        for token in r['inclusive_ranges'].split(';'):
            l,h = map(num,token.split('-')); spans.append((l,h+1,a))
    spans.sort(); starts = [s[0] for s in spans]
    need(all(l[1] <= r[0] for l,r in zip(spans,spans[1:])), 'owner span overlap')
    def covers(pc, n):
        i = bisect_right(starts, pc)-1
        if i >= 0 and pc < spans[i][1]:
            return spans[i][2] if pc+n <= spans[i][1] else -1
        return -1 if i+1 < len(spans) and starts[i+1] < pc+n else None
    return owners, covers


@dataclass(frozen=True)
class Site:
    size: int
    owner: int | None
    mnemonic: str
    kind: str
    prev_end: int
    prev_mnemonic: str


def sites(path, digest, selected, boundary, want, proposed):
    # Inventory ends are inspection prefixes, never submitted as body proposals.
    # Stop at the first RET or an earlier ownership/listing/other-root boundary.
    h = sha256(); sealed = sha256(); layout = sha256(b'va\tsize\towner\n'); found = {}; ends = {}; finish = {}; after = {}; a = None
    successor = path.resolve() != (W23/'generated/sites.tsv').resolve() or digest != PINS['sites']
    prev_end = 0; prev_m = b''; just_finished = None; prev_changed = False
    with ExitStack() as stack:
        f = stack.enter_context(path.open('rb'))
        old = stack.enter_context((W23/'generated/sites.tsv').open('rb')) if successor else None
        header = next(f); h.update(header)
        if old:
            old_header = next(old); sealed.update(old_header); need(old_header == header, 'baseline header changed')
        need(header.rstrip(b'\r\n') == b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason', 'sites header')
        for line in f:
            h.update(line)
            changed = False
            if old:
                old_line = next(old,b''); sealed.update(old_line); changed = old_line != line
            pending = just_finished; just_finished = None
            v,n,_,o,m,k,_,_ = line.rstrip(b'\r\n').split(b'\t'); pc = int(v,16); width = int(n)
            # The full approved pin protects these canonical fields; the independent
            # projection also detects layout drift under an explicitly pinned successor.
            layout.update(v+b'\t'+n+b'\t'+o+b'\n')
            if pending is not None:
                after[pending] = pc
            if old and ((pc in want and (changed or prev_changed)) or (a is not None and changed) or (pending is not None and changed)):
                raise ValueError(f'successor drift in inspected body/word/installer/fence evidence at {pc:#x}')
            if pc in want:
                found[pc] = Site(width,int(o,16) if o else None,m.decode(),k.decode(),prev_end,prev_m.decode())
            if a is not None:
                if pc != prev_end or o or pc in boundary:
                    finish[a] = 'gap' if pc != prev_end else 'owner' if o else 'another-root'; a = None
            if pc in selected:
                a = pc; ends[a] = pc
            if a is not None:
                if o or k == b'data':
                    finish[a] = 'owner-or-data'; a = None
                else:
                    ends[a] = pc+width
                    if proposed is None:
                        if m == b'RET':
                            finish[a] = 'first-ret'; just_finished = a; a = None
                    elif ends[a] >= proposed[a]:
                        finish[a] = 'exact-ret' if ends[a] == proposed[a] and m == b'RET' else 'bad-end'; just_finished = a; a = None
            prev_end = pc+width; prev_m = m; prev_changed = changed
        if old:
            need(not old.read(1) and sealed.hexdigest() == PINS['sites'], 'sealed W23 control sites mismatch')
    need(h.hexdigest() == digest, 'baseline sites SHA-256 mismatch')
    need(layout.hexdigest() == PINS['layout'], 'baseline full layout SHA-256 mismatch')
    return found, ends, finish, after


def c7_field(code):
    if len(code) < 6 or code[0] != 0xc7:
        return None
    rm = code[1]; mod, reg = rm>>6, rm&7
    if mod == 3 or rm&0x38 or reg in (4,5) or len(code) != 6+(0,1,4)[mod]:
        return None
    offset = int.from_bytes(code[2:-4],'little',signed=True)
    if offset < 0 or offset%4:
        return None
    return ('eax','ecx','edx','ebx','esp','ebp','esi','edi')[reg], offset, int.from_bytes(code[-4:],'little')


def installer_voters(image, records, found, covers, owners):
    votes = defaultdict(list)
    for row in records:
        if row['source_kind'] not in ('head','field') or not row['owner']:
            continue
        pc, owner, base = map(num,(row['source'],row['owner'],row['base']))
        s = found.get(pc)
        if not (s and s.owner == owner == covers(pc,s.size) and owners.get(owner) and s.mnemonic == 'MOV' and s.kind == 'native'):
            continue
        got = c7_field(image.slice('.text',pc,s.size))
        if got and got[2] == base and f'{got[0]}{got[1]:+#x}' == row['destination']:
            votes[got[1]].append((pc+s.size-4,owner))
    return {x for v in votes.values() if len({o for _,o in v}) >= 2 for x,_ in v}


def marker(section, source, target):
    return f'{section}:{source:#x}>{target:#x}'


def run_issues(image,b,e,rows,allowed,hits,found,owners,covers):
    issues = defaultdict(list); known = []; later_owned = []; external_fence_refs = []; words = []; left = right = None
    ro = image.named['.rdata']; text = image.named['.text']
    need(b%4 == e%4 == 0 and ro.va <= b < e <= ro.end, 'invalid pinned W13 bounds')
    if not (b-4 >= ro.va and e+4 <= ro.end):
        issues['incomplete-delimiter'].append(hex(b))
    else:
        left,right = image.word('.rdata',b-4),image.word('.rdata',e)
        for at,word in ((b-4,left),(e,right)):
            if text.va <= word < text.end:
                issues['text-valued-delimiter'].append(f'{at:#x}={word:#x}'+(':string-shaped' if string_word(word) else ''))
    if b < 0x8a68e0 or any(l < e and b < h for l,h in image.directories):
        issues['not-independent-ro-range'].append(hex(b))
    for c in range(b,e,4):
        v = image.word('.rdata',c); words.append(v); r = rows.get(c); s = found.get(v)
        if not r or (num(r['entry']),num(r['run_start']),num(r['run_end'])) != (v,b,e):
            issues['uncorroborated-word'].append(hex(c)); continue
        where = f'{c:#x}={v:#x}'; start = covers(v,s.size) if s else None
        is_known = bool(s and owners.get(v) and start == s.owner == v and s.kind != 'data' and image.slice('.text',v,2) != b'\xff\x25')
        if r['status'] == 'known':
            if is_known:
                known.append(v)
            else:
                issues['known-peer-drift'].append(where)
        elif is_known and r['status'] == 'anchored' and r['listing'] == 'listed':
            later_owned.append(where)  # record, never add to frozen voting peers
        elif not (r['status'] == 'anchored' and r['listing'] == 'listed' and s and not s.owner and start is None
                  and v%16 == 0 and s.kind != 'data' and image.slice('.text',v,1) not in (b'\xcc',b'\0')
                  and ((s.prev_end == v and s.prev_mnemonic in ('RET','JMP')) or
                       (s.prev_end < v and image.slice('.text',v-1,1) == b'\xcc'))):
            issues['uncorroborated-word'].append(f"{where}:{r['status']}:{r['listing']}")
        if r['status'] != 'known' and string_word(v):
            issues['string-shaped-unknown'].append(where)
    ku = len(set(known)); n = len(words); unique = len(set(words))
    for c in range(b,e,4):
        r = rows.get(c)
        if r and (len(known),ku) != (int(r['known']),int(r['distinct'])):
            issues['frozen-vote-count-mismatch'].append(hex(c))
    if ku < 2:
        issues['fewer-than-two-known-targets'].append(str(ku))
    if len(known)*2 <= n:
        issues['no-frozen-cell-majority'].append(f'{len(known)}/{n}')
    if ku*2 <= unique:
        issues['no-frozen-target-majority'].append(f'{ku}/{unique}')
    if not allowed:
        issues['no-corroborated-base-installers'].append(hex(b))
    for target in range(b-4,e+4):
        for sec,src in hits.get(target,()):
            if target == b:
                if sec == '.text' and src in allowed:
                    continue
                tag = 'unaccounted-base-word'
            elif b < target < e:
                tag = 'table-interior-reference'
            else:
                # A pointer to the separate object at/after end cannot by itself
                # name any byte inside the run. Preserve it as fence evidence.
                external_fence_refs.append(marker(sec,src,target)); continue
            issues[tag].append(marker(sec,src,target))
    return issues, left, right, known, later_owned, external_fence_refs


def body_issues(a, z, cell, hits):
    issues = defaultdict(list); boundary = []
    # The end is exclusive. An adjacent entry/fence word is shown but never
    # misclassified as an interior alias. No unselected source is grandfathered.
    for v in range(a,z):
        for sec,src in hits.get(v,()):
            if v == a and (sec,src) == ('.rdata',cell):
                continue
            why = 'entry-alias' if v == a else 'body-interior-reference'
            issues[why].append(marker(sec,src,v))
    for v in (a-1,z):
        boundary.extend(marker(sec,src,v) for sec,src in hits.get(v,()))
    if ('.rdata',cell) not in hits.get(a,()):
        issues['selected-cell-missing'].append(hex(cell))
    return issues,boundary


def describe(issues):
    return ';'.join(f'{k}='+','.join(v) for k,v in sorted(issues.items()))


def dump(path,fields,rows):
    with path.open('w',encoding='ascii',newline='') as f:
        out = csv.writer(f,delimiter='\t',lineterminator='\n'); out.writerow(fields); out.writerows(rows)


def run(args):
    index = json.loads(pinned(W23/'INDEX.json',PINS['index']))
    need(index['integrity']['generated/sites.tsv'] == PINS['sites'], 'index/sites mismatch')
    need(bool(args.baseline) == bool(args.baseline_sha), 'explicit baseline and baseline SHA required together')
    need(bool(args.proposed) == bool(args.proposal_sha256), 'proposal and SHA required together')
    need(not args.inventory or not (args.proposed or args.baseline), 'inventory may only write default W23 artifacts')
    conf = {num(r['entry']):r for r in table('confidence') if r['tier'] == TIER}
    selected = {a:tuple(num(r[k]) for k in ('cell','run_start','run_end')) for a,r in conf.items()}
    need(len(selected) == 260 and len({b for _,b,_ in selected.values()}) == 117, 'tier census')
    ranked = {num(r['entry']):r for r in table('ranked')}
    proposed = None
    if args.proposed:
        proposed = proposal(pinned(args.proposed,args.proposal_sha256),selected)
        selected = {a:selected[a] for a in proposed}
    ranges = {(b,e) for _,b,e in selected.values()}
    cells = {num(r['cell']):r for r in table('cells') if (num(r['run_start']),num(r['run_end'])) in ranges}
    installs = defaultdict(list); bases = {b for b,e in ranges}
    for r in table('installers'):
        if num(r['base']) in bases:
            installs[num(r['base'])].append(r)
    image = Image(pinned(IMAGE,PINS['image'])); owners,covers = owner_map(pinned(W22/'functions.tsv',PINS['owners']))
    want = {num(r['entry']) for r in cells.values()} | {num(r['source']) for rs in installs.values() for r in rs}
    found,ends,finish,after = sites((args.baseline or W23/'generated')/'sites.tsv',args.baseline_sha or PINS['sites'],selected,ranked,want,proposed)
    wanted = set(); fences = {}; bad_fences = defaultdict(list)
    for b,e in ranges:
        wanted.update(range(b-4,e+4))
    for a in selected:
        # Never materialize an attacker-sized range based on an unverified proposal.
        z = max(ends.get(a,a),a+1)
        wanted.update(range(a-1,z+1)); fences[a] = []
        for side,lo,hi in [('left',found[a].prev_end if a in found else None,a),
                           ('right',z,after.get(a))]:
            if side == 'right' and finish.get(a) not in ('first-ret','exact-ret'):
                continue
            if lo is None or hi is None or not 0 <= hi-lo <= 15 or image.slice('.text',lo,hi-lo) != b'\xcc'*(hi-lo):
                bad_fences[a].append(side); continue
            fences[a].extend(range(lo,hi)); wanted.update(range(lo,hi))
    hits = scan_words(image.raw,image.sections,wanted)
    table_issues = {}; table_rows = []
    for b,e in sorted(ranges):
        allowed = installer_voters(image,installs[b],found,covers,owners)
        issues,left,right,known,later,exterior = run_issues(image,b,e,cells,allowed,hits,found,owners,covers)
        table_issues[b] = issues
        table_rows.append((hex(b),hex(e),'' if left is None else hex(left),'' if right is None else hex(right),
                           len(known),','.join(map(hex,sorted(set(known)))),','.join(later),','.join(map(hex,sorted(allowed))),
                           ','.join(exterior),describe(issues)))
    diagnostics = []; holds = []; by_type = Counter(); alias_totals = Counter(); proposed_details = {}
    for a,(c,b,e) in sorted(selected.items()):
        z = max(ends.get(a,a),a+1); why,edge = body_issues(a,z,c,hits)
        if bad_fences[a] and proposed is not None:
            why['incomplete-body-padding-fence'] = bad_fences[a]
        for byte in fences[a]:
            for sec,src in hits.get(byte,()):
                why['body-padding-reference'].append(marker(sec,src,byte))
        if a not in found or found[a].owner or a in owners:
            why['root-not-listed-vacant'].append(hex(a))
        if proposed is not None and (ends.get(a) != proposed[a] or finish.get(a) != 'exact-ret'):
            why['extent-not-vacant-contiguous-ret'].append(f'{z:#x}:{finish.get(a,"missing")}')
        check = (cells.get(c),ranked.get(a)); fields = ('entry','cell','run_start','run_end','known')
        if any(not r or any(r[k] != conf[a][k] for k in fields) or r['status'] != 'anchored' or r['listing'] != 'listed' for r in check):
            why['inconsistent-selected-record'].append(hex(c))
        for tag in ('entry-alias','body-interior-reference','body-padding-reference'):
            alias_totals[tag] += len(why.get(tag,()))
        tags = sorted(why.keys() | table_issues[b].keys())
        if tags:
            holds.append((hex(a),';'.join(tags))); by_type.update(tags)
            if args.proposed:
                proposed_details[hex(a)] = dict(why) | dict(table_issues[b])
        diagnostics.append((hex(a),hex(b),z-a,finish.get(a,'missing'),','.join(edge),','.join(bad_fences[a]),
                            describe(why),';'.join(sorted(table_issues[b]))))
    if args.inventory:
        dump(HERE/'holds.tsv',('entry','reason'),holds)
        dump(HERE/'diagnostics.tsv',('entry','run','prefix_bytes','prefix_stop','adjacent_body_words_not_interior','unproved_padding','local_counterevidence','table_hold_reasons'),diagnostics)
        dump(HERE/'tables.tsv',('run','end','left_word','right_word','frozen_known_count','frozen_known_targets','later_owned_nonvoters','corroborated_source_word_vas','external_delimiter_refs','counterevidence'),table_rows)
    summary = {'scope':'negative alias screen only','roots_screened':len(selected),'runs_examined':len(ranges),'held':len(holds),
               'hold_counts':dict(by_type),'literal_occurrences':dict(alias_totals),
               'sites_sha256':args.baseline_sha or PINS['sites']}
    if args.proposed:
        summary.update(proposal_sha256=args.proposal_sha256,findings=proposed_details)
    print(json.dumps(summary,sort_keys=True)); return int(bool(args.proposed and holds))


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--inventory',action='store_true',help='write the default negative TSV and forensic inventory beside this script')
    p.add_argument('--baseline',type=Path); p.add_argument('--baseline-sha')
    p.add_argument('--proposed',type=Path); p.add_argument('--proposal-sha256')
    try:
        return run(p.parse_args())
    except (ValueError,OSError,KeyError,struct.error) as err:
        print(f'refused: {err}',file=sys.stderr); return 2

if __name__ == '__main__':
    sys.exit(main())
