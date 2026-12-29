"""Compare ExactKit's recorded observables to ScopePack's independently generated evidence."""
import argparse
import csv
import hashlib
import json
from pathlib import Path


def check(label, actual, expected):
    if json.dumps(actual,sort_keys=True)!=json.dumps(expected,sort_keys=True):
        raise SystemExit(f'WRONG {label}: {actual!r} != {expected!r}')


def part(rows):
    digest=hashlib.sha256(); size=0
    for r in sorted(rows, key=lambda r:r['path']):
        s=int(r['W47_bytes']); size+=s
        digest.update(f"{r['path']}\t{s}\t{r['W47_sha256']}\n".encode('ascii'))
    return {'files':len(rows), 'bytes':size, 'path_size_sha256':digest.hexdigest()}


def main():
    home=Path(__file__).resolve().parent
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--own',type=Path,default=home/'proof.json'); cli.add_argument('--ledger',type=Path,default=home/'file-delta.tsv')
    cli.add_argument('--peer',type=Path,default=home.parent/'ExactKit/evidence.json'); args=cli.parse_args()
    own=json.loads(args.own.read_bytes()); p=json.loads(args.peer.read_bytes()); b=own['baseline']; cm=own['compile_graph']; d=own['derived_data']
    with args.ledger.open('rt',encoding='ascii',newline='') as f: ledger=list(csv.DictReader(f,delimiter='\t'))
    old=[r for r in ledger if r['W47_sha256']]; dirs={di.as_posix() for r in old for di in Path(r['path']).parents if di!=Path('.')}
    partitions={'all':part(old), 'compiler':part([r for r in old if r['path'].startswith(('tools/','generated/','tests/'))]),
                'unchanged':part([r for r in old if r['operation']=='unchanged']),
                'review':part([r for r in old if r['path'].startswith('review/') and r['path']!='review/catalog.json'])}
    for label,expected in partitions.items():
        actual=p['baseline'] if label=='all' else p['baseline'][label]
        check(label,{k:actual[k] for k in expected},expected)
    check('baseline directory count',p['baseline']['directories'],len(dirs)); check('trial',p['trial'],own['trial_index_sha256'])
    check('snapshot',p['snapshot'],b['W45_compiler_receipts']['snapshot_index_sha256']); check('root source manifest',p['source_manifest'],b['root_source_manifest_sha256'])
    check('catalog',p['baseline']['catalog'],b['baseline_catalog_sha256']); check('reader',p['baseline']['reader'],next(r['W47_sha256'] for r in old if r['path']=='review/query.py'))
    check('generated inventory',p['generated_files'],b['source_prefix_census']['generated']); check('authored inventory',p['source_files'],b['source_prefix_census']['tools']+b['source_prefix_census']['tests'])
    inc=cm['literal_include_reach']; counts=inc['literal_directives_all_inputs']
    cm_expected={'test_cases':cm['synthetic_executables'], 'test_support_mentions':cm['all_compiler_edges']-cm['offline_unique_translation_units']-cm['synthetic_executables'],
                 'generated_units':cm['offline_generated'], 'client_units':cm['offline_unique_translation_units'], 'client_literal_closure':inc['offline_reached'],
                 'test_literal_closure':inc['synthetic_union_reached'], 'shared':inc['both_reached'], 'no_literal_reference':inc['manifested_but_not_transitively_reached'],
                 'quoted_includes':counts['quoted'], 'angle_includes':counts['angle']}
    for k,v in cm_expected.items(): check('CMake/'+k,p['cmake'][k],v)
    adds={k:d[k] for k in ('orphans.tsv','contacts.tsv')}; check('derived additions',p['expected'],adds)
    domains={}
    for k,v in d['contact_domains'].items():
        row={'sites':v['sites'],'contacts':v['contact_rows']}
        if k in b['detached_manifests']: row['detached_cpp']=b['detached_manifests'][k]['review_cpp_sha256']
        domains[k]=row
    check('domains',p['domains'],domains); check('orphan totals',p['orphan_totals'],d['orphan_site_census'])
    check('owner roster bindings',p['owners'],{k:b['owners'][k] for k in ('original','published')})
    print(json.dumps({'check':'ExactKit: OK','peer_evidence_sha256':hashlib.sha256(args.peer.read_bytes()).hexdigest(),
                      'partitions':partitions,'cmake':cm_expected,'added':adds,'domains':domains,'orphan_totals':d['orphan_site_census']},indent=2,sort_keys=True))


if __name__=='__main__': main()
