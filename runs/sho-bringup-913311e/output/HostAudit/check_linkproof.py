"""Independent W4 map replay of LinkProof's strict verifier. Text parsing only."""
import importlib.util, json, re, shutil, sys, time
from pathlib import Path
repo, w = Path(sys.argv[1]), Path(sys.argv[2])
gen = repo / 'runs/sho-whole-913311e/generated'
link_map = repo / 'runs/sho-whole-913311e/build/skyrace-offline.map'
scratch = w / 'logs/HostAudit/generated'
scratch.mkdir(parents=True, exist_ok=True)
def load(path, name):
    spec = importlib.util.spec_from_file_location(name, path)
    m = importlib.util.module_from_spec(spec); spec.loader.exec_module(m); return m
strict = load(w / 'output/LinkProof/strict_link_metadata.py', 'strict')
old = load(repo / 'tools/lift/whole/check_link.py', 'old')
for n in ('program.json', 'functions.tsv'):
    shutil.copyfile(gen / n, scratch / n)
names = re.findall(r'^Transfer (\w+)\(Machine&,u32\);$', (gen / 'program.cpp').read_text('ascii'), re.M)
for p in sorted((gen / 'operations').glob('*.cpp')):
    names += re.findall(r'^(?:void|bool) (op_\w+)\(Machine& m,u32 pc', p.read_text('ascii'), re.M)
(scratch / 'link_symbols.txt').write_text('\n'.join(names) + '\n', 'ascii', newline='\n')
def run(label, module, path):
    t = time.time()
    try: r = module.inspect_map(scratch, path); r = {k: r[k] for k in ('functions', 'blocks', 'operation_bodies', 'entry_symbol_rva')}
    except Exception as e: r = f'{type(e).__name__}: {e}'
    print(label, module.__name__, r, f'{time.time()-t:.1f}s')
print('manifest', len(names), len(set(names)))
for m in (old, strict): run('original', m, link_map)
text = link_map.read_text('utf-8')
op = next(n for n in names if n.startswith('op_'))
part = next(n for n in names if n.startswith('part_'))
alt = scratch / 'mutated.map'
for label, a, b in (('renamed-op', op, op[:-16] + '0' * 16), ('renamed-part', part, 'part_00000001')):
    alt.write_text(text.replace('whole::' + a + '(', 'whole::' + b + '('), 'utf-8')
    for m in (old, strict): run(label, m, alt)
alt.unlink()
