"""Join selected bootstrap landmarks in inert W5/W6 reports. No package or binary inputs."""
import argparse
import bisect
import csv
import gzip
import hashlib
import json
import re
import struct
from collections import Counter, defaultdict
from pathlib import Path

IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
R1 = Path('runs/sho-wave1-913311e')
R2 = Path('runs/sho-wave2-913311e')
W5 = Path('runs/sho-bringup-913311e')
W6 = Path('runs/sho-init-913311e')
OWNERS = W6/'export/functions.tsv'
PCODE = W6/'export/indexed/sho.text.jsonl.gz'
INDEX = PCODE.parent/'index.json'
BANDS = Path(str(PCODE)+'.tsv')
REGS = Path(str(PCODE)+'.registers.tsv')
SITES = W5/'generated/sites.tsv'
PAGES = W5/'generated/image_data.cpp'
START = W5/'checks/startup.json'
DISPATCH = W6/'output/BindingLoss/dispatch.json'
IMPORTS = R2/'output/ImportPolicy/sites.tsv'
BINDINGS = R1/'output/BindingIndex/bindings_ext.tsv'
COLD = R1/'output/ColdStart/startup-order.json'
CAND = R1/'output/SourceSelect/export/candidates/entities'
PINS = {
    OWNERS:'d60d2f5078df36870fa1a2d9294481a1f49fd261d4bc41744ba7a2001b9c81b3',
    PCODE:'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
    SITES:'8d2b4eac64d5c39018acab053120ce5ec38c52b862f3644f55f682311d986b98',
    PAGES:'a7dbfbab21a64d6cd4de0adff8018f000f62f8f2d1dfc009ee5c4e35d4435c19',
    START:'fdd1d8689eae7a9610d9e8f924c19ebc24408a6cd9b6d2a4d68d267da6b9b450',
    DISPATCH:'6e45a83213e08bce44eb7baa888ee825420e178d942ee2efbb79111306578050',
    IMPORTS:'95fcd62539f1e6bcf51b8edd17527e022d4dfec4c95a639463503ff78d000d63',
    BINDINGS:'bdc4b98f64add6a9cbf4ccb287a0309a85aceac83310b206a4c1555486b66bb8',
}
# These are review landmarks, not a sequence for dispatch. Only an instruction's own
# p-code flow_op/target proves an edge; consecutive sites can be nested or alternatives.
ROUTES = [
 ('crt','prerequisite','window','694faa 694faf 694d78 695734 694ec8 694f71 6955fe 694f76 695763 694f90 69573a 6958aa 694da1 69572e 694de2 694e24',
  'Fresh-state CRT, two C initializers, then 1,301 non-null C++ entries. W6 owns the three direct callees W5 marked unresolved at 694f71/76/90. This is extent evidence, not their effects or authorization for the C or C++ table. Preserve frames, memory, thread, locks, order and failure; no WinMain shortcut.'),
 ('resources','prerequisite','window','4014e2 4010c3 4010d2 401262 404880 404204 4042e7 40349a 40433d 404371 40444f 40449c 40450c 402710 4014ec',
  'Mutable WinMain tail, not CRT argv. Empty tail/no environment override: module paths.xml, ../res then ../big_res_packed, append/first-hit. Guest CWD is a separately selected profile, not a third resource root. Do not probe the host, unpack assets, or report success on a missing input.'),
 ('window.class','required','window','4014f2 4014f5 4014fa 4014fb 401512 401516 40151d 401524 401527 40152a 401531 401537 40153a',
  'Class record at EBP-0x38: style 3, stored guest callback 4012b0; hInstance and cursor from LoadCursorA(hInstance,1002). RegisterClassA returns ATOM in AX; zero exits before CreateWindowExA. A pointer in a class record is not a call or callback grant.'),
 ('window.create','required','window','401540 401546 401548 40154a 40154e 401550 401552 40155b 401561 401566 40156e 401573 401578 40157e 401583 401585 40158e 401592 401595 40159c',
  'One GetSystemMetrics slot loaded into ESI; three register calls query 32,33,4. CreateWindowExA: exStyle 0, class App, title via writable pointer a0d00c, style 0xcf0000, x=y=CW_USEDEFAULT; size uses metric results. ESI receives the returned HWND, passed to ShowWindow and UpdateWindow without an intervening non-null check. No real HWND or visible client area evidenced.'),
 ('window.events','required','first_update','4015a2 4015b4 4015b8 4015c4 4015ce 4015e0 4015e8 401646 401653 401675 401679 40167e 401684 40168e 4016a4 4016af 4016c4',
  'Initial PeekMessageA(PM_REMOVE) drains before timeBeginPeriod and App. In the later loop, message consumed → WM_QUIT (0x12) exits or translate/dispatch then retry; no message → App update. WndProc registration, synchronous messages and callback ABI/lifetime are separate. No fake queue, timer, or event injection.'),
 ('window.callback','conditional','window','4012b0 4012fd 4013d3 4013e1 4013e8 4013f2 401424 40145d 401486 401494',
  'WndProc alternatives: default procedure, client-rect/DC/fill, quit, and a render-context/cursor arm. Even a paint/fill request is not a scene, and this callback can reference the render context: Device init is not guaranteed to be the first render-context access.'),
 ('app.configuration','required','first_update','401600 42b33d 42b341 42b351 42b3f7 42b43d 42b5ab 401611 401616 401618 40161b',
  'App constructor: FP state; resources.xml then selected engine configuration through VFS, timestamp calibration. WinMain passes HWND to App init; a false result destroys the window and exits, not a first frame.'),
 ('app.dispatch','required','first_update','42f1a3 623e3e 623e44 623e46 623e4f 623e51 623e53 623e58 623e6a 623e87 623ed0 623ed9 623eec 623ef7 623efd 623eff 623f00 623f02 623f04 623f09 623f11 624022 6240f0 42f2c3 42f2ce 6230d0 6230d7 6230d9 6230db 6230eb 623103 623112',
  'Strchr is loaded into EBX; the slash-search consumers are not task calls. Root slot 0 then two levels of copied task/group receiver slot 0 only if all objects survive, register, sort and return appropriately. Zero AL short-circuits. See named group rules/cell evidence, no closed indirect set.'),
 ('device.input','required_on_device_path','first_update','426754 650aca 696ca0 426759 42675b 426790',
  'InputDevices setup reaches DirectInput8Create via thunk. False AL before Winsock → failure path to 42755f, not permission to pretend a keyboard/device exists. No physical input or host COM.'),
 ('device.statistics','conditional_not_renderer','first_update','4266ac 4266ba 45e01d 45de41 45de53 45de5f 45de86',
  'Optional PSAPI/GetProcessMemoryInfo on non-null statistics receiver and cache miss; other arms expose clock and GlobalMemoryStatus. These precede input/network on some paths; not prerequisites to draw pixels, and not a DLL search authorization.'),
 ('device.network','forbidden_effect_on_original_path','first_update','42679c 7bfbcd 4267a1 4267a8 46ef30 4267b3 43eff0 43ee2e 457b74 7bdd7b 43ee9a 43eea3 43ef3c 7c24f8 7c2193 7c05f8 7cc05d 7cc0b9',
  'Original startup can request Winsock, updater singleton/path setup and ConnectionControl; branches include Mercury socket, logger socket/bind/broadcast, wait. Deny independently before dispatch. The later Python marker does not prevent these requests. On the unmodified gated path this is a blocker, not a safely skipped task.'),
 ('graphics.factory','required_on_render_path','local_scene_visible','426816 5a751b 5a7530 5a7199 5a719b 696d8a 5a71a0 5a71dd 5a71df',
  'Render-context accessor; constructor on cache miss → Direct3DCreate9(SDK version 32) thunk. Must distinguish reference lifetime, null adapter interface and device capability enumeration from an actual logical device.'),
 ('graphics.device','required_on_render_path','local_scene_visible','426fbd 4220ae 4220c0 4220fb 427035 5a807e 5a8121 5a8157 5a823d 5a824f 5a8257 5a825c 5a826f 5a8275 5a827b 5a8290 5a8298',
  'Window bounds and context/device setup. 5a823d loads context+0xa0, 5a824f takes its vtable; +0x40 (IDirect3D9::CreateDevice ABI candidate) with presentation parameters/output; signed HRESULT at 5a827b. Negative and retry arms exist. Object type, adapter selection, output lifetime and success are not established.'),
 ('graphics.helpers','conditional_dependency','local_scene_visible','4231f9 696cac 42b87e',
  'D3DX9_36 is an ordinary import, not the D3D9 device factory. D3DXMatrixMultiply has Device render and Camera tick callers; availability of 39 named helper imports is not evidence all 39 occur before the initial scene. No DLL download or native math fallback.'),
 ('audio','optional_success_not_optional_boundary','first_update','4273ea 813d16 817958 813d1d 813d2b 813d2f 813d77 4273ef 4273f1 4273f8 427400',
  'FMOD Event factory via thunk; success enables vslot 0. On create/init error original code clears pointer. At the Device caller false logs and rejoins at 427400 (unlike DirectInput). Optional audio success; W5 still denies the call. No assumed skip, silent stub, plugin scan or DLL load.'),
 ('script.bootstrap','required','initial_geometry_request','42f8a6 44cc2c 65ab64 65ab74 65ab79 65a7bf 657387 44cd5e 44ce2a 47ebd3 47ee19 42fc99 47cd5f',
  'Embedded Python initialization, fixed module path, queued method/provider/type jobs (+4), log, entities.xml and entity imports before explicit personality import. Provider can dereference mutable +0xc. Keep log guest-only, no arbitrary imports/evaluation/extensions. An entity module may already import personality.'),
 ('personality','required','initial_geometry_request','42c88e 42cd90 42ce07 42ce30',
  'Finale personality import, init, generated import statement, start. Named call helper 657140 at both init and start does not prove either Python body ran. Keep generated text unevaluated; only fixed reviewed semantics could support it.'),
 ('frame.dispatch','required','local_scene_visible','4016a4 42ae0e 42ae3d 42ae50 42ae53 42ae65 42ae6c 42aeaa 42aeb3 42aeb6 621c40 621c5d 621c5f 621c62 42aee8 42aefb 42aefe',
  'On one update arm root+8 tick; a further successful condition permits root+0xc draw. Alternate root+0x10 is not a draw witness. Root draw cell points to 621c40, whose listed instructions (including child+0xc call at 621c62) have no W6 owner. Receiver/order/lifetime and indirect calls remain blocked, independent of CRT.'),
 ('frame.render','required_on_render_path','local_scene_visible','422f9b 422fa2 422fbd 422fc3 422fce 430120 430187 4301b9 4226c8 5a3c1f 5a3c2a 5a3c30 4226cd 4226d2 4226d8 4226da 4226dd 4226de 4226df 4226e0 4226e1 4226e2',
  'Conditional leaf draw cells: Device may clear (device+0xac; flags 7), World has separate work, Finale may end scene (+0xa8, counter-dependent) then present (device+0x44, receiver plus four args). These COM method names are ABI inferences for the candidate receiver, not direct targets. A window, clear, update, or Present request need not contain mapped world geometry.'),
 ('network.recurring','forbidden','recurring_and_teardown','422eeb 43ea01 422f06 7b39e1 7b3a5b 490453 4901d1 48ff56 7b3e39',
  'Connection polling even when not logged in. Watcher and discovery have distinct guarded receive and teardown paths. Deny transport, host lookup and broadcast in startup/frame/request/teardown; denied or absent evidence is not a zero-attempt observation.'),
 ('download','forbidden','never','4267a8 46ef30 42fc99 47cd5f 47c67b 47beb4 470eaa 45cd54 47beeb 47bf06',
  'Stock updaterEnabled defaults false. Do not install dyn/ overlay, scan/update a catalogue, accept server orders, stage files, download, install, delete or rewrite. Worker has distinct download and install calls; pending flag and relaunch are separately guarded. The external updater/toolchain is a different executable, not a prerequisite.'),
 ('relaunch','forbidden','never','477bca 4765f1 43ebfc 47847f 44c429 420438 420441 420454',
  'Script install/relaunch, pending relaunch at frame time and direct restart can converge on process creation with the command line. None is needed for a window/scene. No child process, shell, external updater, runtime installer, system DLL resolver or internet fallback.'),
]
# Every nonterminal site here must have one direct control transfer to the exact
# W6 owner of the next site. This checks nested call chains, not dominance inside a body.
CHAINS = [
 ('window','crt','694faf 694e24 401585','Window creation after command and class checks; failure/stop alternatives remain terminal.'),
 ('module_path','resources','694faf 694e24 4014e2 401262 404880 4042e7 40349a','Empty command tail and empty resource-vector/XML module-dir arm.'),
 ('class','window.class','694e24 401531','Registers a guest callback; not an invocation.'),
 ('app_root','app.dispatch','401611 42f2ce','Unresolved root receiver slot 0.'),
 ('slash_search','app.dispatch','401611 42f1a3 623e4f','First slash search, conditional on prior constructions and slot read.'),
 ('psapi','device.statistics','4266ba 45e01d 45de41','Conditional getter/cache miss.'),
 ('input','device.input','426754 650aca 696ca0','Import thunk. Failure exits this task.'),
 ('mercury','device.network','4267b3 43eff0 43ee2e 457b74 7bdd7b','First-use and allocation-dependent path; blocked independently.'),
 ('logger','device.network','4267b3 43eff0 43ef3c 7c24f8 7c2193 7c05f8 7cc05d','First-use logger search/broadcast path; never dispatch.'),
 ('d3d_factory','graphics.factory','426816 5a7530 5a719b 696d8a','Render-context first construction; imported factory, not device or presentation.'),
 ('d3d_device','graphics.device','427035 5a8275','New-device arm, conditional interface/receiver slot +0x40.'),
 ('audio_factory','audio','4273ea 813d16 817958','Opaque imported audio boundary; failure and continued Device initialization are distinct.'),
 ('script_interpreter','script.bootstrap','42f8a6 44cc2c 65ab64','Interpreter initialization in the original; no loading or evaluation.'),
 ('script_jobs','script.bootstrap','42f8a6 44cc2c 65ab79 65a7bf','Unresolved queued receiver +4; not the task vtable.'),
 ('entity_import','script.bootstrap','42f8a6 44ce2a 47ee19','Entity imports before explicit personality import.'),
 ('stocktake','download','42fc99','Target contains the config guard at 47cd5f; guard is a data comparison, not a nested call.'),
 ('first_update','frame.dispatch','4016a4 42aeb6','Only on appropriate update arm; computed root +0xc, not proof of a child draw.'),
 ('logical_end_scene','frame.render','4226c8 5a3c30','Only when counter reaches zero, candidate IDirect3DDevice9 +0xa8.'),
 ('logical_present','frame.render','4226e2','Finale draw receiver is not proved; D3D9 Present signature candidate at +0x44.'),
 ('frame_poll','network.recurring','422eeb 43ea01','No-login connection poll still possible.'),
 ('script_install','relaunch','477bca 4765f1 420441','Separate public install path; no server or config proof.'),
 ('pending_relaunch','relaunch','43ebfc 47847f 420441','Pending state after worker; not guarded by the caller being an online UI.'),
 ('direct_restart','relaunch','44c429 420441','Independent of updaterEnabled.'),
]
# This matrix is the compact consumer view. Route IDs point to detailed examples.
CONTRACTS = [
 ('guest_runtime','window',['crt'],'Faithful x86 memory, stack/return, FP/thread state, CRT inputs, ordered initialization and error propagation.'),
 ('local_namespace','window',['resources','app.configuration'],'Separate module path, ordered resource search and explicit profile CWD. Closed local data identities; reject missing or ambiguous inputs rather than acquiring them.'),
 ('window_object','window',['window.class','window.create','window.callback'],'One registered class/callback ABI, guest instance, cursor and metrics; non-null identity of the window that is shown and updated. Handle lifetimes and failures are material.'),
 ('event_time','first_update',['window.events','frame.dispatch'],'Message ordering, quit/idle, time resolution and monotonic guest scheduling. No host timer/message pump or preselected event outcomes.'),
 ('receiver_dispatch','initial_geometry_request',['app.dispatch','script.bootstrap'],'Proven registration and receiver identity/lifetime for each call, exact task ordering and return-dependent progression. Never invoke a raw vptr.'),
 ('input','initial_geometry_request',['device.input'],'Logical input capability and acquired device state required by Device/App success, even before login. Actual host peripherals are not required or permitted by this analysis.'),
 ('graphics','local_scene_visible',['graphics.factory','graphics.device','graphics.helpers','frame.render'],'Adapter capabilities and mode, window/device association, validated resources/transforms, draw targets, state, scene begin/end and presentation semantics. A Present-shaped call does not identify what was drawn.'),
 ('script_scene','initial_geometry_request',['script.bootstrap','personality'],'Restricted embedded runtime semantics, ResMgr/BigWorld bindings, correct local space/geometry identities, camera and script-visible events. Registration names are not implementations.'),
 ('scene_delivery','offline_preview',['personality','frame.dispatch','frame.render'],'Mapping-backed load readiness, due callbacks, same-space viewer/model/camera and same-window draw/present. Text, plugins, callbacks, profiles and assets are not opened or executed by this review.'),
]
CANDIDATE_LINES = {
 'common/Util.py.txt':["SPACE_NAME = 'saharr_test_2'"],
 'client/ConnectionManager.py.txt':['from Util import SPACE_NAME, ignore','self.spaceID = BigWorld.createSpace()','self.geometryID = addGeometry(self.spaceID, SPACE_NAME)'],
 'client/Bitcasters/Const.py.txt':["return BigWorld.addSpaceGeometryMapping(spaceID, None, 'spaces/' + space_name)","return BigWorld.createEntity('SpaceViewer', spaceID, 0, pos, dir, {})"],
 'client/LoadScreenController.py.txt':['def __init__(self, screen, low=0.0, high=1.0, threshold=0.95, callback=None):','status = BigWorld.spaceLoadStatus(-1) ** 0.5','if status >= self.threshold:','self.callback()'],
}
BIND_NAMES = {'ResMgr.openSection','BigWorld.createSpace','BigWorld.addSpaceGeometryMapping','BigWorld.spaceLoadStatus','BigWorld.callback','BigWorld.time','BigWorld.camera','BigWorld.createEntity','BigWorld.controlEntity','BigWorld.listVideoModes','BigWorld.setGraphicsSetting'}
TABLES = {'root':0x8c64f8,'Device/App':0x8a8694,'Script/App':0x8a86d4,'Camera/App':0x8a8700,'Canvas/App':0x8aa5fc,'World/App':0x8a8754,'GUI/App':0x8a87b4,'Finale/App':0x8a93c4}
SCENES = [
 ('initial_geometry_request',[3,4,5],['Finale.init -> BWPersonality.init@0x467 +420 ConnectionManager', 'ConnectionManager.__init__@0x183 +56 createSpace, +77 addGeometry', 'Bitcasters.Const.addGeometry@0x205 +19 addSpaceGeometryMapping'], 'Bound createSpace identity, geometry key and mapping ID are necessary but not evidence of readiness or pixels. The candidate uses Util.SPACE_NAME, not the profile marker, for this first mapping.'),
 ('first_load_callback',[3,35,36,7],['BWPersonality.init +359 RepeatedTask.run, +453 LoadScreenController', 'RepeatedTask.run@0x997 +28 time, +242 callback', 'LoadScreenController.check@0x485 +9 spaceLoadStatus, +88 suspend, +108 callback', 'BWPersonality.init.onSpaceLoaded@0x7c7 +15/+31 schedule fade and enterGame separately'], 'Scheduled is not delivered. Requires real guest progress causally tied to the mapping and clock; use no timer or progress constant. Ready does not mean visible.'),
 ('offline_preview',[8,9,10,11,12,13,14],['BWPersonality.enterGame@0x1012 nonempty +250 Loading, +272 FakeAccount, +296 callback; empty marker +191 Login is alternative', 'enterGame.<lambda>@0x1242 +12 loaded; FakeAccount.loaded@0x22a +46 makeScene', 'ConnectionManager.makeScene@0xce3 +69 addViewer, +73 CharCreationScene', 'Const.addViewer@0x2e8 +24 createEntity(SpaceViewer); CharCreationScene.setViewer@0x348 +33 HumanCharacter, +63 controlEntity', 'FakeAccount.loaded +61 selectCharacters -> FakeAccount.selectCharacters@0x41a +24 changeMode'], 'Preview is a separately constructed viewer/model in the initial space, not an Avatar, playable character or finished character-selection UI. Import, model/resource identity, camera and callback delivery unresolved.'),
 ('outside_goal',[16,22,23,25,31],['CharSelection.click_done +129 selects later local route', 'EnterOfflineWorld@0x3bcb +45 new space, +104/+183 mapping alternatives, +357 createEntity, +400 player, +422 control, +937 enterWorld', 'PlayerAvatar.enterWorld then Loading/WorldMode; WorldMode.__init__ +427 base.checkGold'], 'Separate fresh spawn, selection, control, HUD, movement, track, laps, finish, rewards and replay. None is required to identify the first preview and none is proved by it. No substitutes or hand-authored behavior.'),
]

