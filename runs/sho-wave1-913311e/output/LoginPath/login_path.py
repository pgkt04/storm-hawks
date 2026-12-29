"""Static, offline reachability check of connect/hostname handling in the pinned client.

python -I -B login_path.py --repo REPO --out OUT_DIR
Reads files and git blobs only. Never loads, imports, unmarshals or runs package material.
Exit 0 only if every byte/source check holds and every mutation control is rejected.
"""
import argparse, hashlib, json, os, struct, subprocess, sys
from pathlib import Path
import capstone

EXE = 'Storm Hawks Sky Race/dev/game/sho.exe'
EXE_SHA = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
REV = '913311e027f30ba27b887cb5a66569b8ffe7329d'
OLD = '8c50cf4'
C = 'Storm Hawks Sky Race/dev/res/entities/client/'
BASE, TEXT, TEXT_END = 0x400000, 0x401000, 0x8a4000
WS = {1: 'accept', 2: 'bind', 3: 'closesocket', 4: 'connect', 6: 'getsockname', 8: 'htonl', 9: 'htons',
      10: 'ioctlsocket', 11: 'inet_addr', 12: 'inet_ntoa', 13: 'listen', 14: 'ntohl', 15: 'ntohs', 16: 'recv',
      17: 'recvfrom', 18: 'select', 19: 'send', 20: 'sendto', 21: 'setsockopt', 23: 'socket',
      52: 'gethostbyname', 57: 'gethostname', 111: 'WSAGetLastError', 112: 'WSASetLastError',
      115: 'WSAStartup', 151: '__WSAFDIsSet'}

# Direct E8/E9 edges: (site, target)
CALLS = [
    (0x42679c, 0x7bfba0), (0x4267b3, 0x43efb0), (0x43eff0, 0x43ede0), (0x43ee2e, 0x457a80), (0x457b74, 0x7bd760),
    (0x7bdd7b, 0x7bb1f0), (0x7bb28f, 0x43dfb0), (0x7bb3ac, 0x43e020), (0x7bb458, 0x7b3600), (0x7bb469, 0x7bfcb0),
    (0x7bb47e, 0x7b3690), (0x7b36d1, 0x6958dc), (0x7b36db, 0x82ad98),
    (0x43ee9a, 0x43dfb0), (0x43eea3, 0x43e020), (0x43ef3c, 0x7c2410), (0x7c24f8, 0x7c2180), (0x7c2193, 0x7c0570),
    (0x7c05f8, 0x7cbf60), (0x7cbfd3, 0x695912), (0x7cc05d, 0x7cbc90), (0x7cbd68, 0x7b3900), (0x7b39b8, 0x82ad9e),
    (0x7c213c, 0x7c1f30), (0x7c20b6, 0x7c07f0), (0x7c088d, 0x7b3900), (0x7c1d3a, 0x7c09f0), (0x7c0ad8, 0x7b3900),
    (0x422ee4, 0x43efb0), (0x422eeb, 0x43e9d0), (0x43ea01, 0x4574f0), (0x457538, 0x7bf3f0),
    (0x43f24b, 0x43f020), (0x43f06e, 0x43efb0), (0x43f07a, 0x43e5b0), (0x43e847, 0x45d700),
    (0x45d9cd, 0x7bfb50), (0x7bfb56, 0x82adb6), (0x7bfb6b, 0x82ad98), (0x45da1a, 0x455a00),
    (0x45daff, 0x45be60), (0x45bed1, 0x459690), (0x4596d1, 0x4593f0), (0x45945a, 0x4555f0), (0x4556ac, 0x7be380),
    (0x7be792, 0x7bdf80), (0x7be0b3, 0x7bc010), (0x7bc066, 0x7bbc30), (0x7bbc75, 0x7b3900),
    (0x45bfec, 0x4596f0), (0x459737, 0x4594b0), (0x45954a, 0x7bd760), (0x459651, 0x4555f0),
    (0x43f321, 0x43f2d0), (0x43f2d1, 0x43efb0), (0x43f308, 0x43e3d0), (0x43e46f, 0x7bb1f0),
    (0x7bb34e, 0x7c00f0), (0x7bb32e, 0x7b7580)]

