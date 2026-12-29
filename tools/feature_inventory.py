"""Check FEATURES.md against the verified scripts and the baseline commit."""
import ast
from collections import Counter
import json
from pathlib import Path
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
VERIFIED = ROOT/'runs/sho-python252-913311e/verified'
BASELINE = '8cfa52ad4'
STATES = ('baseline', 'restored', 'partial', 'pending', 'open', 'server', 'absent')
FEATURE = re.compile(r'\| ([A-Q]\d+) \|')
SCRIPT = re.compile(r'\| \[[^]]+\]\(runs/[^)]*/sources/entities/([^)]+)\.py\.txt\) \| ([\w -]+?) \| .* \| ([^|]+) \|$')
CITATION = re.compile(r'`([\w./ -]+?)(?::(\d+)(?:-(\d+))?)?`')


def baseline(path):
    result = subprocess.run(['git', 'show', f'{BASELINE}:{path}'], cwd=ROOT, capture_output=True, check=True)
    return result.stdout.decode('utf-8')


def cited_lines(name):
    """Length of the cited file, or None when the text is not a file citation."""
    if ' ' in name or name.endswith('/'):
        return None
    if name.startswith(('Bitcasters/', 'client/', 'common/')):
        base = 'client/' if name.startswith('Bitcasters/') else ''
        path = VERIFIED/'sources/entities'/(base+name+'.py.txt')
        # Mode and layer names can differ only by case, which Windows ignores.
        if path.name not in (p.name for p in path.parent.glob('*.txt')):
            raise FileNotFoundError(name)
        return len(path.read_text(encoding='utf-8').splitlines())
    if name.endswith(('.py', '.cpp', '.hpp')) and not name.startswith('tools/'):
        return len(baseline('standalone/'+name).splitlines())
    return None


def main():
    text = (ROOT/'FEATURES.md').read_text(encoding='utf-8')
    problems = []
    scripts, features = {}, {}
    for number, line in enumerate(text.splitlines(), 1):
        if match := SCRIPT.match(line):
            module, use, rows = match.groups()
            if module in scripts:
                problems.append(f'line {number}: {module} listed twice')
            scripts[module] = use, rows
        elif match := FEATURE.match(line):
            key, state = match[1], line.rstrip(' |').rsplit('|', 1)[-1].strip().strip('`')
            if key in features or state not in STATES:
                problems.append(f'line {number}: duplicate row or unknown state in {key}: {state!r}')
            features[key] = state

    verified = {row['module'].removeprefix('entities/')
                for row in json.loads((VERIFIED/'report.json').read_text())['rows']}
    problems += [f'script not listed: {name}' for name in sorted(verified-scripts.keys())]
    problems += [f'unknown script: {name}' for name in sorted(scripts.keys()-verified)]

    embedded = next(ast.literal_eval(node.value) for node in ast.parse(baseline('standalone/prepare.py')).body
                    if isinstance(node, ast.Assign) and getattr(node.targets[0], 'id', None) == 'GAME')
    runs = {name.partition('/')[2].removesuffix('/__init__').replace('/', '.')
            for name, (use, _) in scripts.items() if use == 'Runs'}
    problems += [f'wrong baseline use: {name}' for name in sorted(runs ^ set(embedded))]

    uses = Counter(use for use, _ in scripts.values())
    stated = {use: int(count) for use, count in
              re.findall(r'^\| (Runs|Stand-in|Not used|Online|Tool) \| (\d+) \|', text, re.M)}
    if stated != uses:
        problems.append(f'script counts say {stated}, rows say {dict(uses)}')
    for module, (_, rows) in scripts.items():
        for start, end in re.findall(r'([A-Q]\d*)(?:-([A-Q]\d+))?', rows):
            for key in filter(None, (start, end)):
                if key not in features and not (len(key) == 1 and any(f[0] == key for f in features)):
                    problems.append(f'{module}: no feature row {key}')

    lengths = {}
    for name, first, last in CITATION.findall(text):
        try:
            length = lengths[name] if name in lengths else lengths.setdefault(name, cited_lines(name))
        except (FileNotFoundError, subprocess.CalledProcessError):
            problems.append(f'no such file: {name}')
            lengths[name] = None
            continue
        if first and length is not None and not 0 < int(first) <= int(last or first) <= length:
            problems.append(f'line outside file: {name}:{first}')
        if first and length is None:
            problems.append(f'unrecognised citation: {name}:{first}')

    print(f'{len(scripts)} scripts, {len(features)} features:',
          ', '.join(f'{count} {state}' for state, count in Counter(features.values()).most_common()))
    if waiting := [key for key, state in features.items() if state == 'pending']:
        print('Pending:', ' '.join(waiting))
    print('\n'.join(problems) or 'Citations and script list are consistent')
    return bool(problems)


if __name__ == '__main__':
    sys.exit(main())