def require(ok, why):
    if not ok:
        raise ValueError(why)


def tsv(path):
    with path.open(encoding='ascii', newline='') as src:
        yield from csv.DictReader(src, delimiter='\t')


def read_json(path):
    return json.loads(path.read_bytes())


def file_sha(path):
    with path.open('rb') as src:
        return hashlib.file_digest(src,'sha256').hexdigest()


def words(text):
    return [int(x,16) for x in text.split()]


def hx(va):
    return hex(va)


def w5_sites(repo, wanted):
    keys = {hx(v).encode() for v in wanted}
    rows = {}
    with (repo/SITES).open('rb') as src:
        header = src.readline().decode('ascii').split()
        for ln in src:
            if ln[:ln.find(b'\t')] in keys:
                row = dict(zip(header,ln.decode('ascii').rstrip('\r\n').split('\t'),strict=True))
                va = int(row['va'],16)
                require(va not in rows,'duplicate W5 site')
                rows[va] = row
    return rows


def w6_instructions(repo, wanted, idx):
    by_band=defaultdict(dict)
    for va in wanted:
        by_band[va & ~65535][str(va).encode()] = va
    rows = {}
    with (repo/PCODE).open('rb') as src:
        for row in tsv(repo/BANDS):
            band = int(row['band_va'],16)
            if band not in by_band:
                continue
            src.seek(int(row['file_offset']))
            block = src.read(int(row['compressed_bytes']))
            require(hashlib.sha256(block).hexdigest()==idx['bands'][row['band_va']],'changed W6 member')
            for ln in gzip.decompress(block).splitlines():
                va = by_band[band].get(ln[1:ln.find(b',')])
                if va is not None:
                    ins = json.loads(ln)
                    require(va == ins[0] and va not in rows,'duplicate/W6 PC mismatch')
                    rows[va] = ins
    return rows