# Gate and constant instructions: (va, exact Capstone text)
INS = [
    (0x426759, 'test al, al'), (0x42675b, 'jne 0x426795'), (0x426790, 'jmp 0x42755f'),
    (0x43efd5, 'test byte ptr [0xa55934], al'), (0x43efdb, 'jne 0x43f002'),
    (0x457b55, 'push ebx'), (0x457b56, 'push ebx'),
    (0x7c0130, 'test edi, edi'), (0x7c0145, 'je 0x7c03cb'), (0x7bb390, 'jne 0x7bb3a0'),
    (0x7bb45d, 'cmp dword ptr [ebx], 0'), (0x7bb460, 'jne 0x7bb4a1'),
    (0x7bfcb0, 'cmp dword ptr [0xa6eca8], 0'), (0x7bfcb7, 'je 0x7bfd59'),
    (0x7bfd5d, 'mov ecx, dword ptr [0x989458]'), (0x7b36b5, 'mov edi, 0x989458'),
    (0x43eedd, 'push 1'), (0x7c05ec, 'push -1'), (0x7cbfa5, 'cmp dword ptr [ebp + 0xc], -1'),
    (0x7cbfbb, 'jne 0x7cbfd8'), (0x7cc03b, 'mov edi, 3'), (0x7cc049, 'push 0x4e32'),
    (0x7b3909, 'test eax, eax'), (0x7b390b, 'je 0x7b39a2'),
    (0x7c1c04, 'je 0x7c1d54'), (0x7c1c12, 'je 0x7c1d54'), (0x7c1c18, 'cmp byte ptr [esi + 0x3c], bl'),
    (0x43e9f9, 'cmp byte ptr [esi + 8], 0'), (0x43e9fd, 'jne 0x43ea10'),
    (0x43e5f9, 'cmp byte ptr [esi + 8], 0'),
    (0x43e608, 'jne 0x43e8fb'), (0x43e60e, 'cmp dword ptr [esi], 0'), (0x43e611, 'je 0x43e8fb'),
    (0x43e650, 'cmp dword ptr [ebp + 0x14], 0'), (0x43e654, 'jne 0x43e6b2'), (0x43e6ad, 'jmp 0x43e95c'),
    (0x45d876, 'cmp dword ptr [esi + 0x698], 0'), (0x45d87d, 'je 0x45d8f0'),
    (0x45d943, 'mov dword ptr [esp + 0x1c], 0x4e2d'), (0x45d94b, 'push 0x3a'),
    (0x7bfb5b, 'cmp eax, -1'), (0x7bfb5e, 'je 0x7bfb6a'),
    (0x45d9d5, 'test eax, eax'), (0x45d9d7, 'jne 0x45db55'), (0x45da40, 'test bl, bl'), (0x45da46, 'je 0x45daae'),
    (0x45941f, 'push 0xa'), (0x459714, 'cmp dword ptr [esi + 0x54], 0xa'),
    (0x45bf4a, 'cmp al, 1'), (0x45bf4f, 'jne 0x45c056'), (0x45bfbe, 'mov dword ptr [esi + 0x20], ecx'),
    (0x45bfde, 'mov ecx, dword ptr [esi + 0x20]'), (0x45bfe4, 'mov dword ptr [esi + 0x10], ecx'),
    (0x45bfe9, 'mov dword ptr [esi + 0x14], edx'), (0x4594fa, 'lea ecx, [eax + 0x10]'),
    (0x43f2d8, 'cmp byte ptr [esi + 8], 0'), (0x43f2dc, 'je 0x43f30d')]

