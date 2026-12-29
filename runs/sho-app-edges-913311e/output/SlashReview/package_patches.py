"""Render disjoint context diffs; only reads sealed source text and writes beside this file."""
import argparse
import difflib
import hashlib
from pathlib import Path

SRC = Path('C:/Users/z/fun/Storm-Hawks-Skyrace/runs/sho-window-contracts-913311e/source/tools/lift/whole')
OUT = Path(__file__).resolve().parent
sha = lambda b: hashlib.sha256(b).hexdigest()


def source(name,h):
    b=(SRC/name).read_bytes()
    if sha(b)!=h: raise ValueError('frozen source mismatch '+name)
    return b.decode('utf-8')


def sub(text,old,new):
    if text.count(old)!=1: raise ValueError('not a unique source anchor: '+old)
    return text.replace(old,new)


def emit(name, old, new, path):
    rel='tools/lift/whole/'+name
    patch=''.join(difflib.unified_diff(old.splitlines(keepends=True),new.splitlines(keepends=True),'a/'+rel,'b/'+rel)).encode()
    p=OUT/path
    if not p.exists() or p.read_bytes()!=patch:p.write_bytes(patch)
    print(path,sha(patch),'patched',name,sha(new.encode()))


def recognition():
    name='strchr_flow.py'
    old=source(name,'88d6637804babae3a6f6dfa5249d984a1e0a0ab230c6a531c57a8a52e2bf5ff9')
    fragment=(OUT/'alternate_parent.py').read_text(encoding='utf-8').split('ALT_LITERAL = ',1)[1]
    text=sub(old,'def review(export, image, owner, thunks, imports, denied):','ALT_LITERAL = '+fragment+'\n\ndef review(export, image, owner, thunks, imports, denied):')
    text=sub(text,'    spans = [(PARENT, 0x88f125), (ENTRY, END), (0x623416, 0x623417)]\n    for (start, stop), home in zip(spans, (PARENT, ENTRY, 0x6233b0)):',
                  '    spans = [(PARENT, 0x88f125), (ENTRY, END), *((lo, hi) for lo, hi, _, _ in ALT_SPANS)]\n    for (start, stop), home in zip(spans, (PARENT, ENTRY, *(home for _, _, home, _ in ALT_SPANS))):')
    text=sub(text,'    certify(rows)\n    return rows','    certify(rows)\n    certify_alternate(rows, image[ALT_LITERAL - BASE:ALT_LITERAL - BASE + 7])\n    return rows')
    emit(name,old,text,'recognition.patch');return sha(text.encode())


EVIDENCE = '''# Inclusive ranges. Pin every typed operand and every original byte independently
# from the generator-side joined selector witness. No attach, helper, or callback
# authority: these are origins of existing App bind/use rows, not new rows.
ALT_EVIDENCE = (
    (0x4015f3, 0x401615, 0x4014b0, '1380f739d14f8c2cfb33b2052f642a33a5f6710af300db4dbf31d84b2b57bae6',
     '18f9c1b2444278c88695d035d90036f0337a7791876f7dc38e0e53a0dc7ea858'),
    (0x42f170, 0x42f1aa, 0x42f170, '0998db1e98f51bc66ec6dd0e187a27aa21379fe6e07abe36cc39828c95d42049',
     'd108a0c614db57379e8f43dfd5be1c80c316e36353644a460565c6e558dca9fe'),
    (0x6233b0, 0x623416, 0x6233b0, 'a85b5d02aa9410e2099a72b30e1b7cc04f75e54f850a409e93ac068dc97490ec',
     'ae6a8686105f3fcbcee83693ae08850f954743e937da91c2aa5af367037df166'),
)
'''


