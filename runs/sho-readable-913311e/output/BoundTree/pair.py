"""Compare inventories in the two independent *pre* receipts; never read either project."""
from collections import Counter
import json
from pathlib import Path
import sys


def agree(name, left, right):
    if left != right:
        raise ValueError('inventory disagreement: ' + name)


def compare(ours, peer):
    inv = ours['inventory']
    build = peer['compiler']
    review = peer['review']
    prior = peer['receipts']
    extra = set(inv['receipts']) - set(prior)
    agree('common prior pins/sizes', {k: inv['receipts'][k] for k in prior},
          {k: [v['sha256'], v['bytes']] for k, v in prior.items()})
    for key in inv['compiler']:
        extra.remove('runs/sho-machine-fields-913311e/' + ('' if key.startswith('generated/') else 'source/') + key)
    agree('other committed inputs', extra, {'runs/sho-gap-methods-913311e/seeds.tsv',
          *('runs/sho-mixed-tails-913311e/' + k + '.tsv' for k in ('seeds', 'secondary', 'last'))})
    agree('compiler pins and size', ours['compiler'],
          dict(count=build['files'], bytes=build['bytes'], digest=build['ledger']))
    agree('directory census', Counter(k.rsplit('/', 1)[0] for k in inv['compiler']), build['by_directory'])
    agree('compiler manifest', ours['source_manifest'], build['source_manifest'])
    manifest = prior['runs/sho-native-fields-913311e/source-manifest.json']
    agree('root receipt', ours['source_manifest'], manifest['sha256'])
    agree('cpp groups', ours['cpp'], dict(active=build['cpp']['non_test'], synthetic=build['cpp']['tests'],
          host=len(build['cmake']['explicit_cpp']), generated=build['cmake']['listed_cpp']))
    agree('host units', {k for k in inv['compiler'] if k.startswith('tools/') and k.endswith('.cpp')},
          set(build['cmake']['explicit_cpp']))
    agree('review census', ours['immutable_review'], dict(count=len(review['copies']),
          bytes=review['copy_bytes'], digest=review['copy_ledger']))
    agree('review paths and pins', {k: v[0] for k, v in inv['immutable_review'].items()}, review['copies'])
    agree('detached sizes', {k: v['bytes'] for k, v in ours['detached'].items()}, review['overlay_bytes'])
    agree('authority', (ours['runtime_authority'], ours['observed_gameplay']),
          (peer['runtime_authority'], peer['observed_gameplay']))
    payloads = len(review['copies']) + review['derived_files'] + 1  # query.py
    agree('payloads', payloads, review['pinned_catalog_entries'])
    agree('review including catalog', payloads + 1, review['physical_review_files'])
    compiler_and_review = build['files'] + review['physical_review_files']
    # The board clarified that the mandatory duplicate of the native receipt is at project root.
    total = compiler_and_review + 1
    agree('project with separate root manifest', ours['expected_files'], total)
    reported = review['physical_project_files']
    if reported not in (compiler_and_review, total):
        raise ValueError('unexplained peer file census')
    return dict(common_receipts=len(prior), additional_seeds=sorted(extra), compiler=ours['compiler'],
                copies=ours['immutable_review'], peer_reported_files=reported, root_manifest=manifest,
                peer_omitted_root_in_count=reported != total, required_project_files=total,
                physical_review_files=payloads + 1, review_entries=payloads, compiler_plus_review=compiler_and_review)


if __name__ == '__main__':
    own, partner = (json.loads(Path(arg).read_bytes()) for arg in sys.argv[1:])
    print(json.dumps(compare(own, partner['evidence']), indent=2, sort_keys=True))
