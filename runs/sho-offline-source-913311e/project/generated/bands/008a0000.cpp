#include "repe_cmpsb.hpp"
#include "string_step.hpp"
#include "service.hpp"
#include "text_calls.hpp"
namespace whole {
void op_ADD_550b8d89abd783d6(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_ADD_a7ae8f73bfb1c7ac(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4);
void op_ADD_dd995dc59bd2daeb(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_CMP_1862b5c6bcf903c7(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_CMP_4ca3d05958c36914(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_CMP_a62fbe3e0c9981b4(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_CMP_bea26669a9e3832e(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_CMP_c3abce8883c3a824(Client& m,u32 pc,Word p0,Word p1,Word p2);
bool op_JMP_ebb78690d83c3fec(Client& m,u32 pc);
bool op_JNZ_5ccbdc67fb56dacb(Client& m,u32 pc);
bool op_JZ_e0d8aa90cf1c04fd(Client& m,u32 pc);
void op_LEA_527d6763605e57c2(Client& m,u32 pc,Word p0);
void op_LEA_9b0553e05530e7e2(Client& m,u32 pc);
void op_LEA_d62fc997766a306f(Client& m,u32 pc,Word p0);
void op_MOV_26f86c357500c848(Client& m,u32 pc);
void op_MOV_43c719961485927b(Client& m,u32 pc);
void op_MOV_4b4fc91b977cffc9(Client& m,u32 pc,Word p0);
void op_MOV_5e9c8e10cac653ec(Client& m,u32 pc,Word p0);
void op_MOV_68e55ef529a9c751(Client& m,u32 pc);
void op_MOV_6e0802417e702389(Client& m,u32 pc);
void op_MOV_89ffe8f6a817ff77(Client& m,u32 pc,Word p0);
void op_MOV_8f21430372f5355d(Client& m,u32 pc,Word p0);
void op_MOV_a4890e9ae773f0c7(Client& m,u32 pc);
void op_MOV_b4b76baab7551349(Client& m,u32 pc,Word p0,Word p1);
void op_MOV_b87d0a0348ea1f83(Client& m,u32 pc,Word p0);
void op_MOV_c06c291ceeb25a29(Client& m,u32 pc);
void op_MOV_c1e3757a356c3fe9(Client& m,u32 pc);
void op_MOV_c2a7f527a5a3cda2(Client& m,u32 pc,Word p0);
void op_MOV_e1e1a215a5f29170(Client& m,u32 pc);
void op_MOV_f6b94869d8e0e5b9(Client& m,u32 pc);
void op_MOV_fc3cd5f7ac3928c2(Client& m,u32 pc,Word p0);
void op_MOV_fc4adcc45953c92a(Client& m,u32 pc);
void op_POP_14fcfe732448b21f(Client& m,u32 pc,Word p0,Word p1);
void op_POP_506ef794d915a21b(Client& m,u32 pc,Word p0,Word p1);
void op_POP_9a4623f05a395531(Client& m,u32 pc,Word p0,Word p1);
void op_PUSH_28a7df0b9706372b(Client& m,u32 pc,Word p0,Word p1);
void op_PUSH_31da19997186bf0e(Client& m,u32 pc,Word p0);
void op_PUSH_345beaee86fc67fc(Client& m,u32 pc,Word p0);
void op_PUSH_577c44190275928e(Client& m,u32 pc,Word p0);
void op_PUSH_8c8b9ac7ec8fb54c(Client& m,u32 pc,Word p0);
void op_PUSH_90fe3d9afa1051a6(Client& m,u32 pc,Word p0);
void op_PUSH_a7e08b55719694fe(Client& m,u32 pc,Word p0);
void op_PUSH_d0c2eb326264bb66(Client& m,u32 pc,Word p0,Word p1);
void op_SUB_e29dcfb6994224b9(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_TEST_80a15fc152d2072c(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_TEST_c2261b5cf518534a(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_0614199b9892816d(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_bad1329b5002a278(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_d9ea3496ba8ea4db(Client& m,u32 pc,Word p0,Word p1,Word p2);
// FUN_008a0000 (entry 0x8a0000)
Transfer fn_008a0000([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0000:
// guest 0x8a0000 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a0000,0xa5c1c4u);
case 0x8a0005:
// guest 0x8a0005 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x8a0005,0x0u,0xffu,0x1u);
case 0x8a0007:
// guest 0x8a0007 size=2 ops=1 kind=branch
return branch(0x8a0000,0x8a0013,0x8a0009,op_JZ_e0d8aa90cf1c04fd(m,0x8a0007));
case 0x8a0009:
// guest 0x8a0009 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a0009,0x4u);
case 0x8a000a:
// guest 0x8a000a size=6 ops=4 kind=stop
return stop(0x8a000a,"CALL","import:MSVCR80.dll!_aligned_free"); // [["COPY",["unique",388864,4],[["ram",9061928,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9043984,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x8a0010:
// guest 0x8a0010 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a0010,0x4u,0x0u,0xffu,0x1u);
case 0x8a0013:
// guest 0x8a0013 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0013,0xa5c1c4u,0x0u);
case 0x8a001d:
// guest 0x8a001d size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a001d,0xa5c1c8u,0x0u);
case 0x8a0027:
// guest 0x8a0027 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0027,0xa5c1ccu,0x0u);
case 0x8a0031:
// guest 0x8a0031 size=1 ops=3 kind=ret
return ret(m,0x8a0031,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a0040 (entry 0x8a0040)
Transfer fn_008a0040([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0040:
// guest 0x8a0040 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a0040,0xa5c244u);
case 0x8a0045:
// guest 0x8a0045 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x8a0045,0x0u,0xffu,0x1u);
case 0x8a0047:
// guest 0x8a0047 size=2 ops=1 kind=branch
return branch(0x8a0040,0x8a0052,0x8a0049,op_JZ_e0d8aa90cf1c04fd(m,0x8a0047));
case 0x8a0049:
// guest 0x8a0049 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a0049,0x4u);
case 0x8a004a:
// guest 0x8a004a size=5 ops=3 kind=stop
return stop(0x8a004a,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9044047,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a004f:
// guest 0x8a004f size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a004f,0x4u,0x0u,0xffu,0x1u);
case 0x8a0052:
// guest 0x8a0052 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0052,0xa5c244u,0x0u);
case 0x8a005c:
// guest 0x8a005c size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a005c,0xa5c248u,0x0u);
case 0x8a0066:
// guest 0x8a0066 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0066,0xa5c24cu,0x0u);
case 0x8a0070:
// guest 0x8a0070 size=1 ops=3 kind=ret
return ret(m,0x8a0070,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a0080 (entry 0x8a0080)
Transfer fn_008a0080([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0080:
// guest 0x8a0080 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a0080,0xa5c28cu);
case 0x8a0085:
// guest 0x8a0085 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a0085,0x4u);
case 0x8a0086:
// guest 0x8a0086 size=6 ops=4 kind=stop
return stop(0x8a0086,"CALL","import:KERNEL32.dll!CloseHandle"); // [["COPY",["unique",388864,4],[["ram",9060600,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9044108,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x8a008c:
// guest 0x8a008c size=1 ops=3 kind=ret
return ret(m,0x8a008c,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a0090 (entry 0x8a0090)
Transfer fn_008a0090([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0090:
// guest 0x8a0090 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0090,0xa5c294u,0x8b1020u);
case 0x8a009a:
// guest 0x8a009a size=1 ops=3 kind=ret
return ret(m,0x8a009a,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a00a0 (entry 0x8a00a0)
Transfer fn_008a00a0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a00a0:
// guest 0x8a00a0 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a00a0,0xa5c278u);
case 0x8a00a5:
// guest 0x8a00a5 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x8a00a5,0x4u);
case 0x8a00a6:
// guest 0x8a00a6 size=2 ops=9 kind=native
op_XOR_bad1329b5002a278(m,0x8a00a6,0x0u,0xffu,0x1u);
case 0x8a00a8:
// guest 0x8a00a8 size=2 ops=10 kind=native
op_CMP_4ca3d05958c36914(m,0x8a00a8,0x0u,0xffu,0x1u);
case 0x8a00aa:
// guest 0x8a00aa size=2 ops=1 kind=branch
return branch(0x8a00a0,0x8a00b5,0x8a00ac,op_JZ_e0d8aa90cf1c04fd(m,0x8a00aa));
case 0x8a00ac:
// guest 0x8a00ac size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a00ac,0x4u);
case 0x8a00ad:
// guest 0x8a00ad size=5 ops=3 kind=stop
return stop(0x8a00ad,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9044146,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a00b2:
// guest 0x8a00b2 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a00b2,0x4u,0x0u,0xffu,0x1u);
case 0x8a00b5:
// guest 0x8a00b5 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a00b5,0xa5c268u);
case 0x8a00ba:
// guest 0x8a00ba size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a00ba,0xa5c278u);
case 0x8a00c0:
// guest 0x8a00c0 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a00c0,0xa5c27cu);
case 0x8a00c6:
// guest 0x8a00c6 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a00c6,0xa5c280u);
case 0x8a00cc:
// guest 0x8a00cc size=5 ops=3 kind=call
return call(m,0x8a00a0,0x8a00cc,0x59c340,0x8a00d1);
case 0x8a00d1:
// guest 0x8a00d1 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a00d1,0xa5c26cu);
case 0x8a00d6:
// guest 0x8a00d6 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a00d6,0x4u);
case 0x8a00d7:
// guest 0x8a00d7 size=5 ops=3 kind=stop
return stop(0x8a00d7,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9044188,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a00dc:
// guest 0x8a00dc size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a00dc,0x4u,0x0u,0xffu,0x1u);
case 0x8a00df:
// guest 0x8a00df size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a00df,0xa5c26cu);
case 0x8a00e5:
// guest 0x8a00e5 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x8a00e5,0x0u,0x4u);
case 0x8a00e6:
// guest 0x8a00e6 size=1 ops=3 kind=ret
return ret(m,0x8a00e6,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a00f0 (entry 0x8a00f0)
Transfer fn_008a00f0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a00f0:
// guest 0x8a00f0 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a00f0,0xa5c2d0u);
case 0x8a00f5:
// guest 0x8a00f5 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a00f5,0x4u);
case 0x8a00f6:
// guest 0x8a00f6 size=6 ops=4 kind=stop
return stop(0x8a00f6,"CALL","import:KERNEL32.dll!CloseHandle"); // [["COPY",["unique",388864,4],[["ram",9060600,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9044220,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x8a00fc:
// guest 0x8a00fc size=1 ops=3 kind=ret
return ret(m,0x8a00fc,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a0100 (entry 0x8a0100)
Transfer fn_008a0100([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0100:
// guest 0x8a0100 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a0100,0xa5c2d8u);
case 0x8a0105:
// guest 0x8a0105 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a0105,0x4u);
case 0x8a0106:
// guest 0x8a0106 size=6 ops=4 kind=stop
return stop(0x8a0106,"CALL","import:KERNEL32.dll!CloseHandle"); // [["COPY",["unique",388864,4],[["ram",9060600,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9044236,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x8a010c:
// guest 0x8a010c size=1 ops=3 kind=ret
return ret(m,0x8a010c,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a0110 (entry 0x8a0110)
Transfer fn_008a0110([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0110:
// guest 0x8a0110 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a0110,0x4u);
case 0x8a0111:
// guest 0x8a0111 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a0111,0xa5c2c8u);
case 0x8a0116:
// guest 0x8a0116 size=2 ops=2 kind=native
op_MOV_f6b94869d8e0e5b9(m,0x8a0116);
case 0x8a0118:
// guest 0x8a0118 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a0118,0x4u);
case 0x8a0119:
// guest 0x8a0119 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a0119,0x4u);
case 0x8a011a:
// guest 0x8a011a size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x8a011a,0x8u);
case 0x8a011e:
// guest 0x8a011e size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a011e,0x4u);
case 0x8a011f:
// guest 0x8a011f size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a011f,0xa5c2c4u);
case 0x8a0124:
// guest 0x8a0124 size=5 ops=3 kind=call
return call(m,0x8a0110,0x8a0124,0x59f030,0x8a0129);
case 0x8a0129:
// guest 0x8a0129 size=6 ops=1 kind=native
op_MOV_4b4fc91b977cffc9(m,0x8a0129,0xa5c2c8u);
case 0x8a012f:
// guest 0x8a012f size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a012f,0x4u);
case 0x8a0130:
// guest 0x8a0130 size=5 ops=3 kind=stop
return stop(0x8a0130,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9044277,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a0135:
// guest 0x8a0135 size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x8a0135,0x0u,0xffu,0x1u);
case 0x8a0137:
// guest 0x8a0137 size=5 ops=1 kind=native
op_MOV_89ffe8f6a817ff77(m,0x8a0137,0xa5c2c8u);
case 0x8a013c:
// guest 0x8a013c size=5 ops=1 kind=native
op_MOV_89ffe8f6a817ff77(m,0x8a013c,0xa5c2ccu);
case 0x8a0141:
// guest 0x8a0141 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a0141,0x8u,0x0u,0xffu,0x1u);
case 0x8a0144:
// guest 0x8a0144 size=1 ops=3 kind=ret
return ret(m,0x8a0144,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a0150([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0150:
// guest 0x8a0150 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a0150,0xa62980u);
case 0x8a0155:
// guest 0x8a0155 size=5 ops=1 kind=stop
return stop(0x8a0155,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",5925600,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a0160([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0160:
// guest 0x8a0160 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a0160,0xa62c18u);
case 0x8a0165:
// guest 0x8a0165 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x8a0165,0x4u);
case 0x8a0166:
// guest 0x8a0166 size=2 ops=9 kind=native
op_XOR_bad1329b5002a278(m,0x8a0166,0x0u,0xffu,0x1u);
case 0x8a0168:
// guest 0x8a0168 size=2 ops=10 kind=native
op_CMP_4ca3d05958c36914(m,0x8a0168,0x0u,0xffu,0x1u);
case 0x8a016a:
// guest 0x8a016a size=2 ops=1 kind=branch
return branch(0x0,0x8a0175,0x8a016c,op_JZ_e0d8aa90cf1c04fd(m,0x8a016a));
case 0x8a016c:
// guest 0x8a016c size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a016c,0x4u);
case 0x8a016d:
// guest 0x8a016d size=5 ops=3 kind=stop
return stop(0x8a016d,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9044338,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a0172:
// guest 0x8a0172 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a0172,0x4u,0x0u,0xffu,0x1u);
case 0x8a0175:
// guest 0x8a0175 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a0175,0xa62c08u);
case 0x8a017a:
// guest 0x8a017a size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a017a,0xa62c18u);
case 0x8a0180:
// guest 0x8a0180 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a0180,0xa62c1cu);
case 0x8a0186:
// guest 0x8a0186 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a0186,0xa62c20u);
case 0x8a018c:
// guest 0x8a018c size=5 ops=3 kind=stop
return stop(0x8a018c,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9044369,4]]],["CALL",null,[["ram",8246352,4]]]]
case 0x8a0191:
// guest 0x8a0191 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a0191,0xa62c0cu);
case 0x8a0196:
// guest 0x8a0196 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a0196,0x4u);
case 0x8a0197:
// guest 0x8a0197 size=5 ops=3 kind=stop
return stop(0x8a0197,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9044380,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a019c:
// guest 0x8a019c size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a019c,0x4u,0x0u,0xffu,0x1u);
case 0x8a019f:
// guest 0x8a019f size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a019f,0xa62c0cu);
case 0x8a01a5:
// guest 0x8a01a5 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x8a01a5,0x0u,0x4u);
case 0x8a01a6:
// guest 0x8a01a6 size=1 ops=3 kind=ret
return ret(m,0x8a01a6,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a01b0 (entry 0x8a01b0)
Transfer fn_008a01b0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a01b0:
// guest 0x8a01b0 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a01b0,0xa62c50u);
case 0x8a01b5:
// guest 0x8a01b5 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a01b5,0x4u);
case 0x8a01b6:
// guest 0x8a01b6 size=6 ops=4 kind=stop
return stop(0x8a01b6,"CALL","import:KERNEL32.dll!CloseHandle"); // [["COPY",["unique",388864,4],[["ram",9060600,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9044412,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x8a01bc:
// guest 0x8a01bc size=1 ops=3 kind=ret
return ret(m,0x8a01bc,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a0240 (entry 0x8a0240)
Transfer fn_008a0240([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0240:
// guest 0x8a0240 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a0240,0x4u);
case 0x8a0241:
// guest 0x8a0241 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a0241,0xa62c5cu);
case 0x8a0246:
// guest 0x8a0246 size=2 ops=2 kind=native
op_MOV_f6b94869d8e0e5b9(m,0x8a0246);
case 0x8a0248:
// guest 0x8a0248 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a0248,0x4u);
case 0x8a0249:
// guest 0x8a0249 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a0249,0x4u);
case 0x8a024a:
// guest 0x8a024a size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x8a024a,0x8u);
case 0x8a024e:
// guest 0x8a024e size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a024e,0x4u);
case 0x8a024f:
// guest 0x8a024f size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a024f,0xa62c58u);
case 0x8a0254:
// guest 0x8a0254 size=5 ops=3 kind=call
return call(m,0x8a0240,0x8a0254,0x5b2900,0x8a0259);
case 0x8a0259:
// guest 0x8a0259 size=6 ops=1 kind=native
op_MOV_4b4fc91b977cffc9(m,0x8a0259,0xa62c5cu);
case 0x8a025f:
// guest 0x8a025f size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a025f,0x4u);
case 0x8a0260:
// guest 0x8a0260 size=5 ops=3 kind=stop
return stop(0x8a0260,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9044581,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a0265:
// guest 0x8a0265 size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x8a0265,0x0u,0xffu,0x1u);
case 0x8a0267:
// guest 0x8a0267 size=5 ops=1 kind=native
op_MOV_89ffe8f6a817ff77(m,0x8a0267,0xa62c5cu);
case 0x8a026c:
// guest 0x8a026c size=5 ops=1 kind=native
op_MOV_89ffe8f6a817ff77(m,0x8a026c,0xa62c60u);
case 0x8a0271:
// guest 0x8a0271 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a0271,0x8u,0x0u,0xffu,0x1u);
case 0x8a0274:
// guest 0x8a0274 size=1 ops=3 kind=ret
return ret(m,0x8a0274,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a0280 (entry 0x8a0280)
Transfer fn_008a0280([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0280:
// guest 0x8a0280 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a0280,0xa62c6cu);
case 0x8a0285:
// guest 0x8a0285 size=5 ops=1 kind=branch
return branch(0x7b28e0,0x7b28e0,0x8a028a,op_JMP_ebb78690d83c3fec(m,0x8a0285));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a0290 (entry 0x8a0290)
Transfer fn_008a0290([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0290:
// guest 0x8a0290 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a0290,0xa62c9cu);
case 0x8a0295:
// guest 0x8a0295 size=5 ops=1 kind=branch
return branch(0x7b28e0,0x7b28e0,0x8a029a,op_JMP_ebb78690d83c3fec(m,0x8a0295));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a02a0 (entry 0x8a02a0)
Transfer fn_008a02a0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a02a0:
// guest 0x8a02a0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a02a0,0xa62c90u);
case 0x8a02a5:
// guest 0x8a02a5 size=5 ops=1 kind=branch
return branch(0x7b2840,0x7b2840,0x8a02aa,op_JMP_ebb78690d83c3fec(m,0x8a02a5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a02b0 (entry 0x8a02b0)
Transfer fn_008a02b0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a02b0:
// guest 0x8a02b0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a02b0,0xa63228u);
case 0x8a02b5:
// guest 0x8a02b5 size=5 ops=1 kind=branch
return branch(0x5cab80,0x5cab80,0x8a02ba,op_JMP_ebb78690d83c3fec(m,0x8a02b5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a02c0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a02c0:
// guest 0x8a02c0 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a02c0,0xa62df0u,0x8c396cu);
case 0x8a02ca:
// guest 0x8a02ca size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a02ca,0xa62df0u);
case 0x8a02cf:
// guest 0x8a02cf size=5 ops=1 kind=stop
return stop(0x8a02cf,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",5992176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a02e0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a02e0:
// guest 0x8a02e0 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a02e0,0xa62dc8u,0x8c395cu);
case 0x8a02ea:
// guest 0x8a02ea size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a02ea,0xa62dc8u);
case 0x8a02ef:
// guest 0x8a02ef size=5 ops=1 kind=stop
return stop(0x8a02ef,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",5992176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a0300([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0300:
// guest 0x8a0300 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0300,0xa62da0u,0x8c394cu);
case 0x8a030a:
// guest 0x8a030a size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a030a,0xa62da0u);
case 0x8a030f:
// guest 0x8a030f size=5 ops=1 kind=stop
return stop(0x8a030f,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",5992176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a0320([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0320:
// guest 0x8a0320 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0320,0xa62d78u,0x8c393cu);
case 0x8a032a:
// guest 0x8a032a size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a032a,0xa62d78u);
case 0x8a032f:
// guest 0x8a032f size=5 ops=1 kind=stop
return stop(0x8a032f,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",5992176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a0340([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0340:
// guest 0x8a0340 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0340,0xa62d50u,0x8c392cu);
case 0x8a034a:
// guest 0x8a034a size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a034a,0xa62d50u);
case 0x8a034f:
// guest 0x8a034f size=5 ops=1 kind=stop
return stop(0x8a034f,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",5992176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a0360([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0360:
// guest 0x8a0360 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0360,0xa62d28u,0x8c391cu);
case 0x8a036a:
// guest 0x8a036a size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a036a,0xa62d28u);
case 0x8a036f:
// guest 0x8a036f size=5 ops=1 kind=stop
return stop(0x8a036f,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",5992176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a0380([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0380:
// guest 0x8a0380 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0380,0xa62d00u,0x8c390cu);
case 0x8a038a:
// guest 0x8a038a size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a038a,0xa62d00u);
case 0x8a038f:
// guest 0x8a038f size=5 ops=1 kind=stop
return stop(0x8a038f,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",5992176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a03a0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a03a0:
// guest 0x8a03a0 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a03a0,0xa62cd8u,0x8c38fcu);
case 0x8a03aa:
// guest 0x8a03aa size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a03aa,0xa62cd8u);
case 0x8a03af:
// guest 0x8a03af size=5 ops=1 kind=stop
return stop(0x8a03af,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",5992176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a03c0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a03c0:
// guest 0x8a03c0 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a03c0,0xa63200u,0x8c3b0cu);
case 0x8a03ca:
// guest 0x8a03ca size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a03ca,0xa63200u);
case 0x8a03cf:
// guest 0x8a03cf size=5 ops=1 kind=stop
return stop(0x8a03cf,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",5992176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a03e0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a03e0:
// guest 0x8a03e0 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a03e0,0xa631d8u,0x8c3afcu);
case 0x8a03ea:
// guest 0x8a03ea size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a03ea,0xa631d8u);
case 0x8a03ef:
// guest 0x8a03ef size=5 ops=1 kind=stop
return stop(0x8a03ef,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",5992176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a0400([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0400:
// guest 0x8a0400 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0400,0xa631b0u,0x8c3aecu);
case 0x8a040a:
// guest 0x8a040a size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a040a,0xa631b0u);
case 0x8a040f:
// guest 0x8a040f size=5 ops=1 kind=stop
return stop(0x8a040f,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",5992176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a0420([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0420:
// guest 0x8a0420 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0420,0xa63188u,0x8c3adcu);
case 0x8a042a:
// guest 0x8a042a size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a042a,0xa63188u);
case 0x8a042f:
// guest 0x8a042f size=5 ops=1 kind=stop
return stop(0x8a042f,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",5992176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a0440([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0440:
// guest 0x8a0440 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0440,0xa63160u,0x8c3accu);
case 0x8a044a:
// guest 0x8a044a size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a044a,0xa63160u);
case 0x8a044f:
// guest 0x8a044f size=5 ops=1 kind=stop
return stop(0x8a044f,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",5992176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a0460([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0460:
// guest 0x8a0460 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0460,0xa63138u,0x8c3abcu);
case 0x8a046a:
// guest 0x8a046a size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a046a,0xa63138u);
case 0x8a046f:
// guest 0x8a046f size=5 ops=1 kind=stop
return stop(0x8a046f,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",5992176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a0480([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0480:
// guest 0x8a0480 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0480,0xa63110u,0x8c3aacu);
case 0x8a048a:
// guest 0x8a048a size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a048a,0xa63110u);
case 0x8a048f:
// guest 0x8a048f size=5 ops=1 kind=stop
return stop(0x8a048f,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",5992176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a04a0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a04a0:
// guest 0x8a04a0 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a04a0,0xa630e8u,0x8c3a9cu);
case 0x8a04aa:
// guest 0x8a04aa size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a04aa,0xa630e8u);
case 0x8a04af:
// guest 0x8a04af size=5 ops=1 kind=stop
return stop(0x8a04af,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",5992176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a04c0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a04c0:
// guest 0x8a04c0 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a04c0,0xa630c0u,0x8c3a8cu);
case 0x8a04ca:
// guest 0x8a04ca size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a04ca,0xa630c0u);
case 0x8a04cf:
// guest 0x8a04cf size=5 ops=1 kind=stop
return stop(0x8a04cf,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",5992176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a04e0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a04e0:
// guest 0x8a04e0 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a04e0,0xa63098u,0x8c3a7cu);
case 0x8a04ea:
// guest 0x8a04ea size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a04ea,0xa63098u);
case 0x8a04ef:
// guest 0x8a04ef size=5 ops=1 kind=stop
return stop(0x8a04ef,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",5992176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a0500([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0500:
// guest 0x8a0500 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0500,0xa63070u,0x8c3a6cu);
case 0x8a050a:
// guest 0x8a050a size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a050a,0xa63070u);
case 0x8a050f:
// guest 0x8a050f size=5 ops=1 kind=stop
return stop(0x8a050f,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",5992176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a0520([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0520:
// guest 0x8a0520 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0520,0xa63048u,0x8c3a5cu);
case 0x8a052a:
// guest 0x8a052a size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a052a,0xa63048u);
case 0x8a052f:
// guest 0x8a052f size=5 ops=1 kind=stop
return stop(0x8a052f,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",5992176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a0540([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0540:
// guest 0x8a0540 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0540,0xa63020u,0x8c3a4cu);
case 0x8a054a:
// guest 0x8a054a size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a054a,0xa63020u);
case 0x8a054f:
// guest 0x8a054f size=5 ops=1 kind=stop
return stop(0x8a054f,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",5992176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a0560([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0560:
// guest 0x8a0560 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0560,0xa62ff8u,0x8c3a3cu);
case 0x8a056a:
// guest 0x8a056a size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a056a,0xa62ff8u);
case 0x8a056f:
// guest 0x8a056f size=5 ops=1 kind=stop
return stop(0x8a056f,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",5992176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a0580([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0580:
// guest 0x8a0580 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0580,0xa62fd0u,0x8c3a2cu);
case 0x8a058a:
// guest 0x8a058a size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a058a,0xa62fd0u);
case 0x8a058f:
// guest 0x8a058f size=5 ops=1 kind=stop
return stop(0x8a058f,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",5992176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a05a0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a05a0:
// guest 0x8a05a0 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a05a0,0xa62fa8u,0x8c3a1cu);
case 0x8a05aa:
// guest 0x8a05aa size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a05aa,0xa62fa8u);
case 0x8a05af:
// guest 0x8a05af size=5 ops=1 kind=stop
return stop(0x8a05af,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",5992176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a05c0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a05c0:
// guest 0x8a05c0 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a05c0,0xa62f80u,0x8c3a0cu);
case 0x8a05ca:
// guest 0x8a05ca size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a05ca,0xa62f80u);
case 0x8a05cf:
// guest 0x8a05cf size=5 ops=1 kind=stop
return stop(0x8a05cf,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",5992176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a05e0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a05e0:
// guest 0x8a05e0 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a05e0,0xa62f58u,0x8c39fcu);
case 0x8a05ea:
// guest 0x8a05ea size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a05ea,0xa62f58u);
case 0x8a05ef:
// guest 0x8a05ef size=5 ops=1 kind=stop
return stop(0x8a05ef,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",5992176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a0600([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0600:
// guest 0x8a0600 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0600,0xa62f30u,0x8c39ecu);
case 0x8a060a:
// guest 0x8a060a size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a060a,0xa62f30u);
case 0x8a060f:
// guest 0x8a060f size=5 ops=1 kind=stop
return stop(0x8a060f,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",5992176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a0620([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0620:
// guest 0x8a0620 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0620,0xa62f08u,0x8c39dcu);
case 0x8a062a:
// guest 0x8a062a size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a062a,0xa62f08u);
case 0x8a062f:
// guest 0x8a062f size=5 ops=1 kind=stop
return stop(0x8a062f,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",5992176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a0640([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0640:
// guest 0x8a0640 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0640,0xa62ee0u,0x8c39ccu);
case 0x8a064a:
// guest 0x8a064a size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a064a,0xa62ee0u);
case 0x8a064f:
// guest 0x8a064f size=5 ops=1 kind=stop
return stop(0x8a064f,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",5992176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a0660([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0660:
// guest 0x8a0660 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0660,0xa62eb8u,0x8c39bcu);
case 0x8a066a:
// guest 0x8a066a size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a066a,0xa62eb8u);
case 0x8a066f:
// guest 0x8a066f size=5 ops=1 kind=stop
return stop(0x8a066f,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",5992176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a0680([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0680:
// guest 0x8a0680 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0680,0xa62e90u,0x8c39acu);
case 0x8a068a:
// guest 0x8a068a size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a068a,0xa62e90u);
case 0x8a068f:
// guest 0x8a068f size=5 ops=1 kind=stop
return stop(0x8a068f,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",5992176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a06a0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a06a0:
// guest 0x8a06a0 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a06a0,0xa62e68u,0x8c399cu);
case 0x8a06aa:
// guest 0x8a06aa size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a06aa,0xa62e68u);
case 0x8a06af:
// guest 0x8a06af size=5 ops=1 kind=stop
return stop(0x8a06af,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",5992176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a06c0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a06c0:
// guest 0x8a06c0 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a06c0,0xa62e40u,0x8c398cu);
case 0x8a06ca:
// guest 0x8a06ca size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a06ca,0xa62e40u);
case 0x8a06cf:
// guest 0x8a06cf size=5 ops=1 kind=stop
return stop(0x8a06cf,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",5992176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a06e0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a06e0:
// guest 0x8a06e0 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a06e0,0xa62e18u,0x8c397cu);
case 0x8a06ea:
// guest 0x8a06ea size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a06ea,0xa62e18u);
case 0x8a06ef:
// guest 0x8a06ef size=5 ops=1 kind=stop
return stop(0x8a06ef,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",5992176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a0700 (entry 0x8a0700)
Transfer fn_008a0700([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0700:
// guest 0x8a0700 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a0700,0xa6323cu);
case 0x8a0705:
// guest 0x8a0705 size=5 ops=1 kind=branch
return branch(0x7b28e0,0x7b28e0,0x8a070a,op_JMP_ebb78690d83c3fec(m,0x8a0705));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a0710 (entry 0x8a0710)
Transfer fn_008a0710([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0710:
// guest 0x8a0710 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a0710,0x4u);
case 0x8a0711:
// guest 0x8a0711 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a0711,0xa63264u);
case 0x8a0716:
// guest 0x8a0716 size=2 ops=2 kind=native
op_MOV_f6b94869d8e0e5b9(m,0x8a0716);
case 0x8a0718:
// guest 0x8a0718 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a0718,0x4u);
case 0x8a0719:
// guest 0x8a0719 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a0719,0x4u);
case 0x8a071a:
// guest 0x8a071a size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x8a071a,0x8u);
case 0x8a071e:
// guest 0x8a071e size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a071e,0x4u);
case 0x8a071f:
// guest 0x8a071f size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a071f,0xa63260u);
case 0x8a0724:
// guest 0x8a0724 size=5 ops=3 kind=call
return call(m,0x8a0710,0x8a0724,0x5bd480,0x8a0729);
case 0x8a0729:
// guest 0x8a0729 size=6 ops=1 kind=native
op_MOV_4b4fc91b977cffc9(m,0x8a0729,0xa63264u);
case 0x8a072f:
// guest 0x8a072f size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a072f,0x4u);
case 0x8a0730:
// guest 0x8a0730 size=5 ops=3 kind=stop
return stop(0x8a0730,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9045813,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a0735:
// guest 0x8a0735 size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x8a0735,0x0u,0xffu,0x1u);
case 0x8a0737:
// guest 0x8a0737 size=5 ops=1 kind=native
op_MOV_89ffe8f6a817ff77(m,0x8a0737,0xa63264u);
case 0x8a073c:
// guest 0x8a073c size=5 ops=1 kind=native
op_MOV_89ffe8f6a817ff77(m,0x8a073c,0xa63268u);
case 0x8a0741:
// guest 0x8a0741 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a0741,0x8u,0x0u,0xffu,0x1u);
case 0x8a0744:
// guest 0x8a0744 size=1 ops=3 kind=ret
return ret(m,0x8a0744,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a0750([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0750:
// guest 0x8a0750 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a0750,0xa63270u);
case 0x8a0755:
// guest 0x8a0755 size=5 ops=1 kind=stop
return stop(0x8a0755,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",6025248,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a0760([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0760:
// guest 0x8a0760 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a0760,0x4u);
case 0x8a0761:
// guest 0x8a0761 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a0761,0xa632b4u);
case 0x8a0766:
// guest 0x8a0766 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x8a0766,0x0u,0xffu,0x1u);
case 0x8a0768:
// guest 0x8a0768 size=2 ops=1 kind=branch
return branch(0x0,0x8a078e,0x8a076a,op_JZ_e0d8aa90cf1c04fd(m,0x8a0768));
case 0x8a076a:
// guest 0x8a076a size=3 ops=2 kind=native
op_MOV_43c719961485927b(m,0x8a076a);
case 0x8a076d:
// guest 0x8a076d size=6 ops=1 kind=native
op_MOV_8f21430372f5355d(m,0x8a076d,0xa632b8u);
case 0x8a0773:
// guest 0x8a0773 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a0773,0x4u);
case 0x8a0774:
// guest 0x8a0774 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x8a0774,0xa632b0u,0x4u);
case 0x8a0779:
// guest 0x8a0779 size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x8a0779,0x4u);
case 0x8a077a:
// guest 0x8a077a size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a077a,0x4u);
case 0x8a077b:
// guest 0x8a077b size=5 ops=3 kind=stop
return stop(0x8a077b,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9045888,4]]],["CALL",null,[["ram",4234368,4]]]]
case 0x8a0780:
// guest 0x8a0780 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a0780,0xa632b4u);
case 0x8a0785:
// guest 0x8a0785 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a0785,0x4u);
case 0x8a0786:
// guest 0x8a0786 size=5 ops=3 kind=stop
return stop(0x8a0786,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9045899,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a078b:
// guest 0x8a078b size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a078b,0x14u,0x0u,0xffu,0x1u);
case 0x8a078e:
// guest 0x8a078e size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a078e,0xa632b4u,0x0u);
case 0x8a0798:
// guest 0x8a0798 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0798,0xa632b8u,0x0u);
case 0x8a07a2:
// guest 0x8a07a2 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a07a2,0xa632bcu,0x0u);
case 0x8a07ac:
// guest 0x8a07ac size=1 ops=4 kind=native
op_POP_14fcfe732448b21f(m,0x8a07ac,0x0u,0x4u);
case 0x8a07ad:
// guest 0x8a07ad size=1 ops=3 kind=ret
return ret(m,0x8a07ad,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a07b0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a07b0:
// guest 0x8a07b0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a07b0,0xa632d0u);
case 0x8a07b5:
// guest 0x8a07b5 size=5 ops=1 kind=stop
return stop(0x8a07b5,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",6050736,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a07c0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a07c0:
// guest 0x8a07c0 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a07c0,0x4u);
case 0x8a07c1:
// guest 0x8a07c1 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a07c1,0xa66448u);
case 0x8a07c6:
// guest 0x8a07c6 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x8a07c6,0x0u,0xffu,0x1u);
case 0x8a07c8:
// guest 0x8a07c8 size=2 ops=1 kind=branch
return branch(0x0,0x8a07ee,0x8a07ca,op_JZ_e0d8aa90cf1c04fd(m,0x8a07c8));
case 0x8a07ca:
// guest 0x8a07ca size=3 ops=2 kind=native
op_MOV_43c719961485927b(m,0x8a07ca);
case 0x8a07cd:
// guest 0x8a07cd size=6 ops=1 kind=native
op_MOV_8f21430372f5355d(m,0x8a07cd,0xa6644cu);
case 0x8a07d3:
// guest 0x8a07d3 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a07d3,0x4u);
case 0x8a07d4:
// guest 0x8a07d4 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x8a07d4,0xa66444u,0x4u);
case 0x8a07d9:
// guest 0x8a07d9 size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x8a07d9,0x4u);
case 0x8a07da:
// guest 0x8a07da size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a07da,0x4u);
case 0x8a07db:
// guest 0x8a07db size=5 ops=3 kind=stop
return stop(0x8a07db,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9045984,4]]],["CALL",null,[["ram",4234368,4]]]]
case 0x8a07e0:
// guest 0x8a07e0 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a07e0,0xa66448u);
case 0x8a07e5:
// guest 0x8a07e5 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a07e5,0x4u);
case 0x8a07e6:
// guest 0x8a07e6 size=5 ops=3 kind=stop
return stop(0x8a07e6,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9045995,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a07eb:
// guest 0x8a07eb size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a07eb,0x14u,0x0u,0xffu,0x1u);
case 0x8a07ee:
// guest 0x8a07ee size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a07ee,0xa66448u,0x0u);
case 0x8a07f8:
// guest 0x8a07f8 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a07f8,0xa6644cu,0x0u);
case 0x8a0802:
// guest 0x8a0802 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0802,0xa66450u,0x0u);
case 0x8a080c:
// guest 0x8a080c size=1 ops=4 kind=native
op_POP_14fcfe732448b21f(m,0x8a080c,0x0u,0x4u);
case 0x8a080d:
// guest 0x8a080d size=1 ops=3 kind=ret
return ret(m,0x8a080d,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a0810([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0810:
// guest 0x8a0810 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a0810,0x4u);
case 0x8a0811:
// guest 0x8a0811 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a0811,0xa66430u);
case 0x8a0816:
// guest 0x8a0816 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x8a0816,0x0u,0xffu,0x1u);
case 0x8a0818:
// guest 0x8a0818 size=2 ops=1 kind=branch
return branch(0x0,0x8a083e,0x8a081a,op_JZ_e0d8aa90cf1c04fd(m,0x8a0818));
case 0x8a081a:
// guest 0x8a081a size=3 ops=2 kind=native
op_MOV_43c719961485927b(m,0x8a081a);
case 0x8a081d:
// guest 0x8a081d size=6 ops=1 kind=native
op_MOV_8f21430372f5355d(m,0x8a081d,0xa66434u);
case 0x8a0823:
// guest 0x8a0823 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a0823,0x4u);
case 0x8a0824:
// guest 0x8a0824 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x8a0824,0xa6642cu,0x4u);
case 0x8a0829:
// guest 0x8a0829 size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x8a0829,0x4u);
case 0x8a082a:
// guest 0x8a082a size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a082a,0x4u);
case 0x8a082b:
// guest 0x8a082b size=5 ops=3 kind=stop
return stop(0x8a082b,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9046064,4]]],["CALL",null,[["ram",4234368,4]]]]
case 0x8a0830:
// guest 0x8a0830 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a0830,0xa66430u);
case 0x8a0835:
// guest 0x8a0835 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a0835,0x4u);
case 0x8a0836:
// guest 0x8a0836 size=5 ops=3 kind=stop
return stop(0x8a0836,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9046075,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a083b:
// guest 0x8a083b size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a083b,0x14u,0x0u,0xffu,0x1u);
case 0x8a083e:
// guest 0x8a083e size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a083e,0xa66430u,0x0u);
case 0x8a0848:
// guest 0x8a0848 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0848,0xa66434u,0x0u);
case 0x8a0852:
// guest 0x8a0852 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0852,0xa66438u,0x0u);
case 0x8a085c:
// guest 0x8a085c size=1 ops=4 kind=native
op_POP_14fcfe732448b21f(m,0x8a085c,0x0u,0x4u);
case 0x8a085d:
// guest 0x8a085d size=1 ops=3 kind=ret
return ret(m,0x8a085d,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a0860([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0860:
// guest 0x8a0860 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a0860,0x4u);
case 0x8a0861:
// guest 0x8a0861 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a0861,0xa66418u);
case 0x8a0866:
// guest 0x8a0866 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x8a0866,0x0u,0xffu,0x1u);
case 0x8a0868:
// guest 0x8a0868 size=2 ops=1 kind=branch
return branch(0x0,0x8a088e,0x8a086a,op_JZ_e0d8aa90cf1c04fd(m,0x8a0868));
case 0x8a086a:
// guest 0x8a086a size=3 ops=2 kind=native
op_MOV_43c719961485927b(m,0x8a086a);
case 0x8a086d:
// guest 0x8a086d size=6 ops=1 kind=native
op_MOV_8f21430372f5355d(m,0x8a086d,0xa6641cu);
case 0x8a0873:
// guest 0x8a0873 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a0873,0x4u);
case 0x8a0874:
// guest 0x8a0874 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x8a0874,0xa66414u,0x4u);
case 0x8a0879:
// guest 0x8a0879 size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x8a0879,0x4u);
case 0x8a087a:
// guest 0x8a087a size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a087a,0x4u);
case 0x8a087b:
// guest 0x8a087b size=5 ops=3 kind=stop
return stop(0x8a087b,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9046144,4]]],["CALL",null,[["ram",4234368,4]]]]
case 0x8a0880:
// guest 0x8a0880 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a0880,0xa66418u);
case 0x8a0885:
// guest 0x8a0885 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a0885,0x4u);
case 0x8a0886:
// guest 0x8a0886 size=5 ops=3 kind=stop
return stop(0x8a0886,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9046155,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a088b:
// guest 0x8a088b size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a088b,0x14u,0x0u,0xffu,0x1u);
case 0x8a088e:
// guest 0x8a088e size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a088e,0xa66418u,0x0u);
case 0x8a0898:
// guest 0x8a0898 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0898,0xa6641cu,0x0u);
case 0x8a08a2:
// guest 0x8a08a2 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a08a2,0xa66420u,0x0u);
case 0x8a08ac:
// guest 0x8a08ac size=1 ops=4 kind=native
op_POP_14fcfe732448b21f(m,0x8a08ac,0x0u,0x4u);
case 0x8a08ad:
// guest 0x8a08ad size=1 ops=3 kind=ret
return ret(m,0x8a08ad,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a08b0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a08b0:
// guest 0x8a08b0 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a08b0,0x4u);
case 0x8a08b1:
// guest 0x8a08b1 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a08b1,0xa66400u);
case 0x8a08b6:
// guest 0x8a08b6 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x8a08b6,0x0u,0xffu,0x1u);
case 0x8a08b8:
// guest 0x8a08b8 size=2 ops=1 kind=branch
return branch(0x0,0x8a08de,0x8a08ba,op_JZ_e0d8aa90cf1c04fd(m,0x8a08b8));
case 0x8a08ba:
// guest 0x8a08ba size=3 ops=2 kind=native
op_MOV_43c719961485927b(m,0x8a08ba);
case 0x8a08bd:
// guest 0x8a08bd size=6 ops=1 kind=native
op_MOV_8f21430372f5355d(m,0x8a08bd,0xa66404u);
case 0x8a08c3:
// guest 0x8a08c3 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a08c3,0x4u);
case 0x8a08c4:
// guest 0x8a08c4 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x8a08c4,0xa663fcu,0x4u);
case 0x8a08c9:
// guest 0x8a08c9 size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x8a08c9,0x4u);
case 0x8a08ca:
// guest 0x8a08ca size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a08ca,0x4u);
case 0x8a08cb:
// guest 0x8a08cb size=5 ops=3 kind=stop
return stop(0x8a08cb,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9046224,4]]],["CALL",null,[["ram",4234368,4]]]]
case 0x8a08d0:
// guest 0x8a08d0 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a08d0,0xa66400u);
case 0x8a08d5:
// guest 0x8a08d5 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a08d5,0x4u);
case 0x8a08d6:
// guest 0x8a08d6 size=5 ops=3 kind=stop
return stop(0x8a08d6,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9046235,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a08db:
// guest 0x8a08db size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a08db,0x14u,0x0u,0xffu,0x1u);
case 0x8a08de:
// guest 0x8a08de size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a08de,0xa66400u,0x0u);
case 0x8a08e8:
// guest 0x8a08e8 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a08e8,0xa66404u,0x0u);
case 0x8a08f2:
// guest 0x8a08f2 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a08f2,0xa66408u,0x0u);
case 0x8a08fc:
// guest 0x8a08fc size=1 ops=4 kind=native
op_POP_14fcfe732448b21f(m,0x8a08fc,0x0u,0x4u);
case 0x8a08fd:
// guest 0x8a08fd size=1 ops=3 kind=ret
return ret(m,0x8a08fd,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a0900([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0900:
// guest 0x8a0900 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a0900,0x4u);
case 0x8a0901:
// guest 0x8a0901 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a0901,0xa663e8u);
case 0x8a0906:
// guest 0x8a0906 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x8a0906,0x0u,0xffu,0x1u);
case 0x8a0908:
// guest 0x8a0908 size=2 ops=1 kind=branch
return branch(0x0,0x8a092e,0x8a090a,op_JZ_e0d8aa90cf1c04fd(m,0x8a0908));
case 0x8a090a:
// guest 0x8a090a size=3 ops=2 kind=native
op_MOV_43c719961485927b(m,0x8a090a);
case 0x8a090d:
// guest 0x8a090d size=6 ops=1 kind=native
op_MOV_8f21430372f5355d(m,0x8a090d,0xa663ecu);
case 0x8a0913:
// guest 0x8a0913 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a0913,0x4u);
case 0x8a0914:
// guest 0x8a0914 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x8a0914,0xa663e4u,0x4u);
case 0x8a0919:
// guest 0x8a0919 size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x8a0919,0x4u);
case 0x8a091a:
// guest 0x8a091a size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a091a,0x4u);
case 0x8a091b:
// guest 0x8a091b size=5 ops=3 kind=stop
return stop(0x8a091b,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9046304,4]]],["CALL",null,[["ram",4234368,4]]]]
case 0x8a0920:
// guest 0x8a0920 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a0920,0xa663e8u);
case 0x8a0925:
// guest 0x8a0925 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a0925,0x4u);
case 0x8a0926:
// guest 0x8a0926 size=5 ops=3 kind=stop
return stop(0x8a0926,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9046315,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a092b:
// guest 0x8a092b size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a092b,0x14u,0x0u,0xffu,0x1u);
case 0x8a092e:
// guest 0x8a092e size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a092e,0xa663e8u,0x0u);
case 0x8a0938:
// guest 0x8a0938 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0938,0xa663ecu,0x0u);
case 0x8a0942:
// guest 0x8a0942 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0942,0xa663f0u,0x0u);
case 0x8a094c:
// guest 0x8a094c size=1 ops=4 kind=native
op_POP_14fcfe732448b21f(m,0x8a094c,0x0u,0x4u);
case 0x8a094d:
// guest 0x8a094d size=1 ops=3 kind=ret
return ret(m,0x8a094d,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a0950([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0950:
// guest 0x8a0950 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a0950,0x4u);
case 0x8a0951:
// guest 0x8a0951 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a0951,0xa663d0u);
case 0x8a0956:
// guest 0x8a0956 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x8a0956,0x0u,0xffu,0x1u);
case 0x8a0958:
// guest 0x8a0958 size=2 ops=1 kind=branch
return branch(0x0,0x8a097e,0x8a095a,op_JZ_e0d8aa90cf1c04fd(m,0x8a0958));
case 0x8a095a:
// guest 0x8a095a size=3 ops=2 kind=native
op_MOV_43c719961485927b(m,0x8a095a);
case 0x8a095d:
// guest 0x8a095d size=6 ops=1 kind=native
op_MOV_8f21430372f5355d(m,0x8a095d,0xa663d4u);
case 0x8a0963:
// guest 0x8a0963 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a0963,0x4u);
case 0x8a0964:
// guest 0x8a0964 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x8a0964,0xa663ccu,0x4u);
case 0x8a0969:
// guest 0x8a0969 size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x8a0969,0x4u);
case 0x8a096a:
// guest 0x8a096a size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a096a,0x4u);
case 0x8a096b:
// guest 0x8a096b size=5 ops=3 kind=stop
return stop(0x8a096b,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9046384,4]]],["CALL",null,[["ram",4234368,4]]]]
case 0x8a0970:
// guest 0x8a0970 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a0970,0xa663d0u);
case 0x8a0975:
// guest 0x8a0975 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a0975,0x4u);
case 0x8a0976:
// guest 0x8a0976 size=5 ops=3 kind=stop
return stop(0x8a0976,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9046395,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a097b:
// guest 0x8a097b size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a097b,0x14u,0x0u,0xffu,0x1u);
case 0x8a097e:
// guest 0x8a097e size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a097e,0xa663d0u,0x0u);
case 0x8a0988:
// guest 0x8a0988 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0988,0xa663d4u,0x0u);
case 0x8a0992:
// guest 0x8a0992 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0992,0xa663d8u,0x0u);
case 0x8a099c:
// guest 0x8a099c size=1 ops=4 kind=native
op_POP_14fcfe732448b21f(m,0x8a099c,0x0u,0x4u);
case 0x8a099d:
// guest 0x8a099d size=1 ops=3 kind=ret
return ret(m,0x8a099d,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a09a0 (entry 0x8a09a0)
Transfer fn_008a09a0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a09a0:
// guest 0x8a09a0 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a09a0,0xa66468u);
case 0x8a09a5:
// guest 0x8a09a5 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a09a5,0x4u);
case 0x8a09a6:
// guest 0x8a09a6 size=6 ops=4 kind=stop
return stop(0x8a09a6,"CALL","import:KERNEL32.dll!CloseHandle"); // [["COPY",["unique",388864,4],[["ram",9060600,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9046444,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x8a09ac:
// guest 0x8a09ac size=1 ops=3 kind=ret
return ret(m,0x8a09ac,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a09b0 (entry 0x8a09b0)
Transfer fn_008a09b0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a09b0:
// guest 0x8a09b0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a09b0,0xa66470u);
case 0x8a09b5:
// guest 0x8a09b5 size=5 ops=1 kind=branch
return branch(0x5cab80,0x5cab80,0x8a09ba,op_JMP_ebb78690d83c3fec(m,0x8a09b5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a09c0 (entry 0x8a09c0)
Transfer fn_008a09c0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a09c0:
// guest 0x8a09c0 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a09c0,0xa66498u);
case 0x8a09c5:
// guest 0x8a09c5 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x8a09c5,0x0u,0xffu,0x1u);
case 0x8a09c7:
// guest 0x8a09c7 size=2 ops=1 kind=branch
return branch(0x8a09c0,0x8a09d2,0x8a09c9,op_JZ_e0d8aa90cf1c04fd(m,0x8a09c7));
case 0x8a09c9:
// guest 0x8a09c9 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a09c9,0x4u);
case 0x8a09ca:
// guest 0x8a09ca size=5 ops=3 kind=stop
return stop(0x8a09ca,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9046479,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a09cf:
// guest 0x8a09cf size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a09cf,0x4u,0x0u,0xffu,0x1u);
case 0x8a09d2:
// guest 0x8a09d2 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a09d2,0xa66498u,0x0u);
case 0x8a09dc:
// guest 0x8a09dc size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a09dc,0xa6649cu,0x0u);
case 0x8a09e6:
// guest 0x8a09e6 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a09e6,0xa664a0u,0x0u);
case 0x8a09f0:
// guest 0x8a09f0 size=1 ops=3 kind=ret
return ret(m,0x8a09f0,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a0a00 (entry 0x8a0a00)
Transfer fn_008a0a00([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0a00:
// guest 0x8a0a00 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a0a00,0xa664a8u);
case 0x8a0a05:
// guest 0x8a0a05 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x8a0a05,0x0u,0xffu,0x1u);
case 0x8a0a07:
// guest 0x8a0a07 size=2 ops=1 kind=branch
return branch(0x8a0a00,0x8a0a12,0x8a0a09,op_JZ_e0d8aa90cf1c04fd(m,0x8a0a07));
case 0x8a0a09:
// guest 0x8a0a09 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a0a09,0x4u);
case 0x8a0a0a:
// guest 0x8a0a0a size=5 ops=3 kind=stop
return stop(0x8a0a0a,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9046543,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a0a0f:
// guest 0x8a0a0f size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a0a0f,0x4u,0x0u,0xffu,0x1u);
case 0x8a0a12:
// guest 0x8a0a12 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0a12,0xa664a8u,0x0u);
case 0x8a0a1c:
// guest 0x8a0a1c size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0a1c,0xa664acu,0x0u);
case 0x8a0a26:
// guest 0x8a0a26 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0a26,0xa664b0u,0x0u);
case 0x8a0a30:
// guest 0x8a0a30 size=1 ops=3 kind=ret
return ret(m,0x8a0a30,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a0a40([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0a40:
// guest 0x8a0a40 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a0a40,0xa66500u);
case 0x8a0a45:
// guest 0x8a0a45 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x8a0a45,0x0u,0xffu,0x1u);
case 0x8a0a47:
// guest 0x8a0a47 size=2 ops=1 kind=branch
return branch(0x0,0x8a0a52,0x8a0a49,op_JZ_e0d8aa90cf1c04fd(m,0x8a0a47));
case 0x8a0a49:
// guest 0x8a0a49 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a0a49,0x4u);
case 0x8a0a4a:
// guest 0x8a0a4a size=5 ops=3 kind=stop
return stop(0x8a0a4a,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9046607,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a0a4f:
// guest 0x8a0a4f size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a0a4f,0x4u,0x0u,0xffu,0x1u);
case 0x8a0a52:
// guest 0x8a0a52 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0a52,0xa66500u,0x0u);
case 0x8a0a5c:
// guest 0x8a0a5c size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0a5c,0xa66504u,0x0u);
case 0x8a0a66:
// guest 0x8a0a66 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0a66,0xa66508u,0x0u);
case 0x8a0a70:
// guest 0x8a0a70 size=1 ops=3 kind=ret
return ret(m,0x8a0a70,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a0a80 (entry 0x8a0a80)
Transfer fn_008a0a80([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0a80:
// guest 0x8a0a80 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a0a80,0xa664b8u);
case 0x8a0a85:
// guest 0x8a0a85 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x8a0a85,0x0u,0xffu,0x1u);
case 0x8a0a87:
// guest 0x8a0a87 size=2 ops=1 kind=branch
return branch(0x8a0a80,0x8a0a92,0x8a0a89,op_JZ_e0d8aa90cf1c04fd(m,0x8a0a87));
case 0x8a0a89:
// guest 0x8a0a89 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a0a89,0x4u);
case 0x8a0a8a:
// guest 0x8a0a8a size=5 ops=3 kind=stop
return stop(0x8a0a8a,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9046671,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a0a8f:
// guest 0x8a0a8f size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a0a8f,0x4u,0x0u,0xffu,0x1u);
case 0x8a0a92:
// guest 0x8a0a92 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0a92,0xa664b8u,0x0u);
case 0x8a0a9c:
// guest 0x8a0a9c size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0a9c,0xa664bcu,0x0u);
case 0x8a0aa6:
// guest 0x8a0aa6 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0aa6,0xa664c0u,0x0u);
case 0x8a0ab0:
// guest 0x8a0ab0 size=1 ops=3 kind=ret
return ret(m,0x8a0ab0,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a0ac0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0ac0:
// guest 0x8a0ac0 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a0ac0,0xa664ecu);
case 0x8a0ac5:
// guest 0x8a0ac5 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x8a0ac5,0x0u,0xffu,0x1u);
case 0x8a0ac7:
// guest 0x8a0ac7 size=2 ops=1 kind=branch
return branch(0x0,0x8a0ad2,0x8a0ac9,op_JZ_e0d8aa90cf1c04fd(m,0x8a0ac7));
case 0x8a0ac9:
// guest 0x8a0ac9 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a0ac9,0x4u);
case 0x8a0aca:
// guest 0x8a0aca size=5 ops=3 kind=stop
return stop(0x8a0aca,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9046735,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a0acf:
// guest 0x8a0acf size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a0acf,0x4u,0x0u,0xffu,0x1u);
case 0x8a0ad2:
// guest 0x8a0ad2 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0ad2,0xa664ecu,0x0u);
case 0x8a0adc:
// guest 0x8a0adc size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0adc,0xa664f0u,0x0u);
case 0x8a0ae6:
// guest 0x8a0ae6 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0ae6,0xa664f4u,0x0u);
case 0x8a0af0:
// guest 0x8a0af0 size=1 ops=3 kind=ret
return ret(m,0x8a0af0,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a0b00 (entry 0x8a0b00)
Transfer fn_008a0b00([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0b00:
// guest 0x8a0b00 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a0b00,0x4u);
case 0x8a0b01:
// guest 0x8a0b01 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a0b01,0xa6648cu);
case 0x8a0b06:
// guest 0x8a0b06 size=2 ops=2 kind=native
op_MOV_f6b94869d8e0e5b9(m,0x8a0b06);
case 0x8a0b08:
// guest 0x8a0b08 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a0b08,0x4u);
case 0x8a0b09:
// guest 0x8a0b09 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a0b09,0x4u);
case 0x8a0b0a:
// guest 0x8a0b0a size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x8a0b0a,0x8u);
case 0x8a0b0e:
// guest 0x8a0b0e size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a0b0e,0x4u);
case 0x8a0b0f:
// guest 0x8a0b0f size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a0b0f,0xa66488u);
case 0x8a0b14:
// guest 0x8a0b14 size=5 ops=3 kind=call
return call(m,0x8a0b00,0x8a0b14,0x5d0b70,0x8a0b19);
case 0x8a0b19:
// guest 0x8a0b19 size=6 ops=1 kind=native
op_MOV_4b4fc91b977cffc9(m,0x8a0b19,0xa6648cu);
case 0x8a0b1f:
// guest 0x8a0b1f size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a0b1f,0x4u);
case 0x8a0b20:
// guest 0x8a0b20 size=5 ops=3 kind=stop
return stop(0x8a0b20,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9046821,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a0b25:
// guest 0x8a0b25 size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x8a0b25,0x0u,0xffu,0x1u);
case 0x8a0b27:
// guest 0x8a0b27 size=5 ops=1 kind=native
op_MOV_89ffe8f6a817ff77(m,0x8a0b27,0xa6648cu);
case 0x8a0b2c:
// guest 0x8a0b2c size=5 ops=1 kind=native
op_MOV_89ffe8f6a817ff77(m,0x8a0b2c,0xa66490u);
case 0x8a0b31:
// guest 0x8a0b31 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a0b31,0x8u,0x0u,0xffu,0x1u);
case 0x8a0b34:
// guest 0x8a0b34 size=1 ops=3 kind=ret
return ret(m,0x8a0b34,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a0b40 (entry 0x8a0b40)
Transfer fn_008a0b40([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0b40:
// guest 0x8a0b40 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a0b40,0x4u);
case 0x8a0b41:
// guest 0x8a0b41 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a0b41,0xa664ccu);
case 0x8a0b46:
// guest 0x8a0b46 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x8a0b46,0x0u,0xffu,0x1u);
case 0x8a0b48:
// guest 0x8a0b48 size=2 ops=1 kind=branch
return branch(0x8a0b40,0x8a0b6e,0x8a0b4a,op_JZ_e0d8aa90cf1c04fd(m,0x8a0b48));
case 0x8a0b4a:
// guest 0x8a0b4a size=3 ops=2 kind=native
op_MOV_43c719961485927b(m,0x8a0b4a);
case 0x8a0b4d:
// guest 0x8a0b4d size=6 ops=1 kind=native
op_MOV_8f21430372f5355d(m,0x8a0b4d,0xa664d0u);
case 0x8a0b53:
// guest 0x8a0b53 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a0b53,0x4u);
case 0x8a0b54:
// guest 0x8a0b54 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x8a0b54,0xa664c8u,0x4u);
case 0x8a0b59:
// guest 0x8a0b59 size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x8a0b59,0x4u);
case 0x8a0b5a:
// guest 0x8a0b5a size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a0b5a,0x4u);
case 0x8a0b5b:
// guest 0x8a0b5b size=5 ops=3 kind=call
return call(m,0x8a0b40,0x8a0b5b,0x5d1c80,0x8a0b60);
case 0x8a0b60:
// guest 0x8a0b60 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a0b60,0xa664ccu);
case 0x8a0b65:
// guest 0x8a0b65 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a0b65,0x4u);
case 0x8a0b66:
// guest 0x8a0b66 size=5 ops=3 kind=stop
return stop(0x8a0b66,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9046891,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a0b6b:
// guest 0x8a0b6b size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a0b6b,0x14u,0x0u,0xffu,0x1u);
case 0x8a0b6e:
// guest 0x8a0b6e size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0b6e,0xa664ccu,0x0u);
case 0x8a0b78:
// guest 0x8a0b78 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0b78,0xa664d0u,0x0u);
case 0x8a0b82:
// guest 0x8a0b82 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0b82,0xa664d4u,0x0u);
case 0x8a0b8c:
// guest 0x8a0b8c size=1 ops=4 kind=native
op_POP_14fcfe732448b21f(m,0x8a0b8c,0x0u,0x4u);
case 0x8a0b8d:
// guest 0x8a0b8d size=1 ops=3 kind=ret
return ret(m,0x8a0b8d,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a0b90 (entry 0x8a0b90)
Transfer fn_008a0b90([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0b90:
// guest 0x8a0b90 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a0b90,0xa66518u);
case 0x8a0b95:
// guest 0x8a0b95 size=5 ops=1 kind=branch
return branch(0x7b28e0,0x7b28e0,0x8a0b9a,op_JMP_ebb78690d83c3fec(m,0x8a0b95));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a0ba0 (entry 0x8a0ba0)
Transfer fn_008a0ba0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0ba0:
// guest 0x8a0ba0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a0ba0,0xa6653cu);
case 0x8a0ba5:
// guest 0x8a0ba5 size=5 ops=1 kind=branch
return branch(0x7b28e0,0x7b28e0,0x8a0baa,op_JMP_ebb78690d83c3fec(m,0x8a0ba5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a0bb0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0bb0:
// guest 0x8a0bb0 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a0bb0,0xa66574u);
case 0x8a0bb5:
// guest 0x8a0bb5 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x8a0bb5,0x4u);
case 0x8a0bb6:
// guest 0x8a0bb6 size=2 ops=9 kind=native
op_XOR_bad1329b5002a278(m,0x8a0bb6,0x0u,0xffu,0x1u);
case 0x8a0bb8:
// guest 0x8a0bb8 size=2 ops=10 kind=native
op_CMP_4ca3d05958c36914(m,0x8a0bb8,0x0u,0xffu,0x1u);
case 0x8a0bba:
// guest 0x8a0bba size=2 ops=1 kind=branch
return branch(0x0,0x8a0bc5,0x8a0bbc,op_JZ_e0d8aa90cf1c04fd(m,0x8a0bba));
case 0x8a0bbc:
// guest 0x8a0bbc size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a0bbc,0x4u);
case 0x8a0bbd:
// guest 0x8a0bbd size=5 ops=3 kind=stop
return stop(0x8a0bbd,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9046978,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a0bc2:
// guest 0x8a0bc2 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a0bc2,0x4u,0x0u,0xffu,0x1u);
case 0x8a0bc5:
// guest 0x8a0bc5 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a0bc5,0xa66564u);
case 0x8a0bca:
// guest 0x8a0bca size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a0bca,0xa66574u);
case 0x8a0bd0:
// guest 0x8a0bd0 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a0bd0,0xa66578u);
case 0x8a0bd6:
// guest 0x8a0bd6 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a0bd6,0xa6657cu);
case 0x8a0bdc:
// guest 0x8a0bdc size=5 ops=3 kind=stop
return stop(0x8a0bdc,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9047009,4]]],["CALL",null,[["ram",8246352,4]]]]
case 0x8a0be1:
// guest 0x8a0be1 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a0be1,0xa66568u);
case 0x8a0be6:
// guest 0x8a0be6 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a0be6,0x4u);
case 0x8a0be7:
// guest 0x8a0be7 size=5 ops=3 kind=stop
return stop(0x8a0be7,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9047020,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a0bec:
// guest 0x8a0bec size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a0bec,0x4u,0x0u,0xffu,0x1u);
case 0x8a0bef:
// guest 0x8a0bef size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a0bef,0xa66568u);
case 0x8a0bf5:
// guest 0x8a0bf5 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x8a0bf5,0x0u,0x4u);
case 0x8a0bf6:
// guest 0x8a0bf6 size=1 ops=3 kind=ret
return ret(m,0x8a0bf6,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a0c00 (entry 0x8a0c00)
Transfer fn_008a0c00([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0c00:
// guest 0x8a0c00 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a0c00,0xa665bcu);
case 0x8a0c05:
// guest 0x8a0c05 size=6 ops=1 kind=stop
return stop(0x8a0c05,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a0c10 (entry 0x8a0c10)
Transfer fn_008a0c10([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0c10:
// guest 0x8a0c10 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a0c10,0x4u);
case 0x8a0c11:
// guest 0x8a0c11 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a0c11,0xa66594u);
case 0x8a0c16:
// guest 0x8a0c16 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x8a0c16,0x0u,0xffu,0x1u);
case 0x8a0c18:
// guest 0x8a0c18 size=2 ops=1 kind=branch
return branch(0x8a0c10,0x8a0c3e,0x8a0c1a,op_JZ_e0d8aa90cf1c04fd(m,0x8a0c18));
case 0x8a0c1a:
// guest 0x8a0c1a size=3 ops=2 kind=native
op_MOV_43c719961485927b(m,0x8a0c1a);
case 0x8a0c1d:
// guest 0x8a0c1d size=6 ops=1 kind=native
op_MOV_8f21430372f5355d(m,0x8a0c1d,0xa66598u);
case 0x8a0c23:
// guest 0x8a0c23 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a0c23,0x4u);
case 0x8a0c24:
// guest 0x8a0c24 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x8a0c24,0xa66590u,0x4u);
case 0x8a0c29:
// guest 0x8a0c29 size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x8a0c29,0x4u);
case 0x8a0c2a:
// guest 0x8a0c2a size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a0c2a,0x4u);
case 0x8a0c2b:
// guest 0x8a0c2b size=5 ops=3 kind=call
return call(m,0x8a0c10,0x8a0c2b,0x5cbee0,0x8a0c30);
case 0x8a0c30:
// guest 0x8a0c30 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a0c30,0xa66594u);
case 0x8a0c35:
// guest 0x8a0c35 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a0c35,0x4u);
case 0x8a0c36:
// guest 0x8a0c36 size=5 ops=3 kind=stop
return stop(0x8a0c36,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9047099,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a0c3b:
// guest 0x8a0c3b size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a0c3b,0x14u,0x0u,0xffu,0x1u);
case 0x8a0c3e:
// guest 0x8a0c3e size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0c3e,0xa66594u,0x0u);
case 0x8a0c48:
// guest 0x8a0c48 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0c48,0xa66598u,0x0u);
case 0x8a0c52:
// guest 0x8a0c52 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0c52,0xa6659cu,0x0u);
case 0x8a0c5c:
// guest 0x8a0c5c size=1 ops=4 kind=native
op_POP_14fcfe732448b21f(m,0x8a0c5c,0x0u,0x4u);
case 0x8a0c5d:
// guest 0x8a0c5d size=1 ops=3 kind=ret
return ret(m,0x8a0c5d,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a0c60 (entry 0x8a0c60)
Transfer fn_008a0c60([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0c60:
// guest 0x8a0c60 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a0c60,0x4u);
case 0x8a0c61:
// guest 0x8a0c61 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a0c61,0xa665a4u);
case 0x8a0c66:
// guest 0x8a0c66 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x8a0c66,0x0u,0xffu,0x1u);
case 0x8a0c68:
// guest 0x8a0c68 size=2 ops=1 kind=branch
return branch(0x8a0c60,0x8a0c8e,0x8a0c6a,op_JZ_e0d8aa90cf1c04fd(m,0x8a0c68));
case 0x8a0c6a:
// guest 0x8a0c6a size=3 ops=2 kind=native
op_MOV_43c719961485927b(m,0x8a0c6a);
case 0x8a0c6d:
// guest 0x8a0c6d size=6 ops=1 kind=native
op_MOV_8f21430372f5355d(m,0x8a0c6d,0xa665a8u);
case 0x8a0c73:
// guest 0x8a0c73 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a0c73,0x4u);
case 0x8a0c74:
// guest 0x8a0c74 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x8a0c74,0xa665a0u,0x4u);
case 0x8a0c79:
// guest 0x8a0c79 size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x8a0c79,0x4u);
case 0x8a0c7a:
// guest 0x8a0c7a size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a0c7a,0x4u);
case 0x8a0c7b:
// guest 0x8a0c7b size=5 ops=3 kind=call
return call(m,0x8a0c60,0x8a0c7b,0x409c80,0x8a0c80);
case 0x8a0c80:
// guest 0x8a0c80 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a0c80,0xa665a4u);
case 0x8a0c85:
// guest 0x8a0c85 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a0c85,0x4u);
case 0x8a0c86:
// guest 0x8a0c86 size=5 ops=3 kind=stop
return stop(0x8a0c86,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9047179,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a0c8b:
// guest 0x8a0c8b size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a0c8b,0x14u,0x0u,0xffu,0x1u);
case 0x8a0c8e:
// guest 0x8a0c8e size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0c8e,0xa665a4u,0x0u);
case 0x8a0c98:
// guest 0x8a0c98 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0c98,0xa665a8u,0x0u);
case 0x8a0ca2:
// guest 0x8a0ca2 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0ca2,0xa665acu,0x0u);
case 0x8a0cac:
// guest 0x8a0cac size=1 ops=4 kind=native
op_POP_14fcfe732448b21f(m,0x8a0cac,0x0u,0x4u);
case 0x8a0cad:
// guest 0x8a0cad size=1 ops=3 kind=ret
return ret(m,0x8a0cad,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a0cb0 (entry 0x8a0cb0)
Transfer fn_008a0cb0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0cb0:
// guest 0x8a0cb0 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a0cb0,0x4u);
case 0x8a0cb1:
// guest 0x8a0cb1 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a0cb1,0xa665b4u);
case 0x8a0cb6:
// guest 0x8a0cb6 size=2 ops=2 kind=native
op_MOV_f6b94869d8e0e5b9(m,0x8a0cb6);
case 0x8a0cb8:
// guest 0x8a0cb8 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a0cb8,0x4u);
case 0x8a0cb9:
// guest 0x8a0cb9 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a0cb9,0x4u);
case 0x8a0cba:
// guest 0x8a0cba size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x8a0cba,0x8u);
case 0x8a0cbe:
// guest 0x8a0cbe size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a0cbe,0x4u);
case 0x8a0cbf:
// guest 0x8a0cbf size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a0cbf,0xa665b0u);
case 0x8a0cc4:
// guest 0x8a0cc4 size=5 ops=3 kind=call
return call(m,0x8a0cb0,0x8a0cc4,0x41de60,0x8a0cc9);
case 0x8a0cc9:
// guest 0x8a0cc9 size=6 ops=1 kind=native
op_MOV_4b4fc91b977cffc9(m,0x8a0cc9,0xa665b4u);
case 0x8a0ccf:
// guest 0x8a0ccf size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a0ccf,0x4u);
case 0x8a0cd0:
// guest 0x8a0cd0 size=5 ops=3 kind=stop
return stop(0x8a0cd0,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9047253,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a0cd5:
// guest 0x8a0cd5 size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x8a0cd5,0x0u,0xffu,0x1u);
case 0x8a0cd7:
// guest 0x8a0cd7 size=5 ops=1 kind=native
op_MOV_89ffe8f6a817ff77(m,0x8a0cd7,0xa665b4u);
case 0x8a0cdc:
// guest 0x8a0cdc size=5 ops=1 kind=native
op_MOV_89ffe8f6a817ff77(m,0x8a0cdc,0xa665b8u);
case 0x8a0ce1:
// guest 0x8a0ce1 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a0ce1,0x8u,0x0u,0xffu,0x1u);
case 0x8a0ce4:
// guest 0x8a0ce4 size=1 ops=3 kind=ret
return ret(m,0x8a0ce4,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a0cf0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0cf0:
// guest 0x8a0cf0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a0cf0,0xa66770u);
case 0x8a0cf5:
// guest 0x8a0cf5 size=6 ops=1 kind=stop
return stop(0x8a0cf5,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a0d00([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0d00:
// guest 0x8a0d00 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a0d00,0xa66900u);
case 0x8a0d05:
// guest 0x8a0d05 size=6 ops=1 kind=stop
return stop(0x8a0d05,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a0d10([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0d10:
// guest 0x8a0d10 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a0d10,0xa66820u);
case 0x8a0d15:
// guest 0x8a0d15 size=6 ops=1 kind=stop
return stop(0x8a0d15,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a0d20 (entry 0x8a0d20)
Transfer fn_008a0d20([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0d20:
// guest 0x8a0d20 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a0d20,0xa66638u);
case 0x8a0d25:
// guest 0x8a0d25 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a0d25,0x4u);
case 0x8a0d26:
// guest 0x8a0d26 size=6 ops=4 kind=stop
return stop(0x8a0d26,"CALL","import:KERNEL32.dll!CloseHandle"); // [["COPY",["unique",388864,4],[["ram",9060600,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9047340,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x8a0d2c:
// guest 0x8a0d2c size=1 ops=3 kind=ret
return ret(m,0x8a0d2c,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a0d30([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0d30:
// guest 0x8a0d30 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a0d30,0xa66658u);
case 0x8a0d35:
// guest 0x8a0d35 size=6 ops=1 kind=stop
return stop(0x8a0d35,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a0d40([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0d40:
// guest 0x8a0d40 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a0d40,0xa66690u);
case 0x8a0d45:
// guest 0x8a0d45 size=6 ops=1 kind=stop
return stop(0x8a0d45,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a0d50([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0d50:
// guest 0x8a0d50 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a0d50,0xa666c0u);
case 0x8a0d55:
// guest 0x8a0d55 size=6 ops=1 kind=stop
return stop(0x8a0d55,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a0d60([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0d60:
// guest 0x8a0d60 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a0d60,0xa66858u);
case 0x8a0d65:
// guest 0x8a0d65 size=6 ops=1 kind=stop
return stop(0x8a0d65,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a0d70 (entry 0x8a0d70)
Transfer fn_008a0d70([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0d70:
// guest 0x8a0d70 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a0d70,0xa66640u);
case 0x8a0d75:
// guest 0x8a0d75 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x8a0d75,0x0u,0xffu,0x1u);
case 0x8a0d77:
// guest 0x8a0d77 size=2 ops=1 kind=branch
return branch(0x8a0d70,0x8a0d8f,0x8a0d79,op_JZ_e0d8aa90cf1c04fd(m,0x8a0d77));
case 0x8a0d79:
// guest 0x8a0d79 size=4 ops=17 kind=native
op_ADD_a7ae8f73bfb1c7ac(m,0x8a0d79,0x4u,0xffffffffu,0x0u,0xffu,0x1u);
case 0x8a0d7d:
// guest 0x8a0d7d size=2 ops=1 kind=native
op_MOV_c06c291ceeb25a29(m,0x8a0d7d);
case 0x8a0d7f:
// guest 0x8a0d7f size=3 ops=9 kind=native
op_ADD_dd995dc59bd2daeb(m,0x8a0d7f,0x4u,0x0u,0xffu,0x1u);
case 0x8a0d82:
// guest 0x8a0d82 size=3 ops=11 kind=native
op_CMP_c3abce8883c3a824(m,0x8a0d82,0x0u,0xffu,0x1u);
case 0x8a0d85:
// guest 0x8a0d85 size=2 ops=2 kind=branch
return branch(0x8a0d70,0x8a0d8f,0x8a0d87,op_JNZ_5ccbdc67fb56dacb(m,0x8a0d85));
case 0x8a0d87:
// guest 0x8a0d87 size=2 ops=2 kind=native
op_MOV_a4890e9ae773f0c7(m,0x8a0d87);
case 0x8a0d89:
// guest 0x8a0d89 size=2 ops=2 kind=native
op_MOV_68e55ef529a9c751(m,0x8a0d89);
case 0x8a0d8b:
// guest 0x8a0d8b size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x8a0d8b,0x1u,0x4u);
case 0x8a0d8d:
// guest 0x8a0d8d size=2 ops=4 kind=stop
return stop(0x8a0d8d,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",8,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9047439,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x8a0d8f:
// guest 0x8a0d8f size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0d8f,0xa66640u,0x0u);
case 0x8a0d99:
// guest 0x8a0d99 size=1 ops=3 kind=ret
return ret(m,0x8a0d99,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a0da0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0da0:
// guest 0x8a0da0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a0da0,0xa66880u);
case 0x8a0da5:
// guest 0x8a0da5 size=5 ops=1 kind=stop
return stop(0x8a0da5,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",6157216,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a0db0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0db0:
// guest 0x8a0db0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a0db0,0xa667a0u);
case 0x8a0db5:
// guest 0x8a0db5 size=5 ops=1 kind=stop
return stop(0x8a0db5,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",6157216,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a0dc0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0dc0:
// guest 0x8a0dc0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a0dc0,0xa666f0u);
case 0x8a0dc5:
// guest 0x8a0dc5 size=5 ops=1 kind=stop
return stop(0x8a0dc5,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",6157216,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a0dd0 (entry 0x8a0dd0)
Transfer fn_008a0dd0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0dd0:
// guest 0x8a0dd0 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a0dd0,0xa66600u);
case 0x8a0dd5:
// guest 0x8a0dd5 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x8a0dd5,0x0u,0xffu,0x1u);
case 0x8a0dd7:
// guest 0x8a0dd7 size=2 ops=1 kind=branch
return branch(0x8a0dd0,0x8a0de2,0x8a0dd9,op_JZ_e0d8aa90cf1c04fd(m,0x8a0dd7));
case 0x8a0dd9:
// guest 0x8a0dd9 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a0dd9,0x4u);
case 0x8a0dda:
// guest 0x8a0dda size=5 ops=3 kind=stop
return stop(0x8a0dda,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9047519,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a0ddf:
// guest 0x8a0ddf size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a0ddf,0x4u,0x0u,0xffu,0x1u);
case 0x8a0de2:
// guest 0x8a0de2 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0de2,0xa66600u,0x0u);
case 0x8a0dec:
// guest 0x8a0dec size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0dec,0xa66604u,0x0u);
case 0x8a0df6:
// guest 0x8a0df6 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0df6,0xa66608u,0x0u);
case 0x8a0e00:
// guest 0x8a0e00 size=1 ops=3 kind=ret
return ret(m,0x8a0e00,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a0e10 (entry 0x8a0e10)
Transfer fn_008a0e10([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0e10:
// guest 0x8a0e10 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a0e10,0xa66624u);
case 0x8a0e15:
// guest 0x8a0e15 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x8a0e15,0x4u);
case 0x8a0e16:
// guest 0x8a0e16 size=2 ops=9 kind=native
op_XOR_bad1329b5002a278(m,0x8a0e16,0x0u,0xffu,0x1u);
case 0x8a0e18:
// guest 0x8a0e18 size=2 ops=10 kind=native
op_CMP_4ca3d05958c36914(m,0x8a0e18,0x0u,0xffu,0x1u);
case 0x8a0e1a:
// guest 0x8a0e1a size=2 ops=1 kind=branch
return branch(0x8a0e10,0x8a0e25,0x8a0e1c,op_JZ_e0d8aa90cf1c04fd(m,0x8a0e1a));
case 0x8a0e1c:
// guest 0x8a0e1c size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a0e1c,0x4u);
case 0x8a0e1d:
// guest 0x8a0e1d size=5 ops=3 kind=stop
return stop(0x8a0e1d,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9047586,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a0e22:
// guest 0x8a0e22 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a0e22,0x4u,0x0u,0xffu,0x1u);
case 0x8a0e25:
// guest 0x8a0e25 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a0e25,0xa66614u);
case 0x8a0e2a:
// guest 0x8a0e2a size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a0e2a,0xa66624u);
case 0x8a0e30:
// guest 0x8a0e30 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a0e30,0xa66628u);
case 0x8a0e36:
// guest 0x8a0e36 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a0e36,0xa6662cu);
case 0x8a0e3c:
// guest 0x8a0e3c size=5 ops=3 kind=call
return call(m,0x8a0e10,0x8a0e3c,0x5e19a0,0x8a0e41);
case 0x8a0e41:
// guest 0x8a0e41 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a0e41,0xa66618u);
case 0x8a0e46:
// guest 0x8a0e46 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a0e46,0x4u);
case 0x8a0e47:
// guest 0x8a0e47 size=5 ops=3 kind=stop
return stop(0x8a0e47,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9047628,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a0e4c:
// guest 0x8a0e4c size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a0e4c,0x4u,0x0u,0xffu,0x1u);
case 0x8a0e4f:
// guest 0x8a0e4f size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a0e4f,0xa66618u);
case 0x8a0e55:
// guest 0x8a0e55 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x8a0e55,0x0u,0x4u);
case 0x8a0e56:
// guest 0x8a0e56 size=1 ops=3 kind=ret
return ret(m,0x8a0e56,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a0e60 (entry 0x8a0e60)
Transfer fn_008a0e60([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0e60:
// guest 0x8a0e60 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a0e60,0xa6695cu);
case 0x8a0e65:
// guest 0x8a0e65 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a0e65,0x4u);
case 0x8a0e66:
// guest 0x8a0e66 size=6 ops=4 kind=stop
return stop(0x8a0e66,"CALL","import:KERNEL32.dll!CloseHandle"); // [["COPY",["unique",388864,4],[["ram",9060600,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9047660,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x8a0e6c:
// guest 0x8a0e6c size=1 ops=3 kind=ret
return ret(m,0x8a0e6c,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a0e70([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0e70:
// guest 0x8a0e70 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a0e70,0xa66964u);
case 0x8a0e75:
// guest 0x8a0e75 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x8a0e75,0x0u,0xffu,0x1u);
case 0x8a0e77:
// guest 0x8a0e77 size=2 ops=1 kind=branch
return branch(0x0,0x8a0e8f,0x8a0e79,op_JZ_e0d8aa90cf1c04fd(m,0x8a0e77));
case 0x8a0e79:
// guest 0x8a0e79 size=4 ops=17 kind=native
op_ADD_a7ae8f73bfb1c7ac(m,0x8a0e79,0x4u,0xffffffffu,0x0u,0xffu,0x1u);
case 0x8a0e7d:
// guest 0x8a0e7d size=2 ops=1 kind=native
op_MOV_c06c291ceeb25a29(m,0x8a0e7d);
case 0x8a0e7f:
// guest 0x8a0e7f size=3 ops=9 kind=native
op_ADD_dd995dc59bd2daeb(m,0x8a0e7f,0x4u,0x0u,0xffu,0x1u);
case 0x8a0e82:
// guest 0x8a0e82 size=3 ops=11 kind=native
op_CMP_c3abce8883c3a824(m,0x8a0e82,0x0u,0xffu,0x1u);
case 0x8a0e85:
// guest 0x8a0e85 size=2 ops=2 kind=branch
return branch(0x0,0x8a0e8f,0x8a0e87,op_JNZ_5ccbdc67fb56dacb(m,0x8a0e85));
case 0x8a0e87:
// guest 0x8a0e87 size=2 ops=2 kind=native
op_MOV_a4890e9ae773f0c7(m,0x8a0e87);
case 0x8a0e89:
// guest 0x8a0e89 size=2 ops=2 kind=native
op_MOV_68e55ef529a9c751(m,0x8a0e89);
case 0x8a0e8b:
// guest 0x8a0e8b size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x8a0e8b,0x1u,0x4u);
case 0x8a0e8d:
// guest 0x8a0e8d size=2 ops=4 kind=stop
return stop(0x8a0e8d,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",8,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9047695,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x8a0e8f:
// guest 0x8a0e8f size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0e8f,0xa66964u,0x0u);
case 0x8a0e99:
// guest 0x8a0e99 size=1 ops=3 kind=ret
return ret(m,0x8a0e99,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a0ea0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0ea0:
// guest 0x8a0ea0 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a0ea0,0xa66968u);
case 0x8a0ea5:
// guest 0x8a0ea5 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x8a0ea5,0x0u,0xffu,0x1u);
case 0x8a0ea7:
// guest 0x8a0ea7 size=2 ops=1 kind=branch
return branch(0x0,0x8a0ebf,0x8a0ea9,op_JZ_e0d8aa90cf1c04fd(m,0x8a0ea7));
case 0x8a0ea9:
// guest 0x8a0ea9 size=4 ops=17 kind=native
op_ADD_a7ae8f73bfb1c7ac(m,0x8a0ea9,0x4u,0xffffffffu,0x0u,0xffu,0x1u);
case 0x8a0ead:
// guest 0x8a0ead size=2 ops=1 kind=native
op_MOV_c06c291ceeb25a29(m,0x8a0ead);
case 0x8a0eaf:
// guest 0x8a0eaf size=3 ops=9 kind=native
op_ADD_dd995dc59bd2daeb(m,0x8a0eaf,0x4u,0x0u,0xffu,0x1u);
case 0x8a0eb2:
// guest 0x8a0eb2 size=3 ops=11 kind=native
op_CMP_c3abce8883c3a824(m,0x8a0eb2,0x0u,0xffu,0x1u);
case 0x8a0eb5:
// guest 0x8a0eb5 size=2 ops=2 kind=branch
return branch(0x0,0x8a0ebf,0x8a0eb7,op_JNZ_5ccbdc67fb56dacb(m,0x8a0eb5));
case 0x8a0eb7:
// guest 0x8a0eb7 size=2 ops=2 kind=native
op_MOV_a4890e9ae773f0c7(m,0x8a0eb7);
case 0x8a0eb9:
// guest 0x8a0eb9 size=2 ops=2 kind=native
op_MOV_68e55ef529a9c751(m,0x8a0eb9);
case 0x8a0ebb:
// guest 0x8a0ebb size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x8a0ebb,0x1u,0x4u);
case 0x8a0ebd:
// guest 0x8a0ebd size=2 ops=4 kind=stop
return stop(0x8a0ebd,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",8,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9047743,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x8a0ebf:
// guest 0x8a0ebf size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a0ebf,0xa66968u,0x0u);
case 0x8a0ec9:
// guest 0x8a0ec9 size=1 ops=3 kind=ret
return ret(m,0x8a0ec9,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a0ed0 (entry 0x8a0ed0)
Transfer fn_008a0ed0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0ed0:
// guest 0x8a0ed0 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a0ed0,0xa66948u);
case 0x8a0ed5:
// guest 0x8a0ed5 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x8a0ed5,0x4u);
case 0x8a0ed6:
// guest 0x8a0ed6 size=2 ops=9 kind=native
op_XOR_bad1329b5002a278(m,0x8a0ed6,0x0u,0xffu,0x1u);
case 0x8a0ed8:
// guest 0x8a0ed8 size=2 ops=10 kind=native
op_CMP_4ca3d05958c36914(m,0x8a0ed8,0x0u,0xffu,0x1u);
case 0x8a0eda:
// guest 0x8a0eda size=2 ops=1 kind=branch
return branch(0x8a0ed0,0x8a0ee5,0x8a0edc,op_JZ_e0d8aa90cf1c04fd(m,0x8a0eda));
case 0x8a0edc:
// guest 0x8a0edc size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a0edc,0x4u);
case 0x8a0edd:
// guest 0x8a0edd size=5 ops=3 kind=stop
return stop(0x8a0edd,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9047778,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a0ee2:
// guest 0x8a0ee2 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a0ee2,0x4u,0x0u,0xffu,0x1u);
case 0x8a0ee5:
// guest 0x8a0ee5 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a0ee5,0xa66938u);
case 0x8a0eea:
// guest 0x8a0eea size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a0eea,0xa66948u);
case 0x8a0ef0:
// guest 0x8a0ef0 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a0ef0,0xa6694cu);
case 0x8a0ef6:
// guest 0x8a0ef6 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a0ef6,0xa66950u);
case 0x8a0efc:
// guest 0x8a0efc size=5 ops=3 kind=call
return call(m,0x8a0ed0,0x8a0efc,0x7dd450,0x8a0f01);
case 0x8a0f01:
// guest 0x8a0f01 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a0f01,0xa6693cu);
case 0x8a0f06:
// guest 0x8a0f06 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a0f06,0x4u);
case 0x8a0f07:
// guest 0x8a0f07 size=5 ops=3 kind=stop
return stop(0x8a0f07,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9047820,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a0f0c:
// guest 0x8a0f0c size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a0f0c,0x4u,0x0u,0xffu,0x1u);
case 0x8a0f0f:
// guest 0x8a0f0f size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a0f0f,0xa6693cu);
case 0x8a0f15:
// guest 0x8a0f15 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x8a0f15,0x0u,0x4u);
case 0x8a0f16:
// guest 0x8a0f16 size=1 ops=3 kind=ret
return ret(m,0x8a0f16,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a0f20 (entry 0x8a0f20)
Transfer fn_008a0f20([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0f20:
// guest 0x8a0f20 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a0f20,0xa6697cu);
case 0x8a0f25:
// guest 0x8a0f25 size=5 ops=1 kind=branch
return branch(0x7b28e0,0x7b28e0,0x8a0f2a,op_JMP_ebb78690d83c3fec(m,0x8a0f25));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a0f30 (entry 0x8a0f30)
Transfer fn_008a0f30([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0f30:
// guest 0x8a0f30 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a0f30,0xa669a0u);
case 0x8a0f35:
// guest 0x8a0f35 size=6 ops=1 kind=stop
return stop(0x8a0f35,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a0f40 (entry 0x8a0f40)
Transfer fn_008a0f40([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0f40:
// guest 0x8a0f40 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a0f40,0xa66dc8u);
case 0x8a0f45:
// guest 0x8a0f45 size=5 ops=1 kind=branch
return branch(0x7b28e0,0x7b28e0,0x8a0f4a,op_JMP_ebb78690d83c3fec(m,0x8a0f45));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a0f50([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0f50:
// guest 0x8a0f50 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a0f50,0xa66df0u);
case 0x8a0f55:
// guest 0x8a0f55 size=5 ops=1 kind=stop
return stop(0x8a0f55,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",6254480,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a0f60([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0f60:
// guest 0x8a0f60 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a0f60,0xa66e20u);
case 0x8a0f65:
// guest 0x8a0f65 size=5 ops=1 kind=stop
return stop(0x8a0f65,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",6254480,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a0f70([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0f70:
// guest 0x8a0f70 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a0f70,0xa66e50u);
case 0x8a0f75:
// guest 0x8a0f75 size=5 ops=1 kind=stop
return stop(0x8a0f75,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",6254480,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a0f80([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0f80:
// guest 0x8a0f80 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a0f80,0xa66e80u);
case 0x8a0f85:
// guest 0x8a0f85 size=5 ops=1 kind=stop
return stop(0x8a0f85,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",6254480,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a0f90 (entry 0x8a0f90)
Transfer fn_008a0f90([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0f90:
// guest 0x8a0f90 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a0f90,0x4u);
case 0x8a0f91:
// guest 0x8a0f91 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a0f91,0xa66eb4u);
case 0x8a0f96:
// guest 0x8a0f96 size=2 ops=2 kind=native
op_MOV_f6b94869d8e0e5b9(m,0x8a0f96);
case 0x8a0f98:
// guest 0x8a0f98 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a0f98,0x4u);
case 0x8a0f99:
// guest 0x8a0f99 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a0f99,0x4u);
case 0x8a0f9a:
// guest 0x8a0f9a size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x8a0f9a,0x8u);
case 0x8a0f9e:
// guest 0x8a0f9e size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a0f9e,0x4u);
case 0x8a0f9f:
// guest 0x8a0f9f size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a0f9f,0xa66eb0u);
case 0x8a0fa4:
// guest 0x8a0fa4 size=5 ops=3 kind=call
return call(m,0x8a0f90,0x8a0fa4,0x5f7e30,0x8a0fa9);
case 0x8a0fa9:
// guest 0x8a0fa9 size=6 ops=1 kind=native
op_MOV_4b4fc91b977cffc9(m,0x8a0fa9,0xa66eb4u);
case 0x8a0faf:
// guest 0x8a0faf size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a0faf,0x4u);
case 0x8a0fb0:
// guest 0x8a0fb0 size=5 ops=3 kind=stop
return stop(0x8a0fb0,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9047989,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a0fb5:
// guest 0x8a0fb5 size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x8a0fb5,0x0u,0xffu,0x1u);
case 0x8a0fb7:
// guest 0x8a0fb7 size=5 ops=1 kind=native
op_MOV_89ffe8f6a817ff77(m,0x8a0fb7,0xa66eb4u);
case 0x8a0fbc:
// guest 0x8a0fbc size=5 ops=1 kind=native
op_MOV_89ffe8f6a817ff77(m,0x8a0fbc,0xa66eb8u);
case 0x8a0fc1:
// guest 0x8a0fc1 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a0fc1,0x8u,0x0u,0xffu,0x1u);
case 0x8a0fc4:
// guest 0x8a0fc4 size=1 ops=3 kind=ret
return ret(m,0x8a0fc4,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a0fd0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0fd0:
// guest 0x8a0fd0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a0fd0,0xa66ebcu);
case 0x8a0fd5:
// guest 0x8a0fd5 size=6 ops=1 kind=stop
return stop(0x8a0fd5,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a0fe0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0fe0:
// guest 0x8a0fe0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a0fe0,0xa67270u);
case 0x8a0fe5:
// guest 0x8a0fe5 size=6 ops=1 kind=stop
return stop(0x8a0fe5,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a0ff0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a0ff0:
// guest 0x8a0ff0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a0ff0,0xa67238u);
case 0x8a0ff5:
// guest 0x8a0ff5 size=6 ops=1 kind=stop
return stop(0x8a0ff5,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a1000([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1000:
// guest 0x8a1000 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1000,0xa67200u);
case 0x8a1005:
// guest 0x8a1005 size=6 ops=1 kind=stop
return stop(0x8a1005,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a1010([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1010:
// guest 0x8a1010 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1010,0xa671c8u);
case 0x8a1015:
// guest 0x8a1015 size=6 ops=1 kind=stop
return stop(0x8a1015,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a1020([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1020:
// guest 0x8a1020 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1020,0xa67190u);
case 0x8a1025:
// guest 0x8a1025 size=6 ops=1 kind=stop
return stop(0x8a1025,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a1030([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1030:
// guest 0x8a1030 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1030,0xa67158u);
case 0x8a1035:
// guest 0x8a1035 size=6 ops=1 kind=stop
return stop(0x8a1035,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a1040([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1040:
// guest 0x8a1040 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1040,0xa67120u);
case 0x8a1045:
// guest 0x8a1045 size=6 ops=1 kind=stop
return stop(0x8a1045,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a1050([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1050:
// guest 0x8a1050 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1050,0xa670e8u);
case 0x8a1055:
// guest 0x8a1055 size=6 ops=1 kind=stop
return stop(0x8a1055,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a1060([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1060:
// guest 0x8a1060 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1060,0xa670b0u);
case 0x8a1065:
// guest 0x8a1065 size=6 ops=1 kind=stop
return stop(0x8a1065,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a1070([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1070:
// guest 0x8a1070 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1070,0xa67078u);
case 0x8a1075:
// guest 0x8a1075 size=6 ops=1 kind=stop
return stop(0x8a1075,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a1080([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1080:
// guest 0x8a1080 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1080,0xa67040u);
case 0x8a1085:
// guest 0x8a1085 size=6 ops=1 kind=stop
return stop(0x8a1085,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a1090([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1090:
// guest 0x8a1090 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1090,0xa67008u);
case 0x8a1095:
// guest 0x8a1095 size=6 ops=1 kind=stop
return stop(0x8a1095,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a10a0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a10a0:
// guest 0x8a10a0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a10a0,0xa66fd0u);
case 0x8a10a5:
// guest 0x8a10a5 size=6 ops=1 kind=stop
return stop(0x8a10a5,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a10b0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a10b0:
// guest 0x8a10b0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a10b0,0xa66f98u);
case 0x8a10b5:
// guest 0x8a10b5 size=6 ops=1 kind=stop
return stop(0x8a10b5,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a10c0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a10c0:
// guest 0x8a10c0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a10c0,0xa66f60u);
case 0x8a10c5:
// guest 0x8a10c5 size=6 ops=1 kind=stop
return stop(0x8a10c5,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a10d0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a10d0:
// guest 0x8a10d0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a10d0,0xa66f28u);
case 0x8a10d5:
// guest 0x8a10d5 size=6 ops=1 kind=stop
return stop(0x8a10d5,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a10e0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a10e0:
// guest 0x8a10e0 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a10e0,0xa67314u);
case 0x8a10e5:
// guest 0x8a10e5 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x8a10e5,0x0u,0xffu,0x1u);
case 0x8a10e7:
// guest 0x8a10e7 size=2 ops=1 kind=branch
return branch(0x0,0x8a10f2,0x8a10e9,op_JZ_e0d8aa90cf1c04fd(m,0x8a10e7));
case 0x8a10e9:
// guest 0x8a10e9 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a10e9,0x4u);
case 0x8a10ea:
// guest 0x8a10ea size=5 ops=3 kind=stop
return stop(0x8a10ea,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9048303,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a10ef:
// guest 0x8a10ef size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a10ef,0x4u,0x0u,0xffu,0x1u);
case 0x8a10f2:
// guest 0x8a10f2 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a10f2,0xa67314u,0x0u);
case 0x8a10fc:
// guest 0x8a10fc size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a10fc,0xa67318u,0x0u);
case 0x8a1106:
// guest 0x8a1106 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a1106,0xa6731cu,0x0u);
case 0x8a1110:
// guest 0x8a1110 size=1 ops=3 kind=ret
return ret(m,0x8a1110,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a1120([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1120:
// guest 0x8a1120 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a1120,0xa672fcu);
case 0x8a1125:
// guest 0x8a1125 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x8a1125,0x0u,0xffu,0x1u);
case 0x8a1127:
// guest 0x8a1127 size=2 ops=1 kind=branch
return branch(0x0,0x8a1132,0x8a1129,op_JZ_e0d8aa90cf1c04fd(m,0x8a1127));
case 0x8a1129:
// guest 0x8a1129 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a1129,0x4u);
case 0x8a112a:
// guest 0x8a112a size=5 ops=3 kind=stop
return stop(0x8a112a,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9048367,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a112f:
// guest 0x8a112f size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a112f,0x4u,0x0u,0xffu,0x1u);
case 0x8a1132:
// guest 0x8a1132 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a1132,0xa672fcu,0x0u);
case 0x8a113c:
// guest 0x8a113c size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a113c,0xa67300u,0x0u);
case 0x8a1146:
// guest 0x8a1146 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a1146,0xa67304u,0x0u);
case 0x8a1150:
// guest 0x8a1150 size=1 ops=3 kind=ret
return ret(m,0x8a1150,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a1160([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1160:
// guest 0x8a1160 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a1160,0xa672e8u);
case 0x8a1165:
// guest 0x8a1165 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x8a1165,0x0u,0xffu,0x1u);
case 0x8a1167:
// guest 0x8a1167 size=2 ops=1 kind=branch
return branch(0x0,0x8a1172,0x8a1169,op_JZ_e0d8aa90cf1c04fd(m,0x8a1167));
case 0x8a1169:
// guest 0x8a1169 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a1169,0x4u);
case 0x8a116a:
// guest 0x8a116a size=5 ops=3 kind=stop
return stop(0x8a116a,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9048431,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a116f:
// guest 0x8a116f size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a116f,0x4u,0x0u,0xffu,0x1u);
case 0x8a1172:
// guest 0x8a1172 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a1172,0xa672e8u,0x0u);
case 0x8a117c:
// guest 0x8a117c size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a117c,0xa672ecu,0x0u);
case 0x8a1186:
// guest 0x8a1186 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a1186,0xa672f0u,0x0u);
case 0x8a1190:
// guest 0x8a1190 size=1 ops=3 kind=ret
return ret(m,0x8a1190,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a11a0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a11a0:
// guest 0x8a11a0 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a11a0,0xa672d4u);
case 0x8a11a5:
// guest 0x8a11a5 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x8a11a5,0x0u,0xffu,0x1u);
case 0x8a11a7:
// guest 0x8a11a7 size=2 ops=1 kind=branch
return branch(0x0,0x8a11b2,0x8a11a9,op_JZ_e0d8aa90cf1c04fd(m,0x8a11a7));
case 0x8a11a9:
// guest 0x8a11a9 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a11a9,0x4u);
case 0x8a11aa:
// guest 0x8a11aa size=5 ops=3 kind=stop
return stop(0x8a11aa,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9048495,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a11af:
// guest 0x8a11af size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a11af,0x4u,0x0u,0xffu,0x1u);
case 0x8a11b2:
// guest 0x8a11b2 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a11b2,0xa672d4u,0x0u);
case 0x8a11bc:
// guest 0x8a11bc size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a11bc,0xa672d8u,0x0u);
case 0x8a11c6:
// guest 0x8a11c6 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a11c6,0xa672dcu,0x0u);
case 0x8a11d0:
// guest 0x8a11d0 size=1 ops=3 kind=ret
return ret(m,0x8a11d0,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a11e0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a11e0:
// guest 0x8a11e0 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a11e0,0xa672c0u);
case 0x8a11e5:
// guest 0x8a11e5 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x8a11e5,0x0u,0xffu,0x1u);
case 0x8a11e7:
// guest 0x8a11e7 size=2 ops=1 kind=branch
return branch(0x0,0x8a11f2,0x8a11e9,op_JZ_e0d8aa90cf1c04fd(m,0x8a11e7));
case 0x8a11e9:
// guest 0x8a11e9 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a11e9,0x4u);
case 0x8a11ea:
// guest 0x8a11ea size=5 ops=3 kind=stop
return stop(0x8a11ea,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9048559,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a11ef:
// guest 0x8a11ef size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a11ef,0x4u,0x0u,0xffu,0x1u);
case 0x8a11f2:
// guest 0x8a11f2 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a11f2,0xa672c0u,0x0u);
case 0x8a11fc:
// guest 0x8a11fc size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a11fc,0xa672c4u,0x0u);
case 0x8a1206:
// guest 0x8a1206 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a1206,0xa672c8u,0x0u);
case 0x8a1210:
// guest 0x8a1210 size=1 ops=3 kind=ret
return ret(m,0x8a1210,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a1220([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1220:
// guest 0x8a1220 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a1220,0xa672acu);
case 0x8a1225:
// guest 0x8a1225 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x8a1225,0x0u,0xffu,0x1u);
case 0x8a1227:
// guest 0x8a1227 size=2 ops=1 kind=branch
return branch(0x0,0x8a1232,0x8a1229,op_JZ_e0d8aa90cf1c04fd(m,0x8a1227));
case 0x8a1229:
// guest 0x8a1229 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a1229,0x4u);
case 0x8a122a:
// guest 0x8a122a size=5 ops=3 kind=stop
return stop(0x8a122a,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9048623,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a122f:
// guest 0x8a122f size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a122f,0x4u,0x0u,0xffu,0x1u);
case 0x8a1232:
// guest 0x8a1232 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a1232,0xa672acu,0x0u);
case 0x8a123c:
// guest 0x8a123c size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a123c,0xa672b0u,0x0u);
case 0x8a1246:
// guest 0x8a1246 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a1246,0xa672b4u,0x0u);
case 0x8a1250:
// guest 0x8a1250 size=1 ops=3 kind=ret
return ret(m,0x8a1250,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a1260([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1260:
// guest 0x8a1260 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a1260,0xa67298u);
case 0x8a1265:
// guest 0x8a1265 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x8a1265,0x0u,0xffu,0x1u);
case 0x8a1267:
// guest 0x8a1267 size=2 ops=1 kind=branch
return branch(0x0,0x8a1272,0x8a1269,op_JZ_e0d8aa90cf1c04fd(m,0x8a1267));
case 0x8a1269:
// guest 0x8a1269 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a1269,0x4u);
case 0x8a126a:
// guest 0x8a126a size=5 ops=3 kind=stop
return stop(0x8a126a,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9048687,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a126f:
// guest 0x8a126f size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a126f,0x4u,0x0u,0xffu,0x1u);
case 0x8a1272:
// guest 0x8a1272 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a1272,0xa67298u,0x0u);
case 0x8a127c:
// guest 0x8a127c size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a127c,0xa6729cu,0x0u);
case 0x8a1286:
// guest 0x8a1286 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a1286,0xa672a0u,0x0u);
case 0x8a1290:
// guest 0x8a1290 size=1 ops=3 kind=ret
return ret(m,0x8a1290,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a12a0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a12a0:
// guest 0x8a12a0 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a12a0,0xa6732cu);
case 0x8a12a5:
// guest 0x8a12a5 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x8a12a5,0x0u,0xffu,0x1u);
case 0x8a12a7:
// guest 0x8a12a7 size=2 ops=1 kind=branch
return branch(0x0,0x8a12b2,0x8a12a9,op_JZ_e0d8aa90cf1c04fd(m,0x8a12a7));
case 0x8a12a9:
// guest 0x8a12a9 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a12a9,0x4u);
case 0x8a12aa:
// guest 0x8a12aa size=5 ops=3 kind=stop
return stop(0x8a12aa,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9048751,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a12af:
// guest 0x8a12af size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a12af,0x4u,0x0u,0xffu,0x1u);
case 0x8a12b2:
// guest 0x8a12b2 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a12b2,0xa6732cu,0x0u);
case 0x8a12bc:
// guest 0x8a12bc size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a12bc,0xa67330u,0x0u);
case 0x8a12c6:
// guest 0x8a12c6 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a12c6,0xa67334u,0x0u);
case 0x8a12d0:
// guest 0x8a12d0 size=1 ops=3 kind=ret
return ret(m,0x8a12d0,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a12e0 (entry 0x8a12e0)
Transfer fn_008a12e0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a12e0:
// guest 0x8a12e0 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a12e0,0xa66ef4u);
case 0x8a12e5:
// guest 0x8a12e5 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x8a12e5,0x4u);
case 0x8a12e6:
// guest 0x8a12e6 size=2 ops=9 kind=native
op_XOR_bad1329b5002a278(m,0x8a12e6,0x0u,0xffu,0x1u);
case 0x8a12e8:
// guest 0x8a12e8 size=2 ops=10 kind=native
op_CMP_4ca3d05958c36914(m,0x8a12e8,0x0u,0xffu,0x1u);
case 0x8a12ea:
// guest 0x8a12ea size=2 ops=1 kind=branch
return branch(0x8a12e0,0x8a12f5,0x8a12ec,op_JZ_e0d8aa90cf1c04fd(m,0x8a12ea));
case 0x8a12ec:
// guest 0x8a12ec size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a12ec,0x4u);
case 0x8a12ed:
// guest 0x8a12ed size=5 ops=3 kind=stop
return stop(0x8a12ed,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9048818,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a12f2:
// guest 0x8a12f2 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a12f2,0x4u,0x0u,0xffu,0x1u);
case 0x8a12f5:
// guest 0x8a12f5 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a12f5,0xa66ee4u);
case 0x8a12fa:
// guest 0x8a12fa size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a12fa,0xa66ef4u);
case 0x8a1300:
// guest 0x8a1300 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a1300,0xa66ef8u);
case 0x8a1306:
// guest 0x8a1306 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a1306,0xa66efcu);
case 0x8a130c:
// guest 0x8a130c size=5 ops=3 kind=call
return call(m,0x8a12e0,0x8a130c,0x7dd450,0x8a1311);
case 0x8a1311:
// guest 0x8a1311 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a1311,0xa66ee8u);
case 0x8a1316:
// guest 0x8a1316 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a1316,0x4u);
case 0x8a1317:
// guest 0x8a1317 size=5 ops=3 kind=stop
return stop(0x8a1317,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9048860,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a131c:
// guest 0x8a131c size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a131c,0x4u,0x0u,0xffu,0x1u);
case 0x8a131f:
// guest 0x8a131f size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a131f,0xa66ee8u);
case 0x8a1325:
// guest 0x8a1325 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x8a1325,0x0u,0x4u);
case 0x8a1326:
// guest 0x8a1326 size=1 ops=3 kind=ret
return ret(m,0x8a1326,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1330 (entry 0x8a1330)
Transfer fn_008a1330([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1330:
// guest 0x8a1330 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a1330,0xa67550u);
case 0x8a1335:
// guest 0x8a1335 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a1335,0x4u);
case 0x8a1336:
// guest 0x8a1336 size=6 ops=4 kind=stop
return stop(0x8a1336,"CALL","import:KERNEL32.dll!CloseHandle"); // [["COPY",["unique",388864,4],[["ram",9060600,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9048892,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x8a133c:
// guest 0x8a133c size=1 ops=3 kind=ret
return ret(m,0x8a133c,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1340 (entry 0x8a1340)
Transfer fn_008a1340([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1340:
// guest 0x8a1340 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a1340,0xa67558u);
case 0x8a1345:
// guest 0x8a1345 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a1345,0x4u);
case 0x8a1346:
// guest 0x8a1346 size=6 ops=4 kind=stop
return stop(0x8a1346,"CALL","import:KERNEL32.dll!CloseHandle"); // [["COPY",["unique",388864,4],[["ram",9060600,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9048908,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x8a134c:
// guest 0x8a134c size=1 ops=3 kind=ret
return ret(m,0x8a134c,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1350 (entry 0x8a1350)
Transfer fn_008a1350([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1350:
// guest 0x8a1350 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a1350,0xa6755cu);
case 0x8a1355:
// guest 0x8a1355 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a1355,0x4u);
case 0x8a1356:
// guest 0x8a1356 size=6 ops=4 kind=stop
return stop(0x8a1356,"CALL","import:KERNEL32.dll!CloseHandle"); // [["COPY",["unique",388864,4],[["ram",9060600,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9048924,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x8a135c:
// guest 0x8a135c size=1 ops=3 kind=ret
return ret(m,0x8a135c,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a1360([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1360:
// guest 0x8a1360 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1360,0xa67564u);
case 0x8a1365:
// guest 0x8a1365 size=5 ops=1 kind=stop
return stop(0x8a1365,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",6336880,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1370 (entry 0x8a1370)
Transfer fn_008a1370([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1370:
// guest 0x8a1370 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1370,0xa675e4u);
case 0x8a1375:
// guest 0x8a1375 size=5 ops=1 kind=branch
return branch(0x7b28e0,0x7b28e0,0x8a137a,op_JMP_ebb78690d83c3fec(m,0x8a1375));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a1380([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1380:
// guest 0x8a1380 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1380,0xa6758cu);
case 0x8a1385:
// guest 0x8a1385 size=6 ops=1 kind=stop
return stop(0x8a1385,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a1390([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1390:
// guest 0x8a1390 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1390,0xa675acu);
case 0x8a1395:
// guest 0x8a1395 size=5 ops=1 kind=stop
return stop(0x8a1395,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",6347248,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a13a0 (entry 0x8a13a0)
Transfer fn_008a13a0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a13a0:
// guest 0x8a13a0 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a13a0,0x4u);
case 0x8a13a1:
// guest 0x8a13a1 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a13a1,0xa67610u);
case 0x8a13a6:
// guest 0x8a13a6 size=2 ops=2 kind=native
op_MOV_f6b94869d8e0e5b9(m,0x8a13a6);
case 0x8a13a8:
// guest 0x8a13a8 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a13a8,0x4u);
case 0x8a13a9:
// guest 0x8a13a9 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a13a9,0x4u);
case 0x8a13aa:
// guest 0x8a13aa size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x8a13aa,0x8u);
case 0x8a13ae:
// guest 0x8a13ae size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a13ae,0x4u);
case 0x8a13af:
// guest 0x8a13af size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a13af,0xa6760cu);
case 0x8a13b4:
// guest 0x8a13b4 size=5 ops=3 kind=call
return call(m,0x8a13a0,0x8a13b4,0x60e770,0x8a13b9);
case 0x8a13b9:
// guest 0x8a13b9 size=6 ops=1 kind=native
op_MOV_4b4fc91b977cffc9(m,0x8a13b9,0xa67610u);
case 0x8a13bf:
// guest 0x8a13bf size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a13bf,0x4u);
case 0x8a13c0:
// guest 0x8a13c0 size=5 ops=3 kind=stop
return stop(0x8a13c0,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9049029,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a13c5:
// guest 0x8a13c5 size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x8a13c5,0x0u,0xffu,0x1u);
case 0x8a13c7:
// guest 0x8a13c7 size=5 ops=1 kind=native
op_MOV_89ffe8f6a817ff77(m,0x8a13c7,0xa67610u);
case 0x8a13cc:
// guest 0x8a13cc size=5 ops=1 kind=native
op_MOV_89ffe8f6a817ff77(m,0x8a13cc,0xa67614u);
case 0x8a13d1:
// guest 0x8a13d1 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a13d1,0x8u,0x0u,0xffu,0x1u);
case 0x8a13d4:
// guest 0x8a13d4 size=1 ops=3 kind=ret
return ret(m,0x8a13d4,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a13e0 (entry 0x8a13e0)
Transfer fn_008a13e0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a13e0:
// guest 0x8a13e0 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a13e0,0xa6761cu);
case 0x8a13e5:
// guest 0x8a13e5 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x8a13e5,0x0u,0xffu,0x1u);
case 0x8a13e7:
// guest 0x8a13e7 size=2 ops=1 kind=branch
return branch(0x8a13e0,0x8a13f2,0x8a13e9,op_JZ_e0d8aa90cf1c04fd(m,0x8a13e7));
case 0x8a13e9:
// guest 0x8a13e9 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a13e9,0x4u);
case 0x8a13ea:
// guest 0x8a13ea size=5 ops=3 kind=stop
return stop(0x8a13ea,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9049071,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a13ef:
// guest 0x8a13ef size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a13ef,0x4u,0x0u,0xffu,0x1u);
case 0x8a13f2:
// guest 0x8a13f2 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a13f2,0xa6761cu,0x0u);
case 0x8a13fc:
// guest 0x8a13fc size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a13fc,0xa67620u,0x0u);
case 0x8a1406:
// guest 0x8a1406 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a1406,0xa67624u,0x0u);
case 0x8a1410:
// guest 0x8a1410 size=1 ops=3 kind=ret
return ret(m,0x8a1410,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a1420([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1420:
// guest 0x8a1420 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a1420,0xa6764cu);
case 0x8a1425:
// guest 0x8a1425 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x8a1425,0x0u,0xffu,0x1u);
case 0x8a1427:
// guest 0x8a1427 size=2 ops=1 kind=branch
return branch(0x0,0x8a143a,0x8a1429,op_JZ_e0d8aa90cf1c04fd(m,0x8a1427));
case 0x8a1429:
// guest 0x8a1429 size=4 ops=17 kind=native
op_ADD_a7ae8f73bfb1c7ac(m,0x8a1429,0x8u,0xffffffffu,0x0u,0xffu,0x1u);
case 0x8a142d:
// guest 0x8a142d size=3 ops=2 kind=native
op_LEA_d62fc997766a306f(m,0x8a142d,0x4u);
case 0x8a1430:
// guest 0x8a1430 size=2 ops=2 kind=branch
return branch(0x0,0x8a143a,0x8a1432,op_JNZ_5ccbdc67fb56dacb(m,0x8a1430));
case 0x8a1432:
// guest 0x8a1432 size=2 ops=2 kind=native
op_MOV_a4890e9ae773f0c7(m,0x8a1432);
case 0x8a1434:
// guest 0x8a1434 size=2 ops=2 kind=native
op_MOV_68e55ef529a9c751(m,0x8a1434);
case 0x8a1436:
// guest 0x8a1436 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x8a1436,0x1u,0x4u);
case 0x8a1438:
// guest 0x8a1438 size=2 ops=4 kind=stop
return stop(0x8a1438,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",8,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9049146,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x8a143a:
// guest 0x8a143a size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a143a,0xa6764cu,0x0u);
case 0x8a1444:
// guest 0x8a1444 size=1 ops=3 kind=ret
return ret(m,0x8a1444,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a1450([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1450:
// guest 0x8a1450 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a1450,0xa676c8u);
case 0x8a1455:
// guest 0x8a1455 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x8a1455,0x0u,0xffu,0x1u);
case 0x8a1457:
// guest 0x8a1457 size=2 ops=1 kind=branch
return branch(0x0,0x8a1462,0x8a1459,op_JZ_e0d8aa90cf1c04fd(m,0x8a1457));
case 0x8a1459:
// guest 0x8a1459 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a1459,0x4u);
case 0x8a145a:
// guest 0x8a145a size=5 ops=3 kind=stop
return stop(0x8a145a,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9049183,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a145f:
// guest 0x8a145f size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a145f,0x4u,0x0u,0xffu,0x1u);
case 0x8a1462:
// guest 0x8a1462 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a1462,0xa676c8u,0x0u);
case 0x8a146c:
// guest 0x8a146c size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a146c,0xa676ccu,0x0u);
case 0x8a1476:
// guest 0x8a1476 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a1476,0xa676d0u,0x0u);
case 0x8a1480:
// guest 0x8a1480 size=1 ops=3 kind=ret
return ret(m,0x8a1480,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a1490([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1490:
// guest 0x8a1490 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a1490,0xa67658u);
case 0x8a1495:
// guest 0x8a1495 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x8a1495,0x0u,0xffu,0x1u);
case 0x8a1497:
// guest 0x8a1497 size=2 ops=1 kind=branch
return branch(0x0,0x8a14a2,0x8a1499,op_JZ_e0d8aa90cf1c04fd(m,0x8a1497));
case 0x8a1499:
// guest 0x8a1499 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a1499,0x4u);
case 0x8a149a:
// guest 0x8a149a size=5 ops=3 kind=stop
return stop(0x8a149a,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9049247,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a149f:
// guest 0x8a149f size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a149f,0x4u,0x0u,0xffu,0x1u);
case 0x8a14a2:
// guest 0x8a14a2 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a14a2,0xa67658u,0x0u);
case 0x8a14ac:
// guest 0x8a14ac size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a14ac,0xa6765cu,0x0u);
case 0x8a14b6:
// guest 0x8a14b6 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a14b6,0xa67660u,0x0u);
case 0x8a14c0:
// guest 0x8a14c0 size=1 ops=3 kind=ret
return ret(m,0x8a14c0,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a14d0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a14d0:
// guest 0x8a14d0 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a14d0,0xa676b0u);
case 0x8a14d5:
// guest 0x8a14d5 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x8a14d5,0x0u,0xffu,0x1u);
case 0x8a14d7:
// guest 0x8a14d7 size=2 ops=1 kind=branch
return branch(0x0,0x8a14e2,0x8a14d9,op_JZ_e0d8aa90cf1c04fd(m,0x8a14d7));
case 0x8a14d9:
// guest 0x8a14d9 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a14d9,0x4u);
case 0x8a14da:
// guest 0x8a14da size=5 ops=3 kind=stop
return stop(0x8a14da,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9049311,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a14df:
// guest 0x8a14df size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a14df,0x4u,0x0u,0xffu,0x1u);
case 0x8a14e2:
// guest 0x8a14e2 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a14e2,0xa676b0u,0x0u);
case 0x8a14ec:
// guest 0x8a14ec size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a14ec,0xa676b4u,0x0u);
case 0x8a14f6:
// guest 0x8a14f6 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a14f6,0xa676b8u,0x0u);
case 0x8a1500:
// guest 0x8a1500 size=1 ops=3 kind=ret
return ret(m,0x8a1500,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a1510([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1510:
// guest 0x8a1510 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a1510,0xa67698u);
case 0x8a1515:
// guest 0x8a1515 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x8a1515,0x0u,0xffu,0x1u);
case 0x8a1517:
// guest 0x8a1517 size=2 ops=1 kind=branch
return branch(0x0,0x8a1522,0x8a1519,op_JZ_e0d8aa90cf1c04fd(m,0x8a1517));
case 0x8a1519:
// guest 0x8a1519 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a1519,0x4u);
case 0x8a151a:
// guest 0x8a151a size=5 ops=3 kind=stop
return stop(0x8a151a,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9049375,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a151f:
// guest 0x8a151f size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a151f,0x4u,0x0u,0xffu,0x1u);
case 0x8a1522:
// guest 0x8a1522 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a1522,0xa67698u,0x0u);
case 0x8a152c:
// guest 0x8a152c size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a152c,0xa6769cu,0x0u);
case 0x8a1536:
// guest 0x8a1536 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a1536,0xa676a0u,0x0u);
case 0x8a1540:
// guest 0x8a1540 size=1 ops=3 kind=ret
return ret(m,0x8a1540,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1550 (entry 0x8a1550)
Transfer fn_008a1550([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1550:
// guest 0x8a1550 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a1550,0x4u);
case 0x8a1551:
// guest 0x8a1551 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a1551,0xa67640u);
case 0x8a1556:
// guest 0x8a1556 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x8a1556,0x0u,0xffu,0x1u);
case 0x8a1558:
// guest 0x8a1558 size=2 ops=1 kind=branch
return branch(0x8a1550,0x8a157e,0x8a155a,op_JZ_e0d8aa90cf1c04fd(m,0x8a1558));
case 0x8a155a:
// guest 0x8a155a size=3 ops=2 kind=native
op_MOV_43c719961485927b(m,0x8a155a);
case 0x8a155d:
// guest 0x8a155d size=6 ops=1 kind=native
op_MOV_8f21430372f5355d(m,0x8a155d,0xa67644u);
case 0x8a1563:
// guest 0x8a1563 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a1563,0x4u);
case 0x8a1564:
// guest 0x8a1564 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x8a1564,0xa6763cu,0x4u);
case 0x8a1569:
// guest 0x8a1569 size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x8a1569,0x4u);
case 0x8a156a:
// guest 0x8a156a size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a156a,0x4u);
case 0x8a156b:
// guest 0x8a156b size=5 ops=3 kind=call
return call(m,0x8a1550,0x8a156b,0x6150f0,0x8a1570);
case 0x8a1570:
// guest 0x8a1570 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a1570,0xa67640u);
case 0x8a1575:
// guest 0x8a1575 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a1575,0x4u);
case 0x8a1576:
// guest 0x8a1576 size=5 ops=3 kind=stop
return stop(0x8a1576,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9049467,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a157b:
// guest 0x8a157b size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a157b,0x14u,0x0u,0xffu,0x1u);
case 0x8a157e:
// guest 0x8a157e size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a157e,0xa67640u,0x0u);
case 0x8a1588:
// guest 0x8a1588 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a1588,0xa67644u,0x0u);
case 0x8a1592:
// guest 0x8a1592 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a1592,0xa67648u,0x0u);
case 0x8a159c:
// guest 0x8a159c size=1 ops=4 kind=native
op_POP_14fcfe732448b21f(m,0x8a159c,0x0u,0x4u);
case 0x8a159d:
// guest 0x8a159d size=1 ops=3 kind=ret
return ret(m,0x8a159d,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a15a0 (entry 0x8a15a0)
Transfer fn_008a15a0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a15a0:
// guest 0x8a15a0 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a15a0,0x4u);
case 0x8a15a1:
// guest 0x8a15a1 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a15a1,0xa67b10u);
case 0x8a15a6:
// guest 0x8a15a6 size=2 ops=2 kind=native
op_MOV_f6b94869d8e0e5b9(m,0x8a15a6);
case 0x8a15a8:
// guest 0x8a15a8 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a15a8,0x4u);
case 0x8a15a9:
// guest 0x8a15a9 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a15a9,0x4u);
case 0x8a15aa:
// guest 0x8a15aa size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x8a15aa,0x8u);
case 0x8a15ae:
// guest 0x8a15ae size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a15ae,0x4u);
case 0x8a15af:
// guest 0x8a15af size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a15af,0xa67b0cu);
case 0x8a15b4:
// guest 0x8a15b4 size=5 ops=3 kind=call
return call(m,0x8a15a0,0x8a15b4,0x61b320,0x8a15b9);
case 0x8a15b9:
// guest 0x8a15b9 size=6 ops=1 kind=native
op_MOV_4b4fc91b977cffc9(m,0x8a15b9,0xa67b10u);
case 0x8a15bf:
// guest 0x8a15bf size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a15bf,0x4u);
case 0x8a15c0:
// guest 0x8a15c0 size=5 ops=3 kind=stop
return stop(0x8a15c0,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9049541,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a15c5:
// guest 0x8a15c5 size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x8a15c5,0x0u,0xffu,0x1u);
case 0x8a15c7:
// guest 0x8a15c7 size=5 ops=1 kind=native
op_MOV_89ffe8f6a817ff77(m,0x8a15c7,0xa67b10u);
case 0x8a15cc:
// guest 0x8a15cc size=5 ops=1 kind=native
op_MOV_89ffe8f6a817ff77(m,0x8a15cc,0xa67b14u);
case 0x8a15d1:
// guest 0x8a15d1 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a15d1,0x8u,0x0u,0xffu,0x1u);
case 0x8a15d4:
// guest 0x8a15d4 size=1 ops=3 kind=ret
return ret(m,0x8a15d4,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a15e0 (entry 0x8a15e0)
Transfer fn_008a15e0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a15e0:
// guest 0x8a15e0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a15e0,0xa67b40u);
case 0x8a15e5:
// guest 0x8a15e5 size=6 ops=1 kind=stop
return stop(0x8a15e5,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a15f0 (entry 0x8a15f0)
Transfer fn_008a15f0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a15f0:
// guest 0x8a15f0 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a15f0,0xa11684u,0x8c63b0u);
case 0x8a15fa:
// guest 0x8a15fa size=1 ops=3 kind=ret
return ret(m,0x8a15fa,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1600 (entry 0x8a1600)
Transfer fn_008a1600([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1600:
// guest 0x8a1600 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1600,0xa67b64u);
case 0x8a1605:
// guest 0x8a1605 size=6 ops=1 kind=stop
return stop(0x8a1605,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1610 (entry 0x8a1610)
Transfer fn_008a1610([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1610:
// guest 0x8a1610 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1610,0xa67b88u);
case 0x8a1615:
// guest 0x8a1615 size=6 ops=1 kind=stop
return stop(0x8a1615,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1620 (entry 0x8a1620)
Transfer fn_008a1620([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1620:
// guest 0x8a1620 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a1620,0xa67bf8u);
case 0x8a1625:
// guest 0x8a1625 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a1625,0x4u);
case 0x8a1626:
// guest 0x8a1626 size=6 ops=4 kind=stop
return stop(0x8a1626,"CALL","import:KERNEL32.dll!CloseHandle"); // [["COPY",["unique",388864,4],[["ram",9060600,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9049644,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x8a162c:
// guest 0x8a162c size=1 ops=3 kind=ret
return ret(m,0x8a162c,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a1630([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1630:
// guest 0x8a1630 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1630,0xa67bc0u);
case 0x8a1635:
// guest 0x8a1635 size=6 ops=1 kind=stop
return stop(0x8a1635,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1640 (entry 0x8a1640)
Transfer fn_008a1640([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1640:
// guest 0x8a1640 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a1640,0xa67becu);
case 0x8a1645:
// guest 0x8a1645 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x8a1645,0x0u,0xffu,0x1u);
case 0x8a1647:
// guest 0x8a1647 size=2 ops=1 kind=branch
return branch(0x8a1640,0x8a1652,0x8a1649,op_JZ_e0d8aa90cf1c04fd(m,0x8a1647));
case 0x8a1649:
// guest 0x8a1649 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a1649,0x4u);
case 0x8a164a:
// guest 0x8a164a size=5 ops=3 kind=stop
return stop(0x8a164a,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9049679,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a164f:
// guest 0x8a164f size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a164f,0x4u,0x0u,0xffu,0x1u);
case 0x8a1652:
// guest 0x8a1652 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a1652,0xa67becu,0x0u);
case 0x8a165c:
// guest 0x8a165c size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a165c,0xa67bf0u,0x0u);
case 0x8a1666:
// guest 0x8a1666 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a1666,0xa67bf4u,0x0u);
case 0x8a1670:
// guest 0x8a1670 size=1 ops=3 kind=ret
return ret(m,0x8a1670,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a1680([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1680:
// guest 0x8a1680 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1680,0xa67c08u);
case 0x8a1685:
// guest 0x8a1685 size=5 ops=1 kind=stop
return stop(0x8a1685,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",6434624,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1690 (entry 0x8a1690)
Transfer fn_008a1690([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1690:
// guest 0x8a1690 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a1690,0xa67c58u);
case 0x8a1695:
// guest 0x8a1695 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x8a1695,0x0u,0xffu,0x1u);
case 0x8a1697:
// guest 0x8a1697 size=2 ops=1 kind=branch
return branch(0x8a1690,0x8a16af,0x8a1699,op_JZ_e0d8aa90cf1c04fd(m,0x8a1697));
case 0x8a1699:
// guest 0x8a1699 size=4 ops=17 kind=native
op_ADD_a7ae8f73bfb1c7ac(m,0x8a1699,0x4u,0xffffffffu,0x0u,0xffu,0x1u);
case 0x8a169d:
// guest 0x8a169d size=2 ops=1 kind=native
op_MOV_c06c291ceeb25a29(m,0x8a169d);
case 0x8a169f:
// guest 0x8a169f size=3 ops=9 kind=native
op_ADD_dd995dc59bd2daeb(m,0x8a169f,0x4u,0x0u,0xffu,0x1u);
case 0x8a16a2:
// guest 0x8a16a2 size=3 ops=11 kind=native
op_CMP_c3abce8883c3a824(m,0x8a16a2,0x0u,0xffu,0x1u);
case 0x8a16a5:
// guest 0x8a16a5 size=2 ops=2 kind=branch
return branch(0x8a1690,0x8a16af,0x8a16a7,op_JNZ_5ccbdc67fb56dacb(m,0x8a16a5));
case 0x8a16a7:
// guest 0x8a16a7 size=2 ops=2 kind=native
op_MOV_a4890e9ae773f0c7(m,0x8a16a7);
case 0x8a16a9:
// guest 0x8a16a9 size=2 ops=2 kind=native
op_MOV_68e55ef529a9c751(m,0x8a16a9);
case 0x8a16ab:
// guest 0x8a16ab size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x8a16ab,0x1u,0x4u);
case 0x8a16ad:
// guest 0x8a16ad size=2 ops=4 kind=stop
return stop(0x8a16ad,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",8,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9049775,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x8a16af:
// guest 0x8a16af size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a16af,0xa67c58u,0x0u);
case 0x8a16b9:
// guest 0x8a16b9 size=1 ops=3 kind=ret
return ret(m,0x8a16b9,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a16c0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a16c0:
// guest 0x8a16c0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a16c0,0xa67c78u);
case 0x8a16c5:
// guest 0x8a16c5 size=6 ops=1 kind=stop
return stop(0x8a16c5,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a16d0 (entry 0x8a16d0)
Transfer fn_008a16d0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a16d0:
// guest 0x8a16d0 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x8a16d0,0x4055b0u,0x4u);
case 0x8a16d5:
// guest 0x8a16d5 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x8a16d5,0x10fu,0x4u);
case 0x8a16da:
// guest 0x8a16da size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x8a16da,0x8u,0x4u);
case 0x8a16dc:
// guest 0x8a16dc size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x8a16dc,0xa68920u,0x4u);
case 0x8a16e1:
// guest 0x8a16e1 size=5 ops=3 kind=call
return call(m,0x8a16d0,0x8a16e1,0x695149,0x8a16e6);
case 0x8a16e6:
// guest 0x8a16e6 size=1 ops=3 kind=ret
return ret(m,0x8a16e6,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a16f0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a16f0:
// guest 0x8a16f0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a16f0,0xa69198u);
case 0x8a16f5:
// guest 0x8a16f5 size=5 ops=1 kind=stop
return stop(0x8a16f5,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",6920288,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1700 (entry 0x8a1700)
Transfer fn_008a1700([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1700:
// guest 0x8a1700 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a1700,0x4u);
case 0x8a1701:
// guest 0x8a1701 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a1701,0xa691d8u);
case 0x8a1706:
// guest 0x8a1706 size=2 ops=2 kind=native
op_MOV_f6b94869d8e0e5b9(m,0x8a1706);
case 0x8a1708:
// guest 0x8a1708 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a1708,0x4u);
case 0x8a1709:
// guest 0x8a1709 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a1709,0x4u);
case 0x8a170a:
// guest 0x8a170a size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x8a170a,0x8u);
case 0x8a170e:
// guest 0x8a170e size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a170e,0x4u);
case 0x8a170f:
// guest 0x8a170f size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a170f,0xa691d4u);
case 0x8a1714:
// guest 0x8a1714 size=5 ops=3 kind=call
return call(m,0x8a1700,0x8a1714,0x62da40,0x8a1719);
case 0x8a1719:
// guest 0x8a1719 size=6 ops=1 kind=native
op_MOV_4b4fc91b977cffc9(m,0x8a1719,0xa691d8u);
case 0x8a171f:
// guest 0x8a171f size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a171f,0x4u);
case 0x8a1720:
// guest 0x8a1720 size=5 ops=3 kind=stop
return stop(0x8a1720,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9049893,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a1725:
// guest 0x8a1725 size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x8a1725,0x0u,0xffu,0x1u);
case 0x8a1727:
// guest 0x8a1727 size=5 ops=1 kind=native
op_MOV_89ffe8f6a817ff77(m,0x8a1727,0xa691d8u);
case 0x8a172c:
// guest 0x8a172c size=5 ops=1 kind=native
op_MOV_89ffe8f6a817ff77(m,0x8a172c,0xa691dcu);
case 0x8a1731:
// guest 0x8a1731 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a1731,0x8u,0x0u,0xffu,0x1u);
case 0x8a1734:
// guest 0x8a1734 size=1 ops=3 kind=ret
return ret(m,0x8a1734,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1740 (entry 0x8a1740)
Transfer fn_008a1740([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1740:
// guest 0x8a1740 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1740,0xa691e4u);
case 0x8a1745:
// guest 0x8a1745 size=5 ops=1 kind=branch
return branch(0x656560,0x656560,0x8a174a,op_JMP_ebb78690d83c3fec(m,0x8a1745));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1750 (entry 0x8a1750)
Transfer fn_008a1750([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1750:
// guest 0x8a1750 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1750,0xa693ccu);
case 0x8a1755:
// guest 0x8a1755 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a175a,op_JMP_ebb78690d83c3fec(m,0x8a1755));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1760 (entry 0x8a1760)
Transfer fn_008a1760([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1760:
// guest 0x8a1760 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1760,0xa694acu);
case 0x8a1765:
// guest 0x8a1765 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a176a,op_JMP_ebb78690d83c3fec(m,0x8a1765));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1770 (entry 0x8a1770)
Transfer fn_008a1770([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1770:
// guest 0x8a1770 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1770,0xa6952cu);
case 0x8a1775:
// guest 0x8a1775 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a177a,op_JMP_ebb78690d83c3fec(m,0x8a1775));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1780 (entry 0x8a1780)
Transfer fn_008a1780([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1780:
// guest 0x8a1780 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1780,0xa11df0u);
case 0x8a1785:
// guest 0x8a1785 size=5 ops=1 kind=branch
return branch(0x633930,0x633930,0x8a178a,op_JMP_ebb78690d83c3fec(m,0x8a1785));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1790 (entry 0x8a1790)
Transfer fn_008a1790([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1790:
// guest 0x8a1790 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1790,0xa11dfcu);
case 0x8a1795:
// guest 0x8a1795 size=5 ops=1 kind=branch
return branch(0x633930,0x633930,0x8a179a,op_JMP_ebb78690d83c3fec(m,0x8a1795));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a17a0 (entry 0x8a17a0)
Transfer fn_008a17a0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a17a0:
// guest 0x8a17a0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a17a0,0xa11e08u);
case 0x8a17a5:
// guest 0x8a17a5 size=5 ops=1 kind=branch
return branch(0x633a90,0x633a90,0x8a17aa,op_JMP_ebb78690d83c3fec(m,0x8a17a5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a17b0 (entry 0x8a17b0)
Transfer fn_008a17b0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a17b0:
// guest 0x8a17b0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a17b0,0xa11e0cu);
case 0x8a17b5:
// guest 0x8a17b5 size=5 ops=1 kind=branch
return branch(0x633c00,0x633c00,0x8a17ba,op_JMP_ebb78690d83c3fec(m,0x8a17b5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a17c0 (entry 0x8a17c0)
Transfer fn_008a17c0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a17c0:
// guest 0x8a17c0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a17c0,0xa11e10u);
case 0x8a17c5:
// guest 0x8a17c5 size=5 ops=1 kind=branch
return branch(0x633db0,0x633db0,0x8a17ca,op_JMP_ebb78690d83c3fec(m,0x8a17c5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a17d0 (entry 0x8a17d0)
Transfer fn_008a17d0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a17d0:
// guest 0x8a17d0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a17d0,0xa69558u);
case 0x8a17d5:
// guest 0x8a17d5 size=5 ops=1 kind=branch
return branch(0x633330,0x633330,0x8a17da,op_JMP_ebb78690d83c3fec(m,0x8a17d5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a17e0 (entry 0x8a17e0)
Transfer fn_008a17e0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a17e0:
// guest 0x8a17e0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a17e0,0xa69578u);
case 0x8a17e5:
// guest 0x8a17e5 size=5 ops=1 kind=branch
return branch(0x633420,0x633420,0x8a17ea,op_JMP_ebb78690d83c3fec(m,0x8a17e5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a17f0 (entry 0x8a17f0)
Transfer fn_008a17f0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a17f0:
// guest 0x8a17f0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a17f0,0xa691ecu);
case 0x8a17f5:
// guest 0x8a17f5 size=5 ops=1 kind=branch
return branch(0x633ea0,0x633ea0,0x8a17fa,op_JMP_ebb78690d83c3fec(m,0x8a17f5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1800 (entry 0x8a1800)
Transfer fn_008a1800([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1800:
// guest 0x8a1800 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1800,0xa6920cu);
case 0x8a1805:
// guest 0x8a1805 size=5 ops=1 kind=branch
return branch(0x633f80,0x633f80,0x8a180a,op_JMP_ebb78690d83c3fec(m,0x8a1805));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1810 (entry 0x8a1810)
Transfer fn_008a1810([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1810:
// guest 0x8a1810 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1810,0xa6922cu);
case 0x8a1815:
// guest 0x8a1815 size=5 ops=1 kind=branch
return branch(0x634060,0x634060,0x8a181a,op_JMP_ebb78690d83c3fec(m,0x8a1815));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1820 (entry 0x8a1820)
Transfer fn_008a1820([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1820:
// guest 0x8a1820 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1820,0xa6924cu);
case 0x8a1825:
// guest 0x8a1825 size=5 ops=1 kind=branch
return branch(0x634140,0x634140,0x8a182a,op_JMP_ebb78690d83c3fec(m,0x8a1825));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1830 (entry 0x8a1830)
Transfer fn_008a1830([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1830:
// guest 0x8a1830 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1830,0xa6926cu);
case 0x8a1835:
// guest 0x8a1835 size=5 ops=1 kind=branch
return branch(0x634220,0x634220,0x8a183a,op_JMP_ebb78690d83c3fec(m,0x8a1835));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1840 (entry 0x8a1840)
Transfer fn_008a1840([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1840:
// guest 0x8a1840 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1840,0xa6928cu);
case 0x8a1845:
// guest 0x8a1845 size=5 ops=1 kind=branch
return branch(0x634300,0x634300,0x8a184a,op_JMP_ebb78690d83c3fec(m,0x8a1845));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1850 (entry 0x8a1850)
Transfer fn_008a1850([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1850:
// guest 0x8a1850 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1850,0xa692acu);
case 0x8a1855:
// guest 0x8a1855 size=5 ops=1 kind=branch
return branch(0x6343e0,0x6343e0,0x8a185a,op_JMP_ebb78690d83c3fec(m,0x8a1855));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1860 (entry 0x8a1860)
Transfer fn_008a1860([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1860:
// guest 0x8a1860 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1860,0xa692ccu);
case 0x8a1865:
// guest 0x8a1865 size=5 ops=1 kind=branch
return branch(0x6344c0,0x6344c0,0x8a186a,op_JMP_ebb78690d83c3fec(m,0x8a1865));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1870 (entry 0x8a1870)
Transfer fn_008a1870([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1870:
// guest 0x8a1870 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1870,0xa692ecu);
case 0x8a1875:
// guest 0x8a1875 size=5 ops=1 kind=branch
return branch(0x6345a0,0x6345a0,0x8a187a,op_JMP_ebb78690d83c3fec(m,0x8a1875));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1880 (entry 0x8a1880)
Transfer fn_008a1880([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1880:
// guest 0x8a1880 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1880,0xa6930cu);
case 0x8a1885:
// guest 0x8a1885 size=5 ops=1 kind=branch
return branch(0x634680,0x634680,0x8a188a,op_JMP_ebb78690d83c3fec(m,0x8a1885));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1890 (entry 0x8a1890)
Transfer fn_008a1890([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1890:
// guest 0x8a1890 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1890,0xa6932cu);
case 0x8a1895:
// guest 0x8a1895 size=5 ops=1 kind=branch
return branch(0x634760,0x634760,0x8a189a,op_JMP_ebb78690d83c3fec(m,0x8a1895));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a18a0 (entry 0x8a18a0)
Transfer fn_008a18a0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a18a0:
// guest 0x8a18a0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a18a0,0xa6934cu);
case 0x8a18a5:
// guest 0x8a18a5 size=5 ops=1 kind=branch
return branch(0x634840,0x634840,0x8a18aa,op_JMP_ebb78690d83c3fec(m,0x8a18a5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a18b0 (entry 0x8a18b0)
Transfer fn_008a18b0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a18b0:
// guest 0x8a18b0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a18b0,0xa6936cu);
case 0x8a18b5:
// guest 0x8a18b5 size=5 ops=1 kind=branch
return branch(0x6349c0,0x6349c0,0x8a18ba,op_JMP_ebb78690d83c3fec(m,0x8a18b5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a18c0 (entry 0x8a18c0)
Transfer fn_008a18c0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a18c0:
// guest 0x8a18c0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a18c0,0xa6938cu);
case 0x8a18c5:
// guest 0x8a18c5 size=5 ops=1 kind=branch
return branch(0x634b50,0x634b50,0x8a18ca,op_JMP_ebb78690d83c3fec(m,0x8a18c5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a18d0 (entry 0x8a18d0)
Transfer fn_008a18d0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a18d0:
// guest 0x8a18d0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a18d0,0xa693acu);
case 0x8a18d5:
// guest 0x8a18d5 size=5 ops=1 kind=branch
return branch(0x634d60,0x634d60,0x8a18da,op_JMP_ebb78690d83c3fec(m,0x8a18d5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a18e0 (entry 0x8a18e0)
Transfer fn_008a18e0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a18e0:
// guest 0x8a18e0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a18e0,0xa6944cu);
case 0x8a18e5:
// guest 0x8a18e5 size=5 ops=1 kind=branch
return branch(0x637040,0x637040,0x8a18ea,op_JMP_ebb78690d83c3fec(m,0x8a18e5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a18f0 (entry 0x8a18f0)
Transfer fn_008a18f0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a18f0:
// guest 0x8a18f0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a18f0,0xa693f8u);
case 0x8a18f5:
// guest 0x8a18f5 size=5 ops=1 kind=branch
return branch(0x6463a0,0x6463a0,0x8a18fa,op_JMP_ebb78690d83c3fec(m,0x8a18f5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1900 (entry 0x8a1900)
Transfer fn_008a1900([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1900:
// guest 0x8a1900 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1900,0xa69458u);
case 0x8a1905:
// guest 0x8a1905 size=5 ops=1 kind=branch
return branch(0x646710,0x646710,0x8a190a,op_JMP_ebb78690d83c3fec(m,0x8a1905));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1910 (entry 0x8a1910)
Transfer fn_008a1910([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1910:
// guest 0x8a1910 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1910,0xa694d8u);
case 0x8a1915:
// guest 0x8a1915 size=5 ops=1 kind=branch
return branch(0x646c10,0x646c10,0x8a191a,op_JMP_ebb78690d83c3fec(m,0x8a1915));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1920 (entry 0x8a1920)
Transfer fn_008a1920([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1920:
// guest 0x8a1920 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1920,0xa69598u);
case 0x8a1925:
// guest 0x8a1925 size=5 ops=1 kind=branch
return branch(0x64e290,0x64e290,0x8a192a,op_JMP_ebb78690d83c3fec(m,0x8a1925));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1930 (entry 0x8a1930)
Transfer fn_008a1930([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1930:
// guest 0x8a1930 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1930,0xa695f4u);
case 0x8a1935:
// guest 0x8a1935 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a193a,op_JMP_ebb78690d83c3fec(m,0x8a1935));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1940 (entry 0x8a1940)
Transfer fn_008a1940([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1940:
// guest 0x8a1940 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1940,0xa69620u);
case 0x8a1945:
// guest 0x8a1945 size=5 ops=1 kind=branch
return branch(0x650140,0x650140,0x8a194a,op_JMP_ebb78690d83c3fec(m,0x8a1945));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1950 (entry 0x8a1950)
Transfer fn_008a1950([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1950:
// guest 0x8a1950 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1950,0xa69678u);
case 0x8a1955:
// guest 0x8a1955 size=5 ops=1 kind=branch
return branch(0x6501d0,0x6501d0,0x8a195a,op_JMP_ebb78690d83c3fec(m,0x8a1955));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a1960([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1960:
// guest 0x8a1960 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1960,0xa69870u);
case 0x8a1965:
// guest 0x8a1965 size=6 ops=1 kind=stop
return stop(0x8a1965,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a1970([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1970:
// guest 0x8a1970 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1970,0xa698a0u);
case 0x8a1975:
// guest 0x8a1975 size=6 ops=1 kind=stop
return stop(0x8a1975,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1980 (entry 0x8a1980)
Transfer fn_008a1980([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1980:
// guest 0x8a1980 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1980,0xa696d8u);
case 0x8a1985:
// guest 0x8a1985 size=5 ops=1 kind=branch
return branch(0x6510d0,0x6510d0,0x8a198a,op_JMP_ebb78690d83c3fec(m,0x8a1985));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1990 (entry 0x8a1990)
Transfer fn_008a1990([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1990:
// guest 0x8a1990 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1990,0xa698c8u);
case 0x8a1995:
// guest 0x8a1995 size=5 ops=1 kind=branch
return branch(0x651b20,0x651b20,0x8a199a,op_JMP_ebb78690d83c3fec(m,0x8a1995));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a19a0 (entry 0x8a19a0)
Transfer fn_008a19a0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a19a0:
// guest 0x8a19a0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a19a0,0xa6991cu);
case 0x8a19a5:
// guest 0x8a19a5 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a19aa,op_JMP_ebb78690d83c3fec(m,0x8a19a5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a19b0 (entry 0x8a19b0)
Transfer fn_008a19b0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a19b0:
// guest 0x8a19b0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a19b0,0xa69948u);
case 0x8a19b5:
// guest 0x8a19b5 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a19ba,op_JMP_ebb78690d83c3fec(m,0x8a19b5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a19c0 (entry 0x8a19c0)
Transfer fn_008a19c0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a19c0:
// guest 0x8a19c0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a19c0,0xa69974u);
case 0x8a19c5:
// guest 0x8a19c5 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a19ca,op_JMP_ebb78690d83c3fec(m,0x8a19c5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a19d0 (entry 0x8a19d0)
Transfer fn_008a19d0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a19d0:
// guest 0x8a19d0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a19d0,0xa699a0u);
case 0x8a19d5:
// guest 0x8a19d5 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a19da,op_JMP_ebb78690d83c3fec(m,0x8a19d5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a19e0 (entry 0x8a19e0)
Transfer fn_008a19e0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a19e0:
// guest 0x8a19e0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a19e0,0xa699ccu);
case 0x8a19e5:
// guest 0x8a19e5 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a19ea,op_JMP_ebb78690d83c3fec(m,0x8a19e5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a19f0 (entry 0x8a19f0)
Transfer fn_008a19f0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a19f0:
// guest 0x8a19f0 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a19f0,0xa69a24u);
case 0x8a19f5:
// guest 0x8a19f5 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x8a19f5,0x0u,0xffu,0x1u);
case 0x8a19f7:
// guest 0x8a19f7 size=2 ops=1 kind=branch
return branch(0x8a19f0,0x8a1a02,0x8a19f9,op_JZ_e0d8aa90cf1c04fd(m,0x8a19f7));
case 0x8a19f9:
// guest 0x8a19f9 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a19f9,0x4u);
case 0x8a19fa:
// guest 0x8a19fa size=5 ops=3 kind=stop
return stop(0x8a19fa,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9050623,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a19ff:
// guest 0x8a19ff size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a19ff,0x4u,0x0u,0xffu,0x1u);
case 0x8a1a02:
// guest 0x8a1a02 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a1a02,0xa69a24u,0x0u);
case 0x8a1a0c:
// guest 0x8a1a0c size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a1a0c,0xa69a28u,0x0u);
case 0x8a1a16:
// guest 0x8a1a16 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a1a16,0xa69a2cu,0x0u);
case 0x8a1a20:
// guest 0x8a1a20 size=1 ops=3 kind=ret
return ret(m,0x8a1a20,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1a30 (entry 0x8a1a30)
Transfer fn_008a1a30([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1a30:
// guest 0x8a1a30 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a1a30,0xa69a0cu);
case 0x8a1a35:
// guest 0x8a1a35 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x8a1a35,0x4u);
case 0x8a1a36:
// guest 0x8a1a36 size=2 ops=9 kind=native
op_XOR_bad1329b5002a278(m,0x8a1a36,0x0u,0xffu,0x1u);
case 0x8a1a38:
// guest 0x8a1a38 size=2 ops=10 kind=native
op_CMP_4ca3d05958c36914(m,0x8a1a38,0x0u,0xffu,0x1u);
case 0x8a1a3a:
// guest 0x8a1a3a size=2 ops=1 kind=branch
return branch(0x8a1a30,0x8a1a45,0x8a1a3c,op_JZ_e0d8aa90cf1c04fd(m,0x8a1a3a));
case 0x8a1a3c:
// guest 0x8a1a3c size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a1a3c,0x4u);
case 0x8a1a3d:
// guest 0x8a1a3d size=5 ops=3 kind=stop
return stop(0x8a1a3d,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9050690,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a1a42:
// guest 0x8a1a42 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a1a42,0x4u,0x0u,0xffu,0x1u);
case 0x8a1a45:
// guest 0x8a1a45 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1a45,0xa699fcu);
case 0x8a1a4a:
// guest 0x8a1a4a size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a1a4a,0xa69a0cu);
case 0x8a1a50:
// guest 0x8a1a50 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a1a50,0xa69a10u);
case 0x8a1a56:
// guest 0x8a1a56 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a1a56,0xa69a14u);
case 0x8a1a5c:
// guest 0x8a1a5c size=5 ops=3 kind=call
return call(m,0x8a1a30,0x8a1a5c,0x7dd450,0x8a1a61);
case 0x8a1a61:
// guest 0x8a1a61 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a1a61,0xa69a00u);
case 0x8a1a66:
// guest 0x8a1a66 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a1a66,0x4u);
case 0x8a1a67:
// guest 0x8a1a67 size=5 ops=3 kind=stop
return stop(0x8a1a67,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9050732,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a1a6c:
// guest 0x8a1a6c size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a1a6c,0x4u,0x0u,0xffu,0x1u);
case 0x8a1a6f:
// guest 0x8a1a6f size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a1a6f,0xa69a00u);
case 0x8a1a75:
// guest 0x8a1a75 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x8a1a75,0x0u,0x4u);
case 0x8a1a76:
// guest 0x8a1a76 size=1 ops=3 kind=ret
return ret(m,0x8a1a76,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1a80 (entry 0x8a1a80)
Transfer fn_008a1a80([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1a80:
// guest 0x8a1a80 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1a80,0xa69a50u);
case 0x8a1a85:
// guest 0x8a1a85 size=6 ops=1 kind=stop
return stop(0x8a1a85,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1a90 (entry 0x8a1a90)
Transfer fn_008a1a90([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1a90:
// guest 0x8a1a90 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1a90,0xa69b2cu);
case 0x8a1a95:
// guest 0x8a1a95 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a1a9a,op_JMP_ebb78690d83c3fec(m,0x8a1a95));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1aa0 (entry 0x8a1aa0)
Transfer fn_008a1aa0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1aa0:
// guest 0x8a1aa0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1aa0,0xa69b94u);
case 0x8a1aa5:
// guest 0x8a1aa5 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a1aaa,op_JMP_ebb78690d83c3fec(m,0x8a1aa5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1ab0 (entry 0x8a1ab0)
Transfer fn_008a1ab0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1ab0:
// guest 0x8a1ab0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1ab0,0xa69c04u);
case 0x8a1ab5:
// guest 0x8a1ab5 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a1aba,op_JMP_ebb78690d83c3fec(m,0x8a1ab5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1ac0 (entry 0x8a1ac0)
Transfer fn_008a1ac0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1ac0:
// guest 0x8a1ac0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1ac0,0xa69ad4u);
case 0x8a1ac5:
// guest 0x8a1ac5 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a1aca,op_JMP_ebb78690d83c3fec(m,0x8a1ac5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1ad0 (entry 0x8a1ad0)
Transfer fn_008a1ad0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1ad0:
// guest 0x8a1ad0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1ad0,0xa69dacu);
case 0x8a1ad5:
// guest 0x8a1ad5 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a1ada,op_JMP_ebb78690d83c3fec(m,0x8a1ad5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1ae0 (entry 0x8a1ae0)
Transfer fn_008a1ae0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1ae0:
// guest 0x8a1ae0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1ae0,0xa69e14u);
case 0x8a1ae5:
// guest 0x8a1ae5 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a1aea,op_JMP_ebb78690d83c3fec(m,0x8a1ae5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1af0 (entry 0x8a1af0)
Transfer fn_008a1af0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1af0:
// guest 0x8a1af0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1af0,0xa69e7cu);
case 0x8a1af5:
// guest 0x8a1af5 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a1afa,op_JMP_ebb78690d83c3fec(m,0x8a1af5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1b00 (entry 0x8a1b00)
Transfer fn_008a1b00([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1b00:
// guest 0x8a1b00 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1b00,0xa69f04u);
case 0x8a1b05:
// guest 0x8a1b05 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a1b0a,op_JMP_ebb78690d83c3fec(m,0x8a1b05));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1b10 (entry 0x8a1b10)
Transfer fn_008a1b10([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1b10:
// guest 0x8a1b10 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1b10,0xa69f8cu);
case 0x8a1b15:
// guest 0x8a1b15 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a1b1a,op_JMP_ebb78690d83c3fec(m,0x8a1b15));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1b20 (entry 0x8a1b20)
Transfer fn_008a1b20([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1b20:
// guest 0x8a1b20 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1b20,0xa69ff4u);
case 0x8a1b25:
// guest 0x8a1b25 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a1b2a,op_JMP_ebb78690d83c3fec(m,0x8a1b25));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1b30 (entry 0x8a1b30)
Transfer fn_008a1b30([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1b30:
// guest 0x8a1b30 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1b30,0xa6a07cu);
case 0x8a1b35:
// guest 0x8a1b35 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a1b3a,op_JMP_ebb78690d83c3fec(m,0x8a1b35));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1b40 (entry 0x8a1b40)
Transfer fn_008a1b40([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1b40:
// guest 0x8a1b40 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1b40,0xa6a13cu);
case 0x8a1b45:
// guest 0x8a1b45 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a1b4a,op_JMP_ebb78690d83c3fec(m,0x8a1b45));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1b50 (entry 0x8a1b50)
Transfer fn_008a1b50([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1b50:
// guest 0x8a1b50 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1b50,0xa69cd4u);
case 0x8a1b55:
// guest 0x8a1b55 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a1b5a,op_JMP_ebb78690d83c3fec(m,0x8a1b55));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1b60 (entry 0x8a1b60)
Transfer fn_008a1b60([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1b60:
// guest 0x8a1b60 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1b60,0xa6ab0cu);
case 0x8a1b65:
// guest 0x8a1b65 size=5 ops=1 kind=branch
return branch(0x65d1c0,0x65d1c0,0x8a1b6a,op_JMP_ebb78690d83c3fec(m,0x8a1b65));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1b70 (entry 0x8a1b70)
Transfer fn_008a1b70([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1b70:
// guest 0x8a1b70 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1b70,0xa6ab2cu);
case 0x8a1b75:
// guest 0x8a1b75 size=5 ops=1 kind=branch
return branch(0x65d160,0x65d160,0x8a1b7a,op_JMP_ebb78690d83c3fec(m,0x8a1b75));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1b80 (entry 0x8a1b80)
Transfer fn_008a1b80([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1b80:
// guest 0x8a1b80 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x8a1b80,0x43b810u,0x4u);
case 0x8a1b85:
// guest 0x8a1b85 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x8a1b85,0x3fu,0x4u);
case 0x8a1b87:
// guest 0x8a1b87 size=2 ops=3 kind=native
op_PUSH_31da19997186bf0e(m,0x8a1b87,0x4u);
case 0x8a1b89:
// guest 0x8a1b89 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x8a1b89,0xa6a150u,0x4u);
case 0x8a1b8e:
// guest 0x8a1b8e size=5 ops=3 kind=call
return call(m,0x8a1b80,0x8a1b8e,0x695149,0x8a1b93);
case 0x8a1b93:
// guest 0x8a1b93 size=1 ops=3 kind=ret
return ret(m,0x8a1b93,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1ba0 (entry 0x8a1ba0)
Transfer fn_008a1ba0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1ba0:
// guest 0x8a1ba0 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a1ba0,0x4u);
case 0x8a1ba1:
// guest 0x8a1ba1 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a1ba1,0xa69ba8u);
case 0x8a1ba6:
// guest 0x8a1ba6 size=2 ops=2 kind=native
op_MOV_f6b94869d8e0e5b9(m,0x8a1ba6);
case 0x8a1ba8:
// guest 0x8a1ba8 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a1ba8,0x4u);
case 0x8a1ba9:
// guest 0x8a1ba9 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a1ba9,0x4u);
case 0x8a1baa:
// guest 0x8a1baa size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x8a1baa,0x8u);
case 0x8a1bae:
// guest 0x8a1bae size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a1bae,0x4u);
case 0x8a1baf:
// guest 0x8a1baf size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1baf,0xa69ba4u);
case 0x8a1bb4:
// guest 0x8a1bb4 size=5 ops=3 kind=call
return call(m,0x8a1ba0,0x8a1bb4,0x6693f0,0x8a1bb9);
case 0x8a1bb9:
// guest 0x8a1bb9 size=6 ops=1 kind=native
op_MOV_4b4fc91b977cffc9(m,0x8a1bb9,0xa69ba8u);
case 0x8a1bbf:
// guest 0x8a1bbf size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a1bbf,0x4u);
case 0x8a1bc0:
// guest 0x8a1bc0 size=5 ops=3 kind=stop
return stop(0x8a1bc0,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9051077,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a1bc5:
// guest 0x8a1bc5 size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x8a1bc5,0x0u,0xffu,0x1u);
case 0x8a1bc7:
// guest 0x8a1bc7 size=5 ops=1 kind=native
op_MOV_89ffe8f6a817ff77(m,0x8a1bc7,0xa69ba8u);
case 0x8a1bcc:
// guest 0x8a1bcc size=5 ops=1 kind=native
op_MOV_89ffe8f6a817ff77(m,0x8a1bcc,0xa69bacu);
case 0x8a1bd1:
// guest 0x8a1bd1 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a1bd1,0x8u,0x0u,0xffu,0x1u);
case 0x8a1bd4:
// guest 0x8a1bd4 size=1 ops=3 kind=ret
return ret(m,0x8a1bd4,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1be0 (entry 0x8a1be0)
Transfer fn_008a1be0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1be0:
// guest 0x8a1be0 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a1be0,0x4u);
case 0x8a1be1:
// guest 0x8a1be1 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a1be1,0xa69c18u);
case 0x8a1be6:
// guest 0x8a1be6 size=2 ops=2 kind=native
op_MOV_f6b94869d8e0e5b9(m,0x8a1be6);
case 0x8a1be8:
// guest 0x8a1be8 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a1be8,0x4u);
case 0x8a1be9:
// guest 0x8a1be9 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a1be9,0x4u);
case 0x8a1bea:
// guest 0x8a1bea size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x8a1bea,0x8u);
case 0x8a1bee:
// guest 0x8a1bee size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a1bee,0x4u);
case 0x8a1bef:
// guest 0x8a1bef size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1bef,0xa69c14u);
case 0x8a1bf4:
// guest 0x8a1bf4 size=5 ops=3 kind=call
return call(m,0x8a1be0,0x8a1bf4,0x6694b0,0x8a1bf9);
case 0x8a1bf9:
// guest 0x8a1bf9 size=6 ops=1 kind=native
op_MOV_4b4fc91b977cffc9(m,0x8a1bf9,0xa69c18u);
case 0x8a1bff:
// guest 0x8a1bff size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a1bff,0x4u);
case 0x8a1c00:
// guest 0x8a1c00 size=5 ops=3 kind=stop
return stop(0x8a1c00,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9051141,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a1c05:
// guest 0x8a1c05 size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x8a1c05,0x0u,0xffu,0x1u);
case 0x8a1c07:
// guest 0x8a1c07 size=5 ops=1 kind=native
op_MOV_89ffe8f6a817ff77(m,0x8a1c07,0xa69c18u);
case 0x8a1c0c:
// guest 0x8a1c0c size=5 ops=1 kind=native
op_MOV_89ffe8f6a817ff77(m,0x8a1c0c,0xa69c1cu);
case 0x8a1c11:
// guest 0x8a1c11 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a1c11,0x8u,0x0u,0xffu,0x1u);
case 0x8a1c14:
// guest 0x8a1c14 size=1 ops=3 kind=ret
return ret(m,0x8a1c14,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1c20 (entry 0x8a1c20)
Transfer fn_008a1c20([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1c20:
// guest 0x8a1c20 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a1c20,0x4u);
case 0x8a1c21:
// guest 0x8a1c21 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a1c21,0xa69c78u);
case 0x8a1c26:
// guest 0x8a1c26 size=2 ops=2 kind=native
op_MOV_f6b94869d8e0e5b9(m,0x8a1c26);
case 0x8a1c28:
// guest 0x8a1c28 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a1c28,0x4u);
case 0x8a1c29:
// guest 0x8a1c29 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a1c29,0x4u);
case 0x8a1c2a:
// guest 0x8a1c2a size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x8a1c2a,0x8u);
case 0x8a1c2e:
// guest 0x8a1c2e size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a1c2e,0x4u);
case 0x8a1c2f:
// guest 0x8a1c2f size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1c2f,0xa69c74u);
case 0x8a1c34:
// guest 0x8a1c34 size=5 ops=3 kind=call
return call(m,0x8a1c20,0x8a1c34,0x669570,0x8a1c39);
case 0x8a1c39:
// guest 0x8a1c39 size=6 ops=1 kind=native
op_MOV_4b4fc91b977cffc9(m,0x8a1c39,0xa69c78u);
case 0x8a1c3f:
// guest 0x8a1c3f size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a1c3f,0x4u);
case 0x8a1c40:
// guest 0x8a1c40 size=5 ops=3 kind=stop
return stop(0x8a1c40,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9051205,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a1c45:
// guest 0x8a1c45 size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x8a1c45,0x0u,0xffu,0x1u);
case 0x8a1c47:
// guest 0x8a1c47 size=5 ops=1 kind=native
op_MOV_89ffe8f6a817ff77(m,0x8a1c47,0xa69c78u);
case 0x8a1c4c:
// guest 0x8a1c4c size=5 ops=1 kind=native
op_MOV_89ffe8f6a817ff77(m,0x8a1c4c,0xa69c7cu);
case 0x8a1c51:
// guest 0x8a1c51 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a1c51,0x8u,0x0u,0xffu,0x1u);
case 0x8a1c54:
// guest 0x8a1c54 size=1 ops=3 kind=ret
return ret(m,0x8a1c54,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a1c60([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1c60:
// guest 0x8a1c60 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x8a1c60,0x4u);
case 0x8a1c61:
// guest 0x8a1c61 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1c61,0xa69ee4u);
case 0x8a1c66:
// guest 0x8a1c66 size=5 ops=3 kind=stop
return stop(0x8a1c66,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9051243,4]]],["CALL",null,[["ram",6712880,4]]]]
case 0x8a1c6b:
// guest 0x8a1c6b size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a1c6b,0xa69ef8u);
case 0x8a1c70:
// guest 0x8a1c70 size=2 ops=9 kind=native
op_XOR_bad1329b5002a278(m,0x8a1c70,0x0u,0xffu,0x1u);
case 0x8a1c72:
// guest 0x8a1c72 size=2 ops=10 kind=native
op_CMP_4ca3d05958c36914(m,0x8a1c72,0x0u,0xffu,0x1u);
case 0x8a1c74:
// guest 0x8a1c74 size=2 ops=1 kind=branch
return branch(0x0,0x8a1c7f,0x8a1c76,op_JZ_e0d8aa90cf1c04fd(m,0x8a1c74));
case 0x8a1c76:
// guest 0x8a1c76 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a1c76,0x4u);
case 0x8a1c77:
// guest 0x8a1c77 size=5 ops=3 kind=stop
return stop(0x8a1c77,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9051260,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a1c7c:
// guest 0x8a1c7c size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a1c7c,0x4u,0x0u,0xffu,0x1u);
case 0x8a1c7f:
// guest 0x8a1c7f size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a1c7f,0xa69ee8u);
case 0x8a1c84:
// guest 0x8a1c84 size=2 ops=10 kind=native
op_CMP_4ca3d05958c36914(m,0x8a1c84,0x0u,0xffu,0x1u);
case 0x8a1c86:
// guest 0x8a1c86 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a1c86,0xa69ef8u);
case 0x8a1c8c:
// guest 0x8a1c8c size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a1c8c,0xa69efcu);
case 0x8a1c92:
// guest 0x8a1c92 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a1c92,0xa69f00u);
case 0x8a1c98:
// guest 0x8a1c98 size=2 ops=1 kind=branch
return branch(0x0,0x8a1ca3,0x8a1c9a,op_JZ_e0d8aa90cf1c04fd(m,0x8a1c98));
case 0x8a1c9a:
// guest 0x8a1c9a size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a1c9a,0x4u);
case 0x8a1c9b:
// guest 0x8a1c9b size=5 ops=3 kind=stop
return stop(0x8a1c9b,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9051296,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a1ca0:
// guest 0x8a1ca0 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a1ca0,0x4u,0x0u,0xffu,0x1u);
case 0x8a1ca3:
// guest 0x8a1ca3 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a1ca3,0xa69ee8u);
case 0x8a1ca9:
// guest 0x8a1ca9 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a1ca9,0xa69eecu);
case 0x8a1caf:
// guest 0x8a1caf size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a1caf,0xa69ef0u);
case 0x8a1cb5:
// guest 0x8a1cb5 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x8a1cb5,0x0u,0x4u);
case 0x8a1cb6:
// guest 0x8a1cb6 size=1 ops=3 kind=ret
return ret(m,0x8a1cb6,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a1cc0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1cc0:
// guest 0x8a1cc0 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x8a1cc0,0x4u);
case 0x8a1cc1:
// guest 0x8a1cc1 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1cc1,0xa69f6cu);
case 0x8a1cc6:
// guest 0x8a1cc6 size=5 ops=3 kind=stop
return stop(0x8a1cc6,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9051339,4]]],["CALL",null,[["ram",6712880,4]]]]
case 0x8a1ccb:
// guest 0x8a1ccb size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a1ccb,0xa69f80u);
case 0x8a1cd0:
// guest 0x8a1cd0 size=2 ops=9 kind=native
op_XOR_bad1329b5002a278(m,0x8a1cd0,0x0u,0xffu,0x1u);
case 0x8a1cd2:
// guest 0x8a1cd2 size=2 ops=10 kind=native
op_CMP_4ca3d05958c36914(m,0x8a1cd2,0x0u,0xffu,0x1u);
case 0x8a1cd4:
// guest 0x8a1cd4 size=2 ops=1 kind=branch
return branch(0x0,0x8a1cdf,0x8a1cd6,op_JZ_e0d8aa90cf1c04fd(m,0x8a1cd4));
case 0x8a1cd6:
// guest 0x8a1cd6 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a1cd6,0x4u);
case 0x8a1cd7:
// guest 0x8a1cd7 size=5 ops=3 kind=stop
return stop(0x8a1cd7,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9051356,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a1cdc:
// guest 0x8a1cdc size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a1cdc,0x4u,0x0u,0xffu,0x1u);
case 0x8a1cdf:
// guest 0x8a1cdf size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a1cdf,0xa69f70u);
case 0x8a1ce4:
// guest 0x8a1ce4 size=2 ops=10 kind=native
op_CMP_4ca3d05958c36914(m,0x8a1ce4,0x0u,0xffu,0x1u);
case 0x8a1ce6:
// guest 0x8a1ce6 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a1ce6,0xa69f80u);
case 0x8a1cec:
// guest 0x8a1cec size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a1cec,0xa69f84u);
case 0x8a1cf2:
// guest 0x8a1cf2 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a1cf2,0xa69f88u);
case 0x8a1cf8:
// guest 0x8a1cf8 size=2 ops=1 kind=branch
return branch(0x0,0x8a1d03,0x8a1cfa,op_JZ_e0d8aa90cf1c04fd(m,0x8a1cf8));
case 0x8a1cfa:
// guest 0x8a1cfa size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a1cfa,0x4u);
case 0x8a1cfb:
// guest 0x8a1cfb size=5 ops=3 kind=stop
return stop(0x8a1cfb,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9051392,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a1d00:
// guest 0x8a1d00 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a1d00,0x4u,0x0u,0xffu,0x1u);
case 0x8a1d03:
// guest 0x8a1d03 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a1d03,0xa69f70u);
case 0x8a1d09:
// guest 0x8a1d09 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a1d09,0xa69f74u);
case 0x8a1d0f:
// guest 0x8a1d0f size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a1d0f,0xa69f78u);
case 0x8a1d15:
// guest 0x8a1d15 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x8a1d15,0x0u,0x4u);
case 0x8a1d16:
// guest 0x8a1d16 size=1 ops=3 kind=ret
return ret(m,0x8a1d16,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a1d20([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1d20:
// guest 0x8a1d20 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x8a1d20,0x4u);
case 0x8a1d21:
// guest 0x8a1d21 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1d21,0xa6a05cu);
case 0x8a1d26:
// guest 0x8a1d26 size=5 ops=3 kind=stop
return stop(0x8a1d26,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9051435,4]]],["CALL",null,[["ram",6712880,4]]]]
case 0x8a1d2b:
// guest 0x8a1d2b size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a1d2b,0xa6a070u);
case 0x8a1d30:
// guest 0x8a1d30 size=2 ops=9 kind=native
op_XOR_bad1329b5002a278(m,0x8a1d30,0x0u,0xffu,0x1u);
case 0x8a1d32:
// guest 0x8a1d32 size=2 ops=10 kind=native
op_CMP_4ca3d05958c36914(m,0x8a1d32,0x0u,0xffu,0x1u);
case 0x8a1d34:
// guest 0x8a1d34 size=2 ops=1 kind=branch
return branch(0x0,0x8a1d3f,0x8a1d36,op_JZ_e0d8aa90cf1c04fd(m,0x8a1d34));
case 0x8a1d36:
// guest 0x8a1d36 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a1d36,0x4u);
case 0x8a1d37:
// guest 0x8a1d37 size=5 ops=3 kind=stop
return stop(0x8a1d37,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9051452,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a1d3c:
// guest 0x8a1d3c size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a1d3c,0x4u,0x0u,0xffu,0x1u);
case 0x8a1d3f:
// guest 0x8a1d3f size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a1d3f,0xa6a060u);
case 0x8a1d44:
// guest 0x8a1d44 size=2 ops=10 kind=native
op_CMP_4ca3d05958c36914(m,0x8a1d44,0x0u,0xffu,0x1u);
case 0x8a1d46:
// guest 0x8a1d46 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a1d46,0xa6a070u);
case 0x8a1d4c:
// guest 0x8a1d4c size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a1d4c,0xa6a074u);
case 0x8a1d52:
// guest 0x8a1d52 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a1d52,0xa6a078u);
case 0x8a1d58:
// guest 0x8a1d58 size=2 ops=1 kind=branch
return branch(0x0,0x8a1d63,0x8a1d5a,op_JZ_e0d8aa90cf1c04fd(m,0x8a1d58));
case 0x8a1d5a:
// guest 0x8a1d5a size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a1d5a,0x4u);
case 0x8a1d5b:
// guest 0x8a1d5b size=5 ops=3 kind=stop
return stop(0x8a1d5b,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9051488,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a1d60:
// guest 0x8a1d60 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a1d60,0x4u,0x0u,0xffu,0x1u);
case 0x8a1d63:
// guest 0x8a1d63 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a1d63,0xa6a060u);
case 0x8a1d69:
// guest 0x8a1d69 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a1d69,0xa6a064u);
case 0x8a1d6f:
// guest 0x8a1d6f size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a1d6f,0xa6a068u);
case 0x8a1d75:
// guest 0x8a1d75 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x8a1d75,0x0u,0x4u);
case 0x8a1d76:
// guest 0x8a1d76 size=1 ops=3 kind=ret
return ret(m,0x8a1d76,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1d80 (entry 0x8a1d80)
Transfer fn_008a1d80([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1d80:
// guest 0x8a1d80 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1d80,0xa69b40u);
case 0x8a1d85:
// guest 0x8a1d85 size=5 ops=1 kind=branch
return branch(0x675ae0,0x675ae0,0x8a1d8a,op_JMP_ebb78690d83c3fec(m,0x8a1d85));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1d90 (entry 0x8a1d90)
Transfer fn_008a1d90([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1d90:
// guest 0x8a1d90 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1d90,0xa69bb0u);
case 0x8a1d95:
// guest 0x8a1d95 size=5 ops=1 kind=branch
return branch(0x675d60,0x675d60,0x8a1d9a,op_JMP_ebb78690d83c3fec(m,0x8a1d95));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1da0 (entry 0x8a1da0)
Transfer fn_008a1da0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1da0:
// guest 0x8a1da0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1da0,0xa69d58u);
case 0x8a1da5:
// guest 0x8a1da5 size=5 ops=1 kind=branch
return branch(0x676660,0x676660,0x8a1daa,op_JMP_ebb78690d83c3fec(m,0x8a1da5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1db0 (entry 0x8a1db0)
Transfer fn_008a1db0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1db0:
// guest 0x8a1db0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1db0,0xa69dc0u);
case 0x8a1db5:
// guest 0x8a1db5 size=5 ops=1 kind=branch
return branch(0x6768e0,0x6768e0,0x8a1dba,op_JMP_ebb78690d83c3fec(m,0x8a1db5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1dc0 (entry 0x8a1dc0)
Transfer fn_008a1dc0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1dc0:
// guest 0x8a1dc0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1dc0,0xa69e28u);
case 0x8a1dc5:
// guest 0x8a1dc5 size=5 ops=1 kind=branch
return branch(0x676b60,0x676b60,0x8a1dca,op_JMP_ebb78690d83c3fec(m,0x8a1dc5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1dd0 (entry 0x8a1dd0)
Transfer fn_008a1dd0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1dd0:
// guest 0x8a1dd0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1dd0,0xa69e90u);
case 0x8a1dd5:
// guest 0x8a1dd5 size=5 ops=1 kind=branch
return branch(0x676e70,0x676e70,0x8a1dda,op_JMP_ebb78690d83c3fec(m,0x8a1dd5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1de0 (entry 0x8a1de0)
Transfer fn_008a1de0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1de0:
// guest 0x8a1de0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1de0,0xa69f18u);
case 0x8a1de5:
// guest 0x8a1de5 size=5 ops=1 kind=branch
return branch(0x676f00,0x676f00,0x8a1dea,op_JMP_ebb78690d83c3fec(m,0x8a1de5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1df0 (entry 0x8a1df0)
Transfer fn_008a1df0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1df0:
// guest 0x8a1df0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1df0,0xa69fa0u);
case 0x8a1df5:
// guest 0x8a1df5 size=5 ops=1 kind=branch
return branch(0x676f90,0x676f90,0x8a1dfa,op_JMP_ebb78690d83c3fec(m,0x8a1df5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1e00 (entry 0x8a1e00)
Transfer fn_008a1e00([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1e00:
// guest 0x8a1e00 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1e00,0xa6a008u);
case 0x8a1e05:
// guest 0x8a1e05 size=5 ops=1 kind=branch
return branch(0x677310,0x677310,0x8a1e0a,op_JMP_ebb78690d83c3fec(m,0x8a1e05));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1e10 (entry 0x8a1e10)
Transfer fn_008a1e10([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1e10:
// guest 0x8a1e10 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1e10,0xa6a090u);
case 0x8a1e15:
// guest 0x8a1e15 size=5 ops=1 kind=branch
return branch(0x6773a0,0x6773a0,0x8a1e1a,op_JMP_ebb78690d83c3fec(m,0x8a1e15));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1e20 (entry 0x8a1e20)
Transfer fn_008a1e20([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1e20:
// guest 0x8a1e20 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1e20,0xa6a0e8u);
case 0x8a1e25:
// guest 0x8a1e25 size=5 ops=1 kind=branch
return branch(0x677540,0x677540,0x8a1e2a,op_JMP_ebb78690d83c3fec(m,0x8a1e25));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1e30 (entry 0x8a1e30)
Transfer fn_008a1e30([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1e30:
// guest 0x8a1e30 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1e30,0xa6ab50u);
case 0x8a1e35:
// guest 0x8a1e35 size=5 ops=1 kind=branch
return branch(0x67ac50,0x67ac50,0x8a1e3a,op_JMP_ebb78690d83c3fec(m,0x8a1e35));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1e40 (entry 0x8a1e40)
Transfer fn_008a1e40([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1e40:
// guest 0x8a1e40 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1e40,0xa6aa60u);
case 0x8a1e45:
// guest 0x8a1e45 size=5 ops=1 kind=branch
return branch(0x67adf0,0x67adf0,0x8a1e4a,op_JMP_ebb78690d83c3fec(m,0x8a1e45));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1e50 (entry 0x8a1e50)
Transfer fn_008a1e50([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1e50:
// guest 0x8a1e50 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1e50,0xa6aab8u);
case 0x8a1e55:
// guest 0x8a1e55 size=5 ops=1 kind=branch
return branch(0x67ad60,0x67ad60,0x8a1e5a,op_JMP_ebb78690d83c3fec(m,0x8a1e55));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1e60 (entry 0x8a1e60)
Transfer fn_008a1e60([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1e60:
// guest 0x8a1e60 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1e60,0xa69a80u);
case 0x8a1e65:
// guest 0x8a1e65 size=5 ops=1 kind=branch
return branch(0x67af80,0x67af80,0x8a1e6a,op_JMP_ebb78690d83c3fec(m,0x8a1e65));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1e70 (entry 0x8a1e70)
Transfer fn_008a1e70([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1e70:
// guest 0x8a1e70 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1e70,0xa69ad8u);
case 0x8a1e75:
// guest 0x8a1e75 size=5 ops=1 kind=branch
return branch(0x67b010,0x67b010,0x8a1e7a,op_JMP_ebb78690d83c3fec(m,0x8a1e75));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1e80 (entry 0x8a1e80)
Transfer fn_008a1e80([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1e80:
// guest 0x8a1e80 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1e80,0xa69c20u);
case 0x8a1e85:
// guest 0x8a1e85 size=5 ops=1 kind=branch
return branch(0x67b1c0,0x67b1c0,0x8a1e8a,op_JMP_ebb78690d83c3fec(m,0x8a1e85));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1e90 (entry 0x8a1e90)
Transfer fn_008a1e90([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1e90:
// guest 0x8a1e90 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1e90,0xa69c80u);
case 0x8a1e95:
// guest 0x8a1e95 size=5 ops=1 kind=branch
return branch(0x67b250,0x67b250,0x8a1e9a,op_JMP_ebb78690d83c3fec(m,0x8a1e95));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1ea0 (entry 0x8a1ea0)
Transfer fn_008a1ea0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1ea0:
// guest 0x8a1ea0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1ea0,0xa69d00u);
case 0x8a1ea5:
// guest 0x8a1ea5 size=5 ops=1 kind=branch
return branch(0x67b2e0,0x67b2e0,0x8a1eaa,op_JMP_ebb78690d83c3fec(m,0x8a1ea5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1eb0 (entry 0x8a1eb0)
Transfer fn_008a1eb0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1eb0:
// guest 0x8a1eb0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1eb0,0xa6abfcu);
case 0x8a1eb5:
// guest 0x8a1eb5 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a1eba,op_JMP_ebb78690d83c3fec(m,0x8a1eb5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1ec0 (entry 0x8a1ec0)
Transfer fn_008a1ec0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1ec0:
// guest 0x8a1ec0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1ec0,0xa6aba8u);
case 0x8a1ec5:
// guest 0x8a1ec5 size=5 ops=1 kind=branch
return branch(0x686550,0x686550,0x8a1eca,op_JMP_ebb78690d83c3fec(m,0x8a1ec5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1ed0 (entry 0x8a1ed0)
Transfer fn_008a1ed0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1ed0:
// guest 0x8a1ed0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1ed0,0xa6ac10u);
case 0x8a1ed5:
// guest 0x8a1ed5 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a1eda,op_JMP_ebb78690d83c3fec(m,0x8a1ed5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1ee0 (entry 0x8a1ee0)
Transfer fn_008a1ee0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1ee0:
// guest 0x8a1ee0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1ee0,0xa6ac3cu);
case 0x8a1ee5:
// guest 0x8a1ee5 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a1eea,op_JMP_ebb78690d83c3fec(m,0x8a1ee5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1ef0 (entry 0x8a1ef0)
Transfer fn_008a1ef0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1ef0:
// guest 0x8a1ef0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1ef0,0xa6ac68u);
case 0x8a1ef5:
// guest 0x8a1ef5 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a1efa,op_JMP_ebb78690d83c3fec(m,0x8a1ef5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1f00 (entry 0x8a1f00)
Transfer fn_008a1f00([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1f00:
// guest 0x8a1f00 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1f00,0xa6ac94u);
case 0x8a1f05:
// guest 0x8a1f05 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a1f0a,op_JMP_ebb78690d83c3fec(m,0x8a1f05));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1f10 (entry 0x8a1f10)
Transfer fn_008a1f10([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1f10:
// guest 0x8a1f10 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1f10,0xa6acc0u);
case 0x8a1f15:
// guest 0x8a1f15 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a1f1a,op_JMP_ebb78690d83c3fec(m,0x8a1f15));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1f20 (entry 0x8a1f20)
Transfer fn_008a1f20([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1f20:
// guest 0x8a1f20 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1f20,0xa6acecu);
case 0x8a1f25:
// guest 0x8a1f25 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a1f2a,op_JMP_ebb78690d83c3fec(m,0x8a1f25));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1f30 (entry 0x8a1f30)
Transfer fn_008a1f30([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1f30:
// guest 0x8a1f30 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1f30,0xa6ad18u);
case 0x8a1f35:
// guest 0x8a1f35 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a1f3a,op_JMP_ebb78690d83c3fec(m,0x8a1f35));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1f40 (entry 0x8a1f40)
Transfer fn_008a1f40([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1f40:
// guest 0x8a1f40 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1f40,0xa6ad9cu);
case 0x8a1f45:
// guest 0x8a1f45 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a1f4a,op_JMP_ebb78690d83c3fec(m,0x8a1f45));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1f50 (entry 0x8a1f50)
Transfer fn_008a1f50([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1f50:
// guest 0x8a1f50 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1f50,0xa6adacu);
case 0x8a1f55:
// guest 0x8a1f55 size=5 ops=1 kind=branch
return branch(0x688a80,0x688a80,0x8a1f5a,op_JMP_ebb78690d83c3fec(m,0x8a1f55));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1f60 (entry 0x8a1f60)
Transfer fn_008a1f60([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1f60:
// guest 0x8a1f60 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1f60,0xa6ad48u);
case 0x8a1f65:
// guest 0x8a1f65 size=5 ops=1 kind=branch
return branch(0x68a6f0,0x68a6f0,0x8a1f6a,op_JMP_ebb78690d83c3fec(m,0x8a1f65));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1f70 (entry 0x8a1f70)
Transfer fn_008a1f70([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1f70:
// guest 0x8a1f70 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1f70,0xa6add0u);
case 0x8a1f75:
// guest 0x8a1f75 size=5 ops=1 kind=branch
return branch(0x68bbd0,0x68bbd0,0x8a1f7a,op_JMP_ebb78690d83c3fec(m,0x8a1f75));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1f80 (entry 0x8a1f80)
Transfer fn_008a1f80([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1f80:
// guest 0x8a1f80 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1f80,0xa6ae38u);
case 0x8a1f85:
// guest 0x8a1f85 size=5 ops=1 kind=branch
return branch(0x68ce70,0x68ce70,0x8a1f8a,op_JMP_ebb78690d83c3fec(m,0x8a1f85));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1f90 (entry 0x8a1f90)
Transfer fn_008a1f90([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1f90:
// guest 0x8a1f90 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1f90,0xa6ae90u);
case 0x8a1f95:
// guest 0x8a1f95 size=5 ops=1 kind=branch
return branch(0x68e640,0x68e640,0x8a1f9a,op_JMP_ebb78690d83c3fec(m,0x8a1f95));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1fa0 (entry 0x8a1fa0)
Transfer fn_008a1fa0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1fa0:
// guest 0x8a1fa0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1fa0,0xa6aee4u);
case 0x8a1fa5:
// guest 0x8a1fa5 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a1faa,op_JMP_ebb78690d83c3fec(m,0x8a1fa5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1fb0 (entry 0x8a1fb0)
Transfer fn_008a1fb0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1fb0:
// guest 0x8a1fb0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1fb0,0xa6af10u);
case 0x8a1fb5:
// guest 0x8a1fb5 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a1fba,op_JMP_ebb78690d83c3fec(m,0x8a1fb5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1fc0 (entry 0x8a1fc0)
Transfer fn_008a1fc0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1fc0:
// guest 0x8a1fc0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1fc0,0xa6af3cu);
case 0x8a1fc5:
// guest 0x8a1fc5 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a1fca,op_JMP_ebb78690d83c3fec(m,0x8a1fc5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1fd0 (entry 0x8a1fd0)
Transfer fn_008a1fd0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1fd0:
// guest 0x8a1fd0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1fd0,0xa6af6cu);
case 0x8a1fd5:
// guest 0x8a1fd5 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a1fda,op_JMP_ebb78690d83c3fec(m,0x8a1fd5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1fe0 (entry 0x8a1fe0)
Transfer fn_008a1fe0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1fe0:
// guest 0x8a1fe0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1fe0,0xa6af7cu);
case 0x8a1fe5:
// guest 0x8a1fe5 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a1fea,op_JMP_ebb78690d83c3fec(m,0x8a1fe5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a1ff0 (entry 0x8a1ff0)
Transfer fn_008a1ff0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a1ff0:
// guest 0x8a1ff0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a1ff0,0xa6afb8u);
case 0x8a1ff5:
// guest 0x8a1ff5 size=5 ops=1 kind=branch
return branch(0x68fbd0,0x68fbd0,0x8a1ffa,op_JMP_ebb78690d83c3fec(m,0x8a1ff5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2000 (entry 0x8a2000)
Transfer fn_008a2000([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2000:
// guest 0x8a2000 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2000,0xa6b0c4u);
case 0x8a2005:
// guest 0x8a2005 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a200a,op_JMP_ebb78690d83c3fec(m,0x8a2005));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2010 (entry 0x8a2010)
Transfer fn_008a2010([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2010:
// guest 0x8a2010 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a2010,0x4u);
case 0x8a2011:
// guest 0x8a2011 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a2011,0xa6b068u);
case 0x8a2016:
// guest 0x8a2016 size=2 ops=2 kind=native
op_MOV_f6b94869d8e0e5b9(m,0x8a2016);
case 0x8a2018:
// guest 0x8a2018 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a2018,0x4u);
case 0x8a2019:
// guest 0x8a2019 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a2019,0x4u);
case 0x8a201a:
// guest 0x8a201a size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x8a201a,0x8u);
case 0x8a201e:
// guest 0x8a201e size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a201e,0x4u);
case 0x8a201f:
// guest 0x8a201f size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a201f,0xa6b064u);
case 0x8a2024:
// guest 0x8a2024 size=5 ops=3 kind=call
return call(m,0x8a2010,0x8a2024,0x6918b0,0x8a2029);
case 0x8a2029:
// guest 0x8a2029 size=6 ops=1 kind=native
op_MOV_4b4fc91b977cffc9(m,0x8a2029,0xa6b068u);
case 0x8a202f:
// guest 0x8a202f size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a202f,0x4u);
case 0x8a2030:
// guest 0x8a2030 size=5 ops=3 kind=stop
return stop(0x8a2030,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9052213,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a2035:
// guest 0x8a2035 size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x8a2035,0x0u,0xffu,0x1u);
case 0x8a2037:
// guest 0x8a2037 size=5 ops=1 kind=native
op_MOV_89ffe8f6a817ff77(m,0x8a2037,0xa6b068u);
case 0x8a203c:
// guest 0x8a203c size=5 ops=1 kind=native
op_MOV_89ffe8f6a817ff77(m,0x8a203c,0xa6b06cu);
case 0x8a2041:
// guest 0x8a2041 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a2041,0x8u,0x0u,0xffu,0x1u);
case 0x8a2044:
// guest 0x8a2044 size=1 ops=3 kind=ret
return ret(m,0x8a2044,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2050 (entry 0x8a2050)
Transfer fn_008a2050([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2050:
// guest 0x8a2050 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2050,0xa6b010u);
case 0x8a2055:
// guest 0x8a2055 size=5 ops=1 kind=branch
return branch(0x693490,0x693490,0x8a205a,op_JMP_ebb78690d83c3fec(m,0x8a2055));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2060 (entry 0x8a2060)
Transfer fn_008a2060([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2060:
// guest 0x8a2060 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2060,0xa6b070u);
case 0x8a2065:
// guest 0x8a2065 size=5 ops=1 kind=branch
return branch(0x693600,0x693600,0x8a206a,op_JMP_ebb78690d83c3fec(m,0x8a2065));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2070 (entry 0x8a2070)
Transfer fn_008a2070([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2070:
// guest 0x8a2070 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a2070,0xa141c0u,0x8bdf18u);
case 0x8a207a:
// guest 0x8a207a size=1 ops=3 kind=ret
return ret(m,0x8a207a,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a2080([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2080:
// guest 0x8a2080 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a2080,0xa6b438u);
case 0x8a2085:
// guest 0x8a2085 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x8a2085,0x0u,0xffu,0x1u);
case 0x8a2087:
// guest 0x8a2087 size=2 ops=1 kind=branch
return branch(0x0,0x8a2092,0x8a2089,op_JZ_e0d8aa90cf1c04fd(m,0x8a2087));
case 0x8a2089:
// guest 0x8a2089 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a2089,0x4u);
case 0x8a208a:
// guest 0x8a208a size=5 ops=3 kind=stop
return stop(0x8a208a,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9052303,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a208f:
// guest 0x8a208f size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a208f,0x4u,0x0u,0xffu,0x1u);
case 0x8a2092:
// guest 0x8a2092 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a2092,0xa6b438u,0x0u);
case 0x8a209c:
// guest 0x8a209c size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a209c,0xa6b43cu,0x0u);
case 0x8a20a6:
// guest 0x8a20a6 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a20a6,0xa6b440u,0x0u);
case 0x8a20b0:
// guest 0x8a20b0 size=1 ops=3 kind=ret
return ret(m,0x8a20b0,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a20c0 (entry 0x8a20c0)
Transfer fn_008a20c0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a20c0:
// guest 0x8a20c0 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a20c0,0xa6b450u);
case 0x8a20c5:
// guest 0x8a20c5 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x8a20c5,0x0u,0xffu,0x1u);
case 0x8a20c7:
// guest 0x8a20c7 size=2 ops=1 kind=branch
return branch(0x8a20c0,0x8a20d2,0x8a20c9,op_JZ_e0d8aa90cf1c04fd(m,0x8a20c7));
case 0x8a20c9:
// guest 0x8a20c9 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a20c9,0x4u);
case 0x8a20ca:
// guest 0x8a20ca size=5 ops=3 kind=stop
return stop(0x8a20ca,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9052367,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a20cf:
// guest 0x8a20cf size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a20cf,0x4u,0x0u,0xffu,0x1u);
case 0x8a20d2:
// guest 0x8a20d2 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a20d2,0xa6b450u,0x0u);
case 0x8a20dc:
// guest 0x8a20dc size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a20dc,0xa6b454u,0x0u);
case 0x8a20e6:
// guest 0x8a20e6 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a20e6,0xa6b458u,0x0u);
case 0x8a20f0:
// guest 0x8a20f0 size=1 ops=3 kind=ret
return ret(m,0x8a20f0,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2100 (entry 0x8a2100)
Transfer fn_008a2100([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2100:
// guest 0x8a2100 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2100,0xa6b5b0u);
case 0x8a2105:
// guest 0x8a2105 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a210a,op_JMP_ebb78690d83c3fec(m,0x8a2105));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2110 (entry 0x8a2110)
Transfer fn_008a2110([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2110:
// guest 0x8a2110 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2110,0xa6b5dcu);
case 0x8a2115:
// guest 0x8a2115 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a211a,op_JMP_ebb78690d83c3fec(m,0x8a2115));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2120 (entry 0x8a2120)
Transfer fn_008a2120([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2120:
// guest 0x8a2120 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2120,0xa6b608u);
case 0x8a2125:
// guest 0x8a2125 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a212a,op_JMP_ebb78690d83c3fec(m,0x8a2125));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2130 (entry 0x8a2130)
Transfer fn_008a2130([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2130:
// guest 0x8a2130 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2130,0xa6b634u);
case 0x8a2135:
// guest 0x8a2135 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a213a,op_JMP_ebb78690d83c3fec(m,0x8a2135));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2140 (entry 0x8a2140)
Transfer fn_008a2140([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2140:
// guest 0x8a2140 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2140,0xa6b660u);
case 0x8a2145:
// guest 0x8a2145 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a214a,op_JMP_ebb78690d83c3fec(m,0x8a2145));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2150 (entry 0x8a2150)
Transfer fn_008a2150([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2150:
// guest 0x8a2150 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2150,0xa6b68cu);
case 0x8a2155:
// guest 0x8a2155 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a215a,op_JMP_ebb78690d83c3fec(m,0x8a2155));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2160 (entry 0x8a2160)
Transfer fn_008a2160([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2160:
// guest 0x8a2160 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2160,0xa6b6b8u);
case 0x8a2165:
// guest 0x8a2165 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a216a,op_JMP_ebb78690d83c3fec(m,0x8a2165));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2170 (entry 0x8a2170)
Transfer fn_008a2170([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2170:
// guest 0x8a2170 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2170,0xa6b6e4u);
case 0x8a2175:
// guest 0x8a2175 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a217a,op_JMP_ebb78690d83c3fec(m,0x8a2175));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2180 (entry 0x8a2180)
Transfer fn_008a2180([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2180:
// guest 0x8a2180 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2180,0xa6b710u);
case 0x8a2185:
// guest 0x8a2185 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a218a,op_JMP_ebb78690d83c3fec(m,0x8a2185));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2190 (entry 0x8a2190)
Transfer fn_008a2190([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2190:
// guest 0x8a2190 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2190,0xa6b73cu);
case 0x8a2195:
// guest 0x8a2195 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a219a,op_JMP_ebb78690d83c3fec(m,0x8a2195));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a21a0 (entry 0x8a21a0)
Transfer fn_008a21a0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a21a0:
// guest 0x8a21a0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a21a0,0xa6b768u);
case 0x8a21a5:
// guest 0x8a21a5 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a21aa,op_JMP_ebb78690d83c3fec(m,0x8a21a5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a21b0 (entry 0x8a21b0)
Transfer fn_008a21b0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a21b0:
// guest 0x8a21b0 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a21b0,0xa6b5a8u);
case 0x8a21b5:
// guest 0x8a21b5 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x8a21b5,0x0u,0xffu,0x1u);
case 0x8a21b7:
// guest 0x8a21b7 size=2 ops=1 kind=branch
return branch(0x8a21b0,0x8a21cf,0x8a21b9,op_JZ_e0d8aa90cf1c04fd(m,0x8a21b7));
case 0x8a21b9:
// guest 0x8a21b9 size=4 ops=17 kind=native
op_ADD_a7ae8f73bfb1c7ac(m,0x8a21b9,0x4u,0xffffffffu,0x0u,0xffu,0x1u);
case 0x8a21bd:
// guest 0x8a21bd size=2 ops=1 kind=native
op_MOV_c06c291ceeb25a29(m,0x8a21bd);
case 0x8a21bf:
// guest 0x8a21bf size=3 ops=9 kind=native
op_ADD_dd995dc59bd2daeb(m,0x8a21bf,0x4u,0x0u,0xffu,0x1u);
case 0x8a21c2:
// guest 0x8a21c2 size=3 ops=11 kind=native
op_CMP_c3abce8883c3a824(m,0x8a21c2,0x0u,0xffu,0x1u);
case 0x8a21c5:
// guest 0x8a21c5 size=2 ops=2 kind=branch
return branch(0x8a21b0,0x8a21cf,0x8a21c7,op_JNZ_5ccbdc67fb56dacb(m,0x8a21c5));
case 0x8a21c7:
// guest 0x8a21c7 size=2 ops=2 kind=native
op_MOV_a4890e9ae773f0c7(m,0x8a21c7);
case 0x8a21c9:
// guest 0x8a21c9 size=2 ops=2 kind=native
op_MOV_68e55ef529a9c751(m,0x8a21c9);
case 0x8a21cb:
// guest 0x8a21cb size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x8a21cb,0x1u,0x4u);
case 0x8a21cd:
// guest 0x8a21cd size=2 ops=4 kind=stop
return stop(0x8a21cd,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",8,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9052623,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x8a21cf:
// guest 0x8a21cf size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a21cf,0xa6b5a8u,0x0u);
case 0x8a21d9:
// guest 0x8a21d9 size=1 ops=3 kind=ret
return ret(m,0x8a21d9,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a21e0 (entry 0x8a21e0)
Transfer fn_008a21e0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a21e0:
// guest 0x8a21e0 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a21e0,0xa6b5acu);
case 0x8a21e5:
// guest 0x8a21e5 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x8a21e5,0x0u,0xffu,0x1u);
case 0x8a21e7:
// guest 0x8a21e7 size=2 ops=1 kind=branch
return branch(0x8a21e0,0x8a21ff,0x8a21e9,op_JZ_e0d8aa90cf1c04fd(m,0x8a21e7));
case 0x8a21e9:
// guest 0x8a21e9 size=4 ops=17 kind=native
op_ADD_a7ae8f73bfb1c7ac(m,0x8a21e9,0x4u,0xffffffffu,0x0u,0xffu,0x1u);
case 0x8a21ed:
// guest 0x8a21ed size=2 ops=1 kind=native
op_MOV_c06c291ceeb25a29(m,0x8a21ed);
case 0x8a21ef:
// guest 0x8a21ef size=3 ops=9 kind=native
op_ADD_dd995dc59bd2daeb(m,0x8a21ef,0x4u,0x0u,0xffu,0x1u);
case 0x8a21f2:
// guest 0x8a21f2 size=3 ops=11 kind=native
op_CMP_c3abce8883c3a824(m,0x8a21f2,0x0u,0xffu,0x1u);
case 0x8a21f5:
// guest 0x8a21f5 size=2 ops=2 kind=branch
return branch(0x8a21e0,0x8a21ff,0x8a21f7,op_JNZ_5ccbdc67fb56dacb(m,0x8a21f5));
case 0x8a21f7:
// guest 0x8a21f7 size=2 ops=2 kind=native
op_MOV_a4890e9ae773f0c7(m,0x8a21f7);
case 0x8a21f9:
// guest 0x8a21f9 size=2 ops=2 kind=native
op_MOV_68e55ef529a9c751(m,0x8a21f9);
case 0x8a21fb:
// guest 0x8a21fb size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x8a21fb,0x1u,0x4u);
case 0x8a21fd:
// guest 0x8a21fd size=2 ops=4 kind=stop
return stop(0x8a21fd,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",8,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9052671,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x8a21ff:
// guest 0x8a21ff size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a21ff,0xa6b5acu,0x0u);
case 0x8a2209:
// guest 0x8a2209 size=1 ops=3 kind=ret
return ret(m,0x8a2209,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a2210([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2210:
// guest 0x8a2210 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2210,0xa6b480u);
case 0x8a2215:
// guest 0x8a2215 size=5 ops=1 kind=stop
return stop(0x8a2215,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",6933600,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2220 (entry 0x8a2220)
Transfer fn_008a2220([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2220:
// guest 0x8a2220 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2220,0xa6b80cu);
case 0x8a2225:
// guest 0x8a2225 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a222a,op_JMP_ebb78690d83c3fec(m,0x8a2225));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a2230([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2230:
// guest 0x8a2230 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2230,0xa6b798u);
case 0x8a2235:
// guest 0x8a2235 size=6 ops=1 kind=stop
return stop(0x8a2235,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2240 (entry 0x8a2240)
Transfer fn_008a2240([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2240:
// guest 0x8a2240 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2240,0xa6b7b8u);
case 0x8a2245:
// guest 0x8a2245 size=5 ops=1 kind=branch
return branch(0x6a16a0,0x6a16a0,0x8a224a,op_JMP_ebb78690d83c3fec(m,0x8a2245));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a2250([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2250:
// guest 0x8a2250 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2250,0xa6b81cu);
case 0x8a2255:
// guest 0x8a2255 size=5 ops=1 kind=stop
return stop(0x8a2255,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",6955152,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2260 (entry 0x8a2260)
Transfer fn_008a2260([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2260:
// guest 0x8a2260 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2260,0xa6b848u);
case 0x8a2265:
// guest 0x8a2265 size=5 ops=1 kind=branch
return branch(0x7b28e0,0x7b28e0,0x8a226a,op_JMP_ebb78690d83c3fec(m,0x8a2265));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2270 (entry 0x8a2270)
Transfer fn_008a2270([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2270:
// guest 0x8a2270 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2270,0xa6b8e4u);
case 0x8a2275:
// guest 0x8a2275 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a227a,op_JMP_ebb78690d83c3fec(m,0x8a2275));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2280 (entry 0x8a2280)
Transfer fn_008a2280([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2280:
// guest 0x8a2280 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2280,0xa6b954u);
case 0x8a2285:
// guest 0x8a2285 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a228a,op_JMP_ebb78690d83c3fec(m,0x8a2285));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2290 (entry 0x8a2290)
Transfer fn_008a2290([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2290:
// guest 0x8a2290 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2290,0xa6b9fcu);
case 0x8a2295:
// guest 0x8a2295 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a229a,op_JMP_ebb78690d83c3fec(m,0x8a2295));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a22a0 (entry 0x8a22a0)
Transfer fn_008a22a0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a22a0:
// guest 0x8a22a0 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a22a0,0xa6b880u);
case 0x8a22a5:
// guest 0x8a22a5 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x8a22a5,0x0u,0xffu,0x1u);
case 0x8a22a7:
// guest 0x8a22a7 size=2 ops=1 kind=branch
return branch(0x8a22a0,0x8a22bf,0x8a22a9,op_JZ_e0d8aa90cf1c04fd(m,0x8a22a7));
case 0x8a22a9:
// guest 0x8a22a9 size=4 ops=17 kind=native
op_ADD_a7ae8f73bfb1c7ac(m,0x8a22a9,0x4u,0xffffffffu,0x0u,0xffu,0x1u);
case 0x8a22ad:
// guest 0x8a22ad size=2 ops=1 kind=native
op_MOV_c06c291ceeb25a29(m,0x8a22ad);
case 0x8a22af:
// guest 0x8a22af size=3 ops=9 kind=native
op_ADD_dd995dc59bd2daeb(m,0x8a22af,0x4u,0x0u,0xffu,0x1u);
case 0x8a22b2:
// guest 0x8a22b2 size=3 ops=11 kind=native
op_CMP_c3abce8883c3a824(m,0x8a22b2,0x0u,0xffu,0x1u);
case 0x8a22b5:
// guest 0x8a22b5 size=2 ops=2 kind=branch
return branch(0x8a22a0,0x8a22bf,0x8a22b7,op_JNZ_5ccbdc67fb56dacb(m,0x8a22b5));
case 0x8a22b7:
// guest 0x8a22b7 size=2 ops=2 kind=native
op_MOV_a4890e9ae773f0c7(m,0x8a22b7);
case 0x8a22b9:
// guest 0x8a22b9 size=2 ops=2 kind=native
op_MOV_68e55ef529a9c751(m,0x8a22b9);
case 0x8a22bb:
// guest 0x8a22bb size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x8a22bb,0x1u,0x4u);
case 0x8a22bd:
// guest 0x8a22bd size=2 ops=4 kind=stop
return stop(0x8a22bd,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",8,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9052863,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x8a22bf:
// guest 0x8a22bf size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a22bf,0xa6b880u,0x0u);
case 0x8a22c9:
// guest 0x8a22c9 size=1 ops=3 kind=ret
return ret(m,0x8a22c9,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a22d0 (entry 0x8a22d0)
Transfer fn_008a22d0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a22d0:
// guest 0x8a22d0 size=6 ops=1 kind=native
op_MOV_4b4fc91b977cffc9(m,0x8a22d0,0xa6b86cu);
case 0x8a22d6:
// guest 0x8a22d6 size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x8a22d6,0x4u);
case 0x8a22d7:
// guest 0x8a22d7 size=2 ops=9 kind=native
op_XOR_d9ea3496ba8ea4db(m,0x8a22d7,0x0u,0xffu,0x1u);
case 0x8a22d9:
// guest 0x8a22d9 size=2 ops=10 kind=native
op_CMP_a62fbe3e0c9981b4(m,0x8a22d9,0x0u,0xffu,0x1u);
case 0x8a22db:
// guest 0x8a22db size=2 ops=1 kind=branch
return branch(0x8a22d0,0x8a2301,0x8a22dd,op_JZ_e0d8aa90cf1c04fd(m,0x8a22db));
case 0x8a22dd:
// guest 0x8a22dd size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x8a22dd,0x4u);
case 0x8a22de:
// guest 0x8a22de size=2 ops=1 kind=native
op_MOV_c1e3757a356c3fe9(m,0x8a22de);
case 0x8a22e0:
// guest 0x8a22e0 size=5 ops=3 kind=call
return call(m,0x8a22d0,0x8a22e0,0x401ae0,0x8a22e5);
case 0x8a22e5:
// guest 0x8a22e5 size=3 ops=10 kind=native
op_CMP_1862b5c6bcf903c7(m,0x8a22e5,0x1u,0x0u,0xffu);
case 0x8a22e8:
// guest 0x8a22e8 size=2 ops=2 kind=branch
return branch(0x8a22d0,0x8a22f8,0x8a22ea,op_JNZ_5ccbdc67fb56dacb(m,0x8a22e8));
case 0x8a22ea:
// guest 0x8a22ea size=2 ops=10 kind=native
op_CMP_bea26669a9e3832e(m,0x8a22ea,0x0u,0xffu,0x1u);
case 0x8a22ec:
// guest 0x8a22ec size=2 ops=1 kind=branch
return branch(0x8a22d0,0x8a22f8,0x8a22ee,op_JZ_e0d8aa90cf1c04fd(m,0x8a22ec));
case 0x8a22ee:
// guest 0x8a22ee size=2 ops=2 kind=native
op_MOV_26f86c357500c848(m,0x8a22ee);
case 0x8a22f0:
// guest 0x8a22f0 size=2 ops=2 kind=native
op_MOV_68e55ef529a9c751(m,0x8a22f0);
case 0x8a22f2:
// guest 0x8a22f2 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x8a22f2,0x1u,0x4u);
case 0x8a22f4:
// guest 0x8a22f4 size=2 ops=1 kind=native
op_MOV_fc4adcc45953c92a(m,0x8a22f4);
case 0x8a22f6:
// guest 0x8a22f6 size=2 ops=4 kind=stop
return stop(0x8a22f6,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",8,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9052920,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x8a22f8:
// guest 0x8a22f8 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x8a22f8,0x0u,0x4u);
case 0x8a22f9:
// guest 0x8a22f9 size=6 ops=1 kind=native
op_MOV_fc3cd5f7ac3928c2(m,0x8a22f9,0xa6b86cu);
case 0x8a22ff:
// guest 0x8a22ff size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x8a22ff,0x0u,0x4u);
case 0x8a2300:
// guest 0x8a2300 size=1 ops=3 kind=ret
return ret(m,0x8a2300,1,0);
case 0x8a2301:
// guest 0x8a2301 size=6 ops=1 kind=native
op_MOV_fc3cd5f7ac3928c2(m,0x8a2301,0xa6b86cu);
case 0x8a2307:
// guest 0x8a2307 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x8a2307,0x0u,0x4u);
case 0x8a2308:
// guest 0x8a2308 size=1 ops=3 kind=ret
return ret(m,0x8a2308,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2310 (entry 0x8a2310)
Transfer fn_008a2310([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2310:
// guest 0x8a2310 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a2310,0xa6b874u);
case 0x8a2315:
// guest 0x8a2315 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x8a2315,0x0u,0xffu,0x1u);
case 0x8a2317:
// guest 0x8a2317 size=2 ops=1 kind=branch
return branch(0x8a2310,0x8a2322,0x8a2319,op_JZ_e0d8aa90cf1c04fd(m,0x8a2317));
case 0x8a2319:
// guest 0x8a2319 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a2319,0x4u);
case 0x8a231a:
// guest 0x8a231a size=5 ops=3 kind=stop
return stop(0x8a231a,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9052959,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a231f:
// guest 0x8a231f size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a231f,0x4u,0x0u,0xffu,0x1u);
case 0x8a2322:
// guest 0x8a2322 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a2322,0xa6b874u,0x0u);
case 0x8a232c:
// guest 0x8a232c size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a232c,0xa6b878u,0x0u);
case 0x8a2336:
// guest 0x8a2336 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a2336,0xa6b87cu,0x0u);
case 0x8a2340:
// guest 0x8a2340 size=1 ops=3 kind=ret
return ret(m,0x8a2340,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a2350([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2350:
// guest 0x8a2350 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x8a2350,0x4u);
case 0x8a2351:
// guest 0x8a2351 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2351,0xa6b964u);
case 0x8a2356:
// guest 0x8a2356 size=5 ops=3 kind=stop
return stop(0x8a2356,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9053019,4]]],["CALL",null,[["ram",6712880,4]]]]
case 0x8a235b:
// guest 0x8a235b size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a235b,0xa6b978u);
case 0x8a2360:
// guest 0x8a2360 size=2 ops=9 kind=native
op_XOR_bad1329b5002a278(m,0x8a2360,0x0u,0xffu,0x1u);
case 0x8a2362:
// guest 0x8a2362 size=2 ops=10 kind=native
op_CMP_4ca3d05958c36914(m,0x8a2362,0x0u,0xffu,0x1u);
case 0x8a2364:
// guest 0x8a2364 size=2 ops=1 kind=branch
return branch(0x0,0x8a236f,0x8a2366,op_JZ_e0d8aa90cf1c04fd(m,0x8a2364));
case 0x8a2366:
// guest 0x8a2366 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a2366,0x4u);
case 0x8a2367:
// guest 0x8a2367 size=5 ops=3 kind=stop
return stop(0x8a2367,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9053036,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a236c:
// guest 0x8a236c size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a236c,0x4u,0x0u,0xffu,0x1u);
case 0x8a236f:
// guest 0x8a236f size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a236f,0xa6b968u);
case 0x8a2374:
// guest 0x8a2374 size=2 ops=10 kind=native
op_CMP_4ca3d05958c36914(m,0x8a2374,0x0u,0xffu,0x1u);
case 0x8a2376:
// guest 0x8a2376 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a2376,0xa6b978u);
case 0x8a237c:
// guest 0x8a237c size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a237c,0xa6b97cu);
case 0x8a2382:
// guest 0x8a2382 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a2382,0xa6b980u);
case 0x8a2388:
// guest 0x8a2388 size=2 ops=1 kind=branch
return branch(0x0,0x8a2393,0x8a238a,op_JZ_e0d8aa90cf1c04fd(m,0x8a2388));
case 0x8a238a:
// guest 0x8a238a size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a238a,0x4u);
case 0x8a238b:
// guest 0x8a238b size=5 ops=3 kind=stop
return stop(0x8a238b,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9053072,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a2390:
// guest 0x8a2390 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a2390,0x4u,0x0u,0xffu,0x1u);
case 0x8a2393:
// guest 0x8a2393 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a2393,0xa6b968u);
case 0x8a2399:
// guest 0x8a2399 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a2399,0xa6b96cu);
case 0x8a239f:
// guest 0x8a239f size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a239f,0xa6b970u);
case 0x8a23a5:
// guest 0x8a23a5 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x8a23a5,0x0u,0x4u);
case 0x8a23a6:
// guest 0x8a23a6 size=1 ops=3 kind=ret
return ret(m,0x8a23a6,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a23b0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a23b0:
// guest 0x8a23b0 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x8a23b0,0x4u);
case 0x8a23b1:
// guest 0x8a23b1 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a23b1,0xa6b984u);
case 0x8a23b6:
// guest 0x8a23b6 size=5 ops=3 kind=stop
return stop(0x8a23b6,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9053115,4]]],["CALL",null,[["ram",6712880,4]]]]
case 0x8a23bb:
// guest 0x8a23bb size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a23bb,0xa6b998u);
case 0x8a23c0:
// guest 0x8a23c0 size=2 ops=9 kind=native
op_XOR_bad1329b5002a278(m,0x8a23c0,0x0u,0xffu,0x1u);
case 0x8a23c2:
// guest 0x8a23c2 size=2 ops=10 kind=native
op_CMP_4ca3d05958c36914(m,0x8a23c2,0x0u,0xffu,0x1u);
case 0x8a23c4:
// guest 0x8a23c4 size=2 ops=1 kind=branch
return branch(0x0,0x8a23cf,0x8a23c6,op_JZ_e0d8aa90cf1c04fd(m,0x8a23c4));
case 0x8a23c6:
// guest 0x8a23c6 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a23c6,0x4u);
case 0x8a23c7:
// guest 0x8a23c7 size=5 ops=3 kind=stop
return stop(0x8a23c7,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9053132,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a23cc:
// guest 0x8a23cc size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a23cc,0x4u,0x0u,0xffu,0x1u);
case 0x8a23cf:
// guest 0x8a23cf size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a23cf,0xa6b988u);
case 0x8a23d4:
// guest 0x8a23d4 size=2 ops=10 kind=native
op_CMP_4ca3d05958c36914(m,0x8a23d4,0x0u,0xffu,0x1u);
case 0x8a23d6:
// guest 0x8a23d6 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a23d6,0xa6b998u);
case 0x8a23dc:
// guest 0x8a23dc size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a23dc,0xa6b99cu);
case 0x8a23e2:
// guest 0x8a23e2 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a23e2,0xa6b9a0u);
case 0x8a23e8:
// guest 0x8a23e8 size=2 ops=1 kind=branch
return branch(0x0,0x8a23f3,0x8a23ea,op_JZ_e0d8aa90cf1c04fd(m,0x8a23e8));
case 0x8a23ea:
// guest 0x8a23ea size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a23ea,0x4u);
case 0x8a23eb:
// guest 0x8a23eb size=5 ops=3 kind=stop
return stop(0x8a23eb,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9053168,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a23f0:
// guest 0x8a23f0 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a23f0,0x4u,0x0u,0xffu,0x1u);
case 0x8a23f3:
// guest 0x8a23f3 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a23f3,0xa6b988u);
case 0x8a23f9:
// guest 0x8a23f9 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a23f9,0xa6b98cu);
case 0x8a23ff:
// guest 0x8a23ff size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a23ff,0xa6b990u);
case 0x8a2405:
// guest 0x8a2405 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x8a2405,0x0u,0x4u);
case 0x8a2406:
// guest 0x8a2406 size=1 ops=3 kind=ret
return ret(m,0x8a2406,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a2410([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2410:
// guest 0x8a2410 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x8a2410,0x4u);
case 0x8a2411:
// guest 0x8a2411 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2411,0xa6b9a4u);
case 0x8a2416:
// guest 0x8a2416 size=5 ops=3 kind=stop
return stop(0x8a2416,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9053211,4]]],["CALL",null,[["ram",6712880,4]]]]
case 0x8a241b:
// guest 0x8a241b size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a241b,0xa6b9b8u);
case 0x8a2420:
// guest 0x8a2420 size=2 ops=9 kind=native
op_XOR_bad1329b5002a278(m,0x8a2420,0x0u,0xffu,0x1u);
case 0x8a2422:
// guest 0x8a2422 size=2 ops=10 kind=native
op_CMP_4ca3d05958c36914(m,0x8a2422,0x0u,0xffu,0x1u);
case 0x8a2424:
// guest 0x8a2424 size=2 ops=1 kind=branch
return branch(0x0,0x8a242f,0x8a2426,op_JZ_e0d8aa90cf1c04fd(m,0x8a2424));
case 0x8a2426:
// guest 0x8a2426 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a2426,0x4u);
case 0x8a2427:
// guest 0x8a2427 size=5 ops=3 kind=stop
return stop(0x8a2427,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9053228,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a242c:
// guest 0x8a242c size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a242c,0x4u,0x0u,0xffu,0x1u);
case 0x8a242f:
// guest 0x8a242f size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a242f,0xa6b9a8u);
case 0x8a2434:
// guest 0x8a2434 size=2 ops=10 kind=native
op_CMP_4ca3d05958c36914(m,0x8a2434,0x0u,0xffu,0x1u);
case 0x8a2436:
// guest 0x8a2436 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a2436,0xa6b9b8u);
case 0x8a243c:
// guest 0x8a243c size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a243c,0xa6b9bcu);
case 0x8a2442:
// guest 0x8a2442 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a2442,0xa6b9c0u);
case 0x8a2448:
// guest 0x8a2448 size=2 ops=1 kind=branch
return branch(0x0,0x8a2453,0x8a244a,op_JZ_e0d8aa90cf1c04fd(m,0x8a2448));
case 0x8a244a:
// guest 0x8a244a size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a244a,0x4u);
case 0x8a244b:
// guest 0x8a244b size=5 ops=3 kind=stop
return stop(0x8a244b,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9053264,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a2450:
// guest 0x8a2450 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a2450,0x4u,0x0u,0xffu,0x1u);
case 0x8a2453:
// guest 0x8a2453 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a2453,0xa6b9a8u);
case 0x8a2459:
// guest 0x8a2459 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a2459,0xa6b9acu);
case 0x8a245f:
// guest 0x8a245f size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a245f,0xa6b9b0u);
case 0x8a2465:
// guest 0x8a2465 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x8a2465,0x0u,0x4u);
case 0x8a2466:
// guest 0x8a2466 size=1 ops=3 kind=ret
return ret(m,0x8a2466,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a2470([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2470:
// guest 0x8a2470 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x8a2470,0x4u);
case 0x8a2471:
// guest 0x8a2471 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2471,0xa6b9d0u);
case 0x8a2476:
// guest 0x8a2476 size=5 ops=3 kind=stop
return stop(0x8a2476,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9053307,4]]],["CALL",null,[["ram",6712880,4]]]]
case 0x8a247b:
// guest 0x8a247b size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a247b,0xa6b9e4u);
case 0x8a2480:
// guest 0x8a2480 size=2 ops=9 kind=native
op_XOR_bad1329b5002a278(m,0x8a2480,0x0u,0xffu,0x1u);
case 0x8a2482:
// guest 0x8a2482 size=2 ops=10 kind=native
op_CMP_4ca3d05958c36914(m,0x8a2482,0x0u,0xffu,0x1u);
case 0x8a2484:
// guest 0x8a2484 size=2 ops=1 kind=branch
return branch(0x0,0x8a248f,0x8a2486,op_JZ_e0d8aa90cf1c04fd(m,0x8a2484));
case 0x8a2486:
// guest 0x8a2486 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a2486,0x4u);
case 0x8a2487:
// guest 0x8a2487 size=5 ops=3 kind=stop
return stop(0x8a2487,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9053324,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a248c:
// guest 0x8a248c size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a248c,0x4u,0x0u,0xffu,0x1u);
case 0x8a248f:
// guest 0x8a248f size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a248f,0xa6b9d4u);
case 0x8a2494:
// guest 0x8a2494 size=2 ops=10 kind=native
op_CMP_4ca3d05958c36914(m,0x8a2494,0x0u,0xffu,0x1u);
case 0x8a2496:
// guest 0x8a2496 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a2496,0xa6b9e4u);
case 0x8a249c:
// guest 0x8a249c size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a249c,0xa6b9e8u);
case 0x8a24a2:
// guest 0x8a24a2 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a24a2,0xa6b9ecu);
case 0x8a24a8:
// guest 0x8a24a8 size=2 ops=1 kind=branch
return branch(0x0,0x8a24b3,0x8a24aa,op_JZ_e0d8aa90cf1c04fd(m,0x8a24a8));
case 0x8a24aa:
// guest 0x8a24aa size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a24aa,0x4u);
case 0x8a24ab:
// guest 0x8a24ab size=5 ops=3 kind=stop
return stop(0x8a24ab,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9053360,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a24b0:
// guest 0x8a24b0 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a24b0,0x4u,0x0u,0xffu,0x1u);
case 0x8a24b3:
// guest 0x8a24b3 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a24b3,0xa6b9d4u);
case 0x8a24b9:
// guest 0x8a24b9 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a24b9,0xa6b9d8u);
case 0x8a24bf:
// guest 0x8a24bf size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a24bf,0xa6b9dcu);
case 0x8a24c5:
// guest 0x8a24c5 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x8a24c5,0x0u,0x4u);
case 0x8a24c6:
// guest 0x8a24c6 size=1 ops=3 kind=ret
return ret(m,0x8a24c6,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a24d0 (entry 0x8a24d0)
Transfer fn_008a24d0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a24d0:
// guest 0x8a24d0 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a24d0,0x4u);
case 0x8a24d1:
// guest 0x8a24d1 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a24d1,0xa6b888u);
case 0x8a24d6:
// guest 0x8a24d6 size=2 ops=2 kind=native
op_MOV_f6b94869d8e0e5b9(m,0x8a24d6);
case 0x8a24d8:
// guest 0x8a24d8 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a24d8,0x4u);
case 0x8a24d9:
// guest 0x8a24d9 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a24d9,0x4u);
case 0x8a24da:
// guest 0x8a24da size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x8a24da,0x8u);
case 0x8a24de:
// guest 0x8a24de size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a24de,0x4u);
case 0x8a24df:
// guest 0x8a24df size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a24df,0xa6b884u);
case 0x8a24e4:
// guest 0x8a24e4 size=5 ops=3 kind=call
return call(m,0x8a24d0,0x8a24e4,0x6a86d0,0x8a24e9);
case 0x8a24e9:
// guest 0x8a24e9 size=6 ops=1 kind=native
op_MOV_4b4fc91b977cffc9(m,0x8a24e9,0xa6b888u);
case 0x8a24ef:
// guest 0x8a24ef size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a24ef,0x4u);
case 0x8a24f0:
// guest 0x8a24f0 size=5 ops=3 kind=stop
return stop(0x8a24f0,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9053429,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a24f5:
// guest 0x8a24f5 size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x8a24f5,0x0u,0xffu,0x1u);
case 0x8a24f7:
// guest 0x8a24f7 size=5 ops=1 kind=native
op_MOV_89ffe8f6a817ff77(m,0x8a24f7,0xa6b888u);
case 0x8a24fc:
// guest 0x8a24fc size=5 ops=1 kind=native
op_MOV_89ffe8f6a817ff77(m,0x8a24fc,0xa6b88cu);
case 0x8a2501:
// guest 0x8a2501 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a2501,0x8u,0x0u,0xffu,0x1u);
case 0x8a2504:
// guest 0x8a2504 size=1 ops=3 kind=ret
return ret(m,0x8a2504,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2510 (entry 0x8a2510)
Transfer fn_008a2510([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2510:
// guest 0x8a2510 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a2510,0x4u);
case 0x8a2511:
// guest 0x8a2511 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a2511,0xa6b8f8u);
case 0x8a2516:
// guest 0x8a2516 size=2 ops=2 kind=native
op_MOV_f6b94869d8e0e5b9(m,0x8a2516);
case 0x8a2518:
// guest 0x8a2518 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a2518,0x4u);
case 0x8a2519:
// guest 0x8a2519 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a2519,0x4u);
case 0x8a251a:
// guest 0x8a251a size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x8a251a,0x8u);
case 0x8a251e:
// guest 0x8a251e size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a251e,0x4u);
case 0x8a251f:
// guest 0x8a251f size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a251f,0xa6b8f4u);
case 0x8a2524:
// guest 0x8a2524 size=5 ops=3 kind=call
return call(m,0x8a2510,0x8a2524,0x6a8790,0x8a2529);
case 0x8a2529:
// guest 0x8a2529 size=6 ops=1 kind=native
op_MOV_4b4fc91b977cffc9(m,0x8a2529,0xa6b8f8u);
case 0x8a252f:
// guest 0x8a252f size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a252f,0x4u);
case 0x8a2530:
// guest 0x8a2530 size=5 ops=3 kind=stop
return stop(0x8a2530,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9053493,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a2535:
// guest 0x8a2535 size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x8a2535,0x0u,0xffu,0x1u);
case 0x8a2537:
// guest 0x8a2537 size=5 ops=1 kind=native
op_MOV_89ffe8f6a817ff77(m,0x8a2537,0xa6b8f8u);
case 0x8a253c:
// guest 0x8a253c size=5 ops=1 kind=native
op_MOV_89ffe8f6a817ff77(m,0x8a253c,0xa6b8fcu);
case 0x8a2541:
// guest 0x8a2541 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a2541,0x8u,0x0u,0xffu,0x1u);
case 0x8a2544:
// guest 0x8a2544 size=1 ops=3 kind=ret
return ret(m,0x8a2544,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2550 (entry 0x8a2550)
Transfer fn_008a2550([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2550:
// guest 0x8a2550 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a2550,0x4u);
case 0x8a2551:
// guest 0x8a2551 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a2551,0xa6b9c8u);
case 0x8a2556:
// guest 0x8a2556 size=2 ops=2 kind=native
op_MOV_f6b94869d8e0e5b9(m,0x8a2556);
case 0x8a2558:
// guest 0x8a2558 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a2558,0x4u);
case 0x8a2559:
// guest 0x8a2559 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a2559,0x4u);
case 0x8a255a:
// guest 0x8a255a size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x8a255a,0x8u);
case 0x8a255e:
// guest 0x8a255e size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a255e,0x4u);
case 0x8a255f:
// guest 0x8a255f size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a255f,0xa6b9c4u);
case 0x8a2564:
// guest 0x8a2564 size=5 ops=3 kind=call
return call(m,0x8a2550,0x8a2564,0x6a84f0,0x8a2569);
case 0x8a2569:
// guest 0x8a2569 size=6 ops=1 kind=native
op_MOV_4b4fc91b977cffc9(m,0x8a2569,0xa6b9c8u);
case 0x8a256f:
// guest 0x8a256f size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a256f,0x4u);
case 0x8a2570:
// guest 0x8a2570 size=5 ops=3 kind=stop
return stop(0x8a2570,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9053557,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a2575:
// guest 0x8a2575 size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x8a2575,0x0u,0xffu,0x1u);
case 0x8a2577:
// guest 0x8a2577 size=5 ops=1 kind=native
op_MOV_89ffe8f6a817ff77(m,0x8a2577,0xa6b9c8u);
case 0x8a257c:
// guest 0x8a257c size=5 ops=1 kind=native
op_MOV_89ffe8f6a817ff77(m,0x8a257c,0xa6b9ccu);
case 0x8a2581:
// guest 0x8a2581 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a2581,0x8u,0x0u,0xffu,0x1u);
case 0x8a2584:
// guest 0x8a2584 size=1 ops=3 kind=ret
return ret(m,0x8a2584,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2590 (entry 0x8a2590)
Transfer fn_008a2590([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2590:
// guest 0x8a2590 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a2590,0x4u);
case 0x8a2591:
// guest 0x8a2591 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a2591,0xa6b9f4u);
case 0x8a2596:
// guest 0x8a2596 size=2 ops=2 kind=native
op_MOV_f6b94869d8e0e5b9(m,0x8a2596);
case 0x8a2598:
// guest 0x8a2598 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a2598,0x4u);
case 0x8a2599:
// guest 0x8a2599 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a2599,0x4u);
case 0x8a259a:
// guest 0x8a259a size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x8a259a,0x8u);
case 0x8a259e:
// guest 0x8a259e size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a259e,0x4u);
case 0x8a259f:
// guest 0x8a259f size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a259f,0xa6b9f0u);
case 0x8a25a4:
// guest 0x8a25a4 size=5 ops=3 kind=call
return call(m,0x8a2590,0x8a25a4,0x6a85b0,0x8a25a9);
case 0x8a25a9:
// guest 0x8a25a9 size=6 ops=1 kind=native
op_MOV_4b4fc91b977cffc9(m,0x8a25a9,0xa6b9f4u);
case 0x8a25af:
// guest 0x8a25af size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a25af,0x4u);
case 0x8a25b0:
// guest 0x8a25b0 size=5 ops=3 kind=stop
return stop(0x8a25b0,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9053621,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a25b5:
// guest 0x8a25b5 size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x8a25b5,0x0u,0xffu,0x1u);
case 0x8a25b7:
// guest 0x8a25b7 size=5 ops=1 kind=native
op_MOV_89ffe8f6a817ff77(m,0x8a25b7,0xa6b9f4u);
case 0x8a25bc:
// guest 0x8a25bc size=5 ops=1 kind=native
op_MOV_89ffe8f6a817ff77(m,0x8a25bc,0xa6b9f8u);
case 0x8a25c1:
// guest 0x8a25c1 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a25c1,0x8u,0x0u,0xffu,0x1u);
case 0x8a25c4:
// guest 0x8a25c4 size=1 ops=3 kind=ret
return ret(m,0x8a25c4,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a25d0 (entry 0x8a25d0)
Transfer fn_008a25d0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a25d0:
// guest 0x8a25d0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a25d0,0xa6b890u);
case 0x8a25d5:
// guest 0x8a25d5 size=5 ops=1 kind=branch
return branch(0x6b0b90,0x6b0b90,0x8a25da,op_JMP_ebb78690d83c3fec(m,0x8a25d5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a25e0 (entry 0x8a25e0)
Transfer fn_008a25e0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a25e0:
// guest 0x8a25e0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a25e0,0xa6b900u);
case 0x8a25e5:
// guest 0x8a25e5 size=5 ops=1 kind=branch
return branch(0x6b0c20,0x6b0c20,0x8a25ea,op_JMP_ebb78690d83c3fec(m,0x8a25e5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a25f0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a25f0:
// guest 0x8a25f0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a25f0,0xa6ba28u);
case 0x8a25f5:
// guest 0x8a25f5 size=5 ops=1 kind=stop
return stop(0x8a25f5,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",6955152,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2600 (entry 0x8a2600)
Transfer fn_008a2600([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2600:
// guest 0x8a2600 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2600,0xa6baccu);
case 0x8a2605:
// guest 0x8a2605 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a260a,op_JMP_ebb78690d83c3fec(m,0x8a2605));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a2610([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2610:
// guest 0x8a2610 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a2610,0xa6bafcu);
case 0x8a2615:
// guest 0x8a2615 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x8a2615,0x0u,0xffu,0x1u);
case 0x8a2617:
// guest 0x8a2617 size=2 ops=1 kind=branch
return branch(0x0,0x8a262f,0x8a2619,op_JZ_e0d8aa90cf1c04fd(m,0x8a2617));
case 0x8a2619:
// guest 0x8a2619 size=4 ops=17 kind=native
op_ADD_a7ae8f73bfb1c7ac(m,0x8a2619,0x4u,0xffffffffu,0x0u,0xffu,0x1u);
case 0x8a261d:
// guest 0x8a261d size=2 ops=1 kind=native
op_MOV_c06c291ceeb25a29(m,0x8a261d);
case 0x8a261f:
// guest 0x8a261f size=3 ops=9 kind=native
op_ADD_dd995dc59bd2daeb(m,0x8a261f,0x4u,0x0u,0xffu,0x1u);
case 0x8a2622:
// guest 0x8a2622 size=3 ops=11 kind=native
op_CMP_c3abce8883c3a824(m,0x8a2622,0x0u,0xffu,0x1u);
case 0x8a2625:
// guest 0x8a2625 size=2 ops=2 kind=branch
return branch(0x0,0x8a262f,0x8a2627,op_JNZ_5ccbdc67fb56dacb(m,0x8a2625));
case 0x8a2627:
// guest 0x8a2627 size=2 ops=2 kind=native
op_MOV_a4890e9ae773f0c7(m,0x8a2627);
case 0x8a2629:
// guest 0x8a2629 size=2 ops=2 kind=native
op_MOV_68e55ef529a9c751(m,0x8a2629);
case 0x8a262b:
// guest 0x8a262b size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x8a262b,0x1u,0x4u);
case 0x8a262d:
// guest 0x8a262d size=2 ops=4 kind=stop
return stop(0x8a262d,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",8,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9053743,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x8a262f:
// guest 0x8a262f size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a262f,0xa6bafcu,0x0u);
case 0x8a2639:
// guest 0x8a2639 size=1 ops=3 kind=ret
return ret(m,0x8a2639,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2640 (entry 0x8a2640)
Transfer fn_008a2640([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2640:
// guest 0x8a2640 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2640,0xa6ba78u);
case 0x8a2645:
// guest 0x8a2645 size=5 ops=1 kind=branch
return branch(0x6b7ed0,0x6b7ed0,0x8a264a,op_JMP_ebb78690d83c3fec(m,0x8a2645));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a2650([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2650:
// guest 0x8a2650 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2650,0xa6badcu);
case 0x8a2655:
// guest 0x8a2655 size=5 ops=1 kind=stop
return stop(0x8a2655,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",6955152,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2660 (entry 0x8a2660)
Transfer fn_008a2660([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2660:
// guest 0x8a2660 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2660,0xa6bb28u);
case 0x8a2665:
// guest 0x8a2665 size=5 ops=1 kind=branch
return branch(0x7b28e0,0x7b28e0,0x8a266a,op_JMP_ebb78690d83c3fec(m,0x8a2665));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a2670([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2670:
// guest 0x8a2670 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2670,0xa6bb04u);
case 0x8a2675:
// guest 0x8a2675 size=6 ops=1 kind=stop
return stop(0x8a2675,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2680 (entry 0x8a2680)
Transfer fn_008a2680([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2680:
// guest 0x8a2680 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2680,0xa6bb4cu);
case 0x8a2685:
// guest 0x8a2685 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a268a,op_JMP_ebb78690d83c3fec(m,0x8a2685));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2690 (entry 0x8a2690)
Transfer fn_008a2690([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2690:
// guest 0x8a2690 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2690,0xa6bb78u);
case 0x8a2695:
// guest 0x8a2695 size=5 ops=1 kind=branch
return branch(0x6ba5d0,0x6ba5d0,0x8a269a,op_JMP_ebb78690d83c3fec(m,0x8a2695));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a26a0 (entry 0x8a26a0)
Transfer fn_008a26a0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a26a0:
// guest 0x8a26a0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a26a0,0xa6bbd0u);
case 0x8a26a5:
// guest 0x8a26a5 size=5 ops=1 kind=branch
return branch(0x7b28e0,0x7b28e0,0x8a26aa,op_JMP_ebb78690d83c3fec(m,0x8a26a5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a26b0 (entry 0x8a26b0)
Transfer fn_008a26b0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a26b0:
// guest 0x8a26b0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a26b0,0xa6bc6cu);
case 0x8a26b5:
// guest 0x8a26b5 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a26ba,op_JMP_ebb78690d83c3fec(m,0x8a26b5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a26c0 (entry 0x8a26c0)
Transfer fn_008a26c0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a26c0:
// guest 0x8a26c0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a26c0,0xa14720u);
case 0x8a26c5:
// guest 0x8a26c5 size=5 ops=1 kind=branch
return branch(0x6bb6f0,0x6bb6f0,0x8a26ca,op_JMP_ebb78690d83c3fec(m,0x8a26c5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a26d0 (entry 0x8a26d0)
Transfer fn_008a26d0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a26d0:
// guest 0x8a26d0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a26d0,0xa14714u);
case 0x8a26d5:
// guest 0x8a26d5 size=5 ops=1 kind=branch
return branch(0x6bb6f0,0x6bb6f0,0x8a26da,op_JMP_ebb78690d83c3fec(m,0x8a26d5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a26e0 (entry 0x8a26e0)
Transfer fn_008a26e0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a26e0:
// guest 0x8a26e0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a26e0,0xa6bbf8u);
case 0x8a26e5:
// guest 0x8a26e5 size=5 ops=1 kind=branch
return branch(0x6bce70,0x6bce70,0x8a26ea,op_JMP_ebb78690d83c3fec(m,0x8a26e5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a26f0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a26f0:
// guest 0x8a26f0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a26f0,0xa6bc4cu);
case 0x8a26f5:
// guest 0x8a26f5 size=5 ops=1 kind=stop
return stop(0x8a26f5,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",6955152,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2700 (entry 0x8a2700)
Transfer fn_008a2700([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2700:
// guest 0x8a2700 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2700,0xa6bd1cu);
case 0x8a2705:
// guest 0x8a2705 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a270a,op_JMP_ebb78690d83c3fec(m,0x8a2705));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2710 (entry 0x8a2710)
Transfer fn_008a2710([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2710:
// guest 0x8a2710 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a2710,0xa6bd4cu);
case 0x8a2715:
// guest 0x8a2715 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x8a2715,0x0u,0xffu,0x1u);
case 0x8a2717:
// guest 0x8a2717 size=2 ops=1 kind=branch
return branch(0x8a2710,0x8a272f,0x8a2719,op_JZ_e0d8aa90cf1c04fd(m,0x8a2717));
case 0x8a2719:
// guest 0x8a2719 size=4 ops=17 kind=native
op_ADD_a7ae8f73bfb1c7ac(m,0x8a2719,0x4u,0xffffffffu,0x0u,0xffu,0x1u);
case 0x8a271d:
// guest 0x8a271d size=2 ops=1 kind=native
op_MOV_c06c291ceeb25a29(m,0x8a271d);
case 0x8a271f:
// guest 0x8a271f size=3 ops=9 kind=native
op_ADD_dd995dc59bd2daeb(m,0x8a271f,0x4u,0x0u,0xffu,0x1u);
case 0x8a2722:
// guest 0x8a2722 size=3 ops=11 kind=native
op_CMP_c3abce8883c3a824(m,0x8a2722,0x0u,0xffu,0x1u);
case 0x8a2725:
// guest 0x8a2725 size=2 ops=2 kind=branch
return branch(0x8a2710,0x8a272f,0x8a2727,op_JNZ_5ccbdc67fb56dacb(m,0x8a2725));
case 0x8a2727:
// guest 0x8a2727 size=2 ops=2 kind=native
op_MOV_a4890e9ae773f0c7(m,0x8a2727);
case 0x8a2729:
// guest 0x8a2729 size=2 ops=2 kind=native
op_MOV_68e55ef529a9c751(m,0x8a2729);
case 0x8a272b:
// guest 0x8a272b size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x8a272b,0x1u,0x4u);
case 0x8a272d:
// guest 0x8a272d size=2 ops=4 kind=stop
return stop(0x8a272d,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",8,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9053999,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x8a272f:
// guest 0x8a272f size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a272f,0xa6bd4cu,0x0u);
case 0x8a2739:
// guest 0x8a2739 size=1 ops=3 kind=ret
return ret(m,0x8a2739,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2740 (entry 0x8a2740)
Transfer fn_008a2740([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2740:
// guest 0x8a2740 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2740,0xa6bcc8u);
case 0x8a2745:
// guest 0x8a2745 size=5 ops=1 kind=branch
return branch(0x6be830,0x6be830,0x8a274a,op_JMP_ebb78690d83c3fec(m,0x8a2745));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a2750([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2750:
// guest 0x8a2750 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2750,0xa6bd2cu);
case 0x8a2755:
// guest 0x8a2755 size=5 ops=1 kind=stop
return stop(0x8a2755,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",6955152,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2760 (entry 0x8a2760)
Transfer fn_008a2760([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2760:
// guest 0x8a2760 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2760,0xa6bdc4u);
case 0x8a2765:
// guest 0x8a2765 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a276a,op_JMP_ebb78690d83c3fec(m,0x8a2765));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2770 (entry 0x8a2770)
Transfer fn_008a2770([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2770:
// guest 0x8a2770 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2770,0xa6bd50u);
case 0x8a2775:
// guest 0x8a2775 size=5 ops=1 kind=branch
return branch(0x6c0240,0x6c0240,0x8a277a,op_JMP_ebb78690d83c3fec(m,0x8a2775));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a2780([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2780:
// guest 0x8a2780 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2780,0xa6bda4u);
case 0x8a2785:
// guest 0x8a2785 size=5 ops=1 kind=stop
return stop(0x8a2785,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",6955152,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2790 (entry 0x8a2790)
Transfer fn_008a2790([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2790:
// guest 0x8a2790 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2790,0xa6be2cu);
case 0x8a2795:
// guest 0x8a2795 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a279a,op_JMP_ebb78690d83c3fec(m,0x8a2795));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a27a0 (entry 0x8a27a0)
Transfer fn_008a27a0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a27a0:
// guest 0x8a27a0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a27a0,0xa6bdd8u);
case 0x8a27a5:
// guest 0x8a27a5 size=5 ops=1 kind=branch
return branch(0x6c1e20,0x6c1e20,0x8a27aa,op_JMP_ebb78690d83c3fec(m,0x8a27a5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a27b0 (entry 0x8a27b0)
Transfer fn_008a27b0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a27b0:
// guest 0x8a27b0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a27b0,0xa6be94u);
case 0x8a27b5:
// guest 0x8a27b5 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a27ba,op_JMP_ebb78690d83c3fec(m,0x8a27b5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a27c0 (entry 0x8a27c0)
Transfer fn_008a27c0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a27c0:
// guest 0x8a27c0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a27c0,0xa6be40u);
case 0x8a27c5:
// guest 0x8a27c5 size=5 ops=1 kind=branch
return branch(0x6c3520,0x6c3520,0x8a27ca,op_JMP_ebb78690d83c3fec(m,0x8a27c5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a27d0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a27d0:
// guest 0x8a27d0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a27d0,0xa6bea4u);
case 0x8a27d5:
// guest 0x8a27d5 size=5 ops=1 kind=stop
return stop(0x8a27d5,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",6955152,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a27e0 (entry 0x8a27e0)
Transfer fn_008a27e0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a27e0:
// guest 0x8a27e0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a27e0,0xa6bf1cu);
case 0x8a27e5:
// guest 0x8a27e5 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a27ea,op_JMP_ebb78690d83c3fec(m,0x8a27e5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a27f0 (entry 0x8a27f0)
Transfer fn_008a27f0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a27f0:
// guest 0x8a27f0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a27f0,0xa6bf84u);
case 0x8a27f5:
// guest 0x8a27f5 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a27fa,op_JMP_ebb78690d83c3fec(m,0x8a27f5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2800 (entry 0x8a2800)
Transfer fn_008a2800([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2800:
// guest 0x8a2800 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2800,0xa6bec8u);
case 0x8a2805:
// guest 0x8a2805 size=5 ops=1 kind=branch
return branch(0x6c65a0,0x6c65a0,0x8a280a,op_JMP_ebb78690d83c3fec(m,0x8a2805));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2810 (entry 0x8a2810)
Transfer fn_008a2810([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2810:
// guest 0x8a2810 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2810,0xa6bf30u);
case 0x8a2815:
// guest 0x8a2815 size=5 ops=1 kind=branch
return branch(0x6c6860,0x6c6860,0x8a281a,op_JMP_ebb78690d83c3fec(m,0x8a2815));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a2820([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2820:
// guest 0x8a2820 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2820,0xa6bf94u);
case 0x8a2825:
// guest 0x8a2825 size=5 ops=1 kind=stop
return stop(0x8a2825,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",7106160,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2830 (entry 0x8a2830)
Transfer fn_008a2830([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2830:
// guest 0x8a2830 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2830,0xa6c00cu);
case 0x8a2835:
// guest 0x8a2835 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a283a,op_JMP_ebb78690d83c3fec(m,0x8a2835));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2840 (entry 0x8a2840)
Transfer fn_008a2840([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2840:
// guest 0x8a2840 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2840,0xa6bfb8u);
case 0x8a2845:
// guest 0x8a2845 size=5 ops=1 kind=branch
return branch(0x6c9010,0x6c9010,0x8a284a,op_JMP_ebb78690d83c3fec(m,0x8a2845));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a2850([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2850:
// guest 0x8a2850 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2850,0xa6c01cu);
case 0x8a2855:
// guest 0x8a2855 size=5 ops=1 kind=stop
return stop(0x8a2855,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",7106160,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2860 (entry 0x8a2860)
Transfer fn_008a2860([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2860:
// guest 0x8a2860 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2860,0xa6c094u);
case 0x8a2865:
// guest 0x8a2865 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a286a,op_JMP_ebb78690d83c3fec(m,0x8a2865));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2870 (entry 0x8a2870)
Transfer fn_008a2870([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2870:
// guest 0x8a2870 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a2870,0x4u);
case 0x8a2871:
// guest 0x8a2871 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a2871,0xa6c0c8u);
case 0x8a2876:
// guest 0x8a2876 size=2 ops=2 kind=native
op_MOV_f6b94869d8e0e5b9(m,0x8a2876);
case 0x8a2878:
// guest 0x8a2878 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a2878,0x4u);
case 0x8a2879:
// guest 0x8a2879 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a2879,0x4u);
case 0x8a287a:
// guest 0x8a287a size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x8a287a,0x8u);
case 0x8a287e:
// guest 0x8a287e size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a287e,0x4u);
case 0x8a287f:
// guest 0x8a287f size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a287f,0xa6c0c4u);
case 0x8a2884:
// guest 0x8a2884 size=5 ops=3 kind=call
return call(m,0x8a2870,0x8a2884,0x6ca900,0x8a2889);
case 0x8a2889:
// guest 0x8a2889 size=6 ops=1 kind=native
op_MOV_4b4fc91b977cffc9(m,0x8a2889,0xa6c0c8u);
case 0x8a288f:
// guest 0x8a288f size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a288f,0x4u);
case 0x8a2890:
// guest 0x8a2890 size=5 ops=3 kind=stop
return stop(0x8a2890,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9054357,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a2895:
// guest 0x8a2895 size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x8a2895,0x0u,0xffu,0x1u);
case 0x8a2897:
// guest 0x8a2897 size=5 ops=1 kind=native
op_MOV_89ffe8f6a817ff77(m,0x8a2897,0xa6c0c8u);
case 0x8a289c:
// guest 0x8a289c size=5 ops=1 kind=native
op_MOV_89ffe8f6a817ff77(m,0x8a289c,0xa6c0ccu);
case 0x8a28a1:
// guest 0x8a28a1 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a28a1,0x8u,0x0u,0xffu,0x1u);
case 0x8a28a4:
// guest 0x8a28a4 size=1 ops=3 kind=ret
return ret(m,0x8a28a4,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a28b0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a28b0:
// guest 0x8a28b0 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x8a28b0,0x4u);
case 0x8a28b1:
// guest 0x8a28b1 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a28b1,0xa6c0a4u);
case 0x8a28b6:
// guest 0x8a28b6 size=5 ops=3 kind=stop
return stop(0x8a28b6,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9054395,4]]],["CALL",null,[["ram",6712880,4]]]]
case 0x8a28bb:
// guest 0x8a28bb size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a28bb,0xa6c0b8u);
case 0x8a28c0:
// guest 0x8a28c0 size=2 ops=9 kind=native
op_XOR_bad1329b5002a278(m,0x8a28c0,0x0u,0xffu,0x1u);
case 0x8a28c2:
// guest 0x8a28c2 size=2 ops=10 kind=native
op_CMP_4ca3d05958c36914(m,0x8a28c2,0x0u,0xffu,0x1u);
case 0x8a28c4:
// guest 0x8a28c4 size=2 ops=1 kind=branch
return branch(0x0,0x8a28cf,0x8a28c6,op_JZ_e0d8aa90cf1c04fd(m,0x8a28c4));
case 0x8a28c6:
// guest 0x8a28c6 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a28c6,0x4u);
case 0x8a28c7:
// guest 0x8a28c7 size=5 ops=3 kind=stop
return stop(0x8a28c7,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9054412,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a28cc:
// guest 0x8a28cc size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a28cc,0x4u,0x0u,0xffu,0x1u);
case 0x8a28cf:
// guest 0x8a28cf size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a28cf,0xa6c0a8u);
case 0x8a28d4:
// guest 0x8a28d4 size=2 ops=10 kind=native
op_CMP_4ca3d05958c36914(m,0x8a28d4,0x0u,0xffu,0x1u);
case 0x8a28d6:
// guest 0x8a28d6 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a28d6,0xa6c0b8u);
case 0x8a28dc:
// guest 0x8a28dc size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a28dc,0xa6c0bcu);
case 0x8a28e2:
// guest 0x8a28e2 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a28e2,0xa6c0c0u);
case 0x8a28e8:
// guest 0x8a28e8 size=2 ops=1 kind=branch
return branch(0x0,0x8a28f3,0x8a28ea,op_JZ_e0d8aa90cf1c04fd(m,0x8a28e8));
case 0x8a28ea:
// guest 0x8a28ea size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a28ea,0x4u);
case 0x8a28eb:
// guest 0x8a28eb size=5 ops=3 kind=stop
return stop(0x8a28eb,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9054448,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a28f0:
// guest 0x8a28f0 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a28f0,0x4u,0x0u,0xffu,0x1u);
case 0x8a28f3:
// guest 0x8a28f3 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a28f3,0xa6c0a8u);
case 0x8a28f9:
// guest 0x8a28f9 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a28f9,0xa6c0acu);
case 0x8a28ff:
// guest 0x8a28ff size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a28ff,0xa6c0b0u);
case 0x8a2905:
// guest 0x8a2905 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x8a2905,0x0u,0x4u);
case 0x8a2906:
// guest 0x8a2906 size=1 ops=3 kind=ret
return ret(m,0x8a2906,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2910 (entry 0x8a2910)
Transfer fn_008a2910([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2910:
// guest 0x8a2910 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2910,0xa6c040u);
case 0x8a2915:
// guest 0x8a2915 size=5 ops=1 kind=branch
return branch(0x6cbb60,0x6cbb60,0x8a291a,op_JMP_ebb78690d83c3fec(m,0x8a2915));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a2920([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2920:
// guest 0x8a2920 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2920,0xa6c0d0u);
case 0x8a2925:
// guest 0x8a2925 size=5 ops=1 kind=stop
return stop(0x8a2925,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",7106160,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2930 (entry 0x8a2930)
Transfer fn_008a2930([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2930:
// guest 0x8a2930 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2930,0xa6c14cu);
case 0x8a2935:
// guest 0x8a2935 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a293a,op_JMP_ebb78690d83c3fec(m,0x8a2935));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2940 (entry 0x8a2940)
Transfer fn_008a2940([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2940:
// guest 0x8a2940 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a2940,0x4u);
case 0x8a2941:
// guest 0x8a2941 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a2941,0xa6c180u);
case 0x8a2946:
// guest 0x8a2946 size=2 ops=2 kind=native
op_MOV_f6b94869d8e0e5b9(m,0x8a2946);
case 0x8a2948:
// guest 0x8a2948 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a2948,0x4u);
case 0x8a2949:
// guest 0x8a2949 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a2949,0x4u);
case 0x8a294a:
// guest 0x8a294a size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x8a294a,0x8u);
case 0x8a294e:
// guest 0x8a294e size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a294e,0x4u);
case 0x8a294f:
// guest 0x8a294f size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a294f,0xa6c17cu);
case 0x8a2954:
// guest 0x8a2954 size=5 ops=3 kind=call
return call(m,0x8a2940,0x8a2954,0x6cd860,0x8a2959);
case 0x8a2959:
// guest 0x8a2959 size=6 ops=1 kind=native
op_MOV_4b4fc91b977cffc9(m,0x8a2959,0xa6c180u);
case 0x8a295f:
// guest 0x8a295f size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a295f,0x4u);
case 0x8a2960:
// guest 0x8a2960 size=5 ops=3 kind=stop
return stop(0x8a2960,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9054565,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a2965:
// guest 0x8a2965 size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x8a2965,0x0u,0xffu,0x1u);
case 0x8a2967:
// guest 0x8a2967 size=5 ops=1 kind=native
op_MOV_89ffe8f6a817ff77(m,0x8a2967,0xa6c180u);
case 0x8a296c:
// guest 0x8a296c size=5 ops=1 kind=native
op_MOV_89ffe8f6a817ff77(m,0x8a296c,0xa6c184u);
case 0x8a2971:
// guest 0x8a2971 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a2971,0x8u,0x0u,0xffu,0x1u);
case 0x8a2974:
// guest 0x8a2974 size=1 ops=3 kind=ret
return ret(m,0x8a2974,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a2980([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2980:
// guest 0x8a2980 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x8a2980,0x4u);
case 0x8a2981:
// guest 0x8a2981 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2981,0xa6c15cu);
case 0x8a2986:
// guest 0x8a2986 size=5 ops=3 kind=stop
return stop(0x8a2986,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9054603,4]]],["CALL",null,[["ram",6712880,4]]]]
case 0x8a298b:
// guest 0x8a298b size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a298b,0xa6c170u);
case 0x8a2990:
// guest 0x8a2990 size=2 ops=9 kind=native
op_XOR_bad1329b5002a278(m,0x8a2990,0x0u,0xffu,0x1u);
case 0x8a2992:
// guest 0x8a2992 size=2 ops=10 kind=native
op_CMP_4ca3d05958c36914(m,0x8a2992,0x0u,0xffu,0x1u);
case 0x8a2994:
// guest 0x8a2994 size=2 ops=1 kind=branch
return branch(0x0,0x8a299f,0x8a2996,op_JZ_e0d8aa90cf1c04fd(m,0x8a2994));
case 0x8a2996:
// guest 0x8a2996 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a2996,0x4u);
case 0x8a2997:
// guest 0x8a2997 size=5 ops=3 kind=stop
return stop(0x8a2997,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9054620,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a299c:
// guest 0x8a299c size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a299c,0x4u,0x0u,0xffu,0x1u);
case 0x8a299f:
// guest 0x8a299f size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a299f,0xa6c160u);
case 0x8a29a4:
// guest 0x8a29a4 size=2 ops=10 kind=native
op_CMP_4ca3d05958c36914(m,0x8a29a4,0x0u,0xffu,0x1u);
case 0x8a29a6:
// guest 0x8a29a6 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a29a6,0xa6c170u);
case 0x8a29ac:
// guest 0x8a29ac size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a29ac,0xa6c174u);
case 0x8a29b2:
// guest 0x8a29b2 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a29b2,0xa6c178u);
case 0x8a29b8:
// guest 0x8a29b8 size=2 ops=1 kind=branch
return branch(0x0,0x8a29c3,0x8a29ba,op_JZ_e0d8aa90cf1c04fd(m,0x8a29b8));
case 0x8a29ba:
// guest 0x8a29ba size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a29ba,0x4u);
case 0x8a29bb:
// guest 0x8a29bb size=5 ops=3 kind=stop
return stop(0x8a29bb,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9054656,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a29c0:
// guest 0x8a29c0 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a29c0,0x4u,0x0u,0xffu,0x1u);
case 0x8a29c3:
// guest 0x8a29c3 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a29c3,0xa6c160u);
case 0x8a29c9:
// guest 0x8a29c9 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a29c9,0xa6c164u);
case 0x8a29cf:
// guest 0x8a29cf size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a29cf,0xa6c168u);
case 0x8a29d5:
// guest 0x8a29d5 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x8a29d5,0x0u,0x4u);
case 0x8a29d6:
// guest 0x8a29d6 size=1 ops=3 kind=ret
return ret(m,0x8a29d6,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a29e0 (entry 0x8a29e0)
Transfer fn_008a29e0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a29e0:
// guest 0x8a29e0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a29e0,0xa6c0f8u);
case 0x8a29e5:
// guest 0x8a29e5 size=5 ops=1 kind=branch
return branch(0x6ce9e0,0x6ce9e0,0x8a29ea,op_JMP_ebb78690d83c3fec(m,0x8a29e5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a29f0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a29f0:
// guest 0x8a29f0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a29f0,0xa6c188u);
case 0x8a29f5:
// guest 0x8a29f5 size=5 ops=1 kind=stop
return stop(0x8a29f5,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",7106160,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2a00 (entry 0x8a2a00)
Transfer fn_008a2a00([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2a00:
// guest 0x8a2a00 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2a00,0xa6c1fcu);
case 0x8a2a05:
// guest 0x8a2a05 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a2a0a,op_JMP_ebb78690d83c3fec(m,0x8a2a05));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2a10 (entry 0x8a2a10)
Transfer fn_008a2a10([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2a10:
// guest 0x8a2a10 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2a10,0xa6c1a8u);
case 0x8a2a15:
// guest 0x8a2a15 size=5 ops=1 kind=branch
return branch(0x6d1e30,0x6d1e30,0x8a2a1a,op_JMP_ebb78690d83c3fec(m,0x8a2a15));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a2a20([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2a20:
// guest 0x8a2a20 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2a20,0xa6c20cu);
case 0x8a2a25:
// guest 0x8a2a25 size=5 ops=1 kind=stop
return stop(0x8a2a25,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",6955152,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2a30 (entry 0x8a2a30)
Transfer fn_008a2a30([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2a30:
// guest 0x8a2a30 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2a30,0xa6c284u);
case 0x8a2a35:
// guest 0x8a2a35 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a2a3a,op_JMP_ebb78690d83c3fec(m,0x8a2a35));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2a40 (entry 0x8a2a40)
Transfer fn_008a2a40([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2a40:
// guest 0x8a2a40 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2a40,0xa6c230u);
case 0x8a2a45:
// guest 0x8a2a45 size=5 ops=1 kind=branch
return branch(0x6d4080,0x6d4080,0x8a2a4a,op_JMP_ebb78690d83c3fec(m,0x8a2a45));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a2a50([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2a50:
// guest 0x8a2a50 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2a50,0xa6c294u);
case 0x8a2a55:
// guest 0x8a2a55 size=5 ops=1 kind=stop
return stop(0x8a2a55,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",6955152,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2a60 (entry 0x8a2a60)
Transfer fn_008a2a60([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2a60:
// guest 0x8a2a60 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2a60,0xa6c2b8u);
case 0x8a2a65:
// guest 0x8a2a65 size=5 ops=1 kind=branch
return branch(0x6d4f00,0x6d4f00,0x8a2a6a,op_JMP_ebb78690d83c3fec(m,0x8a2a65));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a2a70([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2a70:
// guest 0x8a2a70 size=6 ops=1 kind=native
op_MOV_4b4fc91b977cffc9(m,0x8a2a70,0xa6ebe4u);
case 0x8a2a76:
// guest 0x8a2a76 size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x8a2a76,0x4u);
case 0x8a2a77:
// guest 0x8a2a77 size=2 ops=9 kind=native
op_XOR_d9ea3496ba8ea4db(m,0x8a2a77,0x0u,0xffu,0x1u);
case 0x8a2a79:
// guest 0x8a2a79 size=2 ops=10 kind=native
op_CMP_a62fbe3e0c9981b4(m,0x8a2a79,0x0u,0xffu,0x1u);
case 0x8a2a7b:
// guest 0x8a2a7b size=2 ops=1 kind=branch
return branch(0x0,0x8a2aa1,0x8a2a7d,op_JZ_e0d8aa90cf1c04fd(m,0x8a2a7b));
case 0x8a2a7d:
// guest 0x8a2a7d size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x8a2a7d,0x4u);
case 0x8a2a7e:
// guest 0x8a2a7e size=2 ops=1 kind=native
op_MOV_c1e3757a356c3fe9(m,0x8a2a7e);
case 0x8a2a80:
// guest 0x8a2a80 size=5 ops=3 kind=stop
return stop(0x8a2a80,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9054853,4]]],["CALL",null,[["ram",4201184,4]]]]
case 0x8a2a85:
// guest 0x8a2a85 size=3 ops=10 kind=native
op_CMP_1862b5c6bcf903c7(m,0x8a2a85,0x1u,0x0u,0xffu);
case 0x8a2a88:
// guest 0x8a2a88 size=2 ops=2 kind=branch
return branch(0x0,0x8a2a98,0x8a2a8a,op_JNZ_5ccbdc67fb56dacb(m,0x8a2a88));
case 0x8a2a8a:
// guest 0x8a2a8a size=2 ops=10 kind=native
op_CMP_bea26669a9e3832e(m,0x8a2a8a,0x0u,0xffu,0x1u);
case 0x8a2a8c:
// guest 0x8a2a8c size=2 ops=1 kind=branch
return branch(0x0,0x8a2a98,0x8a2a8e,op_JZ_e0d8aa90cf1c04fd(m,0x8a2a8c));
case 0x8a2a8e:
// guest 0x8a2a8e size=2 ops=2 kind=native
op_MOV_26f86c357500c848(m,0x8a2a8e);
case 0x8a2a90:
// guest 0x8a2a90 size=2 ops=2 kind=native
op_MOV_68e55ef529a9c751(m,0x8a2a90);
case 0x8a2a92:
// guest 0x8a2a92 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x8a2a92,0x1u,0x4u);
case 0x8a2a94:
// guest 0x8a2a94 size=2 ops=1 kind=native
op_MOV_fc4adcc45953c92a(m,0x8a2a94);
case 0x8a2a96:
// guest 0x8a2a96 size=2 ops=4 kind=stop
return stop(0x8a2a96,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",8,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9054872,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x8a2a98:
// guest 0x8a2a98 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x8a2a98,0x0u,0x4u);
case 0x8a2a99:
// guest 0x8a2a99 size=6 ops=1 kind=native
op_MOV_fc3cd5f7ac3928c2(m,0x8a2a99,0xa6ebe4u);
case 0x8a2a9f:
// guest 0x8a2a9f size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x8a2a9f,0x0u,0x4u);
case 0x8a2aa0:
// guest 0x8a2aa0 size=1 ops=3 kind=ret
return ret(m,0x8a2aa0,1,0);
case 0x8a2aa1:
// guest 0x8a2aa1 size=6 ops=1 kind=native
op_MOV_fc3cd5f7ac3928c2(m,0x8a2aa1,0xa6ebe4u);
case 0x8a2aa7:
// guest 0x8a2aa7 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x8a2aa7,0x0u,0x4u);
case 0x8a2aa8:
// guest 0x8a2aa8 size=1 ops=3 kind=ret
return ret(m,0x8a2aa8,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a2ab0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2ab0:
// guest 0x8a2ab0 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a2ab0,0xa6ec90u,0x989444u);
case 0x8a2aba:
// guest 0x8a2aba size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a2aba,0xa6ebf8u,0x98974cu);
case 0x8a2ac4:
// guest 0x8a2ac4 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2ac4,0xa6ebfcu);
case 0x8a2ac9:
// guest 0x8a2ac9 size=5 ops=1 kind=stop
return stop(0x8a2ac9,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",8076800,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a2ad0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2ad0:
// guest 0x8a2ad0 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a2ad0,0xa6ec9cu);
case 0x8a2ad5:
// guest 0x8a2ad5 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x8a2ad5,0x0u,0xffu,0x1u);
case 0x8a2ad7:
// guest 0x8a2ad7 size=2 ops=1 kind=branch
return branch(0x0,0x8a2aef,0x8a2ad9,op_JZ_e0d8aa90cf1c04fd(m,0x8a2ad7));
case 0x8a2ad9:
// guest 0x8a2ad9 size=4 ops=17 kind=native
op_ADD_a7ae8f73bfb1c7ac(m,0x8a2ad9,0x4u,0xffffffffu,0x0u,0xffu,0x1u);
case 0x8a2add:
// guest 0x8a2add size=2 ops=1 kind=native
op_MOV_c06c291ceeb25a29(m,0x8a2add);
case 0x8a2adf:
// guest 0x8a2adf size=3 ops=9 kind=native
op_ADD_dd995dc59bd2daeb(m,0x8a2adf,0x4u,0x0u,0xffu,0x1u);
case 0x8a2ae2:
// guest 0x8a2ae2 size=3 ops=11 kind=native
op_CMP_c3abce8883c3a824(m,0x8a2ae2,0x0u,0xffu,0x1u);
case 0x8a2ae5:
// guest 0x8a2ae5 size=2 ops=2 kind=branch
return branch(0x0,0x8a2aef,0x8a2ae7,op_JNZ_5ccbdc67fb56dacb(m,0x8a2ae5));
case 0x8a2ae7:
// guest 0x8a2ae7 size=2 ops=2 kind=native
op_MOV_a4890e9ae773f0c7(m,0x8a2ae7);
case 0x8a2ae9:
// guest 0x8a2ae9 size=2 ops=2 kind=native
op_MOV_68e55ef529a9c751(m,0x8a2ae9);
case 0x8a2aeb:
// guest 0x8a2aeb size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x8a2aeb,0x1u,0x4u);
case 0x8a2aed:
// guest 0x8a2aed size=2 ops=4 kind=stop
return stop(0x8a2aed,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",8,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9054959,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x8a2aef:
// guest 0x8a2aef size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a2aef,0xa6ec9cu,0x0u);
case 0x8a2af9:
// guest 0x8a2af9 size=1 ops=3 kind=ret
return ret(m,0x8a2af9,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2b00 (entry 0x8a2b00)
Transfer fn_008a2b00([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2b00:
// guest 0x8a2b00 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a2b00,0x4u);
case 0x8a2b01:
// guest 0x8a2b01 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a2b01,0xa6ecb8u);
case 0x8a2b06:
// guest 0x8a2b06 size=2 ops=2 kind=native
op_MOV_f6b94869d8e0e5b9(m,0x8a2b06);
case 0x8a2b08:
// guest 0x8a2b08 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a2b08,0x4u);
case 0x8a2b09:
// guest 0x8a2b09 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a2b09,0x4u);
case 0x8a2b0a:
// guest 0x8a2b0a size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x8a2b0a,0x8u);
case 0x8a2b0e:
// guest 0x8a2b0e size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a2b0e,0x4u);
case 0x8a2b0f:
// guest 0x8a2b0f size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2b0f,0xa6ecb4u);
case 0x8a2b14:
// guest 0x8a2b14 size=5 ops=3 kind=call
return call(m,0x8a2b00,0x8a2b14,0x7c0030,0x8a2b19);
case 0x8a2b19:
// guest 0x8a2b19 size=6 ops=1 kind=native
op_MOV_4b4fc91b977cffc9(m,0x8a2b19,0xa6ecb8u);
case 0x8a2b1f:
// guest 0x8a2b1f size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a2b1f,0x4u);
case 0x8a2b20:
// guest 0x8a2b20 size=5 ops=3 kind=stop
return stop(0x8a2b20,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9055013,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a2b25:
// guest 0x8a2b25 size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x8a2b25,0x0u,0xffu,0x1u);
case 0x8a2b27:
// guest 0x8a2b27 size=5 ops=1 kind=native
op_MOV_89ffe8f6a817ff77(m,0x8a2b27,0xa6ecb8u);
case 0x8a2b2c:
// guest 0x8a2b2c size=5 ops=1 kind=native
op_MOV_89ffe8f6a817ff77(m,0x8a2b2c,0xa6ecbcu);
case 0x8a2b31:
// guest 0x8a2b31 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a2b31,0x8u,0x0u,0xffu,0x1u);
case 0x8a2b34:
// guest 0x8a2b34 size=1 ops=3 kind=ret
return ret(m,0x8a2b34,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2b40 (entry 0x8a2b40)
Transfer fn_008a2b40([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2b40:
// guest 0x8a2b40 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a2b40,0xa6ecc8u);
case 0x8a2b45:
// guest 0x8a2b45 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x8a2b45,0x0u,0xffu,0x1u);
case 0x8a2b47:
// guest 0x8a2b47 size=2 ops=1 kind=branch
return branch(0x8a2b40,0x8a2b67,0x8a2b49,op_JZ_e0d8aa90cf1c04fd(m,0x8a2b47));
case 0x8a2b49:
// guest 0x8a2b49 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x8a2b49,0x4u);
case 0x8a2b4a:
// guest 0x8a2b4a size=6 ops=1 kind=native
op_LEA_9b0553e05530e7e2(m,0x8a2b4a);
case 0x8a2b50:
// guest 0x8a2b50 size=2 ops=2 kind=native
op_MOV_6e0802417e702389(m,0x8a2b50);
case 0x8a2b52:
// guest 0x8a2b52 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a2b52,0x4u);
case 0x8a2b53:
// guest 0x8a2b53 size=5 ops=3 kind=stop
return stop(0x8a2b53,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9055064,4]]],["CALL",null,[["ram",6901786,4]]]]
case 0x8a2b58:
// guest 0x8a2b58 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a2b58,0x4u,0x0u,0xffu,0x1u);
case 0x8a2b5b:
// guest 0x8a2b5b size=2 ops=9 kind=native
op_TEST_80a15fc152d2072c(m,0x8a2b5b,0x0u,0xffu,0x1u);
case 0x8a2b5d:
// guest 0x8a2b5d size=2 ops=1 kind=native
op_MOV_e1e1a215a5f29170(m,0x8a2b5d);
case 0x8a2b5f:
// guest 0x8a2b5f size=5 ops=1 kind=native
op_MOV_89ffe8f6a817ff77(m,0x8a2b5f,0xa6ecc8u);
case 0x8a2b64:
// guest 0x8a2b64 size=2 ops=2 kind=branch
return branch(0x8a2b40,0x8a2b50,0x8a2b66,op_JNZ_5ccbdc67fb56dacb(m,0x8a2b64));
case 0x8a2b66:
// guest 0x8a2b66 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x8a2b66,0x0u,0x4u);
case 0x8a2b67:
// guest 0x8a2b67 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a2b67,0xa6ecd0u);
case 0x8a2b6c:
// guest 0x8a2b6c size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a2b6c,0x4u);
case 0x8a2b6d:
// guest 0x8a2b6d size=6 ops=4 kind=stop
return stop(0x8a2b6d,"CALL","import:KERNEL32.dll!CloseHandle"); // [["COPY",["unique",388864,4],[["ram",9060600,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9055091,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x8a2b73:
// guest 0x8a2b73 size=1 ops=3 kind=ret
return ret(m,0x8a2b73,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2b80 (entry 0x8a2b80)
Transfer fn_008a2b80([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2b80:
// guest 0x8a2b80 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a2b80,0xa6ed30u);
case 0x8a2b85:
// guest 0x8a2b85 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x8a2b85,0x0u,0xffu,0x1u);
case 0x8a2b87:
// guest 0x8a2b87 size=2 ops=1 kind=branch
return branch(0x8a2b80,0x8a2ba7,0x8a2b89,op_JZ_e0d8aa90cf1c04fd(m,0x8a2b87));
case 0x8a2b89:
// guest 0x8a2b89 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x8a2b89,0x4u);
case 0x8a2b8a:
// guest 0x8a2b8a size=6 ops=1 kind=native
op_LEA_9b0553e05530e7e2(m,0x8a2b8a);
case 0x8a2b90:
// guest 0x8a2b90 size=2 ops=2 kind=native
op_MOV_6e0802417e702389(m,0x8a2b90);
case 0x8a2b92:
// guest 0x8a2b92 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a2b92,0x4u);
case 0x8a2b93:
// guest 0x8a2b93 size=5 ops=3 kind=stop
return stop(0x8a2b93,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9055128,4]]],["CALL",null,[["ram",6901786,4]]]]
case 0x8a2b98:
// guest 0x8a2b98 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a2b98,0x4u,0x0u,0xffu,0x1u);
case 0x8a2b9b:
// guest 0x8a2b9b size=2 ops=9 kind=native
op_TEST_80a15fc152d2072c(m,0x8a2b9b,0x0u,0xffu,0x1u);
case 0x8a2b9d:
// guest 0x8a2b9d size=2 ops=1 kind=native
op_MOV_e1e1a215a5f29170(m,0x8a2b9d);
case 0x8a2b9f:
// guest 0x8a2b9f size=5 ops=1 kind=native
op_MOV_89ffe8f6a817ff77(m,0x8a2b9f,0xa6ed30u);
case 0x8a2ba4:
// guest 0x8a2ba4 size=2 ops=2 kind=branch
return branch(0x8a2b80,0x8a2b90,0x8a2ba6,op_JNZ_5ccbdc67fb56dacb(m,0x8a2ba4));
case 0x8a2ba6:
// guest 0x8a2ba6 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x8a2ba6,0x0u,0x4u);
case 0x8a2ba7:
// guest 0x8a2ba7 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a2ba7,0xa6ed38u);
case 0x8a2bac:
// guest 0x8a2bac size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a2bac,0x4u);
case 0x8a2bad:
// guest 0x8a2bad size=6 ops=4 kind=stop
return stop(0x8a2bad,"CALL","import:KERNEL32.dll!CloseHandle"); // [["COPY",["unique",388864,4],[["ram",9060600,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9055155,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x8a2bb3:
// guest 0x8a2bb3 size=1 ops=3 kind=ret
return ret(m,0x8a2bb3,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a2bc0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2bc0:
// guest 0x8a2bc0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2bc0,0xa6f594u);
case 0x8a2bc5:
// guest 0x8a2bc5 size=6 ops=1 kind=stop
return stop(0x8a2bc5,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a2bd0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2bd0:
// guest 0x8a2bd0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2bd0,0xa6f5b0u);
case 0x8a2bd5:
// guest 0x8a2bd5 size=6 ops=1 kind=stop
return stop(0x8a2bd5,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a2be0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2be0:
// guest 0x8a2be0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2be0,0xa6f5ccu);
case 0x8a2be5:
// guest 0x8a2be5 size=6 ops=1 kind=stop
return stop(0x8a2be5,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a2bf0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2bf0:
// guest 0x8a2bf0 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a2bf0,0xa6f5f0u);
case 0x8a2bf5:
// guest 0x8a2bf5 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x8a2bf5,0x0u,0xffu,0x1u);
case 0x8a2bf7:
// guest 0x8a2bf7 size=2 ops=1 kind=branch
return branch(0x0,0x8a2c02,0x8a2bf9,op_JZ_e0d8aa90cf1c04fd(m,0x8a2bf7));
case 0x8a2bf9:
// guest 0x8a2bf9 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a2bf9,0x4u);
case 0x8a2bfa:
// guest 0x8a2bfa size=5 ops=3 kind=stop
return stop(0x8a2bfa,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9055231,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a2bff:
// guest 0x8a2bff size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a2bff,0x4u,0x0u,0xffu,0x1u);
case 0x8a2c02:
// guest 0x8a2c02 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a2c02,0xa6f5f0u,0x0u);
case 0x8a2c0c:
// guest 0x8a2c0c size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a2c0c,0xa6f5f4u,0x0u);
case 0x8a2c16:
// guest 0x8a2c16 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a2c16,0xa6f5f8u,0x0u);
case 0x8a2c20:
// guest 0x8a2c20 size=1 ops=3 kind=ret
return ret(m,0x8a2c20,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a2c30([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2c30:
// guest 0x8a2c30 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2c30,0xa6f780u);
case 0x8a2c35:
// guest 0x8a2c35 size=6 ops=1 kind=stop
return stop(0x8a2c35,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2c40 (entry 0x8a2c40)
Transfer fn_008a2c40([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2c40:
// guest 0x8a2c40 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a2c40,0xa6f7c8u,0x8b1020u);
case 0x8a2c4a:
// guest 0x8a2c4a size=1 ops=3 kind=ret
return ret(m,0x8a2c4a,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2c50 (entry 0x8a2c50)
Transfer fn_008a2c50([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2c50:
// guest 0x8a2c50 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2c50,0xa6f7bcu);
case 0x8a2c55:
// guest 0x8a2c55 size=5 ops=1 kind=branch
return branch(0x7b2840,0x7b2840,0x8a2c5a,op_JMP_ebb78690d83c3fec(m,0x8a2c55));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2c60 (entry 0x8a2c60)
Transfer fn_008a2c60([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2c60:
// guest 0x8a2c60 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2c60,0xa6f83cu);
case 0x8a2c65:
// guest 0x8a2c65 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a2c6a,op_JMP_ebb78690d83c3fec(m,0x8a2c65));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2c70 (entry 0x8a2c70)
Transfer fn_008a2c70([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2c70:
// guest 0x8a2c70 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2c70,0xa6f7e8u);
case 0x8a2c75:
// guest 0x8a2c75 size=5 ops=1 kind=branch
return branch(0x7d6060,0x7d6060,0x8a2c7a,op_JMP_ebb78690d83c3fec(m,0x8a2c75));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2c80 (entry 0x8a2c80)
Transfer fn_008a2c80([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2c80:
// guest 0x8a2c80 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2c80,0xa6f8b4u);
case 0x8a2c85:
// guest 0x8a2c85 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a2c8a,op_JMP_ebb78690d83c3fec(m,0x8a2c85));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2c90 (entry 0x8a2c90)
Transfer fn_008a2c90([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2c90:
// guest 0x8a2c90 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2c90,0xa6f8c4u);
case 0x8a2c95:
// guest 0x8a2c95 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a2c9a,op_JMP_ebb78690d83c3fec(m,0x8a2c95));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2ca0 (entry 0x8a2ca0)
Transfer fn_008a2ca0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2ca0:
// guest 0x8a2ca0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2ca0,0xa6f8f0u);
case 0x8a2ca5:
// guest 0x8a2ca5 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a2caa,op_JMP_ebb78690d83c3fec(m,0x8a2ca5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2cb0 (entry 0x8a2cb0)
Transfer fn_008a2cb0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2cb0:
// guest 0x8a2cb0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2cb0,0xa6f91cu);
case 0x8a2cb5:
// guest 0x8a2cb5 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a2cba,op_JMP_ebb78690d83c3fec(m,0x8a2cb5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2cc0 (entry 0x8a2cc0)
Transfer fn_008a2cc0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2cc0:
// guest 0x8a2cc0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2cc0,0xa6f860u);
case 0x8a2cc5:
// guest 0x8a2cc5 size=5 ops=1 kind=branch
return branch(0x7d8f90,0x7d8f90,0x8a2cca,op_JMP_ebb78690d83c3fec(m,0x8a2cc5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2cd0 (entry 0x8a2cd0)
Transfer fn_008a2cd0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2cd0:
// guest 0x8a2cd0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2cd0,0xa6f968u);
case 0x8a2cd5:
// guest 0x8a2cd5 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a2cda,op_JMP_ebb78690d83c3fec(m,0x8a2cd5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2ce0 (entry 0x8a2ce0)
Transfer fn_008a2ce0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2ce0:
// guest 0x8a2ce0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2ce0,0xa6f978u);
case 0x8a2ce5:
// guest 0x8a2ce5 size=5 ops=1 kind=branch
return branch(0x7df2b0,0x7df2b0,0x8a2cea,op_JMP_ebb78690d83c3fec(m,0x8a2ce5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2cf0 (entry 0x8a2cf0)
Transfer fn_008a2cf0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2cf0:
// guest 0x8a2cf0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2cf0,0xa6fa20u);
case 0x8a2cf5:
// guest 0x8a2cf5 size=6 ops=1 kind=stop
return stop(0x8a2cf5,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2d00 (entry 0x8a2d00)
Transfer fn_008a2d00([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2d00:
// guest 0x8a2d00 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2d00,0xa6fa50u);
case 0x8a2d05:
// guest 0x8a2d05 size=6 ops=1 kind=stop
return stop(0x8a2d05,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2d10 (entry 0x8a2d10)
Transfer fn_008a2d10([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2d10:
// guest 0x8a2d10 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2d10,0xa6fa80u);
case 0x8a2d15:
// guest 0x8a2d15 size=6 ops=1 kind=stop
return stop(0x8a2d15,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2d20 (entry 0x8a2d20)
Transfer fn_008a2d20([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2d20:
// guest 0x8a2d20 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2d20,0xa6fab0u);
case 0x8a2d25:
// guest 0x8a2d25 size=6 ops=1 kind=stop
return stop(0x8a2d25,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2d30 (entry 0x8a2d30)
Transfer fn_008a2d30([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2d30:
// guest 0x8a2d30 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2d30,0xa6f9f0u);
case 0x8a2d35:
// guest 0x8a2d35 size=6 ops=1 kind=stop
return stop(0x8a2d35,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2d40 (entry 0x8a2d40)
Transfer fn_008a2d40([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2d40:
// guest 0x8a2d40 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2d40,0xa6fad0u);
case 0x8a2d45:
// guest 0x8a2d45 size=5 ops=1 kind=branch
return branch(0x7e1740,0x7e1740,0x8a2d4a,op_JMP_ebb78690d83c3fec(m,0x8a2d45));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2d50 (entry 0x8a2d50)
Transfer fn_008a2d50([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2d50:
// guest 0x8a2d50 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2d50,0xa6fb58u);
case 0x8a2d55:
// guest 0x8a2d55 size=6 ops=1 kind=stop
return stop(0x8a2d55,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2d60 (entry 0x8a2d60)
Transfer fn_008a2d60([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2d60:
// guest 0x8a2d60 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2d60,0xa6fb74u);
case 0x8a2d65:
// guest 0x8a2d65 size=6 ops=1 kind=stop
return stop(0x8a2d65,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2d70 (entry 0x8a2d70)
Transfer fn_008a2d70([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2d70:
// guest 0x8a2d70 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2d70,0xa6fb90u);
case 0x8a2d75:
// guest 0x8a2d75 size=6 ops=1 kind=stop
return stop(0x8a2d75,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2d80 (entry 0x8a2d80)
Transfer fn_008a2d80([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2d80:
// guest 0x8a2d80 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2d80,0xa6fbacu);
case 0x8a2d85:
// guest 0x8a2d85 size=6 ops=1 kind=stop
return stop(0x8a2d85,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2d90 (entry 0x8a2d90)
Transfer fn_008a2d90([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2d90:
// guest 0x8a2d90 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2d90,0xa6fbc8u);
case 0x8a2d95:
// guest 0x8a2d95 size=6 ops=1 kind=stop
return stop(0x8a2d95,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2da0 (entry 0x8a2da0)
Transfer fn_008a2da0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2da0:
// guest 0x8a2da0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2da0,0xa6fbe4u);
case 0x8a2da5:
// guest 0x8a2da5 size=6 ops=1 kind=stop
return stop(0x8a2da5,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2db0 (entry 0x8a2db0)
Transfer fn_008a2db0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2db0:
// guest 0x8a2db0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2db0,0xa6fc00u);
case 0x8a2db5:
// guest 0x8a2db5 size=6 ops=1 kind=stop
return stop(0x8a2db5,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2dc0 (entry 0x8a2dc0)
Transfer fn_008a2dc0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2dc0:
// guest 0x8a2dc0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2dc0,0xa6fc1cu);
case 0x8a2dc5:
// guest 0x8a2dc5 size=6 ops=1 kind=stop
return stop(0x8a2dc5,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2dd0 (entry 0x8a2dd0)
Transfer fn_008a2dd0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2dd0:
// guest 0x8a2dd0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2dd0,0xa6fc38u);
case 0x8a2dd5:
// guest 0x8a2dd5 size=6 ops=1 kind=stop
return stop(0x8a2dd5,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2de0 (entry 0x8a2de0)
Transfer fn_008a2de0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2de0:
// guest 0x8a2de0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2de0,0xa6fc54u);
case 0x8a2de5:
// guest 0x8a2de5 size=6 ops=1 kind=stop
return stop(0x8a2de5,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2df0 (entry 0x8a2df0)
Transfer fn_008a2df0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2df0:
// guest 0x8a2df0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2df0,0xa6fc70u);
case 0x8a2df5:
// guest 0x8a2df5 size=6 ops=1 kind=stop
return stop(0x8a2df5,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2e00 (entry 0x8a2e00)
Transfer fn_008a2e00([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2e00:
// guest 0x8a2e00 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2e00,0xa6fc8cu);
case 0x8a2e05:
// guest 0x8a2e05 size=6 ops=1 kind=stop
return stop(0x8a2e05,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2e10 (entry 0x8a2e10)
Transfer fn_008a2e10([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2e10:
// guest 0x8a2e10 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2e10,0xa6fca8u);
case 0x8a2e15:
// guest 0x8a2e15 size=6 ops=1 kind=stop
return stop(0x8a2e15,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2e20 (entry 0x8a2e20)
Transfer fn_008a2e20([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2e20:
// guest 0x8a2e20 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2e20,0xa6fcc4u);
case 0x8a2e25:
// guest 0x8a2e25 size=6 ops=1 kind=stop
return stop(0x8a2e25,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2e30 (entry 0x8a2e30)
Transfer fn_008a2e30([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2e30:
// guest 0x8a2e30 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2e30,0xa6fce0u);
case 0x8a2e35:
// guest 0x8a2e35 size=6 ops=1 kind=stop
return stop(0x8a2e35,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2e40 (entry 0x8a2e40)
Transfer fn_008a2e40([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2e40:
// guest 0x8a2e40 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2e40,0xa6fb28u);
case 0x8a2e45:
// guest 0x8a2e45 size=5 ops=1 kind=branch
return branch(0x7e2140,0x7e2140,0x8a2e4a,op_JMP_ebb78690d83c3fec(m,0x8a2e45));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2e50 (entry 0x8a2e50)
Transfer fn_008a2e50([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2e50:
// guest 0x8a2e50 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2e50,0xa6fd00u);
case 0x8a2e55:
// guest 0x8a2e55 size=5 ops=1 kind=branch
return branch(0x7e55e0,0x7e55e0,0x8a2e5a,op_JMP_ebb78690d83c3fec(m,0x8a2e55));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2e60 (entry 0x8a2e60)
Transfer fn_008a2e60([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2e60:
// guest 0x8a2e60 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2e60,0xa6fd68u);
case 0x8a2e65:
// guest 0x8a2e65 size=6 ops=1 kind=stop
return stop(0x8a2e65,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2e70 (entry 0x8a2e70)
Transfer fn_008a2e70([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2e70:
// guest 0x8a2e70 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2e70,0xa6fd84u);
case 0x8a2e75:
// guest 0x8a2e75 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a2e7a,op_JMP_ebb78690d83c3fec(m,0x8a2e75));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2e80 (entry 0x8a2e80)
Transfer fn_008a2e80([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2e80:
// guest 0x8a2e80 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a2e80,0x4u);
case 0x8a2e81:
// guest 0x8a2e81 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a2e81,0xa6fd98u);
case 0x8a2e86:
// guest 0x8a2e86 size=2 ops=2 kind=native
op_MOV_f6b94869d8e0e5b9(m,0x8a2e86);
case 0x8a2e88:
// guest 0x8a2e88 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a2e88,0x4u);
case 0x8a2e89:
// guest 0x8a2e89 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a2e89,0x4u);
case 0x8a2e8a:
// guest 0x8a2e8a size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x8a2e8a,0x8u);
case 0x8a2e8e:
// guest 0x8a2e8e size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a2e8e,0x4u);
case 0x8a2e8f:
// guest 0x8a2e8f size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2e8f,0xa6fd94u);
case 0x8a2e94:
// guest 0x8a2e94 size=5 ops=3 kind=call
return call(m,0x8a2e80,0x8a2e94,0x7e74a0,0x8a2e99);
case 0x8a2e99:
// guest 0x8a2e99 size=6 ops=1 kind=native
op_MOV_4b4fc91b977cffc9(m,0x8a2e99,0xa6fd98u);
case 0x8a2e9f:
// guest 0x8a2e9f size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a2e9f,0x4u);
case 0x8a2ea0:
// guest 0x8a2ea0 size=5 ops=3 kind=stop
return stop(0x8a2ea0,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9055909,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a2ea5:
// guest 0x8a2ea5 size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x8a2ea5,0x0u,0xffu,0x1u);
case 0x8a2ea7:
// guest 0x8a2ea7 size=5 ops=1 kind=native
op_MOV_89ffe8f6a817ff77(m,0x8a2ea7,0xa6fd98u);
case 0x8a2eac:
// guest 0x8a2eac size=5 ops=1 kind=native
op_MOV_89ffe8f6a817ff77(m,0x8a2eac,0xa6fd9cu);
case 0x8a2eb1:
// guest 0x8a2eb1 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a2eb1,0x8u,0x0u,0xffu,0x1u);
case 0x8a2eb4:
// guest 0x8a2eb4 size=1 ops=3 kind=ret
return ret(m,0x8a2eb4,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a2ec0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2ec0:
// guest 0x8a2ec0 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x8a2ec0,0x4u);
case 0x8a2ec1:
// guest 0x8a2ec1 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2ec1,0xa6fdf4u);
case 0x8a2ec6:
// guest 0x8a2ec6 size=5 ops=3 kind=stop
return stop(0x8a2ec6,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9055947,4]]],["CALL",null,[["ram",6712880,4]]]]
case 0x8a2ecb:
// guest 0x8a2ecb size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a2ecb,0xa6fe08u);
case 0x8a2ed0:
// guest 0x8a2ed0 size=2 ops=9 kind=native
op_XOR_bad1329b5002a278(m,0x8a2ed0,0x0u,0xffu,0x1u);
case 0x8a2ed2:
// guest 0x8a2ed2 size=2 ops=10 kind=native
op_CMP_4ca3d05958c36914(m,0x8a2ed2,0x0u,0xffu,0x1u);
case 0x8a2ed4:
// guest 0x8a2ed4 size=2 ops=1 kind=branch
return branch(0x0,0x8a2edf,0x8a2ed6,op_JZ_e0d8aa90cf1c04fd(m,0x8a2ed4));
case 0x8a2ed6:
// guest 0x8a2ed6 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a2ed6,0x4u);
case 0x8a2ed7:
// guest 0x8a2ed7 size=5 ops=3 kind=stop
return stop(0x8a2ed7,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9055964,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a2edc:
// guest 0x8a2edc size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a2edc,0x4u,0x0u,0xffu,0x1u);
case 0x8a2edf:
// guest 0x8a2edf size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a2edf,0xa6fdf8u);
case 0x8a2ee4:
// guest 0x8a2ee4 size=2 ops=10 kind=native
op_CMP_4ca3d05958c36914(m,0x8a2ee4,0x0u,0xffu,0x1u);
case 0x8a2ee6:
// guest 0x8a2ee6 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a2ee6,0xa6fe08u);
case 0x8a2eec:
// guest 0x8a2eec size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a2eec,0xa6fe0cu);
case 0x8a2ef2:
// guest 0x8a2ef2 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a2ef2,0xa6fe10u);
case 0x8a2ef8:
// guest 0x8a2ef8 size=2 ops=1 kind=branch
return branch(0x0,0x8a2f03,0x8a2efa,op_JZ_e0d8aa90cf1c04fd(m,0x8a2ef8));
case 0x8a2efa:
// guest 0x8a2efa size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a2efa,0x4u);
case 0x8a2efb:
// guest 0x8a2efb size=5 ops=3 kind=stop
return stop(0x8a2efb,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9056000,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a2f00:
// guest 0x8a2f00 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a2f00,0x4u,0x0u,0xffu,0x1u);
case 0x8a2f03:
// guest 0x8a2f03 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a2f03,0xa6fdf8u);
case 0x8a2f09:
// guest 0x8a2f09 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a2f09,0xa6fdfcu);
case 0x8a2f0f:
// guest 0x8a2f0f size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a2f0f,0xa6fe00u);
case 0x8a2f15:
// guest 0x8a2f15 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x8a2f15,0x0u,0x4u);
case 0x8a2f16:
// guest 0x8a2f16 size=1 ops=3 kind=ret
return ret(m,0x8a2f16,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2f20 (entry 0x8a2f20)
Transfer fn_008a2f20([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2f20:
// guest 0x8a2f20 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2f20,0xa6fda0u);
case 0x8a2f25:
// guest 0x8a2f25 size=5 ops=1 kind=branch
return branch(0x7e9340,0x7e9340,0x8a2f2a,op_JMP_ebb78690d83c3fec(m,0x8a2f25));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2f30 (entry 0x8a2f30)
Transfer fn_008a2f30([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2f30:
// guest 0x8a2f30 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2f30,0xa6fe14u);
case 0x8a2f35:
// guest 0x8a2f35 size=6 ops=1 kind=stop
return stop(0x8a2f35,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2f40 (entry 0x8a2f40)
Transfer fn_008a2f40([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2f40:
// guest 0x8a2f40 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2f40,0xa6fe30u);
case 0x8a2f45:
// guest 0x8a2f45 size=6 ops=1 kind=stop
return stop(0x8a2f45,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2f50 (entry 0x8a2f50)
Transfer fn_008a2f50([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2f50:
// guest 0x8a2f50 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2f50,0xa6fe4cu);
case 0x8a2f55:
// guest 0x8a2f55 size=6 ops=1 kind=stop
return stop(0x8a2f55,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2f60 (entry 0x8a2f60)
Transfer fn_008a2f60([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2f60:
// guest 0x8a2f60 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2f60,0xa6fe68u);
case 0x8a2f65:
// guest 0x8a2f65 size=6 ops=1 kind=stop
return stop(0x8a2f65,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2f70 (entry 0x8a2f70)
Transfer fn_008a2f70([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2f70:
// guest 0x8a2f70 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2f70,0xa6fe84u);
case 0x8a2f75:
// guest 0x8a2f75 size=6 ops=1 kind=stop
return stop(0x8a2f75,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2f80 (entry 0x8a2f80)
Transfer fn_008a2f80([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2f80:
// guest 0x8a2f80 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2f80,0xa6feb0u);
case 0x8a2f85:
// guest 0x8a2f85 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a2f8a,op_JMP_ebb78690d83c3fec(m,0x8a2f85));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2f90 (entry 0x8a2f90)
Transfer fn_008a2f90([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2f90:
// guest 0x8a2f90 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2f90,0xa6ff14u);
case 0x8a2f95:
// guest 0x8a2f95 size=6 ops=1 kind=stop
return stop(0x8a2f95,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2fa0 (entry 0x8a2fa0)
Transfer fn_008a2fa0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2fa0:
// guest 0x8a2fa0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2fa0,0xa6fec0u);
case 0x8a2fa5:
// guest 0x8a2fa5 size=5 ops=1 kind=branch
return branch(0x7ed260,0x7ed260,0x8a2faa,op_JMP_ebb78690d83c3fec(m,0x8a2fa5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2fb0 (entry 0x8a2fb0)
Transfer fn_008a2fb0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2fb0:
// guest 0x8a2fb0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2fb0,0xa6ff40u);
case 0x8a2fb5:
// guest 0x8a2fb5 size=6 ops=1 kind=stop
return stop(0x8a2fb5,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2fc0 (entry 0x8a2fc0)
Transfer fn_008a2fc0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2fc0:
// guest 0x8a2fc0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2fc0,0xa6ff5cu);
case 0x8a2fc5:
// guest 0x8a2fc5 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a2fca,op_JMP_ebb78690d83c3fec(m,0x8a2fc5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2fd0 (entry 0x8a2fd0)
Transfer fn_008a2fd0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2fd0:
// guest 0x8a2fd0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2fd0,0xa6ff70u);
case 0x8a2fd5:
// guest 0x8a2fd5 size=5 ops=1 kind=branch
return branch(0x7ef5a0,0x7ef5a0,0x8a2fda,op_JMP_ebb78690d83c3fec(m,0x8a2fd5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2fe0 (entry 0x8a2fe0)
Transfer fn_008a2fe0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2fe0:
// guest 0x8a2fe0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2fe0,0xa6ffd8u);
case 0x8a2fe5:
// guest 0x8a2fe5 size=6 ops=1 kind=stop
return stop(0x8a2fe5,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a2ff0 (entry 0x8a2ff0)
Transfer fn_008a2ff0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a2ff0:
// guest 0x8a2ff0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a2ff0,0xa6fff4u);
case 0x8a2ff5:
// guest 0x8a2ff5 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a2ffa,op_JMP_ebb78690d83c3fec(m,0x8a2ff5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a3000 (entry 0x8a3000)
Transfer fn_008a3000([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a3000:
// guest 0x8a3000 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a3000,0xa70008u);
case 0x8a3005:
// guest 0x8a3005 size=5 ops=1 kind=branch
return branch(0x7f17a0,0x7f17a0,0x8a300a,op_JMP_ebb78690d83c3fec(m,0x8a3005));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a3010 (entry 0x8a3010)
Transfer fn_008a3010([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a3010:
// guest 0x8a3010 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a3010,0xa70070u);
case 0x8a3015:
// guest 0x8a3015 size=6 ops=1 kind=stop
return stop(0x8a3015,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a3020 (entry 0x8a3020)
Transfer fn_008a3020([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a3020:
// guest 0x8a3020 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a3020,0xa70090u);
case 0x8a3025:
// guest 0x8a3025 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a302a,op_JMP_ebb78690d83c3fec(m,0x8a3025));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a3030 (entry 0x8a3030)
Transfer fn_008a3030([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a3030:
// guest 0x8a3030 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a3030,0xa7008cu);
case 0x8a3035:
// guest 0x8a3035 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x8a3035,0x0u,0xffu,0x1u);
case 0x8a3037:
// guest 0x8a3037 size=2 ops=1 kind=branch
return branch(0x8a3030,0x8a304f,0x8a3039,op_JZ_e0d8aa90cf1c04fd(m,0x8a3037));
case 0x8a3039:
// guest 0x8a3039 size=4 ops=17 kind=native
op_ADD_a7ae8f73bfb1c7ac(m,0x8a3039,0x4u,0xffffffffu,0x0u,0xffu,0x1u);
case 0x8a303d:
// guest 0x8a303d size=2 ops=1 kind=native
op_MOV_c06c291ceeb25a29(m,0x8a303d);
case 0x8a303f:
// guest 0x8a303f size=3 ops=9 kind=native
op_ADD_dd995dc59bd2daeb(m,0x8a303f,0x4u,0x0u,0xffu,0x1u);
case 0x8a3042:
// guest 0x8a3042 size=3 ops=11 kind=native
op_CMP_c3abce8883c3a824(m,0x8a3042,0x0u,0xffu,0x1u);
case 0x8a3045:
// guest 0x8a3045 size=2 ops=2 kind=branch
return branch(0x8a3030,0x8a304f,0x8a3047,op_JNZ_5ccbdc67fb56dacb(m,0x8a3045));
case 0x8a3047:
// guest 0x8a3047 size=2 ops=2 kind=native
op_MOV_a4890e9ae773f0c7(m,0x8a3047);
case 0x8a3049:
// guest 0x8a3049 size=2 ops=2 kind=native
op_MOV_68e55ef529a9c751(m,0x8a3049);
case 0x8a304b:
// guest 0x8a304b size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x8a304b,0x1u,0x4u);
case 0x8a304d:
// guest 0x8a304d size=2 ops=4 kind=stop
return stop(0x8a304d,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",8,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9056335,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x8a304f:
// guest 0x8a304f size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a304f,0xa7008cu,0x0u);
case 0x8a3059:
// guest 0x8a3059 size=1 ops=3 kind=ret
return ret(m,0x8a3059,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a3060 (entry 0x8a3060)
Transfer fn_008a3060([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a3060:
// guest 0x8a3060 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a3060,0xa700a0u);
case 0x8a3065:
// guest 0x8a3065 size=5 ops=1 kind=branch
return branch(0x7f3350,0x7f3350,0x8a306a,op_JMP_ebb78690d83c3fec(m,0x8a3065));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a3070 (entry 0x8a3070)
Transfer fn_008a3070([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a3070:
// guest 0x8a3070 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a3070,0xa70114u);
case 0x8a3075:
// guest 0x8a3075 size=6 ops=1 kind=stop
return stop(0x8a3075,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a3080 (entry 0x8a3080)
Transfer fn_008a3080([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a3080:
// guest 0x8a3080 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a3080,0xa70130u);
case 0x8a3085:
// guest 0x8a3085 size=5 ops=1 kind=branch
return branch(0x7b28e0,0x7b28e0,0x8a308a,op_JMP_ebb78690d83c3fec(m,0x8a3085));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a3090 (entry 0x8a3090)
Transfer fn_008a3090([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a3090:
// guest 0x8a3090 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a3090,0xa70154u);
case 0x8a3095:
// guest 0x8a3095 size=5 ops=1 kind=branch
return branch(0x7b28e0,0x7b28e0,0x8a309a,op_JMP_ebb78690d83c3fec(m,0x8a3095));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a30a0 (entry 0x8a30a0)
Transfer fn_008a30a0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a30a0:
// guest 0x8a30a0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a30a0,0xa70178u);
case 0x8a30a5:
// guest 0x8a30a5 size=5 ops=1 kind=branch
return branch(0x7b28e0,0x7b28e0,0x8a30aa,op_JMP_ebb78690d83c3fec(m,0x8a30a5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a30b0 (entry 0x8a30b0)
Transfer fn_008a30b0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a30b0:
// guest 0x8a30b0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a30b0,0xa70210u);
case 0x8a30b5:
// guest 0x8a30b5 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a30ba,op_JMP_ebb78690d83c3fec(m,0x8a30b5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a30c0 (entry 0x8a30c0)
Transfer fn_008a30c0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a30c0:
// guest 0x8a30c0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a30c0,0xa701a0u);
case 0x8a30c5:
// guest 0x8a30c5 size=5 ops=1 kind=branch
return branch(0x5df3a0,0x5df3a0,0x8a30ca,op_JMP_ebb78690d83c3fec(m,0x8a30c5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a30d0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a30d0:
// guest 0x8a30d0 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a30d0,0xa7019cu);
case 0x8a30d5:
// guest 0x8a30d5 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x8a30d5,0x0u,0xffu,0x1u);
case 0x8a30d7:
// guest 0x8a30d7 size=2 ops=1 kind=branch
return branch(0x0,0x8a30ef,0x8a30d9,op_JZ_e0d8aa90cf1c04fd(m,0x8a30d7));
case 0x8a30d9:
// guest 0x8a30d9 size=4 ops=17 kind=native
op_ADD_a7ae8f73bfb1c7ac(m,0x8a30d9,0x4u,0xffffffffu,0x0u,0xffu,0x1u);
case 0x8a30dd:
// guest 0x8a30dd size=2 ops=1 kind=native
op_MOV_c06c291ceeb25a29(m,0x8a30dd);
case 0x8a30df:
// guest 0x8a30df size=3 ops=9 kind=native
op_ADD_dd995dc59bd2daeb(m,0x8a30df,0x4u,0x0u,0xffu,0x1u);
case 0x8a30e2:
// guest 0x8a30e2 size=3 ops=11 kind=native
op_CMP_c3abce8883c3a824(m,0x8a30e2,0x0u,0xffu,0x1u);
case 0x8a30e5:
// guest 0x8a30e5 size=2 ops=2 kind=branch
return branch(0x0,0x8a30ef,0x8a30e7,op_JNZ_5ccbdc67fb56dacb(m,0x8a30e5));
case 0x8a30e7:
// guest 0x8a30e7 size=2 ops=2 kind=native
op_MOV_a4890e9ae773f0c7(m,0x8a30e7);
case 0x8a30e9:
// guest 0x8a30e9 size=2 ops=2 kind=native
op_MOV_68e55ef529a9c751(m,0x8a30e9);
case 0x8a30eb:
// guest 0x8a30eb size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x8a30eb,0x1u,0x4u);
case 0x8a30ed:
// guest 0x8a30ed size=2 ops=4 kind=stop
return stop(0x8a30ed,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",8,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9056495,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x8a30ef:
// guest 0x8a30ef size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a30ef,0xa7019cu,0x0u);
case 0x8a30f9:
// guest 0x8a30f9 size=1 ops=3 kind=ret
return ret(m,0x8a30f9,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a3100 (entry 0x8a3100)
Transfer fn_008a3100([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a3100:
// guest 0x8a3100 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a3100,0x4u);
case 0x8a3101:
// guest 0x8a3101 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a3101,0xa70298u);
case 0x8a3106:
// guest 0x8a3106 size=2 ops=2 kind=native
op_MOV_f6b94869d8e0e5b9(m,0x8a3106);
case 0x8a3108:
// guest 0x8a3108 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a3108,0x4u);
case 0x8a3109:
// guest 0x8a3109 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a3109,0x4u);
case 0x8a310a:
// guest 0x8a310a size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x8a310a,0x8u);
case 0x8a310e:
// guest 0x8a310e size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a310e,0x4u);
case 0x8a310f:
// guest 0x8a310f size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a310f,0xa70294u);
case 0x8a3114:
// guest 0x8a3114 size=5 ops=3 kind=call
return call(m,0x8a3100,0x8a3114,0x7f5450,0x8a3119);
case 0x8a3119:
// guest 0x8a3119 size=6 ops=1 kind=native
op_MOV_4b4fc91b977cffc9(m,0x8a3119,0xa70298u);
case 0x8a311f:
// guest 0x8a311f size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a311f,0x4u);
case 0x8a3120:
// guest 0x8a3120 size=5 ops=3 kind=stop
return stop(0x8a3120,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9056549,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a3125:
// guest 0x8a3125 size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x8a3125,0x0u,0xffu,0x1u);
case 0x8a3127:
// guest 0x8a3127 size=5 ops=1 kind=native
op_MOV_89ffe8f6a817ff77(m,0x8a3127,0xa70298u);
case 0x8a312c:
// guest 0x8a312c size=5 ops=1 kind=native
op_MOV_89ffe8f6a817ff77(m,0x8a312c,0xa7029cu);
case 0x8a3131:
// guest 0x8a3131 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a3131,0x8u,0x0u,0xffu,0x1u);
case 0x8a3134:
// guest 0x8a3134 size=1 ops=3 kind=ret
return ret(m,0x8a3134,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a3140 (entry 0x8a3140)
Transfer fn_008a3140([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a3140:
// guest 0x8a3140 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a3140,0x4u);
case 0x8a3141:
// guest 0x8a3141 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a3141,0xa702c4u);
case 0x8a3146:
// guest 0x8a3146 size=2 ops=2 kind=native
op_MOV_f6b94869d8e0e5b9(m,0x8a3146);
case 0x8a3148:
// guest 0x8a3148 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a3148,0x4u);
case 0x8a3149:
// guest 0x8a3149 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a3149,0x4u);
case 0x8a314a:
// guest 0x8a314a size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x8a314a,0x8u);
case 0x8a314e:
// guest 0x8a314e size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a314e,0x4u);
case 0x8a314f:
// guest 0x8a314f size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a314f,0xa702c0u);
case 0x8a3154:
// guest 0x8a3154 size=5 ops=3 kind=call
return call(m,0x8a3140,0x8a3154,0x7f5510,0x8a3159);
case 0x8a3159:
// guest 0x8a3159 size=6 ops=1 kind=native
op_MOV_4b4fc91b977cffc9(m,0x8a3159,0xa702c4u);
case 0x8a315f:
// guest 0x8a315f size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a315f,0x4u);
case 0x8a3160:
// guest 0x8a3160 size=5 ops=3 kind=stop
return stop(0x8a3160,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9056613,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a3165:
// guest 0x8a3165 size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x8a3165,0x0u,0xffu,0x1u);
case 0x8a3167:
// guest 0x8a3167 size=5 ops=1 kind=native
op_MOV_89ffe8f6a817ff77(m,0x8a3167,0xa702c4u);
case 0x8a316c:
// guest 0x8a316c size=5 ops=1 kind=native
op_MOV_89ffe8f6a817ff77(m,0x8a316c,0xa702c8u);
case 0x8a3171:
// guest 0x8a3171 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a3171,0x8u,0x0u,0xffu,0x1u);
case 0x8a3174:
// guest 0x8a3174 size=1 ops=3 kind=ret
return ret(m,0x8a3174,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a3180([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a3180:
// guest 0x8a3180 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x8a3180,0x4u);
case 0x8a3181:
// guest 0x8a3181 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a3181,0xa70274u);
case 0x8a3186:
// guest 0x8a3186 size=5 ops=3 kind=stop
return stop(0x8a3186,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9056651,4]]],["CALL",null,[["ram",6712880,4]]]]
case 0x8a318b:
// guest 0x8a318b size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a318b,0xa70288u);
case 0x8a3190:
// guest 0x8a3190 size=2 ops=9 kind=native
op_XOR_bad1329b5002a278(m,0x8a3190,0x0u,0xffu,0x1u);
case 0x8a3192:
// guest 0x8a3192 size=2 ops=10 kind=native
op_CMP_4ca3d05958c36914(m,0x8a3192,0x0u,0xffu,0x1u);
case 0x8a3194:
// guest 0x8a3194 size=2 ops=1 kind=branch
return branch(0x0,0x8a319f,0x8a3196,op_JZ_e0d8aa90cf1c04fd(m,0x8a3194));
case 0x8a3196:
// guest 0x8a3196 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a3196,0x4u);
case 0x8a3197:
// guest 0x8a3197 size=5 ops=3 kind=stop
return stop(0x8a3197,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9056668,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a319c:
// guest 0x8a319c size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a319c,0x4u,0x0u,0xffu,0x1u);
case 0x8a319f:
// guest 0x8a319f size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a319f,0xa70278u);
case 0x8a31a4:
// guest 0x8a31a4 size=2 ops=10 kind=native
op_CMP_4ca3d05958c36914(m,0x8a31a4,0x0u,0xffu,0x1u);
case 0x8a31a6:
// guest 0x8a31a6 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a31a6,0xa70288u);
case 0x8a31ac:
// guest 0x8a31ac size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a31ac,0xa7028cu);
case 0x8a31b2:
// guest 0x8a31b2 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a31b2,0xa70290u);
case 0x8a31b8:
// guest 0x8a31b8 size=2 ops=1 kind=branch
return branch(0x0,0x8a31c3,0x8a31ba,op_JZ_e0d8aa90cf1c04fd(m,0x8a31b8));
case 0x8a31ba:
// guest 0x8a31ba size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a31ba,0x4u);
case 0x8a31bb:
// guest 0x8a31bb size=5 ops=3 kind=stop
return stop(0x8a31bb,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9056704,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a31c0:
// guest 0x8a31c0 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a31c0,0x4u,0x0u,0xffu,0x1u);
case 0x8a31c3:
// guest 0x8a31c3 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a31c3,0xa70278u);
case 0x8a31c9:
// guest 0x8a31c9 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a31c9,0xa7027cu);
case 0x8a31cf:
// guest 0x8a31cf size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a31cf,0xa70280u);
case 0x8a31d5:
// guest 0x8a31d5 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x8a31d5,0x0u,0x4u);
case 0x8a31d6:
// guest 0x8a31d6 size=1 ops=3 kind=ret
return ret(m,0x8a31d6,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a31e0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a31e0:
// guest 0x8a31e0 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x8a31e0,0x4u);
case 0x8a31e1:
// guest 0x8a31e1 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a31e1,0xa702a0u);
case 0x8a31e6:
// guest 0x8a31e6 size=5 ops=3 kind=stop
return stop(0x8a31e6,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9056747,4]]],["CALL",null,[["ram",6712880,4]]]]
case 0x8a31eb:
// guest 0x8a31eb size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a31eb,0xa702b4u);
case 0x8a31f0:
// guest 0x8a31f0 size=2 ops=9 kind=native
op_XOR_bad1329b5002a278(m,0x8a31f0,0x0u,0xffu,0x1u);
case 0x8a31f2:
// guest 0x8a31f2 size=2 ops=10 kind=native
op_CMP_4ca3d05958c36914(m,0x8a31f2,0x0u,0xffu,0x1u);
case 0x8a31f4:
// guest 0x8a31f4 size=2 ops=1 kind=branch
return branch(0x0,0x8a31ff,0x8a31f6,op_JZ_e0d8aa90cf1c04fd(m,0x8a31f4));
case 0x8a31f6:
// guest 0x8a31f6 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a31f6,0x4u);
case 0x8a31f7:
// guest 0x8a31f7 size=5 ops=3 kind=stop
return stop(0x8a31f7,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9056764,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a31fc:
// guest 0x8a31fc size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a31fc,0x4u,0x0u,0xffu,0x1u);
case 0x8a31ff:
// guest 0x8a31ff size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a31ff,0xa702a4u);
case 0x8a3204:
// guest 0x8a3204 size=2 ops=10 kind=native
op_CMP_4ca3d05958c36914(m,0x8a3204,0x0u,0xffu,0x1u);
case 0x8a3206:
// guest 0x8a3206 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a3206,0xa702b4u);
case 0x8a320c:
// guest 0x8a320c size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a320c,0xa702b8u);
case 0x8a3212:
// guest 0x8a3212 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a3212,0xa702bcu);
case 0x8a3218:
// guest 0x8a3218 size=2 ops=1 kind=branch
return branch(0x0,0x8a3223,0x8a321a,op_JZ_e0d8aa90cf1c04fd(m,0x8a3218));
case 0x8a321a:
// guest 0x8a321a size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a321a,0x4u);
case 0x8a321b:
// guest 0x8a321b size=5 ops=3 kind=stop
return stop(0x8a321b,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9056800,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a3220:
// guest 0x8a3220 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a3220,0x4u,0x0u,0xffu,0x1u);
case 0x8a3223:
// guest 0x8a3223 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a3223,0xa702a4u);
case 0x8a3229:
// guest 0x8a3229 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a3229,0xa702a8u);
case 0x8a322f:
// guest 0x8a322f size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a322f,0xa702acu);
case 0x8a3235:
// guest 0x8a3235 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x8a3235,0x0u,0x4u);
case 0x8a3236:
// guest 0x8a3236 size=1 ops=3 kind=ret
return ret(m,0x8a3236,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a3240 (entry 0x8a3240)
Transfer fn_008a3240([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a3240:
// guest 0x8a3240 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a3240,0xa70220u);
case 0x8a3245:
// guest 0x8a3245 size=5 ops=1 kind=branch
return branch(0x7f7b40,0x7f7b40,0x8a324a,op_JMP_ebb78690d83c3fec(m,0x8a3245));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a3250 (entry 0x8a3250)
Transfer fn_008a3250([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a3250:
// guest 0x8a3250 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a3250,0xa702f0u);
case 0x8a3255:
// guest 0x8a3255 size=6 ops=1 kind=stop
return stop(0x8a3255,"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",9061176,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a3260 (entry 0x8a3260)
Transfer fn_008a3260([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a3260:
// guest 0x8a3260 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a3260,0xa7030cu);
case 0x8a3265:
// guest 0x8a3265 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a326a,op_JMP_ebb78690d83c3fec(m,0x8a3265));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a3270 (entry 0x8a3270)
Transfer fn_008a3270([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a3270:
// guest 0x8a3270 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a3270,0xa70320u);
case 0x8a3275:
// guest 0x8a3275 size=5 ops=1 kind=branch
return branch(0x7fab50,0x7fab50,0x8a327a,op_JMP_ebb78690d83c3fec(m,0x8a3275));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a3280 (entry 0x8a3280)
Transfer fn_008a3280([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a3280:
// guest 0x8a3280 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a3280,0xa70388u);
case 0x8a3285:
// guest 0x8a3285 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a328a,op_JMP_ebb78690d83c3fec(m,0x8a3285));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a3290 (entry 0x8a3290)
Transfer fn_008a3290([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a3290:
// guest 0x8a3290 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a3290,0xa70398u);
case 0x8a3295:
// guest 0x8a3295 size=5 ops=1 kind=branch
return branch(0x7fbe00,0x7fbe00,0x8a329a,op_JMP_ebb78690d83c3fec(m,0x8a3295));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a32a0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a32a0:
// guest 0x8a32a0 size=5 ops=1 kind=stop
return stop(0x8a32a0,"MOV","import-value:MSVCP80.dll!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ"); // [["COPY",["register",0,4],[["ram",9061176,4]]]]
case 0x8a32a5:
// guest 0x8a32a5 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a32a5,0x4u);
case 0x8a32a6:
// guest 0x8a32a6 size=2 ops=3 kind=native
op_PUSH_31da19997186bf0e(m,0x8a32a6,0x4u);
case 0x8a32a8:
// guest 0x8a32a8 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x8a32a8,0x1cu,0x4u);
case 0x8a32aa:
// guest 0x8a32aa size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x8a32aa,0xa70400u,0x4u);
case 0x8a32af:
// guest 0x8a32af size=5 ops=3 kind=stop
return stop(0x8a32af,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9056948,4]]],["CALL",null,[["ram",6902089,4]]]]
case 0x8a32b4:
// guest 0x8a32b4 size=1 ops=3 kind=ret
return ret(m,0x8a32b4,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a32c0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a32c0:
// guest 0x8a32c0 size=5 ops=1 kind=stop
return stop(0x8a32c0,"MOV","import-value:MSVCP80.dll!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ"); // [["COPY",["register",0,4],[["ram",9061176,4]]]]
case 0x8a32c5:
// guest 0x8a32c5 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a32c5,0x4u);
case 0x8a32c6:
// guest 0x8a32c6 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x8a32c6,0x3u,0x4u);
case 0x8a32c8:
// guest 0x8a32c8 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x8a32c8,0x1cu,0x4u);
case 0x8a32ca:
// guest 0x8a32ca size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x8a32ca,0xa70470u,0x4u);
case 0x8a32cf:
// guest 0x8a32cf size=5 ops=3 kind=stop
return stop(0x8a32cf,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9056980,4]]],["CALL",null,[["ram",6902089,4]]]]
case 0x8a32d4:
// guest 0x8a32d4 size=1 ops=3 kind=ret
return ret(m,0x8a32d4,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a32e0 (entry 0x8a32e0)
Transfer fn_008a32e0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a32e0:
// guest 0x8a32e0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a32e0,0xa704c4u);
case 0x8a32e5:
// guest 0x8a32e5 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a32ea,op_JMP_ebb78690d83c3fec(m,0x8a32e5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a32f0 (entry 0x8a32f0)
Transfer fn_008a32f0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a32f0:
// guest 0x8a32f0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a32f0,0xa704d8u);
case 0x8a32f5:
// guest 0x8a32f5 size=5 ops=1 kind=branch
return branch(0x7fe1a0,0x7fe1a0,0x8a32fa,op_JMP_ebb78690d83c3fec(m,0x8a32f5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a3300 (entry 0x8a3300)
Transfer fn_008a3300([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a3300:
// guest 0x8a3300 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a3300,0xa70540u);
case 0x8a3305:
// guest 0x8a3305 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a330a,op_JMP_ebb78690d83c3fec(m,0x8a3305));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a3310 (entry 0x8a3310)
Transfer fn_008a3310([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a3310:
// guest 0x8a3310 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a3310,0xa70550u);
case 0x8a3315:
// guest 0x8a3315 size=5 ops=1 kind=branch
return branch(0x7ff380,0x7ff380,0x8a331a,op_JMP_ebb78690d83c3fec(m,0x8a3315));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a3320 (entry 0x8a3320)
Transfer fn_008a3320([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a3320:
// guest 0x8a3320 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a3320,0xa705b8u);
case 0x8a3325:
// guest 0x8a3325 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a332a,op_JMP_ebb78690d83c3fec(m,0x8a3325));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a3330 (entry 0x8a3330)
Transfer fn_008a3330([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a3330:
// guest 0x8a3330 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a3330,0xa705c8u);
case 0x8a3335:
// guest 0x8a3335 size=5 ops=1 kind=branch
return branch(0x800780,0x800780,0x8a333a,op_JMP_ebb78690d83c3fec(m,0x8a3335));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a3340 (entry 0x8a3340)
Transfer fn_008a3340([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a3340:
// guest 0x8a3340 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a3340,0xa70630u);
case 0x8a3345:
// guest 0x8a3345 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a334a,op_JMP_ebb78690d83c3fec(m,0x8a3345));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a3350 (entry 0x8a3350)
Transfer fn_008a3350([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a3350:
// guest 0x8a3350 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a3350,0xa70640u);
case 0x8a3355:
// guest 0x8a3355 size=5 ops=1 kind=branch
return branch(0x802520,0x802520,0x8a335a,op_JMP_ebb78690d83c3fec(m,0x8a3355));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a3360 (entry 0x8a3360)
Transfer fn_008a3360([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a3360:
// guest 0x8a3360 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a3360,0xa706a8u);
case 0x8a3365:
// guest 0x8a3365 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a336a,op_JMP_ebb78690d83c3fec(m,0x8a3365));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a3370 (entry 0x8a3370)
Transfer fn_008a3370([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a3370:
// guest 0x8a3370 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a3370,0xa706b8u);
case 0x8a3375:
// guest 0x8a3375 size=5 ops=1 kind=branch
return branch(0x8037f0,0x8037f0,0x8a337a,op_JMP_ebb78690d83c3fec(m,0x8a3375));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a3380 (entry 0x8a3380)
Transfer fn_008a3380([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a3380:
// guest 0x8a3380 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a3380,0xa70720u);
case 0x8a3385:
// guest 0x8a3385 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a338a,op_JMP_ebb78690d83c3fec(m,0x8a3385));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a3390 (entry 0x8a3390)
Transfer fn_008a3390([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a3390:
// guest 0x8a3390 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a3390,0xa70730u);
case 0x8a3395:
// guest 0x8a3395 size=5 ops=1 kind=branch
return branch(0x804a30,0x804a30,0x8a339a,op_JMP_ebb78690d83c3fec(m,0x8a3395));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a33a0 (entry 0x8a33a0)
Transfer fn_008a33a0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a33a0:
// guest 0x8a33a0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a33a0,0xa70798u);
case 0x8a33a5:
// guest 0x8a33a5 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a33aa,op_JMP_ebb78690d83c3fec(m,0x8a33a5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a33b0 (entry 0x8a33b0)
Transfer fn_008a33b0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a33b0:
// guest 0x8a33b0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a33b0,0xa707a8u);
case 0x8a33b5:
// guest 0x8a33b5 size=5 ops=1 kind=branch
return branch(0x8067f0,0x8067f0,0x8a33ba,op_JMP_ebb78690d83c3fec(m,0x8a33b5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a33c0 (entry 0x8a33c0)
Transfer fn_008a33c0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a33c0:
// guest 0x8a33c0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a33c0,0xa70810u);
case 0x8a33c5:
// guest 0x8a33c5 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a33ca,op_JMP_ebb78690d83c3fec(m,0x8a33c5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a33d0 (entry 0x8a33d0)
Transfer fn_008a33d0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a33d0:
// guest 0x8a33d0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a33d0,0xa70820u);
case 0x8a33d5:
// guest 0x8a33d5 size=5 ops=1 kind=branch
return branch(0x807b20,0x807b20,0x8a33da,op_JMP_ebb78690d83c3fec(m,0x8a33d5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a33e0 (entry 0x8a33e0)
Transfer fn_008a33e0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a33e0:
// guest 0x8a33e0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a33e0,0xa70888u);
case 0x8a33e5:
// guest 0x8a33e5 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a33ea,op_JMP_ebb78690d83c3fec(m,0x8a33e5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a33f0 (entry 0x8a33f0)
Transfer fn_008a33f0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a33f0:
// guest 0x8a33f0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a33f0,0xa70898u);
case 0x8a33f5:
// guest 0x8a33f5 size=5 ops=1 kind=branch
return branch(0x809040,0x809040,0x8a33fa,op_JMP_ebb78690d83c3fec(m,0x8a33f5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a3400 (entry 0x8a3400)
Transfer fn_008a3400([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a3400:
// guest 0x8a3400 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a3400,0xa70900u);
case 0x8a3405:
// guest 0x8a3405 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a340a,op_JMP_ebb78690d83c3fec(m,0x8a3405));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a3410 (entry 0x8a3410)
Transfer fn_008a3410([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a3410:
// guest 0x8a3410 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a3410,0xa70910u);
case 0x8a3415:
// guest 0x8a3415 size=5 ops=1 kind=branch
return branch(0x80a760,0x80a760,0x8a341a,op_JMP_ebb78690d83c3fec(m,0x8a3415));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a3420 (entry 0x8a3420)
Transfer fn_008a3420([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a3420:
// guest 0x8a3420 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a3420,0xa70978u);
case 0x8a3425:
// guest 0x8a3425 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a342a,op_JMP_ebb78690d83c3fec(m,0x8a3425));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a3430 (entry 0x8a3430)
Transfer fn_008a3430([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a3430:
// guest 0x8a3430 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a3430,0xa70988u);
case 0x8a3435:
// guest 0x8a3435 size=5 ops=1 kind=branch
return branch(0x80c100,0x80c100,0x8a343a,op_JMP_ebb78690d83c3fec(m,0x8a3435));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a3440 (entry 0x8a3440)
Transfer fn_008a3440([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a3440:
// guest 0x8a3440 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a3440,0xa709f0u);
case 0x8a3445:
// guest 0x8a3445 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a344a,op_JMP_ebb78690d83c3fec(m,0x8a3445));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a3450 (entry 0x8a3450)
Transfer fn_008a3450([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a3450:
// guest 0x8a3450 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a3450,0xa70a00u);
case 0x8a3455:
// guest 0x8a3455 size=5 ops=1 kind=branch
return branch(0x80daf0,0x80daf0,0x8a345a,op_JMP_ebb78690d83c3fec(m,0x8a3455));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a3460 (entry 0x8a3460)
Transfer fn_008a3460([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a3460:
// guest 0x8a3460 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a3460,0xa70a68u);
case 0x8a3465:
// guest 0x8a3465 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a346a,op_JMP_ebb78690d83c3fec(m,0x8a3465));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a3470 (entry 0x8a3470)
Transfer fn_008a3470([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a3470:
// guest 0x8a3470 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a3470,0xa70a78u);
case 0x8a3475:
// guest 0x8a3475 size=5 ops=1 kind=branch
return branch(0x810080,0x810080,0x8a347a,op_JMP_ebb78690d83c3fec(m,0x8a3475));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a3480 (entry 0x8a3480)
Transfer fn_008a3480([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a3480:
// guest 0x8a3480 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a3480,0xa70c30u);
case 0x8a3485:
// guest 0x8a3485 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x8a3485,0x0u,0xffu,0x1u);
case 0x8a3487:
// guest 0x8a3487 size=2 ops=1 kind=branch
return branch(0x8a3480,0x8a3492,0x8a3489,op_JZ_e0d8aa90cf1c04fd(m,0x8a3487));
case 0x8a3489:
// guest 0x8a3489 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a3489,0x4u);
case 0x8a348a:
// guest 0x8a348a size=5 ops=3 kind=stop
return stop(0x8a348a,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9057423,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a348f:
// guest 0x8a348f size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a348f,0x4u,0x0u,0xffu,0x1u);
case 0x8a3492:
// guest 0x8a3492 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a3492,0xa70c30u,0x0u);
case 0x8a349c:
// guest 0x8a349c size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a349c,0xa70c34u,0x0u);
case 0x8a34a6:
// guest 0x8a34a6 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a34a6,0xa70c38u,0x0u);
case 0x8a34b0:
// guest 0x8a34b0 size=1 ops=3 kind=ret
return ret(m,0x8a34b0,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a34c0 (entry 0x8a34c0)
Transfer fn_008a34c0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a34c0:
// guest 0x8a34c0 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x8a34c0,0x6a5db0u,0x4u);
case 0x8a34c5:
// guest 0x8a34c5 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x8a34c5,0xfu,0x4u);
case 0x8a34c7:
// guest 0x8a34c7 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x8a34c7,0x14u,0x4u);
case 0x8a34c9:
// guest 0x8a34c9 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x8a34c9,0xa70b00u,0x4u);
case 0x8a34ce:
// guest 0x8a34ce size=5 ops=3 kind=call
return call(m,0x8a34c0,0x8a34ce,0x695149,0x8a34d3);
case 0x8a34d3:
// guest 0x8a34d3 size=1 ops=3 kind=ret
return ret(m,0x8a34d3,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a34e0 (entry 0x8a34e0)
Transfer fn_008a34e0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a34e0:
// guest 0x8a34e0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a34e0,0xa70c48u);
case 0x8a34e5:
// guest 0x8a34e5 size=5 ops=1 kind=branch
return branch(0x813a80,0x813a80,0x8a34ea,op_JMP_ebb78690d83c3fec(m,0x8a34e5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a34f0 (entry 0x8a34f0)
Transfer fn_008a34f0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a34f0:
// guest 0x8a34f0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a34f0,0xa70d68u);
case 0x8a34f5:
// guest 0x8a34f5 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a34fa,op_JMP_ebb78690d83c3fec(m,0x8a34f5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a3500 (entry 0x8a3500)
Transfer fn_008a3500([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a3500:
// guest 0x8a3500 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a3500,0xa70d10u);
case 0x8a3505:
// guest 0x8a3505 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a350a,op_JMP_ebb78690d83c3fec(m,0x8a3505));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a3510 (entry 0x8a3510)
Transfer fn_008a3510([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a3510:
// guest 0x8a3510 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a3510,0xa70d94u);
case 0x8a3515:
// guest 0x8a3515 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a351a,op_JMP_ebb78690d83c3fec(m,0x8a3515));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a3520 (entry 0x8a3520)
Transfer fn_008a3520([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a3520:
// guest 0x8a3520 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a3520,0xa70e40u);
case 0x8a3525:
// guest 0x8a3525 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a352a,op_JMP_ebb78690d83c3fec(m,0x8a3525));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a3530 (entry 0x8a3530)
Transfer fn_008a3530([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a3530:
// guest 0x8a3530 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a3530,0xa70cb8u);
case 0x8a3535:
// guest 0x8a3535 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a353a,op_JMP_ebb78690d83c3fec(m,0x8a3535));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a3540 (entry 0x8a3540)
Transfer fn_008a3540([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a3540:
// guest 0x8a3540 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a3540,0xa70e14u);
case 0x8a3545:
// guest 0x8a3545 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a354a,op_JMP_ebb78690d83c3fec(m,0x8a3545));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a3550 (entry 0x8a3550)
Transfer fn_008a3550([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a3550:
// guest 0x8a3550 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a3550,0xa70d3cu);
case 0x8a3555:
// guest 0x8a3555 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a355a,op_JMP_ebb78690d83c3fec(m,0x8a3555));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a3560 (entry 0x8a3560)
Transfer fn_008a3560([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a3560:
// guest 0x8a3560 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a3560,0xa70ce4u);
case 0x8a3565:
// guest 0x8a3565 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a356a,op_JMP_ebb78690d83c3fec(m,0x8a3565));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a3570 (entry 0x8a3570)
Transfer fn_008a3570([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a3570:
// guest 0x8a3570 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a3570,0xa70c8cu);
case 0x8a3575:
// guest 0x8a3575 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a357a,op_JMP_ebb78690d83c3fec(m,0x8a3575));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a3580 (entry 0x8a3580)
Transfer fn_008a3580([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a3580:
// guest 0x8a3580 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a3580,0xa70dc0u);
case 0x8a3585:
// guest 0x8a3585 size=5 ops=1 kind=branch
return branch(0x816190,0x816190,0x8a358a,op_JMP_ebb78690d83c3fec(m,0x8a3585));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a3590 (entry 0x8a3590)
Transfer fn_008a3590([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a3590:
// guest 0x8a3590 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a3590,0xa70e78u);
case 0x8a3595:
// guest 0x8a3595 size=5 ops=1 kind=branch
return branch(0x8175b0,0x8175b0,0x8a359a,op_JMP_ebb78690d83c3fec(m,0x8a3595));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a35a0 (entry 0x8a35a0)
Transfer fn_008a35a0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a35a0:
// guest 0x8a35a0 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a35a0,0xa7470cu);
case 0x8a35a5:
// guest 0x8a35a5 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x8a35a5,0x0u,0xffu,0x1u);
case 0x8a35a7:
// guest 0x8a35a7 size=2 ops=1 kind=branch
return branch(0x8a35a0,0x8a35be,0x8a35a9,op_JZ_e0d8aa90cf1c04fd(m,0x8a35a7));
case 0x8a35a9:
// guest 0x8a35a9 size=6 ops=1 kind=native
op_MOV_4b4fc91b977cffc9(m,0x8a35a9,0xa74714u);
case 0x8a35af:
// guest 0x8a35af size=2 ops=9 kind=native
op_SUB_e29dcfb6994224b9(m,0x8a35af,0x0u,0xffu,0x1u);
case 0x8a35b1:
// guest 0x8a35b1 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a35b1,0x4u);
case 0x8a35b2:
// guest 0x8a35b2 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a35b2,0x4u);
case 0x8a35b3:
// guest 0x8a35b3 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a35b3,0xa74708u);
case 0x8a35b8:
// guest 0x8a35b8 size=6 ops=4 kind=stop
return stop(0x8a35b8,"CALL","import:MSVCP80.dll!?deallocate@?$allocator@D@std@@QAEXPADI@Z"); // [["COPY",["unique",388864,4],[["ram",9061068,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9057726,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x8a35be:
// guest 0x8a35be size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a35be,0xa7470cu,0x0u);
case 0x8a35c8:
// guest 0x8a35c8 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a35c8,0xa74710u,0x0u);
case 0x8a35d2:
// guest 0x8a35d2 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a35d2,0xa74714u,0x0u);
case 0x8a35dc:
// guest 0x8a35dc size=1 ops=3 kind=ret
return ret(m,0x8a35dc,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a35e0 (entry 0x8a35e0)
Transfer fn_008a35e0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a35e0:
// guest 0x8a35e0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a35e0,0xa7473cu);
case 0x8a35e5:
// guest 0x8a35e5 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a35ea,op_JMP_ebb78690d83c3fec(m,0x8a35e5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a35f0 (entry 0x8a35f0)
Transfer fn_008a35f0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a35f0:
// guest 0x8a35f0 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a35f0,0xa74730u);
case 0x8a35f5:
// guest 0x8a35f5 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x8a35f5,0x0u,0xffu,0x1u);
case 0x8a35f7:
// guest 0x8a35f7 size=2 ops=1 kind=branch
return branch(0x8a35f0,0x8a3602,0x8a35f9,op_JZ_e0d8aa90cf1c04fd(m,0x8a35f7));
case 0x8a35f9:
// guest 0x8a35f9 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a35f9,0x4u);
case 0x8a35fa:
// guest 0x8a35fa size=5 ops=3 kind=stop
return stop(0x8a35fa,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9057791,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a35ff:
// guest 0x8a35ff size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a35ff,0x4u,0x0u,0xffu,0x1u);
case 0x8a3602:
// guest 0x8a3602 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x8a3602,0xa74724u,0x4u);
case 0x8a3607:
// guest 0x8a3607 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a3607,0xa74730u,0x0u);
case 0x8a3611:
// guest 0x8a3611 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a3611,0xa74734u,0x0u);
case 0x8a361b:
// guest 0x8a361b size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a361b,0xa74738u,0x0u);
case 0x8a3625:
// guest 0x8a3625 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a3625,0xa74724u,0x8a8674u);
case 0x8a362f:
// guest 0x8a362f size=5 ops=3 kind=call
return call(m,0x8a35f0,0x8a362f,0x81ddf0,0x8a3634);
case 0x8a3634:
// guest 0x8a3634 size=2 ops=1 kind=native
op_MOV_c06c291ceeb25a29(m,0x8a3634);
case 0x8a3636:
// guest 0x8a3636 size=5 ops=3 kind=call
return call(m,0x8a35f0,0x8a3636,0x81dbd0,0x8a363b);
case 0x8a363b:
// guest 0x8a363b size=1 ops=3 kind=ret
return ret(m,0x8a363b,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a3640 (entry 0x8a3640)
Transfer fn_008a3640([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a3640:
// guest 0x8a3640 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a3640,0xa74768u);
case 0x8a3645:
// guest 0x8a3645 size=5 ops=1 kind=branch
return branch(0x81c890,0x81c890,0x8a364a,op_JMP_ebb78690d83c3fec(m,0x8a3645));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_008a3650([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a3650:
// guest 0x8a3650 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a3650,0xa74870u);
case 0x8a3655:
// guest 0x8a3655 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x8a3655,0x4u);
case 0x8a3656:
// guest 0x8a3656 size=2 ops=9 kind=native
op_XOR_bad1329b5002a278(m,0x8a3656,0x0u,0xffu,0x1u);
case 0x8a3658:
// guest 0x8a3658 size=2 ops=10 kind=native
op_CMP_4ca3d05958c36914(m,0x8a3658,0x0u,0xffu,0x1u);
case 0x8a365a:
// guest 0x8a365a size=2 ops=1 kind=branch
return branch(0x0,0x8a3665,0x8a365c,op_JZ_e0d8aa90cf1c04fd(m,0x8a365a));
case 0x8a365c:
// guest 0x8a365c size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a365c,0x4u);
case 0x8a365d:
// guest 0x8a365d size=5 ops=3 kind=stop
return stop(0x8a365d,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9057890,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a3662:
// guest 0x8a3662 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a3662,0x4u,0x0u,0xffu,0x1u);
case 0x8a3665:
// guest 0x8a3665 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a3665,0xa74860u);
case 0x8a366a:
// guest 0x8a366a size=2 ops=10 kind=native
op_CMP_4ca3d05958c36914(m,0x8a366a,0x0u,0xffu,0x1u);
case 0x8a366c:
// guest 0x8a366c size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a366c,0xa74870u);
case 0x8a3672:
// guest 0x8a3672 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a3672,0xa74874u);
case 0x8a3678:
// guest 0x8a3678 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a3678,0xa74878u);
case 0x8a367e:
// guest 0x8a367e size=2 ops=1 kind=branch
return branch(0x0,0x8a3689,0x8a3680,op_JZ_e0d8aa90cf1c04fd(m,0x8a367e));
case 0x8a3680:
// guest 0x8a3680 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a3680,0x4u);
case 0x8a3681:
// guest 0x8a3681 size=5 ops=3 kind=stop
return stop(0x8a3681,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9057926,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a3686:
// guest 0x8a3686 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a3686,0x4u,0x0u,0xffu,0x1u);
case 0x8a3689:
// guest 0x8a3689 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a3689,0xa74860u);
case 0x8a368f:
// guest 0x8a368f size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a368f,0xa74864u);
case 0x8a3695:
// guest 0x8a3695 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a3695,0xa74868u);
case 0x8a369b:
// guest 0x8a369b size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x8a369b,0x0u,0x4u);
case 0x8a369c:
// guest 0x8a369c size=1 ops=3 kind=ret
return ret(m,0x8a369c,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a36a0 (entry 0x8a36a0)
Transfer fn_008a36a0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a36a0:
// guest 0x8a36a0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a36a0,0xa74880u);
case 0x8a36a5:
// guest 0x8a36a5 size=5 ops=1 kind=branch
return branch(0x81eed0,0x81eed0,0x8a36aa,op_JMP_ebb78690d83c3fec(m,0x8a36a5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a36b0 (entry 0x8a36b0)
Transfer fn_008a36b0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a36b0:
// guest 0x8a36b0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a36b0,0xa748f0u);
case 0x8a36b5:
// guest 0x8a36b5 size=5 ops=1 kind=branch
return branch(0x821220,0x821220,0x8a36ba,op_JMP_ebb78690d83c3fec(m,0x8a36b5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a36c0 (entry 0x8a36c0)
Transfer fn_008a36c0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a36c0:
// guest 0x8a36c0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a36c0,0xa7499cu);
case 0x8a36c5:
// guest 0x8a36c5 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a36ca,op_JMP_ebb78690d83c3fec(m,0x8a36c5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a36d0 (entry 0x8a36d0)
Transfer fn_008a36d0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a36d0:
// guest 0x8a36d0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a36d0,0xa74948u);
case 0x8a36d5:
// guest 0x8a36d5 size=5 ops=1 kind=branch
return branch(0x823800,0x823800,0x8a36da,op_JMP_ebb78690d83c3fec(m,0x8a36d5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a36e0 (entry 0x8a36e0)
Transfer fn_008a36e0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a36e0:
// guest 0x8a36e0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a36e0,0xa74a14u);
case 0x8a36e5:
// guest 0x8a36e5 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a36ea,op_JMP_ebb78690d83c3fec(m,0x8a36e5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a36f0 (entry 0x8a36f0)
Transfer fn_008a36f0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a36f0:
// guest 0x8a36f0 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a36f0,0xa749c0u);
case 0x8a36f5:
// guest 0x8a36f5 size=5 ops=1 kind=branch
return branch(0x826320,0x826320,0x8a36fa,op_JMP_ebb78690d83c3fec(m,0x8a36f5));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a3700 (entry 0x8a3700)
Transfer fn_008a3700([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a3700:
// guest 0x8a3700 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a3700,0xa74a7cu);
case 0x8a3705:
// guest 0x8a3705 size=5 ops=1 kind=branch
return branch(0x657370,0x657370,0x8a370a,op_JMP_ebb78690d83c3fec(m,0x8a3705));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a3710 (entry 0x8a3710)
Transfer fn_008a3710([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a3710:
// guest 0x8a3710 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a3710,0xa74a28u);
case 0x8a3715:
// guest 0x8a3715 size=5 ops=1 kind=branch
return branch(0x827d10,0x827d10,0x8a371a,op_JMP_ebb78690d83c3fec(m,0x8a3715));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a3720 (entry 0x8a3720)
Transfer fn_008a3720([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a3720:
// guest 0x8a3720 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a3720,0xa74a98u);
case 0x8a3725:
// guest 0x8a3725 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x8a3725,0x0u,0xffu,0x1u);
case 0x8a3727:
// guest 0x8a3727 size=2 ops=1 kind=branch
return branch(0x8a3720,0x8a3732,0x8a3729,op_JZ_e0d8aa90cf1c04fd(m,0x8a3727));
case 0x8a3729:
// guest 0x8a3729 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a3729,0x4u);
case 0x8a372a:
// guest 0x8a372a size=5 ops=3 kind=stop
return stop(0x8a372a,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9058095,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a372f:
// guest 0x8a372f size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a372f,0x4u,0x0u,0xffu,0x1u);
case 0x8a3732:
// guest 0x8a3732 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a3732,0xa74a98u,0x0u);
case 0x8a373c:
// guest 0x8a373c size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a373c,0xa74a9cu,0x0u);
case 0x8a3746:
// guest 0x8a3746 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a3746,0xa74aa0u,0x0u);
case 0x8a3750:
// guest 0x8a3750 size=1 ops=3 kind=ret
return ret(m,0x8a3750,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a3760 (entry 0x8a3760)
Transfer fn_008a3760([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a3760:
// guest 0x8a3760 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a3760,0x4u);
case 0x8a3761:
// guest 0x8a3761 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a3761,0xa74aacu);
case 0x8a3766:
// guest 0x8a3766 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x8a3766,0x0u,0xffu,0x1u);
case 0x8a3768:
// guest 0x8a3768 size=2 ops=1 kind=branch
return branch(0x8a3760,0x8a378e,0x8a376a,op_JZ_e0d8aa90cf1c04fd(m,0x8a3768));
case 0x8a376a:
// guest 0x8a376a size=3 ops=2 kind=native
op_MOV_43c719961485927b(m,0x8a376a);
case 0x8a376d:
// guest 0x8a376d size=6 ops=1 kind=native
op_MOV_8f21430372f5355d(m,0x8a376d,0xa74ab0u);
case 0x8a3773:
// guest 0x8a3773 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8a3773,0x4u);
case 0x8a3774:
// guest 0x8a3774 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x8a3774,0xa74aa8u,0x4u);
case 0x8a3779:
// guest 0x8a3779 size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x8a3779,0x4u);
case 0x8a377a:
// guest 0x8a377a size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a377a,0x4u);
case 0x8a377b:
// guest 0x8a377b size=5 ops=3 kind=call
return call(m,0x8a3760,0x8a377b,0x828550,0x8a3780);
case 0x8a3780:
// guest 0x8a3780 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a3780,0xa74aacu);
case 0x8a3785:
// guest 0x8a3785 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a3785,0x4u);
case 0x8a3786:
// guest 0x8a3786 size=5 ops=3 kind=stop
return stop(0x8a3786,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9058187,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a378b:
// guest 0x8a378b size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a378b,0x14u,0x0u,0xffu,0x1u);
case 0x8a378e:
// guest 0x8a378e size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a378e,0xa74aacu,0x0u);
case 0x8a3798:
// guest 0x8a3798 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a3798,0xa74ab0u,0x0u);
case 0x8a37a2:
// guest 0x8a37a2 size=10 ops=1 kind=native
op_MOV_b4b76baab7551349(m,0x8a37a2,0xa74ab4u,0x0u);
case 0x8a37ac:
// guest 0x8a37ac size=1 ops=4 kind=native
op_POP_14fcfe732448b21f(m,0x8a37ac,0x0u,0x4u);
case 0x8a37ad:
// guest 0x8a37ad size=1 ops=3 kind=ret
return ret(m,0x8a37ad,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
// FUN_008a37b0 (entry 0x8a37b0)
Transfer fn_008a37b0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8a37b0:
// guest 0x8a37b0 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a37b0,0xa74accu);
case 0x8a37b5:
// guest 0x8a37b5 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x8a37b5,0x4u);
case 0x8a37b6:
// guest 0x8a37b6 size=2 ops=9 kind=native
op_XOR_bad1329b5002a278(m,0x8a37b6,0x0u,0xffu,0x1u);
case 0x8a37b8:
// guest 0x8a37b8 size=2 ops=10 kind=native
op_CMP_4ca3d05958c36914(m,0x8a37b8,0x0u,0xffu,0x1u);
case 0x8a37ba:
// guest 0x8a37ba size=2 ops=1 kind=branch
return branch(0x8a37b0,0x8a37c5,0x8a37bc,op_JZ_e0d8aa90cf1c04fd(m,0x8a37ba));
case 0x8a37bc:
// guest 0x8a37bc size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a37bc,0x4u);
case 0x8a37bd:
// guest 0x8a37bd size=5 ops=3 kind=stop
return stop(0x8a37bd,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9058242,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a37c2:
// guest 0x8a37c2 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a37c2,0x4u,0x0u,0xffu,0x1u);
case 0x8a37c5:
// guest 0x8a37c5 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x8a37c5,0xa74abcu);
case 0x8a37ca:
// guest 0x8a37ca size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a37ca,0xa74accu);
case 0x8a37d0:
// guest 0x8a37d0 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a37d0,0xa74ad0u);
case 0x8a37d6:
// guest 0x8a37d6 size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a37d6,0xa74ad4u);
case 0x8a37dc:
// guest 0x8a37dc size=5 ops=3 kind=call
return call(m,0x8a37b0,0x8a37dc,0x7dd450,0x8a37e1);
case 0x8a37e1:
// guest 0x8a37e1 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x8a37e1,0xa74ac0u);
case 0x8a37e6:
// guest 0x8a37e6 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8a37e6,0x4u);
case 0x8a37e7:
// guest 0x8a37e7 size=5 ops=3 kind=stop
return stop(0x8a37e7,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",9058284,4]]],["CALL",null,[["ram",6901702,4]]]]
case 0x8a37ec:
// guest 0x8a37ec size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8a37ec,0x4u,0x0u,0xffu,0x1u);
case 0x8a37ef:
// guest 0x8a37ef size=6 ops=1 kind=native
op_MOV_5e9c8e10cac653ec(m,0x8a37ef,0xa74ac0u);
case 0x8a37f5:
// guest 0x8a37f5 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x8a37f5,0x0u,0x4u);
case 0x8a37f6:
// guest 0x8a37f6 size=1 ops=3 kind=ret
return ret(m,0x8a37f6,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
}
