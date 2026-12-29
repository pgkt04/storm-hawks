"""Synthetic controls for direct-IAT evidence. No client, guest instructions or host imports."""
from copy import deepcopy
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parent))
import hook_policy as hp


class HookPolicyTest(unittest.TestCase):
    def setUp(self):
        self.declarations, self.policy = [], []
        services = ['system_filetime', *sorted(hp.EXPECTED.keys() - {'system_filetime'})]
        for ordinal, service in enumerate(services):
            module, name = hp.EXPECTED[service]
            slot = f'0x{hp.IAT_START + ordinal * 4:08x}'
            self.declarations.append(dict(service=service, module=module, name=name, slot=slot))
            self.policy.append(dict(image='sho.exe', view='disk', table='import', kind='name',
                                    provider='host', disposition='MAPPED', module=module, selector=name,
                                    name=name, iat_va=slot, forwarders='', target_rva=''))
        self.registered = hp.bind(self.declarations, self.policy)
        self.identity = hp.Identity('KERNEL32.dll', 'GetSystemTimeAsFileTime', 0x8a4000)
        self.op = [0x401100, 6, 'CALL', [
            ['COPY', ['unique', 0x5ef00, 4], [['ram', 0x8a4000, 4]]],
            ['INT_SUB', ['register', 16, 4], [['register', 16, 4], ['const', 4, 4]]],
            ['STORE', None, [['const', 417, 8], ['register', 16, 4], ['const', 0x401106, 4]]],
            ['CALLIND', None, [['unique', 0x5ef00, 4]]],
        ]]
        self.context = dict(registered=self.registered, identity=self.identity, instruction=self.op,
                            encoding=bytes.fromhex('ff1500408a00'), lookup_word=0x1010, disk_word=0x1010,
                            guest_word=0, read_only=True, owner=0x401000, resume=0x401106, resume_owner=0x401000)

    def test_exact_shape_selects_only_expected_service(self):
        self.assertEqual(hp.direct_call(**self.context), 'system_filetime')

    def test_site_policy_requires_normal_named_mapping(self):
        for key, bad in (('image', 'other.exe'), ('view', 'recovered'), ('table', 'delay'), ('kind', 'ordinal'),
                         ('selector', '#123'), ('provider', 'shipped'), ('disposition', 'DENY'),
                         ('disposition', 'REFUSE'), ('forwarders', 'KERNELBASE.GetSystemTimeAsFileTime'),
                         ('target_rva', '0x401000'), ('module', 'kernel32.dll'), ('name', 'GetSystemTime'),
                         ('iat_va', '0x008a4090')):
            with self.subTest(key=key, value=bad), self.assertRaises(hp.Rejected):
                hp.bind(self.declarations, [self.policy[0] | {key: bad}, *self.policy[1:]])

    def test_declarations_cannot_widen_or_alias(self):
        for key, bad in (('name', 'GetSystemTime*'), ('module', '*.dll'), ('slot', '*'), ('slot', '0x008a4001'),
                         ('slot', '0x008a4004'), ('service', 'thread_id'), ('service', '*'),
                         ('module', 'KERNEL32.DLL'), ('name', 'GetSystemTimeAsFileTimeW')):
            with self.subTest(key=key, value=bad), self.assertRaises(hp.Rejected):
                hp.bind([self.declarations[0] | {key: bad}, *self.declarations[1:]], self.policy)
        with self.assertRaises(hp.Rejected):
            hp.bind(self.declarations[:-1], self.policy)
        with self.assertRaises(hp.Rejected):
            hp.bind(self.declarations + self.declarations[:1], self.policy)

    def test_duplicate_name_or_slot_never_shadows(self):
        for extra in (self.policy[0] | {'iat_va': '0x008a40f0'}, self.policy[0] | {'name': 'shadow'}):
            with self.subTest(extra=extra), self.assertRaises(hp.Rejected):
                hp.bind(self.declarations, self.policy + [extra])

    def test_runtime_candidate_requires_exact_triple(self):
        for identity in (hp.Identity('KERNEL32.dll', '*', 0x8a4000),
                         hp.Identity('KERNELBASE.dll', 'GetSystemTimeAsFileTime', 0x8a4000),
                         hp.Identity('KERNEL32.dll', 'GetSystemTimeAsFileTime', 0x8a4004)):
            with self.subTest(identity=identity), self.assertRaises(hp.Rejected):
                hp.direct_call(**(self.context | {'identity': identity}))

    def test_modified_or_writable_slot_and_ordinal(self):
        for change in ({'disk_word': 0x1014}, {'guest_word': 0x1010}, {'read_only': False},
                       {'disk_word': 0x80000001, 'lookup_word': 0x80000001}):
            with self.subTest(change=change), self.assertRaises(hp.Rejected):
                hp.direct_call(**(self.context | change))

    def test_register_thunk_jump_indexed_and_wrong_absolute_slot(self):
        for code in ('ffd0', 'e830100000', 'ff2500408a00', 'ff148500408a00', 'ff1504408a00'):
            with self.subTest(code=code), self.assertRaises(hp.Rejected):
                hp.direct_call(**(self.context | {'encoding': bytes.fromhex(code)}))

    def test_pcode_target_tamper_or_overwrite(self):
        for index, replacement in ((0, ['COPY', ['unique', 0x5ef00, 4], [['register', 0, 4]]]),
                                   (0, ['COPY', ['unique', 0x5ef00, 4], [['ram', 0x8a4004, 4]]]),
                                   (2, ['COPY', ['unique', 0x5ef01, 1], [['const', 3, 1]]]),
                                   (3, ['CALLIND', None, [['register', 0, 4]]]),
                                   (3, ['BRANCHIND', None, [['unique', 0x5ef00, 4]]])):
            instruction = deepcopy(self.op)
            instruction[3][index] = replacement
            with self.subTest(replacement=replacement), self.assertRaises(hp.Rejected):
                hp.direct_call(**(self.context | {'instruction': instruction}))
        self.op[3].insert(1, ['COPY', ['unique', 0x5ef00, 4], [['const', 0x1000, 4]]])
        with self.assertRaises(hp.Rejected):
            hp.direct_call(**self.context)

    def test_continuation_and_push_must_match(self):
        for change in ({'owner': None, 'resume_owner': None}, {'resume': 0x401107}, {'resume_owner': 0x401106}):
            with self.subTest(change=change), self.assertRaises(hp.NoContinuation):
                hp.direct_call(**(self.context | change))
        self.op[3][2][2][-1][1] = 0x401107
        with self.assertRaises(hp.Rejected):
            hp.direct_call(**self.context)


if __name__ == '__main__':
    unittest.main()
