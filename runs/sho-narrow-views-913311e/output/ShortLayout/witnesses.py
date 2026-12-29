"""Independent, exact PE32 fragments. Each token is one instruction, not a byte search.
Offsets and half-open ranges in the report are virtual addresses. Never execute these bytes.
"""
# id, W22 active owner, first instruction, expected instruction encodings
WINDOWS = (
    ('stride.arguments', 0x44c810, 0x44c87c, '8b0d38438a00 8b15b0438a00 51 52 55 8d7804 6a1c 57 8928 e898892400'),
    ('stride.iterator', 0x695230, 0x69524f, '8b7508 8bce ff5514 03750c 897508'),
    ('caller.buffer-and-select', 0x811410, 0x81147c, '50 8d542420 52 e8e93ebfff 83c408 837c243410 8b4c2420 c744244400000000 7304 8d4c2420 8b4620 8b10 51 50 8b420c ffd0'),
    ('caller.select-again', 0x811410, 0x8114b3, '837c243410 8b4c2420 7304 8d4c2420'),
    ('caller.typed-destruction', 0x811410, 0x8114f1, '8d4c241c 0f94c3 c7442444ffffffff ff1538438a00'),
    ('producer.arg-addresses', 0x405370, 0x4053a1, '8b44247c 8b742478 50 8d4c244c'),
    ('producer.copy-to-first-arg', 0x405370, 0x40541b, '8d4c2448 51 8bce ff153c438a00'),
    ('producer.assign-to-first-arg', 0x405370, 0x40543e, '50 8bce c644247402 ff1558438a00'),
    ('producer.getter-and-strchr', 0x405370, 0x40545a, '6a3a 8bce ff1554438a00 50 ff15b0468a00 83c408 85c0 7564'),
    ('producer.normal-result-register', 0x405370, 0x4054df, 'ff1538438a00 8bc6'),
    ('typed-first-argument', 0x813160, 0x8131a9, '8bb424d8000000'),
    ('selected-byte-and-find', 0x813160, 0x813235, '8b5618 83fa10 720c 8b4604 8d4e04 894c2420 eb09 8d4604 89442420 8bc8 80382f 0f857f010000 6a01 6a01 8d4c241c 51 8bce c64424202f ff15d4428a00'),
    ('npos-end-fallback', 0x813160, 0x813271, '8b154c438a00 3b02 8d6801 0f95c1 84c9 7503 8b6e14 84c9 896c241c 7503 8b4614 83c0ff 50 6a01 56'),
    ('typed-plus-result-selector', 0x813160, 0x8132d3, '68001d9900 8d94248c000000 52 8d44243c 50 ff15d4438a00 83c40c 83781810 c68424d000000003 7205 8b4804 eb03 8d4804'),
    ('rfind-and-end', 0x813700, 0x813731, '8b742468 837e1403 8bf9 0f8694000000 a14c438a00 8b00 6a04 50 68001d9900 8bce ff15dc428a00 8b4e14 83c1fc 3bc1 7573'),
    ('suffix-failure-selector', 0x813700, 0x8137d5, '837e1810 7205 8b7604 eb03 83c604 8b0d400ca700 56 8d542414 68381d9900 52 894c241c c744242005000000 e8bbc2e0ff'),
    ('forward-argument-and-select1', 0x813830, 0x813830, '51 56 8b74240c 6a00 8d442410 50 8d54240c 52 56 e818f9ffff 84c0 7529 837e1810 7205 8b7604 eb03 83c604 a1e075a100 56 68d01d9900 50 e865ddecff'),
    ('forward-argument-and-select2', 0x8138e0, 0x8138e0, '83ec08 56 8b742410 8d442410 50 8d542408 52 8d442410 50 56 e863f8ffff 84c0 740b 8b442410 5e 83c408 c20400 837e1810 7205 8b7604 eb03 83c604 8b0da07ca100 56 68241e9900 51 e8a4dcecff'),
    ('stack-local-comparison-type', 0x813bc0, 0x813c78, '8b35b4438a00 8d44246c 68ac209900 50 ffd6 83c408'),
    ('stack-local-selector-and-format', 0x813bc0, 0x813cc3, '83bc248400000010 8b442470 7304 8d442470 8b0d400ca700 50 8d542418 6860209900 52 894c2420 c744242405000000 e8c9bde0ff 83c40c c70701000000 8d4c246c c684249400000000 ff1538438a00'),
    ('imported-byte-observer', 0x401880, 0x4018aa, '8bce ff1554438a00 80382f 7421'),
    ('typed-length-and-nul-copy', 0x40a480, 0x40a48c, '8bce c744240c00000000 ff1544438a00 83c001 50 e8e4a62800 83c404 8bce 8bf8 ff1554438a00 8bd7 8a08 880a 83c001 83c201 84c9 75f2'),
    ('independent-nul-copy', 0x7bfcb0, 0x7bfd37, '8d4e0c ff1554438a00 8b54240c 8a08 880a 83c001 83c201 84c9 75f2'),
    ('other-destination-zero', 0x4bdcf0, 0x4bde5b, '8bcd 895c2424 ff1544438a00 89442420 3bc7 8d442420 7c04 8d44241c 8b38 57 8bcd ff1554438a00 50 53 ff15dc458a00 c6041f00'),
    ('nearby-fifteen-not-at-selector', 0x4381b0, 0x4388fe, '8d442424 50 8d4c2418 51 b98857a500 c78424980000000f000000 e8d3f0ffff 8d4c2424 89b42490000000 ff1538438a00'),
    ('different-consumer-token', 0x403f70, 0x403fca, '33db 68e06b8a00 8d4c2460 899c2488000000 ff1554438a00 50 ff15bc468a00 8bf0 83c408 3bf3 0f8448010000'),
    ('caller-trims-token', 0x403f70, 0x404040, '0fbe17 52 ffd5 83c404 85c0 740e 881f 83ef01 3bfe 77ea'),
)