# Exact raw E8/E9 caller sets over the whole .text section (direct only)
CALLERS = {
    0x82ad98: [0x7b36db, 0x7bfb6b], 0x7bfb50: [0x45d9cd, 0x7c01a4, 0x7c0216], 0x45d700: [0x43e847],
    0x43e5b0: [0x43f07a], 0x43f020: [0x43f24b], 0x43ede0: [0x43eff0], 0x7c00f0: [0x7bb34e],
    0x7bb1f0: [0x43e46f, 0x7bdd7b], 0x82ad9e: [0x7b39b8], 0x7c0570: [0x7c2193], 0x7c2180: [0x7c24f8],
    0x7b3690: [0x7b75e2, 0x7bb376, 0x7bb47e, 0x7c01f8, 0x7c0317], 0x4594b0: [0x459737],
    0x7bbc30: [0x7bc066], 0x45be60: [0x45daff], 0x7bd760: [0x457b74, 0x45954a]}
PTRS = {0x8a8694: 0x426650, 0x88f821: 0x43f0d0, 0x88f851: 0x43f310, 0x98b178: 0x7c2110}
STRS = {0x989458: 'eth0', 0x9822c4: 'lo', 0x98b1f8: 'message_logger', 0x8abf08: 'connect', 0x8abf64: 'disconnect',
        0x8ae25c: 'loginapp.pubkey', 0x8adf78: 'DNS lookup failed'}

# (rev, path, line, exact stripped text). Statements only; .py/.pyc agreement is PythonO's result.
SRC = {
    'offline_read': (REV, 'BWPersonality.py', 68, "offlineData = file('offline.txt').read().split('\\n')"),
    'offline_name': (REV, 'BWPersonality.py', 69, 'storage.offlineSpaceName = offlineData[0]'),
    'cm_new': (REV, 'BWPersonality.py', 87, 'CM = ConnectionManager(serverAddr)'),
    'auto_enter': (REV, 'BWPersonality.py', 91, 'BigWorld.callback(1.0, enterGame)'),
    'enter_gate': (REV, 'BWPersonality.py', 140, "if storage().offlineSpaceName == '':"),
    'prelogin_dead': (REV, 'BWPersonality.py', 141, "if PlayerName == '' and not IS_BETA and 1 == 0:"),
    'login_mode': (REV, 'BWPersonality.py', 146, "changeMode('Login')"),
    'fake_account': (REV, 'BWPersonality.py', 153, 'BigWorld.callback(1.5, (lambda : CM.account.loaded(())))'),
    'fini': (REV, 'BWPersonality.py', 164, 'BigWorld.disconnect()'),
    'server_ip': (REV, 'Bitcasters/Const.py', 21, "'server_ip': '127.0.0.1:8000'}}"),
    'fake_offline': (REV, 'Bitcasters/mode/Prelogin.py', 31,
                     "BWPersonality.changeMode('CharSelection', self.scene, self.characters, False)"),
    'char_back': (REV, 'Bitcasters/mode/CharSelection.py', 169, 'BWPersonality.CM.restartLogin()'),
    'char_offline': (REV, 'Bitcasters/mode/CharSelection.py', 184, 'BWPersonality.EnterOfflineWorld(character)'),
    'cm_gate': (OLD, 'ConnectionManager.py', 18, "if storage().offlineSpaceName == '':"),
    'cm_server': (OLD, 'ConnectionManager.py', 19, 'self.server = server'),
    'cm_empty': (OLD, 'ConnectionManager.py', 21, "self.server = ''"),
    'cm_disconnect': (OLD, 'ConnectionManager.py', 63, 'BigWorld.disconnect()'),
    'cm_connect': (OLD, 'ConnectionManager.py', 70, 'BigWorld.callback(0.1, (lambda : BigWorld.connect(self.server, '
                   'self, self.handleConnectionResponse)))'),
    'login_key': (OLD, 'Bitcasters/mode/Login.py', 24, 'ignore, self.click_done]})'),
    'login_name': (OLD, 'Bitcasters/mode/Login.py', 43, 'if not username:'),
    'login_submit': (OLD, 'Bitcasters/mode/Login.py', 45, 'BWPersonality.CM.connectToBigWorld(username, password)'),
    'login_create': (OLD, 'Bitcasters/mode/Login.py', 66, "BWPersonality.CM.connectToBigWorld('', '')")}
