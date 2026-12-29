"""Literal, owner-local switch windows. Discovery never selects a case."""
from hashlib import sha256
from struct import pack
from typing import NamedTuple

import typed_windows

BASE = 0x400000
TEXT = (0x401000, 0x8a37f7)  # pinned PE: RX, initialized, raw offset equals RVA
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
HEADER = b'pc\towner\tcmp\tja\tdefault\treg\ttable\ttargets\n'


class Record(NamedTuple):
    owner: int
    cmp: int
    default: int
    reg: int  # register byte offset, not the SIB index field
    table: int
    targets: tuple[int, ...]
    graph: str


# Local upper bounds only. W22 CMP/JA/JMP literal rows + selector byte;
# W32 instruction starts, same owner including the default; all dwords in
# unlisted text gaps. Only separately sealed, screened rows can be selected.
BANDS = {
    0x490000: '9a9c2b8829b5c7cc55c2240ca63baec8dac1bf17352f30e6a5f26ce8e7ad3e77',
    0x4b0000: '18714de47b563f6b54d23cd1b8f3b73cbdb92787d40d524baaa043bf90b6d648',
    0x4d0000: 'bf557c6ebb5c2e1a085df9d361a58ed20fdf825dd4203e7ceaaa28bcd6bfcd62',
    0x500000: '4c90a785665350f84ce4cb2f7888460ffee1e0a7cfc36ef259bd77d7358050dd',
    0x5a0000: 'b7391e02adfa70c881fa6a1d85d7deb522dc415b49df5b71c36c92c1aa627317',
    0x5d0000: '9eabc3571aac3d7452aad7708db2eda0df506e71e4075b7ac117b6aee6570d8e',
    0x660000: 'eef49110e071ec93d11b7eff35e46448576ac68a4b227f4c83c969778c554fd3',
    0x6d0000: '76488d5edefcf2b95012ff4d54aafe5aea1c773269b654a9f1041604c9704226',
    0x6f0000: 'ecea88f104b23294af6df2efcfc38853deb8e0af7a17533fa6877269d7500274',
    0x700000: '9cdca6edc9e7da5a59e02beb4b53597b85fab3eaa20162c04dd383ebf6ad1f0d',
    0x710000: '3de3d9a32a20a18d83eb011da37426dafb21b41d23783dbf693564ad41b6ef33',
    0x720000: '321df73a2d73217f242b9cf29898c995d4ea24202c4914992274c244c3b1d076',
    0x730000: 'c075a024a6fffbc6675168a589776a5b95b672eebcbe03b3e463f2b6cb6f144d',
    0x740000: '8b0a42d6cf8544cefe63b90af52e6daef4f8814b0b6b550d6543769fed11c495',
    0x750000: '6875d98e2757c261509996e4079eb015e0b4a9cf31e18b7aa18197125f2c7111',
    0x760000: 'b45a893c523672d899b687629a2e767ae2f70911f138d200ccd3f1bf44b3a99c',
    0x770000: '35025fce734ad201c96b0174d9f7712593cdafe479b31d12013621fa1788b821',
    0x7a0000: '855608d3a7e463a22a8620f9184f675831cb45515407b610d647ee1ebc1a04f6',
    0x7c0000: '61e4e876506750fd9825c316d3891ab0c4dfdd49bd9805ad4db2f7884ccfc71b',
    0x810000: 'd0b45dc44f9421e46e25abf41d431248503385943b6b97d150032085327a3d91',
}
RECORDS = {
    0x4974e9: Record(0x4974e0, 0x4974e4, 0x497514, 0x0, 0x49751c,
        (0x4974f0, 0x4974f9, 0x497502, 0x49750b),
        '759fe506cf6978b24b92e46e28a38e7c1a4125722a3eb2d614b175f88f9a90e6'),
    0x497548: Record(0x497530, 0x497543, 0x49756f, 0x8, 0x497588,
        (0x49754f, 0x497557, 0x49755f, 0x497567),
        '5b82e6ee4fb3005644c4e8139988edc58fdb3e02383fcd5ed052cbec3d0f9693'),
    0x4b73bd: Record(0x4b73b0, 0x4b73b4, 0x4b751f, 0x0, 0x4b7520,
        (0x4b73c4, 0x4b7425, 0x4b7472, 0x4b74bc),
        'd7603fce76460585c5f121d317914b72f104843f762f17f1879cfb502c6fd269'),
    0x4d345b: Record(0x4d3450, 0x4d3456, 0x4d3496, 0x0, 0x4d349c,
        (0x4d3462, 0x4d3469, 0x4d3472, 0x4d3486, 0x4d347c, 0x4d347c),
        'c11dd1d9e4ff54de1fe6afe82c50eefc699c74a329a3f77d36295809645958d2'),
    0x505960: Record(0x505930, 0x505957, 0x505b90, 0x0, 0x505be0,
        (0x505967, 0x5059b6, 0x505a05, 0x505a54, 0x505aa3, 0x505af2, 0x505b41),
        'ea40b6c6f224781fae45246dd28767991926562092189c7d862eb38b635825af'),
    0x5a19cb: Record(0x5a1360, 0x5a19c6, 0x5a1a3e, 0x4, 0x5a27bc,
        (0x5a19d2, 0x5a19e7, 0x5a1a18, 0x5a1a2d),
        '15047acf0bb0d457d8c298d19190f6a42c51e2676fb536fbdbae3950b837e9cb'),
    0x5acacd: Record(0x5acac0, 0x5acac4, 0x5acb6a, 0x0, 0x5acb70,
        (0x5acad4, 0x5acb6a, 0x5acada, 0x5acae0, 0x5acae6, 0x5acaec, 0x5acaf2, 0x5acaf8, 0x5acafe, 0x5acb04, 0x5acb0a, 0x5acb10, 0x5acb16, 0x5acb1c, 0x5acb22, 0x5acb28, 0x5acb2e, 0x5acb34, 0x5acb3a, 0x5acb40, 0x5acb46, 0x5acb4c, 0x5acb52, 0x5acb58, 0x5acb5e, 0x5acb64),
        '220f8a998c372801ad7c13777f5b3d4111994b9f6bd9f020dc7006dddb9aae3a'),
    0x5acbe9: Record(0x5acbe0, 0x5acbe4, 0x5acc08, 0x0, 0x5acc10,
        (0x5acbf0, 0x5acbf6, 0x5acc08, 0x5acbfc, 0x5acc02),
        '00f7700ed2f42271eec87ae1a2d83be5afb2ad761729e63fd4699490ff94ba59'),
    0x5acc35: Record(0x5acc30, 0x5acc30, 0x5acc6f, 0x0, 0x5acc78,
        (0x5acc6f, 0x5acc3c, 0x5acc3f, 0x5acc45, 0x5acc4b, 0x5acc51, 0x5acc57, 0x5acc5d, 0x5acc63, 0x5acc69),
        '7d07f5025d23d53573a16b7c55d086c49a54b5d1dd794c3e7575287c66425947'),
    0x5d3b9c: Record(0x5d3b90, 0x5d3b97, 0x5d3be1, 0x4, 0x5d3be4,
        (0x5d3ba3, 0x5d3ba7, 0x5d3bad, 0x5d3bc8),
        'd42c78347990f9e5c7e796799e46fdaa782907a7ff6f250ce6a906de31ae04c9'),
    0x6619be: Record(0x661960, 0x6619b5, 0x661a95, 0x0, 0x661abc,
        (0x6619c5, 0x6619d9, 0x661a13, 0x661a55),
        '9f4c2f1ba6eb7a232d66591bf92188567a999a88bfb8c08e34e0128fa606837d'),
    0x66228c: Record(0x662230, 0x662283, 0x662372, 0x0, 0x662398,
        (0x662293, 0x6622a6, 0x6622df, 0x66232b),
        'a0e5f3c25a092150edb64b5dead716c085ddd26f3f0c8a47d8c74443f17dcd3d'),
    0x663145: Record(0x663120, 0x663140, 0x6631be, 0x0, 0x6631c8,
        (0x66314c, 0x663176, 0x66317a, 0x663193, 0x6631ac),
        'd968afe69d518a235533b11f5893d4743ff776f0789a1447b3c510b61840f78c'),
    0x6633b3: Record(0x663370, 0x6633aa, 0x6635a5, 0x1c, 0x6635b0,
        (0x6633ba, 0x663400, 0x663446, 0x66348c, 0x6634d2, 0x6634f1, 0x663546),
        'd2d6ef523070b27661a4ed390fcb59a9b81221344bf96dc85618ef310e9dbac6'),
    0x666117: Record(0x666090, 0x66610e, 0x6664f0, 0x18, 0x66652c,
        (0x66611e, 0x666139, 0x66616b, 0x6661a1, 0x6661d3, 0x666231, 0x66628f, 0x6662ed, 0x66634b, 0x666390, 0x6663ea, 0x666444, 0x666496),
        'c0bedc2d4bdcdae3d662c6ac42dea404537a727205a6ee762644dc88e144244b'),
    0x6de255: Record(0x6de250, 0x6de250, 0x6de298, 0x4, 0x6de2ac,
        (0x6de25c, 0x6de267, 0x6de270, 0x6de27b, 0x6de284, 0x6de28f),
        'e5378802ca5316d80d7f701142adb87beb0e4165a64e4368238ff663b4343a75'),
    0x6f82fa: Record(0x6f82c0, 0x6f82f1, 0x6f83fd, 0x8, 0x6f8418,
        (0x6f8301, 0x6f830e, 0x6f8318, 0x6f83fd, 0x6f8326, 0x6f8333, 0x6f8333, 0x6f83fd, 0x6f83ca),
        'd3c20711a321ef11cb52c0fd5b2f47885e129f94f649491e711a60361b91f69f'),
    0x708138: Record(0x708130, 0x708133, 0x70819b, 0x8, 0x7081a8,
        (0x708155, 0x708166, 0x70813f, 0x70814a, 0x70817f),
        'd6d5256a25ea01f72f50ae7be6c44a7910f82f65624228ef471930c6aea4cd9a'),
    0x7186d2: Record(0x718610, 0x7186c9, 0x718856, 0x0, 0x718994,
        (0x7186d9, 0x7186ec, 0x7186ff, 0x718749, 0x7187a6),
        'c56fdbe1ea56a8d0b6558b27a6d8f148288be93e76b530791d4a37e48e010aa6'),
    0x71a1c4: Record(0x71a060, 0x71a1bb, 0x71a2c3, 0x0, 0x71a520,
        (0x71a41a, 0x71a1cb, 0x71a1f1, 0x71a1f8),
        '8c1585892588208b38831537b6b93a68ff6ce6d0d04543f117a3cbc016aa2877'),
    0x71b7e7: Record(0x71b5f0, 0x71b7de, 0x71b951, 0x0, 0x71ba24,
        (0x71b7ee, 0x71b837, 0x71b86e, 0x71b8da),
        'dc872e5c7e95b55172322c6be5c2355a866e04b4693180b508cd2acec32d3a47'),
    0x71c21d: Record(0x71c020, 0x71c214, 0x71c30f, 0x0, 0x71c500,
        (0x71c4b3, 0x71c224, 0x71c25a, 0x71c267),
        '36993ca99d4b7d4ff1cd9cdff55ce82dfc3039a59677703c1d785cacdce5ca68'),
    0x71c6af: Record(0x71c510, 0x71c6aa, 0x71c70e, 0x4, 0x71c8e0,
        (0x71c825, 0x71c6b6, 0x71c6d8, 0x71c6e3),
        'a030502fa9e7db2edfff92ac26e845139af6c48e93d1eb4b6c2c47c2cb42badd'),
    0x727b28: Record(0x727b20, 0x727b23, 0x727b47, 0x0, 0x727b4c,
        (0x727b2f, 0x727b35, 0x727b3b, 0x727b41),
        '5fca26e188bde895aa6a4faf7baafea0ca7a4d022322e659d39479f2c858038a'),
    0x727b68: Record(0x727b60, 0x727b63, 0x727bd0, 0x0, 0x727bd4,
        (0x727b6f, 0x727b75, 0x727b7b, 0x727b81, 0x727ba0, 0x727ba6, 0x727bac, 0x727bb2, 0x727bb8, 0x727bbe, 0x727bc4, 0x727bca),
        '601bae7d3815c72cd655064939e8d24ca032934a99a3c53e8e9ab307cba7703c'),
    0x727c18: Record(0x727c10, 0x727c13, 0x727c58, 0x0, 0x727c60,
        (0x727c1f, 0x727c25, 0x727c2b, 0x727c2e, 0x727c34, 0x727c3a, 0x727c40, 0x727c46, 0x727c4c, 0x727c52),
        '66bd40fe183281c81b5abd2b06b338d1511ec7bf9024c2150842453741ce305d'),
    0x727c98: Record(0x727c90, 0x727c93, 0x727d00, 0x0, 0x727d18,
        (0x727c9f, 0x727ca5, 0x727cab, 0x727cb1, 0x727cd0, 0x727cd6, 0x727cdc, 0x727ce2, 0x727ce8, 0x727cee, 0x727cf4, 0x727cfa),
        '4b70e2b6bcda2634db06c8f061db0f78e5819dfc6d569d55b00cee4685f1de67'),
    0x72842b: Record(0x728420, 0x728426, 0x728437, 0x0, 0x7284a8,
        (0x728432, 0x728452, 0x728459, 0x728432, 0x728452, 0x728460),
        '740d07702a5021f172b2776e3185d6ea94d51a615a837e3963537e50b74601ee'),
    0x729593: Record(0x729510, 0x72958e, 0x7295de, 0x0, 0x729794,
        (0x7295bc, 0x7295d9, 0x7295ca, 0x72959a, 0x7295ab),
        'ce5ade2c06dce9ed52028bd4ac429997b3d0d1d5364f7ddf74cf48ef6be510fc'),
    0x729751: Record(0x729510, 0x72974c, 0x729776, 0x0, 0x7297f4,
        (0x729758, 0x729762, 0x72976c, 0x729601, 0x729601),
        '5b977d5f03feb5f94d2e30c9c69ecf1a1b1640d5a2a6ce5e6fcb767d4d66e57d'),
    0x729be3: Record(0x729810, 0x729bde, 0x729c31, 0x0, 0x729cf0,
        (0x729c0c, 0x729c2c, 0x729c1b, 0x729bea, 0x729bfb),
        '3102ca68e90cdf2f9703a10d22e1a57f844881d70b9a5db50a200b8ed73c1918'),
    0x729e12: Record(0x729d20, 0x729e0d, 0x729e58, 0x0, 0x729f28,
        (0x729e33, 0x729e53, 0x729e42, 0x729e19, 0x729e26),
        'cbd42b20ba03f49f3d8f1c0c69b024e884f255c24d1d128539dbfbfaa6a2d180'),
    0x72a846: Record(0x72a740, 0x72a841, 0x72a891, 0x0, 0x72a91c,
        (0x72a86f, 0x72a88c, 0x72a87d, 0x72a84d, 0x72a85e),
        '7521ae745e4e844cb3aa83c4cb987d7d056c19080f40e74ea701db0e84fd7ace'),
    0x72aad2: Record(0x72a940, 0x72aacd, 0x72ab20, 0x0, 0x72abf8,
        (0x72aafb, 0x72ab1b, 0x72ab0a, 0x72aad9, 0x72aaea),
        '66ad726bbf64297bb6974ee89f7e42d8cc1cfaddfebc4f3301b3690bf6e59c9f'),
    0x72ae98: Record(0x72ac20, 0x72ae93, 0x72aee3, 0x0, 0x72b018,
        (0x72aec1, 0x72aede, 0x72aecf, 0x72ae9f, 0x72aeb0),
        '3e0d272bd1785c4eec81981b54cd7407c0f8fb844a3cf86584db9422d5249a28'),
    0x72b1e8: Record(0x72b040, 0x72b1df, 0x72b26d, 0x0, 0x72b27c,
        (0x72b1ef, 0x72b20e, 0x72b22d, 0x72b24c),
        '78914058f860bd5b1430544ae8d974b32ed58780c803657b03c54484abd562a9'),
    0x72b39b: Record(0x72b360, 0x72b392, 0x72b4d7, 0x0, 0x72b7b0,
        (0x72b3a2, 0x72b3ae, 0x72b3f4, 0x72b40f, 0x72b41f, 0x72b42e, 0x72b4e1, 0x72b4f0, 0x72b4fd, 0x72b55a, 0x72b56a, 0x72b578, 0x72b597, 0x72b5b1, 0x72b5cb, 0x72b690, 0x72b778, 0x72b78f, 0x72b79e),
        '32ca11bdd897fb67b42e56df298f7ee34caa7fe69e0ad9745f7a369a5826c858'),
    0x72b5f5: Record(0x72b360, 0x72b5ec, 0x72b675, 0x0, 0x72b7fc,
        (0x72b610, 0x72b63f, 0x72b65a, 0x72b5fc, 0x72b62b),
        '7ca3bc12995ed259575a638b077127cefe1ea554fdb999a5279b7617e4711eaa'),
    0x72b69f: Record(0x72b360, 0x72b696, 0x72b75e, 0x0, 0x72b810,
        (0x72b6cf, 0x72b70c, 0x72b735, 0x72b6a6, 0x72b6f8),
        'b2a84605ef8cf489f86a9e75b5794a4939bbd683a61975343f724bc4410fb712'),
    0x72b929: Record(0x72b830, 0x72b924, 0x72b974, 0x0, 0x72bafc,
        (0x72b952, 0x72b96f, 0x72b960, 0x72b930, 0x72b941),
        '4fa333907ce44a58792d7b2fc6cd5c9fed5ac2e246c55dc87ad3b8d8e8e48b24'),
    0x72bcd7: Record(0x72bbe0, 0x72bcd2, 0x72bd0d, 0x0, 0x72bd2c,
        (0x72bcde, 0x72bce5, 0x72bcec, 0x72bcde, 0x72bce5),
        'beb661a0892f34a8f1a2fd3d9c3657521c9c2054131b4531472f6e3c80c977fa'),
    0x72bfe2: Record(0x72bf10, 0x72bfdd, 0x72c02d, 0x0, 0x72c0e8,
        (0x72c00b, 0x72c028, 0x72c019, 0x72bfe9, 0x72bffa),
        '0a7c0af6a12b334dba9f150caa8716401f70ef19de2a42bb7afc0621656bdcb0'),
    0x72c404: Record(0x72c160, 0x72c3ff, 0x72c452, 0x0, 0x72c4e4,
        (0x72c42d, 0x72c44d, 0x72c43c, 0x72c40b, 0x72c41c),
        '1c8bfbc740f28d9d97ab45c257f0a224ff5b8a1256699f02481e6c83eecccffe'),
    0x72c69d: Record(0x72c510, 0x72c698, 0x72c6e3, 0x0, 0x72c9bc,
        (0x72c6be, 0x72c6de, 0x72c6cd, 0x72c6a4, 0x72c6b1),
        '150490f845695ecc65e13c65b261643da68feab8f2f1c861ca3f1bcfa3549ea9'),
    0x72c89c: Record(0x72c510, 0x72c897, 0x72c8e7, 0x0, 0x72c9e0,
        (0x72c8c5, 0x72c8e2, 0x72c8d3, 0x72c8a3, 0x72c8b4),
        '0c57508e5cda8829fd10149c0b637174b85ce61eef1668e6a79d514c1ed0c3cd'),
    0x72d951: Record(0x72d920, 0x72d948, 0x72da8f, 0x0, 0x72dcf8,
        (0x72d958, 0x72d967, 0x72d976, 0x72d9e2, 0x72da1b, 0x72da99, 0x72daa9, 0x72dab9, 0x72dac7, 0x72dad5, 0x72dce8, 0x72dae4, 0x72db5d, 0x72db6b, 0x72db7b, 0x72db89, 0x72db99, 0x72dba8, 0x72da8f, 0x72dc41, 0x72da8f, 0x72dc9e, 0x72dcdd),
        '0be9562767b2b5adc5202e9d109c235aef4f1d2502d70796989b54e98fc85bf6'),
    0x72df4a: Record(0x72dd60, 0x72df45, 0x72df95, 0x0, 0x72e5c8,
        (0x72df73, 0x72df90, 0x72df81, 0x72df51, 0x72df62),
        '796718aa7366747729ba3f60c5390f36b14a22bd9bb214dafd88d467c20e4fa4'),
    0x72e0cb: Record(0x72dd60, 0x72e0c6, 0x72e119, 0x0, 0x72e5ec,
        (0x72e0f4, 0x72e114, 0x72e103, 0x72e0d2, 0x72e0e3),
        '31286cc6c5ba8480a684159e2c23ec4a455fa613df4918f4c89f9af80e261c2a'),
    0x72e278: Record(0x72dd60, 0x72e273, 0x72e2c3, 0x0, 0x72e610,
        (0x72e2a1, 0x72e2be, 0x72e2af, 0x72e27f, 0x72e290),
        'bd72ecaefd7d633238a0b2344aee3c8daf8eef952d1e09cedb3c28d0be7c76a3'),
    0x72e482: Record(0x72dd60, 0x72e47d, 0x72e4cd, 0x0, 0x72e634,
        (0x72e4ab, 0x72e4c8, 0x72e4b9, 0x72e489, 0x72e49a),
        '6bec5799cbfe2a01192c8fbb35166815bde3eaec2d1bdfc00d851ef6bf2b3ff5'),
    0x72e6b9: Record(0x72e660, 0x72e6b0, 0x72e75b, 0x0, 0x72e778,
        (0x72e6c0, 0x72e6df, 0x72e70e, 0x72e740),
        'd7f9ef39ea75f15b0c72e31bcdf2e60995692b6d04a7d360698ab4963260c354'),
    0x73ef5b: Record(0x73ef40, 0x73ef52, 0x73f12e, 0x0, 0x73f14c,
        (0x73ef62, 0x73ef7b, 0x73efc3, 0x73ef94, 0x73f011),
        '350cbefeea99d1adac37bde835be9af2a0a3ae16cf04c140bf3f5c2870a7b570'),
    0x7442c8: Record(0x7442c0, 0x7442c3, 0x744305, 0x0, 0x744308,
        (0x7442cf, 0x7442d8, 0x7442e1, 0x7442ea, 0x7442f3, 0x7442fc),
        '1b785e66809430fdd5064de817267ebd55ea34aa60cd3a02dc71d4bb2899ef6f'),
    0x744528: Record(0x744520, 0x744523, 0x74459b, 0x0, 0x7445a0,
        (0x74452f, 0x744538, 0x744541, 0x74454a, 0x744553, 0x74455c, 0x744565, 0x74456e, 0x744577, 0x744580, 0x744589, 0x744592),
        '0af416239e49cb1cf6e095ed1549a0cab961bf8cd15b9113d8540fab20987100'),
    0x7445d8: Record(0x7445d0, 0x7445d3, 0x744603, 0x0, 0x744608,
        (0x7445df, 0x7445e8, 0x7445f1, 0x7445fa),
        '2d10220fe2eafc698bbee1252eaca0136186bb9b9dc7312fd03879abaddf3e4e'),
    0x744628: Record(0x744620, 0x744623, 0x744689, 0x0, 0x74468c,
        (0x74462f, 0x744638, 0x744641, 0x74464a, 0x744653, 0x74465c, 0x744665, 0x74466e, 0x744677, 0x744680),
        '809562c912f1839aa814cc102cd5c8296309479fa090d9d8cc09a24a9cdffe3a'),
    0x7471b7: Record(0x747190, 0x7471ae, 0x747308, 0x0, 0x747310,
        (0x7471be, 0x747226, 0x74722d, 0x74728d),
        'd1117b8d1d32ab6e588d6b286c62b7aa86f54cb77864317fce00c195043287a3'),
    0x7479aa: Record(0x747960, 0x7479a5, 0x7479e3, 0x4, 0x747a58,
        (0x7479b1, 0x747a3b, 0x7479e3, 0x7479ca, 0x7479e3, 0x7479e3, 0x7479e3, 0x747a3b),
        '54a09f7105203dfb1771ec9d5a147787f2a62c8397b64497e99b85b5b714e59a'),
    0x748826: Record(0x748810, 0x74881d, 0x748cd0, 0x0, 0x748cdc,
        (0x74882d, 0x74886a, 0x74889b, 0x7488a6, 0x748977, 0x7489aa, 0x748a22, 0x748a7d, 0x748a8d, 0x748ae5, 0x748b34, 0x748bf5, 0x748cd0, 0x748cd0, 0x748c03, 0x748c11, 0x748c39, 0x748c5e, 0x748c9a),
        '3ea324a4b7a6308e3993e66d67448f959c3a4fb72742d1825beed2822775f0df'),
    0x750841: Record(0x7507c0, 0x75083c, 0x750869, 0x0, 0x750be8,
        (0x750ac7, 0x750b0d, 0x750b3e, 0x750869, 0x750a23),
        'd62463faff381898afef9119f5596082f7ab19462429b7dad49491ba682e8a0e'),
    0x750885: Record(0x7507c0, 0x750880, 0x750869, 0x0, 0x750bfc,
        (0x7508af, 0x7508b6, 0x7508bd, 0x7508c4, 0x750893, 0x75089a, 0x7508a1, 0x7508a8, 0x75088c),
        'a8b8cec506e29e4d1d7286df48d9c008a2830358e0b4d04f323ebaea21cd46c0'),
    0x7508e2: Record(0x7507c0, 0x7508dd, 0x750869, 0x0, 0x750c20,
        (0x750a87, 0x750b14, 0x750b99, 0x750bdf, 0x7508e9, 0x7508f0, 0x7508f7, 0x7508fe, 0x75097a, 0x750988),
        '0fad93cdf1abf7e4c6efa29e5886da4120a362734132d30e09460248b0d5c372'),
    0x75093b: Record(0x7507c0, 0x750932, 0x750869, 0x0, 0x750c48,
        (0x750abd, 0x750ac7, 0x750b0d, 0x750b3e, 0x750b45, 0x750b4c, 0x750b53, 0x750b5a, 0x750b61),
        'de770af79c48c678a4a44265232d3a3cf46b19f4c22822d21583e00e81eb8cb6'),
    0x750b7d: Record(0x7507c0, 0x750b74, 0x750869, 0x0, 0x750f88,
        (0x750b84, 0x750b8b, 0x750b92, 0x750b99, 0x750ba0, 0x750ba7, 0x750bae, 0x750bb5, 0x750bbc, 0x750bc3, 0x750bca, 0x750bd1, 0x750bd8, 0x750bdf),
        'b2c5e2806b64c37218f82b5ca5fe2321f665d2962d0e3d232ae62ad2dad92031'),
    0x75278c: Record(0x752700, 0x752783, 0x7529dc, 0x0, 0x752a18,
        (0x7527c3, 0x7527e6, 0x75284c, 0x752892, 0x7528d1, 0x7529dc, 0x7528f7, 0x752928, 0x752793, 0x752793, 0x7527c3, 0x75280a, 0x75285f, 0x7529dc, 0x7529dc, 0x7529dc, 0x7528f7, 0x752977, 0x75298c),
        '9a12126dd80405657afc9f00468a74c4f4dc814a62c8c7de2d750cfe45026c7f'),
    0x763065: Record(0x763060, 0x763060, 0x7630b1, 0x4, 0x7630bc,
        (0x763094, 0x763080, 0x76306c, 0x763077, 0x76309f, 0x76308b),
        'f936f36f4ee85690ac9523e565d35a95c21f1324664364ef6e328a80fd6fffe3'),
    0x770f3c: Record(0x770f30, 0x770f33, 0x77103a, 0x0, 0x771134,
        (0x770f43, 0x770f5a, 0x770f82, 0x770f99, 0x770fc1, 0x770fd4, 0x770ff0, 0x771003, 0x77101f, 0x77103d, 0x77105e, 0x771068, 0x771079, 0x771083, 0x771094, 0x7710c6, 0x771119, 0x771123),
        '57be3a6bba2e8858832fb918c9fe7e65306109f9b2ed944ee6aa5256347735b9'),
    0x779620: Record(0x7795c0, 0x779617, 0x779846, 0x0, 0x779860,
        (0x779639, 0x779627, 0x779639, 0x77964b),
        '0800db2158cae20863030b9217d00bd2cc8c373563bdedbcd5492f28c160ba47'),
    0x7a2704: Record(0x7a25c0, 0x7a26fb, 0x7a2a58, 0x0, 0x7a2d44,
        (0x7a270b, 0x7a2840, 0x7a292b, 0x7a2840),
        '14d4a1701fd4fffdb745d3592d765eba0c406deac6d1d4f1adcc52244b92ffab'),
    0x7cd40a: Record(0x7cd360, 0x7cd405, 0x7cd46a, 0x8, 0x7cd500,
        (0x7cd411, 0x7cd436, 0x7cd442, 0x7cd45d),
        '953aa9bab56286e3c281e21d2dc5f0cc5e318df2a093c687bccd3b5011389877'),
    0x7cd799: Record(0x7cd730, 0x7cd794, 0x7cd807, 0x0, 0x7cd884,
        (0x7cd7a0, 0x7cd7e7, 0x7cd7ed, 0x7cd802),
        '5846d01a16d1dcfc223e5f6974bda92593d369f75faf4008e5f77833489924b5'),
    0x8142b9: Record(0x8142b0, 0x8142b0, 0x8144be, 0x0, 0x8144c4,
        (0x8144b8, 0x8142c0, 0x8142c6, 0x8142cc, 0x8142d2, 0x8142d8, 0x8142de, 0x8142e4, 0x8142ea, 0x8142f0, 0x8142f6, 0x8142fc, 0x814302, 0x814308, 0x81430e, 0x814314, 0x81431a, 0x814320, 0x814326, 0x814356, 0x81435c, 0x814362, 0x814368, 0x81436e, 0x814374, 0x81437a, 0x814380, 0x814386, 0x81438c, 0x814392, 0x814398, 0x81439e, 0x8143a4, 0x8143aa, 0x8143b0, 0x8143b6, 0x8143bc, 0x8143c2, 0x8143c8, 0x8143ce, 0x8143d4, 0x8143da, 0x8143e0, 0x8143ec, 0x8143f2, 0x8143e6, 0x8143f8, 0x8143fe, 0x814404, 0x81440a, 0x814410, 0x814416, 0x81441c, 0x814422, 0x814428, 0x81442e, 0x814434, 0x81443a, 0x814440, 0x814446, 0x81444c, 0x814452, 0x814458, 0x81445e, 0x81446a, 0x814470, 0x814464, 0x814476, 0x81447c, 0x814482, 0x814488, 0x81448e, 0x814494, 0x81449a, 0x8144a0, 0x8144a6, 0x8144ac, 0x8144b2, 0x81432c, 0x814338, 0x814332, 0x81433e, 0x814344, 0x81434a, 0x814350),
        '9caa2c640f0a9c65c3d1116ade6bffd9928bdd66591d4ab7806a06eb15153416'),
}