S = '?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@'
MS = 'MSVCP80.dll!'
CSTR = MS + '?c_str@' + S + 'QBEPBDXZ'
SLOTS = {
    0x8a42d4: MS + '?find@' + S + 'QBEIPBDII@Z',
    0x8a42dc: MS + '?rfind@' + S + 'QBEIPBDII@Z',
    0x8a4338: MS + '??1' + S + 'QAE@XZ',
    0x8a433c: MS + '??0' + S + 'QAE@ABV01@@Z',
    0x8a4344: MS + '?length@' + S + 'QBEIXZ',
    0x8a434c: MS + '?npos@' + S + '2IB',
    0x8a4354: CSTR,
    0x8a4358: MS + '??4' + S + 'QAEAAV01@ABV01@@Z',
    0x8a43b0: MS + '??0' + S + 'QAE@XZ',
    0x8a43b4: MS + '??$?8DU?$char_traits@D@std@@V?$allocator@D@1@@std@@YA_NABV' + S.replace('2@@std@@','2@@0@') + 'PBD@Z',
    0x8a43d4: MS + '??$?HDU?$char_traits@D@std@@V?$allocator@D@1@@std@@YA?AV' + S.replace('2@@std@@','2@@0@') + 'ABV10@PBD@Z',
    0x8a45dc: 'MSVCR80.dll!strncpy',
    0x8a46b0: 'MSVCR80.dll!strchr',
    0x8a46bc: 'MSVCR80.dll!strtok',
}
# Endpoints are include-NUL. These are format/literal inputs, never object contents.
LITERALS = {
    0x8a6be0: b';\0',
    0x991d00: b'.fev\0',
    0x991d38: b'SoundManager::loadSoundBank: Soundbanks must have standard FMOD project .fev extension: %s\n\0',
    0x991dd0: b'SoundManager::loadUnload: parsePath() failed for %s, see debug output for more info\0',
    0x991e24: b'SoundManager::get: parsePath() failed for %s\0',
    0x992060: b'SoundManager::initialise: Unrecognised value for soundMgr/errorLevel: %s\n\0',
}