def w6_owners(repo, wanted, ins):
    starts = sorted(wanted)
    result = {}
    for row in tsv(repo/OWNERS):
        for extent in row['inclusive_ranges'].split(';'):
            lo,hi=(int(n,16) for n in extent.split('-'))
            for i in range(bisect.bisect_left(starts,lo),bisect.bisect_right(starts,hi)):
                va=starts[i]
                if va in ins:
                    require(va+ins[va][1]-1 <= hi,'instruction crosses owner extent')
                require(va not in result,'overlapping W6 owners')
                result[va]=(int(row['entry_va'],16),lo,hi)
    return result


def selected_pages(repo,bases):
    data={}; active=None
    with (repo/PAGES).open('rb') as src:
        for ln in src:
            m=re.fullmatch(rb'constexpr pcode::u8 page_([0-9a-f]+)\[\] =\s*',ln)
            if m:
                active=int(m[1],16)
                if active in bases: data[active]=bytearray()
            elif active in bases:
                m=re.fullmatch(rb'\s*"((?:\\x[0-9a-f]{2})*)"(;?)\s*',ln)
                require(m is not None,'unrecognized pinned page data')
                data[active].extend(bytes.fromhex(m[1].replace(b'\\x',b'').decode('ascii')))
                if m[2]:
                    require(len(data[active])<=4096,'oversize page')
                    if data.keys()==bases: break
                    active=None
    require(data.keys()==bases,'missing data page')
    return data