BLOBS = {  # from W0 source-selection.tsv
    'BWPersonality.py': 'd9f3724f98aabbd452b8f1573283e438804e3d6f',
    'Bitcasters/Const.py': '72f72938ca16e2c646e3d6ec217d92569b2a35df',
    'Bitcasters/mode/Prelogin.py': '2c74aad09770f80f68be7ad0b088697e51f330e0',
    'Bitcasters/mode/CharSelection.py': 'c17ce40ddce050f7c8a11303fbb30802cf84dc16',
    'ConnectionManager.py': '6687eae2cfecd3733155dcba5a0b52ca14573fa1',
    'Bitcasters/mode/Login.py': '738d53a757ed63a48eaea533bb75bac82b6b7595'}

NODES = {  # id: (kind, description)
    'device_init': ('root', 'DeviceApp::init 0x426650, vtable slot 0x8a8694'),
    'conn_ctor': ('native', 'ConnectionControl singleton 0x43efb0, constructor 0x43ede0'),
    'nub_open': ('native', 'Mercury socket open 0x7bb1f0, interface NULL, port 0'),
    'logger_find': ('native', 'LoggerMessageForwarder query 0x7c2180 / 0x7c0570'),
    'frame': ('root', 'DeviceApp::tick 0x422e70 -> ConnectionControl::tick 0x43e9d0'),
    'boot_script': ('script', 'BWPersonality.init / enterGame'),
    'login_ui': ('script', 'Login mode'),
    'offline_ui': ('script', 'FakeAccount -> CharSelection(online=False) -> EnterOfflineWorld'),
    'cm_connect': ('script', 'ConnectionManager.connectToBigWorld'),
    'connect': ('native', 'BigWorld.connect 0x43f0d0 -> 0x43f020 -> 0x43e5b0'),
    'local_connect': ('sink', 'empty server: marks connected, no resolver or login send'),
    'logon': ('native', 'ServerConnection::logOnBegin 0x45d700'),
    'resolve': ('native', '0x7bfb50 inet_addr, else gethostbyname'),
    'login_reply': ('native', 'LoginHandler reply 0x45bf10'),
    'baseapp': ('native', 'BaseApp attempt 0x4594b0, new Nub each time'),
    'disconnect': ('native', 'BigWorld.disconnect 0x43f310 -> 0x43f2d0'),
    'S_udp_bind': ('sink', 'UDP sockets bound to INADDR_ANY, ephemeral port'),
    'S_own_dns': ('sink', 'gethostname + gethostbyname(own host name)'),
    'S_broadcast': ('sink', 'UDP 255.255.255.255:20018, up to 3 tries'),
    'S_recv': ('sink', 'recvfrom poll on the bound Mercury socket'),
    'S_logger_send': ('sink', 'UDP registration/log text to an address taken from a logger reply'),
    'S_peer_dns': ('sink', 'gethostbyname(server host)'),
    'S_login_udp': ('sink', 'UDP login request to resolved server address, 10 attempts max'),
    'S_baseapp_udp': ('sink', 'UDP BaseApp login to address carried in login reply, 10 attempts max')}
