#include "repe_cmpsb.hpp"
#include "service.hpp"
namespace whole {
void op_CMP_180e3787c0755f04(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4);
void op_CMP_4a2da3bfc1b065b9(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_CMP_717ca8d516f3332b(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4);
void op_CMP_874a63d45338762b(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4);
void op_CMP_bfe3a576e47aff89(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_CMP_c8a52f0324c76173(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4);
void op_CMP_cba6a49037e4b53f(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4);
void op_CMP_d2347c5c0198c15e(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
void op_CMP_fd4ea48dc95cc6ea(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3);
bool op_JBE_b967ebb4b5b89628(Client& m,u32 pc);
bool op_JMP_7ecfd8300118249e(Client& m,u32 pc);
bool op_JNZ_5ccbdc67fb56dacb(Client& m,u32 pc);
bool op_JZ_e0d8aa90cf1c04fd(Client& m,u32 pc);
void op_MOVZX_6e70022a83e709c0(Client& m,u32 pc,Word p0);
void op_MOV_214acb69ba22a3b2(Client& m,u32 pc,Word p0);
void op_MOV_2bde750c18ee4521(Client& m,u32 pc);
void op_MOV_4b4fc91b977cffc9(Client& m,u32 pc,Word p0);
void op_MOV_89ffe8f6a817ff77(Client& m,u32 pc,Word p0);
void op_MOV_e18d9355bf5c3d7b(Client& m,u32 pc);
void op_MOV_fb0ef2cb6eb4788a(Client& m,u32 pc);
void op_POP_14fcfe732448b21f(Client& m,u32 pc,Word p0,Word p1);
void op_PUSH_28a7df0b9706372b(Client& m,u32 pc,Word p0,Word p1);
void op_PUSH_d0c2eb326264bb66(Client& m,u32 pc,Word p0,Word p1);
void op_SETNZ_4ec6c5ddd01d0ec7(Client& m,u32 pc);
void op_XOR_a1786c1f35b9aef4(Client& m,u32 pc,Word p0,Word p1,Word p2);
void op_XOR_c5176759f2eca16e(Client& m,u32 pc,Word p0,Word p1,Word p2);
// FUN_00694ec8 (entry 0x694ec8)
Transfer fn_00694ec8([[maybe_unused]] Client& m,u32 pc) {
switch(pc) {
case 0x694ec8:
// guest 0x694ec8 size=9 ops=10 kind=native
op_CMP_874a63d45338762b(m,0x694ec8,0x400000u,0x5a4du,0x0u,0xffu,0x1u);
case 0x694ed1:
// guest 0x694ed1 size=2 ops=1 kind=branch
return branch(0x694ec8,0x694ed7,0x694ed3,op_JZ_e0d8aa90cf1c04fd(m,0x694ed1));
case 0x694ed3:
// guest 0x694ed3 size=2 ops=9 kind=native
op_XOR_a1786c1f35b9aef4(m,0x694ed3,0x0u,0xffu,0x1u);
case 0x694ed5:
// guest 0x694ed5 size=2 ops=1 kind=branch
return branch(0x694ec8,0x694f28,0x694ed7,op_JMP_7ecfd8300118249e(m,0x694ed5));
case 0x694ed7:
// guest 0x694ed7 size=5 ops=1 kind=native
op_MOV_214acb69ba22a3b2(m,0x694ed7,0x40003cu);
case 0x694edc:
// guest 0x694edc size=10 ops=12 kind=native
op_CMP_cba6a49037e4b53f(m,0x694edc,0x400000u,0x4550u,0x0u,0xffu,0x1u);
case 0x694ee6:
// guest 0x694ee6 size=2 ops=2 kind=branch
return branch(0x694ec8,0x694ed3,0x694ee8,op_JNZ_5ccbdc67fb56dacb(m,0x694ee6));
case 0x694ee8:
// guest 0x694ee8 size=7 ops=3 kind=native
op_MOVZX_6e70022a83e709c0(m,0x694ee8,0x400018u);
case 0x694eef:
// guest 0x694eef size=6 ops=10 kind=native
op_CMP_bfe3a576e47aff89(m,0x694eef,0x10bu,0x0u,0xffu,0x1u);
case 0x694ef5:
// guest 0x694ef5 size=2 ops=1 kind=branch
return branch(0x694ec8,0x694f12,0x694ef7,op_JZ_e0d8aa90cf1c04fd(m,0x694ef5));
case 0x694ef7:
// guest 0x694ef7 size=6 ops=10 kind=native
op_CMP_bfe3a576e47aff89(m,0x694ef7,0x20bu,0x0u,0xffu,0x1u);
case 0x694efd:
// guest 0x694efd size=2 ops=2 kind=branch
return branch(0x694ec8,0x694ed3,0x694eff,op_JNZ_5ccbdc67fb56dacb(m,0x694efd));
case 0x694eff:
// guest 0x694eff size=7 ops=12 kind=native
op_CMP_717ca8d516f3332b(m,0x694eff,0x400084u,0xeu,0x0u,0xffu,0x1u);
case 0x694f06:
// guest 0x694f06 size=2 ops=2 kind=branch
return branch(0x694ec8,0x694ed3,0x694f08,op_JBE_b967ebb4b5b89628(m,0x694f06));
case 0x694f08:
// guest 0x694f08 size=2 ops=9 kind=native
op_XOR_c5176759f2eca16e(m,0x694f08,0x0u,0xffu,0x1u);
case 0x694f0a:
// guest 0x694f0a size=6 ops=12 kind=native
op_CMP_fd4ea48dc95cc6ea(m,0x694f0a,0x4000f8u,0x0u,0xffu,0x1u);
case 0x694f10:
// guest 0x694f10 size=2 ops=1 kind=branch
return branch(0x694ec8,0x694f23,0x694f12,op_JMP_7ecfd8300118249e(m,0x694f10));
case 0x694f12:
// guest 0x694f12 size=7 ops=12 kind=native
op_CMP_c8a52f0324c76173(m,0x694f12,0x400074u,0xeu,0x0u,0xffu,0x1u);
case 0x694f19:
// guest 0x694f19 size=2 ops=2 kind=branch
return branch(0x694ec8,0x694ed3,0x694f1b,op_JBE_b967ebb4b5b89628(m,0x694f19));
case 0x694f1b:
// guest 0x694f1b size=2 ops=9 kind=native
op_XOR_c5176759f2eca16e(m,0x694f1b,0x0u,0xffu,0x1u);
case 0x694f1d:
// guest 0x694f1d size=6 ops=12 kind=native
op_CMP_4a2da3bfc1b065b9(m,0x694f1d,0x4000e8u,0x0u,0xffu,0x1u);
case 0x694f23:
// guest 0x694f23 size=3 ops=2 kind=native
op_SETNZ_4ec6c5ddd01d0ec7(m,0x694f23);
case 0x694f26:
// guest 0x694f26 size=2 ops=1 kind=native
op_MOV_e18d9355bf5c3d7b(m,0x694f26);
case 0x694f28:
// guest 0x694f28 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x694f28,0x2u,0x4u);
case 0x694f2a:
// guest 0x694f2a size=5 ops=1 kind=native
op_MOV_89ffe8f6a817ff77(m,0x694f2a,0xa6b0e0u);
case 0x694f2f:
// guest 0x694f2f size=6 ops=4 kind=service
local_call(m,0x694f2f,Service::set_app);
case 0x694f35:
// guest 0x694f35 size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x694f35,0xffffffffu,0x4u);
case 0x694f37:
// guest 0x694f37 size=6 ops=4 kind=stop
return stop(0x694f37,"CALL","import:MSVCR80.dll!_encode_pointer"); // [["COPY",["unique",388864,4],[["ram",9061748,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6901565,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x694f3d:
// guest 0x694f3d size=1 ops=4 kind=native
op_POP_14fcfe732448b21f(m,0x694f3d,0x0u,0x4u);
case 0x694f3e:
// guest 0x694f3e size=1 ops=4 kind=native
op_POP_14fcfe732448b21f(m,0x694f3e,0x0u,0x4u);
case 0x694f3f:
// guest 0x694f3f size=5 ops=1 kind=native
op_MOV_89ffe8f6a817ff77(m,0x694f3f,0xa74b1cu);
case 0x694f44:
// guest 0x694f44 size=5 ops=1 kind=native
op_MOV_89ffe8f6a817ff77(m,0x694f44,0xa74b20u);
case 0x694f49:
// guest 0x694f49 size=6 ops=4 kind=service
local_call(m,0x694f49,Service::get_fmode);
case 0x694f4f:
// guest 0x694f4f size=6 ops=1 kind=native
op_MOV_4b4fc91b977cffc9(m,0x694f4f,0xa6b430u);
case 0x694f55:
// guest 0x694f55 size=2 ops=2 kind=native
op_MOV_fb0ef2cb6eb4788a(m,0x694f55);
case 0x694f57:
// guest 0x694f57 size=6 ops=4 kind=service
local_call(m,0x694f57,Service::get_commode);
case 0x694f5d:
// guest 0x694f5d size=6 ops=1 kind=native
op_MOV_4b4fc91b977cffc9(m,0x694f5d,0xa6b42cu);
case 0x694f63:
// guest 0x694f63 size=2 ops=2 kind=native
op_MOV_fb0ef2cb6eb4788a(m,0x694f63);
case 0x694f65:
// guest 0x694f65 size=5 ops=1 kind=stop
return stop(0x694f65,"MOV","import-value:MSVCR80.dll!_adjust_fdiv"); // [["COPY",["register",0,4],[["ram",9061672,4]]]]
case 0x694f6a:
// guest 0x694f6a size=2 ops=2 kind=native
op_MOV_2bde750c18ee4521(m,0x694f6a);
case 0x694f6c:
// guest 0x694f6c size=5 ops=1 kind=native
op_MOV_89ffe8f6a817ff77(m,0x694f6c,0xa74b0cu);
case 0x694f71:
// guest 0x694f71 size=5 ops=3 kind=call
return call(m,0x694ec8,0x694f71,0x6955fe,0x694f76);
case 0x694f76:
// guest 0x694f76 size=5 ops=3 kind=call
return call(m,0x694ec8,0x694f76,0x695763,0x694f7b);
case 0x694f7b:
// guest 0x694f7b size=7 ops=10 kind=native
op_CMP_d2347c5c0198c15e(m,0x694f7b,0xa141bcu,0x0u,0xffu,0x1u);
case 0x694f82:
// guest 0x694f82 size=2 ops=2 kind=branch
return branch(0x694ec8,0x694f90,0x694f84,op_JNZ_5ccbdc67fb56dacb(m,0x694f82));
case 0x694f84:
// guest 0x694f84 size=5 ops=3 kind=native
op_PUSH_d0c2eb326264bb66(m,0x694f84,0x695763u,0x4u);
case 0x694f89:
// guest 0x694f89 size=6 ops=4 kind=stop
return stop(0x694f89,"CALL","import:MSVCR80.dll!__setusermatherr"); // [["COPY",["unique",388864,4],[["ram",9061676,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6901647,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x694f8f:
// guest 0x694f8f size=1 ops=4 kind=native
op_POP_14fcfe732448b21f(m,0x694f8f,0x0u,0x4u);
case 0x694f90:
// guest 0x694f90 size=5 ops=3 kind=call
return call(m,0x694ec8,0x694f90,0x69573a,0x694f95);
case 0x694f95:
// guest 0x694f95 size=7 ops=10 kind=native
op_CMP_180e3787c0755f04(m,0x694f95,0xa141b8u,0xffffffffu,0x0u,0xffu,0x1u);
case 0x694f9c:
// guest 0x694f9c size=2 ops=2 kind=branch
return branch(0x694ec8,0x694fa7,0x694f9e,op_JNZ_5ccbdc67fb56dacb(m,0x694f9c));
case 0x694f9e:
// guest 0x694f9e size=2 ops=3 kind=native
op_PUSH_28a7df0b9706372b(m,0x694f9e,0xffffffffu,0x4u);
case 0x694fa0:
// guest 0x694fa0 size=6 ops=4 kind=stop
return stop(0x694fa0,"CALL","import:MSVCR80.dll!_configthreadlocale"); // [["COPY",["unique",388864,4],[["ram",9061680,4]]],["INT_SUB",["register",16,4],[["register",16,4],["const",4,4]]],["STORE",null,[["space","ram",0],["register",16,4],["const",6901670,4]]],["CALLIND",null,[["unique",388864,4]]]]
case 0x694fa6:
// guest 0x694fa6 size=1 ops=4 kind=native
op_POP_14fcfe732448b21f(m,0x694fa6,0x0u,0x4u);
case 0x694fa7:
// guest 0x694fa7 size=2 ops=9 kind=native
op_XOR_a1786c1f35b9aef4(m,0x694fa7,0x0u,0xffu,0x1u);
case 0x694fa9:
// guest 0x694fa9 size=1 ops=3 kind=ret
return ret(m,0x694fa9,1,0);
default: return stop(pc,"dispatch","unaligned instruction");
}
}
}
#include "header_access.hpp"
namespace whole {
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
namespace whole {
void op_MOV_214acb69ba22a3b2(Client& m,u32 pc,Word p0) {
    HeaderStep s(m,pc,5);
    s.put(0,4,s.load(p0,4));
    s.retire();
}
void op_MOV_2bde750c18ee4521(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
    s.put(0,4,t0);
    s.retire();
}
void op_PUSH_28a7df0b9706372b(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=p0;
    s.put(16,4,sub(s.reg(16,4),p1,32));
    s.store(s.reg(16,4),4,t0);
    s.retire();
}
}
#include "header_access.hpp"
namespace whole {
void op_CMP_4a2da3bfc1b065b9(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    HeaderStep s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    [[maybe_unused]] const Word t2=t1;
    s.set_flag(512,less(t2,s.reg(4,4),32));
    s.set_flag(516,((t2^s.reg(4,4)^(t2-s.reg(4,4)))>>4)&1);
    s.set_flag(523,sborrow(t2,s.reg(4,4),32));
    [[maybe_unused]] const Word t5=sub(t2,s.reg(4,4),32);
    s.set_flag(519,sless(t5,p1,32));
    s.set_flag(518,equal(t5,p1,32));
    [[maybe_unused]] const Word t8=bit_and(t5,p2,32);
    [[maybe_unused]] const Word t9=popcount(t8,32);
    [[maybe_unused]] const Word t10=bit_and(t9,p3,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
void op_MOV_4b4fc91b977cffc9(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    s.put(4,4,s.load(p0,4));
    s.retire();
}
void op_SETNZ_4ec6c5ddd01d0ec7(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=bool_negate(s.flag(518));
    s.put(4,1,t0);
    s.retire();
}
}
#include "header_access.hpp"
namespace whole {
bool op_JNZ_5ccbdc67fb56dacb(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=bool_negate(s.flag(518));
    const bool taken=t0!=0;
    s.retire();
    return taken;
}
}
#include "header_access.hpp"
namespace whole {
void op_MOVZX_6e70022a83e709c0(Client& m,u32 pc,Word p0) {
    HeaderStep s(m,pc,7);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,2);
    s.put(4,4,zext(t1,16,32));
    s.retire();
}
}
#include "header_access.hpp"
namespace whole {
void op_CMP_717ca8d516f3332b(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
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
bool op_JMP_7ecfd8300118249e(Client& m,u32 pc) {
    Step s(m,pc,2);
    s.retire();
    return true;
}
}
#include "header_access.hpp"
namespace whole {
void op_CMP_874a63d45338762b(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    HeaderStep s(m,pc,9);
    [[maybe_unused]] const Word t0=s.load(p0,2);
    s.set_flag(512,less(t0,p1,16));
    s.set_flag(516,((t0^p1^(t0-p1))>>4)&1);
    s.set_flag(523,sborrow(t0,p1,16));
    [[maybe_unused]] const Word t3=sub(t0,p1,16);
    s.set_flag(519,sless(t3,p2,16));
    s.set_flag(518,equal(t3,p2,16));
    [[maybe_unused]] const Word t6=bit_and(t3,p3,16);
    [[maybe_unused]] const Word t7=popcount(t6,16);
    [[maybe_unused]] const Word t8=bit_and(t7,p4,8);
    s.set_flag(514,equal(t8,p2,8));
    s.retire();
}
void op_MOV_89ffe8f6a817ff77(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    s.store(p0,4,s.reg(0,4));
    s.retire();
}
}
#include "header_access.hpp"
namespace whole {
void op_XOR_a1786c1f35b9aef4(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(0,4,bit_xor(s.reg(0,4),s.reg(0,4),32));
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
namespace whole {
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
bool op_JBE_b967ebb4b5b89628(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
    const bool taken=t0!=0;
    s.retire();
    return taken;
}
}
#include "header_access.hpp"
namespace whole {
void op_CMP_c8a52f0324c76173(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    HeaderStep s(m,pc,7);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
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
void op_CMP_cba6a49037e4b53f(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    HeaderStep s(m,pc,10);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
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
void op_XOR_c5176759f2eca16e(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(4,4,bit_xor(s.reg(4,4),s.reg(4,4),32));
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
namespace whole {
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
void op_PUSH_d0c2eb326264bb66(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=p0;
    s.put(16,4,sub(s.reg(16,4),p1,32));
    s.store(s.reg(16,4),4,t0);
    s.retire();
}
}
#include "header_access.hpp"
namespace whole {
bool op_JZ_e0d8aa90cf1c04fd(Client& m,u32 pc) {
    Step s(m,pc,2);
    const bool taken=s.flag(518)!=0;
    s.retire();
    return taken;
}
void op_MOV_e18d9355bf5c3d7b(Client& m,u32 pc) {
    Step s(m,pc,2);
    s.put(0,4,s.reg(4,4));
    s.retire();
}
}
#include "header_access.hpp"
namespace whole {
void op_CMP_fd4ea48dc95cc6ea(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    [[maybe_unused]] const Word t2=t1;
    s.set_flag(512,less(t2,s.reg(4,4),32));
    s.set_flag(516,((t2^s.reg(4,4)^(t2-s.reg(4,4)))>>4)&1);
    s.set_flag(523,sborrow(t2,s.reg(4,4),32));
    [[maybe_unused]] const Word t5=sub(t2,s.reg(4,4),32);
    s.set_flag(519,sless(t5,p1,32));
    s.set_flag(518,equal(t5,p1,32));
    [[maybe_unused]] const Word t8=bit_and(t5,p2,32);
    [[maybe_unused]] const Word t9=popcount(t8,32);
    [[maybe_unused]] const Word t10=bit_and(t9,p3,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
void op_MOV_fb0ef2cb6eb4788a(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(4,4);
    s.store(s.reg(0,4),4,t0);
    s.retire();
}
}
