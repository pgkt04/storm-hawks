"""Compare inert synthetic TSV/route metadata classifications to the declared golden results."""
from io import BytesIO
import json
from pathlib import Path
import sys

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import score


def owners(rows):
    for entry, parts, *thunk in rows:
        width = sum(int(hi,16)-int(lo,16)+1 for lo,hi in (p.split('-') for p in parts.split(';')))
        yield dict(entry_va=entry, inclusive_ranges=parts, body_byte_count=width, thunk=str(thunk[0] if thunk else 0))


def site_stream(rows):
    lines = ['va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason']
    lines.extend('\t'.join([pc, str(size[0] if size else 1), '0', owner, op, kind, dst, reason])
                 for pc,owner,op,kind,dst,reason,*size in rows)
    return BytesIO(('\n'.join(lines)+'\n').encode())


def measured(data):
    ranges = score.Ranges(owners(data['owners']))
    sites = score.Sites(site_stream(data['sites']), ranges)
    rows = [dict(phase=p, id=i, relation=t, record=r, site=s, target=d, evidence_needed='synthetic')
            for p,i,t,r,s,d in data['witnesses']]
    routes = [dict(script=name, record_file_offset=rec, offset_target_pairs=pairs) for name,rec,pairs in data['routes']]
    index = score.route_index(routes)
    policy = {int(p, 16):v for p,v in data['policy'].items()}
    phases, dispatch = score.score_rows(rows, ranges, sites, policy, index)
    walk_results = {}
    for name,root,limit,depth in data['walks']:
        w = score.walk(sites, policy, dispatch, int(root,16), limit, depth)
        walk_results[name] = [w['states'],w['root_return_shapes'],w['cuts'],
                              [[v['site'],v['category'],v['cause']] for v in w['frontier']]]
    bare = score.score_rows(rows,ranges,None,policy,index)[0]['startup']
    malformed = {}
    def query(row):
        return score.Sites(site_stream([row]), ranges).get(int(row[0],16))
    for name, operation in [
        ('overlap', lambda: score.Ranges(owners(data['owners']+[['103','102-103']]))),
        ('straddling_site', lambda: query(['102','100','MOV','native','','',2])),
        ('lying_owner', lambda: query(['120','121','RET','ret','',''])),
        ('unsorted_sites', lambda: score.Sites(site_stream(data['sites'][::-1]), ranges)),
        ('ambiguous_script_edge', lambda: score.route_index(routes+[dict(routes[0], offset_target_pairs='7:other')]))]:
        try:
            operation()
            malformed[name] = 'accepted'
        except ValueError:
            malformed[name] = 'rejected'
    def column(k):
        return {p:r[k] for p,r in phases.items()}
    return dict(startup_statuses={v['id']:v['status'] for v in phases['startup']['evidence']},
                missed=column('missed_edges'), callback_unknown=column('callback_activation_unknown'),
                indirect_unknown=column('indirect_resolution_unproved'), runtime=column('runtime_status'),
                walks=walk_results, range_only=dict(unmeasured=bare['unmeasured_native_witnesses'],
                selected_stops=bare['selected_native_stops']), malformed=malformed)


if __name__ == '__main__':
    fixture = json.loads((HERE/'negative-fixtures.json').read_text(encoding='utf-8'))
    actual = measured(fixture)
    print(json.dumps(actual, indent=2, sort_keys=True))
    if actual != fixture['expected']:
        sys.exit('synthetic metadata did not match all expected classifications')
