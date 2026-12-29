#include "repe_cmpsb.hpp"
#include "string_step.hpp"
#include "service.hpp"
#include "text_calls.hpp"
namespace whole {
void op_ADD_550b8d89abd783d6(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_ADD_94e7023b1925d6ff(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_ADD_dd995dc59bd2daeb(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_CMP_105c7b89c3812938(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_CMP_1862b5c6bcf903c7(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_FLDZ_435f850761dbc3a5(Client& m,u32 pc);
void op_FLD_f2d8f19974761969(Client& m,u32 pc,Word p0);
void op_FSTP_9bde7409f91b7f41(Client& m,u32 pc,Word p0);
void op_FST_68c91f1707302094(Client& m,u32 pc,Word p0);
bool op_JA_188fd9b28d02ef9b(Client& m,u32 pc);
bool op_JA_a99a7ce0a4a8e40b(Client& m,u32 pc);
bool op_JL_b9a283ed618e58f8(Client& m,u32 pc);
bool op_JMP_7ecfd8300118249e(Client& m,u32 pc);
bool op_JNZ_5ccbdc67fb56dacb(Client& m,u32 pc);
bool op_JZ_e0d8aa90cf1c04fd(Client& m,u32 pc);
void op_LEA_036c36cbb24f9bf6(Client& m,u32 pc,Word p0);
void op_LEA_1a8adf9ad45408c8(Client& m,u32 pc,Word p0);
void op_LEA_2d8411013a7e72a3(Client& m,u32 pc,Word p0);
void op_LEA_527d6763605e57c2(Client& m,u32 pc,Word p0);
void op_LEA_d62fc997766a306f(Client& m,u32 pc,Word p0);
void op_LEA_d7305c7721e4857f(Client& m,u32 pc,Word p0);
void op_LEA_e10cfacf0e642459(Client& m,u32 pc,Word p0);
void op_MOV_1ed520081b9bb20d(Client& m,u32 pc);
void op_MOV_3adca3e79f96a7a9(Client& m,u32 pc,Word p0);
void op_MOV_46a8cf8eab3aa2eb(Client& m,u32 pc,Word p0);
void op_MOV_718efa4a1b08d311(Client& m,u32 pc);
void op_MOV_761ebe1786ca85de(Client& m,u32 pc,Word p0);
void op_MOV_92c101bcda0d9013(Client& m,u32 pc);
void op_MOV_b7bd14c75f7c388e(Client& m,u32 pc,Word p0);
void op_MOV_e24d225846b2c7da(Client& m,u32 pc,Word p0,Word p1);
void op_MOV_f417114c8e63454e(Client& m,u32 pc,Word p0);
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
void op_SUB_63d014e01d912413(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_TEST_c2261b5cf518534a(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_0614199b9892816d(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_9432f76ef7cde200(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_988346022badd88f(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_d9ea3496ba8ea4db(Client& m,u32 pc,Word p0,Word p1,Word p2);
Transfer orphan_00431f50([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x431f50:
// guest 0x431f50 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x431f50,0x4u);
case 0x431f54:
// guest 0x431f54 size=3 ops=9 kind=native
op_SUB_63d014e01d912413(m,0x431f54,0x18u,0x0u,0xffu,0x1u);
case 0x431f57:
// guest 0x431f57 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x431f57,0x0u,0xffu,0x1u);
case 0x431f59:
// guest 0x431f59 size=1 ops=3 kind=native
op_PUSH_24b1b73aeb72c5ef(m,0x431f59,0x4u);
case 0x431f5a:
// guest 0x431f5a size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x431f5a,0x4u);
case 0x431f5b:
// guest 0x431f5b size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x431f5b,0x4u);
case 0x431f5c:
// guest 0x431f5c size=2 ops=1 kind=branch
return branch(0x0,0x431f63,0x431f5e,op_JZ_e0d8aa90cf1c04fd(m,0x431f5c));
case 0x431f5e:
// guest 0x431f5e size=3 ops=2 kind=native
op_LEA_036c36cbb24f9bf6(m,0x431f5e,0xfffffffcu);
case 0x431f61:
// guest 0x431f61 size=2 ops=1 kind=branch
return branch(0x0,0x431f65,0x431f63,op_JMP_7ecfd8300118249e(m,0x431f61));
case 0x431f63:
// guest 0x431f63 size=2 ops=9 kind=native
op_XOR_9432f76ef7cde200(m,0x431f63,0x0u,0xffu,0x1u);
case 0x431f65:
// guest 0x431f65 size=4 ops=3 kind=native
op_MOV_b7bd14c75f7c388e(m,0x431f65,0x2cu);
case 0x431f69:
// guest 0x431f69 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x431f69,0x4u);
case 0x431f6a:
// guest 0x431f6a size=5 ops=3 kind=stop
return stop(0x431f6a,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4398959,4]]],["CALL",null,[["ram",7208480,4]]]]
case 0x431f6f:
// guest 0x431f6f size=2 ops=1 kind=native
op_MOV_92c101bcda0d9013(m,0x431f6f);
case 0x431f71:
// guest 0x431f71 size=3 ops=2 kind=native
op_LEA_1a8adf9ad45408c8(m,0x431f71,0xffffffffu);
case 0x431f74:
// guest 0x431f74 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x431f74,0x4u,0x0u,0xffu,0x1u);
case 0x431f77:
// guest 0x431f77 size=3 ops=10 kind=native
op_CMP_1862b5c6bcf903c7(m,0x431f77,0x1u,0x0u,0xffu);
case 0x431f7a:
// guest 0x431f7a size=6 ops=3 kind=branch
return branch(0x0,0x43200a,0x431f80,op_JA_188fd9b28d02ef9b(m,0x431f7a));
case 0x431f80:
// guest 0x431f80 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x431f80,0x8a8744u,0x4u);
case 0x431f85:
// guest 0x431f85 size=4 ops=2 kind=native
op_LEA_2d8411013a7e72a3(m,0x431f85,0x1cu);
case 0x431f89:
// guest 0x431f89 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x431f89,0x4u);
case 0x431f8a:
// guest 0x431f8a size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x431f8a,0x0u,0x4u);
case 0x431f8c:
// guest 0x431f8c size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x431f8c,0x4u);
case 0x431f8d:
// guest 0x431f8d size=5 ops=3 kind=stop
return stop(0x431f8d,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4398994,4]]],["CALL",null,[["ram",7208544,4]]]]
case 0x431f92:
// guest 0x431f92 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x431f92,0x8u,0x0u,0xffu,0x1u);
case 0x431f95:
// guest 0x431f95 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x431f95,0x4u);
case 0x431f96:
// guest 0x431f96 size=5 ops=3 kind=stop
return stop(0x431f96,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4399003,4]]],["CALL",null,[["ram",6650032,4]]]]
case 0x431f9b:
// guest 0x431f9b size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x431f9b,0xcu,0x0u,0xffu,0x1u);
case 0x431f9e:
// guest 0x431f9e size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x431f9e,0x0u,0xffu,0x1u);
case 0x431fa0:
// guest 0x431fa0 size=2 ops=1 kind=branch
return branch(0x0,0x431fab,0x431fa2,op_JZ_e0d8aa90cf1c04fd(m,0x431fa0));
case 0x431fa2:
// guest 0x431fa2 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x431fa2,0x0u,0x4u);
case 0x431fa3:
// guest 0x431fa3 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x431fa3,0x0u,0x4u);
case 0x431fa4:
// guest 0x431fa4 size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x431fa4,0x0u,0xffu,0x1u);
case 0x431fa6:
// guest 0x431fa6 size=1 ops=4 kind=native
op_POP_8e4e1da3782a558c(m,0x431fa6,0x0u,0x4u);
case 0x431fa7:
// guest 0x431fa7 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x431fa7,0x18u,0x0u,0xffu,0x1u);
case 0x431faa:
// guest 0x431faa size=1 ops=3 kind=ret
return ret(m,0x431faa,1,0);
case 0x431fab:
// guest 0x431fab size=3 ops=10 kind=native
op_CMP_105c7b89c3812938(m,0x431fab,0x2u,0x0u,0xffu,0x1u);
case 0x431fae:
// guest 0x431fae size=6 ops=11 kind=native
op_FLD_f2d8f19974761969(m,0x431fae,0x8ab6b4u);
case 0x431fb4:
// guest 0x431fb4 size=4 ops=11 kind=native
op_FSTP_9bde7409f91b7f41(m,0x431fb4,0xcu);
case 0x431fb8:
// guest 0x431fb8 size=2 ops=10 kind=native
op_FLDZ_435f850761dbc3a5(m,0x431fb8);
case 0x431fba:
// guest 0x431fba size=4 ops=4 kind=native
op_FST_68c91f1707302094(m,0x431fba,0x10u);
case 0x431fbe:
// guest 0x431fbe size=4 ops=11 kind=native
op_FSTP_9bde7409f91b7f41(m,0x431fbe,0x14u);
case 0x431fc2:
// guest 0x431fc2 size=2 ops=2 kind=branch
return branch(0x0,0x431fe6,0x431fc4,op_JL_b9a283ed618e58f8(m,0x431fc2));
case 0x431fc4:
// guest 0x431fc4 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x431fc4,0x8a8eccu,0x4u);
case 0x431fc9:
// guest 0x431fc9 size=4 ops=2 kind=native
op_LEA_d7305c7721e4857f(m,0x431fc9,0x10u);
case 0x431fcd:
// guest 0x431fcd size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x431fcd,0x4u);
case 0x431fce:
// guest 0x431fce size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x431fce,0x1u,0x4u);
case 0x431fd0:
// guest 0x431fd0 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x431fd0,0x4u);
case 0x431fd1:
// guest 0x431fd1 size=5 ops=3 kind=stop
return stop(0x431fd1,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4399062,4]]],["CALL",null,[["ram",7208544,4]]]]
case 0x431fd6:
// guest 0x431fd6 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x431fd6,0x8u,0x0u,0xffu,0x1u);
case 0x431fd9:
// guest 0x431fd9 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x431fd9,0x4u);
case 0x431fda:
// guest 0x431fda size=5 ops=3 kind=stop
return stop(0x431fda,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4399071,4]]],["CALL",null,[["ram",6650032,4]]]]
case 0x431fdf:
// guest 0x431fdf size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x431fdf,0xcu,0x0u,0xffu,0x1u);
case 0x431fe2:
// guest 0x431fe2 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x431fe2,0x0u,0xffu,0x1u);
case 0x431fe4:
// guest 0x431fe4 size=2 ops=2 kind=branch
return branch(0x0,0x431fa2,0x431fe6,op_JNZ_5ccbdc67fb56dacb(m,0x431fe4));
case 0x431fe6:
// guest 0x431fe6 size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x431fe6,0xcu);
case 0x431fea:
// guest 0x431fea size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x431fea,0x4u);
case 0x431feb:
// guest 0x431feb size=4 ops=2 kind=native
op_LEA_2d8411013a7e72a3(m,0x431feb,0x1cu);
case 0x431fef:
// guest 0x431fef size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x431fef,0x4u);
case 0x431ff0:
// guest 0x431ff0 size=2 ops=1 kind=native
op_MOV_1ed520081b9bb20d(m,0x431ff0);
case 0x431ff2:
// guest 0x431ff2 size=5 ops=3 kind=stop
return stop(0x431ff2,"CALL","call-unresolved-entry"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4399095,4]]],["CALL",null,[["ram",4396272,4]]]]
case 0x431ff7:
// guest 0x431ff7 size=7 ops=9 kind=native
op_ADD_94e7023b1925d6ff(m,0x431ff7,0xa163b8u,0x1u,0x0u,0xffu);
case 0x431ffe:
// guest 0x431ffe size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x431ffe,0x0u,0x4u);
case 0x431fff:
// guest 0x431fff size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x431fff,0x0u,0x4u);
case 0x432000:
// guest 0x432000 size=5 ops=1 kind=native
op_MOV_46a8cf8eab3aa2eb(m,0x432000,0xa163b8u);
case 0x432005:
// guest 0x432005 size=1 ops=4 kind=native
op_POP_8e4e1da3782a558c(m,0x432005,0x0u,0x4u);
case 0x432006:
// guest 0x432006 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x432006,0x18u,0x0u,0xffu,0x1u);
case 0x432009:
// guest 0x432009 size=1 ops=3 kind=ret
return ret(m,0x432009,1,0);
case 0x43200a:
// guest 0x43200a size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x43200a,0x8ab728u,0x4u);
case 0x43200f:
// guest 0x43200f size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x43200f,0x8ab728u,0x4u);
case 0x432014:
// guest 0x432014 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x432014,0x2u,0x4u);
case 0x432016:
// guest 0x432016 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x432016,0x1u,0x4u);
case 0x432018:
// guest 0x432018 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x432018,0x8ab71cu,0x4u);
case 0x43201d:
// guest 0x43201d size=5 ops=3 kind=stop
return stop(0x43201d,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4399138,4]]],["CALL",null,[["ram",6647136,4]]]]
case 0x432022:
// guest 0x432022 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x432022,0x14u,0x0u,0xffu,0x1u);
case 0x432025:
// guest 0x432025 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x432025,0x0u,0x4u);
case 0x432026:
// guest 0x432026 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x432026,0x0u,0x4u);
case 0x432027:
// guest 0x432027 size=1 ops=4 kind=native
op_POP_8e4e1da3782a558c(m,0x432027,0x0u,0x4u);
case 0x432028:
// guest 0x432028 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x432028,0x18u,0x0u,0xffu,0x1u);
case 0x43202b:
// guest 0x43202b size=1 ops=3 kind=ret
return ret(m,0x43202b,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_00432060([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x432060:
// guest 0x432060 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x432060,0x4u);
case 0x432064:
// guest 0x432064 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x432064,0x0u,0xffu,0x1u);
case 0x432066:
// guest 0x432066 size=2 ops=1 kind=branch
return branch(0x0,0x432076,0x432068,op_JZ_e0d8aa90cf1c04fd(m,0x432066));
case 0x432068:
// guest 0x432068 size=3 ops=2 kind=native
op_LEA_d62fc997766a306f(m,0x432068,0xfffffffcu);
case 0x43206b:
// guest 0x43206b size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x43206b,0x8u);
case 0x43206f:
// guest 0x43206f size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x43206f,0x4u);
case 0x432070:
// guest 0x432070 size=5 ops=3 kind=stop
return stop(0x432070,"CALL","call-unresolved-entry"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4399221,4]]],["CALL",null,[["ram",4396336,4]]]]
case 0x432075:
// guest 0x432075 size=1 ops=3 kind=ret
return ret(m,0x432075,1,0);
case 0x432076:
// guest 0x432076 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x432076,0x8u);
case 0x43207a:
// guest 0x43207a size=2 ops=9 kind=native
op_XOR_988346022badd88f(m,0x43207a,0x0u,0xffu,0x1u);
case 0x43207c:
// guest 0x43207c size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x43207c,0x4u);
case 0x43207d:
// guest 0x43207d size=5 ops=3 kind=stop
return stop(0x43207d,"CALL","call-unresolved-entry"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4399234,4]]],["CALL",null,[["ram",4396336,4]]]]
case 0x432082:
// guest 0x432082 size=1 ops=3 kind=ret
return ret(m,0x432082,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_004320c0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x4320c0:
// guest 0x4320c0 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x4320c0,0x4u);
case 0x4320c4:
// guest 0x4320c4 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x4320c4,0x0u,0xffu,0x1u);
case 0x4320c6:
// guest 0x4320c6 size=2 ops=1 kind=branch
return branch(0x0,0x4320d6,0x4320c8,op_JZ_e0d8aa90cf1c04fd(m,0x4320c6));
case 0x4320c8:
// guest 0x4320c8 size=3 ops=2 kind=native
op_LEA_d62fc997766a306f(m,0x4320c8,0xfffffffcu);
case 0x4320cb:
// guest 0x4320cb size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x4320cb,0x8u);
case 0x4320cf:
// guest 0x4320cf size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x4320cf,0x4u);
case 0x4320d0:
// guest 0x4320d0 size=5 ops=3 kind=stop
return stop(0x4320d0,"CALL","call-unresolved-entry"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4399317,4]]],["CALL",null,[["ram",4396752,4]]]]
case 0x4320d5:
// guest 0x4320d5 size=1 ops=3 kind=ret
return ret(m,0x4320d5,1,0);
case 0x4320d6:
// guest 0x4320d6 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x4320d6,0x8u);
case 0x4320da:
// guest 0x4320da size=2 ops=9 kind=native
op_XOR_988346022badd88f(m,0x4320da,0x0u,0xffu,0x1u);
case 0x4320dc:
// guest 0x4320dc size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x4320dc,0x4u);
case 0x4320dd:
// guest 0x4320dd size=5 ops=3 kind=stop
return stop(0x4320dd,"CALL","call-unresolved-entry"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4399330,4]]],["CALL",null,[["ram",4396752,4]]]]
case 0x4320e2:
// guest 0x4320e2 size=1 ops=3 kind=ret
return ret(m,0x4320e2,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_00432120([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x432120:
// guest 0x432120 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x432120,0x4u);
case 0x432124:
// guest 0x432124 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x432124,0x0u,0xffu,0x1u);
case 0x432126:
// guest 0x432126 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x432126,0x4u);
case 0x432127:
// guest 0x432127 size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x432127,0x4u);
case 0x432128:
// guest 0x432128 size=2 ops=1 kind=branch
return branch(0x0,0x43212f,0x43212a,op_JZ_e0d8aa90cf1c04fd(m,0x432128));
case 0x43212a:
// guest 0x43212a size=3 ops=2 kind=native
op_LEA_e10cfacf0e642459(m,0x43212a,0xfffffffcu);
case 0x43212d:
// guest 0x43212d size=2 ops=1 kind=branch
return branch(0x0,0x432131,0x43212f,op_JMP_7ecfd8300118249e(m,0x43212d));
case 0x43212f:
// guest 0x43212f size=2 ops=9 kind=native
op_XOR_d9ea3496ba8ea4db(m,0x43212f,0x0u,0xffu,0x1u);
case 0x432131:
// guest 0x432131 size=4 ops=3 kind=native
op_MOV_b7bd14c75f7c388e(m,0x432131,0x10u);
case 0x432135:
// guest 0x432135 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x432135,0x4u);
case 0x432136:
// guest 0x432136 size=5 ops=3 kind=stop
return stop(0x432136,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4399419,4]]],["CALL",null,[["ram",7208480,4]]]]
case 0x43213b:
// guest 0x43213b size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x43213b,0x4u,0x0u,0xffu,0x1u);
case 0x43213e:
// guest 0x43213e size=3 ops=10 kind=native
op_CMP_1862b5c6bcf903c7(m,0x43213e,0x1u,0x0u,0xffu);
case 0x432141:
// guest 0x432141 size=2 ops=3 kind=branch
return branch(0x0,0x43218c,0x432143,op_JA_a99a7ce0a4a8e40b(m,0x432141));
case 0x432143:
// guest 0x432143 size=5 ops=3 kind=native
op_MOV_e24d225846b2c7da(m,0x432143,0xcu,0x0u);
case 0x432148:
// guest 0x432148 size=2 ops=2 kind=branch
return branch(0x0,0x432171,0x43214a,op_JL_b9a283ed618e58f8(m,0x432148));
case 0x43214a:
// guest 0x43214a size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x43214a,0x8a8e90u,0x4u);
case 0x43214f:
// guest 0x43214f size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x43214f,0x10u);
case 0x432153:
// guest 0x432153 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x432153,0x4u);
case 0x432154:
// guest 0x432154 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x432154,0x0u,0x4u);
case 0x432156:
// guest 0x432156 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x432156,0x4u);
case 0x432157:
// guest 0x432157 size=5 ops=3 kind=stop
return stop(0x432157,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4399452,4]]],["CALL",null,[["ram",7208544,4]]]]
case 0x43215c:
// guest 0x43215c size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x43215c,0x8u,0x0u,0xffu,0x1u);
case 0x43215f:
// guest 0x43215f size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x43215f,0x4u);
case 0x432160:
// guest 0x432160 size=5 ops=3 kind=stop
return stop(0x432160,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4399461,4]]],["CALL",null,[["ram",6645104,4]]]]
case 0x432165:
// guest 0x432165 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x432165,0xcu,0x0u,0xffu,0x1u);
case 0x432168:
// guest 0x432168 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x432168,0x0u,0xffu,0x1u);
case 0x43216a:
// guest 0x43216a size=2 ops=1 kind=branch
return branch(0x0,0x432171,0x43216c,op_JZ_e0d8aa90cf1c04fd(m,0x43216a));
case 0x43216c:
// guest 0x43216c size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x43216c,0x0u,0x4u);
case 0x43216d:
// guest 0x43216d size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x43216d,0x0u,0xffu,0x1u);
case 0x43216f:
// guest 0x43216f size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x43216f,0x0u,0x4u);
case 0x432170:
// guest 0x432170 size=1 ops=3 kind=ret
return ret(m,0x432170,1,0);
case 0x432171:
// guest 0x432171 size=4 ops=3 kind=native
op_MOV_761ebe1786ca85de(m,0x432171,0xcu);
case 0x432175:
// guest 0x432175 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x432175,0x4u);
case 0x432176:
// guest 0x432176 size=2 ops=1 kind=native
op_MOV_718efa4a1b08d311(m,0x432176);
case 0x432178:
// guest 0x432178 size=5 ops=3 kind=stop
return stop(0x432178,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4399485,4]]],["CALL",null,[["ram",4395920,4]]]]
case 0x43217d:
// guest 0x43217d size=7 ops=9 kind=native
op_ADD_94e7023b1925d6ff(m,0x43217d,0xa163b8u,0x1u,0x0u,0xffu);
case 0x432184:
// guest 0x432184 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x432184,0x0u,0x4u);
case 0x432185:
// guest 0x432185 size=5 ops=1 kind=native
op_MOV_46a8cf8eab3aa2eb(m,0x432185,0xa163b8u);
case 0x43218a:
// guest 0x43218a size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x43218a,0x0u,0x4u);
case 0x43218b:
// guest 0x43218b size=1 ops=3 kind=ret
return ret(m,0x43218b,1,0);
case 0x43218c:
// guest 0x43218c size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x43218c,0x8ab758u,0x4u);
case 0x432191:
// guest 0x432191 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x432191,0x1u,0x4u);
case 0x432193:
// guest 0x432193 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x432193,0x0u,0x4u);
case 0x432195:
// guest 0x432195 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x432195,0x8ab750u,0x4u);
case 0x43219a:
// guest 0x43219a size=5 ops=3 kind=stop
return stop(0x43219a,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4399519,4]]],["CALL",null,[["ram",6647136,4]]]]
case 0x43219f:
// guest 0x43219f size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x43219f,0x10u,0x0u,0xffu,0x1u);
case 0x4321a2:
// guest 0x4321a2 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x4321a2,0x0u,0x4u);
case 0x4321a3:
// guest 0x4321a3 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x4321a3,0x0u,0x4u);
case 0x4321a4:
// guest 0x4321a4 size=1 ops=3 kind=ret
return ret(m,0x4321a4,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_00435830([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x435830:
// guest 0x435830 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x435830,0x4u);
case 0x435834:
// guest 0x435834 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x435834,0x0u,0xffu,0x1u);
case 0x435836:
// guest 0x435836 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x435836,0x4u);
case 0x435837:
// guest 0x435837 size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x435837,0x4u);
case 0x435838:
// guest 0x435838 size=2 ops=1 kind=branch
return branch(0x0,0x43583f,0x43583a,op_JZ_e0d8aa90cf1c04fd(m,0x435838));
case 0x43583a:
// guest 0x43583a size=3 ops=2 kind=native
op_LEA_e10cfacf0e642459(m,0x43583a,0xfffffffcu);
case 0x43583d:
// guest 0x43583d size=2 ops=1 kind=branch
return branch(0x0,0x435841,0x43583f,op_JMP_7ecfd8300118249e(m,0x43583d));
case 0x43583f:
// guest 0x43583f size=2 ops=9 kind=native
op_XOR_d9ea3496ba8ea4db(m,0x43583f,0x0u,0xffu,0x1u);
case 0x435841:
// guest 0x435841 size=4 ops=3 kind=native
op_MOV_b7bd14c75f7c388e(m,0x435841,0x10u);
case 0x435845:
// guest 0x435845 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x435845,0x4u);
case 0x435846:
// guest 0x435846 size=5 ops=3 kind=stop
return stop(0x435846,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4413515,4]]],["CALL",null,[["ram",7208480,4]]]]
case 0x43584b:
// guest 0x43584b size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x43584b,0x4u,0x0u,0xffu,0x1u);
case 0x43584e:
// guest 0x43584e size=3 ops=9 kind=native
op_ADD_dd995dc59bd2daeb(m,0x43584e,0xffffffffu,0x0u,0xffu,0x1u);
case 0x435851:
// guest 0x435851 size=2 ops=2 kind=branch
return branch(0x0,0x435886,0x435853,op_JNZ_5ccbdc67fb56dacb(m,0x435851));
case 0x435853:
// guest 0x435853 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x435853,0x0u,0x4u);
case 0x435855:
// guest 0x435855 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x435855,0x4u);
case 0x435856:
// guest 0x435856 size=5 ops=3 kind=stop
return stop(0x435856,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4413531,4]]],["CALL",null,[["ram",7208544,4]]]]
case 0x43585b:
// guest 0x43585b size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x43585b,0x8a8744u,0x4u);
case 0x435860:
// guest 0x435860 size=4 ops=2 kind=native
op_LEA_2d8411013a7e72a3(m,0x435860,0x18u);
case 0x435864:
// guest 0x435864 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x435864,0x4u);
case 0x435865:
// guest 0x435865 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x435865,0x4u);
case 0x435866:
// guest 0x435866 size=5 ops=3 kind=stop
return stop(0x435866,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4413547,4]]],["CALL",null,[["ram",6649360,4]]]]
case 0x43586b:
// guest 0x43586b size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x43586b,0x14u,0x0u,0xffu,0x1u);
case 0x43586e:
// guest 0x43586e size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x43586e,0x0u,0xffu,0x1u);
case 0x435870:
// guest 0x435870 size=2 ops=1 kind=branch
return branch(0x0,0x435877,0x435872,op_JZ_e0d8aa90cf1c04fd(m,0x435870));
case 0x435872:
// guest 0x435872 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x435872,0x0u,0x4u);
case 0x435873:
// guest 0x435873 size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x435873,0x0u,0xffu,0x1u);
case 0x435875:
// guest 0x435875 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x435875,0x0u,0x4u);
case 0x435876:
// guest 0x435876 size=1 ops=3 kind=ret
return ret(m,0x435876,1,0);
case 0x435877:
// guest 0x435877 size=4 ops=3 kind=native
op_MOV_3adca3e79f96a7a9(m,0x435877,0xcu);
case 0x43587b:
// guest 0x43587b size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x43587b,0x4u);
case 0x43587c:
// guest 0x43587c size=2 ops=1 kind=native
op_MOV_718efa4a1b08d311(m,0x43587c);
case 0x43587e:
// guest 0x43587e size=5 ops=3 kind=stop
return stop(0x43587e,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4413571,4]]],["CALL",null,[["ram",4409536,4]]]]
case 0x435883:
// guest 0x435883 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x435883,0x0u,0x4u);
case 0x435884:
// guest 0x435884 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x435884,0x0u,0x4u);
case 0x435885:
// guest 0x435885 size=1 ops=3 kind=ret
return ret(m,0x435885,1,0);
case 0x435886:
// guest 0x435886 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x435886,0x8a8ec4u,0x4u);
case 0x43588b:
// guest 0x43588b size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x43588b,0x1u,0x4u);
case 0x43588d:
// guest 0x43588d size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x43588d,0x1u,0x4u);
case 0x43588f:
// guest 0x43588f size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x43588f,0x8aba10u,0x4u);
case 0x435894:
// guest 0x435894 size=5 ops=3 kind=stop
return stop(0x435894,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4413593,4]]],["CALL",null,[["ram",6647136,4]]]]
case 0x435899:
// guest 0x435899 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x435899,0x10u,0x0u,0xffu,0x1u);
case 0x43589c:
// guest 0x43589c size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x43589c,0x0u,0x4u);
case 0x43589d:
// guest 0x43589d size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x43589d,0x0u,0x4u);
case 0x43589e:
// guest 0x43589e size=1 ops=3 kind=ret
return ret(m,0x43589e,1,0);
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
bool op_JA_a99a7ce0a4a8e40b(Client& m,u32 pc);
void op_MOV_46a8cf8eab3aa2eb(Client& m,u32 pc,Word p0);
void op_MOV_761ebe1786ca85de(Client& m,u32 pc,Word p0);
void op_MOV_c83e06032c58640f(Client& m,u32 pc,Word p0,Word p1);
void op_MOV_f417114c8e63454e(Client& m,u32 pc,Word p0);
void op_PUSH_577c44190275928e(Client& m,u32 pc,Word p0);
void op_TEST_c2261b5cf518534a(Client& m,u32 pc,Word p0,Word p1,Word p2);
Transfer orphan_0046ac40([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x46ac40:
// guest 0x46ac40 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x46ac40,0x8u);
case 0x46ac44:
// guest 0x46ac44 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x46ac44,0x4u);
case 0x46ac45:
// guest 0x46ac45 size=5 ops=3 kind=stop
return stop(0x46ac45,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4631626,4]]],["CALL",null,[["ram",7208480,4]]]]
case 0x46ac4a:
// guest 0x46ac4a size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x46ac4a,0x4u,0x0u,0xffu,0x1u);
case 0x46ac4d:
// guest 0x46ac4d size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x46ac4d,0x0u,0xffu,0x1u);
case 0x46ac4f:
// guest 0x46ac4f size=2 ops=3 kind=branch
return branch(0x0,0x46ac67,0x46ac51,op_JA_a99a7ce0a4a8e40b(m,0x46ac4f));
case 0x46ac51:
// guest 0x46ac51 size=4 ops=3 kind=native
op_MOV_761ebe1786ca85de(m,0x46ac51,0x4u);
case 0x46ac55:
// guest 0x46ac55 size=5 ops=3 kind=stop
return stop(0x46ac55,"CALL","call-unresolved-entry"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4631642,4]]],["CALL",null,[["ram",4630624,4]]]]
case 0x46ac5a:
// guest 0x46ac5a size=7 ops=9 kind=native
op_ADD_94e7023b1925d6ff(m,0x46ac5a,0xa163b8u,0x1u,0x0u,0xffu);
case 0x46ac61:
// guest 0x46ac61 size=5 ops=1 kind=native
op_MOV_46a8cf8eab3aa2eb(m,0x46ac61,0xa163b8u);
case 0x46ac66:
// guest 0x46ac66 size=1 ops=3 kind=ret
return ret(m,0x46ac66,1,0);
case 0x46ac67:
// guest 0x46ac67 size=8 ops=3 kind=native
op_MOV_c83e06032c58640f(m,0x46ac67,0xcu,0x0u);
case 0x46ac6f:
// guest 0x46ac6f size=8 ops=3 kind=native
op_MOV_c83e06032c58640f(m,0x46ac6f,0x8u,0x0u);
case 0x46ac77:
// guest 0x46ac77 size=8 ops=3 kind=native
op_MOV_c83e06032c58640f(m,0x46ac77,0x4u,0x8af3f8u);
case 0x46ac7f:
// guest 0x46ac7f size=5 ops=1 kind=stop
return stop(0x46ac7f,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",6647136,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_0046db60([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x46db60:
// guest 0x46db60 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x46db60,0x8u);
case 0x46db64:
// guest 0x46db64 size=4 ops=3 kind=native
op_MOV_761ebe1786ca85de(m,0x46db64,0x4u);
case 0x46db68:
// guest 0x46db68 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x46db68,0x4u);
case 0x46db69:
// guest 0x46db69 size=5 ops=3 kind=stop
return stop(0x46db69,"CALL","call-unresolved-entry"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4643694,4]]],["CALL",null,[["ram",4643408,4]]]]
case 0x46db6e:
// guest 0x46db6e size=1 ops=3 kind=ret
return ret(m,0x46db6e,1,0);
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
void op_ADD_dd995dc59bd2daeb(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_CMP_729b1abc06225bb7(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
bool op_JMP_7ecfd8300118249e(Client& m,u32 pc);
bool op_JMP_ebb78690d83c3fec(Client& m,u32 pc);
bool op_JZ_e0d8aa90cf1c04fd(Client& m,u32 pc);
void op_LEA_d62fc997766a306f(Client& m,u32 pc,Word p0);
void op_MOV_014fcc9a98f4b89b(Client& m,u32 pc,Word p0);
void op_MOV_761ebe1786ca85de(Client& m,u32 pc,Word p0);
void op_MOV_c8dce02a1d1e5f00(Client& m,u32 pc,Word p0);
void op_MOV_e1e1a215a5f29170(Client& m,u32 pc);
void op_MOV_f417114c8e63454e(Client& m,u32 pc,Word p0);
void op_POP_506ef794d915a21b(Client& m,u32 pc,Word p0,Word p1);
void op_POP_9a4623f05a395531(Client& m,u32 pc,Word p0,Word p1);
void op_PUSH_345beaee86fc67fc(Client& m,u32 pc,Word p0);
void op_PUSH_a7e08b55719694fe(Client& m,u32 pc,Word p0);
void op_PUSH_d0c2eb326264bb66(Client& m,u32 pc,Word p0,Word p1);
void op_TEST_c2261b5cf518534a(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_0614199b9892816d(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_bad1329b5002a278(Client& m,u32 pc,Word p0,Word p1,Word p2);
Transfer orphan_00488b70([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x488b70:
// guest 0x488b70 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x488b70,0x4u);
case 0x488b74:
// guest 0x488b74 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x488b74,0x0u,0xffu,0x1u);
case 0x488b76:
// guest 0x488b76 size=2 ops=1 kind=branch
return branch(0x0,0x488b83,0x488b78,op_JZ_e0d8aa90cf1c04fd(m,0x488b76));
case 0x488b78:
// guest 0x488b78 size=3 ops=9 kind=native
op_ADD_dd995dc59bd2daeb(m,0x488b78,0xffffffe4u,0x0u,0xffu,0x1u);
case 0x488b7b:
// guest 0x488b7b size=3 ops=2 kind=native
op_LEA_d62fc997766a306f(m,0x488b7b,0x1cu);
case 0x488b7e:
// guest 0x488b7e size=5 ops=1 kind=branch
return branch(0x0,0x68a9b0,0x488b83,op_JMP_ebb78690d83c3fec(m,0x488b7e));
case 0x488b83:
// guest 0x488b83 size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x488b83,0x0u,0xffu,0x1u);
case 0x488b85:
// guest 0x488b85 size=3 ops=2 kind=native
op_LEA_d62fc997766a306f(m,0x488b85,0x1cu);
case 0x488b88:
// guest 0x488b88 size=5 ops=1 kind=branch
return branch(0x0,0x68a9b0,0x488b8d,op_JMP_ebb78690d83c3fec(m,0x488b88));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_0048b0f0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x48b0f0:
// guest 0x48b0f0 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x48b0f0,0x4u);
case 0x48b0f1:
// guest 0x48b0f1 size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x48b0f1,0x4u);
case 0x48b0f2:
// guest 0x48b0f2 size=4 ops=3 kind=native
op_MOV_c8dce02a1d1e5f00(m,0x48b0f2,0xcu);
case 0x48b0f6:
// guest 0x48b0f6 size=4 ops=12 kind=native
op_CMP_729b1abc06225bb7(m,0x48b0f6,0x8u,0x0u,0xffu,0x1u);
case 0x48b0fa:
// guest 0x48b0fa size=2 ops=1 kind=branch
return branch(0x0,0x48b106,0x48b0fc,op_JZ_e0d8aa90cf1c04fd(m,0x48b0fa));
case 0x48b0fc:
// guest 0x48b0fc size=5 ops=3 kind=stop
return stop(0x48b0fc,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4763905,4]]],["CALL",null,[["ram",4499824,4]]]]
case 0x48b101:
// guest 0x48b101 size=3 ops=3 kind=native
op_MOV_014fcc9a98f4b89b(m,0x48b101,0x14u);
case 0x48b104:
// guest 0x48b104 size=2 ops=1 kind=branch
return branch(0x0,0x48b108,0x48b106,op_JMP_7ecfd8300118249e(m,0x48b104));
case 0x48b106:
// guest 0x48b106 size=2 ops=9 kind=native
op_XOR_bad1329b5002a278(m,0x48b106,0x0u,0xffu,0x1u);
case 0x48b108:
// guest 0x48b108 size=4 ops=12 kind=native
op_CMP_729b1abc06225bb7(m,0x48b108,0x9u,0x0u,0xffu,0x1u);
case 0x48b10c:
// guest 0x48b10c size=2 ops=1 kind=branch
return branch(0x0,0x48b116,0x48b10e,op_JZ_e0d8aa90cf1c04fd(m,0x48b10c));
case 0x48b10e:
// guest 0x48b10e size=5 ops=3 kind=stop
return stop(0x48b10e,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4763923,4]]],["CALL",null,[["ram",4499824,4]]]]
case 0x48b113:
// guest 0x48b113 size=3 ops=13 kind=native
op_ADD_3a8b8b9c602f8fa7(m,0x48b113,0x20u,0x0u,0xffu,0x1u);
case 0x48b116:
// guest 0x48b116 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x48b116,0x0u,0x4u);
case 0x48b117:
// guest 0x48b117 size=2 ops=1 kind=native
op_MOV_e1e1a215a5f29170(m,0x48b117);
case 0x48b119:
// guest 0x48b119 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x48b119,0x0u,0x4u);
case 0x48b11a:
// guest 0x48b11a size=1 ops=3 kind=ret
return ret(m,0x48b11a,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_0048b610([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x48b610:
// guest 0x48b610 size=4 ops=3 kind=native
op_MOV_761ebe1786ca85de(m,0x48b610,0x4u);
case 0x48b614:
// guest 0x48b614 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x48b614,0x48ae50u,0x4u);
case 0x48b619:
// guest 0x48b619 size=5 ops=3 kind=stop
return stop(0x48b619,"CALL","call-unresolved-entry"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4765214,4]]],["CALL",null,[["ram",4764704,4]]]]
case 0x48b61e:
// guest 0x48b61e size=1 ops=3 kind=ret
return ret(m,0x48b61e,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_0048b640([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x48b640:
// guest 0x48b640 size=4 ops=3 kind=native
op_MOV_761ebe1786ca85de(m,0x48b640,0x4u);
case 0x48b644:
// guest 0x48b644 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x48b644,0x6d6430u,0x4u);
case 0x48b649:
// guest 0x48b649 size=5 ops=3 kind=stop
return stop(0x48b649,"CALL","call-unresolved-entry"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4765262,4]]],["CALL",null,[["ram",4764704,4]]]]
case 0x48b64e:
// guest 0x48b64e size=1 ops=3 kind=ret
return ret(m,0x48b64e,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_0048b670([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x48b670:
// guest 0x48b670 size=4 ops=3 kind=native
op_MOV_761ebe1786ca85de(m,0x48b670,0x4u);
case 0x48b674:
// guest 0x48b674 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x48b674,0x48ae60u,0x4u);
case 0x48b679:
// guest 0x48b679 size=5 ops=3 kind=stop
return stop(0x48b679,"CALL","call-unresolved-entry"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4765310,4]]],["CALL",null,[["ram",4764704,4]]]]
case 0x48b67e:
// guest 0x48b67e size=1 ops=3 kind=ret
return ret(m,0x48b67e,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_0048c1b0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x48c1b0:
// guest 0x48c1b0 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x48c1b0,0x4u);
case 0x48c1b4:
// guest 0x48c1b4 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x48c1b4,0x0u,0xffu,0x1u);
case 0x48c1b6:
// guest 0x48c1b6 size=2 ops=1 kind=branch
return branch(0x0,0x48c1c3,0x48c1b8,op_JZ_e0d8aa90cf1c04fd(m,0x48c1b6));
case 0x48c1b8:
// guest 0x48c1b8 size=3 ops=9 kind=native
op_ADD_dd995dc59bd2daeb(m,0x48c1b8,0xfffffff8u,0x0u,0xffu,0x1u);
case 0x48c1bb:
// guest 0x48c1bb size=3 ops=2 kind=native
op_LEA_d62fc997766a306f(m,0x48c1bb,0x8u);
case 0x48c1be:
// guest 0x48c1be size=5 ops=1 kind=branch
return branch(0x0,0x68a9b0,0x48c1c3,op_JMP_ebb78690d83c3fec(m,0x48c1be));
case 0x48c1c3:
// guest 0x48c1c3 size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x48c1c3,0x0u,0xffu,0x1u);
case 0x48c1c5:
// guest 0x48c1c5 size=3 ops=2 kind=native
op_LEA_d62fc997766a306f(m,0x48c1c5,0x8u);
case 0x48c1c8:
// guest 0x48c1c8 size=5 ops=1 kind=branch
return branch(0x0,0x68a9b0,0x48c1cd,op_JMP_ebb78690d83c3fec(m,0x48c1c8));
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
void op_ADD_dd995dc59bd2daeb(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_CMP_1862b5c6bcf903c7(Client& m,u32 pc,Word p0,Word p1,Word p2);
bool op_JA_a99a7ce0a4a8e40b(Client& m,u32 pc);
bool op_JL_b9a283ed618e58f8(Client& m,u32 pc);
bool op_JNZ_5ccbdc67fb56dacb(Client& m,u32 pc);
bool op_JZ_e0d8aa90cf1c04fd(Client& m,u32 pc);
void op_LEA_527d6763605e57c2(Client& m,u32 pc,Word p0);
void op_MOV_3adca3e79f96a7a9(Client& m,u32 pc,Word p0);
void op_MOV_46a8cf8eab3aa2eb(Client& m,u32 pc,Word p0);
void op_MOV_761ebe1786ca85de(Client& m,u32 pc,Word p0);
void op_MOV_8ba9c4bb9bb9e75e(Client& m,u32 pc,Word p0);
void op_MOV_8be12c9a46170648(Client& m,u32 pc,Word p0);
void op_MOV_b7bd14c75f7c388e(Client& m,u32 pc,Word p0);
void op_MOV_c83e06032c58640f(Client& m,u32 pc,Word p0,Word p1);
void op_MOV_e24d225846b2c7da(Client& m,u32 pc,Word p0,Word p1);
void op_MOV_f417114c8e63454e(Client& m,u32 pc,Word p0);
void op_POP_14fcfe732448b21f(Client& m,u32 pc,Word p0,Word p1);
void op_POP_506ef794d915a21b(Client& m,u32 pc,Word p0,Word p1);
void op_PUSH_28a7df0b9706372b(Client& m,u32 pc,Word p0,Word p1);
void op_PUSH_577c44190275928e(Client& m,u32 pc,Word p0);
void op_PUSH_8c8b9ac7ec8fb54c(Client& m,u32 pc,Word p0);
void op_PUSH_90fe3d9afa1051a6(Client& m,u32 pc,Word p0);
void op_PUSH_a7e08b55719694fe(Client& m,u32 pc,Word p0);
void op_PUSH_d0c2eb326264bb66(Client& m,u32 pc,Word p0,Word p1);
void op_SETNZ_4ec6c5ddd01d0ec7(Client& m,u32 pc);
void op_SHL_2f676db7c8df5398(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_TEST_5eb6e693cd8e0fab(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_TEST_c2261b5cf518534a(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_TEST_d17b2a8dc538d099(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_XOR_0614199b9892816d(Client& m,u32 pc,Word p0,Word p1,Word p2);
Transfer orphan_00497a40([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x497a40:
// guest 0x497a40 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x497a40,0x8u);
case 0x497a44:
// guest 0x497a44 size=4 ops=3 kind=native
op_MOV_761ebe1786ca85de(m,0x497a44,0x4u);
case 0x497a48:
// guest 0x497a48 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x497a48,0x4u);
case 0x497a49:
// guest 0x497a49 size=5 ops=3 kind=stop
return stop(0x497a49,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4815438,4]]],["CALL",null,[["ram",4812160,4]]]]
case 0x497a4e:
// guest 0x497a4e size=1 ops=3 kind=ret
return ret(m,0x497a4e,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_004983c0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x4983c0:
// guest 0x4983c0 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x4983c0,0x4u);
case 0x4983c1:
// guest 0x4983c1 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x4983c1,0x4u);
case 0x4983c2:
// guest 0x4983c2 size=4 ops=3 kind=native
op_MOV_b7bd14c75f7c388e(m,0x4983c2,0x10u);
case 0x4983c6:
// guest 0x4983c6 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x4983c6,0x4u);
case 0x4983c7:
// guest 0x4983c7 size=5 ops=3 kind=stop
return stop(0x4983c7,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4817868,4]]],["CALL",null,[["ram",7208480,4]]]]
case 0x4983cc:
// guest 0x4983cc size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x4983cc,0x4u,0x0u,0xffu,0x1u);
case 0x4983cf:
// guest 0x4983cf size=3 ops=9 kind=native
op_ADD_dd995dc59bd2daeb(m,0x4983cf,0xffffffffu,0x0u,0xffu,0x1u);
case 0x4983d2:
// guest 0x4983d2 size=2 ops=2 kind=branch
return branch(0x0,0x49842f,0x4983d4,op_JNZ_5ccbdc67fb56dacb(m,0x4983d2));
case 0x4983d4:
// guest 0x4983d4 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x4983d4,0x8a8744u,0x4u);
case 0x4983d9:
// guest 0x4983d9 size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x4983d9,0x8u);
case 0x4983dd:
// guest 0x4983dd size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x4983dd,0x4u);
case 0x4983de:
// guest 0x4983de size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x4983de,0x0u,0x4u);
case 0x4983e0:
// guest 0x4983e0 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x4983e0,0x4u);
case 0x4983e1:
// guest 0x4983e1 size=8 ops=3 kind=native
op_MOV_c83e06032c58640f(m,0x4983e1,0x14u,0x0u);
case 0x4983e9:
// guest 0x4983e9 size=5 ops=3 kind=stop
return stop(0x4983e9,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4817902,4]]],["CALL",null,[["ram",7208544,4]]]]
case 0x4983ee:
// guest 0x4983ee size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x4983ee,0x8u,0x0u,0xffu,0x1u);
case 0x4983f1:
// guest 0x4983f1 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x4983f1,0x4u);
case 0x4983f2:
// guest 0x4983f2 size=5 ops=3 kind=stop
return stop(0x4983f2,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4817911,4]]],["CALL",null,[["ram",6649360,4]]]]
case 0x4983f7:
// guest 0x4983f7 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x4983f7,0xcu,0x0u,0xffu,0x1u);
case 0x4983fa:
// guest 0x4983fa size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x4983fa,0x0u,0xffu,0x1u);
case 0x4983fc:
// guest 0x4983fc size=2 ops=1 kind=branch
return branch(0x0,0x498403,0x4983fe,op_JZ_e0d8aa90cf1c04fd(m,0x4983fc));
case 0x4983fe:
// guest 0x4983fe size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x4983fe,0x0u,0xffu,0x1u);
case 0x498400:
// guest 0x498400 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x498400,0x0u,0x4u);
case 0x498401:
// guest 0x498401 size=1 ops=4 kind=native
op_POP_14fcfe732448b21f(m,0x498401,0x0u,0x4u);
case 0x498402:
// guest 0x498402 size=1 ops=3 kind=ret
return ret(m,0x498402,1,0);
case 0x498403:
// guest 0x498403 size=4 ops=3 kind=native
op_MOV_761ebe1786ca85de(m,0x498403,0x4u);
case 0x498407:
// guest 0x498407 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x498407,0xcu);
case 0x49840b:
// guest 0x49840b size=5 ops=1 kind=native
op_MOV_8be12c9a46170648(m,0x49840b,0x1u);
case 0x498410:
// guest 0x498410 size=2 ops=41 kind=native
op_SHL_2f676db7c8df5398(m,0x498410,0x1fu,0x0u,0x1u,0xffu);
case 0x498412:
// guest 0x498412 size=6 ops=11 kind=native
op_TEST_d17b2a8dc538d099(m,0x498412,0xacu,0x0u,0xffu,0x1u);
case 0x498418:
// guest 0x498418 size=3 ops=2 kind=native
op_SETNZ_4ec6c5ddd01d0ec7(m,0x498418);
case 0x49841b:
// guest 0x49841b size=4 ops=3 kind=native
op_MOV_8ba9c4bb9bb9e75e(m,0x49841b,0xcu);
case 0x49841f:
// guest 0x49841f size=4 ops=3 kind=native
op_MOV_3adca3e79f96a7a9(m,0x49841f,0xcu);
case 0x498423:
// guest 0x498423 size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x498423,0x4u);
case 0x498424:
// guest 0x498424 size=5 ops=3 kind=stop
return stop(0x498424,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4817961,4]]],["CALL",null,[["ram",6646736,4]]]]
case 0x498429:
// guest 0x498429 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x498429,0x4u,0x0u,0xffu,0x1u);
case 0x49842c:
// guest 0x49842c size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x49842c,0x0u,0x4u);
case 0x49842d:
// guest 0x49842d size=1 ops=4 kind=native
op_POP_14fcfe732448b21f(m,0x49842d,0x0u,0x4u);
case 0x49842e:
// guest 0x49842e size=1 ops=3 kind=ret
return ret(m,0x49842e,1,0);
case 0x49842f:
// guest 0x49842f size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x49842f,0x8b26a4u,0x4u);
case 0x498434:
// guest 0x498434 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x498434,0x1u,0x4u);
case 0x498436:
// guest 0x498436 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x498436,0x1u,0x4u);
case 0x498438:
// guest 0x498438 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x498438,0x8b2694u,0x4u);
case 0x49843d:
// guest 0x49843d size=5 ops=3 kind=stop
return stop(0x49843d,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4817986,4]]],["CALL",null,[["ram",6647136,4]]]]
case 0x498442:
// guest 0x498442 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x498442,0x10u,0x0u,0xffu,0x1u);
case 0x498445:
// guest 0x498445 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x498445,0x0u,0x4u);
case 0x498446:
// guest 0x498446 size=1 ops=4 kind=native
op_POP_14fcfe732448b21f(m,0x498446,0x0u,0x4u);
case 0x498447:
// guest 0x498447 size=1 ops=3 kind=ret
return ret(m,0x498447,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_00498470([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x498470:
// guest 0x498470 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x498470,0x4u);
case 0x498471:
// guest 0x498471 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x498471,0x4u);
case 0x498472:
// guest 0x498472 size=4 ops=3 kind=native
op_MOV_b7bd14c75f7c388e(m,0x498472,0x10u);
case 0x498476:
// guest 0x498476 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x498476,0x4u);
case 0x498477:
// guest 0x498477 size=5 ops=3 kind=stop
return stop(0x498477,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4818044,4]]],["CALL",null,[["ram",7208480,4]]]]
case 0x49847c:
// guest 0x49847c size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x49847c,0x4u,0x0u,0xffu,0x1u);
case 0x49847f:
// guest 0x49847f size=3 ops=10 kind=native
op_CMP_1862b5c6bcf903c7(m,0x49847f,0x1u,0x0u,0xffu);
case 0x498482:
// guest 0x498482 size=2 ops=3 kind=branch
return branch(0x0,0x4984d3,0x498484,op_JA_a99a7ce0a4a8e40b(m,0x498482));
case 0x498484:
// guest 0x498484 size=5 ops=3 kind=native
op_MOV_e24d225846b2c7da(m,0x498484,0x4u,0x1u);
case 0x498489:
// guest 0x498489 size=2 ops=2 kind=branch
return branch(0x0,0x4984b2,0x49848b,op_JL_b9a283ed618e58f8(m,0x498489));
case 0x49848b:
// guest 0x49848b size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x49848b,0x8a8e90u,0x4u);
case 0x498490:
// guest 0x498490 size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x498490,0x8u);
case 0x498494:
// guest 0x498494 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x498494,0x4u);
case 0x498495:
// guest 0x498495 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x498495,0x0u,0x4u);
case 0x498497:
// guest 0x498497 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x498497,0x4u);
case 0x498498:
// guest 0x498498 size=5 ops=3 kind=stop
return stop(0x498498,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4818077,4]]],["CALL",null,[["ram",7208544,4]]]]
case 0x49849d:
// guest 0x49849d size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x49849d,0x8u,0x0u,0xffu,0x1u);
case 0x4984a0:
// guest 0x4984a0 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x4984a0,0x4u);
case 0x4984a1:
// guest 0x4984a1 size=5 ops=3 kind=stop
return stop(0x4984a1,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4818086,4]]],["CALL",null,[["ram",6645104,4]]]]
case 0x4984a6:
// guest 0x4984a6 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x4984a6,0xcu,0x0u,0xffu,0x1u);
case 0x4984a9:
// guest 0x4984a9 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x4984a9,0x0u,0xffu,0x1u);
case 0x4984ab:
// guest 0x4984ab size=2 ops=1 kind=branch
return branch(0x0,0x4984b2,0x4984ad,op_JZ_e0d8aa90cf1c04fd(m,0x4984ab));
case 0x4984ad:
// guest 0x4984ad size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x4984ad,0x0u,0xffu,0x1u);
case 0x4984af:
// guest 0x4984af size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x4984af,0x0u,0x4u);
case 0x4984b0:
// guest 0x4984b0 size=1 ops=4 kind=native
op_POP_14fcfe732448b21f(m,0x4984b0,0x0u,0x4u);
case 0x4984b1:
// guest 0x4984b1 size=1 ops=3 kind=ret
return ret(m,0x4984b1,1,0);
case 0x4984b2:
// guest 0x4984b2 size=4 ops=3 kind=native
op_MOV_761ebe1786ca85de(m,0x4984b2,0x4u);
case 0x4984b6:
// guest 0x4984b6 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x4984b6,0x4u);
case 0x4984b7:
// guest 0x4984b7 size=4 ops=3 kind=native
op_MOV_761ebe1786ca85de(m,0x4984b7,0x10u);
case 0x4984bb:
// guest 0x4984bb size=5 ops=3 kind=stop
return stop(0x4984bb,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4818112,4]]],["CALL",null,[["ram",4816432,4]]]]
case 0x4984c0:
// guest 0x4984c0 size=2 ops=9 kind=native
op_TEST_5eb6e693cd8e0fab(m,0x4984c0,0x0u,0xffu,0x1u);
case 0x4984c2:
// guest 0x4984c2 size=2 ops=1 kind=branch
return branch(0x0,0x4984ad,0x4984c4,op_JZ_e0d8aa90cf1c04fd(m,0x4984c2));
case 0x4984c4:
// guest 0x4984c4 size=7 ops=9 kind=native
op_ADD_94e7023b1925d6ff(m,0x4984c4,0xa163b8u,0x1u,0x0u,0xffu);
case 0x4984cb:
// guest 0x4984cb size=5 ops=1 kind=native
op_MOV_46a8cf8eab3aa2eb(m,0x4984cb,0xa163b8u);
case 0x4984d0:
// guest 0x4984d0 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x4984d0,0x0u,0x4u);
case 0x4984d1:
// guest 0x4984d1 size=1 ops=4 kind=native
op_POP_14fcfe732448b21f(m,0x4984d1,0x0u,0x4u);
case 0x4984d2:
// guest 0x4984d2 size=1 ops=3 kind=ret
return ret(m,0x4984d2,1,0);
case 0x4984d3:
// guest 0x4984d3 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x4984d3,0x8ab758u,0x4u);
case 0x4984d8:
// guest 0x4984d8 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x4984d8,0x1u,0x4u);
case 0x4984da:
// guest 0x4984da size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x4984da,0x0u,0x4u);
case 0x4984dc:
// guest 0x4984dc size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x4984dc,0x8b26bcu,0x4u);
case 0x4984e1:
// guest 0x4984e1 size=5 ops=3 kind=stop
return stop(0x4984e1,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4818150,4]]],["CALL",null,[["ram",6647136,4]]]]
case 0x4984e6:
// guest 0x4984e6 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x4984e6,0x10u,0x0u,0xffu,0x1u);
case 0x4984e9:
// guest 0x4984e9 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x4984e9,0x0u,0x4u);
case 0x4984ea:
// guest 0x4984ea size=1 ops=4 kind=native
op_POP_14fcfe732448b21f(m,0x4984ea,0x0u,0x4u);
case 0x4984eb:
// guest 0x4984eb size=1 ops=3 kind=ret
return ret(m,0x4984eb,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_0049bc30([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x49bc30:
// guest 0x49bc30 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x49bc30,0x8u);
case 0x49bc34:
// guest 0x49bc34 size=4 ops=3 kind=native
op_MOV_761ebe1786ca85de(m,0x49bc34,0x4u);
case 0x49bc38:
// guest 0x49bc38 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x49bc38,0x4u);
case 0x49bc39:
// guest 0x49bc39 size=5 ops=3 kind=stop
return stop(0x49bc39,"CALL","call-unresolved-entry"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4832318,4]]],["CALL",null,[["ram",4829104,4]]]]
case 0x49bc3e:
// guest 0x49bc3e size=1 ops=3 kind=ret
return ret(m,0x49bc3e,1,0);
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
void op_CMP_6d3bd5973e0c776a(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_FLD_d09435a409ee067d(Client& m,u32 pc,Word p0);
void op_FSTP_ae7a99f6f92ef4c8(Client& m,u32 pc,Word p0);
void op_FSTP_d79379de3bd4c701(Client& m,u32 pc,Word p0);
bool op_JA_a99a7ce0a4a8e40b(Client& m,u32 pc);
bool op_JL_b9a283ed618e58f8(Client& m,u32 pc);
bool op_JMP_7ecfd8300118249e(Client& m,u32 pc);
bool op_JZ_e0d8aa90cf1c04fd(Client& m,u32 pc);
void op_LEA_527d6763605e57c2(Client& m,u32 pc,Word p0);
void op_LEA_e10cfacf0e642459(Client& m,u32 pc,Word p0);
void op_MOV_46a8cf8eab3aa2eb(Client& m,u32 pc,Word p0);
void op_MOV_718efa4a1b08d311(Client& m,u32 pc);
void op_MOV_7931f75821570157(Client& m,u32 pc);
void op_MOV_a47e4656c51ba617(Client& m,u32 pc,Word p0);
void op_MOV_be397d12f478d22f(Client& m,u32 pc);
void op_MOV_e1cb3f41e32d91f2(Client& m,u32 pc);
void op_MOV_f417114c8e63454e(Client& m,u32 pc,Word p0);
void op_POP_506ef794d915a21b(Client& m,u32 pc,Word p0,Word p1);
void op_POP_8e4e1da3782a558c(Client& m,u32 pc,Word p0,Word p1);
void op_POP_9a4623f05a395531(Client& m,u32 pc,Word p0,Word p1);
void op_PUSH_24b1b73aeb72c5ef(Client& m,u32 pc,Word p0);
void op_PUSH_28a7df0b9706372b(Client& m,u32 pc,Word p0,Word p1);
void op_PUSH_345beaee86fc67fc(Client& m,u32 pc,Word p0);
void op_PUSH_577c44190275928e(Client& m,u32 pc,Word p0);
void op_PUSH_a7e08b55719694fe(Client& m,u32 pc,Word p0);
void op_PUSH_d0c2eb326264bb66(Client& m,u32 pc,Word p0,Word p1);
void op_SUB_63d014e01d912413(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_TEST_c2261b5cf518534a(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_0614199b9892816d(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_d9ea3496ba8ea4db(Client& m,u32 pc,Word p0,Word p1,Word p2);
Transfer orphan_004a18c0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x4a18c0:
// guest 0x4a18c0 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x4a18c0,0x4u);
case 0x4a18c4:
// guest 0x4a18c4 size=3 ops=9 kind=native
op_SUB_63d014e01d912413(m,0x4a18c4,0x8u,0x0u,0xffu,0x1u);
case 0x4a18c7:
// guest 0x4a18c7 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x4a18c7,0x0u,0xffu,0x1u);
case 0x4a18c9:
// guest 0x4a18c9 size=1 ops=3 kind=native
op_PUSH_24b1b73aeb72c5ef(m,0x4a18c9,0x4u);
case 0x4a18ca:
// guest 0x4a18ca size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x4a18ca,0x4u);
case 0x4a18cb:
// guest 0x4a18cb size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x4a18cb,0x4u);
case 0x4a18cc:
// guest 0x4a18cc size=2 ops=1 kind=branch
return branch(0x0,0x4a18d3,0x4a18ce,op_JZ_e0d8aa90cf1c04fd(m,0x4a18cc));
case 0x4a18ce:
// guest 0x4a18ce size=3 ops=2 kind=native
op_LEA_e10cfacf0e642459(m,0x4a18ce,0xfffffffcu);
case 0x4a18d1:
// guest 0x4a18d1 size=2 ops=1 kind=branch
return branch(0x0,0x4a18d5,0x4a18d3,op_JMP_7ecfd8300118249e(m,0x4a18d1));
case 0x4a18d3:
// guest 0x4a18d3 size=2 ops=9 kind=native
op_XOR_d9ea3496ba8ea4db(m,0x4a18d3,0x0u,0xffu,0x1u);
case 0x4a18d5:
// guest 0x4a18d5 size=4 ops=3 kind=native
op_MOV_a47e4656c51ba617(m,0x4a18d5,0x1cu);
case 0x4a18d9:
// guest 0x4a18d9 size=1 ops=3 kind=native
op_PUSH_24b1b73aeb72c5ef(m,0x4a18d9,0x4u);
case 0x4a18da:
// guest 0x4a18da size=5 ops=3 kind=stop
return stop(0x4a18da,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4856031,4]]],["CALL",null,[["ram",7208480,4]]]]
case 0x4a18df:
// guest 0x4a18df size=2 ops=1 kind=native
op_MOV_e1cb3f41e32d91f2(m,0x4a18df);
case 0x4a18e1:
// guest 0x4a18e1 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x4a18e1,0x4u,0x0u,0xffu,0x1u);
case 0x4a18e4:
// guest 0x4a18e4 size=3 ops=10 kind=native
op_CMP_6d3bd5973e0c776a(m,0x4a18e4,0x1u,0x0u,0xffu);
case 0x4a18e7:
// guest 0x4a18e7 size=2 ops=3 kind=branch
return branch(0x0,0x4a1947,0x4a18e9,op_JA_a99a7ce0a4a8e40b(m,0x4a18e7));
case 0x4a18e9:
// guest 0x4a18e9 size=5 ops=3 kind=stop
return stop(0x4a18e9,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4856046,4]]],["CALL",null,[["ram",4324384,4]]]]
case 0x4a18ee:
// guest 0x4a18ee size=4 ops=11 kind=native
op_FSTP_ae7a99f6f92ef4c8(m,0x4a18ee,0xcu);
case 0x4a18f2:
// guest 0x4a18f2 size=3 ops=10 kind=native
op_CMP_6d3bd5973e0c776a(m,0x4a18f2,0x1u,0x0u,0xffu);
case 0x4a18f5:
// guest 0x4a18f5 size=2 ops=2 kind=branch
return branch(0x0,0x4a1922,0x4a18f7,op_JL_b9a283ed618e58f8(m,0x4a18f5));
case 0x4a18f7:
// guest 0x4a18f7 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x4a18f7,0x8a8e90u,0x4u);
case 0x4a18fc:
// guest 0x4a18fc size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x4a18fc,0x10u);
case 0x4a1900:
// guest 0x4a1900 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x4a1900,0x4u);
case 0x4a1901:
// guest 0x4a1901 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x4a1901,0x0u,0x4u);
case 0x4a1903:
// guest 0x4a1903 size=1 ops=3 kind=native
op_PUSH_24b1b73aeb72c5ef(m,0x4a1903,0x4u);
case 0x4a1904:
// guest 0x4a1904 size=5 ops=3 kind=stop
return stop(0x4a1904,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4856073,4]]],["CALL",null,[["ram",7208544,4]]]]
case 0x4a1909:
// guest 0x4a1909 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x4a1909,0x8u,0x0u,0xffu,0x1u);
case 0x4a190c:
// guest 0x4a190c size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x4a190c,0x4u);
case 0x4a190d:
// guest 0x4a190d size=5 ops=3 kind=stop
return stop(0x4a190d,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4856082,4]]],["CALL",null,[["ram",6646144,4]]]]
case 0x4a1912:
// guest 0x4a1912 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x4a1912,0xcu,0x0u,0xffu,0x1u);
case 0x4a1915:
// guest 0x4a1915 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x4a1915,0x0u,0xffu,0x1u);
case 0x4a1917:
// guest 0x4a1917 size=2 ops=1 kind=branch
return branch(0x0,0x4a1922,0x4a1919,op_JZ_e0d8aa90cf1c04fd(m,0x4a1917));
case 0x4a1919:
// guest 0x4a1919 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x4a1919,0x0u,0x4u);
case 0x4a191a:
// guest 0x4a191a size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x4a191a,0x0u,0x4u);
case 0x4a191b:
// guest 0x4a191b size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x4a191b,0x0u,0xffu,0x1u);
case 0x4a191d:
// guest 0x4a191d size=1 ops=4 kind=native
op_POP_8e4e1da3782a558c(m,0x4a191d,0x0u,0x4u);
case 0x4a191e:
// guest 0x4a191e size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x4a191e,0x8u,0x0u,0xffu,0x1u);
case 0x4a1921:
// guest 0x4a1921 size=1 ops=3 kind=ret
return ret(m,0x4a1921,1,0);
case 0x4a1922:
// guest 0x4a1922 size=2 ops=2 kind=native
op_MOV_7931f75821570157(m,0x4a1922);
case 0x4a1924:
// guest 0x4a1924 size=4 ops=13 kind=native
op_FLD_d09435a409ee067d(m,0x4a1924,0xcu);
case 0x4a1928:
// guest 0x4a1928 size=2 ops=2 kind=native
op_MOV_be397d12f478d22f(m,0x4a1928);
case 0x4a192a:
// guest 0x4a192a size=3 ops=9 kind=native
op_SUB_63d014e01d912413(m,0x4a192a,0x8u,0x0u,0xffu,0x1u);
case 0x4a192d:
// guest 0x4a192d size=2 ops=1 kind=native
op_MOV_718efa4a1b08d311(m,0x4a192d);
case 0x4a192f:
// guest 0x4a192f size=3 ops=10 kind=native
op_FSTP_d79379de3bd4c701(m,0x4a192f,0x0u);
case 0x4a1932:
// guest 0x4a1932 size=2 ops=4 kind=stop
return stop(0x4a1932,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",0,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4856116,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x4a1934:
// guest 0x4a1934 size=7 ops=9 kind=native
op_ADD_94e7023b1925d6ff(m,0x4a1934,0xa163b8u,0x1u,0x0u,0xffu);
case 0x4a193b:
// guest 0x4a193b size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x4a193b,0x0u,0x4u);
case 0x4a193c:
// guest 0x4a193c size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x4a193c,0x0u,0x4u);
case 0x4a193d:
// guest 0x4a193d size=5 ops=1 kind=native
op_MOV_46a8cf8eab3aa2eb(m,0x4a193d,0xa163b8u);
case 0x4a1942:
// guest 0x4a1942 size=1 ops=4 kind=native
op_POP_8e4e1da3782a558c(m,0x4a1942,0x0u,0x4u);
case 0x4a1943:
// guest 0x4a1943 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x4a1943,0x8u,0x0u,0xffu,0x1u);
case 0x4a1946:
// guest 0x4a1946 size=1 ops=3 kind=ret
return ret(m,0x4a1946,1,0);
case 0x4a1947:
// guest 0x4a1947 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x4a1947,0x8b30e8u,0x4u);
case 0x4a194c:
// guest 0x4a194c size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x4a194c,0x1u,0x4u);
case 0x4a194e:
// guest 0x4a194e size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x4a194e,0x0u,0x4u);
case 0x4a1950:
// guest 0x4a1950 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x4a1950,0x8b30e0u,0x4u);
case 0x4a1955:
// guest 0x4a1955 size=5 ops=3 kind=stop
return stop(0x4a1955,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",4856154,4]]],["CALL",null,[["ram",6647136,4]]]]
case 0x4a195a:
// guest 0x4a195a size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x4a195a,0x10u,0x0u,0xffu,0x1u);
case 0x4a195d:
// guest 0x4a195d size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x4a195d,0x0u,0x4u);
case 0x4a195e:
// guest 0x4a195e size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x4a195e,0x0u,0x4u);
case 0x4a195f:
// guest 0x4a195f size=1 ops=4 kind=native
op_POP_8e4e1da3782a558c(m,0x4a195f,0x0u,0x4u);
case 0x4a1960:
// guest 0x4a1960 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x4a1960,0x8u,0x0u,0xffu,0x1u);
case 0x4a1963:
// guest 0x4a1963 size=1 ops=3 kind=ret
return ret(m,0x4a1963,1,0);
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
void op_ADD_dd995dc59bd2daeb(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_CMP_105c7b89c3812938(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_CMP_1862b5c6bcf903c7(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_FLD_851fb6d8c9d54586(Client& m,u32 pc,Word p0);
void op_FSTP_226493a4fbf806de(Client& m,u32 pc,Word p0);
bool op_JA_188fd9b28d02ef9b(Client& m,u32 pc);
bool op_JA_a99a7ce0a4a8e40b(Client& m,u32 pc);
bool op_JL_b9a283ed618e58f8(Client& m,u32 pc);
bool op_JMP_7ecfd8300118249e(Client& m,u32 pc);
bool op_JNZ_2df0f7a9aa93404c(Client& m,u32 pc);
bool op_JNZ_5ccbdc67fb56dacb(Client& m,u32 pc);
bool op_JZ_e0d8aa90cf1c04fd(Client& m,u32 pc);
void op_LEA_036c36cbb24f9bf6(Client& m,u32 pc,Word p0);
void op_LEA_1a8adf9ad45408c8(Client& m,u32 pc,Word p0);
void op_LEA_2d8411013a7e72a3(Client& m,u32 pc,Word p0);
void op_LEA_38244633287bb972(Client& m,u32 pc,Word p0);
void op_LEA_527d6763605e57c2(Client& m,u32 pc,Word p0);
void op_LEA_d62fc997766a306f(Client& m,u32 pc,Word p0);
void op_LEA_d7305c7721e4857f(Client& m,u32 pc,Word p0);
void op_LEA_e10cfacf0e642459(Client& m,u32 pc,Word p0);
void op_MOVSS_a23e2f41873b9020(Client& m,u32 pc,Word p0);
void op_MOVSS_cb6f937608f54e81(Client& m,u32 pc,Word p0);
void op_MOV_1ed520081b9bb20d(Client& m,u32 pc);
void op_MOV_3adca3e79f96a7a9(Client& m,u32 pc,Word p0);
void op_MOV_46a8cf8eab3aa2eb(Client& m,u32 pc,Word p0);
void op_MOV_718efa4a1b08d311(Client& m,u32 pc);
void op_MOV_92c101bcda0d9013(Client& m,u32 pc);
void op_MOV_b7bd14c75f7c388e(Client& m,u32 pc,Word p0);
void op_MOV_c83e06032c58640f(Client& m,u32 pc,Word p0,Word p1);
void op_MOV_e24d225846b2c7da(Client& m,u32 pc,Word p0,Word p1);
void op_MOV_f417114c8e63454e(Client& m,u32 pc,Word p0);
void op_MOV_fc4adcc45953c92a(Client& m,u32 pc);
void op_POP_14fcfe732448b21f(Client& m,u32 pc,Word p0,Word p1);
void op_POP_506ef794d915a21b(Client& m,u32 pc,Word p0,Word p1);
void op_POP_8e4e1da3782a558c(Client& m,u32 pc,Word p0,Word p1);
void op_POP_9a4623f05a395531(Client& m,u32 pc,Word p0,Word p1);
void op_PUSH_24b1b73aeb72c5ef(Client& m,u32 pc,Word p0);
void op_PUSH_28a7df0b9706372b(Client& m,u32 pc,Word p0,Word p1);
void op_PUSH_31da19997186bf0e(Client& m,u32 pc,Word p0);
void op_PUSH_345beaee86fc67fc(Client& m,u32 pc,Word p0);
void op_PUSH_577c44190275928e(Client& m,u32 pc,Word p0);
void op_PUSH_8c8b9ac7ec8fb54c(Client& m,u32 pc,Word p0);
void op_PUSH_90fe3d9afa1051a6(Client& m,u32 pc,Word p0);
void op_PUSH_a7e08b55719694fe(Client& m,u32 pc,Word p0);
void op_PUSH_d0c2eb326264bb66(Client& m,u32 pc,Word p0,Word p1);
void op_SUB_63d014e01d912413(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_TEST_c2261b5cf518534a(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XORPS_8b948ec4388f172c(Client& m,u32 pc);
void op_XOR_0614199b9892816d(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_9432f76ef7cde200(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_988346022badd88f(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_bad1329b5002a278(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_d9ea3496ba8ea4db(Client& m,u32 pc,Word p0,Word p1,Word p2);
Transfer orphan_00529380([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x529380:
// guest 0x529380 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x529380,0x4u);
case 0x529384:
// guest 0x529384 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x529384,0x0u,0xffu,0x1u);
case 0x529386:
// guest 0x529386 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x529386,0x4u);
case 0x529387:
// guest 0x529387 size=2 ops=1 kind=branch
return branch(0x0,0x52938e,0x529389,op_JZ_e0d8aa90cf1c04fd(m,0x529387));
case 0x529389:
// guest 0x529389 size=3 ops=2 kind=native
op_LEA_38244633287bb972(m,0x529389,0xfffffffcu);
case 0x52938c:
// guest 0x52938c size=2 ops=1 kind=branch
return branch(0x0,0x529390,0x52938e,op_JMP_7ecfd8300118249e(m,0x52938c));
case 0x52938e:
// guest 0x52938e size=2 ops=9 kind=native
op_XOR_bad1329b5002a278(m,0x52938e,0x0u,0xffu,0x1u);
case 0x529390:
// guest 0x529390 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x529390,0xcu);
case 0x529394:
// guest 0x529394 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x529394,0x4u);
case 0x529395:
// guest 0x529395 size=5 ops=3 kind=stop
return stop(0x529395,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5411738,4]]],["CALL",null,[["ram",7208480,4]]]]
case 0x52939a:
// guest 0x52939a size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x52939a,0x4u,0x0u,0xffu,0x1u);
case 0x52939d:
// guest 0x52939d size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x52939d,0x0u,0xffu,0x1u);
case 0x52939f:
// guest 0x52939f size=2 ops=3 kind=branch
return branch(0x0,0x5293b6,0x5293a1,op_JA_a99a7ce0a4a8e40b(m,0x52939f));
case 0x5293a1:
// guest 0x5293a1 size=2 ops=1 kind=native
op_MOV_fc4adcc45953c92a(m,0x5293a1);
case 0x5293a3:
// guest 0x5293a3 size=5 ops=3 kind=stop
return stop(0x5293a3,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5411752,4]]],["CALL",null,[["ram",5408528,4]]]]
case 0x5293a8:
// guest 0x5293a8 size=7 ops=9 kind=native
op_ADD_94e7023b1925d6ff(m,0x5293a8,0xa163b8u,0x1u,0x0u,0xffu);
case 0x5293af:
// guest 0x5293af size=5 ops=1 kind=native
op_MOV_46a8cf8eab3aa2eb(m,0x5293af,0xa163b8u);
case 0x5293b4:
// guest 0x5293b4 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x5293b4,0x0u,0x4u);
case 0x5293b5:
// guest 0x5293b5 size=1 ops=3 kind=ret
return ret(m,0x5293b5,1,0);
case 0x5293b6:
// guest 0x5293b6 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x5293b6,0x0u,0x4u);
case 0x5293b7:
// guest 0x5293b7 size=8 ops=3 kind=native
op_MOV_c83e06032c58640f(m,0x5293b7,0xcu,0x0u);
case 0x5293bf:
// guest 0x5293bf size=8 ops=3 kind=native
op_MOV_c83e06032c58640f(m,0x5293bf,0x8u,0x0u);
case 0x5293c7:
// guest 0x5293c7 size=8 ops=3 kind=native
op_MOV_c83e06032c58640f(m,0x5293c7,0x4u,0x8ba870u);
case 0x5293cf:
// guest 0x5293cf size=5 ops=1 kind=stop
return stop(0x5293cf,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",6647136,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_00529410([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x529410:
// guest 0x529410 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x529410,0x4u);
case 0x529414:
// guest 0x529414 size=3 ops=9 kind=native
op_SUB_63d014e01d912413(m,0x529414,0x18u,0x0u,0xffu,0x1u);
case 0x529417:
// guest 0x529417 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x529417,0x0u,0xffu,0x1u);
case 0x529419:
// guest 0x529419 size=1 ops=3 kind=native
op_PUSH_24b1b73aeb72c5ef(m,0x529419,0x4u);
case 0x52941a:
// guest 0x52941a size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x52941a,0x4u);
case 0x52941b:
// guest 0x52941b size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x52941b,0x4u);
case 0x52941c:
// guest 0x52941c size=2 ops=1 kind=branch
return branch(0x0,0x529423,0x52941e,op_JZ_e0d8aa90cf1c04fd(m,0x52941c));
case 0x52941e:
// guest 0x52941e size=3 ops=2 kind=native
op_LEA_036c36cbb24f9bf6(m,0x52941e,0xfffffffcu);
case 0x529421:
// guest 0x529421 size=2 ops=1 kind=branch
return branch(0x0,0x529425,0x529423,op_JMP_7ecfd8300118249e(m,0x529421));
case 0x529423:
// guest 0x529423 size=2 ops=9 kind=native
op_XOR_9432f76ef7cde200(m,0x529423,0x0u,0xffu,0x1u);
case 0x529425:
// guest 0x529425 size=4 ops=3 kind=native
op_MOV_b7bd14c75f7c388e(m,0x529425,0x2cu);
case 0x529429:
// guest 0x529429 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x529429,0x4u);
case 0x52942a:
// guest 0x52942a size=5 ops=3 kind=stop
return stop(0x52942a,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5411887,4]]],["CALL",null,[["ram",7208480,4]]]]
case 0x52942f:
// guest 0x52942f size=2 ops=1 kind=native
op_MOV_92c101bcda0d9013(m,0x52942f);
case 0x529431:
// guest 0x529431 size=3 ops=2 kind=native
op_LEA_1a8adf9ad45408c8(m,0x529431,0xfffffffeu);
case 0x529434:
// guest 0x529434 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x529434,0x4u,0x0u,0xffu,0x1u);
case 0x529437:
// guest 0x529437 size=3 ops=10 kind=native
op_CMP_1862b5c6bcf903c7(m,0x529437,0x1u,0x0u,0xffu);
case 0x52943a:
// guest 0x52943a size=6 ops=3 kind=branch
return branch(0x0,0x5294fe,0x529440,op_JA_188fd9b28d02ef9b(m,0x52943a));
case 0x529440:
// guest 0x529440 size=3 ops=4 kind=native
op_XORPS_8b948ec4388f172c(m,0x529440);
case 0x529443:
// guest 0x529443 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x529443,0x8a8744u,0x4u);
case 0x529448:
// guest 0x529448 size=4 ops=2 kind=native
op_LEA_2d8411013a7e72a3(m,0x529448,0x2cu);
case 0x52944c:
// guest 0x52944c size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x52944c,0x4u);
case 0x52944d:
// guest 0x52944d size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x52944d,0x0u,0x4u);
case 0x52944f:
// guest 0x52944f size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x52944f,0x4u);
case 0x529450:
// guest 0x529450 size=6 ops=3 kind=native
op_MOVSS_a23e2f41873b9020(m,0x529450,0x38u);
case 0x529456:
// guest 0x529456 size=5 ops=3 kind=stop
return stop(0x529456,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5411931,4]]],["CALL",null,[["ram",7208544,4]]]]
case 0x52945b:
// guest 0x52945b size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x52945b,0x8u,0x0u,0xffu,0x1u);
case 0x52945e:
// guest 0x52945e size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x52945e,0x4u);
case 0x52945f:
// guest 0x52945f size=5 ops=3 kind=stop
return stop(0x52945f,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5411940,4]]],["CALL",null,[["ram",6649808,4]]]]
case 0x529464:
// guest 0x529464 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x529464,0xcu,0x0u,0xffu,0x1u);
case 0x529467:
// guest 0x529467 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x529467,0x0u,0xffu,0x1u);
case 0x529469:
// guest 0x529469 size=2 ops=1 kind=branch
return branch(0x0,0x529474,0x52946b,op_JZ_e0d8aa90cf1c04fd(m,0x529469));
case 0x52946b:
// guest 0x52946b size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x52946b,0x0u,0x4u);
case 0x52946c:
// guest 0x52946c size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x52946c,0x0u,0x4u);
case 0x52946d:
// guest 0x52946d size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x52946d,0x0u,0xffu,0x1u);
case 0x52946f:
// guest 0x52946f size=1 ops=4 kind=native
op_POP_8e4e1da3782a558c(m,0x52946f,0x0u,0x4u);
case 0x529470:
// guest 0x529470 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x529470,0x18u,0x0u,0xffu,0x1u);
case 0x529473:
// guest 0x529473 size=1 ops=3 kind=ret
return ret(m,0x529473,1,0);
case 0x529474:
// guest 0x529474 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x529474,0x8abf54u,0x4u);
case 0x529479:
// guest 0x529479 size=4 ops=2 kind=native
op_LEA_d7305c7721e4857f(m,0x529479,0x1cu);
case 0x52947d:
// guest 0x52947d size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x52947d,0x4u);
case 0x52947e:
// guest 0x52947e size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x52947e,0x1u,0x4u);
case 0x529480:
// guest 0x529480 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x529480,0x4u);
case 0x529481:
// guest 0x529481 size=5 ops=3 kind=stop
return stop(0x529481,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5411974,4]]],["CALL",null,[["ram",7208544,4]]]]
case 0x529486:
// guest 0x529486 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x529486,0x8u,0x0u,0xffu,0x1u);
case 0x529489:
// guest 0x529489 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x529489,0x4u);
case 0x52948a:
// guest 0x52948a size=5 ops=3 kind=stop
return stop(0x52948a,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5411983,4]]],["CALL",null,[["ram",6650032,4]]]]
case 0x52948f:
// guest 0x52948f size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x52948f,0xcu,0x0u,0xffu,0x1u);
case 0x529492:
// guest 0x529492 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x529492,0x0u,0xffu,0x1u);
case 0x529494:
// guest 0x529494 size=2 ops=2 kind=branch
return branch(0x0,0x52946b,0x529496,op_JNZ_5ccbdc67fb56dacb(m,0x529494));
case 0x529496:
// guest 0x529496 size=3 ops=10 kind=native
op_CMP_105c7b89c3812938(m,0x529496,0x3u,0x0u,0xffu,0x1u);
case 0x529499:
// guest 0x529499 size=3 ops=4 kind=native
op_XORPS_8b948ec4388f172c(m,0x529499);
case 0x52949c:
// guest 0x52949c size=6 ops=3 kind=native
op_MOVSS_a23e2f41873b9020(m,0x52949c,0xcu);
case 0x5294a2:
// guest 0x5294a2 size=6 ops=3 kind=native
op_MOVSS_a23e2f41873b9020(m,0x5294a2,0x10u);
case 0x5294a8:
// guest 0x5294a8 size=6 ops=3 kind=native
op_MOVSS_a23e2f41873b9020(m,0x5294a8,0x14u);
case 0x5294ae:
// guest 0x5294ae size=2 ops=2 kind=branch
return branch(0x0,0x5294d2,0x5294b0,op_JL_b9a283ed618e58f8(m,0x5294ae));
case 0x5294b0:
// guest 0x5294b0 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x5294b0,0x8b1664u,0x4u);
case 0x5294b5:
// guest 0x5294b5 size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x5294b5,0x10u);
case 0x5294b9:
// guest 0x5294b9 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x5294b9,0x4u);
case 0x5294ba:
// guest 0x5294ba size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x5294ba,0x2u,0x4u);
case 0x5294bc:
// guest 0x5294bc size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x5294bc,0x4u);
case 0x5294bd:
// guest 0x5294bd size=5 ops=3 kind=stop
return stop(0x5294bd,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5412034,4]]],["CALL",null,[["ram",7208544,4]]]]
case 0x5294c2:
// guest 0x5294c2 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x5294c2,0x8u,0x0u,0xffu,0x1u);
case 0x5294c5:
// guest 0x5294c5 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x5294c5,0x4u);
case 0x5294c6:
// guest 0x5294c6 size=5 ops=3 kind=stop
return stop(0x5294c6,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5412043,4]]],["CALL",null,[["ram",6650032,4]]]]
case 0x5294cb:
// guest 0x5294cb size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x5294cb,0xcu,0x0u,0xffu,0x1u);
case 0x5294ce:
// guest 0x5294ce size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x5294ce,0x0u,0xffu,0x1u);
case 0x5294d0:
// guest 0x5294d0 size=2 ops=2 kind=branch
return branch(0x0,0x52946b,0x5294d2,op_JNZ_5ccbdc67fb56dacb(m,0x5294d0));
case 0x5294d2:
// guest 0x5294d2 size=4 ops=13 kind=native
op_FLD_851fb6d8c9d54586(m,0x5294d2,0x28u);
case 0x5294d6:
// guest 0x5294d6 size=4 ops=2 kind=native
op_LEA_2d8411013a7e72a3(m,0x5294d6,0xcu);
case 0x5294da:
// guest 0x5294da size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x5294da,0x4u);
case 0x5294db:
// guest 0x5294db size=4 ops=2 kind=native
op_LEA_d7305c7721e4857f(m,0x5294db,0x1cu);
case 0x5294df:
// guest 0x5294df size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x5294df,0x4u);
case 0x5294e0:
// guest 0x5294e0 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x5294e0,0x4u);
case 0x5294e1:
// guest 0x5294e1 size=2 ops=1 kind=native
op_MOV_1ed520081b9bb20d(m,0x5294e1);
case 0x5294e3:
// guest 0x5294e3 size=3 ops=10 kind=native
op_FSTP_226493a4fbf806de(m,0x5294e3,0x0u);
case 0x5294e6:
// guest 0x5294e6 size=5 ops=3 kind=stop
return stop(0x5294e6,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5412075,4]]],["CALL",null,[["ram",5408656,4]]]]
case 0x5294eb:
// guest 0x5294eb size=7 ops=9 kind=native
op_ADD_94e7023b1925d6ff(m,0x5294eb,0xa163b8u,0x1u,0x0u,0xffu);
case 0x5294f2:
// guest 0x5294f2 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x5294f2,0x0u,0x4u);
case 0x5294f3:
// guest 0x5294f3 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x5294f3,0x0u,0x4u);
case 0x5294f4:
// guest 0x5294f4 size=5 ops=1 kind=native
op_MOV_46a8cf8eab3aa2eb(m,0x5294f4,0xa163b8u);
case 0x5294f9:
// guest 0x5294f9 size=1 ops=4 kind=native
op_POP_8e4e1da3782a558c(m,0x5294f9,0x0u,0x4u);
case 0x5294fa:
// guest 0x5294fa size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x5294fa,0x18u,0x0u,0xffu,0x1u);
case 0x5294fd:
// guest 0x5294fd size=1 ops=3 kind=ret
return ret(m,0x5294fd,1,0);
case 0x5294fe:
// guest 0x5294fe size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x5294fe,0x8ab728u,0x4u);
case 0x529503:
// guest 0x529503 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x529503,0x8ab728u,0x4u);
case 0x529508:
// guest 0x529508 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x529508,0x8abab8u,0x4u);
case 0x52950d:
// guest 0x52950d size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x52950d,0x3u,0x4u);
case 0x52950f:
// guest 0x52950f size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x52950f,0x2u,0x4u);
case 0x529511:
// guest 0x529511 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x529511,0x8ba88cu,0x4u);
case 0x529516:
// guest 0x529516 size=5 ops=3 kind=stop
return stop(0x529516,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5412123,4]]],["CALL",null,[["ram",6647136,4]]]]
case 0x52951b:
// guest 0x52951b size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x52951b,0x18u,0x0u,0xffu,0x1u);
case 0x52951e:
// guest 0x52951e size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x52951e,0x0u,0x4u);
case 0x52951f:
// guest 0x52951f size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x52951f,0x0u,0x4u);
case 0x529520:
// guest 0x529520 size=1 ops=4 kind=native
op_POP_8e4e1da3782a558c(m,0x529520,0x0u,0x4u);
case 0x529521:
// guest 0x529521 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x529521,0x18u,0x0u,0xffu,0x1u);
case 0x529524:
// guest 0x529524 size=1 ops=3 kind=ret
return ret(m,0x529524,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_00529560([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x529560:
// guest 0x529560 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x529560,0x4u);
case 0x529564:
// guest 0x529564 size=3 ops=9 kind=native
op_SUB_63d014e01d912413(m,0x529564,0x24u,0x0u,0xffu,0x1u);
case 0x529567:
// guest 0x529567 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x529567,0x0u,0xffu,0x1u);
case 0x529569:
// guest 0x529569 size=1 ops=3 kind=native
op_PUSH_24b1b73aeb72c5ef(m,0x529569,0x4u);
case 0x52956a:
// guest 0x52956a size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x52956a,0x4u);
case 0x52956b:
// guest 0x52956b size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x52956b,0x4u);
case 0x52956c:
// guest 0x52956c size=2 ops=1 kind=branch
return branch(0x0,0x529573,0x52956e,op_JZ_e0d8aa90cf1c04fd(m,0x52956c));
case 0x52956e:
// guest 0x52956e size=3 ops=2 kind=native
op_LEA_036c36cbb24f9bf6(m,0x52956e,0xfffffffcu);
case 0x529571:
// guest 0x529571 size=2 ops=1 kind=branch
return branch(0x0,0x529575,0x529573,op_JMP_7ecfd8300118249e(m,0x529571));
case 0x529573:
// guest 0x529573 size=2 ops=9 kind=native
op_XOR_9432f76ef7cde200(m,0x529573,0x0u,0xffu,0x1u);
case 0x529575:
// guest 0x529575 size=4 ops=3 kind=native
op_MOV_b7bd14c75f7c388e(m,0x529575,0x38u);
case 0x529579:
// guest 0x529579 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x529579,0x4u);
case 0x52957a:
// guest 0x52957a size=5 ops=3 kind=stop
return stop(0x52957a,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5412223,4]]],["CALL",null,[["ram",7208480,4]]]]
case 0x52957f:
// guest 0x52957f size=2 ops=1 kind=native
op_MOV_92c101bcda0d9013(m,0x52957f);
case 0x529581:
// guest 0x529581 size=3 ops=2 kind=native
op_LEA_1a8adf9ad45408c8(m,0x529581,0xfffffffdu);
case 0x529584:
// guest 0x529584 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x529584,0x4u,0x0u,0xffu,0x1u);
case 0x529587:
// guest 0x529587 size=3 ops=10 kind=native
op_CMP_1862b5c6bcf903c7(m,0x529587,0x1u,0x0u,0xffu);
case 0x52958a:
// guest 0x52958a size=6 ops=3 kind=branch
return branch(0x0,0x529659,0x529590,op_JA_188fd9b28d02ef9b(m,0x52958a));
case 0x529590:
// guest 0x529590 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x529590,0x8a8744u,0x4u);
case 0x529595:
// guest 0x529595 size=4 ops=2 kind=native
op_LEA_2d8411013a7e72a3(m,0x529595,0x28u);
case 0x529599:
// guest 0x529599 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x529599,0x4u);
case 0x52959a:
// guest 0x52959a size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x52959a,0x0u,0x4u);
case 0x52959c:
// guest 0x52959c size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x52959c,0x4u);
case 0x52959d:
// guest 0x52959d size=5 ops=3 kind=stop
return stop(0x52959d,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5412258,4]]],["CALL",null,[["ram",7208544,4]]]]
case 0x5295a2:
// guest 0x5295a2 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x5295a2,0x8u,0x0u,0xffu,0x1u);
case 0x5295a5:
// guest 0x5295a5 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x5295a5,0x4u);
case 0x5295a6:
// guest 0x5295a6 size=5 ops=3 kind=stop
return stop(0x5295a6,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5412267,4]]],["CALL",null,[["ram",6650032,4]]]]
case 0x5295ab:
// guest 0x5295ab size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x5295ab,0xcu,0x0u,0xffu,0x1u);
case 0x5295ae:
// guest 0x5295ae size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x5295ae,0x0u,0xffu,0x1u);
case 0x5295b0:
// guest 0x5295b0 size=2 ops=1 kind=branch
return branch(0x0,0x5295bb,0x5295b2,op_JZ_e0d8aa90cf1c04fd(m,0x5295b0));
case 0x5295b2:
// guest 0x5295b2 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x5295b2,0x0u,0x4u);
case 0x5295b3:
// guest 0x5295b3 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x5295b3,0x0u,0x4u);
case 0x5295b4:
// guest 0x5295b4 size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x5295b4,0x0u,0xffu,0x1u);
case 0x5295b6:
// guest 0x5295b6 size=1 ops=4 kind=native
op_POP_8e4e1da3782a558c(m,0x5295b6,0x0u,0x4u);
case 0x5295b7:
// guest 0x5295b7 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x5295b7,0x24u,0x0u,0xffu,0x1u);
case 0x5295ba:
// guest 0x5295ba size=1 ops=3 kind=ret
return ret(m,0x5295ba,1,0);
case 0x5295bb:
// guest 0x5295bb size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x5295bb,0x8abf54u,0x4u);
case 0x5295c0:
// guest 0x5295c0 size=4 ops=2 kind=native
op_LEA_d7305c7721e4857f(m,0x5295c0,0x1cu);
case 0x5295c4:
// guest 0x5295c4 size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x5295c4,0x4u);
case 0x5295c5:
// guest 0x5295c5 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x5295c5,0x1u,0x4u);
case 0x5295c7:
// guest 0x5295c7 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x5295c7,0x4u);
case 0x5295c8:
// guest 0x5295c8 size=5 ops=3 kind=stop
return stop(0x5295c8,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5412301,4]]],["CALL",null,[["ram",7208544,4]]]]
case 0x5295cd:
// guest 0x5295cd size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x5295cd,0x8u,0x0u,0xffu,0x1u);
case 0x5295d0:
// guest 0x5295d0 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x5295d0,0x4u);
case 0x5295d1:
// guest 0x5295d1 size=5 ops=3 kind=stop
return stop(0x5295d1,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5412310,4]]],["CALL",null,[["ram",6650032,4]]]]
case 0x5295d6:
// guest 0x5295d6 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x5295d6,0xcu,0x0u,0xffu,0x1u);
case 0x5295d9:
// guest 0x5295d9 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x5295d9,0x0u,0xffu,0x1u);
case 0x5295db:
// guest 0x5295db size=2 ops=2 kind=branch
return branch(0x0,0x5295b2,0x5295dd,op_JNZ_5ccbdc67fb56dacb(m,0x5295db));
case 0x5295dd:
// guest 0x5295dd size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x5295dd,0x8abf28u,0x4u);
case 0x5295e2:
// guest 0x5295e2 size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x5295e2,0x10u);
case 0x5295e6:
// guest 0x5295e6 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x5295e6,0x4u);
case 0x5295e7:
// guest 0x5295e7 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x5295e7,0x2u,0x4u);
case 0x5295e9:
// guest 0x5295e9 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x5295e9,0x4u);
case 0x5295ea:
// guest 0x5295ea size=5 ops=3 kind=stop
return stop(0x5295ea,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5412335,4]]],["CALL",null,[["ram",7208544,4]]]]
case 0x5295ef:
// guest 0x5295ef size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x5295ef,0x8u,0x0u,0xffu,0x1u);
case 0x5295f2:
// guest 0x5295f2 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x5295f2,0x4u);
case 0x5295f3:
// guest 0x5295f3 size=5 ops=3 kind=stop
return stop(0x5295f3,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5412344,4]]],["CALL",null,[["ram",6650032,4]]]]
case 0x5295f8:
// guest 0x5295f8 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x5295f8,0xcu,0x0u,0xffu,0x1u);
case 0x5295fb:
// guest 0x5295fb size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x5295fb,0x0u,0xffu,0x1u);
case 0x5295fd:
// guest 0x5295fd size=2 ops=2 kind=branch
return branch(0x0,0x5295b2,0x5295ff,op_JNZ_5ccbdc67fb56dacb(m,0x5295fd));
case 0x5295ff:
// guest 0x5295ff size=3 ops=10 kind=native
op_CMP_105c7b89c3812938(m,0x5295ff,0x4u,0x0u,0xffu,0x1u);
case 0x529602:
// guest 0x529602 size=5 ops=3 kind=native
op_MOV_e24d225846b2c7da(m,0x529602,0x34u,0x1u);
case 0x529607:
// guest 0x529607 size=2 ops=2 kind=branch
return branch(0x0,0x52962b,0x529609,op_JL_b9a283ed618e58f8(m,0x529607));
case 0x529609:
// guest 0x529609 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x529609,0x8b33e8u,0x4u);
case 0x52960e:
// guest 0x52960e size=4 ops=2 kind=native
op_LEA_2d8411013a7e72a3(m,0x52960e,0x38u);
case 0x529612:
// guest 0x529612 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x529612,0x4u);
case 0x529613:
// guest 0x529613 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x529613,0x3u,0x4u);
case 0x529615:
// guest 0x529615 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x529615,0x4u);
case 0x529616:
// guest 0x529616 size=5 ops=3 kind=stop
return stop(0x529616,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5412379,4]]],["CALL",null,[["ram",7208544,4]]]]
case 0x52961b:
// guest 0x52961b size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x52961b,0x8u,0x0u,0xffu,0x1u);
case 0x52961e:
// guest 0x52961e size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x52961e,0x4u);
case 0x52961f:
// guest 0x52961f size=5 ops=3 kind=stop
return stop(0x52961f,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5412388,4]]],["CALL",null,[["ram",6645104,4]]]]
case 0x529624:
// guest 0x529624 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x529624,0xcu,0x0u,0xffu,0x1u);
case 0x529627:
// guest 0x529627 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x529627,0x0u,0xffu,0x1u);
case 0x529629:
// guest 0x529629 size=2 ops=2 kind=branch
return branch(0x0,0x5295b2,0x52962b,op_JNZ_5ccbdc67fb56dacb(m,0x529629));
case 0x52962b:
// guest 0x52962b size=4 ops=3 kind=native
op_MOV_3adca3e79f96a7a9(m,0x52962b,0x34u);
case 0x52962f:
// guest 0x52962f size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x52962f,0x4u);
case 0x529630:
// guest 0x529630 size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x529630,0x10u);
case 0x529634:
// guest 0x529634 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x529634,0x4u);
case 0x529635:
// guest 0x529635 size=4 ops=2 kind=native
op_LEA_2d8411013a7e72a3(m,0x529635,0x20u);
case 0x529639:
// guest 0x529639 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x529639,0x4u);
case 0x52963a:
// guest 0x52963a size=4 ops=2 kind=native
op_LEA_d7305c7721e4857f(m,0x52963a,0x30u);
case 0x52963e:
// guest 0x52963e size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x52963e,0x4u);
case 0x52963f:
// guest 0x52963f size=2 ops=1 kind=native
op_MOV_1ed520081b9bb20d(m,0x52963f);
case 0x529641:
// guest 0x529641 size=5 ops=3 kind=stop
return stop(0x529641,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5412422,4]]],["CALL",null,[["ram",5409024,4]]]]
case 0x529646:
// guest 0x529646 size=7 ops=9 kind=native
op_ADD_94e7023b1925d6ff(m,0x529646,0xa163b8u,0x1u,0x0u,0xffu);
case 0x52964d:
// guest 0x52964d size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x52964d,0x0u,0x4u);
case 0x52964e:
// guest 0x52964e size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x52964e,0x0u,0x4u);
case 0x52964f:
// guest 0x52964f size=5 ops=1 kind=native
op_MOV_46a8cf8eab3aa2eb(m,0x52964f,0xa163b8u);
case 0x529654:
// guest 0x529654 size=1 ops=4 kind=native
op_POP_8e4e1da3782a558c(m,0x529654,0x0u,0x4u);
case 0x529655:
// guest 0x529655 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x529655,0x24u,0x0u,0xffu,0x1u);
case 0x529658:
// guest 0x529658 size=1 ops=3 kind=ret
return ret(m,0x529658,1,0);
case 0x529659:
// guest 0x529659 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x529659,0x8ab758u,0x4u);
case 0x52965e:
// guest 0x52965e size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x52965e,0x8ab728u,0x4u);
case 0x529663:
// guest 0x529663 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x529663,0x8ab728u,0x4u);
case 0x529668:
// guest 0x529668 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x529668,0x8ab728u,0x4u);
case 0x52966d:
// guest 0x52966d size=2 ops=3 kind=native
op_PUSH_31da19997186bf0e(m,0x52966d,0x4u);
case 0x52966f:
// guest 0x52966f size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x52966f,0x3u,0x4u);
case 0x529671:
// guest 0x529671 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x529671,0x8ba8a0u,0x4u);
case 0x529676:
// guest 0x529676 size=5 ops=3 kind=stop
return stop(0x529676,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5412475,4]]],["CALL",null,[["ram",6647136,4]]]]
case 0x52967b:
// guest 0x52967b size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x52967b,0x1cu,0x0u,0xffu,0x1u);
case 0x52967e:
// guest 0x52967e size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x52967e,0x0u,0x4u);
case 0x52967f:
// guest 0x52967f size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x52967f,0x0u,0x4u);
case 0x529680:
// guest 0x529680 size=1 ops=4 kind=native
op_POP_8e4e1da3782a558c(m,0x529680,0x0u,0x4u);
case 0x529681:
// guest 0x529681 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x529681,0x24u,0x0u,0xffu,0x1u);
case 0x529684:
// guest 0x529684 size=1 ops=3 kind=ret
return ret(m,0x529684,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_005296c0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x5296c0:
// guest 0x5296c0 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x5296c0,0x4u);
case 0x5296c4:
// guest 0x5296c4 size=3 ops=9 kind=native
op_SUB_63d014e01d912413(m,0x5296c4,0x3cu,0x0u,0xffu,0x1u);
case 0x5296c7:
// guest 0x5296c7 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x5296c7,0x0u,0xffu,0x1u);
case 0x5296c9:
// guest 0x5296c9 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x5296c9,0x4u);
case 0x5296ca:
// guest 0x5296ca size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x5296ca,0x4u);
case 0x5296cb:
// guest 0x5296cb size=2 ops=1 kind=branch
return branch(0x0,0x5296d2,0x5296cd,op_JZ_e0d8aa90cf1c04fd(m,0x5296cb));
case 0x5296cd:
// guest 0x5296cd size=3 ops=2 kind=native
op_LEA_e10cfacf0e642459(m,0x5296cd,0xfffffffcu);
case 0x5296d0:
// guest 0x5296d0 size=2 ops=1 kind=branch
return branch(0x0,0x5296d4,0x5296d2,op_JMP_7ecfd8300118249e(m,0x5296d0));
case 0x5296d2:
// guest 0x5296d2 size=2 ops=9 kind=native
op_XOR_d9ea3496ba8ea4db(m,0x5296d2,0x0u,0xffu,0x1u);
case 0x5296d4:
// guest 0x5296d4 size=4 ops=3 kind=native
op_MOV_b7bd14c75f7c388e(m,0x5296d4,0x4cu);
case 0x5296d8:
// guest 0x5296d8 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x5296d8,0x4u);
case 0x5296d9:
// guest 0x5296d9 size=5 ops=3 kind=stop
return stop(0x5296d9,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5412574,4]]],["CALL",null,[["ram",7208480,4]]]]
case 0x5296de:
// guest 0x5296de size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x5296de,0x4u,0x0u,0xffu,0x1u);
case 0x5296e1:
// guest 0x5296e1 size=3 ops=9 kind=native
op_ADD_dd995dc59bd2daeb(m,0x5296e1,0xfffffffcu,0x0u,0xffu,0x1u);
case 0x5296e4:
// guest 0x5296e4 size=6 ops=2 kind=branch
return branch(0x0,0x5297a9,0x5296ea,op_JNZ_2df0f7a9aa93404c(m,0x5296e4));
case 0x5296ea:
// guest 0x5296ea size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x5296ea,0x8a8744u,0x4u);
case 0x5296ef:
// guest 0x5296ef size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x5296ef,0x30u);
case 0x5296f3:
// guest 0x5296f3 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x5296f3,0x4u);
case 0x5296f4:
// guest 0x5296f4 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x5296f4,0x0u,0x4u);
case 0x5296f6:
// guest 0x5296f6 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x5296f6,0x4u);
case 0x5296f7:
// guest 0x5296f7 size=5 ops=3 kind=stop
return stop(0x5296f7,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5412604,4]]],["CALL",null,[["ram",7208544,4]]]]
case 0x5296fc:
// guest 0x5296fc size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x5296fc,0x8u,0x0u,0xffu,0x1u);
case 0x5296ff:
// guest 0x5296ff size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x5296ff,0x4u);
case 0x529700:
// guest 0x529700 size=5 ops=3 kind=stop
return stop(0x529700,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5412613,4]]],["CALL",null,[["ram",6650032,4]]]]
case 0x529705:
// guest 0x529705 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x529705,0xcu,0x0u,0xffu,0x1u);
case 0x529708:
// guest 0x529708 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x529708,0x0u,0xffu,0x1u);
case 0x52970a:
// guest 0x52970a size=2 ops=1 kind=branch
return branch(0x0,0x529714,0x52970c,op_JZ_e0d8aa90cf1c04fd(m,0x52970a));
case 0x52970c:
// guest 0x52970c size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x52970c,0x0u,0x4u);
case 0x52970d:
// guest 0x52970d size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x52970d,0x0u,0xffu,0x1u);
case 0x52970f:
// guest 0x52970f size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x52970f,0x0u,0x4u);
case 0x529710:
// guest 0x529710 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x529710,0x3cu,0x0u,0xffu,0x1u);
case 0x529713:
// guest 0x529713 size=1 ops=3 kind=ret
return ret(m,0x529713,1,0);
case 0x529714:
// guest 0x529714 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x529714,0x8abf54u,0x4u);
case 0x529719:
// guest 0x529719 size=4 ops=2 kind=native
op_LEA_2d8411013a7e72a3(m,0x529719,0x24u);
case 0x52971d:
// guest 0x52971d size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x52971d,0x4u);
case 0x52971e:
// guest 0x52971e size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x52971e,0x1u,0x4u);
case 0x529720:
// guest 0x529720 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x529720,0x4u);
case 0x529721:
// guest 0x529721 size=5 ops=3 kind=stop
return stop(0x529721,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5412646,4]]],["CALL",null,[["ram",7208544,4]]]]
case 0x529726:
// guest 0x529726 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x529726,0x8u,0x0u,0xffu,0x1u);
case 0x529729:
// guest 0x529729 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x529729,0x4u);
case 0x52972a:
// guest 0x52972a size=5 ops=3 kind=stop
return stop(0x52972a,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5412655,4]]],["CALL",null,[["ram",6650032,4]]]]
case 0x52972f:
// guest 0x52972f size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x52972f,0xcu,0x0u,0xffu,0x1u);
case 0x529732:
// guest 0x529732 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x529732,0x0u,0xffu,0x1u);
case 0x529734:
// guest 0x529734 size=2 ops=2 kind=branch
return branch(0x0,0x52970c,0x529736,op_JNZ_5ccbdc67fb56dacb(m,0x529734));
case 0x529736:
// guest 0x529736 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x529736,0x8abf28u,0x4u);
case 0x52973b:
// guest 0x52973b size=4 ops=2 kind=native
op_LEA_d7305c7721e4857f(m,0x52973b,0x18u);
case 0x52973f:
// guest 0x52973f size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x52973f,0x4u);
case 0x529740:
// guest 0x529740 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x529740,0x2u,0x4u);
case 0x529742:
// guest 0x529742 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x529742,0x4u);
case 0x529743:
// guest 0x529743 size=5 ops=3 kind=stop
return stop(0x529743,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5412680,4]]],["CALL",null,[["ram",7208544,4]]]]
case 0x529748:
// guest 0x529748 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x529748,0x8u,0x0u,0xffu,0x1u);
case 0x52974b:
// guest 0x52974b size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x52974b,0x4u);
case 0x52974c:
// guest 0x52974c size=5 ops=3 kind=stop
return stop(0x52974c,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5412689,4]]],["CALL",null,[["ram",6650032,4]]]]
case 0x529751:
// guest 0x529751 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x529751,0xcu,0x0u,0xffu,0x1u);
case 0x529754:
// guest 0x529754 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x529754,0x0u,0xffu,0x1u);
case 0x529756:
// guest 0x529756 size=2 ops=2 kind=branch
return branch(0x0,0x52970c,0x529758,op_JNZ_5ccbdc67fb56dacb(m,0x529756));
case 0x529758:
// guest 0x529758 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x529758,0x8aca68u,0x4u);
case 0x52975d:
// guest 0x52975d size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x52975d,0xcu);
case 0x529761:
// guest 0x529761 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x529761,0x4u);
case 0x529762:
// guest 0x529762 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x529762,0x3u,0x4u);
case 0x529764:
// guest 0x529764 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x529764,0x4u);
case 0x529765:
// guest 0x529765 size=5 ops=3 kind=stop
return stop(0x529765,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5412714,4]]],["CALL",null,[["ram",7208544,4]]]]
case 0x52976a:
// guest 0x52976a size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x52976a,0x8u,0x0u,0xffu,0x1u);
case 0x52976d:
// guest 0x52976d size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x52976d,0x4u);
case 0x52976e:
// guest 0x52976e size=5 ops=3 kind=stop
return stop(0x52976e,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5412723,4]]],["CALL",null,[["ram",6650032,4]]]]
case 0x529773:
// guest 0x529773 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x529773,0xcu,0x0u,0xffu,0x1u);
case 0x529776:
// guest 0x529776 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x529776,0x0u,0xffu,0x1u);
case 0x529778:
// guest 0x529778 size=2 ops=2 kind=branch
return branch(0x0,0x52970c,0x52977a,op_JNZ_5ccbdc67fb56dacb(m,0x529778));
case 0x52977a:
// guest 0x52977a size=4 ops=2 kind=native
op_LEA_2d8411013a7e72a3(m,0x52977a,0x8u);
case 0x52977e:
// guest 0x52977e size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x52977e,0x4u);
case 0x52977f:
// guest 0x52977f size=4 ops=2 kind=native
op_LEA_d7305c7721e4857f(m,0x52977f,0x18u);
case 0x529783:
// guest 0x529783 size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x529783,0x4u);
case 0x529784:
// guest 0x529784 size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x529784,0x28u);
case 0x529788:
// guest 0x529788 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x529788,0x4u);
case 0x529789:
// guest 0x529789 size=4 ops=2 kind=native
op_LEA_2d8411013a7e72a3(m,0x529789,0x38u);
case 0x52978d:
// guest 0x52978d size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x52978d,0x4u);
case 0x52978e:
// guest 0x52978e size=4 ops=2 kind=native
op_LEA_d7305c7721e4857f(m,0x52978e,0x48u);
case 0x529792:
// guest 0x529792 size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x529792,0x4u);
case 0x529793:
// guest 0x529793 size=2 ops=1 kind=native
op_MOV_718efa4a1b08d311(m,0x529793);
case 0x529795:
// guest 0x529795 size=5 ops=3 kind=stop
return stop(0x529795,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5412762,4]]],["CALL",null,[["ram",5409664,4]]]]
case 0x52979a:
// guest 0x52979a size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x52979a,0x4u);
case 0x52979b:
// guest 0x52979b size=5 ops=3 kind=stop
return stop(0x52979b,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5412768,4]]],["CALL",null,[["ram",6651696,4]]]]
case 0x5297a0:
// guest 0x5297a0 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x5297a0,0x4u,0x0u,0xffu,0x1u);
case 0x5297a3:
// guest 0x5297a3 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x5297a3,0x0u,0x4u);
case 0x5297a4:
// guest 0x5297a4 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x5297a4,0x0u,0x4u);
case 0x5297a5:
// guest 0x5297a5 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x5297a5,0x3cu,0x0u,0xffu,0x1u);
case 0x5297a8:
// guest 0x5297a8 size=1 ops=3 kind=ret
return ret(m,0x5297a8,1,0);
case 0x5297a9:
// guest 0x5297a9 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x5297a9,0x8ab728u,0x4u);
case 0x5297ae:
// guest 0x5297ae size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x5297ae,0x8ab728u,0x4u);
case 0x5297b3:
// guest 0x5297b3 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x5297b3,0x8ab728u,0x4u);
case 0x5297b8:
// guest 0x5297b8 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x5297b8,0x8ab728u,0x4u);
case 0x5297bd:
// guest 0x5297bd size=2 ops=3 kind=native
op_PUSH_31da19997186bf0e(m,0x5297bd,0x4u);
case 0x5297bf:
// guest 0x5297bf size=2 ops=3 kind=native
op_PUSH_31da19997186bf0e(m,0x5297bf,0x4u);
case 0x5297c1:
// guest 0x5297c1 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x5297c1,0x8ba8c4u,0x4u);
case 0x5297c6:
// guest 0x5297c6 size=5 ops=3 kind=stop
return stop(0x5297c6,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5412811,4]]],["CALL",null,[["ram",6647136,4]]]]
case 0x5297cb:
// guest 0x5297cb size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x5297cb,0x1cu,0x0u,0xffu,0x1u);
case 0x5297ce:
// guest 0x5297ce size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x5297ce,0x0u,0x4u);
case 0x5297cf:
// guest 0x5297cf size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x5297cf,0x0u,0x4u);
case 0x5297d0:
// guest 0x5297d0 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x5297d0,0x3cu,0x0u,0xffu,0x1u);
case 0x5297d3:
// guest 0x5297d3 size=1 ops=3 kind=ret
return ret(m,0x5297d3,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_00529810([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x529810:
// guest 0x529810 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x529810,0x4u);
case 0x529811:
// guest 0x529811 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x529811,0x8u);
case 0x529815:
// guest 0x529815 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x529815,0x0u,0xffu,0x1u);
case 0x529817:
// guest 0x529817 size=1 ops=3 kind=native
op_PUSH_24b1b73aeb72c5ef(m,0x529817,0x4u);
case 0x529818:
// guest 0x529818 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x529818,0x4u);
case 0x529819:
// guest 0x529819 size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x529819,0x4u);
case 0x52981a:
// guest 0x52981a size=2 ops=1 kind=branch
return branch(0x0,0x529821,0x52981c,op_JZ_e0d8aa90cf1c04fd(m,0x52981a));
case 0x52981c:
// guest 0x52981c size=3 ops=2 kind=native
op_LEA_036c36cbb24f9bf6(m,0x52981c,0xfffffffcu);
case 0x52981f:
// guest 0x52981f size=2 ops=1 kind=branch
return branch(0x0,0x529823,0x529821,op_JMP_7ecfd8300118249e(m,0x52981f));
case 0x529821:
// guest 0x529821 size=2 ops=9 kind=native
op_XOR_9432f76ef7cde200(m,0x529821,0x0u,0xffu,0x1u);
case 0x529823:
// guest 0x529823 size=4 ops=3 kind=native
op_MOV_b7bd14c75f7c388e(m,0x529823,0x18u);
case 0x529827:
// guest 0x529827 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x529827,0x4u);
case 0x529828:
// guest 0x529828 size=5 ops=3 kind=stop
return stop(0x529828,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5412909,4]]],["CALL",null,[["ram",7208480,4]]]]
case 0x52982d:
// guest 0x52982d size=2 ops=1 kind=native
op_MOV_92c101bcda0d9013(m,0x52982d);
case 0x52982f:
// guest 0x52982f size=3 ops=2 kind=native
op_LEA_1a8adf9ad45408c8(m,0x52982f,0xffffffffu);
case 0x529832:
// guest 0x529832 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x529832,0x4u,0x0u,0xffu,0x1u);
case 0x529835:
// guest 0x529835 size=3 ops=10 kind=native
op_CMP_1862b5c6bcf903c7(m,0x529835,0x1u,0x0u,0xffu);
case 0x529838:
// guest 0x529838 size=6 ops=3 kind=branch
return branch(0x0,0x5298c6,0x52983e,op_JA_188fd9b28d02ef9b(m,0x529838));
case 0x52983e:
// guest 0x52983e size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x52983e,0x8a8744u,0x4u);
case 0x529843:
// guest 0x529843 size=4 ops=2 kind=native
op_LEA_2d8411013a7e72a3(m,0x529843,0x10u);
case 0x529847:
// guest 0x529847 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x529847,0x4u);
case 0x529848:
// guest 0x529848 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x529848,0x0u,0x4u);
case 0x52984a:
// guest 0x52984a size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x52984a,0x4u);
case 0x52984b:
// guest 0x52984b size=5 ops=3 kind=native
op_MOV_e24d225846b2c7da(m,0x52984b,0x1cu,0x0u);
case 0x529850:
// guest 0x529850 size=5 ops=3 kind=stop
return stop(0x529850,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5412949,4]]],["CALL",null,[["ram",7208544,4]]]]
case 0x529855:
// guest 0x529855 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x529855,0x8u,0x0u,0xffu,0x1u);
case 0x529858:
// guest 0x529858 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x529858,0x4u);
case 0x529859:
// guest 0x529859 size=5 ops=3 kind=stop
return stop(0x529859,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5412958,4]]],["CALL",null,[["ram",6645104,4]]]]
case 0x52985e:
// guest 0x52985e size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x52985e,0xcu,0x0u,0xffu,0x1u);
case 0x529861:
// guest 0x529861 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x529861,0x0u,0xffu,0x1u);
case 0x529863:
// guest 0x529863 size=2 ops=1 kind=branch
return branch(0x0,0x52986c,0x529865,op_JZ_e0d8aa90cf1c04fd(m,0x529863));
case 0x529865:
// guest 0x529865 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x529865,0x0u,0x4u);
case 0x529866:
// guest 0x529866 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x529866,0x0u,0x4u);
case 0x529867:
// guest 0x529867 size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x529867,0x0u,0xffu,0x1u);
case 0x529869:
// guest 0x529869 size=1 ops=4 kind=native
op_POP_8e4e1da3782a558c(m,0x529869,0x0u,0x4u);
case 0x52986a:
// guest 0x52986a size=1 ops=4 kind=native
op_POP_14fcfe732448b21f(m,0x52986a,0x0u,0x4u);
case 0x52986b:
// guest 0x52986b size=1 ops=3 kind=ret
return ret(m,0x52986b,1,0);
case 0x52986c:
// guest 0x52986c size=3 ops=10 kind=native
op_CMP_105c7b89c3812938(m,0x52986c,0x2u,0x0u,0xffu,0x1u);
case 0x52986f:
// guest 0x52986f size=8 ops=4 kind=native
op_MOVSS_cb6f937608f54e81(m,0x52986f,0x8a791cu);
case 0x529877:
// guest 0x529877 size=6 ops=3 kind=native
op_MOVSS_a23e2f41873b9020(m,0x529877,0x14u);
case 0x52987d:
// guest 0x52987d size=2 ops=2 kind=branch
return branch(0x0,0x5298a1,0x52987f,op_JL_b9a283ed618e58f8(m,0x52987d));
case 0x52987f:
// guest 0x52987f size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x52987f,0x8a8eccu,0x4u);
case 0x529884:
// guest 0x529884 size=4 ops=2 kind=native
op_LEA_d7305c7721e4857f(m,0x529884,0x18u);
case 0x529888:
// guest 0x529888 size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x529888,0x4u);
case 0x529889:
// guest 0x529889 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x529889,0x1u,0x4u);
case 0x52988b:
// guest 0x52988b size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x52988b,0x4u);
case 0x52988c:
// guest 0x52988c size=5 ops=3 kind=stop
return stop(0x52988c,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5413009,4]]],["CALL",null,[["ram",7208544,4]]]]
case 0x529891:
// guest 0x529891 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x529891,0x8u,0x0u,0xffu,0x1u);
case 0x529894:
// guest 0x529894 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x529894,0x4u);
case 0x529895:
// guest 0x529895 size=5 ops=3 kind=stop
return stop(0x529895,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5413018,4]]],["CALL",null,[["ram",6649808,4]]]]
case 0x52989a:
// guest 0x52989a size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x52989a,0xcu,0x0u,0xffu,0x1u);
case 0x52989d:
// guest 0x52989d size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x52989d,0x0u,0xffu,0x1u);
case 0x52989f:
// guest 0x52989f size=2 ops=2 kind=branch
return branch(0x0,0x529865,0x5298a1,op_JNZ_5ccbdc67fb56dacb(m,0x52989f));
case 0x5298a1:
// guest 0x5298a1 size=4 ops=13 kind=native
op_FLD_851fb6d8c9d54586(m,0x5298a1,0x14u);
case 0x5298a5:
// guest 0x5298a5 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x5298a5,0xcu);
case 0x5298a9:
// guest 0x5298a9 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x5298a9,0x4u);
case 0x5298aa:
// guest 0x5298aa size=3 ops=10 kind=native
op_FSTP_226493a4fbf806de(m,0x5298aa,0x0u);
case 0x5298ad:
// guest 0x5298ad size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x5298ad,0x4u);
case 0x5298ae:
// guest 0x5298ae size=2 ops=1 kind=native
op_MOV_1ed520081b9bb20d(m,0x5298ae);
case 0x5298b0:
// guest 0x5298b0 size=5 ops=3 kind=stop
return stop(0x5298b0,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5413045,4]]],["CALL",null,[["ram",5410384,4]]]]
case 0x5298b5:
// guest 0x5298b5 size=7 ops=9 kind=native
op_ADD_94e7023b1925d6ff(m,0x5298b5,0xa163b8u,0x1u,0x0u,0xffu);
case 0x5298bc:
// guest 0x5298bc size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x5298bc,0x0u,0x4u);
case 0x5298bd:
// guest 0x5298bd size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x5298bd,0x0u,0x4u);
case 0x5298be:
// guest 0x5298be size=5 ops=1 kind=native
op_MOV_46a8cf8eab3aa2eb(m,0x5298be,0xa163b8u);
case 0x5298c3:
// guest 0x5298c3 size=1 ops=4 kind=native
op_POP_8e4e1da3782a558c(m,0x5298c3,0x0u,0x4u);
case 0x5298c4:
// guest 0x5298c4 size=1 ops=4 kind=native
op_POP_14fcfe732448b21f(m,0x5298c4,0x0u,0x4u);
case 0x5298c5:
// guest 0x5298c5 size=1 ops=3 kind=ret
return ret(m,0x5298c5,1,0);
case 0x5298c6:
// guest 0x5298c6 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x5298c6,0x8abab8u,0x4u);
case 0x5298cb:
// guest 0x5298cb size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x5298cb,0x8ab758u,0x4u);
case 0x5298d0:
// guest 0x5298d0 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x5298d0,0x2u,0x4u);
case 0x5298d2:
// guest 0x5298d2 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x5298d2,0x1u,0x4u);
case 0x5298d4:
// guest 0x5298d4 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x5298d4,0x8ba8f0u,0x4u);
case 0x5298d9:
// guest 0x5298d9 size=5 ops=3 kind=stop
return stop(0x5298d9,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5413086,4]]],["CALL",null,[["ram",6647136,4]]]]
case 0x5298de:
// guest 0x5298de size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x5298de,0x14u,0x0u,0xffu,0x1u);
case 0x5298e1:
// guest 0x5298e1 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x5298e1,0x0u,0x4u);
case 0x5298e2:
// guest 0x5298e2 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x5298e2,0x0u,0x4u);
case 0x5298e3:
// guest 0x5298e3 size=1 ops=4 kind=native
op_POP_8e4e1da3782a558c(m,0x5298e3,0x0u,0x4u);
case 0x5298e4:
// guest 0x5298e4 size=1 ops=4 kind=native
op_POP_14fcfe732448b21f(m,0x5298e4,0x0u,0x4u);
case 0x5298e5:
// guest 0x5298e5 size=1 ops=3 kind=ret
return ret(m,0x5298e5,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_0052b570([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x52b570:
// guest 0x52b570 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x52b570,0x4u);
case 0x52b574:
// guest 0x52b574 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x52b574,0x0u,0xffu,0x1u);
case 0x52b576:
// guest 0x52b576 size=2 ops=1 kind=branch
return branch(0x0,0x52b586,0x52b578,op_JZ_e0d8aa90cf1c04fd(m,0x52b576));
case 0x52b578:
// guest 0x52b578 size=3 ops=2 kind=native
op_LEA_d62fc997766a306f(m,0x52b578,0xfffffffcu);
case 0x52b57b:
// guest 0x52b57b size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x52b57b,0x8u);
case 0x52b57f:
// guest 0x52b57f size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x52b57f,0x4u);
case 0x52b580:
// guest 0x52b580 size=5 ops=3 kind=stop
return stop(0x52b580,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5420421,4]]],["CALL",null,[["ram",5416880,4]]]]
case 0x52b585:
// guest 0x52b585 size=1 ops=3 kind=ret
return ret(m,0x52b585,1,0);
case 0x52b586:
// guest 0x52b586 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x52b586,0x8u);
case 0x52b58a:
// guest 0x52b58a size=2 ops=9 kind=native
op_XOR_988346022badd88f(m,0x52b58a,0x0u,0xffu,0x1u);
case 0x52b58c:
// guest 0x52b58c size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x52b58c,0x4u);
case 0x52b58d:
// guest 0x52b58d size=5 ops=3 kind=stop
return stop(0x52b58d,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5420434,4]]],["CALL",null,[["ram",5416880,4]]]]
case 0x52b592:
// guest 0x52b592 size=1 ops=3 kind=ret
return ret(m,0x52b592,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_0052bd20([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x52bd20:
// guest 0x52bd20 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x52bd20,0x4u);
case 0x52bd24:
// guest 0x52bd24 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x52bd24,0x0u,0xffu,0x1u);
case 0x52bd26:
// guest 0x52bd26 size=2 ops=1 kind=branch
return branch(0x0,0x52bd36,0x52bd28,op_JZ_e0d8aa90cf1c04fd(m,0x52bd26));
case 0x52bd28:
// guest 0x52bd28 size=3 ops=2 kind=native
op_LEA_d62fc997766a306f(m,0x52bd28,0xfffffffcu);
case 0x52bd2b:
// guest 0x52bd2b size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x52bd2b,0x8u);
case 0x52bd2f:
// guest 0x52bd2f size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x52bd2f,0x4u);
case 0x52bd30:
// guest 0x52bd30 size=5 ops=3 kind=stop
return stop(0x52bd30,"CALL","call-unresolved-entry"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5422389,4]]],["CALL",null,[["ram",5421312,4]]]]
case 0x52bd35:
// guest 0x52bd35 size=1 ops=3 kind=ret
return ret(m,0x52bd35,1,0);
case 0x52bd36:
// guest 0x52bd36 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x52bd36,0x8u);
case 0x52bd3a:
// guest 0x52bd3a size=2 ops=9 kind=native
op_XOR_988346022badd88f(m,0x52bd3a,0x0u,0xffu,0x1u);
case 0x52bd3c:
// guest 0x52bd3c size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x52bd3c,0x4u);
case 0x52bd3d:
// guest 0x52bd3d size=5 ops=3 kind=stop
return stop(0x52bd3d,"CALL","call-unresolved-entry"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5422402,4]]],["CALL",null,[["ram",5421312,4]]]]
case 0x52bd42:
// guest 0x52bd42 size=1 ops=3 kind=ret
return ret(m,0x52bd42,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_0052d930([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x52d930:
// guest 0x52d930 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x52d930,0x4u);
case 0x52d934:
// guest 0x52d934 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x52d934,0x0u,0xffu,0x1u);
case 0x52d936:
// guest 0x52d936 size=2 ops=1 kind=branch
return branch(0x0,0x52d946,0x52d938,op_JZ_e0d8aa90cf1c04fd(m,0x52d936));
case 0x52d938:
// guest 0x52d938 size=3 ops=2 kind=native
op_LEA_d62fc997766a306f(m,0x52d938,0xfffffffcu);
case 0x52d93b:
// guest 0x52d93b size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x52d93b,0x8u);
case 0x52d93f:
// guest 0x52d93f size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x52d93f,0x4u);
case 0x52d940:
// guest 0x52d940 size=5 ops=3 kind=stop
return stop(0x52d940,"CALL","call-unresolved-entry"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5429573,4]]],["CALL",null,[["ram",5427536,4]]]]
case 0x52d945:
// guest 0x52d945 size=1 ops=3 kind=ret
return ret(m,0x52d945,1,0);
case 0x52d946:
// guest 0x52d946 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x52d946,0x8u);
case 0x52d94a:
// guest 0x52d94a size=2 ops=9 kind=native
op_XOR_988346022badd88f(m,0x52d94a,0x0u,0xffu,0x1u);
case 0x52d94c:
// guest 0x52d94c size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x52d94c,0x4u);
case 0x52d94d:
// guest 0x52d94d size=5 ops=3 kind=stop
return stop(0x52d94d,"CALL","call-unresolved-entry"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5429586,4]]],["CALL",null,[["ram",5427536,4]]]]
case 0x52d952:
// guest 0x52d952 size=1 ops=3 kind=ret
return ret(m,0x52d952,1,0);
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
void op_CMP_1862b5c6bcf903c7(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_FLD_851fb6d8c9d54586(Client& m,u32 pc,Word p0);
void op_FSTP_226493a4fbf806de(Client& m,u32 pc,Word p0);
bool op_JA_a99a7ce0a4a8e40b(Client& m,u32 pc);
bool op_JL_b9a283ed618e58f8(Client& m,u32 pc);
bool op_JMP_7ecfd8300118249e(Client& m,u32 pc);
bool op_JZ_e0d8aa90cf1c04fd(Client& m,u32 pc);
void op_LEA_38244633287bb972(Client& m,u32 pc,Word p0);
void op_LEA_527d6763605e57c2(Client& m,u32 pc,Word p0);
void op_LEA_c20788113fe6c272(Client& m,u32 pc,Word p0);
void op_MOVSS_a23e2f41873b9020(Client& m,u32 pc,Word p0);
void op_MOV_46a8cf8eab3aa2eb(Client& m,u32 pc,Word p0);
void op_MOV_48204b22241ef6ba(Client& m,u32 pc,Word p0);
void op_MOV_c8dce02a1d1e5f00(Client& m,u32 pc,Word p0);
void op_MOV_f23f56247146a8fe(Client& m,u32 pc,Word p0);
void op_MOV_f417114c8e63454e(Client& m,u32 pc,Word p0);
void op_POP_506ef794d915a21b(Client& m,u32 pc,Word p0,Word p1);
void op_POP_9a4623f05a395531(Client& m,u32 pc,Word p0,Word p1);
void op_PUSH_28a7df0b9706372b(Client& m,u32 pc,Word p0,Word p1);
void op_PUSH_345beaee86fc67fc(Client& m,u32 pc,Word p0);
void op_PUSH_577c44190275928e(Client& m,u32 pc,Word p0);
void op_PUSH_8c8b9ac7ec8fb54c(Client& m,u32 pc,Word p0);
void op_PUSH_a7e08b55719694fe(Client& m,u32 pc,Word p0);
void op_PUSH_d0c2eb326264bb66(Client& m,u32 pc,Word p0,Word p1);
void op_TEST_c2261b5cf518534a(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XORPS_8b948ec4388f172c(Client& m,u32 pc);
void op_XOR_0614199b9892816d(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_bad1329b5002a278(Client& m,u32 pc,Word p0,Word p1,Word p2);
Transfer orphan_00548c40([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x548c40:
// guest 0x548c40 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x548c40,0x4u);
case 0x548c44:
// guest 0x548c44 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x548c44,0x0u,0xffu,0x1u);
case 0x548c46:
// guest 0x548c46 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x548c46,0x4u);
case 0x548c47:
// guest 0x548c47 size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x548c47,0x4u);
case 0x548c48:
// guest 0x548c48 size=2 ops=1 kind=branch
return branch(0x0,0x548c4f,0x548c4a,op_JZ_e0d8aa90cf1c04fd(m,0x548c48));
case 0x548c4a:
// guest 0x548c4a size=3 ops=2 kind=native
op_LEA_38244633287bb972(m,0x548c4a,0xfffffffcu);
case 0x548c4d:
// guest 0x548c4d size=2 ops=1 kind=branch
return branch(0x0,0x548c51,0x548c4f,op_JMP_7ecfd8300118249e(m,0x548c4d));
case 0x548c4f:
// guest 0x548c4f size=2 ops=9 kind=native
op_XOR_bad1329b5002a278(m,0x548c4f,0x0u,0xffu,0x1u);
case 0x548c51:
// guest 0x548c51 size=4 ops=3 kind=native
op_MOV_c8dce02a1d1e5f00(m,0x548c51,0x10u);
case 0x548c55:
// guest 0x548c55 size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x548c55,0x4u);
case 0x548c56:
// guest 0x548c56 size=5 ops=3 kind=stop
return stop(0x548c56,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5540955,4]]],["CALL",null,[["ram",7208480,4]]]]
case 0x548c5b:
// guest 0x548c5b size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x548c5b,0x4u,0x0u,0xffu,0x1u);
case 0x548c5e:
// guest 0x548c5e size=3 ops=10 kind=native
op_CMP_1862b5c6bcf903c7(m,0x548c5e,0x1u,0x0u,0xffu);
case 0x548c61:
// guest 0x548c61 size=2 ops=3 kind=branch
return branch(0x0,0x548cb7,0x548c63,op_JA_a99a7ce0a4a8e40b(m,0x548c61));
case 0x548c63:
// guest 0x548c63 size=3 ops=4 kind=native
op_XORPS_8b948ec4388f172c(m,0x548c63);
case 0x548c66:
// guest 0x548c66 size=6 ops=3 kind=native
op_MOVSS_a23e2f41873b9020(m,0x548c66,0xcu);
case 0x548c6c:
// guest 0x548c6c size=2 ops=2 kind=branch
return branch(0x0,0x548c95,0x548c6e,op_JL_b9a283ed618e58f8(m,0x548c6c));
case 0x548c6e:
// guest 0x548c6e size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x548c6e,0x8a8e90u,0x4u);
case 0x548c73:
// guest 0x548c73 size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x548c73,0x10u);
case 0x548c77:
// guest 0x548c77 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x548c77,0x4u);
case 0x548c78:
// guest 0x548c78 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x548c78,0x0u,0x4u);
case 0x548c7a:
// guest 0x548c7a size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x548c7a,0x4u);
case 0x548c7b:
// guest 0x548c7b size=5 ops=3 kind=stop
return stop(0x548c7b,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5540992,4]]],["CALL",null,[["ram",7208544,4]]]]
case 0x548c80:
// guest 0x548c80 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x548c80,0x8u,0x0u,0xffu,0x1u);
case 0x548c83:
// guest 0x548c83 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x548c83,0x4u);
case 0x548c84:
// guest 0x548c84 size=5 ops=3 kind=stop
return stop(0x548c84,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5541001,4]]],["CALL",null,[["ram",6649808,4]]]]
case 0x548c89:
// guest 0x548c89 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x548c89,0xcu,0x0u,0xffu,0x1u);
case 0x548c8c:
// guest 0x548c8c size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x548c8c,0x0u,0xffu,0x1u);
case 0x548c8e:
// guest 0x548c8e size=2 ops=1 kind=branch
return branch(0x0,0x548c95,0x548c90,op_JZ_e0d8aa90cf1c04fd(m,0x548c8e));
case 0x548c90:
// guest 0x548c90 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x548c90,0x0u,0x4u);
case 0x548c91:
// guest 0x548c91 size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x548c91,0x0u,0xffu,0x1u);
case 0x548c93:
// guest 0x548c93 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x548c93,0x0u,0x4u);
case 0x548c94:
// guest 0x548c94 size=1 ops=3 kind=ret
return ret(m,0x548c94,1,0);
case 0x548c95:
// guest 0x548c95 size=3 ops=3 kind=native
op_MOV_f23f56247146a8fe(m,0x548c95,0xcu);
case 0x548c98:
// guest 0x548c98 size=4 ops=13 kind=native
op_FLD_851fb6d8c9d54586(m,0x548c98,0xcu);
case 0x548c9c:
// guest 0x548c9c size=3 ops=3 kind=native
op_MOV_48204b22241ef6ba(m,0x548c9c,0x8u);
case 0x548c9f:
// guest 0x548c9f size=3 ops=2 kind=native
op_LEA_c20788113fe6c272(m,0x548c9f,0xcu);
case 0x548ca2:
// guest 0x548ca2 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x548ca2,0x4u);
case 0x548ca3:
// guest 0x548ca3 size=3 ops=10 kind=native
op_FSTP_226493a4fbf806de(m,0x548ca3,0x0u);
case 0x548ca6:
// guest 0x548ca6 size=2 ops=4 kind=stop
return stop(0x548ca6,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",0,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5541032,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x548ca8:
// guest 0x548ca8 size=7 ops=9 kind=native
op_ADD_94e7023b1925d6ff(m,0x548ca8,0xa163b8u,0x1u,0x0u,0xffu);
case 0x548caf:
// guest 0x548caf size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x548caf,0x0u,0x4u);
case 0x548cb0:
// guest 0x548cb0 size=5 ops=1 kind=native
op_MOV_46a8cf8eab3aa2eb(m,0x548cb0,0xa163b8u);
case 0x548cb5:
// guest 0x548cb5 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x548cb5,0x0u,0x4u);
case 0x548cb6:
// guest 0x548cb6 size=1 ops=3 kind=ret
return ret(m,0x548cb6,1,0);
case 0x548cb7:
// guest 0x548cb7 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x548cb7,0x8abab8u,0x4u);
case 0x548cbc:
// guest 0x548cbc size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x548cbc,0x1u,0x4u);
case 0x548cbe:
// guest 0x548cbe size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x548cbe,0x0u,0x4u);
case 0x548cc0:
// guest 0x548cc0 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x548cc0,0x8b1694u,0x4u);
case 0x548cc5:
// guest 0x548cc5 size=5 ops=3 kind=stop
return stop(0x548cc5,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5541066,4]]],["CALL",null,[["ram",6647136,4]]]]
case 0x548cca:
// guest 0x548cca size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x548cca,0x10u,0x0u,0xffu,0x1u);
case 0x548ccd:
// guest 0x548ccd size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x548ccd,0x0u,0x4u);
case 0x548cce:
// guest 0x548cce size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x548cce,0x0u,0x4u);
case 0x548ccf:
// guest 0x548ccf size=1 ops=3 kind=ret
return ret(m,0x548ccf,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
}
#include "repe_cmpsb.hpp"
#include "string_step.hpp"
#include "service.hpp"
#include "text_calls.hpp"
namespace whole {
void op_MOV_761ebe1786ca85de(Client& m,u32 pc,Word p0);
void op_MOV_f417114c8e63454e(Client& m,u32 pc,Word p0);
void op_PUSH_577c44190275928e(Client& m,u32 pc,Word p0);
Transfer orphan_0056a8c0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x56a8c0:
// guest 0x56a8c0 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x56a8c0,0x8u);
case 0x56a8c4:
// guest 0x56a8c4 size=4 ops=3 kind=native
op_MOV_761ebe1786ca85de(m,0x56a8c4,0x4u);
case 0x56a8c8:
// guest 0x56a8c8 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x56a8c8,0x4u);
case 0x56a8c9:
// guest 0x56a8c9 size=5 ops=3 kind=stop
return stop(0x56a8c9,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5679310,4]]],["CALL",null,[["ram",5678736,4]]]]
case 0x56a8ce:
// guest 0x56a8ce size=1 ops=3 kind=ret
return ret(m,0x56a8ce,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_0056a8f0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x56a8f0:
// guest 0x56a8f0 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x56a8f0,0x8u);
case 0x56a8f4:
// guest 0x56a8f4 size=4 ops=3 kind=native
op_MOV_761ebe1786ca85de(m,0x56a8f4,0x4u);
case 0x56a8f8:
// guest 0x56a8f8 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x56a8f8,0x4u);
case 0x56a8f9:
// guest 0x56a8f9 size=5 ops=3 kind=stop
return stop(0x56a8f9,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5679358,4]]],["CALL",null,[["ram",5678960,4]]]]
case 0x56a8fe:
// guest 0x56a8fe size=1 ops=3 kind=ret
return ret(m,0x56a8fe,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_0056c9f0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x56c9f0:
// guest 0x56c9f0 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x56c9f0,0x8u);
case 0x56c9f4:
// guest 0x56c9f4 size=4 ops=3 kind=native
op_MOV_761ebe1786ca85de(m,0x56c9f4,0x4u);
case 0x56c9f8:
// guest 0x56c9f8 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x56c9f8,0x4u);
case 0x56c9f9:
// guest 0x56c9f9 size=5 ops=3 kind=stop
return stop(0x56c9f9,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",5687806,4]]],["CALL",null,[["ram",5687008,4]]]]
case 0x56c9fe:
// guest 0x56c9fe size=1 ops=3 kind=ret
return ret(m,0x56c9fe,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
}
#include "repe_cmpsb.hpp"
#include "string_step.hpp"
#include "service.hpp"
#include "text_calls.hpp"
namespace whole {
bool op_JMP_ebb78690d83c3fec(Client& m,u32 pc);
bool op_JZ_e0d8aa90cf1c04fd(Client& m,u32 pc);
void op_LEA_d62fc997766a306f(Client& m,u32 pc,Word p0);
void op_MOV_f417114c8e63454e(Client& m,u32 pc,Word p0);
void op_TEST_c2261b5cf518534a(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_988346022badd88f(Client& m,u32 pc,Word p0,Word p1,Word p2);
Transfer orphan_0064ee40([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x64ee40:
// guest 0x64ee40 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x64ee40,0x4u);
case 0x64ee44:
// guest 0x64ee44 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x64ee44,0x0u,0xffu,0x1u);
case 0x64ee46:
// guest 0x64ee46 size=2 ops=1 kind=branch
return branch(0x0,0x64ee50,0x64ee48,op_JZ_e0d8aa90cf1c04fd(m,0x64ee46));
case 0x64ee48:
// guest 0x64ee48 size=3 ops=2 kind=native
op_LEA_d62fc997766a306f(m,0x64ee48,0xfffffffcu);
case 0x64ee4b:
// guest 0x64ee4b size=5 ops=1 kind=branch
return branch(0x0,0x64ec30,0x64ee50,op_JMP_ebb78690d83c3fec(m,0x64ee4b));
case 0x64ee50:
// guest 0x64ee50 size=2 ops=9 kind=native
op_XOR_988346022badd88f(m,0x64ee50,0x0u,0xffu,0x1u);
case 0x64ee52:
// guest 0x64ee52 size=5 ops=1 kind=branch
return branch(0x0,0x64ec30,0x64ee57,op_JMP_ebb78690d83c3fec(m,0x64ee52));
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
void op_ADD_550b8d89abd783d6(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_ADD_94e7023b1925d6ff(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_ADD_c2d7cc991ed1a436(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_ADD_c750930870884f31(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_ADD_dd995dc59bd2daeb(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_ADD_e76138968083786c(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_AND_1b407fdbd20e8f15(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_AND_b16ea681b9c9e277(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_AND_e824c6a44a68b1ba(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_FLD_27bacd248cf7a459(Client& m,u32 pc,Word p0);
void op_FLD_851fb6d8c9d54586(Client& m,u32 pc,Word p0);
void op_FSTP_226493a4fbf806de(Client& m,u32 pc,Word p0);
void op_FSTP_9bde7409f91b7f41(Client& m,u32 pc,Word p0);
bool op_JA_a99a7ce0a4a8e40b(Client& m,u32 pc);
bool op_JMP_7ecfd8300118249e(Client& m,u32 pc);
bool op_JNZ_2df0f7a9aa93404c(Client& m,u32 pc);
bool op_JNZ_5ccbdc67fb56dacb(Client& m,u32 pc);
bool op_JZ_e0d8aa90cf1c04fd(Client& m,u32 pc);
void op_LEA_130ecc3140f7774b(Client& m,u32 pc,Word p0);
void op_LEA_2d8411013a7e72a3(Client& m,u32 pc,Word p0);
void op_LEA_3534bc1bb5ce2498(Client& m,u32 pc,Word p0);
void op_LEA_38244633287bb972(Client& m,u32 pc,Word p0);
void op_LEA_527d6763605e57c2(Client& m,u32 pc,Word p0);
void op_LEA_54f4f82b42d65ec9(Client& m,u32 pc,Word p0);
void op_LEA_aa2be59431154840(Client& m,u32 pc,Word p0);
void op_LEA_d62fc997766a306f(Client& m,u32 pc,Word p0);
void op_LEA_d7305c7721e4857f(Client& m,u32 pc,Word p0);
void op_LEA_e10cfacf0e642459(Client& m,u32 pc,Word p0);
void op_MOVSS_4bfa8408bb84825f(Client& m,u32 pc,Word p0);
void op_MOVSS_a23e2f41873b9020(Client& m,u32 pc,Word p0);
void op_MOVSS_b203ec040732e58a(Client& m,u32 pc,Word p0);
void op_MOVSS_c858de4e36d3bee9(Client& m,u32 pc,Word p0);
void op_MOVSS_cb6f937608f54e81(Client& m,u32 pc,Word p0);
void op_MOV_3adca3e79f96a7a9(Client& m,u32 pc,Word p0);
void op_MOV_46a8cf8eab3aa2eb(Client& m,u32 pc,Word p0);
void op_MOV_761ebe1786ca85de(Client& m,u32 pc,Word p0);
void op_MOV_b7bd14c75f7c388e(Client& m,u32 pc,Word p0);
void op_MOV_c83e06032c58640f(Client& m,u32 pc,Word p0,Word p1);
void op_MOV_f417114c8e63454e(Client& m,u32 pc,Word p0);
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
void op_SHL_ee3c921f159e43e2(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4);
void op_SUB_63d014e01d912413(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_TEST_c2261b5cf518534a(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XORPS_8b948ec4388f172c(Client& m,u32 pc);
void op_XOR_0614199b9892816d(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_988346022badd88f(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_bad1329b5002a278(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_d9ea3496ba8ea4db(Client& m,u32 pc,Word p0,Word p1,Word p2);
Transfer orphan_0065b140([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x65b140:
// guest 0x65b140 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x65b140,0x4u);
case 0x65b144:
// guest 0x65b144 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x65b144,0x0u,0xffu,0x1u);
case 0x65b146:
// guest 0x65b146 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65b146,0x4u);
case 0x65b147:
// guest 0x65b147 size=2 ops=1 kind=branch
return branch(0x0,0x65b14e,0x65b149,op_JZ_e0d8aa90cf1c04fd(m,0x65b147));
case 0x65b149:
// guest 0x65b149 size=3 ops=2 kind=native
op_LEA_38244633287bb972(m,0x65b149,0xfffffffcu);
case 0x65b14c:
// guest 0x65b14c size=2 ops=1 kind=branch
return branch(0x0,0x65b150,0x65b14e,op_JMP_7ecfd8300118249e(m,0x65b14c));
case 0x65b14e:
// guest 0x65b14e size=2 ops=9 kind=native
op_XOR_bad1329b5002a278(m,0x65b14e,0x0u,0xffu,0x1u);
case 0x65b150:
// guest 0x65b150 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x65b150,0xcu);
case 0x65b154:
// guest 0x65b154 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65b154,0x4u);
case 0x65b155:
// guest 0x65b155 size=5 ops=3 kind=stop
return stop(0x65b155,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6664538,4]]],["CALL",null,[["ram",7208480,4]]]]
case 0x65b15a:
// guest 0x65b15a size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65b15a,0x4u,0x0u,0xffu,0x1u);
case 0x65b15d:
// guest 0x65b15d size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x65b15d,0x0u,0xffu,0x1u);
case 0x65b15f:
// guest 0x65b15f size=2 ops=3 kind=branch
return branch(0x0,0x65b17f,0x65b161,op_JA_a99a7ce0a4a8e40b(m,0x65b15f));
case 0x65b161:
// guest 0x65b161 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x65b161,0x40u,0x4u);
case 0x65b163:
// guest 0x65b163 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x65b163,0x0u,0x4u);
case 0x65b165:
// guest 0x65b165 size=3 ops=9 kind=native
op_ADD_c2d7cc991ed1a436(m,0x65b165,0x10u,0x0u,0xffu,0x1u);
case 0x65b168:
// guest 0x65b168 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65b168,0x4u);
case 0x65b169:
// guest 0x65b169 size=5 ops=3 kind=stop
return stop(0x65b169,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6664558,4]]],["CALL",null,[["ram",6901792,4]]]]
case 0x65b16e:
// guest 0x65b16e size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65b16e,0xcu,0x0u,0xffu,0x1u);
case 0x65b171:
// guest 0x65b171 size=7 ops=9 kind=native
op_ADD_94e7023b1925d6ff(m,0x65b171,0xa163b8u,0x1u,0x0u,0xffu);
case 0x65b178:
// guest 0x65b178 size=5 ops=1 kind=native
op_MOV_46a8cf8eab3aa2eb(m,0x65b178,0xa163b8u);
case 0x65b17d:
// guest 0x65b17d size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x65b17d,0x0u,0x4u);
case 0x65b17e:
// guest 0x65b17e size=1 ops=3 kind=ret
return ret(m,0x65b17e,1,0);
case 0x65b17f:
// guest 0x65b17f size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x65b17f,0x0u,0x4u);
case 0x65b180:
// guest 0x65b180 size=8 ops=3 kind=native
op_MOV_c83e06032c58640f(m,0x65b180,0xcu,0x0u);
case 0x65b188:
// guest 0x65b188 size=8 ops=3 kind=native
op_MOV_c83e06032c58640f(m,0x65b188,0x8u,0x0u);
case 0x65b190:
// guest 0x65b190 size=8 ops=3 kind=native
op_MOV_c83e06032c58640f(m,0x65b190,0x4u,0x8caf14u);
case 0x65b198:
// guest 0x65b198 size=5 ops=1 kind=stop
return stop(0x65b198,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",6647136,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_0065b1d0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x65b1d0:
// guest 0x65b1d0 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x65b1d0,0x4u);
case 0x65b1d4:
// guest 0x65b1d4 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x65b1d4,0x0u,0xffu,0x1u);
case 0x65b1d6:
// guest 0x65b1d6 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65b1d6,0x4u);
case 0x65b1d7:
// guest 0x65b1d7 size=2 ops=1 kind=branch
return branch(0x0,0x65b1de,0x65b1d9,op_JZ_e0d8aa90cf1c04fd(m,0x65b1d7));
case 0x65b1d9:
// guest 0x65b1d9 size=3 ops=2 kind=native
op_LEA_38244633287bb972(m,0x65b1d9,0xfffffffcu);
case 0x65b1dc:
// guest 0x65b1dc size=2 ops=1 kind=branch
return branch(0x0,0x65b1e0,0x65b1de,op_JMP_7ecfd8300118249e(m,0x65b1dc));
case 0x65b1de:
// guest 0x65b1de size=2 ops=9 kind=native
op_XOR_bad1329b5002a278(m,0x65b1de,0x0u,0xffu,0x1u);
case 0x65b1e0:
// guest 0x65b1e0 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x65b1e0,0xcu);
case 0x65b1e4:
// guest 0x65b1e4 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65b1e4,0x4u);
case 0x65b1e5:
// guest 0x65b1e5 size=5 ops=3 kind=stop
return stop(0x65b1e5,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6664682,4]]],["CALL",null,[["ram",7208480,4]]]]
case 0x65b1ea:
// guest 0x65b1ea size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65b1ea,0x4u,0x0u,0xffu,0x1u);
case 0x65b1ed:
// guest 0x65b1ed size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x65b1ed,0x0u,0xffu,0x1u);
case 0x65b1ef:
// guest 0x65b1ef size=2 ops=3 kind=branch
return branch(0x0,0x65b25a,0x65b1f1,op_JA_a99a7ce0a4a8e40b(m,0x65b1ef));
case 0x65b1f1:
// guest 0x65b1f1 size=3 ops=4 kind=native
op_XORPS_8b948ec4388f172c(m,0x65b1f1);
case 0x65b1f4:
// guest 0x65b1f4 size=5 ops=3 kind=native
op_MOVSS_4bfa8408bb84825f(m,0x65b1f4,0x48u);
case 0x65b1f9:
// guest 0x65b1f9 size=5 ops=3 kind=native
op_MOVSS_4bfa8408bb84825f(m,0x65b1f9,0x44u);
case 0x65b1fe:
// guest 0x65b1fe size=5 ops=3 kind=native
op_MOVSS_4bfa8408bb84825f(m,0x65b1fe,0x40u);
case 0x65b203:
// guest 0x65b203 size=5 ops=3 kind=native
op_MOVSS_4bfa8408bb84825f(m,0x65b203,0x3cu);
case 0x65b208:
// guest 0x65b208 size=5 ops=3 kind=native
op_MOVSS_4bfa8408bb84825f(m,0x65b208,0x34u);
case 0x65b20d:
// guest 0x65b20d size=5 ops=3 kind=native
op_MOVSS_4bfa8408bb84825f(m,0x65b20d,0x30u);
case 0x65b212:
// guest 0x65b212 size=5 ops=3 kind=native
op_MOVSS_4bfa8408bb84825f(m,0x65b212,0x2cu);
case 0x65b217:
// guest 0x65b217 size=5 ops=3 kind=native
op_MOVSS_4bfa8408bb84825f(m,0x65b217,0x28u);
case 0x65b21c:
// guest 0x65b21c size=5 ops=3 kind=native
op_MOVSS_4bfa8408bb84825f(m,0x65b21c,0x20u);
case 0x65b221:
// guest 0x65b221 size=5 ops=3 kind=native
op_MOVSS_4bfa8408bb84825f(m,0x65b221,0x1cu);
case 0x65b226:
// guest 0x65b226 size=5 ops=3 kind=native
op_MOVSS_4bfa8408bb84825f(m,0x65b226,0x18u);
case 0x65b22b:
// guest 0x65b22b size=5 ops=3 kind=native
op_MOVSS_4bfa8408bb84825f(m,0x65b22b,0x14u);
case 0x65b230:
// guest 0x65b230 size=8 ops=4 kind=native
op_MOVSS_cb6f937608f54e81(m,0x65b230,0x8a791cu);
case 0x65b238:
// guest 0x65b238 size=5 ops=3 kind=native
op_MOVSS_4bfa8408bb84825f(m,0x65b238,0x4cu);
case 0x65b23d:
// guest 0x65b23d size=5 ops=3 kind=native
op_MOVSS_4bfa8408bb84825f(m,0x65b23d,0x38u);
case 0x65b242:
// guest 0x65b242 size=5 ops=3 kind=native
op_MOVSS_4bfa8408bb84825f(m,0x65b242,0x24u);
case 0x65b247:
// guest 0x65b247 size=5 ops=3 kind=native
op_MOVSS_4bfa8408bb84825f(m,0x65b247,0x10u);
case 0x65b24c:
// guest 0x65b24c size=7 ops=9 kind=native
op_ADD_94e7023b1925d6ff(m,0x65b24c,0xa163b8u,0x1u,0x0u,0xffu);
case 0x65b253:
// guest 0x65b253 size=5 ops=1 kind=native
op_MOV_46a8cf8eab3aa2eb(m,0x65b253,0xa163b8u);
case 0x65b258:
// guest 0x65b258 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x65b258,0x0u,0x4u);
case 0x65b259:
// guest 0x65b259 size=1 ops=3 kind=ret
return ret(m,0x65b259,1,0);
case 0x65b25a:
// guest 0x65b25a size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x65b25a,0x0u,0x4u);
case 0x65b25b:
// guest 0x65b25b size=8 ops=3 kind=native
op_MOV_c83e06032c58640f(m,0x65b25b,0xcu,0x0u);
case 0x65b263:
// guest 0x65b263 size=8 ops=3 kind=native
op_MOV_c83e06032c58640f(m,0x65b263,0x8u,0x0u);
case 0x65b26b:
// guest 0x65b26b size=8 ops=3 kind=native
op_MOV_c83e06032c58640f(m,0x65b26b,0x4u,0x8caf28u);
case 0x65b273:
// guest 0x65b273 size=5 ops=1 kind=stop
return stop(0x65b273,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",6647136,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_0065b2b0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x65b2b0:
// guest 0x65b2b0 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x65b2b0,0x4u);
case 0x65b2b4:
// guest 0x65b2b4 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x65b2b4,0x0u,0xffu,0x1u);
case 0x65b2b6:
// guest 0x65b2b6 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65b2b6,0x4u);
case 0x65b2b7:
// guest 0x65b2b7 size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x65b2b7,0x4u);
case 0x65b2b8:
// guest 0x65b2b8 size=2 ops=1 kind=branch
return branch(0x0,0x65b2bf,0x65b2ba,op_JZ_e0d8aa90cf1c04fd(m,0x65b2b8));
case 0x65b2ba:
// guest 0x65b2ba size=3 ops=2 kind=native
op_LEA_e10cfacf0e642459(m,0x65b2ba,0xfffffffcu);
case 0x65b2bd:
// guest 0x65b2bd size=2 ops=1 kind=branch
return branch(0x0,0x65b2c1,0x65b2bf,op_JMP_7ecfd8300118249e(m,0x65b2bd));
case 0x65b2bf:
// guest 0x65b2bf size=2 ops=9 kind=native
op_XOR_d9ea3496ba8ea4db(m,0x65b2bf,0x0u,0xffu,0x1u);
case 0x65b2c1:
// guest 0x65b2c1 size=4 ops=3 kind=native
op_MOV_b7bd14c75f7c388e(m,0x65b2c1,0x10u);
case 0x65b2c5:
// guest 0x65b2c5 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65b2c5,0x4u);
case 0x65b2c6:
// guest 0x65b2c6 size=5 ops=3 kind=stop
return stop(0x65b2c6,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6664907,4]]],["CALL",null,[["ram",7208480,4]]]]
case 0x65b2cb:
// guest 0x65b2cb size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65b2cb,0x4u,0x0u,0xffu,0x1u);
case 0x65b2ce:
// guest 0x65b2ce size=3 ops=9 kind=native
op_ADD_dd995dc59bd2daeb(m,0x65b2ce,0xffffffffu,0x0u,0xffu,0x1u);
case 0x65b2d1:
// guest 0x65b2d1 size=2 ops=2 kind=branch
return branch(0x0,0x65b323,0x65b2d3,op_JNZ_5ccbdc67fb56dacb(m,0x65b2d1));
case 0x65b2d3:
// guest 0x65b2d3 size=3 ops=4 kind=native
op_XORPS_8b948ec4388f172c(m,0x65b2d3);
case 0x65b2d6:
// guest 0x65b2d6 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65b2d6,0x8a8744u,0x4u);
case 0x65b2db:
// guest 0x65b2db size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x65b2db,0x10u);
case 0x65b2df:
// guest 0x65b2df size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65b2df,0x4u);
case 0x65b2e0:
// guest 0x65b2e0 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x65b2e0,0x0u,0x4u);
case 0x65b2e2:
// guest 0x65b2e2 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65b2e2,0x4u);
case 0x65b2e3:
// guest 0x65b2e3 size=6 ops=3 kind=native
op_MOVSS_a23e2f41873b9020(m,0x65b2e3,0x1cu);
case 0x65b2e9:
// guest 0x65b2e9 size=5 ops=3 kind=stop
return stop(0x65b2e9,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6664942,4]]],["CALL",null,[["ram",7208544,4]]]]
case 0x65b2ee:
// guest 0x65b2ee size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65b2ee,0x8u,0x0u,0xffu,0x1u);
case 0x65b2f1:
// guest 0x65b2f1 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65b2f1,0x4u);
case 0x65b2f2:
// guest 0x65b2f2 size=5 ops=3 kind=stop
return stop(0x65b2f2,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6664951,4]]],["CALL",null,[["ram",6649808,4]]]]
case 0x65b2f7:
// guest 0x65b2f7 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65b2f7,0xcu,0x0u,0xffu,0x1u);
case 0x65b2fa:
// guest 0x65b2fa size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x65b2fa,0x0u,0xffu,0x1u);
case 0x65b2fc:
// guest 0x65b2fc size=2 ops=1 kind=branch
return branch(0x0,0x65b303,0x65b2fe,op_JZ_e0d8aa90cf1c04fd(m,0x65b2fc));
case 0x65b2fe:
// guest 0x65b2fe size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x65b2fe,0x0u,0x4u);
case 0x65b2ff:
// guest 0x65b2ff size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x65b2ff,0x0u,0xffu,0x1u);
case 0x65b301:
// guest 0x65b301 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x65b301,0x0u,0x4u);
case 0x65b302:
// guest 0x65b302 size=1 ops=3 kind=ret
return ret(m,0x65b302,1,0);
case 0x65b303:
// guest 0x65b303 size=4 ops=13 kind=native
op_FLD_851fb6d8c9d54586(m,0x65b303,0xcu);
case 0x65b307:
// guest 0x65b307 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x65b307,0x4u);
case 0x65b308:
// guest 0x65b308 size=3 ops=10 kind=native
op_FSTP_226493a4fbf806de(m,0x65b308,0x0u);
case 0x65b30b:
// guest 0x65b30b size=3 ops=9 kind=native
op_ADD_e76138968083786c(m,0x65b30b,0x10u,0x0u,0xffu,0x1u);
case 0x65b30e:
// guest 0x65b30e size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x65b30e,0x4u);
case 0x65b30f:
// guest 0x65b30f size=5 ops=3 kind=stop
return stop(0x65b30f,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6664980,4]]],["CALL",null,[["ram",6909160,4]]]]
case 0x65b314:
// guest 0x65b314 size=7 ops=9 kind=native
op_ADD_94e7023b1925d6ff(m,0x65b314,0xa163b8u,0x1u,0x0u,0xffu);
case 0x65b31b:
// guest 0x65b31b size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x65b31b,0x0u,0x4u);
case 0x65b31c:
// guest 0x65b31c size=5 ops=1 kind=native
op_MOV_46a8cf8eab3aa2eb(m,0x65b31c,0xa163b8u);
case 0x65b321:
// guest 0x65b321 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x65b321,0x0u,0x4u);
case 0x65b322:
// guest 0x65b322 size=1 ops=3 kind=ret
return ret(m,0x65b322,1,0);
case 0x65b323:
// guest 0x65b323 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65b323,0x8abab8u,0x4u);
case 0x65b328:
// guest 0x65b328 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x65b328,0x1u,0x4u);
case 0x65b32a:
// guest 0x65b32a size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x65b32a,0x1u,0x4u);
case 0x65b32c:
// guest 0x65b32c size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65b32c,0x8caf44u,0x4u);
case 0x65b331:
// guest 0x65b331 size=5 ops=3 kind=stop
return stop(0x65b331,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6665014,4]]],["CALL",null,[["ram",6647136,4]]]]
case 0x65b336:
// guest 0x65b336 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65b336,0x10u,0x0u,0xffu,0x1u);
case 0x65b339:
// guest 0x65b339 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x65b339,0x0u,0x4u);
case 0x65b33a:
// guest 0x65b33a size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x65b33a,0x0u,0x4u);
case 0x65b33b:
// guest 0x65b33b size=1 ops=3 kind=ret
return ret(m,0x65b33b,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_0065b370([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x65b370:
// guest 0x65b370 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x65b370,0x4u);
case 0x65b374:
// guest 0x65b374 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x65b374,0x0u,0xffu,0x1u);
case 0x65b376:
// guest 0x65b376 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65b376,0x4u);
case 0x65b377:
// guest 0x65b377 size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x65b377,0x4u);
case 0x65b378:
// guest 0x65b378 size=2 ops=1 kind=branch
return branch(0x0,0x65b37f,0x65b37a,op_JZ_e0d8aa90cf1c04fd(m,0x65b378));
case 0x65b37a:
// guest 0x65b37a size=3 ops=2 kind=native
op_LEA_e10cfacf0e642459(m,0x65b37a,0xfffffffcu);
case 0x65b37d:
// guest 0x65b37d size=2 ops=1 kind=branch
return branch(0x0,0x65b381,0x65b37f,op_JMP_7ecfd8300118249e(m,0x65b37d));
case 0x65b37f:
// guest 0x65b37f size=2 ops=9 kind=native
op_XOR_d9ea3496ba8ea4db(m,0x65b37f,0x0u,0xffu,0x1u);
case 0x65b381:
// guest 0x65b381 size=4 ops=3 kind=native
op_MOV_b7bd14c75f7c388e(m,0x65b381,0x10u);
case 0x65b385:
// guest 0x65b385 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65b385,0x4u);
case 0x65b386:
// guest 0x65b386 size=5 ops=3 kind=stop
return stop(0x65b386,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6665099,4]]],["CALL",null,[["ram",7208480,4]]]]
case 0x65b38b:
// guest 0x65b38b size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65b38b,0x4u,0x0u,0xffu,0x1u);
case 0x65b38e:
// guest 0x65b38e size=3 ops=9 kind=native
op_ADD_dd995dc59bd2daeb(m,0x65b38e,0xffffffffu,0x0u,0xffu,0x1u);
case 0x65b391:
// guest 0x65b391 size=2 ops=2 kind=branch
return branch(0x0,0x65b3e3,0x65b393,op_JNZ_5ccbdc67fb56dacb(m,0x65b391));
case 0x65b393:
// guest 0x65b393 size=3 ops=4 kind=native
op_XORPS_8b948ec4388f172c(m,0x65b393);
case 0x65b396:
// guest 0x65b396 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65b396,0x8a8744u,0x4u);
case 0x65b39b:
// guest 0x65b39b size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x65b39b,0x10u);
case 0x65b39f:
// guest 0x65b39f size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65b39f,0x4u);
case 0x65b3a0:
// guest 0x65b3a0 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x65b3a0,0x0u,0x4u);
case 0x65b3a2:
// guest 0x65b3a2 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65b3a2,0x4u);
case 0x65b3a3:
// guest 0x65b3a3 size=6 ops=3 kind=native
op_MOVSS_a23e2f41873b9020(m,0x65b3a3,0x1cu);
case 0x65b3a9:
// guest 0x65b3a9 size=5 ops=3 kind=stop
return stop(0x65b3a9,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6665134,4]]],["CALL",null,[["ram",7208544,4]]]]
case 0x65b3ae:
// guest 0x65b3ae size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65b3ae,0x8u,0x0u,0xffu,0x1u);
case 0x65b3b1:
// guest 0x65b3b1 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65b3b1,0x4u);
case 0x65b3b2:
// guest 0x65b3b2 size=5 ops=3 kind=stop
return stop(0x65b3b2,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6665143,4]]],["CALL",null,[["ram",6649808,4]]]]
case 0x65b3b7:
// guest 0x65b3b7 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65b3b7,0xcu,0x0u,0xffu,0x1u);
case 0x65b3ba:
// guest 0x65b3ba size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x65b3ba,0x0u,0xffu,0x1u);
case 0x65b3bc:
// guest 0x65b3bc size=2 ops=1 kind=branch
return branch(0x0,0x65b3c3,0x65b3be,op_JZ_e0d8aa90cf1c04fd(m,0x65b3bc));
case 0x65b3be:
// guest 0x65b3be size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x65b3be,0x0u,0x4u);
case 0x65b3bf:
// guest 0x65b3bf size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x65b3bf,0x0u,0xffu,0x1u);
case 0x65b3c1:
// guest 0x65b3c1 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x65b3c1,0x0u,0x4u);
case 0x65b3c2:
// guest 0x65b3c2 size=1 ops=3 kind=ret
return ret(m,0x65b3c2,1,0);
case 0x65b3c3:
// guest 0x65b3c3 size=4 ops=13 kind=native
op_FLD_851fb6d8c9d54586(m,0x65b3c3,0xcu);
case 0x65b3c7:
// guest 0x65b3c7 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x65b3c7,0x4u);
case 0x65b3c8:
// guest 0x65b3c8 size=3 ops=10 kind=native
op_FSTP_226493a4fbf806de(m,0x65b3c8,0x0u);
case 0x65b3cb:
// guest 0x65b3cb size=3 ops=9 kind=native
op_ADD_e76138968083786c(m,0x65b3cb,0x10u,0x0u,0xffu,0x1u);
case 0x65b3ce:
// guest 0x65b3ce size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x65b3ce,0x4u);
case 0x65b3cf:
// guest 0x65b3cf size=5 ops=3 kind=stop
return stop(0x65b3cf,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6665172,4]]],["CALL",null,[["ram",6909148,4]]]]
case 0x65b3d4:
// guest 0x65b3d4 size=7 ops=9 kind=native
op_ADD_94e7023b1925d6ff(m,0x65b3d4,0xa163b8u,0x1u,0x0u,0xffu);
case 0x65b3db:
// guest 0x65b3db size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x65b3db,0x0u,0x4u);
case 0x65b3dc:
// guest 0x65b3dc size=5 ops=1 kind=native
op_MOV_46a8cf8eab3aa2eb(m,0x65b3dc,0xa163b8u);
case 0x65b3e1:
// guest 0x65b3e1 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x65b3e1,0x0u,0x4u);
case 0x65b3e2:
// guest 0x65b3e2 size=1 ops=3 kind=ret
return ret(m,0x65b3e2,1,0);
case 0x65b3e3:
// guest 0x65b3e3 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65b3e3,0x8abab8u,0x4u);
case 0x65b3e8:
// guest 0x65b3e8 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x65b3e8,0x1u,0x4u);
case 0x65b3ea:
// guest 0x65b3ea size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x65b3ea,0x1u,0x4u);
case 0x65b3ec:
// guest 0x65b3ec size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65b3ec,0x8caf60u,0x4u);
case 0x65b3f1:
// guest 0x65b3f1 size=5 ops=3 kind=stop
return stop(0x65b3f1,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6665206,4]]],["CALL",null,[["ram",6647136,4]]]]
case 0x65b3f6:
// guest 0x65b3f6 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65b3f6,0x10u,0x0u,0xffu,0x1u);
case 0x65b3f9:
// guest 0x65b3f9 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x65b3f9,0x0u,0x4u);
case 0x65b3fa:
// guest 0x65b3fa size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x65b3fa,0x0u,0x4u);
case 0x65b3fb:
// guest 0x65b3fb size=1 ops=3 kind=ret
return ret(m,0x65b3fb,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_0065b430([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x65b430:
// guest 0x65b430 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x65b430,0x4u);
case 0x65b434:
// guest 0x65b434 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x65b434,0x0u,0xffu,0x1u);
case 0x65b436:
// guest 0x65b436 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65b436,0x4u);
case 0x65b437:
// guest 0x65b437 size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x65b437,0x4u);
case 0x65b438:
// guest 0x65b438 size=2 ops=1 kind=branch
return branch(0x0,0x65b43f,0x65b43a,op_JZ_e0d8aa90cf1c04fd(m,0x65b438));
case 0x65b43a:
// guest 0x65b43a size=3 ops=2 kind=native
op_LEA_e10cfacf0e642459(m,0x65b43a,0xfffffffcu);
case 0x65b43d:
// guest 0x65b43d size=2 ops=1 kind=branch
return branch(0x0,0x65b441,0x65b43f,op_JMP_7ecfd8300118249e(m,0x65b43d));
case 0x65b43f:
// guest 0x65b43f size=2 ops=9 kind=native
op_XOR_d9ea3496ba8ea4db(m,0x65b43f,0x0u,0xffu,0x1u);
case 0x65b441:
// guest 0x65b441 size=4 ops=3 kind=native
op_MOV_b7bd14c75f7c388e(m,0x65b441,0x10u);
case 0x65b445:
// guest 0x65b445 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65b445,0x4u);
case 0x65b446:
// guest 0x65b446 size=5 ops=3 kind=stop
return stop(0x65b446,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6665291,4]]],["CALL",null,[["ram",7208480,4]]]]
case 0x65b44b:
// guest 0x65b44b size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65b44b,0x4u,0x0u,0xffu,0x1u);
case 0x65b44e:
// guest 0x65b44e size=3 ops=9 kind=native
op_ADD_dd995dc59bd2daeb(m,0x65b44e,0xffffffffu,0x0u,0xffu,0x1u);
case 0x65b451:
// guest 0x65b451 size=2 ops=2 kind=branch
return branch(0x0,0x65b4a3,0x65b453,op_JNZ_5ccbdc67fb56dacb(m,0x65b451));
case 0x65b453:
// guest 0x65b453 size=3 ops=4 kind=native
op_XORPS_8b948ec4388f172c(m,0x65b453);
case 0x65b456:
// guest 0x65b456 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65b456,0x8a8744u,0x4u);
case 0x65b45b:
// guest 0x65b45b size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x65b45b,0x10u);
case 0x65b45f:
// guest 0x65b45f size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65b45f,0x4u);
case 0x65b460:
// guest 0x65b460 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x65b460,0x0u,0x4u);
case 0x65b462:
// guest 0x65b462 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65b462,0x4u);
case 0x65b463:
// guest 0x65b463 size=6 ops=3 kind=native
op_MOVSS_a23e2f41873b9020(m,0x65b463,0x1cu);
case 0x65b469:
// guest 0x65b469 size=5 ops=3 kind=stop
return stop(0x65b469,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6665326,4]]],["CALL",null,[["ram",7208544,4]]]]
case 0x65b46e:
// guest 0x65b46e size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65b46e,0x8u,0x0u,0xffu,0x1u);
case 0x65b471:
// guest 0x65b471 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65b471,0x4u);
case 0x65b472:
// guest 0x65b472 size=5 ops=3 kind=stop
return stop(0x65b472,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6665335,4]]],["CALL",null,[["ram",6649808,4]]]]
case 0x65b477:
// guest 0x65b477 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65b477,0xcu,0x0u,0xffu,0x1u);
case 0x65b47a:
// guest 0x65b47a size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x65b47a,0x0u,0xffu,0x1u);
case 0x65b47c:
// guest 0x65b47c size=2 ops=1 kind=branch
return branch(0x0,0x65b483,0x65b47e,op_JZ_e0d8aa90cf1c04fd(m,0x65b47c));
case 0x65b47e:
// guest 0x65b47e size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x65b47e,0x0u,0x4u);
case 0x65b47f:
// guest 0x65b47f size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x65b47f,0x0u,0xffu,0x1u);
case 0x65b481:
// guest 0x65b481 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x65b481,0x0u,0x4u);
case 0x65b482:
// guest 0x65b482 size=1 ops=3 kind=ret
return ret(m,0x65b482,1,0);
case 0x65b483:
// guest 0x65b483 size=4 ops=13 kind=native
op_FLD_851fb6d8c9d54586(m,0x65b483,0xcu);
case 0x65b487:
// guest 0x65b487 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x65b487,0x4u);
case 0x65b488:
// guest 0x65b488 size=3 ops=10 kind=native
op_FSTP_226493a4fbf806de(m,0x65b488,0x0u);
case 0x65b48b:
// guest 0x65b48b size=3 ops=9 kind=native
op_ADD_e76138968083786c(m,0x65b48b,0x10u,0x0u,0xffu,0x1u);
case 0x65b48e:
// guest 0x65b48e size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x65b48e,0x4u);
case 0x65b48f:
// guest 0x65b48f size=5 ops=3 kind=stop
return stop(0x65b48f,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6665364,4]]],["CALL",null,[["ram",6909166,4]]]]
case 0x65b494:
// guest 0x65b494 size=7 ops=9 kind=native
op_ADD_94e7023b1925d6ff(m,0x65b494,0xa163b8u,0x1u,0x0u,0xffu);
case 0x65b49b:
// guest 0x65b49b size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x65b49b,0x0u,0x4u);
case 0x65b49c:
// guest 0x65b49c size=5 ops=1 kind=native
op_MOV_46a8cf8eab3aa2eb(m,0x65b49c,0xa163b8u);
case 0x65b4a1:
// guest 0x65b4a1 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x65b4a1,0x0u,0x4u);
case 0x65b4a2:
// guest 0x65b4a2 size=1 ops=3 kind=ret
return ret(m,0x65b4a2,1,0);
case 0x65b4a3:
// guest 0x65b4a3 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65b4a3,0x8abab8u,0x4u);
case 0x65b4a8:
// guest 0x65b4a8 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x65b4a8,0x1u,0x4u);
case 0x65b4aa:
// guest 0x65b4aa size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x65b4aa,0x1u,0x4u);
case 0x65b4ac:
// guest 0x65b4ac size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65b4ac,0x8caf7cu,0x4u);
case 0x65b4b1:
// guest 0x65b4b1 size=5 ops=3 kind=stop
return stop(0x65b4b1,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6665398,4]]],["CALL",null,[["ram",6647136,4]]]]
case 0x65b4b6:
// guest 0x65b4b6 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65b4b6,0x10u,0x0u,0xffu,0x1u);
case 0x65b4b9:
// guest 0x65b4b9 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x65b4b9,0x0u,0x4u);
case 0x65b4ba:
// guest 0x65b4ba size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x65b4ba,0x0u,0x4u);
case 0x65b4bb:
// guest 0x65b4bb size=1 ops=3 kind=ret
return ret(m,0x65b4bb,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_0065b4f0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x65b4f0:
// guest 0x65b4f0 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x65b4f0,0x4u);
case 0x65b4f4:
// guest 0x65b4f4 size=3 ops=9 kind=native
op_SUB_63d014e01d912413(m,0x65b4f4,0xcu,0x0u,0xffu,0x1u);
case 0x65b4f7:
// guest 0x65b4f7 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x65b4f7,0x0u,0xffu,0x1u);
case 0x65b4f9:
// guest 0x65b4f9 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65b4f9,0x4u);
case 0x65b4fa:
// guest 0x65b4fa size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x65b4fa,0x4u);
case 0x65b4fb:
// guest 0x65b4fb size=2 ops=1 kind=branch
return branch(0x0,0x65b502,0x65b4fd,op_JZ_e0d8aa90cf1c04fd(m,0x65b4fb));
case 0x65b4fd:
// guest 0x65b4fd size=3 ops=2 kind=native
op_LEA_e10cfacf0e642459(m,0x65b4fd,0xfffffffcu);
case 0x65b500:
// guest 0x65b500 size=2 ops=1 kind=branch
return branch(0x0,0x65b504,0x65b502,op_JMP_7ecfd8300118249e(m,0x65b500));
case 0x65b502:
// guest 0x65b502 size=2 ops=9 kind=native
op_XOR_d9ea3496ba8ea4db(m,0x65b502,0x0u,0xffu,0x1u);
case 0x65b504:
// guest 0x65b504 size=4 ops=3 kind=native
op_MOV_b7bd14c75f7c388e(m,0x65b504,0x1cu);
case 0x65b508:
// guest 0x65b508 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65b508,0x4u);
case 0x65b509:
// guest 0x65b509 size=5 ops=3 kind=stop
return stop(0x65b509,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6665486,4]]],["CALL",null,[["ram",7208480,4]]]]
case 0x65b50e:
// guest 0x65b50e size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65b50e,0x4u,0x0u,0xffu,0x1u);
case 0x65b511:
// guest 0x65b511 size=3 ops=9 kind=native
op_ADD_dd995dc59bd2daeb(m,0x65b511,0xffffffffu,0x0u,0xffu,0x1u);
case 0x65b514:
// guest 0x65b514 size=2 ops=2 kind=branch
return branch(0x0,0x65b575,0x65b516,op_JNZ_5ccbdc67fb56dacb(m,0x65b514));
case 0x65b516:
// guest 0x65b516 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65b516,0x8a8744u,0x4u);
case 0x65b51b:
// guest 0x65b51b size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x65b51b,0xcu);
case 0x65b51f:
// guest 0x65b51f size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65b51f,0x4u);
case 0x65b520:
// guest 0x65b520 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x65b520,0x0u,0x4u);
case 0x65b522:
// guest 0x65b522 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65b522,0x4u);
case 0x65b523:
// guest 0x65b523 size=5 ops=3 kind=stop
return stop(0x65b523,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6665512,4]]],["CALL",null,[["ram",7208544,4]]]]
case 0x65b528:
// guest 0x65b528 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65b528,0x8u,0x0u,0xffu,0x1u);
case 0x65b52b:
// guest 0x65b52b size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65b52b,0x4u);
case 0x65b52c:
// guest 0x65b52c size=5 ops=3 kind=stop
return stop(0x65b52c,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6665521,4]]],["CALL",null,[["ram",6650032,4]]]]
case 0x65b531:
// guest 0x65b531 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65b531,0xcu,0x0u,0xffu,0x1u);
case 0x65b534:
// guest 0x65b534 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x65b534,0x0u,0xffu,0x1u);
case 0x65b536:
// guest 0x65b536 size=2 ops=1 kind=branch
return branch(0x0,0x65b540,0x65b538,op_JZ_e0d8aa90cf1c04fd(m,0x65b536));
case 0x65b538:
// guest 0x65b538 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x65b538,0x0u,0x4u);
case 0x65b539:
// guest 0x65b539 size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x65b539,0x0u,0xffu,0x1u);
case 0x65b53b:
// guest 0x65b53b size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x65b53b,0x0u,0x4u);
case 0x65b53c:
// guest 0x65b53c size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65b53c,0xcu,0x0u,0xffu,0x1u);
case 0x65b53f:
// guest 0x65b53f size=1 ops=3 kind=ret
return ret(m,0x65b53f,1,0);
case 0x65b540:
// guest 0x65b540 size=4 ops=13 kind=native
op_FLD_851fb6d8c9d54586(m,0x65b540,0x10u);
case 0x65b544:
// guest 0x65b544 size=3 ops=9 kind=native
op_SUB_63d014e01d912413(m,0x65b544,0xcu,0x0u,0xffu,0x1u);
case 0x65b547:
// guest 0x65b547 size=4 ops=11 kind=native
op_FSTP_9bde7409f91b7f41(m,0x65b547,0x8u);
case 0x65b54b:
// guest 0x65b54b size=3 ops=9 kind=native
op_ADD_e76138968083786c(m,0x65b54b,0x10u,0x0u,0xffu,0x1u);
case 0x65b54e:
// guest 0x65b54e size=4 ops=13 kind=native
op_FLD_851fb6d8c9d54586(m,0x65b54e,0x18u);
case 0x65b552:
// guest 0x65b552 size=4 ops=11 kind=native
op_FSTP_9bde7409f91b7f41(m,0x65b552,0x4u);
case 0x65b556:
// guest 0x65b556 size=4 ops=13 kind=native
op_FLD_851fb6d8c9d54586(m,0x65b556,0x14u);
case 0x65b55a:
// guest 0x65b55a size=3 ops=10 kind=native
op_FSTP_226493a4fbf806de(m,0x65b55a,0x0u);
case 0x65b55d:
// guest 0x65b55d size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x65b55d,0x4u);
case 0x65b55e:
// guest 0x65b55e size=5 ops=3 kind=stop
return stop(0x65b55e,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6665571,4]]],["CALL",null,[["ram",6909154,4]]]]
case 0x65b563:
// guest 0x65b563 size=7 ops=9 kind=native
op_ADD_94e7023b1925d6ff(m,0x65b563,0xa163b8u,0x1u,0x0u,0xffu);
case 0x65b56a:
// guest 0x65b56a size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x65b56a,0x0u,0x4u);
case 0x65b56b:
// guest 0x65b56b size=5 ops=1 kind=native
op_MOV_46a8cf8eab3aa2eb(m,0x65b56b,0xa163b8u);
case 0x65b570:
// guest 0x65b570 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x65b570,0x0u,0x4u);
case 0x65b571:
// guest 0x65b571 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65b571,0xcu,0x0u,0xffu,0x1u);
case 0x65b574:
// guest 0x65b574 size=1 ops=3 kind=ret
return ret(m,0x65b574,1,0);
case 0x65b575:
// guest 0x65b575 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65b575,0x8ab728u,0x4u);
case 0x65b57a:
// guest 0x65b57a size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x65b57a,0x1u,0x4u);
case 0x65b57c:
// guest 0x65b57c size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x65b57c,0x1u,0x4u);
case 0x65b57e:
// guest 0x65b57e size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65b57e,0x8caf98u,0x4u);
case 0x65b583:
// guest 0x65b583 size=5 ops=3 kind=stop
return stop(0x65b583,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6665608,4]]],["CALL",null,[["ram",6647136,4]]]]
case 0x65b588:
// guest 0x65b588 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65b588,0x10u,0x0u,0xffu,0x1u);
case 0x65b58b:
// guest 0x65b58b size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x65b58b,0x0u,0x4u);
case 0x65b58c:
// guest 0x65b58c size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x65b58c,0x0u,0x4u);
case 0x65b58d:
// guest 0x65b58d size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65b58d,0xcu,0x0u,0xffu,0x1u);
case 0x65b590:
// guest 0x65b590 size=1 ops=3 kind=ret
return ret(m,0x65b590,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_0065b5d0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x65b5d0:
// guest 0x65b5d0 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x65b5d0,0x4u);
case 0x65b5d4:
// guest 0x65b5d4 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x65b5d4,0x0u,0xffu,0x1u);
case 0x65b5d6:
// guest 0x65b5d6 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65b5d6,0x4u);
case 0x65b5d7:
// guest 0x65b5d7 size=2 ops=1 kind=branch
return branch(0x0,0x65b5de,0x65b5d9,op_JZ_e0d8aa90cf1c04fd(m,0x65b5d7));
case 0x65b5d9:
// guest 0x65b5d9 size=3 ops=2 kind=native
op_LEA_38244633287bb972(m,0x65b5d9,0xfffffffcu);
case 0x65b5dc:
// guest 0x65b5dc size=2 ops=1 kind=branch
return branch(0x0,0x65b5e0,0x65b5de,op_JMP_7ecfd8300118249e(m,0x65b5dc));
case 0x65b5de:
// guest 0x65b5de size=2 ops=9 kind=native
op_XOR_bad1329b5002a278(m,0x65b5de,0x0u,0xffu,0x1u);
case 0x65b5e0:
// guest 0x65b5e0 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x65b5e0,0xcu);
case 0x65b5e4:
// guest 0x65b5e4 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65b5e4,0x4u);
case 0x65b5e5:
// guest 0x65b5e5 size=5 ops=3 kind=stop
return stop(0x65b5e5,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6665706,4]]],["CALL",null,[["ram",7208480,4]]]]
case 0x65b5ea:
// guest 0x65b5ea size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65b5ea,0x4u,0x0u,0xffu,0x1u);
case 0x65b5ed:
// guest 0x65b5ed size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x65b5ed,0x0u,0xffu,0x1u);
case 0x65b5ef:
// guest 0x65b5ef size=2 ops=3 kind=branch
return branch(0x0,0x65b60b,0x65b5f1,op_JA_a99a7ce0a4a8e40b(m,0x65b5ef));
case 0x65b5f1:
// guest 0x65b5f1 size=3 ops=2 kind=native
op_LEA_130ecc3140f7774b(m,0x65b5f1,0x10u);
case 0x65b5f4:
// guest 0x65b5f4 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65b5f4,0x4u);
case 0x65b5f5:
// guest 0x65b5f5 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x65b5f5,0x0u,0x4u);
case 0x65b5f7:
// guest 0x65b5f7 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65b5f7,0x4u);
case 0x65b5f8:
// guest 0x65b5f8 size=5 ops=3 kind=stop
return stop(0x65b5f8,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6665725,4]]],["CALL",null,[["ram",6909094,4]]]]
case 0x65b5fd:
// guest 0x65b5fd size=7 ops=9 kind=native
op_ADD_94e7023b1925d6ff(m,0x65b5fd,0xa163b8u,0x1u,0x0u,0xffu);
case 0x65b604:
// guest 0x65b604 size=5 ops=1 kind=native
op_MOV_46a8cf8eab3aa2eb(m,0x65b604,0xa163b8u);
case 0x65b609:
// guest 0x65b609 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x65b609,0x0u,0x4u);
case 0x65b60a:
// guest 0x65b60a size=1 ops=3 kind=ret
return ret(m,0x65b60a,1,0);
case 0x65b60b:
// guest 0x65b60b size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x65b60b,0x0u,0x4u);
case 0x65b60c:
// guest 0x65b60c size=8 ops=3 kind=native
op_MOV_c83e06032c58640f(m,0x65b60c,0xcu,0x0u);
case 0x65b614:
// guest 0x65b614 size=8 ops=3 kind=native
op_MOV_c83e06032c58640f(m,0x65b614,0x8u,0x0u);
case 0x65b61c:
// guest 0x65b61c size=8 ops=3 kind=native
op_MOV_c83e06032c58640f(m,0x65b61c,0x4u,0x8cafb8u);
case 0x65b624:
// guest 0x65b624 size=5 ops=1 kind=stop
return stop(0x65b624,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",6647136,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_0065b660([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x65b660:
// guest 0x65b660 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x65b660,0x4u);
case 0x65b664:
// guest 0x65b664 size=3 ops=9 kind=native
op_SUB_63d014e01d912413(m,0x65b664,0x24u,0x0u,0xffu,0x1u);
case 0x65b667:
// guest 0x65b667 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x65b667,0x0u,0xffu,0x1u);
case 0x65b669:
// guest 0x65b669 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65b669,0x4u);
case 0x65b66a:
// guest 0x65b66a size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x65b66a,0x4u);
case 0x65b66b:
// guest 0x65b66b size=2 ops=1 kind=branch
return branch(0x0,0x65b672,0x65b66d,op_JZ_e0d8aa90cf1c04fd(m,0x65b66b));
case 0x65b66d:
// guest 0x65b66d size=3 ops=2 kind=native
op_LEA_e10cfacf0e642459(m,0x65b66d,0xfffffffcu);
case 0x65b670:
// guest 0x65b670 size=2 ops=1 kind=branch
return branch(0x0,0x65b674,0x65b672,op_JMP_7ecfd8300118249e(m,0x65b670));
case 0x65b672:
// guest 0x65b672 size=2 ops=9 kind=native
op_XOR_d9ea3496ba8ea4db(m,0x65b672,0x0u,0xffu,0x1u);
case 0x65b674:
// guest 0x65b674 size=4 ops=3 kind=native
op_MOV_b7bd14c75f7c388e(m,0x65b674,0x34u);
case 0x65b678:
// guest 0x65b678 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65b678,0x4u);
case 0x65b679:
// guest 0x65b679 size=5 ops=3 kind=stop
return stop(0x65b679,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6665854,4]]],["CALL",null,[["ram",7208480,4]]]]
case 0x65b67e:
// guest 0x65b67e size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65b67e,0x4u,0x0u,0xffu,0x1u);
case 0x65b681:
// guest 0x65b681 size=3 ops=9 kind=native
op_ADD_dd995dc59bd2daeb(m,0x65b681,0xfffffffdu,0x0u,0xffu,0x1u);
case 0x65b684:
// guest 0x65b684 size=6 ops=2 kind=branch
return branch(0x0,0x65b721,0x65b68a,op_JNZ_2df0f7a9aa93404c(m,0x65b684));
case 0x65b68a:
// guest 0x65b68a size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65b68a,0x8a8744u,0x4u);
case 0x65b68f:
// guest 0x65b68f size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x65b68f,0x24u);
case 0x65b693:
// guest 0x65b693 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65b693,0x4u);
case 0x65b694:
// guest 0x65b694 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x65b694,0x0u,0x4u);
case 0x65b696:
// guest 0x65b696 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65b696,0x4u);
case 0x65b697:
// guest 0x65b697 size=5 ops=3 kind=stop
return stop(0x65b697,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6665884,4]]],["CALL",null,[["ram",7208544,4]]]]
case 0x65b69c:
// guest 0x65b69c size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65b69c,0x8u,0x0u,0xffu,0x1u);
case 0x65b69f:
// guest 0x65b69f size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65b69f,0x4u);
case 0x65b6a0:
// guest 0x65b6a0 size=5 ops=3 kind=stop
return stop(0x65b6a0,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6665893,4]]],["CALL",null,[["ram",6650032,4]]]]
case 0x65b6a5:
// guest 0x65b6a5 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65b6a5,0xcu,0x0u,0xffu,0x1u);
case 0x65b6a8:
// guest 0x65b6a8 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x65b6a8,0x0u,0xffu,0x1u);
case 0x65b6aa:
// guest 0x65b6aa size=2 ops=1 kind=branch
return branch(0x0,0x65b6b4,0x65b6ac,op_JZ_e0d8aa90cf1c04fd(m,0x65b6aa));
case 0x65b6ac:
// guest 0x65b6ac size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x65b6ac,0x0u,0x4u);
case 0x65b6ad:
// guest 0x65b6ad size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x65b6ad,0x0u,0xffu,0x1u);
case 0x65b6af:
// guest 0x65b6af size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x65b6af,0x0u,0x4u);
case 0x65b6b0:
// guest 0x65b6b0 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65b6b0,0x24u,0x0u,0xffu,0x1u);
case 0x65b6b3:
// guest 0x65b6b3 size=1 ops=3 kind=ret
return ret(m,0x65b6b3,1,0);
case 0x65b6b4:
// guest 0x65b6b4 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65b6b4,0x8abf54u,0x4u);
case 0x65b6b9:
// guest 0x65b6b9 size=4 ops=2 kind=native
op_LEA_2d8411013a7e72a3(m,0x65b6b9,0x18u);
case 0x65b6bd:
// guest 0x65b6bd size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x65b6bd,0x4u);
case 0x65b6be:
// guest 0x65b6be size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x65b6be,0x1u,0x4u);
case 0x65b6c0:
// guest 0x65b6c0 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65b6c0,0x4u);
case 0x65b6c1:
// guest 0x65b6c1 size=5 ops=3 kind=stop
return stop(0x65b6c1,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6665926,4]]],["CALL",null,[["ram",7208544,4]]]]
case 0x65b6c6:
// guest 0x65b6c6 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65b6c6,0x8u,0x0u,0xffu,0x1u);
case 0x65b6c9:
// guest 0x65b6c9 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65b6c9,0x4u);
case 0x65b6ca:
// guest 0x65b6ca size=5 ops=3 kind=stop
return stop(0x65b6ca,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6665935,4]]],["CALL",null,[["ram",6650032,4]]]]
case 0x65b6cf:
// guest 0x65b6cf size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65b6cf,0xcu,0x0u,0xffu,0x1u);
case 0x65b6d2:
// guest 0x65b6d2 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x65b6d2,0x0u,0xffu,0x1u);
case 0x65b6d4:
// guest 0x65b6d4 size=2 ops=2 kind=branch
return branch(0x0,0x65b6ac,0x65b6d6,op_JNZ_5ccbdc67fb56dacb(m,0x65b6d4));
case 0x65b6d6:
// guest 0x65b6d6 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65b6d6,0x8abf28u,0x4u);
case 0x65b6db:
// guest 0x65b6db size=4 ops=2 kind=native
op_LEA_d7305c7721e4857f(m,0x65b6db,0xcu);
case 0x65b6df:
// guest 0x65b6df size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x65b6df,0x4u);
case 0x65b6e0:
// guest 0x65b6e0 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x65b6e0,0x2u,0x4u);
case 0x65b6e2:
// guest 0x65b6e2 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65b6e2,0x4u);
case 0x65b6e3:
// guest 0x65b6e3 size=5 ops=3 kind=stop
return stop(0x65b6e3,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6665960,4]]],["CALL",null,[["ram",7208544,4]]]]
case 0x65b6e8:
// guest 0x65b6e8 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65b6e8,0x8u,0x0u,0xffu,0x1u);
case 0x65b6eb:
// guest 0x65b6eb size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65b6eb,0x4u);
case 0x65b6ec:
// guest 0x65b6ec size=5 ops=3 kind=stop
return stop(0x65b6ec,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6665969,4]]],["CALL",null,[["ram",6650032,4]]]]
case 0x65b6f1:
// guest 0x65b6f1 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65b6f1,0xcu,0x0u,0xffu,0x1u);
case 0x65b6f4:
// guest 0x65b6f4 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x65b6f4,0x0u,0xffu,0x1u);
case 0x65b6f6:
// guest 0x65b6f6 size=2 ops=2 kind=branch
return branch(0x0,0x65b6ac,0x65b6f8,op_JNZ_5ccbdc67fb56dacb(m,0x65b6f6));
case 0x65b6f8:
// guest 0x65b6f8 size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x65b6f8,0x8u);
case 0x65b6fc:
// guest 0x65b6fc size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65b6fc,0x4u);
case 0x65b6fd:
// guest 0x65b6fd size=4 ops=2 kind=native
op_LEA_2d8411013a7e72a3(m,0x65b6fd,0x18u);
case 0x65b701:
// guest 0x65b701 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x65b701,0x4u);
case 0x65b702:
// guest 0x65b702 size=4 ops=2 kind=native
op_LEA_d7305c7721e4857f(m,0x65b702,0x28u);
case 0x65b706:
// guest 0x65b706 size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x65b706,0x4u);
case 0x65b707:
// guest 0x65b707 size=3 ops=2 kind=native
op_LEA_aa2be59431154840(m,0x65b707,0x10u);
case 0x65b70a:
// guest 0x65b70a size=5 ops=3 kind=stop
return stop(0x65b70a,"CALL","call-unresolved-entry"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6665999,4]]],["CALL",null,[["ram",4797264,4]]]]
case 0x65b70f:
// guest 0x65b70f size=7 ops=9 kind=native
op_ADD_94e7023b1925d6ff(m,0x65b70f,0xa163b8u,0x1u,0x0u,0xffu);
case 0x65b716:
// guest 0x65b716 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x65b716,0x0u,0x4u);
case 0x65b717:
// guest 0x65b717 size=5 ops=1 kind=native
op_MOV_46a8cf8eab3aa2eb(m,0x65b717,0xa163b8u);
case 0x65b71c:
// guest 0x65b71c size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x65b71c,0x0u,0x4u);
case 0x65b71d:
// guest 0x65b71d size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65b71d,0x24u,0x0u,0xffu,0x1u);
case 0x65b720:
// guest 0x65b720 size=1 ops=3 kind=ret
return ret(m,0x65b720,1,0);
case 0x65b721:
// guest 0x65b721 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65b721,0x8ab728u,0x4u);
case 0x65b726:
// guest 0x65b726 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65b726,0x8ab728u,0x4u);
case 0x65b72b:
// guest 0x65b72b size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65b72b,0x8ab728u,0x4u);
case 0x65b730:
// guest 0x65b730 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x65b730,0x3u,0x4u);
case 0x65b732:
// guest 0x65b732 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x65b732,0x3u,0x4u);
case 0x65b734:
// guest 0x65b734 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65b734,0x8cafccu,0x4u);
case 0x65b739:
// guest 0x65b739 size=5 ops=3 kind=stop
return stop(0x65b739,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6666046,4]]],["CALL",null,[["ram",6647136,4]]]]
case 0x65b73e:
// guest 0x65b73e size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65b73e,0x18u,0x0u,0xffu,0x1u);
case 0x65b741:
// guest 0x65b741 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x65b741,0x0u,0x4u);
case 0x65b742:
// guest 0x65b742 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x65b742,0x0u,0x4u);
case 0x65b743:
// guest 0x65b743 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65b743,0x24u,0x0u,0xffu,0x1u);
case 0x65b746:
// guest 0x65b746 size=1 ops=3 kind=ret
return ret(m,0x65b746,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_0065b780([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x65b780:
// guest 0x65b780 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x65b780,0x4u);
case 0x65b784:
// guest 0x65b784 size=3 ops=9 kind=native
op_SUB_63d014e01d912413(m,0x65b784,0x8u,0x0u,0xffu,0x1u);
case 0x65b787:
// guest 0x65b787 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x65b787,0x0u,0xffu,0x1u);
case 0x65b789:
// guest 0x65b789 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65b789,0x4u);
case 0x65b78a:
// guest 0x65b78a size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x65b78a,0x4u);
case 0x65b78b:
// guest 0x65b78b size=2 ops=1 kind=branch
return branch(0x0,0x65b792,0x65b78d,op_JZ_e0d8aa90cf1c04fd(m,0x65b78b));
case 0x65b78d:
// guest 0x65b78d size=3 ops=2 kind=native
op_LEA_e10cfacf0e642459(m,0x65b78d,0xfffffffcu);
case 0x65b790:
// guest 0x65b790 size=2 ops=1 kind=branch
return branch(0x0,0x65b794,0x65b792,op_JMP_7ecfd8300118249e(m,0x65b790));
case 0x65b792:
// guest 0x65b792 size=2 ops=9 kind=native
op_XOR_d9ea3496ba8ea4db(m,0x65b792,0x0u,0xffu,0x1u);
case 0x65b794:
// guest 0x65b794 size=4 ops=3 kind=native
op_MOV_b7bd14c75f7c388e(m,0x65b794,0x18u);
case 0x65b798:
// guest 0x65b798 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65b798,0x4u);
case 0x65b799:
// guest 0x65b799 size=5 ops=3 kind=stop
return stop(0x65b799,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6666142,4]]],["CALL",null,[["ram",7208480,4]]]]
case 0x65b79e:
// guest 0x65b79e size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65b79e,0x4u,0x0u,0xffu,0x1u);
case 0x65b7a1:
// guest 0x65b7a1 size=3 ops=9 kind=native
op_ADD_dd995dc59bd2daeb(m,0x65b7a1,0xfffffffdu,0x0u,0xffu,0x1u);
case 0x65b7a4:
// guest 0x65b7a4 size=6 ops=2 kind=branch
return branch(0x0,0x65b860,0x65b7aa,op_JNZ_2df0f7a9aa93404c(m,0x65b7a4));
case 0x65b7aa:
// guest 0x65b7aa size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65b7aa,0x8a8744u,0x4u);
case 0x65b7af:
// guest 0x65b7af size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x65b7af,0x18u);
case 0x65b7b3:
// guest 0x65b7b3 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65b7b3,0x4u);
case 0x65b7b4:
// guest 0x65b7b4 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x65b7b4,0x0u,0x4u);
case 0x65b7b6:
// guest 0x65b7b6 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65b7b6,0x4u);
case 0x65b7b7:
// guest 0x65b7b7 size=8 ops=3 kind=native
op_MOV_c83e06032c58640f(m,0x65b7b7,0x24u,0x0u);
case 0x65b7bf:
// guest 0x65b7bf size=5 ops=3 kind=stop
return stop(0x65b7bf,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6666180,4]]],["CALL",null,[["ram",7208544,4]]]]
case 0x65b7c4:
// guest 0x65b7c4 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65b7c4,0x8u,0x0u,0xffu,0x1u);
case 0x65b7c7:
// guest 0x65b7c7 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65b7c7,0x4u);
case 0x65b7c8:
// guest 0x65b7c8 size=5 ops=3 kind=stop
return stop(0x65b7c8,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6666189,4]]],["CALL",null,[["ram",6649360,4]]]]
case 0x65b7cd:
// guest 0x65b7cd size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65b7cd,0xcu,0x0u,0xffu,0x1u);
case 0x65b7d0:
// guest 0x65b7d0 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x65b7d0,0x0u,0xffu,0x1u);
case 0x65b7d2:
// guest 0x65b7d2 size=2 ops=1 kind=branch
return branch(0x0,0x65b7dc,0x65b7d4,op_JZ_e0d8aa90cf1c04fd(m,0x65b7d2));
case 0x65b7d4:
// guest 0x65b7d4 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x65b7d4,0x0u,0x4u);
case 0x65b7d5:
// guest 0x65b7d5 size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x65b7d5,0x0u,0xffu,0x1u);
case 0x65b7d7:
// guest 0x65b7d7 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x65b7d7,0x0u,0x4u);
case 0x65b7d8:
// guest 0x65b7d8 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65b7d8,0x8u,0x0u,0xffu,0x1u);
case 0x65b7db:
// guest 0x65b7db size=1 ops=3 kind=ret
return ret(m,0x65b7db,1,0);
case 0x65b7dc:
// guest 0x65b7dc size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65b7dc,0x8abf54u,0x4u);
case 0x65b7e1:
// guest 0x65b7e1 size=4 ops=2 kind=native
op_LEA_2d8411013a7e72a3(m,0x65b7e1,0xcu);
case 0x65b7e5:
// guest 0x65b7e5 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x65b7e5,0x4u);
case 0x65b7e6:
// guest 0x65b7e6 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x65b7e6,0x1u,0x4u);
case 0x65b7e8:
// guest 0x65b7e8 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65b7e8,0x4u);
case 0x65b7e9:
// guest 0x65b7e9 size=8 ops=3 kind=native
op_MOV_c83e06032c58640f(m,0x65b7e9,0x18u,0x0u);
case 0x65b7f1:
// guest 0x65b7f1 size=5 ops=3 kind=stop
return stop(0x65b7f1,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6666230,4]]],["CALL",null,[["ram",7208544,4]]]]
case 0x65b7f6:
// guest 0x65b7f6 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65b7f6,0x8u,0x0u,0xffu,0x1u);
case 0x65b7f9:
// guest 0x65b7f9 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65b7f9,0x4u);
case 0x65b7fa:
// guest 0x65b7fa size=5 ops=3 kind=stop
return stop(0x65b7fa,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6666239,4]]],["CALL",null,[["ram",6649360,4]]]]
case 0x65b7ff:
// guest 0x65b7ff size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65b7ff,0xcu,0x0u,0xffu,0x1u);
case 0x65b802:
// guest 0x65b802 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x65b802,0x0u,0xffu,0x1u);
case 0x65b804:
// guest 0x65b804 size=2 ops=2 kind=branch
return branch(0x0,0x65b7d4,0x65b806,op_JNZ_5ccbdc67fb56dacb(m,0x65b804));
case 0x65b806:
// guest 0x65b806 size=3 ops=4 kind=native
op_XORPS_8b948ec4388f172c(m,0x65b806);
case 0x65b809:
// guest 0x65b809 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65b809,0x8abf28u,0x4u);
case 0x65b80e:
// guest 0x65b80e size=4 ops=2 kind=native
op_LEA_d7305c7721e4857f(m,0x65b80e,0x10u);
case 0x65b812:
// guest 0x65b812 size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x65b812,0x4u);
case 0x65b813:
// guest 0x65b813 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x65b813,0x2u,0x4u);
case 0x65b815:
// guest 0x65b815 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65b815,0x4u);
case 0x65b816:
// guest 0x65b816 size=6 ops=3 kind=native
op_MOVSS_a23e2f41873b9020(m,0x65b816,0x1cu);
case 0x65b81c:
// guest 0x65b81c size=5 ops=3 kind=stop
return stop(0x65b81c,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6666273,4]]],["CALL",null,[["ram",7208544,4]]]]
case 0x65b821:
// guest 0x65b821 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65b821,0x8u,0x0u,0xffu,0x1u);
case 0x65b824:
// guest 0x65b824 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65b824,0x4u);
case 0x65b825:
// guest 0x65b825 size=5 ops=3 kind=stop
return stop(0x65b825,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6666282,4]]],["CALL",null,[["ram",6649808,4]]]]
case 0x65b82a:
// guest 0x65b82a size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65b82a,0xcu,0x0u,0xffu,0x1u);
case 0x65b82d:
// guest 0x65b82d size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x65b82d,0x0u,0xffu,0x1u);
case 0x65b82f:
// guest 0x65b82f size=2 ops=2 kind=branch
return branch(0x0,0x65b7d4,0x65b831,op_JNZ_5ccbdc67fb56dacb(m,0x65b82f));
case 0x65b831:
// guest 0x65b831 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x65b831,0x14u);
case 0x65b835:
// guest 0x65b835 size=4 ops=3 kind=native
op_MOV_761ebe1786ca85de(m,0x65b835,0x8u);
case 0x65b839:
// guest 0x65b839 size=6 ops=6 kind=native
op_MOVSS_b203ec040732e58a(m,0x65b839,0xcu);
case 0x65b83f:
// guest 0x65b83f size=3 ops=9 kind=native
op_AND_e824c6a44a68b1ba(m,0x65b83f,0x0u,0x3u,0xffu,0x1u);
case 0x65b842:
// guest 0x65b842 size=3 ops=9 kind=native
op_AND_b16ea681b9c9e277(m,0x65b842,0x0u,0x3u,0xffu,0x1u);
case 0x65b845:
// guest 0x65b845 size=4 ops=4 kind=native
op_LEA_3534bc1bb5ce2498(m,0x65b845,0x4u);
case 0x65b849:
// guest 0x65b849 size=5 ops=4 kind=native
op_MOVSS_c858de4e36d3bee9(m,0x65b849,0x4u);
case 0x65b84e:
// guest 0x65b84e size=7 ops=9 kind=native
op_ADD_94e7023b1925d6ff(m,0x65b84e,0xa163b8u,0x1u,0x0u,0xffu);
case 0x65b855:
// guest 0x65b855 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x65b855,0x0u,0x4u);
case 0x65b856:
// guest 0x65b856 size=5 ops=1 kind=native
op_MOV_46a8cf8eab3aa2eb(m,0x65b856,0xa163b8u);
case 0x65b85b:
// guest 0x65b85b size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x65b85b,0x0u,0x4u);
case 0x65b85c:
// guest 0x65b85c size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65b85c,0x8u,0x0u,0xffu,0x1u);
case 0x65b85f:
// guest 0x65b85f size=1 ops=3 kind=ret
return ret(m,0x65b85f,1,0);
case 0x65b860:
// guest 0x65b860 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65b860,0x8abab8u,0x4u);
case 0x65b865:
// guest 0x65b865 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65b865,0x8b26a4u,0x4u);
case 0x65b86a:
// guest 0x65b86a size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65b86a,0x8b26a4u,0x4u);
case 0x65b86f:
// guest 0x65b86f size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x65b86f,0x3u,0x4u);
case 0x65b871:
// guest 0x65b871 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x65b871,0x3u,0x4u);
case 0x65b873:
// guest 0x65b873 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65b873,0x8cafe0u,0x4u);
case 0x65b878:
// guest 0x65b878 size=5 ops=3 kind=stop
return stop(0x65b878,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6666365,4]]],["CALL",null,[["ram",6647136,4]]]]
case 0x65b87d:
// guest 0x65b87d size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65b87d,0x18u,0x0u,0xffu,0x1u);
case 0x65b880:
// guest 0x65b880 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x65b880,0x0u,0x4u);
case 0x65b881:
// guest 0x65b881 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x65b881,0x0u,0x4u);
case 0x65b882:
// guest 0x65b882 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65b882,0x8u,0x0u,0xffu,0x1u);
case 0x65b885:
// guest 0x65b885 size=1 ops=3 kind=ret
return ret(m,0x65b885,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_0065b8c0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x65b8c0:
// guest 0x65b8c0 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x65b8c0,0x4u);
case 0x65b8c1:
// guest 0x65b8c1 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x65b8c1,0x8u);
case 0x65b8c5:
// guest 0x65b8c5 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x65b8c5,0x0u,0xffu,0x1u);
case 0x65b8c7:
// guest 0x65b8c7 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65b8c7,0x4u);
case 0x65b8c8:
// guest 0x65b8c8 size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x65b8c8,0x4u);
case 0x65b8c9:
// guest 0x65b8c9 size=2 ops=1 kind=branch
return branch(0x0,0x65b8d0,0x65b8cb,op_JZ_e0d8aa90cf1c04fd(m,0x65b8c9));
case 0x65b8cb:
// guest 0x65b8cb size=3 ops=2 kind=native
op_LEA_e10cfacf0e642459(m,0x65b8cb,0xfffffffcu);
case 0x65b8ce:
// guest 0x65b8ce size=2 ops=1 kind=branch
return branch(0x0,0x65b8d2,0x65b8d0,op_JMP_7ecfd8300118249e(m,0x65b8ce));
case 0x65b8d0:
// guest 0x65b8d0 size=2 ops=9 kind=native
op_XOR_d9ea3496ba8ea4db(m,0x65b8d0,0x0u,0xffu,0x1u);
case 0x65b8d2:
// guest 0x65b8d2 size=4 ops=3 kind=native
op_MOV_b7bd14c75f7c388e(m,0x65b8d2,0x14u);
case 0x65b8d6:
// guest 0x65b8d6 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65b8d6,0x4u);
case 0x65b8d7:
// guest 0x65b8d7 size=5 ops=3 kind=stop
return stop(0x65b8d7,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6666460,4]]],["CALL",null,[["ram",7208480,4]]]]
case 0x65b8dc:
// guest 0x65b8dc size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65b8dc,0x4u,0x0u,0xffu,0x1u);
case 0x65b8df:
// guest 0x65b8df size=3 ops=9 kind=native
op_ADD_dd995dc59bd2daeb(m,0x65b8df,0xfffffffeu,0x0u,0xffu,0x1u);
case 0x65b8e2:
// guest 0x65b8e2 size=2 ops=2 kind=branch
return branch(0x0,0x65b963,0x65b8e4,op_JNZ_5ccbdc67fb56dacb(m,0x65b8e2));
case 0x65b8e4:
// guest 0x65b8e4 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65b8e4,0x8a8744u,0x4u);
case 0x65b8e9:
// guest 0x65b8e9 size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x65b8e9,0x14u);
case 0x65b8ed:
// guest 0x65b8ed size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65b8ed,0x4u);
case 0x65b8ee:
// guest 0x65b8ee size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x65b8ee,0x0u,0x4u);
case 0x65b8f0:
// guest 0x65b8f0 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65b8f0,0x4u);
case 0x65b8f1:
// guest 0x65b8f1 size=8 ops=3 kind=native
op_MOV_c83e06032c58640f(m,0x65b8f1,0x20u,0x0u);
case 0x65b8f9:
// guest 0x65b8f9 size=5 ops=3 kind=stop
return stop(0x65b8f9,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6666494,4]]],["CALL",null,[["ram",7208544,4]]]]
case 0x65b8fe:
// guest 0x65b8fe size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65b8fe,0x8u,0x0u,0xffu,0x1u);
case 0x65b901:
// guest 0x65b901 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65b901,0x4u);
case 0x65b902:
// guest 0x65b902 size=5 ops=3 kind=stop
return stop(0x65b902,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6666503,4]]],["CALL",null,[["ram",6649360,4]]]]
case 0x65b907:
// guest 0x65b907 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65b907,0xcu,0x0u,0xffu,0x1u);
case 0x65b90a:
// guest 0x65b90a size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x65b90a,0x0u,0xffu,0x1u);
case 0x65b90c:
// guest 0x65b90c size=2 ops=1 kind=branch
return branch(0x0,0x65b914,0x65b90e,op_JZ_e0d8aa90cf1c04fd(m,0x65b90c));
case 0x65b90e:
// guest 0x65b90e size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x65b90e,0x0u,0x4u);
case 0x65b90f:
// guest 0x65b90f size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x65b90f,0x0u,0xffu,0x1u);
case 0x65b911:
// guest 0x65b911 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x65b911,0x0u,0x4u);
case 0x65b912:
// guest 0x65b912 size=1 ops=4 kind=native
op_POP_14fcfe732448b21f(m,0x65b912,0x0u,0x4u);
case 0x65b913:
// guest 0x65b913 size=1 ops=3 kind=ret
return ret(m,0x65b913,1,0);
case 0x65b914:
// guest 0x65b914 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65b914,0x8abf54u,0x4u);
case 0x65b919:
// guest 0x65b919 size=4 ops=2 kind=native
op_LEA_2d8411013a7e72a3(m,0x65b919,0xcu);
case 0x65b91d:
// guest 0x65b91d size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x65b91d,0x4u);
case 0x65b91e:
// guest 0x65b91e size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x65b91e,0x1u,0x4u);
case 0x65b920:
// guest 0x65b920 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65b920,0x4u);
case 0x65b921:
// guest 0x65b921 size=8 ops=3 kind=native
op_MOV_c83e06032c58640f(m,0x65b921,0x18u,0x0u);
case 0x65b929:
// guest 0x65b929 size=5 ops=3 kind=stop
return stop(0x65b929,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6666542,4]]],["CALL",null,[["ram",7208544,4]]]]
case 0x65b92e:
// guest 0x65b92e size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65b92e,0x8u,0x0u,0xffu,0x1u);
case 0x65b931:
// guest 0x65b931 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65b931,0x4u);
case 0x65b932:
// guest 0x65b932 size=5 ops=3 kind=stop
return stop(0x65b932,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6666551,4]]],["CALL",null,[["ram",6649360,4]]]]
case 0x65b937:
// guest 0x65b937 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65b937,0xcu,0x0u,0xffu,0x1u);
case 0x65b93a:
// guest 0x65b93a size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x65b93a,0x0u,0xffu,0x1u);
case 0x65b93c:
// guest 0x65b93c size=2 ops=2 kind=branch
return branch(0x0,0x65b90e,0x65b93e,op_JNZ_5ccbdc67fb56dacb(m,0x65b93c));
case 0x65b93e:
// guest 0x65b93e size=4 ops=3 kind=native
op_MOV_3adca3e79f96a7a9(m,0x65b93e,0x10u);
case 0x65b942:
// guest 0x65b942 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x65b942,0x8u);
case 0x65b946:
// guest 0x65b946 size=3 ops=9 kind=native
op_AND_1b407fdbd20e8f15(m,0x65b946,0x0u,0x3u,0xffu,0x1u);
case 0x65b949:
// guest 0x65b949 size=3 ops=9 kind=native
op_AND_e824c6a44a68b1ba(m,0x65b949,0x0u,0x3u,0xffu,0x1u);
case 0x65b94c:
// guest 0x65b94c size=4 ops=4 kind=native
op_LEA_54f4f82b42d65ec9(m,0x65b94c,0x4u);
case 0x65b950:
// guest 0x65b950 size=3 ops=14 kind=native
op_FLD_27bacd248cf7a459(m,0x65b950,0x0u);
case 0x65b953:
// guest 0x65b953 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x65b953,0x4u);
case 0x65b954:
// guest 0x65b954 size=3 ops=10 kind=native
op_FSTP_226493a4fbf806de(m,0x65b954,0x0u);
case 0x65b957:
// guest 0x65b957 size=5 ops=3 kind=stop
return stop(0x65b957,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6666588,4]]],["CALL",null,[["ram",6646832,4]]]]
case 0x65b95c:
// guest 0x65b95c size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65b95c,0x4u,0x0u,0xffu,0x1u);
case 0x65b95f:
// guest 0x65b95f size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x65b95f,0x0u,0x4u);
case 0x65b960:
// guest 0x65b960 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x65b960,0x0u,0x4u);
case 0x65b961:
// guest 0x65b961 size=1 ops=4 kind=native
op_POP_14fcfe732448b21f(m,0x65b961,0x0u,0x4u);
case 0x65b962:
// guest 0x65b962 size=1 ops=3 kind=ret
return ret(m,0x65b962,1,0);
case 0x65b963:
// guest 0x65b963 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65b963,0x8b26a4u,0x4u);
case 0x65b968:
// guest 0x65b968 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65b968,0x8b26a4u,0x4u);
case 0x65b96d:
// guest 0x65b96d size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x65b96d,0x2u,0x4u);
case 0x65b96f:
// guest 0x65b96f size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x65b96f,0x2u,0x4u);
case 0x65b971:
// guest 0x65b971 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65b971,0x8b183cu,0x4u);
case 0x65b976:
// guest 0x65b976 size=5 ops=3 kind=stop
return stop(0x65b976,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6666619,4]]],["CALL",null,[["ram",6647136,4]]]]
case 0x65b97b:
// guest 0x65b97b size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65b97b,0x14u,0x0u,0xffu,0x1u);
case 0x65b97e:
// guest 0x65b97e size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x65b97e,0x0u,0x4u);
case 0x65b97f:
// guest 0x65b97f size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x65b97f,0x0u,0x4u);
case 0x65b980:
// guest 0x65b980 size=1 ops=4 kind=native
op_POP_14fcfe732448b21f(m,0x65b980,0x0u,0x4u);
case 0x65b981:
// guest 0x65b981 size=1 ops=3 kind=ret
return ret(m,0x65b981,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_0065b9f0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x65b9f0:
// guest 0x65b9f0 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x65b9f0,0x4u);
case 0x65b9f4:
// guest 0x65b9f4 size=3 ops=9 kind=native
op_SUB_63d014e01d912413(m,0x65b9f4,0x18u,0x0u,0xffu,0x1u);
case 0x65b9f7:
// guest 0x65b9f7 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x65b9f7,0x0u,0xffu,0x1u);
case 0x65b9f9:
// guest 0x65b9f9 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65b9f9,0x4u);
case 0x65b9fa:
// guest 0x65b9fa size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x65b9fa,0x4u);
case 0x65b9fb:
// guest 0x65b9fb size=2 ops=1 kind=branch
return branch(0x0,0x65ba02,0x65b9fd,op_JZ_e0d8aa90cf1c04fd(m,0x65b9fb));
case 0x65b9fd:
// guest 0x65b9fd size=3 ops=2 kind=native
op_LEA_e10cfacf0e642459(m,0x65b9fd,0xfffffffcu);
case 0x65ba00:
// guest 0x65ba00 size=2 ops=1 kind=branch
return branch(0x0,0x65ba04,0x65ba02,op_JMP_7ecfd8300118249e(m,0x65ba00));
case 0x65ba02:
// guest 0x65ba02 size=2 ops=9 kind=native
op_XOR_d9ea3496ba8ea4db(m,0x65ba02,0x0u,0xffu,0x1u);
case 0x65ba04:
// guest 0x65ba04 size=4 ops=3 kind=native
op_MOV_b7bd14c75f7c388e(m,0x65ba04,0x28u);
case 0x65ba08:
// guest 0x65ba08 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65ba08,0x4u);
case 0x65ba09:
// guest 0x65ba09 size=5 ops=3 kind=stop
return stop(0x65ba09,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6666766,4]]],["CALL",null,[["ram",7208480,4]]]]
case 0x65ba0e:
// guest 0x65ba0e size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65ba0e,0x4u,0x0u,0xffu,0x1u);
case 0x65ba11:
// guest 0x65ba11 size=3 ops=9 kind=native
op_ADD_dd995dc59bd2daeb(m,0x65ba11,0xffffffffu,0x0u,0xffu,0x1u);
case 0x65ba14:
// guest 0x65ba14 size=2 ops=2 kind=branch
return branch(0x0,0x65ba66,0x65ba16,op_JNZ_5ccbdc67fb56dacb(m,0x65ba14));
case 0x65ba16:
// guest 0x65ba16 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65ba16,0x8a8744u,0x4u);
case 0x65ba1b:
// guest 0x65ba1b size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x65ba1b,0xcu);
case 0x65ba1f:
// guest 0x65ba1f size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65ba1f,0x4u);
case 0x65ba20:
// guest 0x65ba20 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x65ba20,0x0u,0x4u);
case 0x65ba22:
// guest 0x65ba22 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65ba22,0x4u);
case 0x65ba23:
// guest 0x65ba23 size=5 ops=3 kind=stop
return stop(0x65ba23,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6666792,4]]],["CALL",null,[["ram",7208544,4]]]]
case 0x65ba28:
// guest 0x65ba28 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65ba28,0x8u,0x0u,0xffu,0x1u);
case 0x65ba2b:
// guest 0x65ba2b size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65ba2b,0x4u);
case 0x65ba2c:
// guest 0x65ba2c size=5 ops=3 kind=stop
return stop(0x65ba2c,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6666801,4]]],["CALL",null,[["ram",6650032,4]]]]
case 0x65ba31:
// guest 0x65ba31 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65ba31,0xcu,0x0u,0xffu,0x1u);
case 0x65ba34:
// guest 0x65ba34 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x65ba34,0x0u,0xffu,0x1u);
case 0x65ba36:
// guest 0x65ba36 size=2 ops=1 kind=branch
return branch(0x0,0x65ba40,0x65ba38,op_JZ_e0d8aa90cf1c04fd(m,0x65ba36));
case 0x65ba38:
// guest 0x65ba38 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x65ba38,0x0u,0x4u);
case 0x65ba39:
// guest 0x65ba39 size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x65ba39,0x0u,0xffu,0x1u);
case 0x65ba3b:
// guest 0x65ba3b size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x65ba3b,0x0u,0x4u);
case 0x65ba3c:
// guest 0x65ba3c size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65ba3c,0x18u,0x0u,0xffu,0x1u);
case 0x65ba3f:
// guest 0x65ba3f size=1 ops=3 kind=ret
return ret(m,0x65ba3f,1,0);
case 0x65ba40:
// guest 0x65ba40 size=3 ops=9 kind=native
op_ADD_e76138968083786c(m,0x65ba40,0x10u,0x0u,0xffu,0x1u);
case 0x65ba43:
// guest 0x65ba43 size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x65ba43,0x4u);
case 0x65ba44:
// guest 0x65ba44 size=4 ops=2 kind=native
op_LEA_2d8411013a7e72a3(m,0x65ba44,0xcu);
case 0x65ba48:
// guest 0x65ba48 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x65ba48,0x4u);
case 0x65ba49:
// guest 0x65ba49 size=4 ops=2 kind=native
op_LEA_d7305c7721e4857f(m,0x65ba49,0x1cu);
case 0x65ba4d:
// guest 0x65ba4d size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x65ba4d,0x4u);
case 0x65ba4e:
// guest 0x65ba4e size=5 ops=3 kind=stop
return stop(0x65ba4e,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6666835,4]]],["CALL",null,[["ram",6909136,4]]]]
case 0x65ba53:
// guest 0x65ba53 size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x65ba53,0x14u);
case 0x65ba57:
// guest 0x65ba57 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65ba57,0x4u);
case 0x65ba58:
// guest 0x65ba58 size=5 ops=3 kind=stop
return stop(0x65ba58,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6666845,4]]],["CALL",null,[["ram",6651696,4]]]]
case 0x65ba5d:
// guest 0x65ba5d size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65ba5d,0x4u,0x0u,0xffu,0x1u);
case 0x65ba60:
// guest 0x65ba60 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x65ba60,0x0u,0x4u);
case 0x65ba61:
// guest 0x65ba61 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x65ba61,0x0u,0x4u);
case 0x65ba62:
// guest 0x65ba62 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65ba62,0x18u,0x0u,0xffu,0x1u);
case 0x65ba65:
// guest 0x65ba65 size=1 ops=3 kind=ret
return ret(m,0x65ba65,1,0);
case 0x65ba66:
// guest 0x65ba66 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65ba66,0x8ab728u,0x4u);
case 0x65ba6b:
// guest 0x65ba6b size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x65ba6b,0x1u,0x4u);
case 0x65ba6d:
// guest 0x65ba6d size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x65ba6d,0x1u,0x4u);
case 0x65ba6f:
// guest 0x65ba6f size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65ba6f,0x8cb030u,0x4u);
case 0x65ba74:
// guest 0x65ba74 size=5 ops=3 kind=stop
return stop(0x65ba74,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6666873,4]]],["CALL",null,[["ram",6647136,4]]]]
case 0x65ba79:
// guest 0x65ba79 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65ba79,0x10u,0x0u,0xffu,0x1u);
case 0x65ba7c:
// guest 0x65ba7c size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x65ba7c,0x0u,0x4u);
case 0x65ba7d:
// guest 0x65ba7d size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x65ba7d,0x0u,0x4u);
case 0x65ba7e:
// guest 0x65ba7e size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65ba7e,0x18u,0x0u,0xffu,0x1u);
case 0x65ba81:
// guest 0x65ba81 size=1 ops=3 kind=ret
return ret(m,0x65ba81,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_0065bac0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x65bac0:
// guest 0x65bac0 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x65bac0,0x4u);
case 0x65bac4:
// guest 0x65bac4 size=3 ops=9 kind=native
op_SUB_63d014e01d912413(m,0x65bac4,0x20u,0x0u,0xffu,0x1u);
case 0x65bac7:
// guest 0x65bac7 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x65bac7,0x0u,0xffu,0x1u);
case 0x65bac9:
// guest 0x65bac9 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65bac9,0x4u);
case 0x65baca:
// guest 0x65baca size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x65baca,0x4u);
case 0x65bacb:
// guest 0x65bacb size=2 ops=1 kind=branch
return branch(0x0,0x65bad2,0x65bacd,op_JZ_e0d8aa90cf1c04fd(m,0x65bacb));
case 0x65bacd:
// guest 0x65bacd size=3 ops=2 kind=native
op_LEA_e10cfacf0e642459(m,0x65bacd,0xfffffffcu);
case 0x65bad0:
// guest 0x65bad0 size=2 ops=1 kind=branch
return branch(0x0,0x65bad4,0x65bad2,op_JMP_7ecfd8300118249e(m,0x65bad0));
case 0x65bad2:
// guest 0x65bad2 size=2 ops=9 kind=native
op_XOR_d9ea3496ba8ea4db(m,0x65bad2,0x0u,0xffu,0x1u);
case 0x65bad4:
// guest 0x65bad4 size=4 ops=3 kind=native
op_MOV_b7bd14c75f7c388e(m,0x65bad4,0x30u);
case 0x65bad8:
// guest 0x65bad8 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65bad8,0x4u);
case 0x65bad9:
// guest 0x65bad9 size=5 ops=3 kind=stop
return stop(0x65bad9,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6666974,4]]],["CALL",null,[["ram",7208480,4]]]]
case 0x65bade:
// guest 0x65bade size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65bade,0x4u,0x0u,0xffu,0x1u);
case 0x65bae1:
// guest 0x65bae1 size=3 ops=9 kind=native
op_ADD_dd995dc59bd2daeb(m,0x65bae1,0xffffffffu,0x0u,0xffu,0x1u);
case 0x65bae4:
// guest 0x65bae4 size=2 ops=2 kind=branch
return branch(0x0,0x65bb36,0x65bae6,op_JNZ_5ccbdc67fb56dacb(m,0x65bae4));
case 0x65bae6:
// guest 0x65bae6 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65bae6,0x8a8744u,0x4u);
case 0x65baeb:
// guest 0x65baeb size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x65baeb,0xcu);
case 0x65baef:
// guest 0x65baef size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65baef,0x4u);
case 0x65baf0:
// guest 0x65baf0 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x65baf0,0x0u,0x4u);
case 0x65baf2:
// guest 0x65baf2 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65baf2,0x4u);
case 0x65baf3:
// guest 0x65baf3 size=5 ops=3 kind=stop
return stop(0x65baf3,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6667000,4]]],["CALL",null,[["ram",7208544,4]]]]
case 0x65baf8:
// guest 0x65baf8 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65baf8,0x8u,0x0u,0xffu,0x1u);
case 0x65bafb:
// guest 0x65bafb size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65bafb,0x4u);
case 0x65bafc:
// guest 0x65bafc size=5 ops=3 kind=stop
return stop(0x65bafc,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6667009,4]]],["CALL",null,[["ram",6650192,4]]]]
case 0x65bb01:
// guest 0x65bb01 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65bb01,0xcu,0x0u,0xffu,0x1u);
case 0x65bb04:
// guest 0x65bb04 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x65bb04,0x0u,0xffu,0x1u);
case 0x65bb06:
// guest 0x65bb06 size=2 ops=1 kind=branch
return branch(0x0,0x65bb10,0x65bb08,op_JZ_e0d8aa90cf1c04fd(m,0x65bb06));
case 0x65bb08:
// guest 0x65bb08 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x65bb08,0x0u,0x4u);
case 0x65bb09:
// guest 0x65bb09 size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x65bb09,0x0u,0xffu,0x1u);
case 0x65bb0b:
// guest 0x65bb0b size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x65bb0b,0x0u,0x4u);
case 0x65bb0c:
// guest 0x65bb0c size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65bb0c,0x20u,0x0u,0xffu,0x1u);
case 0x65bb0f:
// guest 0x65bb0f size=1 ops=3 kind=ret
return ret(m,0x65bb0f,1,0);
case 0x65bb10:
// guest 0x65bb10 size=3 ops=9 kind=native
op_ADD_e76138968083786c(m,0x65bb10,0x10u,0x0u,0xffu,0x1u);
case 0x65bb13:
// guest 0x65bb13 size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x65bb13,0x4u);
case 0x65bb14:
// guest 0x65bb14 size=4 ops=2 kind=native
op_LEA_2d8411013a7e72a3(m,0x65bb14,0xcu);
case 0x65bb18:
// guest 0x65bb18 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x65bb18,0x4u);
case 0x65bb19:
// guest 0x65bb19 size=4 ops=2 kind=native
op_LEA_d7305c7721e4857f(m,0x65bb19,0x20u);
case 0x65bb1d:
// guest 0x65bb1d size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x65bb1d,0x4u);
case 0x65bb1e:
// guest 0x65bb1e size=5 ops=3 kind=stop
return stop(0x65bb1e,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6667043,4]]],["CALL",null,[["ram",6909202,4]]]]
case 0x65bb23:
// guest 0x65bb23 size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x65bb23,0x18u);
case 0x65bb27:
// guest 0x65bb27 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65bb27,0x4u);
case 0x65bb28:
// guest 0x65bb28 size=5 ops=3 kind=stop
return stop(0x65bb28,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6667053,4]]],["CALL",null,[["ram",6651856,4]]]]
case 0x65bb2d:
// guest 0x65bb2d size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65bb2d,0x4u,0x0u,0xffu,0x1u);
case 0x65bb30:
// guest 0x65bb30 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x65bb30,0x0u,0x4u);
case 0x65bb31:
// guest 0x65bb31 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x65bb31,0x0u,0x4u);
case 0x65bb32:
// guest 0x65bb32 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65bb32,0x20u,0x0u,0xffu,0x1u);
case 0x65bb35:
// guest 0x65bb35 size=1 ops=3 kind=ret
return ret(m,0x65bb35,1,0);
case 0x65bb36:
// guest 0x65bb36 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65bb36,0x8b6a60u,0x4u);
case 0x65bb3b:
// guest 0x65bb3b size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x65bb3b,0x1u,0x4u);
case 0x65bb3d:
// guest 0x65bb3d size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x65bb3d,0x1u,0x4u);
case 0x65bb3f:
// guest 0x65bb3f size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65bb3f,0x8cb04cu,0x4u);
case 0x65bb44:
// guest 0x65bb44 size=5 ops=3 kind=stop
return stop(0x65bb44,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6667081,4]]],["CALL",null,[["ram",6647136,4]]]]
case 0x65bb49:
// guest 0x65bb49 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65bb49,0x10u,0x0u,0xffu,0x1u);
case 0x65bb4c:
// guest 0x65bb4c size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x65bb4c,0x0u,0x4u);
case 0x65bb4d:
// guest 0x65bb4d size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x65bb4d,0x0u,0x4u);
case 0x65bb4e:
// guest 0x65bb4e size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65bb4e,0x20u,0x0u,0xffu,0x1u);
case 0x65bb51:
// guest 0x65bb51 size=1 ops=3 kind=ret
return ret(m,0x65bb51,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_0065bb90([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x65bb90:
// guest 0x65bb90 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x65bb90,0x4u);
case 0x65bb94:
// guest 0x65bb94 size=3 ops=9 kind=native
op_SUB_63d014e01d912413(m,0x65bb94,0x18u,0x0u,0xffu,0x1u);
case 0x65bb97:
// guest 0x65bb97 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x65bb97,0x0u,0xffu,0x1u);
case 0x65bb99:
// guest 0x65bb99 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65bb99,0x4u);
case 0x65bb9a:
// guest 0x65bb9a size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x65bb9a,0x4u);
case 0x65bb9b:
// guest 0x65bb9b size=2 ops=1 kind=branch
return branch(0x0,0x65bba2,0x65bb9d,op_JZ_e0d8aa90cf1c04fd(m,0x65bb9b));
case 0x65bb9d:
// guest 0x65bb9d size=3 ops=2 kind=native
op_LEA_e10cfacf0e642459(m,0x65bb9d,0xfffffffcu);
case 0x65bba0:
// guest 0x65bba0 size=2 ops=1 kind=branch
return branch(0x0,0x65bba4,0x65bba2,op_JMP_7ecfd8300118249e(m,0x65bba0));
case 0x65bba2:
// guest 0x65bba2 size=2 ops=9 kind=native
op_XOR_d9ea3496ba8ea4db(m,0x65bba2,0x0u,0xffu,0x1u);
case 0x65bba4:
// guest 0x65bba4 size=4 ops=3 kind=native
op_MOV_b7bd14c75f7c388e(m,0x65bba4,0x28u);
case 0x65bba8:
// guest 0x65bba8 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65bba8,0x4u);
case 0x65bba9:
// guest 0x65bba9 size=5 ops=3 kind=stop
return stop(0x65bba9,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6667182,4]]],["CALL",null,[["ram",7208480,4]]]]
case 0x65bbae:
// guest 0x65bbae size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65bbae,0x4u,0x0u,0xffu,0x1u);
case 0x65bbb1:
// guest 0x65bbb1 size=3 ops=9 kind=native
op_ADD_dd995dc59bd2daeb(m,0x65bbb1,0xffffffffu,0x0u,0xffu,0x1u);
case 0x65bbb4:
// guest 0x65bbb4 size=2 ops=2 kind=branch
return branch(0x0,0x65bc06,0x65bbb6,op_JNZ_5ccbdc67fb56dacb(m,0x65bbb4));
case 0x65bbb6:
// guest 0x65bbb6 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65bbb6,0x8a8744u,0x4u);
case 0x65bbbb:
// guest 0x65bbbb size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x65bbbb,0xcu);
case 0x65bbbf:
// guest 0x65bbbf size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65bbbf,0x4u);
case 0x65bbc0:
// guest 0x65bbc0 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x65bbc0,0x0u,0x4u);
case 0x65bbc2:
// guest 0x65bbc2 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65bbc2,0x4u);
case 0x65bbc3:
// guest 0x65bbc3 size=5 ops=3 kind=stop
return stop(0x65bbc3,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6667208,4]]],["CALL",null,[["ram",7208544,4]]]]
case 0x65bbc8:
// guest 0x65bbc8 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65bbc8,0x8u,0x0u,0xffu,0x1u);
case 0x65bbcb:
// guest 0x65bbcb size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65bbcb,0x4u);
case 0x65bbcc:
// guest 0x65bbcc size=5 ops=3 kind=stop
return stop(0x65bbcc,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6667217,4]]],["CALL",null,[["ram",6650032,4]]]]
case 0x65bbd1:
// guest 0x65bbd1 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65bbd1,0xcu,0x0u,0xffu,0x1u);
case 0x65bbd4:
// guest 0x65bbd4 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x65bbd4,0x0u,0xffu,0x1u);
case 0x65bbd6:
// guest 0x65bbd6 size=2 ops=1 kind=branch
return branch(0x0,0x65bbe0,0x65bbd8,op_JZ_e0d8aa90cf1c04fd(m,0x65bbd6));
case 0x65bbd8:
// guest 0x65bbd8 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x65bbd8,0x0u,0x4u);
case 0x65bbd9:
// guest 0x65bbd9 size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x65bbd9,0x0u,0xffu,0x1u);
case 0x65bbdb:
// guest 0x65bbdb size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x65bbdb,0x0u,0x4u);
case 0x65bbdc:
// guest 0x65bbdc size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65bbdc,0x18u,0x0u,0xffu,0x1u);
case 0x65bbdf:
// guest 0x65bbdf size=1 ops=3 kind=ret
return ret(m,0x65bbdf,1,0);
case 0x65bbe0:
// guest 0x65bbe0 size=3 ops=9 kind=native
op_ADD_e76138968083786c(m,0x65bbe0,0x10u,0x0u,0xffu,0x1u);
case 0x65bbe3:
// guest 0x65bbe3 size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x65bbe3,0x4u);
case 0x65bbe4:
// guest 0x65bbe4 size=4 ops=2 kind=native
op_LEA_2d8411013a7e72a3(m,0x65bbe4,0xcu);
case 0x65bbe8:
// guest 0x65bbe8 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x65bbe8,0x4u);
case 0x65bbe9:
// guest 0x65bbe9 size=4 ops=2 kind=native
op_LEA_d7305c7721e4857f(m,0x65bbe9,0x1cu);
case 0x65bbed:
// guest 0x65bbed size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x65bbed,0x4u);
case 0x65bbee:
// guest 0x65bbee size=5 ops=3 kind=stop
return stop(0x65bbee,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6667251,4]]],["CALL",null,[["ram",6909142,4]]]]
case 0x65bbf3:
// guest 0x65bbf3 size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x65bbf3,0x14u);
case 0x65bbf7:
// guest 0x65bbf7 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65bbf7,0x4u);
case 0x65bbf8:
// guest 0x65bbf8 size=5 ops=3 kind=stop
return stop(0x65bbf8,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6667261,4]]],["CALL",null,[["ram",6651696,4]]]]
case 0x65bbfd:
// guest 0x65bbfd size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65bbfd,0x4u,0x0u,0xffu,0x1u);
case 0x65bc00:
// guest 0x65bc00 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x65bc00,0x0u,0x4u);
case 0x65bc01:
// guest 0x65bc01 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x65bc01,0x0u,0x4u);
case 0x65bc02:
// guest 0x65bc02 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65bc02,0x18u,0x0u,0xffu,0x1u);
case 0x65bc05:
// guest 0x65bc05 size=1 ops=3 kind=ret
return ret(m,0x65bc05,1,0);
case 0x65bc06:
// guest 0x65bc06 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65bc06,0x8ab728u,0x4u);
case 0x65bc0b:
// guest 0x65bc0b size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x65bc0b,0x1u,0x4u);
case 0x65bc0d:
// guest 0x65bc0d size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x65bc0d,0x1u,0x4u);
case 0x65bc0f:
// guest 0x65bc0f size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65bc0f,0x8cb06cu,0x4u);
case 0x65bc14:
// guest 0x65bc14 size=5 ops=3 kind=stop
return stop(0x65bc14,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6667289,4]]],["CALL",null,[["ram",6647136,4]]]]
case 0x65bc19:
// guest 0x65bc19 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65bc19,0x10u,0x0u,0xffu,0x1u);
case 0x65bc1c:
// guest 0x65bc1c size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x65bc1c,0x0u,0x4u);
case 0x65bc1d:
// guest 0x65bc1d size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x65bc1d,0x0u,0x4u);
case 0x65bc1e:
// guest 0x65bc1e size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65bc1e,0x18u,0x0u,0xffu,0x1u);
case 0x65bc21:
// guest 0x65bc21 size=1 ops=3 kind=ret
return ret(m,0x65bc21,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_0065bc60([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x65bc60:
// guest 0x65bc60 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x65bc60,0x4u);
case 0x65bc64:
// guest 0x65bc64 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x65bc64,0x0u,0xffu,0x1u);
case 0x65bc66:
// guest 0x65bc66 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65bc66,0x4u);
case 0x65bc67:
// guest 0x65bc67 size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x65bc67,0x4u);
case 0x65bc68:
// guest 0x65bc68 size=2 ops=1 kind=branch
return branch(0x0,0x65bc6f,0x65bc6a,op_JZ_e0d8aa90cf1c04fd(m,0x65bc68));
case 0x65bc6a:
// guest 0x65bc6a size=3 ops=2 kind=native
op_LEA_e10cfacf0e642459(m,0x65bc6a,0xfffffffcu);
case 0x65bc6d:
// guest 0x65bc6d size=2 ops=1 kind=branch
return branch(0x0,0x65bc71,0x65bc6f,op_JMP_7ecfd8300118249e(m,0x65bc6d));
case 0x65bc6f:
// guest 0x65bc6f size=2 ops=9 kind=native
op_XOR_d9ea3496ba8ea4db(m,0x65bc6f,0x0u,0xffu,0x1u);
case 0x65bc71:
// guest 0x65bc71 size=4 ops=3 kind=native
op_MOV_b7bd14c75f7c388e(m,0x65bc71,0x10u);
case 0x65bc75:
// guest 0x65bc75 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65bc75,0x4u);
case 0x65bc76:
// guest 0x65bc76 size=5 ops=3 kind=stop
return stop(0x65bc76,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6667387,4]]],["CALL",null,[["ram",7208480,4]]]]
case 0x65bc7b:
// guest 0x65bc7b size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65bc7b,0x4u,0x0u,0xffu,0x1u);
case 0x65bc7e:
// guest 0x65bc7e size=3 ops=9 kind=native
op_ADD_dd995dc59bd2daeb(m,0x65bc7e,0xffffffffu,0x0u,0xffu,0x1u);
case 0x65bc81:
// guest 0x65bc81 size=2 ops=2 kind=branch
return branch(0x0,0x65bccd,0x65bc83,op_JNZ_5ccbdc67fb56dacb(m,0x65bc81));
case 0x65bc83:
// guest 0x65bc83 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65bc83,0x8a8744u,0x4u);
case 0x65bc88:
// guest 0x65bc88 size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x65bc88,0x10u);
case 0x65bc8c:
// guest 0x65bc8c size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65bc8c,0x4u);
case 0x65bc8d:
// guest 0x65bc8d size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x65bc8d,0x0u,0x4u);
case 0x65bc8f:
// guest 0x65bc8f size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65bc8f,0x4u);
case 0x65bc90:
// guest 0x65bc90 size=8 ops=3 kind=native
op_MOV_c83e06032c58640f(m,0x65bc90,0x1cu,0x0u);
case 0x65bc98:
// guest 0x65bc98 size=5 ops=3 kind=stop
return stop(0x65bc98,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6667421,4]]],["CALL",null,[["ram",7208544,4]]]]
case 0x65bc9d:
// guest 0x65bc9d size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65bc9d,0x8u,0x0u,0xffu,0x1u);
case 0x65bca0:
// guest 0x65bca0 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65bca0,0x4u);
case 0x65bca1:
// guest 0x65bca1 size=5 ops=3 kind=stop
return stop(0x65bca1,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6667430,4]]],["CALL",null,[["ram",6649360,4]]]]
case 0x65bca6:
// guest 0x65bca6 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65bca6,0xcu,0x0u,0xffu,0x1u);
case 0x65bca9:
// guest 0x65bca9 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x65bca9,0x0u,0xffu,0x1u);
case 0x65bcab:
// guest 0x65bcab size=2 ops=1 kind=branch
return branch(0x0,0x65bcb2,0x65bcad,op_JZ_e0d8aa90cf1c04fd(m,0x65bcab));
case 0x65bcad:
// guest 0x65bcad size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x65bcad,0x0u,0x4u);
case 0x65bcae:
// guest 0x65bcae size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x65bcae,0x0u,0xffu,0x1u);
case 0x65bcb0:
// guest 0x65bcb0 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x65bcb0,0x0u,0x4u);
case 0x65bcb1:
// guest 0x65bcb1 size=1 ops=3 kind=ret
return ret(m,0x65bcb1,1,0);
case 0x65bcb2:
// guest 0x65bcb2 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x65bcb2,0xcu);
case 0x65bcb6:
// guest 0x65bcb6 size=3 ops=9 kind=native
op_AND_e824c6a44a68b1ba(m,0x65bcb6,0x0u,0x3u,0xffu,0x1u);
case 0x65bcb9:
// guest 0x65bcb9 size=3 ops=9 kind=native
op_ADD_43691787b2d66d81(m,0x65bcb9,0x1u,0x0u,0xffu);
case 0x65bcbc:
// guest 0x65bcbc size=3 ops=41 kind=native
op_SHL_ee3c921f159e43e2(m,0x65bcbc,0x4u,0x1fu,0x0u,0x1u,0xffu);
case 0x65bcbf:
// guest 0x65bcbf size=2 ops=9 kind=native
op_ADD_c750930870884f31(m,0x65bcbf,0x0u,0xffu,0x1u);
case 0x65bcc1:
// guest 0x65bcc1 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65bcc1,0x4u);
case 0x65bcc2:
// guest 0x65bcc2 size=5 ops=3 kind=stop
return stop(0x65bcc2,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6667463,4]]],["CALL",null,[["ram",6651696,4]]]]
case 0x65bcc7:
// guest 0x65bcc7 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65bcc7,0x4u,0x0u,0xffu,0x1u);
case 0x65bcca:
// guest 0x65bcca size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x65bcca,0x0u,0x4u);
case 0x65bccb:
// guest 0x65bccb size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x65bccb,0x0u,0x4u);
case 0x65bccc:
// guest 0x65bccc size=1 ops=3 kind=ret
return ret(m,0x65bccc,1,0);
case 0x65bccd:
// guest 0x65bccd size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65bccd,0x8b26a4u,0x4u);
case 0x65bcd2:
// guest 0x65bcd2 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x65bcd2,0x1u,0x4u);
case 0x65bcd4:
// guest 0x65bcd4 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x65bcd4,0x1u,0x4u);
case 0x65bcd6:
// guest 0x65bcd6 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65bcd6,0x8cb088u,0x4u);
case 0x65bcdb:
// guest 0x65bcdb size=5 ops=3 kind=stop
return stop(0x65bcdb,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6667488,4]]],["CALL",null,[["ram",6647136,4]]]]
case 0x65bce0:
// guest 0x65bce0 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65bce0,0x10u,0x0u,0xffu,0x1u);
case 0x65bce3:
// guest 0x65bce3 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x65bce3,0x0u,0x4u);
case 0x65bce4:
// guest 0x65bce4 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x65bce4,0x0u,0x4u);
case 0x65bce5:
// guest 0x65bce5 size=1 ops=3 kind=ret
return ret(m,0x65bce5,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_0065bd50([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x65bd50:
// guest 0x65bd50 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x65bd50,0x4u);
case 0x65bd54:
// guest 0x65bd54 size=3 ops=9 kind=native
op_SUB_63d014e01d912413(m,0x65bd54,0xcu,0x0u,0xffu,0x1u);
case 0x65bd57:
// guest 0x65bd57 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x65bd57,0x0u,0xffu,0x1u);
case 0x65bd59:
// guest 0x65bd59 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65bd59,0x4u);
case 0x65bd5a:
// guest 0x65bd5a size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x65bd5a,0x4u);
case 0x65bd5b:
// guest 0x65bd5b size=2 ops=1 kind=branch
return branch(0x0,0x65bd62,0x65bd5d,op_JZ_e0d8aa90cf1c04fd(m,0x65bd5b));
case 0x65bd5d:
// guest 0x65bd5d size=3 ops=2 kind=native
op_LEA_e10cfacf0e642459(m,0x65bd5d,0xfffffffcu);
case 0x65bd60:
// guest 0x65bd60 size=2 ops=1 kind=branch
return branch(0x0,0x65bd64,0x65bd62,op_JMP_7ecfd8300118249e(m,0x65bd60));
case 0x65bd62:
// guest 0x65bd62 size=2 ops=9 kind=native
op_XOR_d9ea3496ba8ea4db(m,0x65bd62,0x0u,0xffu,0x1u);
case 0x65bd64:
// guest 0x65bd64 size=4 ops=3 kind=native
op_MOV_b7bd14c75f7c388e(m,0x65bd64,0x1cu);
case 0x65bd68:
// guest 0x65bd68 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65bd68,0x4u);
case 0x65bd69:
// guest 0x65bd69 size=5 ops=3 kind=stop
return stop(0x65bd69,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6667630,4]]],["CALL",null,[["ram",7208480,4]]]]
case 0x65bd6e:
// guest 0x65bd6e size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65bd6e,0x4u,0x0u,0xffu,0x1u);
case 0x65bd71:
// guest 0x65bd71 size=3 ops=9 kind=native
op_ADD_dd995dc59bd2daeb(m,0x65bd71,0xfffffffcu,0x0u,0xffu,0x1u);
case 0x65bd74:
// guest 0x65bd74 size=6 ops=2 kind=branch
return branch(0x0,0x65be6e,0x65bd7a,op_JNZ_2df0f7a9aa93404c(m,0x65bd74));
case 0x65bd7a:
// guest 0x65bd7a size=3 ops=4 kind=native
op_XORPS_8b948ec4388f172c(m,0x65bd7a);
case 0x65bd7d:
// guest 0x65bd7d size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65bd7d,0x8a8744u,0x4u);
case 0x65bd82:
// guest 0x65bd82 size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x65bd82,0x14u);
case 0x65bd86:
// guest 0x65bd86 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65bd86,0x4u);
case 0x65bd87:
// guest 0x65bd87 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x65bd87,0x0u,0x4u);
case 0x65bd89:
// guest 0x65bd89 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65bd89,0x4u);
case 0x65bd8a:
// guest 0x65bd8a size=6 ops=3 kind=native
op_MOVSS_a23e2f41873b9020(m,0x65bd8a,0x20u);
case 0x65bd90:
// guest 0x65bd90 size=5 ops=3 kind=stop
return stop(0x65bd90,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6667669,4]]],["CALL",null,[["ram",7208544,4]]]]
case 0x65bd95:
// guest 0x65bd95 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65bd95,0x8u,0x0u,0xffu,0x1u);
case 0x65bd98:
// guest 0x65bd98 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65bd98,0x4u);
case 0x65bd99:
// guest 0x65bd99 size=5 ops=3 kind=stop
return stop(0x65bd99,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6667678,4]]],["CALL",null,[["ram",6649808,4]]]]
case 0x65bd9e:
// guest 0x65bd9e size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65bd9e,0xcu,0x0u,0xffu,0x1u);
case 0x65bda1:
// guest 0x65bda1 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x65bda1,0x0u,0xffu,0x1u);
case 0x65bda3:
// guest 0x65bda3 size=2 ops=1 kind=branch
return branch(0x0,0x65bdad,0x65bda5,op_JZ_e0d8aa90cf1c04fd(m,0x65bda3));
case 0x65bda5:
// guest 0x65bda5 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x65bda5,0x0u,0x4u);
case 0x65bda6:
// guest 0x65bda6 size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x65bda6,0x0u,0xffu,0x1u);
case 0x65bda8:
// guest 0x65bda8 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x65bda8,0x0u,0x4u);
case 0x65bda9:
// guest 0x65bda9 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65bda9,0xcu,0x0u,0xffu,0x1u);
case 0x65bdac:
// guest 0x65bdac size=1 ops=3 kind=ret
return ret(m,0x65bdac,1,0);
case 0x65bdad:
// guest 0x65bdad size=3 ops=4 kind=native
op_XORPS_8b948ec4388f172c(m,0x65bdad);
case 0x65bdb0:
// guest 0x65bdb0 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65bdb0,0x8abf54u,0x4u);
case 0x65bdb5:
// guest 0x65bdb5 size=4 ops=2 kind=native
op_LEA_2d8411013a7e72a3(m,0x65bdb5,0x10u);
case 0x65bdb9:
// guest 0x65bdb9 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x65bdb9,0x4u);
case 0x65bdba:
// guest 0x65bdba size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x65bdba,0x1u,0x4u);
case 0x65bdbc:
// guest 0x65bdbc size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65bdbc,0x4u);
case 0x65bdbd:
// guest 0x65bdbd size=6 ops=3 kind=native
op_MOVSS_a23e2f41873b9020(m,0x65bdbd,0x1cu);
case 0x65bdc3:
// guest 0x65bdc3 size=5 ops=3 kind=stop
return stop(0x65bdc3,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6667720,4]]],["CALL",null,[["ram",7208544,4]]]]
case 0x65bdc8:
// guest 0x65bdc8 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65bdc8,0x8u,0x0u,0xffu,0x1u);
case 0x65bdcb:
// guest 0x65bdcb size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65bdcb,0x4u);
case 0x65bdcc:
// guest 0x65bdcc size=5 ops=3 kind=stop
return stop(0x65bdcc,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6667729,4]]],["CALL",null,[["ram",6649808,4]]]]
case 0x65bdd1:
// guest 0x65bdd1 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65bdd1,0xcu,0x0u,0xffu,0x1u);
case 0x65bdd4:
// guest 0x65bdd4 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x65bdd4,0x0u,0xffu,0x1u);
case 0x65bdd6:
// guest 0x65bdd6 size=2 ops=2 kind=branch
return branch(0x0,0x65bda5,0x65bdd8,op_JNZ_5ccbdc67fb56dacb(m,0x65bdd6));
case 0x65bdd8:
// guest 0x65bdd8 size=3 ops=4 kind=native
op_XORPS_8b948ec4388f172c(m,0x65bdd8);
case 0x65bddb:
// guest 0x65bddb size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65bddb,0x8abf28u,0x4u);
case 0x65bde0:
// guest 0x65bde0 size=4 ops=2 kind=native
op_LEA_d7305c7721e4857f(m,0x65bde0,0xcu);
case 0x65bde4:
// guest 0x65bde4 size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x65bde4,0x4u);
case 0x65bde5:
// guest 0x65bde5 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x65bde5,0x2u,0x4u);
case 0x65bde7:
// guest 0x65bde7 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65bde7,0x4u);
case 0x65bde8:
// guest 0x65bde8 size=6 ops=3 kind=native
op_MOVSS_a23e2f41873b9020(m,0x65bde8,0x18u);
case 0x65bdee:
// guest 0x65bdee size=5 ops=3 kind=stop
return stop(0x65bdee,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6667763,4]]],["CALL",null,[["ram",7208544,4]]]]
case 0x65bdf3:
// guest 0x65bdf3 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65bdf3,0x8u,0x0u,0xffu,0x1u);
case 0x65bdf6:
// guest 0x65bdf6 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65bdf6,0x4u);
case 0x65bdf7:
// guest 0x65bdf7 size=5 ops=3 kind=stop
return stop(0x65bdf7,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6667772,4]]],["CALL",null,[["ram",6649808,4]]]]
case 0x65bdfc:
// guest 0x65bdfc size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65bdfc,0xcu,0x0u,0xffu,0x1u);
case 0x65bdff:
// guest 0x65bdff size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x65bdff,0x0u,0xffu,0x1u);
case 0x65be01:
// guest 0x65be01 size=2 ops=2 kind=branch
return branch(0x0,0x65bda5,0x65be03,op_JNZ_5ccbdc67fb56dacb(m,0x65be01));
case 0x65be03:
// guest 0x65be03 size=3 ops=4 kind=native
op_XORPS_8b948ec4388f172c(m,0x65be03);
case 0x65be06:
// guest 0x65be06 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65be06,0x8aca68u,0x4u);
case 0x65be0b:
// guest 0x65be0b size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x65be0b,0x1cu);
case 0x65be0f:
// guest 0x65be0f size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65be0f,0x4u);
case 0x65be10:
// guest 0x65be10 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x65be10,0x3u,0x4u);
case 0x65be12:
// guest 0x65be12 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65be12,0x4u);
case 0x65be13:
// guest 0x65be13 size=6 ops=3 kind=native
op_MOVSS_a23e2f41873b9020(m,0x65be13,0x28u);
case 0x65be19:
// guest 0x65be19 size=5 ops=3 kind=stop
return stop(0x65be19,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6667806,4]]],["CALL",null,[["ram",7208544,4]]]]
case 0x65be1e:
// guest 0x65be1e size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65be1e,0x8u,0x0u,0xffu,0x1u);
case 0x65be21:
// guest 0x65be21 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65be21,0x4u);
case 0x65be22:
// guest 0x65be22 size=5 ops=3 kind=stop
return stop(0x65be22,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6667815,4]]],["CALL",null,[["ram",6649808,4]]]]
case 0x65be27:
// guest 0x65be27 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65be27,0xcu,0x0u,0xffu,0x1u);
case 0x65be2a:
// guest 0x65be2a size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x65be2a,0x0u,0xffu,0x1u);
case 0x65be2c:
// guest 0x65be2c size=6 ops=2 kind=branch
return branch(0x0,0x65bda5,0x65be32,op_JNZ_2df0f7a9aa93404c(m,0x65be2c));
case 0x65be32:
// guest 0x65be32 size=4 ops=13 kind=native
op_FLD_851fb6d8c9d54586(m,0x65be32,0x18u);
case 0x65be36:
// guest 0x65be36 size=3 ops=9 kind=native
op_SUB_63d014e01d912413(m,0x65be36,0x10u,0x0u,0xffu,0x1u);
case 0x65be39:
// guest 0x65be39 size=4 ops=11 kind=native
op_FSTP_9bde7409f91b7f41(m,0x65be39,0xcu);
case 0x65be3d:
// guest 0x65be3d size=3 ops=2 kind=native
op_LEA_aa2be59431154840(m,0x65be3d,0x10u);
case 0x65be40:
// guest 0x65be40 size=4 ops=13 kind=native
op_FLD_851fb6d8c9d54586(m,0x65be40,0x18u);
case 0x65be44:
// guest 0x65be44 size=4 ops=11 kind=native
op_FSTP_9bde7409f91b7f41(m,0x65be44,0x8u);
case 0x65be48:
// guest 0x65be48 size=4 ops=13 kind=native
op_FLD_851fb6d8c9d54586(m,0x65be48,0x1cu);
case 0x65be4c:
// guest 0x65be4c size=4 ops=11 kind=native
op_FSTP_9bde7409f91b7f41(m,0x65be4c,0x4u);
case 0x65be50:
// guest 0x65be50 size=4 ops=13 kind=native
op_FLD_851fb6d8c9d54586(m,0x65be50,0x20u);
case 0x65be54:
// guest 0x65be54 size=3 ops=10 kind=native
op_FSTP_226493a4fbf806de(m,0x65be54,0x0u);
case 0x65be57:
// guest 0x65be57 size=5 ops=3 kind=stop
return stop(0x65be57,"CALL","call-unresolved-entry"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6667868,4]]],["CALL",null,[["ram",5138464,4]]]]
case 0x65be5c:
// guest 0x65be5c size=7 ops=9 kind=native
op_ADD_94e7023b1925d6ff(m,0x65be5c,0xa163b8u,0x1u,0x0u,0xffu);
case 0x65be63:
// guest 0x65be63 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x65be63,0x0u,0x4u);
case 0x65be64:
// guest 0x65be64 size=5 ops=1 kind=native
op_MOV_46a8cf8eab3aa2eb(m,0x65be64,0xa163b8u);
case 0x65be69:
// guest 0x65be69 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x65be69,0x0u,0x4u);
case 0x65be6a:
// guest 0x65be6a size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65be6a,0xcu,0x0u,0xffu,0x1u);
case 0x65be6d:
// guest 0x65be6d size=1 ops=3 kind=ret
return ret(m,0x65be6d,1,0);
case 0x65be6e:
// guest 0x65be6e size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65be6e,0x8abab8u,0x4u);
case 0x65be73:
// guest 0x65be73 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65be73,0x8abab8u,0x4u);
case 0x65be78:
// guest 0x65be78 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65be78,0x8abab8u,0x4u);
case 0x65be7d:
// guest 0x65be7d size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65be7d,0x8abab8u,0x4u);
case 0x65be82:
// guest 0x65be82 size=2 ops=3 kind=native
op_PUSH_31da19997186bf0e(m,0x65be82,0x4u);
case 0x65be84:
// guest 0x65be84 size=2 ops=3 kind=native
op_PUSH_31da19997186bf0e(m,0x65be84,0x4u);
case 0x65be86:
// guest 0x65be86 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65be86,0x8cb0d8u,0x4u);
case 0x65be8b:
// guest 0x65be8b size=5 ops=3 kind=stop
return stop(0x65be8b,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6667920,4]]],["CALL",null,[["ram",6647136,4]]]]
case 0x65be90:
// guest 0x65be90 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65be90,0x1cu,0x0u,0xffu,0x1u);
case 0x65be93:
// guest 0x65be93 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x65be93,0x0u,0x4u);
case 0x65be94:
// guest 0x65be94 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x65be94,0x0u,0x4u);
case 0x65be95:
// guest 0x65be95 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65be95,0xcu,0x0u,0xffu,0x1u);
case 0x65be98:
// guest 0x65be98 size=1 ops=3 kind=ret
return ret(m,0x65be98,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_0065bed0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x65bed0:
// guest 0x65bed0 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x65bed0,0x4u);
case 0x65bed4:
// guest 0x65bed4 size=3 ops=9 kind=native
op_SUB_63d014e01d912413(m,0x65bed4,0xcu,0x0u,0xffu,0x1u);
case 0x65bed7:
// guest 0x65bed7 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x65bed7,0x0u,0xffu,0x1u);
case 0x65bed9:
// guest 0x65bed9 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65bed9,0x4u);
case 0x65beda:
// guest 0x65beda size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x65beda,0x4u);
case 0x65bedb:
// guest 0x65bedb size=2 ops=1 kind=branch
return branch(0x0,0x65bee2,0x65bedd,op_JZ_e0d8aa90cf1c04fd(m,0x65bedb));
case 0x65bedd:
// guest 0x65bedd size=3 ops=2 kind=native
op_LEA_e10cfacf0e642459(m,0x65bedd,0xfffffffcu);
case 0x65bee0:
// guest 0x65bee0 size=2 ops=1 kind=branch
return branch(0x0,0x65bee4,0x65bee2,op_JMP_7ecfd8300118249e(m,0x65bee0));
case 0x65bee2:
// guest 0x65bee2 size=2 ops=9 kind=native
op_XOR_d9ea3496ba8ea4db(m,0x65bee2,0x0u,0xffu,0x1u);
case 0x65bee4:
// guest 0x65bee4 size=4 ops=3 kind=native
op_MOV_b7bd14c75f7c388e(m,0x65bee4,0x1cu);
case 0x65bee8:
// guest 0x65bee8 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65bee8,0x4u);
case 0x65bee9:
// guest 0x65bee9 size=5 ops=3 kind=stop
return stop(0x65bee9,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6668014,4]]],["CALL",null,[["ram",7208480,4]]]]
case 0x65beee:
// guest 0x65beee size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65beee,0x4u,0x0u,0xffu,0x1u);
case 0x65bef1:
// guest 0x65bef1 size=3 ops=9 kind=native
op_ADD_dd995dc59bd2daeb(m,0x65bef1,0xfffffffcu,0x0u,0xffu,0x1u);
case 0x65bef4:
// guest 0x65bef4 size=6 ops=2 kind=branch
return branch(0x0,0x65bfee,0x65befa,op_JNZ_2df0f7a9aa93404c(m,0x65bef4));
case 0x65befa:
// guest 0x65befa size=3 ops=4 kind=native
op_XORPS_8b948ec4388f172c(m,0x65befa);
case 0x65befd:
// guest 0x65befd size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65befd,0x8a8744u,0x4u);
case 0x65bf02:
// guest 0x65bf02 size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x65bf02,0x14u);
case 0x65bf06:
// guest 0x65bf06 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65bf06,0x4u);
case 0x65bf07:
// guest 0x65bf07 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x65bf07,0x0u,0x4u);
case 0x65bf09:
// guest 0x65bf09 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65bf09,0x4u);
case 0x65bf0a:
// guest 0x65bf0a size=6 ops=3 kind=native
op_MOVSS_a23e2f41873b9020(m,0x65bf0a,0x20u);
case 0x65bf10:
// guest 0x65bf10 size=5 ops=3 kind=stop
return stop(0x65bf10,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6668053,4]]],["CALL",null,[["ram",7208544,4]]]]
case 0x65bf15:
// guest 0x65bf15 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65bf15,0x8u,0x0u,0xffu,0x1u);
case 0x65bf18:
// guest 0x65bf18 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65bf18,0x4u);
case 0x65bf19:
// guest 0x65bf19 size=5 ops=3 kind=stop
return stop(0x65bf19,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6668062,4]]],["CALL",null,[["ram",6649808,4]]]]
case 0x65bf1e:
// guest 0x65bf1e size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65bf1e,0xcu,0x0u,0xffu,0x1u);
case 0x65bf21:
// guest 0x65bf21 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x65bf21,0x0u,0xffu,0x1u);
case 0x65bf23:
// guest 0x65bf23 size=2 ops=1 kind=branch
return branch(0x0,0x65bf2d,0x65bf25,op_JZ_e0d8aa90cf1c04fd(m,0x65bf23));
case 0x65bf25:
// guest 0x65bf25 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x65bf25,0x0u,0x4u);
case 0x65bf26:
// guest 0x65bf26 size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x65bf26,0x0u,0xffu,0x1u);
case 0x65bf28:
// guest 0x65bf28 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x65bf28,0x0u,0x4u);
case 0x65bf29:
// guest 0x65bf29 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65bf29,0xcu,0x0u,0xffu,0x1u);
case 0x65bf2c:
// guest 0x65bf2c size=1 ops=3 kind=ret
return ret(m,0x65bf2c,1,0);
case 0x65bf2d:
// guest 0x65bf2d size=3 ops=4 kind=native
op_XORPS_8b948ec4388f172c(m,0x65bf2d);
case 0x65bf30:
// guest 0x65bf30 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65bf30,0x8abf54u,0x4u);
case 0x65bf35:
// guest 0x65bf35 size=4 ops=2 kind=native
op_LEA_2d8411013a7e72a3(m,0x65bf35,0x10u);
case 0x65bf39:
// guest 0x65bf39 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x65bf39,0x4u);
case 0x65bf3a:
// guest 0x65bf3a size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x65bf3a,0x1u,0x4u);
case 0x65bf3c:
// guest 0x65bf3c size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65bf3c,0x4u);
case 0x65bf3d:
// guest 0x65bf3d size=6 ops=3 kind=native
op_MOVSS_a23e2f41873b9020(m,0x65bf3d,0x1cu);
case 0x65bf43:
// guest 0x65bf43 size=5 ops=3 kind=stop
return stop(0x65bf43,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6668104,4]]],["CALL",null,[["ram",7208544,4]]]]
case 0x65bf48:
// guest 0x65bf48 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65bf48,0x8u,0x0u,0xffu,0x1u);
case 0x65bf4b:
// guest 0x65bf4b size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65bf4b,0x4u);
case 0x65bf4c:
// guest 0x65bf4c size=5 ops=3 kind=stop
return stop(0x65bf4c,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6668113,4]]],["CALL",null,[["ram",6649808,4]]]]
case 0x65bf51:
// guest 0x65bf51 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65bf51,0xcu,0x0u,0xffu,0x1u);
case 0x65bf54:
// guest 0x65bf54 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x65bf54,0x0u,0xffu,0x1u);
case 0x65bf56:
// guest 0x65bf56 size=2 ops=2 kind=branch
return branch(0x0,0x65bf25,0x65bf58,op_JNZ_5ccbdc67fb56dacb(m,0x65bf56));
case 0x65bf58:
// guest 0x65bf58 size=3 ops=4 kind=native
op_XORPS_8b948ec4388f172c(m,0x65bf58);
case 0x65bf5b:
// guest 0x65bf5b size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65bf5b,0x8abf28u,0x4u);
case 0x65bf60:
// guest 0x65bf60 size=4 ops=2 kind=native
op_LEA_d7305c7721e4857f(m,0x65bf60,0xcu);
case 0x65bf64:
// guest 0x65bf64 size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x65bf64,0x4u);
case 0x65bf65:
// guest 0x65bf65 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x65bf65,0x2u,0x4u);
case 0x65bf67:
// guest 0x65bf67 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65bf67,0x4u);
case 0x65bf68:
// guest 0x65bf68 size=6 ops=3 kind=native
op_MOVSS_a23e2f41873b9020(m,0x65bf68,0x18u);
case 0x65bf6e:
// guest 0x65bf6e size=5 ops=3 kind=stop
return stop(0x65bf6e,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6668147,4]]],["CALL",null,[["ram",7208544,4]]]]
case 0x65bf73:
// guest 0x65bf73 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65bf73,0x8u,0x0u,0xffu,0x1u);
case 0x65bf76:
// guest 0x65bf76 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65bf76,0x4u);
case 0x65bf77:
// guest 0x65bf77 size=5 ops=3 kind=stop
return stop(0x65bf77,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6668156,4]]],["CALL",null,[["ram",6649808,4]]]]
case 0x65bf7c:
// guest 0x65bf7c size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65bf7c,0xcu,0x0u,0xffu,0x1u);
case 0x65bf7f:
// guest 0x65bf7f size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x65bf7f,0x0u,0xffu,0x1u);
case 0x65bf81:
// guest 0x65bf81 size=2 ops=2 kind=branch
return branch(0x0,0x65bf25,0x65bf83,op_JNZ_5ccbdc67fb56dacb(m,0x65bf81));
case 0x65bf83:
// guest 0x65bf83 size=3 ops=4 kind=native
op_XORPS_8b948ec4388f172c(m,0x65bf83);
case 0x65bf86:
// guest 0x65bf86 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65bf86,0x8aca68u,0x4u);
case 0x65bf8b:
// guest 0x65bf8b size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x65bf8b,0x1cu);
case 0x65bf8f:
// guest 0x65bf8f size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65bf8f,0x4u);
case 0x65bf90:
// guest 0x65bf90 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x65bf90,0x3u,0x4u);
case 0x65bf92:
// guest 0x65bf92 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x65bf92,0x4u);
case 0x65bf93:
// guest 0x65bf93 size=6 ops=3 kind=native
op_MOVSS_a23e2f41873b9020(m,0x65bf93,0x28u);
case 0x65bf99:
// guest 0x65bf99 size=5 ops=3 kind=stop
return stop(0x65bf99,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6668190,4]]],["CALL",null,[["ram",7208544,4]]]]
case 0x65bf9e:
// guest 0x65bf9e size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65bf9e,0x8u,0x0u,0xffu,0x1u);
case 0x65bfa1:
// guest 0x65bfa1 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65bfa1,0x4u);
case 0x65bfa2:
// guest 0x65bfa2 size=5 ops=3 kind=stop
return stop(0x65bfa2,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6668199,4]]],["CALL",null,[["ram",6649808,4]]]]
case 0x65bfa7:
// guest 0x65bfa7 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65bfa7,0xcu,0x0u,0xffu,0x1u);
case 0x65bfaa:
// guest 0x65bfaa size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x65bfaa,0x0u,0xffu,0x1u);
case 0x65bfac:
// guest 0x65bfac size=6 ops=2 kind=branch
return branch(0x0,0x65bf25,0x65bfb2,op_JNZ_2df0f7a9aa93404c(m,0x65bfac));
case 0x65bfb2:
// guest 0x65bfb2 size=4 ops=13 kind=native
op_FLD_851fb6d8c9d54586(m,0x65bfb2,0x18u);
case 0x65bfb6:
// guest 0x65bfb6 size=3 ops=9 kind=native
op_SUB_63d014e01d912413(m,0x65bfb6,0x10u,0x0u,0xffu,0x1u);
case 0x65bfb9:
// guest 0x65bfb9 size=4 ops=11 kind=native
op_FSTP_9bde7409f91b7f41(m,0x65bfb9,0xcu);
case 0x65bfbd:
// guest 0x65bfbd size=3 ops=2 kind=native
op_LEA_aa2be59431154840(m,0x65bfbd,0x10u);
case 0x65bfc0:
// guest 0x65bfc0 size=4 ops=13 kind=native
op_FLD_851fb6d8c9d54586(m,0x65bfc0,0x18u);
case 0x65bfc4:
// guest 0x65bfc4 size=4 ops=11 kind=native
op_FSTP_9bde7409f91b7f41(m,0x65bfc4,0x8u);
case 0x65bfc8:
// guest 0x65bfc8 size=4 ops=13 kind=native
op_FLD_851fb6d8c9d54586(m,0x65bfc8,0x1cu);
case 0x65bfcc:
// guest 0x65bfcc size=4 ops=11 kind=native
op_FSTP_9bde7409f91b7f41(m,0x65bfcc,0x4u);
case 0x65bfd0:
// guest 0x65bfd0 size=4 ops=13 kind=native
op_FLD_851fb6d8c9d54586(m,0x65bfd0,0x20u);
case 0x65bfd4:
// guest 0x65bfd4 size=3 ops=10 kind=native
op_FSTP_226493a4fbf806de(m,0x65bfd4,0x0u);
case 0x65bfd7:
// guest 0x65bfd7 size=5 ops=3 kind=stop
return stop(0x65bfd7,"CALL","call-unresolved-entry"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6668252,4]]],["CALL",null,[["ram",4628912,4]]]]
case 0x65bfdc:
// guest 0x65bfdc size=7 ops=9 kind=native
op_ADD_94e7023b1925d6ff(m,0x65bfdc,0xa163b8u,0x1u,0x0u,0xffu);
case 0x65bfe3:
// guest 0x65bfe3 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x65bfe3,0x0u,0x4u);
case 0x65bfe4:
// guest 0x65bfe4 size=5 ops=1 kind=native
op_MOV_46a8cf8eab3aa2eb(m,0x65bfe4,0xa163b8u);
case 0x65bfe9:
// guest 0x65bfe9 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x65bfe9,0x0u,0x4u);
case 0x65bfea:
// guest 0x65bfea size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65bfea,0xcu,0x0u,0xffu,0x1u);
case 0x65bfed:
// guest 0x65bfed size=1 ops=3 kind=ret
return ret(m,0x65bfed,1,0);
case 0x65bfee:
// guest 0x65bfee size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65bfee,0x8abab8u,0x4u);
case 0x65bff3:
// guest 0x65bff3 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65bff3,0x8abab8u,0x4u);
case 0x65bff8:
// guest 0x65bff8 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65bff8,0x8abab8u,0x4u);
case 0x65bffd:
// guest 0x65bffd size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65bffd,0x8abab8u,0x4u);
case 0x65c002:
// guest 0x65c002 size=2 ops=3 kind=native
op_PUSH_31da19997186bf0e(m,0x65c002,0x4u);
case 0x65c004:
// guest 0x65c004 size=2 ops=3 kind=native
op_PUSH_31da19997186bf0e(m,0x65c004,0x4u);
case 0x65c006:
// guest 0x65c006 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x65c006,0x8cb108u,0x4u);
case 0x65c00b:
// guest 0x65c00b size=5 ops=3 kind=stop
return stop(0x65c00b,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6668304,4]]],["CALL",null,[["ram",6647136,4]]]]
case 0x65c010:
// guest 0x65c010 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65c010,0x1cu,0x0u,0xffu,0x1u);
case 0x65c013:
// guest 0x65c013 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x65c013,0x0u,0x4u);
case 0x65c014:
// guest 0x65c014 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x65c014,0x0u,0x4u);
case 0x65c015:
// guest 0x65c015 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x65c015,0xcu,0x0u,0xffu,0x1u);
case 0x65c018:
// guest 0x65c018 size=1 ops=3 kind=ret
return ret(m,0x65c018,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_0065c110([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x65c110:
// guest 0x65c110 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x65c110,0x4u);
case 0x65c114:
// guest 0x65c114 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x65c114,0x0u,0xffu,0x1u);
case 0x65c116:
// guest 0x65c116 size=2 ops=1 kind=branch
return branch(0x0,0x65c126,0x65c118,op_JZ_e0d8aa90cf1c04fd(m,0x65c116));
case 0x65c118:
// guest 0x65c118 size=3 ops=2 kind=native
op_LEA_d62fc997766a306f(m,0x65c118,0xfffffffcu);
case 0x65c11b:
// guest 0x65c11b size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x65c11b,0x8u);
case 0x65c11f:
// guest 0x65c11f size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65c11f,0x4u);
case 0x65c120:
// guest 0x65c120 size=5 ops=3 kind=stop
return stop(0x65c120,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6668581,4]]],["CALL",null,[["ram",6663776,4]]]]
case 0x65c125:
// guest 0x65c125 size=1 ops=3 kind=ret
return ret(m,0x65c125,1,0);
case 0x65c126:
// guest 0x65c126 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x65c126,0x8u);
case 0x65c12a:
// guest 0x65c12a size=2 ops=9 kind=native
op_XOR_988346022badd88f(m,0x65c12a,0x0u,0xffu,0x1u);
case 0x65c12c:
// guest 0x65c12c size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65c12c,0x4u);
case 0x65c12d:
// guest 0x65c12d size=5 ops=3 kind=stop
return stop(0x65c12d,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6668594,4]]],["CALL",null,[["ram",6663776,4]]]]
case 0x65c132:
// guest 0x65c132 size=1 ops=3 kind=ret
return ret(m,0x65c132,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_0065ea10([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x65ea10:
// guest 0x65ea10 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x65ea10,0x4u);
case 0x65ea14:
// guest 0x65ea14 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x65ea14,0x0u,0xffu,0x1u);
case 0x65ea16:
// guest 0x65ea16 size=2 ops=1 kind=branch
return branch(0x0,0x65ea26,0x65ea18,op_JZ_e0d8aa90cf1c04fd(m,0x65ea16));
case 0x65ea18:
// guest 0x65ea18 size=3 ops=2 kind=native
op_LEA_d62fc997766a306f(m,0x65ea18,0xfffffffcu);
case 0x65ea1b:
// guest 0x65ea1b size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x65ea1b,0x8u);
case 0x65ea1f:
// guest 0x65ea1f size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65ea1f,0x4u);
case 0x65ea20:
// guest 0x65ea20 size=5 ops=3 kind=stop
return stop(0x65ea20,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6679077,4]]],["CALL",null,[["ram",6672144,4]]]]
case 0x65ea25:
// guest 0x65ea25 size=1 ops=3 kind=ret
return ret(m,0x65ea25,1,0);
case 0x65ea26:
// guest 0x65ea26 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x65ea26,0x8u);
case 0x65ea2a:
// guest 0x65ea2a size=2 ops=9 kind=native
op_XOR_988346022badd88f(m,0x65ea2a,0x0u,0xffu,0x1u);
case 0x65ea2c:
// guest 0x65ea2c size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x65ea2c,0x4u);
case 0x65ea2d:
// guest 0x65ea2d size=5 ops=3 kind=stop
return stop(0x65ea2d,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6679090,4]]],["CALL",null,[["ram",6672144,4]]]]
case 0x65ea32:
// guest 0x65ea32 size=1 ops=3 kind=ret
return ret(m,0x65ea32,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
}
#include "repe_cmpsb.hpp"
#include "string_step.hpp"
#include "service.hpp"
#include "text_calls.hpp"
namespace whole {
void op_ADDSS_3c97f87424f45c0e(Client& m,u32 pc);
void op_ADDSS_630747f912921d19(Client& m,u32 pc);
void op_ADDSS_8149d987b6a57f4e(Client& m,u32 pc);
void op_ADDSS_9767013bbe5c04f1(Client& m,u32 pc);
void op_ADDSS_a3f3840c6d35df6e(Client& m,u32 pc);
void op_ADDSS_a93826b6452794ba(Client& m,u32 pc);
void op_ADD_550b8d89abd783d6(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_ADD_94e7023b1925d6ff(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_ADD_c2d7cc991ed1a436(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_ADD_dd995dc59bd2daeb(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_ADD_e76138968083786c(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_CMP_51bf143df2b8c756(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_CMP_6d3bd5973e0c776a(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_COMISS_51669421c91edbc1(Client& m,u32 pc,Word p0);
void op_COMISS_b69ae2ce51ad67b2(Client& m,u32 pc,Word p0);
void op_COMISS_b80c9e0b9eb82df6(Client& m,u32 pc,Word p0);
void op_FLD_851fb6d8c9d54586(Client& m,u32 pc,Word p0);
void op_FLD_fa9f39f0db58094a(Client& m,u32 pc,Word p0);
void op_FSTP_226493a4fbf806de(Client& m,u32 pc,Word p0);
void op_FSTP_9bde7409f91b7f41(Client& m,u32 pc,Word p0);
bool op_JA_a99a7ce0a4a8e40b(Client& m,u32 pc);
bool op_JBE_b967ebb4b5b89628(Client& m,u32 pc);
bool op_JMP_7ecfd8300118249e(Client& m,u32 pc);
bool op_JNZ_5ccbdc67fb56dacb(Client& m,u32 pc);
bool op_JZ_e0d8aa90cf1c04fd(Client& m,u32 pc);
void op_LEA_38244633287bb972(Client& m,u32 pc,Word p0);
void op_LEA_527d6763605e57c2(Client& m,u32 pc,Word p0);
void op_LEA_936beec34ecc9769(Client& m,u32 pc);
void op_LEA_d62fc997766a306f(Client& m,u32 pc,Word p0);
void op_LEA_d7305c7721e4857f(Client& m,u32 pc,Word p0);
void op_LEA_e10cfacf0e642459(Client& m,u32 pc,Word p0);
void op_LEA_e23c1533d3a9b8d7(Client& m,u32 pc);
void op_MOVAPS_5a21b109d0893e00(Client& m,u32 pc);
void op_MOVAPS_6ac07aa91cd619fd(Client& m,u32 pc);
void op_MOVAPS_7f09fe366b56e39c(Client& m,u32 pc);
void op_MOVAPS_affaf4e5b54aa3fa(Client& m,u32 pc);
void op_MOVSS_1bfb0babd5578128(Client& m,u32 pc);
void op_MOVSS_25ce21cd4b8d86b5(Client& m,u32 pc,Word p0);
void op_MOVSS_277e8c006075db81(Client& m,u32 pc,Word p0);
void op_MOVSS_292313754379f97f(Client& m,u32 pc,Word p0);
void op_MOVSS_34e21642a68966fd(Client& m,u32 pc,Word p0);
void op_MOVSS_38508bb51aaeeb34(Client& m,u32 pc);
void op_MOVSS_3edf121f27f7f263(Client& m,u32 pc,Word p0);
void op_MOVSS_5c7870780f37cdf8(Client& m,u32 pc,Word p0);
void op_MOVSS_a23e2f41873b9020(Client& m,u32 pc,Word p0);
void op_MOVSS_bd4802ea72fb24e7(Client& m,u32 pc,Word p0);
void op_MOVSS_c04d3dc69a30f32f(Client& m,u32 pc);
void op_MOVSS_c0c1cb9ce74ae3f0(Client& m,u32 pc);
void op_MOVSS_cb6f937608f54e81(Client& m,u32 pc,Word p0);
void op_MOVSS_d8625eaf7cb54d97(Client& m,u32 pc,Word p0);
void op_MOVSS_ee1f6b98005ceb50(Client& m,u32 pc,Word p0);
void op_MOVSS_f45a815aaab777f7(Client& m,u32 pc,Word p0);
void op_MOV_46a8cf8eab3aa2eb(Client& m,u32 pc,Word p0);
void op_MOV_4b4fc91b977cffc9(Client& m,u32 pc,Word p0);
void op_MOV_a4890e9ae773f0c7(Client& m,u32 pc);
void op_MOV_b7bd14c75f7c388e(Client& m,u32 pc,Word p0);
void op_MOV_c3c61c2a4f4f3bce(Client& m,u32 pc,Word p0);
void op_MOV_c83e06032c58640f(Client& m,u32 pc,Word p0,Word p1);
void op_MOV_f417114c8e63454e(Client& m,u32 pc,Word p0);
void op_MULSS_17c80180ac297025(Client& m,u32 pc);
void op_MULSS_6f2575045b9c4c49(Client& m,u32 pc);
void op_MULSS_7a5578f1d6616d91(Client& m,u32 pc);
void op_MULSS_a7d884c4379dc5ce(Client& m,u32 pc);
void op_MULSS_ce2842236a26282c(Client& m,u32 pc);
void op_MULSS_dc41f41238b543be(Client& m,u32 pc);
void op_MULSS_dce43e50d0044248(Client& m,u32 pc);
void op_MULSS_ec1b1b5015222b58(Client& m,u32 pc);
void op_MULSS_f744669beb128c54(Client& m,u32 pc);
void op_MULSS_ff01ced0010b0a10(Client& m,u32 pc);
void op_POP_506ef794d915a21b(Client& m,u32 pc,Word p0,Word p1);
void op_POP_9a4623f05a395531(Client& m,u32 pc,Word p0,Word p1);
void op_PUSH_28a7df0b9706372b(Client& m,u32 pc,Word p0,Word p1);
void op_PUSH_345beaee86fc67fc(Client& m,u32 pc,Word p0);
void op_PUSH_577c44190275928e(Client& m,u32 pc,Word p0);
void op_PUSH_8c8b9ac7ec8fb54c(Client& m,u32 pc,Word p0);
void op_PUSH_90fe3d9afa1051a6(Client& m,u32 pc,Word p0);
void op_PUSH_a7e08b55719694fe(Client& m,u32 pc,Word p0);
void op_PUSH_d0c2eb326264bb66(Client& m,u32 pc,Word p0,Word p1);
void op_SUB_63d014e01d912413(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_TEST_c2261b5cf518534a(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_0614199b9892816d(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_988346022badd88f(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_bad1329b5002a278(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_d9ea3496ba8ea4db(Client& m,u32 pc,Word p0,Word p1,Word p2);
Transfer orphan_00660070([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x660070:
// guest 0x660070 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x660070,0x4u);
case 0x660074:
// guest 0x660074 size=3 ops=9 kind=native
op_SUB_63d014e01d912413(m,0x660074,0xcu,0x0u,0xffu,0x1u);
case 0x660077:
// guest 0x660077 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x660077,0x0u,0xffu,0x1u);
case 0x660079:
// guest 0x660079 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x660079,0x4u);
case 0x66007a:
// guest 0x66007a size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x66007a,0x4u);
case 0x66007b:
// guest 0x66007b size=2 ops=1 kind=branch
return branch(0x0,0x660082,0x66007d,op_JZ_e0d8aa90cf1c04fd(m,0x66007b));
case 0x66007d:
// guest 0x66007d size=3 ops=2 kind=native
op_LEA_e10cfacf0e642459(m,0x66007d,0xfffffffcu);
case 0x660080:
// guest 0x660080 size=2 ops=1 kind=branch
return branch(0x0,0x660084,0x660082,op_JMP_7ecfd8300118249e(m,0x660080));
case 0x660082:
// guest 0x660082 size=2 ops=9 kind=native
op_XOR_d9ea3496ba8ea4db(m,0x660082,0x0u,0xffu,0x1u);
case 0x660084:
// guest 0x660084 size=4 ops=3 kind=native
op_MOV_b7bd14c75f7c388e(m,0x660084,0x1cu);
case 0x660088:
// guest 0x660088 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x660088,0x4u);
case 0x660089:
// guest 0x660089 size=5 ops=3 kind=stop
return stop(0x660089,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6684814,4]]],["CALL",null,[["ram",7208480,4]]]]
case 0x66008e:
// guest 0x66008e size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x66008e,0x4u,0x0u,0xffu,0x1u);
case 0x660091:
// guest 0x660091 size=3 ops=9 kind=native
op_ADD_dd995dc59bd2daeb(m,0x660091,0xffffffffu,0x0u,0xffu,0x1u);
case 0x660094:
// guest 0x660094 size=2 ops=2 kind=branch
return branch(0x0,0x6600f5,0x660096,op_JNZ_5ccbdc67fb56dacb(m,0x660094));
case 0x660096:
// guest 0x660096 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x660096,0x8a8744u,0x4u);
case 0x66009b:
// guest 0x66009b size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x66009b,0xcu);
case 0x66009f:
// guest 0x66009f size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x66009f,0x4u);
case 0x6600a0:
// guest 0x6600a0 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x6600a0,0x0u,0x4u);
case 0x6600a2:
// guest 0x6600a2 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x6600a2,0x4u);
case 0x6600a3:
// guest 0x6600a3 size=5 ops=3 kind=stop
return stop(0x6600a3,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6684840,4]]],["CALL",null,[["ram",7208544,4]]]]
case 0x6600a8:
// guest 0x6600a8 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x6600a8,0x8u,0x0u,0xffu,0x1u);
case 0x6600ab:
// guest 0x6600ab size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x6600ab,0x4u);
case 0x6600ac:
// guest 0x6600ac size=5 ops=3 kind=stop
return stop(0x6600ac,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6684849,4]]],["CALL",null,[["ram",6650032,4]]]]
case 0x6600b1:
// guest 0x6600b1 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x6600b1,0xcu,0x0u,0xffu,0x1u);
case 0x6600b4:
// guest 0x6600b4 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x6600b4,0x0u,0xffu,0x1u);
case 0x6600b6:
// guest 0x6600b6 size=2 ops=1 kind=branch
return branch(0x0,0x6600c0,0x6600b8,op_JZ_e0d8aa90cf1c04fd(m,0x6600b6));
case 0x6600b8:
// guest 0x6600b8 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x6600b8,0x0u,0x4u);
case 0x6600b9:
// guest 0x6600b9 size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x6600b9,0x0u,0xffu,0x1u);
case 0x6600bb:
// guest 0x6600bb size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x6600bb,0x0u,0x4u);
case 0x6600bc:
// guest 0x6600bc size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x6600bc,0xcu,0x0u,0xffu,0x1u);
case 0x6600bf:
// guest 0x6600bf size=1 ops=3 kind=ret
return ret(m,0x6600bf,1,0);
case 0x6600c0:
// guest 0x6600c0 size=4 ops=13 kind=native
op_FLD_851fb6d8c9d54586(m,0x6600c0,0x10u);
case 0x6600c4:
// guest 0x6600c4 size=3 ops=9 kind=native
op_SUB_63d014e01d912413(m,0x6600c4,0xcu,0x0u,0xffu,0x1u);
case 0x6600c7:
// guest 0x6600c7 size=4 ops=11 kind=native
op_FSTP_9bde7409f91b7f41(m,0x6600c7,0x8u);
case 0x6600cb:
// guest 0x6600cb size=3 ops=9 kind=native
op_ADD_e76138968083786c(m,0x6600cb,0x10u,0x0u,0xffu,0x1u);
case 0x6600ce:
// guest 0x6600ce size=4 ops=13 kind=native
op_FLD_851fb6d8c9d54586(m,0x6600ce,0x18u);
case 0x6600d2:
// guest 0x6600d2 size=4 ops=11 kind=native
op_FSTP_9bde7409f91b7f41(m,0x6600d2,0x4u);
case 0x6600d6:
// guest 0x6600d6 size=4 ops=13 kind=native
op_FLD_851fb6d8c9d54586(m,0x6600d6,0x14u);
case 0x6600da:
// guest 0x6600da size=3 ops=10 kind=native
op_FSTP_226493a4fbf806de(m,0x6600da,0x0u);
case 0x6600dd:
// guest 0x6600dd size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x6600dd,0x4u);
case 0x6600de:
// guest 0x6600de size=5 ops=3 kind=stop
return stop(0x6600de,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6684899,4]]],["CALL",null,[["ram",6909208,4]]]]
case 0x6600e3:
// guest 0x6600e3 size=7 ops=9 kind=native
op_ADD_94e7023b1925d6ff(m,0x6600e3,0xa163b8u,0x1u,0x0u,0xffu);
case 0x6600ea:
// guest 0x6600ea size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x6600ea,0x0u,0x4u);
case 0x6600eb:
// guest 0x6600eb size=5 ops=1 kind=native
op_MOV_46a8cf8eab3aa2eb(m,0x6600eb,0xa163b8u);
case 0x6600f0:
// guest 0x6600f0 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x6600f0,0x0u,0x4u);
case 0x6600f1:
// guest 0x6600f1 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x6600f1,0xcu,0x0u,0xffu,0x1u);
case 0x6600f4:
// guest 0x6600f4 size=1 ops=3 kind=ret
return ret(m,0x6600f4,1,0);
case 0x6600f5:
// guest 0x6600f5 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x6600f5,0x8ab728u,0x4u);
case 0x6600fa:
// guest 0x6600fa size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x6600fa,0x1u,0x4u);
case 0x6600fc:
// guest 0x6600fc size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x6600fc,0x1u,0x4u);
case 0x6600fe:
// guest 0x6600fe size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x6600fe,0x8cb5c8u,0x4u);
case 0x660103:
// guest 0x660103 size=5 ops=3 kind=stop
return stop(0x660103,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6684936,4]]],["CALL",null,[["ram",6647136,4]]]]
case 0x660108:
// guest 0x660108 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x660108,0x10u,0x0u,0xffu,0x1u);
case 0x66010b:
// guest 0x66010b size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x66010b,0x0u,0x4u);
case 0x66010c:
// guest 0x66010c size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x66010c,0x0u,0x4u);
case 0x66010d:
// guest 0x66010d size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x66010d,0xcu,0x0u,0xffu,0x1u);
case 0x660110:
// guest 0x660110 size=1 ops=3 kind=ret
return ret(m,0x660110,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_00660150([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x660150:
// guest 0x660150 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x660150,0x4u);
case 0x660154:
// guest 0x660154 size=3 ops=9 kind=native
op_SUB_63d014e01d912413(m,0x660154,0xcu,0x0u,0xffu,0x1u);
case 0x660157:
// guest 0x660157 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x660157,0x0u,0xffu,0x1u);
case 0x660159:
// guest 0x660159 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x660159,0x4u);
case 0x66015a:
// guest 0x66015a size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x66015a,0x4u);
case 0x66015b:
// guest 0x66015b size=2 ops=1 kind=branch
return branch(0x0,0x660162,0x66015d,op_JZ_e0d8aa90cf1c04fd(m,0x66015b));
case 0x66015d:
// guest 0x66015d size=3 ops=2 kind=native
op_LEA_e10cfacf0e642459(m,0x66015d,0xfffffffcu);
case 0x660160:
// guest 0x660160 size=2 ops=1 kind=branch
return branch(0x0,0x660164,0x660162,op_JMP_7ecfd8300118249e(m,0x660160));
case 0x660162:
// guest 0x660162 size=2 ops=9 kind=native
op_XOR_d9ea3496ba8ea4db(m,0x660162,0x0u,0xffu,0x1u);
case 0x660164:
// guest 0x660164 size=4 ops=3 kind=native
op_MOV_b7bd14c75f7c388e(m,0x660164,0x1cu);
case 0x660168:
// guest 0x660168 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x660168,0x4u);
case 0x660169:
// guest 0x660169 size=5 ops=3 kind=stop
return stop(0x660169,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6685038,4]]],["CALL",null,[["ram",7208480,4]]]]
case 0x66016e:
// guest 0x66016e size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x66016e,0x4u,0x0u,0xffu,0x1u);
case 0x660171:
// guest 0x660171 size=3 ops=9 kind=native
op_ADD_dd995dc59bd2daeb(m,0x660171,0xffffffffu,0x0u,0xffu,0x1u);
case 0x660174:
// guest 0x660174 size=2 ops=2 kind=branch
return branch(0x0,0x6601d5,0x660176,op_JNZ_5ccbdc67fb56dacb(m,0x660174));
case 0x660176:
// guest 0x660176 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x660176,0x8a8744u,0x4u);
case 0x66017b:
// guest 0x66017b size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x66017b,0xcu);
case 0x66017f:
// guest 0x66017f size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x66017f,0x4u);
case 0x660180:
// guest 0x660180 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x660180,0x0u,0x4u);
case 0x660182:
// guest 0x660182 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x660182,0x4u);
case 0x660183:
// guest 0x660183 size=5 ops=3 kind=stop
return stop(0x660183,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6685064,4]]],["CALL",null,[["ram",7208544,4]]]]
case 0x660188:
// guest 0x660188 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x660188,0x8u,0x0u,0xffu,0x1u);
case 0x66018b:
// guest 0x66018b size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x66018b,0x4u);
case 0x66018c:
// guest 0x66018c size=5 ops=3 kind=stop
return stop(0x66018c,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6685073,4]]],["CALL",null,[["ram",6650032,4]]]]
case 0x660191:
// guest 0x660191 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x660191,0xcu,0x0u,0xffu,0x1u);
case 0x660194:
// guest 0x660194 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x660194,0x0u,0xffu,0x1u);
case 0x660196:
// guest 0x660196 size=2 ops=1 kind=branch
return branch(0x0,0x6601a0,0x660198,op_JZ_e0d8aa90cf1c04fd(m,0x660196));
case 0x660198:
// guest 0x660198 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x660198,0x0u,0x4u);
case 0x660199:
// guest 0x660199 size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x660199,0x0u,0xffu,0x1u);
case 0x66019b:
// guest 0x66019b size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x66019b,0x0u,0x4u);
case 0x66019c:
// guest 0x66019c size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x66019c,0xcu,0x0u,0xffu,0x1u);
case 0x66019f:
// guest 0x66019f size=1 ops=3 kind=ret
return ret(m,0x66019f,1,0);
case 0x6601a0:
// guest 0x6601a0 size=4 ops=13 kind=native
op_FLD_851fb6d8c9d54586(m,0x6601a0,0x10u);
case 0x6601a4:
// guest 0x6601a4 size=3 ops=9 kind=native
op_SUB_63d014e01d912413(m,0x6601a4,0xcu,0x0u,0xffu,0x1u);
case 0x6601a7:
// guest 0x6601a7 size=4 ops=11 kind=native
op_FSTP_9bde7409f91b7f41(m,0x6601a7,0x8u);
case 0x6601ab:
// guest 0x6601ab size=3 ops=9 kind=native
op_ADD_e76138968083786c(m,0x6601ab,0x10u,0x0u,0xffu,0x1u);
case 0x6601ae:
// guest 0x6601ae size=4 ops=13 kind=native
op_FLD_851fb6d8c9d54586(m,0x6601ae,0x18u);
case 0x6601b2:
// guest 0x6601b2 size=4 ops=11 kind=native
op_FSTP_9bde7409f91b7f41(m,0x6601b2,0x4u);
case 0x6601b6:
// guest 0x6601b6 size=4 ops=13 kind=native
op_FLD_851fb6d8c9d54586(m,0x6601b6,0x14u);
case 0x6601ba:
// guest 0x6601ba size=3 ops=10 kind=native
op_FSTP_226493a4fbf806de(m,0x6601ba,0x0u);
case 0x6601bd:
// guest 0x6601bd size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x6601bd,0x4u);
case 0x6601be:
// guest 0x6601be size=5 ops=3 kind=stop
return stop(0x6601be,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6685123,4]]],["CALL",null,[["ram",6909178,4]]]]
case 0x6601c3:
// guest 0x6601c3 size=7 ops=9 kind=native
op_ADD_94e7023b1925d6ff(m,0x6601c3,0xa163b8u,0x1u,0x0u,0xffu);
case 0x6601ca:
// guest 0x6601ca size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x6601ca,0x0u,0x4u);
case 0x6601cb:
// guest 0x6601cb size=5 ops=1 kind=native
op_MOV_46a8cf8eab3aa2eb(m,0x6601cb,0xa163b8u);
case 0x6601d0:
// guest 0x6601d0 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x6601d0,0x0u,0x4u);
case 0x6601d1:
// guest 0x6601d1 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x6601d1,0xcu,0x0u,0xffu,0x1u);
case 0x6601d4:
// guest 0x6601d4 size=1 ops=3 kind=ret
return ret(m,0x6601d4,1,0);
case 0x6601d5:
// guest 0x6601d5 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x6601d5,0x8ab728u,0x4u);
case 0x6601da:
// guest 0x6601da size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x6601da,0x1u,0x4u);
case 0x6601dc:
// guest 0x6601dc size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x6601dc,0x1u,0x4u);
case 0x6601de:
// guest 0x6601de size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x6601de,0x8cb5e0u,0x4u);
case 0x6601e3:
// guest 0x6601e3 size=5 ops=3 kind=stop
return stop(0x6601e3,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6685160,4]]],["CALL",null,[["ram",6647136,4]]]]
case 0x6601e8:
// guest 0x6601e8 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x6601e8,0x10u,0x0u,0xffu,0x1u);
case 0x6601eb:
// guest 0x6601eb size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x6601eb,0x0u,0x4u);
case 0x6601ec:
// guest 0x6601ec size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x6601ec,0x0u,0x4u);
case 0x6601ed:
// guest 0x6601ed size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x6601ed,0xcu,0x0u,0xffu,0x1u);
case 0x6601f0:
// guest 0x6601f0 size=1 ops=3 kind=ret
return ret(m,0x6601f0,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_00660250([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x660250:
// guest 0x660250 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x660250,0x4u);
case 0x660254:
// guest 0x660254 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x660254,0x0u,0xffu,0x1u);
case 0x660256:
// guest 0x660256 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x660256,0x4u);
case 0x660257:
// guest 0x660257 size=2 ops=1 kind=branch
return branch(0x0,0x66025e,0x660259,op_JZ_e0d8aa90cf1c04fd(m,0x660257));
case 0x660259:
// guest 0x660259 size=3 ops=2 kind=native
op_LEA_38244633287bb972(m,0x660259,0xfffffffcu);
case 0x66025c:
// guest 0x66025c size=2 ops=1 kind=branch
return branch(0x0,0x660260,0x66025e,op_JMP_7ecfd8300118249e(m,0x66025c));
case 0x66025e:
// guest 0x66025e size=2 ops=9 kind=native
op_XOR_bad1329b5002a278(m,0x66025e,0x0u,0xffu,0x1u);
case 0x660260:
// guest 0x660260 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x660260,0xcu);
case 0x660264:
// guest 0x660264 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x660264,0x4u);
case 0x660265:
// guest 0x660265 size=5 ops=3 kind=stop
return stop(0x660265,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6685290,4]]],["CALL",null,[["ram",7208480,4]]]]
case 0x66026a:
// guest 0x66026a size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x66026a,0x4u,0x0u,0xffu,0x1u);
case 0x66026d:
// guest 0x66026d size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x66026d,0x0u,0xffu,0x1u);
case 0x66026f:
// guest 0x66026f size=2 ops=3 kind=branch
return branch(0x0,0x66027f,0x660271,op_JA_a99a7ce0a4a8e40b(m,0x66026f));
case 0x660271:
// guest 0x660271 size=3 ops=9 kind=native
op_ADD_c2d7cc991ed1a436(m,0x660271,0x40u,0x0u,0xffu,0x1u);
case 0x660274:
// guest 0x660274 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x660274,0x4u);
case 0x660275:
// guest 0x660275 size=5 ops=3 kind=stop
return stop(0x660275,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6685306,4]]],["CALL",null,[["ram",6651696,4]]]]
case 0x66027a:
// guest 0x66027a size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x66027a,0x4u,0x0u,0xffu,0x1u);
case 0x66027d:
// guest 0x66027d size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x66027d,0x0u,0x4u);
case 0x66027e:
// guest 0x66027e size=1 ops=3 kind=ret
return ret(m,0x66027e,1,0);
case 0x66027f:
// guest 0x66027f size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x66027f,0x0u,0x4u);
case 0x660280:
// guest 0x660280 size=8 ops=3 kind=native
op_MOV_c83e06032c58640f(m,0x660280,0xcu,0x0u);
case 0x660288:
// guest 0x660288 size=8 ops=3 kind=native
op_MOV_c83e06032c58640f(m,0x660288,0x8u,0x0u);
case 0x660290:
// guest 0x660290 size=8 ops=3 kind=native
op_MOV_c83e06032c58640f(m,0x660290,0x4u,0x8cb600u);
case 0x660298:
// guest 0x660298 size=5 ops=1 kind=stop
return stop(0x660298,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",6647136,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_006603a0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x6603a0:
// guest 0x6603a0 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x6603a0,0x4u);
case 0x6603a4:
// guest 0x6603a4 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x6603a4,0x0u,0xffu,0x1u);
case 0x6603a6:
// guest 0x6603a6 size=2 ops=1 kind=branch
return branch(0x0,0x6603b6,0x6603a8,op_JZ_e0d8aa90cf1c04fd(m,0x6603a6));
case 0x6603a8:
// guest 0x6603a8 size=3 ops=2 kind=native
op_LEA_d62fc997766a306f(m,0x6603a8,0xfffffffcu);
case 0x6603ab:
// guest 0x6603ab size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x6603ab,0x8u);
case 0x6603af:
// guest 0x6603af size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x6603af,0x4u);
case 0x6603b0:
// guest 0x6603b0 size=5 ops=3 kind=stop
return stop(0x6603b0,"CALL","call-unresolved-entry"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6685621,4]]],["CALL",null,[["ram",6681408,4]]]]
case 0x6603b5:
// guest 0x6603b5 size=1 ops=3 kind=ret
return ret(m,0x6603b5,1,0);
case 0x6603b6:
// guest 0x6603b6 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x6603b6,0x8u);
case 0x6603ba:
// guest 0x6603ba size=2 ops=9 kind=native
op_XOR_988346022badd88f(m,0x6603ba,0x0u,0xffu,0x1u);
case 0x6603bc:
// guest 0x6603bc size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x6603bc,0x4u);
case 0x6603bd:
// guest 0x6603bd size=5 ops=3 kind=stop
return stop(0x6603bd,"CALL","call-unresolved-entry"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6685634,4]]],["CALL",null,[["ram",6681408,4]]]]
case 0x6603c2:
// guest 0x6603c2 size=1 ops=3 kind=ret
return ret(m,0x6603c2,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_00661200([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x661200:
// guest 0x661200 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x661200,0x4u);
case 0x661204:
// guest 0x661204 size=3 ops=9 kind=native
op_SUB_63d014e01d912413(m,0x661204,0x20u,0x0u,0xffu,0x1u);
case 0x661207:
// guest 0x661207 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x661207,0x0u,0xffu,0x1u);
case 0x661209:
// guest 0x661209 size=2 ops=1 kind=branch
return branch(0x0,0x661210,0x66120b,op_JZ_e0d8aa90cf1c04fd(m,0x661209));
case 0x66120b:
// guest 0x66120b size=3 ops=2 kind=native
op_LEA_d62fc997766a306f(m,0x66120b,0xfffffffcu);
case 0x66120e:
// guest 0x66120e size=2 ops=1 kind=branch
return branch(0x0,0x661212,0x661210,op_JMP_7ecfd8300118249e(m,0x66120e));
case 0x661210:
// guest 0x661210 size=2 ops=9 kind=native
op_XOR_988346022badd88f(m,0x661210,0x0u,0xffu,0x1u);
case 0x661212:
// guest 0x661212 size=2 ops=2 kind=native
op_MOV_a4890e9ae773f0c7(m,0x661212);
case 0x661214:
// guest 0x661214 size=3 ops=3 kind=native
op_MOV_c3c61c2a4f4f3bce(m,0x661214,0x4u);
case 0x661217:
// guest 0x661217 size=4 ops=2 kind=native
op_LEA_d7305c7721e4857f(m,0x661217,0x10u);
case 0x66121b:
// guest 0x66121b size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x66121b,0x4u);
case 0x66121c:
// guest 0x66121c size=2 ops=4 kind=stop
return stop(0x66121c,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",0,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6689310,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x66121e:
// guest 0x66121e size=5 ops=6 kind=native
op_MOVSS_277e8c006075db81(m,0x66121e,0x4u);
case 0x661223:
// guest 0x661223 size=5 ops=6 kind=native
op_MOVSS_ee1f6b98005ceb50(m,0x661223,0x8u);
case 0x661228:
// guest 0x661228 size=5 ops=6 kind=native
op_MOVSS_f45a815aaab777f7(m,0x661228,0xcu);
case 0x66122d:
// guest 0x66122d size=4 ops=5 kind=native
op_MOVSS_c04d3dc69a30f32f(m,0x66122d);
case 0x661231:
// guest 0x661231 size=8 ops=4 kind=native
op_MOVSS_cb6f937608f54e81(m,0x661231,0x8a8670u);
case 0x661239:
// guest 0x661239 size=3 ops=1 kind=native
op_LEA_936beec34ecc9769(m,0x661239);
case 0x66123c:
// guest 0x66123c size=4 ops=1 kind=native
op_MULSS_f744669beb128c54(m,0x66123c);
case 0x661240:
// guest 0x661240 size=4 ops=1 kind=native
op_MULSS_ff01ced0010b0a10(m,0x661240);
case 0x661244:
// guest 0x661244 size=4 ops=1 kind=native
op_MULSS_dce43e50d0044248(m,0x661244);
case 0x661248:
// guest 0x661248 size=4 ops=1 kind=native
op_MULSS_ec1b1b5015222b58(m,0x661248);
case 0x66124c:
// guest 0x66124c size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x66124c,0x4u);
case 0x66124d:
// guest 0x66124d size=6 ops=3 kind=native
op_MOVSS_d8625eaf7cb54d97(m,0x66124d,0x4u);
case 0x661253:
// guest 0x661253 size=6 ops=3 kind=native
op_MOVSS_bd4802ea72fb24e7(m,0x661253,0x8u);
case 0x661259:
// guest 0x661259 size=6 ops=3 kind=native
op_MOVSS_292313754379f97f(m,0x661259,0xcu);
case 0x66125f:
// guest 0x66125f size=6 ops=3 kind=native
op_MOVSS_34e21642a68966fd(m,0x66125f,0x10u);
case 0x661265:
// guest 0x661265 size=5 ops=3 kind=stop
return stop(0x661265,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6689386,4]]],["CALL",null,[["ram",6651856,4]]]]
case 0x66126a:
// guest 0x66126a size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x66126a,0x24u,0x0u,0xffu,0x1u);
case 0x66126d:
// guest 0x66126d size=1 ops=3 kind=ret
return ret(m,0x66126d,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_00661270([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x661270:
// guest 0x661270 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x661270,0x4u);
case 0x661274:
// guest 0x661274 size=3 ops=9 kind=native
op_SUB_63d014e01d912413(m,0x661274,0x10u,0x0u,0xffu,0x1u);
case 0x661277:
// guest 0x661277 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x661277,0x0u,0xffu,0x1u);
case 0x661279:
// guest 0x661279 size=2 ops=1 kind=branch
return branch(0x0,0x661280,0x66127b,op_JZ_e0d8aa90cf1c04fd(m,0x661279));
case 0x66127b:
// guest 0x66127b size=3 ops=2 kind=native
op_LEA_d62fc997766a306f(m,0x66127b,0xfffffffcu);
case 0x66127e:
// guest 0x66127e size=2 ops=1 kind=branch
return branch(0x0,0x661282,0x661280,op_JMP_7ecfd8300118249e(m,0x66127e));
case 0x661280:
// guest 0x661280 size=2 ops=9 kind=native
op_XOR_988346022badd88f(m,0x661280,0x0u,0xffu,0x1u);
case 0x661282:
// guest 0x661282 size=2 ops=2 kind=native
op_MOV_a4890e9ae773f0c7(m,0x661282);
case 0x661284:
// guest 0x661284 size=3 ops=3 kind=native
op_MOV_c3c61c2a4f4f3bce(m,0x661284,0x4u);
case 0x661287:
// guest 0x661287 size=3 ops=1 kind=native
op_LEA_e23c1533d3a9b8d7(m,0x661287);
case 0x66128a:
// guest 0x66128a size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x66128a,0x4u);
case 0x66128b:
// guest 0x66128b size=2 ops=4 kind=stop
return stop(0x66128b,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",0,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6689421,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x66128d:
// guest 0x66128d size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x66128d,0x4u);
case 0x66128e:
// guest 0x66128e size=5 ops=3 kind=stop
return stop(0x66128e,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6689427,4]]],["CALL",null,[["ram",6651856,4]]]]
case 0x661293:
// guest 0x661293 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x661293,0x14u,0x0u,0xffu,0x1u);
case 0x661296:
// guest 0x661296 size=1 ops=3 kind=ret
return ret(m,0x661296,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_006612a0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x6612a0:
// guest 0x6612a0 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x6612a0,0x4u);
case 0x6612a4:
// guest 0x6612a4 size=3 ops=9 kind=native
op_SUB_63d014e01d912413(m,0x6612a4,0x10u,0x0u,0xffu,0x1u);
case 0x6612a7:
// guest 0x6612a7 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x6612a7,0x0u,0xffu,0x1u);
case 0x6612a9:
// guest 0x6612a9 size=2 ops=1 kind=branch
return branch(0x0,0x6612b0,0x6612ab,op_JZ_e0d8aa90cf1c04fd(m,0x6612a9));
case 0x6612ab:
// guest 0x6612ab size=3 ops=2 kind=native
op_LEA_d62fc997766a306f(m,0x6612ab,0xfffffffcu);
case 0x6612ae:
// guest 0x6612ae size=2 ops=1 kind=branch
return branch(0x0,0x6612b2,0x6612b0,op_JMP_7ecfd8300118249e(m,0x6612ae));
case 0x6612b0:
// guest 0x6612b0 size=2 ops=9 kind=native
op_XOR_988346022badd88f(m,0x6612b0,0x0u,0xffu,0x1u);
case 0x6612b2:
// guest 0x6612b2 size=2 ops=2 kind=native
op_MOV_a4890e9ae773f0c7(m,0x6612b2);
case 0x6612b4:
// guest 0x6612b4 size=3 ops=3 kind=native
op_MOV_c3c61c2a4f4f3bce(m,0x6612b4,0x4u);
case 0x6612b7:
// guest 0x6612b7 size=3 ops=1 kind=native
op_LEA_e23c1533d3a9b8d7(m,0x6612b7);
case 0x6612ba:
// guest 0x6612ba size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x6612ba,0x4u);
case 0x6612bb:
// guest 0x6612bb size=2 ops=4 kind=stop
return stop(0x6612bb,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",0,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6689469,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x6612bd:
// guest 0x6612bd size=4 ops=5 kind=native
op_MOVSS_1bfb0babd5578128(m,0x6612bd);
case 0x6612c1:
// guest 0x6612c1 size=5 ops=6 kind=native
op_MOVSS_ee1f6b98005ceb50(m,0x6612c1,0x4u);
case 0x6612c6:
// guest 0x6612c6 size=5 ops=6 kind=native
op_MOVSS_277e8c006075db81(m,0x6612c6,0x8u);
case 0x6612cb:
// guest 0x6612cb size=5 ops=6 kind=native
op_MOVSS_25ce21cd4b8d86b5(m,0x6612cb,0xcu);
case 0x6612d0:
// guest 0x6612d0 size=3 ops=4 kind=native
op_MOVAPS_6ac07aa91cd619fd(m,0x6612d0);
case 0x6612d3:
// guest 0x6612d3 size=4 ops=1 kind=native
op_MULSS_dc41f41238b543be(m,0x6612d3);
case 0x6612d7:
// guest 0x6612d7 size=3 ops=4 kind=native
op_MOVAPS_5a21b109d0893e00(m,0x6612d7);
case 0x6612da:
// guest 0x6612da size=4 ops=1 kind=native
op_MULSS_6f2575045b9c4c49(m,0x6612da);
case 0x6612de:
// guest 0x6612de size=3 ops=4 kind=native
op_MOVAPS_affaf4e5b54aa3fa(m,0x6612de);
case 0x6612e1:
// guest 0x6612e1 size=4 ops=1 kind=native
op_MULSS_17c80180ac297025(m,0x6612e1);
case 0x6612e5:
// guest 0x6612e5 size=4 ops=1 kind=native
op_ADDSS_a93826b6452794ba(m,0x6612e5);
case 0x6612e9:
// guest 0x6612e9 size=3 ops=4 kind=native
op_MOVAPS_7f09fe366b56e39c(m,0x6612e9);
case 0x6612ec:
// guest 0x6612ec size=4 ops=1 kind=native
op_ADDSS_a3f3840c6d35df6e(m,0x6612ec);
case 0x6612f0:
// guest 0x6612f0 size=4 ops=1 kind=native
op_MULSS_f744669beb128c54(m,0x6612f0);
case 0x6612f4:
// guest 0x6612f4 size=4 ops=1 kind=native
op_ADDSS_8149d987b6a57f4e(m,0x6612f4);
case 0x6612f8:
// guest 0x6612f8 size=7 ops=10 kind=native
op_COMISS_b69ae2ce51ad67b2(m,0x6612f8,0x8a77a4u);
case 0x6612ff:
// guest 0x6612ff size=2 ops=2 kind=branch
return branch(0x0,0x66130a,0x661301,op_JBE_b967ebb4b5b89628(m,0x6612ff));
case 0x661301:
// guest 0x661301 size=5 ops=1 kind=native
op_MOV_46a8cf8eab3aa2eb(m,0x661301,0x1u);
case 0x661306:
// guest 0x661306 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x661306,0x10u,0x0u,0xffu,0x1u);
case 0x661309:
// guest 0x661309 size=1 ops=3 kind=ret
return ret(m,0x661309,1,0);
case 0x66130a:
// guest 0x66130a size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x66130a,0x0u,0xffu,0x1u);
case 0x66130c:
// guest 0x66130c size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x66130c,0x10u,0x0u,0xffu,0x1u);
case 0x66130f:
// guest 0x66130f size=1 ops=3 kind=ret
return ret(m,0x66130f,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_006613e0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x6613e0:
// guest 0x6613e0 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x6613e0,0x4u);
case 0x6613e4:
// guest 0x6613e4 size=3 ops=9 kind=native
op_SUB_63d014e01d912413(m,0x6613e4,0x10u,0x0u,0xffu,0x1u);
case 0x6613e7:
// guest 0x6613e7 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x6613e7,0x0u,0xffu,0x1u);
case 0x6613e9:
// guest 0x6613e9 size=2 ops=1 kind=branch
return branch(0x0,0x6613f0,0x6613eb,op_JZ_e0d8aa90cf1c04fd(m,0x6613e9));
case 0x6613eb:
// guest 0x6613eb size=3 ops=2 kind=native
op_LEA_d62fc997766a306f(m,0x6613eb,0xfffffffcu);
case 0x6613ee:
// guest 0x6613ee size=2 ops=1 kind=branch
return branch(0x0,0x6613f2,0x6613f0,op_JMP_7ecfd8300118249e(m,0x6613ee));
case 0x6613f0:
// guest 0x6613f0 size=2 ops=9 kind=native
op_XOR_988346022badd88f(m,0x6613f0,0x0u,0xffu,0x1u);
case 0x6613f2:
// guest 0x6613f2 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x6613f2,0x4u);
case 0x6613f3:
// guest 0x6613f3 size=4 ops=3 kind=native
op_MOV_b7bd14c75f7c388e(m,0x6613f3,0x1cu);
case 0x6613f7:
// guest 0x6613f7 size=3 ops=10 kind=native
op_CMP_51bf143df2b8c756(m,0x6613f7,0x3u,0x0u,0xffu,0x1u);
case 0x6613fa:
// guest 0x6613fa size=2 ops=3 kind=branch
return branch(0x0,0x66141c,0x6613fc,op_JA_a99a7ce0a4a8e40b(m,0x6613fa));
case 0x6613fc:
// guest 0x6613fc size=2 ops=2 kind=native
op_MOV_a4890e9ae773f0c7(m,0x6613fc);
case 0x6613fe:
// guest 0x6613fe size=3 ops=3 kind=native
op_MOV_c3c61c2a4f4f3bce(m,0x6613fe,0x4u);
case 0x661401:
// guest 0x661401 size=4 ops=2 kind=native
op_LEA_d7305c7721e4857f(m,0x661401,0x4u);
case 0x661405:
// guest 0x661405 size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x661405,0x4u);
case 0x661406:
// guest 0x661406 size=2 ops=4 kind=stop
return stop(0x661406,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",0,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6689800,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x661408:
// guest 0x661408 size=3 ops=14 kind=native
op_FLD_fa9f39f0db58094a(m,0x661408,0x0u);
case 0x66140b:
// guest 0x66140b size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x66140b,0x4u);
case 0x66140c:
// guest 0x66140c size=3 ops=10 kind=native
op_FSTP_226493a4fbf806de(m,0x66140c,0x0u);
case 0x66140f:
// guest 0x66140f size=5 ops=3 kind=stop
return stop(0x66140f,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6689812,4]]],["CALL",null,[["ram",6646832,4]]]]
case 0x661414:
// guest 0x661414 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x661414,0x4u,0x0u,0xffu,0x1u);
case 0x661417:
// guest 0x661417 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x661417,0x0u,0x4u);
case 0x661418:
// guest 0x661418 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x661418,0x10u,0x0u,0xffu,0x1u);
case 0x66141b:
// guest 0x66141b size=1 ops=3 kind=ret
return ret(m,0x66141b,1,0);
case 0x66141c:
// guest 0x66141c size=6 ops=1 kind=native
op_MOV_4b4fc91b977cffc9(m,0x66141c,0xa17ca4u);
case 0x661422:
// guest 0x661422 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x661422,0x8cb320u,0x4u);
case 0x661427:
// guest 0x661427 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x661427,0x4u);
case 0x661428:
// guest 0x661428 size=5 ops=3 kind=stop
return stop(0x661428,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6689837,4]]],["CALL",null,[["ram",7212928,4]]]]
case 0x66142d:
// guest 0x66142d size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x66142d,0x8u,0x0u,0xffu,0x1u);
case 0x661430:
// guest 0x661430 size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x661430,0x0u,0xffu,0x1u);
case 0x661432:
// guest 0x661432 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x661432,0x0u,0x4u);
case 0x661433:
// guest 0x661433 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x661433,0x10u,0x0u,0xffu,0x1u);
case 0x661436:
// guest 0x661436 size=1 ops=3 kind=ret
return ret(m,0x661436,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_00661470([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x661470:
// guest 0x661470 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x661470,0x4u);
case 0x661474:
// guest 0x661474 size=3 ops=9 kind=native
op_SUB_63d014e01d912413(m,0x661474,0x18u,0x0u,0xffu,0x1u);
case 0x661477:
// guest 0x661477 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x661477,0x0u,0xffu,0x1u);
case 0x661479:
// guest 0x661479 size=2 ops=1 kind=branch
return branch(0x0,0x661480,0x66147b,op_JZ_e0d8aa90cf1c04fd(m,0x661479));
case 0x66147b:
// guest 0x66147b size=3 ops=2 kind=native
op_LEA_d62fc997766a306f(m,0x66147b,0xfffffffcu);
case 0x66147e:
// guest 0x66147e size=2 ops=1 kind=branch
return branch(0x0,0x661482,0x661480,op_JMP_7ecfd8300118249e(m,0x66147e));
case 0x661480:
// guest 0x661480 size=2 ops=9 kind=native
op_XOR_988346022badd88f(m,0x661480,0x0u,0xffu,0x1u);
case 0x661482:
// guest 0x661482 size=2 ops=2 kind=native
op_MOV_a4890e9ae773f0c7(m,0x661482);
case 0x661484:
// guest 0x661484 size=3 ops=3 kind=native
op_MOV_c3c61c2a4f4f3bce(m,0x661484,0x4u);
case 0x661487:
// guest 0x661487 size=4 ops=2 kind=native
op_LEA_d7305c7721e4857f(m,0x661487,0xcu);
case 0x66148b:
// guest 0x66148b size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x66148b,0x4u);
case 0x66148c:
// guest 0x66148c size=2 ops=4 kind=stop
return stop(0x66148c,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",0,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6689934,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x66148e:
// guest 0x66148e size=5 ops=6 kind=native
op_MOVSS_25ce21cd4b8d86b5(m,0x66148e,0x4u);
case 0x661493:
// guest 0x661493 size=5 ops=6 kind=native
op_MOVSS_277e8c006075db81(m,0x661493,0x8u);
case 0x661498:
// guest 0x661498 size=4 ops=5 kind=native
op_MOVSS_1bfb0babd5578128(m,0x661498);
case 0x66149c:
// guest 0x66149c size=8 ops=4 kind=native
op_MOVSS_3edf121f27f7f263(m,0x66149c,0x8a8670u);
case 0x6614a4:
// guest 0x6614a4 size=3 ops=1 kind=native
op_LEA_936beec34ecc9769(m,0x6614a4);
case 0x6614a7:
// guest 0x6614a7 size=4 ops=1 kind=native
op_MULSS_7a5578f1d6616d91(m,0x6614a7);
case 0x6614ab:
// guest 0x6614ab size=4 ops=1 kind=native
op_MULSS_a7d884c4379dc5ce(m,0x6614ab);
case 0x6614af:
// guest 0x6614af size=4 ops=1 kind=native
op_MULSS_6f2575045b9c4c49(m,0x6614af);
case 0x6614b3:
// guest 0x6614b3 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x6614b3,0x4u);
case 0x6614b4:
// guest 0x6614b4 size=6 ops=3 kind=native
op_MOVSS_34e21642a68966fd(m,0x6614b4,0x4u);
case 0x6614ba:
// guest 0x6614ba size=6 ops=3 kind=native
op_MOVSS_a23e2f41873b9020(m,0x6614ba,0x8u);
case 0x6614c0:
// guest 0x6614c0 size=6 ops=3 kind=native
op_MOVSS_bd4802ea72fb24e7(m,0x6614c0,0xcu);
case 0x6614c6:
// guest 0x6614c6 size=5 ops=3 kind=stop
return stop(0x6614c6,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6689995,4]]],["CALL",null,[["ram",6651696,4]]]]
case 0x6614cb:
// guest 0x6614cb size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x6614cb,0x1cu,0x0u,0xffu,0x1u);
case 0x6614ce:
// guest 0x6614ce size=1 ops=3 kind=ret
return ret(m,0x6614ce,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_006614d0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x6614d0:
// guest 0x6614d0 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x6614d0,0x4u);
case 0x6614d4:
// guest 0x6614d4 size=3 ops=9 kind=native
op_SUB_63d014e01d912413(m,0x6614d4,0xcu,0x0u,0xffu,0x1u);
case 0x6614d7:
// guest 0x6614d7 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x6614d7,0x0u,0xffu,0x1u);
case 0x6614d9:
// guest 0x6614d9 size=2 ops=1 kind=branch
return branch(0x0,0x6614e0,0x6614db,op_JZ_e0d8aa90cf1c04fd(m,0x6614d9));
case 0x6614db:
// guest 0x6614db size=3 ops=2 kind=native
op_LEA_d62fc997766a306f(m,0x6614db,0xfffffffcu);
case 0x6614de:
// guest 0x6614de size=2 ops=1 kind=branch
return branch(0x0,0x6614e2,0x6614e0,op_JMP_7ecfd8300118249e(m,0x6614de));
case 0x6614e0:
// guest 0x6614e0 size=2 ops=9 kind=native
op_XOR_988346022badd88f(m,0x6614e0,0x0u,0xffu,0x1u);
case 0x6614e2:
// guest 0x6614e2 size=2 ops=2 kind=native
op_MOV_a4890e9ae773f0c7(m,0x6614e2);
case 0x6614e4:
// guest 0x6614e4 size=3 ops=3 kind=native
op_MOV_c3c61c2a4f4f3bce(m,0x6614e4,0x4u);
case 0x6614e7:
// guest 0x6614e7 size=3 ops=1 kind=native
op_LEA_e23c1533d3a9b8d7(m,0x6614e7);
case 0x6614ea:
// guest 0x6614ea size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x6614ea,0x4u);
case 0x6614eb:
// guest 0x6614eb size=2 ops=4 kind=stop
return stop(0x6614eb,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",0,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6690029,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x6614ed:
// guest 0x6614ed size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x6614ed,0x4u);
case 0x6614ee:
// guest 0x6614ee size=5 ops=3 kind=stop
return stop(0x6614ee,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6690035,4]]],["CALL",null,[["ram",6651696,4]]]]
case 0x6614f3:
// guest 0x6614f3 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x6614f3,0x10u,0x0u,0xffu,0x1u);
case 0x6614f6:
// guest 0x6614f6 size=1 ops=3 kind=ret
return ret(m,0x6614f6,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_00661500([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x661500:
// guest 0x661500 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x661500,0x4u);
case 0x661504:
// guest 0x661504 size=3 ops=9 kind=native
op_SUB_63d014e01d912413(m,0x661504,0xcu,0x0u,0xffu,0x1u);
case 0x661507:
// guest 0x661507 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x661507,0x0u,0xffu,0x1u);
case 0x661509:
// guest 0x661509 size=2 ops=1 kind=branch
return branch(0x0,0x661510,0x66150b,op_JZ_e0d8aa90cf1c04fd(m,0x661509));
case 0x66150b:
// guest 0x66150b size=3 ops=2 kind=native
op_LEA_d62fc997766a306f(m,0x66150b,0xfffffffcu);
case 0x66150e:
// guest 0x66150e size=2 ops=1 kind=branch
return branch(0x0,0x661512,0x661510,op_JMP_7ecfd8300118249e(m,0x66150e));
case 0x661510:
// guest 0x661510 size=2 ops=9 kind=native
op_XOR_988346022badd88f(m,0x661510,0x0u,0xffu,0x1u);
case 0x661512:
// guest 0x661512 size=2 ops=2 kind=native
op_MOV_a4890e9ae773f0c7(m,0x661512);
case 0x661514:
// guest 0x661514 size=3 ops=3 kind=native
op_MOV_c3c61c2a4f4f3bce(m,0x661514,0x4u);
case 0x661517:
// guest 0x661517 size=3 ops=1 kind=native
op_LEA_e23c1533d3a9b8d7(m,0x661517);
case 0x66151a:
// guest 0x66151a size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x66151a,0x4u);
case 0x66151b:
// guest 0x66151b size=2 ops=4 kind=stop
return stop(0x66151b,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",0,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6690077,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x66151d:
// guest 0x66151d size=4 ops=5 kind=native
op_MOVSS_c0c1cb9ce74ae3f0(m,0x66151d);
case 0x661521:
// guest 0x661521 size=5 ops=6 kind=native
op_MOVSS_277e8c006075db81(m,0x661521,0x4u);
case 0x661526:
// guest 0x661526 size=5 ops=6 kind=native
op_MOVSS_25ce21cd4b8d86b5(m,0x661526,0x8u);
case 0x66152b:
// guest 0x66152b size=3 ops=4 kind=native
op_MOVAPS_5a21b109d0893e00(m,0x66152b);
case 0x66152e:
// guest 0x66152e size=4 ops=1 kind=native
op_MULSS_6f2575045b9c4c49(m,0x66152e);
case 0x661532:
// guest 0x661532 size=3 ops=4 kind=native
op_MOVAPS_affaf4e5b54aa3fa(m,0x661532);
case 0x661535:
// guest 0x661535 size=4 ops=1 kind=native
op_MULSS_17c80180ac297025(m,0x661535);
case 0x661539:
// guest 0x661539 size=3 ops=4 kind=native
op_MOVAPS_7f09fe366b56e39c(m,0x661539);
case 0x66153c:
// guest 0x66153c size=4 ops=1 kind=native
op_ADDSS_630747f912921d19(m,0x66153c);
case 0x661540:
// guest 0x661540 size=4 ops=1 kind=native
op_MULSS_f744669beb128c54(m,0x661540);
case 0x661544:
// guest 0x661544 size=4 ops=1 kind=native
op_ADDSS_3c97f87424f45c0e(m,0x661544);
case 0x661548:
// guest 0x661548 size=7 ops=10 kind=native
op_COMISS_51669421c91edbc1(m,0x661548,0x8a77a4u);
case 0x66154f:
// guest 0x66154f size=2 ops=2 kind=branch
return branch(0x0,0x66155a,0x661551,op_JBE_b967ebb4b5b89628(m,0x66154f));
case 0x661551:
// guest 0x661551 size=5 ops=1 kind=native
op_MOV_46a8cf8eab3aa2eb(m,0x661551,0x1u);
case 0x661556:
// guest 0x661556 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x661556,0xcu,0x0u,0xffu,0x1u);
case 0x661559:
// guest 0x661559 size=1 ops=3 kind=ret
return ret(m,0x661559,1,0);
case 0x66155a:
// guest 0x66155a size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x66155a,0x0u,0xffu,0x1u);
case 0x66155c:
// guest 0x66155c size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x66155c,0xcu,0x0u,0xffu,0x1u);
case 0x66155f:
// guest 0x66155f size=1 ops=3 kind=ret
return ret(m,0x66155f,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_00661630([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x661630:
// guest 0x661630 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x661630,0x4u);
case 0x661634:
// guest 0x661634 size=3 ops=9 kind=native
op_SUB_63d014e01d912413(m,0x661634,0xcu,0x0u,0xffu,0x1u);
case 0x661637:
// guest 0x661637 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x661637,0x0u,0xffu,0x1u);
case 0x661639:
// guest 0x661639 size=2 ops=1 kind=branch
return branch(0x0,0x661640,0x66163b,op_JZ_e0d8aa90cf1c04fd(m,0x661639));
case 0x66163b:
// guest 0x66163b size=3 ops=2 kind=native
op_LEA_d62fc997766a306f(m,0x66163b,0xfffffffcu);
case 0x66163e:
// guest 0x66163e size=2 ops=1 kind=branch
return branch(0x0,0x661642,0x661640,op_JMP_7ecfd8300118249e(m,0x66163e));
case 0x661640:
// guest 0x661640 size=2 ops=9 kind=native
op_XOR_988346022badd88f(m,0x661640,0x0u,0xffu,0x1u);
case 0x661642:
// guest 0x661642 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x661642,0x4u);
case 0x661643:
// guest 0x661643 size=4 ops=3 kind=native
op_MOV_b7bd14c75f7c388e(m,0x661643,0x18u);
case 0x661647:
// guest 0x661647 size=3 ops=10 kind=native
op_CMP_51bf143df2b8c756(m,0x661647,0x2u,0x0u,0xffu,0x1u);
case 0x66164a:
// guest 0x66164a size=2 ops=3 kind=branch
return branch(0x0,0x66166c,0x66164c,op_JA_a99a7ce0a4a8e40b(m,0x66164a));
case 0x66164c:
// guest 0x66164c size=2 ops=2 kind=native
op_MOV_a4890e9ae773f0c7(m,0x66164c);
case 0x66164e:
// guest 0x66164e size=3 ops=3 kind=native
op_MOV_c3c61c2a4f4f3bce(m,0x66164e,0x4u);
case 0x661651:
// guest 0x661651 size=4 ops=2 kind=native
op_LEA_d7305c7721e4857f(m,0x661651,0x4u);
case 0x661655:
// guest 0x661655 size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x661655,0x4u);
case 0x661656:
// guest 0x661656 size=2 ops=4 kind=stop
return stop(0x661656,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",0,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6690392,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x661658:
// guest 0x661658 size=3 ops=14 kind=native
op_FLD_fa9f39f0db58094a(m,0x661658,0x0u);
case 0x66165b:
// guest 0x66165b size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x66165b,0x4u);
case 0x66165c:
// guest 0x66165c size=3 ops=10 kind=native
op_FSTP_226493a4fbf806de(m,0x66165c,0x0u);
case 0x66165f:
// guest 0x66165f size=5 ops=3 kind=stop
return stop(0x66165f,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6690404,4]]],["CALL",null,[["ram",6646832,4]]]]
case 0x661664:
// guest 0x661664 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x661664,0x4u,0x0u,0xffu,0x1u);
case 0x661667:
// guest 0x661667 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x661667,0x0u,0x4u);
case 0x661668:
// guest 0x661668 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x661668,0xcu,0x0u,0xffu,0x1u);
case 0x66166b:
// guest 0x66166b size=1 ops=3 kind=ret
return ret(m,0x66166b,1,0);
case 0x66166c:
// guest 0x66166c size=6 ops=1 kind=native
op_MOV_4b4fc91b977cffc9(m,0x66166c,0xa17ca4u);
case 0x661672:
// guest 0x661672 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x661672,0x8cb320u,0x4u);
case 0x661677:
// guest 0x661677 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x661677,0x4u);
case 0x661678:
// guest 0x661678 size=5 ops=3 kind=stop
return stop(0x661678,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6690429,4]]],["CALL",null,[["ram",7212928,4]]]]
case 0x66167d:
// guest 0x66167d size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x66167d,0x8u,0x0u,0xffu,0x1u);
case 0x661680:
// guest 0x661680 size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x661680,0x0u,0xffu,0x1u);
case 0x661682:
// guest 0x661682 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x661682,0x0u,0x4u);
case 0x661683:
// guest 0x661683 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x661683,0xcu,0x0u,0xffu,0x1u);
case 0x661686:
// guest 0x661686 size=1 ops=3 kind=ret
return ret(m,0x661686,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_006616c0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x6616c0:
// guest 0x6616c0 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x6616c0,0x4u);
case 0x6616c4:
// guest 0x6616c4 size=3 ops=9 kind=native
op_SUB_63d014e01d912413(m,0x6616c4,0x8u,0x0u,0xffu,0x1u);
case 0x6616c7:
// guest 0x6616c7 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x6616c7,0x0u,0xffu,0x1u);
case 0x6616c9:
// guest 0x6616c9 size=2 ops=1 kind=branch
return branch(0x0,0x6616d0,0x6616cb,op_JZ_e0d8aa90cf1c04fd(m,0x6616c9));
case 0x6616cb:
// guest 0x6616cb size=3 ops=2 kind=native
op_LEA_d62fc997766a306f(m,0x6616cb,0xfffffffcu);
case 0x6616ce:
// guest 0x6616ce size=2 ops=1 kind=branch
return branch(0x0,0x6616d2,0x6616d0,op_JMP_7ecfd8300118249e(m,0x6616ce));
case 0x6616d0:
// guest 0x6616d0 size=2 ops=9 kind=native
op_XOR_988346022badd88f(m,0x6616d0,0x0u,0xffu,0x1u);
case 0x6616d2:
// guest 0x6616d2 size=2 ops=2 kind=native
op_MOV_a4890e9ae773f0c7(m,0x6616d2);
case 0x6616d4:
// guest 0x6616d4 size=3 ops=3 kind=native
op_MOV_c3c61c2a4f4f3bce(m,0x6616d4,0x4u);
case 0x6616d7:
// guest 0x6616d7 size=3 ops=1 kind=native
op_LEA_e23c1533d3a9b8d7(m,0x6616d7);
case 0x6616da:
// guest 0x6616da size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x6616da,0x4u);
case 0x6616db:
// guest 0x6616db size=2 ops=4 kind=stop
return stop(0x6616db,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",0,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6690525,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x6616dd:
// guest 0x6616dd size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x6616dd,0x4u);
case 0x6616de:
// guest 0x6616de size=5 ops=3 kind=stop
return stop(0x6616de,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6690531,4]]],["CALL",null,[["ram",6651536,4]]]]
case 0x6616e3:
// guest 0x6616e3 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x6616e3,0xcu,0x0u,0xffu,0x1u);
case 0x6616e6:
// guest 0x6616e6 size=1 ops=3 kind=ret
return ret(m,0x6616e6,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_006616f0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x6616f0:
// guest 0x6616f0 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x6616f0,0x4u);
case 0x6616f4:
// guest 0x6616f4 size=3 ops=9 kind=native
op_SUB_63d014e01d912413(m,0x6616f4,0x8u,0x0u,0xffu,0x1u);
case 0x6616f7:
// guest 0x6616f7 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x6616f7,0x0u,0xffu,0x1u);
case 0x6616f9:
// guest 0x6616f9 size=2 ops=1 kind=branch
return branch(0x0,0x661700,0x6616fb,op_JZ_e0d8aa90cf1c04fd(m,0x6616f9));
case 0x6616fb:
// guest 0x6616fb size=3 ops=2 kind=native
op_LEA_d62fc997766a306f(m,0x6616fb,0xfffffffcu);
case 0x6616fe:
// guest 0x6616fe size=2 ops=1 kind=branch
return branch(0x0,0x661702,0x661700,op_JMP_7ecfd8300118249e(m,0x6616fe));
case 0x661700:
// guest 0x661700 size=2 ops=9 kind=native
op_XOR_988346022badd88f(m,0x661700,0x0u,0xffu,0x1u);
case 0x661702:
// guest 0x661702 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x661702,0x4u);
case 0x661703:
// guest 0x661703 size=4 ops=3 kind=native
op_MOV_b7bd14c75f7c388e(m,0x661703,0x14u);
case 0x661707:
// guest 0x661707 size=3 ops=10 kind=native
op_CMP_6d3bd5973e0c776a(m,0x661707,0x1u,0x0u,0xffu);
case 0x66170a:
// guest 0x66170a size=2 ops=3 kind=branch
return branch(0x0,0x66172c,0x66170c,op_JA_a99a7ce0a4a8e40b(m,0x66170a));
case 0x66170c:
// guest 0x66170c size=2 ops=2 kind=native
op_MOV_a4890e9ae773f0c7(m,0x66170c);
case 0x66170e:
// guest 0x66170e size=3 ops=3 kind=native
op_MOV_c3c61c2a4f4f3bce(m,0x66170e,0x4u);
case 0x661711:
// guest 0x661711 size=4 ops=2 kind=native
op_LEA_d7305c7721e4857f(m,0x661711,0x4u);
case 0x661715:
// guest 0x661715 size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x661715,0x4u);
case 0x661716:
// guest 0x661716 size=2 ops=4 kind=stop
return stop(0x661716,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",0,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6690584,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x661718:
// guest 0x661718 size=3 ops=14 kind=native
op_FLD_fa9f39f0db58094a(m,0x661718,0x0u);
case 0x66171b:
// guest 0x66171b size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x66171b,0x4u);
case 0x66171c:
// guest 0x66171c size=3 ops=10 kind=native
op_FSTP_226493a4fbf806de(m,0x66171c,0x0u);
case 0x66171f:
// guest 0x66171f size=5 ops=3 kind=stop
return stop(0x66171f,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6690596,4]]],["CALL",null,[["ram",6646832,4]]]]
case 0x661724:
// guest 0x661724 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x661724,0x4u,0x0u,0xffu,0x1u);
case 0x661727:
// guest 0x661727 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x661727,0x0u,0x4u);
case 0x661728:
// guest 0x661728 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x661728,0x8u,0x0u,0xffu,0x1u);
case 0x66172b:
// guest 0x66172b size=1 ops=3 kind=ret
return ret(m,0x66172b,1,0);
case 0x66172c:
// guest 0x66172c size=6 ops=1 kind=native
op_MOV_4b4fc91b977cffc9(m,0x66172c,0xa17ca4u);
case 0x661732:
// guest 0x661732 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x661732,0x8cb320u,0x4u);
case 0x661737:
// guest 0x661737 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x661737,0x4u);
case 0x661738:
// guest 0x661738 size=5 ops=3 kind=stop
return stop(0x661738,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6690621,4]]],["CALL",null,[["ram",7212928,4]]]]
case 0x66173d:
// guest 0x66173d size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x66173d,0x8u,0x0u,0xffu,0x1u);
case 0x661740:
// guest 0x661740 size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x661740,0x0u,0xffu,0x1u);
case 0x661742:
// guest 0x661742 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x661742,0x0u,0x4u);
case 0x661743:
// guest 0x661743 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x661743,0x8u,0x0u,0xffu,0x1u);
case 0x661746:
// guest 0x661746 size=1 ops=3 kind=ret
return ret(m,0x661746,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_006617b0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x6617b0:
// guest 0x6617b0 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x6617b0,0x4u);
case 0x6617b4:
// guest 0x6617b4 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x6617b4,0x0u,0xffu,0x1u);
case 0x6617b6:
// guest 0x6617b6 size=2 ops=1 kind=branch
return branch(0x0,0x6617c6,0x6617b8,op_JZ_e0d8aa90cf1c04fd(m,0x6617b6));
case 0x6617b8:
// guest 0x6617b8 size=3 ops=2 kind=native
op_LEA_d62fc997766a306f(m,0x6617b8,0xfffffffcu);
case 0x6617bb:
// guest 0x6617bb size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x6617bb,0x8u);
case 0x6617bf:
// guest 0x6617bf size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x6617bf,0x4u);
case 0x6617c0:
// guest 0x6617c0 size=5 ops=3 kind=stop
return stop(0x6617c0,"CALL","call-unresolved-entry"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6690757,4]]],["CALL",null,[["ram",6675872,4]]]]
case 0x6617c5:
// guest 0x6617c5 size=1 ops=3 kind=ret
return ret(m,0x6617c5,1,0);
case 0x6617c6:
// guest 0x6617c6 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x6617c6,0x8u);
case 0x6617ca:
// guest 0x6617ca size=2 ops=9 kind=native
op_XOR_988346022badd88f(m,0x6617ca,0x0u,0xffu,0x1u);
case 0x6617cc:
// guest 0x6617cc size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x6617cc,0x4u);
case 0x6617cd:
// guest 0x6617cd size=5 ops=3 kind=stop
return stop(0x6617cd,"CALL","call-unresolved-entry"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6690770,4]]],["CALL",null,[["ram",6675872,4]]]]
case 0x6617d2:
// guest 0x6617d2 size=1 ops=3 kind=ret
return ret(m,0x6617d2,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_006617e0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x6617e0:
// guest 0x6617e0 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x6617e0,0x4u);
case 0x6617e4:
// guest 0x6617e4 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x6617e4,0x0u,0xffu,0x1u);
case 0x6617e6:
// guest 0x6617e6 size=2 ops=1 kind=branch
return branch(0x0,0x6617f6,0x6617e8,op_JZ_e0d8aa90cf1c04fd(m,0x6617e6));
case 0x6617e8:
// guest 0x6617e8 size=3 ops=2 kind=native
op_LEA_d62fc997766a306f(m,0x6617e8,0xfffffffcu);
case 0x6617eb:
// guest 0x6617eb size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x6617eb,0x8u);
case 0x6617ef:
// guest 0x6617ef size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x6617ef,0x4u);
case 0x6617f0:
// guest 0x6617f0 size=5 ops=3 kind=stop
return stop(0x6617f0,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6690805,4]]],["CALL",null,[["ram",6676000,4]]]]
case 0x6617f5:
// guest 0x6617f5 size=1 ops=3 kind=ret
return ret(m,0x6617f5,1,0);
case 0x6617f6:
// guest 0x6617f6 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x6617f6,0x8u);
case 0x6617fa:
// guest 0x6617fa size=2 ops=9 kind=native
op_XOR_988346022badd88f(m,0x6617fa,0x0u,0xffu,0x1u);
case 0x6617fc:
// guest 0x6617fc size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x6617fc,0x4u);
case 0x6617fd:
// guest 0x6617fd size=5 ops=3 kind=stop
return stop(0x6617fd,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6690818,4]]],["CALL",null,[["ram",6676000,4]]]]
case 0x661802:
// guest 0x661802 size=1 ops=3 kind=ret
return ret(m,0x661802,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_00661810([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x661810:
// guest 0x661810 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x661810,0x4u);
case 0x661814:
// guest 0x661814 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x661814,0x0u,0xffu,0x1u);
case 0x661816:
// guest 0x661816 size=2 ops=1 kind=branch
return branch(0x0,0x661826,0x661818,op_JZ_e0d8aa90cf1c04fd(m,0x661816));
case 0x661818:
// guest 0x661818 size=3 ops=2 kind=native
op_LEA_d62fc997766a306f(m,0x661818,0xfffffffcu);
case 0x66181b:
// guest 0x66181b size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x66181b,0x8u);
case 0x66181f:
// guest 0x66181f size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x66181f,0x4u);
case 0x661820:
// guest 0x661820 size=5 ops=3 kind=stop
return stop(0x661820,"CALL","call-unresolved-entry"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6690853,4]]],["CALL",null,[["ram",6676144,4]]]]
case 0x661825:
// guest 0x661825 size=1 ops=3 kind=ret
return ret(m,0x661825,1,0);
case 0x661826:
// guest 0x661826 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x661826,0x8u);
case 0x66182a:
// guest 0x66182a size=2 ops=9 kind=native
op_XOR_988346022badd88f(m,0x66182a,0x0u,0xffu,0x1u);
case 0x66182c:
// guest 0x66182c size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x66182c,0x4u);
case 0x66182d:
// guest 0x66182d size=5 ops=3 kind=stop
return stop(0x66182d,"CALL","call-unresolved-entry"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6690866,4]]],["CALL",null,[["ram",6676144,4]]]]
case 0x661832:
// guest 0x661832 size=1 ops=3 kind=ret
return ret(m,0x661832,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_00661890([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x661890:
// guest 0x661890 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x661890,0x4u);
case 0x661894:
// guest 0x661894 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x661894,0x0u,0xffu,0x1u);
case 0x661896:
// guest 0x661896 size=2 ops=1 kind=branch
return branch(0x0,0x6618a6,0x661898,op_JZ_e0d8aa90cf1c04fd(m,0x661896));
case 0x661898:
// guest 0x661898 size=3 ops=2 kind=native
op_LEA_d62fc997766a306f(m,0x661898,0xfffffffcu);
case 0x66189b:
// guest 0x66189b size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x66189b,0x8u);
case 0x66189f:
// guest 0x66189f size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x66189f,0x4u);
case 0x6618a0:
// guest 0x6618a0 size=5 ops=3 kind=stop
return stop(0x6618a0,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6690981,4]]],["CALL",null,[["ram",6676448,4]]]]
case 0x6618a5:
// guest 0x6618a5 size=1 ops=3 kind=ret
return ret(m,0x6618a5,1,0);
case 0x6618a6:
// guest 0x6618a6 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x6618a6,0x8u);
case 0x6618aa:
// guest 0x6618aa size=2 ops=9 kind=native
op_XOR_988346022badd88f(m,0x6618aa,0x0u,0xffu,0x1u);
case 0x6618ac:
// guest 0x6618ac size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x6618ac,0x4u);
case 0x6618ad:
// guest 0x6618ad size=5 ops=3 kind=stop
return stop(0x6618ad,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6690994,4]]],["CALL",null,[["ram",6676448,4]]]]
case 0x6618b2:
// guest 0x6618b2 size=1 ops=3 kind=ret
return ret(m,0x6618b2,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_00661900([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x661900:
// guest 0x661900 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x661900,0x4u);
case 0x661904:
// guest 0x661904 size=3 ops=9 kind=native
op_SUB_63d014e01d912413(m,0x661904,0x10u,0x0u,0xffu,0x1u);
case 0x661907:
// guest 0x661907 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x661907,0x0u,0xffu,0x1u);
case 0x661909:
// guest 0x661909 size=2 ops=1 kind=branch
return branch(0x0,0x661910,0x66190b,op_JZ_e0d8aa90cf1c04fd(m,0x661909));
case 0x66190b:
// guest 0x66190b size=3 ops=2 kind=native
op_LEA_d62fc997766a306f(m,0x66190b,0xfffffffcu);
case 0x66190e:
// guest 0x66190e size=2 ops=1 kind=branch
return branch(0x0,0x661912,0x661910,op_JMP_7ecfd8300118249e(m,0x66190e));
case 0x661910:
// guest 0x661910 size=2 ops=9 kind=native
op_XOR_988346022badd88f(m,0x661910,0x0u,0xffu,0x1u);
case 0x661912:
// guest 0x661912 size=2 ops=2 kind=native
op_MOV_a4890e9ae773f0c7(m,0x661912);
case 0x661914:
// guest 0x661914 size=3 ops=3 kind=native
op_MOV_c3c61c2a4f4f3bce(m,0x661914,0x4u);
case 0x661917:
// guest 0x661917 size=3 ops=1 kind=native
op_LEA_e23c1533d3a9b8d7(m,0x661917);
case 0x66191a:
// guest 0x66191a size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x66191a,0x4u);
case 0x66191b:
// guest 0x66191b size=2 ops=4 kind=stop
return stop(0x66191b,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",0,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6691101,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x66191d:
// guest 0x66191d size=3 ops=1 kind=native
op_LEA_936beec34ecc9769(m,0x66191d);
case 0x661920:
// guest 0x661920 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x661920,0x10u,0x4u);
case 0x661922:
// guest 0x661922 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x661922,0x4u);
case 0x661923:
// guest 0x661923 size=5 ops=3 kind=stop
return stop(0x661923,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6691112,4]]],["CALL",null,[["ram",7260592,4]]]]
case 0x661928:
// guest 0x661928 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x661928,0x18u,0x0u,0xffu,0x1u);
case 0x66192b:
// guest 0x66192b size=1 ops=3 kind=ret
return ret(m,0x66192b,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_00661930([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x661930:
// guest 0x661930 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x661930,0x4u);
case 0x661934:
// guest 0x661934 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x661934,0x0u,0xffu,0x1u);
case 0x661936:
// guest 0x661936 size=2 ops=1 kind=branch
return branch(0x0,0x661946,0x661938,op_JZ_e0d8aa90cf1c04fd(m,0x661936));
case 0x661938:
// guest 0x661938 size=3 ops=2 kind=native
op_LEA_d62fc997766a306f(m,0x661938,0xfffffffcu);
case 0x66193b:
// guest 0x66193b size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x66193b,0x8u);
case 0x66193f:
// guest 0x66193f size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x66193f,0x4u);
case 0x661940:
// guest 0x661940 size=5 ops=3 kind=stop
return stop(0x661940,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6691141,4]]],["CALL",null,[["ram",6676624,4]]]]
case 0x661945:
// guest 0x661945 size=1 ops=3 kind=ret
return ret(m,0x661945,1,0);
case 0x661946:
// guest 0x661946 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x661946,0x8u);
case 0x66194a:
// guest 0x66194a size=2 ops=9 kind=native
op_XOR_988346022badd88f(m,0x66194a,0x0u,0xffu,0x1u);
case 0x66194c:
// guest 0x66194c size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x66194c,0x4u);
case 0x66194d:
// guest 0x66194d size=5 ops=3 kind=stop
return stop(0x66194d,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6691154,4]]],["CALL",null,[["ram",6676624,4]]]]
case 0x661952:
// guest 0x661952 size=1 ops=3 kind=ret
return ret(m,0x661952,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_006625c0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x6625c0:
// guest 0x6625c0 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x6625c0,0x4u);
case 0x6625c4:
// guest 0x6625c4 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x6625c4,0x0u,0xffu,0x1u);
case 0x6625c6:
// guest 0x6625c6 size=2 ops=1 kind=branch
return branch(0x0,0x6625d6,0x6625c8,op_JZ_e0d8aa90cf1c04fd(m,0x6625c6));
case 0x6625c8:
// guest 0x6625c8 size=3 ops=2 kind=native
op_LEA_d62fc997766a306f(m,0x6625c8,0xfffffffcu);
case 0x6625cb:
// guest 0x6625cb size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x6625cb,0x8u);
case 0x6625cf:
// guest 0x6625cf size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x6625cf,0x4u);
case 0x6625d0:
// guest 0x6625d0 size=5 ops=3 kind=stop
return stop(0x6625d0,"CALL","call-unresolved-entry"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6694357,4]]],["CALL",null,[["ram",6679680,4]]]]
case 0x6625d5:
// guest 0x6625d5 size=1 ops=3 kind=ret
return ret(m,0x6625d5,1,0);
case 0x6625d6:
// guest 0x6625d6 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x6625d6,0x8u);
case 0x6625da:
// guest 0x6625da size=2 ops=9 kind=native
op_XOR_988346022badd88f(m,0x6625da,0x0u,0xffu,0x1u);
case 0x6625dc:
// guest 0x6625dc size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x6625dc,0x4u);
case 0x6625dd:
// guest 0x6625dd size=5 ops=3 kind=stop
return stop(0x6625dd,"CALL","call-unresolved-entry"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6694370,4]]],["CALL",null,[["ram",6679680,4]]]]
case 0x6625e2:
// guest 0x6625e2 size=1 ops=3 kind=ret
return ret(m,0x6625e2,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_00662620([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x662620:
// guest 0x662620 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x662620,0x4u);
case 0x662624:
// guest 0x662624 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x662624,0x0u,0xffu,0x1u);
case 0x662626:
// guest 0x662626 size=2 ops=1 kind=branch
return branch(0x0,0x662636,0x662628,op_JZ_e0d8aa90cf1c04fd(m,0x662626));
case 0x662628:
// guest 0x662628 size=3 ops=2 kind=native
op_LEA_d62fc997766a306f(m,0x662628,0xfffffffcu);
case 0x66262b:
// guest 0x66262b size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x66262b,0x8u);
case 0x66262f:
// guest 0x66262f size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x66262f,0x4u);
case 0x662630:
// guest 0x662630 size=5 ops=3 kind=stop
return stop(0x662630,"CALL","call-unresolved-entry"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6694453,4]]],["CALL",null,[["ram",6679952,4]]]]
case 0x662635:
// guest 0x662635 size=1 ops=3 kind=ret
return ret(m,0x662635,1,0);
case 0x662636:
// guest 0x662636 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x662636,0x8u);
case 0x66263a:
// guest 0x66263a size=2 ops=9 kind=native
op_XOR_988346022badd88f(m,0x66263a,0x0u,0xffu,0x1u);
case 0x66263c:
// guest 0x66263c size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x66263c,0x4u);
case 0x66263d:
// guest 0x66263d size=5 ops=3 kind=stop
return stop(0x66263d,"CALL","call-unresolved-entry"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6694466,4]]],["CALL",null,[["ram",6679952,4]]]]
case 0x662642:
// guest 0x662642 size=1 ops=3 kind=ret
return ret(m,0x662642,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_00662710([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x662710:
// guest 0x662710 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x662710,0x4u);
case 0x662714:
// guest 0x662714 size=3 ops=9 kind=native
op_SUB_63d014e01d912413(m,0x662714,0xcu,0x0u,0xffu,0x1u);
case 0x662717:
// guest 0x662717 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x662717,0x0u,0xffu,0x1u);
case 0x662719:
// guest 0x662719 size=2 ops=1 kind=branch
return branch(0x0,0x662720,0x66271b,op_JZ_e0d8aa90cf1c04fd(m,0x662719));
case 0x66271b:
// guest 0x66271b size=3 ops=2 kind=native
op_LEA_d62fc997766a306f(m,0x66271b,0xfffffffcu);
case 0x66271e:
// guest 0x66271e size=2 ops=1 kind=branch
return branch(0x0,0x662722,0x662720,op_JMP_7ecfd8300118249e(m,0x66271e));
case 0x662720:
// guest 0x662720 size=2 ops=9 kind=native
op_XOR_988346022badd88f(m,0x662720,0x0u,0xffu,0x1u);
case 0x662722:
// guest 0x662722 size=2 ops=2 kind=native
op_MOV_a4890e9ae773f0c7(m,0x662722);
case 0x662724:
// guest 0x662724 size=3 ops=3 kind=native
op_MOV_c3c61c2a4f4f3bce(m,0x662724,0x4u);
case 0x662727:
// guest 0x662727 size=3 ops=1 kind=native
op_LEA_e23c1533d3a9b8d7(m,0x662727);
case 0x66272a:
// guest 0x66272a size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x66272a,0x4u);
case 0x66272b:
// guest 0x66272b size=2 ops=4 kind=stop
return stop(0x66272b,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",0,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6694701,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x66272d:
// guest 0x66272d size=3 ops=1 kind=native
op_LEA_936beec34ecc9769(m,0x66272d);
case 0x662730:
// guest 0x662730 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x662730,0xcu,0x4u);
case 0x662732:
// guest 0x662732 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x662732,0x4u);
case 0x662733:
// guest 0x662733 size=5 ops=3 kind=stop
return stop(0x662733,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6694712,4]]],["CALL",null,[["ram",7260592,4]]]]
case 0x662738:
// guest 0x662738 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x662738,0x14u,0x0u,0xffu,0x1u);
case 0x66273b:
// guest 0x66273b size=1 ops=3 kind=ret
return ret(m,0x66273b,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_006627a0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x6627a0:
// guest 0x6627a0 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x6627a0,0x4u);
case 0x6627a4:
// guest 0x6627a4 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x6627a4,0x0u,0xffu,0x1u);
case 0x6627a6:
// guest 0x6627a6 size=2 ops=1 kind=branch
return branch(0x0,0x6627b6,0x6627a8,op_JZ_e0d8aa90cf1c04fd(m,0x6627a6));
case 0x6627a8:
// guest 0x6627a8 size=3 ops=2 kind=native
op_LEA_d62fc997766a306f(m,0x6627a8,0xfffffffcu);
case 0x6627ab:
// guest 0x6627ab size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x6627ab,0x8u);
case 0x6627af:
// guest 0x6627af size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x6627af,0x4u);
case 0x6627b0:
// guest 0x6627b0 size=5 ops=3 kind=stop
return stop(0x6627b0,"CALL","call-unresolved-entry"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6694837,4]]],["CALL",null,[["ram",6680864,4]]]]
case 0x6627b5:
// guest 0x6627b5 size=1 ops=3 kind=ret
return ret(m,0x6627b5,1,0);
case 0x6627b6:
// guest 0x6627b6 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x6627b6,0x8u);
case 0x6627ba:
// guest 0x6627ba size=2 ops=9 kind=native
op_XOR_988346022badd88f(m,0x6627ba,0x0u,0xffu,0x1u);
case 0x6627bc:
// guest 0x6627bc size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x6627bc,0x4u);
case 0x6627bd:
// guest 0x6627bd size=5 ops=3 kind=stop
return stop(0x6627bd,"CALL","call-unresolved-entry"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6694850,4]]],["CALL",null,[["ram",6680864,4]]]]
case 0x6627c2:
// guest 0x6627c2 size=1 ops=3 kind=ret
return ret(m,0x6627c2,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_00662800([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x662800:
// guest 0x662800 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x662800,0x4u);
case 0x662804:
// guest 0x662804 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x662804,0x0u,0xffu,0x1u);
case 0x662806:
// guest 0x662806 size=2 ops=1 kind=branch
return branch(0x0,0x662816,0x662808,op_JZ_e0d8aa90cf1c04fd(m,0x662806));
case 0x662808:
// guest 0x662808 size=3 ops=2 kind=native
op_LEA_d62fc997766a306f(m,0x662808,0xfffffffcu);
case 0x66280b:
// guest 0x66280b size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x66280b,0x8u);
case 0x66280f:
// guest 0x66280f size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x66280f,0x4u);
case 0x662810:
// guest 0x662810 size=5 ops=3 kind=stop
return stop(0x662810,"CALL","call-unresolved-entry"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6694933,4]]],["CALL",null,[["ram",6681136,4]]]]
case 0x662815:
// guest 0x662815 size=1 ops=3 kind=ret
return ret(m,0x662815,1,0);
case 0x662816:
// guest 0x662816 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x662816,0x8u);
case 0x66281a:
// guest 0x66281a size=2 ops=9 kind=native
op_XOR_988346022badd88f(m,0x66281a,0x0u,0xffu,0x1u);
case 0x66281c:
// guest 0x66281c size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x66281c,0x4u);
case 0x66281d:
// guest 0x66281d size=5 ops=3 kind=stop
return stop(0x66281d,"CALL","call-unresolved-entry"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6694946,4]]],["CALL",null,[["ram",6681136,4]]]]
case 0x662822:
// guest 0x662822 size=1 ops=3 kind=ret
return ret(m,0x662822,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_00662830([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x662830:
// guest 0x662830 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x662830,0x4u);
case 0x662834:
// guest 0x662834 size=3 ops=9 kind=native
op_SUB_63d014e01d912413(m,0x662834,0x8u,0x0u,0xffu,0x1u);
case 0x662837:
// guest 0x662837 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x662837,0x0u,0xffu,0x1u);
case 0x662839:
// guest 0x662839 size=2 ops=1 kind=branch
return branch(0x0,0x662840,0x66283b,op_JZ_e0d8aa90cf1c04fd(m,0x662839));
case 0x66283b:
// guest 0x66283b size=3 ops=2 kind=native
op_LEA_d62fc997766a306f(m,0x66283b,0xfffffffcu);
case 0x66283e:
// guest 0x66283e size=2 ops=1 kind=branch
return branch(0x0,0x662842,0x662840,op_JMP_7ecfd8300118249e(m,0x66283e));
case 0x662840:
// guest 0x662840 size=2 ops=9 kind=native
op_XOR_988346022badd88f(m,0x662840,0x0u,0xffu,0x1u);
case 0x662842:
// guest 0x662842 size=2 ops=2 kind=native
op_MOV_a4890e9ae773f0c7(m,0x662842);
case 0x662844:
// guest 0x662844 size=3 ops=3 kind=native
op_MOV_c3c61c2a4f4f3bce(m,0x662844,0x4u);
case 0x662847:
// guest 0x662847 size=3 ops=1 kind=native
op_LEA_e23c1533d3a9b8d7(m,0x662847);
case 0x66284a:
// guest 0x66284a size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x66284a,0x4u);
case 0x66284b:
// guest 0x66284b size=2 ops=4 kind=stop
return stop(0x66284b,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",0,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6694989,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x66284d:
// guest 0x66284d size=3 ops=1 kind=native
op_LEA_936beec34ecc9769(m,0x66284d);
case 0x662850:
// guest 0x662850 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x662850,0x8u,0x4u);
case 0x662852:
// guest 0x662852 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x662852,0x4u);
case 0x662853:
// guest 0x662853 size=5 ops=3 kind=stop
return stop(0x662853,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6695000,4]]],["CALL",null,[["ram",7260592,4]]]]
case 0x662858:
// guest 0x662858 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x662858,0x10u,0x0u,0xffu,0x1u);
case 0x66285b:
// guest 0x66285b size=1 ops=3 kind=ret
return ret(m,0x66285b,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_006644b0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x6644b0:
// guest 0x6644b0 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x6644b0,0x4u);
case 0x6644b4:
// guest 0x6644b4 size=3 ops=9 kind=native
op_SUB_63d014e01d912413(m,0x6644b4,0x10u,0x0u,0xffu,0x1u);
case 0x6644b7:
// guest 0x6644b7 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x6644b7,0x0u,0xffu,0x1u);
case 0x6644b9:
// guest 0x6644b9 size=2 ops=1 kind=branch
return branch(0x0,0x6644c0,0x6644bb,op_JZ_e0d8aa90cf1c04fd(m,0x6644b9));
case 0x6644bb:
// guest 0x6644bb size=3 ops=2 kind=native
op_LEA_d62fc997766a306f(m,0x6644bb,0xfffffffcu);
case 0x6644be:
// guest 0x6644be size=2 ops=1 kind=branch
return branch(0x0,0x6644c2,0x6644c0,op_JMP_7ecfd8300118249e(m,0x6644be));
case 0x6644c0:
// guest 0x6644c0 size=2 ops=9 kind=native
op_XOR_988346022badd88f(m,0x6644c0,0x0u,0xffu,0x1u);
case 0x6644c2:
// guest 0x6644c2 size=2 ops=2 kind=native
op_MOV_a4890e9ae773f0c7(m,0x6644c2);
case 0x6644c4:
// guest 0x6644c4 size=3 ops=3 kind=native
op_MOV_c3c61c2a4f4f3bce(m,0x6644c4,0x4u);
case 0x6644c7:
// guest 0x6644c7 size=4 ops=2 kind=native
op_LEA_d7305c7721e4857f(m,0x6644c7,0x8u);
case 0x6644cb:
// guest 0x6644cb size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x6644cb,0x4u);
case 0x6644cc:
// guest 0x6644cc size=2 ops=4 kind=stop
return stop(0x6644cc,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",0,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6702286,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x6644ce:
// guest 0x6644ce size=5 ops=6 kind=native
op_MOVSS_25ce21cd4b8d86b5(m,0x6644ce,0x4u);
case 0x6644d3:
// guest 0x6644d3 size=4 ops=5 kind=native
op_MOVSS_c0c1cb9ce74ae3f0(m,0x6644d3);
case 0x6644d7:
// guest 0x6644d7 size=8 ops=4 kind=native
op_MOVSS_5c7870780f37cdf8(m,0x6644d7,0x8a8670u);
case 0x6644df:
// guest 0x6644df size=3 ops=1 kind=native
op_LEA_936beec34ecc9769(m,0x6644df);
case 0x6644e2:
// guest 0x6644e2 size=4 ops=1 kind=native
op_MULSS_ce2842236a26282c(m,0x6644e2);
case 0x6644e6:
// guest 0x6644e6 size=4 ops=1 kind=native
op_MULSS_17c80180ac297025(m,0x6644e6);
case 0x6644ea:
// guest 0x6644ea size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x6644ea,0x4u);
case 0x6644eb:
// guest 0x6644eb size=6 ops=3 kind=native
op_MOVSS_292313754379f97f(m,0x6644eb,0x4u);
case 0x6644f1:
// guest 0x6644f1 size=6 ops=3 kind=native
op_MOVSS_a23e2f41873b9020(m,0x6644f1,0x8u);
case 0x6644f7:
// guest 0x6644f7 size=5 ops=3 kind=stop
return stop(0x6644f7,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6702332,4]]],["CALL",null,[["ram",6651536,4]]]]
case 0x6644fc:
// guest 0x6644fc size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x6644fc,0x14u,0x0u,0xffu,0x1u);
case 0x6644ff:
// guest 0x6644ff size=1 ops=3 kind=ret
return ret(m,0x6644ff,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_00664500([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x664500:
// guest 0x664500 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x664500,0x4u);
case 0x664504:
// guest 0x664504 size=3 ops=9 kind=native
op_SUB_63d014e01d912413(m,0x664504,0x8u,0x0u,0xffu,0x1u);
case 0x664507:
// guest 0x664507 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x664507,0x0u,0xffu,0x1u);
case 0x664509:
// guest 0x664509 size=2 ops=1 kind=branch
return branch(0x0,0x664510,0x66450b,op_JZ_e0d8aa90cf1c04fd(m,0x664509));
case 0x66450b:
// guest 0x66450b size=3 ops=2 kind=native
op_LEA_d62fc997766a306f(m,0x66450b,0xfffffffcu);
case 0x66450e:
// guest 0x66450e size=2 ops=1 kind=branch
return branch(0x0,0x664512,0x664510,op_JMP_7ecfd8300118249e(m,0x66450e));
case 0x664510:
// guest 0x664510 size=2 ops=9 kind=native
op_XOR_988346022badd88f(m,0x664510,0x0u,0xffu,0x1u);
case 0x664512:
// guest 0x664512 size=2 ops=2 kind=native
op_MOV_a4890e9ae773f0c7(m,0x664512);
case 0x664514:
// guest 0x664514 size=3 ops=3 kind=native
op_MOV_c3c61c2a4f4f3bce(m,0x664514,0x4u);
case 0x664517:
// guest 0x664517 size=3 ops=1 kind=native
op_LEA_e23c1533d3a9b8d7(m,0x664517);
case 0x66451a:
// guest 0x66451a size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x66451a,0x4u);
case 0x66451b:
// guest 0x66451b size=2 ops=4 kind=stop
return stop(0x66451b,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",0,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6702365,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x66451d:
// guest 0x66451d size=4 ops=5 kind=native
op_MOVSS_38508bb51aaeeb34(m,0x66451d);
case 0x664521:
// guest 0x664521 size=5 ops=6 kind=native
op_MOVSS_25ce21cd4b8d86b5(m,0x664521,0x4u);
case 0x664526:
// guest 0x664526 size=3 ops=4 kind=native
op_MOVAPS_affaf4e5b54aa3fa(m,0x664526);
case 0x664529:
// guest 0x664529 size=4 ops=1 kind=native
op_MULSS_17c80180ac297025(m,0x664529);
case 0x66452d:
// guest 0x66452d size=3 ops=4 kind=native
op_MOVAPS_7f09fe366b56e39c(m,0x66452d);
case 0x664530:
// guest 0x664530 size=4 ops=1 kind=native
op_MULSS_f744669beb128c54(m,0x664530);
case 0x664534:
// guest 0x664534 size=4 ops=1 kind=native
op_ADDSS_9767013bbe5c04f1(m,0x664534);
case 0x664538:
// guest 0x664538 size=7 ops=10 kind=native
op_COMISS_b80c9e0b9eb82df6(m,0x664538,0x8a77a4u);
case 0x66453f:
// guest 0x66453f size=2 ops=2 kind=branch
return branch(0x0,0x66454a,0x664541,op_JBE_b967ebb4b5b89628(m,0x66453f));
case 0x664541:
// guest 0x664541 size=5 ops=1 kind=native
op_MOV_46a8cf8eab3aa2eb(m,0x664541,0x1u);
case 0x664546:
// guest 0x664546 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x664546,0x8u,0x0u,0xffu,0x1u);
case 0x664549:
// guest 0x664549 size=1 ops=3 kind=ret
return ret(m,0x664549,1,0);
case 0x66454a:
// guest 0x66454a size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x66454a,0x0u,0xffu,0x1u);
case 0x66454c:
// guest 0x66454c size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x66454c,0x8u,0x0u,0xffu,0x1u);
case 0x66454f:
// guest 0x66454f size=1 ops=3 kind=ret
return ret(m,0x66454f,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_00664670([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x664670:
// guest 0x664670 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x664670,0x4u);
case 0x664674:
// guest 0x664674 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x664674,0x0u,0xffu,0x1u);
case 0x664676:
// guest 0x664676 size=2 ops=1 kind=branch
return branch(0x0,0x664686,0x664678,op_JZ_e0d8aa90cf1c04fd(m,0x664676));
case 0x664678:
// guest 0x664678 size=3 ops=2 kind=native
op_LEA_d62fc997766a306f(m,0x664678,0xfffffffcu);
case 0x66467b:
// guest 0x66467b size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x66467b,0x8u);
case 0x66467f:
// guest 0x66467f size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x66467f,0x4u);
case 0x664680:
// guest 0x664680 size=5 ops=3 kind=stop
return stop(0x664680,"CALL","call-unresolved-entry"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6702725,4]]],["CALL",null,[["ram",6691536,4]]]]
case 0x664685:
// guest 0x664685 size=1 ops=3 kind=ret
return ret(m,0x664685,1,0);
case 0x664686:
// guest 0x664686 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x664686,0x8u);
case 0x66468a:
// guest 0x66468a size=2 ops=9 kind=native
op_XOR_988346022badd88f(m,0x66468a,0x0u,0xffu,0x1u);
case 0x66468c:
// guest 0x66468c size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x66468c,0x4u);
case 0x66468d:
// guest 0x66468d size=5 ops=3 kind=stop
return stop(0x66468d,"CALL","call-unresolved-entry"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6702738,4]]],["CALL",null,[["ram",6691536,4]]]]
case 0x664692:
// guest 0x664692 size=1 ops=3 kind=ret
return ret(m,0x664692,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_00664a60([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x664a60:
// guest 0x664a60 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x664a60,0x4u);
case 0x664a64:
// guest 0x664a64 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x664a64,0x0u,0xffu,0x1u);
case 0x664a66:
// guest 0x664a66 size=2 ops=1 kind=branch
return branch(0x0,0x664a76,0x664a68,op_JZ_e0d8aa90cf1c04fd(m,0x664a66));
case 0x664a68:
// guest 0x664a68 size=3 ops=2 kind=native
op_LEA_d62fc997766a306f(m,0x664a68,0xfffffffcu);
case 0x664a6b:
// guest 0x664a6b size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x664a6b,0x8u);
case 0x664a6f:
// guest 0x664a6f size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x664a6f,0x4u);
case 0x664a70:
// guest 0x664a70 size=5 ops=3 kind=stop
return stop(0x664a70,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6703733,4]]],["CALL",null,[["ram",6695008,4]]]]
case 0x664a75:
// guest 0x664a75 size=1 ops=3 kind=ret
return ret(m,0x664a75,1,0);
case 0x664a76:
// guest 0x664a76 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x664a76,0x8u);
case 0x664a7a:
// guest 0x664a7a size=2 ops=9 kind=native
op_XOR_988346022badd88f(m,0x664a7a,0x0u,0xffu,0x1u);
case 0x664a7c:
// guest 0x664a7c size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x664a7c,0x4u);
case 0x664a7d:
// guest 0x664a7d size=5 ops=3 kind=stop
return stop(0x664a7d,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6703746,4]]],["CALL",null,[["ram",6695008,4]]]]
case 0x664a82:
// guest 0x664a82 size=1 ops=3 kind=ret
return ret(m,0x664a82,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_00664ac0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x664ac0:
// guest 0x664ac0 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x664ac0,0x4u);
case 0x664ac4:
// guest 0x664ac4 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x664ac4,0x0u,0xffu,0x1u);
case 0x664ac6:
// guest 0x664ac6 size=2 ops=1 kind=branch
return branch(0x0,0x664ad6,0x664ac8,op_JZ_e0d8aa90cf1c04fd(m,0x664ac6));
case 0x664ac8:
// guest 0x664ac8 size=3 ops=2 kind=native
op_LEA_d62fc997766a306f(m,0x664ac8,0xfffffffcu);
case 0x664acb:
// guest 0x664acb size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x664acb,0x8u);
case 0x664acf:
// guest 0x664acf size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x664acf,0x4u);
case 0x664ad0:
// guest 0x664ad0 size=5 ops=3 kind=stop
return stop(0x664ad0,"CALL","call-unresolved-entry"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6703829,4]]],["CALL",null,[["ram",6695328,4]]]]
case 0x664ad5:
// guest 0x664ad5 size=1 ops=3 kind=ret
return ret(m,0x664ad5,1,0);
case 0x664ad6:
// guest 0x664ad6 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x664ad6,0x8u);
case 0x664ada:
// guest 0x664ada size=2 ops=9 kind=native
op_XOR_988346022badd88f(m,0x664ada,0x0u,0xffu,0x1u);
case 0x664adc:
// guest 0x664adc size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x664adc,0x4u);
case 0x664add:
// guest 0x664add size=5 ops=3 kind=stop
return stop(0x664add,"CALL","call-unresolved-entry"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6703842,4]]],["CALL",null,[["ram",6695328,4]]]]
case 0x664ae2:
// guest 0x664ae2 size=1 ops=3 kind=ret
return ret(m,0x664ae2,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_006688b0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x6688b0:
// guest 0x6688b0 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x6688b0,0x4u);
case 0x6688b4:
// guest 0x6688b4 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x6688b4,0x0u,0xffu,0x1u);
case 0x6688b6:
// guest 0x6688b6 size=2 ops=1 kind=branch
return branch(0x0,0x6688c6,0x6688b8,op_JZ_e0d8aa90cf1c04fd(m,0x6688b6));
case 0x6688b8:
// guest 0x6688b8 size=3 ops=2 kind=native
op_LEA_d62fc997766a306f(m,0x6688b8,0xfffffffcu);
case 0x6688bb:
// guest 0x6688bb size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x6688bb,0x8u);
case 0x6688bf:
// guest 0x6688bf size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x6688bf,0x4u);
case 0x6688c0:
// guest 0x6688c0 size=5 ops=3 kind=stop
return stop(0x6688c0,"CALL","call-unresolved-entry"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6719685,4]]],["CALL",null,[["ram",6704192,4]]]]
case 0x6688c5:
// guest 0x6688c5 size=1 ops=3 kind=ret
return ret(m,0x6688c5,1,0);
case 0x6688c6:
// guest 0x6688c6 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x6688c6,0x8u);
case 0x6688ca:
// guest 0x6688ca size=2 ops=9 kind=native
op_XOR_988346022badd88f(m,0x6688ca,0x0u,0xffu,0x1u);
case 0x6688cc:
// guest 0x6688cc size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x6688cc,0x4u);
case 0x6688cd:
// guest 0x6688cd size=5 ops=3 kind=stop
return stop(0x6688cd,"CALL","call-unresolved-entry"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6719698,4]]],["CALL",null,[["ram",6704192,4]]]]
case 0x6688d2:
// guest 0x6688d2 size=1 ops=3 kind=ret
return ret(m,0x6688d2,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_006688e0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x6688e0:
// guest 0x6688e0 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x6688e0,0x4u);
case 0x6688e4:
// guest 0x6688e4 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x6688e4,0x0u,0xffu,0x1u);
case 0x6688e6:
// guest 0x6688e6 size=2 ops=1 kind=branch
return branch(0x0,0x6688f6,0x6688e8,op_JZ_e0d8aa90cf1c04fd(m,0x6688e6));
case 0x6688e8:
// guest 0x6688e8 size=3 ops=2 kind=native
op_LEA_d62fc997766a306f(m,0x6688e8,0xfffffffcu);
case 0x6688eb:
// guest 0x6688eb size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x6688eb,0x8u);
case 0x6688ef:
// guest 0x6688ef size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x6688ef,0x4u);
case 0x6688f0:
// guest 0x6688f0 size=5 ops=3 kind=stop
return stop(0x6688f0,"CALL","call-unresolved-entry"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6719733,4]]],["CALL",null,[["ram",6705344,4]]]]
case 0x6688f5:
// guest 0x6688f5 size=1 ops=3 kind=ret
return ret(m,0x6688f5,1,0);
case 0x6688f6:
// guest 0x6688f6 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x6688f6,0x8u);
case 0x6688fa:
// guest 0x6688fa size=2 ops=9 kind=native
op_XOR_988346022badd88f(m,0x6688fa,0x0u,0xffu,0x1u);
case 0x6688fc:
// guest 0x6688fc size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x6688fc,0x4u);
case 0x6688fd:
// guest 0x6688fd size=5 ops=3 kind=stop
return stop(0x6688fd,"CALL","call-unresolved-entry"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6719746,4]]],["CALL",null,[["ram",6705344,4]]]]
case 0x668902:
// guest 0x668902 size=1 ops=3 kind=ret
return ret(m,0x668902,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_00668910([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x668910:
// guest 0x668910 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x668910,0x4u);
case 0x668914:
// guest 0x668914 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x668914,0x0u,0xffu,0x1u);
case 0x668916:
// guest 0x668916 size=2 ops=1 kind=branch
return branch(0x0,0x668926,0x668918,op_JZ_e0d8aa90cf1c04fd(m,0x668916));
case 0x668918:
// guest 0x668918 size=3 ops=2 kind=native
op_LEA_d62fc997766a306f(m,0x668918,0xfffffffcu);
case 0x66891b:
// guest 0x66891b size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x66891b,0x8u);
case 0x66891f:
// guest 0x66891f size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x66891f,0x4u);
case 0x668920:
// guest 0x668920 size=5 ops=3 kind=stop
return stop(0x668920,"CALL","call-unresolved-entry"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6719781,4]]],["CALL",null,[["ram",6704352,4]]]]
case 0x668925:
// guest 0x668925 size=1 ops=3 kind=ret
return ret(m,0x668925,1,0);
case 0x668926:
// guest 0x668926 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x668926,0x8u);
case 0x66892a:
// guest 0x66892a size=2 ops=9 kind=native
op_XOR_988346022badd88f(m,0x66892a,0x0u,0xffu,0x1u);
case 0x66892c:
// guest 0x66892c size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x66892c,0x4u);
case 0x66892d:
// guest 0x66892d size=5 ops=3 kind=stop
return stop(0x66892d,"CALL","call-unresolved-entry"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6719794,4]]],["CALL",null,[["ram",6704352,4]]]]
case 0x668932:
// guest 0x668932 size=1 ops=3 kind=ret
return ret(m,0x668932,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_00668940([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x668940:
// guest 0x668940 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x668940,0x4u);
case 0x668944:
// guest 0x668944 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x668944,0x0u,0xffu,0x1u);
case 0x668946:
// guest 0x668946 size=2 ops=1 kind=branch
return branch(0x0,0x668956,0x668948,op_JZ_e0d8aa90cf1c04fd(m,0x668946));
case 0x668948:
// guest 0x668948 size=3 ops=2 kind=native
op_LEA_d62fc997766a306f(m,0x668948,0xfffffffcu);
case 0x66894b:
// guest 0x66894b size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x66894b,0x8u);
case 0x66894f:
// guest 0x66894f size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x66894f,0x4u);
case 0x668950:
// guest 0x668950 size=5 ops=3 kind=stop
return stop(0x668950,"CALL","call-unresolved-entry"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6719829,4]]],["CALL",null,[["ram",6705200,4]]]]
case 0x668955:
// guest 0x668955 size=1 ops=3 kind=ret
return ret(m,0x668955,1,0);
case 0x668956:
// guest 0x668956 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x668956,0x8u);
case 0x66895a:
// guest 0x66895a size=2 ops=9 kind=native
op_XOR_988346022badd88f(m,0x66895a,0x0u,0xffu,0x1u);
case 0x66895c:
// guest 0x66895c size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x66895c,0x4u);
case 0x66895d:
// guest 0x66895d size=5 ops=3 kind=stop
return stop(0x66895d,"CALL","call-unresolved-entry"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6719842,4]]],["CALL",null,[["ram",6705200,4]]]]
case 0x668962:
// guest 0x668962 size=1 ops=3 kind=ret
return ret(m,0x668962,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
}
#include "repe_cmpsb.hpp"
#include "string_step.hpp"
#include "service.hpp"
#include "text_calls.hpp"
namespace whole {
bool op_JMP_ebb78690d83c3fec(Client& m,u32 pc);
void op_MOV_761ebe1786ca85de(Client& m,u32 pc,Word p0);
Transfer orphan_0068da70([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x68da70:
// guest 0x68da70 size=4 ops=3 kind=native
op_MOV_761ebe1786ca85de(m,0x68da70,0x4u);
case 0x68da74:
// guest 0x68da74 size=5 ops=1 kind=branch
return branch(0x0,0x68d750,0x68da79,op_JMP_ebb78690d83c3fec(m,0x68da74));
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
void op_ADD_f60ca16884b3e32f(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_CMP_180e3787c0755f04(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4);
void op_CMP_42cfee60f5616d7b(Client& m,u32 pc,Word p0,Word p1,Word p2);
bool op_JGE_484ab18ea135d162(Client& m,u32 pc);
bool op_JLE_bf543d85f3332a59(Client& m,u32 pc);
bool op_JL_b9a283ed618e58f8(Client& m,u32 pc);
bool op_JZ_e0d8aa90cf1c04fd(Client& m,u32 pc);
void op_LEA_b92d0b68c72d66bf(Client& m,u32 pc,Word p0,Word p1);
void op_LEA_be749d49181da72b(Client& m,u32 pc,Word p0);
void op_MOV_0e2726ff10a761a8(Client& m,u32 pc,Word p0);
void op_MOV_26f86c357500c848(Client& m,u32 pc);
void op_MOV_a47e4656c51ba617(Client& m,u32 pc,Word p0);
void op_PUSH_24b1b73aeb72c5ef(Client& m,u32 pc,Word p0);
void op_PUSH_345beaee86fc67fc(Client& m,u32 pc,Word p0);
void op_PUSH_56e440483f5dfd79(Client& m,u32 pc,Word p0);
void op_PUSH_a7e08b55719694fe(Client& m,u32 pc,Word p0);
void op_TEST_3fbfece0354c46d2(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_TEST_8879cb03e5f70394(Client& m,u32 pc,Word p0,Word p1,Word p2);
Transfer orphan_006dffc0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x6dffc0:
// guest 0x6dffc0 size=1 ops=3 kind=native
op_PUSH_24b1b73aeb72c5ef(m,0x6dffc0,0x4u);
case 0x6dffc1:
// guest 0x6dffc1 size=4 ops=3 kind=native
op_MOV_a47e4656c51ba617(m,0x6dffc1,0x8u);
case 0x6dffc5:
// guest 0x6dffc5 size=1 ops=3 kind=native
op_PUSH_56e440483f5dfd79(m,0x6dffc5,0x4u);
case 0x6dffc6:
// guest 0x6dffc6 size=3 ops=3 kind=native
op_MOV_0e2726ff10a761a8(m,0x6dffc6,0x8u);
case 0x6dffc9:
// guest 0x6dffc9 size=1 ops=3 kind=native
op_PUSH_24b1b73aeb72c5ef(m,0x6dffc9,0x4u);
case 0x6dffca:
// guest 0x6dffca size=5 ops=3 kind=stop
return stop(0x6dffca,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",7208911,4]]],["CALL",null,[["ram",7335552,4]]]]
case 0x6dffcf:
// guest 0x6dffcf size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x6dffcf,0x4u,0x0u,0xffu,0x1u);
case 0x6dffd2:
// guest 0x6dffd2 size=7 ops=10 kind=native
op_CMP_180e3787c0755f04(m,0x6dffd2,0xa6c4c4u,0x32u,0x0u,0xffu,0x1u);
case 0x6dffd9:
// guest 0x6dffd9 size=6 ops=2 kind=branch
return branch(0x0,0x6e0089,0x6dffdf,op_JGE_484ab18ea135d162(m,0x6dffd9));
case 0x6dffdf:
// guest 0x6dffdf size=7 ops=9 kind=native
op_ADD_94e7023b1925d6ff(m,0x6dffdf,0xa6c4c4u,0x1u,0x0u,0xffu);
case 0x6dffe6:
// guest 0x6dffe6 size=2 ops=9 kind=native
op_TEST_8879cb03e5f70394(m,0x6dffe6,0x0u,0xffu,0x1u);
case 0x6dffe8:
// guest 0x6dffe8 size=2 ops=3 kind=branch
return branch(0x0,0x6e005a,0x6dffea,op_JLE_bf543d85f3332a59(m,0x6dffe8));
case 0x6dffea:
// guest 0x6dffea size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x6dffea,0x4u);
case 0x6dffeb:
// guest 0x6dffeb size=3 ops=2 kind=native
op_LEA_be749d49181da72b(m,0x6dffeb,0xffffffffu);
case 0x6dffee:
// guest 0x6dffee size=2 ops=9 kind=native
op_TEST_3fbfece0354c46d2(m,0x6dffee,0x0u,0xffu,0x1u);
case 0x6dfff0:
// guest 0x6dfff0 size=2 ops=2 kind=branch
return branch(0x0,0x6e001f,0x6dfff2,op_JL_b9a283ed618e58f8(m,0x6dfff0));
case 0x6dfff2:
// guest 0x6dfff2 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x6dfff2,0x4u);
case 0x6dfff3:
// guest 0x6dfff3 size=4 ops=4 kind=native
op_LEA_b92d0b68c72d66bf(m,0x6dfff3,0xcu,0x4u);
case 0x6dfff7:
// guest 0x6dfff7 size=3 ops=11 kind=native
op_CMP_42cfee60f5616d7b(m,0x6dfff7,0x0u,0xffu,0x1u);
case 0x6dfffa:
// guest 0x6dfffa size=2 ops=1 kind=branch
return branch(0x0,0x6e0014,0x6dfffc,op_JZ_e0d8aa90cf1c04fd(m,0x6dfffa));
case 0x6dfffc:
// guest 0x6dfffc size=2 ops=2 kind=native
op_MOV_26f86c357500c848(m,0x6dfffc);
case 0x6dfffe:
// guest 0x6dfffe size=3 ops=16 kind=native
op_ADD_f60ca16884b3e32f(m,0x6dfffe,0xffffffffu,0x0u,0xffu,0x1u);
return {0x0,0x6e0001};
default: return stop(pc,"dispatch","unaligned instruction");
}
}
}
#include "repe_cmpsb.hpp"
#include "string_step.hpp"
#include "service.hpp"
#include "text_calls.hpp"
namespace whole {
void op_ADD_2b57b3b3706f9539(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_ADD_550b8d89abd783d6(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_ADD_8b05f39a053b78e4(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_ADD_94e7023b1925d6ff(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_ADD_ce42f2b1e0dc533f(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_ADD_d535aaab4058a136(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_CMP_1cb947f9901975c1(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_CMP_6b937e3b57d246fb(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_CMP_6f473d30130db31d(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_CMP_78b88784b1be7364(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_CMP_b89de3ef8c76d8a2(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_CMP_bea26669a9e3832e(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_CMP_c3abce8883c3a824(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_CMP_c59656f5823c2b8c(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4);
void op_CMP_d2347c5c0198c15e(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_CMP_e7d53df79a6e163c(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4,Word p5);
void op_CMP_fb36a5c327ba6d1d(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
bool op_JA_188fd9b28d02ef9b(Client& m,u32 pc);
bool op_JA_a99a7ce0a4a8e40b(Client& m,u32 pc);
bool op_JGE_e0d6a4655f661439(Client& m,u32 pc);
bool op_JG_bfb2e51c820b5700(Client& m,u32 pc);
bool op_JLE_bf543d85f3332a59(Client& m,u32 pc);
bool op_JL_0882baa9e0dbd27f(Client& m,u32 pc);
bool op_JL_b9a283ed618e58f8(Client& m,u32 pc);
bool op_JMP_7ecfd8300118249e(Client& m,u32 pc);
bool op_JNZ_5ccbdc67fb56dacb(Client& m,u32 pc);
bool op_JZ_e0d8aa90cf1c04fd(Client& m,u32 pc);
void op_LEA_a908cf3b2e5c8d79(Client& m,u32 pc,Word p0,Word p1);
void op_LEA_cd5bb98c20b52986(Client& m,u32 pc,Word p0,Word p1);
void op_MOV_0744a5588d1975b9(Client& m,u32 pc,Word p0,Word p1);
void op_MOV_26f86c357500c848(Client& m,u32 pc);
void op_MOV_3adca3e79f96a7a9(Client& m,u32 pc,Word p0);
void op_MOV_3fe2a396a45b4941(Client& m,u32 pc,Word p0);
void op_MOV_40b71dfd3ff84077(Client& m,u32 pc,Word p0,Word p1);
void op_MOV_462e4399a40bab29(Client& m,u32 pc);
void op_MOV_46a8cf8eab3aa2eb(Client& m,u32 pc,Word p0);
void op_MOV_4b8af268fe786715(Client& m,u32 pc,Word p0);
void op_MOV_5877597efa12832e(Client& m,u32 pc,Word p0);
void op_MOV_761ebe1786ca85de(Client& m,u32 pc,Word p0);
void op_MOV_77879e16a28a9fb4(Client& m,u32 pc,Word p0);
void op_MOV_9b7af8ddd3d48f83(Client& m,u32 pc,Word p0);
void op_MOV_a47e4656c51ba617(Client& m,u32 pc,Word p0);
void op_MOV_b6b720d43fb66ec9(Client& m,u32 pc,Word p0);
void op_MOV_b7bd14c75f7c388e(Client& m,u32 pc,Word p0);
void op_MOV_c8bfff764c4df97a(Client& m,u32 pc,Word p0);
void op_MOV_c8dce02a1d1e5f00(Client& m,u32 pc,Word p0);
void op_MOV_d05d73c9edb05ec8(Client& m,u32 pc);
void op_MOV_d1c8161cfba4e4ff(Client& m,u32 pc,Word p0);
void op_MOV_d54a056f93ba8540(Client& m,u32 pc,Word p0);
void op_MOV_de78c7c66f41250d(Client& m,u32 pc,Word p0);
void op_MOV_e82af6a75c2b6220(Client& m,u32 pc,Word p0);
void op_MOV_f417114c8e63454e(Client& m,u32 pc,Word p0);
void op_MOV_fbaed2185efd0ecf(Client& m,u32 pc,Word p0,Word p1);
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
void op_SUB_2561b2954ae85d00(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_SUB_366ec8f40a2ba4f0(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_SUB_8e64ab91176dab20(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_SUB_b9d4d60e62db16a7(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_TEST_3fbfece0354c46d2(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_TEST_c2261b5cf518534a(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_bad1329b5002a278(Client& m,u32 pc,Word p0,Word p1,Word p2);
Transfer orphan_006e0001([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x6e0001:
// guest 0x6e0001 size=2 ops=2 kind=native
op_MOV_26f86c357500c848(m,0x6e0001);
case 0x6e0003:
// guest 0x6e0003 size=3 ops=11 kind=native
op_CMP_c3abce8883c3a824(m,0x6e0003,0x0u,0xffu,0x1u);
case 0x6e0006:
// guest 0x6e0006 size=2 ops=2 kind=branch
return branch(0x0,0x6e0014,0x6e0008,op_JNZ_5ccbdc67fb56dacb(m,0x6e0006));
case 0x6e0008:
// guest 0x6e0008 size=3 ops=3 kind=native
op_MOV_e82af6a75c2b6220(m,0x6e0008,0x4u);
case 0x6e000b:
// guest 0x6e000b size=3 ops=3 kind=native
op_MOV_b6b720d43fb66ec9(m,0x6e000b,0x18u);
case 0x6e000e:
// guest 0x6e000e size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x6e000e,0x4u);
case 0x6e000f:
// guest 0x6e000f size=2 ops=4 kind=stop
return stop(0x6e000f,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",8,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",7208977,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x6e0011:
// guest 0x6e0011 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x6e0011,0x4u,0x0u,0xffu,0x1u);
case 0x6e0014:
// guest 0x6e0014 size=3 ops=9 kind=native
op_SUB_8e64ab91176dab20(m,0x6e0014,0x1u,0x0u,0xffu);
case 0x6e0017:
// guest 0x6e0017 size=3 ops=9 kind=native
op_SUB_b9d4d60e62db16a7(m,0x6e0017,0x4u,0x0u,0xffu,0x1u);
case 0x6e001a:
// guest 0x6e001a size=2 ops=9 kind=native
op_TEST_3fbfece0354c46d2(m,0x6e001a,0x0u,0xffu,0x1u);
case 0x6e001c:
// guest 0x6e001c size=2 ops=2 kind=branch
return branch(0x0,0x6dfff7,0x6e001e,op_JGE_e0d6a4655f661439(m,0x6e001c));
case 0x6e001e:
// guest 0x6e001e size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x6e001e,0x0u,0x4u);
case 0x6e001f:
// guest 0x6e001f size=3 ops=10 kind=native
op_CMP_6b937e3b57d246fb(m,0x6e001f,0x14u,0x0u,0xffu,0x1u);
case 0x6e0022:
// guest 0x6e0022 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x6e0022,0x0u,0x4u);
case 0x6e0023:
// guest 0x6e0023 size=2 ops=2 kind=branch
return branch(0x0,0x6e005a,0x6e0025,op_JGE_e0d6a4655f661439(m,0x6e0023));
case 0x6e0025:
// guest 0x6e0025 size=11 ops=13 kind=native
op_CMP_e7d53df79a6e163c(m,0x6e0025,0x4u,0xa6c520u,0x7d0u,0x0u,0xffu,0x1u);
case 0x6e0030:
// guest 0x6e0030 size=7 ops=3 kind=native
op_LEA_cd5bb98c20b52986(m,0x6e0030,0x4u,0xa6c520u);
case 0x6e0037:
// guest 0x6e0037 size=2 ops=2 kind=branch
return branch(0x0,0x6e005a,0x6e0039,op_JGE_e0d6a4655f661439(m,0x6e0037));
case 0x6e0039:
// guest 0x6e0039 size=7 ops=12 kind=native
op_CMP_c59656f5823c2b8c(m,0x6e0039,0x4u,0xa16588u,0x0u,0xffu,0x1u);
case 0x6e0040:
// guest 0x6e0040 size=2 ops=2 kind=branch
return branch(0x0,0x6e005a,0x6e0042,op_JNZ_5ccbdc67fb56dacb(m,0x6e0040));
case 0x6e0042:
// guest 0x6e0042 size=7 ops=4 kind=native
op_MOV_0744a5588d1975b9(m,0x6e0042,0x4u,0xa6c4d0u);
case 0x6e0049:
// guest 0x6e0049 size=7 ops=3 kind=native
op_LEA_a908cf3b2e5c8d79(m,0x6e0049,0x4u,0xa6c4d0u);
case 0x6e0050:
// guest 0x6e0050 size=3 ops=3 kind=native
op_MOV_9b7af8ddd3d48f83(m,0x6e0050,0xcu);
case 0x6e0053:
// guest 0x6e0053 size=3 ops=16 kind=native
op_ADD_2b57b3b3706f9539(m,0x6e0053,0x1u,0x0u,0xffu);
case 0x6e0056:
// guest 0x6e0056 size=2 ops=2 kind=native
op_MOV_462e4399a40bab29(m,0x6e0056);
case 0x6e0058:
// guest 0x6e0058 size=2 ops=1 kind=branch
return branch(0x0,0x6e0069,0x6e005a,op_JMP_7ecfd8300118249e(m,0x6e0058));
case 0x6e005a:
// guest 0x6e005a size=3 ops=3 kind=native
op_MOV_5877597efa12832e(m,0x6e005a,0x4u);
case 0x6e005d:
// guest 0x6e005d size=6 ops=3 kind=native
op_MOV_c8bfff764c4df97a(m,0x6e005d,0xa0u);
case 0x6e0063:
// guest 0x6e0063 size=1 ops=3 kind=native
op_PUSH_24b1b73aeb72c5ef(m,0x6e0063,0x4u);
case 0x6e0064:
// guest 0x6e0064 size=2 ops=4 kind=stop
return stop(0x6e0064,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",4,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",7209062,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x6e0066:
// guest 0x6e0066 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x6e0066,0x4u,0x0u,0xffu,0x1u);
case 0x6e0069:
// guest 0x6e0069 size=7 ops=9 kind=native
op_SUB_366ec8f40a2ba4f0(m,0x6e0069,0xa6c4c4u,0x1u,0x0u,0xffu);
case 0x6e0070:
// guest 0x6e0070 size=7 ops=10 kind=native
op_CMP_d2347c5c0198c15e(m,0x6e0070,0xa6c4c8u,0x0u,0xffu,0x1u);
case 0x6e0077:
// guest 0x6e0077 size=2 ops=1 kind=branch
return branch(0x0,0x6e0092,0x6e0079,op_JZ_e0d8aa90cf1c04fd(m,0x6e0077));
case 0x6e0079:
// guest 0x6e0079 size=7 ops=10 kind=native
op_CMP_d2347c5c0198c15e(m,0x6e0079,0xa6c4c4u,0x0u,0xffu,0x1u);
case 0x6e0080:
// guest 0x6e0080 size=2 ops=4 kind=branch
return branch(0x0,0x6e0092,0x6e0082,op_JG_bfb2e51c820b5700(m,0x6e0080));
case 0x6e0082:
// guest 0x6e0082 size=1 ops=4 kind=native
op_POP_c9591e7b2ab3b66e(m,0x6e0082,0x0u,0x4u);
case 0x6e0083:
// guest 0x6e0083 size=1 ops=4 kind=native
op_POP_8e4e1da3782a558c(m,0x6e0083,0x0u,0x4u);
case 0x6e0084:
// guest 0x6e0084 size=5 ops=1 kind=stop
return stop(0x6e0084,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",7204448,4]]]]
case 0x6e0089:
// guest 0x6e0089 size=1 ops=3 kind=native
op_PUSH_24b1b73aeb72c5ef(m,0x6e0089,0x4u);
case 0x6e008a:
// guest 0x6e008a size=5 ops=3 kind=stop
return stop(0x6e008a,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",7209103,4]]],["CALL",null,[["ram",7204416,4]]]]
case 0x6e008f:
// guest 0x6e008f size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x6e008f,0x4u,0x0u,0xffu,0x1u);
case 0x6e0092:
// guest 0x6e0092 size=1 ops=4 kind=native
op_POP_c9591e7b2ab3b66e(m,0x6e0092,0x0u,0x4u);
case 0x6e0093:
// guest 0x6e0093 size=1 ops=4 kind=native
op_POP_8e4e1da3782a558c(m,0x6e0093,0x0u,0x4u);
case 0x6e0094:
// guest 0x6e0094 size=1 ops=3 kind=ret
return ret(m,0x6e0094,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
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
void op_ADD_ae2e08a2becb0d32(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_ADD_ba299af2d3ccf763(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_CMP_1862b5c6bcf903c7(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_CMP_2399816b3ee10838(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_CMP_32638ff709c45588(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_CMP_51bf143df2b8c756(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_CMP_78b88784b1be7364(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_CMP_d16b7c97e69fa910(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_IMUL_d4dec7d8e58194cd(Client& m,u32 pc,Word p0,Word p1,Word p2);
bool op_JLE_07be9b48cb492530(Client& m,u32 pc);
bool op_JLE_bf543d85f3332a59(Client& m,u32 pc);
bool op_JL_b9a283ed618e58f8(Client& m,u32 pc);
bool op_JMP_7ecfd8300118249e(Client& m,u32 pc);
bool op_JMP_ebb78690d83c3fec(Client& m,u32 pc);
bool op_JNS_307f004836029046(Client& m,u32 pc);
bool op_JNZ_5ccbdc67fb56dacb(Client& m,u32 pc);
bool op_JZ_e0d8aa90cf1c04fd(Client& m,u32 pc);
void op_LEA_6efc26dbca92845f(Client& m,u32 pc,Word p0);
void op_LEA_84dc4af110e4a2df(Client& m,u32 pc,Word p0);
void op_LEA_d7305c7721e4857f(Client& m,u32 pc,Word p0);
void op_MOVZX_25228c27ffd9cbbe(Client& m,u32 pc);
void op_MOVZX_6184a6bee72224d6(Client& m,u32 pc);
void op_MOV_1129ad355d734f04(Client& m,u32 pc,Word p0);
void op_MOV_17dabf7025650c63(Client& m,u32 pc,Word p0);
void op_MOV_3879615ed9321cf4(Client& m,u32 pc,Word p0);
void op_MOV_3fe2a396a45b4941(Client& m,u32 pc,Word p0);
void op_MOV_46a8cf8eab3aa2eb(Client& m,u32 pc,Word p0);
void op_MOV_4b4fc91b977cffc9(Client& m,u32 pc,Word p0);
void op_MOV_59a3d36df9602ea2(Client& m,u32 pc,Word p0);
void op_MOV_5e9c2419af3dc48d(Client& m,u32 pc);
void op_MOV_761ebe1786ca85de(Client& m,u32 pc,Word p0);
void op_MOV_84b1df755ba52786(Client& m,u32 pc,Word p0);
void op_MOV_9fae5d78a615b5cf(Client& m,u32 pc,Word p0);
void op_MOV_b27ae44d34945238(Client& m,u32 pc);
void op_MOV_c2a7f527a5a3cda2(Client& m,u32 pc,Word p0);
void op_MOV_c8dce02a1d1e5f00(Client& m,u32 pc,Word p0);
void op_MOV_e1111ba40a2b5f46(Client& m,u32 pc,Word p0);
void op_MOV_e1cb3f41e32d91f2(Client& m,u32 pc);
void op_MOV_e82af6a75c2b6220(Client& m,u32 pc,Word p0);
void op_MOV_f23f56247146a8fe(Client& m,u32 pc,Word p0);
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
void op_SHL_ee3c921f159e43e2(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4);
void op_SUB_680f1d2225234b6a(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_SUB_af6dd898b447257c(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_TEST_80a15fc152d2072c(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_TEST_c2261b5cf518534a(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_TEST_ef617b2dd1532db8(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_4eadb76caf417290(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_d2feb44652aacb65(Client& m,u32 pc,Word p0,Word p1,Word p2);
Transfer orphan_007517f0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x7517f0:
// guest 0x7517f0 size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x7517f0,0x4u);
case 0x7517f1:
// guest 0x7517f1 size=4 ops=3 kind=native
op_MOV_c8dce02a1d1e5f00(m,0x7517f1,0x8u);
case 0x7517f5:
// guest 0x7517f5 size=3 ops=3 kind=native
op_MOV_3fe2a396a45b4941(m,0x7517f5,0x1cu);
case 0x7517f8:
// guest 0x7517f8 size=3 ops=10 kind=native
op_CMP_78b88784b1be7364(m,0x7517f8,0xffffffffu,0x0u,0xffu,0x1u);
case 0x7517fb:
// guest 0x7517fb size=2 ops=2 kind=branch
return branch(0x0,0x751864,0x7517fd,op_JNZ_5ccbdc67fb56dacb(m,0x7517fb));
case 0x7517fd:
// guest 0x7517fd size=4 ops=12 kind=native
op_CMP_d16b7c97e69fa910(m,0x7517fd,0x18u,0x0u,0xffu,0x1u);
case 0x751801:
// guest 0x751801 size=2 ops=2 kind=branch
return branch(0x0,0x75181b,0x751803,op_JNZ_5ccbdc67fb56dacb(m,0x751801));
case 0x751803:
// guest 0x751803 size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x751803,0xa16b7cu);
case 0x751808:
// guest 0x751808 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x751808,0x8df740u,0x4u);
case 0x75180d:
// guest 0x75180d size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x75180d,0x4u);
case 0x75180e:
// guest 0x75180e size=5 ops=3 kind=stop
return stop(0x75180e,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",7673875,4]]],["CALL",null,[["ram",7212928,4]]]]
case 0x751813:
// guest 0x751813 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x751813,0x8u,0x0u,0xffu,0x1u);
case 0x751816:
// guest 0x751816 size=3 ops=9 kind=native
op_OR_0c465007dbb81ff0(m,0x751816,0x0u,0xffffffffu,0xffu,0x1u);
case 0x751819:
// guest 0x751819 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x751819,0x0u,0x4u);
case 0x75181a:
// guest 0x75181a size=1 ops=3 kind=ret
return ret(m,0x75181a,1,0);
case 0x75181b:
// guest 0x75181b size=3 ops=3 kind=native
op_MOV_3fe2a396a45b4941(m,0x75181b,0x8u);
case 0x75181e:
// guest 0x75181e size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x75181e,0x0u,0xffu,0x1u);
case 0x751820:
// guest 0x751820 size=1 ops=3 kind=native
op_PUSH_24b1b73aeb72c5ef(m,0x751820,0x4u);
case 0x751821:
// guest 0x751821 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x751821,0x4u);
case 0x751822:
// guest 0x751822 size=2 ops=2 kind=branch
return branch(0x0,0x751866,0x751824,op_JNZ_5ccbdc67fb56dacb(m,0x751822));
case 0x751824:
// guest 0x751824 size=3 ops=3 kind=native
op_MOV_9fae5d78a615b5cf(m,0x751824,0xcu);
case 0x751827:
// guest 0x751827 size=3 ops=3 kind=native
op_MOV_59a3d36df9602ea2(m,0x751827,0x10u);
case 0x75182a:
// guest 0x75182a size=4 ops=3 kind=native
op_MOV_84b1df755ba52786(m,0x75182a,0x10u);
case 0x75182e:
// guest 0x75182e size=3 ops=2 kind=native
op_MOVZX_6184a6bee72224d6(m,0x75182e);
case 0x751831:
// guest 0x751831 size=3 ops=2 kind=native
op_LEA_84dc4af110e4a2df(m,0x751831,0xffffffffu);
case 0x751834:
// guest 0x751834 size=3 ops=41 kind=native
op_SHL_ee3c921f159e43e2(m,0x751834,0x7u,0x1fu,0x0u,0x1u,0xffu);
case 0x751837:
// guest 0x751837 size=2 ops=9 kind=native
op_TEST_ef617b2dd1532db8(m,0x751837,0x0u,0xffu,0x1u);
case 0x751839:
// guest 0x751839 size=2 ops=2 kind=branch
return branch(0x0,0x751853,0x75183b,op_JL_b9a283ed618e58f8(m,0x751839));
case 0x75183b:
// guest 0x75183b size=2 ops=1 kind=branch
return branch(0x0,0x751840,0x75183d,op_JMP_7ecfd8300118249e(m,0x75183b));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_00751840([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x751840:
// guest 0x751840 size=3 ops=2 kind=native
op_MOVZX_25228c27ffd9cbbe(m,0x751840);
case 0x751843:
// guest 0x751843 size=6 ops=8 kind=native
op_IMUL_d4dec7d8e58194cd(m,0x751843,0xf4243u,0x0u,0x4u);
case 0x751849:
// guest 0x751849 size=2 ops=9 kind=native
op_XOR_d2feb44652aacb65(m,0x751849,0x0u,0xffu,0x1u);
case 0x75184b:
// guest 0x75184b size=3 ops=9 kind=native
op_ADD_ae2e08a2becb0d32(m,0x75184b,0x1u,0x0u,0xffu);
case 0x75184e:
// guest 0x75184e size=3 ops=9 kind=native
op_SUB_680f1d2225234b6a(m,0x75184e,0x1u,0x0u,0xffu);
case 0x751851:
// guest 0x751851 size=2 ops=2 kind=branch
return branch(0x0,0x751840,0x751853,op_JNS_307f004836029046(m,0x751851));
case 0x751853:
// guest 0x751853 size=2 ops=9 kind=native
op_XOR_4eadb76caf417290(m,0x751853,0x0u,0xffu,0x1u);
case 0x751855:
// guest 0x751855 size=3 ops=10 kind=native
op_CMP_78b88784b1be7364(m,0x751855,0xffffffffu,0x0u,0xffu,0x1u);
case 0x751858:
// guest 0x751858 size=2 ops=2 kind=branch
return branch(0x0,0x75185f,0x75185a,op_JNZ_5ccbdc67fb56dacb(m,0x751858));
case 0x75185a:
// guest 0x75185a size=5 ops=1 kind=native
op_MOV_46a8cf8eab3aa2eb(m,0x75185a,0xfffffffeu);
case 0x75185f:
// guest 0x75185f size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x75185f,0x0u,0x4u);
case 0x751860:
// guest 0x751860 size=3 ops=3 kind=native
op_MOV_1129ad355d734f04(m,0x751860,0x1cu);
case 0x751863:
// guest 0x751863 size=1 ops=4 kind=native
op_POP_8e4e1da3782a558c(m,0x751863,0x0u,0x4u);
case 0x751864:
// guest 0x751864 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x751864,0x0u,0x4u);
case 0x751865:
// guest 0x751865 size=1 ops=3 kind=ret
return ret(m,0x751865,1,0);
case 0x751866:
// guest 0x751866 size=3 ops=3 kind=native
op_MOV_e82af6a75c2b6220(m,0x751866,0x4u);
case 0x751869:
// guest 0x751869 size=3 ops=3 kind=native
op_MOV_17dabf7025650c63(m,0x751869,0x50u);
case 0x75186c:
// guest 0x75186c size=3 ops=3 kind=native
op_MOV_f23f56247146a8fe(m,0x75186c,0x8u);
case 0x75186f:
// guest 0x75186f size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x75186f,0x0u,0x4u);
case 0x751871:
// guest 0x751871 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x751871,0x4u);
case 0x751872:
// guest 0x751872 size=2 ops=4 kind=stop
return stop(0x751872,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",8,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",7673972,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x751874:
// guest 0x751874 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x751874,0x8u,0x0u,0xffu,0x1u);
case 0x751877:
// guest 0x751877 size=3 ops=10 kind=native
op_CMP_1862b5c6bcf903c7(m,0x751877,0x1u,0x0u,0xffu);
case 0x75187a:
// guest 0x75187a size=2 ops=1 kind=branch
return branch(0x0,0x751896,0x75187c,op_JZ_e0d8aa90cf1c04fd(m,0x75187a));
case 0x75187c:
// guest 0x75187c size=5 ops=1 kind=native
op_MOV_c2a7f527a5a3cda2(m,0x75187c,0xa16b7cu);
case 0x751881:
// guest 0x751881 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x751881,0x8df63cu,0x4u);
case 0x751886:
// guest 0x751886 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x751886,0x4u);
case 0x751887:
// guest 0x751887 size=5 ops=3 kind=stop
return stop(0x751887,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",7673996,4]]],["CALL",null,[["ram",7212928,4]]]]
case 0x75188c:
// guest 0x75188c size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x75188c,0x8u,0x0u,0xffu,0x1u);
case 0x75188f:
// guest 0x75188f size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x75188f,0x0u,0x4u);
case 0x751890:
// guest 0x751890 size=1 ops=4 kind=native
op_POP_8e4e1da3782a558c(m,0x751890,0x0u,0x4u);
case 0x751891:
// guest 0x751891 size=3 ops=9 kind=native
op_OR_0c465007dbb81ff0(m,0x751891,0x0u,0xffffffffu,0xffu,0x1u);
case 0x751894:
// guest 0x751894 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x751894,0x0u,0x4u);
case 0x751895:
// guest 0x751895 size=1 ops=3 kind=ret
return ret(m,0x751895,1,0);
case 0x751896:
// guest 0x751896 size=4 ops=12 kind=native
op_CMP_d16b7c97e69fa910(m,0x751896,0x18u,0x0u,0xffu,0x1u);
case 0x75189a:
// guest 0x75189a size=2 ops=1 kind=branch
return branch(0x0,0x7518a0,0x75189c,op_JZ_e0d8aa90cf1c04fd(m,0x75189a));
case 0x75189c:
// guest 0x75189c size=2 ops=2 kind=native
op_MOV_b27ae44d34945238(m,0x75189c);
case 0x75189e:
// guest 0x75189e size=2 ops=1 kind=branch
return branch(0x0,0x7518a3,0x7518a0,op_JMP_7ecfd8300118249e(m,0x75189e));
case 0x7518a0:
// guest 0x7518a0 size=3 ops=3 kind=native
op_MOV_3879615ed9321cf4(m,0x7518a0,0x4u);
case 0x7518a3:
// guest 0x7518a3 size=2 ops=9 kind=native
op_TEST_80a15fc152d2072c(m,0x7518a3,0x0u,0xffu,0x1u);
case 0x7518a5:
// guest 0x7518a5 size=2 ops=2 kind=branch
return branch(0x0,0x7518c7,0x7518a7,op_JNZ_5ccbdc67fb56dacb(m,0x7518a5));
case 0x7518a7:
// guest 0x7518a7 size=6 ops=1 kind=native
op_MOV_4b4fc91b977cffc9(m,0x7518a7,0xa16b7cu);
case 0x7518ad:
// guest 0x7518ad size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x7518ad,0x8df610u,0x4u);
case 0x7518b2:
// guest 0x7518b2 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x7518b2,0x8df5f0u,0x4u);
case 0x7518b7:
// guest 0x7518b7 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x7518b7,0x4u);
case 0x7518b8:
// guest 0x7518b8 size=5 ops=3 kind=stop
return stop(0x7518b8,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",7674045,4]]],["CALL",null,[["ram",7214544,4]]]]
case 0x7518bd:
// guest 0x7518bd size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x7518bd,0xcu,0x0u,0xffu,0x1u);
case 0x7518c0:
// guest 0x7518c0 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x7518c0,0x0u,0x4u);
case 0x7518c1:
// guest 0x7518c1 size=1 ops=4 kind=native
op_POP_8e4e1da3782a558c(m,0x7518c1,0x0u,0x4u);
case 0x7518c2:
// guest 0x7518c2 size=3 ops=9 kind=native
op_OR_0c465007dbb81ff0(m,0x7518c2,0x0u,0xffffffffu,0xffu,0x1u);
case 0x7518c5:
// guest 0x7518c5 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x7518c5,0x0u,0x4u);
case 0x7518c6:
// guest 0x7518c6 size=1 ops=3 kind=ret
return ret(m,0x7518c6,1,0);
case 0x7518c7:
// guest 0x7518c7 size=3 ops=3 kind=native
op_MOV_3fe2a396a45b4941(m,0x7518c7,0x8u);
case 0x7518ca:
// guest 0x7518ca size=4 ops=2 kind=native
op_LEA_d7305c7721e4857f(m,0x7518ca,0x10u);
case 0x7518ce:
// guest 0x7518ce size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x7518ce,0x4u);
case 0x7518cf:
// guest 0x7518cf size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x7518cf,0x0u,0x4u);
case 0x7518d1:
// guest 0x7518d1 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x7518d1,0x4u);
case 0x7518d2:
// guest 0x7518d2 size=2 ops=4 kind=stop
return stop(0x7518d2,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",24,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",7674068,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x7518d4:
// guest 0x7518d4 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x7518d4,0xcu,0x0u,0xffu,0x1u);
case 0x7518d7:
// guest 0x7518d7 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x7518d7,0x0u,0xffu,0x1u);
case 0x7518d9:
// guest 0x7518d9 size=2 ops=2 kind=branch
return branch(0x0,0x75188f,0x7518db,op_JL_b9a283ed618e58f8(m,0x7518d9));
case 0x7518db:
// guest 0x7518db size=3 ops=3 kind=native
op_MOV_e1111ba40a2b5f46(m,0x7518db,0x14u);
case 0x7518de:
// guest 0x7518de size=2 ops=10 kind=native
op_CMP_2399816b3ee10838(m,0x7518de,0x0u,0xffu,0x1u);
case 0x7518e0:
// guest 0x7518e0 size=2 ops=3 kind=branch
return branch(0x0,0x7518e4,0x7518e2,op_JLE_bf543d85f3332a59(m,0x7518e0));
case 0x7518e2:
// guest 0x7518e2 size=2 ops=1 kind=native
op_MOV_5e9c2419af3dc48d(m,0x7518e2);
case 0x7518e4:
// guest 0x7518e4 size=4 ops=3 kind=native
op_MOV_761ebe1786ca85de(m,0x7518e4,0x10u);
case 0x7518e8:
// guest 0x7518e8 size=3 ops=3 kind=native
op_MOV_59a3d36df9602ea2(m,0x7518e8,0x10u);
case 0x7518eb:
// guest 0x7518eb size=2 ops=9 kind=native
op_ADD_ba299af2d3ccf763(m,0x7518eb,0x0u,0xffu,0x1u);
case 0x7518ed:
// guest 0x7518ed size=3 ops=10 kind=native
op_CMP_51bf143df2b8c756(m,0x7518ed,0xffffffffu,0x0u,0xffu,0x1u);
case 0x7518f0:
// guest 0x7518f0 size=4 ops=3 kind=native
op_MOV_84b1df755ba52786(m,0x7518f0,0x10u);
case 0x7518f4:
// guest 0x7518f4 size=2 ops=2 kind=branch
return branch(0x0,0x7518f8,0x7518f6,op_JNZ_5ccbdc67fb56dacb(m,0x7518f4));
case 0x7518f6:
// guest 0x7518f6 size=2 ops=1 kind=native
op_MOV_e1cb3f41e32d91f2(m,0x7518f6);
case 0x7518f8:
// guest 0x7518f8 size=3 ops=3 kind=native
op_LEA_6efc26dbca92845f(m,0x7518f8,0x1u);
case 0x7518fb:
// guest 0x7518fb size=2 ops=10 kind=native
op_CMP_32638ff709c45588(m,0x7518fb,0x0u,0xffu,0x1u);
case 0x7518fd:
// guest 0x7518fd size=6 ops=3 kind=branch
return branch(0x0,0x75182e,0x751903,op_JLE_07be9b48cb492530(m,0x7518fd));
case 0x751903:
// guest 0x751903 size=2 ops=9 kind=native
op_SUB_af6dd898b447257c(m,0x751903,0x0u,0xffu,0x1u);
case 0x751905:
// guest 0x751905 size=2 ops=1 kind=native
op_MOV_e1cb3f41e32d91f2(m,0x751905);
case 0x751907:
// guest 0x751907 size=5 ops=1 kind=branch
return branch(0x0,0x75182e,0x75190c,op_JMP_ebb78690d83c3fec(m,0x751907));
default: return stop(pc,"dispatch","unaligned instruction");
}
}
}
#include "repe_cmpsb.hpp"
#include "string_step.hpp"
#include "service.hpp"
#include "text_calls.hpp"
namespace whole {
void op_ADD_0008634633d6da82(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_ADD_550b8d89abd783d6(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_ADD_689628cc9c92e2fb(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_ADD_94e7023b1925d6ff(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_ADD_c2d7cc991ed1a436(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_ADD_dd995dc59bd2daeb(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_FLD_851fb6d8c9d54586(Client& m,u32 pc,Word p0);
void op_FSTP_226493a4fbf806de(Client& m,u32 pc,Word p0);
bool op_JA_a99a7ce0a4a8e40b(Client& m,u32 pc);
bool op_JMP_7ecfd8300118249e(Client& m,u32 pc);
bool op_JNZ_5ccbdc67fb56dacb(Client& m,u32 pc);
bool op_JZ_e0d8aa90cf1c04fd(Client& m,u32 pc);
void op_LEA_04ca254307ee72a1(Client& m,u32 pc,Word p0);
void op_LEA_38244633287bb972(Client& m,u32 pc,Word p0);
void op_LEA_42676b44cda9e5d8(Client& m,u32 pc,Word p0);
void op_LEA_527d6763605e57c2(Client& m,u32 pc,Word p0);
void op_LEA_e10cfacf0e642459(Client& m,u32 pc,Word p0);
void op_MOVSS_a23e2f41873b9020(Client& m,u32 pc,Word p0);
void op_MOV_46a8cf8eab3aa2eb(Client& m,u32 pc,Word p0);
void op_MOV_48204b22241ef6ba(Client& m,u32 pc,Word p0);
void op_MOV_718efa4a1b08d311(Client& m,u32 pc);
void op_MOV_7931f75821570157(Client& m,u32 pc);
void op_MOV_7cdfb082223aff47(Client& m,u32 pc);
void op_MOV_98169d46a3910d5f(Client& m,u32 pc,Word p0);
void op_MOV_b7bd14c75f7c388e(Client& m,u32 pc,Word p0);
void op_MOV_b87d0a0348ea1f83(Client& m,u32 pc,Word p0);
void op_MOV_c83e06032c58640f(Client& m,u32 pc,Word p0,Word p1);
void op_MOV_c8dce02a1d1e5f00(Client& m,u32 pc,Word p0);
void op_MOV_d160081d10ce0f5c(Client& m,u32 pc);
void op_MOV_d8ba007e8196e72d(Client& m,u32 pc);
void op_MOV_f2bc3a3e3916e669(Client& m,u32 pc,Word p0);
void op_MOV_f417114c8e63454e(Client& m,u32 pc,Word p0);
void op_MOV_fc4adcc45953c92a(Client& m,u32 pc);
void op_POP_506ef794d915a21b(Client& m,u32 pc,Word p0,Word p1);
void op_POP_9a4623f05a395531(Client& m,u32 pc,Word p0,Word p1);
void op_PUSH_28a7df0b9706372b(Client& m,u32 pc,Word p0,Word p1);
void op_PUSH_345beaee86fc67fc(Client& m,u32 pc,Word p0);
void op_PUSH_577c44190275928e(Client& m,u32 pc,Word p0);
void op_PUSH_8c8b9ac7ec8fb54c(Client& m,u32 pc,Word p0);
void op_PUSH_90fe3d9afa1051a6(Client& m,u32 pc,Word p0);
void op_PUSH_a7e08b55719694fe(Client& m,u32 pc,Word p0);
void op_PUSH_d0c2eb326264bb66(Client& m,u32 pc,Word p0,Word p1);
void op_SUB_63d014e01d912413(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_TEST_c2261b5cf518534a(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XORPS_8b948ec4388f172c(Client& m,u32 pc);
void op_XOR_0614199b9892816d(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_bad1329b5002a278(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_d9ea3496ba8ea4db(Client& m,u32 pc,Word p0,Word p1,Word p2);
Transfer orphan_0081a280([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x81a280:
// guest 0x81a280 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x81a280,0x4u);
case 0x81a284:
// guest 0x81a284 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x81a284,0x0u,0xffu,0x1u);
case 0x81a286:
// guest 0x81a286 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x81a286,0x4u);
case 0x81a287:
// guest 0x81a287 size=2 ops=1 kind=branch
return branch(0x0,0x81a28e,0x81a289,op_JZ_e0d8aa90cf1c04fd(m,0x81a287));
case 0x81a289:
// guest 0x81a289 size=3 ops=2 kind=native
op_LEA_38244633287bb972(m,0x81a289,0xfffffffcu);
case 0x81a28c:
// guest 0x81a28c size=2 ops=1 kind=branch
return branch(0x0,0x81a290,0x81a28e,op_JMP_7ecfd8300118249e(m,0x81a28c));
case 0x81a28e:
// guest 0x81a28e size=2 ops=9 kind=native
op_XOR_bad1329b5002a278(m,0x81a28e,0x0u,0xffu,0x1u);
case 0x81a290:
// guest 0x81a290 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x81a290,0xcu);
case 0x81a294:
// guest 0x81a294 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x81a294,0x4u);
case 0x81a295:
// guest 0x81a295 size=5 ops=3 kind=stop
return stop(0x81a295,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",8495770,4]]],["CALL",null,[["ram",7208480,4]]]]
case 0x81a29a:
// guest 0x81a29a size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x81a29a,0x4u,0x0u,0xffu,0x1u);
case 0x81a29d:
// guest 0x81a29d size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x81a29d,0x0u,0xffu,0x1u);
case 0x81a29f:
// guest 0x81a29f size=2 ops=3 kind=branch
return branch(0x0,0x81a2b6,0x81a2a1,op_JA_a99a7ce0a4a8e40b(m,0x81a29f));
case 0x81a2a1:
// guest 0x81a2a1 size=5 ops=1 kind=native
op_MOV_46a8cf8eab3aa2eb(m,0x81a2a1,0x1u);
case 0x81a2a6:
// guest 0x81a2a6 size=3 ops=3 kind=native
op_MOV_98169d46a3910d5f(m,0x81a2a6,0x61u);
case 0x81a2a9:
// guest 0x81a2a9 size=6 ops=9 kind=native
op_ADD_0008634633d6da82(m,0x81a2a9,0xa163b8u,0x0u,0xffu,0x1u);
case 0x81a2af:
// guest 0x81a2af size=5 ops=1 kind=native
op_MOV_46a8cf8eab3aa2eb(m,0x81a2af,0xa163b8u);
case 0x81a2b4:
// guest 0x81a2b4 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x81a2b4,0x0u,0x4u);
case 0x81a2b5:
// guest 0x81a2b5 size=1 ops=3 kind=ret
return ret(m,0x81a2b5,1,0);
case 0x81a2b6:
// guest 0x81a2b6 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x81a2b6,0x0u,0x4u);
case 0x81a2b7:
// guest 0x81a2b7 size=8 ops=3 kind=native
op_MOV_c83e06032c58640f(m,0x81a2b7,0xcu,0x0u);
case 0x81a2bf:
// guest 0x81a2bf size=8 ops=3 kind=native
op_MOV_c83e06032c58640f(m,0x81a2bf,0x8u,0x0u);
case 0x81a2c7:
// guest 0x81a2c7 size=8 ops=3 kind=native
op_MOV_c83e06032c58640f(m,0x81a2c7,0x4u,0x9926c4u);
case 0x81a2cf:
// guest 0x81a2cf size=5 ops=1 kind=stop
return stop(0x81a2cf,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",6647136,4]]]]
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_0081f210([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x81f210:
// guest 0x81f210 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x81f210,0x4u);
case 0x81f214:
// guest 0x81f214 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x81f214,0x0u,0xffu,0x1u);
case 0x81f216:
// guest 0x81f216 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x81f216,0x4u);
case 0x81f217:
// guest 0x81f217 size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x81f217,0x4u);
case 0x81f218:
// guest 0x81f218 size=2 ops=1 kind=branch
return branch(0x0,0x81f21f,0x81f21a,op_JZ_e0d8aa90cf1c04fd(m,0x81f218));
case 0x81f21a:
// guest 0x81f21a size=3 ops=2 kind=native
op_LEA_38244633287bb972(m,0x81f21a,0xfffffffcu);
case 0x81f21d:
// guest 0x81f21d size=2 ops=1 kind=branch
return branch(0x0,0x81f221,0x81f21f,op_JMP_7ecfd8300118249e(m,0x81f21d));
case 0x81f21f:
// guest 0x81f21f size=2 ops=9 kind=native
op_XOR_bad1329b5002a278(m,0x81f21f,0x0u,0xffu,0x1u);
case 0x81f221:
// guest 0x81f221 size=4 ops=3 kind=native
op_MOV_c8dce02a1d1e5f00(m,0x81f221,0x10u);
case 0x81f225:
// guest 0x81f225 size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x81f225,0x4u);
case 0x81f226:
// guest 0x81f226 size=5 ops=3 kind=stop
return stop(0x81f226,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",8516139,4]]],["CALL",null,[["ram",7208480,4]]]]
case 0x81f22b:
// guest 0x81f22b size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x81f22b,0x4u,0x0u,0xffu,0x1u);
case 0x81f22e:
// guest 0x81f22e size=3 ops=9 kind=native
op_ADD_dd995dc59bd2daeb(m,0x81f22e,0xffffffffu,0x0u,0xffu,0x1u);
case 0x81f231:
// guest 0x81f231 size=2 ops=2 kind=branch
return branch(0x0,0x81f283,0x81f233,op_JNZ_5ccbdc67fb56dacb(m,0x81f231));
case 0x81f233:
// guest 0x81f233 size=3 ops=4 kind=native
op_XORPS_8b948ec4388f172c(m,0x81f233);
case 0x81f236:
// guest 0x81f236 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x81f236,0x8a8744u,0x4u);
case 0x81f23b:
// guest 0x81f23b size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x81f23b,0x10u);
case 0x81f23f:
// guest 0x81f23f size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x81f23f,0x4u);
case 0x81f240:
// guest 0x81f240 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x81f240,0x0u,0x4u);
case 0x81f242:
// guest 0x81f242 size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x81f242,0x4u);
case 0x81f243:
// guest 0x81f243 size=6 ops=3 kind=native
op_MOVSS_a23e2f41873b9020(m,0x81f243,0x1cu);
case 0x81f249:
// guest 0x81f249 size=5 ops=3 kind=stop
return stop(0x81f249,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",8516174,4]]],["CALL",null,[["ram",7208544,4]]]]
case 0x81f24e:
// guest 0x81f24e size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x81f24e,0x8u,0x0u,0xffu,0x1u);
case 0x81f251:
// guest 0x81f251 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x81f251,0x4u);
case 0x81f252:
// guest 0x81f252 size=5 ops=3 kind=stop
return stop(0x81f252,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",8516183,4]]],["CALL",null,[["ram",6649808,4]]]]
case 0x81f257:
// guest 0x81f257 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x81f257,0xcu,0x0u,0xffu,0x1u);
case 0x81f25a:
// guest 0x81f25a size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x81f25a,0x0u,0xffu,0x1u);
case 0x81f25c:
// guest 0x81f25c size=2 ops=1 kind=branch
return branch(0x0,0x81f263,0x81f25e,op_JZ_e0d8aa90cf1c04fd(m,0x81f25c));
case 0x81f25e:
// guest 0x81f25e size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x81f25e,0x0u,0x4u);
case 0x81f25f:
// guest 0x81f25f size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x81f25f,0x0u,0xffu,0x1u);
case 0x81f261:
// guest 0x81f261 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x81f261,0x0u,0x4u);
case 0x81f262:
// guest 0x81f262 size=1 ops=3 kind=ret
return ret(m,0x81f262,1,0);
case 0x81f263:
// guest 0x81f263 size=2 ops=2 kind=native
op_MOV_d160081d10ce0f5c(m,0x81f263);
case 0x81f265:
// guest 0x81f265 size=4 ops=13 kind=native
op_FLD_851fb6d8c9d54586(m,0x81f265,0xcu);
case 0x81f269:
// guest 0x81f269 size=3 ops=3 kind=native
op_MOV_48204b22241ef6ba(m,0x81f269,0x10u);
case 0x81f26c:
// guest 0x81f26c size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x81f26c,0x4u);
case 0x81f26d:
// guest 0x81f26d size=2 ops=1 kind=native
op_MOV_fc4adcc45953c92a(m,0x81f26d);
case 0x81f26f:
// guest 0x81f26f size=3 ops=10 kind=native
op_FSTP_226493a4fbf806de(m,0x81f26f,0x0u);
case 0x81f272:
// guest 0x81f272 size=2 ops=4 kind=stop
return stop(0x81f272,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",0,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",8516212,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x81f274:
// guest 0x81f274 size=7 ops=9 kind=native
op_ADD_94e7023b1925d6ff(m,0x81f274,0xa163b8u,0x1u,0x0u,0xffu);
case 0x81f27b:
// guest 0x81f27b size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x81f27b,0x0u,0x4u);
case 0x81f27c:
// guest 0x81f27c size=5 ops=1 kind=native
op_MOV_46a8cf8eab3aa2eb(m,0x81f27c,0xa163b8u);
case 0x81f281:
// guest 0x81f281 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x81f281,0x0u,0x4u);
case 0x81f282:
// guest 0x81f282 size=1 ops=3 kind=ret
return ret(m,0x81f282,1,0);
case 0x81f283:
// guest 0x81f283 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x81f283,0x8abab8u,0x4u);
case 0x81f288:
// guest 0x81f288 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x81f288,0x1u,0x4u);
case 0x81f28a:
// guest 0x81f28a size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x81f28a,0x1u,0x4u);
case 0x81f28c:
// guest 0x81f28c size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x81f28c,0x8cdad4u,0x4u);
case 0x81f291:
// guest 0x81f291 size=5 ops=3 kind=stop
return stop(0x81f291,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",8516246,4]]],["CALL",null,[["ram",6647136,4]]]]
case 0x81f296:
// guest 0x81f296 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x81f296,0x10u,0x0u,0xffu,0x1u);
case 0x81f299:
// guest 0x81f299 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x81f299,0x0u,0x4u);
case 0x81f29a:
// guest 0x81f29a size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x81f29a,0x0u,0x4u);
case 0x81f29b:
// guest 0x81f29b size=1 ops=3 kind=ret
return ret(m,0x81f29b,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_0081f2d0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x81f2d0:
// guest 0x81f2d0 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x81f2d0,0x4u);
case 0x81f2d4:
// guest 0x81f2d4 size=3 ops=9 kind=native
op_SUB_63d014e01d912413(m,0x81f2d4,0xcu,0x0u,0xffu,0x1u);
case 0x81f2d7:
// guest 0x81f2d7 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x81f2d7,0x0u,0xffu,0x1u);
case 0x81f2d9:
// guest 0x81f2d9 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x81f2d9,0x4u);
case 0x81f2da:
// guest 0x81f2da size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x81f2da,0x4u);
case 0x81f2db:
// guest 0x81f2db size=2 ops=1 kind=branch
return branch(0x0,0x81f2e2,0x81f2dd,op_JZ_e0d8aa90cf1c04fd(m,0x81f2db));
case 0x81f2dd:
// guest 0x81f2dd size=3 ops=2 kind=native
op_LEA_e10cfacf0e642459(m,0x81f2dd,0xfffffffcu);
case 0x81f2e0:
// guest 0x81f2e0 size=2 ops=1 kind=branch
return branch(0x0,0x81f2e4,0x81f2e2,op_JMP_7ecfd8300118249e(m,0x81f2e0));
case 0x81f2e2:
// guest 0x81f2e2 size=2 ops=9 kind=native
op_XOR_d9ea3496ba8ea4db(m,0x81f2e2,0x0u,0xffu,0x1u);
case 0x81f2e4:
// guest 0x81f2e4 size=4 ops=3 kind=native
op_MOV_b7bd14c75f7c388e(m,0x81f2e4,0x1cu);
case 0x81f2e8:
// guest 0x81f2e8 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x81f2e8,0x4u);
case 0x81f2e9:
// guest 0x81f2e9 size=5 ops=3 kind=stop
return stop(0x81f2e9,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",8516334,4]]],["CALL",null,[["ram",7208480,4]]]]
case 0x81f2ee:
// guest 0x81f2ee size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x81f2ee,0x4u,0x0u,0xffu,0x1u);
case 0x81f2f1:
// guest 0x81f2f1 size=3 ops=9 kind=native
op_ADD_dd995dc59bd2daeb(m,0x81f2f1,0xffffffffu,0x0u,0xffu,0x1u);
case 0x81f2f4:
// guest 0x81f2f4 size=2 ops=2 kind=branch
return branch(0x0,0x81f354,0x81f2f6,op_JNZ_5ccbdc67fb56dacb(m,0x81f2f4));
case 0x81f2f6:
// guest 0x81f2f6 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x81f2f6,0x8a8744u,0x4u);
case 0x81f2fb:
// guest 0x81f2fb size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x81f2fb,0xcu);
case 0x81f2ff:
// guest 0x81f2ff size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x81f2ff,0x4u);
case 0x81f300:
// guest 0x81f300 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x81f300,0x0u,0x4u);
case 0x81f302:
// guest 0x81f302 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x81f302,0x4u);
case 0x81f303:
// guest 0x81f303 size=8 ops=3 kind=native
op_MOV_c83e06032c58640f(m,0x81f303,0x18u,0x0u);
case 0x81f30b:
// guest 0x81f30b size=8 ops=3 kind=native
op_MOV_c83e06032c58640f(m,0x81f30b,0x1cu,0x0u);
case 0x81f313:
// guest 0x81f313 size=8 ops=3 kind=native
op_MOV_c83e06032c58640f(m,0x81f313,0x20u,0x0u);
case 0x81f31b:
// guest 0x81f31b size=5 ops=3 kind=stop
return stop(0x81f31b,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",8516384,4]]],["CALL",null,[["ram",7208544,4]]]]
case 0x81f320:
// guest 0x81f320 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x81f320,0x8u,0x0u,0xffu,0x1u);
case 0x81f323:
// guest 0x81f323 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x81f323,0x4u);
case 0x81f324:
// guest 0x81f324 size=5 ops=3 kind=stop
return stop(0x81f324,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",8516393,4]]],["CALL",null,[["ram",6626624,4]]]]
case 0x81f329:
// guest 0x81f329 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x81f329,0xcu,0x0u,0xffu,0x1u);
case 0x81f32c:
// guest 0x81f32c size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x81f32c,0x0u,0xffu,0x1u);
case 0x81f32e:
// guest 0x81f32e size=2 ops=1 kind=branch
return branch(0x0,0x81f338,0x81f330,op_JZ_e0d8aa90cf1c04fd(m,0x81f32e));
case 0x81f330:
// guest 0x81f330 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x81f330,0x0u,0x4u);
case 0x81f331:
// guest 0x81f331 size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x81f331,0x0u,0xffu,0x1u);
case 0x81f333:
// guest 0x81f333 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x81f333,0x0u,0x4u);
case 0x81f334:
// guest 0x81f334 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x81f334,0xcu,0x0u,0xffu,0x1u);
case 0x81f337:
// guest 0x81f337 size=1 ops=3 kind=ret
return ret(m,0x81f337,1,0);
case 0x81f338:
// guest 0x81f338 size=2 ops=2 kind=native
op_MOV_7931f75821570157(m,0x81f338);
case 0x81f33a:
// guest 0x81f33a size=2 ops=2 kind=native
op_MOV_d8ba007e8196e72d(m,0x81f33a);
case 0x81f33c:
// guest 0x81f33c size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x81f33c,0x8u);
case 0x81f340:
// guest 0x81f340 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x81f340,0x4u);
case 0x81f341:
// guest 0x81f341 size=2 ops=1 kind=native
op_MOV_718efa4a1b08d311(m,0x81f341);
case 0x81f343:
// guest 0x81f343 size=2 ops=4 kind=stop
return stop(0x81f343,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",8,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",8516421,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x81f345:
// guest 0x81f345 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x81f345,0x4u);
case 0x81f346:
// guest 0x81f346 size=5 ops=3 kind=stop
return stop(0x81f346,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",8516427,4]]],["CALL",null,[["ram",6646736,4]]]]
case 0x81f34b:
// guest 0x81f34b size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x81f34b,0x4u,0x0u,0xffu,0x1u);
case 0x81f34e:
// guest 0x81f34e size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x81f34e,0x0u,0x4u);
case 0x81f34f:
// guest 0x81f34f size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x81f34f,0x0u,0x4u);
case 0x81f350:
// guest 0x81f350 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x81f350,0xcu,0x0u,0xffu,0x1u);
case 0x81f353:
// guest 0x81f353 size=1 ops=3 kind=ret
return ret(m,0x81f353,1,0);
case 0x81f354:
// guest 0x81f354 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x81f354,0x992a0cu,0x4u);
case 0x81f359:
// guest 0x81f359 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x81f359,0x1u,0x4u);
case 0x81f35b:
// guest 0x81f35b size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x81f35b,0x1u,0x4u);
case 0x81f35d:
// guest 0x81f35d size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x81f35d,0x8a8c64u,0x4u);
case 0x81f362:
// guest 0x81f362 size=5 ops=3 kind=stop
return stop(0x81f362,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",8516455,4]]],["CALL",null,[["ram",6647136,4]]]]
case 0x81f367:
// guest 0x81f367 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x81f367,0x10u,0x0u,0xffu,0x1u);
case 0x81f36a:
// guest 0x81f36a size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x81f36a,0x0u,0x4u);
case 0x81f36b:
// guest 0x81f36b size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x81f36b,0x0u,0x4u);
case 0x81f36c:
// guest 0x81f36c size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x81f36c,0xcu,0x0u,0xffu,0x1u);
case 0x81f36f:
// guest 0x81f36f size=1 ops=3 kind=ret
return ret(m,0x81f36f,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_0081f3a0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x81f3a0:
// guest 0x81f3a0 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x81f3a0,0x4u);
case 0x81f3a4:
// guest 0x81f3a4 size=3 ops=9 kind=native
op_SUB_63d014e01d912413(m,0x81f3a4,0x10u,0x0u,0xffu,0x1u);
case 0x81f3a7:
// guest 0x81f3a7 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x81f3a7,0x0u,0xffu,0x1u);
case 0x81f3a9:
// guest 0x81f3a9 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x81f3a9,0x4u);
case 0x81f3aa:
// guest 0x81f3aa size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x81f3aa,0x4u);
case 0x81f3ab:
// guest 0x81f3ab size=2 ops=1 kind=branch
return branch(0x0,0x81f3b2,0x81f3ad,op_JZ_e0d8aa90cf1c04fd(m,0x81f3ab));
case 0x81f3ad:
// guest 0x81f3ad size=3 ops=2 kind=native
op_LEA_e10cfacf0e642459(m,0x81f3ad,0xfffffffcu);
case 0x81f3b0:
// guest 0x81f3b0 size=2 ops=1 kind=branch
return branch(0x0,0x81f3b4,0x81f3b2,op_JMP_7ecfd8300118249e(m,0x81f3b0));
case 0x81f3b2:
// guest 0x81f3b2 size=2 ops=9 kind=native
op_XOR_d9ea3496ba8ea4db(m,0x81f3b2,0x0u,0xffu,0x1u);
case 0x81f3b4:
// guest 0x81f3b4 size=4 ops=3 kind=native
op_MOV_b7bd14c75f7c388e(m,0x81f3b4,0x20u);
case 0x81f3b8:
// guest 0x81f3b8 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x81f3b8,0x4u);
case 0x81f3b9:
// guest 0x81f3b9 size=5 ops=3 kind=stop
return stop(0x81f3b9,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",8516542,4]]],["CALL",null,[["ram",7208480,4]]]]
case 0x81f3be:
// guest 0x81f3be size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x81f3be,0x4u,0x0u,0xffu,0x1u);
case 0x81f3c1:
// guest 0x81f3c1 size=3 ops=9 kind=native
op_ADD_dd995dc59bd2daeb(m,0x81f3c1,0xffffffffu,0x0u,0xffu,0x1u);
case 0x81f3c4:
// guest 0x81f3c4 size=2 ops=2 kind=branch
return branch(0x0,0x81f42d,0x81f3c6,op_JNZ_5ccbdc67fb56dacb(m,0x81f3c4));
case 0x81f3c6:
// guest 0x81f3c6 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x81f3c6,0x8a8744u,0x4u);
case 0x81f3cb:
// guest 0x81f3cb size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x81f3cb,0xcu);
case 0x81f3cf:
// guest 0x81f3cf size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x81f3cf,0x4u);
case 0x81f3d0:
// guest 0x81f3d0 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x81f3d0,0x0u,0x4u);
case 0x81f3d2:
// guest 0x81f3d2 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x81f3d2,0x4u);
case 0x81f3d3:
// guest 0x81f3d3 size=8 ops=3 kind=native
op_MOV_c83e06032c58640f(m,0x81f3d3,0x18u,0x3u);
case 0x81f3db:
// guest 0x81f3db size=8 ops=3 kind=native
op_MOV_c83e06032c58640f(m,0x81f3db,0x1cu,0x0u);
case 0x81f3e3:
// guest 0x81f3e3 size=8 ops=3 kind=native
op_MOV_c83e06032c58640f(m,0x81f3e3,0x20u,0x0u);
case 0x81f3eb:
// guest 0x81f3eb size=8 ops=3 kind=native
op_MOV_c83e06032c58640f(m,0x81f3eb,0x24u,0x0u);
case 0x81f3f3:
// guest 0x81f3f3 size=5 ops=3 kind=stop
return stop(0x81f3f3,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",8516600,4]]],["CALL",null,[["ram",7208544,4]]]]
case 0x81f3f8:
// guest 0x81f3f8 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x81f3f8,0x8u,0x0u,0xffu,0x1u);
case 0x81f3fb:
// guest 0x81f3fb size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x81f3fb,0x4u);
case 0x81f3fc:
// guest 0x81f3fc size=5 ops=3 kind=stop
return stop(0x81f3fc,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",8516609,4]]],["CALL",null,[["ram",6626816,4]]]]
case 0x81f401:
// guest 0x81f401 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x81f401,0xcu,0x0u,0xffu,0x1u);
case 0x81f404:
// guest 0x81f404 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x81f404,0x0u,0xffu,0x1u);
case 0x81f406:
// guest 0x81f406 size=2 ops=1 kind=branch
return branch(0x0,0x81f410,0x81f408,op_JZ_e0d8aa90cf1c04fd(m,0x81f406));
case 0x81f408:
// guest 0x81f408 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x81f408,0x0u,0x4u);
case 0x81f409:
// guest 0x81f409 size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x81f409,0x0u,0xffu,0x1u);
case 0x81f40b:
// guest 0x81f40b size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x81f40b,0x0u,0x4u);
case 0x81f40c:
// guest 0x81f40c size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x81f40c,0x10u,0x0u,0xffu,0x1u);
case 0x81f40f:
// guest 0x81f40f size=1 ops=3 kind=ret
return ret(m,0x81f40f,1,0);
case 0x81f410:
// guest 0x81f410 size=2 ops=2 kind=native
op_MOV_7931f75821570157(m,0x81f410);
case 0x81f412:
// guest 0x81f412 size=3 ops=3 kind=native
op_MOV_f2bc3a3e3916e669(m,0x81f412,0x4u);
case 0x81f415:
// guest 0x81f415 size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x81f415,0x8u);
case 0x81f419:
// guest 0x81f419 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x81f419,0x4u);
case 0x81f41a:
// guest 0x81f41a size=2 ops=1 kind=native
op_MOV_718efa4a1b08d311(m,0x81f41a);
case 0x81f41c:
// guest 0x81f41c size=2 ops=4 kind=stop
return stop(0x81f41c,"CALL","not-near-direct-call"); // [["COPY",["unique",388864,4],[["register",8,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",8516638,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x81f41e:
// guest 0x81f41e size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x81f41e,0x4u);
case 0x81f41f:
// guest 0x81f41f size=5 ops=3 kind=stop
return stop(0x81f41f,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",8516644,4]]],["CALL",null,[["ram",6646736,4]]]]
case 0x81f424:
// guest 0x81f424 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x81f424,0x4u,0x0u,0xffu,0x1u);
case 0x81f427:
// guest 0x81f427 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x81f427,0x0u,0x4u);
case 0x81f428:
// guest 0x81f428 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x81f428,0x0u,0x4u);
case 0x81f429:
// guest 0x81f429 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x81f429,0x10u,0x0u,0xffu,0x1u);
case 0x81f42c:
// guest 0x81f42c size=1 ops=3 kind=ret
return ret(m,0x81f42c,1,0);
case 0x81f42d:
// guest 0x81f42d size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x81f42d,0x992a18u,0x4u);
case 0x81f432:
// guest 0x81f432 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x81f432,0x1u,0x4u);
case 0x81f434:
// guest 0x81f434 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x81f434,0x1u,0x4u);
case 0x81f436:
// guest 0x81f436 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x81f436,0x8a8dc4u,0x4u);
case 0x81f43b:
// guest 0x81f43b size=5 ops=3 kind=stop
return stop(0x81f43b,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",8516672,4]]],["CALL",null,[["ram",6647136,4]]]]
case 0x81f440:
// guest 0x81f440 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x81f440,0x10u,0x0u,0xffu,0x1u);
case 0x81f443:
// guest 0x81f443 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x81f443,0x0u,0x4u);
case 0x81f444:
// guest 0x81f444 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x81f444,0x0u,0x4u);
case 0x81f445:
// guest 0x81f445 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x81f445,0x10u,0x0u,0xffu,0x1u);
case 0x81f448:
// guest 0x81f448 size=1 ops=3 kind=ret
return ret(m,0x81f448,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
Transfer orphan_0081f6b0([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x81f6b0:
// guest 0x81f6b0 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x81f6b0,0x4u);
case 0x81f6b4:
// guest 0x81f6b4 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x81f6b4,0x0u,0xffu,0x1u);
case 0x81f6b6:
// guest 0x81f6b6 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x81f6b6,0x4u);
case 0x81f6b7:
// guest 0x81f6b7 size=2 ops=1 kind=branch
return branch(0x0,0x81f6be,0x81f6b9,op_JZ_e0d8aa90cf1c04fd(m,0x81f6b7));
case 0x81f6b9:
// guest 0x81f6b9 size=3 ops=2 kind=native
op_LEA_38244633287bb972(m,0x81f6b9,0xfffffffcu);
case 0x81f6bc:
// guest 0x81f6bc size=2 ops=1 kind=branch
return branch(0x0,0x81f6c0,0x81f6be,op_JMP_7ecfd8300118249e(m,0x81f6bc));
case 0x81f6be:
// guest 0x81f6be size=2 ops=9 kind=native
op_XOR_bad1329b5002a278(m,0x81f6be,0x0u,0xffu,0x1u);
case 0x81f6c0:
// guest 0x81f6c0 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x81f6c0,0xcu);
case 0x81f6c4:
// guest 0x81f6c4 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x81f6c4,0x4u);
case 0x81f6c5:
// guest 0x81f6c5 size=5 ops=3 kind=stop
return stop(0x81f6c5,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",8517322,4]]],["CALL",null,[["ram",7208480,4]]]]
case 0x81f6ca:
// guest 0x81f6ca size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x81f6ca,0x4u,0x0u,0xffu,0x1u);
case 0x81f6cd:
// guest 0x81f6cd size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x81f6cd,0x0u,0xffu,0x1u);
case 0x81f6cf:
// guest 0x81f6cf size=2 ops=3 kind=branch
return branch(0x0,0x81f70b,0x81f6d1,op_JA_a99a7ce0a4a8e40b(m,0x81f6cf));
case 0x81f6d1:
// guest 0x81f6d1 size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x81f6d1,0x4u);
case 0x81f6d2:
// guest 0x81f6d2 size=5 ops=3 kind=stop
return stop(0x81f6d2,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",8517335,4]]],["CALL",null,[["ram",5928176,4]]]]
case 0x81f6d7:
// guest 0x81f6d7 size=6 ops=2 kind=native
op_LEA_04ca254307ee72a1(m,0x81f6d7,0x120u);
case 0x81f6dd:
// guest 0x81f6dd size=2 ops=1 kind=native
op_MOV_7cdfb082223aff47(m,0x81f6dd);
case 0x81f6df:
// guest 0x81f6df size=3 ops=9 kind=native
op_ADD_c2d7cc991ed1a436(m,0x81f6df,0x10u,0x0u,0xffu,0x1u);
case 0x81f6e2:
// guest 0x81f6e2 size=5 ops=1 kind=native
op_MOV_b87d0a0348ea1f83(m,0x81f6e2,0x10u);
case 0x81f6e7:
// guest 0x81f6e7 size=2 ops=17 kind=branch
return branch(0x0,0x81f6e7,0x81f6e9,move_string<4>(m,0x81f6e7));
case 0x81f6e9:
// guest 0x81f6e9 size=6 ops=2 kind=native
op_LEA_42676b44cda9e5d8(m,0x81f6e9,0xe0u);
case 0x81f6ef:
// guest 0x81f6ef size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x81f6ef,0x4u);
case 0x81f6f0:
// guest 0x81f6f0 size=1 ops=3 kind=native
op_PUSH_90fe3d9afa1051a6(m,0x81f6f0,0x4u);
case 0x81f6f1:
// guest 0x81f6f1 size=5 ops=9 kind=native
op_ADD_689628cc9c92e2fb(m,0x81f6f1,0x160u,0x0u,0xffu,0x1u);
case 0x81f6f6:
// guest 0x81f6f6 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x81f6f6,0x4u);
case 0x81f6f7:
// guest 0x81f6f7 size=5 ops=3 kind=stop
return stop(0x81f6f7,"CALL","call-thunk"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",8517372,4]]],["CALL",null,[["ram",6909100,4]]]]
case 0x81f6fc:
// guest 0x81f6fc size=7 ops=9 kind=native
op_ADD_94e7023b1925d6ff(m,0x81f6fc,0xa163b8u,0x1u,0x0u,0xffu);
case 0x81f703:
// guest 0x81f703 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x81f703,0x0u,0x4u);
case 0x81f704:
// guest 0x81f704 size=5 ops=1 kind=native
op_MOV_46a8cf8eab3aa2eb(m,0x81f704,0xa163b8u);
case 0x81f709:
// guest 0x81f709 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x81f709,0x0u,0x4u);
case 0x81f70a:
// guest 0x81f70a size=1 ops=3 kind=ret
return ret(m,0x81f70a,1,0);
case 0x81f70b:
// guest 0x81f70b size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x81f70b,0x0u,0x4u);
case 0x81f70c:
// guest 0x81f70c size=8 ops=3 kind=native
op_MOV_c83e06032c58640f(m,0x81f70c,0xcu,0x0u);
case 0x81f714:
// guest 0x81f714 size=8 ops=3 kind=native
op_MOV_c83e06032c58640f(m,0x81f714,0x8u,0x0u);
case 0x81f71c:
// guest 0x81f71c size=8 ops=3 kind=native
op_MOV_c83e06032c58640f(m,0x81f71c,0x4u,0x8b1694u);
case 0x81f724:
// guest 0x81f724 size=5 ops=1 kind=stop
return stop(0x81f724,"JMP","out-of-body-branch"); // [["BRANCH",null,[["ram",6647136,4]]]]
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
void op_ADD_dd995dc59bd2daeb(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_FLD_851fb6d8c9d54586(Client& m,u32 pc,Word p0);
void op_FSTP_226493a4fbf806de(Client& m,u32 pc,Word p0);
bool op_JMP_7ecfd8300118249e(Client& m,u32 pc);
bool op_JNZ_2df0f7a9aa93404c(Client& m,u32 pc);
bool op_JNZ_5ccbdc67fb56dacb(Client& m,u32 pc);
bool op_JZ_e0d8aa90cf1c04fd(Client& m,u32 pc);
void op_LEA_2d8411013a7e72a3(Client& m,u32 pc,Word p0);
void op_LEA_527d6763605e57c2(Client& m,u32 pc,Word p0);
void op_LEA_e10cfacf0e642459(Client& m,u32 pc,Word p0);
void op_MOVSS_a23e2f41873b9020(Client& m,u32 pc,Word p0);
void op_MOV_3adca3e79f96a7a9(Client& m,u32 pc,Word p0);
void op_MOV_46a8cf8eab3aa2eb(Client& m,u32 pc,Word p0);
void op_MOV_5855f452186091fb(Client& m,u32 pc);
void op_MOV_718efa4a1b08d311(Client& m,u32 pc);
void op_MOV_761ebe1786ca85de(Client& m,u32 pc,Word p0);
void op_MOV_7dcc31909dc8b73f(Client& m,u32 pc);
void op_MOV_b45d623249810a1d(Client& m,u32 pc,Word p0);
void op_MOV_b7bd14c75f7c388e(Client& m,u32 pc,Word p0);
void op_MOV_d50133f74d0d01b1(Client& m,u32 pc,Word p0);
void op_MOV_f417114c8e63454e(Client& m,u32 pc,Word p0);
void op_POP_506ef794d915a21b(Client& m,u32 pc,Word p0,Word p1);
void op_POP_9a4623f05a395531(Client& m,u32 pc,Word p0,Word p1);
void op_PUSH_28a7df0b9706372b(Client& m,u32 pc,Word p0,Word p1);
void op_PUSH_345beaee86fc67fc(Client& m,u32 pc,Word p0);
void op_PUSH_577c44190275928e(Client& m,u32 pc,Word p0);
void op_PUSH_8c8b9ac7ec8fb54c(Client& m,u32 pc,Word p0);
void op_PUSH_a7e08b55719694fe(Client& m,u32 pc,Word p0);
void op_PUSH_d0c2eb326264bb66(Client& m,u32 pc,Word p0,Word p1);
void op_SUB_63d014e01d912413(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_TEST_c2261b5cf518534a(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XORPS_8b948ec4388f172c(Client& m,u32 pc);
void op_XOR_0614199b9892816d(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_d9ea3496ba8ea4db(Client& m,u32 pc,Word p0,Word p1,Word p2);
Transfer orphan_00824540([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x824540:
// guest 0x824540 size=4 ops=3 kind=native
op_MOV_f417114c8e63454e(m,0x824540,0x4u);
case 0x824544:
// guest 0x824544 size=3 ops=9 kind=native
op_SUB_63d014e01d912413(m,0x824544,0xcu,0x0u,0xffu,0x1u);
case 0x824547:
// guest 0x824547 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x824547,0x0u,0xffu,0x1u);
case 0x824549:
// guest 0x824549 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x824549,0x4u);
case 0x82454a:
// guest 0x82454a size=1 ops=3 kind=native
op_PUSH_345beaee86fc67fc(m,0x82454a,0x4u);
case 0x82454b:
// guest 0x82454b size=2 ops=1 kind=branch
return branch(0x0,0x824552,0x82454d,op_JZ_e0d8aa90cf1c04fd(m,0x82454b));
case 0x82454d:
// guest 0x82454d size=3 ops=2 kind=native
op_LEA_e10cfacf0e642459(m,0x82454d,0xfffffffcu);
case 0x824550:
// guest 0x824550 size=2 ops=1 kind=branch
return branch(0x0,0x824554,0x824552,op_JMP_7ecfd8300118249e(m,0x824550));
case 0x824552:
// guest 0x824552 size=2 ops=9 kind=native
op_XOR_d9ea3496ba8ea4db(m,0x824552,0x0u,0xffu,0x1u);
case 0x824554:
// guest 0x824554 size=4 ops=3 kind=native
op_MOV_b7bd14c75f7c388e(m,0x824554,0x1cu);
case 0x824558:
// guest 0x824558 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x824558,0x4u);
case 0x824559:
// guest 0x824559 size=5 ops=3 kind=stop
return stop(0x824559,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",8537438,4]]],["CALL",null,[["ram",7208480,4]]]]
case 0x82455e:
// guest 0x82455e size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x82455e,0x4u,0x0u,0xffu,0x1u);
case 0x824561:
// guest 0x824561 size=3 ops=9 kind=native
op_ADD_dd995dc59bd2daeb(m,0x824561,0xfffffffeu,0x0u,0xffu,0x1u);
case 0x824564:
// guest 0x824564 size=6 ops=2 kind=branch
return branch(0x0,0x8245f9,0x82456a,op_JNZ_2df0f7a9aa93404c(m,0x824564));
case 0x82456a:
// guest 0x82456a size=3 ops=4 kind=native
op_XORPS_8b948ec4388f172c(m,0x82456a);
case 0x82456d:
// guest 0x82456d size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x82456d,0x8a8744u,0x4u);
case 0x824572:
// guest 0x824572 size=4 ops=2 kind=native
op_LEA_527d6763605e57c2(m,0x824572,0x1cu);
case 0x824576:
// guest 0x824576 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x824576,0x4u);
case 0x824577:
// guest 0x824577 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x824577,0x0u,0x4u);
case 0x824579:
// guest 0x824579 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x824579,0x4u);
case 0x82457a:
// guest 0x82457a size=6 ops=3 kind=native
op_MOVSS_a23e2f41873b9020(m,0x82457a,0x28u);
case 0x824580:
// guest 0x824580 size=5 ops=3 kind=stop
return stop(0x824580,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",8537477,4]]],["CALL",null,[["ram",7208544,4]]]]
case 0x824585:
// guest 0x824585 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x824585,0x8u,0x0u,0xffu,0x1u);
case 0x824588:
// guest 0x824588 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x824588,0x4u);
case 0x824589:
// guest 0x824589 size=5 ops=3 kind=stop
return stop(0x824589,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",8537486,4]]],["CALL",null,[["ram",6649808,4]]]]
case 0x82458e:
// guest 0x82458e size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x82458e,0xcu,0x0u,0xffu,0x1u);
case 0x824591:
// guest 0x824591 size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x824591,0x0u,0xffu,0x1u);
case 0x824593:
// guest 0x824593 size=2 ops=1 kind=branch
return branch(0x0,0x82459d,0x824595,op_JZ_e0d8aa90cf1c04fd(m,0x824593));
case 0x824595:
// guest 0x824595 size=2 ops=9 kind=native
op_XOR_0614199b9892816d(m,0x824595,0x0u,0xffu,0x1u);
case 0x824597:
// guest 0x824597 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x824597,0x0u,0x4u);
case 0x824598:
// guest 0x824598 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x824598,0x0u,0x4u);
case 0x824599:
// guest 0x824599 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x824599,0xcu,0x0u,0xffu,0x1u);
case 0x82459c:
// guest 0x82459c size=1 ops=3 kind=ret
return ret(m,0x82459c,1,0);
case 0x82459d:
// guest 0x82459d size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x82459d,0x8abf54u,0x4u);
case 0x8245a2:
// guest 0x8245a2 size=4 ops=2 kind=native
op_LEA_2d8411013a7e72a3(m,0x8245a2,0xcu);
case 0x8245a6:
// guest 0x8245a6 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8245a6,0x4u);
case 0x8245a7:
// guest 0x8245a7 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x8245a7,0x1u,0x4u);
case 0x8245a9:
// guest 0x8245a9 size=1 ops=3 kind=native
op_PUSH_a7e08b55719694fe(m,0x8245a9,0x4u);
case 0x8245aa:
// guest 0x8245aa size=5 ops=3 kind=stop
return stop(0x8245aa,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",8537519,4]]],["CALL",null,[["ram",7208544,4]]]]
case 0x8245af:
// guest 0x8245af size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8245af,0x8u,0x0u,0xffu,0x1u);
case 0x8245b2:
// guest 0x8245b2 size=1 ops=3 kind=native
op_PUSH_577c44190275928e(m,0x8245b2,0x4u);
case 0x8245b3:
// guest 0x8245b3 size=5 ops=3 kind=stop
return stop(0x8245b3,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",8537528,4]]],["CALL",null,[["ram",6650032,4]]]]
case 0x8245b8:
// guest 0x8245b8 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8245b8,0xcu,0x0u,0xffu,0x1u);
case 0x8245bb:
// guest 0x8245bb size=2 ops=9 kind=native
op_TEST_c2261b5cf518534a(m,0x8245bb,0x0u,0xffu,0x1u);
case 0x8245bd:
// guest 0x8245bd size=2 ops=2 kind=branch
return branch(0x0,0x824595,0x8245bf,op_JNZ_5ccbdc67fb56dacb(m,0x8245bd));
case 0x8245bf:
// guest 0x8245bf size=4 ops=3 kind=native
op_MOV_3adca3e79f96a7a9(m,0x8245bf,0x8u);
case 0x8245c3:
// guest 0x8245c3 size=4 ops=13 kind=native
op_FLD_851fb6d8c9d54586(m,0x8245c3,0x18u);
case 0x8245c7:
// guest 0x8245c7 size=4 ops=3 kind=native
op_MOV_761ebe1786ca85de(m,0x8245c7,0xcu);
case 0x8245cb:
// guest 0x8245cb size=3 ops=9 kind=native
op_SUB_63d014e01d912413(m,0x8245cb,0xcu,0x0u,0xffu,0x1u);
case 0x8245ce:
// guest 0x8245ce size=2 ops=1 kind=native
op_MOV_7dcc31909dc8b73f(m,0x8245ce);
case 0x8245d0:
// guest 0x8245d0 size=2 ops=2 kind=native
op_MOV_5855f452186091fb(m,0x8245d0);
case 0x8245d2:
// guest 0x8245d2 size=4 ops=3 kind=native
op_MOV_3adca3e79f96a7a9(m,0x8245d2,0x1cu);
case 0x8245d6:
// guest 0x8245d6 size=3 ops=3 kind=native
op_MOV_d50133f74d0d01b1(m,0x8245d6,0x4u);
case 0x8245d9:
// guest 0x8245d9 size=1 ops=3 kind=native
op_PUSH_8c8b9ac7ec8fb54c(m,0x8245d9,0x4u);
case 0x8245da:
// guest 0x8245da size=3 ops=3 kind=native
op_MOV_b45d623249810a1d(m,0x8245da,0x8u);
case 0x8245dd:
// guest 0x8245dd size=3 ops=10 kind=native
op_FSTP_226493a4fbf806de(m,0x8245dd,0x0u);
case 0x8245e0:
// guest 0x8245e0 size=2 ops=1 kind=native
op_MOV_718efa4a1b08d311(m,0x8245e0);
case 0x8245e2:
// guest 0x8245e2 size=5 ops=3 kind=stop
return stop(0x8245e2,"CALL","call-unresolved-entry"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",8537575,4]]],["CALL",null,[["ram",8536240,4]]]]
case 0x8245e7:
// guest 0x8245e7 size=7 ops=9 kind=native
op_ADD_94e7023b1925d6ff(m,0x8245e7,0xa163b8u,0x1u,0x0u,0xffu);
case 0x8245ee:
// guest 0x8245ee size=5 ops=1 kind=native
op_MOV_46a8cf8eab3aa2eb(m,0x8245ee,0xa163b8u);
case 0x8245f3:
// guest 0x8245f3 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x8245f3,0x0u,0x4u);
case 0x8245f4:
// guest 0x8245f4 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x8245f4,0x0u,0x4u);
case 0x8245f5:
// guest 0x8245f5 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x8245f5,0xcu,0x0u,0xffu,0x1u);
case 0x8245f8:
// guest 0x8245f8 size=1 ops=3 kind=ret
return ret(m,0x8245f8,1,0);
case 0x8245f9:
// guest 0x8245f9 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x8245f9,0x8ab728u,0x4u);
case 0x8245fe:
// guest 0x8245fe size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x8245fe,0x8abab8u,0x4u);
case 0x824603:
// guest 0x824603 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x824603,0x2u,0x4u);
case 0x824605:
// guest 0x824605 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x824605,0x2u,0x4u);
case 0x824607:
// guest 0x824607 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x824607,0x992d78u,0x4u);
case 0x82460c:
// guest 0x82460c size=5 ops=3 kind=stop
return stop(0x82460c,"CALL","call-unowned-resume"); // [["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",8537617,4]]],["CALL",null,[["ram",6647136,4]]]]
case 0x824611:
// guest 0x824611 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x824611,0x14u,0x0u,0xffu,0x1u);
case 0x824614:
// guest 0x824614 size=1 ops=4 kind=native
op_POP_9a4623f05a395531(m,0x824614,0x0u,0x4u);
case 0x824615:
// guest 0x824615 size=1 ops=4 kind=native
op_POP_506ef794d915a21b(m,0x824615,0x0u,0x4u);
case 0x824616:
// guest 0x824616 size=3 ops=9 kind=native
op_ADD_550b8d89abd783d6(m,0x824616,0xcu,0x0u,0xffu,0x1u);
case 0x824619:
// guest 0x824619 size=1 ops=3 kind=ret
return ret(m,0x824619,1,0);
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
void op_ADD_0008634633d6da82(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    s.set_flag(512,carry(s.load(p0,4),s.reg(0,4),32));
    s.set_flag(516,((s.load(p0,4)^s.reg(0,4)^(s.load(p0,4)+s.reg(0,4)))>>4)&1);
    s.set_flag(523,scarry(s.load(p0,4),s.reg(0,4),32));
    s.store(p0,4,add(s.load(p0,4),s.reg(0,4),32));
    s.set_flag(519,sless(s.load(p0,4),p1,32));
    s.set_flag(518,equal(s.load(p0,4),p1,32));
    [[maybe_unused]] const Word t5=bit_and(s.load(p0,4),p2,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p3,8);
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
void op_LEA_036c36cbb24f9bf6(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    s.put(12,4,t0);
    s.retire();
}
void op_LEA_04ca254307ee72a1(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    s.put(8,4,t0);
    s.retire();
}
void op_MOV_014fcc9a98f4b89b(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(24,4,t1);
    s.retire();
}
void op_MOV_0744a5588d1975b9(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(8,4,t2);
    s.retire();
}
void op_MOV_0e2726ff10a761a8(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(20,4,t1);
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
void op_AND_1b407fdbd20e8f15(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(8,4,bit_and(s.reg(8,4),p1,32));
    s.set_flag(519,sless(s.reg(8,4),p0,32));
    s.set_flag(518,equal(s.reg(8,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(8,4),p2,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p3,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_CMP_105c7b89c3812938(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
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
void op_CMP_180e3787c0755f04(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=s.load(p0,4);
    s.set_flag(512,less(t0,p1,32));
    s.set_flag(516,((t0^p1^(t0-p1))>>4)&1);
    s.set_flag(523,sborrow(t0,p1,32));
    [[maybe_unused]] const Word t3=sub(t0,p1,32);
    s.set_flag(519,sless(t3,p2,32));
    s.set_flag(518,equal(t3,p2,32));
    [[maybe_unused]] const Word t6=bit_and(t3,p3,32);
    [[maybe_unused]] const Word t7=popcount(t6,32);
    [[maybe_unused]] const Word t8=bit_and(t7,p4,8);
    s.set_flag(514,equal(t8,p2,8));
    s.retire();
}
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
void op_LEA_130ecc3140f7774b(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    s.put(0,4,t0);
    s.retire();
}
void op_LEA_1a8adf9ad45408c8(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    s.put(0,4,t0);
    s.retire();
}
void op_MOVSS_1bfb0babd5578128(Client& m,u32 pc) {
    Step s(m,pc,4);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(s.reg(0,4),4)));
    s.retire();
    m.xmm[3]=loaded;
}
void op_MOV_1129ad355d734f04(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(0,4);
    s.store(t0,4,t1);
    s.retire();
}
void op_MOV_17dabf7025650c63(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(24,4,t1);
    s.retire();
}
void op_MOV_1ed520081b9bb20d(Client& m,u32 pc) {
    Step s(m,pc,2);
    s.put(4,4,s.reg(12,4));
    s.retire();
}
void op_MULSS_17c80180ac297025(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::mul,2,1);
}
void op_POP_14fcfe732448b21f(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,1);
    [[maybe_unused]] const Word t0=p0;
    [[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
    s.put(16,4,add(s.reg(16,4),p1,32));
    s.put(4,4,t1);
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
void op_FLD_27bacd248cf7a459(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    const Status status=m.x87.with_memory(m.ram).fld_m32(Insn{pc,3},2,13,12,u32(p0+s.reg(28,4)+s.reg(4,4)*4));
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
void op_LEA_2d8411013a7e72a3(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    s.put(4,4,t0);
    s.retire();
}
void op_MOVSS_25ce21cd4b8d86b5(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(s.reg(0,4),p0,32),4)));
    s.retire();
    m.xmm[0]=loaded;
}
void op_MOVSS_277e8c006075db81(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(s.reg(0,4),p0,32),4)));
    s.retire();
    m.xmm[1]=loaded;
}
void op_MOVSS_292313754379f97f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    s.store(add(p0,s.reg(16,4),32),4,xmm_scalar(m.xmm[2],pc));
    s.retire();
}
void op_MOVZX_25228c27ffd9cbbe(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(4,4),1);
    s.put(12,4,zext(t0,8,32));
    s.retire();
}
void op_MOV_26f86c357500c848(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
    s.put(0,4,t0);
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
void op_ADDSS_3c97f87424f45c0e(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::add,3,1);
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
void op_CMP_32638ff709c45588(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(0,4);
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
bool op_JNS_307f004836029046(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=bool_negate(s.flag(519));
    const bool taken=t0!=0;
    s.retire();
    return taken;
}
void op_LEA_3534bc1bb5ce2498(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(4,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(8,4,t2);
    s.retire();
}
void op_LEA_38244633287bb972(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    s.put(24,4,t0);
    s.retire();
}
void op_MOVSS_34e21642a68966fd(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    s.store(add(p0,s.reg(16,4),32),4,xmm_scalar(m.xmm[3],pc));
    s.retire();
}
void op_MOVSS_38508bb51aaeeb34(Client& m,u32 pc) {
    Step s(m,pc,4);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(s.reg(0,4),4)));
    s.retire();
    m.xmm[1]=loaded;
}
void op_MOVSS_3edf121f27f7f263(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(p0,4)));
    s.retire();
    m.xmm[2]=loaded;
}
void op_MOV_3879615ed9321cf4(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(24,4,t1);
    s.retire();
}
void op_MOV_3adca3e79f96a7a9(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(8,4,t1);
    s.retire();
}
void op_MOV_3fe2a396a45b4941(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(0,4,t1);
    s.retire();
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
void op_SUB_366ec8f40a2ba4f0(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,7);
    s.set_flag(512,less(s.load(p0,4),p1,32));
    s.set_flag(516,((s.load(p0,4)^p1^(s.load(p0,4)-p1))>>4)&1);
    s.set_flag(523,sborrow(s.load(p0,4),p1,32));
    s.store(p0,4,sub(s.load(p0,4),p1,32));
    s.set_flag(519,sless(s.load(p0,4),p2,32));
    s.set_flag(518,equal(s.load(p0,4),p2,32));
    [[maybe_unused]] const Word t5=bit_and(s.load(p0,4),p3,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p1,8);
    s.set_flag(514,equal(t7,p2,8));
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
void op_CMP_42cfee60f5616d7b(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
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
void op_FLDZ_435f850761dbc3a5(Client& m,u32 pc) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).fldz(Insn{pc,2},0,1);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
bool op_JGE_484ab18ea135d162(Client& m,u32 pc) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
    const bool taken=t0!=0;
    s.retire();
    return taken;
}
void op_LEA_42676b44cda9e5d8(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    s.put(4,4,t0);
    s.retire();
}
void op_MOVSS_4bfa8408bb84825f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    s.store(add(s.reg(24,4),p0,32),4,xmm_scalar(m.xmm[0],pc));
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
void op_MOV_462e4399a40bab29(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(12,4);
    s.store(s.reg(0,4),4,t0);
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
void op_XOR_4eadb76caf417290(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(0,4,bit_xor(s.reg(0,4),s.reg(24,4),32));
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
void op_COMISS_51669421c91edbc1(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    cmp32::mem(m,s,pc,cmp32::Op::comiss,3,u32(p0));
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
void op_LEA_54f4f82b42d65ec9(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(4,4,t2);
    s.retire();
}
void op_MOVAPS_5a21b109d0893e00(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.retire();
    m.xmm[3]=m.xmm[2];
}
void op_MOVSS_5c7870780f37cdf8(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(p0,4)));
    s.retire();
    m.xmm[1]=loaded;
}
void op_MOV_5855f452186091fb(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(8,4);
    s.store(s.reg(0,4),4,t0);
    s.retire();
}
void op_MOV_5877597efa12832e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(0,4,t1);
    s.retire();
}
void op_MOV_59a3d36df9602ea2(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(24,4,t1);
    s.retire();
}
void op_MOV_5e9c2419af3dc48d(Client& m,u32 pc) {
    Step s(m,pc,2);
    s.put(8,4,s.reg(0,4));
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
void op_ADDSS_630747f912921d19(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::add,3,2);
}
void op_ADD_689628cc9c92e2fb(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,5);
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
void op_FST_68c91f1707302094(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    const Status status=m.x87.with_memory(m.ram).fst_m32(Insn{pc,4},1,2,3,u32(p0+s.reg(16,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_LEA_6efc26dbca92845f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    s.put(12,4,t1);
    s.retire();
}
void op_MOVAPS_6ac07aa91cd619fd(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.retire();
    m.xmm[4]=m.xmm[3];
}
void op_MOVZX_6184a6bee72224d6(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(4,4),1);
    s.put(0,4,zext(t0,8,32));
    s.retire();
}
void op_MULSS_6f2575045b9c4c49(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::mul,3,2);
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
void op_SUB_680f1d2225234b6a(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    s.set_flag(512,less(s.reg(8,4),p0,32));
    s.set_flag(516,((s.reg(8,4)^p0^(s.reg(8,4)-p0))>>4)&1);
    s.set_flag(523,sborrow(s.reg(8,4),p0,32));
    s.put(8,4,sub(s.reg(8,4),p0,32));
    s.set_flag(519,sless(s.reg(8,4),p1,32));
    s.set_flag(518,equal(s.reg(8,4),p1,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(8,4),p2,32);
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
void op_CMP_729b1abc06225bb7(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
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
void op_MOVAPS_7f09fe366b56e39c(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.retire();
    m.xmm[1]=m.xmm[0];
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
void op_MOV_77879e16a28a9fb4(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(28,4,t1);
    s.retire();
}
void op_MOV_7931f75821570157(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(28,4),4);
    s.put(8,4,t0);
    s.retire();
}
void op_MOV_7cdfb082223aff47(Client& m,u32 pc) {
    Step s(m,pc,2);
    s.put(28,4,s.reg(8,4));
    s.retire();
}
void op_MOV_7dcc31909dc8b73f(Client& m,u32 pc) {
    Step s(m,pc,2);
    s.put(0,4,s.reg(16,4));
    s.retire();
}
void op_MULSS_7a5578f1d6616d91(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::mul,0,2);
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
void op_ADDSS_8149d987b6a57f4e(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::add,4,1);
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
void op_FLD_851fb6d8c9d54586(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    const Status status=m.x87.with_memory(m.ram).fld_m32(Insn{pc,4},1,12,11,u32(p0+s.reg(16,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_LEA_84dc4af110e4a2df(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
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
void op_MOV_8ba9c4bb9bb9e75e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.reg(4,1);
    s.store(t0,1,t1);
    s.retire();
}
void op_MOV_8be12c9a46170648(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    s.put(8,4,p0);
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
void op_XORPS_8b948ec4388f172c(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.retire();
    m.xmm[0]=xmm_zero;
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
void op_ADDSS_9767013bbe5c04f1(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::add,2,1);
}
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
void op_FSTP_9bde7409f91b7f41(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    const Status status=m.x87.with_memory(m.ram).fstp_m32(Insn{pc,4},1,2,3,u32(p0+s.reg(16,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_LEA_936beec34ecc9769(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.put(4,4,s.reg(16,4));
    s.retire();
}
void op_MOV_92c101bcda0d9013(Client& m,u32 pc) {
    Step s(m,pc,2);
    s.put(28,4,s.reg(0,4));
    s.retire();
}
void op_MOV_98169d46a3910d5f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(0,1);
    s.store(t0,1,t1);
    s.retire();
}
void op_MOV_9b7af8ddd3d48f83(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(8,4);
    s.store(t0,4,t1);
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
void op_ADDSS_a3f3840c6d35df6e(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::add,4,2);
}
void op_ADDSS_a93826b6452794ba(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::add,4,3);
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
void op_FSTP_ae7a99f6f92ef4c8(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    const Status status=m.x87.with_memory(m.ram).fstp_m64(Insn{pc,4},1,2,3,u32(p0+s.reg(16,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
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
void op_LEA_a908cf3b2e5c8d79(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    s.put(0,4,t1);
    s.retire();
}
void op_LEA_aa2be59431154840(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    s.put(4,4,t0);
    s.retire();
}
void op_MOVAPS_affaf4e5b54aa3fa(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.retire();
    m.xmm[2]=m.xmm[1];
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
void op_MULSS_a7d884c4379dc5ce(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::mul,1,2);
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
void op_ADD_ba299af2d3ccf763(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,carry(s.reg(4,4),s.reg(8,4),32));
    s.set_flag(516,((s.reg(4,4)^s.reg(8,4)^(s.reg(4,4)+s.reg(8,4)))>>4)&1);
    s.set_flag(523,scarry(s.reg(4,4),s.reg(8,4),32));
    s.put(4,4,add(s.reg(4,4),s.reg(8,4),32));
    s.set_flag(519,sless(s.reg(4,4),p0,32));
    s.set_flag(518,equal(s.reg(4,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.retire();
}
void op_AND_b16ea681b9c9e277(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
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
void op_COMISS_b69ae2ce51ad67b2(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    cmp32::mem(m,s,pc,cmp32::Op::comiss,4,u32(p0));
}
void op_COMISS_b80c9e0b9eb82df6(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    cmp32::mem(m,s,pc,cmp32::Op::comiss,2,u32(p0));
}
bool op_JBE_b967ebb4b5b89628(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
    const bool taken=t0!=0;
    s.retire();
    return taken;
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
void op_LEA_b92d0b68c72d66bf(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(12,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(28,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(24,4,t2);
    s.retire();
}
void op_LEA_be749d49181da72b(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
    s.put(28,4,t0);
    s.retire();
}
void op_MOVSS_b203ec040732e58a(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(p0,s.reg(16,4),32),4)));
    s.retire();
    m.xmm[0]=loaded;
}
void op_MOVSS_bd4802ea72fb24e7(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    s.store(add(p0,s.reg(16,4),32),4,xmm_scalar(m.xmm[1],pc));
    s.retire();
}
void op_MOV_b27ae44d34945238(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
    s.put(24,4,t0);
    s.retire();
}
void op_MOV_b45d623249810a1d(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(8,4);
    s.store(t0,4,t1);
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
void op_MOV_be397d12f478d22f(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(8,4),4);
    s.put(0,4,t0);
    s.retire();
}
void op_SUB_b9d4d60e62db16a7(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    s.set_flag(512,less(s.reg(24,4),p0,32));
    s.set_flag(516,((s.reg(24,4)^p0^(s.reg(24,4)-p0))>>4)&1);
    s.set_flag(523,sborrow(s.reg(24,4),p0,32));
    s.put(24,4,sub(s.reg(24,4),p0,32));
    s.set_flag(519,sless(s.reg(24,4),p1,32));
    s.set_flag(518,equal(s.reg(24,4),p1,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(24,4),p2,32);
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
void op_CMP_c59656f5823c2b8c(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    [[maybe_unused]] const Word t2=t1;
    s.set_flag(512,less(t2,p1,32));
    s.set_flag(516,((t2^p1^(t2-p1))>>4)&1);
    s.set_flag(523,sborrow(t2,p1,32));
    [[maybe_unused]] const Word t5=sub(t2,p1,32);
    s.set_flag(519,sless(t5,p2,32));
    s.set_flag(518,equal(t5,p2,32));
    [[maybe_unused]] const Word t8=bit_and(t5,p3,32);
    [[maybe_unused]] const Word t9=popcount(t8,32);
    [[maybe_unused]] const Word t10=bit_and(t9,p4,8);
    s.set_flag(514,equal(t10,p2,8));
    s.retire();
}
void op_LEA_c20788113fe6c272(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    s.put(4,4,t0);
    s.retire();
}
void op_LEA_cd5bb98c20b52986(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    s.put(4,4,t1);
    s.retire();
}
void op_MOVSS_c04d3dc69a30f32f(Client& m,u32 pc) {
    Step s(m,pc,4);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(s.reg(0,4),4)));
    s.retire();
    m.xmm[4]=loaded;
}
void op_MOVSS_c0c1cb9ce74ae3f0(Client& m,u32 pc) {
    Step s(m,pc,4);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(s.reg(0,4),4)));
    s.retire();
    m.xmm[2]=loaded;
}
void op_MOVSS_c858de4e36d3bee9(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    s.store(add(s.reg(28,4),mul(s.reg(8,4),p0,32),32),4,xmm_scalar(m.xmm[0],pc));
    s.retire();
}
void op_MOVSS_cb6f937608f54e81(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(p0,4)));
    s.retire();
    m.xmm[0]=loaded;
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
void op_MOV_c83e06032c58640f(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,8);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=p1;
    s.store(t0,4,t1);
    s.retire();
}
void op_MOV_c8bfff764c4df97a(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(4,4,t1);
    s.retire();
}
void op_MOV_c8dce02a1d1e5f00(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(28,4,t1);
    s.retire();
}
void op_MULSS_ce2842236a26282c(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::mul,0,1);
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
void op_CMP_d16b7c97e69fa910(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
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
void op_CMP_d2347c5c0198c15e(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=s.load(p0,4);
    s.set_flag(512,less(t0,p1,32));
    s.set_flag(516,((t0^p1^(t0-p1))>>4)&1);
    s.set_flag(523,sborrow(t0,p1,32));
    [[maybe_unused]] const Word t3=sub(t0,p1,32);
    s.set_flag(519,sless(t3,p1,32));
    s.set_flag(518,equal(t3,p1,32));
    [[maybe_unused]] const Word t6=bit_and(t3,p2,32);
    [[maybe_unused]] const Word t7=popcount(t6,32);
    [[maybe_unused]] const Word t8=bit_and(t7,p3,8);
    s.set_flag(514,equal(t8,p1,8));
    s.retire();
}
void op_FLD_d09435a409ee067d(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    const Status status=m.x87.with_memory(m.ram).fld_m64(Insn{pc,4},1,12,11,u32(p0+s.reg(16,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FSTP_d79379de3bd4c701(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    const Status status=m.x87.with_memory(m.ram).fstp_m64(Insn{pc,3},0,1,2,u32(p0+s.reg(16,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_IMUL_d4dec7d8e58194cd(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=sext(s.reg(0,4),32,64);
    [[maybe_unused]] const Word t1=sext(p0,32,64);
    [[maybe_unused]] const Word t2=mul(t0,t1,64);
    s.put(0,4,subpiece(t2,p1,32));
    [[maybe_unused]] const Word t4=subpiece(t2,p2,32);
    [[maybe_unused]] const Word t5=sext(s.reg(0,4),32,64);
    s.set_flag(512,not_equal(t5,t2,64));
    s.set_flag(523,s.flag(512));
    s.invalidate(514);
    s.invalidate(516);
    s.invalidate(518);
    s.invalidate(519);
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
void op_MOVSS_d8625eaf7cb54d97(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    s.store(add(p0,s.reg(16,4),32),4,xmm_scalar(m.xmm[4],pc));
    s.retire();
}
void op_MOV_d05d73c9edb05ec8(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(12,4),4);
    s.put(4,4,t0);
    s.retire();
}
void op_MOV_d160081d10ce0f5c(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
    s.put(8,4,t0);
    s.retire();
}
void op_MOV_d1c8161cfba4e4ff(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.reg(0,4);
    s.store(t0,4,t1);
    s.retire();
}
void op_MOV_d50133f74d0d01b1(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(4,4);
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
void op_MOV_d8ba007e8196e72d(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(8,4),4);
    s.put(8,4,t0);
    s.retire();
}
void op_MOV_de78c7c66f41250d(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(20,4,t1);
    s.retire();
}
void op_MULSS_dc41f41238b543be(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::mul,4,3);
}
void op_MULSS_dce43e50d0044248(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::mul,3,0);
}
void op_PUSH_d0c2eb326264bb66(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=p0;
    s.put(16,4,sub(s.reg(16,4),p1,32));
    s.store(s.reg(16,4),4,t0);
    s.retire();
}
void op_TEST_d17b2a8dc538d099(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    s.set_flag(512,p1);
    s.set_flag(523,p1);
    [[maybe_unused]] const Word t3=s.load(t0,4);
    [[maybe_unused]] const Word t4=bit_and(t3,s.reg(8,4),32);
    s.set_flag(519,sless(t4,p1,32));
    s.set_flag(518,equal(t4,p1,32));
    [[maybe_unused]] const Word t7=bit_and(t4,p2,32);
    [[maybe_unused]] const Word t8=popcount(t7,32);
    [[maybe_unused]] const Word t9=bit_and(t8,p3,8);
    s.set_flag(514,equal(t9,p1,8));
    s.invalidate(516);
    s.retire();
}
void op_XOR_d2feb44652aacb65(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(0,4,bit_xor(s.reg(0,4),s.reg(12,4),32));
    s.set_flag(519,sless(s.reg(0,4),p0,32));
    s.set_flag(518,equal(s.reg(0,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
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
void op_CMP_e7d53df79a6e163c(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4,Word p5) {
    Step s(m,pc,11);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    [[maybe_unused]] const Word t3=t2;
    s.set_flag(512,less(t3,p2,32));
    s.set_flag(516,((t3^p2^(t3-p2))>>4)&1);
    s.set_flag(523,sborrow(t3,p2,32));
    [[maybe_unused]] const Word t6=sub(t3,p2,32);
    s.set_flag(519,sless(t6,p3,32));
    s.set_flag(518,equal(t6,p3,32));
    [[maybe_unused]] const Word t9=bit_and(t6,p4,32);
    [[maybe_unused]] const Word t10=popcount(t9,32);
    [[maybe_unused]] const Word t11=bit_and(t10,p5,8);
    s.set_flag(514,equal(t11,p3,8));
    s.retire();
}
bool op_JGE_e0d6a4655f661439(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
    const bool taken=t0!=0;
    s.retire();
    return taken;
}
bool op_JMP_ebb78690d83c3fec(Client& m,u32 pc) {
    Step s(m,pc,5);
    s.retire();
    return true;
}
bool op_JZ_e0d8aa90cf1c04fd(Client& m,u32 pc) {
    Step s(m,pc,2);
    const bool taken=s.flag(518)!=0;
    s.retire();
    return taken;
}
void op_LEA_e10cfacf0e642459(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    s.put(28,4,t0);
    s.retire();
}
void op_LEA_e23c1533d3a9b8d7(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.put(8,4,s.reg(16,4));
    s.retire();
}
void op_MOVSS_ee1f6b98005ceb50(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(s.reg(0,4),p0,32),4)));
    s.retire();
    m.xmm[2]=loaded;
}
void op_MOV_e1111ba40a2b5f46(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(8,4,t1);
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
void op_MOV_e24d225846b2c7da(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=p1;
    s.store(t0,1,t1);
    s.retire();
}
void op_MOV_e82af6a75c2b6220(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(4,4,t1);
    s.retire();
}
void op_MULSS_ec1b1b5015222b58(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::mul,4,0);
}
void op_SHL_ee3c921f159e43e2(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=bit_and(p0,p1,32);
    [[maybe_unused]] const Word t1=s.reg(0,4);
    s.put(0,4,shl(s.reg(0,4),t0,32));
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
    [[maybe_unused]] const Word t14=sless(s.reg(0,4),p2,32);
    [[maybe_unused]] const Word t15=bit_xor(s.flag(512),t14,8);
    [[maybe_unused]] const Word t16=t13;
    [[maybe_unused]] const Word t17=mul(t16,t15,8);
    [[maybe_unused]] const Word t18=bool_negate(t13);
    [[maybe_unused]] const Word t19=t18;
    [[maybe_unused]] const Word t20=mul(t19,s.prior_flag(523),8);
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
void op_TEST_ef617b2dd1532db8(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    [[maybe_unused]] const Word t2=bit_and(s.reg(8,4),s.reg(8,4),32);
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
void op_FLD_fa9f39f0db58094a(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    const Status status=m.x87.with_memory(m.ram).fld_m32(Insn{pc,3},2,13,12,u32(p0+s.reg(0,4)+s.reg(24,4)*4));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_MOVSS_f45a815aaab777f7(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(s.reg(0,4),p0,32),4)));
    s.retire();
    m.xmm[3]=loaded;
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
void op_MULSS_f744669beb128c54(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::mul,1,0);
}
void op_MULSS_ff01ced0010b0a10(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::mul,2,0);
}
}