# src, dst, event, gate, destination scope, evidence. event: auto|user|remote|config
EDGES = [
    ('device_init', 'conn_ctor', 'auto', 'input-device init succeeded; first use only', '', [0x426759, 0x42675b, 0x4267b3, 0x43efd5, 0x43eff0]),
    ('conn_ctor', 'nub_open', 'auto', 'none', '', [0x43ee2e, 0x457b74, 0x7bdd7b]),
    ('conn_ctor', 'S_udp_bind', 'auto', 'none (second endpoint)', 'local bind, all interfaces', [0x43ee9a, 0x43eea3]),
    ('conn_ctor', 'logger_find', 'auto', 'none', '', [0x43eedd, 0x43ef3c, 0x7c24f8, 0x7c2193]),
    ('nub_open', 'S_udp_bind', 'auto', 'socket() succeeded', 'local bind, all interfaces', [0x7bb28f, 0x7bb3ac]),
    ('nub_open', 'S_own_dns', 'auto', 'bound address is 0 and interface table 0xa6eca8 is 0', 'host resolver; may leave host', [0x7bb45d, 0x7bfcb0, 0x7bb47e, 0x7b36d1, 0x7b36db]),
    ('logger_find', 'S_broadcast', 'auto', 'none before first send', 'LAN broadcast', [0x7c05ec, 0x7cbfa5, 0x7cbfd3, 0x7cc03b, 0x7cc049, 0x7cc05d, 0x7cbd68, 0x7b390b, 0x7b39b8]),
    ('S_broadcast', 'S_logger_send', 'remote', 'a responder reports a message_logger with nonzero count', 'address chosen by responder', [0x7c213c, 0x7c20b6, 0x7c088d, 0x7c1c12, 0x7c1c18]),
    ('frame', 'S_recv', 'auto', 'connected flag is 0, so runs before and without login', 'inbound', [0x43e9f9, 0x43ea01, 0x457538]),
    ('boot_script', 'login_ui', 'auto', 'offlineSpaceName empty (shipped tree has no offline.txt); Prelogin arm is dead', '', ['enter_gate', 'prelogin_dead', 'login_mode']),
    ('boot_script', 'offline_ui', 'config', 'offline.txt readable with nonempty first line', '', ['offline_read', 'offline_name', 'enter_gate', 'fake_account', 'fake_offline', 'char_offline']),
    ('login_ui', 'cm_connect', 'user', 'Login button or Return with username, or Create an account', '', ['login_key', 'login_name', 'login_submit', 'login_create']),
    ('cm_connect', 'connect', 'auto', '0.1 s callback after the user action', '', ['cm_connect', 'server_ip', 'cm_gate']),
    ('connect', 'logon', 'auto', 'not connected and server string nonempty', '', [0x43e608, 0x43e654, 0x43e847]),
    ('connect', 'local_connect', 'config', 'server string empty (offline.txt set)', 'none', ['cm_empty', 0x43e650, 0x43e654, 0x43e6ad]),
    ('logon', 'resolve', 'auto', 'no live channel at +0x698', '', [0x45d876, 0x45d87d, 0x45d9cd]),
    ('resolve', 'S_peer_dns', 'config', 'host is not a dotted IPv4 literal (default literal does not take this)', 'host resolver', [0x7bfb5b, 0x7bfb5e, 0x7bfb6b]),
    ('resolve', 'S_login_udp', 'auto', 'resolved nonzero and loginapp.pubkey loads', 'loopback 127.0.0.1:8000 by default', [0x45d9d7, 0x45da1a, 0x45da46, 0x45daff, 0x45bed1, 0x4596d1, 0x45941f, 0x45945a, 0x4556ac, 0x7bbc75]),
    ('S_login_udp', 'login_reply', 'remote', 'reply status 1', '', [0x45bf4a, 0x45bf4f]),
    ('login_reply', 'baseapp', 'auto', 'fewer than 10 attempts; no compare with login address found', '', [0x45bfbe, 0x45bfde, 0x45bfe4, 0x45bfec, 0x459714]),
    ('baseapp', 'nub_open', 'auto', 'none', '', [0x45954a]),
    ('baseapp', 'S_baseapp_udp', 'auto', 'none', 'any IPv4 the login server returns', [0x4594fa, 0x459651]),
    ('offline_ui', 'disconnect', 'user', 'Back/Escape at character select', '', ['char_back', 'cm_disconnect']),
    ('disconnect', 'nub_open', 'config', 'connected flag set; false on the offline route', '', [0x43f2d8, 0x43f2dc, 0x43f308, 0x43e46f])]
SCENARIOS = {  # allowed non-auto edges; 'drop' = edges whose gate is false in that scenario
    'offline_marker': {'allow': [('boot_script', 'offline_ui'), ('offline_ui', 'disconnect')],
                       'drop': [('boot_script', 'login_ui')]},
    'default_no_input': {'allow': [], 'drop': []},
    'default_submit_no_reply': {'allow': [('login_ui', 'cm_connect')], 'drop': []},
    'default_submit_server_replies': {'allow': [('login_ui', 'cm_connect'), ('S_login_udp', 'login_reply')], 'drop': []}}