def source_operand(n, regs):
    space, offset, size = n
    return f'{regs[(offset,size)]}:{size}' if space=='register' and (offset,size) in regs else f'{space}:{hex(offset) if isinstance(offset,int) else offset}:{size}'


def fact(va, row, w5, owner, imports, regs):
    f={'w6_owner':hx(owner[0]) if owner else None,'w6_inclusive_fragment':[hx(owner[1]),hx(owner[2])] if owner else None}
    if row is None:
        return dict(f,w6_listing='no_instruction_start',w5_kind=w5['kind'] if w5 else None)
    _,size,mnem,ops=row
    f.update(size=size,instruction=mnem,w5_kind=w5['kind'] if w5 else None)
    if w5:
        require(int(w5['size'])==size and w5['mnemonic']==mnem,'W5/W6 decode conflict at '+hx(va))
        if w5['reason']: f['w5_reason']=w5['reason']
        if w5['owner'] and (not owner or int(w5['owner'],16)!=owner[0]): f['w5_owner']=w5['owner']
    # Only COPY within this same instruction may recover the operand of its CALLIND.
    # Do not walk backwards across instructions to turn a loaded address into a target.
    copies={}; operands=[]; offsets=[]; iat=[]; edges=[]
    for op,out,args in ops:
        if op=='COPY' and out and len(args)==1:
            copies[tuple(out)]=args[0]
            if args[0][0] in {'register','const','ram'} and (mnem in {'MOV','PUSH','CALL'}):
                operands.append([source_operand(out,regs),source_operand(args[0],regs)])
        if op=='INT_ADD' and out and out[0]=='unique' and len(args)==2 and any(x[0]=='register' for x in args) and any(x[0]=='const' for x in args) and mnem in {'MOV','LEA'}:
            offsets.append([source_operand(x,regs) for x in args])
        for arg in args:
            if arg[0]=='ram' and arg[1] in imports and arg[2]==4: iat.append(arg[1])
        if op in {'CALL','BRANCH','CBRANCH'} and args[0][0]=='ram':
            edges.append({'flow':op,'direct_target':hx(args[0][1])})
        elif op in {'CALLIND','BRANCHIND'}:
            raw=copies.get(tuple(args[0]),args[0]); f.update(flow=op,computed_operand=source_operand(raw,regs))
    if edges:
        if w5 and w5['target']:
            require(w5['target'] in {edge['direct_target'] for edge in edges}, f'{hx(va)}: W5/W6 direct target conflict')
        if len(edges)==1: f.update(edges[0])
        else: f['explicit_pcode_edges']=edges
    if iat:
        iat=list(dict.fromkeys(iat));f['slot_reads']=[{'va':hx(n),'name':imports[n]} for n in iat]
    if offsets: f['address_terms']=offsets
    if operands and mnem in {'MOV','PUSH'}: f['copies']=operands
    return f