def _key(r):
    return r.owner, r.reg, r.targets


def _line(pc, r):
    fields = pc, r.owner, r.cmp, r.cmp+3, r.default, r.reg, r.table
    return ('\t'.join(map(hex, fields)) + '\t' + ','.join(map(hex, r.targets)) + '\n').encode('ascii')


def _selected(raw, expected):
    if sha256(raw).hexdigest() != expected or not raw.startswith(HEADER):
        raise ValueError('switch approval pin or columns')
    selected = []
    for line in raw[len(HEADER):].splitlines(keepends=True):
        pc = int(line.partition(b'\t')[0], 16)
        r = RECORDS.get(pc)
        if r is None or line != _line(pc, r) or (selected and pc <= selected[-1]):
            raise ValueError('unconfirmed, duplicate or unordered switch')
        selected.append(pc)
    if not selected:
        raise ValueError('empty switch selection')
    return selected


def _valid(pc, r, image, layout):
    row = layout.rows.get(r.owner)
    n = len(r.targets)-1
    end = r.table + 4*len(r.targets)
    if (not row or row['thunk'] != '0' or r.owner in layout.thunks or
            r.reg not in (0, 4, 8, 12, 20, 24, 28) or not 1 <= n <= 127 or
            not TEXT[0] <= r.cmp < pc <= TEXT[1]-7 or
            r.table % 4 or not TEXT[0] <= r.table < end <= TEXT[1] or
            any(layout.owner(v) != r.owner for v in range(r.cmp, pc+7)) or
            any(layout.owner(v) for v in range(r.table, end)) or
            any(not TEXT[0] <= v < TEXT[1] or layout.owner(v) != r.owner or
                v == r.owner or r.cmp <= v < pc+7 for v in (r.default, *r.targets))):
        return False
    displacement = r.default-pc
    if pc == r.cmp+5 and -128 <= displacement <= 127:
        ja = b'\x77' + pack('b', displacement)
    elif pc == r.cmp+9:
        ja = b'\x0f\x87' + pack('<i', displacement)
    else:
        return False
    cmp = bytes((0x83, 0xf8+r.reg//4, n))
    jmp = pack('<BBBI', 0xff, 0x24, 0x85+2*r.reg, r.table)
    return (image.startswith(cmp+ja+jmp, r.cmp-BASE) and
            image.startswith(pack(f'<{n+1}I', *r.targets), r.table-BASE))


def collect(export, image, layout, imports, denied, raw, expected):
    selected = _selected(raw, expected)
    if sha256(image).hexdigest() != IMAGE:
        raise ValueError('wrong switch PE')
    windows = []
    for pc in selected:
        r = RECORDS[pc]
        spans = (range(r.cmp, pc+7), range(r.table, r.table+4*len(r.targets)),
                 (r.owner, r.default, *r.targets))
        if not _valid(pc, r, image, layout) or any(v in denied or v in imports for span in spans for v in span):
            raise ValueError('switch ownership, bytes or policy')
        windows.append((r.cmp, pc, 3, r.graph, b'\x04', BANDS[r.cmp & ~65535]))
    typed_windows.verify(export, windows)
    return {pc: _key(RECORDS[pc]) for pc in selected}


def _same(actual, expected):
    if type(actual) is not type(expected):
        return False
    if isinstance(expected, (list, tuple)):
        return len(actual) == len(expected) and all(map(_same, actual, expected))
    return actual == expected


def match(approved, row, owner, image, layout, widths):
    if type(row) not in (list, tuple) or len(row) != 4 or type(row[0]) is not int:
        return None
    pc, size, form, ops = row
    r = RECORDS.get(pc)
    if (r is None or type(owner) is not int or owner != r.owner or not _same(approved.get(pc), _key(r)) or
            type(size) is not int or size != 7 or form != 'JMP' or widths != b'\x04' or
            not _valid(pc, r, image, layout)):
        return None
    scale, ptr, word = ['unique', 27904, 4], ['unique', 28416, 4], ['unique', 94720, 4]
    expected = [['INT_MULT', scale, [['register', r.reg, 4], ['const', 4, 4]]],
                ['INT_ADD', ptr, [['const', r.table, 4], scale]],
                ['LOAD', word, [['space', 'ram', 0], ptr]],
                ['BRANCHIND', None, [word]]]
    if not _same(ops, expected):
        return None
    targets = ','.join(map(hex, r.targets))
    return f'return table_branch<{targets}>(m,{pc:#x},{owner:#x},{r.reg:#x});'
