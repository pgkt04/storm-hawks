#include "repe_cmpsb.hpp"
#include "string_step.hpp"
#include "service.hpp"
#include "text_calls.hpp"
namespace whole {
void op_ADD_550b8d89abd783d6(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_AND_da88fdc030c904b5(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_CMP_267a8fc39579da83(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_CMP_8446efaed15c3ccf(Client& m,u32 pc,Word p0,Word p1,Word p2);
bool op_JMP_7ecfd8300118249e(Client& m,u32 pc);
bool op_JNZ_5ccbdc67fb56dacb(Client& m,u32 pc);
bool op_JZ_e0d8aa90cf1c04fd(Client& m,u32 pc);
void op_LEA_27075209a959d53a(Client& m,u32 pc,Word p0);
void op_LEA_2d8411013a7e72a3(Client& m,u32 pc,Word p0);
void op_LEA_527d6763605e57c2(Client& m,u32 pc,Word p0);
void op_MOVZX_f7c3611c779be2db(Client& m,u32 pc);
void op_MOV_330605df17b1ef73(Client& m,u32 pc,Word p0);
void op_MOV_761ebe1786ca85de(Client& m,u32 pc,Word p0);
void op_MOV_84b1df755ba52786(Client& m,u32 pc,Word p0);
void op_MOV_8d6df103ffc67865(Client& m,u32 pc,Word p0);
void op_MOV_c3c61c2a4f4f3bce(Client& m,u32 pc,Word p0);
void op_MOV_d1c8161cfba4e4ff(Client& m,u32 pc,Word p0);
void op_MOV_d998dc7440ed4a86(Client& m,u32 pc,Word p0);
void op_MOV_f6b94869d8e0e5b9(Client& m,u32 pc);
void op_POP_506ef794d915a21b(Client& m,u32 pc,Word p0,Word p1);
void op_PUSH_577c44190275928e(Client& m,u32 pc,Word p0);
void op_PUSH_8c8b9ac7ec8fb54c(Client& m,u32 pc,Word p0);
void op_PUSH_a7e08b55719694fe(Client& m,u32 pc,Word p0);
void op_PUSH_d0c2eb326264bb66(Client& m,u32 pc,Word p0,Word p1);
void op_SHR_58d9c07ca3346884(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4);
void op_SHR_999a0be19684315d(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4);
void op_SUB_63d014e01d912413(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_TEST_7e381868816bff60(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_0614199b9892816d(Client& m,u32 pc,Word p0,Word p1,Word p2);
Transfer orphan_0064ec30([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x64ec30:
// guest 0x64ec30 size=3 ops=9 kind=native
op_SUB_63d014e01d912413(m,0x64ec30,0x1cu,0x0u,0xffu,0x1u);
case 0x64ec33:
// guest 0x64ec33 size=2 ops=9 kind=native
op_TEST_7e381868816bff60(m,0x64ec33,0x0u,0xffu,0x1u);
case 0x64ec35:
// guest 0x64ec35 size=2 ops=1 kind=branch
return branch(0x0,0x64ec3c,0x64ec37,op_JZ_e0d8aa90cf1c04fd(m,0x64ec35));
case 0x64ec37:
// guest 0x64ec37 size=3 ops=2 kind=native
op_LEA_27075209a959d53a(m,0x64ec37,0x4u);
case 0x64ec3a:
// guest 0x64ec3a size=2 ops=1 kind=branch
return branch(0x0,0x64ec3e,0x64ec3c,op_JMP_7ecfd8300118249e(m,0x64ec3a));
case 0x64ec3c:
// guest 0x64ec3c size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x64ec3c,0x0u,0xffu,0x1u);
case 0x64ec3e:
// guest 0x64ec3e size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x64ec3e,0x4u);
case 0x64ec3f:
// guest 0x64ec3f size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x64ec3f,0x4u);
case 0x64ec40:
// guest 0x64ec40 size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x64ec40,0x8u);
case 0x64ec44:
// guest 0x64ec44 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x64ec44,0x4u);
case 0x64ec45:
// guest 0x64ec45 size=5 ops=3 kind=stop
return stop(0x64ec45,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6614090,4]]],["CALL",null,[["ram",6613840,4]]]]
case 0x64ec4a:
// guest 0x64ec4a size=2 ops=2 kind=native
op_MOV_f6b94869d8e0e5b9(m,0x64ec4a);
case 0x64ec4c:
// guest 0x64ec4c size=4 ops=3 kind=native
op_MOV_84b1df755ba52786(m,0x64ec4c,0x18u);
case 0x64ec50:
// guest 0x64ec50 size=3 ops=3 kind=native
op_MOV_330605df17b1ef73(m,0x64ec50,0x4u);
case 0x64ec53:
// guest 0x64ec53 size=4 ops=3 kind=native
op_MOV_8d6df103ffc67865(m,0x64ec53,0x1cu);
case 0x64ec57:
// guest 0x64ec57 size=3 ops=3 kind=native
op_MOV_c3c61c2a4f4f3bce(m,0x64ec57,0x8u);
case 0x64ec5a:
// guest 0x64ec5a size=4 ops=3 kind=native
op_MOV_d1c8161cfba4e4ff(m,0x64ec5a,0x20u);
case 0x64ec5e:
// guest 0x64ec5e size=3 ops=41 kind=native
op_SHR_999a0be19684315d(m,0x64ec5e,0x10u,0x1fu,0x0u,0x1u,0xffu);
case 0x64ec61:
// guest 0x64ec61 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x64ec61,0x8u,0x0u,0xffu,0x1u);
case 0x64ec64:
// guest 0x64ec64 size=4 ops=41 kind=native
op_SHR_58d9c07ca3346884(m,0x64ec64,0xdu,0x1fu,0x0u,0x1u,0xffu);
case 0x64ec68:
// guest 0x64ec68 size=2 ops=2 kind=branch
return branch(0x0,0x64ec71,0x64ec6a,op_JNZ_5ccbdc67fb56dacb(m,0x64ec68));
case 0x64ec6a:
// guest 0x64ec6a size=5 ops=1 kind=native
op_MOV_d998dc7440ed4a86(m,0x64ec6a,0x8c9c28u);
case 0x64ec6f:
// guest 0x64ec6f size=2 ops=1 kind=branch
return branch(0x0,0x64ecc2,0x64ec71,op_JMP_7ecfd8300118249e(m,0x64ec6f));
case 0x64ec71:
// guest 0x64ec71 size=4 ops=9 kind=native
op_CMP_8446efaed15c3ccf(m,0x64ec71,0x1u,0x0u,0xffu);
case 0x64ec75:
// guest 0x64ec75 size=2 ops=2 kind=branch
return branch(0x0,0x64ec7e,0x64ec77,op_JNZ_5ccbdc67fb56dacb(m,0x64ec75));
case 0x64ec77:
// guest 0x64ec77 size=5 ops=1 kind=native
op_MOV_d998dc7440ed4a86(m,0x64ec77,0x8a99b0u);
case 0x64ec7c:
// guest 0x64ec7c size=2 ops=1 kind=branch
return branch(0x0,0x64ecc2,0x64ec7e,op_JMP_7ecfd8300118249e(m,0x64ec7c));
case 0x64ec7e:
// guest 0x64ec7e size=4 ops=9 kind=native
op_CMP_267a8fc39579da83(m,0x64ec7e,0x2u,0x0u,0xffu,0x1u);
case 0x64ec82:
// guest 0x64ec82 size=2 ops=2 kind=branch
return branch(0x0,0x64ec8b,0x64ec84,op_JNZ_5ccbdc67fb56dacb(m,0x64ec82));
case 0x64ec84:
// guest 0x64ec84 size=5 ops=1 kind=native
op_MOV_d998dc7440ed4a86(m,0x64ec84,0x8abef4u);
case 0x64ec89:
// guest 0x64ec89 size=2 ops=1 kind=branch
return branch(0x0,0x64ecc2,0x64ec8b,op_JMP_7ecfd8300118249e(m,0x64ec89));
case 0x64ec8b:
// guest 0x64ec8b size=4 ops=9 kind=native
op_CMP_267a8fc39579da83(m,0x64ec8b,0x3u,0x0u,0xffu,0x1u);
case 0x64ec8f:
// guest 0x64ec8f size=2 ops=2 kind=branch
return branch(0x0,0x64ec98,0x64ec91,op_JNZ_5ccbdc67fb56dacb(m,0x64ec8f));
case 0x64ec91:
// guest 0x64ec91 size=5 ops=1 kind=native
op_MOV_d998dc7440ed4a86(m,0x64ec91,0x8c9c1cu);
case 0x64ec96:
// guest 0x64ec96 size=2 ops=1 kind=branch
return branch(0x0,0x64ecc2,0x64ec98,op_JMP_7ecfd8300118249e(m,0x64ec96));
case 0x64ec98:
// guest 0x64ec98 size=4 ops=9 kind=native
op_CMP_267a8fc39579da83(m,0x64ec98,0x4u,0x0u,0xffu,0x1u);
case 0x64ec9c:
// guest 0x64ec9c size=2 ops=2 kind=branch
return branch(0x0,0x64eca5,0x64ec9e,op_JNZ_5ccbdc67fb56dacb(m,0x64ec9c));
case 0x64ec9e:
// guest 0x64ec9e size=5 ops=1 kind=native
op_MOV_d998dc7440ed4a86(m,0x64ec9e,0x8c9c0cu);
case 0x64eca3:
// guest 0x64eca3 size=2 ops=1 kind=branch
return branch(0x0,0x64ecc2,0x64eca5,op_JMP_7ecfd8300118249e(m,0x64eca3));
case 0x64eca5:
// guest 0x64eca5 size=4 ops=9 kind=native
op_CMP_267a8fc39579da83(m,0x64eca5,0x5u,0x0u,0xffu,0x1u);
case 0x64eca9:
// guest 0x64eca9 size=2 ops=2 kind=branch
return branch(0x0,0x64ecb2,0x64ecab,op_JNZ_5ccbdc67fb56dacb(m,0x64eca9));
case 0x64ecab:
// guest 0x64ecab size=5 ops=1 kind=native
op_MOV_d998dc7440ed4a86(m,0x64ecab,0x8c9c00u);
case 0x64ecb0:
// guest 0x64ecb0 size=2 ops=1 kind=branch
return branch(0x0,0x64ecc2,0x64ecb2,op_JMP_7ecfd8300118249e(m,0x64ecb0));
case 0x64ecb2:
// guest 0x64ecb2 size=4 ops=9 kind=native
op_CMP_267a8fc39579da83(m,0x64ecb2,0x6u,0x0u,0xffu,0x1u);
case 0x64ecb6:
// guest 0x64ecb6 size=5 ops=1 kind=native
op_MOV_d998dc7440ed4a86(m,0x64ecb6,0x8c9bf0u);
case 0x64ecbb:
// guest 0x64ecbb size=2 ops=1 kind=branch
return branch(0x0,0x64ecc2,0x64ecbd,op_JZ_e0d8aa90cf1c04fd(m,0x64ecbb));
case 0x64ecbd:
// guest 0x64ecbd size=5 ops=1 kind=native
op_MOV_d998dc7440ed4a86(m,0x64ecbd,0x8c9becu);
case 0x64ecc2:
// guest 0x64ecc2 size=4 ops=2 kind=native
op_LEA_2d8411013a7e72a3(m,0x64ecc2,0x14u);
case 0x64ecc6:
// guest 0x64ecc6 size=5 ops=3 kind=stop
return stop(0x64ecc6,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6614219,4]]],["CALL",null,[["ram",8147216,4]]]]
case 0x64eccb:
// guest 0x64eccb size=4 ops=3 kind=native
op_MOV_761ebe1786ca85de(m,0x64eccb,0x1au);
case 0x64eccf:
// guest 0x64eccf size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x64eccf,0x4u);
case 0x64ecd0:
// guest 0x64ecd0 size=6 ops=9 kind=native
op_AND_da88fdc030c904b5(m,0x64ecd0,0x0u,0x1fffu,0xffu,0x1u);
case 0x64ecd6:
// guest 0x64ecd6 size=3 ops=1 kind=native
op_MOVZX_f7c3611c779be2db(m,0x64ecd6);
case 0x64ecd9:
// guest 0x64ecd9 size=4 ops=3 kind=native
op_MOV_761ebe1786ca85de(m,0x64ecd9,0x14u);
case 0x64ecdd:
// guest 0x64ecdd size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x64ecdd,0x4u);
case 0x64ecde:
// guest 0x64ecde size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x64ecde,0x4u);
case 0x64ecdf:
// guest 0x64ecdf size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x64ecdf,0x4u);
case 0x64ece0:
// guest 0x64ece0 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x64ece0,0x8c9bc4u,0x4u);
case 0x64ece5:
// guest 0x64ece5 size=5 ops=3 kind=stop
return stop(0x64ece5,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6614250,4]]],["CALL",null,[["ram",7282800,4]]]]
case 0x64ecea:
// guest 0x64ecea size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x64ecea,0x14u,0x0u,0xffu,0x1u);
case 0x64eced:
// guest 0x64eced size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x64eced,0x0u,0x4u);
case 0x64ecee:
// guest 0x64ecee size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x64ecee,0x1cu,0x0u,0xffu,0x1u);
case 0x64ecf1:
// guest 0x64ecf1 size=1 ops=3 kind=ret
return ret(m,0x64ecf1,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
}
#include "repe_cmpsb.hpp"
#include "string_step.hpp"
#include "service.hpp"
#include "text_calls.hpp"
namespace whole {
void op_ADD_2d4fe9db3b8a8907(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_ADD_550b8d89abd783d6(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_ADD_6a2d52ef63e760ee(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_ADD_a4c7f3a352ceffef(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_ADD_dfd62e4b60490364(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_CMP_3bf748c3afe78711(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_CMP_73a76676768f162f(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
bool op_JLE_bf543d85f3332a59(Client& m,u32 pc);
bool op_JL_b9a283ed618e58f8(Client& m,u32 pc);
bool op_JNZ_5ccbdc67fb56dacb(Client& m,u32 pc);
bool op_JZ_e0d8aa90cf1c04fd(Client& m,u32 pc);
void op_LEA_2d8411013a7e72a3(Client& m,u32 pc,Word p0);
void op_LEA_527d6763605e57c2(Client& m,u32 pc,Word p0);
void op_LEA_d7305c7721e4857f(Client& m,u32 pc,Word p0);
void op_MOV_330605df17b1ef73(Client& m,u32 pc,Word p0);
void op_MOV_47a61381c6e2c7a2(Client& m,u32 pc,Word p0);
void op_MOV_48204b22241ef6ba(Client& m,u32 pc,Word p0);
void op_MOV_564004cbb8c33bd4(Client& m,u32 pc,Word p0);
void op_MOV_63b216522e4b44f9(Client& m,u32 pc,Word p0);
void op_MOV_86794c72352c632c(Client& m,u32 pc);
void op_MOV_9b10c90d8efc1464(Client& m,u32 pc);
void op_MOV_a4890e9ae773f0c7(Client& m,u32 pc);
void op_MOV_b1f1e5ec7c41e6d2(Client& m,u32 pc);
void op_MOV_b6b720d43fb66ec9(Client& m,u32 pc,Word p0);
void op_MOV_c2a7f527a5a3cda2(Client& m,u32 pc,Word p0);
void op_MOV_c3c61c2a4f4f3bce(Client& m,u32 pc,Word p0);
void op_MOV_d1c8161cfba4e4ff(Client& m,u32 pc,Word p0);
void op_MOV_e18d9355bf5c3d7b(Client& m,u32 pc);
void op_MOV_e1cb3f41e32d91f2(Client& m,u32 pc);
void op_MOV_e327c0b14d423e33(Client& m,u32 pc,Word p0);
void op_MOV_e82af6a75c2b6220(Client& m,u32 pc,Word p0);
void op_MOV_f23f56247146a8fe(Client& m,u32 pc,Word p0);
void op_MOV_f417114c8e63454e(Client& m,u32 pc,Word p0);
void op_POP_14fcfe732448b21f(Client& m,u32 pc,Word p0,Word p1);
void op_POP_506ef794d915a21b(Client& m,u32 pc,Word p0,Word p1);
void op_POP_8e4e1da3782a558c(Client& m,u32 pc,Word p0,Word p1);
void op_POP_9a4623f05a395531(Client& m,u32 pc,Word p0,Word p1);
void op_POP_c9591e7b2ab3b66e(Client& m,u32 pc,Word p0,Word p1);
void op_PUSH_24b1b73aeb72c5ef(Client& m,u32 pc,Word p0);
void op_PUSH_345beaee86fc67fc(Client& m,u32 pc,Word p0);
void op_PUSH_56e440483f5dfd79(Client& m,u32 pc,Word p0);
void op_PUSH_577c44190275928e(Client& m,u32 pc,Word p0);
void op_PUSH_8c8b9ac7ec8fb54c(Client& m,u32 pc,Word p0);
void op_PUSH_90fe3d9afa1051a6(Client& m,u32 pc,Word p0);
void op_PUSH_a7e08b55719694fe(Client& m,u32 pc,Word p0);
void op_PUSH_d0c2eb326264bb66(Client& m,u32 pc,Word p0,Word p1);
void op_SUB_fc7e9c8985379293(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_TEST_3fbfece0354c46d2(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_TEST_8879cb03e5f70394(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_TEST_c2261b5cf518534a(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_0614199b9892816d(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_a8cefc00da30e093(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_d9ea3496ba8ea4db(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_dc820edabcaca19a(Client& m,u32 pc,Word p0,Word p1,Word p2);
Transfer orphan_0068a9b0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x68a9b0:
// guest 0x68a9b0 size=6 ops=9 kind=native
op_SUB_fc7e9c8985379293(m,0x68a9b0,0x204u,0x0u,0xffu,0x1u);
case 0x68a9b6:
// guest 0x68a9b6 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x68a9b6,0xa14188u);
case 0x68a9bb:
// guest 0x68a9bb size=2 ops=9 kind=native
op_XOR_a8cefc00da30e093(m,0x68a9bb,0x0u,0xffu,0x1u);
case 0x68a9bd:
// guest 0x68a9bd size=7 ops=3 kind=native
op_MOV_63b216522e4b44f9(m,0x68a9bd,0x200u);
case 0x68a9c4:
// guest 0x68a9c4 size=2 ops=1 kind=native
op_MOV_e18d9355bf5c3d7b(m,0x68a9c4);
case 0x68a9c6:
// guest 0x68a9c6 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x68a9c6,0x4u);
case 0x68a9c7:
// guest 0x68a9c7 size=3 ops=3 kind=native
op_MOV_c3c61c2a4f4f3bce(m,0x68a9c7,0x4u);
case 0x68a9ca:
// guest 0x68a9ca size=3 ops=3 kind=native
op_MOV_e82af6a75c2b6220(m,0x68a9ca,0xcu);
case 0x68a9cd:
// guest 0x68a9cd size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x68a9cd,0x4u);
case 0x68a9ce:
// guest 0x68a9ce size=4 ops=2 kind=native
op_LEA_d7305c7721e4857f(m,0x68a9ce,0x8u);
case 0x68a9d2:
// guest 0x68a9d2 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x68a9d2,0x8cca58u,0x4u);
case 0x68a9d7:
// guest 0x68a9d7 size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x68a9d7,0x4u);
case 0x68a9d8:
// guest 0x68a9d8 size=6 ops=4 kind=stop
return stop(0x68a9d8,"CALL","import:MSVCR80.dll!sprintf"); // [["COPY",["unique",388864,4],[["ram",9061968,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6859230,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x68a9de:
// guest 0x68a9de size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x68a9de,0x10u);
case 0x68a9e2:
// guest 0x68a9e2 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x68a9e2,0x4u);
case 0x68a9e3:
// guest 0x68a9e3 size=5 ops=3 kind=stop
return stop(0x68a9e3,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6859240,4]]],["CALL",null,[["ram",7260864,4]]]]
case 0x68a9e8:
// guest 0x68a9e8 size=7 ops=3 kind=native
op_MOV_e327c0b14d423e33(m,0x68a9e8,0x214u);
case 0x68a9ef:
// guest 0x68a9ef size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x68a9ef,0x14u,0x0u,0xffu,0x1u);
case 0x68a9f2:
// guest 0x68a9f2 size=2 ops=9 kind=native
op_XOR_dc820edabcaca19a(m,0x68a9f2,0x0u,0xffu,0x1u);
case 0x68a9f4:
// guest 0x68a9f4 size=5 ops=3 kind=stop
return stop(0x68a9f4,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6859257,4]]],["CALL",null,[["ram",6900622,4]]]]
case 0x68a9f9:
// guest 0x68a9f9 size=6 ops=9 kind=native
op_ADD_2d4fe9db3b8a8907(m,0x68a9f9,0x204u,0x0u,0xffu,0x1u);
case 0x68a9ff:
// guest 0x68a9ff size=1 ops=3 kind=ret
return ret(m,0x68a9ff,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_0068d750([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x68d750:
// guest 0x68d750 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x68d750,0x4u);
case 0x68d751:
// guest 0x68d751 size=1 ops=3 kind=native
op_PUSH_24b1b73aeb72c5ef(m,0x68d751,0x4u);
case 0x68d752:
// guest 0x68d752 size=2 ops=1 kind=native
op_MOV_9b10c90d8efc1464(m,0x68d752);
case 0x68d754:
// guest 0x68d754 size=1 ops=3 kind=native
op_PUSH_24b1b73aeb72c5ef(m,0x68d754,0x4u);
case 0x68d755:
// guest 0x68d755 size=5 ops=3 kind=stop
return stop(0x68d755,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6870874,4]]],["CALL",null,[["ram",7204128,4]]]]
case 0x68d75a:
// guest 0x68d75a size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x68d75a,0x4u,0x0u,0xffu,0x1u);
case 0x68d75d:
// guest 0x68d75d size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x68d75d,0x0u,0xffu,0x1u);
case 0x68d75f:
// guest 0x68d75f size=2 ops=1 kind=branch
return branch(0x0,0x68d778,0x68d761,op_JZ_e0d8aa90cf1c04fd(m,0x68d75f));
case 0x68d761:
// guest 0x68d761 size=2 ops=3 kind=branch
return branch(0x0,0x68d773,0x68d763,op_JLE_bf543d85f3332a59(m,0x68d761));
case 0x68d763:
// guest 0x68d763 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x68d763,0x8ccd30u,0x4u);
case 0x68d768:
// guest 0x68d768 size=5 ops=3 kind=stop
return stop(0x68d768,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6870893,4]]],["CALL",null,[["ram",7260864,4]]]]
case 0x68d76d:
// guest 0x68d76d size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x68d76d,0x4u,0x0u,0xffu,0x1u);
case 0x68d770:
// guest 0x68d770 size=1 ops=4 kind=native
op_POP_8e4e1da3782a558c(m,0x68d770,0x0u,0x4u);
case 0x68d771:
// guest 0x68d771 size=1 ops=4 kind=native
op_POP_14fcfe732448b21f(m,0x68d771,0x0u,0x4u);
case 0x68d772:
// guest 0x68d772 size=1 ops=3 kind=ret
return ret(m,0x68d772,1,0);
case 0x68d773:
// guest 0x68d773 size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x68d773,0x0u,0xffu,0x1u);
case 0x68d775:
// guest 0x68d775 size=1 ops=4 kind=native
op_POP_8e4e1da3782a558c(m,0x68d775,0x0u,0x4u);
case 0x68d776:
// guest 0x68d776 size=1 ops=4 kind=native
op_POP_14fcfe732448b21f(m,0x68d776,0x0u,0x4u);
case 0x68d777:
// guest 0x68d777 size=1 ops=3 kind=ret
return ret(m,0x68d777,1,0);
case 0x68d778:
// guest 0x68d778 size=1 ops=3 kind=native
op_PUSH_56e440483f5dfd79(m,0x68d778,0x4u);
case 0x68d779:
// guest 0x68d779 size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x68d779,0x4u);
case 0x68d77a:
// guest 0x68d77a size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x68d77a,0x8c7fc0u,0x4u);
case 0x68d77f:
// guest 0x68d77f size=5 ops=3 kind=stop
return stop(0x68d77f,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6870916,4]]],["CALL",null,[["ram",7260864,4]]]]
case 0x68d784:
// guest 0x68d784 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x68d784,0x8aa2d0u,0x4u);
case 0x68d789:
// guest 0x68d789 size=4 ops=3 kind=native
op_MOV_d1c8161cfba4e4ff(m,0x68d789,0x14u);
case 0x68d78d:
// guest 0x68d78d size=5 ops=3 kind=stop
return stop(0x68d78d,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6870930,4]]],["CALL",null,[["ram",7260864,4]]]]
case 0x68d792:
// guest 0x68d792 size=3 ops=3 kind=native
op_MOV_47a61381c6e2c7a2(m,0x68d792,0x8u);
case 0x68d795:
// guest 0x68d795 size=2 ops=1 kind=native
op_MOV_86794c72352c632c(m,0x68d795);
case 0x68d797:
// guest 0x68d797 size=2 ops=2 kind=native
op_MOV_a4890e9ae773f0c7(m,0x68d797);
case 0x68d799:
// guest 0x68d799 size=3 ops=3 kind=native
op_MOV_330605df17b1ef73(m,0x68d799,0x4u);
case 0x68d79c:
// guest 0x68d79c size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x68d79c,0x8u,0x0u,0xffu,0x1u);
case 0x68d79f:
// guest 0x68d79f size=2 ops=9 kind=native
op_XOR_d9ea3496ba8ea4db(m,0x68d79f,0x0u,0xffu,0x1u);
case 0x68d7a1:
// guest 0x68d7a1 size=2 ops=4 kind=stop
return stop(0x68d7a1,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",8,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6870947,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x68d7a3:
// guest 0x68d7a3 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x68d7a3,0x0u,0xffu,0x1u);
case 0x68d7a5:
// guest 0x68d7a5 size=2 ops=3 kind=branch
return branch(0x0,0x68d805,0x68d7a7,op_JLE_bf543d85f3332a59(m,0x68d7a5));
case 0x68d7a7:
// guest 0x68d7a7 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x68d7a7,0x4u);
case 0x68d7a8:
// guest 0x68d7a8 size=5 ops=12 kind=native
op_CMP_73a76676768f162f(m,0x68d7a8,0x10u,0x0u,0xffu,0x1u);
case 0x68d7ad:
// guest 0x68d7ad size=2 ops=1 kind=branch
return branch(0x0,0x68d804,0x68d7af,op_JZ_e0d8aa90cf1c04fd(m,0x68d7ad));
case 0x68d7af:
// guest 0x68d7af size=2 ops=9 kind=native
op_TEST_3fbfece0354c46d2(m,0x68d7af,0x0u,0xffu,0x1u);
case 0x68d7b1:
// guest 0x68d7b1 size=2 ops=3 kind=branch
return branch(0x0,0x68d7c1,0x68d7b3,op_JLE_bf543d85f3332a59(m,0x68d7b1));
case 0x68d7b3:
// guest 0x68d7b3 size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x68d7b3,0x10u);
case 0x68d7b7:
// guest 0x68d7b7 size=1 ops=3 kind=native
op_PUSH_56e440483f5dfd79(m,0x68d7b7,0x4u);
case 0x68d7b8:
// guest 0x68d7b8 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x68d7b8,0x4u);
case 0x68d7b9:
// guest 0x68d7b9 size=5 ops=3 kind=stop
return stop(0x68d7b9,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6870974,4]]],["CALL",null,[["ram",7259200,4]]]]
case 0x68d7be:
// guest 0x68d7be size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x68d7be,0x8u,0x0u,0xffu,0x1u);
case 0x68d7c1:
// guest 0x68d7c1 size=3 ops=3 kind=native
op_MOV_47a61381c6e2c7a2(m,0x68d7c1,0x8u);
case 0x68d7c4:
// guest 0x68d7c4 size=2 ops=2 kind=native
op_MOV_b1f1e5ec7c41e6d2(m,0x68d7c4);
case 0x68d7c6:
// guest 0x68d7c6 size=3 ops=3 kind=native
op_MOV_48204b22241ef6ba(m,0x68d7c6,0x8u);
case 0x68d7c9:
// guest 0x68d7c9 size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x68d7c9,0x4u);
case 0x68d7ca:
// guest 0x68d7ca size=2 ops=4 kind=stop
return stop(0x68d7ca,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",0,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6870988,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x68d7cc:
// guest 0x68d7cc size=2 ops=1 kind=native
op_MOV_e1cb3f41e32d91f2(m,0x68d7cc);
case 0x68d7ce:
// guest 0x68d7ce size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x68d7ce,0x4u);
case 0x68d7cf:
// guest 0x68d7cf size=5 ops=3 kind=stop
return stop(0x68d7cf,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6870996,4]]],["CALL",null,[["ram",7200176,4]]]]
case 0x68d7d4:
// guest 0x68d7d4 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x68d7d4,0x4u);
case 0x68d7d5:
// guest 0x68d7d5 size=4 ops=2 kind=native
op_LEA_2d8411013a7e72a3(m,0x68d7d5,0x18u);
case 0x68d7d9:
// guest 0x68d7d9 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x68d7d9,0x4u);
case 0x68d7da:
// guest 0x68d7da size=5 ops=3 kind=stop
return stop(0x68d7da,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6871007,4]]],["CALL",null,[["ram",7259328,4]]]]
case 0x68d7df:
// guest 0x68d7df size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x68d7df,0xcu,0x0u,0xffu,0x1u);
case 0x68d7e2:
// guest 0x68d7e2 size=3 ops=16 kind=native
op_ADD_6a2d52ef63e760ee(m,0x68d7e2,0xffffffffu,0x0u,0xffu,0x1u);
case 0x68d7e5:
// guest 0x68d7e5 size=2 ops=2 kind=branch
return branch(0x0,0x68d7f3,0x68d7e7,op_JNZ_5ccbdc67fb56dacb(m,0x68d7e5));
case 0x68d7e7:
// guest 0x68d7e7 size=3 ops=3 kind=native
op_MOV_f23f56247146a8fe(m,0x68d7e7,0x4u);
case 0x68d7ea:
// guest 0x68d7ea size=3 ops=3 kind=native
op_MOV_48204b22241ef6ba(m,0x68d7ea,0x18u);
case 0x68d7ed:
// guest 0x68d7ed size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x68d7ed,0x4u);
case 0x68d7ee:
// guest 0x68d7ee size=2 ops=4 kind=stop
return stop(0x68d7ee,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",0,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6871024,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x68d7f0:
// guest 0x68d7f0 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x68d7f0,0x4u,0x0u,0xffu,0x1u);
case 0x68d7f3:
// guest 0x68d7f3 size=3 ops=3 kind=native
op_MOV_47a61381c6e2c7a2(m,0x68d7f3,0x8u);
case 0x68d7f6:
// guest 0x68d7f6 size=2 ops=2 kind=native
op_MOV_b1f1e5ec7c41e6d2(m,0x68d7f6);
case 0x68d7f8:
// guest 0x68d7f8 size=3 ops=3 kind=native
op_MOV_48204b22241ef6ba(m,0x68d7f8,0x4u);
case 0x68d7fb:
// guest 0x68d7fb size=3 ops=9 kind=native
op_ADD_dfd62e4b60490364(m,0x68d7fb,0x1u,0x0u,0xffu);
case 0x68d7fe:
// guest 0x68d7fe size=2 ops=4 kind=stop
return stop(0x68d7fe,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",0,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6871040,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x68d800:
// guest 0x68d800 size=2 ops=10 kind=native
op_CMP_3bf748c3afe78711(m,0x68d800,0x0u,0xffu,0x1u);
case 0x68d802:
// guest 0x68d802 size=2 ops=2 kind=branch
return branch(0x0,0x68d7a8,0x68d804,op_JL_b9a283ed618e58f8(m,0x68d802));
case 0x68d804:
// guest 0x68d804 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x68d804,0x0u,0x4u);
case 0x68d805:
// guest 0x68d805 size=2 ops=9 kind=native
op_TEST_8879cb03e5f70394(m,0x68d805,0x0u,0xffu,0x1u);
case 0x68d807:
// guest 0x68d807 size=2 ops=1 kind=branch
return branch(0x0,0x68d81b,0x68d809,op_JZ_e0d8aa90cf1c04fd(m,0x68d807));
case 0x68d809:
// guest 0x68d809 size=4 ops=16 kind=native
op_ADD_a4c7f3a352ceffef(m,0x68d809,0xffffffffu,0x0u,0xffu,0x1u);
case 0x68d80d:
// guest 0x68d80d size=2 ops=2 kind=branch
return branch(0x0,0x68d81b,0x68d80f,op_JNZ_5ccbdc67fb56dacb(m,0x68d80d));
case 0x68d80f:
// guest 0x68d80f size=3 ops=3 kind=native
op_MOV_564004cbb8c33bd4(m,0x68d80f,0x4u);
case 0x68d812:
// guest 0x68d812 size=3 ops=3 kind=native
op_MOV_b6b720d43fb66ec9(m,0x68d812,0x18u);
case 0x68d815:
// guest 0x68d815 size=1 ops=3 kind=native
op_PUSH_56e440483f5dfd79(m,0x68d815,0x4u);
case 0x68d816:
// guest 0x68d816 size=2 ops=4 kind=stop
return stop(0x68d816,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",8,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6871064,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x68d818:
// guest 0x68d818 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x68d818,0x4u,0x0u,0xffu,0x1u);
case 0x68d81b:
// guest 0x68d81b size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x68d81b,0x8aa2c8u,0x4u);
case 0x68d820:
// guest 0x68d820 size=5 ops=3 kind=stop
return stop(0x68d820,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6871077,4]]],["CALL",null,[["ram",7260864,4]]]]
case 0x68d825:
// guest 0x68d825 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x68d825,0x4u);
case 0x68d826:
// guest 0x68d826 size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x68d826,0x14u);
case 0x68d82a:
// guest 0x68d82a size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x68d82a,0x4u);
case 0x68d82b:
// guest 0x68d82b size=5 ops=3 kind=stop
return stop(0x68d82b,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6871088,4]]],["CALL",null,[["ram",7259328,4]]]]
case 0x68d830:
// guest 0x68d830 size=1 ops=3 kind=native
op_PUSH_24b1b73aeb72c5ef(m,0x68d830,0x4u);
case 0x68d831:
// guest 0x68d831 size=5 ops=3 kind=stop
return stop(0x68d831,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6871094,4]]],["CALL",null,[["ram",7204288,4]]]]
case 0x68d836:
// guest 0x68d836 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x68d836,0x1cu);
case 0x68d83a:
// guest 0x68d83a size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x68d83a,0x10u,0x0u,0xffu,0x1u);
case 0x68d83d:
// guest 0x68d83d size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x68d83d,0x0u,0x4u);
case 0x68d83e:
// guest 0x68d83e size=1 ops=4 kind=native
op_POP_c9591e7b2ab3b66e(m,0x68d83e,0x0u,0x4u);
case 0x68d83f:
// guest 0x68d83f size=1 ops=4 kind=native
op_POP_8e4e1da3782a558c(m,0x68d83f,0x0u,0x4u);
case 0x68d840:
// guest 0x68d840 size=1 ops=4 kind=native
op_POP_14fcfe732448b21f(m,0x68d840,0x0u,0x4u);
case 0x68d841:
// guest 0x68d841 size=1 ops=3 kind=ret
return ret(m,0x68d841,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
}
#include "repe_cmpsb.hpp"
#include "string_step.hpp"
#include "service.hpp"
#include "text_calls.hpp"
namespace whole {
void op_ADD_00c48db8c652a709(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_ADD_0922b7e465ff656a(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_ADD_550b8d89abd783d6(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_ADD_8b05f39a053b78e4(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_ADD_94e7023b1925d6ff(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_ADD_ae2e08a2becb0d32(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_ADD_c2d7cc991ed1a436(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_ADD_cdcded730c15ec21(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_ADD_ce42f2b1e0dc533f(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_ADD_d535aaab4058a136(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_CMP_1cb947f9901975c1(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_CMP_4c064ebb3d766765(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_CMP_66b92747f67fb60a(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_CMP_6f473d30130db31d(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_CMP_78b88784b1be7364(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_CMP_a21b1e1bfe68b9a4(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_CMP_ae9f418a3a1fe9bb(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_CMP_b89de3ef8c76d8a2(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_CMP_bea26669a9e3832e(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_CMP_cb10839e32772f17(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_CMP_fb36a5c327ba6d1d(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
bool op_JA_188fd9b28d02ef9b(Client& m,u32 pc);
bool op_JA_a99a7ce0a4a8e40b(Client& m,u32 pc);
bool op_JC_5e6cc0838a93c575(Client& m,u32 pc);
bool op_JGE_e0d6a4655f661439(Client& m,u32 pc);
bool op_JG_bfb2e51c820b5700(Client& m,u32 pc);
bool op_JLE_07be9b48cb492530(Client& m,u32 pc);
bool op_JLE_bf543d85f3332a59(Client& m,u32 pc);
bool op_JL_0882baa9e0dbd27f(Client& m,u32 pc);
bool op_JL_b9a283ed618e58f8(Client& m,u32 pc);
bool op_JMP_7ecfd8300118249e(Client& m,u32 pc);
bool op_JNC_836c51cec873a899(Client& m,u32 pc);
bool op_JNZ_2df0f7a9aa93404c(Client& m,u32 pc);
bool op_JNZ_5ccbdc67fb56dacb(Client& m,u32 pc);
bool op_JZ_e0d8aa90cf1c04fd(Client& m,u32 pc);
void op_LEA_8dd653901cb30607(Client& m,u32 pc,Word p0);
void op_LEA_c20788113fe6c272(Client& m,u32 pc,Word p0);
void op_MOVZX_0162fbc453a09c56(Client& m,u32 pc);
void op_MOVZX_57a6c2477223f2aa(Client& m,u32 pc);
void op_MOVZX_64c4e5ef37dbc837(Client& m,u32 pc);
void op_MOVZX_672f73f23129013a(Client& m,u32 pc,Word p0);
void op_MOVZX_6e328bf50fbe19c8(Client& m,u32 pc,Word p0);
void op_MOVZX_788c184068edbec0(Client& m,u32 pc);
void op_MOV_09b272dfea1edf70(Client& m,u32 pc);
void op_MOV_2df85366f2406796(Client& m,u32 pc);
void op_MOV_3568e6868c833cbd(Client& m,u32 pc,Word p0);
void op_MOV_3adca3e79f96a7a9(Client& m,u32 pc,Word p0);
void op_MOV_3f6cc9b39350daeb(Client& m,u32 pc);
void op_MOV_3fe2a396a45b4941(Client& m,u32 pc,Word p0);
void op_MOV_40b71dfd3ff84077(Client& m,u32 pc,Word p0,Word p1);
void op_MOV_46a8cf8eab3aa2eb(Client& m,u32 pc,Word p0);
void op_MOV_4b8af268fe786715(Client& m,u32 pc,Word p0);
void op_MOV_5877597efa12832e(Client& m,u32 pc,Word p0);
void op_MOV_6df5afa914765b17(Client& m,u32 pc,Word p0);
void op_MOV_761ebe1786ca85de(Client& m,u32 pc,Word p0);
void op_MOV_774a974e829abb8f(Client& m,u32 pc,Word p0);
void op_MOV_77879e16a28a9fb4(Client& m,u32 pc,Word p0);
void op_MOV_a47e4656c51ba617(Client& m,u32 pc,Word p0);
void op_MOV_b7bd14c75f7c388e(Client& m,u32 pc,Word p0);
void op_MOV_b87d0a0348ea1f83(Client& m,u32 pc,Word p0);
void op_MOV_c06c291ceeb25a29(Client& m,u32 pc);
void op_MOV_c8dce02a1d1e5f00(Client& m,u32 pc,Word p0);
void op_MOV_d05d73c9edb05ec8(Client& m,u32 pc);
void op_MOV_d1c8161cfba4e4ff(Client& m,u32 pc,Word p0);
void op_MOV_d54a056f93ba8540(Client& m,u32 pc,Word p0);
void op_MOV_da480d475e6ba46a(Client& m,u32 pc);
void op_MOV_de78c7c66f41250d(Client& m,u32 pc,Word p0);
void op_MOV_f417114c8e63454e(Client& m,u32 pc,Word p0);
void op_MOV_fbaed2185efd0ecf(Client& m,u32 pc,Word p0,Word p1);
void op_MOV_fc4adcc45953c92a(Client& m,u32 pc);
void op_OR_0c465007dbb81ff0(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_OR_f2e0165c7ad276b7(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_POP_14fcfe732448b21f(Client& m,u32 pc,Word p0,Word p1);
void op_POP_506ef794d915a21b(Client& m,u32 pc,Word p0,Word p1);
void op_POP_8e4e1da3782a558c(Client& m,u32 pc,Word p0,Word p1);
void op_POP_9a4623f05a395531(Client& m,u32 pc,Word p0,Word p1);
void op_POP_c9591e7b2ab3b66e(Client& m,u32 pc,Word p0,Word p1);
void op_PUSH_24b1b73aeb72c5ef(Client& m,u32 pc,Word p0);
void op_PUSH_28a7df0b9706372b(Client& m,u32 pc,Word p0,Word p1);
void op_PUSH_345beaee86fc67fc(Client& m,u32 pc,Word p0);
void op_PUSH_56e440483f5dfd79(Client& m,u32 pc,Word p0);
void op_PUSH_577c44190275928e(Client& m,u32 pc,Word p0);
void op_PUSH_8c8b9ac7ec8fb54c(Client& m,u32 pc,Word p0);
void op_PUSH_90fe3d9afa1051a6(Client& m,u32 pc,Word p0);
void op_PUSH_a7e08b55719694fe(Client& m,u32 pc,Word p0);
void op_PUSH_d0c2eb326264bb66(Client& m,u32 pc,Word p0,Word p1);
void op_SETGE_7b59bc486311b23c(Client& m,u32 pc);
void op_SETG_563f272785713b35(Client& m,u32 pc);
void op_SETG_7d7e9dbb07c138a5(Client& m,u32 pc);
void op_SETG_9997a27a8d6a58d9(Client& m,u32 pc);
void op_SETLE_341198347c4d1e83(Client& m,u32 pc);
void op_SETLE_c6a4e0edbcfb7f77(Client& m,u32 pc);
void op_SETL_8ca12e65fd8e3e00(Client& m,u32 pc);
void op_SETNZ_5bfdffcb05968f89(Client& m,u32 pc);
void op_SETZ_5f5fef40aad71bb8(Client& m,u32 pc);
void op_SUB_2188b87ca02fdbf3(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_SUB_2561b2954ae85d00(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_SUB_2f3af65d39c81a96(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_SUB_4848e3d32685c71b(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_SUB_8d98e1feb47b3e6c(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_SUB_ab515fcf82dda90f(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_SUB_b9910f7894f34810(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_TEST_3fbfece0354c46d2(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_TEST_7e381868816bff60(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_TEST_80a15fc152d2072c(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_TEST_c2261b5cf518534a(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_0614199b9892816d(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_39df21abadd93fd7(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_988346022badd88f(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_bad1329b5002a278(Client& m,u32 pc,Word p0,Word p1,Word p2);
Transfer orphan_006e0680([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x6e0680:
// guest 0x6e0680 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x6e0680,0x4u);
case 0x6e0681:
// guest 0x6e0681 size=1 ops=3 kind=native
op_PUSH_24b1b73aeb72c5ef(m,0x6e0681,0x4u);
case 0x6e0682:
// guest 0x6e0682 size=4 ops=3 kind=native
op_MOV_a47e4656c51ba617(m,0x6e0682,0xcu);
case 0x6e0686:
// guest 0x6e0686 size=3 ops=3 kind=native
op_MOV_5877597efa12832e(m,0x6e0686,0x4u);
case 0x6e0689:
// guest 0x6e0689 size=5 ops=9 kind=native
op_CMP_fb36a5c327ba6d1d(m,0x6e0689,0xa16588u,0x0u,0xffu,0x1u);
case 0x6e068e:
// guest 0x6e068e size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x6e068e,0x4u);
case 0x6e068f:
// guest 0x6e068f size=2 ops=1 kind=branch
return branch(0x0,0x6e06a3,0x6e0691,op_JZ_e0d8aa90cf1c04fd(m,0x6e068f));
case 0x6e0691:
// guest 0x6e0691 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x6e0691,0xa16588u,0x4u);
case 0x6e0696:
// guest 0x6e0696 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x6e0696,0x4u);
case 0x6e0697:
// guest 0x6e0697 size=5 ops=3 kind=stop
return stop(0x6e0697,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",7210652,4]]],["CALL",null,[["ram",7165552,4]]]]
case 0x6e069c:
// guest 0x6e069c size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x6e069c,0x8u,0x0u,0xffu,0x1u);
case 0x6e069f:
// guest 0x6e069f size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x6e069f,0x0u,0xffu,0x1u);
case 0x6e06a1:
// guest 0x6e06a1 size=2 ops=1 kind=branch
return branch(0x0,0x6e06c3,0x6e06a3,op_JZ_e0d8aa90cf1c04fd(m,0x6e06a1));
case 0x6e06a3:
// guest 0x6e06a3 size=4 ops=3 kind=native
op_MOV_b7bd14c75f7c388e(m,0x6e06a3,0x14u);
case 0x6e06a7:
// guest 0x6e06a7 size=3 ops=3 kind=native
op_MOV_d54a056f93ba8540(m,0x6e06a7,0x4u);
case 0x6e06aa:
// guest 0x6e06aa size=5 ops=9 kind=native
op_CMP_fb36a5c327ba6d1d(m,0x6e06aa,0xa16588u,0x0u,0xffu,0x1u);
case 0x6e06af:
// guest 0x6e06af size=2 ops=1 kind=branch
return branch(0x0,0x6e06d3,0x6e06b1,op_JZ_e0d8aa90cf1c04fd(m,0x6e06af));
case 0x6e06b1:
// guest 0x6e06b1 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x6e06b1,0xa16588u,0x4u);
case 0x6e06b6:
// guest 0x6e06b6 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x6e06b6,0x4u);
case 0x6e06b7:
// guest 0x6e06b7 size=5 ops=3 kind=stop
return stop(0x6e06b7,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",7210684,4]]],["CALL",null,[["ram",7165552,4]]]]
case 0x6e06bc:
// guest 0x6e06bc size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x6e06bc,0x8u,0x0u,0xffu,0x1u);
case 0x6e06bf:
// guest 0x6e06bf size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x6e06bf,0x0u,0xffu,0x1u);
case 0x6e06c1:
// guest 0x6e06c1 size=2 ops=2 kind=branch
return branch(0x0,0x6e06d3,0x6e06c3,op_JNZ_5ccbdc67fb56dacb(m,0x6e06c1));
case 0x6e06c3:
// guest 0x6e06c3 size=7 ops=9 kind=native
op_ADD_94e7023b1925d6ff(m,0x6e06c3,0xa16480u,0x1u,0x0u,0xffu);
case 0x6e06ca:
// guest 0x6e06ca size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x6e06ca,0x0u,0x4u);
case 0x6e06cb:
// guest 0x6e06cb size=5 ops=1 kind=native
op_MOV_46a8cf8eab3aa2eb(m,0x6e06cb,0xa16480u);
case 0x6e06d0:
// guest 0x6e06d0 size=1 ops=4 kind=native
op_POP_8e4e1da3782a558c(m,0x6e06d0,0x0u,0x4u);
case 0x6e06d1:
// guest 0x6e06d1 size=1 ops=4 kind=native
op_POP_14fcfe732448b21f(m,0x6e06d1,0x0u,0x4u);
case 0x6e06d2:
// guest 0x6e06d2 size=1 ops=3 kind=ret
return ret(m,0x6e06d2,1,0);
case 0x6e06d3:
// guest 0x6e06d3 size=1 ops=3 kind=native
op_PUSH_56e440483f5dfd79(m,0x6e06d3,0x4u);
case 0x6e06d4:
// guest 0x6e06d4 size=3 ops=3 kind=native
op_MOV_de78c7c66f41250d(m,0x6e06d4,0x8u);
case 0x6e06d7:
// guest 0x6e06d7 size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x6e06d7,0x4u);
case 0x6e06d8:
// guest 0x6e06d8 size=3 ops=3 kind=native
op_MOV_77879e16a28a9fb4(m,0x6e06d8,0x8u);
case 0x6e06db:
// guest 0x6e06db size=2 ops=9 kind=native
op_XOR_bad1329b5002a278(m,0x6e06db,0x0u,0xffu,0x1u);
case 0x6e06dd:
// guest 0x6e06dd size=2 ops=9 kind=native
op_TEST_3fbfece0354c46d2(m,0x6e06dd,0x0u,0xffu,0x1u);
case 0x6e06df:
// guest 0x6e06df size=2 ops=3 kind=branch
return branch(0x0,0x6e071f,0x6e06e1,op_JLE_bf543d85f3332a59(m,0x6e06df));
case 0x6e06e1:
// guest 0x6e06e1 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x6e06e1,0x1cu);
case 0x6e06e5:
// guest 0x6e06e5 size=3 ops=9 kind=native
op_ADD_d535aaab4058a136(m,0x6e06e5,0xcu,0x0u,0xffu,0x1u);
case 0x6e06e8:
// guest 0x6e06e8 size=4 ops=13 kind=native
op_SUB_2561b2954ae85d00(m,0x6e06e8,0x18u,0x0u,0xffu,0x1u);
case 0x6e06ec:
// guest 0x6e06ec size=4 ops=3 kind=native
op_MOV_d1c8161cfba4e4ff(m,0x6e06ec,0x10u);
case 0x6e06f0:
// guest 0x6e06f0 size=2 ops=1 kind=branch
return branch(0x0,0x6e06f6,0x6e06f2,op_JMP_7ecfd8300118249e(m,0x6e06f0));
case 0x6e06f2:
// guest 0x6e06f2 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x6e06f2,0x10u);
case 0x6e06f6:
// guest 0x6e06f6 size=2 ops=10 kind=native
op_CMP_6f473d30130db31d(m,0x6e06f6,0x0u,0xffu,0x1u);
case 0x6e06f8:
// guest 0x6e06f8 size=2 ops=2 kind=branch
return branch(0x0,0x6e0733,0x6e06fa,op_JGE_e0d6a4655f661439(m,0x6e06f8));
case 0x6e06fa:
// guest 0x6e06fa size=3 ops=4 kind=native
op_MOV_4b8af268fe786715(m,0x6e06fa,0x1u);
case 0x6e06fd:
// guest 0x6e06fd size=2 ops=2 kind=native
op_MOV_d05d73c9edb05ec8(m,0x6e06fd);
case 0x6e06ff:
// guest 0x6e06ff size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x6e06ff,0x2u,0x4u);
case 0x6e0701:
// guest 0x6e0701 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x6e0701,0x4u);
case 0x6e0702:
// guest 0x6e0702 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x6e0702,0x4u);
case 0x6e0703:
// guest 0x6e0703 size=5 ops=3 kind=stop
return stop(0x6e0703,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",7210760,4]]],["CALL",null,[["ram",7206304,4]]]]
case 0x6e0708:
// guest 0x6e0708 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x6e0708,0xcu,0x0u,0xffu,0x1u);
case 0x6e070b:
// guest 0x6e070b size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x6e070b,0x0u,0xffu,0x1u);
case 0x6e070d:
// guest 0x6e070d size=6 ops=2 kind=branch
return branch(0x0,0x6e07d9,0x6e0713,op_JL_0882baa9e0dbd27f(m,0x6e070d));
case 0x6e0713:
// guest 0x6e0713 size=2 ops=1 kind=branch
return branch(0x0,0x6e0733,0x6e0715,op_JZ_e0d8aa90cf1c04fd(m,0x6e0713));
case 0x6e0715:
// guest 0x6e0715 size=3 ops=9 kind=native
op_ADD_ce42f2b1e0dc533f(m,0x6e0715,0x1u,0x0u,0xffu);
case 0x6e0718:
// guest 0x6e0718 size=3 ops=9 kind=native
op_ADD_d535aaab4058a136(m,0x6e0718,0x4u,0x0u,0xffu,0x1u);
case 0x6e071b:
// guest 0x6e071b size=2 ops=10 kind=native
op_CMP_bea26669a9e3832e(m,0x6e071b,0x0u,0xffu,0x1u);
case 0x6e071d:
// guest 0x6e071d size=2 ops=2 kind=branch
return branch(0x0,0x6e06f2,0x6e071f,op_JL_b9a283ed618e58f8(m,0x6e071d));
case 0x6e071f:
// guest 0x6e071f size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x6e071f,0x20u);
case 0x6e0723:
// guest 0x6e0723 size=3 ops=10 kind=native
op_CMP_78b88784b1be7364(m,0x6e0723,0x5u,0x0u,0xffu,0x1u);
case 0x6e0726:
// guest 0x6e0726 size=6 ops=3 kind=branch
return branch(0x0,0x6e07d9,0x6e072c,op_JA_188fd9b28d02ef9b(m,0x6e0726));
case 0x6e072c:
// guest 0x6e072c size=7 ops=4 kind=stop
return stop(0x6e072c,"JMP","indirect-or-local-branch"); // [["INT_MULT",["unique",27904,4],[["register",0,4],["const",4,4]]],["INT_ADD",["unique",28416,4],[["const",7210980,4],["unique",27904,4]]],["LOAD",["unique",94720,4],[["space","ram",0],["unique",28416,4]]],["BRANCHIND",null,[["unique",94720,4]]]]
case 0x6e0733:
// guest 0x6e0733 size=2 ops=10 kind=native
op_CMP_bea26669a9e3832e(m,0x6e0733,0x0u,0xffu,0x1u);
case 0x6e0735:
// guest 0x6e0735 size=2 ops=2 kind=branch
return branch(0x0,0x6e071f,0x6e0737,op_JGE_e0d6a4655f661439(m,0x6e0735));
case 0x6e0737:
// guest 0x6e0737 size=2 ops=10 kind=native
op_CMP_6f473d30130db31d(m,0x6e0737,0x0u,0xffu,0x1u);
case 0x6e0739:
// guest 0x6e0739 size=2 ops=2 kind=branch
return branch(0x0,0x6e071f,0x6e073b,op_JGE_e0d6a4655f661439(m,0x6e0739));
case 0x6e073b:
// guest 0x6e073b size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x6e073b,0x20u);
case 0x6e073f:
// guest 0x6e073f size=3 ops=10 kind=native
op_CMP_78b88784b1be7364(m,0x6e073f,0x2u,0x0u,0xffu,0x1u);
case 0x6e0742:
// guest 0x6e0742 size=2 ops=2 kind=branch
return branch(0x0,0x6e0756,0x6e0744,op_JNZ_5ccbdc67fb56dacb(m,0x6e0742));
case 0x6e0744:
// guest 0x6e0744 size=7 ops=9 kind=native
op_ADD_94e7023b1925d6ff(m,0x6e0744,0xa191d8u,0x1u,0x0u,0xffu);
case 0x6e074b:
// guest 0x6e074b size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x6e074b,0x0u,0x4u);
case 0x6e074c:
// guest 0x6e074c size=1 ops=4 kind=native
op_POP_c9591e7b2ab3b66e(m,0x6e074c,0x0u,0x4u);
case 0x6e074d:
// guest 0x6e074d size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x6e074d,0x0u,0x4u);
case 0x6e074e:
// guest 0x6e074e size=5 ops=1 kind=native
op_MOV_46a8cf8eab3aa2eb(m,0x6e074e,0xa191d8u);
case 0x6e0753:
// guest 0x6e0753 size=1 ops=4 kind=native
op_POP_8e4e1da3782a558c(m,0x6e0753,0x0u,0x4u);
case 0x6e0754:
// guest 0x6e0754 size=1 ops=4 kind=native
op_POP_14fcfe732448b21f(m,0x6e0754,0x0u,0x4u);
case 0x6e0755:
// guest 0x6e0755 size=1 ops=3 kind=ret
return ret(m,0x6e0755,1,0);
case 0x6e0756:
// guest 0x6e0756 size=3 ops=10 kind=native
op_CMP_78b88784b1be7364(m,0x6e0756,0x3u,0x0u,0xffu,0x1u);
case 0x6e0759:
// guest 0x6e0759 size=2 ops=2 kind=branch
return branch(0x0,0x6e076d,0x6e075b,op_JNZ_5ccbdc67fb56dacb(m,0x6e0759));
case 0x6e075b:
// guest 0x6e075b size=7 ops=9 kind=native
op_ADD_94e7023b1925d6ff(m,0x6e075b,0xa191e4u,0x1u,0x0u,0xffu);
case 0x6e0762:
// guest 0x6e0762 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x6e0762,0x0u,0x4u);
case 0x6e0763:
// guest 0x6e0763 size=1 ops=4 kind=native
op_POP_c9591e7b2ab3b66e(m,0x6e0763,0x0u,0x4u);
case 0x6e0764:
// guest 0x6e0764 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x6e0764,0x0u,0x4u);
case 0x6e0765:
// guest 0x6e0765 size=5 ops=1 kind=native
op_MOV_46a8cf8eab3aa2eb(m,0x6e0765,0xa191e4u);
case 0x6e076a:
// guest 0x6e076a size=1 ops=4 kind=native
op_POP_8e4e1da3782a558c(m,0x6e076a,0x0u,0x4u);
case 0x6e076b:
// guest 0x6e076b size=1 ops=4 kind=native
op_POP_14fcfe732448b21f(m,0x6e076b,0x0u,0x4u);
case 0x6e076c:
// guest 0x6e076c size=1 ops=3 kind=ret
return ret(m,0x6e076c,1,0);
case 0x6e076d:
// guest 0x6e076d size=4 ops=3 kind=native
op_MOV_3adca3e79f96a7a9(m,0x6e076d,0x1cu);
case 0x6e0771:
// guest 0x6e0771 size=4 ops=3 kind=native
op_MOV_761ebe1786ca85de(m,0x6e0771,0x18u);
case 0x6e0775:
// guest 0x6e0775 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x6e0775,0x4u);
case 0x6e0776:
// guest 0x6e0776 size=4 ops=5 kind=native
op_MOV_fbaed2185efd0ecf(m,0x6e0776,0xcu,0x4u);
case 0x6e077a:
// guest 0x6e077a size=4 ops=5 kind=native
op_MOV_40b71dfd3ff84077(m,0x6e077a,0xcu,0x4u);
case 0x6e077e:
// guest 0x6e077e size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x6e077e,0x4u);
case 0x6e077f:
// guest 0x6e077f size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x6e077f,0x4u);
case 0x6e0780:
// guest 0x6e0780 size=5 ops=3 kind=stop
return stop(0x6e0780,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",7210885,4]]],["CALL",null,[["ram",7206080,4]]]]
case 0x6e0785:
// guest 0x6e0785 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x6e0785,0xcu,0x0u,0xffu,0x1u);
case 0x6e0788:
// guest 0x6e0788 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x6e0788,0x0u,0x4u);
case 0x6e0789:
// guest 0x6e0789 size=1 ops=4 kind=native
op_POP_c9591e7b2ab3b66e(m,0x6e0789,0x0u,0x4u);
case 0x6e078a:
// guest 0x6e078a size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x6e078a,0x0u,0x4u);
case 0x6e078b:
// guest 0x6e078b size=1 ops=4 kind=native
op_POP_8e4e1da3782a558c(m,0x6e078b,0x0u,0x4u);
case 0x6e078c:
// guest 0x6e078c size=1 ops=4 kind=native
op_POP_14fcfe732448b21f(m,0x6e078c,0x0u,0x4u);
case 0x6e078d:
// guest 0x6e078d size=1 ops=3 kind=ret
return ret(m,0x6e078d,1,0);
case 0x6e078e:
// guest 0x6e078e size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x6e078e,0x0u,0xffu,0x1u);
case 0x6e0790:
// guest 0x6e0790 size=2 ops=10 kind=native
op_CMP_4c064ebb3d766765(m,0x6e0790,0x0u,0xffu,0x1u);
case 0x6e0792:
// guest 0x6e0792 size=3 ops=2 kind=native
op_SETL_8ca12e65fd8e3e00(m,0x6e0792);
case 0x6e0795:
// guest 0x6e0795 size=2 ops=1 kind=branch
return branch(0x0,0x6e07c2,0x6e0797,op_JMP_7ecfd8300118249e(m,0x6e0795));
case 0x6e0797:
// guest 0x6e0797 size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x6e0797,0x0u,0xffu,0x1u);
case 0x6e0799:
// guest 0x6e0799 size=2 ops=10 kind=native
op_CMP_4c064ebb3d766765(m,0x6e0799,0x0u,0xffu,0x1u);
case 0x6e079b:
// guest 0x6e079b size=3 ops=3 kind=native
op_SETLE_c6a4e0edbcfb7f77(m,0x6e079b);
case 0x6e079e:
// guest 0x6e079e size=2 ops=1 kind=branch
return branch(0x0,0x6e07c2,0x6e07a0,op_JMP_7ecfd8300118249e(m,0x6e079e));
case 0x6e07a0:
// guest 0x6e07a0 size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x6e07a0,0x0u,0xffu,0x1u);
case 0x6e07a2:
// guest 0x6e07a2 size=2 ops=10 kind=native
op_CMP_4c064ebb3d766765(m,0x6e07a2,0x0u,0xffu,0x1u);
case 0x6e07a4:
// guest 0x6e07a4 size=3 ops=1 kind=native
op_SETZ_5f5fef40aad71bb8(m,0x6e07a4);
case 0x6e07a7:
// guest 0x6e07a7 size=2 ops=1 kind=branch
return branch(0x0,0x6e07c2,0x6e07a9,op_JMP_7ecfd8300118249e(m,0x6e07a7));
case 0x6e07a9:
// guest 0x6e07a9 size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x6e07a9,0x0u,0xffu,0x1u);
case 0x6e07ab:
// guest 0x6e07ab size=2 ops=10 kind=native
op_CMP_4c064ebb3d766765(m,0x6e07ab,0x0u,0xffu,0x1u);
case 0x6e07ad:
// guest 0x6e07ad size=3 ops=2 kind=native
op_SETNZ_5bfdffcb05968f89(m,0x6e07ad);
case 0x6e07b0:
// guest 0x6e07b0 size=2 ops=1 kind=branch
return branch(0x0,0x6e07c2,0x6e07b2,op_JMP_7ecfd8300118249e(m,0x6e07b0));
case 0x6e07b2:
// guest 0x6e07b2 size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x6e07b2,0x0u,0xffu,0x1u);
case 0x6e07b4:
// guest 0x6e07b4 size=2 ops=10 kind=native
op_CMP_4c064ebb3d766765(m,0x6e07b4,0x0u,0xffu,0x1u);
case 0x6e07b6:
// guest 0x6e07b6 size=3 ops=4 kind=native
op_SETG_563f272785713b35(m,0x6e07b6);
case 0x6e07b9:
// guest 0x6e07b9 size=2 ops=1 kind=branch
return branch(0x0,0x6e07c2,0x6e07bb,op_JMP_7ecfd8300118249e(m,0x6e07b9));
case 0x6e07bb:
// guest 0x6e07bb size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x6e07bb,0x0u,0xffu,0x1u);
case 0x6e07bd:
// guest 0x6e07bd size=2 ops=10 kind=native
op_CMP_4c064ebb3d766765(m,0x6e07bd,0x0u,0xffu,0x1u);
case 0x6e07bf:
// guest 0x6e07bf size=3 ops=2 kind=native
op_SETGE_7b59bc486311b23c(m,0x6e07bf);
case 0x6e07c2:
// guest 0x6e07c2 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x6e07c2,0x0u,0xffu,0x1u);
case 0x6e07c4:
// guest 0x6e07c4 size=5 ops=1 kind=native
op_MOV_46a8cf8eab3aa2eb(m,0x6e07c4,0xa191e4u);
case 0x6e07c9:
// guest 0x6e07c9 size=2 ops=2 kind=branch
return branch(0x0,0x6e07d0,0x6e07cb,op_JNZ_5ccbdc67fb56dacb(m,0x6e07c9));
case 0x6e07cb:
// guest 0x6e07cb size=5 ops=1 kind=native
op_MOV_46a8cf8eab3aa2eb(m,0x6e07cb,0xa191d8u);
case 0x6e07d0:
// guest 0x6e07d0 size=3 ops=16 kind=native
op_ADD_8b05f39a053b78e4(m,0x6e07d0,0x1u,0x0u,0xffu);
case 0x6e07d3:
// guest 0x6e07d3 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x6e07d3,0x0u,0x4u);
case 0x6e07d4:
// guest 0x6e07d4 size=1 ops=4 kind=native
op_POP_c9591e7b2ab3b66e(m,0x6e07d4,0x0u,0x4u);
case 0x6e07d5:
// guest 0x6e07d5 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x6e07d5,0x0u,0x4u);
case 0x6e07d6:
// guest 0x6e07d6 size=1 ops=4 kind=native
op_POP_8e4e1da3782a558c(m,0x6e07d6,0x0u,0x4u);
case 0x6e07d7:
// guest 0x6e07d7 size=1 ops=4 kind=native
op_POP_14fcfe732448b21f(m,0x6e07d7,0x0u,0x4u);
case 0x6e07d8:
// guest 0x6e07d8 size=1 ops=3 kind=ret
return ret(m,0x6e07d8,1,0);
case 0x6e07d9:
// guest 0x6e07d9 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x6e07d9,0x0u,0x4u);
case 0x6e07da:
// guest 0x6e07da size=1 ops=4 kind=native
op_POP_c9591e7b2ab3b66e(m,0x6e07da,0x0u,0x4u);
case 0x6e07db:
// guest 0x6e07db size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x6e07db,0x0u,0x4u);
case 0x6e07dc:
// guest 0x6e07dc size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x6e07dc,0x0u,0xffu,0x1u);
case 0x6e07de:
// guest 0x6e07de size=1 ops=4 kind=native
op_POP_8e4e1da3782a558c(m,0x6e07de,0x0u,0x4u);
case 0x6e07df:
// guest 0x6e07df size=1 ops=4 kind=native
op_POP_14fcfe732448b21f(m,0x6e07df,0x0u,0x4u);
case 0x6e07e0:
// guest 0x6e07e0 size=1 ops=3 kind=ret
return ret(m,0x6e07e0,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_006ead90([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x6ead90:
// guest 0x6ead90 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x6ead90,0x4u);
case 0x6ead91:
// guest 0x6ead91 size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x6ead91,0x4u);
case 0x6ead92:
// guest 0x6ead92 size=4 ops=3 kind=native
op_MOV_c8dce02a1d1e5f00(m,0x6ead92,0xcu);
case 0x6ead96:
// guest 0x6ead96 size=3 ops=3 kind=native
op_MOV_3fe2a396a45b4941(m,0x6ead96,0x4u);
case 0x6ead99:
// guest 0x6ead99 size=5 ops=9 kind=native
op_CMP_fb36a5c327ba6d1d(m,0x6ead99,0xa1b450u,0x0u,0xffu,0x1u);
case 0x6ead9e:
// guest 0x6ead9e size=2 ops=1 kind=branch
return branch(0x0,0x6eadb2,0x6eada0,op_JZ_e0d8aa90cf1c04fd(m,0x6ead9e));
case 0x6eada0:
// guest 0x6eada0 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x6eada0,0xa1b450u,0x4u);
case 0x6eada5:
// guest 0x6eada5 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x6eada5,0x4u);
case 0x6eada6:
// guest 0x6eada6 size=5 ops=3 kind=stop
return stop(0x6eada6,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",7253419,4]]],["CALL",null,[["ram",7165552,4]]]]
case 0x6eadab:
// guest 0x6eadab size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x6eadab,0x8u,0x0u,0xffu,0x1u);
case 0x6eadae:
// guest 0x6eadae size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x6eadae,0x0u,0xffu,0x1u);
case 0x6eadb0:
// guest 0x6eadb0 size=2 ops=1 kind=branch
return branch(0x0,0x6eadd2,0x6eadb2,op_JZ_e0d8aa90cf1c04fd(m,0x6eadb0));
case 0x6eadb2:
// guest 0x6eadb2 size=4 ops=3 kind=native
op_MOV_b7bd14c75f7c388e(m,0x6eadb2,0x10u);
case 0x6eadb6:
// guest 0x6eadb6 size=3 ops=3 kind=native
op_MOV_d54a056f93ba8540(m,0x6eadb6,0x4u);
case 0x6eadb9:
// guest 0x6eadb9 size=5 ops=9 kind=native
op_CMP_fb36a5c327ba6d1d(m,0x6eadb9,0xa1b450u,0x0u,0xffu,0x1u);
case 0x6eadbe:
// guest 0x6eadbe size=2 ops=1 kind=branch
return branch(0x0,0x6eaddd,0x6eadc0,op_JZ_e0d8aa90cf1c04fd(m,0x6eadbe));
case 0x6eadc0:
// guest 0x6eadc0 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x6eadc0,0xa1b450u,0x4u);
case 0x6eadc5:
// guest 0x6eadc5 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x6eadc5,0x4u);
case 0x6eadc6:
// guest 0x6eadc6 size=5 ops=3 kind=stop
return stop(0x6eadc6,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",7253451,4]]],["CALL",null,[["ram",7165552,4]]]]
case 0x6eadcb:
// guest 0x6eadcb size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x6eadcb,0x8u,0x0u,0xffu,0x1u);
case 0x6eadce:
// guest 0x6eadce size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x6eadce,0x0u,0xffu,0x1u);
case 0x6eadd0:
// guest 0x6eadd0 size=2 ops=2 kind=branch
return branch(0x0,0x6eaddd,0x6eadd2,op_JNZ_5ccbdc67fb56dacb(m,0x6eadd0));
case 0x6eadd2:
// guest 0x6eadd2 size=5 ops=1 kind=native
op_MOV_46a8cf8eab3aa2eb(m,0x6eadd2,0xa16480u);
case 0x6eadd7:
// guest 0x6eadd7 size=3 ops=16 kind=native
op_ADD_8b05f39a053b78e4(m,0x6eadd7,0x1u,0x0u,0xffu);
case 0x6eadda:
// guest 0x6eadda size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x6eadda,0x0u,0x4u);
case 0x6eaddb:
// guest 0x6eaddb size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x6eaddb,0x0u,0x4u);
case 0x6eaddc:
// guest 0x6eaddc size=1 ops=3 kind=ret
return ret(m,0x6eaddc,1,0);
case 0x6eaddd:
// guest 0x6eaddd size=2 ops=10 kind=native
op_CMP_1cb947f9901975c1(m,0x6eaddd,0x0u,0xffu,0x1u);
case 0x6eaddf:
// guest 0x6eaddf size=4 ops=3 kind=native
op_MOV_3adca3e79f96a7a9(m,0x6eaddf,0x14u);
case 0x6eade3:
// guest 0x6eade3 size=2 ops=2 kind=branch
return branch(0x0,0x6eae07,0x6eade5,op_JNZ_5ccbdc67fb56dacb(m,0x6eade3));
case 0x6eade5:
// guest 0x6eade5 size=3 ops=10 kind=native
op_CMP_b89de3ef8c76d8a2(m,0x6eade5,0x5u,0x0u,0xffu,0x1u);
case 0x6eade8:
// guest 0x6eade8 size=2 ops=3 kind=branch
return branch(0x0,0x6eae07,0x6eadea,op_JA_a99a7ce0a4a8e40b(m,0x6eade8));
case 0x6eadea:
// guest 0x6eadea size=7 ops=4 kind=stop
return stop(0x6eadea,"JMP","indirect-or-local-branch"); // [["INT_MULT",["unique",27904,4],[["register",8,4],["const",4,4]]],["INT_ADD",["unique",28416,4],[["const",7253992,4],["unique",27904,4]]],["LOAD",["unique",94720,4],[["space","ram",0],["unique",28416,4]]],["BRANCHIND",null,[["unique",94720,4]]]]
case 0x6eadf1:
// guest 0x6eadf1 size=5 ops=1 kind=native
op_MOV_46a8cf8eab3aa2eb(m,0x6eadf1,0xa191e4u);
case 0x6eadf6:
// guest 0x6eadf6 size=3 ops=16 kind=native
op_ADD_8b05f39a053b78e4(m,0x6eadf6,0x1u,0x0u,0xffu);
case 0x6eadf9:
// guest 0x6eadf9 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x6eadf9,0x0u,0x4u);
case 0x6eadfa:
// guest 0x6eadfa size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x6eadfa,0x0u,0x4u);
case 0x6eadfb:
// guest 0x6eadfb size=1 ops=3 kind=ret
return ret(m,0x6eadfb,1,0);
case 0x6eadfc:
// guest 0x6eadfc size=5 ops=1 kind=native
op_MOV_46a8cf8eab3aa2eb(m,0x6eadfc,0xa191d8u);
case 0x6eae01:
// guest 0x6eae01 size=3 ops=16 kind=native
op_ADD_8b05f39a053b78e4(m,0x6eae01,0x1u,0x0u,0xffu);
case 0x6eae04:
// guest 0x6eae04 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x6eae04,0x0u,0x4u);
case 0x6eae05:
// guest 0x6eae05 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x6eae05,0x0u,0x4u);
case 0x6eae06:
// guest 0x6eae06 size=1 ops=3 kind=ret
return ret(m,0x6eae06,1,0);
case 0x6eae07:
// guest 0x6eae07 size=3 ops=10 kind=native
op_CMP_b89de3ef8c76d8a2(m,0x6eae07,0x2u,0x0u,0xffu,0x1u);
case 0x6eae0a:
// guest 0x6eae0a size=1 ops=3 kind=native
op_PUSH_56e440483f5dfd79(m,0x6eae0a,0x4u);
case 0x6eae0b:
// guest 0x6eae0b size=6 ops=2 kind=branch
return branch(0x0,0x6eaec1,0x6eae11,op_JNZ_2df0f7a9aa93404c(m,0x6eae0b));
case 0x6eae11:
// guest 0x6eae11 size=3 ops=3 kind=native
op_MOV_6df5afa914765b17(m,0x6eae11,0x8u);
case 0x6eae14:
// guest 0x6eae14 size=3 ops=12 kind=native
op_CMP_ae9f418a3a1fe9bb(m,0x6eae14,0x8u,0x0u,0xffu,0x1u);
case 0x6eae17:
// guest 0x6eae17 size=6 ops=2 kind=branch
return branch(0x0,0x6eafd0,0x6eae1d,op_JNZ_2df0f7a9aa93404c(m,0x6eae17));
case 0x6eae1d:
// guest 0x6eae1d size=3 ops=3 kind=native
op_MOV_774a974e829abb8f(m,0x6eae1d,0x14u);
case 0x6eae20:
// guest 0x6eae20 size=3 ops=12 kind=native
op_CMP_cb10839e32772f17(m,0x6eae20,0x14u,0x0u,0xffu,0x1u);
case 0x6eae23:
// guest 0x6eae23 size=3 ops=2 kind=native
op_LEA_8dd653901cb30607(m,0x6eae23,0x14u);
case 0x6eae26:
// guest 0x6eae26 size=3 ops=2 kind=native
op_LEA_c20788113fe6c272(m,0x6eae26,0x14u);
case 0x6eae29:
// guest 0x6eae29 size=6 ops=2 kind=branch
return branch(0x0,0x6eafd0,0x6eae2f,op_JNZ_2df0f7a9aa93404c(m,0x6eae29));
case 0x6eae2f:
// guest 0x6eae2f size=2 ops=1 kind=native
op_MOV_da480d475e6ba46a(m,0x6eae2f);
case 0x6eae31:
// guest 0x6eae31 size=3 ops=10 kind=native
op_CMP_78b88784b1be7364(m,0x6eae31,0x4u,0x0u,0xffu,0x1u);
case 0x6eae34:
// guest 0x6eae34 size=2 ops=1 kind=branch
return branch(0x0,0x6eae4a,0x6eae36,op_JC_5e6cc0838a93c575(m,0x6eae34));
case 0x6eae36:
// guest 0x6eae36 size=2 ops=2 kind=native
op_MOV_2df85366f2406796(m,0x6eae36);
case 0x6eae38:
// guest 0x6eae38 size=2 ops=11 kind=native
op_CMP_66b92747f67fb60a(m,0x6eae38,0x0u,0xffu,0x1u);
case 0x6eae3a:
// guest 0x6eae3a size=2 ops=2 kind=branch
return branch(0x0,0x6eae4e,0x6eae3c,op_JNZ_5ccbdc67fb56dacb(m,0x6eae3a));
case 0x6eae3c:
// guest 0x6eae3c size=3 ops=9 kind=native
op_SUB_2188b87ca02fdbf3(m,0x6eae3c,0x4u,0x0u,0xffu,0x1u);
case 0x6eae3f:
// guest 0x6eae3f size=3 ops=9 kind=native
op_ADD_00c48db8c652a709(m,0x6eae3f,0x4u,0x0u,0xffu,0x1u);
case 0x6eae42:
// guest 0x6eae42 size=3 ops=9 kind=native
op_ADD_cdcded730c15ec21(m,0x6eae42,0x4u,0x0u,0xffu,0x1u);
case 0x6eae45:
// guest 0x6eae45 size=3 ops=10 kind=native
op_CMP_78b88784b1be7364(m,0x6eae45,0x4u,0x0u,0xffu,0x1u);
case 0x6eae48:
// guest 0x6eae48 size=2 ops=2 kind=branch
return branch(0x0,0x6eae36,0x6eae4a,op_JNC_836c51cec873a899(m,0x6eae48));
case 0x6eae4a:
// guest 0x6eae4a size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x6eae4a,0x0u,0xffu,0x1u);
case 0x6eae4c:
// guest 0x6eae4c size=2 ops=1 kind=branch
return branch(0x0,0x6eaeab,0x6eae4e,op_JZ_e0d8aa90cf1c04fd(m,0x6eae4c));
case 0x6eae4e:
// guest 0x6eae4e size=3 ops=2 kind=native
op_MOVZX_64c4e5ef37dbc837(m,0x6eae4e);
case 0x6eae51:
// guest 0x6eae51 size=3 ops=2 kind=native
op_MOVZX_788c184068edbec0(m,0x6eae51);
case 0x6eae54:
// guest 0x6eae54 size=2 ops=9 kind=native
op_SUB_8d98e1feb47b3e6c(m,0x6eae54,0x0u,0xffu,0x1u);
case 0x6eae56:
// guest 0x6eae56 size=2 ops=2 kind=branch
return branch(0x0,0x6eae9d,0x6eae58,op_JNZ_5ccbdc67fb56dacb(m,0x6eae56));
case 0x6eae58:
// guest 0x6eae58 size=3 ops=9 kind=native
op_SUB_4848e3d32685c71b(m,0x6eae58,0x1u,0x0u,0xffu);
case 0x6eae5b:
// guest 0x6eae5b size=3 ops=9 kind=native
op_ADD_ae2e08a2becb0d32(m,0x6eae5b,0x1u,0x0u,0xffu);
case 0x6eae5e:
// guest 0x6eae5e size=3 ops=9 kind=native
op_ADD_0922b7e465ff656a(m,0x6eae5e,0x1u,0x0u,0xffu);
case 0x6eae61:
// guest 0x6eae61 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x6eae61,0x0u,0xffu,0x1u);
case 0x6eae63:
// guest 0x6eae63 size=2 ops=1 kind=branch
return branch(0x0,0x6eaeab,0x6eae65,op_JZ_e0d8aa90cf1c04fd(m,0x6eae63));
case 0x6eae65:
// guest 0x6eae65 size=3 ops=2 kind=native
op_MOVZX_64c4e5ef37dbc837(m,0x6eae65);
case 0x6eae68:
// guest 0x6eae68 size=3 ops=2 kind=native
op_MOVZX_788c184068edbec0(m,0x6eae68);
case 0x6eae6b:
// guest 0x6eae6b size=2 ops=9 kind=native
op_SUB_8d98e1feb47b3e6c(m,0x6eae6b,0x0u,0xffu,0x1u);
case 0x6eae6d:
// guest 0x6eae6d size=2 ops=2 kind=branch
return branch(0x0,0x6eae9d,0x6eae6f,op_JNZ_5ccbdc67fb56dacb(m,0x6eae6d));
case 0x6eae6f:
// guest 0x6eae6f size=3 ops=9 kind=native
op_SUB_4848e3d32685c71b(m,0x6eae6f,0x1u,0x0u,0xffu);
case 0x6eae72:
// guest 0x6eae72 size=3 ops=9 kind=native
op_ADD_ae2e08a2becb0d32(m,0x6eae72,0x1u,0x0u,0xffu);
case 0x6eae75:
// guest 0x6eae75 size=3 ops=9 kind=native
op_ADD_0922b7e465ff656a(m,0x6eae75,0x1u,0x0u,0xffu);
case 0x6eae78:
// guest 0x6eae78 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x6eae78,0x0u,0xffu,0x1u);
case 0x6eae7a:
// guest 0x6eae7a size=2 ops=1 kind=branch
return branch(0x0,0x6eaeab,0x6eae7c,op_JZ_e0d8aa90cf1c04fd(m,0x6eae7a));
case 0x6eae7c:
// guest 0x6eae7c size=3 ops=2 kind=native
op_MOVZX_64c4e5ef37dbc837(m,0x6eae7c);
case 0x6eae7f:
// guest 0x6eae7f size=3 ops=2 kind=native
op_MOVZX_788c184068edbec0(m,0x6eae7f);
case 0x6eae82:
// guest 0x6eae82 size=2 ops=9 kind=native
op_SUB_8d98e1feb47b3e6c(m,0x6eae82,0x0u,0xffu,0x1u);
case 0x6eae84:
// guest 0x6eae84 size=2 ops=2 kind=branch
return branch(0x0,0x6eae9d,0x6eae86,op_JNZ_5ccbdc67fb56dacb(m,0x6eae84));
case 0x6eae86:
// guest 0x6eae86 size=3 ops=9 kind=native
op_SUB_4848e3d32685c71b(m,0x6eae86,0x1u,0x0u,0xffu);
case 0x6eae89:
// guest 0x6eae89 size=3 ops=9 kind=native
op_ADD_ae2e08a2becb0d32(m,0x6eae89,0x1u,0x0u,0xffu);
case 0x6eae8c:
// guest 0x6eae8c size=3 ops=9 kind=native
op_ADD_0922b7e465ff656a(m,0x6eae8c,0x1u,0x0u,0xffu);
case 0x6eae8f:
// guest 0x6eae8f size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x6eae8f,0x0u,0xffu,0x1u);
case 0x6eae91:
// guest 0x6eae91 size=2 ops=1 kind=branch
return branch(0x0,0x6eaeab,0x6eae93,op_JZ_e0d8aa90cf1c04fd(m,0x6eae91));
case 0x6eae93:
// guest 0x6eae93 size=3 ops=2 kind=native
op_MOVZX_64c4e5ef37dbc837(m,0x6eae93);
case 0x6eae96:
// guest 0x6eae96 size=3 ops=2 kind=native
op_MOVZX_0162fbc453a09c56(m,0x6eae96);
case 0x6eae99:
// guest 0x6eae99 size=2 ops=9 kind=native
op_SUB_ab515fcf82dda90f(m,0x6eae99,0x0u,0xffu,0x1u);
case 0x6eae9b:
// guest 0x6eae9b size=2 ops=1 kind=branch
return branch(0x0,0x6eaeab,0x6eae9d,op_JZ_e0d8aa90cf1c04fd(m,0x6eae9b));
case 0x6eae9d:
// guest 0x6eae9d size=2 ops=9 kind=native
op_TEST_80a15fc152d2072c(m,0x6eae9d,0x0u,0xffu,0x1u);
case 0x6eae9f:
// guest 0x6eae9f size=5 ops=1 kind=native
op_MOV_46a8cf8eab3aa2eb(m,0x6eae9f,0x1u);
case 0x6eaea4:
// guest 0x6eaea4 size=2 ops=4 kind=branch
return branch(0x0,0x6eaead,0x6eaea6,op_JG_bfb2e51c820b5700(m,0x6eaea4));
case 0x6eaea6:
// guest 0x6eaea6 size=3 ops=9 kind=native
op_OR_0c465007dbb81ff0(m,0x6eaea6,0x0u,0xffffffffu,0xffu,0x1u);
case 0x6eaea9:
// guest 0x6eaea9 size=2 ops=1 kind=branch
return branch(0x0,0x6eaead,0x6eaeab,op_JMP_7ecfd8300118249e(m,0x6eaea9));
case 0x6eaeab:
// guest 0x6eaeab size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x6eaeab,0x0u,0xffu,0x1u);
case 0x6eaead:
// guest 0x6eaead size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x6eaead,0x0u,0xffu,0x1u);
case 0x6eaeaf:
// guest 0x6eaeaf size=6 ops=2 kind=branch
return branch(0x0,0x6eafd0,0x6eaeb5,op_JNZ_2df0f7a9aa93404c(m,0x6eaeaf));
case 0x6eaeb5:
// guest 0x6eaeb5 size=1 ops=4 kind=native
op_POP_c9591e7b2ab3b66e(m,0x6eaeb5,0x0u,0x4u);
case 0x6eaeb6:
// guest 0x6eaeb6 size=5 ops=1 kind=native
op_MOV_46a8cf8eab3aa2eb(m,0x6eaeb6,0xa191e4u);
case 0x6eaebb:
// guest 0x6eaebb size=3 ops=16 kind=native
op_ADD_8b05f39a053b78e4(m,0x6eaebb,0x1u,0x0u,0xffu);
case 0x6eaebe:
// guest 0x6eaebe size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x6eaebe,0x0u,0x4u);
case 0x6eaebf:
// guest 0x6eaebf size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x6eaebf,0x0u,0x4u);
case 0x6eaec0:
// guest 0x6eaec0 size=1 ops=3 kind=ret
return ret(m,0x6eaec0,1,0);
case 0x6eaec1:
// guest 0x6eaec1 size=3 ops=3 kind=native
op_MOV_de78c7c66f41250d(m,0x6eaec1,0x8u);
case 0x6eaec4:
// guest 0x6eaec4 size=1 ops=3 kind=native
op_PUSH_24b1b73aeb72c5ef(m,0x6eaec4,0x4u);
case 0x6eaec5:
// guest 0x6eaec5 size=3 ops=3 kind=native
op_MOV_3568e6868c833cbd(m,0x6eaec5,0x8u);
case 0x6eaec8:
// guest 0x6eaec8 size=2 ops=10 kind=native
op_CMP_a21b1e1bfe68b9a4(m,0x6eaec8,0x0u,0xffu,0x1u);
case 0x6eaeca:
// guest 0x6eaeca size=2 ops=1 kind=native
op_MOV_09b272dfea1edf70(m,0x6eaeca);
case 0x6eaecc:
// guest 0x6eaecc size=2 ops=2 kind=branch
return branch(0x0,0x6eaed0,0x6eaece,op_JL_b9a283ed618e58f8(m,0x6eaecc));
case 0x6eaece:
// guest 0x6eaece size=2 ops=1 kind=native
op_MOV_da480d475e6ba46a(m,0x6eaece);
case 0x6eaed0:
// guest 0x6eaed0 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x6eaed0,0x0u,0xffu,0x1u);
case 0x6eaed2:
// guest 0x6eaed2 size=6 ops=3 kind=branch
return branch(0x0,0x6eaf74,0x6eaed8,op_JLE_07be9b48cb492530(m,0x6eaed2));
case 0x6eaed8:
// guest 0x6eaed8 size=4 ops=3 kind=native
op_MOVZX_6e328bf50fbe19c8(m,0x6eaed8,0x14u);
case 0x6eaedc:
// guest 0x6eaedc size=3 ops=2 kind=native
op_LEA_8dd653901cb30607(m,0x6eaedc,0x14u);
case 0x6eaedf:
// guest 0x6eaedf size=4 ops=3 kind=native
op_MOVZX_672f73f23129013a(m,0x6eaedf,0x14u);
case 0x6eaee3:
// guest 0x6eaee3 size=3 ops=9 kind=native
op_ADD_c2d7cc991ed1a436(m,0x6eaee3,0x14u,0x0u,0xffu,0x1u);
case 0x6eaee6:
// guest 0x6eaee6 size=2 ops=9 kind=native
op_SUB_2f3af65d39c81a96(m,0x6eaee6,0x0u,0xffu,0x1u);
case 0x6eaee8:
// guest 0x6eaee8 size=6 ops=2 kind=branch
return branch(0x0,0x6eaf86,0x6eaeee,op_JNZ_2df0f7a9aa93404c(m,0x6eaee8));
case 0x6eaeee:
// guest 0x6eaeee size=3 ops=10 kind=native
op_CMP_78b88784b1be7364(m,0x6eaeee,0x4u,0x0u,0xffu,0x1u);
case 0x6eaef1:
// guest 0x6eaef1 size=2 ops=1 kind=native
op_MOV_fc4adcc45953c92a(m,0x6eaef1);
case 0x6eaef3:
// guest 0x6eaef3 size=2 ops=1 kind=branch
return branch(0x0,0x6eaf09,0x6eaef5,op_JC_5e6cc0838a93c575(m,0x6eaef3));
case 0x6eaef5:
// guest 0x6eaef5 size=2 ops=2 kind=native
op_MOV_2df85366f2406796(m,0x6eaef5);
case 0x6eaef7:
// guest 0x6eaef7 size=2 ops=11 kind=native
op_CMP_66b92747f67fb60a(m,0x6eaef7,0x0u,0xffu,0x1u);
case 0x6eaef9:
// guest 0x6eaef9 size=2 ops=2 kind=branch
return branch(0x0,0x6eaf0d,0x6eaefb,op_JNZ_5ccbdc67fb56dacb(m,0x6eaef9));
case 0x6eaefb:
// guest 0x6eaefb size=3 ops=9 kind=native
op_SUB_2188b87ca02fdbf3(m,0x6eaefb,0x4u,0x0u,0xffu,0x1u);
case 0x6eaefe:
// guest 0x6eaefe size=3 ops=9 kind=native
op_ADD_00c48db8c652a709(m,0x6eaefe,0x4u,0x0u,0xffu,0x1u);
case 0x6eaf01:
// guest 0x6eaf01 size=3 ops=9 kind=native
op_ADD_cdcded730c15ec21(m,0x6eaf01,0x4u,0x0u,0xffu,0x1u);
case 0x6eaf04:
// guest 0x6eaf04 size=3 ops=10 kind=native
op_CMP_78b88784b1be7364(m,0x6eaf04,0x4u,0x0u,0xffu,0x1u);
case 0x6eaf07:
// guest 0x6eaf07 size=2 ops=2 kind=branch
return branch(0x0,0x6eaef5,0x6eaf09,op_JNC_836c51cec873a899(m,0x6eaf07));
case 0x6eaf09:
// guest 0x6eaf09 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x6eaf09,0x0u,0xffu,0x1u);
case 0x6eaf0b:
// guest 0x6eaf0b size=2 ops=1 kind=branch
return branch(0x0,0x6eaf6a,0x6eaf0d,op_JZ_e0d8aa90cf1c04fd(m,0x6eaf0b));
case 0x6eaf0d:
// guest 0x6eaf0d size=3 ops=2 kind=native
op_MOVZX_64c4e5ef37dbc837(m,0x6eaf0d);
case 0x6eaf10:
// guest 0x6eaf10 size=3 ops=2 kind=native
op_MOVZX_788c184068edbec0(m,0x6eaf10);
case 0x6eaf13:
// guest 0x6eaf13 size=2 ops=9 kind=native
op_SUB_8d98e1feb47b3e6c(m,0x6eaf13,0x0u,0xffu,0x1u);
case 0x6eaf15:
// guest 0x6eaf15 size=2 ops=2 kind=branch
return branch(0x0,0x6eaf5c,0x6eaf17,op_JNZ_5ccbdc67fb56dacb(m,0x6eaf15));
case 0x6eaf17:
// guest 0x6eaf17 size=3 ops=9 kind=native
op_SUB_4848e3d32685c71b(m,0x6eaf17,0x1u,0x0u,0xffu);
case 0x6eaf1a:
// guest 0x6eaf1a size=3 ops=9 kind=native
op_ADD_ae2e08a2becb0d32(m,0x6eaf1a,0x1u,0x0u,0xffu);
case 0x6eaf1d:
// guest 0x6eaf1d size=3 ops=9 kind=native
op_ADD_0922b7e465ff656a(m,0x6eaf1d,0x1u,0x0u,0xffu);
case 0x6eaf20:
// guest 0x6eaf20 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x6eaf20,0x0u,0xffu,0x1u);
case 0x6eaf22:
// guest 0x6eaf22 size=2 ops=1 kind=branch
return branch(0x0,0x6eaf6a,0x6eaf24,op_JZ_e0d8aa90cf1c04fd(m,0x6eaf22));
case 0x6eaf24:
// guest 0x6eaf24 size=3 ops=2 kind=native
op_MOVZX_64c4e5ef37dbc837(m,0x6eaf24);
case 0x6eaf27:
// guest 0x6eaf27 size=3 ops=2 kind=native
op_MOVZX_788c184068edbec0(m,0x6eaf27);
case 0x6eaf2a:
// guest 0x6eaf2a size=2 ops=9 kind=native
op_SUB_8d98e1feb47b3e6c(m,0x6eaf2a,0x0u,0xffu,0x1u);
case 0x6eaf2c:
// guest 0x6eaf2c size=2 ops=2 kind=branch
return branch(0x0,0x6eaf5c,0x6eaf2e,op_JNZ_5ccbdc67fb56dacb(m,0x6eaf2c));
case 0x6eaf2e:
// guest 0x6eaf2e size=3 ops=9 kind=native
op_SUB_4848e3d32685c71b(m,0x6eaf2e,0x1u,0x0u,0xffu);
case 0x6eaf31:
// guest 0x6eaf31 size=3 ops=9 kind=native
op_ADD_ae2e08a2becb0d32(m,0x6eaf31,0x1u,0x0u,0xffu);
case 0x6eaf34:
// guest 0x6eaf34 size=3 ops=9 kind=native
op_ADD_0922b7e465ff656a(m,0x6eaf34,0x1u,0x0u,0xffu);
case 0x6eaf37:
// guest 0x6eaf37 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x6eaf37,0x0u,0xffu,0x1u);
case 0x6eaf39:
// guest 0x6eaf39 size=2 ops=1 kind=branch
return branch(0x0,0x6eaf6a,0x6eaf3b,op_JZ_e0d8aa90cf1c04fd(m,0x6eaf39));
case 0x6eaf3b:
// guest 0x6eaf3b size=3 ops=2 kind=native
op_MOVZX_64c4e5ef37dbc837(m,0x6eaf3b);
case 0x6eaf3e:
// guest 0x6eaf3e size=3 ops=2 kind=native
op_MOVZX_788c184068edbec0(m,0x6eaf3e);
case 0x6eaf41:
// guest 0x6eaf41 size=2 ops=9 kind=native
op_SUB_8d98e1feb47b3e6c(m,0x6eaf41,0x0u,0xffu,0x1u);
case 0x6eaf43:
// guest 0x6eaf43 size=2 ops=2 kind=branch
return branch(0x0,0x6eaf5c,0x6eaf45,op_JNZ_5ccbdc67fb56dacb(m,0x6eaf43));
case 0x6eaf45:
// guest 0x6eaf45 size=3 ops=9 kind=native
op_SUB_4848e3d32685c71b(m,0x6eaf45,0x1u,0x0u,0xffu);
case 0x6eaf48:
// guest 0x6eaf48 size=3 ops=9 kind=native
op_ADD_ae2e08a2becb0d32(m,0x6eaf48,0x1u,0x0u,0xffu);
case 0x6eaf4b:
// guest 0x6eaf4b size=3 ops=9 kind=native
op_ADD_0922b7e465ff656a(m,0x6eaf4b,0x1u,0x0u,0xffu);
case 0x6eaf4e:
// guest 0x6eaf4e size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x6eaf4e,0x0u,0xffu,0x1u);
case 0x6eaf50:
// guest 0x6eaf50 size=2 ops=1 kind=branch
return branch(0x0,0x6eaf6a,0x6eaf52,op_JZ_e0d8aa90cf1c04fd(m,0x6eaf50));
case 0x6eaf52:
// guest 0x6eaf52 size=3 ops=2 kind=native
op_MOVZX_64c4e5ef37dbc837(m,0x6eaf52);
case 0x6eaf55:
// guest 0x6eaf55 size=3 ops=2 kind=native
op_MOVZX_57a6c2477223f2aa(m,0x6eaf55);
case 0x6eaf58:
// guest 0x6eaf58 size=2 ops=9 kind=native
op_SUB_b9910f7894f34810(m,0x6eaf58,0x0u,0xffu,0x1u);
case 0x6eaf5a:
// guest 0x6eaf5a size=2 ops=1 kind=branch
return branch(0x0,0x6eaf6a,0x6eaf5c,op_JZ_e0d8aa90cf1c04fd(m,0x6eaf5a));
case 0x6eaf5c:
// guest 0x6eaf5c size=2 ops=9 kind=native
op_TEST_80a15fc152d2072c(m,0x6eaf5c,0x0u,0xffu,0x1u);
case 0x6eaf5e:
// guest 0x6eaf5e size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x6eaf5e,0x1u);
case 0x6eaf63:
// guest 0x6eaf63 size=2 ops=4 kind=branch
return branch(0x0,0x6eaf6c,0x6eaf65,op_JG_bfb2e51c820b5700(m,0x6eaf63));
case 0x6eaf65:
// guest 0x6eaf65 size=3 ops=9 kind=native
op_OR_f2e0165c7ad276b7(m,0x6eaf65,0x0u,0xffffffffu,0xffu,0x1u);
case 0x6eaf68:
// guest 0x6eaf68 size=2 ops=1 kind=branch
return branch(0x0,0x6eaf6c,0x6eaf6a,op_JMP_7ecfd8300118249e(m,0x6eaf68));
case 0x6eaf6a:
// guest 0x6eaf6a size=2 ops=9 kind=native
op_XOR_988346022badd88f(m,0x6eaf6a,0x0u,0xffu,0x1u);
case 0x6eaf6c:
// guest 0x6eaf6c size=2 ops=9 kind=native
op_TEST_7e381868816bff60(m,0x6eaf6c,0x0u,0xffu,0x1u);
case 0x6eaf6e:
// guest 0x6eaf6e size=2 ops=2 kind=branch
return branch(0x0,0x6eaf86,0x6eaf70,op_JNZ_5ccbdc67fb56dacb(m,0x6eaf6e));
case 0x6eaf70:
// guest 0x6eaf70 size=4 ops=3 kind=native
op_MOV_3adca3e79f96a7a9(m,0x6eaf70,0x1cu);
case 0x6eaf74:
// guest 0x6eaf74 size=2 ops=10 kind=native
op_CMP_a21b1e1bfe68b9a4(m,0x6eaf74,0x0u,0xffu,0x1u);
case 0x6eaf76:
// guest 0x6eaf76 size=2 ops=2 kind=branch
return branch(0x0,0x6eaf7d,0x6eaf78,op_JGE_e0d6a4655f661439(m,0x6eaf76));
case 0x6eaf78:
// guest 0x6eaf78 size=3 ops=9 kind=native
op_OR_f2e0165c7ad276b7(m,0x6eaf78,0x0u,0xffffffffu,0xffu,0x1u);
case 0x6eaf7b:
// guest 0x6eaf7b size=2 ops=1 kind=branch
return branch(0x0,0x6eaf8a,0x6eaf7d,op_JMP_7ecfd8300118249e(m,0x6eaf7b));
case 0x6eaf7d:
// guest 0x6eaf7d size=2 ops=9 kind=native
op_XOR_988346022badd88f(m,0x6eaf7d,0x0u,0xffu,0x1u);
case 0x6eaf7f:
// guest 0x6eaf7f size=2 ops=10 kind=native
op_CMP_a21b1e1bfe68b9a4(m,0x6eaf7f,0x0u,0xffu,0x1u);
case 0x6eaf81:
// guest 0x6eaf81 size=3 ops=4 kind=native
op_SETG_9997a27a8d6a58d9(m,0x6eaf81);
case 0x6eaf84:
// guest 0x6eaf84 size=2 ops=1 kind=branch
return branch(0x0,0x6eaf8a,0x6eaf86,op_JMP_7ecfd8300118249e(m,0x6eaf84));
case 0x6eaf86:
// guest 0x6eaf86 size=4 ops=3 kind=native
op_MOV_3adca3e79f96a7a9(m,0x6eaf86,0x1cu);
case 0x6eaf8a:
// guest 0x6eaf8a size=3 ops=10 kind=native
op_CMP_b89de3ef8c76d8a2(m,0x6eaf8a,0x5u,0x0u,0xffu,0x1u);
case 0x6eaf8d:
// guest 0x6eaf8d size=1 ops=4 kind=native
op_POP_8e4e1da3782a558c(m,0x6eaf8d,0x0u,0x4u);
case 0x6eaf8e:
// guest 0x6eaf8e size=2 ops=3 kind=branch
return branch(0x0,0x6eafdc,0x6eaf90,op_JA_a99a7ce0a4a8e40b(m,0x6eaf8e));
case 0x6eaf90:
// guest 0x6eaf90 size=7 ops=4 kind=stop
return stop(0x6eaf90,"JMP","indirect-or-local-branch"); // [["INT_MULT",["unique",27904,4],[["register",8,4],["const",4,4]]],["INT_ADD",["unique",28416,4],[["const",7254016,4],["unique",27904,4]]],["LOAD",["unique",94720,4],[["space","ram",0],["unique",28416,4]]],["BRANCHIND",null,[["unique",94720,4]]]]
case 0x6eaf97:
// guest 0x6eaf97 size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x6eaf97,0x0u,0xffu,0x1u);
case 0x6eaf99:
// guest 0x6eaf99 size=2 ops=9 kind=native
op_TEST_7e381868816bff60(m,0x6eaf99,0x0u,0xffu,0x1u);
case 0x6eaf9b:
// guest 0x6eaf9b size=3 ops=2 kind=native
op_SETL_8ca12e65fd8e3e00(m,0x6eaf9b);
case 0x6eaf9e:
// guest 0x6eaf9e size=2 ops=1 kind=branch
return branch(0x0,0x6eafc6,0x6eafa0,op_JMP_7ecfd8300118249e(m,0x6eaf9e));
case 0x6eafa0:
// guest 0x6eafa0 size=2 ops=9 kind=native
op_XOR_39df21abadd93fd7(m,0x6eafa0,0x0u,0xffu,0x1u);
case 0x6eafa2:
// guest 0x6eafa2 size=2 ops=9 kind=native
op_TEST_7e381868816bff60(m,0x6eafa2,0x0u,0xffu,0x1u);
case 0x6eafa4:
// guest 0x6eafa4 size=3 ops=3 kind=native
op_SETLE_341198347c4d1e83(m,0x6eafa4);
case 0x6eafa7:
// guest 0x6eafa7 size=2 ops=1 kind=native
op_MOV_3f6cc9b39350daeb(m,0x6eafa7);
case 0x6eafa9:
// guest 0x6eafa9 size=2 ops=1 kind=branch
return branch(0x0,0x6eafc8,0x6eafab,op_JMP_7ecfd8300118249e(m,0x6eafa9));
case 0x6eafab:
// guest 0x6eafab size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x6eafab,0x0u,0xffu,0x1u);
case 0x6eafad:
// guest 0x6eafad size=2 ops=9 kind=native
op_TEST_7e381868816bff60(m,0x6eafad,0x0u,0xffu,0x1u);
case 0x6eafaf:
// guest 0x6eafaf size=3 ops=2 kind=native
op_SETNZ_5bfdffcb05968f89(m,0x6eafaf);
case 0x6eafb2:
// guest 0x6eafb2 size=2 ops=1 kind=branch
return branch(0x0,0x6eafc6,0x6eafb4,op_JMP_7ecfd8300118249e(m,0x6eafb2));
case 0x6eafb4:
// guest 0x6eafb4 size=2 ops=9 kind=native
op_XOR_39df21abadd93fd7(m,0x6eafb4,0x0u,0xffu,0x1u);
case 0x6eafb6:
// guest 0x6eafb6 size=2 ops=9 kind=native
op_TEST_7e381868816bff60(m,0x6eafb6,0x0u,0xffu,0x1u);
case 0x6eafb8:
// guest 0x6eafb8 size=3 ops=4 kind=native
op_SETG_7d7e9dbb07c138a5(m,0x6eafb8);
case 0x6eafbb:
// guest 0x6eafbb size=2 ops=1 kind=native
op_MOV_3f6cc9b39350daeb(m,0x6eafbb);
case 0x6eafbd:
// guest 0x6eafbd size=2 ops=1 kind=branch
return branch(0x0,0x6eafc8,0x6eafbf,op_JMP_7ecfd8300118249e(m,0x6eafbd));
case 0x6eafbf:
// guest 0x6eafbf size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x6eafbf,0x0u,0xffu,0x1u);
case 0x6eafc1:
// guest 0x6eafc1 size=2 ops=9 kind=native
op_TEST_7e381868816bff60(m,0x6eafc1,0x0u,0xffu,0x1u);
case 0x6eafc3:
// guest 0x6eafc3 size=3 ops=2 kind=native
op_SETGE_7b59bc486311b23c(m,0x6eafc3);
case 0x6eafc6:
// guest 0x6eafc6 size=2 ops=1 kind=native
op_MOV_c06c291ceeb25a29(m,0x6eafc6);
case 0x6eafc8:
// guest 0x6eafc8 size=2 ops=9 kind=native
op_TEST_7e381868816bff60(m,0x6eafc8,0x0u,0xffu,0x1u);
case 0x6eafca:
// guest 0x6eafca size=6 ops=2 kind=branch
return branch(0x0,0x6eaeb5,0x6eafd0,op_JNZ_2df0f7a9aa93404c(m,0x6eafca));
case 0x6eafd0:
// guest 0x6eafd0 size=1 ops=4 kind=native
op_POP_c9591e7b2ab3b66e(m,0x6eafd0,0x0u,0x4u);
case 0x6eafd1:
// guest 0x6eafd1 size=5 ops=1 kind=native
op_MOV_46a8cf8eab3aa2eb(m,0x6eafd1,0xa191d8u);
case 0x6eafd6:
// guest 0x6eafd6 size=3 ops=16 kind=native
op_ADD_8b05f39a053b78e4(m,0x6eafd6,0x1u,0x0u,0xffu);
case 0x6eafd9:
// guest 0x6eafd9 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x6eafd9,0x0u,0x4u);
case 0x6eafda:
// guest 0x6eafda size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x6eafda,0x0u,0x4u);
case 0x6eafdb:
// guest 0x6eafdb size=1 ops=3 kind=ret
return ret(m,0x6eafdb,1,0);
case 0x6eafdc:
// guest 0x6eafdc size=1 ops=4 kind=native
op_POP_c9591e7b2ab3b66e(m,0x6eafdc,0x0u,0x4u);
case 0x6eafdd:
// guest 0x6eafdd size=5 ops=1 kind=native
op_MOV_46a8cf8eab3aa2eb(m,0x6eafdd,0xa16480u);
case 0x6eafe2:
// guest 0x6eafe2 size=3 ops=16 kind=native
op_ADD_8b05f39a053b78e4(m,0x6eafe2,0x1u,0x0u,0xffu);
case 0x6eafe5:
// guest 0x6eafe5 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x6eafe5,0x0u,0x4u);
case 0x6eafe6:
// guest 0x6eafe6 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x6eafe6,0x0u,0x4u);
case 0x6eafe7:
// guest 0x6eafe7 size=1 ops=3 kind=ret
return ret(m,0x6eafe7,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
}
#include "repe_cmpsb.hpp"
#include "string_step.hpp"
#include "service.hpp"
#include "text_calls.hpp"
namespace whole {
void op_ADD_43691787b2d66d81(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_ADD_c2d7cc991ed1a436(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_ADD_e76138968083786c(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_AND_e824c6a44a68b1ba(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_CMP_999f6b5df60e36f7(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_CMP_9e66ce2055b7dacf(Client& m,u32 pc,Word p0,Word p1,Word p2);
bool op_JGE_e0d6a4655f661439(Client& m,u32 pc);
bool op_JG_bfb2e51c820b5700(Client& m,u32 pc);
bool op_JLE_bf543d85f3332a59(Client& m,u32 pc);
bool op_JNZ_5ccbdc67fb56dacb(Client& m,u32 pc);
void op_MOVZX_1c0a4895af4840dc(Client& m,u32 pc);
void op_MOVZX_42a1364afcc657b7(Client& m,u32 pc);
void op_MOV_014fcc9a98f4b89b(Client& m,u32 pc,Word p0);
void op_MOV_c3c61c2a4f4f3bce(Client& m,u32 pc,Word p0);
void op_MOV_daa0b15952a1194a(Client& m,u32 pc,Word p0);
void op_MOV_e18d9355bf5c3d7b(Client& m,u32 pc);
void op_MOV_ec86d50b6f5ec9d5(Client& m,u32 pc,Word p0);
void op_OR_0c465007dbb81ff0(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_POP_506ef794d915a21b(Client& m,u32 pc,Word p0,Word p1);
void op_POP_8e4e1da3782a558c(Client& m,u32 pc,Word p0,Word p1);
void op_POP_9a4623f05a395531(Client& m,u32 pc,Word p0,Word p1);
void op_PUSH_24b1b73aeb72c5ef(Client& m,u32 pc,Word p0);
void op_PUSH_345beaee86fc67fc(Client& m,u32 pc,Word p0);
void op_PUSH_a7e08b55719694fe(Client& m,u32 pc,Word p0);
void op_SBB_edc4dc293d41a473(Client& m,u32 pc);
void op_SETNZ_4ec6c5ddd01d0ec7(Client& m,u32 pc);
void op_SUB_4848e3d32685c71b(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_SUB_539e39bad9713a30(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_TEST_b9e48fac050b2fcc(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_TEST_c2261b5cf518534a(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_988346022badd88f(Client& m,u32 pc,Word p0,Word p1,Word p2);
Transfer orphan_0071e4f0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x71e4f0:
// guest 0x71e4f0 size=1 ops=3 kind=native
op_PUSH_24b1b73aeb72c5ef(m,0x71e4f0,0x4u);
case 0x71e4f1:
// guest 0x71e4f1 size=3 ops=3 kind=native
op_MOV_ec86d50b6f5ec9d5(m,0x71e4f1,0x8u);
case 0x71e4f4:
// guest 0x71e4f4 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x71e4f4,0x4u);
case 0x71e4f5:
// guest 0x71e4f5 size=3 ops=3 kind=native
op_MOV_014fcc9a98f4b89b(m,0x71e4f5,0xcu);
case 0x71e4f8:
// guest 0x71e4f8 size=3 ops=3 kind=native
op_MOV_c3c61c2a4f4f3bce(m,0x71e4f8,0x8u);
case 0x71e4fb:
// guest 0x71e4fb size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x71e4fb,0x0u,0xffu,0x1u);
case 0x71e4fd:
// guest 0x71e4fd size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x71e4fd,0x4u);
case 0x71e4fe:
// guest 0x71e4fe size=3 ops=3 kind=native
op_MOV_daa0b15952a1194a(m,0x71e4fe,0xcu);
case 0x71e501:
// guest 0x71e501 size=2 ops=3 kind=branch
return branch(0x0,0x71e522,0x71e503,op_JLE_bf543d85f3332a59(m,0x71e501));
case 0x71e503:
// guest 0x71e503 size=2 ops=9 kind=native
op_TEST_b9e48fac050b2fcc(m,0x71e503,0x0u,0xffu,0x1u);
case 0x71e505:
// guest 0x71e505 size=2 ops=3 kind=branch
return branch(0x0,0x71e522,0x71e507,op_JLE_bf543d85f3332a59(m,0x71e505));
case 0x71e507:
// guest 0x71e507 size=3 ops=2 kind=native
op_MOVZX_42a1364afcc657b7(m,0x71e507);
case 0x71e50a:
// guest 0x71e50a size=3 ops=2 kind=native
op_MOVZX_1c0a4895af4840dc(m,0x71e50a);
case 0x71e50d:
// guest 0x71e50d size=3 ops=9 kind=native
op_ADD_c2d7cc991ed1a436(m,0x71e50d,0x2u,0x0u,0xffu,0x1u);
case 0x71e510:
// guest 0x71e510 size=3 ops=9 kind=native
op_ADD_e76138968083786c(m,0x71e510,0x2u,0x0u,0xffu,0x1u);
case 0x71e513:
// guest 0x71e513 size=3 ops=10 kind=native
op_CMP_9e66ce2055b7dacf(m,0x71e513,0x0u,0xffu,0x1u);
case 0x71e516:
// guest 0x71e516 size=2 ops=2 kind=branch
return branch(0x0,0x71e52d,0x71e518,op_JNZ_5ccbdc67fb56dacb(m,0x71e516));
case 0x71e518:
// guest 0x71e518 size=3 ops=9 kind=native
op_SUB_4848e3d32685c71b(m,0x71e518,0x1u,0x0u,0xffu);
case 0x71e51b:
// guest 0x71e51b size=3 ops=9 kind=native
op_SUB_539e39bad9713a30(m,0x71e51b,0x1u,0x0u,0xffu);
case 0x71e51e:
// guest 0x71e51e size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x71e51e,0x0u,0xffu,0x1u);
case 0x71e520:
// guest 0x71e520 size=2 ops=4 kind=branch
return branch(0x0,0x71e503,0x71e522,op_JG_bfb2e51c820b5700(m,0x71e520));
case 0x71e522:
// guest 0x71e522 size=2 ops=10 kind=native
op_CMP_999f6b5df60e36f7(m,0x71e522,0x0u,0xffu,0x1u);
case 0x71e524:
// guest 0x71e524 size=2 ops=2 kind=branch
return branch(0x0,0x71e539,0x71e526,op_JGE_e0d6a4655f661439(m,0x71e524));
case 0x71e526:
// guest 0x71e526 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x71e526,0x0u,0x4u);
case 0x71e527:
// guest 0x71e527 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x71e527,0x0u,0x4u);
case 0x71e528:
// guest 0x71e528 size=3 ops=9 kind=native
op_OR_0c465007dbb81ff0(m,0x71e528,0x0u,0xffffffffu,0xffu,0x1u);
case 0x71e52b:
// guest 0x71e52b size=1 ops=4 kind=native
op_POP_8e4e1da3782a558c(m,0x71e52b,0x0u,0x4u);
case 0x71e52c:
// guest 0x71e52c size=1 ops=3 kind=ret
return ret(m,0x71e52c,1,0);
case 0x71e52d:
// guest 0x71e52d size=2 ops=15 kind=native
op_SBB_edc4dc293d41a473(m,0x71e52d);
case 0x71e52f:
// guest 0x71e52f size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x71e52f,0x0u,0x4u);
case 0x71e530:
// guest 0x71e530 size=3 ops=9 kind=native
op_AND_e824c6a44a68b1ba(m,0x71e530,0x0u,0xfffffffeu,0xffu,0x1u);
case 0x71e533:
// guest 0x71e533 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x71e533,0x0u,0x4u);
case 0x71e534:
// guest 0x71e534 size=3 ops=9 kind=native
op_ADD_43691787b2d66d81(m,0x71e534,0x1u,0x0u,0xffu);
case 0x71e537:
// guest 0x71e537 size=1 ops=4 kind=native
op_POP_8e4e1da3782a558c(m,0x71e537,0x0u,0x4u);
case 0x71e538:
// guest 0x71e538 size=1 ops=3 kind=ret
return ret(m,0x71e538,1,0);
case 0x71e539:
// guest 0x71e539 size=2 ops=9 kind=native
op_XOR_988346022badd88f(m,0x71e539,0x0u,0xffu,0x1u);
case 0x71e53b:
// guest 0x71e53b size=2 ops=10 kind=native
op_CMP_999f6b5df60e36f7(m,0x71e53b,0x0u,0xffu,0x1u);
case 0x71e53d:
// guest 0x71e53d size=3 ops=2 kind=native
op_SETNZ_4ec6c5ddd01d0ec7(m,0x71e53d);
case 0x71e540:
// guest 0x71e540 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x71e540,0x0u,0x4u);
case 0x71e541:
// guest 0x71e541 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x71e541,0x0u,0x4u);
case 0x71e542:
// guest 0x71e542 size=1 ops=4 kind=native
op_POP_8e4e1da3782a558c(m,0x71e542,0x0u,0x4u);
case 0x71e543:
// guest 0x71e543 size=2 ops=1 kind=native
op_MOV_e18d9355bf5c3d7b(m,0x71e543);
case 0x71e545:
// guest 0x71e545 size=1 ops=3 kind=ret
return ret(m,0x71e545,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
}
#include "repe_cmpsb.hpp"
#include "string_step.hpp"
#include "service.hpp"
#include "text_calls.hpp"
namespace whole {
void op_ADD_492368f2233764f9(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_ADD_550b8d89abd783d6(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_ADD_6a2d52ef63e760ee(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_ADD_8d5af6228f83f4c9(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_ADD_94e7023b1925d6ff(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_CMP_1cb947f9901975c1(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_CMP_51bf143df2b8c756(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_CMP_6d3bd5973e0c776a(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_CMP_78b88784b1be7364(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_CMP_fb36a5c327ba6d1d(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
bool op_JA_a99a7ce0a4a8e40b(Client& m,u32 pc);
bool op_JL_b9a283ed618e58f8(Client& m,u32 pc);
bool op_JMP_7ecfd8300118249e(Client& m,u32 pc);
bool op_JNZ_2df0f7a9aa93404c(Client& m,u32 pc);
bool op_JNZ_5ccbdc67fb56dacb(Client& m,u32 pc);
bool op_JZ_1350cc0dd448a91b(Client& m,u32 pc);
bool op_JZ_e0d8aa90cf1c04fd(Client& m,u32 pc);
void op_MOV_09b272dfea1edf70(Client& m,u32 pc);
void op_MOV_38e22eed2aabd3c6(Client& m,u32 pc);
void op_MOV_3adca3e79f96a7a9(Client& m,u32 pc,Word p0);
void op_MOV_46a8cf8eab3aa2eb(Client& m,u32 pc,Word p0);
void op_MOV_48204b22241ef6ba(Client& m,u32 pc,Word p0);
void op_MOV_4b4fc91b977cffc9(Client& m,u32 pc,Word p0);
void op_MOV_718efa4a1b08d311(Client& m,u32 pc);
void op_MOV_761ebe1786ca85de(Client& m,u32 pc,Word p0);
void op_MOV_8f21430372f5355d(Client& m,u32 pc,Word p0);
void op_MOV_92c101bcda0d9013(Client& m,u32 pc);
void op_MOV_9fae5d78a615b5cf(Client& m,u32 pc,Word p0);
void op_MOV_b02045c1af9a4dc9(Client& m,u32 pc);
void op_MOV_b6b720d43fb66ec9(Client& m,u32 pc,Word p0);
void op_MOV_b7bd14c75f7c388e(Client& m,u32 pc,Word p0);
void op_MOV_c1e3757a356c3fe9(Client& m,u32 pc);
void op_MOV_c2a7f527a5a3cda2(Client& m,u32 pc,Word p0);
void op_MOV_d54a056f93ba8540(Client& m,u32 pc,Word p0);
void op_MOV_e1111ba40a2b5f46(Client& m,u32 pc,Word p0);
void op_MOV_e1cb3f41e32d91f2(Client& m,u32 pc);
void op_MOV_e1e1a215a5f29170(Client& m,u32 pc);
void op_MOV_e82af6a75c2b6220(Client& m,u32 pc,Word p0);
void op_MOV_f23f56247146a8fe(Client& m,u32 pc,Word p0);
void op_MOV_f417114c8e63454e(Client& m,u32 pc,Word p0);
void op_MOV_f6c5af255c3b1b00(Client& m,u32 pc,Word p0);
void op_OR_0c465007dbb81ff0(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_POP_506ef794d915a21b(Client& m,u32 pc,Word p0,Word p1);
void op_POP_8e4e1da3782a558c(Client& m,u32 pc,Word p0,Word p1);
void op_POP_9a4623f05a395531(Client& m,u32 pc,Word p0,Word p1);
void op_PUSH_24b1b73aeb72c5ef(Client& m,u32 pc,Word p0);
void op_PUSH_28a7df0b9706372b(Client& m,u32 pc,Word p0,Word p1);
void op_PUSH_345beaee86fc67fc(Client& m,u32 pc,Word p0);
void op_PUSH_577c44190275928e(Client& m,u32 pc,Word p0);
void op_PUSH_8c8b9ac7ec8fb54c(Client& m,u32 pc,Word p0);
void op_PUSH_90fe3d9afa1051a6(Client& m,u32 pc,Word p0);
void op_PUSH_a7e08b55719694fe(Client& m,u32 pc,Word p0);
void op_PUSH_d0c2eb326264bb66(Client& m,u32 pc,Word p0,Word p1);
void op_SETGE_7b59bc486311b23c(Client& m,u32 pc);
void op_SETLE_341198347c4d1e83(Client& m,u32 pc);
void op_SETNZ_4ec6c5ddd01d0ec7(Client& m,u32 pc);
void op_SETZ_13cc13c1af341d42(Client& m,u32 pc);
void op_SETZ_5f5fef40aad71bb8(Client& m,u32 pc);
void op_SETZ_66ce30f687f76465(Client& m,u32 pc);
void op_TEST_3fbfece0354c46d2(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_TEST_80a15fc152d2072c(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_TEST_c2261b5cf518534a(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_0614199b9892816d(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_39df21abadd93fd7(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_988346022badd88f(Client& m,u32 pc,Word p0,Word p1,Word p2);
Transfer orphan_00720f60([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x720f60:
// guest 0x720f60 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x720f60,0x4u);
case 0x720f61:
// guest 0x720f61 size=4 ops=3 kind=native
op_MOV_b7bd14c75f7c388e(m,0x720f61,0x8u);
case 0x720f65:
// guest 0x720f65 size=3 ops=3 kind=native
op_MOV_d54a056f93ba8540(m,0x720f65,0x4u);
case 0x720f68:
// guest 0x720f68 size=5 ops=9 kind=native
op_CMP_fb36a5c327ba6d1d(m,0x720f68,0xa23b20u,0x0u,0xffu,0x1u);
case 0x720f6d:
// guest 0x720f6d size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x720f6d,0x4u);
case 0x720f6e:
// guest 0x720f6e size=2 ops=2 kind=branch
return branch(0x0,0x720f75,0x720f70,op_JNZ_5ccbdc67fb56dacb(m,0x720f6e));
case 0x720f70:
// guest 0x720f70 size=3 ops=16 kind=native
op_ADD_8d5af6228f83f4c9(m,0x720f70,0x1u,0x0u,0xffu);
case 0x720f73:
// guest 0x720f73 size=2 ops=1 kind=branch
return branch(0x0,0x720faa,0x720f75,op_JMP_7ecfd8300118249e(m,0x720f73));
case 0x720f75:
// guest 0x720f75 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x720f75,0xa23b20u,0x4u);
case 0x720f7a:
// guest 0x720f7a size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x720f7a,0x4u);
case 0x720f7b:
// guest 0x720f7b size=5 ops=3 kind=stop
return stop(0x720f7b,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",7475072,4]]],["CALL",null,[["ram",7165552,4]]]]
case 0x720f80:
// guest 0x720f80 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x720f80,0x8u,0x0u,0xffu,0x1u);
case 0x720f83:
// guest 0x720f83 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x720f83,0x0u,0xffu,0x1u);
case 0x720f85:
// guest 0x720f85 size=2 ops=2 kind=branch
return branch(0x0,0x720f98,0x720f87,op_JNZ_5ccbdc67fb56dacb(m,0x720f85));
case 0x720f87:
// guest 0x720f87 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x720f87,0x8d1dc8u,0x4u);
case 0x720f8c:
// guest 0x720f8c size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x720f8c,0x4u);
case 0x720f8d:
// guest 0x720f8d size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x720f8d,0x4u);
case 0x720f8e:
// guest 0x720f8e size=5 ops=3 kind=stop
return stop(0x720f8e,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",7475091,4]]],["CALL",null,[["ram",7471216,4]]]]
case 0x720f93:
// guest 0x720f93 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x720f93,0xcu,0x0u,0xffu,0x1u);
case 0x720f96:
// guest 0x720f96 size=2 ops=1 kind=branch
return branch(0x0,0x720fa8,0x720f98,op_JMP_7ecfd8300118249e(m,0x720f96));
case 0x720f98:
// guest 0x720f98 size=3 ops=3 kind=native
op_MOV_d54a056f93ba8540(m,0x720f98,0x8u);
case 0x720f9b:
// guest 0x720f9b size=3 ops=3 kind=native
op_MOV_f6c5af255c3b1b00(m,0x720f9b,0xcu);
case 0x720f9e:
// guest 0x720f9e size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x720f9e,0x4u);
case 0x720f9f:
// guest 0x720f9f size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x720f9f,0x4u);
case 0x720fa0:
// guest 0x720fa0 size=5 ops=3 kind=stop
return stop(0x720fa0,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",7475109,4]]],["CALL",null,[["ram",7436832,4]]]]
case 0x720fa5:
// guest 0x720fa5 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x720fa5,0x8u,0x0u,0xffu,0x1u);
case 0x720fa8:
// guest 0x720fa8 size=2 ops=1 kind=native
op_MOV_e1cb3f41e32d91f2(m,0x720fa8);
case 0x720faa:
// guest 0x720faa size=2 ops=9 kind=native
op_TEST_80a15fc152d2072c(m,0x720faa,0x0u,0xffu,0x1u);
case 0x720fac:
// guest 0x720fac size=2 ops=1 kind=branch
return branch(0x0,0x720fd2,0x720fae,op_JZ_e0d8aa90cf1c04fd(m,0x720fac));
case 0x720fae:
// guest 0x720fae size=4 ops=3 kind=native
op_MOV_3adca3e79f96a7a9(m,0x720fae,0x10u);
case 0x720fb2:
// guest 0x720fb2 size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x720fb2,0x4u);
case 0x720fb3:
// guest 0x720fb3 size=5 ops=3 kind=stop
return stop(0x720fb3,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",7475128,4]]],["CALL",null,[["ram",7472096,4]]]]
case 0x720fb8:
// guest 0x720fb8 size=2 ops=1 kind=native
op_MOV_92c101bcda0d9013(m,0x720fb8);
case 0x720fba:
// guest 0x720fba size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x720fba,0x4u,0x0u,0xffu,0x1u);
case 0x720fbd:
// guest 0x720fbd size=2 ops=9 kind=native
op_TEST_3fbfece0354c46d2(m,0x720fbd,0x0u,0xffu,0x1u);
case 0x720fbf:
// guest 0x720fbf size=2 ops=2 kind=branch
return branch(0x0,0x720fd8,0x720fc1,op_JNZ_5ccbdc67fb56dacb(m,0x720fbf));
case 0x720fc1:
// guest 0x720fc1 size=3 ops=16 kind=native
op_ADD_6a2d52ef63e760ee(m,0x720fc1,0xffffffffu,0x0u,0xffu,0x1u);
case 0x720fc4:
// guest 0x720fc4 size=2 ops=2 kind=branch
return branch(0x0,0x720fd2,0x720fc6,op_JNZ_5ccbdc67fb56dacb(m,0x720fc4));
case 0x720fc6:
// guest 0x720fc6 size=3 ops=3 kind=native
op_MOV_d54a056f93ba8540(m,0x720fc6,0x4u);
case 0x720fc9:
// guest 0x720fc9 size=3 ops=3 kind=native
op_MOV_e82af6a75c2b6220(m,0x720fc9,0x18u);
case 0x720fcc:
// guest 0x720fcc size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x720fcc,0x4u);
case 0x720fcd:
// guest 0x720fcd size=2 ops=4 kind=stop
return stop(0x720fcd,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",4,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",7475151,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x720fcf:
// guest 0x720fcf size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x720fcf,0x4u,0x0u,0xffu,0x1u);
case 0x720fd2:
// guest 0x720fd2 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x720fd2,0x0u,0x4u);
case 0x720fd3:
// guest 0x720fd3 size=3 ops=9 kind=native
op_OR_0c465007dbb81ff0(m,0x720fd3,0x0u,0xffffffffu,0xffu,0x1u);
case 0x720fd6:
// guest 0x720fd6 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x720fd6,0x0u,0x4u);
case 0x720fd7:
// guest 0x720fd7 size=1 ops=3 kind=ret
return ret(m,0x720fd7,1,0);
case 0x720fd8:
// guest 0x720fd8 size=2 ops=10 kind=native
op_CMP_1cb947f9901975c1(m,0x720fd8,0x0u,0xffu,0x1u);
case 0x720fda:
// guest 0x720fda size=2 ops=2 kind=branch
return branch(0x0,0x721003,0x720fdc,op_JNZ_5ccbdc67fb56dacb(m,0x720fda));
case 0x720fdc:
// guest 0x720fdc size=3 ops=16 kind=native
op_ADD_6a2d52ef63e760ee(m,0x720fdc,0xffffffffu,0x0u,0xffu,0x1u);
case 0x720fdf:
// guest 0x720fdf size=2 ops=2 kind=branch
return branch(0x0,0x720fed,0x720fe1,op_JNZ_5ccbdc67fb56dacb(m,0x720fdf));
case 0x720fe1:
// guest 0x720fe1 size=3 ops=3 kind=native
op_MOV_f23f56247146a8fe(m,0x720fe1,0x4u);
case 0x720fe4:
// guest 0x720fe4 size=3 ops=3 kind=native
op_MOV_48204b22241ef6ba(m,0x720fe4,0x18u);
case 0x720fe7:
// guest 0x720fe7 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x720fe7,0x4u);
case 0x720fe8:
// guest 0x720fe8 size=2 ops=4 kind=stop
return stop(0x720fe8,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",0,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",7475178,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x720fea:
// guest 0x720fea size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x720fea,0x4u,0x0u,0xffu,0x1u);
case 0x720fed:
// guest 0x720fed size=3 ops=16 kind=native
op_ADD_492368f2233764f9(m,0x720fed,0xffffffffu,0x0u,0xffu,0x1u);
case 0x720ff0:
// guest 0x720ff0 size=2 ops=2 kind=branch
return branch(0x0,0x720ffe,0x720ff2,op_JNZ_5ccbdc67fb56dacb(m,0x720ff0));
case 0x720ff2:
// guest 0x720ff2 size=3 ops=3 kind=native
op_MOV_9fae5d78a615b5cf(m,0x720ff2,0x4u);
case 0x720ff5:
// guest 0x720ff5 size=3 ops=3 kind=native
op_MOV_b6b720d43fb66ec9(m,0x720ff5,0x18u);
case 0x720ff8:
// guest 0x720ff8 size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x720ff8,0x4u);
case 0x720ff9:
// guest 0x720ff9 size=2 ops=4 kind=stop
return stop(0x720ff9,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",8,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",7475195,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x720ffb:
// guest 0x720ffb size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x720ffb,0x4u,0x0u,0xffu,0x1u);
case 0x720ffe:
// guest 0x720ffe size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x720ffe,0x0u,0x4u);
case 0x720fff:
// guest 0x720fff size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x720fff,0x0u,0xffu,0x1u);
case 0x721001:
// guest 0x721001 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x721001,0x0u,0x4u);
case 0x721002:
// guest 0x721002 size=1 ops=3 kind=ret
return ret(m,0x721002,1,0);
case 0x721003:
// guest 0x721003 size=1 ops=3 kind=native
op_PUSH_24b1b73aeb72c5ef(m,0x721003,0x4u);
case 0x721004:
// guest 0x721004 size=2 ops=1 kind=native
op_MOV_718efa4a1b08d311(m,0x721004);
case 0x721006:
// guest 0x721006 size=2 ops=1 kind=native
op_MOV_e1e1a215a5f29170(m,0x721006);
case 0x721008:
// guest 0x721008 size=5 ops=3 kind=stop
return stop(0x721008,"CALL","call-unresolved-entry"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",7475213,4]]],["CALL",null,[["ram",7464176,4]]]]
case 0x72100d:
// guest 0x72100d size=3 ops=16 kind=native
op_ADD_6a2d52ef63e760ee(m,0x72100d,0xffffffffu,0x0u,0xffu,0x1u);
case 0x721010:
// guest 0x721010 size=2 ops=1 kind=native
op_MOV_38e22eed2aabd3c6(m,0x721010);
case 0x721012:
// guest 0x721012 size=2 ops=2 kind=branch
return branch(0x0,0x721020,0x721014,op_JNZ_5ccbdc67fb56dacb(m,0x721012));
case 0x721014:
// guest 0x721014 size=3 ops=3 kind=native
op_MOV_d54a056f93ba8540(m,0x721014,0x4u);
case 0x721017:
// guest 0x721017 size=3 ops=3 kind=native
op_MOV_e82af6a75c2b6220(m,0x721017,0x18u);
case 0x72101a:
// guest 0x72101a size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x72101a,0x4u);
case 0x72101b:
// guest 0x72101b size=2 ops=4 kind=stop
return stop(0x72101b,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",4,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",7475229,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x72101d:
// guest 0x72101d size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x72101d,0x4u,0x0u,0xffu,0x1u);
case 0x721020:
// guest 0x721020 size=3 ops=16 kind=native
op_ADD_492368f2233764f9(m,0x721020,0xffffffffu,0x0u,0xffu,0x1u);
case 0x721023:
// guest 0x721023 size=2 ops=2 kind=branch
return branch(0x0,0x721031,0x721025,op_JNZ_5ccbdc67fb56dacb(m,0x721023));
case 0x721025:
// guest 0x721025 size=3 ops=3 kind=native
op_MOV_e1111ba40a2b5f46(m,0x721025,0x4u);
case 0x721028:
// guest 0x721028 size=3 ops=3 kind=native
op_MOV_48204b22241ef6ba(m,0x721028,0x18u);
case 0x72102b:
// guest 0x72102b size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x72102b,0x4u);
case 0x72102c:
// guest 0x72102c size=2 ops=4 kind=stop
return stop(0x72102c,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",0,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",7475246,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x72102e:
// guest 0x72102e size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x72102e,0x4u,0x0u,0xffu,0x1u);
case 0x721031:
// guest 0x721031 size=2 ops=1 kind=native
op_MOV_09b272dfea1edf70(m,0x721031);
case 0x721033:
// guest 0x721033 size=1 ops=4 kind=native
op_POP_8e4e1da3782a558c(m,0x721033,0x0u,0x4u);
case 0x721034:
// guest 0x721034 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x721034,0x0u,0x4u);
case 0x721035:
// guest 0x721035 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x721035,0x0u,0x4u);
case 0x721036:
// guest 0x721036 size=1 ops=3 kind=ret
return ret(m,0x721036,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_00721040([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x721040:
// guest 0x721040 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x721040,0x8u);
case 0x721044:
// guest 0x721044 size=4 ops=3 kind=native
op_MOV_761ebe1786ca85de(m,0x721044,0x4u);
case 0x721048:
// guest 0x721048 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x721048,0x4u);
case 0x721049:
// guest 0x721049 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x721049,0x4u);
case 0x72104a:
// guest 0x72104a size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x72104a,0x4u);
case 0x72104b:
// guest 0x72104b size=5 ops=3 kind=stop
return stop(0x72104b,"CALL","call-unresolved-entry"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",7475280,4]]],["CALL",null,[["ram",7475040,4]]]]
case 0x721050:
// guest 0x721050 size=2 ops=1 kind=native
op_MOV_e1cb3f41e32d91f2(m,0x721050);
case 0x721052:
// guest 0x721052 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x721052,0x8u,0x0u,0xffu,0x1u);
case 0x721055:
// guest 0x721055 size=3 ops=10 kind=native
op_CMP_51bf143df2b8c756(m,0x721055,0xffffffffu,0x0u,0xffu,0x1u);
case 0x721058:
// guest 0x721058 size=6 ops=2 kind=branch
return branch(0x0,0x7210f2,0x72105e,op_JNZ_2df0f7a9aa93404c(m,0x721058));
case 0x72105e:
// guest 0x72105e size=5 ops=3 kind=stop
return stop(0x72105e,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",7475299,4]]],["CALL",null,[["ram",7212992,4]]]]
case 0x721063:
// guest 0x721063 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x721063,0x0u,0xffu,0x1u);
case 0x721065:
// guest 0x721065 size=6 ops=1 kind=branch
return branch(0x0,0x7210f2,0x72106b,op_JZ_1350cc0dd448a91b(m,0x721065));
case 0x72106b:
// guest 0x72106b size=6 ops=1 kind=native
op_MOV_8f21430372f5355d(m,0x72106b,0xa16b7cu);
case 0x721071:
// guest 0x721071 size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x721071,0x4u);
case 0x721072:
// guest 0x721072 size=5 ops=3 kind=stop
return stop(0x721072,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",7475319,4]]],["CALL",null,[["ram",7213328,4]]]]
case 0x721077:
// guest 0x721077 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x721077,0x4u,0x0u,0xffu,0x1u);
case 0x72107a:
// guest 0x72107a size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x72107a,0x0u,0xffu,0x1u);
case 0x72107c:
// guest 0x72107c size=2 ops=1 kind=branch
return branch(0x0,0x721091,0x72107e,op_JZ_e0d8aa90cf1c04fd(m,0x72107c));
case 0x72107e:
// guest 0x72107e size=5 ops=3 kind=stop
return stop(0x72107e,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",7475331,4]]],["CALL",null,[["ram",7213408,4]]]]
case 0x721083:
// guest 0x721083 size=7 ops=9 kind=native
op_ADD_94e7023b1925d6ff(m,0x721083,0xa16480u,0x1u,0x0u,0xffu);
case 0x72108a:
// guest 0x72108a size=5 ops=1 kind=native
op_MOV_46a8cf8eab3aa2eb(m,0x72108a,0xa16480u);
case 0x72108f:
// guest 0x72108f size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x72108f,0x0u,0x4u);
case 0x721090:
// guest 0x721090 size=1 ops=3 kind=ret
return ret(m,0x721090,1,0);
case 0x721091:
// guest 0x721091 size=4 ops=3 kind=native
op_MOV_b7bd14c75f7c388e(m,0x721091,0x10u);
case 0x721095:
// guest 0x721095 size=3 ops=10 kind=native
op_CMP_51bf143df2b8c756(m,0x721095,0x2u,0x0u,0xffu,0x1u);
case 0x721098:
// guest 0x721098 size=2 ops=1 kind=branch
return branch(0x0,0x7210a3,0x72109a,op_JZ_e0d8aa90cf1c04fd(m,0x721098));
case 0x72109a:
// guest 0x72109a size=3 ops=10 kind=native
op_CMP_51bf143df2b8c756(m,0x72109a,0x3u,0x0u,0xffu,0x1u);
case 0x72109d:
// guest 0x72109d size=2 ops=1 kind=branch
return branch(0x0,0x7210a3,0x72109f,op_JZ_e0d8aa90cf1c04fd(m,0x72109d));
case 0x72109f:
// guest 0x72109f size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x72109f,0x0u,0xffu,0x1u);
case 0x7210a1:
// guest 0x7210a1 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x7210a1,0x0u,0x4u);
case 0x7210a2:
// guest 0x7210a2 size=1 ops=3 kind=ret
return ret(m,0x7210a2,1,0);
case 0x7210a3:
// guest 0x7210a3 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x7210a3,0xa18044u);
case 0x7210a8:
// guest 0x7210a8 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x7210a8,0x4u);
case 0x7210a9:
// guest 0x7210a9 size=5 ops=3 kind=stop
return stop(0x7210a9,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",7475374,4]]],["CALL",null,[["ram",7213328,4]]]]
case 0x7210ae:
// guest 0x7210ae size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x7210ae,0x4u,0x0u,0xffu,0x1u);
case 0x7210b1:
// guest 0x7210b1 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x7210b1,0x0u,0xffu,0x1u);
case 0x7210b3:
// guest 0x7210b3 size=2 ops=1 kind=branch
return branch(0x0,0x72109f,0x7210b5,op_JZ_e0d8aa90cf1c04fd(m,0x7210b3));
case 0x7210b5:
// guest 0x7210b5 size=5 ops=3 kind=stop
return stop(0x7210b5,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",7475386,4]]],["CALL",null,[["ram",7213408,4]]]]
case 0x7210ba:
// guest 0x7210ba size=3 ops=10 kind=native
op_CMP_51bf143df2b8c756(m,0x7210ba,0x2u,0x0u,0xffu,0x1u);
case 0x7210bd:
// guest 0x7210bd size=5 ops=1 kind=native
op_MOV_46a8cf8eab3aa2eb(m,0x7210bd,0x8d9a50u);
case 0x7210c2:
// guest 0x7210c2 size=2 ops=1 kind=branch
return branch(0x0,0x7210c9,0x7210c4,op_JZ_e0d8aa90cf1c04fd(m,0x7210c2));
case 0x7210c4:
// guest 0x7210c4 size=5 ops=1 kind=native
op_MOV_46a8cf8eab3aa2eb(m,0x7210c4,0x8d99e0u);
case 0x7210c9:
// guest 0x7210c9 size=6 ops=1 kind=native
op_MOV_4b4fc91b977cffc9(m,0x7210c9,0xa18eccu);
case 0x7210cf:
// guest 0x7210cf size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x7210cf,0x1u,0x4u);
case 0x7210d1:
// guest 0x7210d1 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x7210d1,0x4u);
case 0x7210d2:
// guest 0x7210d2 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x7210d2,0x4u);
case 0x7210d3:
// guest 0x7210d3 size=5 ops=3 kind=stop
return stop(0x7210d3,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",7475416,4]]],["CALL",null,[["ram",7215472,4]]]]
case 0x7210d8:
// guest 0x7210d8 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x7210d8,0xcu,0x0u,0xffu,0x1u);
case 0x7210db:
// guest 0x7210db size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x7210db,0x0u,0xffu,0x1u);
case 0x7210dd:
// guest 0x7210dd size=2 ops=2 kind=branch
return branch(0x0,0x72109f,0x7210df,op_JL_b9a283ed618e58f8(m,0x7210dd));
case 0x7210df:
// guest 0x7210df size=2 ops=9 kind=native
op_XOR_39df21abadd93fd7(m,0x7210df,0x0u,0xffu,0x1u);
case 0x7210e1:
// guest 0x7210e1 size=3 ops=10 kind=native
op_CMP_51bf143df2b8c756(m,0x7210e1,0x3u,0x0u,0xffu,0x1u);
case 0x7210e4:
// guest 0x7210e4 size=3 ops=1 kind=native
op_SETZ_66ce30f687f76465(m,0x7210e4);
case 0x7210e7:
// guest 0x7210e7 size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x7210e7,0x4u);
case 0x7210e8:
// guest 0x7210e8 size=5 ops=3 kind=stop
return stop(0x7210e8,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",7475437,4]]],["CALL",null,[["ram",7230304,4]]]]
case 0x7210ed:
// guest 0x7210ed size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x7210ed,0x4u,0x0u,0xffu,0x1u);
case 0x7210f0:
// guest 0x7210f0 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x7210f0,0x0u,0x4u);
case 0x7210f1:
// guest 0x7210f1 size=1 ops=3 kind=ret
return ret(m,0x7210f1,1,0);
case 0x7210f2:
// guest 0x7210f2 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x7210f2,0x10u);
case 0x7210f6:
// guest 0x7210f6 size=3 ops=10 kind=native
op_CMP_78b88784b1be7364(m,0x7210f6,0x5u,0x0u,0xffu,0x1u);
case 0x7210f9:
// guest 0x7210f9 size=2 ops=3 kind=branch
return branch(0x0,0x721171,0x7210fb,op_JA_a99a7ce0a4a8e40b(m,0x7210f9));
case 0x7210fb:
// guest 0x7210fb size=7 ops=4 kind=stop
return stop(0x7210fb,"JMP","indirect-or-local-branch"); // [["INT_MULT",["unique",27904,4],[["register",0,4],["const",4,4]]],["INT_ADD",["unique",28416,4],[["const",7475580,4],["unique",27904,4]]],["LOAD",["unique",94720,4],[["space","ram",0],["unique",28416,4]]],["BRANCHIND",null,[["unique",94720,4]]]]
case 0x721102:
// guest 0x721102 size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x721102,0x0u,0xffu,0x1u);
case 0x721104:
// guest 0x721104 size=2 ops=9 kind=native
op_TEST_80a15fc152d2072c(m,0x721104,0x0u,0xffu,0x1u);
case 0x721106:
// guest 0x721106 size=3 ops=1 kind=native
op_SETZ_5f5fef40aad71bb8(m,0x721106);
case 0x721109:
// guest 0x721109 size=2 ops=1 kind=native
op_MOV_e1cb3f41e32d91f2(m,0x721109);
case 0x72110b:
// guest 0x72110b size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x72110b,0x4u);
case 0x72110c:
// guest 0x72110c size=5 ops=3 kind=stop
return stop(0x72110c,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",7475473,4]]],["CALL",null,[["ram",7230304,4]]]]
case 0x721111:
// guest 0x721111 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x721111,0x4u,0x0u,0xffu,0x1u);
case 0x721114:
// guest 0x721114 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x721114,0x0u,0x4u);
case 0x721115:
// guest 0x721115 size=1 ops=3 kind=ret
return ret(m,0x721115,1,0);
case 0x721116:
// guest 0x721116 size=2 ops=9 kind=native
op_XOR_988346022badd88f(m,0x721116,0x0u,0xffu,0x1u);
case 0x721118:
// guest 0x721118 size=2 ops=9 kind=native
op_TEST_80a15fc152d2072c(m,0x721118,0x0u,0xffu,0x1u);
case 0x72111a:
// guest 0x72111a size=3 ops=2 kind=native
op_SETNZ_4ec6c5ddd01d0ec7(m,0x72111a);
case 0x72111d:
// guest 0x72111d size=2 ops=1 kind=native
op_MOV_c1e3757a356c3fe9(m,0x72111d);
case 0x72111f:
// guest 0x72111f size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x72111f,0x4u);
case 0x721120:
// guest 0x721120 size=5 ops=3 kind=stop
return stop(0x721120,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",7475493,4]]],["CALL",null,[["ram",7230304,4]]]]
case 0x721125:
// guest 0x721125 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x721125,0x4u,0x0u,0xffu,0x1u);
case 0x721128:
// guest 0x721128 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x721128,0x0u,0x4u);
case 0x721129:
// guest 0x721129 size=1 ops=3 kind=ret
return ret(m,0x721129,1,0);
case 0x72112a:
// guest 0x72112a size=2 ops=9 kind=native
op_XOR_39df21abadd93fd7(m,0x72112a,0x0u,0xffu,0x1u);
case 0x72112c:
// guest 0x72112c size=2 ops=9 kind=native
op_TEST_80a15fc152d2072c(m,0x72112c,0x0u,0xffu,0x1u);
case 0x72112e:
// guest 0x72112e size=3 ops=3 kind=native
op_SETLE_341198347c4d1e83(m,0x72112e);
case 0x721131:
// guest 0x721131 size=2 ops=1 kind=native
op_MOV_b02045c1af9a4dc9(m,0x721131);
case 0x721133:
// guest 0x721133 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x721133,0x4u);
case 0x721134:
// guest 0x721134 size=5 ops=3 kind=stop
return stop(0x721134,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",7475513,4]]],["CALL",null,[["ram",7230304,4]]]]
case 0x721139:
// guest 0x721139 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x721139,0x4u,0x0u,0xffu,0x1u);
case 0x72113c:
// guest 0x72113c size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x72113c,0x0u,0x4u);
case 0x72113d:
// guest 0x72113d size=1 ops=3 kind=ret
return ret(m,0x72113d,1,0);
case 0x72113e:
// guest 0x72113e size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x72113e,0x0u,0xffu,0x1u);
case 0x721140:
// guest 0x721140 size=2 ops=9 kind=native
op_TEST_80a15fc152d2072c(m,0x721140,0x0u,0xffu,0x1u);
case 0x721142:
// guest 0x721142 size=3 ops=2 kind=native
op_SETGE_7b59bc486311b23c(m,0x721142);
case 0x721145:
// guest 0x721145 size=2 ops=1 kind=native
op_MOV_e1cb3f41e32d91f2(m,0x721145);
case 0x721147:
// guest 0x721147 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x721147,0x4u);
case 0x721148:
// guest 0x721148 size=5 ops=3 kind=stop
return stop(0x721148,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",7475533,4]]],["CALL",null,[["ram",7230304,4]]]]
case 0x72114d:
// guest 0x72114d size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x72114d,0x4u,0x0u,0xffu,0x1u);
case 0x721150:
// guest 0x721150 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x721150,0x0u,0x4u);
case 0x721151:
// guest 0x721151 size=1 ops=3 kind=ret
return ret(m,0x721151,1,0);
case 0x721152:
// guest 0x721152 size=2 ops=9 kind=native
op_XOR_988346022badd88f(m,0x721152,0x0u,0xffu,0x1u);
case 0x721154:
// guest 0x721154 size=3 ops=10 kind=native
op_CMP_51bf143df2b8c756(m,0x721154,0xffffffffu,0x0u,0xffu,0x1u);
case 0x721157:
// guest 0x721157 size=3 ops=1 kind=native
op_SETZ_13cc13c1af341d42(m,0x721157);
case 0x72115a:
// guest 0x72115a size=2 ops=1 kind=native
op_MOV_c1e3757a356c3fe9(m,0x72115a);
case 0x72115c:
// guest 0x72115c size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x72115c,0x4u);
case 0x72115d:
// guest 0x72115d size=5 ops=3 kind=stop
return stop(0x72115d,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",7475554,4]]],["CALL",null,[["ram",7230304,4]]]]
case 0x721162:
// guest 0x721162 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x721162,0x4u,0x0u,0xffu,0x1u);
case 0x721165:
// guest 0x721165 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x721165,0x0u,0x4u);
case 0x721166:
// guest 0x721166 size=1 ops=3 kind=ret
return ret(m,0x721166,1,0);
case 0x721167:
// guest 0x721167 size=2 ops=9 kind=native
op_XOR_39df21abadd93fd7(m,0x721167,0x0u,0xffu,0x1u);
case 0x721169:
// guest 0x721169 size=3 ops=10 kind=native
op_CMP_6d3bd5973e0c776a(m,0x721169,0x1u,0x0u,0xffu);
case 0x72116c:
// guest 0x72116c size=3 ops=1 kind=native
op_SETZ_66ce30f687f76465(m,0x72116c);
case 0x72116f:
// guest 0x72116f size=2 ops=1 kind=native
op_MOV_b02045c1af9a4dc9(m,0x72116f);
case 0x721171:
// guest 0x721171 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x721171,0x4u);
case 0x721172:
// guest 0x721172 size=5 ops=3 kind=stop
return stop(0x721172,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",7475575,4]]],["CALL",null,[["ram",7230304,4]]]]
case 0x721177:
// guest 0x721177 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x721177,0x4u,0x0u,0xffu,0x1u);
case 0x72117a:
// guest 0x72117a size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x72117a,0x0u,0x4u);
case 0x72117b:
// guest 0x72117b size=1 ops=3 kind=ret
return ret(m,0x72117b,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
}
#include "header_access.hpp"
#include "cpu_view.hpp"
#include "scalar_service.hpp"
#include "carry_ops.hpp"
#include "integer_rotate.hpp"
#include "double_shift.hpp"
#include "float_convert.hpp"
#include "wide_integer.hpp"
#include "conditional_move.hpp"
#include "window_store.hpp"
#include "string_step.hpp"
#include "packed_move.hpp"
#include "carry_ring.hpp"
#include "locked_word.hpp"
#include "scan_swap.hpp"
#include "time_stamp.hpp"
#include "trunc_double.hpp"
#include "packed_math.hpp"
#include "compare_service.hpp"
#include "lahf.hpp"
namespace whole {
void op_ADD_00c48db8c652a709(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    s.set_flag(512,carry(s.reg(4,4),p0,32));
    s.set_flag(516,((s.reg(4,4)^p0^(s.reg(4,4)+p0))>>4)&1);
    s.set_flag(523,scarry(s.reg(4,4),p0,32));
    s.put(4,4,add(s.reg(4,4),p0,32));
    s.set_flag(519,sless(s.reg(4,4),p1,32));
    s.set_flag(518,equal(s.reg(4,4),p1,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(4,4),p2,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p3,8);
    s.set_flag(514,equal(t7,p1,8));
    s.retire();
}
void op_ADD_0922b7e465ff656a(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    s.set_flag(512,carry(s.reg(8,4),p0,32));
    s.set_flag(516,((s.reg(8,4)^p0^(s.reg(8,4)+p0))>>4)&1);
    s.set_flag(523,scarry(s.reg(8,4),p0,32));
    s.put(8,4,add(s.reg(8,4),p0,32));
    s.set_flag(519,sless(s.reg(8,4),p1,32));
    s.set_flag(518,equal(s.reg(8,4),p1,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(8,4),p2,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p0,8);
    s.set_flag(514,equal(t7,p1,8));
    s.retire();
}
bool op_JLE_07be9b48cb492530(Client& m,u32 pc) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
    [[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
    const bool taken=t1!=0;
    s.retire();
    return taken;
}
bool op_JL_0882baa9e0dbd27f(Client& m,u32 pc) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
    const bool taken=t0!=0;
    s.retire();
    return taken;
}
void op_MOVZX_0162fbc453a09c56(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(4,4),1);
    s.put(4,4,zext(t0,8,32));
    s.retire();
}
void op_MOV_014fcc9a98f4b89b(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(24,4,t1);
    s.retire();
}
void op_MOV_09b272dfea1edf70(Client& m,u32 pc) {
    Step s(m,pc,2);
    s.put(0,4,s.reg(12,4));
    s.retire();
}
void op_OR_0c465007dbb81ff0(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(0,4,p1);
    s.set_flag(519,sless(s.reg(0,4),p0,32));
    s.set_flag(518,equal(s.reg(0,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(0,4),p2,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p3,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_XOR_0614199b9892816d(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(0,4,Word{0});
    s.set_flag(519,sless(s.reg(0,4),p0,32));
    s.set_flag(518,equal(s.reg(0,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
}
#include "header_access.hpp"
#include "cpu_view.hpp"
#include "scalar_service.hpp"
#include "carry_ops.hpp"
#include "integer_rotate.hpp"
#include "double_shift.hpp"
#include "float_convert.hpp"
#include "wide_integer.hpp"
#include "conditional_move.hpp"
#include "window_store.hpp"
#include "string_step.hpp"
#include "packed_move.hpp"
#include "carry_ring.hpp"
#include "locked_word.hpp"
#include "scan_swap.hpp"
#include "time_stamp.hpp"
#include "trunc_double.hpp"
#include "packed_math.hpp"
#include "compare_service.hpp"
#include "lahf.hpp"
namespace whole {
void op_CMP_1cb947f9901975c1(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(24,4);
    s.set_flag(512,less(s.reg(28,4),t0,32));
    s.set_flag(516,((s.reg(28,4)^t0^(s.reg(28,4)-t0))>>4)&1);
    s.set_flag(523,sborrow(s.reg(28,4),t0,32));
    [[maybe_unused]] const Word t3=sub(s.reg(28,4),t0,32);
    s.set_flag(519,sless(t3,p0,32));
    s.set_flag(518,equal(t3,p0,32));
    [[maybe_unused]] const Word t6=bit_and(t3,p1,32);
    [[maybe_unused]] const Word t7=popcount(t6,32);
    [[maybe_unused]] const Word t8=bit_and(t7,p2,8);
    s.set_flag(514,equal(t8,p0,8));
    s.retire();
}
bool op_JA_188fd9b28d02ef9b(Client& m,u32 pc) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
    [[maybe_unused]] const Word t1=bool_negate(t0);
    const bool taken=t1!=0;
    s.retire();
    return taken;
}
bool op_JZ_1350cc0dd448a91b(Client& m,u32 pc) {
    Step s(m,pc,6);
    const bool taken=s.flag(518)!=0;
    s.retire();
    return taken;
}
void op_MOVZX_1c0a4895af4840dc(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(28,4),2);
    s.put(8,4,zext(t0,16,32));
    s.retire();
}
void op_POP_14fcfe732448b21f(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,1);
    [[maybe_unused]] const Word t0=p0;
    [[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
    s.put(16,4,add(s.reg(16,4),p1,32));
    s.put(4,4,t1);
    s.retire();
}
void op_SETZ_13cc13c1af341d42(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.put(4,1,s.flag(518));
    s.retire();
}
}
#include "header_access.hpp"
#include "cpu_view.hpp"
#include "scalar_service.hpp"
#include "carry_ops.hpp"
#include "integer_rotate.hpp"
#include "double_shift.hpp"
#include "float_convert.hpp"
#include "wide_integer.hpp"
#include "conditional_move.hpp"
#include "window_store.hpp"
#include "string_step.hpp"
#include "packed_move.hpp"
#include "carry_ring.hpp"
#include "locked_word.hpp"
#include "scan_swap.hpp"
#include "time_stamp.hpp"
#include "trunc_double.hpp"
#include "packed_math.hpp"
#include "compare_service.hpp"
#include "lahf.hpp"
namespace whole {
void op_ADD_2d4fe9db3b8a8907(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    s.set_flag(512,carry(s.reg(16,4),p0,32));
    s.set_flag(516,((s.reg(16,4)^p0^(s.reg(16,4)+p0))>>4)&1);
    s.set_flag(523,scarry(s.reg(16,4),p0,32));
    s.put(16,4,add(s.reg(16,4),p0,32));
    s.set_flag(519,sless(s.reg(16,4),p1,32));
    s.set_flag(518,equal(s.reg(16,4),p1,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(16,4),p2,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p3,8);
    s.set_flag(514,equal(t7,p1,8));
    s.retire();
}
void op_CMP_267a8fc39579da83(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    s.set_flag(512,less(s.reg(0,2),p0,16));
    s.set_flag(516,((s.reg(0,2)^p0^(s.reg(0,2)-p0))>>4)&1);
    s.set_flag(523,sborrow(s.reg(0,2),p0,16));
    [[maybe_unused]] const Word t2=sub(s.reg(0,2),p0,16);
    s.set_flag(519,sless(t2,p1,16));
    s.set_flag(518,equal(t2,p1,16));
    [[maybe_unused]] const Word t5=bit_and(t2,p2,16);
    [[maybe_unused]] const Word t6=popcount(t5,16);
    [[maybe_unused]] const Word t7=bit_and(t6,p3,8);
    s.set_flag(514,equal(t7,p1,8));
    s.retire();
}
bool op_JNZ_2df0f7a9aa93404c(Client& m,u32 pc) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=bool_negate(s.flag(518));
    const bool taken=t0!=0;
    s.retire();
    return taken;
}
void op_LEA_27075209a959d53a(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    s.put(0,4,t0);
    s.retire();
}
void op_LEA_2d8411013a7e72a3(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    s.put(4,4,t0);
    s.retire();
}
void op_MOV_2df85366f2406796(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(8,4),4);
    s.put(24,4,t0);
    s.retire();
}
void op_PUSH_24b1b73aeb72c5ef(Client& m,u32 pc,Word p0) {
    Step s(m,pc,1);
    [[maybe_unused]] const Word t0=s.reg(12,4);
    s.put(16,4,sub(s.reg(16,4),p0,32));
    s.store(s.reg(16,4),4,t0);
    s.retire();
}
void op_PUSH_28a7df0b9706372b(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=p0;
    s.put(16,4,sub(s.reg(16,4),p1,32));
    s.store(s.reg(16,4),4,t0);
    s.retire();
}
void op_SUB_2188b87ca02fdbf3(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    s.set_flag(512,less(s.reg(0,4),p0,32));
    s.set_flag(516,((s.reg(0,4)^p0^(s.reg(0,4)-p0))>>4)&1);
    s.set_flag(523,sborrow(s.reg(0,4),p0,32));
    s.put(0,4,sub(s.reg(0,4),p0,32));
    s.set_flag(519,sless(s.reg(0,4),p1,32));
    s.set_flag(518,equal(s.reg(0,4),p1,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(0,4),p2,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p3,8);
    s.set_flag(514,equal(t7,p1,8));
    s.retire();
}
void op_SUB_2561b2954ae85d00(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.set_flag(512,less(s.reg(0,4),t1,32));
    s.set_flag(516,((s.reg(0,4)^t1^(s.reg(0,4)-t1))>>4)&1);
    s.set_flag(523,sborrow(s.reg(0,4),t1,32));
    s.put(0,4,sub(s.reg(0,4),t1,32));
    s.set_flag(519,sless(s.reg(0,4),p1,32));
    s.set_flag(518,equal(s.reg(0,4),p1,32));
    [[maybe_unused]] const Word t7=bit_and(s.reg(0,4),p2,32);
    [[maybe_unused]] const Word t8=popcount(t7,32);
    [[maybe_unused]] const Word t9=bit_and(t8,p3,8);
    s.set_flag(514,equal(t9,p1,8));
    s.retire();
}
void op_SUB_2f3af65d39c81a96(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,less(s.reg(4,4),s.reg(28,4),32));
    s.set_flag(516,((s.reg(4,4)^s.reg(28,4)^(s.reg(4,4)-s.reg(28,4)))>>4)&1);
    s.set_flag(523,sborrow(s.reg(4,4),s.reg(28,4),32));
    s.put(4,4,sub(s.reg(4,4),s.reg(28,4),32));
    s.set_flag(519,sless(s.reg(4,4),p0,32));
    s.set_flag(518,equal(s.reg(4,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.retire();
}
}
#include "header_access.hpp"
#include "cpu_view.hpp"
#include "scalar_service.hpp"
#include "carry_ops.hpp"
#include "integer_rotate.hpp"
#include "double_shift.hpp"
#include "float_convert.hpp"
#include "wide_integer.hpp"
#include "conditional_move.hpp"
#include "window_store.hpp"
#include "string_step.hpp"
#include "packed_move.hpp"
#include "carry_ring.hpp"
#include "locked_word.hpp"
#include "scan_swap.hpp"
#include "time_stamp.hpp"
#include "trunc_double.hpp"
#include "packed_math.hpp"
#include "compare_service.hpp"
#include "lahf.hpp"
namespace whole {
void op_CMP_3bf748c3afe78711(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(0,4);
    s.set_flag(512,less(s.reg(28,4),t0,32));
    s.set_flag(516,((s.reg(28,4)^t0^(s.reg(28,4)-t0))>>4)&1);
    s.set_flag(523,sborrow(s.reg(28,4),t0,32));
    [[maybe_unused]] const Word t3=sub(s.reg(28,4),t0,32);
    s.set_flag(519,sless(t3,p0,32));
    s.set_flag(518,equal(t3,p0,32));
    [[maybe_unused]] const Word t6=bit_and(t3,p1,32);
    [[maybe_unused]] const Word t7=popcount(t6,32);
    [[maybe_unused]] const Word t8=bit_and(t7,p2,8);
    s.set_flag(514,equal(t8,p0,8));
    s.retire();
}
void op_MOV_330605df17b1ef73(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(8,4,t1);
    s.retire();
}
void op_MOV_3568e6868c833cbd(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(12,4,t1);
    s.retire();
}
void op_MOV_38e22eed2aabd3c6(Client& m,u32 pc) {
    Step s(m,pc,2);
    s.put(12,4,s.reg(0,4));
    s.retire();
}
void op_MOV_3adca3e79f96a7a9(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(8,4,t1);
    s.retire();
}
void op_MOV_3f6cc9b39350daeb(Client& m,u32 pc) {
    Step s(m,pc,2);
    s.put(4,4,s.reg(8,4));
    s.retire();
}
void op_MOV_3fe2a396a45b4941(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(0,4,t1);
    s.retire();
}
void op_PUSH_345beaee86fc67fc(Client& m,u32 pc,Word p0) {
    Step s(m,pc,1);
    [[maybe_unused]] const Word t0=s.reg(28,4);
    s.put(16,4,sub(s.reg(16,4),p0,32));
    s.store(s.reg(16,4),4,t0);
    s.retire();
}
void op_SETLE_341198347c4d1e83(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
    [[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
    s.put(8,1,t1);
    s.retire();
}
void op_TEST_3fbfece0354c46d2(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    [[maybe_unused]] const Word t2=bit_and(s.reg(28,4),s.reg(28,4),32);
    s.set_flag(519,sless(t2,p0,32));
    s.set_flag(518,equal(t2,p0,32));
    [[maybe_unused]] const Word t5=bit_and(t2,p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_XOR_39df21abadd93fd7(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(8,4,Word{0});
    s.set_flag(519,sless(s.reg(8,4),p0,32));
    s.set_flag(518,equal(s.reg(8,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
}
#include "header_access.hpp"
#include "cpu_view.hpp"
#include "scalar_service.hpp"
#include "carry_ops.hpp"
#include "integer_rotate.hpp"
#include "double_shift.hpp"
#include "float_convert.hpp"
#include "wide_integer.hpp"
#include "conditional_move.hpp"
#include "window_store.hpp"
#include "string_step.hpp"
#include "packed_move.hpp"
#include "carry_ring.hpp"
#include "locked_word.hpp"
#include "scan_swap.hpp"
#include "time_stamp.hpp"
#include "trunc_double.hpp"
#include "packed_math.hpp"
#include "compare_service.hpp"
#include "lahf.hpp"
namespace whole {
void op_ADD_43691787b2d66d81(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    s.set_flag(512,carry(s.reg(0,4),p0,32));
    s.set_flag(516,((s.reg(0,4)^p0^(s.reg(0,4)+p0))>>4)&1);
    s.set_flag(523,scarry(s.reg(0,4),p0,32));
    s.put(0,4,add(s.reg(0,4),p0,32));
    s.set_flag(519,sless(s.reg(0,4),p1,32));
    s.set_flag(518,equal(s.reg(0,4),p1,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(0,4),p2,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p0,8);
    s.set_flag(514,equal(t7,p1,8));
    s.retire();
}
void op_ADD_492368f2233764f9(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(28,4),4);
    s.set_flag(512,carry(t0,p0,32));
    s.set_flag(516,((t0^p0^(t0+p0))>>4)&1);
    s.set_flag(523,scarry(t0,p0,32));
    [[maybe_unused]] const Word t3=add(t0,p0,32);
    s.store(s.reg(28,4),4,t3);
    [[maybe_unused]] const Word t5=s.load(s.reg(28,4),4);
    s.set_flag(519,sless(t5,p1,32));
    s.set_flag(518,equal(t5,p1,32));
    [[maybe_unused]] const Word t8=bit_and(t5,p2,32);
    [[maybe_unused]] const Word t9=popcount(t8,32);
    [[maybe_unused]] const Word t10=bit_and(t9,p3,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
void op_CMP_4c064ebb3d766765(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(20,4);
    s.set_flag(512,less(s.reg(28,4),t0,32));
    s.set_flag(516,((s.reg(28,4)^t0^(s.reg(28,4)-t0))>>4)&1);
    s.set_flag(523,sborrow(s.reg(28,4),t0,32));
    [[maybe_unused]] const Word t3=sub(s.reg(28,4),t0,32);
    s.set_flag(519,sless(t3,p0,32));
    s.set_flag(518,equal(t3,p0,32));
    [[maybe_unused]] const Word t6=bit_and(t3,p1,32);
    [[maybe_unused]] const Word t7=popcount(t6,32);
    [[maybe_unused]] const Word t8=bit_and(t7,p2,8);
    s.set_flag(514,equal(t8,p0,8));
    s.retire();
}
void op_MOVZX_42a1364afcc657b7(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(24,4),2);
    s.put(4,4,zext(t0,16,32));
    s.retire();
}
void op_MOV_40b71dfd3ff84077(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(4,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(24,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(8,4,t3);
    s.retire();
}
void op_MOV_46a8cf8eab3aa2eb(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    s.put(0,4,p0);
    s.retire();
}
void op_MOV_47a61381c6e2c7a2(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(4,4,t1);
    s.retire();
}
void op_MOV_48204b22241ef6ba(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(0,4,t1);
    s.retire();
}
void op_MOV_4b4fc91b977cffc9(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    s.put(4,4,s.load(p0,4));
    s.retire();
}
void op_MOV_4b8af268fe786715(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(0,4,t2);
    s.retire();
}
void op_SETNZ_4ec6c5ddd01d0ec7(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=bool_negate(s.flag(518));
    s.put(4,1,t0);
    s.retire();
}
void op_SUB_4848e3d32685c71b(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    s.set_flag(512,less(s.reg(0,4),p0,32));
    s.set_flag(516,((s.reg(0,4)^p0^(s.reg(0,4)-p0))>>4)&1);
    s.set_flag(523,sborrow(s.reg(0,4),p0,32));
    s.put(0,4,sub(s.reg(0,4),p0,32));
    s.set_flag(519,sless(s.reg(0,4),p1,32));
    s.set_flag(518,equal(s.reg(0,4),p1,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(0,4),p2,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p0,8);
    s.set_flag(514,equal(t7,p1,8));
    s.retire();
}
}
#include "header_access.hpp"
#include "cpu_view.hpp"
#include "scalar_service.hpp"
#include "carry_ops.hpp"
#include "integer_rotate.hpp"
#include "double_shift.hpp"
#include "float_convert.hpp"
#include "wide_integer.hpp"
#include "conditional_move.hpp"
#include "window_store.hpp"
#include "string_step.hpp"
#include "packed_move.hpp"
#include "carry_ring.hpp"
#include "locked_word.hpp"
#include "scan_swap.hpp"
#include "time_stamp.hpp"
#include "trunc_double.hpp"
#include "packed_math.hpp"
#include "compare_service.hpp"
#include "lahf.hpp"
namespace whole {
void op_ADD_550b8d89abd783d6(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    s.set_flag(512,carry(s.reg(16,4),p0,32));
    s.set_flag(516,((s.reg(16,4)^p0^(s.reg(16,4)+p0))>>4)&1);
    s.set_flag(523,scarry(s.reg(16,4),p0,32));
    s.put(16,4,add(s.reg(16,4),p0,32));
    s.set_flag(519,sless(s.reg(16,4),p1,32));
    s.set_flag(518,equal(s.reg(16,4),p1,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(16,4),p2,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p3,8);
    s.set_flag(514,equal(t7,p1,8));
    s.retire();
}
void op_CMP_51bf143df2b8c756(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.reg(24,4);
    s.set_flag(512,less(t0,p0,32));
    s.set_flag(516,((t0^p0^(t0-p0))>>4)&1);
    s.set_flag(523,sborrow(t0,p0,32));
    [[maybe_unused]] const Word t3=sub(t0,p0,32);
    s.set_flag(519,sless(t3,p1,32));
    s.set_flag(518,equal(t3,p1,32));
    [[maybe_unused]] const Word t6=bit_and(t3,p2,32);
    [[maybe_unused]] const Word t7=popcount(t6,32);
    [[maybe_unused]] const Word t8=bit_and(t7,p3,8);
    s.set_flag(514,equal(t8,p1,8));
    s.retire();
}
bool op_JC_5e6cc0838a93c575(Client& m,u32 pc) {
    Step s(m,pc,2);
    const bool taken=s.flag(512)!=0;
    s.retire();
    return taken;
}
bool op_JNZ_5ccbdc67fb56dacb(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=bool_negate(s.flag(518));
    const bool taken=t0!=0;
    s.retire();
    return taken;
}
void op_LEA_527d6763605e57c2(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    s.put(0,4,t0);
    s.retire();
}
void op_MOVZX_57a6c2477223f2aa(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(4,4),1);
    s.put(8,4,zext(t0,8,32));
    s.retire();
}
void op_MOV_564004cbb8c33bd4(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(4,4,t1);
    s.retire();
}
void op_MOV_5877597efa12832e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(0,4,t1);
    s.retire();
}
void op_POP_506ef794d915a21b(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,1);
    [[maybe_unused]] const Word t0=p0;
    [[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
    s.put(16,4,add(s.reg(16,4),p1,32));
    s.put(24,4,t1);
    s.retire();
}
void op_PUSH_56e440483f5dfd79(Client& m,u32 pc,Word p0) {
    Step s(m,pc,1);
    [[maybe_unused]] const Word t0=s.reg(20,4);
    s.put(16,4,sub(s.reg(16,4),p0,32));
    s.store(s.reg(16,4),4,t0);
    s.retire();
}
void op_PUSH_577c44190275928e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,1);
    [[maybe_unused]] const Word t0=s.reg(0,4);
    s.put(16,4,sub(s.reg(16,4),p0,32));
    s.store(s.reg(16,4),4,t0);
    s.retire();
}
void op_SETG_563f272785713b35(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=bool_negate(s.flag(518));
    [[maybe_unused]] const Word t1=equal(s.flag(523),s.flag(519),8);
    [[maybe_unused]] const Word t2=bool_and(t0,t1);
    s.put(0,1,t2);
    s.retire();
}
void op_SETNZ_5bfdffcb05968f89(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=bool_negate(s.flag(518));
    s.put(0,1,t0);
    s.retire();
}
void op_SETZ_5f5fef40aad71bb8(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.put(0,1,s.flag(518));
    s.retire();
}
void op_SHR_58d9c07ca3346884(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=bit_and(p0,p1,32);
    [[maybe_unused]] const Word t1=s.reg(0,2);
    s.put(0,2,shr(s.reg(0,2),t0,16));
    [[maybe_unused]] const Word t3=equal(t0,p2,32);
    [[maybe_unused]] const Word t4=sub(t0,p3,32);
    [[maybe_unused]] const Word t5=shr(t1,t4,16);
    [[maybe_unused]] const Word t6=bit_and(t5,p3,16);
    [[maybe_unused]] const Word t7=not_equal(t6,p2,16);
    [[maybe_unused]] const Word t8=t3;
    [[maybe_unused]] const Word t9=mul(t8,s.prior_flag(512),8);
    [[maybe_unused]] const Word t10=bool_negate(t3);
    [[maybe_unused]] const Word t11=t10;
    [[maybe_unused]] const Word t12=mul(t11,t7,8);
    s.set_flag(512,bit_or(t9,t12,8));
    [[maybe_unused]] const Word t14=equal(t0,p3,32);
    [[maybe_unused]] const Word t15=sless(t1,p2,16);
    [[maybe_unused]] const Word t16=t14;
    [[maybe_unused]] const Word t17=mul(t16,p2,8);
    [[maybe_unused]] const Word t18=bool_negate(t14);
    [[maybe_unused]] const Word t19=t18;
    [[maybe_unused]] const Word t20=mul(t19,t15,8);
    s.set_flag(523,bit_or(t17,t20,8));
    [[maybe_unused]] const Word t22=not_equal(t0,p2,32);
    [[maybe_unused]] const Word t23=sless(s.reg(0,2),p2,16);
    [[maybe_unused]] const Word t24=bool_negate(t22);
    [[maybe_unused]] const Word t25=bit_and(t24,s.prior_flag(519),8);
    [[maybe_unused]] const Word t26=bit_and(t22,t23,8);
    s.set_flag(519,bit_or(t25,t26,8));
    [[maybe_unused]] const Word t28=equal(s.reg(0,2),p2,16);
    [[maybe_unused]] const Word t29=bool_negate(t22);
    [[maybe_unused]] const Word t30=bit_and(t29,s.prior_flag(518),8);
    [[maybe_unused]] const Word t31=bit_and(t22,t28,8);
    s.set_flag(518,bit_or(t30,t31,8));
    [[maybe_unused]] const Word t33=bit_and(s.reg(0,2),p4,16);
    [[maybe_unused]] const Word t34=popcount(t33,16);
    [[maybe_unused]] const Word t35=bit_and(t34,p3,8);
    [[maybe_unused]] const Word t36=equal(t35,p2,8);
    [[maybe_unused]] const Word t37=bool_negate(t22);
    [[maybe_unused]] const Word t38=bit_and(t37,s.prior_flag(514),8);
    [[maybe_unused]] const Word t39=bit_and(t22,t36,8);
    s.set_flag(514,bit_or(t38,t39,8));
    s.invalidate(512);
    s.invalidate(516);
    s.invalidate(523);
    s.keep_unknown(514,t0);
    s.keep_unknown(518,t0);
    s.keep_unknown(519,t0);
    s.retire();
}
void op_SUB_539e39bad9713a30(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    s.set_flag(512,less(s.reg(12,4),p0,32));
    s.set_flag(516,((s.reg(12,4)^p0^(s.reg(12,4)-p0))>>4)&1);
    s.set_flag(523,sborrow(s.reg(12,4),p0,32));
    s.put(12,4,sub(s.reg(12,4),p0,32));
    s.set_flag(519,sless(s.reg(12,4),p1,32));
    s.set_flag(518,equal(s.reg(12,4),p1,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(12,4),p2,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p0,8);
    s.set_flag(514,equal(t7,p1,8));
    s.retire();
}
}
#include "header_access.hpp"
#include "cpu_view.hpp"
#include "scalar_service.hpp"
#include "carry_ops.hpp"
#include "integer_rotate.hpp"
#include "double_shift.hpp"
#include "float_convert.hpp"
#include "wide_integer.hpp"
#include "conditional_move.hpp"
#include "window_store.hpp"
#include "string_step.hpp"
#include "packed_move.hpp"
#include "carry_ring.hpp"
#include "locked_word.hpp"
#include "scan_swap.hpp"
#include "time_stamp.hpp"
#include "trunc_double.hpp"
#include "packed_math.hpp"
#include "compare_service.hpp"
#include "lahf.hpp"
namespace whole {
void op_ADD_6a2d52ef63e760ee(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
    s.set_flag(512,carry(t0,p0,32));
    s.set_flag(516,((t0^p0^(t0+p0))>>4)&1);
    s.set_flag(523,scarry(t0,p0,32));
    [[maybe_unused]] const Word t3=add(t0,p0,32);
    s.store(s.reg(24,4),4,t3);
    [[maybe_unused]] const Word t5=s.load(s.reg(24,4),4);
    s.set_flag(519,sless(t5,p1,32));
    s.set_flag(518,equal(t5,p1,32));
    [[maybe_unused]] const Word t8=bit_and(t5,p2,32);
    [[maybe_unused]] const Word t9=popcount(t8,32);
    [[maybe_unused]] const Word t10=bit_and(t9,p3,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
void op_CMP_66b92747f67fb60a(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(4,4),4);
    [[maybe_unused]] const Word t1=t0;
    s.set_flag(512,less(s.reg(24,4),t1,32));
    s.set_flag(516,((s.reg(24,4)^t1^(s.reg(24,4)-t1))>>4)&1);
    s.set_flag(523,sborrow(s.reg(24,4),t1,32));
    [[maybe_unused]] const Word t4=sub(s.reg(24,4),t1,32);
    s.set_flag(519,sless(t4,p0,32));
    s.set_flag(518,equal(t4,p0,32));
    [[maybe_unused]] const Word t7=bit_and(t4,p1,32);
    [[maybe_unused]] const Word t8=popcount(t7,32);
    [[maybe_unused]] const Word t9=bit_and(t8,p2,8);
    s.set_flag(514,equal(t9,p0,8));
    s.retire();
}
void op_CMP_6d3bd5973e0c776a(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.reg(24,4);
    s.set_flag(512,less(t0,p0,32));
    s.set_flag(516,((t0^p0^(t0-p0))>>4)&1);
    s.set_flag(523,sborrow(t0,p0,32));
    [[maybe_unused]] const Word t3=sub(t0,p0,32);
    s.set_flag(519,sless(t3,p1,32));
    s.set_flag(518,equal(t3,p1,32));
    [[maybe_unused]] const Word t6=bit_and(t3,p2,32);
    [[maybe_unused]] const Word t7=popcount(t6,32);
    [[maybe_unused]] const Word t8=bit_and(t7,p0,8);
    s.set_flag(514,equal(t8,p1,8));
    s.retire();
}
void op_CMP_6f473d30130db31d(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(20,4);
    s.set_flag(512,less(s.reg(24,4),t0,32));
    s.set_flag(516,((s.reg(24,4)^t0^(s.reg(24,4)-t0))>>4)&1);
    s.set_flag(523,sborrow(s.reg(24,4),t0,32));
    [[maybe_unused]] const Word t3=sub(s.reg(24,4),t0,32);
    s.set_flag(519,sless(t3,p0,32));
    s.set_flag(518,equal(t3,p0,32));
    [[maybe_unused]] const Word t6=bit_and(t3,p1,32);
    [[maybe_unused]] const Word t7=popcount(t6,32);
    [[maybe_unused]] const Word t8=bit_and(t7,p2,8);
    s.set_flag(514,equal(t8,p0,8));
    s.retire();
}
void op_MOVZX_64c4e5ef37dbc837(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(8,4),1);
    s.put(24,4,zext(t0,8,32));
    s.retire();
}
void op_MOVZX_672f73f23129013a(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(28,4,zext(t1,8,32));
    s.retire();
}
void op_MOVZX_6e328bf50fbe19c8(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(4,4,zext(t1,8,32));
    s.retire();
}
void op_MOV_63b216522e4b44f9(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.reg(0,4);
    s.store(t0,4,t1);
    s.retire();
}
void op_MOV_6df5afa914765b17(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(20,4,t1);
    s.retire();
}
void op_SETZ_66ce30f687f76465(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.put(8,1,s.flag(518));
    s.retire();
}
void op_SUB_63d014e01d912413(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    s.set_flag(512,less(s.reg(16,4),p0,32));
    s.set_flag(516,((s.reg(16,4)^p0^(s.reg(16,4)-p0))>>4)&1);
    s.set_flag(523,sborrow(s.reg(16,4),p0,32));
    s.put(16,4,sub(s.reg(16,4),p0,32));
    s.set_flag(519,sless(s.reg(16,4),p1,32));
    s.set_flag(518,equal(s.reg(16,4),p1,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(16,4),p2,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p3,8);
    s.set_flag(514,equal(t7,p1,8));
    s.retire();
}
}
#include "header_access.hpp"
#include "cpu_view.hpp"
#include "scalar_service.hpp"
#include "carry_ops.hpp"
#include "integer_rotate.hpp"
#include "double_shift.hpp"
#include "float_convert.hpp"
#include "wide_integer.hpp"
#include "conditional_move.hpp"
#include "window_store.hpp"
#include "string_step.hpp"
#include "packed_move.hpp"
#include "carry_ring.hpp"
#include "locked_word.hpp"
#include "scan_swap.hpp"
#include "time_stamp.hpp"
#include "trunc_double.hpp"
#include "packed_math.hpp"
#include "compare_service.hpp"
#include "lahf.hpp"
namespace whole {
void op_CMP_73a76676768f162f(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    [[maybe_unused]] const Word t2=t1;
    s.set_flag(512,less(t2,p1,32));
    s.set_flag(516,((t2^p1^(t2-p1))>>4)&1);
    s.set_flag(523,sborrow(t2,p1,32));
    [[maybe_unused]] const Word t5=sub(t2,p1,32);
    s.set_flag(519,sless(t5,p1,32));
    s.set_flag(518,equal(t5,p1,32));
    [[maybe_unused]] const Word t8=bit_and(t5,p2,32);
    [[maybe_unused]] const Word t9=popcount(t8,32);
    [[maybe_unused]] const Word t10=bit_and(t9,p3,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
void op_CMP_78b88784b1be7364(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.reg(0,4);
    s.set_flag(512,less(t0,p0,32));
    s.set_flag(516,((t0^p0^(t0-p0))>>4)&1);
    s.set_flag(523,sborrow(t0,p0,32));
    [[maybe_unused]] const Word t3=sub(t0,p0,32);
    s.set_flag(519,sless(t3,p1,32));
    s.set_flag(518,equal(t3,p1,32));
    [[maybe_unused]] const Word t6=bit_and(t3,p2,32);
    [[maybe_unused]] const Word t7=popcount(t6,32);
    [[maybe_unused]] const Word t8=bit_and(t7,p3,8);
    s.set_flag(514,equal(t8,p1,8));
    s.retire();
}
bool op_JMP_7ecfd8300118249e(Client& m,u32 pc) {
    Step s(m,pc,2);
    s.retire();
    return true;
}
void op_MOVZX_788c184068edbec0(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(4,4),1);
    s.put(28,4,zext(t0,8,32));
    s.retire();
}
void op_MOV_718efa4a1b08d311(Client& m,u32 pc) {
    Step s(m,pc,2);
    s.put(4,4,s.reg(28,4));
    s.retire();
}
void op_MOV_761ebe1786ca85de(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(4,4,t1);
    s.retire();
}
void op_MOV_774a974e829abb8f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(0,1,t1);
    s.retire();
}
void op_MOV_77879e16a28a9fb4(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(28,4,t1);
    s.retire();
}
void op_SETGE_7b59bc486311b23c(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
    s.put(0,1,t0);
    s.retire();
}
void op_SETG_7d7e9dbb07c138a5(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=bool_negate(s.flag(518));
    [[maybe_unused]] const Word t1=equal(s.flag(523),s.flag(519),8);
    [[maybe_unused]] const Word t2=bool_and(t0,t1);
    s.put(8,1,t2);
    s.retire();
}
void op_TEST_7e381868816bff60(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    [[maybe_unused]] const Word t2=bit_and(s.reg(4,4),s.reg(4,4),32);
    s.set_flag(519,sless(t2,p0,32));
    s.set_flag(518,equal(t2,p0,32));
    [[maybe_unused]] const Word t5=bit_and(t2,p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
}
#include "header_access.hpp"
#include "cpu_view.hpp"
#include "scalar_service.hpp"
#include "carry_ops.hpp"
#include "integer_rotate.hpp"
#include "double_shift.hpp"
#include "float_convert.hpp"
#include "wide_integer.hpp"
#include "conditional_move.hpp"
#include "window_store.hpp"
#include "string_step.hpp"
#include "packed_move.hpp"
#include "carry_ring.hpp"
#include "locked_word.hpp"
#include "scan_swap.hpp"
#include "time_stamp.hpp"
#include "trunc_double.hpp"
#include "packed_math.hpp"
#include "compare_service.hpp"
#include "lahf.hpp"
namespace whole {
void op_ADD_8b05f39a053b78e4(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
    s.set_flag(512,carry(t0,p0,32));
    s.set_flag(516,((t0^p0^(t0+p0))>>4)&1);
    s.set_flag(523,scarry(t0,p0,32));
    [[maybe_unused]] const Word t3=add(t0,p0,32);
    s.store(s.reg(0,4),4,t3);
    [[maybe_unused]] const Word t5=s.load(s.reg(0,4),4);
    s.set_flag(519,sless(t5,p1,32));
    s.set_flag(518,equal(t5,p1,32));
    [[maybe_unused]] const Word t8=bit_and(t5,p2,32);
    [[maybe_unused]] const Word t9=popcount(t8,32);
    [[maybe_unused]] const Word t10=bit_and(t9,p0,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
void op_ADD_8d5af6228f83f4c9(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
    s.set_flag(512,carry(t0,p0,32));
    s.set_flag(516,((t0^p0^(t0+p0))>>4)&1);
    s.set_flag(523,scarry(t0,p0,32));
    [[maybe_unused]] const Word t3=add(t0,p0,32);
    s.store(s.reg(24,4),4,t3);
    [[maybe_unused]] const Word t5=s.load(s.reg(24,4),4);
    s.set_flag(519,sless(t5,p1,32));
    s.set_flag(518,equal(t5,p1,32));
    [[maybe_unused]] const Word t8=bit_and(t5,p2,32);
    [[maybe_unused]] const Word t9=popcount(t8,32);
    [[maybe_unused]] const Word t10=bit_and(t9,p0,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
void op_CMP_8446efaed15c3ccf(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,4);
    s.set_flag(512,less(s.reg(0,2),p0,16));
    s.set_flag(516,((s.reg(0,2)^p0^(s.reg(0,2)-p0))>>4)&1);
    s.set_flag(523,sborrow(s.reg(0,2),p0,16));
    [[maybe_unused]] const Word t2=sub(s.reg(0,2),p0,16);
    s.set_flag(519,sless(t2,p1,16));
    s.set_flag(518,equal(t2,p1,16));
    [[maybe_unused]] const Word t5=bit_and(t2,p2,16);
    [[maybe_unused]] const Word t6=popcount(t5,16);
    [[maybe_unused]] const Word t7=bit_and(t6,p0,8);
    s.set_flag(514,equal(t7,p1,8));
    s.retire();
}
bool op_JNC_836c51cec873a899(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=bool_negate(s.flag(512));
    const bool taken=t0!=0;
    s.retire();
    return taken;
}
void op_LEA_8dd653901cb30607(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    s.put(8,4,t0);
    s.retire();
}
void op_MOV_84b1df755ba52786(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.reg(4,4);
    s.store(t0,4,t1);
    s.retire();
}
void op_MOV_86794c72352c632c(Client& m,u32 pc) {
    Step s(m,pc,2);
    s.put(20,4,s.reg(0,4));
    s.retire();
}
void op_MOV_8d6df103ffc67865(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.reg(8,4);
    s.store(t0,4,t1);
    s.retire();
}
void op_MOV_8f21430372f5355d(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    s.put(8,4,s.load(p0,4));
    s.retire();
}
void op_POP_8e4e1da3782a558c(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,1);
    [[maybe_unused]] const Word t0=p0;
    [[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
    s.put(16,4,add(s.reg(16,4),p1,32));
    s.put(12,4,t1);
    s.retire();
}
void op_PUSH_8c8b9ac7ec8fb54c(Client& m,u32 pc,Word p0) {
    Step s(m,pc,1);
    [[maybe_unused]] const Word t0=s.reg(4,4);
    s.put(16,4,sub(s.reg(16,4),p0,32));
    s.store(s.reg(16,4),4,t0);
    s.retire();
}
void op_SETL_8ca12e65fd8e3e00(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
    s.put(0,1,t0);
    s.retire();
}
void op_SUB_8d98e1feb47b3e6c(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,less(s.reg(24,4),s.reg(28,4),32));
    s.set_flag(516,((s.reg(24,4)^s.reg(28,4)^(s.reg(24,4)-s.reg(28,4)))>>4)&1);
    s.set_flag(523,sborrow(s.reg(24,4),s.reg(28,4),32));
    s.put(24,4,sub(s.reg(24,4),s.reg(28,4),32));
    s.set_flag(519,sless(s.reg(24,4),p0,32));
    s.set_flag(518,equal(s.reg(24,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(24,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.retire();
}
void op_TEST_80a15fc152d2072c(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    [[maybe_unused]] const Word t2=bit_and(s.reg(24,4),s.reg(24,4),32);
    s.set_flag(519,sless(t2,p0,32));
    s.set_flag(518,equal(t2,p0,32));
    [[maybe_unused]] const Word t5=bit_and(t2,p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_TEST_8879cb03e5f70394(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    [[maybe_unused]] const Word t2=bit_and(s.reg(20,4),s.reg(20,4),32);
    s.set_flag(519,sless(t2,p0,32));
    s.set_flag(518,equal(t2,p0,32));
    [[maybe_unused]] const Word t5=bit_and(t2,p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
}
#include "header_access.hpp"
#include "cpu_view.hpp"
#include "scalar_service.hpp"
#include "carry_ops.hpp"
#include "integer_rotate.hpp"
#include "double_shift.hpp"
#include "float_convert.hpp"
#include "wide_integer.hpp"
#include "conditional_move.hpp"
#include "window_store.hpp"
#include "string_step.hpp"
#include "packed_move.hpp"
#include "carry_ring.hpp"
#include "locked_word.hpp"
#include "scan_swap.hpp"
#include "time_stamp.hpp"
#include "trunc_double.hpp"
#include "packed_math.hpp"
#include "compare_service.hpp"
#include "lahf.hpp"
namespace whole {
void op_ADD_94e7023b1925d6ff(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,7);
    s.set_flag(512,carry(s.load(p0,4),p1,32));
    s.set_flag(516,((s.load(p0,4)^p1^(s.load(p0,4)+p1))>>4)&1);
    s.set_flag(523,scarry(s.load(p0,4),p1,32));
    s.store(p0,4,add(s.load(p0,4),p1,32));
    s.set_flag(519,sless(s.load(p0,4),p2,32));
    s.set_flag(518,equal(s.load(p0,4),p2,32));
    [[maybe_unused]] const Word t5=bit_and(s.load(p0,4),p3,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p1,8);
    s.set_flag(514,equal(t7,p2,8));
    s.retire();
}
void op_CMP_999f6b5df60e36f7(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(12,4);
    s.set_flag(512,less(s.reg(0,4),t0,32));
    s.set_flag(516,((s.reg(0,4)^t0^(s.reg(0,4)-t0))>>4)&1);
    s.set_flag(523,sborrow(s.reg(0,4),t0,32));
    [[maybe_unused]] const Word t3=sub(s.reg(0,4),t0,32);
    s.set_flag(519,sless(t3,p0,32));
    s.set_flag(518,equal(t3,p0,32));
    [[maybe_unused]] const Word t6=bit_and(t3,p1,32);
    [[maybe_unused]] const Word t7=popcount(t6,32);
    [[maybe_unused]] const Word t8=bit_and(t7,p2,8);
    s.set_flag(514,equal(t8,p0,8));
    s.retire();
}
void op_CMP_9e66ce2055b7dacf(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.reg(8,2);
    s.set_flag(512,less(s.reg(4,2),t0,16));
    s.set_flag(516,((s.reg(4,2)^t0^(s.reg(4,2)-t0))>>4)&1);
    s.set_flag(523,sborrow(s.reg(4,2),t0,16));
    [[maybe_unused]] const Word t3=sub(s.reg(4,2),t0,16);
    s.set_flag(519,sless(t3,p0,16));
    s.set_flag(518,equal(t3,p0,16));
    [[maybe_unused]] const Word t6=bit_and(t3,p1,16);
    [[maybe_unused]] const Word t7=popcount(t6,16);
    [[maybe_unused]] const Word t8=bit_and(t7,p2,8);
    s.set_flag(514,equal(t8,p0,8));
    s.retire();
}
void op_MOV_92c101bcda0d9013(Client& m,u32 pc) {
    Step s(m,pc,2);
    s.put(28,4,s.reg(0,4));
    s.retire();
}
void op_MOV_9b10c90d8efc1464(Client& m,u32 pc) {
    Step s(m,pc,2);
    s.put(12,4,s.reg(4,4));
    s.retire();
}
void op_MOV_9fae5d78a615b5cf(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(4,4,t1);
    s.retire();
}
void op_POP_9a4623f05a395531(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,1);
    [[maybe_unused]] const Word t0=p0;
    [[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
    s.put(16,4,add(s.reg(16,4),p1,32));
    s.put(28,4,t1);
    s.retire();
}
void op_PUSH_90fe3d9afa1051a6(Client& m,u32 pc,Word p0) {
    Step s(m,pc,1);
    [[maybe_unused]] const Word t0=s.reg(8,4);
    s.put(16,4,sub(s.reg(16,4),p0,32));
    s.store(s.reg(16,4),4,t0);
    s.retire();
}
void op_SETG_9997a27a8d6a58d9(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=bool_negate(s.flag(518));
    [[maybe_unused]] const Word t1=equal(s.flag(523),s.flag(519),8);
    [[maybe_unused]] const Word t2=bool_and(t0,t1);
    s.put(4,1,t2);
    s.retire();
}
void op_SHR_999a0be19684315d(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=bit_and(p0,p1,32);
    [[maybe_unused]] const Word t1=s.reg(0,4);
    s.put(0,4,shr(s.reg(0,4),t0,32));
    [[maybe_unused]] const Word t3=equal(t0,p2,32);
    [[maybe_unused]] const Word t4=sub(t0,p3,32);
    [[maybe_unused]] const Word t5=shr(t1,t4,32);
    [[maybe_unused]] const Word t6=bit_and(t5,p3,32);
    [[maybe_unused]] const Word t7=not_equal(t6,p2,32);
    [[maybe_unused]] const Word t8=t3;
    [[maybe_unused]] const Word t9=mul(t8,s.prior_flag(512),8);
    [[maybe_unused]] const Word t10=bool_negate(t3);
    [[maybe_unused]] const Word t11=t10;
    [[maybe_unused]] const Word t12=mul(t11,t7,8);
    s.set_flag(512,bit_or(t9,t12,8));
    [[maybe_unused]] const Word t14=equal(t0,p3,32);
    [[maybe_unused]] const Word t15=sless(t1,p2,32);
    [[maybe_unused]] const Word t16=t14;
    [[maybe_unused]] const Word t17=mul(t16,p2,8);
    [[maybe_unused]] const Word t18=bool_negate(t14);
    [[maybe_unused]] const Word t19=t18;
    [[maybe_unused]] const Word t20=mul(t19,t15,8);
    s.set_flag(523,bit_or(t17,t20,8));
    [[maybe_unused]] const Word t22=not_equal(t0,p2,32);
    [[maybe_unused]] const Word t23=sless(s.reg(0,4),p2,32);
    [[maybe_unused]] const Word t24=bool_negate(t22);
    [[maybe_unused]] const Word t25=bit_and(t24,s.prior_flag(519),8);
    [[maybe_unused]] const Word t26=bit_and(t22,t23,8);
    s.set_flag(519,bit_or(t25,t26,8));
    [[maybe_unused]] const Word t28=equal(s.reg(0,4),p2,32);
    [[maybe_unused]] const Word t29=bool_negate(t22);
    [[maybe_unused]] const Word t30=bit_and(t29,s.prior_flag(518),8);
    [[maybe_unused]] const Word t31=bit_and(t22,t28,8);
    s.set_flag(518,bit_or(t30,t31,8));
    [[maybe_unused]] const Word t33=bit_and(s.reg(0,4),p4,32);
    [[maybe_unused]] const Word t34=popcount(t33,32);
    [[maybe_unused]] const Word t35=bit_and(t34,p3,8);
    [[maybe_unused]] const Word t36=equal(t35,p2,8);
    [[maybe_unused]] const Word t37=bool_negate(t22);
    [[maybe_unused]] const Word t38=bit_and(t37,s.prior_flag(514),8);
    [[maybe_unused]] const Word t39=bit_and(t22,t36,8);
    s.set_flag(514,bit_or(t38,t39,8));
    s.invalidate(512);
    s.invalidate(516);
    s.invalidate(523);
    s.keep_unknown(514,t0);
    s.keep_unknown(518,t0);
    s.keep_unknown(519,t0);
    s.retire();
}
void op_XOR_988346022badd88f(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(4,4,Word{0});
    s.set_flag(519,sless(s.reg(4,4),p0,32));
    s.set_flag(518,equal(s.reg(4,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
}
#include "header_access.hpp"
#include "cpu_view.hpp"
#include "scalar_service.hpp"
#include "carry_ops.hpp"
#include "integer_rotate.hpp"
#include "double_shift.hpp"
#include "float_convert.hpp"
#include "wide_integer.hpp"
#include "conditional_move.hpp"
#include "window_store.hpp"
#include "string_step.hpp"
#include "packed_move.hpp"
#include "carry_ring.hpp"
#include "locked_word.hpp"
#include "scan_swap.hpp"
#include "time_stamp.hpp"
#include "trunc_double.hpp"
#include "packed_math.hpp"
#include "compare_service.hpp"
#include "lahf.hpp"
namespace whole {
void op_ADD_a4c7f3a352ceffef(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=s.load(s.reg(20,4),4);
    s.set_flag(512,carry(t0,p0,32));
    s.set_flag(516,((t0^p0^(t0+p0))>>4)&1);
    s.set_flag(523,scarry(t0,p0,32));
    [[maybe_unused]] const Word t3=add(t0,p0,32);
    s.store(s.reg(20,4),4,t3);
    [[maybe_unused]] const Word t5=s.load(s.reg(20,4),4);
    s.set_flag(519,sless(t5,p1,32));
    s.set_flag(518,equal(t5,p1,32));
    [[maybe_unused]] const Word t8=bit_and(t5,p2,32);
    [[maybe_unused]] const Word t9=popcount(t8,32);
    [[maybe_unused]] const Word t10=bit_and(t9,p3,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
void op_ADD_ae2e08a2becb0d32(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    s.set_flag(512,carry(s.reg(4,4),p0,32));
    s.set_flag(516,((s.reg(4,4)^p0^(s.reg(4,4)+p0))>>4)&1);
    s.set_flag(523,scarry(s.reg(4,4),p0,32));
    s.put(4,4,add(s.reg(4,4),p0,32));
    s.set_flag(519,sless(s.reg(4,4),p1,32));
    s.set_flag(518,equal(s.reg(4,4),p1,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(4,4),p2,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p0,8);
    s.set_flag(514,equal(t7,p1,8));
    s.retire();
}
void op_CMP_a21b1e1bfe68b9a4(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(20,4);
    s.set_flag(512,less(s.reg(12,4),t0,32));
    s.set_flag(516,((s.reg(12,4)^t0^(s.reg(12,4)-t0))>>4)&1);
    s.set_flag(523,sborrow(s.reg(12,4),t0,32));
    [[maybe_unused]] const Word t3=sub(s.reg(12,4),t0,32);
    s.set_flag(519,sless(t3,p0,32));
    s.set_flag(518,equal(t3,p0,32));
    [[maybe_unused]] const Word t6=bit_and(t3,p1,32);
    [[maybe_unused]] const Word t7=popcount(t6,32);
    [[maybe_unused]] const Word t8=bit_and(t7,p2,8);
    s.set_flag(514,equal(t8,p0,8));
    s.retire();
}
void op_CMP_ae9f418a3a1fe9bb(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    [[maybe_unused]] const Word t2=t1;
    s.set_flag(512,less(s.reg(20,4),t2,32));
    s.set_flag(516,((s.reg(20,4)^t2^(s.reg(20,4)-t2))>>4)&1);
    s.set_flag(523,sborrow(s.reg(20,4),t2,32));
    [[maybe_unused]] const Word t5=sub(s.reg(20,4),t2,32);
    s.set_flag(519,sless(t5,p1,32));
    s.set_flag(518,equal(t5,p1,32));
    [[maybe_unused]] const Word t8=bit_and(t5,p2,32);
    [[maybe_unused]] const Word t9=popcount(t8,32);
    [[maybe_unused]] const Word t10=bit_and(t9,p3,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
bool op_JA_a99a7ce0a4a8e40b(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
    [[maybe_unused]] const Word t1=bool_negate(t0);
    const bool taken=t1!=0;
    s.retire();
    return taken;
}
void op_MOV_a47e4656c51ba617(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(12,4,t1);
    s.retire();
}
void op_MOV_a4890e9ae773f0c7(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(4,4),4);
    s.put(0,4,t0);
    s.retire();
}
void op_PUSH_a7e08b55719694fe(Client& m,u32 pc,Word p0) {
    Step s(m,pc,1);
    [[maybe_unused]] const Word t0=s.reg(24,4);
    s.put(16,4,sub(s.reg(16,4),p0,32));
    s.store(s.reg(16,4),4,t0);
    s.retire();
}
void op_SUB_ab515fcf82dda90f(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,less(s.reg(24,4),s.reg(4,4),32));
    s.set_flag(516,((s.reg(24,4)^s.reg(4,4)^(s.reg(24,4)-s.reg(4,4)))>>4)&1);
    s.set_flag(523,sborrow(s.reg(24,4),s.reg(4,4),32));
    s.put(24,4,sub(s.reg(24,4),s.reg(4,4),32));
    s.set_flag(519,sless(s.reg(24,4),p0,32));
    s.set_flag(518,equal(s.reg(24,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(24,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.retire();
}
void op_XOR_a8cefc00da30e093(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(0,4,bit_xor(s.reg(0,4),s.reg(16,4),32));
    s.set_flag(519,sless(s.reg(0,4),p0,32));
    s.set_flag(518,equal(s.reg(0,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
}
#include "header_access.hpp"
#include "cpu_view.hpp"
#include "scalar_service.hpp"
#include "carry_ops.hpp"
#include "integer_rotate.hpp"
#include "double_shift.hpp"
#include "float_convert.hpp"
#include "wide_integer.hpp"
#include "conditional_move.hpp"
#include "window_store.hpp"
#include "string_step.hpp"
#include "packed_move.hpp"
#include "carry_ring.hpp"
#include "locked_word.hpp"
#include "scan_swap.hpp"
#include "time_stamp.hpp"
#include "trunc_double.hpp"
#include "packed_math.hpp"
#include "compare_service.hpp"
#include "lahf.hpp"
namespace whole {
void op_CMP_b89de3ef8c76d8a2(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.reg(8,4);
    s.set_flag(512,less(t0,p0,32));
    s.set_flag(516,((t0^p0^(t0-p0))>>4)&1);
    s.set_flag(523,sborrow(t0,p0,32));
    [[maybe_unused]] const Word t3=sub(t0,p0,32);
    s.set_flag(519,sless(t3,p1,32));
    s.set_flag(518,equal(t3,p1,32));
    [[maybe_unused]] const Word t6=bit_and(t3,p2,32);
    [[maybe_unused]] const Word t7=popcount(t6,32);
    [[maybe_unused]] const Word t8=bit_and(t7,p3,8);
    s.set_flag(514,equal(t8,p1,8));
    s.retire();
}
void op_CMP_bea26669a9e3832e(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(28,4);
    s.set_flag(512,less(s.reg(24,4),t0,32));
    s.set_flag(516,((s.reg(24,4)^t0^(s.reg(24,4)-t0))>>4)&1);
    s.set_flag(523,sborrow(s.reg(24,4),t0,32));
    [[maybe_unused]] const Word t3=sub(s.reg(24,4),t0,32);
    s.set_flag(519,sless(t3,p0,32));
    s.set_flag(518,equal(t3,p0,32));
    [[maybe_unused]] const Word t6=bit_and(t3,p1,32);
    [[maybe_unused]] const Word t7=popcount(t6,32);
    [[maybe_unused]] const Word t8=bit_and(t7,p2,8);
    s.set_flag(514,equal(t8,p0,8));
    s.retire();
}
bool op_JG_bfb2e51c820b5700(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=bool_negate(s.flag(518));
    [[maybe_unused]] const Word t1=equal(s.flag(523),s.flag(519),8);
    [[maybe_unused]] const Word t2=bool_and(t0,t1);
    const bool taken=t2!=0;
    s.retire();
    return taken;
}
bool op_JLE_bf543d85f3332a59(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
    [[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
    const bool taken=t1!=0;
    s.retire();
    return taken;
}
bool op_JL_b9a283ed618e58f8(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
    const bool taken=t0!=0;
    s.retire();
    return taken;
}
void op_MOV_b02045c1af9a4dc9(Client& m,u32 pc) {
    Step s(m,pc,2);
    s.put(24,4,s.reg(8,4));
    s.retire();
}
void op_MOV_b1f1e5ec7c41e6d2(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(4,4),4);
    s.put(8,4,t0);
    s.retire();
}
void op_MOV_b6b720d43fb66ec9(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(8,4,t1);
    s.retire();
}
void op_MOV_b7bd14c75f7c388e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(24,4,t1);
    s.retire();
}
void op_MOV_b87d0a0348ea1f83(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    s.put(4,4,p0);
    s.retire();
}
void op_SUB_b9910f7894f34810(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,less(s.reg(24,4),s.reg(8,4),32));
    s.set_flag(516,((s.reg(24,4)^s.reg(8,4)^(s.reg(24,4)-s.reg(8,4)))>>4)&1);
    s.set_flag(523,sborrow(s.reg(24,4),s.reg(8,4),32));
    s.put(24,4,sub(s.reg(24,4),s.reg(8,4),32));
    s.set_flag(519,sless(s.reg(24,4),p0,32));
    s.set_flag(518,equal(s.reg(24,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(24,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.retire();
}
void op_TEST_b9e48fac050b2fcc(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    [[maybe_unused]] const Word t2=bit_and(s.reg(12,4),s.reg(12,4),32);
    s.set_flag(519,sless(t2,p0,32));
    s.set_flag(518,equal(t2,p0,32));
    [[maybe_unused]] const Word t5=bit_and(t2,p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_XOR_bad1329b5002a278(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(24,4,Word{0});
    s.set_flag(519,sless(s.reg(24,4),p0,32));
    s.set_flag(518,equal(s.reg(24,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(24,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
}
#include "header_access.hpp"
#include "cpu_view.hpp"
#include "scalar_service.hpp"
#include "carry_ops.hpp"
#include "integer_rotate.hpp"
#include "double_shift.hpp"
#include "float_convert.hpp"
#include "wide_integer.hpp"
#include "conditional_move.hpp"
#include "window_store.hpp"
#include "string_step.hpp"
#include "packed_move.hpp"
#include "carry_ring.hpp"
#include "locked_word.hpp"
#include "scan_swap.hpp"
#include "time_stamp.hpp"
#include "trunc_double.hpp"
#include "packed_math.hpp"
#include "compare_service.hpp"
#include "lahf.hpp"
namespace whole {
void op_ADD_c2d7cc991ed1a436(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    s.set_flag(512,carry(s.reg(24,4),p0,32));
    s.set_flag(516,((s.reg(24,4)^p0^(s.reg(24,4)+p0))>>4)&1);
    s.set_flag(523,scarry(s.reg(24,4),p0,32));
    s.put(24,4,add(s.reg(24,4),p0,32));
    s.set_flag(519,sless(s.reg(24,4),p1,32));
    s.set_flag(518,equal(s.reg(24,4),p1,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(24,4),p2,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p3,8);
    s.set_flag(514,equal(t7,p1,8));
    s.retire();
}
void op_ADD_cdcded730c15ec21(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    s.set_flag(512,carry(s.reg(8,4),p0,32));
    s.set_flag(516,((s.reg(8,4)^p0^(s.reg(8,4)+p0))>>4)&1);
    s.set_flag(523,scarry(s.reg(8,4),p0,32));
    s.put(8,4,add(s.reg(8,4),p0,32));
    s.set_flag(519,sless(s.reg(8,4),p1,32));
    s.set_flag(518,equal(s.reg(8,4),p1,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(8,4),p2,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p3,8);
    s.set_flag(514,equal(t7,p1,8));
    s.retire();
}
void op_ADD_ce42f2b1e0dc533f(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    s.set_flag(512,carry(s.reg(24,4),p0,32));
    s.set_flag(516,((s.reg(24,4)^p0^(s.reg(24,4)+p0))>>4)&1);
    s.set_flag(523,scarry(s.reg(24,4),p0,32));
    s.put(24,4,add(s.reg(24,4),p0,32));
    s.set_flag(519,sless(s.reg(24,4),p1,32));
    s.set_flag(518,equal(s.reg(24,4),p1,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(24,4),p2,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p0,8);
    s.set_flag(514,equal(t7,p1,8));
    s.retire();
}
void op_CMP_cb10839e32772f17(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    [[maybe_unused]] const Word t2=t1;
    s.set_flag(512,less(s.reg(0,1),t2,8));
    s.set_flag(516,((s.reg(0,1)^t2^(s.reg(0,1)-t2))>>4)&1);
    s.set_flag(523,sborrow(s.reg(0,1),t2,8));
    [[maybe_unused]] const Word t5=sub(s.reg(0,1),t2,8);
    s.set_flag(519,sless(t5,p1,8));
    s.set_flag(518,equal(t5,p1,8));
    [[maybe_unused]] const Word t8=bit_and(t5,p2,8);
    [[maybe_unused]] const Word t9=popcount(t8,8);
    [[maybe_unused]] const Word t10=bit_and(t9,p3,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
void op_LEA_c20788113fe6c272(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    s.put(4,4,t0);
    s.retire();
}
void op_MOV_c06c291ceeb25a29(Client& m,u32 pc) {
    Step s(m,pc,2);
    s.put(4,4,s.reg(0,4));
    s.retire();
}
void op_MOV_c1e3757a356c3fe9(Client& m,u32 pc) {
    Step s(m,pc,2);
    s.put(24,4,s.reg(4,4));
    s.retire();
}
void op_MOV_c2a7f527a5a3cda2(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    s.put(0,4,s.load(p0,4));
    s.retire();
}
void op_MOV_c3c61c2a4f4f3bce(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(0,4,t1);
    s.retire();
}
void op_MOV_c8dce02a1d1e5f00(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(28,4,t1);
    s.retire();
}
void op_POP_c9591e7b2ab3b66e(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,1);
    [[maybe_unused]] const Word t0=p0;
    [[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
    s.put(16,4,add(s.reg(16,4),p1,32));
    s.put(20,4,t1);
    s.retire();
}
void op_SETLE_c6a4e0edbcfb7f77(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
    [[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
    s.put(0,1,t1);
    s.retire();
}
void op_TEST_c2261b5cf518534a(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    [[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
    s.set_flag(519,sless(t2,p0,32));
    s.set_flag(518,equal(t2,p0,32));
    [[maybe_unused]] const Word t5=bit_and(t2,p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
}
#include "header_access.hpp"
#include "cpu_view.hpp"
#include "scalar_service.hpp"
#include "carry_ops.hpp"
#include "integer_rotate.hpp"
#include "double_shift.hpp"
#include "float_convert.hpp"
#include "wide_integer.hpp"
#include "conditional_move.hpp"
#include "window_store.hpp"
#include "string_step.hpp"
#include "packed_move.hpp"
#include "carry_ring.hpp"
#include "locked_word.hpp"
#include "scan_swap.hpp"
#include "time_stamp.hpp"
#include "trunc_double.hpp"
#include "packed_math.hpp"
#include "compare_service.hpp"
#include "lahf.hpp"
namespace whole {
void op_ADD_d535aaab4058a136(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    s.set_flag(512,carry(s.reg(12,4),p0,32));
    s.set_flag(516,((s.reg(12,4)^p0^(s.reg(12,4)+p0))>>4)&1);
    s.set_flag(523,scarry(s.reg(12,4),p0,32));
    s.put(12,4,add(s.reg(12,4),p0,32));
    s.set_flag(519,sless(s.reg(12,4),p1,32));
    s.set_flag(518,equal(s.reg(12,4),p1,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(12,4),p2,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p3,8);
    s.set_flag(514,equal(t7,p1,8));
    s.retire();
}
void op_ADD_dfd62e4b60490364(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    s.set_flag(512,carry(s.reg(28,4),p0,32));
    s.set_flag(516,((s.reg(28,4)^p0^(s.reg(28,4)+p0))>>4)&1);
    s.set_flag(523,scarry(s.reg(28,4),p0,32));
    s.put(28,4,add(s.reg(28,4),p0,32));
    s.set_flag(519,sless(s.reg(28,4),p1,32));
    s.set_flag(518,equal(s.reg(28,4),p1,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(28,4),p2,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p0,8);
    s.set_flag(514,equal(t7,p1,8));
    s.retire();
}
void op_AND_da88fdc030c904b5(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(4,4,bit_and(s.reg(4,4),p1,32));
    s.set_flag(519,sless(s.reg(4,4),p0,32));
    s.set_flag(518,equal(s.reg(4,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(4,4),p2,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p3,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_LEA_d7305c7721e4857f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    s.put(8,4,t0);
    s.retire();
}
void op_MOV_d05d73c9edb05ec8(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(12,4),4);
    s.put(4,4,t0);
    s.retire();
}
void op_MOV_d1c8161cfba4e4ff(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.reg(0,4);
    s.store(t0,4,t1);
    s.retire();
}
void op_MOV_d54a056f93ba8540(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(0,4,t1);
    s.retire();
}
void op_MOV_d998dc7440ed4a86(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    s.put(24,4,p0);
    s.retire();
}
void op_MOV_da480d475e6ba46a(Client& m,u32 pc) {
    Step s(m,pc,2);
    s.put(0,4,s.reg(20,4));
    s.retire();
}
void op_MOV_daa0b15952a1194a(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(28,4,t1);
    s.retire();
}
void op_MOV_de78c7c66f41250d(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(20,4,t1);
    s.retire();
}
void op_PUSH_d0c2eb326264bb66(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=p0;
    s.put(16,4,sub(s.reg(16,4),p1,32));
    s.store(s.reg(16,4),4,t0);
    s.retire();
}
void op_XOR_d9ea3496ba8ea4db(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(28,4,Word{0});
    s.set_flag(519,sless(s.reg(28,4),p0,32));
    s.set_flag(518,equal(s.reg(28,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(28,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_XOR_dc820edabcaca19a(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(4,4,bit_xor(s.reg(4,4),s.reg(16,4),32));
    s.set_flag(519,sless(s.reg(4,4),p0,32));
    s.set_flag(518,equal(s.reg(4,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
}
#include "header_access.hpp"
#include "cpu_view.hpp"
#include "scalar_service.hpp"
#include "carry_ops.hpp"
#include "integer_rotate.hpp"
#include "double_shift.hpp"
#include "float_convert.hpp"
#include "wide_integer.hpp"
#include "conditional_move.hpp"
#include "window_store.hpp"
#include "string_step.hpp"
#include "packed_move.hpp"
#include "carry_ring.hpp"
#include "locked_word.hpp"
#include "scan_swap.hpp"
#include "time_stamp.hpp"
#include "trunc_double.hpp"
#include "packed_math.hpp"
#include "compare_service.hpp"
#include "lahf.hpp"
namespace whole {
void op_ADD_e76138968083786c(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    s.set_flag(512,carry(s.reg(28,4),p0,32));
    s.set_flag(516,((s.reg(28,4)^p0^(s.reg(28,4)+p0))>>4)&1);
    s.set_flag(523,scarry(s.reg(28,4),p0,32));
    s.put(28,4,add(s.reg(28,4),p0,32));
    s.set_flag(519,sless(s.reg(28,4),p1,32));
    s.set_flag(518,equal(s.reg(28,4),p1,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(28,4),p2,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p3,8);
    s.set_flag(514,equal(t7,p1,8));
    s.retire();
}
void op_AND_e824c6a44a68b1ba(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(0,4,bit_and(s.reg(0,4),p1,32));
    s.set_flag(519,sless(s.reg(0,4),p0,32));
    s.set_flag(518,equal(s.reg(0,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(0,4),p2,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p3,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
bool op_JGE_e0d6a4655f661439(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
    const bool taken=t0!=0;
    s.retire();
    return taken;
}
bool op_JZ_e0d8aa90cf1c04fd(Client& m,u32 pc) {
    Step s(m,pc,2);
    const bool taken=s.flag(518)!=0;
    s.retire();
    return taken;
}
void op_MOV_e1111ba40a2b5f46(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(8,4,t1);
    s.retire();
}
void op_MOV_e18d9355bf5c3d7b(Client& m,u32 pc) {
    Step s(m,pc,2);
    s.put(0,4,s.reg(4,4));
    s.retire();
}
void op_MOV_e1cb3f41e32d91f2(Client& m,u32 pc) {
    Step s(m,pc,2);
    s.put(24,4,s.reg(0,4));
    s.retire();
}
void op_MOV_e1e1a215a5f29170(Client& m,u32 pc) {
    Step s(m,pc,2);
    s.put(0,4,s.reg(24,4));
    s.retire();
}
void op_MOV_e327c0b14d423e33(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(4,4,t1);
    s.retire();
}
void op_MOV_e82af6a75c2b6220(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(4,4,t1);
    s.retire();
}
void op_MOV_ec86d50b6f5ec9d5(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(12,4,t1);
    s.retire();
}
void op_SBB_edc4dc293d41a473(Client& m,u32 pc) {
    Step s(m,pc,2);
    carry_reg<Carry::subtract,4>(s,0,s.reg(0,4));
    s.retire();
}
}
#include "header_access.hpp"
#include "cpu_view.hpp"
#include "scalar_service.hpp"
#include "carry_ops.hpp"
#include "integer_rotate.hpp"
#include "double_shift.hpp"
#include "float_convert.hpp"
#include "wide_integer.hpp"
#include "conditional_move.hpp"
#include "window_store.hpp"
#include "string_step.hpp"
#include "packed_move.hpp"
#include "carry_ring.hpp"
#include "locked_word.hpp"
#include "scan_swap.hpp"
#include "time_stamp.hpp"
#include "trunc_double.hpp"
#include "packed_math.hpp"
#include "compare_service.hpp"
#include "lahf.hpp"
namespace whole {
void op_CMP_fb36a5c327ba6d1d(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,5);
    s.set_flag(512,less(s.reg(0,4),p0,32));
    s.set_flag(516,((s.reg(0,4)^p0^(s.reg(0,4)-p0))>>4)&1);
    s.set_flag(523,sborrow(s.reg(0,4),p0,32));
    [[maybe_unused]] const Word t2=sub(s.reg(0,4),p0,32);
    s.set_flag(519,sless(t2,p1,32));
    s.set_flag(518,equal(t2,p1,32));
    [[maybe_unused]] const Word t5=bit_and(t2,p2,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p3,8);
    s.set_flag(514,equal(t7,p1,8));
    s.retire();
}
void op_MOVZX_f7c3611c779be2db(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.put(0,4,zext(s.reg(4,2),16,32));
    s.retire();
}
void op_MOV_f23f56247146a8fe(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(8,4,t1);
    s.retire();
}
void op_MOV_f417114c8e63454e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(0,4,t1);
    s.retire();
}
void op_MOV_f6b94869d8e0e5b9(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
    s.put(4,4,t0);
    s.retire();
}
void op_MOV_f6c5af255c3b1b00(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(4,4,t1);
    s.retire();
}
void op_MOV_fbaed2185efd0ecf(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(8,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(24,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(0,4,t3);
    s.retire();
}
void op_MOV_fc4adcc45953c92a(Client& m,u32 pc) {
    Step s(m,pc,2);
    s.put(4,4,s.reg(24,4));
    s.retire();
}
void op_OR_f2e0165c7ad276b7(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(4,4,p1);
    s.set_flag(519,sless(s.reg(4,4),p0,32));
    s.set_flag(518,equal(s.reg(4,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(4,4),p2,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p3,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_SUB_fc7e9c8985379293(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    s.set_flag(512,less(s.reg(16,4),p0,32));
    s.set_flag(516,((s.reg(16,4)^p0^(s.reg(16,4)-p0))>>4)&1);
    s.set_flag(523,sborrow(s.reg(16,4),p0,32));
    s.put(16,4,sub(s.reg(16,4),p0,32));
    s.set_flag(519,sless(s.reg(16,4),p1,32));
    s.set_flag(518,equal(s.reg(16,4),p1,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(16,4),p2,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p3,8);
    s.set_flag(514,equal(t7,p1,8));
    s.retire();
}
}
