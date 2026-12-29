#include "repe_cmpsb.hpp"
#include "string_step.hpp"
#include "service.hpp"
#include "text_calls.hpp"
namespace whole {
void op_ADD_2b57b3b3706f9539(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_ADD_550b8d89abd783d6(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_ADD_8b05f39a053b78e4(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_ADD_94e7023b1925d6ff(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_ADD_f60ca16884b3e32f(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_AND_be9648ff32619e64(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_CMP_6b937e3b57d246fb(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_CMP_bfe3a576e47aff89(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_CMP_c3abce8883c3a824(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_CMP_c7dba8087ad170e0(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_CMP_fb36a5c327ba6d1d(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_FADD_47b86abfaa3016ed(Client& m,u32 pc,Word p0);
void op_FCOMP_0237f524ffc42acf(Client& m,u32 pc,Word p0);
void op_FLDZ_435f850761dbc3a5(Client& m,u32 pc);
void op_FLD_60362c645f1ea5fd(Client& m,u32 pc,Word p0);
void op_FLD_851fb6d8c9d54586(Client& m,u32 pc,Word p0);
void op_FLD_f2d8f19974761969(Client& m,u32 pc,Word p0);
void op_FNSTSW_10c691fa53441e83(Client& m,u32 pc);
void op_FSTP_1a837117d9001702(Client& m,u32 pc,Word p0);
void op_FSTP_9bde7409f91b7f41(Client& m,u32 pc,Word p0);
void op_FSTP_bb7e7b0ff288332f(Client& m,u32 pc,Word p0);
void op_FST_68c91f1707302094(Client& m,u32 pc,Word p0);
bool op_JMP_7ecfd8300118249e(Client& m,u32 pc);
bool op_JNZ_2df0f7a9aa93404c(Client& m,u32 pc);
bool op_JNZ_5ccbdc67fb56dacb(Client& m,u32 pc);
bool op_JP_ed1382f196b32aa0(Client& m,u32 pc);
bool op_JZ_e0d8aa90cf1c04fd(Client& m,u32 pc);
void op_LEA_2d8411013a7e72a3(Client& m,u32 pc,Word p0);
void op_LEA_527d6763605e57c2(Client& m,u32 pc,Word p0);
void op_LEA_d7305c7721e4857f(Client& m,u32 pc,Word p0);
void op_MOV_330605df17b1ef73(Client& m,u32 pc,Word p0);
void op_MOV_3adca3e79f96a7a9(Client& m,u32 pc,Word p0);
void op_MOV_3fe2a396a45b4941(Client& m,u32 pc,Word p0);
void op_MOV_46a8cf8eab3aa2eb(Client& m,u32 pc,Word p0);
void op_MOV_48204b22241ef6ba(Client& m,u32 pc,Word p0);
void op_MOV_4b4fc91b977cffc9(Client& m,u32 pc,Word p0);
void op_MOV_4bbbffe7577ee1ab(Client& m,u32 pc,Word p0);
void op_MOV_5a31eb65ba2b5640(Client& m,u32 pc);
void op_MOV_68e55ef529a9c751(Client& m,u32 pc);
void op_MOV_761ebe1786ca85de(Client& m,u32 pc,Word p0);
void op_MOV_76e32c65c08898b4(Client& m,u32 pc,Word p0);
void op_MOV_84b1df755ba52786(Client& m,u32 pc,Word p0);
void op_MOV_86794c72352c632c(Client& m,u32 pc);
void op_MOV_92c101bcda0d9013(Client& m,u32 pc);
void op_MOV_a47e4656c51ba617(Client& m,u32 pc,Word p0);
void op_MOV_a59e6e7081f426a2(Client& m,u32 pc,Word p0);
void op_MOV_a941965a1c6bef30(Client& m,u32 pc,Word p0);
void op_MOV_ad7798f55d8b7d78(Client& m,u32 pc,Word p0);
void op_MOV_ad9dd045e2c4c2f8(Client& m,u32 pc,Word p0);
void op_MOV_b6b720d43fb66ec9(Client& m,u32 pc,Word p0);
void op_MOV_c1e3757a356c3fe9(Client& m,u32 pc);
void op_MOV_c2a7f527a5a3cda2(Client& m,u32 pc,Word p0);
void op_MOV_c3c61c2a4f4f3bce(Client& m,u32 pc,Word p0);
void op_MOV_c83e06032c58640f(Client& m,u32 pc,Word p0,Word p1);
void op_MOV_dd153e6db88888fd(Client& m,u32 pc,Word p0);
void op_MOV_e82af6a75c2b6220(Client& m,u32 pc,Word p0);
void op_MOV_ea6f8054ff81a5da(Client& m,u32 pc,Word p0);
void op_MOV_f417114c8e63454e(Client& m,u32 pc,Word p0);
void op_MOV_fdf2aa2635598b86(Client& m,u32 pc,Word p0);
void op_NEG_e1fd48858f487103(Client& m,u32 pc,Word p0,Word p1,Word p2);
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
void op_SBB_edc4dc293d41a473(Client& m,u32 pc);
void op_SETZ_5f5fef40aad71bb8(Client& m,u32 pc);
void op_SUB_63d014e01d912413(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_SUB_ba26fd22aaca87e8(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_TEST_3fbfece0354c46d2(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_TEST_5eb6e693cd8e0fab(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_TEST_7e381868816bff60(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_TEST_c2261b5cf518534a(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_TEST_ee65da633b626277(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_XOR_0614199b9892816d(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_2d07fa81ffdf94a6(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_988346022badd88f(Client& m,u32 pc,Word p0,Word p1,Word p2);
Transfer orphan_004314f0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x4314f0:
// guest 0x4314f0 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x4314f0,0x4u);
case 0x4314f4:
// guest 0x4314f4 size=2 ops=2 kind=native
op_MOV_68e55ef529a9c751(m,0x4314f4);
case 0x4314f6:
// guest 0x4314f6 size=6 ops=3 kind=native
op_MOV_4bbbffe7577ee1ab(m,0x4314f6,0x120u);
case 0x4314fc:
// guest 0x4314fc size=3 ops=3 kind=native
op_MOV_330605df17b1ef73(m,0x4314fc,0x4u);
case 0x4314ff:
// guest 0x4314ff size=6 ops=3 kind=native
op_MOV_4bbbffe7577ee1ab(m,0x4314ff,0x124u);
case 0x431505:
// guest 0x431505 size=3 ops=3 kind=native
op_MOV_c3c61c2a4f4f3bce(m,0x431505,0x8u);
case 0x431508:
// guest 0x431508 size=6 ops=3 kind=native
op_MOV_ad7798f55d8b7d78(m,0x431508,0x128u);
case 0x43150e:
// guest 0x43150e size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x43150e,0x8u);
case 0x431512:
// guest 0x431512 size=2 ops=2 kind=native
op_MOV_68e55ef529a9c751(m,0x431512);
case 0x431514:
// guest 0x431514 size=6 ops=3 kind=native
op_MOV_4bbbffe7577ee1ab(m,0x431514,0x12cu);
case 0x43151a:
// guest 0x43151a size=3 ops=3 kind=native
op_MOV_330605df17b1ef73(m,0x43151a,0x4u);
case 0x43151d:
// guest 0x43151d size=6 ops=3 kind=native
op_MOV_4bbbffe7577ee1ab(m,0x43151d,0x130u);
case 0x431523:
// guest 0x431523 size=3 ops=3 kind=native
op_MOV_c3c61c2a4f4f3bce(m,0x431523,0x8u);
case 0x431526:
// guest 0x431526 size=6 ops=3 kind=native
op_MOV_ad7798f55d8b7d78(m,0x431526,0x134u);
case 0x43152c:
// guest 0x43152c size=3 ops=4 kind=ret
return ret(m,0x43152c,3,8);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_00431530([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x431530:
// guest 0x431530 size=3 ops=9 kind=native
op_SUB_63d014e01d912413(m,0x431530,0x1cu,0x0u,0xffu,0x1u);
case 0x431533:
// guest 0x431533 size=2 ops=10 kind=native
op_FLDZ_435f850761dbc3a5(m,0x431533);
case 0x431535:
// guest 0x431535 size=1 ops=3 kind=native
op_PUSH_24b1b73aeb72c5ef(m,0x431535,0x4u);
case 0x431536:
// guest 0x431536 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x431536,0x4u);
case 0x431537:
// guest 0x431537 size=4 ops=4 kind=native
op_FST_68c91f1707302094(m,0x431537,0x14u);
case 0x43153b:
// guest 0x43153b size=4 ops=4 kind=native
op_FST_68c91f1707302094(m,0x43153b,0x18u);
case 0x43153f:
// guest 0x43153f size=2 ops=1 kind=native
op_MOV_c1e3757a356c3fe9(m,0x43153f);
case 0x431541:
// guest 0x431541 size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x431541,0x8u);
case 0x431545:
// guest 0x431545 size=4 ops=4 kind=native
op_FST_68c91f1707302094(m,0x431545,0x1cu);
case 0x431549:
// guest 0x431549 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x431549,0x4u);
case 0x43154a:
// guest 0x43154a size=4 ops=11 kind=native
op_FSTP_9bde7409f91b7f41(m,0x43154a,0x24u);
case 0x43154e:
// guest 0x43154e size=6 ops=11 kind=native
op_FLD_f2d8f19974761969(m,0x43154e,0x8a8670u);
case 0x431554:
// guest 0x431554 size=4 ops=2 kind=native
op_LEA_2d8411013a7e72a3(m,0x431554,0x14u);
case 0x431558:
// guest 0x431558 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x431558,0x4u);
case 0x431559:
// guest 0x431559 size=4 ops=11 kind=native
op_FSTP_9bde7409f91b7f41(m,0x431559,0x14u);
case 0x43155d:
// guest 0x43155d size=4 ops=3 kind=native
op_MOV_761ebe1786ca85de(m,0x43155d,0x30u);
case 0x431561:
// guest 0x431561 size=6 ops=11 kind=native
op_FLD_f2d8f19974761969(m,0x431561,0x8a89c0u);
case 0x431567:
// guest 0x431567 size=4 ops=2 kind=native
op_LEA_d7305c7721e4857f(m,0x431567,0x14u);
case 0x43156b:
// guest 0x43156b size=4 ops=11 kind=native
op_FSTP_9bde7409f91b7f41(m,0x43156b,0x18u);
case 0x43156f:
// guest 0x43156f size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x43156f,0x4u);
case 0x431570:
// guest 0x431570 size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x431570,0x34u);
case 0x431574:
// guest 0x431574 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x431574,0x4u);
case 0x431575:
// guest 0x431575 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x431575,0x8ab620u,0x4u);
case 0x43157a:
// guest 0x43157a size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x43157a,0x4u);
case 0x43157b:
// guest 0x43157b size=8 ops=3 kind=native
op_MOV_c83e06032c58640f(m,0x43157b,0x20u,0x0u);
case 0x431583:
// guest 0x431583 size=5 ops=3 kind=stop
return stop(0x431583,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4396424,4]]],["CALL",null,[["ram",7240832,4]]]]
case 0x431588:
// guest 0x431588 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x431588,0x18u,0x0u,0xffu,0x1u);
case 0x43158b:
// guest 0x43158b size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x43158b,0x0u,0xffu,0x1u);
case 0x43158d:
// guest 0x43158d size=2 ops=1 kind=branch
return branch(0x0,0x4315e5,0x43158f,op_JZ_e0d8aa90cf1c04fd(m,0x43158d));
case 0x43158f:
// guest 0x43158f size=4 ops=3 kind=native
op_MOV_761ebe1786ca85de(m,0x43158f,0x8u);
case 0x431593:
// guest 0x431593 size=6 ops=10 kind=native
op_CMP_bfe3a576e47aff89(m,0x431593,0xa163b8u,0x0u,0xffu,0x1u);
case 0x431599:
// guest 0x431599 size=2 ops=2 kind=branch
return branch(0x0,0x4315a3,0x43159b,op_JNZ_5ccbdc67fb56dacb(m,0x431599));
case 0x43159b:
// guest 0x43159b size=2 ops=9 kind=native
op_XOR_988346022badd88f(m,0x43159b,0x0u,0xffu,0x1u);
case 0x43159d:
// guest 0x43159d size=4 ops=3 kind=native
op_MOV_84b1df755ba52786(m,0x43159d,0x8u);
case 0x4315a1:
// guest 0x4315a1 size=2 ops=1 kind=branch
return branch(0x0,0x4315b8,0x4315a3,op_JMP_7ecfd8300118249e(m,0x4315a1));
case 0x4315a3:
// guest 0x4315a3 size=2 ops=9 kind=native
op_TEST_7e381868816bff60(m,0x4315a3,0x0u,0xffu,0x1u);
case 0x4315a5:
// guest 0x4315a5 size=2 ops=1 kind=branch
return branch(0x0,0x4315b8,0x4315a7,op_JZ_e0d8aa90cf1c04fd(m,0x4315a5));
case 0x4315a7:
// guest 0x4315a7 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x4315a7,0x4u);
case 0x4315a8:
// guest 0x4315a8 size=5 ops=3 kind=stop
return stop(0x4315a8,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4396461,4]]],["CALL",null,[["ram",7207024,4]]]]
case 0x4315ad:
// guest 0x4315ad size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x4315ad,0x4u,0x0u,0xffu,0x1u);
case 0x4315b0:
// guest 0x4315b0 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x4315b0,0x0u,0xffu,0x1u);
case 0x4315b2:
// guest 0x4315b2 size=2 ops=1 kind=branch
return branch(0x0,0x4315e5,0x4315b4,op_JZ_e0d8aa90cf1c04fd(m,0x4315b2));
case 0x4315b4:
// guest 0x4315b4 size=4 ops=3 kind=native
op_MOV_761ebe1786ca85de(m,0x4315b4,0x8u);
case 0x4315b8:
// guest 0x4315b8 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x4315b8,0x28u);
case 0x4315bc:
// guest 0x4315bc size=5 ops=9 kind=native
op_CMP_fb36a5c327ba6d1d(m,0x4315bc,0xa163b8u,0x0u,0xffu,0x1u);
case 0x4315c1:
// guest 0x4315c1 size=2 ops=2 kind=branch
return branch(0x0,0x4315c7,0x4315c3,op_JNZ_5ccbdc67fb56dacb(m,0x4315c1));
case 0x4315c3:
// guest 0x4315c3 size=2 ops=9 kind=native
op_XOR_2d07fa81ffdf94a6(m,0x4315c3,0x0u,0xffu,0x1u);
case 0x4315c5:
// guest 0x4315c5 size=2 ops=1 kind=branch
return branch(0x0,0x431606,0x4315c7,op_JMP_7ecfd8300118249e(m,0x4315c5));
case 0x4315c7:
// guest 0x4315c7 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x4315c7,0x8a698fu,0x4u);
case 0x4315cc:
// guest 0x4315cc size=4 ops=2 kind=native
op_LEA_d7305c7721e4857f(m,0x4315cc,0x18u);
case 0x4315d0:
// guest 0x4315d0 size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x4315d0,0x4u);
case 0x4315d1:
// guest 0x4315d1 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x4315d1,0x4u);
case 0x4315d2:
// guest 0x4315d2 size=2 ops=1 kind=native
op_MOV_fdf2aa2635598b86(m,0x4315d2,0x1u);
case 0x4315d4:
// guest 0x4315d4 size=5 ops=3 kind=stop
return stop(0x4315d4,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4396505,4]]],["CALL",null,[["ram",6650192,4]]]]
case 0x4315d9:
// guest 0x4315d9 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x4315d9,0xcu,0x0u,0xffu,0x1u);
case 0x4315dc:
// guest 0x4315dc size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x4315dc,0x0u,0xffu,0x1u);
case 0x4315de:
// guest 0x4315de size=3 ops=1 kind=native
op_SETZ_5f5fef40aad71bb8(m,0x4315de);
case 0x4315e1:
// guest 0x4315e1 size=2 ops=9 kind=native
op_TEST_5eb6e693cd8e0fab(m,0x4315e1,0x0u,0xffu,0x1u);
case 0x4315e3:
// guest 0x4315e3 size=2 ops=2 kind=branch
return branch(0x0,0x431602,0x4315e5,op_JNZ_5ccbdc67fb56dacb(m,0x4315e3));
case 0x4315e5:
// guest 0x4315e5 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x4315e5,0xa16b7cu);
case 0x4315ea:
// guest 0x4315ea size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x4315ea,0x8ab5b0u,0x4u);
case 0x4315ef:
// guest 0x4315ef size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x4315ef,0x4u);
case 0x4315f0:
// guest 0x4315f0 size=5 ops=3 kind=stop
return stop(0x4315f0,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4396533,4]]],["CALL",null,[["ram",7212928,4]]]]
case 0x4315f5:
// guest 0x4315f5 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x4315f5,0x8u,0x0u,0xffu,0x1u);
case 0x4315f8:
// guest 0x4315f8 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x4315f8,0x0u,0x4u);
case 0x4315f9:
// guest 0x4315f9 size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x4315f9,0x0u,0xffu,0x1u);
case 0x4315fb:
// guest 0x4315fb size=1 ops=4 kind=native
op_POP_8e4e1da3782a558c(m,0x4315fb,0x0u,0x4u);
case 0x4315fc:
// guest 0x4315fc size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x4315fc,0x1cu,0x0u,0xffu,0x1u);
case 0x4315ff:
// guest 0x4315ff size=3 ops=4 kind=ret
return ret(m,0x4315ff,3,4);
case 0x431602:
// guest 0x431602 size=4 ops=3 kind=native
op_MOV_761ebe1786ca85de(m,0x431602,0x8u);
case 0x431606:
// guest 0x431606 size=4 ops=3 kind=native
op_MOV_3adca3e79f96a7a9(m,0x431606,0x14u);
case 0x43160a:
// guest 0x43160a size=2 ops=10 kind=native
op_FLDZ_435f850761dbc3a5(m,0x43160a);
case 0x43160c:
// guest 0x43160c size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x43160c,0x18u);
case 0x431610:
// guest 0x431610 size=4 ops=30 kind=native
op_FCOMP_0237f524ffc42acf(m,0x431610,0xcu);
case 0x431614:
// guest 0x431614 size=6 ops=3 kind=native
op_MOV_a941965a1c6bef30(m,0x431614,0xa0u);
case 0x43161a:
// guest 0x43161a size=4 ops=3 kind=native
op_MOV_3adca3e79f96a7a9(m,0x43161a,0x1cu);
case 0x43161e:
// guest 0x43161e size=6 ops=3 kind=native
op_MOV_a59e6e7081f426a2(m,0x43161e,0xa4u);
case 0x431624:
// guest 0x431624 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x431624,0x20u);
case 0x431628:
// guest 0x431628 size=6 ops=3 kind=native
op_MOV_a941965a1c6bef30(m,0x431628,0xa8u);
case 0x43162e:
// guest 0x43162e size=6 ops=3 kind=native
op_MOV_a59e6e7081f426a2(m,0x43162e,0xacu);
case 0x431634:
// guest 0x431634 size=2 ops=1 kind=native
op_FNSTSW_10c691fa53441e83(m,0x431634);
case 0x431636:
// guest 0x431636 size=6 ops=3 kind=native
op_MOV_dd153e6db88888fd(m,0x431636,0x9cu);
case 0x43163c:
// guest 0x43163c size=3 ops=9 kind=native
op_TEST_ee65da633b626277(m,0x43163c,0x0u,0x41u,0xffu,0x1u);
case 0x43163f:
// guest 0x43163f size=2 ops=1 kind=branch
return branch(0x0,0x431650,0x431641,op_JP_ed1382f196b32aa0(m,0x43163f));
case 0x431641:
// guest 0x431641 size=5 ops=3 kind=stop
return stop(0x431641,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4396614,4]]],["CALL",null,[["ram",4324384,4]]]]
case 0x431646:
// guest 0x431646 size=4 ops=5 kind=native
op_FADD_47b86abfaa3016ed(m,0x431646,0xcu);
case 0x43164a:
// guest 0x43164a size=4 ops=3 kind=native
op_MOV_761ebe1786ca85de(m,0x43164a,0x8u);
case 0x43164e:
// guest 0x43164e size=2 ops=1 kind=branch
return branch(0x0,0x431656,0x431650,op_JMP_7ecfd8300118249e(m,0x43164e));
case 0x431650:
// guest 0x431650 size=6 ops=11 kind=native
op_FLD_60362c645f1ea5fd(m,0x431650,0x8a86f8u);
case 0x431656:
// guest 0x431656 size=2 ops=9 kind=native
op_TEST_7e381868816bff60(m,0x431656,0x0u,0xffu,0x1u);
case 0x431658:
// guest 0x431658 size=6 ops=11 kind=native
op_FSTP_1a837117d9001702(m,0x431658,0xb0u);
case 0x43165e:
// guest 0x43165e size=4 ops=13 kind=native
op_FLD_851fb6d8c9d54586(m,0x43165e,0x10u);
case 0x431662:
// guest 0x431662 size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x431662,0x4u);
case 0x431663:
// guest 0x431663 size=6 ops=3 kind=native
op_MOV_ea6f8054ff81a5da(m,0x431663,0xbcu);
case 0x431669:
// guest 0x431669 size=6 ops=11 kind=native
op_FSTP_bb7e7b0ff288332f(m,0x431669,0xb8u);
case 0x43166f:
// guest 0x43166f size=6 ops=3 kind=native
op_MOV_76e32c65c08898b4(m,0x43166f,0xbcu);
case 0x431675:
// guest 0x431675 size=2 ops=1 kind=branch
return branch(0x0,0x43167a,0x431677,op_JZ_e0d8aa90cf1c04fd(m,0x431675));
case 0x431677:
// guest 0x431677 size=3 ops=16 kind=native
op_ADD_2b57b3b3706f9539(m,0x431677,0x1u,0x0u,0xffu);
case 0x43167a:
// guest 0x43167a size=2 ops=9 kind=native
op_TEST_3fbfece0354c46d2(m,0x43167a,0x0u,0xffu,0x1u);
case 0x43167c:
// guest 0x43167c size=2 ops=1 kind=branch
return branch(0x0,0x4316b2,0x43167e,op_JZ_e0d8aa90cf1c04fd(m,0x43167c));
case 0x43167e:
// guest 0x43167e size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x43167e,0x0u,0x4u);
case 0x431680:
// guest 0x431680 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x431680,0x8a8cb0u,0x4u);
case 0x431685:
// guest 0x431685 size=5 ops=3 kind=stop
return stop(0x431685,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4396682,4]]],["CALL",null,[["ram",7250432,4]]]]
case 0x43168a:
// guest 0x43168a size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x43168a,0x1u,0x4u);
case 0x43168c:
// guest 0x43168c size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x43168c,0x1u,0x4u);
case 0x43168e:
// guest 0x43168e size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x43168e,0x8ab594u,0x4u);
case 0x431693:
// guest 0x431693 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x431693,0x4u);
case 0x431694:
// guest 0x431694 size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x431694,0x4u);
case 0x431695:
// guest 0x431695 size=5 ops=3 kind=stop
return stop(0x431695,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4396698,4]]],["CALL",null,[["ram",6648128,4]]]]
case 0x43169a:
// guest 0x43169a size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x43169a,0x1cu,0x0u,0xffu,0x1u);
case 0x43169d:
// guest 0x43169d size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x43169d,0x0u,0xffu,0x1u);
case 0x43169f:
// guest 0x43169f size=2 ops=1 kind=branch
return branch(0x0,0x4316b2,0x4316a1,op_JZ_e0d8aa90cf1c04fd(m,0x43169f));
case 0x4316a1:
// guest 0x4316a1 size=3 ops=16 kind=native
op_ADD_f60ca16884b3e32f(m,0x4316a1,0xffffffffu,0x0u,0xffu,0x1u);
case 0x4316a4:
// guest 0x4316a4 size=2 ops=2 kind=branch
return branch(0x0,0x4316b2,0x4316a6,op_JNZ_5ccbdc67fb56dacb(m,0x4316a4));
case 0x4316a6:
// guest 0x4316a6 size=3 ops=3 kind=native
op_MOV_e82af6a75c2b6220(m,0x4316a6,0x4u);
case 0x4316a9:
// guest 0x4316a9 size=3 ops=3 kind=native
op_MOV_b6b720d43fb66ec9(m,0x4316a9,0x18u);
case 0x4316ac:
// guest 0x4316ac size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x4316ac,0x4u);
case 0x4316ad:
// guest 0x4316ad size=2 ops=4 kind=stop
return stop(0x4316ad,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",8,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4396719,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x4316af:
// guest 0x4316af size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x4316af,0x4u,0x0u,0xffu,0x1u);
case 0x4316b2:
// guest 0x4316b2 size=7 ops=9 kind=native
op_ADD_94e7023b1925d6ff(m,0x4316b2,0xa163b8u,0x1u,0x0u,0xffu);
case 0x4316b9:
// guest 0x4316b9 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x4316b9,0x0u,0x4u);
case 0x4316ba:
// guest 0x4316ba size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x4316ba,0x0u,0x4u);
case 0x4316bb:
// guest 0x4316bb size=5 ops=1 kind=native
op_MOV_46a8cf8eab3aa2eb(m,0x4316bb,0xa163b8u);
case 0x4316c0:
// guest 0x4316c0 size=1 ops=4 kind=native
op_POP_8e4e1da3782a558c(m,0x4316c0,0x0u,0x4u);
case 0x4316c1:
// guest 0x4316c1 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x4316c1,0x1cu,0x0u,0xffu,0x1u);
case 0x4316c4:
// guest 0x4316c4 size=3 ops=4 kind=ret
return ret(m,0x4316c4,3,4);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_004316d0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x4316d0:
// guest 0x4316d0 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x4316d0,0x4u);
case 0x4316d1:
// guest 0x4316d1 size=2 ops=10 kind=native
op_FLDZ_435f850761dbc3a5(m,0x4316d1);
case 0x4316d3:
// guest 0x4316d3 size=1 ops=3 kind=native
op_PUSH_24b1b73aeb72c5ef(m,0x4316d3,0x4u);
case 0x4316d4:
// guest 0x4316d4 size=4 ops=3 kind=native
op_MOV_a47e4656c51ba617(m,0x4316d4,0xcu);
case 0x4316d8:
// guest 0x4316d8 size=4 ops=11 kind=native
op_FSTP_9bde7409f91b7f41(m,0x4316d8,0x4u);
case 0x4316dc:
// guest 0x4316dc size=1 ops=3 kind=native
op_PUSH_56e440483f5dfd79(m,0x4316dc,0x4u);
case 0x4316dd:
// guest 0x4316dd size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x4316dd,0x4u);
case 0x4316de:
// guest 0x4316de size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x4316de,0x4u);
case 0x4316df:
// guest 0x4316df size=1 ops=3 kind=native
op_PUSH_24b1b73aeb72c5ef(m,0x4316df,0x4u);
case 0x4316e0:
// guest 0x4316e0 size=2 ops=1 kind=native
op_MOV_c1e3757a356c3fe9(m,0x4316e0);
case 0x4316e2:
// guest 0x4316e2 size=5 ops=3 kind=stop
return stop(0x4316e2,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4396775,4]]],["CALL",null,[["ram",7208480,4]]]]
case 0x4316e7:
// guest 0x4316e7 size=2 ops=1 kind=native
op_MOV_86794c72352c632c(m,0x4316e7);
case 0x4316e9:
// guest 0x4316e9 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x4316e9,0x4u,0x0u,0xffu,0x1u);
case 0x4316ec:
// guest 0x4316ec size=3 ops=10 kind=native
op_CMP_6b937e3b57d246fb(m,0x4316ec,0x2u,0x0u,0xffu,0x1u);
case 0x4316ef:
// guest 0x4316ef size=2 ops=1 kind=branch
return branch(0x0,0x4316fa,0x4316f1,op_JZ_e0d8aa90cf1c04fd(m,0x4316ef));
case 0x4316f1:
// guest 0x4316f1 size=3 ops=10 kind=native
op_CMP_6b937e3b57d246fb(m,0x4316f1,0x3u,0x0u,0xffu,0x1u);
case 0x4316f4:
// guest 0x4316f4 size=6 ops=2 kind=branch
return branch(0x0,0x4317e4,0x4316fa,op_JNZ_2df0f7a9aa93404c(m,0x4316f4));
case 0x4316fa:
// guest 0x4316fa size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x4316fa,0x0u,0x4u);
case 0x4316fc:
// guest 0x4316fc size=1 ops=3 kind=native
op_PUSH_24b1b73aeb72c5ef(m,0x4316fc,0x4u);
case 0x4316fd:
// guest 0x4316fd size=5 ops=3 kind=stop
return stop(0x4316fd,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4396802,4]]],["CALL",null,[["ram",7208544,4]]]]
case 0x431702:
// guest 0x431702 size=2 ops=1 kind=native
op_MOV_92c101bcda0d9013(m,0x431702);
case 0x431704:
// guest 0x431704 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x431704,0x8u,0x0u,0xffu,0x1u);
case 0x431707:
// guest 0x431707 size=2 ops=9 kind=native
op_TEST_3fbfece0354c46d2(m,0x431707,0x0u,0xffu,0x1u);
case 0x431709:
// guest 0x431709 size=2 ops=1 kind=branch
return branch(0x0,0x431727,0x43170b,op_JZ_e0d8aa90cf1c04fd(m,0x431709));
case 0x43170b:
// guest 0x43170b size=3 ops=3 kind=native
op_MOV_3fe2a396a45b4941(m,0x43170b,0x4u);
case 0x43170e:
// guest 0x43170e size=5 ops=9 kind=native
op_CMP_fb36a5c327ba6d1d(m,0x43170e,0xa0e808u,0x0u,0xffu,0x1u);
case 0x431713:
// guest 0x431713 size=2 ops=1 kind=branch
return branch(0x0,0x431733,0x431715,op_JZ_e0d8aa90cf1c04fd(m,0x431713));
case 0x431715:
// guest 0x431715 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x431715,0xa0e808u,0x4u);
case 0x43171a:
// guest 0x43171a size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x43171a,0x4u);
case 0x43171b:
// guest 0x43171b size=5 ops=3 kind=stop
return stop(0x43171b,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4396832,4]]],["CALL",null,[["ram",7165552,4]]]]
case 0x431720:
// guest 0x431720 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x431720,0x8u,0x0u,0xffu,0x1u);
case 0x431723:
// guest 0x431723 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x431723,0x0u,0xffu,0x1u);
case 0x431725:
// guest 0x431725 size=2 ops=2 kind=branch
return branch(0x0,0x431733,0x431727,op_JNZ_5ccbdc67fb56dacb(m,0x431725));
case 0x431727:
// guest 0x431727 size=6 ops=10 kind=native
op_CMP_c7dba8087ad170e0(m,0x431727,0xa163b8u,0x0u,0xffu,0x1u);
case 0x43172d:
// guest 0x43172d size=6 ops=2 kind=branch
return branch(0x0,0x4317e4,0x431733,op_JNZ_2df0f7a9aa93404c(m,0x43172d));
case 0x431733:
// guest 0x431733 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x431733,0x8a698fu,0x4u);
case 0x431738:
// guest 0x431738 size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x431738,0x1cu);
case 0x43173c:
// guest 0x43173c size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x43173c,0x4u);
case 0x43173d:
// guest 0x43173d size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x43173d,0x1u,0x4u);
case 0x43173f:
// guest 0x43173f size=1 ops=3 kind=native
op_PUSH_24b1b73aeb72c5ef(m,0x43173f,0x4u);
case 0x431740:
// guest 0x431740 size=5 ops=3 kind=stop
return stop(0x431740,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4396869,4]]],["CALL",null,[["ram",7208544,4]]]]
case 0x431745:
// guest 0x431745 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x431745,0x8u,0x0u,0xffu,0x1u);
case 0x431748:
// guest 0x431748 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x431748,0x4u);
case 0x431749:
// guest 0x431749 size=5 ops=3 kind=stop
return stop(0x431749,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4396878,4]]],["CALL",null,[["ram",6649808,4]]]]
case 0x43174e:
// guest 0x43174e size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x43174e,0xcu,0x0u,0xffu,0x1u);
case 0x431751:
// guest 0x431751 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x431751,0x0u,0xffu,0x1u);
case 0x431753:
// guest 0x431753 size=6 ops=2 kind=branch
return branch(0x0,0x4317e4,0x431759,op_JNZ_2df0f7a9aa93404c(m,0x431753));
case 0x431759:
// guest 0x431759 size=3 ops=10 kind=native
op_CMP_6b937e3b57d246fb(m,0x431759,0x3u,0x0u,0xffu,0x1u);
case 0x43175c:
// guest 0x43175c size=2 ops=2 kind=branch
return branch(0x0,0x431780,0x43175e,op_JNZ_5ccbdc67fb56dacb(m,0x43175c));
case 0x43175e:
// guest 0x43175e size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x43175e,0x8a698fu,0x4u);
case 0x431763:
// guest 0x431763 size=4 ops=2 kind=native
op_LEA_2d8411013a7e72a3(m,0x431763,0x14u);
case 0x431767:
// guest 0x431767 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x431767,0x4u);
case 0x431768:
// guest 0x431768 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x431768,0x2u,0x4u);
case 0x43176a:
// guest 0x43176a size=1 ops=3 kind=native
op_PUSH_24b1b73aeb72c5ef(m,0x43176a,0x4u);
case 0x43176b:
// guest 0x43176b size=5 ops=3 kind=stop
return stop(0x43176b,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4396912,4]]],["CALL",null,[["ram",7208544,4]]]]
case 0x431770:
// guest 0x431770 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x431770,0x8u,0x0u,0xffu,0x1u);
case 0x431773:
// guest 0x431773 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x431773,0x4u);
case 0x431774:
// guest 0x431774 size=5 ops=3 kind=stop
return stop(0x431774,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4396921,4]]],["CALL",null,[["ram",6649808,4]]]]
case 0x431779:
// guest 0x431779 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x431779,0xcu,0x0u,0xffu,0x1u);
case 0x43177c:
// guest 0x43177c size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x43177c,0x0u,0xffu,0x1u);
case 0x43177e:
// guest 0x43177e size=2 ops=2 kind=branch
return branch(0x0,0x4317e4,0x431780,op_JNZ_5ccbdc67fb56dacb(m,0x43177e));
case 0x431780:
// guest 0x431780 size=6 ops=3 kind=native
op_MOV_ad9dd045e2c4c2f8(m,0x431780,0x154u);
case 0x431786:
// guest 0x431786 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x431786,0x0u,0xffu,0x1u);
case 0x431788:
// guest 0x431788 size=2 ops=1 kind=branch
return branch(0x0,0x4317a4,0x43178a,op_JZ_e0d8aa90cf1c04fd(m,0x431788));
case 0x43178a:
// guest 0x43178a size=3 ops=16 kind=native
op_ADD_f60ca16884b3e32f(m,0x43178a,0xffffffffu,0x0u,0xffu,0x1u);
case 0x43178d:
// guest 0x43178d size=6 ops=3 kind=native
op_MOV_ad9dd045e2c4c2f8(m,0x43178d,0x154u);
case 0x431793:
// guest 0x431793 size=3 ops=11 kind=native
op_CMP_c3abce8883c3a824(m,0x431793,0x0u,0xffu,0x1u);
case 0x431796:
// guest 0x431796 size=2 ops=2 kind=branch
return branch(0x0,0x4317a4,0x431798,op_JNZ_5ccbdc67fb56dacb(m,0x431796));
case 0x431798:
// guest 0x431798 size=3 ops=3 kind=native
op_MOV_330605df17b1ef73(m,0x431798,0x4u);
case 0x43179b:
// guest 0x43179b size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x43179b,0x4u);
case 0x43179c:
// guest 0x43179c size=3 ops=3 kind=native
op_MOV_48204b22241ef6ba(m,0x43179c,0x18u);
case 0x43179f:
// guest 0x43179f size=2 ops=4 kind=stop
return stop(0x43179f,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",0,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4396961,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x4317a1:
// guest 0x4317a1 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x4317a1,0x4u,0x0u,0xffu,0x1u);
case 0x4317a4:
// guest 0x4317a4 size=4 ops=13 kind=native
op_FLD_851fb6d8c9d54586(m,0x4317a4,0x18u);
case 0x4317a8:
// guest 0x4317a8 size=2 ops=1 kind=native
op_MOV_5a31eb65ba2b5640(m,0x4317a8);
case 0x4317aa:
// guest 0x4317aa size=5 ops=9 kind=native
op_SUB_ba26fd22aaca87e8(m,0x4317aa,0xa163b8u,0x0u,0xffu,0x1u);
case 0x4317af:
// guest 0x4317af size=6 ops=11 kind=native
op_FSTP_bb7e7b0ff288332f(m,0x4317af,0x158u);
case 0x4317b5:
// guest 0x4317b5 size=4 ops=13 kind=native
op_FLD_851fb6d8c9d54586(m,0x4317b5,0x10u);
case 0x4317b9:
// guest 0x4317b9 size=2 ops=9 kind=native
op_NEG_e1fd48858f487103(m,0x4317b9,0x0u,0xffu,0x1u);
case 0x4317bb:
// guest 0x4317bb size=2 ops=15 kind=native
op_SBB_edc4dc293d41a473(m,0x4317bb);
case 0x4317bd:
// guest 0x4317bd size=6 ops=11 kind=native
op_FSTP_bb7e7b0ff288332f(m,0x4317bd,0x15cu);
case 0x4317c3:
// guest 0x4317c3 size=2 ops=9 kind=native
op_AND_be9648ff32619e64(m,0x4317c3,0x0u,0xffu,0x1u);
case 0x4317c5:
// guest 0x4317c5 size=6 ops=3 kind=native
op_MOV_a59e6e7081f426a2(m,0x4317c5,0x154u);
case 0x4317cb:
// guest 0x4317cb size=2 ops=1 kind=branch
return branch(0x0,0x4317d0,0x4317cd,op_JZ_e0d8aa90cf1c04fd(m,0x4317cb));
case 0x4317cd:
// guest 0x4317cd size=3 ops=16 kind=native
op_ADD_8b05f39a053b78e4(m,0x4317cd,0x1u,0x0u,0xffu);
case 0x4317d0:
// guest 0x4317d0 size=7 ops=9 kind=native
op_ADD_94e7023b1925d6ff(m,0x4317d0,0xa163b8u,0x1u,0x0u,0xffu);
case 0x4317d7:
// guest 0x4317d7 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x4317d7,0x0u,0x4u);
case 0x4317d8:
// guest 0x4317d8 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x4317d8,0x0u,0x4u);
case 0x4317d9:
// guest 0x4317d9 size=1 ops=4 kind=native
op_POP_c9591e7b2ab3b66e(m,0x4317d9,0x0u,0x4u);
case 0x4317da:
// guest 0x4317da size=5 ops=1 kind=native
op_MOV_46a8cf8eab3aa2eb(m,0x4317da,0xa163b8u);
case 0x4317df:
// guest 0x4317df size=1 ops=4 kind=native
op_POP_8e4e1da3782a558c(m,0x4317df,0x0u,0x4u);
case 0x4317e0:
// guest 0x4317e0 size=1 ops=4 kind=native
op_POP_14fcfe732448b21f(m,0x4317e0,0x0u,0x4u);
case 0x4317e1:
// guest 0x4317e1 size=3 ops=4 kind=ret
return ret(m,0x4317e1,3,4);
case 0x4317e4:
// guest 0x4317e4 size=6 ops=1 kind=native
op_MOV_4b4fc91b977cffc9(m,0x4317e4,0xa16b7cu);
case 0x4317ea:
// guest 0x4317ea size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x4317ea,0x8ab628u,0x4u);
case 0x4317ef:
// guest 0x4317ef size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x4317ef,0x4u);
case 0x4317f0:
// guest 0x4317f0 size=5 ops=3 kind=stop
return stop(0x4317f0,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4397045,4]]],["CALL",null,[["ram",7212928,4]]]]
case 0x4317f5:
// guest 0x4317f5 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x4317f5,0x8u,0x0u,0xffu,0x1u);
case 0x4317f8:
// guest 0x4317f8 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x4317f8,0x0u,0x4u);
case 0x4317f9:
// guest 0x4317f9 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x4317f9,0x0u,0x4u);
case 0x4317fa:
// guest 0x4317fa size=1 ops=4 kind=native
op_POP_c9591e7b2ab3b66e(m,0x4317fa,0x0u,0x4u);
case 0x4317fb:
// guest 0x4317fb size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x4317fb,0x0u,0xffu,0x1u);
case 0x4317fd:
// guest 0x4317fd size=1 ops=4 kind=native
op_POP_8e4e1da3782a558c(m,0x4317fd,0x0u,0x4u);
case 0x4317fe:
// guest 0x4317fe size=1 ops=4 kind=native
op_POP_14fcfe732448b21f(m,0x4317fe,0x0u,0x4u);
case 0x4317ff:
// guest 0x4317ff size=3 ops=4 kind=ret
return ret(m,0x4317ff,3,4);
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
void op_ADD_94e7023b1925d6ff(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_ADD_dfd62e4b60490364(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_CMP_4c064ebb3d766765(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_CMP_9d16d1a8d9ddb8ab(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_CMP_a464215152afeff3(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_CMP_f873eabc3686b2f5(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_CMP_fb36a5c327ba6d1d(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_FLD_851fb6d8c9d54586(Client& m,u32 pc,Word p0);
void op_FSTP_226493a4fbf806de(Client& m,u32 pc,Word p0);
void op_FSTP_9bde7409f91b7f41(Client& m,u32 pc,Word p0);
bool op_JG_bfb2e51c820b5700(Client& m,u32 pc);
bool op_JLE_bf543d85f3332a59(Client& m,u32 pc);
bool op_JL_b9a283ed618e58f8(Client& m,u32 pc);
bool op_JMP_7ecfd8300118249e(Client& m,u32 pc);
bool op_JNZ_5ccbdc67fb56dacb(Client& m,u32 pc);
bool op_JZ_e0d8aa90cf1c04fd(Client& m,u32 pc);
void op_LEA_2d8411013a7e72a3(Client& m,u32 pc,Word p0);
void op_LEA_527d6763605e57c2(Client& m,u32 pc,Word p0);
void op_MOV_1b11c1f2d973ec23(Client& m,u32 pc,Word p0);
void op_MOV_46a8cf8eab3aa2eb(Client& m,u32 pc,Word p0);
void op_MOV_4b4fc91b977cffc9(Client& m,u32 pc,Word p0);
void op_MOV_6303a8e1b42e333f(Client& m,u32 pc,Word p0);
void op_MOV_63b216522e4b44f9(Client& m,u32 pc,Word p0);
void op_MOV_761ebe1786ca85de(Client& m,u32 pc,Word p0);
void op_MOV_86794c72352c632c(Client& m,u32 pc);
void op_MOV_89ffe8f6a817ff77(Client& m,u32 pc,Word p0);
void op_MOV_8b10f80f36ad105b(Client& m,u32 pc,Word p0);
void op_MOV_8be12c9a46170648(Client& m,u32 pc,Word p0);
void op_MOV_8f21430372f5355d(Client& m,u32 pc,Word p0);
void op_MOV_91db794c93bd77ed(Client& m,u32 pc,Word p0);
void op_MOV_b87d0a0348ea1f83(Client& m,u32 pc,Word p0);
void op_MOV_c06c291ceeb25a29(Client& m,u32 pc);
void op_MOV_c2a7f527a5a3cda2(Client& m,u32 pc,Word p0);
void op_MOV_d54a056f93ba8540(Client& m,u32 pc,Word p0);
void op_MOV_e1cb3f41e32d91f2(Client& m,u32 pc);
void op_MOV_e28d5275cc42dd1f(Client& m,u32 pc,Word p0);
void op_MOV_e327c0b14d423e33(Client& m,u32 pc,Word p0);
void op_MOV_f417114c8e63454e(Client& m,u32 pc,Word p0);
void op_NEG_2803a3df8f7b9caf(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_OR_1bac2c53b12de33c(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_OR_866768ce43d09f59(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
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
void op_SHL_2f676db7c8df5398(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_SHL_73fcec1fee8aaf0c(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_SUB_63d014e01d912413(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_SUB_fc7e9c8985379293(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_TEST_7e381868816bff60(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_TEST_c2261b5cf518534a(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_0614199b9892816d(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_9432f76ef7cde200(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_a8cefc00da30e093(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_d9ea3496ba8ea4db(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_dc820edabcaca19a(Client& m,u32 pc,Word p0,Word p1,Word p2);
Transfer orphan_0046a1b0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x46a1b0:
// guest 0x46a1b0 size=4 ops=13 kind=native
op_FLD_851fb6d8c9d54586(m,0x46a1b0,0x10u);
case 0x46a1b4:
// guest 0x46a1b4 size=3 ops=9 kind=native
op_SUB_63d014e01d912413(m,0x46a1b4,0x10u,0x0u,0xffu,0x1u);
case 0x46a1b7:
// guest 0x46a1b7 size=4 ops=11 kind=native
op_FSTP_9bde7409f91b7f41(m,0x46a1b7,0xcu);
case 0x46a1bb:
// guest 0x46a1bb size=4 ops=13 kind=native
op_FLD_851fb6d8c9d54586(m,0x46a1bb,0x1cu);
case 0x46a1bf:
// guest 0x46a1bf size=4 ops=11 kind=native
op_FSTP_9bde7409f91b7f41(m,0x46a1bf,0x8u);
case 0x46a1c3:
// guest 0x46a1c3 size=4 ops=13 kind=native
op_FLD_851fb6d8c9d54586(m,0x46a1c3,0x18u);
case 0x46a1c7:
// guest 0x46a1c7 size=4 ops=11 kind=native
op_FSTP_9bde7409f91b7f41(m,0x46a1c7,0x4u);
case 0x46a1cb:
// guest 0x46a1cb size=4 ops=13 kind=native
op_FLD_851fb6d8c9d54586(m,0x46a1cb,0x14u);
case 0x46a1cf:
// guest 0x46a1cf size=3 ops=10 kind=native
op_FSTP_226493a4fbf806de(m,0x46a1cf,0x0u);
case 0x46a1d2:
// guest 0x46a1d2 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x46a1d2,0x4u);
case 0x46a1d3:
// guest 0x46a1d3 size=5 ops=3 kind=stop
return stop(0x46a1d3,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4628952,4]]],["CALL",null,[["ram",6909172,4]]]]
case 0x46a1d8:
// guest 0x46a1d8 size=3 ops=4 kind=ret
return ret(m,0x46a1d8,3,16);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_0046a860([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x46a860:
// guest 0x46a860 size=6 ops=1 kind=native
op_MOV_4b4fc91b977cffc9(m,0x46a860,0xa56800u);
case 0x46a866:
// guest 0x46a866 size=1 ops=3 kind=native
op_PUSH_24b1b73aeb72c5ef(m,0x46a866,0x4u);
case 0x46a867:
// guest 0x46a867 size=2 ops=9 kind=native
op_XOR_9432f76ef7cde200(m,0x46a867,0x0u,0xffu,0x1u);
case 0x46a869:
// guest 0x46a869 size=2 ops=10 kind=native
op_CMP_a464215152afeff3(m,0x46a869,0x0u,0xffu,0x1u);
case 0x46a86b:
// guest 0x46a86b size=6 ops=1 kind=native
op_MOV_6303a8e1b42e333f(m,0x46a86b,0xa5681du);
case 0x46a871:
// guest 0x46a871 size=2 ops=2 kind=branch
return branch(0x0,0x46a885,0x46a873,op_JNZ_5ccbdc67fb56dacb(m,0x46a871));
case 0x46a873:
// guest 0x46a873 size=6 ops=10 kind=native
op_CMP_9d16d1a8d9ddb8ab(m,0x46a873,0xa56804u,0x0u,0xffu,0x1u);
case 0x46a879:
// guest 0x46a879 size=2 ops=2 kind=branch
return branch(0x0,0x46a88a,0x46a87b,op_JNZ_5ccbdc67fb56dacb(m,0x46a879));
case 0x46a87b:
// guest 0x46a87b size=6 ops=10 kind=native
op_CMP_9d16d1a8d9ddb8ab(m,0x46a87b,0xa56805u,0x0u,0xffu,0x1u);
case 0x46a881:
// guest 0x46a881 size=2 ops=1 kind=branch
return branch(0x0,0x46a8aa,0x46a883,op_JZ_e0d8aa90cf1c04fd(m,0x46a881));
case 0x46a883:
// guest 0x46a883 size=2 ops=1 kind=branch
return branch(0x0,0x46a88a,0x46a885,op_JMP_7ecfd8300118249e(m,0x46a883));
case 0x46a885:
// guest 0x46a885 size=5 ops=3 kind=stop
return stop(0x46a885,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4630666,4]]],["CALL",null,[["ram",4816704,4]]]]
case 0x46a88a:
// guest 0x46a88a size=6 ops=10 kind=native
op_CMP_9d16d1a8d9ddb8ab(m,0x46a88a,0xa5681cu,0x0u,0xffu,0x1u);
case 0x46a890:
// guest 0x46a890 size=6 ops=1 kind=native
op_MOV_1b11c1f2d973ec23(m,0x46a890,0xa56800u);
case 0x46a896:
// guest 0x46a896 size=2 ops=1 kind=branch
return branch(0x0,0x46a89e,0x46a898,op_JZ_e0d8aa90cf1c04fd(m,0x46a896));
case 0x46a898:
// guest 0x46a898 size=6 ops=1 kind=native
op_MOV_1b11c1f2d973ec23(m,0x46a898,0xa56800u);
case 0x46a89e:
// guest 0x46a89e size=6 ops=1 kind=native
op_MOV_6303a8e1b42e333f(m,0x46a89e,0xa56805u);
case 0x46a8a4:
// guest 0x46a8a4 size=6 ops=1 kind=native
op_MOV_6303a8e1b42e333f(m,0x46a8a4,0xa56804u);
case 0x46a8aa:
// guest 0x46a8aa size=1 ops=4 kind=native
op_POP_8e4e1da3782a558c(m,0x46a8aa,0x0u,0x4u);
case 0x46a8ab:
// guest 0x46a8ab size=1 ops=3 kind=ret
return ret(m,0x46a8ab,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_0046da50([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x46da50:
// guest 0x46da50 size=6 ops=9 kind=native
op_SUB_fc7e9c8985379293(m,0x46da50,0x10cu,0x0u,0xffu,0x1u);
case 0x46da56:
// guest 0x46da56 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x46da56,0xa14188u);
case 0x46da5b:
// guest 0x46da5b size=2 ops=9 kind=native
op_XOR_a8cefc00da30e093(m,0x46da5b,0x0u,0xffu,0x1u);
case 0x46da5d:
// guest 0x46da5d size=7 ops=3 kind=native
op_MOV_63b216522e4b44f9(m,0x46da5d,0x108u);
case 0x46da64:
// guest 0x46da64 size=1 ops=3 kind=native
op_PUSH_24b1b73aeb72c5ef(m,0x46da64,0x4u);
case 0x46da65:
// guest 0x46da65 size=7 ops=3 kind=native
op_MOV_91db794c93bd77ed(m,0x46da65,0x114u);
case 0x46da6c:
// guest 0x46da6c size=1 ops=3 kind=native
op_PUSH_56e440483f5dfd79(m,0x46da6c,0x4u);
case 0x46da6d:
// guest 0x46da6d size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x46da6d,0x4u);
case 0x46da6e:
// guest 0x46da6e size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x46da6e,0x4u);
case 0x46da6f:
// guest 0x46da6f size=2 ops=9 kind=native
op_XOR_d9ea3496ba8ea4db(m,0x46da6f,0x0u,0xffu,0x1u);
case 0x46da71:
// guest 0x46da71 size=1 ops=3 kind=native
op_PUSH_24b1b73aeb72c5ef(m,0x46da71,0x4u);
case 0x46da72:
// guest 0x46da72 size=4 ops=3 kind=native
op_MOV_8b10f80f36ad105b(m,0x46da72,0x18u);
case 0x46da76:
// guest 0x46da76 size=4 ops=3 kind=native
op_MOV_8b10f80f36ad105b(m,0x46da76,0x14u);
case 0x46da7a:
// guest 0x46da7a size=5 ops=3 kind=stop
return stop(0x46da7a,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4643455,4]]],["CALL",null,[["ram",7208480,4]]]]
case 0x46da7f:
// guest 0x46da7f size=2 ops=1 kind=native
op_MOV_86794c72352c632c(m,0x46da7f);
case 0x46da81:
// guest 0x46da81 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x46da81,0x4u,0x0u,0xffu,0x1u);
case 0x46da84:
// guest 0x46da84 size=2 ops=10 kind=native
op_CMP_f873eabc3686b2f5(m,0x46da84,0x0u,0xffu,0x1u);
case 0x46da86:
// guest 0x46da86 size=2 ops=3 kind=branch
return branch(0x0,0x46dae2,0x46da88,op_JLE_bf543d85f3332a59(m,0x46da86));
case 0x46da88:
// guest 0x46da88 size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x46da88,0x4u);
case 0x46da89:
// guest 0x46da89 size=1 ops=3 kind=native
op_PUSH_24b1b73aeb72c5ef(m,0x46da89,0x4u);
case 0x46da8a:
// guest 0x46da8a size=5 ops=3 kind=stop
return stop(0x46da8a,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4643471,4]]],["CALL",null,[["ram",7208544,4]]]]
case 0x46da8f:
// guest 0x46da8f size=2 ops=1 kind=native
op_MOV_e1cb3f41e32d91f2(m,0x46da8f);
case 0x46da91:
// guest 0x46da91 size=3 ops=3 kind=native
op_MOV_d54a056f93ba8540(m,0x46da91,0x4u);
case 0x46da94:
// guest 0x46da94 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x46da94,0x8u,0x0u,0xffu,0x1u);
case 0x46da97:
// guest 0x46da97 size=5 ops=9 kind=native
op_CMP_fb36a5c327ba6d1d(m,0x46da97,0xa1e7e8u,0x0u,0xffu,0x1u);
case 0x46da9c:
// guest 0x46da9c size=2 ops=1 kind=branch
return branch(0x0,0x46dab0,0x46da9e,op_JZ_e0d8aa90cf1c04fd(m,0x46da9c));
case 0x46da9e:
// guest 0x46da9e size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x46da9e,0xa1e7e8u,0x4u);
case 0x46daa3:
// guest 0x46daa3 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x46daa3,0x4u);
case 0x46daa4:
// guest 0x46daa4 size=5 ops=3 kind=stop
return stop(0x46daa4,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4643497,4]]],["CALL",null,[["ram",7165552,4]]]]
case 0x46daa9:
// guest 0x46daa9 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x46daa9,0x8u,0x0u,0xffu,0x1u);
case 0x46daac:
// guest 0x46daac size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x46daac,0x0u,0xffu,0x1u);
case 0x46daae:
// guest 0x46daae size=2 ops=1 kind=branch
return branch(0x0,0x46db28,0x46dab0,op_JZ_e0d8aa90cf1c04fd(m,0x46daae));
case 0x46dab0:
// guest 0x46dab0 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x46dab0,0x4u);
case 0x46dab1:
// guest 0x46dab1 size=5 ops=3 kind=stop
return stop(0x46dab1,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4643510,4]]],["CALL",null,[["ram",7360928,4]]]]
case 0x46dab6:
// guest 0x46dab6 size=2 ops=1 kind=native
op_MOV_c06c291ceeb25a29(m,0x46dab6);
case 0x46dab8:
// guest 0x46dab8 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x46dab8,0x4u,0x0u,0xffu,0x1u);
case 0x46dabb:
// guest 0x46dabb size=2 ops=9 kind=native
op_TEST_7e381868816bff60(m,0x46dabb,0x0u,0xffu,0x1u);
case 0x46dabd:
// guest 0x46dabd size=2 ops=2 kind=branch
return branch(0x0,0x46dace,0x46dabf,op_JL_b9a283ed618e58f8(m,0x46dabd));
case 0x46dabf:
// guest 0x46dabf size=5 ops=1 kind=native
op_MOV_46a8cf8eab3aa2eb(m,0x46dabf,0x1u);
case 0x46dac4:
// guest 0x46dac4 size=2 ops=41 kind=native
op_SHL_73fcec1fee8aaf0c(m,0x46dac4,0x1fu,0x0u,0x1u,0xffu);
case 0x46dac6:
// guest 0x46dac6 size=4 ops=15 kind=native
op_OR_1bac2c53b12de33c(m,0x46dac6,0x14u,0x0u,0xffu,0x1u);
case 0x46daca:
// guest 0x46daca size=2 ops=9 kind=native
op_TEST_7e381868816bff60(m,0x46daca,0x0u,0xffu,0x1u);
case 0x46dacc:
// guest 0x46dacc size=2 ops=4 kind=branch
return branch(0x0,0x46dadb,0x46dace,op_JG_bfb2e51c820b5700(m,0x46dacc));
case 0x46dace:
// guest 0x46dace size=2 ops=9 kind=native
op_NEG_2803a3df8f7b9caf(m,0x46dace,0x0u,0xffu,0x1u);
case 0x46dad0:
// guest 0x46dad0 size=5 ops=1 kind=native
op_MOV_8be12c9a46170648(m,0x46dad0,0x1u);
case 0x46dad5:
// guest 0x46dad5 size=2 ops=41 kind=native
op_SHL_2f676db7c8df5398(m,0x46dad5,0x1fu,0x0u,0x1u,0xffu);
case 0x46dad7:
// guest 0x46dad7 size=4 ops=15 kind=native
op_OR_866768ce43d09f59(m,0x46dad7,0x10u,0x0u,0xffu,0x1u);
case 0x46dadb:
// guest 0x46dadb size=3 ops=9 kind=native
op_ADD_dfd62e4b60490364(m,0x46dadb,0x1u,0x0u,0xffu);
case 0x46dade:
// guest 0x46dade size=2 ops=10 kind=native
op_CMP_4c064ebb3d766765(m,0x46dade,0x0u,0xffu,0x1u);
case 0x46dae0:
// guest 0x46dae0 size=2 ops=2 kind=branch
return branch(0x0,0x46da88,0x46dae2,op_JL_b9a283ed618e58f8(m,0x46dae0));
case 0x46dae2:
// guest 0x46dae2 size=4 ops=3 kind=native
op_MOV_761ebe1786ca85de(m,0x46dae2,0x10u);
case 0x46dae6:
// guest 0x46dae6 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x46dae6,0x14u);
case 0x46daea:
// guest 0x46daea size=6 ops=1 kind=native
op_MOV_e28d5275cc42dd1f(m,0x46daea,0xa56818u);
case 0x46daf0:
// guest 0x46daf0 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x46daf0,0x0u,0x4u);
case 0x46daf2:
// guest 0x46daf2 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x46daf2,0xa567a8u);
case 0x46daf7:
// guest 0x46daf7 size=5 ops=1 kind=native
op_MOV_89ffe8f6a817ff77(m,0x46daf7,0xa56814u);
case 0x46dafc:
// guest 0x46dafc size=5 ops=3 kind=stop
return stop(0x46dafc,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4643585,4]]],["CALL",null,[["ram",4642144,4]]]]
case 0x46db01:
// guest 0x46db01 size=7 ops=9 kind=native
op_ADD_94e7023b1925d6ff(m,0x46db01,0xa163b8u,0x1u,0x0u,0xffu);
case 0x46db08:
// guest 0x46db08 size=5 ops=1 kind=native
op_MOV_46a8cf8eab3aa2eb(m,0x46db08,0xa163b8u);
case 0x46db0d:
// guest 0x46db0d size=7 ops=3 kind=native
op_MOV_e327c0b14d423e33(m,0x46db0d,0x118u);
case 0x46db14:
// guest 0x46db14 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x46db14,0x0u,0x4u);
case 0x46db15:
// guest 0x46db15 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x46db15,0x0u,0x4u);
case 0x46db16:
// guest 0x46db16 size=1 ops=4 kind=native
op_POP_c9591e7b2ab3b66e(m,0x46db16,0x0u,0x4u);
case 0x46db17:
// guest 0x46db17 size=1 ops=4 kind=native
op_POP_8e4e1da3782a558c(m,0x46db17,0x0u,0x4u);
case 0x46db18:
// guest 0x46db18 size=2 ops=9 kind=native
op_XOR_dc820edabcaca19a(m,0x46db18,0x0u,0xffu,0x1u);
case 0x46db1a:
// guest 0x46db1a size=5 ops=3 kind=stop
return stop(0x46db1a,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4643615,4]]],["CALL",null,[["ram",6900622,4]]]]
case 0x46db1f:
// guest 0x46db1f size=6 ops=9 kind=native
op_ADD_2d4fe9db3b8a8907(m,0x46db1f,0x10cu,0x0u,0xffu,0x1u);
case 0x46db25:
// guest 0x46db25 size=3 ops=4 kind=ret
return ret(m,0x46db25,3,4);
case 0x46db28:
// guest 0x46db28 size=3 ops=9 kind=native
op_ADD_dfd62e4b60490364(m,0x46db28,0x1u,0x0u,0xffu);
case 0x46db2b:
// guest 0x46db2b size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x46db2b,0x4u);
case 0x46db2c:
// guest 0x46db2c size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x46db2c,0x1cu);
case 0x46db30:
// guest 0x46db30 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x46db30,0x8af830u,0x4u);
case 0x46db35:
// guest 0x46db35 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x46db35,0x4u);
case 0x46db36:
// guest 0x46db36 size=6 ops=4 kind=stop
return stop(0x46db36,"CALL","import:MSVCR80.dll!sprintf"); // [["COPY",["unique",388864,4],[["ram",9061968,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4643644,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x46db3c:
// guest 0x46db3c size=6 ops=1 kind=native
op_MOV_8f21430372f5355d(m,0x46db3c,0xa16b7cu);
case 0x46db42:
// guest 0x46db42 size=4 ops=2 kind=native
op_LEA_2d8411013a7e72a3(m,0x46db42,0x24u);
case 0x46db46:
// guest 0x46db46 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x46db46,0x4u);
case 0x46db47:
// guest 0x46db47 size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x46db47,0x4u);
case 0x46db48:
// guest 0x46db48 size=5 ops=3 kind=stop
return stop(0x46db48,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4643661,4]]],["CALL",null,[["ram",7212928,4]]]]
case 0x46db4d:
// guest 0x46db4d size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x46db4d,0x14u,0x0u,0xffu,0x1u);
case 0x46db50:
// guest 0x46db50 size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x46db50,0x0u,0xffu,0x1u);
case 0x46db52:
// guest 0x46db52 size=2 ops=1 kind=branch
return branch(0x0,0x46db0d,0x46db54,op_JMP_7ecfd8300118249e(m,0x46db52));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
}
#include "repe_cmpsb.hpp"
#include "string_step.hpp"
#include "service.hpp"
#include "text_calls.hpp"
namespace whole {
void op_ADD_3a8b8b9c602f8fa7(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_ADD_550b8d89abd783d6(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_ADD_b7aa4c46d8310d22(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_ADD_dfd62e4b60490364(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_ADD_e76138968083786c(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_CMP_50d4a3407488e48a(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_CMP_61eb04eb90b4a2ae(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_CMP_8f96b4c0e216a6b9(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_CMP_c195c014043ee9ad(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_CMP_d34469381b774082(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_CMP_d9c0bfc7084a2472(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
bool op_JMP_7ecfd8300118249e(Client& m,u32 pc);
bool op_JNZ_5ccbdc67fb56dacb(Client& m,u32 pc);
bool op_JZ_e0d8aa90cf1c04fd(Client& m,u32 pc);
void op_LEA_130ecc3140f7774b(Client& m,u32 pc,Word p0);
void op_LEA_15c966e1b6d13e5d(Client& m,u32 pc);
void op_MOV_014fcc9a98f4b89b(Client& m,u32 pc,Word p0);
void op_MOV_26f86c357500c848(Client& m,u32 pc);
void op_MOV_3971aa78323acfd3(Client& m,u32 pc,Word p0);
void op_MOV_3adca3e79f96a7a9(Client& m,u32 pc,Word p0);
void op_MOV_3f6cc9b39350daeb(Client& m,u32 pc);
void op_MOV_564004cbb8c33bd4(Client& m,u32 pc,Word p0);
void op_MOV_5bc99aa583501a70(Client& m,u32 pc);
void op_MOV_5c1ce5c6fa09567e(Client& m,u32 pc,Word p0);
void op_MOV_6e0802417e702389(Client& m,u32 pc);
void op_MOV_84b1df755ba52786(Client& m,u32 pc,Word p0);
void op_MOV_86794c72352c632c(Client& m,u32 pc);
void op_MOV_9b10c90d8efc1464(Client& m,u32 pc);
void op_MOV_c06c291ceeb25a29(Client& m,u32 pc);
void op_MOV_c3c61c2a4f4f3bce(Client& m,u32 pc,Word p0);
void op_MOV_c44e57ed66fe62b2(Client& m,u32 pc,Word p0);
void op_MOV_d54a056f93ba8540(Client& m,u32 pc,Word p0);
void op_MOV_da480d475e6ba46a(Client& m,u32 pc);
void op_MOV_e1cb3f41e32d91f2(Client& m,u32 pc);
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
void op_PUSH_a7e08b55719694fe(Client& m,u32 pc,Word p0);
void op_XOR_bad1329b5002a278(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_d9ea3496ba8ea4db(Client& m,u32 pc,Word p0,Word p1,Word p2);
Transfer orphan_0048b420([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x48b420:
// guest 0x48b420 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x48b420,0x4u);
case 0x48b421:
// guest 0x48b421 size=1 ops=3 kind=native
op_PUSH_24b1b73aeb72c5ef(m,0x48b421,0x4u);
case 0x48b422:
// guest 0x48b422 size=1 ops=3 kind=native
op_PUSH_56e440483f5dfd79(m,0x48b422,0x4u);
case 0x48b423:
// guest 0x48b423 size=2 ops=1 kind=native
op_MOV_9b10c90d8efc1464(m,0x48b423);
case 0x48b425:
// guest 0x48b425 size=4 ops=12 kind=native
op_CMP_d9c0bfc7084a2472(m,0x48b425,0x8u,0x0u,0xffu,0x1u);
case 0x48b429:
// guest 0x48b429 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x48b429,0x4u);
case 0x48b42a:
// guest 0x48b42a size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x48b42a,0x4u);
case 0x48b42b:
// guest 0x48b42b size=2 ops=1 kind=branch
return branch(0x0,0x48b437,0x48b42d,op_JZ_e0d8aa90cf1c04fd(m,0x48b42b));
case 0x48b42d:
// guest 0x48b42d size=5 ops=3 kind=stop
return stop(0x48b42d,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4764722,4]]],["CALL",null,[["ram",4499824,4]]]]
case 0x48b432:
// guest 0x48b432 size=3 ops=3 kind=native
op_MOV_014fcc9a98f4b89b(m,0x48b432,0x14u);
case 0x48b435:
// guest 0x48b435 size=2 ops=1 kind=branch
return branch(0x0,0x48b439,0x48b437,op_JMP_7ecfd8300118249e(m,0x48b435));
case 0x48b437:
// guest 0x48b437 size=2 ops=9 kind=native
op_XOR_bad1329b5002a278(m,0x48b437,0x0u,0xffu,0x1u);
case 0x48b439:
// guest 0x48b439 size=4 ops=12 kind=native
op_CMP_d9c0bfc7084a2472(m,0x48b439,0x9u,0x0u,0xffu,0x1u);
case 0x48b43d:
// guest 0x48b43d size=2 ops=1 kind=branch
return branch(0x0,0x48b447,0x48b43f,op_JZ_e0d8aa90cf1c04fd(m,0x48b43d));
case 0x48b43f:
// guest 0x48b43f size=5 ops=3 kind=stop
return stop(0x48b43f,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4764740,4]]],["CALL",null,[["ram",4499824,4]]]]
case 0x48b444:
// guest 0x48b444 size=3 ops=13 kind=native
op_ADD_3a8b8b9c602f8fa7(m,0x48b444,0x20u,0x0u,0xffu,0x1u);
case 0x48b447:
// guest 0x48b447 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x48b447,0x4u);
case 0x48b448:
// guest 0x48b448 size=5 ops=3 kind=stop
return stop(0x48b448,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4764749,4]]],["CALL",null,[["ram",7284304,4]]]]
case 0x48b44d:
// guest 0x48b44d size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x48b44d,0x4u,0x0u,0xffu,0x1u);
case 0x48b450:
// guest 0x48b450 size=2 ops=1 kind=native
op_MOV_86794c72352c632c(m,0x48b450);
case 0x48b452:
// guest 0x48b452 size=5 ops=3 kind=stop
return stop(0x48b452,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4764759,4]]],["CALL",null,[["ram",4499824,4]]]]
case 0x48b457:
// guest 0x48b457 size=2 ops=1 kind=native
op_MOV_c06c291ceeb25a29(m,0x48b457);
case 0x48b459:
// guest 0x48b459 size=2 ops=9 kind=native
op_XOR_d9ea3496ba8ea4db(m,0x48b459,0x0u,0xffu,0x1u);
case 0x48b45b:
// guest 0x48b45b size=4 ops=12 kind=native
op_CMP_d9c0bfc7084a2472(m,0x48b45b,0x8u,0x0u,0xffu,0x1u);
case 0x48b45f:
// guest 0x48b45f size=4 ops=3 kind=native
op_MOV_84b1df755ba52786(m,0x48b45f,0x10u);
case 0x48b463:
// guest 0x48b463 size=2 ops=1 kind=branch
return branch(0x0,0x48b4d2,0x48b465,op_JZ_e0d8aa90cf1c04fd(m,0x48b463));
case 0x48b465:
// guest 0x48b465 size=3 ops=3 kind=native
op_MOV_c44e57ed66fe62b2(m,0x48b465,0x10u);
case 0x48b468:
// guest 0x48b468 size=2 ops=2 kind=native
op_MOV_6e0802417e702389(m,0x48b468);
case 0x48b46a:
// guest 0x48b46a size=2 ops=10 kind=native
op_CMP_c195c014043ee9ad(m,0x48b46a,0x0u,0xffu,0x1u);
case 0x48b46c:
// guest 0x48b46c size=2 ops=1 kind=branch
return branch(0x0,0x48b4d2,0x48b46e,op_JZ_e0d8aa90cf1c04fd(m,0x48b46c));
case 0x48b46e:
// guest 0x48b46e size=2 ops=1 kind=native
op_MOV_5bc99aa583501a70(m,0x48b46e);
case 0x48b470:
// guest 0x48b470 size=3 ops=2 kind=native
op_LEA_130ecc3140f7774b(m,0x48b470,0xcu);
case 0x48b473:
// guest 0x48b473 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x48b473,0x4u);
case 0x48b474:
// guest 0x48b474 size=4 ops=6 kind=stop
return stop(0x48b474,"CALL","not-near-direct-call"); // [["INT_ADD",["unique",30208,4],[["const",28,4],["register",16,4]]],["LOAD",["unique",94720,4],[["space","ram",0],["unique",30208,4]]],["COPY",["unique",388864,4],[["unique",94720,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4764792,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x48b478:
// guest 0x48b478 size=3 ops=3 kind=native
op_MOV_564004cbb8c33bd4(m,0x48b478,0xcu);
case 0x48b47b:
// guest 0x48b47b size=3 ops=4 kind=native
op_MOV_3971aa78323acfd3(m,0x48b47b,0x4u);
case 0x48b47e:
// guest 0x48b47e size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x48b47e,0x4u,0x0u,0xffu,0x1u);
case 0x48b481:
// guest 0x48b481 size=3 ops=9 kind=native
op_ADD_dfd62e4b60490364(m,0x48b481,0x1u,0x0u,0xffu);
case 0x48b484:
// guest 0x48b484 size=4 ops=12 kind=native
op_CMP_61eb04eb90b4a2ae(m,0x48b484,0x15u,0x0u,0xffu,0x1u);
case 0x48b488:
// guest 0x48b488 size=2 ops=2 kind=branch
return branch(0x0,0x48b4c7,0x48b48a,op_JNZ_5ccbdc67fb56dacb(m,0x48b488));
case 0x48b48a:
// guest 0x48b48a size=3 ops=3 kind=native
op_MOV_d54a056f93ba8540(m,0x48b48a,0x8u);
case 0x48b48d:
// guest 0x48b48d size=4 ops=12 kind=native
op_CMP_50d4a3407488e48a(m,0x48b48d,0x15u,0x0u,0xffu,0x1u);
case 0x48b491:
// guest 0x48b491 size=2 ops=2 kind=branch
return branch(0x0,0x48b4ac,0x48b493,op_JNZ_5ccbdc67fb56dacb(m,0x48b491));
case 0x48b493:
// guest 0x48b493 size=2 ops=1 kind=native
op_MOV_e1cb3f41e32d91f2(m,0x48b493);
case 0x48b495:
// guest 0x48b495 size=2 ops=2 kind=native
op_MOV_26f86c357500c848(m,0x48b495);
case 0x48b497:
// guest 0x48b497 size=4 ops=12 kind=native
op_CMP_50d4a3407488e48a(m,0x48b497,0x15u,0x0u,0xffu,0x1u);
case 0x48b49b:
// guest 0x48b49b size=2 ops=2 kind=branch
return branch(0x0,0x48b4c7,0x48b49d,op_JNZ_5ccbdc67fb56dacb(m,0x48b49b));
case 0x48b49d:
// guest 0x48b49d size=3 ops=1 kind=native
op_LEA_15c966e1b6d13e5d(m,0x48b49d);
case 0x48b4a0:
// guest 0x48b4a0 size=2 ops=1 kind=native
op_MOV_e1cb3f41e32d91f2(m,0x48b4a0);
case 0x48b4a2:
// guest 0x48b4a2 size=2 ops=2 kind=native
op_MOV_26f86c357500c848(m,0x48b4a2);
case 0x48b4a4:
// guest 0x48b4a4 size=4 ops=12 kind=native
op_CMP_50d4a3407488e48a(m,0x48b4a4,0x15u,0x0u,0xffu,0x1u);
case 0x48b4a8:
// guest 0x48b4a8 size=2 ops=1 kind=branch
return branch(0x0,0x48b4a0,0x48b4aa,op_JZ_e0d8aa90cf1c04fd(m,0x48b4a8));
case 0x48b4aa:
// guest 0x48b4aa size=2 ops=1 kind=branch
return branch(0x0,0x48b4c7,0x48b4ac,op_JMP_7ecfd8300118249e(m,0x48b4aa));
case 0x48b4ac:
// guest 0x48b4ac size=3 ops=3 kind=native
op_MOV_d54a056f93ba8540(m,0x48b4ac,0x4u);
case 0x48b4af:
// guest 0x48b4af size=4 ops=12 kind=native
op_CMP_50d4a3407488e48a(m,0x48b4af,0x15u,0x0u,0xffu,0x1u);
case 0x48b4b3:
// guest 0x48b4b3 size=2 ops=2 kind=branch
return branch(0x0,0x48b4c5,0x48b4b5,op_JNZ_5ccbdc67fb56dacb(m,0x48b4b3));
case 0x48b4b5:
// guest 0x48b4b5 size=3 ops=12 kind=native
op_CMP_d34469381b774082(m,0x48b4b5,0x8u,0x0u,0xffu,0x1u);
case 0x48b4b8:
// guest 0x48b4b8 size=2 ops=2 kind=branch
return branch(0x0,0x48b4c5,0x48b4ba,op_JNZ_5ccbdc67fb56dacb(m,0x48b4b8));
case 0x48b4ba:
// guest 0x48b4ba size=2 ops=1 kind=native
op_MOV_e1cb3f41e32d91f2(m,0x48b4ba);
case 0x48b4bc:
// guest 0x48b4bc size=3 ops=3 kind=native
op_MOV_c3c61c2a4f4f3bce(m,0x48b4bc,0x4u);
case 0x48b4bf:
// guest 0x48b4bf size=4 ops=12 kind=native
op_CMP_50d4a3407488e48a(m,0x48b4bf,0x15u,0x0u,0xffu,0x1u);
case 0x48b4c3:
// guest 0x48b4c3 size=2 ops=1 kind=branch
return branch(0x0,0x48b4b5,0x48b4c5,op_JZ_e0d8aa90cf1c04fd(m,0x48b4c3));
case 0x48b4c5:
// guest 0x48b4c5 size=2 ops=1 kind=native
op_MOV_e1cb3f41e32d91f2(m,0x48b4c5);
case 0x48b4c7:
// guest 0x48b4c7 size=4 ops=3 kind=native
op_MOV_3adca3e79f96a7a9(m,0x48b4c7,0x10u);
case 0x48b4cb:
// guest 0x48b4cb size=3 ops=12 kind=native
op_CMP_8f96b4c0e216a6b9(m,0x48b4cb,0x10u,0x0u,0xffu,0x1u);
case 0x48b4ce:
// guest 0x48b4ce size=2 ops=2 kind=branch
return branch(0x0,0x48b470,0x48b4d0,op_JNZ_5ccbdc67fb56dacb(m,0x48b4ce));
case 0x48b4d0:
// guest 0x48b4d0 size=2 ops=1 kind=native
op_MOV_3f6cc9b39350daeb(m,0x48b4d0);
case 0x48b4d2:
// guest 0x48b4d2 size=4 ops=12 kind=native
op_CMP_d9c0bfc7084a2472(m,0x48b4d2,0x9u,0x0u,0xffu,0x1u);
case 0x48b4d6:
// guest 0x48b4d6 size=2 ops=1 kind=branch
return branch(0x0,0x48b542,0x48b4d8,op_JZ_e0d8aa90cf1c04fd(m,0x48b4d6));
case 0x48b4d8:
// guest 0x48b4d8 size=3 ops=3 kind=native
op_MOV_c44e57ed66fe62b2(m,0x48b4d8,0x1cu);
case 0x48b4db:
// guest 0x48b4db size=2 ops=2 kind=native
op_MOV_6e0802417e702389(m,0x48b4db);
case 0x48b4dd:
// guest 0x48b4dd size=2 ops=10 kind=native
op_CMP_c195c014043ee9ad(m,0x48b4dd,0x0u,0xffu,0x1u);
case 0x48b4df:
// guest 0x48b4df size=2 ops=1 kind=branch
return branch(0x0,0x48b542,0x48b4e1,op_JZ_e0d8aa90cf1c04fd(m,0x48b4df));
case 0x48b4e1:
// guest 0x48b4e1 size=2 ops=9 kind=native
op_ADD_b7aa4c46d8310d22(m,0x48b4e1,0x0u,0xffu,0x1u);
case 0x48b4e3:
// guest 0x48b4e3 size=2 ops=9 kind=native
op_ADD_b7aa4c46d8310d22(m,0x48b4e3,0x0u,0xffu,0x1u);
case 0x48b4e5:
// guest 0x48b4e5 size=3 ops=2 kind=native
op_LEA_130ecc3140f7774b(m,0x48b4e5,0xcu);
case 0x48b4e8:
// guest 0x48b4e8 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x48b4e8,0x4u);
case 0x48b4e9:
// guest 0x48b4e9 size=4 ops=6 kind=stop
return stop(0x48b4e9,"CALL","not-near-direct-call"); // [["INT_ADD",["unique",30208,4],[["const",28,4],["register",16,4]]],["LOAD",["unique",94720,4],[["space","ram",0],["unique",30208,4]]],["COPY",["unique",388864,4],[["unique",94720,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4764909,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x48b4ed:
// guest 0x48b4ed size=3 ops=3 kind=native
op_MOV_564004cbb8c33bd4(m,0x48b4ed,0xcu);
case 0x48b4f0:
// guest 0x48b4f0 size=3 ops=4 kind=native
op_MOV_5c1ce5c6fa09567e(m,0x48b4f0,0x1u);
case 0x48b4f3:
// guest 0x48b4f3 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x48b4f3,0x4u,0x0u,0xffu,0x1u);
case 0x48b4f6:
// guest 0x48b4f6 size=3 ops=9 kind=native
op_ADD_e76138968083786c(m,0x48b4f6,0x4u,0x0u,0xffu,0x1u);
case 0x48b4f9:
// guest 0x48b4f9 size=4 ops=12 kind=native
op_CMP_61eb04eb90b4a2ae(m,0x48b4f9,0x15u,0x0u,0xffu,0x1u);
case 0x48b4fd:
// guest 0x48b4fd size=2 ops=2 kind=branch
return branch(0x0,0x48b539,0x48b4ff,op_JNZ_5ccbdc67fb56dacb(m,0x48b4fd));
case 0x48b4ff:
// guest 0x48b4ff size=3 ops=3 kind=native
op_MOV_d54a056f93ba8540(m,0x48b4ff,0x8u);
case 0x48b502:
// guest 0x48b502 size=4 ops=12 kind=native
op_CMP_50d4a3407488e48a(m,0x48b502,0x15u,0x0u,0xffu,0x1u);
case 0x48b506:
// guest 0x48b506 size=2 ops=2 kind=branch
return branch(0x0,0x48b51e,0x48b508,op_JNZ_5ccbdc67fb56dacb(m,0x48b506));
case 0x48b508:
// guest 0x48b508 size=2 ops=1 kind=native
op_MOV_e1cb3f41e32d91f2(m,0x48b508);
case 0x48b50a:
// guest 0x48b50a size=2 ops=2 kind=native
op_MOV_26f86c357500c848(m,0x48b50a);
case 0x48b50c:
// guest 0x48b50c size=4 ops=12 kind=native
op_CMP_50d4a3407488e48a(m,0x48b50c,0x15u,0x0u,0xffu,0x1u);
case 0x48b510:
// guest 0x48b510 size=2 ops=2 kind=branch
return branch(0x0,0x48b539,0x48b512,op_JNZ_5ccbdc67fb56dacb(m,0x48b510));
case 0x48b512:
// guest 0x48b512 size=2 ops=1 kind=native
op_MOV_e1cb3f41e32d91f2(m,0x48b512);
case 0x48b514:
// guest 0x48b514 size=2 ops=2 kind=native
op_MOV_26f86c357500c848(m,0x48b514);
case 0x48b516:
// guest 0x48b516 size=4 ops=12 kind=native
op_CMP_50d4a3407488e48a(m,0x48b516,0x15u,0x0u,0xffu,0x1u);
case 0x48b51a:
// guest 0x48b51a size=2 ops=1 kind=branch
return branch(0x0,0x48b512,0x48b51c,op_JZ_e0d8aa90cf1c04fd(m,0x48b51a));
case 0x48b51c:
// guest 0x48b51c size=2 ops=1 kind=branch
return branch(0x0,0x48b539,0x48b51e,op_JMP_7ecfd8300118249e(m,0x48b51c));
case 0x48b51e:
// guest 0x48b51e size=3 ops=3 kind=native
op_MOV_d54a056f93ba8540(m,0x48b51e,0x4u);
case 0x48b521:
// guest 0x48b521 size=4 ops=12 kind=native
op_CMP_50d4a3407488e48a(m,0x48b521,0x15u,0x0u,0xffu,0x1u);
case 0x48b525:
// guest 0x48b525 size=2 ops=2 kind=branch
return branch(0x0,0x48b537,0x48b527,op_JNZ_5ccbdc67fb56dacb(m,0x48b525));
case 0x48b527:
// guest 0x48b527 size=3 ops=12 kind=native
op_CMP_d34469381b774082(m,0x48b527,0x8u,0x0u,0xffu,0x1u);
case 0x48b52a:
// guest 0x48b52a size=2 ops=2 kind=branch
return branch(0x0,0x48b537,0x48b52c,op_JNZ_5ccbdc67fb56dacb(m,0x48b52a));
case 0x48b52c:
// guest 0x48b52c size=2 ops=1 kind=native
op_MOV_e1cb3f41e32d91f2(m,0x48b52c);
case 0x48b52e:
// guest 0x48b52e size=3 ops=3 kind=native
op_MOV_c3c61c2a4f4f3bce(m,0x48b52e,0x4u);
case 0x48b531:
// guest 0x48b531 size=4 ops=12 kind=native
op_CMP_50d4a3407488e48a(m,0x48b531,0x15u,0x0u,0xffu,0x1u);
case 0x48b535:
// guest 0x48b535 size=2 ops=1 kind=branch
return branch(0x0,0x48b527,0x48b537,op_JZ_e0d8aa90cf1c04fd(m,0x48b535));
case 0x48b537:
// guest 0x48b537 size=2 ops=1 kind=native
op_MOV_e1cb3f41e32d91f2(m,0x48b537);
case 0x48b539:
// guest 0x48b539 size=4 ops=3 kind=native
op_MOV_3adca3e79f96a7a9(m,0x48b539,0x10u);
case 0x48b53d:
// guest 0x48b53d size=3 ops=12 kind=native
op_CMP_8f96b4c0e216a6b9(m,0x48b53d,0x1cu,0x0u,0xffu,0x1u);
case 0x48b540:
// guest 0x48b540 size=2 ops=2 kind=branch
return branch(0x0,0x48b4e5,0x48b542,op_JNZ_5ccbdc67fb56dacb(m,0x48b540));
case 0x48b542:
// guest 0x48b542 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x48b542,0x0u,0x4u);
case 0x48b543:
// guest 0x48b543 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x48b543,0x0u,0x4u);
case 0x48b544:
// guest 0x48b544 size=2 ops=1 kind=native
op_MOV_da480d475e6ba46a(m,0x48b544);
case 0x48b546:
// guest 0x48b546 size=1 ops=4 kind=native
op_POP_c9591e7b2ab3b66e(m,0x48b546,0x0u,0x4u);
case 0x48b547:
// guest 0x48b547 size=1 ops=4 kind=native
op_POP_8e4e1da3782a558c(m,0x48b547,0x0u,0x4u);
case 0x48b548:
// guest 0x48b548 size=1 ops=4 kind=native
op_POP_14fcfe732448b21f(m,0x48b548,0x0u,0x4u);
case 0x48b549:
// guest 0x48b549 size=3 ops=4 kind=ret
return ret(m,0x48b549,3,4);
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
void op_ADD_550b8d89abd783d6(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_ADD_87d3576cf90f8a5b(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4);
void op_ADD_94e7023b1925d6ff(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_ADD_ae2e08a2becb0d32(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_ADD_c750930870884f31(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_ADD_cd73d24754ca2898(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_ADD_cdcded730c15ec21(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_ADD_dd995dc59bd2daeb(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_CMP_22e6d03dc105d76f(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_CMP_386dd8f67efb8b68(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_CMP_affaadc042a780d1(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_CMP_d87951d9d80e3708(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_FADD_aa650f41b8ac2914(Client& m,u32 pc,Word p0);
void op_FADD_eea34a17f7defa40(Client& m,u32 pc,Word p0);
void op_FLD_3321f6008ef1e91f(Client& m,u32 pc,Word p0);
void op_FLD_7b8db713d9b5c6f0(Client& m,u32 pc,Word p0);
void op_FSTP_226493a4fbf806de(Client& m,u32 pc,Word p0);
void op_FSTP_9bde7409f91b7f41(Client& m,u32 pc,Word p0);
bool op_JMP_7ecfd8300118249e(Client& m,u32 pc);
bool op_JNC_55793ab01466b8c1(Client& m,u32 pc);
bool op_JNZ_5ccbdc67fb56dacb(Client& m,u32 pc);
bool op_JZ_1350cc0dd448a91b(Client& m,u32 pc);
bool op_JZ_e0d8aa90cf1c04fd(Client& m,u32 pc);
void op_LEA_527d6763605e57c2(Client& m,u32 pc,Word p0);
void op_LEA_bcc445fc3b2c886b(Client& m,u32 pc,Word p0,Word p1);
void op_LEA_d62fc997766a306f(Client& m,u32 pc,Word p0);
void op_LEA_d7305c7721e4857f(Client& m,u32 pc,Word p0);
void op_MOV_13357df77a4f7f6d(Client& m,u32 pc);
void op_MOV_15737224210fe304(Client& m,u32 pc);
void op_MOV_205dfd1a48f60c7e(Client& m,u32 pc,Word p0);
void op_MOV_31c4594fd39fd4ec(Client& m,u32 pc);
void op_MOV_3adca3e79f96a7a9(Client& m,u32 pc,Word p0);
void op_MOV_46a8cf8eab3aa2eb(Client& m,u32 pc,Word p0);
void op_MOV_50d2cbc011aebe83(Client& m,u32 pc,Word p0);
void op_MOV_5a31eb65ba2b5640(Client& m,u32 pc);
void op_MOV_68e55ef529a9c751(Client& m,u32 pc);
void op_MOV_761ebe1786ca85de(Client& m,u32 pc,Word p0);
void op_MOV_8f21430372f5355d(Client& m,u32 pc,Word p0);
void op_MOV_a47e4656c51ba617(Client& m,u32 pc,Word p0);
void op_MOV_ad9dd045e2c4c2f8(Client& m,u32 pc,Word p0);
void op_MOV_b6b720d43fb66ec9(Client& m,u32 pc,Word p0);
void op_MOV_bce693fafef90c6a(Client& m,u32 pc,Word p0);
void op_MOV_c06c291ceeb25a29(Client& m,u32 pc);
void op_MOV_c1e3757a356c3fe9(Client& m,u32 pc);
void op_MOV_c2a7f527a5a3cda2(Client& m,u32 pc,Word p0);
void op_MOV_e82af6a75c2b6220(Client& m,u32 pc,Word p0);
void op_MOV_ea6f8054ff81a5da(Client& m,u32 pc,Word p0);
void op_MOV_ea7001012054b933(Client& m,u32 pc,Word p0,Word p1);
void op_MOV_f417114c8e63454e(Client& m,u32 pc,Word p0);
void op_MOV_f6b94869d8e0e5b9(Client& m,u32 pc);
void op_POP_506ef794d915a21b(Client& m,u32 pc,Word p0,Word p1);
void op_POP_8e4e1da3782a558c(Client& m,u32 pc,Word p0,Word p1);
void op_POP_9a4623f05a395531(Client& m,u32 pc,Word p0,Word p1);
void op_PUSH_24b1b73aeb72c5ef(Client& m,u32 pc,Word p0);
void op_PUSH_345beaee86fc67fc(Client& m,u32 pc,Word p0);
void op_PUSH_577c44190275928e(Client& m,u32 pc,Word p0);
void op_PUSH_8c8b9ac7ec8fb54c(Client& m,u32 pc,Word p0);
void op_PUSH_90fe3d9afa1051a6(Client& m,u32 pc,Word p0);
void op_PUSH_a7e08b55719694fe(Client& m,u32 pc,Word p0);
void op_PUSH_d0c2eb326264bb66(Client& m,u32 pc,Word p0,Word p1);
void op_SAR_0024ce1c8d1d7dbd(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4);
void op_SHL_1d7f43f90463778f(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4);
void op_SUB_63d014e01d912413(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_SUB_74616b7e7b042893(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_TEST_3fbfece0354c46d2(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_TEST_c2261b5cf518534a(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_0614199b9892816d(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_39df21abadd93fd7(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_988346022badd88f(Client& m,u32 pc,Word p0,Word p1,Word p2);
Transfer orphan_00493350([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x493350:
// guest 0x493350 size=3 ops=9 kind=native
op_SUB_63d014e01d912413(m,0x493350,0xcu,0x0u,0xffu,0x1u);
case 0x493353:
// guest 0x493353 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x493353,0x10u);
case 0x493357:
// guest 0x493357 size=4 ops=3 kind=native
op_MOV_3adca3e79f96a7a9(m,0x493357,0x14u);
case 0x49335b:
// guest 0x49335b size=2 ops=12 kind=native
op_FLD_3321f6008ef1e91f(m,0x49335b,0x0u);
case 0x49335d:
// guest 0x49335d size=2 ops=4 kind=native
op_FADD_eea34a17f7defa40(m,0x49335d,0x0u);
case 0x49335f:
// guest 0x49335f size=3 ops=10 kind=native
op_FSTP_226493a4fbf806de(m,0x49335f,0x0u);
case 0x493362:
// guest 0x493362 size=3 ops=13 kind=native
op_FLD_7b8db713d9b5c6f0(m,0x493362,0x4u);
case 0x493365:
// guest 0x493365 size=3 ops=5 kind=native
op_FADD_aa650f41b8ac2914(m,0x493365,0x4u);
case 0x493368:
// guest 0x493368 size=4 ops=11 kind=native
op_FSTP_9bde7409f91b7f41(m,0x493368,0x4u);
case 0x49336c:
// guest 0x49336c size=3 ops=13 kind=native
op_FLD_7b8db713d9b5c6f0(m,0x49336c,0x8u);
case 0x49336f:
// guest 0x49336f size=3 ops=5 kind=native
op_FADD_aa650f41b8ac2914(m,0x49336f,0x8u);
case 0x493372:
// guest 0x493372 size=4 ops=3 kind=native
op_MOV_3adca3e79f96a7a9(m,0x493372,0x18u);
case 0x493376:
// guest 0x493376 size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x493376,0x4u);
case 0x493377:
// guest 0x493377 size=4 ops=2 kind=native
op_LEA_d7305c7721e4857f(m,0x493377,0x4u);
case 0x49337b:
// guest 0x49337b size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x49337b,0x4u);
case 0x49337c:
// guest 0x49337c size=4 ops=11 kind=native
op_FSTP_9bde7409f91b7f41(m,0x49337c,0x10u);
case 0x493380:
// guest 0x493380 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x493380,0x4u);
case 0x493381:
// guest 0x493381 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x493381,0x4u);
case 0x493382:
// guest 0x493382 size=5 ops=3 kind=stop
return stop(0x493382,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4797319,4]]],["CALL",null,[["ram",6909184,4]]]]
case 0x493387:
// guest 0x493387 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x493387,0xcu,0x0u,0xffu,0x1u);
case 0x49338a:
// guest 0x49338a size=3 ops=4 kind=ret
return ret(m,0x49338a,3,12);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_0049afb0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x49afb0:
// guest 0x49afb0 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x49afb0,0x4u);
case 0x49afb1:
// guest 0x49afb1 size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x49afb1,0x8u);
case 0x49afb5:
// guest 0x49afb5 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x49afb5,0x4u);
case 0x49afb6:
// guest 0x49afb6 size=2 ops=1 kind=native
op_MOV_c1e3757a356c3fe9(m,0x49afb6);
case 0x49afb8:
// guest 0x49afb8 size=4 ops=3 kind=native
op_MOV_761ebe1786ca85de(m,0x49afb8,0xcu);
case 0x49afbc:
// guest 0x49afbc size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x49afbc,0x8a87b0u,0x4u);
case 0x49afc1:
// guest 0x49afc1 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x49afc1,0x4u);
case 0x49afc2:
// guest 0x49afc2 size=5 ops=3 kind=stop
return stop(0x49afc2,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4829127,4]]],["CALL",null,[["ram",7240832,4]]]]
case 0x49afc7:
// guest 0x49afc7 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x49afc7,0xcu,0x0u,0xffu,0x1u);
case 0x49afca:
// guest 0x49afca size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x49afca,0x0u,0xffu,0x1u);
case 0x49afcc:
// guest 0x49afcc size=2 ops=2 kind=branch
return branch(0x0,0x49afe8,0x49afce,op_JNZ_5ccbdc67fb56dacb(m,0x49afcc));
case 0x49afce:
// guest 0x49afce size=6 ops=1 kind=native
op_MOV_8f21430372f5355d(m,0x49afce,0xa16b7cu);
case 0x49afd4:
// guest 0x49afd4 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x49afd4,0x8b2960u,0x4u);
case 0x49afd9:
// guest 0x49afd9 size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x49afd9,0x4u);
case 0x49afda:
// guest 0x49afda size=5 ops=3 kind=stop
return stop(0x49afda,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4829151,4]]],["CALL",null,[["ram",7212928,4]]]]
case 0x49afdf:
// guest 0x49afdf size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x49afdf,0x8u,0x0u,0xffu,0x1u);
case 0x49afe2:
// guest 0x49afe2 size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x49afe2,0x0u,0xffu,0x1u);
case 0x49afe4:
// guest 0x49afe4 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x49afe4,0x0u,0x4u);
case 0x49afe5:
// guest 0x49afe5 size=3 ops=4 kind=ret
return ret(m,0x49afe5,3,4);
case 0x49afe8:
// guest 0x49afe8 size=1 ops=3 kind=native
op_PUSH_24b1b73aeb72c5ef(m,0x49afe8,0x4u);
case 0x49afe9:
// guest 0x49afe9 size=4 ops=3 kind=native
op_MOV_a47e4656c51ba617(m,0x49afe9,0xcu);
case 0x49afed:
// guest 0x49afed size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x49afed,0x4u);
case 0x49afee:
// guest 0x49afee size=6 ops=3 kind=native
op_MOV_ea6f8054ff81a5da(m,0x49afee,0xb8u);
case 0x49aff4:
// guest 0x49aff4 size=2 ops=9 kind=native
op_XOR_988346022badd88f(m,0x49aff4,0x0u,0xffu,0x1u);
case 0x49aff6:
// guest 0x49aff6 size=2 ops=9 kind=native
op_XOR_39df21abadd93fd7(m,0x49aff6,0x0u,0xffu,0x1u);
case 0x49aff8:
// guest 0x49aff8 size=2 ops=9 kind=native
op_TEST_3fbfece0354c46d2(m,0x49aff8,0x0u,0xffu,0x1u);
case 0x49affa:
// guest 0x49affa size=6 ops=1 kind=branch
return branch(0x0,0x49b0a0,0x49b000,op_JZ_1350cc0dd448a91b(m,0x49affa));
case 0x49b000:
// guest 0x49b000 size=6 ops=3 kind=native
op_MOV_ad9dd045e2c4c2f8(m,0x49b000,0xbcu);
case 0x49b006:
// guest 0x49b006 size=2 ops=9 kind=native
op_SUB_74616b7e7b042893(m,0x49b006,0x0u,0xffu,0x1u);
case 0x49b008:
// guest 0x49b008 size=3 ops=40 kind=native
op_SAR_0024ce1c8d1d7dbd(m,0x49b008,0x4u,0x1fu,0x0u,0x1u,0xffu);
case 0x49b00b:
// guest 0x49b00b size=2 ops=10 kind=native
op_CMP_affaadc042a780d1(m,0x49b00b,0x0u,0xffu,0x1u);
case 0x49b00d:
// guest 0x49b00d size=6 ops=2 kind=branch
return branch(0x0,0x49b0a0,0x49b013,op_JNC_55793ab01466b8c1(m,0x49b00d));
case 0x49b013:
// guest 0x49b013 size=2 ops=1 kind=native
op_MOV_5a31eb65ba2b5640(m,0x49b013);
case 0x49b015:
// guest 0x49b015 size=3 ops=13 kind=native
op_CMP_386dd8f67efb8b68(m,0x49b015,0x1u,0x0u,0xffu);
case 0x49b018:
// guest 0x49b018 size=2 ops=1 kind=branch
return branch(0x0,0x49b022,0x49b01a,op_JZ_e0d8aa90cf1c04fd(m,0x49b018));
case 0x49b01a:
// guest 0x49b01a size=3 ops=9 kind=native
op_ADD_ae2e08a2becb0d32(m,0x49b01a,0x1u,0x0u,0xffu);
case 0x49b01d:
// guest 0x49b01d size=3 ops=9 kind=native
op_ADD_cdcded730c15ec21(m,0x49b01d,0x10u,0x0u,0xffu,0x1u);
case 0x49b020:
// guest 0x49b020 size=2 ops=1 kind=branch
return branch(0x0,0x49aff8,0x49b022,op_JMP_7ecfd8300118249e(m,0x49b020));
case 0x49b022:
// guest 0x49b022 size=3 ops=41 kind=native
op_SHL_1d7f43f90463778f(m,0x49b022,0x4u,0x1fu,0x0u,0x1u,0xffu);
case 0x49b025:
// guest 0x49b025 size=2 ops=1 kind=native
op_MOV_31c4594fd39fd4ec(m,0x49b025);
case 0x49b027:
// guest 0x49b027 size=2 ops=1 kind=native
op_MOV_c06c291ceeb25a29(m,0x49b027);
case 0x49b029:
// guest 0x49b029 size=4 ops=4 kind=native
op_LEA_bcc445fc3b2c886b(m,0x49b029,0xcu,0x1u);
case 0x49b02d:
// guest 0x49b02d size=2 ops=2 kind=native
op_MOV_f6b94869d8e0e5b9(m,0x49b02d);
case 0x49b02f:
// guest 0x49b02f size=3 ops=16 kind=native
op_ADD_cd73d24754ca2898(m,0x49b02f,0xffffffffu,0x0u,0xffu,0x1u);
case 0x49b032:
// guest 0x49b032 size=2 ops=2 kind=native
op_MOV_68e55ef529a9c751(m,0x49b032);
case 0x49b034:
// guest 0x49b034 size=3 ops=11 kind=native
op_CMP_d87951d9d80e3708(m,0x49b034,0x0u,0xffu,0x1u);
case 0x49b037:
// guest 0x49b037 size=2 ops=2 kind=branch
return branch(0x0,0x49b04f,0x49b039,op_JNZ_5ccbdc67fb56dacb(m,0x49b037));
case 0x49b039:
// guest 0x49b039 size=6 ops=3 kind=native
op_MOV_ad9dd045e2c4c2f8(m,0x49b039,0xb8u);
case 0x49b03f:
// guest 0x49b03f size=4 ops=5 kind=native
op_MOV_ea7001012054b933(m,0x49b03f,0xcu,0x1u);
case 0x49b043:
// guest 0x49b043 size=3 ops=3 kind=native
op_MOV_e82af6a75c2b6220(m,0x49b043,0x4u);
case 0x49b046:
// guest 0x49b046 size=3 ops=3 kind=native
op_MOV_b6b720d43fb66ec9(m,0x49b046,0x18u);
case 0x49b049:
// guest 0x49b049 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x49b049,0x4u);
case 0x49b04a:
// guest 0x49b04a size=2 ops=4 kind=stop
return stop(0x49b04a,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",8,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4829260,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x49b04c:
// guest 0x49b04c size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x49b04c,0x4u,0x0u,0xffu,0x1u);
case 0x49b04f:
// guest 0x49b04f size=6 ops=3 kind=native
op_MOV_ad9dd045e2c4c2f8(m,0x49b04f,0xb8u);
case 0x49b055:
// guest 0x49b055 size=6 ops=3 kind=native
op_MOV_bce693fafef90c6a(m,0x49b055,0xbcu);
case 0x49b05b:
// guest 0x49b05b size=2 ops=9 kind=native
op_ADD_c750930870884f31(m,0x49b05b,0x0u,0xffu,0x1u);
case 0x49b05d:
// guest 0x49b05d size=3 ops=9 kind=native
op_ADD_dd995dc59bd2daeb(m,0x49b05d,0x10u,0x0u,0xffu,0x1u);
case 0x49b060:
// guest 0x49b060 size=2 ops=10 kind=native
op_CMP_22e6d03dc105d76f(m,0x49b060,0x0u,0xffu,0x1u);
case 0x49b062:
// guest 0x49b062 size=2 ops=1 kind=branch
return branch(0x0,0x49b087,0x49b064,op_JZ_e0d8aa90cf1c04fd(m,0x49b062));
case 0x49b064:
// guest 0x49b064 size=3 ops=2 kind=native
op_LEA_d62fc997766a306f(m,0x49b064,0xfffffff0u);
case 0x49b067:
// guest 0x49b067 size=2 ops=2 kind=native
op_MOV_13357df77a4f7f6d(m,0x49b067);
case 0x49b069:
// guest 0x49b069 size=2 ops=2 kind=native
op_MOV_15737224210fe304(m,0x49b069);
case 0x49b06b:
// guest 0x49b06b size=3 ops=3 kind=native
op_MOV_50d2cbc011aebe83(m,0x49b06b,0x4u);
case 0x49b06e:
// guest 0x49b06e size=3 ops=3 kind=native
op_MOV_205dfd1a48f60c7e(m,0x49b06e,0x4u);
case 0x49b071:
// guest 0x49b071 size=3 ops=3 kind=native
op_MOV_50d2cbc011aebe83(m,0x49b071,0x8u);
case 0x49b074:
// guest 0x49b074 size=3 ops=3 kind=native
op_MOV_205dfd1a48f60c7e(m,0x49b074,0x8u);
case 0x49b077:
// guest 0x49b077 size=3 ops=3 kind=native
op_MOV_50d2cbc011aebe83(m,0x49b077,0xcu);
case 0x49b07a:
// guest 0x49b07a size=3 ops=3 kind=native
op_MOV_205dfd1a48f60c7e(m,0x49b07a,0xcu);
case 0x49b07d:
// guest 0x49b07d size=3 ops=9 kind=native
op_ADD_dd995dc59bd2daeb(m,0x49b07d,0x10u,0x0u,0xffu,0x1u);
case 0x49b080:
// guest 0x49b080 size=3 ops=9 kind=native
op_ADD_00c48db8c652a709(m,0x49b080,0x10u,0x0u,0xffu,0x1u);
case 0x49b083:
// guest 0x49b083 size=2 ops=10 kind=native
op_CMP_22e6d03dc105d76f(m,0x49b083,0x0u,0xffu,0x1u);
case 0x49b085:
// guest 0x49b085 size=2 ops=2 kind=branch
return branch(0x0,0x49b067,0x49b087,op_JNZ_5ccbdc67fb56dacb(m,0x49b085));
case 0x49b087:
// guest 0x49b087 size=7 ops=17 kind=native
op_ADD_87d3576cf90f8a5b(m,0x49b087,0xbcu,0xfffffff0u,0x0u,0xffu,0x1u);
case 0x49b08e:
// guest 0x49b08e size=7 ops=9 kind=native
op_ADD_94e7023b1925d6ff(m,0x49b08e,0xa163b8u,0x1u,0x0u,0xffu);
case 0x49b095:
// guest 0x49b095 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x49b095,0x0u,0x4u);
case 0x49b096:
// guest 0x49b096 size=1 ops=4 kind=native
op_POP_8e4e1da3782a558c(m,0x49b096,0x0u,0x4u);
case 0x49b097:
// guest 0x49b097 size=5 ops=1 kind=native
op_MOV_46a8cf8eab3aa2eb(m,0x49b097,0xa163b8u);
case 0x49b09c:
// guest 0x49b09c size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x49b09c,0x0u,0x4u);
case 0x49b09d:
// guest 0x49b09d size=3 ops=4 kind=ret
return ret(m,0x49b09d,3,4);
case 0x49b0a0:
// guest 0x49b0a0 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x49b0a0,0xa17e2cu);
case 0x49b0a5:
// guest 0x49b0a5 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x49b0a5,0x8b2944u,0x4u);
case 0x49b0aa:
// guest 0x49b0aa size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x49b0aa,0x4u);
case 0x49b0ab:
// guest 0x49b0ab size=5 ops=3 kind=stop
return stop(0x49b0ab,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4829360,4]]],["CALL",null,[["ram",7212928,4]]]]
case 0x49b0b0:
// guest 0x49b0b0 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x49b0b0,0x8u,0x0u,0xffu,0x1u);
case 0x49b0b3:
// guest 0x49b0b3 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x49b0b3,0x0u,0x4u);
case 0x49b0b4:
// guest 0x49b0b4 size=1 ops=4 kind=native
op_POP_8e4e1da3782a558c(m,0x49b0b4,0x0u,0x4u);
case 0x49b0b5:
// guest 0x49b0b5 size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x49b0b5,0x0u,0xffu,0x1u);
case 0x49b0b7:
// guest 0x49b0b7 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x49b0b7,0x0u,0x4u);
case 0x49b0b8:
// guest 0x49b0b8 size=3 ops=4 kind=ret
return ret(m,0x49b0b8,3,4);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
}
#include "repe_cmpsb.hpp"
#include "string_step.hpp"
#include "service.hpp"
#include "text_calls.hpp"
namespace whole {
void op_FLD_851fb6d8c9d54586(Client& m,u32 pc,Word p0);
void op_FSTP_226493a4fbf806de(Client& m,u32 pc,Word p0);
void op_FSTP_9bde7409f91b7f41(Client& m,u32 pc,Word p0);
void op_PUSH_8c8b9ac7ec8fb54c(Client& m,u32 pc,Word p0);
void op_SUB_63d014e01d912413(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
Transfer orphan_004e6820([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x4e6820:
// guest 0x4e6820 size=4 ops=13 kind=native
op_FLD_851fb6d8c9d54586(m,0x4e6820,0x10u);
case 0x4e6824:
// guest 0x4e6824 size=3 ops=9 kind=native
op_SUB_63d014e01d912413(m,0x4e6824,0x10u,0x0u,0xffu,0x1u);
case 0x4e6827:
// guest 0x4e6827 size=4 ops=11 kind=native
op_FSTP_9bde7409f91b7f41(m,0x4e6827,0xcu);
case 0x4e682b:
// guest 0x4e682b size=4 ops=13 kind=native
op_FLD_851fb6d8c9d54586(m,0x4e682b,0x1cu);
case 0x4e682f:
// guest 0x4e682f size=4 ops=11 kind=native
op_FSTP_9bde7409f91b7f41(m,0x4e682f,0x8u);
case 0x4e6833:
// guest 0x4e6833 size=4 ops=13 kind=native
op_FLD_851fb6d8c9d54586(m,0x4e6833,0x18u);
case 0x4e6837:
// guest 0x4e6837 size=4 ops=11 kind=native
op_FSTP_9bde7409f91b7f41(m,0x4e6837,0x4u);
case 0x4e683b:
// guest 0x4e683b size=4 ops=13 kind=native
op_FLD_851fb6d8c9d54586(m,0x4e683b,0x14u);
case 0x4e683f:
// guest 0x4e683f size=3 ops=10 kind=native
op_FSTP_226493a4fbf806de(m,0x4e683f,0x0u);
case 0x4e6842:
// guest 0x4e6842 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x4e6842,0x4u);
case 0x4e6843:
// guest 0x4e6843 size=5 ops=3 kind=stop
return stop(0x4e6843,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5138504,4]]],["CALL",null,[["ram",6909226,4]]]]
case 0x4e6848:
// guest 0x4e6848 size=3 ops=4 kind=ret
return ret(m,0x4e6848,3,16);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
}
#include "repe_cmpsb.hpp"
#include "string_step.hpp"
#include "service.hpp"
#include "text_calls.hpp"
namespace whole {
void op_ADD_34216b6a2f9690a5(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4);
void op_ADD_550b8d89abd783d6(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_ADD_6718eab583aea6a5(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_ADD_87d3576cf90f8a5b(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4);
void op_ADD_94e7023b1925d6ff(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_ADD_dd995dc59bd2daeb(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_ADD_dfd62e4b60490364(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_ADD_e8f867913b4b4a4e(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_CMP_2399816b3ee10838(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_CMP_3bf748c3afe78711(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_CMP_66e20bd6291e72db(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_CMP_bfe3a576e47aff89(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_CMP_deb81e2b1be140fc(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_CMP_fac15c3088ec03fa(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
bool op_JLE_bf543d85f3332a59(Client& m,u32 pc);
bool op_JMP_7ecfd8300118249e(Client& m,u32 pc);
bool op_JNC_836c51cec873a899(Client& m,u32 pc);
bool op_JNZ_5ccbdc67fb56dacb(Client& m,u32 pc);
bool op_JZ_1350cc0dd448a91b(Client& m,u32 pc);
bool op_JZ_e0d8aa90cf1c04fd(Client& m,u32 pc);
void op_LEA_036c36cbb24f9bf6(Client& m,u32 pc,Word p0);
void op_LEA_25a109100c18af1a(Client& m,u32 pc,Word p0);
void op_LEA_527d6763605e57c2(Client& m,u32 pc,Word p0);
void op_LEA_8d3dc8f8a55363e3(Client& m,u32 pc,Word p0);
void op_LEA_b731dc3314f9b7e2(Client& m,u32 pc,Word p0);
void op_LEA_d62fc997766a306f(Client& m,u32 pc,Word p0);
void op_LEA_d8c7a75bfc2ecb8b(Client& m,u32 pc);
void op_LEA_f7ef102bc6eeb276(Client& m,u32 pc,Word p0);
void op_MOV_0916ff0cb031256d(Client& m,u32 pc,Word p0);
void op_MOV_17dabf7025650c63(Client& m,u32 pc,Word p0);
void op_MOV_1ed520081b9bb20d(Client& m,u32 pc);
void op_MOV_3adca3e79f96a7a9(Client& m,u32 pc,Word p0);
void op_MOV_46a8cf8eab3aa2eb(Client& m,u32 pc,Word p0);
void op_MOV_48204b22241ef6ba(Client& m,u32 pc,Word p0);
void op_MOV_4b4fc91b977cffc9(Client& m,u32 pc,Word p0);
void op_MOV_5855f452186091fb(Client& m,u32 pc);
void op_MOV_68e55ef529a9c751(Client& m,u32 pc);
void op_MOV_761ebe1786ca85de(Client& m,u32 pc,Word p0);
void op_MOV_84b1df755ba52786(Client& m,u32 pc,Word p0);
void op_MOV_850975c636307014(Client& m,u32 pc);
void op_MOV_8f21430372f5355d(Client& m,u32 pc,Word p0);
void op_MOV_a4890e9ae773f0c7(Client& m,u32 pc);
void op_MOV_ad9dd045e2c4c2f8(Client& m,u32 pc,Word p0);
void op_MOV_b6b720d43fb66ec9(Client& m,u32 pc,Word p0);
void op_MOV_c1e3757a356c3fe9(Client& m,u32 pc);
void op_MOV_c2a7f527a5a3cda2(Client& m,u32 pc,Word p0);
void op_MOV_c44e57ed66fe62b2(Client& m,u32 pc,Word p0);
void op_MOV_d8ba007e8196e72d(Client& m,u32 pc);
void op_MOV_e18d9355bf5c3d7b(Client& m,u32 pc);
void op_MOV_e82af6a75c2b6220(Client& m,u32 pc,Word p0);
void op_MOV_f417114c8e63454e(Client& m,u32 pc,Word p0);
void op_MOV_fb3f089cf68d6a54(Client& m,u32 pc,Word p0);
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
void op_SAR_0024ce1c8d1d7dbd(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4);
void op_SAR_bf92e7f2e143061c(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4);
void op_SUB_2b31264acf80529c(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_SUB_3e48bb97b0fcacd6(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_SUB_8e64ab91176dab20(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_SUB_946b41c9595e0907(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_SUB_af6dd898b447257c(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_TEST_7e381868816bff60(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_TEST_80a15fc152d2072c(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_TEST_c2261b5cf518534a(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_0614199b9892816d(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_39df21abadd93fd7(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_9432f76ef7cde200(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_988346022badd88f(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_d9ea3496ba8ea4db(Client& m,u32 pc,Word p0,Word p1,Word p2);
Transfer orphan_0052b900([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x52b900:
// guest 0x52b900 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x52b900,0x4u);
case 0x52b901:
// guest 0x52b901 size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x52b901,0x8u);
case 0x52b905:
// guest 0x52b905 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x52b905,0x4u);
case 0x52b906:
// guest 0x52b906 size=2 ops=1 kind=native
op_MOV_c1e3757a356c3fe9(m,0x52b906);
case 0x52b908:
// guest 0x52b908 size=4 ops=3 kind=native
op_MOV_761ebe1786ca85de(m,0x52b908,0xcu);
case 0x52b90c:
// guest 0x52b90c size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x52b90c,0x8a8a18u,0x4u);
case 0x52b911:
// guest 0x52b911 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x52b911,0x4u);
case 0x52b912:
// guest 0x52b912 size=5 ops=3 kind=stop
return stop(0x52b912,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5421335,4]]],["CALL",null,[["ram",7240832,4]]]]
case 0x52b917:
// guest 0x52b917 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x52b917,0xcu,0x0u,0xffu,0x1u);
case 0x52b91a:
// guest 0x52b91a size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x52b91a,0x0u,0xffu,0x1u);
case 0x52b91c:
// guest 0x52b91c size=6 ops=1 kind=branch
return branch(0x0,0x52ba12,0x52b922,op_JZ_1350cc0dd448a91b(m,0x52b91c));
case 0x52b922:
// guest 0x52b922 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x52b922,0x8u);
case 0x52b926:
// guest 0x52b926 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x52b926,0x0u,0xffu,0x1u);
case 0x52b928:
// guest 0x52b928 size=6 ops=1 kind=branch
return branch(0x0,0x52ba12,0x52b92e,op_JZ_1350cc0dd448a91b(m,0x52b928));
case 0x52b92e:
// guest 0x52b92e size=3 ops=3 kind=native
op_MOV_e82af6a75c2b6220(m,0x52b92e,0x4u);
case 0x52b931:
// guest 0x52b931 size=6 ops=10 kind=native
op_CMP_bfe3a576e47aff89(m,0x52b931,0xa10e70u,0x0u,0xffu,0x1u);
case 0x52b937:
// guest 0x52b937 size=2 ops=1 kind=branch
return branch(0x0,0x52b953,0x52b939,op_JZ_e0d8aa90cf1c04fd(m,0x52b937));
case 0x52b939:
// guest 0x52b939 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x52b939,0xa10e70u,0x4u);
case 0x52b93e:
// guest 0x52b93e size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x52b93e,0x4u);
case 0x52b93f:
// guest 0x52b93f size=5 ops=3 kind=stop
return stop(0x52b93f,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5421380,4]]],["CALL",null,[["ram",7165552,4]]]]
case 0x52b944:
// guest 0x52b944 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x52b944,0x8u,0x0u,0xffu,0x1u);
case 0x52b947:
// guest 0x52b947 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x52b947,0x0u,0xffu,0x1u);
case 0x52b949:
// guest 0x52b949 size=6 ops=1 kind=branch
return branch(0x0,0x52ba12,0x52b94f,op_JZ_1350cc0dd448a91b(m,0x52b949));
case 0x52b94f:
// guest 0x52b94f size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x52b94f,0x8u);
case 0x52b953:
// guest 0x52b953 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x52b953,0x0u,0xffu,0x1u);
case 0x52b955:
// guest 0x52b955 size=1 ops=3 kind=native
op_PUSH_24b1b73aeb72c5ef(m,0x52b955,0x4u);
case 0x52b956:
// guest 0x52b956 size=2 ops=1 kind=branch
return branch(0x0,0x52b95d,0x52b958,op_JZ_e0d8aa90cf1c04fd(m,0x52b956));
case 0x52b958:
// guest 0x52b958 size=3 ops=2 kind=native
op_LEA_036c36cbb24f9bf6(m,0x52b958,0xfffffffcu);
case 0x52b95b:
// guest 0x52b95b size=2 ops=1 kind=branch
return branch(0x0,0x52b95f,0x52b95d,op_JMP_7ecfd8300118249e(m,0x52b95b));
case 0x52b95d:
// guest 0x52b95d size=2 ops=9 kind=native
op_XOR_9432f76ef7cde200(m,0x52b95d,0x0u,0xffu,0x1u);
case 0x52b95f:
// guest 0x52b95f size=3 ops=12 kind=native
op_CMP_66e20bd6291e72db(m,0x52b95f,0xcu,0x0u,0xffu,0x1u);
case 0x52b962:
// guest 0x52b962 size=2 ops=1 kind=branch
return branch(0x0,0x52b97f,0x52b964,op_JZ_e0d8aa90cf1c04fd(m,0x52b962));
case 0x52b964:
// guest 0x52b964 size=6 ops=1 kind=native
op_MOV_8f21430372f5355d(m,0x52b964,0xa17e2cu);
case 0x52b96a:
// guest 0x52b96a size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x52b96a,0x8bab08u,0x4u);
case 0x52b96f:
// guest 0x52b96f size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x52b96f,0x4u);
case 0x52b970:
// guest 0x52b970 size=5 ops=3 kind=stop
return stop(0x52b970,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5421429,4]]],["CALL",null,[["ram",7212928,4]]]]
case 0x52b975:
// guest 0x52b975 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x52b975,0x8u,0x0u,0xffu,0x1u);
case 0x52b978:
// guest 0x52b978 size=1 ops=4 kind=native
op_POP_8e4e1da3782a558c(m,0x52b978,0x0u,0x4u);
case 0x52b979:
// guest 0x52b979 size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x52b979,0x0u,0xffu,0x1u);
case 0x52b97b:
// guest 0x52b97b size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x52b97b,0x0u,0x4u);
case 0x52b97c:
// guest 0x52b97c size=3 ops=4 kind=ret
return ret(m,0x52b97c,3,4);
case 0x52b97f:
// guest 0x52b97f size=1 ops=3 kind=native
op_PUSH_56e440483f5dfd79(m,0x52b97f,0x4u);
case 0x52b980:
// guest 0x52b980 size=6 ops=1 kind=stop
return stop(0x52b980,"MOV","import-value:MSVCR80.dll!memmove_s"); // [["COPY",["register",20,4],[["ram",9061980,4]]]]
case 0x52b986:
// guest 0x52b986 size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x52b986,0x4u);
case 0x52b987:
// guest 0x52b987 size=2 ops=9 kind=native
op_XOR_d9ea3496ba8ea4db(m,0x52b987,0x0u,0xffu,0x1u);
case 0x52b989:
// guest 0x52b989 size=7 ops=1 kind=native
op_LEA_d8c7a75bfc2ecb8b(m,0x52b989);
case 0x52b990:
// guest 0x52b990 size=6 ops=3 kind=native
op_MOV_fb3f089cf68d6a54(m,0x52b990,0x164u);
case 0x52b996:
// guest 0x52b996 size=2 ops=9 kind=native
op_TEST_7e381868816bff60(m,0x52b996,0x0u,0xffu,0x1u);
case 0x52b998:
// guest 0x52b998 size=2 ops=1 kind=branch
return branch(0x0,0x52b9e1,0x52b99a,op_JZ_e0d8aa90cf1c04fd(m,0x52b998));
case 0x52b99a:
// guest 0x52b99a size=6 ops=3 kind=native
op_MOV_ad9dd045e2c4c2f8(m,0x52b99a,0x168u);
case 0x52b9a0:
// guest 0x52b9a0 size=2 ops=9 kind=native
op_SUB_946b41c9595e0907(m,0x52b9a0,0x0u,0xffu,0x1u);
case 0x52b9a2:
// guest 0x52b9a2 size=3 ops=40 kind=native
op_SAR_0024ce1c8d1d7dbd(m,0x52b9a2,0x2u,0x1fu,0x0u,0x1u,0xffu);
case 0x52b9a5:
// guest 0x52b9a5 size=2 ops=10 kind=native
op_CMP_3bf748c3afe78711(m,0x52b9a5,0x0u,0xffu,0x1u);
case 0x52b9a7:
// guest 0x52b9a7 size=2 ops=2 kind=branch
return branch(0x0,0x52b9e1,0x52b9a9,op_JNC_836c51cec873a899(m,0x52b9a7));
case 0x52b9a9:
// guest 0x52b9a9 size=2 ops=1 kind=native
op_MOV_e18d9355bf5c3d7b(m,0x52b9a9);
case 0x52b9ab:
// guest 0x52b9ab size=3 ops=13 kind=native
op_CMP_deb81e2b1be140fc(m,0x52b9ab,0x4u,0x0u,0xffu,0x1u);
case 0x52b9ae:
// guest 0x52b9ae size=3 ops=3 kind=native
op_LEA_b731dc3314f9b7e2(m,0x52b9ae,0x4u);
case 0x52b9b1:
// guest 0x52b9b1 size=2 ops=2 kind=branch
return branch(0x0,0x52b9dc,0x52b9b3,op_JNZ_5ccbdc67fb56dacb(m,0x52b9b1));
case 0x52b9b3:
// guest 0x52b9b3 size=6 ops=3 kind=native
op_MOV_ad9dd045e2c4c2f8(m,0x52b9b3,0x168u);
case 0x52b9b9:
// guest 0x52b9b9 size=3 ops=2 kind=native
op_LEA_8d3dc8f8a55363e3(m,0x52b9b9,0x4u);
case 0x52b9bc:
// guest 0x52b9bc size=2 ops=9 kind=native
op_SUB_af6dd898b447257c(m,0x52b9bc,0x0u,0xffu,0x1u);
case 0x52b9be:
// guest 0x52b9be size=3 ops=40 kind=native
op_SAR_0024ce1c8d1d7dbd(m,0x52b9be,0x2u,0x1fu,0x0u,0x1u,0xffu);
case 0x52b9c1:
// guest 0x52b9c1 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x52b9c1,0x0u,0xffu,0x1u);
case 0x52b9c3:
// guest 0x52b9c3 size=2 ops=3 kind=branch
return branch(0x0,0x52b9d2,0x52b9c5,op_JLE_bf543d85f3332a59(m,0x52b9c3));
case 0x52b9c5:
// guest 0x52b9c5 size=2 ops=9 kind=native
op_ADD_e8f867913b4b4a4e(m,0x52b9c5,0x0u,0xffu,0x1u);
case 0x52b9c7:
// guest 0x52b9c7 size=2 ops=9 kind=native
op_ADD_e8f867913b4b4a4e(m,0x52b9c7,0x0u,0xffu,0x1u);
case 0x52b9c9:
// guest 0x52b9c9 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x52b9c9,0x4u);
case 0x52b9ca:
// guest 0x52b9ca size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x52b9ca,0x4u);
case 0x52b9cb:
// guest 0x52b9cb size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x52b9cb,0x4u);
case 0x52b9cc:
// guest 0x52b9cc size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x52b9cc,0x4u);
case 0x52b9cd:
// guest 0x52b9cd size=2 ops=4 kind=stop
return stop(0x52b9cd,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",20,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5421519,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x52b9cf:
// guest 0x52b9cf size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x52b9cf,0x10u,0x0u,0xffu,0x1u);
case 0x52b9d2:
// guest 0x52b9d2 size=7 ops=17 kind=native
op_ADD_87d3576cf90f8a5b(m,0x52b9d2,0x168u,0xfffffffcu,0x0u,0xffu,0x1u);
case 0x52b9d9:
// guest 0x52b9d9 size=3 ops=9 kind=native
op_SUB_8e64ab91176dab20(m,0x52b9d9,0x1u,0x0u,0xffu);
case 0x52b9dc:
// guest 0x52b9dc size=3 ops=9 kind=native
op_ADD_dfd62e4b60490364(m,0x52b9dc,0x1u,0x0u,0xffu);
case 0x52b9df:
// guest 0x52b9df size=2 ops=1 kind=branch
return branch(0x0,0x52b990,0x52b9e1,op_JMP_7ecfd8300118249e(m,0x52b9df));
case 0x52b9e1:
// guest 0x52b9e1 size=2 ops=2 kind=native
op_MOV_850975c636307014(m,0x52b9e1);
case 0x52b9e3:
// guest 0x52b9e3 size=3 ops=3 kind=native
op_MOV_48204b22241ef6ba(m,0x52b9e3,0x4u);
case 0x52b9e6:
// guest 0x52b9e6 size=2 ops=1 kind=native
op_MOV_1ed520081b9bb20d(m,0x52b9e6);
case 0x52b9e8:
// guest 0x52b9e8 size=2 ops=4 kind=stop
return stop(0x52b9e8,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",0,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5421546,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x52b9ea:
// guest 0x52b9ea size=4 ops=17 kind=native
op_ADD_34216b6a2f9690a5(m,0x52b9ea,0x4u,0xffffffffu,0x0u,0xffu,0x1u);
case 0x52b9ee:
// guest 0x52b9ee size=3 ops=2 kind=native
op_LEA_25a109100c18af1a(m,0x52b9ee,0x4u);
case 0x52b9f1:
// guest 0x52b9f1 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x52b9f1,0x0u,0x4u);
case 0x52b9f2:
// guest 0x52b9f2 size=1 ops=4 kind=native
op_POP_c9591e7b2ab3b66e(m,0x52b9f2,0x0u,0x4u);
case 0x52b9f3:
// guest 0x52b9f3 size=2 ops=2 kind=branch
return branch(0x0,0x52ba01,0x52b9f5,op_JNZ_5ccbdc67fb56dacb(m,0x52b9f3));
case 0x52b9f5:
// guest 0x52b9f5 size=3 ops=3 kind=native
op_MOV_e82af6a75c2b6220(m,0x52b9f5,0x4u);
case 0x52b9f8:
// guest 0x52b9f8 size=3 ops=3 kind=native
op_MOV_b6b720d43fb66ec9(m,0x52b9f8,0x18u);
case 0x52b9fb:
// guest 0x52b9fb size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x52b9fb,0x4u);
case 0x52b9fc:
// guest 0x52b9fc size=2 ops=4 kind=stop
return stop(0x52b9fc,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",8,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5421566,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x52b9fe:
// guest 0x52b9fe size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x52b9fe,0x4u,0x0u,0xffu,0x1u);
case 0x52ba01:
// guest 0x52ba01 size=7 ops=9 kind=native
op_ADD_94e7023b1925d6ff(m,0x52ba01,0xa163b8u,0x1u,0x0u,0xffu);
case 0x52ba08:
// guest 0x52ba08 size=1 ops=4 kind=native
op_POP_8e4e1da3782a558c(m,0x52ba08,0x0u,0x4u);
case 0x52ba09:
// guest 0x52ba09 size=5 ops=1 kind=native
op_MOV_46a8cf8eab3aa2eb(m,0x52ba09,0xa163b8u);
case 0x52ba0e:
// guest 0x52ba0e size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x52ba0e,0x0u,0x4u);
case 0x52ba0f:
// guest 0x52ba0f size=3 ops=4 kind=ret
return ret(m,0x52ba0f,3,4);
case 0x52ba12:
// guest 0x52ba12 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x52ba12,0xa16b7cu);
case 0x52ba17:
// guest 0x52ba17 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x52ba17,0x8baae0u,0x4u);
case 0x52ba1c:
// guest 0x52ba1c size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x52ba1c,0x4u);
case 0x52ba1d:
// guest 0x52ba1d size=5 ops=3 kind=stop
return stop(0x52ba1d,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5421602,4]]],["CALL",null,[["ram",7212928,4]]]]
case 0x52ba22:
// guest 0x52ba22 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x52ba22,0x8u,0x0u,0xffu,0x1u);
case 0x52ba25:
// guest 0x52ba25 size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x52ba25,0x0u,0xffu,0x1u);
case 0x52ba27:
// guest 0x52ba27 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x52ba27,0x0u,0x4u);
case 0x52ba28:
// guest 0x52ba28 size=3 ops=4 kind=ret
return ret(m,0x52ba28,3,4);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_0052c930([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x52c930:
// guest 0x52c930 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x52c930,0x4u);
case 0x52c931:
// guest 0x52c931 size=3 ops=3 kind=native
op_MOV_17dabf7025650c63(m,0x52c931,0x4u);
case 0x52c934:
// guest 0x52c934 size=2 ops=9 kind=native
op_TEST_80a15fc152d2072c(m,0x52c934,0x0u,0xffu,0x1u);
case 0x52c936:
// guest 0x52c936 size=2 ops=2 kind=branch
return branch(0x0,0x52c93c,0x52c938,op_JNZ_5ccbdc67fb56dacb(m,0x52c936));
case 0x52c938:
// guest 0x52c938 size=2 ops=9 kind=native
op_XOR_39df21abadd93fd7(m,0x52c938,0x0u,0xffu,0x1u);
case 0x52c93a:
// guest 0x52c93a size=2 ops=1 kind=branch
return branch(0x0,0x52c944,0x52c93c,op_JMP_7ecfd8300118249e(m,0x52c93a));
case 0x52c93c:
// guest 0x52c93c size=3 ops=3 kind=native
op_MOV_b6b720d43fb66ec9(m,0x52c93c,0x8u);
case 0x52c93f:
// guest 0x52c93f size=2 ops=9 kind=native
op_SUB_3e48bb97b0fcacd6(m,0x52c93f,0x0u,0xffu,0x1u);
case 0x52c941:
// guest 0x52c941 size=3 ops=40 kind=native
op_SAR_bf92e7f2e143061c(m,0x52c941,0x2u,0x1fu,0x0u,0x1u,0xffu);
case 0x52c944:
// guest 0x52c944 size=2 ops=9 kind=native
op_TEST_80a15fc152d2072c(m,0x52c944,0x0u,0xffu,0x1u);
case 0x52c946:
// guest 0x52c946 size=2 ops=1 kind=branch
return branch(0x0,0x52c969,0x52c948,op_JZ_e0d8aa90cf1c04fd(m,0x52c946));
case 0x52c948:
// guest 0x52c948 size=3 ops=3 kind=native
op_MOV_c44e57ed66fe62b2(m,0x52c948,0xcu);
case 0x52c94b:
// guest 0x52c94b size=2 ops=9 kind=native
op_SUB_2b31264acf80529c(m,0x52c94b,0x0u,0xffu,0x1u);
case 0x52c94d:
// guest 0x52c94d size=3 ops=40 kind=native
op_SAR_0024ce1c8d1d7dbd(m,0x52c94d,0x2u,0x1fu,0x0u,0x1u,0xffu);
case 0x52c950:
// guest 0x52c950 size=2 ops=10 kind=native
op_CMP_2399816b3ee10838(m,0x52c950,0x0u,0xffu,0x1u);
case 0x52c952:
// guest 0x52c952 size=2 ops=2 kind=branch
return branch(0x0,0x52c969,0x52c954,op_JNC_836c51cec873a899(m,0x52c952));
case 0x52c954:
// guest 0x52c954 size=3 ops=3 kind=native
op_MOV_c44e57ed66fe62b2(m,0x52c954,0x8u);
case 0x52c957:
// guest 0x52c957 size=4 ops=3 kind=native
op_MOV_3adca3e79f96a7a9(m,0x52c957,0x8u);
case 0x52c95b:
// guest 0x52c95b size=2 ops=2 kind=native
op_MOV_d8ba007e8196e72d(m,0x52c95b);
case 0x52c95d:
// guest 0x52c95d size=2 ops=2 kind=native
op_MOV_5855f452186091fb(m,0x52c95d);
case 0x52c95f:
// guest 0x52c95f size=3 ops=9 kind=native
op_ADD_dd995dc59bd2daeb(m,0x52c95f,0x4u,0x0u,0xffu,0x1u);
case 0x52c962:
// guest 0x52c962 size=3 ops=3 kind=native
op_MOV_0916ff0cb031256d(m,0x52c962,0x8u);
case 0x52c965:
// guest 0x52c965 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x52c965,0x0u,0x4u);
case 0x52c966:
// guest 0x52c966 size=3 ops=4 kind=ret
return ret(m,0x52c966,3,4);
case 0x52c969:
// guest 0x52c969 size=4 ops=3 kind=native
op_MOV_3adca3e79f96a7a9(m,0x52c969,0x8u);
case 0x52c96d:
// guest 0x52c96d size=3 ops=3 kind=native
op_MOV_c44e57ed66fe62b2(m,0x52c96d,0x8u);
case 0x52c970:
// guest 0x52c970 size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x52c970,0x4u);
case 0x52c971:
// guest 0x52c971 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x52c971,0x1u,0x4u);
case 0x52c973:
// guest 0x52c973 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x52c973,0x4u);
case 0x52c974:
// guest 0x52c974 size=5 ops=3 kind=stop
return stop(0x52c974,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5425529,4]]],["CALL",null,[["ram",5422976,4]]]]
case 0x52c979:
// guest 0x52c979 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x52c979,0x0u,0x4u);
case 0x52c97a:
// guest 0x52c97a size=3 ops=4 kind=ret
return ret(m,0x52c97a,3,4);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_0052d150([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x52d150:
// guest 0x52d150 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x52d150,0x4u);
case 0x52d151:
// guest 0x52d151 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x52d151,0x4u);
case 0x52d152:
// guest 0x52d152 size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x52d152,0xcu);
case 0x52d156:
// guest 0x52d156 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x52d156,0x4u);
case 0x52d157:
// guest 0x52d157 size=2 ops=1 kind=native
op_MOV_c1e3757a356c3fe9(m,0x52d157);
case 0x52d159:
// guest 0x52d159 size=4 ops=3 kind=native
op_MOV_761ebe1786ca85de(m,0x52d159,0x10u);
case 0x52d15d:
// guest 0x52d15d size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x52d15d,0x8a8a18u,0x4u);
case 0x52d162:
// guest 0x52d162 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x52d162,0x4u);
case 0x52d163:
// guest 0x52d163 size=5 ops=3 kind=stop
return stop(0x52d163,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5427560,4]]],["CALL",null,[["ram",7240832,4]]]]
case 0x52d168:
// guest 0x52d168 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x52d168,0xcu,0x0u,0xffu,0x1u);
case 0x52d16b:
// guest 0x52d16b size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x52d16b,0x0u,0xffu,0x1u);
case 0x52d16d:
// guest 0x52d16d size=6 ops=1 kind=branch
return branch(0x0,0x52d1f8,0x52d173,op_JZ_1350cc0dd448a91b(m,0x52d16d));
case 0x52d173:
// guest 0x52d173 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x52d173,0xcu);
case 0x52d177:
// guest 0x52d177 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x52d177,0x0u,0xffu,0x1u);
case 0x52d179:
// guest 0x52d179 size=2 ops=1 kind=branch
return branch(0x0,0x52d1f8,0x52d17b,op_JZ_e0d8aa90cf1c04fd(m,0x52d179));
case 0x52d17b:
// guest 0x52d17b size=3 ops=3 kind=native
op_MOV_e82af6a75c2b6220(m,0x52d17b,0x4u);
case 0x52d17e:
// guest 0x52d17e size=6 ops=10 kind=native
op_CMP_bfe3a576e47aff89(m,0x52d17e,0xa10e70u,0x0u,0xffu,0x1u);
case 0x52d184:
// guest 0x52d184 size=2 ops=1 kind=branch
return branch(0x0,0x52d19c,0x52d186,op_JZ_e0d8aa90cf1c04fd(m,0x52d184));
case 0x52d186:
// guest 0x52d186 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x52d186,0xa10e70u,0x4u);
case 0x52d18b:
// guest 0x52d18b size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x52d18b,0x4u);
case 0x52d18c:
// guest 0x52d18c size=5 ops=3 kind=stop
return stop(0x52d18c,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5427601,4]]],["CALL",null,[["ram",7165552,4]]]]
case 0x52d191:
// guest 0x52d191 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x52d191,0x8u,0x0u,0xffu,0x1u);
case 0x52d194:
// guest 0x52d194 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x52d194,0x0u,0xffu,0x1u);
case 0x52d196:
// guest 0x52d196 size=2 ops=1 kind=branch
return branch(0x0,0x52d1f8,0x52d198,op_JZ_e0d8aa90cf1c04fd(m,0x52d196));
case 0x52d198:
// guest 0x52d198 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x52d198,0xcu);
case 0x52d19c:
// guest 0x52d19c size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x52d19c,0x0u,0xffu,0x1u);
case 0x52d19e:
// guest 0x52d19e size=2 ops=1 kind=branch
return branch(0x0,0x52d1a5,0x52d1a0,op_JZ_e0d8aa90cf1c04fd(m,0x52d19e));
case 0x52d1a0:
// guest 0x52d1a0 size=3 ops=2 kind=native
op_LEA_d62fc997766a306f(m,0x52d1a0,0xfffffffcu);
case 0x52d1a3:
// guest 0x52d1a3 size=2 ops=1 kind=branch
return branch(0x0,0x52d1a7,0x52d1a5,op_JMP_7ecfd8300118249e(m,0x52d1a3));
case 0x52d1a5:
// guest 0x52d1a5 size=2 ops=9 kind=native
op_XOR_988346022badd88f(m,0x52d1a5,0x0u,0xffu,0x1u);
case 0x52d1a7:
// guest 0x52d1a7 size=4 ops=12 kind=native
op_CMP_fac15c3088ec03fa(m,0x52d1a7,0xcu,0x0u,0xffu,0x1u);
case 0x52d1ab:
// guest 0x52d1ab size=4 ops=3 kind=native
op_MOV_84b1df755ba52786(m,0x52d1ab,0x4u);
case 0x52d1af:
// guest 0x52d1af size=2 ops=1 kind=branch
return branch(0x0,0x52d1cc,0x52d1b1,op_JZ_e0d8aa90cf1c04fd(m,0x52d1af));
case 0x52d1b1:
// guest 0x52d1b1 size=6 ops=1 kind=native
op_MOV_8f21430372f5355d(m,0x52d1b1,0xa17e2cu);
case 0x52d1b7:
// guest 0x52d1b7 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x52d1b7,0x8bab80u,0x4u);
case 0x52d1bc:
// guest 0x52d1bc size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x52d1bc,0x4u);
case 0x52d1bd:
// guest 0x52d1bd size=5 ops=3 kind=stop
return stop(0x52d1bd,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5427650,4]]],["CALL",null,[["ram",7212928,4]]]]
case 0x52d1c2:
// guest 0x52d1c2 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x52d1c2,0x8u,0x0u,0xffu,0x1u);
case 0x52d1c5:
// guest 0x52d1c5 size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x52d1c5,0x0u,0xffu,0x1u);
case 0x52d1c7:
// guest 0x52d1c7 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x52d1c7,0x0u,0x4u);
case 0x52d1c8:
// guest 0x52d1c8 size=1 ops=4 kind=native
op_POP_14fcfe732448b21f(m,0x52d1c8,0x0u,0x4u);
case 0x52d1c9:
// guest 0x52d1c9 size=3 ops=4 kind=ret
return ret(m,0x52d1c9,3,4);
case 0x52d1cc:
// guest 0x52d1cc size=4 ops=17 kind=native
op_ADD_6718eab583aea6a5(m,0x52d1cc,0x4u,0x1u,0x0u,0xffu);
case 0x52d1d0:
// guest 0x52d1d0 size=2 ops=2 kind=native
op_MOV_a4890e9ae773f0c7(m,0x52d1d0);
case 0x52d1d2:
// guest 0x52d1d2 size=2 ops=2 kind=native
op_MOV_68e55ef529a9c751(m,0x52d1d2);
case 0x52d1d4:
// guest 0x52d1d4 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x52d1d4,0x4u);
case 0x52d1d5:
// guest 0x52d1d5 size=2 ops=4 kind=stop
return stop(0x52d1d5,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",8,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5427671,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x52d1d7:
// guest 0x52d1d7 size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x52d1d7,0x4u);
case 0x52d1db:
// guest 0x52d1db size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x52d1db,0x4u);
case 0x52d1dc:
// guest 0x52d1dc size=6 ops=2 kind=native
op_LEA_f7ef102bc6eeb276(m,0x52d1dc,0x160u);
case 0x52d1e2:
// guest 0x52d1e2 size=5 ops=3 kind=stop
return stop(0x52d1e2,"CALL","call-unresolved-entry"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5427687,4]]],["CALL",null,[["ram",5425456,4]]]]
case 0x52d1e7:
// guest 0x52d1e7 size=7 ops=9 kind=native
op_ADD_94e7023b1925d6ff(m,0x52d1e7,0xa163b8u,0x1u,0x0u,0xffu);
case 0x52d1ee:
// guest 0x52d1ee size=5 ops=1 kind=native
op_MOV_46a8cf8eab3aa2eb(m,0x52d1ee,0xa163b8u);
case 0x52d1f3:
// guest 0x52d1f3 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x52d1f3,0x0u,0x4u);
case 0x52d1f4:
// guest 0x52d1f4 size=1 ops=4 kind=native
op_POP_14fcfe732448b21f(m,0x52d1f4,0x0u,0x4u);
case 0x52d1f5:
// guest 0x52d1f5 size=3 ops=4 kind=ret
return ret(m,0x52d1f5,3,4);
case 0x52d1f8:
// guest 0x52d1f8 size=6 ops=1 kind=native
op_MOV_4b4fc91b977cffc9(m,0x52d1f8,0xa16b7cu);
case 0x52d1fe:
// guest 0x52d1fe size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x52d1fe,0x8bab5cu,0x4u);
case 0x52d203:
// guest 0x52d203 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x52d203,0x4u);
case 0x52d204:
// guest 0x52d204 size=5 ops=3 kind=stop
return stop(0x52d204,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5427721,4]]],["CALL",null,[["ram",7212928,4]]]]
case 0x52d209:
// guest 0x52d209 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x52d209,0x8u,0x0u,0xffu,0x1u);
case 0x52d20c:
// guest 0x52d20c size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x52d20c,0x0u,0xffu,0x1u);
case 0x52d20e:
// guest 0x52d20e size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x52d20e,0x0u,0x4u);
case 0x52d20f:
// guest 0x52d20f size=1 ops=4 kind=native
op_POP_14fcfe732448b21f(m,0x52d20f,0x0u,0x4u);
case 0x52d210:
// guest 0x52d210 size=3 ops=4 kind=ret
return ret(m,0x52d210,3,4);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
}
#include "repe_cmpsb.hpp"
#include "string_step.hpp"
#include "service.hpp"
#include "text_calls.hpp"
namespace whole {
void op_ADD_550b8d89abd783d6(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_ADD_94e7023b1925d6ff(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_ADD_ce42f2b1e0dc533f(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_ADD_e76138968083786c(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_CMP_1862b5c6bcf903c7(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_CMP_51bf143df2b8c756(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_CMP_78b88784b1be7364(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_CMP_fb36a5c327ba6d1d(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_FLD_266c669064b43fff(Client& m,u32 pc,Word p0);
void op_FSTP_226493a4fbf806de(Client& m,u32 pc,Word p0);
bool op_JL_b9a283ed618e58f8(Client& m,u32 pc);
bool op_JMP_7ecfd8300118249e(Client& m,u32 pc);
bool op_JZ_e0d8aa90cf1c04fd(Client& m,u32 pc);
void op_LEA_527d6763605e57c2(Client& m,u32 pc,Word p0);
void op_LEA_d7305c7721e4857f(Client& m,u32 pc,Word p0);
void op_MOV_31c4594fd39fd4ec(Client& m,u32 pc);
void op_MOV_3879615ed9321cf4(Client& m,u32 pc,Word p0);
void op_MOV_46a8cf8eab3aa2eb(Client& m,u32 pc,Word p0);
void op_MOV_4b4fc91b977cffc9(Client& m,u32 pc,Word p0);
void op_MOV_5a31eb65ba2b5640(Client& m,u32 pc);
void op_MOV_92c101bcda0d9013(Client& m,u32 pc);
void op_MOV_b7bd14c75f7c388e(Client& m,u32 pc,Word p0);
void op_MOV_b87d0a0348ea1f83(Client& m,u32 pc,Word p0);
void op_MOV_c06c291ceeb25a29(Client& m,u32 pc);
void op_MOV_c1e3757a356c3fe9(Client& m,u32 pc);
void op_MOV_c2a7f527a5a3cda2(Client& m,u32 pc,Word p0);
void op_MOV_d160081d10ce0f5c(Client& m,u32 pc);
void op_MOV_d54a056f93ba8540(Client& m,u32 pc,Word p0);
void op_MOV_e1cb3f41e32d91f2(Client& m,u32 pc);
void op_MOV_f2bc3a3e3916e669(Client& m,u32 pc,Word p0);
void op_MOV_f417114c8e63454e(Client& m,u32 pc,Word p0);
void op_MOV_fc4adcc45953c92a(Client& m,u32 pc);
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
void op_SUB_63d014e01d912413(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_TEST_3fbfece0354c46d2(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_TEST_5eb6e693cd8e0fab(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_TEST_c2261b5cf518534a(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_0614199b9892816d(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_bad1329b5002a278(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_d9ea3496ba8ea4db(Client& m,u32 pc,Word p0,Word p1,Word p2);
Transfer orphan_0065dda0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x65dda0:
// guest 0x65dda0 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x65dda0,0x4u);
case 0x65dda4:
// guest 0x65dda4 size=3 ops=9 kind=native
op_SUB_63d014e01d912413(m,0x65dda4,0x10u,0x0u,0xffu,0x1u);
case 0x65dda7:
// guest 0x65dda7 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65dda7,0x4u);
case 0x65dda8:
// guest 0x65dda8 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65dda8,0x4u);
case 0x65dda9:
// guest 0x65dda9 size=2 ops=1 kind=native
op_MOV_c1e3757a356c3fe9(m,0x65dda9);
case 0x65ddab:
// guest 0x65ddab size=5 ops=3 kind=stop
return stop(0x65ddab,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6675888,4]]],["CALL",null,[["ram",7208480,4]]]]
case 0x65ddb0:
// guest 0x65ddb0 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65ddb0,0x4u,0x0u,0xffu,0x1u);
case 0x65ddb3:
// guest 0x65ddb3 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x65ddb3,0x0u,0xffu,0x1u);
case 0x65ddb5:
// guest 0x65ddb5 size=2 ops=1 kind=branch
return branch(0x0,0x65ddd4,0x65ddb7,op_JZ_e0d8aa90cf1c04fd(m,0x65ddb5));
case 0x65ddb7:
// guest 0x65ddb7 size=6 ops=1 kind=native
op_MOV_4b4fc91b977cffc9(m,0x65ddb7,0xa16b7cu);
case 0x65ddbd:
// guest 0x65ddbd size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65ddbd,0x8cb3a0u,0x4u);
case 0x65ddc2:
// guest 0x65ddc2 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x65ddc2,0x4u);
case 0x65ddc3:
// guest 0x65ddc3 size=5 ops=3 kind=stop
return stop(0x65ddc3,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6675912,4]]],["CALL",null,[["ram",7212928,4]]]]
case 0x65ddc8:
// guest 0x65ddc8 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65ddc8,0x8u,0x0u,0xffu,0x1u);
case 0x65ddcb:
// guest 0x65ddcb size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x65ddcb,0x0u,0xffu,0x1u);
case 0x65ddcd:
// guest 0x65ddcd size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x65ddcd,0x0u,0x4u);
case 0x65ddce:
// guest 0x65ddce size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65ddce,0x10u,0x0u,0xffu,0x1u);
case 0x65ddd1:
// guest 0x65ddd1 size=3 ops=4 kind=ret
return ret(m,0x65ddd1,3,4);
case 0x65ddd4:
// guest 0x65ddd4 size=2 ops=2 kind=native
op_MOV_d160081d10ce0f5c(m,0x65ddd4);
case 0x65ddd6:
// guest 0x65ddd6 size=3 ops=3 kind=native
op_MOV_f2bc3a3e3916e669(m,0x65ddd6,0x4u);
case 0x65ddd9:
// guest 0x65ddd9 size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x65ddd9,0x4u);
case 0x65dddd:
// guest 0x65dddd size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65dddd,0x4u);
case 0x65ddde:
// guest 0x65ddde size=2 ops=1 kind=native
op_MOV_fc4adcc45953c92a(m,0x65ddde);
case 0x65dde0:
// guest 0x65dde0 size=2 ops=4 kind=stop
return stop(0x65dde0,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",8,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6675938,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x65dde2:
// guest 0x65dde2 size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x65dde2,0x4u);
case 0x65dde6:
// guest 0x65dde6 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65dde6,0x4u);
case 0x65dde7:
// guest 0x65dde7 size=2 ops=1 kind=native
op_MOV_c06c291ceeb25a29(m,0x65dde7);
case 0x65dde9:
// guest 0x65dde9 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x65dde9,0x4u);
case 0x65ddea:
// guest 0x65ddea size=5 ops=3 kind=stop
return stop(0x65ddea,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6675951,4]]],["CALL",null,[["ram",6909214,4]]]]
case 0x65ddef:
// guest 0x65ddef size=4 ops=2 kind=native
op_LEA_d7305c7721e4857f(m,0x65ddef,0x4u);
case 0x65ddf3:
// guest 0x65ddf3 size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x65ddf3,0x4u);
case 0x65ddf4:
// guest 0x65ddf4 size=2 ops=1 kind=native
op_MOV_fc4adcc45953c92a(m,0x65ddf4);
case 0x65ddf6:
// guest 0x65ddf6 size=5 ops=3 kind=stop
return stop(0x65ddf6,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6675963,4]]],["CALL",null,[["ram",6678000,4]]]]
case 0x65ddfb:
// guest 0x65ddfb size=2 ops=9 kind=native
op_TEST_5eb6e693cd8e0fab(m,0x65ddfb,0x0u,0xffu,0x1u);
case 0x65ddfd:
// guest 0x65ddfd size=2 ops=1 kind=branch
return branch(0x0,0x65ddcb,0x65ddff,op_JZ_e0d8aa90cf1c04fd(m,0x65ddfd));
case 0x65ddff:
// guest 0x65ddff size=7 ops=9 kind=native
op_ADD_94e7023b1925d6ff(m,0x65ddff,0xa163b8u,0x1u,0x0u,0xffu);
case 0x65de06:
// guest 0x65de06 size=5 ops=1 kind=native
op_MOV_46a8cf8eab3aa2eb(m,0x65de06,0xa163b8u);
case 0x65de0b:
// guest 0x65de0b size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x65de0b,0x0u,0x4u);
case 0x65de0c:
// guest 0x65de0c size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65de0c,0x10u,0x0u,0xffu,0x1u);
case 0x65de0f:
// guest 0x65de0f size=3 ops=4 kind=ret
return ret(m,0x65de0f,3,4);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_0065deb0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x65deb0:
// guest 0x65deb0 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x65deb0,0x4u);
case 0x65deb4:
// guest 0x65deb4 size=3 ops=9 kind=native
op_SUB_63d014e01d912413(m,0x65deb4,0x10u,0x0u,0xffu,0x1u);
case 0x65deb7:
// guest 0x65deb7 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65deb7,0x4u);
case 0x65deb8:
// guest 0x65deb8 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65deb8,0x4u);
case 0x65deb9:
// guest 0x65deb9 size=2 ops=1 kind=native
op_MOV_c1e3757a356c3fe9(m,0x65deb9);
case 0x65debb:
// guest 0x65debb size=5 ops=3 kind=stop
return stop(0x65debb,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6676160,4]]],["CALL",null,[["ram",7208480,4]]]]
case 0x65dec0:
// guest 0x65dec0 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65dec0,0x4u,0x0u,0xffu,0x1u);
case 0x65dec3:
// guest 0x65dec3 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x65dec3,0x0u,0xffu,0x1u);
case 0x65dec5:
// guest 0x65dec5 size=2 ops=1 kind=branch
return branch(0x0,0x65dee4,0x65dec7,op_JZ_e0d8aa90cf1c04fd(m,0x65dec5));
case 0x65dec7:
// guest 0x65dec7 size=6 ops=1 kind=native
op_MOV_4b4fc91b977cffc9(m,0x65dec7,0xa16b7cu);
case 0x65decd:
// guest 0x65decd size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65decd,0x8cb408u,0x4u);
case 0x65ded2:
// guest 0x65ded2 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x65ded2,0x4u);
case 0x65ded3:
// guest 0x65ded3 size=5 ops=3 kind=stop
return stop(0x65ded3,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6676184,4]]],["CALL",null,[["ram",7212928,4]]]]
case 0x65ded8:
// guest 0x65ded8 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65ded8,0x8u,0x0u,0xffu,0x1u);
case 0x65dedb:
// guest 0x65dedb size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x65dedb,0x0u,0xffu,0x1u);
case 0x65dedd:
// guest 0x65dedd size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x65dedd,0x0u,0x4u);
case 0x65dede:
// guest 0x65dede size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65dede,0x10u,0x0u,0xffu,0x1u);
case 0x65dee1:
// guest 0x65dee1 size=3 ops=4 kind=ret
return ret(m,0x65dee1,3,4);
case 0x65dee4:
// guest 0x65dee4 size=2 ops=2 kind=native
op_MOV_d160081d10ce0f5c(m,0x65dee4);
case 0x65dee6:
// guest 0x65dee6 size=3 ops=3 kind=native
op_MOV_f2bc3a3e3916e669(m,0x65dee6,0x4u);
case 0x65dee9:
// guest 0x65dee9 size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x65dee9,0x4u);
case 0x65deea:
// guest 0x65deea size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x65deea,0x8u);
case 0x65deee:
// guest 0x65deee size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65deee,0x4u);
case 0x65deef:
// guest 0x65deef size=2 ops=1 kind=native
op_MOV_fc4adcc45953c92a(m,0x65deef);
case 0x65def1:
// guest 0x65def1 size=2 ops=4 kind=stop
return stop(0x65def1,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",8,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6676211,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x65def3:
// guest 0x65def3 size=2 ops=3 kind=native
op_PUSH_31da19997186bf0e(m,0x65def3,0x4u);
case 0x65def5:
// guest 0x65def5 size=5 ops=3 kind=stop
return stop(0x65def5,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6676218,4]]],["CALL",null,[["ram",7284304,4]]]]
case 0x65defa:
// guest 0x65defa size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65defa,0x4u,0x0u,0xffu,0x1u);
case 0x65defd:
// guest 0x65defd size=2 ops=1 kind=native
op_MOV_92c101bcda0d9013(m,0x65defd);
case 0x65deff:
// guest 0x65deff size=2 ops=9 kind=native
op_XOR_bad1329b5002a278(m,0x65deff,0x0u,0xffu,0x1u);
case 0x65df01:
// guest 0x65df01 size=4 ops=15 kind=native
op_FLD_266c669064b43fff(m,0x65df01,0x8u);
case 0x65df05:
// guest 0x65df05 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x65df05,0x4u);
case 0x65df06:
// guest 0x65df06 size=3 ops=10 kind=native
op_FSTP_226493a4fbf806de(m,0x65df06,0x0u);
case 0x65df09:
// guest 0x65df09 size=5 ops=3 kind=stop
return stop(0x65df09,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6676238,4]]],["CALL",null,[["ram",6646832,4]]]]
case 0x65df0e:
// guest 0x65df0e size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65df0e,0x4u);
case 0x65df0f:
// guest 0x65df0f size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65df0f,0x4u);
case 0x65df10:
// guest 0x65df10 size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x65df10,0x4u);
case 0x65df11:
// guest 0x65df11 size=5 ops=3 kind=stop
return stop(0x65df11,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6676246,4]]],["CALL",null,[["ram",7284752,4]]]]
case 0x65df16:
// guest 0x65df16 size=3 ops=9 kind=native
op_ADD_ce42f2b1e0dc533f(m,0x65df16,0x1u,0x0u,0xffu);
case 0x65df19:
// guest 0x65df19 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65df19,0x10u,0x0u,0xffu,0x1u);
case 0x65df1c:
// guest 0x65df1c size=3 ops=10 kind=native
op_CMP_51bf143df2b8c756(m,0x65df1c,0x4u,0x0u,0xffu,0x1u);
case 0x65df1f:
// guest 0x65df1f size=2 ops=2 kind=branch
return branch(0x0,0x65df01,0x65df21,op_JL_b9a283ed618e58f8(m,0x65df1f));
case 0x65df21:
// guest 0x65df21 size=2 ops=1 kind=native
op_MOV_5a31eb65ba2b5640(m,0x65df21);
case 0x65df23:
// guest 0x65df23 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x65df23,0x0u,0x4u);
case 0x65df24:
// guest 0x65df24 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x65df24,0x0u,0x4u);
case 0x65df25:
// guest 0x65df25 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65df25,0x10u,0x0u,0xffu,0x1u);
case 0x65df28:
// guest 0x65df28 size=3 ops=4 kind=ret
return ret(m,0x65df28,3,4);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_0065ec80([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x65ec80:
// guest 0x65ec80 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x65ec80,0x4u);
case 0x65ec84:
// guest 0x65ec84 size=3 ops=9 kind=native
op_SUB_63d014e01d912413(m,0x65ec84,0xcu,0x0u,0xffu,0x1u);
case 0x65ec87:
// guest 0x65ec87 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65ec87,0x4u);
case 0x65ec88:
// guest 0x65ec88 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65ec88,0x4u);
case 0x65ec89:
// guest 0x65ec89 size=2 ops=1 kind=native
op_MOV_c1e3757a356c3fe9(m,0x65ec89);
case 0x65ec8b:
// guest 0x65ec8b size=5 ops=3 kind=stop
return stop(0x65ec8b,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6679696,4]]],["CALL",null,[["ram",7208480,4]]]]
case 0x65ec90:
// guest 0x65ec90 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65ec90,0x4u,0x0u,0xffu,0x1u);
case 0x65ec93:
// guest 0x65ec93 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x65ec93,0x0u,0xffu,0x1u);
case 0x65ec95:
// guest 0x65ec95 size=2 ops=1 kind=branch
return branch(0x0,0x65ecb4,0x65ec97,op_JZ_e0d8aa90cf1c04fd(m,0x65ec95));
case 0x65ec97:
// guest 0x65ec97 size=6 ops=1 kind=native
op_MOV_4b4fc91b977cffc9(m,0x65ec97,0xa16b7cu);
case 0x65ec9d:
// guest 0x65ec9d size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65ec9d,0x8cb3a0u,0x4u);
case 0x65eca2:
// guest 0x65eca2 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x65eca2,0x4u);
case 0x65eca3:
// guest 0x65eca3 size=5 ops=3 kind=stop
return stop(0x65eca3,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6679720,4]]],["CALL",null,[["ram",7212928,4]]]]
case 0x65eca8:
// guest 0x65eca8 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65eca8,0x8u,0x0u,0xffu,0x1u);
case 0x65ecab:
// guest 0x65ecab size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x65ecab,0x0u,0xffu,0x1u);
case 0x65ecad:
// guest 0x65ecad size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x65ecad,0x0u,0x4u);
case 0x65ecae:
// guest 0x65ecae size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65ecae,0xcu,0x0u,0xffu,0x1u);
case 0x65ecb1:
// guest 0x65ecb1 size=3 ops=4 kind=ret
return ret(m,0x65ecb1,3,4);
case 0x65ecb4:
// guest 0x65ecb4 size=2 ops=2 kind=native
op_MOV_d160081d10ce0f5c(m,0x65ecb4);
case 0x65ecb6:
// guest 0x65ecb6 size=3 ops=3 kind=native
op_MOV_f2bc3a3e3916e669(m,0x65ecb6,0x4u);
case 0x65ecb9:
// guest 0x65ecb9 size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x65ecb9,0x4u);
case 0x65ecbd:
// guest 0x65ecbd size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65ecbd,0x4u);
case 0x65ecbe:
// guest 0x65ecbe size=2 ops=1 kind=native
op_MOV_fc4adcc45953c92a(m,0x65ecbe);
case 0x65ecc0:
// guest 0x65ecc0 size=2 ops=4 kind=stop
return stop(0x65ecc0,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",8,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6679746,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x65ecc2:
// guest 0x65ecc2 size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x65ecc2,0x4u);
case 0x65ecc6:
// guest 0x65ecc6 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65ecc6,0x4u);
case 0x65ecc7:
// guest 0x65ecc7 size=2 ops=1 kind=native
op_MOV_c06c291ceeb25a29(m,0x65ecc7);
case 0x65ecc9:
// guest 0x65ecc9 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x65ecc9,0x4u);
case 0x65ecca:
// guest 0x65ecca size=5 ops=3 kind=stop
return stop(0x65ecca,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6679759,4]]],["CALL",null,[["ram",6909130,4]]]]
case 0x65eccf:
// guest 0x65eccf size=4 ops=2 kind=native
op_LEA_d7305c7721e4857f(m,0x65eccf,0x4u);
case 0x65ecd3:
// guest 0x65ecd3 size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x65ecd3,0x4u);
case 0x65ecd4:
// guest 0x65ecd4 size=2 ops=1 kind=native
op_MOV_fc4adcc45953c92a(m,0x65ecd4);
case 0x65ecd6:
// guest 0x65ecd6 size=5 ops=3 kind=stop
return stop(0x65ecd6,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6679771,4]]],["CALL",null,[["ram",6678000,4]]]]
case 0x65ecdb:
// guest 0x65ecdb size=2 ops=9 kind=native
op_TEST_5eb6e693cd8e0fab(m,0x65ecdb,0x0u,0xffu,0x1u);
case 0x65ecdd:
// guest 0x65ecdd size=2 ops=1 kind=branch
return branch(0x0,0x65ecab,0x65ecdf,op_JZ_e0d8aa90cf1c04fd(m,0x65ecdd));
case 0x65ecdf:
// guest 0x65ecdf size=7 ops=9 kind=native
op_ADD_94e7023b1925d6ff(m,0x65ecdf,0xa163b8u,0x1u,0x0u,0xffu);
case 0x65ece6:
// guest 0x65ece6 size=5 ops=1 kind=native
op_MOV_46a8cf8eab3aa2eb(m,0x65ece6,0xa163b8u);
case 0x65eceb:
// guest 0x65eceb size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x65eceb,0x0u,0x4u);
case 0x65ecec:
// guest 0x65ecec size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65ecec,0xcu,0x0u,0xffu,0x1u);
case 0x65ecef:
// guest 0x65ecef size=3 ops=4 kind=ret
return ret(m,0x65ecef,3,4);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_0065ed90([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x65ed90:
// guest 0x65ed90 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x65ed90,0x4u);
case 0x65ed94:
// guest 0x65ed94 size=3 ops=9 kind=native
op_SUB_63d014e01d912413(m,0x65ed94,0xcu,0x0u,0xffu,0x1u);
case 0x65ed97:
// guest 0x65ed97 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65ed97,0x4u);
case 0x65ed98:
// guest 0x65ed98 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65ed98,0x4u);
case 0x65ed99:
// guest 0x65ed99 size=2 ops=1 kind=native
op_MOV_c1e3757a356c3fe9(m,0x65ed99);
case 0x65ed9b:
// guest 0x65ed9b size=5 ops=3 kind=stop
return stop(0x65ed9b,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6679968,4]]],["CALL",null,[["ram",7208480,4]]]]
case 0x65eda0:
// guest 0x65eda0 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65eda0,0x4u,0x0u,0xffu,0x1u);
case 0x65eda3:
// guest 0x65eda3 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x65eda3,0x0u,0xffu,0x1u);
case 0x65eda5:
// guest 0x65eda5 size=2 ops=1 kind=branch
return branch(0x0,0x65edc4,0x65eda7,op_JZ_e0d8aa90cf1c04fd(m,0x65eda5));
case 0x65eda7:
// guest 0x65eda7 size=6 ops=1 kind=native
op_MOV_4b4fc91b977cffc9(m,0x65eda7,0xa16b7cu);
case 0x65edad:
// guest 0x65edad size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65edad,0x8cb408u,0x4u);
case 0x65edb2:
// guest 0x65edb2 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x65edb2,0x4u);
case 0x65edb3:
// guest 0x65edb3 size=5 ops=3 kind=stop
return stop(0x65edb3,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6679992,4]]],["CALL",null,[["ram",7212928,4]]]]
case 0x65edb8:
// guest 0x65edb8 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65edb8,0x8u,0x0u,0xffu,0x1u);
case 0x65edbb:
// guest 0x65edbb size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x65edbb,0x0u,0xffu,0x1u);
case 0x65edbd:
// guest 0x65edbd size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x65edbd,0x0u,0x4u);
case 0x65edbe:
// guest 0x65edbe size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65edbe,0xcu,0x0u,0xffu,0x1u);
case 0x65edc1:
// guest 0x65edc1 size=3 ops=4 kind=ret
return ret(m,0x65edc1,3,4);
case 0x65edc4:
// guest 0x65edc4 size=2 ops=2 kind=native
op_MOV_d160081d10ce0f5c(m,0x65edc4);
case 0x65edc6:
// guest 0x65edc6 size=3 ops=3 kind=native
op_MOV_f2bc3a3e3916e669(m,0x65edc6,0x4u);
case 0x65edc9:
// guest 0x65edc9 size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x65edc9,0x4u);
case 0x65edca:
// guest 0x65edca size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x65edca,0x8u);
case 0x65edce:
// guest 0x65edce size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65edce,0x4u);
case 0x65edcf:
// guest 0x65edcf size=2 ops=1 kind=native
op_MOV_fc4adcc45953c92a(m,0x65edcf);
case 0x65edd1:
// guest 0x65edd1 size=2 ops=4 kind=stop
return stop(0x65edd1,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",8,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6680019,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x65edd3:
// guest 0x65edd3 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x65edd3,0x3u,0x4u);
case 0x65edd5:
// guest 0x65edd5 size=5 ops=3 kind=stop
return stop(0x65edd5,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6680026,4]]],["CALL",null,[["ram",7284304,4]]]]
case 0x65edda:
// guest 0x65edda size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65edda,0x4u,0x0u,0xffu,0x1u);
case 0x65eddd:
// guest 0x65eddd size=2 ops=1 kind=native
op_MOV_92c101bcda0d9013(m,0x65eddd);
case 0x65eddf:
// guest 0x65eddf size=2 ops=9 kind=native
op_XOR_bad1329b5002a278(m,0x65eddf,0x0u,0xffu,0x1u);
case 0x65ede1:
// guest 0x65ede1 size=4 ops=15 kind=native
op_FLD_266c669064b43fff(m,0x65ede1,0x8u);
case 0x65ede5:
// guest 0x65ede5 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x65ede5,0x4u);
case 0x65ede6:
// guest 0x65ede6 size=3 ops=10 kind=native
op_FSTP_226493a4fbf806de(m,0x65ede6,0x0u);
case 0x65ede9:
// guest 0x65ede9 size=5 ops=3 kind=stop
return stop(0x65ede9,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6680046,4]]],["CALL",null,[["ram",6646832,4]]]]
case 0x65edee:
// guest 0x65edee size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65edee,0x4u);
case 0x65edef:
// guest 0x65edef size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65edef,0x4u);
case 0x65edf0:
// guest 0x65edf0 size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x65edf0,0x4u);
case 0x65edf1:
// guest 0x65edf1 size=5 ops=3 kind=stop
return stop(0x65edf1,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6680054,4]]],["CALL",null,[["ram",7284752,4]]]]
case 0x65edf6:
// guest 0x65edf6 size=3 ops=9 kind=native
op_ADD_ce42f2b1e0dc533f(m,0x65edf6,0x1u,0x0u,0xffu);
case 0x65edf9:
// guest 0x65edf9 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65edf9,0x10u,0x0u,0xffu,0x1u);
case 0x65edfc:
// guest 0x65edfc size=3 ops=10 kind=native
op_CMP_51bf143df2b8c756(m,0x65edfc,0x3u,0x0u,0xffu,0x1u);
case 0x65edff:
// guest 0x65edff size=2 ops=2 kind=branch
return branch(0x0,0x65ede1,0x65ee01,op_JL_b9a283ed618e58f8(m,0x65edff));
case 0x65ee01:
// guest 0x65ee01 size=2 ops=1 kind=native
op_MOV_5a31eb65ba2b5640(m,0x65ee01);
case 0x65ee03:
// guest 0x65ee03 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x65ee03,0x0u,0x4u);
case 0x65ee04:
// guest 0x65ee04 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x65ee04,0x0u,0x4u);
case 0x65ee05:
// guest 0x65ee05 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65ee05,0xcu,0x0u,0xffu,0x1u);
case 0x65ee08:
// guest 0x65ee08 size=3 ops=4 kind=ret
return ret(m,0x65ee08,3,4);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_0065f120([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x65f120:
// guest 0x65f120 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x65f120,0x4u);
case 0x65f124:
// guest 0x65f124 size=3 ops=9 kind=native
op_SUB_63d014e01d912413(m,0x65f124,0x8u,0x0u,0xffu,0x1u);
case 0x65f127:
// guest 0x65f127 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65f127,0x4u);
case 0x65f128:
// guest 0x65f128 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65f128,0x4u);
case 0x65f129:
// guest 0x65f129 size=2 ops=1 kind=native
op_MOV_c1e3757a356c3fe9(m,0x65f129);
case 0x65f12b:
// guest 0x65f12b size=5 ops=3 kind=stop
return stop(0x65f12b,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6680880,4]]],["CALL",null,[["ram",7208480,4]]]]
case 0x65f130:
// guest 0x65f130 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65f130,0x4u,0x0u,0xffu,0x1u);
case 0x65f133:
// guest 0x65f133 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x65f133,0x0u,0xffu,0x1u);
case 0x65f135:
// guest 0x65f135 size=2 ops=1 kind=branch
return branch(0x0,0x65f154,0x65f137,op_JZ_e0d8aa90cf1c04fd(m,0x65f135));
case 0x65f137:
// guest 0x65f137 size=6 ops=1 kind=native
op_MOV_4b4fc91b977cffc9(m,0x65f137,0xa16b7cu);
case 0x65f13d:
// guest 0x65f13d size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65f13d,0x8cb3a0u,0x4u);
case 0x65f142:
// guest 0x65f142 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x65f142,0x4u);
case 0x65f143:
// guest 0x65f143 size=5 ops=3 kind=stop
return stop(0x65f143,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6680904,4]]],["CALL",null,[["ram",7212928,4]]]]
case 0x65f148:
// guest 0x65f148 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65f148,0x8u,0x0u,0xffu,0x1u);
case 0x65f14b:
// guest 0x65f14b size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x65f14b,0x0u,0xffu,0x1u);
case 0x65f14d:
// guest 0x65f14d size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x65f14d,0x0u,0x4u);
case 0x65f14e:
// guest 0x65f14e size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65f14e,0x8u,0x0u,0xffu,0x1u);
case 0x65f151:
// guest 0x65f151 size=3 ops=4 kind=ret
return ret(m,0x65f151,3,4);
case 0x65f154:
// guest 0x65f154 size=2 ops=2 kind=native
op_MOV_d160081d10ce0f5c(m,0x65f154);
case 0x65f156:
// guest 0x65f156 size=3 ops=3 kind=native
op_MOV_f2bc3a3e3916e669(m,0x65f156,0x4u);
case 0x65f159:
// guest 0x65f159 size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x65f159,0x4u);
case 0x65f15d:
// guest 0x65f15d size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65f15d,0x4u);
case 0x65f15e:
// guest 0x65f15e size=2 ops=1 kind=native
op_MOV_fc4adcc45953c92a(m,0x65f15e);
case 0x65f160:
// guest 0x65f160 size=2 ops=4 kind=stop
return stop(0x65f160,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",8,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6680930,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x65f162:
// guest 0x65f162 size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x65f162,0x4u);
case 0x65f166:
// guest 0x65f166 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65f166,0x4u);
case 0x65f167:
// guest 0x65f167 size=2 ops=1 kind=native
op_MOV_c06c291ceeb25a29(m,0x65f167);
case 0x65f169:
// guest 0x65f169 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x65f169,0x4u);
case 0x65f16a:
// guest 0x65f16a size=5 ops=3 kind=stop
return stop(0x65f16a,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6680943,4]]],["CALL",null,[["ram",6909124,4]]]]
case 0x65f16f:
// guest 0x65f16f size=4 ops=2 kind=native
op_LEA_d7305c7721e4857f(m,0x65f16f,0x4u);
case 0x65f173:
// guest 0x65f173 size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x65f173,0x4u);
case 0x65f174:
// guest 0x65f174 size=2 ops=1 kind=native
op_MOV_fc4adcc45953c92a(m,0x65f174);
case 0x65f176:
// guest 0x65f176 size=5 ops=3 kind=stop
return stop(0x65f176,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6680955,4]]],["CALL",null,[["ram",6678000,4]]]]
case 0x65f17b:
// guest 0x65f17b size=2 ops=9 kind=native
op_TEST_5eb6e693cd8e0fab(m,0x65f17b,0x0u,0xffu,0x1u);
case 0x65f17d:
// guest 0x65f17d size=2 ops=1 kind=branch
return branch(0x0,0x65f14b,0x65f17f,op_JZ_e0d8aa90cf1c04fd(m,0x65f17d));
case 0x65f17f:
// guest 0x65f17f size=7 ops=9 kind=native
op_ADD_94e7023b1925d6ff(m,0x65f17f,0xa163b8u,0x1u,0x0u,0xffu);
case 0x65f186:
// guest 0x65f186 size=5 ops=1 kind=native
op_MOV_46a8cf8eab3aa2eb(m,0x65f186,0xa163b8u);
case 0x65f18b:
// guest 0x65f18b size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x65f18b,0x0u,0x4u);
case 0x65f18c:
// guest 0x65f18c size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65f18c,0x8u,0x0u,0xffu,0x1u);
case 0x65f18f:
// guest 0x65f18f size=3 ops=4 kind=ret
return ret(m,0x65f18f,3,4);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_0065f230([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x65f230:
// guest 0x65f230 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x65f230,0x4u);
case 0x65f234:
// guest 0x65f234 size=3 ops=9 kind=native
op_SUB_63d014e01d912413(m,0x65f234,0x8u,0x0u,0xffu,0x1u);
case 0x65f237:
// guest 0x65f237 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65f237,0x4u);
case 0x65f238:
// guest 0x65f238 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65f238,0x4u);
case 0x65f239:
// guest 0x65f239 size=2 ops=1 kind=native
op_MOV_c1e3757a356c3fe9(m,0x65f239);
case 0x65f23b:
// guest 0x65f23b size=5 ops=3 kind=stop
return stop(0x65f23b,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6681152,4]]],["CALL",null,[["ram",7208480,4]]]]
case 0x65f240:
// guest 0x65f240 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65f240,0x4u,0x0u,0xffu,0x1u);
case 0x65f243:
// guest 0x65f243 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x65f243,0x0u,0xffu,0x1u);
case 0x65f245:
// guest 0x65f245 size=2 ops=1 kind=branch
return branch(0x0,0x65f264,0x65f247,op_JZ_e0d8aa90cf1c04fd(m,0x65f245));
case 0x65f247:
// guest 0x65f247 size=6 ops=1 kind=native
op_MOV_4b4fc91b977cffc9(m,0x65f247,0xa16b7cu);
case 0x65f24d:
// guest 0x65f24d size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65f24d,0x8cb408u,0x4u);
case 0x65f252:
// guest 0x65f252 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x65f252,0x4u);
case 0x65f253:
// guest 0x65f253 size=5 ops=3 kind=stop
return stop(0x65f253,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6681176,4]]],["CALL",null,[["ram",7212928,4]]]]
case 0x65f258:
// guest 0x65f258 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65f258,0x8u,0x0u,0xffu,0x1u);
case 0x65f25b:
// guest 0x65f25b size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x65f25b,0x0u,0xffu,0x1u);
case 0x65f25d:
// guest 0x65f25d size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x65f25d,0x0u,0x4u);
case 0x65f25e:
// guest 0x65f25e size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65f25e,0x8u,0x0u,0xffu,0x1u);
case 0x65f261:
// guest 0x65f261 size=3 ops=4 kind=ret
return ret(m,0x65f261,3,4);
case 0x65f264:
// guest 0x65f264 size=2 ops=2 kind=native
op_MOV_d160081d10ce0f5c(m,0x65f264);
case 0x65f266:
// guest 0x65f266 size=3 ops=3 kind=native
op_MOV_f2bc3a3e3916e669(m,0x65f266,0x4u);
case 0x65f269:
// guest 0x65f269 size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x65f269,0x4u);
case 0x65f26a:
// guest 0x65f26a size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x65f26a,0x8u);
case 0x65f26e:
// guest 0x65f26e size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65f26e,0x4u);
case 0x65f26f:
// guest 0x65f26f size=2 ops=1 kind=native
op_MOV_fc4adcc45953c92a(m,0x65f26f);
case 0x65f271:
// guest 0x65f271 size=2 ops=4 kind=stop
return stop(0x65f271,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",8,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6681203,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x65f273:
// guest 0x65f273 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x65f273,0x2u,0x4u);
case 0x65f275:
// guest 0x65f275 size=5 ops=3 kind=stop
return stop(0x65f275,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6681210,4]]],["CALL",null,[["ram",7284304,4]]]]
case 0x65f27a:
// guest 0x65f27a size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65f27a,0x4u,0x0u,0xffu,0x1u);
case 0x65f27d:
// guest 0x65f27d size=2 ops=1 kind=native
op_MOV_92c101bcda0d9013(m,0x65f27d);
case 0x65f27f:
// guest 0x65f27f size=2 ops=9 kind=native
op_XOR_bad1329b5002a278(m,0x65f27f,0x0u,0xffu,0x1u);
case 0x65f281:
// guest 0x65f281 size=4 ops=15 kind=native
op_FLD_266c669064b43fff(m,0x65f281,0x8u);
case 0x65f285:
// guest 0x65f285 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x65f285,0x4u);
case 0x65f286:
// guest 0x65f286 size=3 ops=10 kind=native
op_FSTP_226493a4fbf806de(m,0x65f286,0x0u);
case 0x65f289:
// guest 0x65f289 size=5 ops=3 kind=stop
return stop(0x65f289,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6681230,4]]],["CALL",null,[["ram",6646832,4]]]]
case 0x65f28e:
// guest 0x65f28e size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65f28e,0x4u);
case 0x65f28f:
// guest 0x65f28f size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65f28f,0x4u);
case 0x65f290:
// guest 0x65f290 size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x65f290,0x4u);
case 0x65f291:
// guest 0x65f291 size=5 ops=3 kind=stop
return stop(0x65f291,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6681238,4]]],["CALL",null,[["ram",7284752,4]]]]
case 0x65f296:
// guest 0x65f296 size=3 ops=9 kind=native
op_ADD_ce42f2b1e0dc533f(m,0x65f296,0x1u,0x0u,0xffu);
case 0x65f299:
// guest 0x65f299 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65f299,0x10u,0x0u,0xffu,0x1u);
case 0x65f29c:
// guest 0x65f29c size=3 ops=10 kind=native
op_CMP_51bf143df2b8c756(m,0x65f29c,0x2u,0x0u,0xffu,0x1u);
case 0x65f29f:
// guest 0x65f29f size=2 ops=2 kind=branch
return branch(0x0,0x65f281,0x65f2a1,op_JL_b9a283ed618e58f8(m,0x65f29f));
case 0x65f2a1:
// guest 0x65f2a1 size=2 ops=1 kind=native
op_MOV_5a31eb65ba2b5640(m,0x65f2a1);
case 0x65f2a3:
// guest 0x65f2a3 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x65f2a3,0x0u,0x4u);
case 0x65f2a4:
// guest 0x65f2a4 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x65f2a4,0x0u,0x4u);
case 0x65f2a5:
// guest 0x65f2a5 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65f2a5,0x8u,0x0u,0xffu,0x1u);
case 0x65f2a8:
// guest 0x65f2a8 size=3 ops=4 kind=ret
return ret(m,0x65f2a8,3,4);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_0065f340([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x65f340:
// guest 0x65f340 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65f340,0x4u);
case 0x65f341:
// guest 0x65f341 size=4 ops=3 kind=native
op_MOV_b7bd14c75f7c388e(m,0x65f341,0x8u);
case 0x65f345:
// guest 0x65f345 size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x65f345,0x4u);
case 0x65f346:
// guest 0x65f346 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65f346,0x4u);
case 0x65f347:
// guest 0x65f347 size=2 ops=1 kind=native
op_MOV_31c4594fd39fd4ec(m,0x65f347);
case 0x65f349:
// guest 0x65f349 size=5 ops=3 kind=stop
return stop(0x65f349,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6681422,4]]],["CALL",null,[["ram",7208480,4]]]]
case 0x65f34e:
// guest 0x65f34e size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65f34e,0x4u,0x0u,0xffu,0x1u);
case 0x65f351:
// guest 0x65f351 size=3 ops=10 kind=native
op_CMP_1862b5c6bcf903c7(m,0x65f351,0x1u,0x0u,0xffu);
case 0x65f354:
// guest 0x65f354 size=2 ops=1 kind=branch
return branch(0x0,0x65f370,0x65f356,op_JZ_e0d8aa90cf1c04fd(m,0x65f354));
case 0x65f356:
// guest 0x65f356 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x65f356,0xa16b7cu);
case 0x65f35b:
// guest 0x65f35b size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65f35b,0x8cb528u,0x4u);
case 0x65f360:
// guest 0x65f360 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65f360,0x4u);
case 0x65f361:
// guest 0x65f361 size=5 ops=3 kind=stop
return stop(0x65f361,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6681446,4]]],["CALL",null,[["ram",7212928,4]]]]
case 0x65f366:
// guest 0x65f366 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65f366,0x8u,0x0u,0xffu,0x1u);
case 0x65f369:
// guest 0x65f369 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x65f369,0x0u,0x4u);
case 0x65f36a:
// guest 0x65f36a size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x65f36a,0x0u,0xffu,0x1u);
case 0x65f36c:
// guest 0x65f36c size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x65f36c,0x0u,0x4u);
case 0x65f36d:
// guest 0x65f36d size=3 ops=4 kind=ret
return ret(m,0x65f36d,3,4);
case 0x65f370:
// guest 0x65f370 size=3 ops=3 kind=native
op_MOV_3879615ed9321cf4(m,0x65f370,0xcu);
case 0x65f373:
// guest 0x65f373 size=3 ops=3 kind=native
op_MOV_d54a056f93ba8540(m,0x65f373,0x4u);
case 0x65f376:
// guest 0x65f376 size=5 ops=9 kind=native
op_CMP_fb36a5c327ba6d1d(m,0x65f376,0xa1b450u,0x0u,0xffu,0x1u);
case 0x65f37b:
// guest 0x65f37b size=2 ops=1 kind=branch
return branch(0x0,0x65f38f,0x65f37d,op_JZ_e0d8aa90cf1c04fd(m,0x65f37b));
case 0x65f37d:
// guest 0x65f37d size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65f37d,0xa1b450u,0x4u);
case 0x65f382:
// guest 0x65f382 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65f382,0x4u);
case 0x65f383:
// guest 0x65f383 size=5 ops=3 kind=stop
return stop(0x65f383,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6681480,4]]],["CALL",null,[["ram",7165552,4]]]]
case 0x65f388:
// guest 0x65f388 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65f388,0x8u,0x0u,0xffu,0x1u);
case 0x65f38b:
// guest 0x65f38b size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x65f38b,0x0u,0xffu,0x1u);
case 0x65f38d:
// guest 0x65f38d size=2 ops=1 kind=branch
return branch(0x0,0x65f39d,0x65f38f,op_JZ_e0d8aa90cf1c04fd(m,0x65f38d));
case 0x65f38f:
// guest 0x65f38f size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65f38f,0x4u);
case 0x65f390:
// guest 0x65f390 size=5 ops=3 kind=stop
return stop(0x65f390,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6681493,4]]],["CALL",null,[["ram",7261184,4]]]]
case 0x65f395:
// guest 0x65f395 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65f395,0x4u,0x0u,0xffu,0x1u);
case 0x65f398:
// guest 0x65f398 size=3 ops=10 kind=native
op_CMP_78b88784b1be7364(m,0x65f398,0x40u,0x0u,0xffu,0x1u);
case 0x65f39b:
// guest 0x65f39b size=2 ops=1 kind=branch
return branch(0x0,0x65f3b8,0x65f39d,op_JZ_e0d8aa90cf1c04fd(m,0x65f39b));
case 0x65f39d:
// guest 0x65f39d size=6 ops=1 kind=native
op_MOV_4b4fc91b977cffc9(m,0x65f39d,0xa17e2cu);
case 0x65f3a3:
// guest 0x65f3a3 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65f3a3,0x8cb500u,0x4u);
case 0x65f3a8:
// guest 0x65f3a8 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x65f3a8,0x4u);
case 0x65f3a9:
// guest 0x65f3a9 size=5 ops=3 kind=stop
return stop(0x65f3a9,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6681518,4]]],["CALL",null,[["ram",7212928,4]]]]
case 0x65f3ae:
// guest 0x65f3ae size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65f3ae,0x8u,0x0u,0xffu,0x1u);
case 0x65f3b1:
// guest 0x65f3b1 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x65f3b1,0x0u,0x4u);
case 0x65f3b2:
// guest 0x65f3b2 size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x65f3b2,0x0u,0xffu,0x1u);
case 0x65f3b4:
// guest 0x65f3b4 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x65f3b4,0x0u,0x4u);
case 0x65f3b5:
// guest 0x65f3b5 size=3 ops=4 kind=ret
return ret(m,0x65f3b5,3,4);
case 0x65f3b8:
// guest 0x65f3b8 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65f3b8,0x4u);
case 0x65f3b9:
// guest 0x65f3b9 size=5 ops=3 kind=stop
return stop(0x65f3b9,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6681534,4]]],["CALL",null,[["ram",7261264,4]]]]
case 0x65f3be:
// guest 0x65f3be size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65f3be,0x4u,0x0u,0xffu,0x1u);
case 0x65f3c1:
// guest 0x65f3c1 size=2 ops=9 kind=native
op_TEST_3fbfece0354c46d2(m,0x65f3c1,0x0u,0xffu,0x1u);
case 0x65f3c3:
// guest 0x65f3c3 size=2 ops=1 kind=branch
return branch(0x0,0x65f3ca,0x65f3c5,op_JZ_e0d8aa90cf1c04fd(m,0x65f3c3));
case 0x65f3c5:
// guest 0x65f3c5 size=3 ops=9 kind=native
op_ADD_e76138968083786c(m,0x65f3c5,0x10u,0x0u,0xffu,0x1u);
case 0x65f3c8:
// guest 0x65f3c8 size=2 ops=1 kind=branch
return branch(0x0,0x65f3cc,0x65f3ca,op_JMP_7ecfd8300118249e(m,0x65f3c8));
case 0x65f3ca:
// guest 0x65f3ca size=2 ops=9 kind=native
op_XOR_d9ea3496ba8ea4db(m,0x65f3ca,0x0u,0xffu,0x1u);
case 0x65f3cc:
// guest 0x65f3cc size=2 ops=1 kind=native
op_MOV_e1cb3f41e32d91f2(m,0x65f3cc);
case 0x65f3ce:
// guest 0x65f3ce size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x65f3ce,0x10u);
case 0x65f3d3:
// guest 0x65f3d3 size=2 ops=17 kind=branch
return branch(0x0,0x65f3d3,0x65f3d5,move_string<4>(m,0x65f3d3));
case 0x65f3d5:
// guest 0x65f3d5 size=7 ops=9 kind=native
op_ADD_94e7023b1925d6ff(m,0x65f3d5,0xa163b8u,0x1u,0x0u,0xffu);
case 0x65f3dc:
// guest 0x65f3dc size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x65f3dc,0x0u,0x4u);
case 0x65f3dd:
// guest 0x65f3dd size=5 ops=1 kind=native
op_MOV_46a8cf8eab3aa2eb(m,0x65f3dd,0xa163b8u);
case 0x65f3e2:
// guest 0x65f3e2 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x65f3e2,0x0u,0x4u);
case 0x65f3e3:
// guest 0x65f3e3 size=3 ops=4 kind=ret
return ret(m,0x65f3e3,3,4);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
}
#include "repe_cmpsb.hpp"
#include "string_step.hpp"
#include "service.hpp"
#include "text_calls.hpp"
namespace whole {
void op_ADDSS_0bb36ff441a48298(Client& m,u32 pc);
void op_ADD_492368f2233764f9(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_ADD_550b8d89abd783d6(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_ADD_6a2d52ef63e760ee(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_CMP_1862b5c6bcf903c7(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_FADDP_e889f5a7d738523f(Client& m,u32 pc);
void op_FLD_3321f6008ef1e91f(Client& m,u32 pc,Word p0);
void op_FLD_7b8db713d9b5c6f0(Client& m,u32 pc,Word p0);
void op_FLD_851fb6d8c9d54586(Client& m,u32 pc,Word p0);
void op_FLD_bce323ad0fc5e8fa(Client& m,u32 pc);
void op_FMULP_225e154e046606a2(Client& m,u32 pc);
void op_FMUL_8e126338e32cf5ba(Client& m,u32 pc);
void op_FSTP_226493a4fbf806de(Client& m,u32 pc,Word p0);
void op_FSTP_d79379de3bd4c701(Client& m,u32 pc,Word p0);
void op_FSUB_0e1155bc567e899a(Client& m,u32 pc,Word p0);
bool op_JNZ_5ccbdc67fb56dacb(Client& m,u32 pc);
bool op_JZ_e0d8aa90cf1c04fd(Client& m,u32 pc);
void op_LEA_2d8411013a7e72a3(Client& m,u32 pc,Word p0);
void op_LEA_527d6763605e57c2(Client& m,u32 pc,Word p0);
void op_LEA_aa2be59431154840(Client& m,u32 pc,Word p0);
void op_LEA_c20788113fe6c272(Client& m,u32 pc,Word p0);
void op_LEA_d7305c7721e4857f(Client& m,u32 pc,Word p0);
void op_MOVSS_0f1412e240dada59(Client& m,u32 pc,Word p0);
void op_MOVSS_38508bb51aaeeb34(Client& m,u32 pc);
void op_MOVSS_9e6c085131fec7ec(Client& m,u32 pc,Word p0);
void op_MOVSS_a23e2f41873b9020(Client& m,u32 pc,Word p0);
void op_MOVSS_b203ec040732e58a(Client& m,u32 pc,Word p0);
void op_MOVSS_c5087d7b45cb518a(Client& m,u32 pc,Word p0);
void op_MOVSS_cfd6487f209dcc4f(Client& m,u32 pc,Word p0);
void op_MOVSS_dd04227a319a8f5e(Client& m,u32 pc,Word p0);
void op_MOV_19ed77755f7e0324(Client& m,u32 pc);
void op_MOV_1ed520081b9bb20d(Client& m,u32 pc);
void op_MOV_31c4594fd39fd4ec(Client& m,u32 pc);
void op_MOV_330605df17b1ef73(Client& m,u32 pc,Word p0);
void op_MOV_3fe2a396a45b4941(Client& m,u32 pc,Word p0);
void op_MOV_718efa4a1b08d311(Client& m,u32 pc);
void op_MOV_84ccbbc2abb03c1d(Client& m,u32 pc);
void op_MOV_92c101bcda0d9013(Client& m,u32 pc);
void op_MOV_9b10c90d8efc1464(Client& m,u32 pc);
void op_MOV_b7bd14c75f7c388e(Client& m,u32 pc,Word p0);
void op_MOV_d54a056f93ba8540(Client& m,u32 pc,Word p0);
void op_MOV_e1111ba40a2b5f46(Client& m,u32 pc,Word p0);
void op_MOV_e1cb3f41e32d91f2(Client& m,u32 pc);
void op_MOV_e82af6a75c2b6220(Client& m,u32 pc,Word p0);
void op_MOV_f23f56247146a8fe(Client& m,u32 pc,Word p0);
void op_MOV_f2bc3a3e3916e669(Client& m,u32 pc,Word p0);
void op_MOV_f417114c8e63454e(Client& m,u32 pc,Word p0);
void op_MOV_f6c5af255c3b1b00(Client& m,u32 pc,Word p0);
void op_MULSS_27ae701fd1a1bca7(Client& m,u32 pc,Word p0);
void op_MULSS_2a2624348cbbaddd(Client& m,u32 pc,Word p0);
void op_MULSS_3e8afb3c5038c60a(Client& m,u32 pc,Word p0);
void op_MULSS_95292857875fe4a2(Client& m,u32 pc,Word p0);
void op_MULSS_c3f5485f98355274(Client& m,u32 pc,Word p0);
void op_MULSS_d316ab3db281e797(Client& m,u32 pc,Word p0);
void op_POP_506ef794d915a21b(Client& m,u32 pc,Word p0,Word p1);
void op_POP_8e4e1da3782a558c(Client& m,u32 pc,Word p0,Word p1);
void op_POP_9a4623f05a395531(Client& m,u32 pc,Word p0,Word p1);
void op_PUSH_24b1b73aeb72c5ef(Client& m,u32 pc,Word p0);
void op_PUSH_345beaee86fc67fc(Client& m,u32 pc,Word p0);
void op_PUSH_577c44190275928e(Client& m,u32 pc,Word p0);
void op_PUSH_8c8b9ac7ec8fb54c(Client& m,u32 pc,Word p0);
void op_PUSH_90fe3d9afa1051a6(Client& m,u32 pc,Word p0);
void op_PUSH_a7e08b55719694fe(Client& m,u32 pc,Word p0);
void op_PUSH_d0c2eb326264bb66(Client& m,u32 pc,Word p0,Word p1);
void op_SUBSS_1367dda748959df2(Client& m,u32 pc);
void op_SUB_63d014e01d912413(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_TEST_3fbfece0354c46d2(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_TEST_80a15fc152d2072c(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_TEST_c2261b5cf518534a(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_0614199b9892816d(Client& m,u32 pc,Word p0,Word p1,Word p2);
Transfer orphan_00661ad0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x661ad0:
// guest 0x661ad0 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x661ad0,0x4u);
case 0x661ad4:
// guest 0x661ad4 size=3 ops=9 kind=native
op_SUB_63d014e01d912413(m,0x661ad4,0x20u,0x0u,0xffu,0x1u);
case 0x661ad7:
// guest 0x661ad7 size=1 ops=3 kind=native
op_PUSH_24b1b73aeb72c5ef(m,0x661ad7,0x4u);
case 0x661ad8:
// guest 0x661ad8 size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x661ad8,0x4u);
case 0x661ad9:
// guest 0x661ad9 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x661ad9,0x4u);
case 0x661ada:
// guest 0x661ada size=2 ops=1 kind=native
op_MOV_9b10c90d8efc1464(m,0x661ada);
case 0x661adc:
// guest 0x661adc size=5 ops=3 kind=stop
return stop(0x661adc,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6691553,4]]],["CALL",null,[["ram",6678288,4]]]]
case 0x661ae1:
// guest 0x661ae1 size=2 ops=1 kind=native
op_MOV_92c101bcda0d9013(m,0x661ae1);
case 0x661ae3:
// guest 0x661ae3 size=2 ops=9 kind=native
op_TEST_3fbfece0354c46d2(m,0x661ae3,0x0u,0xffu,0x1u);
case 0x661ae5:
// guest 0x661ae5 size=2 ops=2 kind=branch
return branch(0x0,0x661aef,0x661ae7,op_JNZ_5ccbdc67fb56dacb(m,0x661ae5));
case 0x661ae7:
// guest 0x661ae7 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x661ae7,0x0u,0x4u);
case 0x661ae8:
// guest 0x661ae8 size=1 ops=4 kind=native
op_POP_8e4e1da3782a558c(m,0x661ae8,0x0u,0x4u);
case 0x661ae9:
// guest 0x661ae9 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x661ae9,0x20u,0x0u,0xffu,0x1u);
case 0x661aec:
// guest 0x661aec size=3 ops=4 kind=ret
return ret(m,0x661aec,3,4);
case 0x661aef:
// guest 0x661aef size=3 ops=3 kind=native
op_MOV_e1111ba40a2b5f46(m,0x661aef,0xfffffffcu);
case 0x661af2:
// guest 0x661af2 size=3 ops=3 kind=native
op_MOV_f2bc3a3e3916e669(m,0x661af2,0x4u);
case 0x661af5:
// guest 0x661af5 size=3 ops=2 kind=native
op_LEA_aa2be59431154840(m,0x661af5,0xfffffffcu);
case 0x661af8:
// guest 0x661af8 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x661af8,0x4u);
case 0x661af9:
// guest 0x661af9 size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x661af9,0xcu);
case 0x661afd:
// guest 0x661afd size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x661afd,0x4u);
case 0x661afe:
// guest 0x661afe size=2 ops=4 kind=stop
return stop(0x661afe,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",8,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6691584,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x661b00:
// guest 0x661b00 size=2 ops=1 kind=native
op_MOV_e1cb3f41e32d91f2(m,0x661b00);
case 0x661b02:
// guest 0x661b02 size=2 ops=2 kind=native
op_MOV_84ccbbc2abb03c1d(m,0x661b02);
case 0x661b04:
// guest 0x661b04 size=3 ops=3 kind=native
op_MOV_330605df17b1ef73(m,0x661b04,0x4u);
case 0x661b07:
// guest 0x661b07 size=4 ops=2 kind=native
op_LEA_2d8411013a7e72a3(m,0x661b07,0x1cu);
case 0x661b0b:
// guest 0x661b0b size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x661b0b,0x4u);
case 0x661b0c:
// guest 0x661b0c size=2 ops=1 kind=native
op_MOV_1ed520081b9bb20d(m,0x661b0c);
case 0x661b0e:
// guest 0x661b0e size=2 ops=4 kind=stop
return stop(0x661b0e,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",8,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6691600,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x661b10:
// guest 0x661b10 size=5 ops=6 kind=native
op_MOVSS_dd04227a319a8f5e(m,0x661b10,0xcu);
case 0x661b15:
// guest 0x661b15 size=5 ops=3 kind=native
op_MULSS_95292857875fe4a2(m,0x661b15,0xcu);
case 0x661b1a:
// guest 0x661b1a size=5 ops=6 kind=native
op_MOVSS_c5087d7b45cb518a(m,0x661b1a,0x8u);
case 0x661b1f:
// guest 0x661b1f size=5 ops=3 kind=native
op_MULSS_c3f5485f98355274(m,0x661b1f,0x8u);
case 0x661b24:
// guest 0x661b24 size=4 ops=1 kind=native
op_ADDSS_0bb36ff441a48298(m,0x661b24);
case 0x661b28:
// guest 0x661b28 size=5 ops=6 kind=native
op_MOVSS_c5087d7b45cb518a(m,0x661b28,0x4u);
case 0x661b2d:
// guest 0x661b2d size=5 ops=3 kind=native
op_MULSS_c3f5485f98355274(m,0x661b2d,0x4u);
case 0x661b32:
// guest 0x661b32 size=4 ops=1 kind=native
op_ADDSS_0bb36ff441a48298(m,0x661b32);
case 0x661b36:
// guest 0x661b36 size=4 ops=5 kind=native
op_MOVSS_38508bb51aaeeb34(m,0x661b36);
case 0x661b3a:
// guest 0x661b3a size=4 ops=2 kind=native
op_MULSS_2a2624348cbbaddd(m,0x661b3a,0x0u);
case 0x661b3e:
// guest 0x661b3e size=3 ops=16 kind=native
op_ADD_492368f2233764f9(m,0x661b3e,0xffffffffu,0x0u,0xffu,0x1u);
case 0x661b41:
// guest 0x661b41 size=4 ops=1 kind=native
op_ADDSS_0bb36ff441a48298(m,0x661b41);
case 0x661b45:
// guest 0x661b45 size=6 ops=3 kind=native
op_MOVSS_a23e2f41873b9020(m,0x661b45,0x30u);
case 0x661b4b:
// guest 0x661b4b size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x661b4b,0x0u,0x4u);
case 0x661b4c:
// guest 0x661b4c size=2 ops=2 kind=branch
return branch(0x0,0x661b5a,0x661b4e,op_JNZ_5ccbdc67fb56dacb(m,0x661b4c));
case 0x661b4e:
// guest 0x661b4e size=3 ops=3 kind=native
op_MOV_3fe2a396a45b4941(m,0x661b4e,0x4u);
case 0x661b51:
// guest 0x661b51 size=3 ops=3 kind=native
op_MOV_e82af6a75c2b6220(m,0x661b51,0x18u);
case 0x661b54:
// guest 0x661b54 size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x661b54,0x4u);
case 0x661b55:
// guest 0x661b55 size=2 ops=4 kind=stop
return stop(0x661b55,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",4,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6691671,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x661b57:
// guest 0x661b57 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x661b57,0x4u,0x0u,0xffu,0x1u);
case 0x661b5a:
// guest 0x661b5a size=4 ops=13 kind=native
op_FLD_851fb6d8c9d54586(m,0x661b5a,0x2cu);
case 0x661b5e:
// guest 0x661b5e size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x661b5e,0x4u);
case 0x661b5f:
// guest 0x661b5f size=3 ops=10 kind=native
op_FSTP_226493a4fbf806de(m,0x661b5f,0x0u);
case 0x661b62:
// guest 0x661b62 size=5 ops=3 kind=stop
return stop(0x661b62,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6691687,4]]],["CALL",null,[["ram",6646832,4]]]]
case 0x661b67:
// guest 0x661b67 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x661b67,0x4u,0x0u,0xffu,0x1u);
case 0x661b6a:
// guest 0x661b6a size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x661b6a,0x0u,0x4u);
case 0x661b6b:
// guest 0x661b6b size=1 ops=4 kind=native
op_POP_8e4e1da3782a558c(m,0x661b6b,0x0u,0x4u);
case 0x661b6c:
// guest 0x661b6c size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x661b6c,0x20u,0x0u,0xffu,0x1u);
case 0x661b6f:
// guest 0x661b6f size=3 ops=4 kind=ret
return ret(m,0x661b6f,3,4);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_006629a0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x6629a0:
// guest 0x6629a0 size=3 ops=9 kind=native
op_SUB_63d014e01d912413(m,0x6629a0,0x10u,0x0u,0xffu,0x1u);
case 0x6629a3:
// guest 0x6629a3 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x6629a3,0x4u);
case 0x6629a4:
// guest 0x6629a4 size=4 ops=3 kind=native
op_MOV_b7bd14c75f7c388e(m,0x6629a4,0x18u);
case 0x6629a8:
// guest 0x6629a8 size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x6629a8,0x4u);
case 0x6629a9:
// guest 0x6629a9 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x6629a9,0x4u);
case 0x6629aa:
// guest 0x6629aa size=2 ops=1 kind=native
op_MOV_31c4594fd39fd4ec(m,0x6629aa);
case 0x6629ac:
// guest 0x6629ac size=5 ops=3 kind=stop
return stop(0x6629ac,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6695345,4]]],["CALL",null,[["ram",7208480,4]]]]
case 0x6629b1:
// guest 0x6629b1 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x6629b1,0x4u,0x0u,0xffu,0x1u);
case 0x6629b4:
// guest 0x6629b4 size=3 ops=10 kind=native
op_CMP_1862b5c6bcf903c7(m,0x6629b4,0x1u,0x0u,0xffu);
case 0x6629b7:
// guest 0x6629b7 size=2 ops=2 kind=branch
return branch(0x0,0x6629d3,0x6629b9,op_JNZ_5ccbdc67fb56dacb(m,0x6629b7));
case 0x6629b9:
// guest 0x6629b9 size=3 ops=3 kind=native
op_MOV_f6c5af255c3b1b00(m,0x6629b9,0xcu);
case 0x6629bc:
// guest 0x6629bc size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x6629bc,0x8cb44cu,0x4u);
case 0x6629c1:
// guest 0x6629c1 size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x6629c1,0xcu);
case 0x6629c5:
// guest 0x6629c5 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x6629c5,0x4u);
case 0x6629c6:
// guest 0x6629c6 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x6629c6,0x4u);
case 0x6629c7:
// guest 0x6629c7 size=5 ops=3 kind=stop
return stop(0x6629c7,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6695372,4]]],["CALL",null,[["ram",6649856,4]]]]
case 0x6629cc:
// guest 0x6629cc size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x6629cc,0xcu,0x0u,0xffu,0x1u);
case 0x6629cf:
// guest 0x6629cf size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x6629cf,0x0u,0xffu,0x1u);
case 0x6629d1:
// guest 0x6629d1 size=2 ops=1 kind=branch
return branch(0x0,0x6629f4,0x6629d3,op_JZ_e0d8aa90cf1c04fd(m,0x6629d1));
case 0x6629d3:
// guest 0x6629d3 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x6629d3,0x8cb44cu,0x4u);
case 0x6629d8:
// guest 0x6629d8 size=4 ops=2 kind=native
op_LEA_d7305c7721e4857f(m,0x6629d8,0xcu);
case 0x6629dc:
// guest 0x6629dc size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x6629dc,0x4u);
case 0x6629dd:
// guest 0x6629dd size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x6629dd,0x4u);
case 0x6629de:
// guest 0x6629de size=5 ops=3 kind=stop
return stop(0x6629de,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6695395,4]]],["CALL",null,[["ram",6649856,4]]]]
case 0x6629e3:
// guest 0x6629e3 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x6629e3,0xcu,0x0u,0xffu,0x1u);
case 0x6629e6:
// guest 0x6629e6 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x6629e6,0x0u,0xffu,0x1u);
case 0x6629e8:
// guest 0x6629e8 size=2 ops=1 kind=branch
return branch(0x0,0x6629f4,0x6629ea,op_JZ_e0d8aa90cf1c04fd(m,0x6629e8));
case 0x6629ea:
// guest 0x6629ea size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x6629ea,0x0u,0x4u);
case 0x6629eb:
// guest 0x6629eb size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x6629eb,0x0u,0xffu,0x1u);
case 0x6629ed:
// guest 0x6629ed size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x6629ed,0x0u,0x4u);
case 0x6629ee:
// guest 0x6629ee size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x6629ee,0x10u,0x0u,0xffu,0x1u);
case 0x6629f1:
// guest 0x6629f1 size=3 ops=4 kind=ret
return ret(m,0x6629f1,3,4);
case 0x6629f4:
// guest 0x6629f4 size=2 ops=2 kind=native
op_MOV_19ed77755f7e0324(m,0x6629f4);
case 0x6629f6:
// guest 0x6629f6 size=3 ops=3 kind=native
op_MOV_330605df17b1ef73(m,0x6629f6,0x4u);
case 0x6629f9:
// guest 0x6629f9 size=4 ops=2 kind=native
op_LEA_2d8411013a7e72a3(m,0x6629f9,0x10u);
case 0x6629fd:
// guest 0x6629fd size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x6629fd,0x4u);
case 0x6629fe:
// guest 0x6629fe size=2 ops=1 kind=native
op_MOV_718efa4a1b08d311(m,0x6629fe);
case 0x662a00:
// guest 0x662a00 size=2 ops=4 kind=stop
return stop(0x662a00,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",8,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6695426,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x662a02:
// guest 0x662a02 size=2 ops=12 kind=native
op_FLD_3321f6008ef1e91f(m,0x662a02,0x0u);
case 0x662a04:
// guest 0x662a04 size=4 ops=5 kind=native
op_FSUB_0e1155bc567e899a(m,0x662a04,0x8u);
case 0x662a08:
// guest 0x662a08 size=3 ops=9 kind=native
op_SUB_63d014e01d912413(m,0x662a08,0x8u,0x0u,0xffu,0x1u);
case 0x662a0b:
// guest 0x662a0b size=3 ops=13 kind=native
op_FLD_7b8db713d9b5c6f0(m,0x662a0b,0x4u);
case 0x662a0e:
// guest 0x662a0e size=4 ops=5 kind=native
op_FSUB_0e1155bc567e899a(m,0x662a0e,0x14u);
case 0x662a12:
// guest 0x662a12 size=2 ops=9 kind=native
op_FLD_bce323ad0fc5e8fa(m,0x662a12);
case 0x662a14:
// guest 0x662a14 size=2 ops=9 kind=native
op_FMULP_225e154e046606a2(m,0x662a14);
case 0x662a16:
// guest 0x662a16 size=2 ops=2 kind=native
op_FMUL_8e126338e32cf5ba(m,0x662a16);
case 0x662a18:
// guest 0x662a18 size=2 ops=9 kind=native
op_FADDP_e889f5a7d738523f(m,0x662a18);
case 0x662a1a:
// guest 0x662a1a size=3 ops=10 kind=native
op_FSTP_d79379de3bd4c701(m,0x662a1a,0x0u);
case 0x662a1d:
// guest 0x662a1d size=5 ops=3 kind=stop
return stop(0x662a1d,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6695458,4]]],["CALL",null,[["ram",7336032,4]]]]
case 0x662a22:
// guest 0x662a22 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x662a22,0x8u,0x0u,0xffu,0x1u);
case 0x662a25:
// guest 0x662a25 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x662a25,0x0u,0x4u);
case 0x662a26:
// guest 0x662a26 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x662a26,0x0u,0x4u);
case 0x662a27:
// guest 0x662a27 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x662a27,0x10u,0x0u,0xffu,0x1u);
case 0x662a2a:
// guest 0x662a2a size=3 ops=4 kind=ret
return ret(m,0x662a2a,3,4);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_00664c40([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x664c40:
// guest 0x664c40 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x664c40,0x4u);
case 0x664c44:
// guest 0x664c44 size=3 ops=9 kind=native
op_SUB_63d014e01d912413(m,0x664c44,0x18u,0x0u,0xffu,0x1u);
case 0x664c47:
// guest 0x664c47 size=1 ops=3 kind=native
op_PUSH_24b1b73aeb72c5ef(m,0x664c47,0x4u);
case 0x664c48:
// guest 0x664c48 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x664c48,0x4u);
case 0x664c49:
// guest 0x664c49 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x664c49,0x4u);
case 0x664c4a:
// guest 0x664c4a size=2 ops=1 kind=native
op_MOV_9b10c90d8efc1464(m,0x664c4a);
case 0x664c4c:
// guest 0x664c4c size=5 ops=3 kind=stop
return stop(0x664c4c,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6704209,4]]],["CALL",null,[["ram",6700896,4]]]]
case 0x664c51:
// guest 0x664c51 size=2 ops=1 kind=native
op_MOV_e1cb3f41e32d91f2(m,0x664c51);
case 0x664c53:
// guest 0x664c53 size=2 ops=9 kind=native
op_TEST_80a15fc152d2072c(m,0x664c53,0x0u,0xffu,0x1u);
case 0x664c55:
// guest 0x664c55 size=2 ops=2 kind=branch
return branch(0x0,0x664c5f,0x664c57,op_JNZ_5ccbdc67fb56dacb(m,0x664c55));
case 0x664c57:
// guest 0x664c57 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x664c57,0x0u,0x4u);
case 0x664c58:
// guest 0x664c58 size=1 ops=4 kind=native
op_POP_8e4e1da3782a558c(m,0x664c58,0x0u,0x4u);
case 0x664c59:
// guest 0x664c59 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x664c59,0x18u,0x0u,0xffu,0x1u);
case 0x664c5c:
// guest 0x664c5c size=3 ops=4 kind=ret
return ret(m,0x664c5c,3,4);
case 0x664c5f:
// guest 0x664c5f size=3 ops=3 kind=native
op_MOV_f23f56247146a8fe(m,0x664c5f,0xfffffffcu);
case 0x664c62:
// guest 0x664c62 size=3 ops=3 kind=native
op_MOV_f2bc3a3e3916e669(m,0x664c62,0x4u);
case 0x664c65:
// guest 0x664c65 size=3 ops=2 kind=native
op_LEA_c20788113fe6c272(m,0x664c65,0xfffffffcu);
case 0x664c68:
// guest 0x664c68 size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x664c68,0x4u);
case 0x664c69:
// guest 0x664c69 size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x664c69,0xcu);
case 0x664c6d:
// guest 0x664c6d size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x664c6d,0x4u);
case 0x664c6e:
// guest 0x664c6e size=2 ops=4 kind=stop
return stop(0x664c6e,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",8,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6704240,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x664c70:
// guest 0x664c70 size=2 ops=1 kind=native
op_MOV_92c101bcda0d9013(m,0x664c70);
case 0x664c72:
// guest 0x664c72 size=2 ops=2 kind=native
op_MOV_84ccbbc2abb03c1d(m,0x664c72);
case 0x664c74:
// guest 0x664c74 size=3 ops=3 kind=native
op_MOV_330605df17b1ef73(m,0x664c74,0x4u);
case 0x664c77:
// guest 0x664c77 size=4 ops=2 kind=native
op_LEA_2d8411013a7e72a3(m,0x664c77,0x18u);
case 0x664c7b:
// guest 0x664c7b size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x664c7b,0x4u);
case 0x664c7c:
// guest 0x664c7c size=2 ops=1 kind=native
op_MOV_1ed520081b9bb20d(m,0x664c7c);
case 0x664c7e:
// guest 0x664c7e size=2 ops=4 kind=stop
return stop(0x664c7e,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",8,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6704256,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x664c80:
// guest 0x664c80 size=5 ops=6 kind=native
op_MOVSS_0f1412e240dada59(m,0x664c80,0x8u);
case 0x664c85:
// guest 0x664c85 size=5 ops=6 kind=native
op_MOVSS_9e6c085131fec7ec(m,0x664c85,0x4u);
case 0x664c8a:
// guest 0x664c8a size=5 ops=3 kind=native
op_MULSS_c3f5485f98355274(m,0x664c8a,0x4u);
case 0x664c8f:
// guest 0x664c8f size=5 ops=3 kind=native
op_MULSS_95292857875fe4a2(m,0x664c8f,0x8u);
case 0x664c94:
// guest 0x664c94 size=4 ops=1 kind=native
op_ADDSS_0bb36ff441a48298(m,0x664c94);
case 0x664c98:
// guest 0x664c98 size=4 ops=5 kind=native
op_MOVSS_38508bb51aaeeb34(m,0x664c98);
case 0x664c9c:
// guest 0x664c9c size=4 ops=2 kind=native
op_MULSS_d316ab3db281e797(m,0x664c9c,0x0u);
case 0x664ca0:
// guest 0x664ca0 size=3 ops=16 kind=native
op_ADD_6a2d52ef63e760ee(m,0x664ca0,0xffffffffu,0x0u,0xffu,0x1u);
case 0x664ca3:
// guest 0x664ca3 size=4 ops=1 kind=native
op_ADDSS_0bb36ff441a48298(m,0x664ca3);
case 0x664ca7:
// guest 0x664ca7 size=6 ops=3 kind=native
op_MOVSS_a23e2f41873b9020(m,0x664ca7,0x28u);
case 0x664cad:
// guest 0x664cad size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x664cad,0x0u,0x4u);
case 0x664cae:
// guest 0x664cae size=2 ops=2 kind=branch
return branch(0x0,0x664cbc,0x664cb0,op_JNZ_5ccbdc67fb56dacb(m,0x664cae));
case 0x664cb0:
// guest 0x664cb0 size=3 ops=3 kind=native
op_MOV_d54a056f93ba8540(m,0x664cb0,0x4u);
case 0x664cb3:
// guest 0x664cb3 size=3 ops=3 kind=native
op_MOV_e82af6a75c2b6220(m,0x664cb3,0x18u);
case 0x664cb6:
// guest 0x664cb6 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x664cb6,0x4u);
case 0x664cb7:
// guest 0x664cb7 size=2 ops=4 kind=stop
return stop(0x664cb7,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",4,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6704313,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x664cb9:
// guest 0x664cb9 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x664cb9,0x4u,0x0u,0xffu,0x1u);
case 0x664cbc:
// guest 0x664cbc size=4 ops=13 kind=native
op_FLD_851fb6d8c9d54586(m,0x664cbc,0x24u);
case 0x664cc0:
// guest 0x664cc0 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x664cc0,0x4u);
case 0x664cc1:
// guest 0x664cc1 size=3 ops=10 kind=native
op_FSTP_226493a4fbf806de(m,0x664cc1,0x0u);
case 0x664cc4:
// guest 0x664cc4 size=5 ops=3 kind=stop
return stop(0x664cc4,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6704329,4]]],["CALL",null,[["ram",6646832,4]]]]
case 0x664cc9:
// guest 0x664cc9 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x664cc9,0x4u,0x0u,0xffu,0x1u);
case 0x664ccc:
// guest 0x664ccc size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x664ccc,0x0u,0x4u);
case 0x664ccd:
// guest 0x664ccd size=1 ops=4 kind=native
op_POP_8e4e1da3782a558c(m,0x664ccd,0x0u,0x4u);
case 0x664cce:
// guest 0x664cce size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x664cce,0x18u,0x0u,0xffu,0x1u);
case 0x664cd1:
// guest 0x664cd1 size=3 ops=4 kind=ret
return ret(m,0x664cd1,3,4);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_00664ce0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x664ce0:
// guest 0x664ce0 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x664ce0,0x4u);
case 0x664ce4:
// guest 0x664ce4 size=3 ops=9 kind=native
op_SUB_63d014e01d912413(m,0x664ce4,0x10u,0x0u,0xffu,0x1u);
case 0x664ce7:
// guest 0x664ce7 size=1 ops=3 kind=native
op_PUSH_24b1b73aeb72c5ef(m,0x664ce7,0x4u);
case 0x664ce8:
// guest 0x664ce8 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x664ce8,0x4u);
case 0x664ce9:
// guest 0x664ce9 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x664ce9,0x4u);
case 0x664cea:
// guest 0x664cea size=2 ops=1 kind=native
op_MOV_9b10c90d8efc1464(m,0x664cea);
case 0x664cec:
// guest 0x664cec size=5 ops=3 kind=stop
return stop(0x664cec,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6704369,4]]],["CALL",null,[["ram",6701152,4]]]]
case 0x664cf1:
// guest 0x664cf1 size=2 ops=1 kind=native
op_MOV_e1cb3f41e32d91f2(m,0x664cf1);
case 0x664cf3:
// guest 0x664cf3 size=2 ops=9 kind=native
op_TEST_80a15fc152d2072c(m,0x664cf3,0x0u,0xffu,0x1u);
case 0x664cf5:
// guest 0x664cf5 size=2 ops=2 kind=branch
return branch(0x0,0x664cff,0x664cf7,op_JNZ_5ccbdc67fb56dacb(m,0x664cf5));
case 0x664cf7:
// guest 0x664cf7 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x664cf7,0x0u,0x4u);
case 0x664cf8:
// guest 0x664cf8 size=1 ops=4 kind=native
op_POP_8e4e1da3782a558c(m,0x664cf8,0x0u,0x4u);
case 0x664cf9:
// guest 0x664cf9 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x664cf9,0x10u,0x0u,0xffu,0x1u);
case 0x664cfc:
// guest 0x664cfc size=3 ops=4 kind=ret
return ret(m,0x664cfc,3,4);
case 0x664cff:
// guest 0x664cff size=3 ops=3 kind=native
op_MOV_f23f56247146a8fe(m,0x664cff,0xfffffffcu);
case 0x664d02:
// guest 0x664d02 size=3 ops=3 kind=native
op_MOV_f2bc3a3e3916e669(m,0x664d02,0x4u);
case 0x664d05:
// guest 0x664d05 size=3 ops=2 kind=native
op_LEA_c20788113fe6c272(m,0x664d05,0xfffffffcu);
case 0x664d08:
// guest 0x664d08 size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x664d08,0x4u);
case 0x664d09:
// guest 0x664d09 size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x664d09,0xcu);
case 0x664d0d:
// guest 0x664d0d size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x664d0d,0x4u);
case 0x664d0e:
// guest 0x664d0e size=2 ops=4 kind=stop
return stop(0x664d0e,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",8,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6704400,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x664d10:
// guest 0x664d10 size=2 ops=1 kind=native
op_MOV_92c101bcda0d9013(m,0x664d10);
case 0x664d12:
// guest 0x664d12 size=2 ops=2 kind=native
op_MOV_84ccbbc2abb03c1d(m,0x664d12);
case 0x664d14:
// guest 0x664d14 size=3 ops=3 kind=native
op_MOV_330605df17b1ef73(m,0x664d14,0x4u);
case 0x664d17:
// guest 0x664d17 size=4 ops=2 kind=native
op_LEA_2d8411013a7e72a3(m,0x664d17,0x14u);
case 0x664d1b:
// guest 0x664d1b size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x664d1b,0x4u);
case 0x664d1c:
// guest 0x664d1c size=2 ops=1 kind=native
op_MOV_1ed520081b9bb20d(m,0x664d1c);
case 0x664d1e:
// guest 0x664d1e size=2 ops=4 kind=stop
return stop(0x664d1e,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",8,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6704416,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x664d20:
// guest 0x664d20 size=5 ops=6 kind=native
op_MOVSS_0f1412e240dada59(m,0x664d20,0x4u);
case 0x664d25:
// guest 0x664d25 size=4 ops=5 kind=native
op_MOVSS_38508bb51aaeeb34(m,0x664d25);
case 0x664d29:
// guest 0x664d29 size=4 ops=2 kind=native
op_MULSS_d316ab3db281e797(m,0x664d29,0x0u);
case 0x664d2d:
// guest 0x664d2d size=5 ops=3 kind=native
op_MULSS_95292857875fe4a2(m,0x664d2d,0x4u);
case 0x664d32:
// guest 0x664d32 size=3 ops=16 kind=native
op_ADD_6a2d52ef63e760ee(m,0x664d32,0xffffffffu,0x0u,0xffu,0x1u);
case 0x664d35:
// guest 0x664d35 size=4 ops=1 kind=native
op_ADDSS_0bb36ff441a48298(m,0x664d35);
case 0x664d39:
// guest 0x664d39 size=6 ops=3 kind=native
op_MOVSS_a23e2f41873b9020(m,0x664d39,0x20u);
case 0x664d3f:
// guest 0x664d3f size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x664d3f,0x0u,0x4u);
case 0x664d40:
// guest 0x664d40 size=2 ops=2 kind=branch
return branch(0x0,0x664d4e,0x664d42,op_JNZ_5ccbdc67fb56dacb(m,0x664d40));
case 0x664d42:
// guest 0x664d42 size=3 ops=3 kind=native
op_MOV_d54a056f93ba8540(m,0x664d42,0x4u);
case 0x664d45:
// guest 0x664d45 size=3 ops=3 kind=native
op_MOV_e82af6a75c2b6220(m,0x664d45,0x18u);
case 0x664d48:
// guest 0x664d48 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x664d48,0x4u);
case 0x664d49:
// guest 0x664d49 size=2 ops=4 kind=stop
return stop(0x664d49,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",4,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6704459,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x664d4b:
// guest 0x664d4b size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x664d4b,0x4u,0x0u,0xffu,0x1u);
case 0x664d4e:
// guest 0x664d4e size=4 ops=13 kind=native
op_FLD_851fb6d8c9d54586(m,0x664d4e,0x1cu);
case 0x664d52:
// guest 0x664d52 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x664d52,0x4u);
case 0x664d53:
// guest 0x664d53 size=3 ops=10 kind=native
op_FSTP_226493a4fbf806de(m,0x664d53,0x0u);
case 0x664d56:
// guest 0x664d56 size=5 ops=3 kind=stop
return stop(0x664d56,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6704475,4]]],["CALL",null,[["ram",6646832,4]]]]
case 0x664d5b:
// guest 0x664d5b size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x664d5b,0x4u,0x0u,0xffu,0x1u);
case 0x664d5e:
// guest 0x664d5e size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x664d5e,0x0u,0x4u);
case 0x664d5f:
// guest 0x664d5f size=1 ops=4 kind=native
op_POP_8e4e1da3782a558c(m,0x664d5f,0x0u,0x4u);
case 0x664d60:
// guest 0x664d60 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x664d60,0x10u,0x0u,0xffu,0x1u);
case 0x664d63:
// guest 0x664d63 size=3 ops=4 kind=ret
return ret(m,0x664d63,3,4);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_00665030([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x665030:
// guest 0x665030 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x665030,0x4u);
case 0x665034:
// guest 0x665034 size=3 ops=9 kind=native
op_SUB_63d014e01d912413(m,0x665034,0x10u,0x0u,0xffu,0x1u);
case 0x665037:
// guest 0x665037 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x665037,0x4u);
case 0x665038:
// guest 0x665038 size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x665038,0x4u);
case 0x665039:
// guest 0x665039 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x665039,0x4u);
case 0x66503a:
// guest 0x66503a size=2 ops=1 kind=native
op_MOV_31c4594fd39fd4ec(m,0x66503a);
case 0x66503c:
// guest 0x66503c size=5 ops=3 kind=stop
return stop(0x66503c,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6705217,4]]],["CALL",null,[["ram",6701152,4]]]]
case 0x665041:
// guest 0x665041 size=2 ops=1 kind=native
op_MOV_e1cb3f41e32d91f2(m,0x665041);
case 0x665043:
// guest 0x665043 size=2 ops=9 kind=native
op_TEST_80a15fc152d2072c(m,0x665043,0x0u,0xffu,0x1u);
case 0x665045:
// guest 0x665045 size=2 ops=2 kind=branch
return branch(0x0,0x66504f,0x665047,op_JNZ_5ccbdc67fb56dacb(m,0x665045));
case 0x665047:
// guest 0x665047 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x665047,0x0u,0x4u);
case 0x665048:
// guest 0x665048 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x665048,0x0u,0x4u);
case 0x665049:
// guest 0x665049 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x665049,0x10u,0x0u,0xffu,0x1u);
case 0x66504c:
// guest 0x66504c size=3 ops=4 kind=ret
return ret(m,0x66504c,3,4);
case 0x66504f:
// guest 0x66504f size=3 ops=3 kind=native
op_MOV_f23f56247146a8fe(m,0x66504f,0xfffffffcu);
case 0x665052:
// guest 0x665052 size=3 ops=3 kind=native
op_MOV_f2bc3a3e3916e669(m,0x665052,0x4u);
case 0x665055:
// guest 0x665055 size=3 ops=2 kind=native
op_LEA_c20788113fe6c272(m,0x665055,0xfffffffcu);
case 0x665058:
// guest 0x665058 size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x665058,0x10u);
case 0x66505c:
// guest 0x66505c size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x66505c,0x4u);
case 0x66505d:
// guest 0x66505d size=2 ops=4 kind=stop
return stop(0x66505d,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",8,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6705247,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x66505f:
// guest 0x66505f size=2 ops=2 kind=native
op_MOV_19ed77755f7e0324(m,0x66505f);
case 0x665061:
// guest 0x665061 size=3 ops=3 kind=native
op_MOV_330605df17b1ef73(m,0x665061,0x4u);
case 0x665064:
// guest 0x665064 size=4 ops=2 kind=native
op_LEA_2d8411013a7e72a3(m,0x665064,0x8u);
case 0x665068:
// guest 0x665068 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x665068,0x4u);
case 0x665069:
// guest 0x665069 size=2 ops=1 kind=native
op_MOV_718efa4a1b08d311(m,0x665069);
case 0x66506b:
// guest 0x66506b size=2 ops=4 kind=stop
return stop(0x66506b,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",8,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6705261,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x66506d:
// guest 0x66506d size=6 ops=6 kind=native
op_MOVSS_b203ec040732e58a(m,0x66506d,0x14u);
case 0x665073:
// guest 0x665073 size=6 ops=6 kind=native
op_MOVSS_cfd6487f209dcc4f(m,0x665073,0xcu);
case 0x665079:
// guest 0x665079 size=6 ops=3 kind=native
op_MULSS_3e8afb3c5038c60a(m,0x665079,0x8u);
case 0x66507f:
// guest 0x66507f size=6 ops=3 kind=native
op_MULSS_27ae701fd1a1bca7(m,0x66507f,0x10u);
case 0x665085:
// guest 0x665085 size=3 ops=16 kind=native
op_ADD_6a2d52ef63e760ee(m,0x665085,0xffffffffu,0x0u,0xffu,0x1u);
case 0x665088:
// guest 0x665088 size=4 ops=1 kind=native
op_SUBSS_1367dda748959df2(m,0x665088);
case 0x66508c:
// guest 0x66508c size=6 ops=3 kind=native
op_MOVSS_a23e2f41873b9020(m,0x66508c,0x1cu);
case 0x665092:
// guest 0x665092 size=2 ops=2 kind=branch
return branch(0x0,0x6650a0,0x665094,op_JNZ_5ccbdc67fb56dacb(m,0x665092));
case 0x665094:
// guest 0x665094 size=3 ops=3 kind=native
op_MOV_d54a056f93ba8540(m,0x665094,0x4u);
case 0x665097:
// guest 0x665097 size=3 ops=3 kind=native
op_MOV_e82af6a75c2b6220(m,0x665097,0x18u);
case 0x66509a:
// guest 0x66509a size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x66509a,0x4u);
case 0x66509b:
// guest 0x66509b size=2 ops=4 kind=stop
return stop(0x66509b,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",4,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6705309,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x66509d:
// guest 0x66509d size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x66509d,0x4u,0x0u,0xffu,0x1u);
case 0x6650a0:
// guest 0x6650a0 size=4 ops=13 kind=native
op_FLD_851fb6d8c9d54586(m,0x6650a0,0x1cu);
case 0x6650a4:
// guest 0x6650a4 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x6650a4,0x4u);
case 0x6650a5:
// guest 0x6650a5 size=3 ops=10 kind=native
op_FSTP_226493a4fbf806de(m,0x6650a5,0x0u);
case 0x6650a8:
// guest 0x6650a8 size=5 ops=3 kind=stop
return stop(0x6650a8,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6705325,4]]],["CALL",null,[["ram",6646832,4]]]]
case 0x6650ad:
// guest 0x6650ad size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x6650ad,0x4u,0x0u,0xffu,0x1u);
case 0x6650b0:
// guest 0x6650b0 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x6650b0,0x0u,0x4u);
case 0x6650b1:
// guest 0x6650b1 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x6650b1,0x0u,0x4u);
case 0x6650b2:
// guest 0x6650b2 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x6650b2,0x10u,0x0u,0xffu,0x1u);
case 0x6650b5:
// guest 0x6650b5 size=3 ops=4 kind=ret
return ret(m,0x6650b5,3,4);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_006650c0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x6650c0:
// guest 0x6650c0 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x6650c0,0x4u);
case 0x6650c4:
// guest 0x6650c4 size=3 ops=9 kind=native
op_SUB_63d014e01d912413(m,0x6650c4,0x18u,0x0u,0xffu,0x1u);
case 0x6650c7:
// guest 0x6650c7 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x6650c7,0x4u);
case 0x6650c8:
// guest 0x6650c8 size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x6650c8,0x4u);
case 0x6650c9:
// guest 0x6650c9 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x6650c9,0x4u);
case 0x6650ca:
// guest 0x6650ca size=2 ops=1 kind=native
op_MOV_31c4594fd39fd4ec(m,0x6650ca);
case 0x6650cc:
// guest 0x6650cc size=5 ops=3 kind=stop
return stop(0x6650cc,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6705361,4]]],["CALL",null,[["ram",6700896,4]]]]
case 0x6650d1:
// guest 0x6650d1 size=2 ops=1 kind=native
op_MOV_e1cb3f41e32d91f2(m,0x6650d1);
case 0x6650d3:
// guest 0x6650d3 size=2 ops=9 kind=native
op_TEST_80a15fc152d2072c(m,0x6650d3,0x0u,0xffu,0x1u);
case 0x6650d5:
// guest 0x6650d5 size=2 ops=2 kind=branch
return branch(0x0,0x6650df,0x6650d7,op_JNZ_5ccbdc67fb56dacb(m,0x6650d5));
case 0x6650d7:
// guest 0x6650d7 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x6650d7,0x0u,0x4u);
case 0x6650d8:
// guest 0x6650d8 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x6650d8,0x0u,0x4u);
case 0x6650d9:
// guest 0x6650d9 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x6650d9,0x18u,0x0u,0xffu,0x1u);
case 0x6650dc:
// guest 0x6650dc size=3 ops=4 kind=ret
return ret(m,0x6650dc,3,4);
case 0x6650df:
// guest 0x6650df size=3 ops=3 kind=native
op_MOV_f23f56247146a8fe(m,0x6650df,0xfffffffcu);
case 0x6650e2:
// guest 0x6650e2 size=3 ops=3 kind=native
op_MOV_f2bc3a3e3916e669(m,0x6650e2,0x4u);
case 0x6650e5:
// guest 0x6650e5 size=3 ops=2 kind=native
op_LEA_c20788113fe6c272(m,0x6650e5,0xfffffffcu);
case 0x6650e8:
// guest 0x6650e8 size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x6650e8,0x14u);
case 0x6650ec:
// guest 0x6650ec size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x6650ec,0x4u);
case 0x6650ed:
// guest 0x6650ed size=2 ops=4 kind=stop
return stop(0x6650ed,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",8,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6705391,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x6650ef:
// guest 0x6650ef size=2 ops=2 kind=native
op_MOV_19ed77755f7e0324(m,0x6650ef);
case 0x6650f1:
// guest 0x6650f1 size=3 ops=3 kind=native
op_MOV_330605df17b1ef73(m,0x6650f1,0x4u);
case 0x6650f4:
// guest 0x6650f4 size=4 ops=2 kind=native
op_LEA_2d8411013a7e72a3(m,0x6650f4,0x8u);
case 0x6650f8:
// guest 0x6650f8 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x6650f8,0x4u);
case 0x6650f9:
// guest 0x6650f9 size=2 ops=1 kind=native
op_MOV_718efa4a1b08d311(m,0x6650f9);
case 0x6650fb:
// guest 0x6650fb size=2 ops=4 kind=stop
return stop(0x6650fb,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",8,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6705405,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x6650fd:
// guest 0x6650fd size=6 ops=6 kind=native
op_MOVSS_b203ec040732e58a(m,0x6650fd,0x1cu);
case 0x665103:
// guest 0x665103 size=6 ops=6 kind=native
op_MOVSS_cfd6487f209dcc4f(m,0x665103,0x10u);
case 0x665109:
// guest 0x665109 size=6 ops=3 kind=native
op_MULSS_3e8afb3c5038c60a(m,0x665109,0x8u);
case 0x66510f:
// guest 0x66510f size=6 ops=3 kind=native
op_MULSS_27ae701fd1a1bca7(m,0x66510f,0x14u);
case 0x665115:
// guest 0x665115 size=3 ops=16 kind=native
op_ADD_6a2d52ef63e760ee(m,0x665115,0xffffffffu,0x0u,0xffu,0x1u);
case 0x665118:
// guest 0x665118 size=4 ops=1 kind=native
op_SUBSS_1367dda748959df2(m,0x665118);
case 0x66511c:
// guest 0x66511c size=6 ops=3 kind=native
op_MOVSS_a23e2f41873b9020(m,0x66511c,0x24u);
case 0x665122:
// guest 0x665122 size=2 ops=2 kind=branch
return branch(0x0,0x665130,0x665124,op_JNZ_5ccbdc67fb56dacb(m,0x665122));
case 0x665124:
// guest 0x665124 size=3 ops=3 kind=native
op_MOV_d54a056f93ba8540(m,0x665124,0x4u);
case 0x665127:
// guest 0x665127 size=3 ops=3 kind=native
op_MOV_e82af6a75c2b6220(m,0x665127,0x18u);
case 0x66512a:
// guest 0x66512a size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x66512a,0x4u);
case 0x66512b:
// guest 0x66512b size=2 ops=4 kind=stop
return stop(0x66512b,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",4,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6705453,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x66512d:
// guest 0x66512d size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x66512d,0x4u,0x0u,0xffu,0x1u);
case 0x665130:
// guest 0x665130 size=4 ops=13 kind=native
op_FLD_851fb6d8c9d54586(m,0x665130,0x24u);
case 0x665134:
// guest 0x665134 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x665134,0x4u);
case 0x665135:
// guest 0x665135 size=3 ops=10 kind=native
op_FSTP_226493a4fbf806de(m,0x665135,0x0u);
case 0x665138:
// guest 0x665138 size=5 ops=3 kind=stop
return stop(0x665138,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6705469,4]]],["CALL",null,[["ram",6646832,4]]]]
case 0x66513d:
// guest 0x66513d size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x66513d,0x4u,0x0u,0xffu,0x1u);
case 0x665140:
// guest 0x665140 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x665140,0x0u,0x4u);
case 0x665141:
// guest 0x665141 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x665141,0x0u,0x4u);
case 0x665142:
// guest 0x665142 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x665142,0x18u,0x0u,0xffu,0x1u);
case 0x665145:
// guest 0x665145 size=3 ops=4 kind=ret
return ret(m,0x665145,3,4);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
}
#include "repe_cmpsb.hpp"
#include "string_step.hpp"
#include "service.hpp"
#include "text_calls.hpp"
namespace whole {
void op_MOVSS_67c796b06e76ee8b(Client& m,u32 pc,Word p0);
void op_MOVSS_b203ec040732e58a(Client& m,u32 pc,Word p0);
void op_MOV_3adca3e79f96a7a9(Client& m,u32 pc,Word p0);
void op_MOV_4bbbffe7577ee1ab(Client& m,u32 pc,Word p0);
void op_MOV_ad7798f55d8b7d78(Client& m,u32 pc,Word p0);
void op_MOV_f417114c8e63454e(Client& m,u32 pc,Word p0);
Transfer orphan_008240b0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x8240b0:
// guest 0x8240b0 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x8240b0,0x8u);
case 0x8240b4:
// guest 0x8240b4 size=4 ops=3 kind=native
op_MOV_3adca3e79f96a7a9(m,0x8240b4,0xcu);
case 0x8240b8:
// guest 0x8240b8 size=6 ops=6 kind=native
op_MOVSS_b203ec040732e58a(m,0x8240b8,0x4u);
case 0x8240be:
// guest 0x8240be size=6 ops=3 kind=native
op_MOV_ad7798f55d8b7d78(m,0x8240be,0xf0u);
case 0x8240c4:
// guest 0x8240c4 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x8240c4,0x10u);
case 0x8240c8:
// guest 0x8240c8 size=6 ops=3 kind=native
op_MOV_4bbbffe7577ee1ab(m,0x8240c8,0xf4u);
case 0x8240ce:
// guest 0x8240ce size=6 ops=3 kind=native
op_MOV_ad7798f55d8b7d78(m,0x8240ce,0xf8u);
case 0x8240d4:
// guest 0x8240d4 size=8 ops=3 kind=native
op_MOVSS_67c796b06e76ee8b(m,0x8240d4,0xfcu);
case 0x8240dc:
// guest 0x8240dc size=8 ops=3 kind=native
op_MOVSS_67c796b06e76ee8b(m,0x8240dc,0x100u);
case 0x8240e4:
// guest 0x8240e4 size=3 ops=4 kind=ret
return ret(m,0x8240e4,3,16);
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
void op_ADDSS_0bb36ff441a48298(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::add,0,1);
}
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
void op_FCOMP_0237f524ffc42acf(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    const Status status=m.x87.with_memory(m.ram).compare_mem(Insn{pc,4},1,5,3,2,u32(p0+s.reg(16,4)),4,true);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FSUB_0e1155bc567e899a(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,4},1,4,3,2,u32(p0+s.reg(16,4)),4,pcode::FpOp::subtract,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_LEA_036c36cbb24f9bf6(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    s.put(12,4,t0);
    s.retire();
}
void op_MOVSS_0f1412e240dada59(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(s.reg(28,4),p0,32),4)));
    s.retire();
    m.xmm[0]=loaded;
}
void op_MOV_014fcc9a98f4b89b(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(24,4,t1);
    s.retire();
}
void op_MOV_0916ff0cb031256d(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(0,4);
    s.store(t0,4,t1);
    s.retire();
}
void op_SAR_0024ce1c8d1d7dbd(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=bit_and(p0,p1,32);
    [[maybe_unused]] const Word t1=s.reg(0,4);
    s.put(0,4,sar(s.reg(0,4),t0,32));
    [[maybe_unused]] const Word t3=equal(t0,p2,32);
    [[maybe_unused]] const Word t4=sub(t0,p3,32);
    [[maybe_unused]] const Word t5=sar(t1,t4,32);
    [[maybe_unused]] const Word t6=bit_and(t5,p3,32);
    [[maybe_unused]] const Word t7=not_equal(t6,p2,32);
    [[maybe_unused]] const Word t8=t3;
    [[maybe_unused]] const Word t9=mul(t8,s.prior_flag(512),8);
    [[maybe_unused]] const Word t10=bool_negate(t3);
    [[maybe_unused]] const Word t11=t10;
    [[maybe_unused]] const Word t12=mul(t11,t7,8);
    s.set_flag(512,bit_or(t9,t12,8));
    [[maybe_unused]] const Word t14=equal(t0,p3,32);
    [[maybe_unused]] const Word t15=t14;
    [[maybe_unused]] const Word t16=mul(t15,p2,8);
    [[maybe_unused]] const Word t17=bool_negate(t14);
    [[maybe_unused]] const Word t18=t17;
    [[maybe_unused]] const Word t19=mul(t18,s.prior_flag(523),8);
    s.set_flag(523,bit_or(t16,t19,8));
    [[maybe_unused]] const Word t21=not_equal(t0,p2,32);
    [[maybe_unused]] const Word t22=sless(s.reg(0,4),p2,32);
    [[maybe_unused]] const Word t23=bool_negate(t21);
    [[maybe_unused]] const Word t24=bit_and(t23,s.prior_flag(519),8);
    [[maybe_unused]] const Word t25=bit_and(t21,t22,8);
    s.set_flag(519,bit_or(t24,t25,8));
    [[maybe_unused]] const Word t27=equal(s.reg(0,4),p2,32);
    [[maybe_unused]] const Word t28=bool_negate(t21);
    [[maybe_unused]] const Word t29=bit_and(t28,s.prior_flag(518),8);
    [[maybe_unused]] const Word t30=bit_and(t21,t27,8);
    s.set_flag(518,bit_or(t29,t30,8));
    [[maybe_unused]] const Word t32=bit_and(s.reg(0,4),p4,32);
    [[maybe_unused]] const Word t33=popcount(t32,32);
    [[maybe_unused]] const Word t34=bit_and(t33,p3,8);
    [[maybe_unused]] const Word t35=equal(t34,p2,8);
    [[maybe_unused]] const Word t36=bool_negate(t21);
    [[maybe_unused]] const Word t37=bit_and(t36,s.prior_flag(514),8);
    [[maybe_unused]] const Word t38=bit_and(t21,t35,8);
    s.set_flag(514,bit_or(t37,t38,8));
    s.invalidate(512);
    s.invalidate(516);
    s.invalidate(523);
    s.keep_unknown(514,t0);
    s.keep_unknown(518,t0);
    s.keep_unknown(519,t0);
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
void op_CMP_1862b5c6bcf903c7(Client& m,u32 pc,Word p0,Word p1,Word p2) {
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
    [[maybe_unused]] const Word t8=bit_and(t7,p0,8);
    s.set_flag(514,equal(t8,p1,8));
    s.retire();
}
void op_FNSTSW_10c691fa53441e83(Client& m,u32 pc) {
    Step s(m,pc,2);
    u16 sw{};
    const Status status=m.x87.with_memory(m.ram).fnstsw(Insn{pc,2},sw);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.put(0,2,sw);
    s.retire();
}
void op_FSTP_1a837117d9001702(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    const Status status=m.x87.with_memory(m.ram).fstp_m64(Insn{pc,6},1,2,3,u32(p0+s.reg(24,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
bool op_JZ_1350cc0dd448a91b(Client& m,u32 pc) {
    Step s(m,pc,6);
    const bool taken=s.flag(518)!=0;
    s.retire();
    return taken;
}
void op_LEA_130ecc3140f7774b(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    s.put(0,4,t0);
    s.retire();
}
void op_LEA_15c966e1b6d13e5d(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.put(4,4,s.reg(4,4));
    s.retire();
}
void op_MOV_13357df77a4f7f6d(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
    s.put(28,4,t0);
    s.retire();
}
void op_MOV_15737224210fe304(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(28,4);
    s.store(s.reg(4,4),4,t0);
    s.retire();
}
void op_MOV_17dabf7025650c63(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(24,4,t1);
    s.retire();
}
void op_MOV_19ed77755f7e0324(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(28,4),4);
    s.put(0,4,t0);
    s.retire();
}
void op_MOV_1b11c1f2d973ec23(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    s.store(p0,4,s.reg(12,4));
    s.retire();
}
void op_MOV_1ed520081b9bb20d(Client& m,u32 pc) {
    Step s(m,pc,2);
    s.put(4,4,s.reg(12,4));
    s.retire();
}
void op_OR_1bac2c53b12de33c(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    s.set_flag(512,p1);
    s.set_flag(523,p1);
    [[maybe_unused]] const Word t3=s.load(t0,4);
    [[maybe_unused]] const Word t4=bit_or(t3,s.reg(0,4),32);
    s.store(t0,4,t4);
    [[maybe_unused]] const Word t6=s.load(t0,4);
    s.set_flag(519,sless(t6,p1,32));
    s.set_flag(518,equal(t6,p1,32));
    [[maybe_unused]] const Word t9=bit_and(t6,p2,32);
    [[maybe_unused]] const Word t10=popcount(t9,32);
    [[maybe_unused]] const Word t11=bit_and(t10,p3,8);
    s.set_flag(514,equal(t11,p1,8));
    s.invalidate(516);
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
void op_SHL_1d7f43f90463778f(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=bit_and(p0,p1,32);
    [[maybe_unused]] const Word t1=s.reg(4,4);
    s.put(4,4,shl(s.reg(4,4),t0,32));
    [[maybe_unused]] const Word t3=equal(t0,p2,32);
    [[maybe_unused]] const Word t4=sub(t0,p3,32);
    [[maybe_unused]] const Word t5=shl(t1,t4,32);
    [[maybe_unused]] const Word t6=sless(t5,p2,32);
    [[maybe_unused]] const Word t7=t3;
    [[maybe_unused]] const Word t8=mul(t7,s.prior_flag(512),8);
    [[maybe_unused]] const Word t9=bool_negate(t3);
    [[maybe_unused]] const Word t10=t9;
    [[maybe_unused]] const Word t11=mul(t10,t6,8);
    s.set_flag(512,bit_or(t8,t11,8));
    [[maybe_unused]] const Word t13=equal(t0,p3,32);
    [[maybe_unused]] const Word t14=sless(s.reg(4,4),p2,32);
    [[maybe_unused]] const Word t15=bit_xor(s.flag(512),t14,8);
    [[maybe_unused]] const Word t16=t13;
    [[maybe_unused]] const Word t17=mul(t16,t15,8);
    [[maybe_unused]] const Word t18=bool_negate(t13);
    [[maybe_unused]] const Word t19=t18;
    [[maybe_unused]] const Word t20=mul(t19,s.prior_flag(523),8);
    s.set_flag(523,bit_or(t17,t20,8));
    [[maybe_unused]] const Word t22=not_equal(t0,p2,32);
    [[maybe_unused]] const Word t23=sless(s.reg(4,4),p2,32);
    [[maybe_unused]] const Word t24=bool_negate(t22);
    [[maybe_unused]] const Word t25=bit_and(t24,s.prior_flag(519),8);
    [[maybe_unused]] const Word t26=bit_and(t22,t23,8);
    s.set_flag(519,bit_or(t25,t26,8));
    [[maybe_unused]] const Word t28=equal(s.reg(4,4),p2,32);
    [[maybe_unused]] const Word t29=bool_negate(t22);
    [[maybe_unused]] const Word t30=bit_and(t29,s.prior_flag(518),8);
    [[maybe_unused]] const Word t31=bit_and(t22,t28,8);
    s.set_flag(518,bit_or(t30,t31,8));
    [[maybe_unused]] const Word t33=bit_and(s.reg(4,4),p4,32);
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
void op_SUBSS_1367dda748959df2(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::sub,0,1);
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
void op_ADD_2b57b3b3706f9539(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(4,4),4);
    s.set_flag(512,carry(t0,p0,32));
    s.set_flag(516,((t0^p0^(t0+p0))>>4)&1);
    s.set_flag(523,scarry(t0,p0,32));
    [[maybe_unused]] const Word t3=add(t0,p0,32);
    s.store(s.reg(4,4),4,t3);
    [[maybe_unused]] const Word t5=s.load(s.reg(4,4),4);
    s.set_flag(519,sless(t5,p1,32));
    s.set_flag(518,equal(t5,p1,32));
    [[maybe_unused]] const Word t8=bit_and(t5,p2,32);
    [[maybe_unused]] const Word t9=popcount(t8,32);
    [[maybe_unused]] const Word t10=bit_and(t9,p0,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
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
void op_CMP_22e6d03dc105d76f(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(8,4);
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
void op_CMP_2399816b3ee10838(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(0,4);
    s.set_flag(512,less(s.reg(8,4),t0,32));
    s.set_flag(516,((s.reg(8,4)^t0^(s.reg(8,4)-t0))>>4)&1);
    s.set_flag(523,sborrow(s.reg(8,4),t0,32));
    [[maybe_unused]] const Word t3=sub(s.reg(8,4),t0,32);
    s.set_flag(519,sless(t3,p0,32));
    s.set_flag(518,equal(t3,p0,32));
    [[maybe_unused]] const Word t6=bit_and(t3,p1,32);
    [[maybe_unused]] const Word t7=popcount(t6,32);
    [[maybe_unused]] const Word t8=bit_and(t7,p2,8);
    s.set_flag(514,equal(t8,p0,8));
    s.retire();
}
void op_FLD_266c669064b43fff(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    const Status status=m.x87.with_memory(m.ram).fld_m32(Insn{pc,4},3,14,13,u32(p0+s.reg(16,4)+s.reg(24,4)*4));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FMULP_225e154e046606a2(Client& m,u32 pc) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).binary(Insn{pc,2},0,1,pcode::FpOp::multiply,2,0,false,true);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FSTP_226493a4fbf806de(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    const Status status=m.x87.with_memory(m.ram).fstp_m32(Insn{pc,3},0,1,2,u32(p0+s.reg(16,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
bool op_JNZ_2df0f7a9aa93404c(Client& m,u32 pc) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=bool_negate(s.flag(518));
    const bool taken=t0!=0;
    s.retire();
    return taken;
}
void op_LEA_25a109100c18af1a(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
    s.put(0,4,t0);
    s.retire();
}
void op_LEA_2d8411013a7e72a3(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    s.put(4,4,t0);
    s.retire();
}
void op_MOV_205dfd1a48f60c7e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(28,4);
    s.store(t0,4,t1);
    s.retire();
}
void op_MOV_26f86c357500c848(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
    s.put(0,4,t0);
    s.retire();
}
void op_MULSS_27ae701fd1a1bca7(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    sse32::mem(m,s,pc,sse32::Op::mul,1,u32(p0+s.reg(16,4)));
}
void op_MULSS_2a2624348cbbaddd(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    sse32::mem(m,s,pc,sse32::Op::mul,1,u32(p0+s.reg(24,4)));
}
void op_NEG_2803a3df8f7b9caf(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,not_equal(s.reg(4,4),p0,32));
    s.set_flag(516,((p0^s.reg(4,4)^(p0-s.reg(4,4)))>>4)&1);
    s.set_flag(523,sborrow(p0,s.reg(4,4),32));
    s.put(4,4,negate(s.reg(4,4),32));
    s.set_flag(519,sless(s.reg(4,4),p0,32));
    s.set_flag(518,equal(s.reg(4,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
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
void op_SHL_2f676db7c8df5398(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=bit_and(s.reg(4,1),p0,8);
    [[maybe_unused]] const Word t1=s.reg(8,4);
    s.put(8,4,shl(s.reg(8,4),t0,32));
    [[maybe_unused]] const Word t3=equal(t0,p1,8);
    [[maybe_unused]] const Word t4=sub(t0,p2,8);
    [[maybe_unused]] const Word t5=shl(t1,t4,32);
    [[maybe_unused]] const Word t6=sless(t5,p1,32);
    [[maybe_unused]] const Word t7=t3;
    [[maybe_unused]] const Word t8=mul(t7,s.prior_flag(512),8);
    [[maybe_unused]] const Word t9=bool_negate(t3);
    [[maybe_unused]] const Word t10=t9;
    [[maybe_unused]] const Word t11=mul(t10,t6,8);
    s.set_flag(512,bit_or(t8,t11,8));
    [[maybe_unused]] const Word t13=equal(t0,p2,8);
    [[maybe_unused]] const Word t14=sless(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t15=bit_xor(s.flag(512),t14,8);
    [[maybe_unused]] const Word t16=t13;
    [[maybe_unused]] const Word t17=mul(t16,t15,8);
    [[maybe_unused]] const Word t18=bool_negate(t13);
    [[maybe_unused]] const Word t19=t18;
    [[maybe_unused]] const Word t20=mul(t19,s.prior_flag(523),8);
    s.set_flag(523,bit_or(t17,t20,8));
    [[maybe_unused]] const Word t22=not_equal(t0,p1,8);
    [[maybe_unused]] const Word t23=sless(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t24=bool_negate(t22);
    [[maybe_unused]] const Word t25=bit_and(t24,s.prior_flag(519),8);
    [[maybe_unused]] const Word t26=bit_and(t22,t23,8);
    s.set_flag(519,bit_or(t25,t26,8));
    [[maybe_unused]] const Word t28=equal(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t29=bool_negate(t22);
    [[maybe_unused]] const Word t30=bit_and(t29,s.prior_flag(518),8);
    [[maybe_unused]] const Word t31=bit_and(t22,t28,8);
    s.set_flag(518,bit_or(t30,t31,8));
    [[maybe_unused]] const Word t33=bit_and(s.reg(8,4),p3,32);
    [[maybe_unused]] const Word t34=popcount(t33,32);
    [[maybe_unused]] const Word t35=bit_and(t34,p2,8);
    [[maybe_unused]] const Word t36=equal(t35,p1,8);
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
void op_SUB_2b31264acf80529c(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,less(s.reg(0,4),s.reg(24,4),32));
    s.set_flag(516,((s.reg(0,4)^s.reg(24,4)^(s.reg(0,4)-s.reg(24,4)))>>4)&1);
    s.set_flag(523,sborrow(s.reg(0,4),s.reg(24,4),32));
    s.put(0,4,sub(s.reg(0,4),s.reg(24,4),32));
    s.set_flag(519,sless(s.reg(0,4),p0,32));
    s.set_flag(518,equal(s.reg(0,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.retire();
}
void op_XOR_2d07fa81ffdf94a6(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(12,1,Word{0});
    s.set_flag(519,sless(s.reg(12,1),p0,8));
    s.set_flag(518,equal(s.reg(12,1),p0,8));
    [[maybe_unused]] const Word t5=bit_and(s.reg(12,1),p1,8);
    [[maybe_unused]] const Word t6=popcount(t5,8);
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
void op_ADD_34216b6a2f9690a5(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.set_flag(512,carry(t1,p1,32));
    s.set_flag(516,((t1^p1^(t1+p1))>>4)&1);
    s.set_flag(523,scarry(t1,p1,32));
    [[maybe_unused]] const Word t4=add(t1,p1,32);
    s.store(t0,4,t4);
    [[maybe_unused]] const Word t6=s.load(t0,4);
    s.set_flag(519,sless(t6,p2,32));
    s.set_flag(518,equal(t6,p2,32));
    [[maybe_unused]] const Word t9=bit_and(t6,p3,32);
    [[maybe_unused]] const Word t10=popcount(t9,32);
    [[maybe_unused]] const Word t11=bit_and(t10,p4,8);
    s.set_flag(514,equal(t11,p2,8));
    s.retire();
}
void op_ADD_3a8b8b9c602f8fa7(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.set_flag(512,carry(s.reg(24,4),t1,32));
    s.set_flag(516,((s.reg(24,4)^t1^(s.reg(24,4)+t1))>>4)&1);
    s.set_flag(523,scarry(s.reg(24,4),t1,32));
    s.put(24,4,add(s.reg(24,4),t1,32));
    s.set_flag(519,sless(s.reg(24,4),p1,32));
    s.set_flag(518,equal(s.reg(24,4),p1,32));
    [[maybe_unused]] const Word t7=bit_and(s.reg(24,4),p2,32);
    [[maybe_unused]] const Word t8=popcount(t7,32);
    [[maybe_unused]] const Word t9=bit_and(t8,p3,8);
    s.set_flag(514,equal(t9,p1,8));
    s.retire();
}
void op_CMP_386dd8f67efb8b68(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    [[maybe_unused]] const Word t3=t2;
    s.set_flag(512,less(t3,s.reg(12,4),32));
    s.set_flag(516,((t3^s.reg(12,4)^(t3-s.reg(12,4)))>>4)&1);
    s.set_flag(523,sborrow(t3,s.reg(12,4),32));
    [[maybe_unused]] const Word t6=sub(t3,s.reg(12,4),32);
    s.set_flag(519,sless(t6,p1,32));
    s.set_flag(518,equal(t6,p1,32));
    [[maybe_unused]] const Word t9=bit_and(t6,p2,32);
    [[maybe_unused]] const Word t10=popcount(t9,32);
    [[maybe_unused]] const Word t11=bit_and(t10,p0,8);
    s.set_flag(514,equal(t11,p1,8));
    s.retire();
}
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
void op_FLD_3321f6008ef1e91f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).fld_m32(Insn{pc,2},0,11,10,u32(p0+s.reg(0,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_MOVSS_38508bb51aaeeb34(Client& m,u32 pc) {
    Step s(m,pc,4);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(s.reg(0,4),4)));
    s.retire();
    m.xmm[1]=loaded;
}
void op_MOV_31c4594fd39fd4ec(Client& m,u32 pc) {
    Step s(m,pc,2);
    s.put(28,4,s.reg(4,4));
    s.retire();
}
void op_MOV_330605df17b1ef73(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(8,4,t1);
    s.retire();
}
void op_MOV_3879615ed9321cf4(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(24,4,t1);
    s.retire();
}
void op_MOV_3971aa78323acfd3(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(0,4);
    s.store(t1,4,t2);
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
void op_MULSS_3e8afb3c5038c60a(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    sse32::mem(m,s,pc,sse32::Op::mul,0,u32(p0+s.reg(16,4)));
}
void op_PUSH_31da19997186bf0e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=p0;
    s.put(16,4,sub(s.reg(16,4),p0,32));
    s.store(s.reg(16,4),4,t0);
    s.retire();
}
void op_PUSH_345beaee86fc67fc(Client& m,u32 pc,Word p0) {
    Step s(m,pc,1);
    [[maybe_unused]] const Word t0=s.reg(28,4);
    s.put(16,4,sub(s.reg(16,4),p0,32));
    s.store(s.reg(16,4),4,t0);
    s.retire();
}
void op_SUB_3e48bb97b0fcacd6(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,less(s.reg(8,4),s.reg(24,4),32));
    s.set_flag(516,((s.reg(8,4)^s.reg(24,4)^(s.reg(8,4)-s.reg(24,4)))>>4)&1);
    s.set_flag(523,sborrow(s.reg(8,4),s.reg(24,4),32));
    s.put(8,4,sub(s.reg(8,4),s.reg(24,4),32));
    s.set_flag(519,sless(s.reg(8,4),p0,32));
    s.set_flag(518,equal(s.reg(8,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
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
void op_FADD_47b86abfaa3016ed(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,4},1,4,3,2,u32(p0+s.reg(16,4)),4,pcode::FpOp::add,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FLDZ_435f850761dbc3a5(Client& m,u32 pc) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).fldz(Insn{pc,2},0,1);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_MOV_46a8cf8eab3aa2eb(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    s.put(0,4,p0);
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
void op_MOV_4bbbffe7577ee1ab(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(8,4);
    s.store(t0,4,t1);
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
void op_CMP_50d4a3407488e48a(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    [[maybe_unused]] const Word t2=t1;
    s.set_flag(512,less(t2,p1,8));
    s.set_flag(516,((t2^p1^(t2-p1))>>4)&1);
    s.set_flag(523,sborrow(t2,p1,8));
    [[maybe_unused]] const Word t5=sub(t2,p1,8);
    s.set_flag(519,sless(t5,p1,8));
    s.set_flag(518,equal(t5,p1,8));
    [[maybe_unused]] const Word t8=bit_and(t5,p2,8);
    [[maybe_unused]] const Word t9=popcount(t8,8);
    [[maybe_unused]] const Word t10=bit_and(t9,p3,8);
    s.set_flag(514,equal(t10,p1,8));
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
bool op_JNC_55793ab01466b8c1(Client& m,u32 pc) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=bool_negate(s.flag(512));
    const bool taken=t0!=0;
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
void op_MOV_50d2cbc011aebe83(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(28,4,t1);
    s.retire();
}
void op_MOV_564004cbb8c33bd4(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(4,4,t1);
    s.retire();
}
void op_MOV_5855f452186091fb(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(8,4);
    s.store(s.reg(0,4),4,t0);
    s.retire();
}
void op_MOV_5a31eb65ba2b5640(Client& m,u32 pc) {
    Step s(m,pc,2);
    s.put(0,4,s.reg(28,4));
    s.retire();
}
void op_MOV_5bc99aa583501a70(Client& m,u32 pc) {
    Step s(m,pc,2);
    s.put(28,4,s.reg(28,4));
    s.retire();
}
void op_MOV_5c1ce5c6fa09567e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(0,4);
    s.store(t1,4,t2);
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
void op_SETZ_5f5fef40aad71bb8(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.put(0,1,s.flag(518));
    s.retire();
}
void op_TEST_5eb6e693cd8e0fab(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    [[maybe_unused]] const Word t2=bit_and(s.reg(0,1),s.reg(0,1),8);
    s.set_flag(519,sless(t2,p0,8));
    s.set_flag(518,equal(t2,p0,8));
    [[maybe_unused]] const Word t5=bit_and(t2,p1,8);
    [[maybe_unused]] const Word t6=popcount(t5,8);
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
void op_ADD_6718eab583aea6a5(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.set_flag(512,carry(t1,p1,32));
    s.set_flag(516,((t1^p1^(t1+p1))>>4)&1);
    s.set_flag(523,scarry(t1,p1,32));
    [[maybe_unused]] const Word t4=add(t1,p1,32);
    s.store(t0,4,t4);
    [[maybe_unused]] const Word t6=s.load(t0,4);
    s.set_flag(519,sless(t6,p2,32));
    s.set_flag(518,equal(t6,p2,32));
    [[maybe_unused]] const Word t9=bit_and(t6,p3,32);
    [[maybe_unused]] const Word t10=popcount(t9,32);
    [[maybe_unused]] const Word t11=bit_and(t10,p1,8);
    s.set_flag(514,equal(t11,p2,8));
    s.retire();
}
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
void op_CMP_61eb04eb90b4a2ae(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    [[maybe_unused]] const Word t2=t1;
    s.set_flag(512,less(t2,p1,8));
    s.set_flag(516,((t2^p1^(t2-p1))>>4)&1);
    s.set_flag(523,sborrow(t2,p1,8));
    [[maybe_unused]] const Word t5=sub(t2,p1,8);
    s.set_flag(519,sless(t5,p1,8));
    s.set_flag(518,equal(t5,p1,8));
    [[maybe_unused]] const Word t8=bit_and(t5,p2,8);
    [[maybe_unused]] const Word t9=popcount(t8,8);
    [[maybe_unused]] const Word t10=bit_and(t9,p3,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
void op_CMP_66e20bd6291e72db(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    [[maybe_unused]] const Word t2=t1;
    s.set_flag(512,less(t2,s.reg(24,4),32));
    s.set_flag(516,((t2^s.reg(24,4)^(t2-s.reg(24,4)))>>4)&1);
    s.set_flag(523,sborrow(t2,s.reg(24,4),32));
    [[maybe_unused]] const Word t5=sub(t2,s.reg(24,4),32);
    s.set_flag(519,sless(t5,p1,32));
    s.set_flag(518,equal(t5,p1,32));
    [[maybe_unused]] const Word t8=bit_and(t5,p2,32);
    [[maybe_unused]] const Word t9=popcount(t8,32);
    [[maybe_unused]] const Word t10=bit_and(t9,p3,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
void op_CMP_6b937e3b57d246fb(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.reg(20,4);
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
void op_FLD_60362c645f1ea5fd(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    const Status status=m.x87.with_memory(m.ram).fld_m64(Insn{pc,6},0,10,10,u32(p0));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FST_68c91f1707302094(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    const Status status=m.x87.with_memory(m.ram).fst_m32(Insn{pc,4},1,2,3,u32(p0+s.reg(16,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_MOVSS_67c796b06e76ee8b(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    s.store(add(s.reg(4,4),p0,32),4,xmm_scalar(m.xmm[0],pc));
    s.retire();
}
void op_MOV_6303a8e1b42e333f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    s.store(p0,1,s.reg(12,1));
    s.retire();
}
void op_MOV_63b216522e4b44f9(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.reg(0,4);
    s.store(t0,4,t1);
    s.retire();
}
void op_MOV_68e55ef529a9c751(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
    s.put(8,4,t0);
    s.retire();
}
void op_MOV_6e0802417e702389(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
    s.put(24,4,t0);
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
void op_FLD_7b8db713d9b5c6f0(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    const Status status=m.x87.with_memory(m.ram).fld_m32(Insn{pc,3},1,12,11,u32(p0+s.reg(0,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
bool op_JMP_7ecfd8300118249e(Client& m,u32 pc) {
    Step s(m,pc,2);
    s.retire();
    return true;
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
void op_MOV_76e32c65c08898b4(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(4,4);
    s.store(t0,4,t1);
    s.retire();
}
void op_SHL_73fcec1fee8aaf0c(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=bit_and(s.reg(4,1),p0,8);
    [[maybe_unused]] const Word t1=s.reg(0,4);
    s.put(0,4,shl(s.reg(0,4),t0,32));
    [[maybe_unused]] const Word t3=equal(t0,p1,8);
    [[maybe_unused]] const Word t4=sub(t0,p2,8);
    [[maybe_unused]] const Word t5=shl(t1,t4,32);
    [[maybe_unused]] const Word t6=sless(t5,p1,32);
    [[maybe_unused]] const Word t7=t3;
    [[maybe_unused]] const Word t8=mul(t7,s.prior_flag(512),8);
    [[maybe_unused]] const Word t9=bool_negate(t3);
    [[maybe_unused]] const Word t10=t9;
    [[maybe_unused]] const Word t11=mul(t10,t6,8);
    s.set_flag(512,bit_or(t8,t11,8));
    [[maybe_unused]] const Word t13=equal(t0,p2,8);
    [[maybe_unused]] const Word t14=sless(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t15=bit_xor(s.flag(512),t14,8);
    [[maybe_unused]] const Word t16=t13;
    [[maybe_unused]] const Word t17=mul(t16,t15,8);
    [[maybe_unused]] const Word t18=bool_negate(t13);
    [[maybe_unused]] const Word t19=t18;
    [[maybe_unused]] const Word t20=mul(t19,s.prior_flag(523),8);
    s.set_flag(523,bit_or(t17,t20,8));
    [[maybe_unused]] const Word t22=not_equal(t0,p1,8);
    [[maybe_unused]] const Word t23=sless(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t24=bool_negate(t22);
    [[maybe_unused]] const Word t25=bit_and(t24,s.prior_flag(519),8);
    [[maybe_unused]] const Word t26=bit_and(t22,t23,8);
    s.set_flag(519,bit_or(t25,t26,8));
    [[maybe_unused]] const Word t28=equal(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t29=bool_negate(t22);
    [[maybe_unused]] const Word t30=bit_and(t29,s.prior_flag(518),8);
    [[maybe_unused]] const Word t31=bit_and(t22,t28,8);
    s.set_flag(518,bit_or(t30,t31,8));
    [[maybe_unused]] const Word t33=bit_and(s.reg(0,4),p3,32);
    [[maybe_unused]] const Word t34=popcount(t33,32);
    [[maybe_unused]] const Word t35=bit_and(t34,p2,8);
    [[maybe_unused]] const Word t36=equal(t35,p1,8);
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
void op_SUB_74616b7e7b042893(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,less(s.reg(0,4),s.reg(28,4),32));
    s.set_flag(516,((s.reg(0,4)^s.reg(28,4)^(s.reg(0,4)-s.reg(28,4)))>>4)&1);
    s.set_flag(523,sborrow(s.reg(0,4),s.reg(28,4),32));
    s.put(0,4,sub(s.reg(0,4),s.reg(28,4),32));
    s.set_flag(519,sless(s.reg(0,4),p0,32));
    s.set_flag(518,equal(s.reg(0,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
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
void op_ADD_87d3576cf90f8a5b(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.set_flag(512,carry(t1,p1,32));
    s.set_flag(516,((t1^p1^(t1+p1))>>4)&1);
    s.set_flag(523,scarry(t1,p1,32));
    [[maybe_unused]] const Word t4=add(t1,p1,32);
    s.store(t0,4,t4);
    [[maybe_unused]] const Word t6=s.load(t0,4);
    s.set_flag(519,sless(t6,p2,32));
    s.set_flag(518,equal(t6,p2,32));
    [[maybe_unused]] const Word t9=bit_and(t6,p3,32);
    [[maybe_unused]] const Word t10=popcount(t9,32);
    [[maybe_unused]] const Word t11=bit_and(t10,p4,8);
    s.set_flag(514,equal(t11,p2,8));
    s.retire();
}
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
void op_CMP_8f96b4c0e216a6b9(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    [[maybe_unused]] const Word t2=t1;
    s.set_flag(512,less(s.reg(24,4),t2,32));
    s.set_flag(516,((s.reg(24,4)^t2^(s.reg(24,4)-t2))>>4)&1);
    s.set_flag(523,sborrow(s.reg(24,4),t2,32));
    [[maybe_unused]] const Word t5=sub(s.reg(24,4),t2,32);
    s.set_flag(519,sless(t5,p1,32));
    s.set_flag(518,equal(t5,p1,32));
    [[maybe_unused]] const Word t8=bit_and(t5,p2,32);
    [[maybe_unused]] const Word t9=popcount(t8,32);
    [[maybe_unused]] const Word t10=bit_and(t9,p3,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
void op_FLD_851fb6d8c9d54586(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    const Status status=m.x87.with_memory(m.ram).fld_m32(Insn{pc,4},1,12,11,u32(p0+s.reg(16,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FMUL_8e126338e32cf5ba(Client& m,u32 pc) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).binary(Insn{pc,2},0,1,pcode::FpOp::multiply,0,0,false,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
bool op_JNC_836c51cec873a899(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=bool_negate(s.flag(512));
    const bool taken=t0!=0;
    s.retire();
    return taken;
}
void op_LEA_8d3dc8f8a55363e3(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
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
void op_MOV_84ccbbc2abb03c1d(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(12,4),4);
    s.put(0,4,t0);
    s.retire();
}
void op_MOV_850975c636307014(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(12,4),4);
    s.put(8,4,t0);
    s.retire();
}
void op_MOV_86794c72352c632c(Client& m,u32 pc) {
    Step s(m,pc,2);
    s.put(20,4,s.reg(0,4));
    s.retire();
}
void op_MOV_89ffe8f6a817ff77(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    s.store(p0,4,s.reg(0,4));
    s.retire();
}
void op_MOV_8b10f80f36ad105b(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.reg(28,4);
    s.store(t0,4,t1);
    s.retire();
}
void op_MOV_8be12c9a46170648(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    s.put(8,4,p0);
    s.retire();
}
void op_MOV_8f21430372f5355d(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    s.put(8,4,s.load(p0,4));
    s.retire();
}
void op_OR_866768ce43d09f59(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    s.set_flag(512,p1);
    s.set_flag(523,p1);
    [[maybe_unused]] const Word t3=s.load(t0,4);
    [[maybe_unused]] const Word t4=bit_or(t3,s.reg(8,4),32);
    s.store(t0,4,t4);
    [[maybe_unused]] const Word t6=s.load(t0,4);
    s.set_flag(519,sless(t6,p1,32));
    s.set_flag(518,equal(t6,p1,32));
    [[maybe_unused]] const Word t9=bit_and(t6,p2,32);
    [[maybe_unused]] const Word t10=popcount(t9,32);
    [[maybe_unused]] const Word t11=bit_and(t10,p3,8);
    s.set_flag(514,equal(t11,p1,8));
    s.invalidate(516);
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
void op_SUB_8e64ab91176dab20(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    s.set_flag(512,less(s.reg(28,4),p0,32));
    s.set_flag(516,((s.reg(28,4)^p0^(s.reg(28,4)-p0))>>4)&1);
    s.set_flag(523,sborrow(s.reg(28,4),p0,32));
    s.put(28,4,sub(s.reg(28,4),p0,32));
    s.set_flag(519,sless(s.reg(28,4),p1,32));
    s.set_flag(518,equal(s.reg(28,4),p1,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(28,4),p2,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p0,8);
    s.set_flag(514,equal(t7,p1,8));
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
void op_CMP_9d16d1a8d9ddb8ab(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=s.load(p0,1);
    s.set_flag(512,less(t0,s.reg(12,1),8));
    s.set_flag(516,((t0^s.reg(12,1)^(t0-s.reg(12,1)))>>4)&1);
    s.set_flag(523,sborrow(t0,s.reg(12,1),8));
    [[maybe_unused]] const Word t3=sub(t0,s.reg(12,1),8);
    s.set_flag(519,sless(t3,p1,8));
    s.set_flag(518,equal(t3,p1,8));
    [[maybe_unused]] const Word t6=bit_and(t3,p2,8);
    [[maybe_unused]] const Word t7=popcount(t6,8);
    [[maybe_unused]] const Word t8=bit_and(t7,p3,8);
    s.set_flag(514,equal(t8,p1,8));
    s.retire();
}
void op_FSTP_9bde7409f91b7f41(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    const Status status=m.x87.with_memory(m.ram).fstp_m32(Insn{pc,4},1,2,3,u32(p0+s.reg(16,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_MOVSS_9e6c085131fec7ec(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(s.reg(28,4),p0,32),4)));
    s.retire();
    m.xmm[1]=loaded;
}
void op_MOV_91db794c93bd77ed(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(12,4,t1);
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
void op_MULSS_95292857875fe4a2(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    sse32::mem(m,s,pc,sse32::Op::mul,0,u32(p0+s.reg(0,4)));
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
void op_SUB_946b41c9595e0907(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,less(s.reg(0,4),s.reg(4,4),32));
    s.set_flag(516,((s.reg(0,4)^s.reg(4,4)^(s.reg(0,4)-s.reg(4,4)))>>4)&1);
    s.set_flag(523,sborrow(s.reg(0,4),s.reg(4,4),32));
    s.put(0,4,sub(s.reg(0,4),s.reg(4,4),32));
    s.set_flag(519,sless(s.reg(0,4),p0,32));
    s.set_flag(518,equal(s.reg(0,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.retire();
}
void op_XOR_9432f76ef7cde200(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(12,4,Word{0});
    s.set_flag(519,sless(s.reg(12,4),p0,32));
    s.set_flag(518,equal(s.reg(12,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(12,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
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
void op_CMP_a464215152afeff3(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(12,4);
    s.set_flag(512,less(s.reg(4,4),t0,32));
    s.set_flag(516,((s.reg(4,4)^t0^(s.reg(4,4)-t0))>>4)&1);
    s.set_flag(523,sborrow(s.reg(4,4),t0,32));
    [[maybe_unused]] const Word t3=sub(s.reg(4,4),t0,32);
    s.set_flag(519,sless(t3,p0,32));
    s.set_flag(518,equal(t3,p0,32));
    [[maybe_unused]] const Word t6=bit_and(t3,p1,32);
    [[maybe_unused]] const Word t7=popcount(t6,32);
    [[maybe_unused]] const Word t8=bit_and(t7,p2,8);
    s.set_flag(514,equal(t8,p0,8));
    s.retire();
}
void op_CMP_affaadc042a780d1(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(0,4);
    s.set_flag(512,less(s.reg(4,4),t0,32));
    s.set_flag(516,((s.reg(4,4)^t0^(s.reg(4,4)-t0))>>4)&1);
    s.set_flag(523,sborrow(s.reg(4,4),t0,32));
    [[maybe_unused]] const Word t3=sub(s.reg(4,4),t0,32);
    s.set_flag(519,sless(t3,p0,32));
    s.set_flag(518,equal(t3,p0,32));
    [[maybe_unused]] const Word t6=bit_and(t3,p1,32);
    [[maybe_unused]] const Word t7=popcount(t6,32);
    [[maybe_unused]] const Word t8=bit_and(t7,p2,8);
    s.set_flag(514,equal(t8,p0,8));
    s.retire();
}
void op_FADD_aa650f41b8ac2914(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,3},1,4,3,2,u32(p0+s.reg(8,4)),4,pcode::FpOp::add,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_LEA_aa2be59431154840(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    s.put(4,4,t0);
    s.retire();
}
void op_MOVSS_a23e2f41873b9020(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    s.store(add(p0,s.reg(16,4),32),4,xmm_scalar(m.xmm[0],pc));
    s.retire();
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
void op_MOV_a59e6e7081f426a2(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(0,4);
    s.store(t0,4,t1);
    s.retire();
}
void op_MOV_a941965a1c6bef30(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(8,4);
    s.store(t0,4,t1);
    s.retire();
}
void op_MOV_ad7798f55d8b7d78(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(0,4);
    s.store(t0,4,t1);
    s.retire();
}
void op_MOV_ad9dd045e2c4c2f8(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(0,4,t1);
    s.retire();
}
void op_PUSH_a7e08b55719694fe(Client& m,u32 pc,Word p0) {
    Step s(m,pc,1);
    [[maybe_unused]] const Word t0=s.reg(24,4);
    s.put(16,4,sub(s.reg(16,4),p0,32));
    s.store(s.reg(16,4),4,t0);
    s.retire();
}
void op_SUB_af6dd898b447257c(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,less(s.reg(0,4),s.reg(8,4),32));
    s.set_flag(516,((s.reg(0,4)^s.reg(8,4)^(s.reg(0,4)-s.reg(8,4)))>>4)&1);
    s.set_flag(523,sborrow(s.reg(0,4),s.reg(8,4),32));
    s.put(0,4,sub(s.reg(0,4),s.reg(8,4),32));
    s.set_flag(519,sless(s.reg(0,4),p0,32));
    s.set_flag(518,equal(s.reg(0,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(0,4),p1,32);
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
void op_ADD_b7aa4c46d8310d22(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,carry(s.reg(28,4),s.reg(28,4),32));
    s.set_flag(516,((s.reg(28,4)^s.reg(28,4)^(s.reg(28,4)+s.reg(28,4)))>>4)&1);
    s.set_flag(523,scarry(s.reg(28,4),s.reg(28,4),32));
    s.put(28,4,add(s.reg(28,4),s.reg(28,4),32));
    s.set_flag(519,sless(s.reg(28,4),p0,32));
    s.set_flag(518,equal(s.reg(28,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(28,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.retire();
}
void op_AND_be9648ff32619e64(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(0,4,bit_and(s.reg(0,4),s.reg(28,4),32));
    s.set_flag(519,sless(s.reg(0,4),p0,32));
    s.set_flag(518,equal(s.reg(0,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_CMP_bfe3a576e47aff89(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=s.reg(4,4);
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
void op_FLD_bce323ad0fc5e8fa(Client& m,u32 pc) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).fld_st(Insn{pc,2},Site::whole_instruction,1);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FSTP_bb7e7b0ff288332f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    const Status status=m.x87.with_memory(m.ram).fstp_m32(Insn{pc,6},1,2,3,u32(p0+s.reg(24,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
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
void op_LEA_b731dc3314f9b7e2(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    s.put(4,4,t1);
    s.retire();
}
void op_LEA_bcc445fc3b2c886b(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(28,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(0,4,t2);
    s.retire();
}
void op_MOVSS_b203ec040732e58a(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(p0,s.reg(16,4),32),4)));
    s.retire();
    m.xmm[0]=loaded;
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
void op_MOV_bce693fafef90c6a(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(8,4,t1);
    s.retire();
}
void op_SAR_bf92e7f2e143061c(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=bit_and(p0,p1,32);
    [[maybe_unused]] const Word t1=s.reg(8,4);
    s.put(8,4,sar(s.reg(8,4),t0,32));
    [[maybe_unused]] const Word t3=equal(t0,p2,32);
    [[maybe_unused]] const Word t4=sub(t0,p3,32);
    [[maybe_unused]] const Word t5=sar(t1,t4,32);
    [[maybe_unused]] const Word t6=bit_and(t5,p3,32);
    [[maybe_unused]] const Word t7=not_equal(t6,p2,32);
    [[maybe_unused]] const Word t8=t3;
    [[maybe_unused]] const Word t9=mul(t8,s.prior_flag(512),8);
    [[maybe_unused]] const Word t10=bool_negate(t3);
    [[maybe_unused]] const Word t11=t10;
    [[maybe_unused]] const Word t12=mul(t11,t7,8);
    s.set_flag(512,bit_or(t9,t12,8));
    [[maybe_unused]] const Word t14=equal(t0,p3,32);
    [[maybe_unused]] const Word t15=t14;
    [[maybe_unused]] const Word t16=mul(t15,p2,8);
    [[maybe_unused]] const Word t17=bool_negate(t14);
    [[maybe_unused]] const Word t18=t17;
    [[maybe_unused]] const Word t19=mul(t18,s.prior_flag(523),8);
    s.set_flag(523,bit_or(t16,t19,8));
    [[maybe_unused]] const Word t21=not_equal(t0,p2,32);
    [[maybe_unused]] const Word t22=sless(s.reg(8,4),p2,32);
    [[maybe_unused]] const Word t23=bool_negate(t21);
    [[maybe_unused]] const Word t24=bit_and(t23,s.prior_flag(519),8);
    [[maybe_unused]] const Word t25=bit_and(t21,t22,8);
    s.set_flag(519,bit_or(t24,t25,8));
    [[maybe_unused]] const Word t27=equal(s.reg(8,4),p2,32);
    [[maybe_unused]] const Word t28=bool_negate(t21);
    [[maybe_unused]] const Word t29=bit_and(t28,s.prior_flag(518),8);
    [[maybe_unused]] const Word t30=bit_and(t21,t27,8);
    s.set_flag(518,bit_or(t29,t30,8));
    [[maybe_unused]] const Word t32=bit_and(s.reg(8,4),p4,32);
    [[maybe_unused]] const Word t33=popcount(t32,32);
    [[maybe_unused]] const Word t34=bit_and(t33,p3,8);
    [[maybe_unused]] const Word t35=equal(t34,p2,8);
    [[maybe_unused]] const Word t36=bool_negate(t21);
    [[maybe_unused]] const Word t37=bit_and(t36,s.prior_flag(514),8);
    [[maybe_unused]] const Word t38=bit_and(t21,t35,8);
    s.set_flag(514,bit_or(t37,t38,8));
    s.invalidate(512);
    s.invalidate(516);
    s.invalidate(523);
    s.keep_unknown(514,t0);
    s.keep_unknown(518,t0);
    s.keep_unknown(519,t0);
    s.retire();
}
void op_SUB_ba26fd22aaca87e8(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,5);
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
void op_ADD_c750930870884f31(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,carry(s.reg(0,4),s.reg(28,4),32));
    s.set_flag(516,((s.reg(0,4)^s.reg(28,4)^(s.reg(0,4)+s.reg(28,4)))>>4)&1);
    s.set_flag(523,scarry(s.reg(0,4),s.reg(28,4),32));
    s.put(0,4,add(s.reg(0,4),s.reg(28,4),32));
    s.set_flag(519,sless(s.reg(0,4),p0,32));
    s.set_flag(518,equal(s.reg(0,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.retire();
}
void op_ADD_cd73d24754ca2898(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(4,4),4);
    s.set_flag(512,carry(t0,p0,32));
    s.set_flag(516,((t0^p0^(t0+p0))>>4)&1);
    s.set_flag(523,scarry(t0,p0,32));
    [[maybe_unused]] const Word t3=add(t0,p0,32);
    s.store(s.reg(4,4),4,t3);
    [[maybe_unused]] const Word t5=s.load(s.reg(4,4),4);
    s.set_flag(519,sless(t5,p1,32));
    s.set_flag(518,equal(t5,p1,32));
    [[maybe_unused]] const Word t8=bit_and(t5,p2,32);
    [[maybe_unused]] const Word t9=popcount(t8,32);
    [[maybe_unused]] const Word t10=bit_and(t9,p3,8);
    s.set_flag(514,equal(t10,p1,8));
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
void op_CMP_c195c014043ee9ad(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(0,4);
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
void op_CMP_c3abce8883c3a824(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
    [[maybe_unused]] const Word t1=t0;
    s.set_flag(512,less(t1,p0,32));
    s.set_flag(516,((t1^p0^(t1-p0))>>4)&1);
    s.set_flag(523,sborrow(t1,p0,32));
    [[maybe_unused]] const Word t4=sub(t1,p0,32);
    s.set_flag(519,sless(t4,p0,32));
    s.set_flag(518,equal(t4,p0,32));
    [[maybe_unused]] const Word t7=bit_and(t4,p1,32);
    [[maybe_unused]] const Word t8=popcount(t7,32);
    [[maybe_unused]] const Word t9=bit_and(t8,p2,8);
    s.set_flag(514,equal(t9,p0,8));
    s.retire();
}
void op_CMP_c7dba8087ad170e0(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=s.reg(28,4);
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
void op_LEA_c20788113fe6c272(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    s.put(4,4,t0);
    s.retire();
}
void op_MOVSS_c5087d7b45cb518a(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(s.reg(24,4),p0,32),4)));
    s.retire();
    m.xmm[1]=loaded;
}
void op_MOVSS_cfd6487f209dcc4f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(p0,s.reg(16,4),32),4)));
    s.retire();
    m.xmm[1]=loaded;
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
void op_MOV_c44e57ed66fe62b2(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(0,4,t1);
    s.retire();
}
void op_MOV_c83e06032c58640f(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,8);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=p1;
    s.store(t0,4,t1);
    s.retire();
}
void op_MULSS_c3f5485f98355274(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    sse32::mem(m,s,pc,sse32::Op::mul,1,u32(p0+s.reg(0,4)));
}
void op_POP_c9591e7b2ab3b66e(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,1);
    [[maybe_unused]] const Word t0=p0;
    [[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
    s.put(16,4,add(s.reg(16,4),p1,32));
    s.put(20,4,t1);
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
void op_ADD_dd995dc59bd2daeb(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    s.set_flag(512,carry(s.reg(0,4),p0,32));
    s.set_flag(516,((s.reg(0,4)^p0^(s.reg(0,4)+p0))>>4)&1);
    s.set_flag(523,scarry(s.reg(0,4),p0,32));
    s.put(0,4,add(s.reg(0,4),p0,32));
    s.set_flag(519,sless(s.reg(0,4),p1,32));
    s.set_flag(518,equal(s.reg(0,4),p1,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(0,4),p2,32);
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
void op_CMP_d34469381b774082(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    [[maybe_unused]] const Word t2=t1;
    s.set_flag(512,less(s.reg(24,4),t2,32));
    s.set_flag(516,((s.reg(24,4)^t2^(s.reg(24,4)-t2))>>4)&1);
    s.set_flag(523,sborrow(s.reg(24,4),t2,32));
    [[maybe_unused]] const Word t5=sub(s.reg(24,4),t2,32);
    s.set_flag(519,sless(t5,p1,32));
    s.set_flag(518,equal(t5,p1,32));
    [[maybe_unused]] const Word t8=bit_and(t5,p2,32);
    [[maybe_unused]] const Word t9=popcount(t8,32);
    [[maybe_unused]] const Word t10=bit_and(t9,p3,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
void op_CMP_d87951d9d80e3708(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(8,4),4);
    [[maybe_unused]] const Word t1=t0;
    s.set_flag(512,less(t1,p0,32));
    s.set_flag(516,((t1^p0^(t1-p0))>>4)&1);
    s.set_flag(523,sborrow(t1,p0,32));
    [[maybe_unused]] const Word t4=sub(t1,p0,32);
    s.set_flag(519,sless(t4,p0,32));
    s.set_flag(518,equal(t4,p0,32));
    [[maybe_unused]] const Word t7=bit_and(t4,p1,32);
    [[maybe_unused]] const Word t8=popcount(t7,32);
    [[maybe_unused]] const Word t9=bit_and(t8,p2,8);
    s.set_flag(514,equal(t9,p0,8));
    s.retire();
}
void op_CMP_d9c0bfc7084a2472(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    [[maybe_unused]] const Word t2=t1;
    s.set_flag(512,less(t2,p1,8));
    s.set_flag(516,((t2^p1^(t2-p1))>>4)&1);
    s.set_flag(523,sborrow(t2,p1,8));
    [[maybe_unused]] const Word t5=sub(t2,p1,8);
    s.set_flag(519,sless(t5,p1,8));
    s.set_flag(518,equal(t5,p1,8));
    [[maybe_unused]] const Word t8=bit_and(t5,p2,8);
    [[maybe_unused]] const Word t9=popcount(t8,8);
    [[maybe_unused]] const Word t10=bit_and(t9,p3,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
void op_CMP_deb81e2b1be140fc(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    [[maybe_unused]] const Word t3=t2;
    s.set_flag(512,less(t3,s.reg(12,4),32));
    s.set_flag(516,((t3^s.reg(12,4)^(t3-s.reg(12,4)))>>4)&1);
    s.set_flag(523,sborrow(t3,s.reg(12,4),32));
    [[maybe_unused]] const Word t6=sub(t3,s.reg(12,4),32);
    s.set_flag(519,sless(t6,p1,32));
    s.set_flag(518,equal(t6,p1,32));
    [[maybe_unused]] const Word t9=bit_and(t6,p2,32);
    [[maybe_unused]] const Word t10=popcount(t9,32);
    [[maybe_unused]] const Word t11=bit_and(t10,p3,8);
    s.set_flag(514,equal(t11,p1,8));
    s.retire();
}
void op_FSTP_d79379de3bd4c701(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    const Status status=m.x87.with_memory(m.ram).fstp_m64(Insn{pc,3},0,1,2,u32(p0+s.reg(16,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_LEA_d62fc997766a306f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    s.put(4,4,t0);
    s.retire();
}
void op_LEA_d7305c7721e4857f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    s.put(8,4,t0);
    s.retire();
}
void op_LEA_d8c7a75bfc2ecb8b(Client& m,u32 pc) {
    Step s(m,pc,7);
    s.put(16,4,s.reg(16,4));
    s.retire();
}
void op_MOVSS_dd04227a319a8f5e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(s.reg(24,4),p0,32),4)));
    s.retire();
    m.xmm[0]=loaded;
}
void op_MOV_d160081d10ce0f5c(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
    s.put(8,4,t0);
    s.retire();
}
void op_MOV_d54a056f93ba8540(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(0,4,t1);
    s.retire();
}
void op_MOV_d8ba007e8196e72d(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(8,4),4);
    s.put(8,4,t0);
    s.retire();
}
void op_MOV_da480d475e6ba46a(Client& m,u32 pc) {
    Step s(m,pc,2);
    s.put(0,4,s.reg(20,4));
    s.retire();
}
void op_MOV_dd153e6db88888fd(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(12,1);
    s.store(t0,1,t1);
    s.retire();
}
void op_MULSS_d316ab3db281e797(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    sse32::mem(m,s,pc,sse32::Op::mul,1,u32(p0+s.reg(28,4)));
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
void op_ADD_e8f867913b4b4a4e(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,carry(s.reg(0,4),s.reg(0,4),32));
    s.set_flag(516,((s.reg(0,4)^s.reg(0,4)^(s.reg(0,4)+s.reg(0,4)))>>4)&1);
    s.set_flag(523,scarry(s.reg(0,4),s.reg(0,4),32));
    s.put(0,4,add(s.reg(0,4),s.reg(0,4),32));
    s.set_flag(519,sless(s.reg(0,4),p0,32));
    s.set_flag(518,equal(s.reg(0,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.retire();
}
void op_FADDP_e889f5a7d738523f(Client& m,u32 pc) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).binary(Insn{pc,2},0,1,pcode::FpOp::add,1,0,false,true);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FADD_eea34a17f7defa40(Client& m,u32 pc,Word p0) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,2},0,3,2,1,u32(p0+s.reg(8,4)),4,pcode::FpOp::add,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
bool op_JP_ed1382f196b32aa0(Client& m,u32 pc) {
    Step s(m,pc,2);
    const bool taken=s.flag(514)!=0;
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
void op_MOV_e28d5275cc42dd1f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    s.store(p0,4,s.reg(4,4));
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
void op_MOV_ea6f8054ff81a5da(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(28,4,t1);
    s.retire();
}
void op_MOV_ea7001012054b933(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(28,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(0,4,t3);
    s.retire();
}
void op_NEG_e1fd48858f487103(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,not_equal(s.reg(0,4),p0,32));
    s.set_flag(516,((p0^s.reg(0,4)^(p0-s.reg(0,4)))>>4)&1);
    s.set_flag(523,sborrow(p0,s.reg(0,4),32));
    s.put(0,4,negate(s.reg(0,4),32));
    s.set_flag(519,sless(s.reg(0,4),p0,32));
    s.set_flag(518,equal(s.reg(0,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.retire();
}
void op_SBB_edc4dc293d41a473(Client& m,u32 pc) {
    Step s(m,pc,2);
    carry_reg<Carry::subtract,4>(s,0,s.reg(0,4));
    s.retire();
}
void op_TEST_ee65da633b626277(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    [[maybe_unused]] const Word t2=bit_and(s.reg(1,1),p1,8);
    s.set_flag(519,sless(t2,p0,8));
    s.set_flag(518,equal(t2,p0,8));
    [[maybe_unused]] const Word t5=bit_and(t2,p2,8);
    [[maybe_unused]] const Word t6=popcount(t5,8);
    [[maybe_unused]] const Word t7=bit_and(t6,p3,8);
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
void op_ADD_f60ca16884b3e32f(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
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
    [[maybe_unused]] const Word t10=bit_and(t9,p3,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
void op_CMP_f873eabc3686b2f5(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(28,4);
    s.set_flag(512,less(s.reg(20,4),t0,32));
    s.set_flag(516,((s.reg(20,4)^t0^(s.reg(20,4)-t0))>>4)&1);
    s.set_flag(523,sborrow(s.reg(20,4),t0,32));
    [[maybe_unused]] const Word t3=sub(s.reg(20,4),t0,32);
    s.set_flag(519,sless(t3,p0,32));
    s.set_flag(518,equal(t3,p0,32));
    [[maybe_unused]] const Word t6=bit_and(t3,p1,32);
    [[maybe_unused]] const Word t7=popcount(t6,32);
    [[maybe_unused]] const Word t8=bit_and(t7,p2,8);
    s.set_flag(514,equal(t8,p0,8));
    s.retire();
}
void op_CMP_fac15c3088ec03fa(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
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
void op_FLD_f2d8f19974761969(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    const Status status=m.x87.with_memory(m.ram).fld_m32(Insn{pc,6},0,10,10,u32(p0));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_LEA_f7ef102bc6eeb276(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    s.put(4,4,t0);
    s.retire();
}
void op_MOV_f23f56247146a8fe(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(8,4,t1);
    s.retire();
}
void op_MOV_f2bc3a3e3916e669(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(8,4),p0,32);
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
void op_MOV_fb3f089cf68d6a54(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(4,4,t1);
    s.retire();
}
void op_MOV_fc4adcc45953c92a(Client& m,u32 pc) {
    Step s(m,pc,2);
    s.put(4,4,s.reg(24,4));
    s.retire();
}
void op_MOV_fdf2aa2635598b86(Client& m,u32 pc,Word p0) {
    Step s(m,pc,2);
    s.put(12,1,p0);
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