def build(repo):
    files = set(PINS)|{INDEX,BANDS,REGS,COLD,CAND/'common/Util.py.txt',CAND/'client/ConnectionManager.py.txt',CAND/'client/Bitcasters/Const.py.txt',CAND/'client/LoadScreenController.py.txt'}
    hashes={p.as_posix():file_sha(repo/p) for p in sorted(files)}
    for p,s in PINS.items(): require(hashes[p.as_posix()]==s,'wrong input '+str(p))
    idx=read_json(repo/INDEX); start=read_json(repo/START); dispatch=read_json(repo/DISPATCH); cold=read_json(repo/COLD)
    require(idx['sha256']==cold['image_sha256']==dispatch['image_sha256']==IMAGE,'image identity')
    imports={}; counts=Counter()
    for r in tsv(repo/IMPORTS):
        if (r['image'],r['view'],r['table'])==('sho.exe','disk','import'):
            key=int(r['iat_va'],16); require(key not in imports,'alias IAT')
            imports[key]=r['module']+'!'+r['selector']; counts[r['module']]+=1
    regs={(int(r['offset'],16),int(r['bytes'])):r['name'] for r in tsv(repo/REGS)}
    routes=[dict(id=i,role=c,milestone=m,sites=[hx(v) for v in words(s)],interpretation=b) for i,c,m,s,b in ROUTES]
    wanted={int(v,16) for r in routes for v in r['sites']}
    for _,_,s,_ in CHAINS: wanted.update(words(s))
    controls={0x401586,0x40165a,0x404450} # immediate byte, split-body gap, prior path operand citation
    wanted.update(controls)
    # W5 takes a separate seed per subsystem. Keep alternatives terminal, do not stitch the walks.
    def frontier(source):
        stops=[]
        for r in source['first_stops']:
            va=int(r['va'],16);wanted.add(va); stops.append(dict(site=hx(va),steps=r['steps'],reason=r['reason']))
        return dict(states=source['states'],truncated=source['truncated'],alternative_first_stops=stops)
    front={'entry':dict(seed=start['entry_va'],**frontier(start['frontier']))}
    for r in start['native_review']: front[r['name']]=dict(seed=r['entry'],**frontier(r))
    reg_bind={}
    for r in tsv(repo/BINDINGS):
        name=r['module']+'.'+r['member']
        if name in BIND_NAMES:
            require(r['kind']=='method' and name not in reg_bind,'binding identity')
            reg_bind[name]=dict(registration=r['registration_va'],table_slot=r['crt_slot_va'],registrar=r['registrar_va'],named_handler=r['target_va']);wanted.update(int(r[k],16) for k in ('registration_va','target_va','registrar_va'))
    require(set(reg_bind)==BIND_NAMES,'missing method identity')
    pages=selected_pages(repo,{v&~4095 for v in TABLES.values()}|{0x8a6000,0xa0d000})
    def dword(va):return struct.unpack_from('<I',pages[va&~4095],va%4096)[0]
    def text(va):return bytes(pages[va&~4095][va%4096:]).split(b'\0',1)[0].decode('ascii')
    cells={}
    for name,va in TABLES.items():
        cells[name]={}
        for offset in (0,8,12,16):
            target=dword(va+offset);wanted.add(target)
            cells[name][hx(offset)]={'cell':hx(va+offset),'initial_value':hx(target)}
    for g in dispatch['group_rules']: wanted.add(int(g['add'],16))
    ins=w6_instructions(repo,wanted,idx); owners=w6_owners(repo,wanted,ins); w5=w5_sites(repo,wanted)
    facts={hx(v):fact(v,ins.get(v),w5.get(v),owners.get(v),imports,regs) for v in sorted(wanted)}
    require(all(v in ins for v in wanted-controls),'missing site in requested W6 listing: '+str([hx(v) for v in sorted(wanted-controls-ins.keys())]))
    title_cell=0xa0d00c; title_va=dword(title_cell)
    window={'class_va':'0x8a694c','class':text(0x8a694c),'title_cell_rw':hx(title_cell),'initial_title_va':hx(title_va),'initial_title':text(title_va),'wndproc':'0x4012b0'}
    def method(va):return facts[hx(va)].get('flow')
    chains=[]
    for name,route,pcs,condition in CHAINS:
        vas=words(pcs); links=[]
        for pc in vas:
            ins_fact=facts[hx(pc)]
            require(ins_fact.get('flow') in {'CALL','BRANCH','BRANCHIND','CALLIND'},'non-transfer in chain '+name)
            require(ins_fact['w6_owner'] is not None,'unowned chain link '+hx(pc))
            link={'site':hx(pc),'owner':ins_fact['w6_owner']}
            link.update((k,ins_fact[k]) for k in ('flow','direct_target','computed_operand','slot_reads') if k in ins_fact)
            links.append(link)
        require(all(a.get('direct_target')==b['owner'] for a,b in zip(links,links[1:])), 'wrong owner/target join in '+name+': '+str(links))
        chains.append(dict(id=name,route=route,condition=condition,links=links))
    source_lines={}
    for rel, needles in CANDIDATE_LINES.items():
        source=(repo/CAND/rel).read_text(encoding='utf-8').splitlines()
        found=[]
        for needle in needles:
            matches=[i for i,s in enumerate(source,1) if s.strip()==needle]
            require(len(matches)==1,'candidate witness changed: '+rel+' '+needle)
            found.append({'line':matches[0],'text':needle})
        source_lines[(CAND/rel).as_posix()]=found
    # Natural counterexamples taken from the selected input, no synthetic calls or executions.
    checks={
      'handle_is_not_direct_callee': method(0x401585)=='CALLIND' and facts['0x401585']['slot_reads'][0]['name']=='USER32.dll!CreateWindowExA',
      'interior_byte_refused': 0x401586 in owners and 0x401586 not in ins and 0x401586 not in w5,
      'split_owner_gap_refused': 0x40165a not in owners and 0x40165a not in ins,
      'prior_xml_operand_is_not_a_callsite': 0x404450 in owners and 0x404450 not in ins and ins[0x40444f][1:3]==[5,'PUSH'],
      'load_is_not_consumer': facts['0x623e3e'].get('flow') is None and facts['0x623e3e']['slot_reads'][0]['name']=='MSVCR80.dll!strchr' and all(facts[k].get('computed_operand')=='EBX:4' for k in ('0x623e4f','0x623f00')),
      'window_failure_skips_create': facts['0x40153a']['direct_target']=='0x401630',
      'input_failure_differs_from_audio_failure': facts['0x426790']['direct_target']=='0x42755f' and facts['0x4273f1']['direct_target']=='0x427400' and '0x4273f8' in facts,
      'factory_thunk_not_device_creation': facts['0x5a719b']['direct_target']=='0x696d8a' and facts['0x696d8a']['slot_reads'][0]['name']=='d3d9.dll!Direct3DCreate9' and method(0x5a8275)=='CALLIND',
      'named_ro_cell_not_closed_dispatch': not dispatch['closed_dispatch_sets'] and not dispatch['indirect_grants'] and method(0x42f2ce)=='CALLIND',
      'listed_draw_target_has_no_owner': dword(TABLES['root']+12)==0x621c40 and 0x621c40 in ins and 0x621c40 not in owners and 0x621c62 not in owners,
      'end_scene_and_present_are_indirect': method(0x5a3c30)==method(0x4226e2)=='CALLIND',
      'extent_recovery_not_effect_recovery': all(facts[a]['w5_reason']=='call-unresolved-entry' and facts[a]['direct_target']==b and facts[b]['w6_owner']==b and facts[b]['w5_kind'] is None for a,b in [('0x694f71','0x6955fe'),('0x694f76','0x695763'),('0x694f90','0x69573a')]),
      'task_call_not_slash_search': facts['0x6240f0'].get('computed_operand')=='EDX:4' and facts['0x624022']['slot_reads'][0]['name']=='MSVCR80.dll!memmove_s',
      'only_crt_checkpoints_on_w5_entry_walk': {r['id'] for r in start['checkpoint_review'] if 'entry_walk_steps' in r}=={'crt.entry','crt.constructor_dispatch'},
    }
    require(all(checks.values()),'control mismatch: '+str([k for k,v in checks.items() if not v]))
    sr={r['rank']:r for r in start['script_review']}
    script_records={}
    for rank in sorted({n for _,ids,_,_ in SCENES for n in ids}):
        r=sr[rank];script_records[str(rank)]={'file':r['script'],'record_file_offset':r['record_file_offset'],'scope':r['qualified_scope'],'calls':{k:v for e in r['evidence'] for pair in e['offset_target_pairs'].split(';') for k,v in [pair.split(':',1)]}}
    danger=[{k:r[k] for k in ('id','phase','image','primary_va','path_condition_and_scope')} for r in start['checkpoint_review'] if r['image']!='sho']
    return {'schema':'sho.static-platform-surface/1','image_sha256':IMAGE,'method':'Reviewed functional lower bound, not a sufficient DLL list, complete dependency closure or execution plan. x86 preferred VAs, inclusive W6 owner fragment, not nearest entry. All observations static; a null W6 owner remains unresolved. W5 kinds/reasons are lowerer dispositions, not OS outcomes.','authority':{'launch':False,'runtime_observations':0,'external_calls_allowed':[],'guest_calls_allowed':[],'assets_read':False,'gameplay_implemented':False},
      'minimum_platform_surface':[dict(id=i,needed_for=m,evidence_routes=routes_,obligation=desc) for i,m,routes_,desc in CONTRACTS],
      'loader_distinction':'Ordinary PE dependencies of the historical executable are distinct from semantic requirements of an offline generated path; an original loader can require an import even if the called subsystem can fail. No native loader, missing runtime/DLL fetch, plugin inventory, installer, redistributable acquisition, or replacement DLL is allowed here.',
      'milestones':[
        {'id':'window','state':'NOT_OBSERVED','requires':['CRT handoff','closed command/VFS','class registration/guest callback','successful create and same-window show/update'],'insufficient':'Address of CreateWindowExA, class atom, synthetic handle, WndProc or paint/FillRect.'},
        {'id':'first_update','state':'NOT_OBSERVED','requires':['successful App and task initialization','live window','idle branch invokes the App update'],'insufficient':'An independent update seed, timer tick, or queue receipt is not an observed update, draw or first scene.'},
        {'id':'initial_geometry_request','state':'NOT_OBSERVED','requires':['valid Device/Script/task results','reviewed personality init','bound local space plus exact geometry mapping'],'insufficient':'One resource lookup; mapping request alone does not prove a loaded scene.'},
        {'id':'local_scene_visible','state':'NOT_OBSERVED','requires':['previous space/mapping identity','readiness driven by this mapping','live camera/render device','world draw using this geometry, successful presentation of its content to the same window'],'insufficient':'Window, clear color, a progress callback, root dispatch or isolated Present; first visible frame identity is unknown.'},
        {'id':'offline_preview','state':'NOT_OBSERVED','requires':['admitted nonempty marker','load completion/callback delivery','SpaceViewer and preview model in same space','correct camera, GUI, render/present'],'insufficient':'A geometry request, menu status, or designated game player; no character selection/racing claim.'}],
      'routes':routes,'nested_native_chains':chains,'chain_scope':'Every nonterminal direct target equals the next site owner. Does not prove reaching that site inside the callee. Computed terminals have no authorized or proved code target.','candidate_text_lines':source_lines,'w5_entry_and_independent_seeds':front,'window_data':window,'ordered_group_rules':dispatch['group_rules'],'order_constraints':{'fixed_chain':[g['name'] for g in dispatch['group_rules']],'no_fixed_place':['Pots','Profiler'],'order_pairs_in_function':[r for r in cold['order'] if int(r['before'],16) in wanted and int(r['after'],16) in wanted],'caution':'Only before_dominates_after true is dominance in the prior local CFG analysis. Never concatenate across functions/alternatives as observed calls.'},
      'task_cells':cells,'cell_scope':'Read-only initial words. Mutable receiver/collection selects cell. +0x8,+0xc,+0x10 are distinct frame arms; no closure or authorization.','script_records':script_records,'script_offset_units':'Keys under calls are decimal offsets in this function co_code, not guest VAs. Record file offsets identify functions. No scripts parsed or executed by this generator.',
      'script_routes':[dict(id=i,records=rs,links=links,boundary=b) for i,rs,links,b in SCENES],'native_binding_identity_only':reg_bind,
      'selected_source_witnesses':{'initial_space':'ConnectionManager.py.txt:8,23 imports Util.SPACE_NAME and passes it to addGeometry; common/Util.py.txt:18 binds saharr_test_2. Bitcasters/Const.py.txt:25-26 prefixes spaces/. Thus even the cave_track profile is not evidence of an initial cave_track mapping. Source candidate, not runtime or compiler equivalence.','load_ready':'LoadScreenController.py.txt:13,30-36 compares sqrt(spaceLoadStatus(-1)) against threshold (default 0.95), conditionally suspends then invokes supplied callback. Do not set a status or synthesize delivery.'},
      'middleware':[{'component':'USER32 / WINMM / MSVCR80 / MSVCP80 / path and VFS services','role':'required_semantics_on_selected_path','native_provider_allowed':False,'routes':['resources','window.class','window.create','window.events','app.configuration']},{'component':'DirectInput8 / D3D9 / D3DX9_36','role':'device_and_render_contracts_not_host_libraries','routes':['device.input','graphics.factory','graphics.device','graphics.helpers','frame.render'],'native_provider_allowed':False},{'component':'embedded Python 2.5 + BigWorld / ResMgr','role':'required_for_script_scene_not_window','routes':['script.bootstrap','personality'],'native_provider_allowed':False},{'component':'FMOD Event -> FMOD Ex','role':'audio_success_optional_client_import_still_present','routes':['audio'],'native_provider_allowed':False},{'component':'PSAPI','role':'conditional_statistics','routes':['device.statistics'],'native_provider_allowed':False},{'component':'Umbra','role':'no_established_named_inbound_dependency','source':'W1/output/UmbraImports/result.md; computed FMOD plugin enumeration not excluded','native_provider_allowed':False},{'component':'Winsock / logger / watcher / discovery / updater / installer','role':'unsafe_not_semantically_required_for_local_scene_but_original_client_has_edges','routes':['device.network','network.recurring','download','relaunch'],'native_provider_allowed':False}],
      'foreign_image_boundaries':danger,'foreign_scope':'Event/core addresses are separate image-qualified W5 review records; no sho W6 owner lookup, no DLL inputs or library loads. Plugin enumeration/load is denied before resolver/initialization, including on a no-match result. No runtime DLL, tool or updater downloads.',
      'selected_ordinary_import_counts':{k:counts[k] for k in ('DINPUT8.dll','d3d9.dll','d3dx9_36.dll','fmod_event.dll','MSVCP80.dll','MSVCR80.dll')},'native_sites':facts,'controls':checks,'source_sha256':hashes}

if __name__=='__main__':
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('repo',type=Path,help='checkout containing runs/; reads only listed report files')
    args=ap.parse_args()
    print(json.dumps(build(args.repo),indent=2,allow_nan=False))