class Image:
    def __init__(self, data):
        self.b = bytearray(data)
        self.md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)

    def off(self, va):  # RVA == file offset for file-backed .text/.rdata/.data in this image
        o = va - BASE
        assert 0x1000 <= o < 0x654000, hex(va)
        return o

    def call(self, site, target):
        o = self.off(site)
        return self.b[o] in (0xe8, 0xe9) and (site + 5 + struct.unpack_from('<i', self.b, o + 1)[0]) == target

    def ins(self, va):
        i = next(self.md.disasm(bytes(self.b[self.off(va):self.off(va) + 15]), va), None)
        return f'{i.mnemonic} {i.op_str}'.strip() if i else None

    def callers(self):
        found = {t: [] for t in CALLERS}
        b = self.b
        for o in range(TEXT - BASE, TEXT_END - BASE - 5):
            if b[o] in (0xe8, 0xe9):
                t = (BASE + o + 5 + struct.unpack_from('<i', b, o + 1)[0]) & 0xffffffff
                if t in found:
                    found[t].append(BASE + o)
        return found

    def winsock(self):
        pe = struct.unpack_from('<I', self.b, 0x3c)[0]
        d = struct.unpack_from('<I', self.b, pe + 24 + 104)[0]
        while True:
            ilt, _, _, name, iat = struct.unpack_from('<5I', self.b, d)
            if not name:
                return None
            if self.b[name:name + 6].upper() == b'WS2_32':
                out, i = {}, 0
                while (t := struct.unpack_from('<I', self.b, (ilt or iat) + 4 * i)[0]):
                    out[t & 0xffff] = WS.get(t & 0xffff, '#%d' % (t & 0xffff))
                    i += 1
                return out
            d += 20

    def table_flag_reads(self):
        """Every absolute operand 0xa6eca8 in .text must be a read form (cmp/mov-load)."""
        pat, kinds, p = struct.pack('<I', 0xa6eca8), [], self.b.find(struct.pack('<I', 0xa6eca8))
        while p >= 0:
            kinds.append(self.b[p - 1] == 0xa1 or self.b[p - 2] in (0x39, 0x3b, 0x8b) or
                         (self.b[p - 2], self.b[p - 1]) == (0x83, 0x3d))
            p = self.b.find(pat, p + 1)
        return kinds


def source(repo, rev, rel, cache={}):
    if (rev, rel) not in cache:
        env = dict(os.environ, GIT_NO_LAZY_FETCH='1')
        cache[rev, rel] = subprocess.run(['git', '-C', str(repo), 'cat-file', 'blob', f'{rev}:{C}{rel}'],
                                         check=True, capture_output=True, env=env).stdout
    return cache[rev, rel]


def image_checks(im):
    r = {f'call {a:x}->{b:x}': im.call(a, b) for a, b in CALLS}
    r.update({f'ins {a:x} {t}': im.ins(a) == t for a, t in INS})
    r.update({f'ptr {a:x}': struct.unpack_from('<I', im.b, im.off(a))[0] == v for a, v in PTRS.items()})
    r.update({f'str {a:x} {s}': im.b[im.off(a):im.off(a) + len(s) + 1] == s.encode() + b'\0' for a, s in STRS.items()})
    return r


def src_ok(data, line, text):
    rows = data.decode('latin-1').splitlines()
    return line <= len(rows) and rows[line - 1].strip() == text