def seals(flow_hash, guard_hash):
    if len(guard_hash)!=64 or any(c not in '0123456789abcdef' for c in guard_hash): raise ValueError('guard digest')
    name='check_seals.py'; old=source(name,'4707be92cac6ca5df57368fa4a9a156e051c47ab55d60c3c583eb3b87fd6f181')
    text=sub(old,'GRANT_FIELDS = ', EVIDENCE+'GRANT_FIELDS = ')
    text=sub(text,'    end = 0\n    for line in lines[1:]:','    alternate = hashlib.sha256() if window is not None else None\n    ancestors = []\n    end = 0\n    for line in lines[1:]:')
    text=sub(text,'        kinds[kind] += 1','''        if alternate is not None and (0x42f170 <= va < 0x42f1ab or 0x6233b0 <= va < 0x623417):
            alternate.update((line + '\\n').encode('ascii'))
        kinds[kind] += 1''')
    text=sub(text,'            for a, b, inside in interior:', '''            if alternate is not None and goal in (0x4014b0, 0x42f170):
                ancestors.append((va, home, goal, size, form, kind))
            if alternate is not None and (0x42f170 < goal < 0x42f1ab or 0x6233b0 < goal < 0x623417 or
                                          APP_OWNER < goal < 0x623e56):
                need((va, home, goal, kind) == (0x6233db, 0x6233b0, 0x623402, 'branch'),
                     'app-window', 'transfer bypasses an alternate producer or helper tail')
            for a, b, inside in interior:''')
    text=sub(text,'    if window is not None:\n        need(window.hexdigest()', '''    if alternate is not None:
        need(ancestors == [(0x401611, 0x4014b0, 0x42f170, 5, 'CALL', 'call'),
                           (0x694e24, 0x694ce9, 0x4014b0, 5, 'CALL', 'call')],
             'app-window', 'alternate ordinary ancestor edges differ')
        need(alternate.hexdigest() == '6584851f71bbcbe5dfbd8c59693a1b6a4e35fe65e54227165957e0424056d4f3',
             'app-window', 'alternate caller/helper kinds, targets or resumes differ')
    if window is not None:
        need(window.hexdigest()''')
    text=sub(text,'                need(parent == (False, [(0x88f100, 0x88f124)]) and spans == [(APP_OWNER, 0x624124)] and\n                     serial(e.listing(parent[1]))', '''                # One listing scan, including the retained W20 parent.
                witnesses = e.listing([(0x88f100, 0x88f124), *((lo, hi) for lo, hi, *_ in ALT_EVIDENCE)])
                for lo, hi, who, ir_hash, byte_hash in ALT_EVIDENCE:
                    homes = [(owner_va, thunk, a, b) for owner_va, (thunk, ranges_) in bodies.items()
                             for a, b in ranges_ if a <= hi and lo <= b]
                    need(len(homes) == 1 and homes[0][:2] == (who, False) and homes[0][2] <= lo <= hi <= homes[0][3] and
                         serial([r for r in witnesses if lo <= r[0] <= hi]) == ir_hash and
                         digest(e.code(lo, hi + 1 - lo)) == byte_hash, 'app-flow', f'changed alternate witness {lo:#x}')
                need(e.code(0x8ab010, 7) == b'Device\\0', 'app-flow', 'alternate literal or terminator differs')
                need(parent == (False, [(0x88f100, 0x88f124)]) and spans == [(APP_OWNER, 0x624124)] and
                     serial([r for r in witnesses if 0x88f100 <= r[0] <= 0x88f124])''')
    text=sub(text,'# The checked tuple selects just this caller. The hash includes','# The checked tuple selects only the reviewed parents. The hash includes')
    text=sub(text,'and the sole permitted parent. Pin the','and the original permitted parent. Pin the')
    text=sub(text,'74c568640838dfc22daf3ff79946f2ffa50cb9faa656f2a2dbab17825b52fa78',guard_hash)
    text=sub(text,"            'whole/app_strchr.hpp':", "            'integer/call_policy.hpp': '1fb829d82b1bc450682f1579964d604166fa9a897b97d59db5ad4d2a61631396',\n            'whole/app_strchr.hpp':")
    text=sub(text,"            'whole/bounded_strchr.hpp':", "            'whole/path_profile.hpp': '7857b0bd1036c7f881ffa3165d9737df3f7bc4d18abd35f9ce5cbca5d3d91372',\n            'whole/command_guard.hpp': '0ce9f5d3f72fab2c606153e41ea1049d6e4095343bf9e2f4714cc92d80bd0e02',\n            'whole/bounded_strchr.hpp':")
    text=sub(text,"compiler.get('tools/lift/whole/strchr_flow.py') == digest((lift / 'whole/strchr_flow.py').read_bytes())", "compiler.get('tools/lift/whole/strchr_flow.py') ==\n         '"+flow_hash+"' == digest((lift / 'whole/strchr_flow.py').read_bytes())")
    text=sub(text,'        pinned(source, LISTING)','''        pinned(source, LISTING)
        pinned(source.with_suffix('.gz.widths'), 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f')''')
    emit(name,old,text,'check_seals.patch')


if __name__=='__main__':
    argparse.ArgumentParser(description=__doc__).parse_args()
    guard = (OUT.parent/'LiveSlash/app_strchr.hpp').read_text(encoding='utf-8').encode('utf-8')
    guard_sha = sha(guard)
    if guard_sha != '89d42c76d0c569a926c37cf6b1225e46d377ccbcaeadabcea1d2f46f71cd143b':
        raise ValueError('unreviewed LiveSlash ancestor guard')
    seals(recognition(), guard_sha)
