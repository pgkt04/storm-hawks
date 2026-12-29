"""Emit unapproved guest names or accounting for one local Git tree. No blob reads."""

import json
import os
import re
import subprocess
import sys
from collections import Counter
from itertools import pairwise

REVISION = '913311e027f30ba27b887cb5a66569b8ffe7329d'
PREFIX = 'Storm Hawks Sky Race/dev/'
# In W5 resource lookup order, not Git's enumeration order.
TREES = {
    'res': 'c1d13383d72fc31a87fab96894cbc81605af161a',
    'big_res_packed': 'dada90691620aaa5c101838fa92f62f561dde59a',
}
COUNTS = {'res': 3636, 'big_res_packed': 1400}


def pinned_listing() -> bytes:
    # No inherited GIT_DIR, alternates, replacement objects, lazy fetch, or pathspec input.
    env = {k: os.environ[k] for k in ('PATH', 'SYSTEMROOT') if k in os.environ}
    env.update(GIT_NO_LAZY_FETCH='1', GIT_NO_REPLACE_OBJECTS='1', GIT_TERMINAL_PROMPT='0',
               GIT_ALLOW_PROTOCOL='', GIT_CONFIG_NOSYSTEM='1', GIT_CONFIG_GLOBAL=os.devnull)
    cmd = ['git', '--git-dir=.git', '--no-optional-locks', '--literal-pathspecs',
           'ls-tree', '-z', '--full-tree']
    paths = [REVISION, '--', *(PREFIX + root for root in TREES)]
    roots = subprocess.check_output(cmd + paths, env=env)
    expected = ''.join(f'040000 tree {TREES[root]}\t{PREFIX}{root}\0'
                       for root in sorted(TREES)).encode('ascii')
    if roots != expected:
        raise ValueError('pinned resource trees missing or changed')
    return subprocess.check_output(cmd + ['-r'] + paths, env=env)


# W5 vfs_detail::valid_name, byte-wise. This is not an approval check.
EXTENSIONS = frozenset(b'xml txt dat bsd bpf def gui settings chunk cdata dds png model primitives visual'.split())
RESERVED = frozenset(b'con nul prn aux plugin plugins dlls server network dyn updater'.split())
STEM = re.compile(rb'[A-Za-z0-9 _-]+')
DEVICE = re.compile(rb'(?:com|lpt)[0-9]')


def gate_name(name: bytes) -> bool:
    if not 1 <= len(name) <= 259:
        return False
    parts = name.split(b'/')
    if len(parts) > 1 and parts[0].lower() in (b'profile', b'res', b'big_res_packed'):
        return False
    for i, part in enumerate(parts):
        stem, dot, suffix = part.partition(b'.')
        if len(part) > 255 or not STEM.fullmatch(stem) or stem.startswith(b' ') or stem.endswith(b' '):
            return False
        folded = stem.lower()
        if folded in RESERVED or DEVICE.fullmatch(folded):
            return False
        if i == len(parts) - 1:
            return suffix.lower() in EXTENSIONS
        if dot:
            return False
    return False


# Positive directory/extension families only. No expression-like literals, shader or
# script trees, plugin data, media, model/texture formats, or unrestricted text files.
CONFIG = frozenset(b'SHOConfig.xml SHODefaultConfig.xml engine_config.xml resources.xml version.xml'.split())
XML_DIRS = frozenset(b'environments environments/fx gui helpers/environments helpers/flora helpers/lights '
                     b'helpers/misc particles system/data vfx/particles'.split())
ENTITY_XML = frozenset(b'entities/common/capabilities.xml entities/defs/alias.xml entities/entities.xml'.split())
CELL = re.compile(rb'[A-Za-z0-9]{8}[io]\.(?:chunk|cdata)')


def resource_metadata(name: bytes) -> bool:
    directory, _, leaf = name.rpartition(b'/')
    if not directory:
        return leaf in CONFIG
    if directory in XML_DIRS and leaf.endswith(b'.xml'):
        return True
    if name in ENTITY_XML or (directory == b'entities/defs' and leaf.endswith(b'.def')):
        return True
    if directory == b'gui' and leaf.endswith(b'.gui'):
        return True
    if directory.startswith(b'spaces/') or directory.startswith(b'helpers/spaces/'):
        return leaf == b'space.settings' or bool(CELL.fullmatch(leaf))
    return name == b'helpers/blank.cdata'


HEADER = re.compile(rb'([0-7]{6}) (blob|commit|tree) [0-9a-f]{40}')


def inventory(listing: bytes):
    if not listing or not listing.endswith(b'\0'):
        raise ValueError('empty or truncated ls-tree stream')
    totals = {root: Counter() for root in TREES}
    suffixes = {root: Counter() for root in TREES}
    keys = []
    rows = listing.split(b'\0')
    rows.pop()  # final NUL
    for row in rows:
        header, _, path = row.partition(b'\t')
        mode = HEADER.fullmatch(header)
        if not mode or not path.startswith(PREFIX.encode('ascii')):
            raise ValueError('invalid ls-tree record')
        root_bytes, _, name = path[len(PREFIX):].partition(b'/')
        root = root_bytes.decode('ascii')
        if root not in TREES or not name:
            raise ValueError('wrong resource origin or missing relative name')
        count = totals[root]
        count['listed'] += 1
        if mode.groups() != (b'100644', b'blob'):
            count['not_plain_blob'] += 1
        elif not gate_name(name):
            count['outside_w5_name_policy'] += 1
        elif not resource_metadata(name):
            count['outside_metadata_families'] += 1
        else:
            count['retained'] += 1
            suffixes[root][name.rsplit(b'.', 1)[1].decode('ascii')] += 1
            keys.append((root, name.decode('ascii')))

    keys.sort(key=lambda key: (key[1].lower(), key[0] != 'res'))
    shared = []
    for (a, left), (b, right) in pairwise(keys):
        if left.lower() == right.lower():
            if left != right or a == b:
                raise ValueError('ambiguous or duplicate catalog name')
            shared.append(left)
    return keys, {'counts': totals, 'suffixes': suffixes, 'shared': shared,
                  'keys': len(keys), 'distinct_names': len(keys) - len(shared)}


def emit(keys):
    # gate_name guarantees the exact spelling is safe in a C++ narrow literal.
    for root, name in keys:
        yield f'    {{VfsOrigin::{root}, "{name}", VfsApproval::unchecked}},\n'


def main():
    if sys.argv[1:] not in (['keys'], ['report']):
        raise SystemExit('usage: vfs_assets.py keys|report  (from repository root)')
    keys, report = inventory(pinned_listing())
    for root, expected in COUNTS.items():
        if report['counts'][root]['listed'] != expected:
            raise ValueError('incomplete pinned enumeration')
    if sys.argv[1] == 'keys':
        sys.stdout.writelines(emit(keys))
    else:
        report.update(commit=REVISION, resource_trees=TREES, search_order=list(TREES),
                      approval='unchecked', scope='resource names only', blob_reads=0)
        print(json.dumps(report, indent=2, sort_keys=True))


if __name__ == '__main__':
    main()