def reach(name):
    s = SCENARIOS[name]
    seen, todo = set(), ['device_init', 'frame', 'boot_script']
    while todo:
        n = todo.pop()
        if n in seen:
            continue
        seen.add(n)
        todo += [e[1] for e in EDGES if e[0] == n and (e[0], e[1]) not in s['drop'] and
                 (e[2] == 'auto' or (e[0], e[1]) in s['allow'])]
    return sorted(seen)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--repo', type=Path, required=True)
    ap.add_argument('--out', type=Path, required=True)
    a = ap.parse_args()
    data = (a.repo / EXE).read_bytes()
    checks = {'exe sha256': hashlib.sha256(data).hexdigest() == EXE_SHA}
    im = Image(data)
    checks.update(image_checks(im))
    callers = im.callers()
    checks.update({f'callers {t:x}': callers[t] == want for t, want in CALLERS.items()})
    ws = im.winsock()
    checks['WS2_32: 24 ordinals, no connect(4), no listen(13)'] = len(ws) == 24 and 4 not in ws and 13 not in ws
    reads = im.table_flag_reads()
    checks['0xa6eca8 absolute operands are all reads'] = len(reads) == 31 and all(reads)
    for rel, blob in BLOBS.items():
        rev = next(s[0] for s in SRC.values() if s[1] == rel)
        d = source(a.repo, rev, rel)
        checks[f'blob {rel}'] = hashlib.sha1(b'blob %d\0' % len(d) + d).hexdigest() == blob
    for k, (rev, rel, line, text) in SRC.items():
        checks[f'src {k}'] = src_ok(source(a.repo, rev, rel), line, text)
    tree = subprocess.run(['git', '-C', str(a.repo), 'ls-tree', '-r', '--name-only', REV], check=True,
                          capture_output=True, text=True, env=dict(os.environ, GIT_NO_LAZY_FETCH='1')).stdout.splitlines()
    checks['tree has no offline.txt'] = not any(p.rsplit('/', 1)[-1] == 'offline.txt' for p in tree)
    checks['tree has loginapp.pubkey (name only)'] = any(p.endswith('big_res_packed/loginapp.pubkey') for p in tree)

    known = {a_ for a_, _ in CALLS} | {a_ for a_, _ in INS} | set(SRC)
    checks['every edge cites checked evidence'] = all(set(e[5]) <= known and e[5] for e in EDGES)
    checks['every edge joins known nodes'] = all(e[0] in NODES and e[1] in NODES for e in EDGES)

    # Controls: each single corruption must make its own check fail.
    rejected = total = 0
    for site, key in [(s, f'call {s:x}->{t:x}') for s, t in CALLS] + [(s, f'ins {s:x} {t}') for s, t in INS]:
        o = im.off(site)
        n = 1 if key.startswith('call') else 0
        im.b[o + n] ^= 1
        total += 1
        rejected += not (im.call(*(int(x, 16) for x in key[5:].split('->'))) if n else im.ins(site) == key.split(' ', 2)[2])
        im.b[o + n] ^= 1
    for k, (rev, rel, line, text) in SRC.items():
        total += 1
        rejected += not src_ok(source(a.repo, rev, rel).replace(text.encode(), text.encode() + b'#', 1), line, text)
    checks['mutation controls all rejected'] = rejected == total

    def ev(x):
        return hex(x) if isinstance(x, int) else '%s:%s:%d' % SRC[x][:3]
    out = {'exe_sha256': EXE_SHA, 'revision': REV, 'method': 'static bytes and git blobs; nothing executed',
           'nodes': {k: {'kind': v[0], 'what': v[1]} for k, v in NODES.items()},
           'edges': [{'from': e[0], 'to': e[1], 'event': e[2], 'gate': e[3], 'destination': e[4],
                      'evidence': [ev(x) for x in e[5]]} for e in EDGES],
           'scenarios': {n: {'sinks': [x for x in reach(n) if NODES[x][0] == 'sink'], 'reached': reach(n)} for n in SCENARIOS},
           'winsock_ordinals': {str(k): v for k, v in sorted(ws.items())},
           'checks': {'passed': sum(checks.values()), 'total': len(checks), 'failed': [k for k, v in checks.items() if not v]},
           'controls': {'rejected': rejected, 'total': total}}
    a.out.mkdir(parents=True, exist_ok=True)
    (a.out / 'graph.json').write_text(json.dumps(out, indent=1) + '\n', encoding='utf-8', newline='\n')
    print(json.dumps({'checks': out['checks'], 'controls': out['controls'],
                      'scenarios': {k: v['sinks'] for k, v in out['scenarios'].items()}}, indent=1))
    return 0 if all(checks.values()) else 1


if __name__ == '__main__':
    sys.exit(main())
