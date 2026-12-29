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
void op_ADC_a4bd5bf9186c851f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    carry_mem<Carry::add,4>(s,u32(s.reg(0,4)+p0),s.reg(24,4));
    s.retire();
}
void op_ADC_ae1ed2789cdcacf5(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    carry_mem<Carry::add,4>(s,u32(s.reg(16,4)+p0),s.reg(28,4));
    s.retire();
}
void op_ADC_afb3d09a93c7cc09(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    carry_reg<Carry::add,4>(s,8,s.load(u32(s.reg(0,4)+p0),4));
    s.retire();
}
void op_ADDSS_a035227097dda72c(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    sse32::mem(m,s,pc,sse32::Op::add,7,u32(p0+s.reg(16,4)));
}
void op_ADDSS_a302b01552c9b338(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::add,1,2);
}
void op_ADDSS_a350134141ca468c(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    sse32::mem(m,s,pc,sse32::Op::add,2,u32(p0+s.reg(16,4)));
}
void op_ADDSS_a3f3840c6d35df6e(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::add,4,2);
}
void op_ADDSS_a5112002879f4e09(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    sse32::mem(m,s,pc,sse32::Op::add,7,u32(p0));
}
void op_ADDSS_a7147adacf393b5f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    sse32::mem(m,s,pc,sse32::Op::add,6,u32(p0+s.reg(16,4)));
}
void op_ADDSS_a767bf444c11b564(Client& m,u32 pc,Word p0) {
    Step s(m,pc,9);
    sse32::mem(m,s,pc,sse32::Op::add,7,u32(p0+s.reg(16,4)));
}
void op_ADDSS_a81d140e7edeb50b(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    sse32::mem(m,s,pc,sse32::Op::add,3,u32(p0));
}
void op_ADDSS_a88607b6068489c1(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::add,5,1);
}
void op_ADDSS_a93826b6452794ba(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::add,4,3);
}
void op_ADDSS_a9f22080130d2497(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    sse32::mem(m,s,pc,sse32::Op::add,4,u32(p0+s.reg(24,4)));
}
void op_ADDSS_aa69d12859bc6c3e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    sse32::mem(m,s,pc,sse32::Op::add,1,u32(p0+s.reg(12,4)));
}
void op_ADDSS_addf82373b92a7c6(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    sse32::mem(m,s,pc,sse32::Op::add,2,u32(p0+s.reg(8,4)));
}
void op_ADDSS_aecd9507bfc49bc9(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::add,7,2);
}
void op_ADDSS_aecdeadb14cf7f69(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::add,0,6);
}
void op_ADD_a0b605c98952a32d(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(0,4),1);
    s.set_flag(512,carry(t0,p0,8));
    s.set_flag(516,((t0^p0^(t0+p0))>>4)&1);
    s.set_flag(523,scarry(t0,p0,8));
    [[maybe_unused]] const Word t3=add(t0,p0,8);
    s.store(s.reg(0,4),1,t3);
    [[maybe_unused]] const Word t5=s.load(s.reg(0,4),1);
    s.set_flag(519,sless(t5,p1,8));
    s.set_flag(518,equal(t5,p1,8));
    [[maybe_unused]] const Word t8=bit_and(t5,p2,8);
    [[maybe_unused]] const Word t9=popcount(t8,8);
    [[maybe_unused]] const Word t10=bit_and(t9,p0,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
void op_ADD_a19028c66423a921(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.set_flag(512,carry(s.reg(4,4),t1,32));
    s.set_flag(516,((s.reg(4,4)^t1^(s.reg(4,4)+t1))>>4)&1);
    s.set_flag(523,scarry(s.reg(4,4),t1,32));
    s.put(4,4,add(s.reg(4,4),t1,32));
    s.set_flag(519,sless(s.reg(4,4),p1,32));
    s.set_flag(518,equal(s.reg(4,4),p1,32));
    [[maybe_unused]] const Word t7=bit_and(s.reg(4,4),p2,32);
    [[maybe_unused]] const Word t8=popcount(t7,32);
    [[maybe_unused]] const Word t9=bit_and(t8,p3,8);
    s.set_flag(514,equal(t9,p1,8));
    s.retire();
}
void op_ADD_a1f07923cea1033a(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    s.set_flag(512,carry(s.reg(0,2),s.reg(12,2),16));
    s.set_flag(516,((s.reg(0,2)^s.reg(12,2)^(s.reg(0,2)+s.reg(12,2)))>>4)&1);
    s.set_flag(523,scarry(s.reg(0,2),s.reg(12,2),16));
    s.put(0,2,add(s.reg(0,2),s.reg(12,2),16));
    s.set_flag(519,sless(s.reg(0,2),p0,16));
    s.set_flag(518,equal(s.reg(0,2),p0,16));
    [[maybe_unused]] const Word t5=bit_and(s.reg(0,2),p1,16);
    [[maybe_unused]] const Word t6=popcount(t5,16);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.retire();
}
void op_ADD_a26e71e432899b36(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(20,4),4);
    s.set_flag(512,carry(t0,s.reg(0,4),32));
    s.set_flag(516,((t0^s.reg(0,4)^(t0+s.reg(0,4)))>>4)&1);
    s.set_flag(523,scarry(t0,s.reg(0,4),32));
    [[maybe_unused]] const Word t3=add(t0,s.reg(0,4),32);
    s.store(s.reg(20,4),4,t3);
    [[maybe_unused]] const Word t5=s.load(s.reg(20,4),4);
    s.set_flag(519,sless(t5,p0,32));
    s.set_flag(518,equal(t5,p0,32));
    [[maybe_unused]] const Word t8=bit_and(t5,p1,32);
    [[maybe_unused]] const Word t9=popcount(t8,32);
    [[maybe_unused]] const Word t10=bit_and(t9,p2,8);
    s.set_flag(514,equal(t10,p0,8));
    s.retire();
}
void op_ADD_a301bb7254003a63(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.set_flag(512,carry(s.reg(0,4),t1,32));
    s.set_flag(516,((s.reg(0,4)^t1^(s.reg(0,4)+t1))>>4)&1);
    s.set_flag(523,scarry(s.reg(0,4),t1,32));
    s.put(0,4,add(s.reg(0,4),t1,32));
    s.set_flag(519,sless(s.reg(0,4),p1,32));
    s.set_flag(518,equal(s.reg(0,4),p1,32));
    [[maybe_unused]] const Word t7=bit_and(s.reg(0,4),p2,32);
    [[maybe_unused]] const Word t8=popcount(t7,32);
    [[maybe_unused]] const Word t9=bit_and(t8,p3,8);
    s.set_flag(514,equal(t9,p1,8));
    s.retire();
}
void op_ADD_a48584c5e0a97653(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.set_flag(512,carry(t1,s.reg(0,4),32));
    s.set_flag(516,((t1^s.reg(0,4)^(t1+s.reg(0,4)))>>4)&1);
    s.set_flag(523,scarry(t1,s.reg(0,4),32));
    [[maybe_unused]] const Word t4=add(t1,s.reg(0,4),32);
    s.store(t0,4,t4);
    [[maybe_unused]] const Word t6=s.load(t0,4);
    s.set_flag(519,sless(t6,p1,32));
    s.set_flag(518,equal(t6,p1,32));
    [[maybe_unused]] const Word t9=bit_and(t6,p2,32);
    [[maybe_unused]] const Word t10=popcount(t9,32);
    [[maybe_unused]] const Word t11=bit_and(t10,p3,8);
    s.set_flag(514,equal(t11,p1,8));
    s.retire();
}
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
void op_ADD_a7300dad02becbf2(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4,Word p5) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,2);
    s.set_flag(512,carry(t3,p2,16));
    s.set_flag(516,((t3^p2^(t3+p2))>>4)&1);
    s.set_flag(523,scarry(t3,p2,16));
    [[maybe_unused]] const Word t6=add(t3,p2,16);
    s.store(t2,2,t6);
    [[maybe_unused]] const Word t8=s.load(t2,2);
    s.set_flag(519,sless(t8,p3,16));
    s.set_flag(518,equal(t8,p3,16));
    [[maybe_unused]] const Word t11=bit_and(t8,p4,16);
    [[maybe_unused]] const Word t12=popcount(t11,16);
    [[maybe_unused]] const Word t13=bit_and(t12,p5,8);
    s.set_flag(514,equal(t13,p3,8));
    s.retire();
}
void op_ADD_a7ae8f73bfb1c7ac(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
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
void op_ADD_a7b3d58d4c98efc7(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.set_flag(512,carry(t1,s.reg(20,4),32));
    s.set_flag(516,((t1^s.reg(20,4)^(t1+s.reg(20,4)))>>4)&1);
    s.set_flag(523,scarry(t1,s.reg(20,4),32));
    [[maybe_unused]] const Word t4=add(t1,s.reg(20,4),32);
    s.store(t0,4,t4);
    [[maybe_unused]] const Word t6=s.load(t0,4);
    s.set_flag(519,sless(t6,p1,32));
    s.set_flag(518,equal(t6,p1,32));
    [[maybe_unused]] const Word t9=bit_and(t6,p2,32);
    [[maybe_unused]] const Word t10=popcount(t9,32);
    [[maybe_unused]] const Word t11=bit_and(t10,p3,8);
    s.set_flag(514,equal(t11,p1,8));
    s.retire();
}
void op_ADD_a7ce86157fe51940(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.set_flag(512,carry(s.reg(12,4),t1,32));
    s.set_flag(516,((s.reg(12,4)^t1^(s.reg(12,4)+t1))>>4)&1);
    s.set_flag(523,scarry(s.reg(12,4),t1,32));
    s.put(12,4,add(s.reg(12,4),t1,32));
    s.set_flag(519,sless(s.reg(12,4),p1,32));
    s.set_flag(518,equal(s.reg(12,4),p1,32));
    [[maybe_unused]] const Word t7=bit_and(s.reg(12,4),p2,32);
    [[maybe_unused]] const Word t8=popcount(t7,32);
    [[maybe_unused]] const Word t9=bit_and(t8,p3,8);
    s.set_flag(514,equal(t9,p1,8));
    s.retire();
}
void op_ADD_a8b7afd1be518c8e(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    s.set_flag(512,carry(s.reg(8,1),p0,8));
    s.set_flag(516,((s.reg(8,1)^p0^(s.reg(8,1)+p0))>>4)&1);
    s.set_flag(523,scarry(s.reg(8,1),p0,8));
    s.put(8,1,add(s.reg(8,1),p0,8));
    s.set_flag(519,sless(s.reg(8,1),p1,8));
    s.set_flag(518,equal(s.reg(8,1),p1,8));
    [[maybe_unused]] const Word t5=bit_and(s.reg(8,1),p2,8);
    [[maybe_unused]] const Word t6=popcount(t5,8);
    [[maybe_unused]] const Word t7=bit_and(t6,p3,8);
    s.set_flag(514,equal(t7,p1,8));
    s.retire();
}
void op_ADD_aaab50af3e04915b(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,8);
    [[maybe_unused]] const Word t0=add(p0,s.reg(20,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,2);
    s.set_flag(512,carry(t3,s.reg(12,2),16));
    s.set_flag(516,((t3^s.reg(12,2)^(t3+s.reg(12,2)))>>4)&1);
    s.set_flag(523,scarry(t3,s.reg(12,2),16));
    [[maybe_unused]] const Word t6=add(t3,s.reg(12,2),16);
    s.store(t2,2,t6);
    [[maybe_unused]] const Word t8=s.load(t2,2);
    s.set_flag(519,sless(t8,p2,16));
    s.set_flag(518,equal(t8,p2,16));
    [[maybe_unused]] const Word t11=bit_and(t8,p3,16);
    [[maybe_unused]] const Word t12=popcount(t11,16);
    [[maybe_unused]] const Word t13=bit_and(t12,p4,8);
    s.set_flag(514,equal(t13,p2,8));
    s.retire();
}
void op_ADD_aae6b2279013a49f(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.set_flag(512,carry(t1,s.reg(8,4),32));
    s.set_flag(516,((t1^s.reg(8,4)^(t1+s.reg(8,4)))>>4)&1);
    s.set_flag(523,scarry(t1,s.reg(8,4),32));
    [[maybe_unused]] const Word t4=add(t1,s.reg(8,4),32);
    s.store(t0,4,t4);
    [[maybe_unused]] const Word t6=s.load(t0,4);
    s.set_flag(519,sless(t6,p1,32));
    s.set_flag(518,equal(t6,p1,32));
    [[maybe_unused]] const Word t9=bit_and(t6,p2,32);
    [[maybe_unused]] const Word t10=popcount(t9,32);
    [[maybe_unused]] const Word t11=bit_and(t10,p3,8);
    s.set_flag(514,equal(t11,p1,8));
    s.retire();
}
void op_ADD_ab13ff8523383564(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,carry(s.reg(12,4),s.reg(24,4),32));
    s.set_flag(516,((s.reg(12,4)^s.reg(24,4)^(s.reg(12,4)+s.reg(24,4)))>>4)&1);
    s.set_flag(523,scarry(s.reg(12,4),s.reg(24,4),32));
    s.put(12,4,add(s.reg(12,4),s.reg(24,4),32));
    s.set_flag(519,sless(s.reg(12,4),p0,32));
    s.set_flag(518,equal(s.reg(12,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(12,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.retire();
}
void op_ADD_abd86cef6e792981(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.set_flag(512,carry(t1,s.reg(24,4),32));
    s.set_flag(516,((t1^s.reg(24,4)^(t1+s.reg(24,4)))>>4)&1);
    s.set_flag(523,scarry(t1,s.reg(24,4),32));
    [[maybe_unused]] const Word t4=add(t1,s.reg(24,4),32);
    s.store(t0,4,t4);
    [[maybe_unused]] const Word t6=s.load(t0,4);
    s.set_flag(519,sless(t6,p1,32));
    s.set_flag(518,equal(t6,p1,32));
    [[maybe_unused]] const Word t9=bit_and(t6,p2,32);
    [[maybe_unused]] const Word t10=popcount(t9,32);
    [[maybe_unused]] const Word t11=bit_and(t10,p3,8);
    s.set_flag(514,equal(t11,p1,8));
    s.retire();
}
void op_ADD_ad37b6910e2fc4e3(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.set_flag(512,carry(t1,s.reg(0,4),32));
    s.set_flag(516,((t1^s.reg(0,4)^(t1+s.reg(0,4)))>>4)&1);
    s.set_flag(523,scarry(t1,s.reg(0,4),32));
    [[maybe_unused]] const Word t4=add(t1,s.reg(0,4),32);
    s.store(t0,4,t4);
    [[maybe_unused]] const Word t6=s.load(t0,4);
    s.set_flag(519,sless(t6,p1,32));
    s.set_flag(518,equal(t6,p1,32));
    [[maybe_unused]] const Word t9=bit_and(t6,p2,32);
    [[maybe_unused]] const Word t10=popcount(t9,32);
    [[maybe_unused]] const Word t11=bit_and(t10,p3,8);
    s.set_flag(514,equal(t11,p1,8));
    s.retire();
}
void op_ADD_ad47526d4fc2df7c(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.set_flag(512,carry(t1,s.reg(28,4),32));
    s.set_flag(516,((t1^s.reg(28,4)^(t1+s.reg(28,4)))>>4)&1);
    s.set_flag(523,scarry(t1,s.reg(28,4),32));
    [[maybe_unused]] const Word t4=add(t1,s.reg(28,4),32);
    s.store(t0,4,t4);
    [[maybe_unused]] const Word t6=s.load(t0,4);
    s.set_flag(519,sless(t6,p1,32));
    s.set_flag(518,equal(t6,p1,32));
    [[maybe_unused]] const Word t9=bit_and(t6,p2,32);
    [[maybe_unused]] const Word t10=popcount(t9,32);
    [[maybe_unused]] const Word t11=bit_and(t10,p3,8);
    s.set_flag(514,equal(t11,p1,8));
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
void op_ADD_ae48a77c54f2f392(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,carry(s.reg(8,4),s.reg(28,4),32));
    s.set_flag(516,((s.reg(8,4)^s.reg(28,4)^(s.reg(8,4)+s.reg(28,4)))>>4)&1);
    s.set_flag(523,scarry(s.reg(8,4),s.reg(28,4),32));
    s.put(8,4,add(s.reg(8,4),s.reg(28,4),32));
    s.set_flag(519,sless(s.reg(8,4),p0,32));
    s.set_flag(518,equal(s.reg(8,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.retire();
}
void op_ADD_aeb7d115e0657359(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.set_flag(512,carry(t1,s.reg(4,4),32));
    s.set_flag(516,((t1^s.reg(4,4)^(t1+s.reg(4,4)))>>4)&1);
    s.set_flag(523,scarry(t1,s.reg(4,4),32));
    [[maybe_unused]] const Word t4=add(t1,s.reg(4,4),32);
    s.store(t0,4,t4);
    [[maybe_unused]] const Word t6=s.load(t0,4);
    s.set_flag(519,sless(t6,p1,32));
    s.set_flag(518,equal(t6,p1,32));
    [[maybe_unused]] const Word t9=bit_and(t6,p2,32);
    [[maybe_unused]] const Word t10=popcount(t9,32);
    [[maybe_unused]] const Word t11=bit_and(t10,p3,8);
    s.set_flag(514,equal(t11,p1,8));
    s.retire();
}
void op_ADD_afa4f7f359fe63ab(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.set_flag(512,carry(s.reg(28,4),t1,32));
    s.set_flag(516,((s.reg(28,4)^t1^(s.reg(28,4)+t1))>>4)&1);
    s.set_flag(523,scarry(s.reg(28,4),t1,32));
    s.put(28,4,add(s.reg(28,4),t1,32));
    s.set_flag(519,sless(s.reg(28,4),p1,32));
    s.set_flag(518,equal(s.reg(28,4),p1,32));
    [[maybe_unused]] const Word t7=bit_and(s.reg(28,4),p2,32);
    [[maybe_unused]] const Word t8=popcount(t7,32);
    [[maybe_unused]] const Word t9=bit_and(t8,p3,8);
    s.set_flag(514,equal(t9,p1,8));
    s.retire();
}
void op_AND_a49a72f8417717f9(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(24,4,bit_and(s.reg(24,4),s.reg(28,4),32));
    s.set_flag(519,sless(s.reg(24,4),p0,32));
    s.set_flag(518,equal(s.reg(24,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(24,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_AND_a4f7aa19217d8bc5(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(8,4,bit_and(s.reg(8,4),s.reg(4,4),32));
    s.set_flag(519,sless(s.reg(8,4),p0,32));
    s.set_flag(518,equal(s.reg(8,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_AND_a556c62b2ea4c208(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(20,4,bit_and(s.reg(20,4),s.reg(0,4),32));
    s.set_flag(519,sless(s.reg(20,4),p0,32));
    s.set_flag(518,equal(s.reg(20,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_AND_a7c73877dec1fb47(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    s.set_flag(512,p1);
    s.set_flag(523,p1);
    [[maybe_unused]] const Word t3=s.load(t0,4);
    s.put(24,4,bit_and(s.reg(24,4),t3,32));
    s.set_flag(519,sless(s.reg(24,4),p1,32));
    s.set_flag(518,equal(s.reg(24,4),p1,32));
    [[maybe_unused]] const Word t7=bit_and(s.reg(24,4),p2,32);
    [[maybe_unused]] const Word t8=popcount(t7,32);
    [[maybe_unused]] const Word t9=bit_and(t8,p3,8);
    s.set_flag(514,equal(t9,p1,8));
    s.invalidate(516);
    s.retire();
}
void op_AND_a8e2dd71ad7a5089(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    [[maybe_unused]] const Word t2=s.load(s.reg(8,4),4);
    [[maybe_unused]] const Word t3=bit_and(t2,s.reg(28,4),32);
    s.store(s.reg(8,4),4,t3);
    [[maybe_unused]] const Word t5=s.load(s.reg(8,4),4);
    s.set_flag(519,sless(t5,p0,32));
    s.set_flag(518,equal(t5,p0,32));
    [[maybe_unused]] const Word t8=bit_and(t5,p1,32);
    [[maybe_unused]] const Word t9=popcount(t8,32);
    [[maybe_unused]] const Word t10=bit_and(t9,p2,8);
    s.set_flag(514,equal(t10,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_AND_a8ec509082422af2(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(8,4,bit_and(s.reg(8,4),s.reg(0,4),32));
    s.set_flag(519,sless(s.reg(8,4),p0,32));
    s.set_flag(518,equal(s.reg(8,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_AND_a9f0f7e2bee5e73f(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    [[maybe_unused]] const Word t2=s.load(s.reg(16,4),4);
    s.put(0,4,bit_and(s.reg(0,4),t2,32));
    s.set_flag(519,sless(s.reg(0,4),p0,32));
    s.set_flag(518,equal(s.reg(0,4),p0,32));
    [[maybe_unused]] const Word t6=bit_and(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t7=popcount(t6,32);
    [[maybe_unused]] const Word t8=bit_and(t7,p2,8);
    s.set_flag(514,equal(t8,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_AND_ae22d57f00e2d77c(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(12,1,bit_and(s.reg(12,1),s.reg(0,1),8));
    s.set_flag(519,sless(s.reg(12,1),p0,8));
    s.set_flag(518,equal(s.reg(12,1),p0,8));
    [[maybe_unused]] const Word t5=bit_and(s.reg(12,1),p1,8);
    [[maybe_unused]] const Word t6=popcount(t5,8);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_AND_aff6ec864cbe53ce(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    s.set_flag(512,p1);
    s.set_flag(523,p1);
    [[maybe_unused]] const Word t3=s.load(t0,4);
    s.put(4,4,bit_and(s.reg(4,4),t3,32));
    s.set_flag(519,sless(s.reg(4,4),p1,32));
    s.set_flag(518,equal(s.reg(4,4),p1,32));
    [[maybe_unused]] const Word t7=bit_and(s.reg(4,4),p2,32);
    [[maybe_unused]] const Word t8=popcount(t7,32);
    [[maybe_unused]] const Word t9=bit_and(t8,p3,8);
    s.set_flag(514,equal(t9,p1,8));
    s.invalidate(516);
    s.retire();
}
void op_CMOVG_ac6f0337af9408f6(Client& m,u32 pc) {
    Step s(m,pc,3);
    cmov_reg<Cmov::g,8,4>(s);
    s.retire();
}
void op_CMOVZ_ae61fac8d76b7d89(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    cmov_mem_z<4>(s,p0);
    s.retire();
}
void op_CMP_a094cd050aa15a03(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,2);
    [[maybe_unused]] const Word t2=t1;
    s.set_flag(512,less(t2,p1,16));
    s.set_flag(516,((t2^p1^(t2-p1))>>4)&1);
    s.set_flag(523,sborrow(t2,p1,16));
    [[maybe_unused]] const Word t5=sub(t2,p1,16);
    s.set_flag(519,sless(t5,p2,16));
    s.set_flag(518,equal(t5,p2,16));
    [[maybe_unused]] const Word t8=bit_and(t5,p3,16);
    [[maybe_unused]] const Word t9=popcount(t8,16);
    [[maybe_unused]] const Word t10=bit_and(t9,p4,8);
    s.set_flag(514,equal(t10,p2,8));
    s.retire();
}
void op_CMP_a0ba86e4da4003f5(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,2);
    [[maybe_unused]] const Word t2=t1;
    s.set_flag(512,less(s.reg(8,2),t2,16));
    s.set_flag(516,((s.reg(8,2)^t2^(s.reg(8,2)-t2))>>4)&1);
    s.set_flag(523,sborrow(s.reg(8,2),t2,16));
    [[maybe_unused]] const Word t5=sub(s.reg(8,2),t2,16);
    s.set_flag(519,sless(t5,p1,16));
    s.set_flag(518,equal(t5,p1,16));
    [[maybe_unused]] const Word t8=bit_and(t5,p2,16);
    [[maybe_unused]] const Word t9=popcount(t8,16);
    [[maybe_unused]] const Word t10=bit_and(t9,p3,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
void op_CMP_a11b79449bb5b591(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,2);
    [[maybe_unused]] const Word t2=t1;
    s.set_flag(512,less(s.reg(8,2),t2,16));
    s.set_flag(516,((s.reg(8,2)^t2^(s.reg(8,2)-t2))>>4)&1);
    s.set_flag(523,sborrow(s.reg(8,2),t2,16));
    [[maybe_unused]] const Word t5=sub(s.reg(8,2),t2,16);
    s.set_flag(519,sless(t5,p1,16));
    s.set_flag(518,equal(t5,p1,16));
    [[maybe_unused]] const Word t8=bit_and(t5,p2,16);
    [[maybe_unused]] const Word t9=popcount(t8,16);
    [[maybe_unused]] const Word t10=bit_and(t9,p3,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
void op_CMP_a1936fa57902e69b(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(8,1);
    s.set_flag(512,less(s.reg(0,1),t0,8));
    s.set_flag(516,((s.reg(0,1)^t0^(s.reg(0,1)-t0))>>4)&1);
    s.set_flag(523,sborrow(s.reg(0,1),t0,8));
    [[maybe_unused]] const Word t3=sub(s.reg(0,1),t0,8);
    s.set_flag(519,sless(t3,p0,8));
    s.set_flag(518,equal(t3,p0,8));
    [[maybe_unused]] const Word t6=bit_and(t3,p1,8);
    [[maybe_unused]] const Word t7=popcount(t6,8);
    [[maybe_unused]] const Word t8=bit_and(t7,p2,8);
    s.set_flag(514,equal(t8,p0,8));
    s.retire();
}
void op_CMP_a1feb193235ae542(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    [[maybe_unused]] const Word t3=t2;
    s.set_flag(512,less(s.reg(0,4),t3,32));
    s.set_flag(516,((s.reg(0,4)^t3^(s.reg(0,4)-t3))>>4)&1);
    s.set_flag(523,sborrow(s.reg(0,4),t3,32));
    [[maybe_unused]] const Word t6=sub(s.reg(0,4),t3,32);
    s.set_flag(519,sless(t6,p1,32));
    s.set_flag(518,equal(t6,p1,32));
    [[maybe_unused]] const Word t9=bit_and(t6,p2,32);
    [[maybe_unused]] const Word t10=popcount(t9,32);
    [[maybe_unused]] const Word t11=bit_and(t10,p3,8);
    s.set_flag(514,equal(t11,p1,8));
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
void op_CMP_a29570935e7fcda6(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=s.load(s.reg(20,4),4);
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
void op_CMP_a2ca0e2f6d764e8a(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(8,4);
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
void op_CMP_a303757e65ee75e0(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    [[maybe_unused]] const Word t2=t1;
    s.set_flag(512,less(s.reg(28,4),t2,32));
    s.set_flag(516,((s.reg(28,4)^t2^(s.reg(28,4)-t2))>>4)&1);
    s.set_flag(523,sborrow(s.reg(28,4),t2,32));
    [[maybe_unused]] const Word t5=sub(s.reg(28,4),t2,32);
    s.set_flag(519,sless(t5,p1,32));
    s.set_flag(518,equal(t5,p1,32));
    [[maybe_unused]] const Word t8=bit_and(t5,p2,32);
    [[maybe_unused]] const Word t9=popcount(t8,32);
    [[maybe_unused]] const Word t10=bit_and(t9,p3,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
void op_CMP_a3461c9ebf9fc540(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(8,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    [[maybe_unused]] const Word t4=t3;
    s.set_flag(512,less(t4,p2,32));
    s.set_flag(516,((t4^p2^(t4-p2))>>4)&1);
    s.set_flag(523,sborrow(t4,p2,32));
    [[maybe_unused]] const Word t7=sub(t4,p2,32);
    s.set_flag(519,sless(t7,p2,32));
    s.set_flag(518,equal(t7,p2,32));
    [[maybe_unused]] const Word t10=bit_and(t7,p3,32);
    [[maybe_unused]] const Word t11=popcount(t10,32);
    [[maybe_unused]] const Word t12=bit_and(t11,p1,8);
    s.set_flag(514,equal(t12,p2,8));
    s.retire();
}
void op_CMP_a38010c13008f682(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    [[maybe_unused]] const Word t2=t1;
    s.set_flag(512,less(s.reg(28,4),t2,32));
    s.set_flag(516,((s.reg(28,4)^t2^(s.reg(28,4)-t2))>>4)&1);
    s.set_flag(523,sborrow(s.reg(28,4),t2,32));
    [[maybe_unused]] const Word t5=sub(s.reg(28,4),t2,32);
    s.set_flag(519,sless(t5,p1,32));
    s.set_flag(518,equal(t5,p1,32));
    [[maybe_unused]] const Word t8=bit_and(t5,p2,32);
    [[maybe_unused]] const Word t9=popcount(t8,32);
    [[maybe_unused]] const Word t10=bit_and(t9,p3,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
void op_CMP_a38d8119ee63f7f7(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(4,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,2);
    [[maybe_unused]] const Word t4=t3;
    s.set_flag(512,less(s.reg(20,2),t4,16));
    s.set_flag(516,((s.reg(20,2)^t4^(s.reg(20,2)-t4))>>4)&1);
    s.set_flag(523,sborrow(s.reg(20,2),t4,16));
    [[maybe_unused]] const Word t7=sub(s.reg(20,2),t4,16);
    s.set_flag(519,sless(t7,p2,16));
    s.set_flag(518,equal(t7,p2,16));
    [[maybe_unused]] const Word t10=bit_and(t7,p3,16);
    [[maybe_unused]] const Word t11=popcount(t10,16);
    [[maybe_unused]] const Word t12=bit_and(t11,p4,8);
    s.set_flag(514,equal(t12,p2,8));
    s.retire();
}
void op_CMP_a3a65fc9ec4fecd3(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.reg(20,2);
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
void op_CMP_a3abd179332be068(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    [[maybe_unused]] const Word t3=t2;
    s.set_flag(512,less(s.reg(28,4),t3,32));
    s.set_flag(516,((s.reg(28,4)^t3^(s.reg(28,4)-t3))>>4)&1);
    s.set_flag(523,sborrow(s.reg(28,4),t3,32));
    [[maybe_unused]] const Word t6=sub(s.reg(28,4),t3,32);
    s.set_flag(519,sless(t6,p2,32));
    s.set_flag(518,equal(t6,p2,32));
    [[maybe_unused]] const Word t9=bit_and(t6,p3,32);
    [[maybe_unused]] const Word t10=popcount(t9,32);
    [[maybe_unused]] const Word t11=bit_and(t10,p4,8);
    s.set_flag(514,equal(t11,p2,8));
    s.retire();
}
void op_CMP_a4008f03ac9cf23c(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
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
void op_CMP_a428d953643b160d(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(12,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,1);
    [[maybe_unused]] const Word t4=t3;
    s.set_flag(512,less(t4,p2,8));
    s.set_flag(516,((t4^p2^(t4-p2))>>4)&1);
    s.set_flag(523,sborrow(t4,p2,8));
    [[maybe_unused]] const Word t7=sub(t4,p2,8);
    s.set_flag(519,sless(t7,p3,8));
    s.set_flag(518,equal(t7,p3,8));
    [[maybe_unused]] const Word t10=bit_and(t7,p2,8);
    [[maybe_unused]] const Word t11=popcount(t10,8);
    [[maybe_unused]] const Word t12=bit_and(t11,p1,8);
    s.set_flag(514,equal(t12,p3,8));
    s.retire();
}
void op_CMP_a45d5934b0e0bd81(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    [[maybe_unused]] const Word t2=t1;
    s.set_flag(512,less(s.reg(4,4),t2,32));
    s.set_flag(516,((s.reg(4,4)^t2^(s.reg(4,4)-t2))>>4)&1);
    s.set_flag(523,sborrow(s.reg(4,4),t2,32));
    [[maybe_unused]] const Word t5=sub(s.reg(4,4),t2,32);
    s.set_flag(519,sless(t5,p1,32));
    s.set_flag(518,equal(t5,p1,32));
    [[maybe_unused]] const Word t8=bit_and(t5,p2,32);
    [[maybe_unused]] const Word t9=popcount(t8,32);
    [[maybe_unused]] const Word t10=bit_and(t9,p3,8);
    s.set_flag(514,equal(t10,p1,8));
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
void op_CMP_a46da3087c3e9d1b(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=s.load(p0,4);
    s.set_flag(512,less(t0,s.reg(24,4),32));
    s.set_flag(516,((t0^s.reg(24,4)^(t0-s.reg(24,4)))>>4)&1);
    s.set_flag(523,sborrow(t0,s.reg(24,4),32));
    [[maybe_unused]] const Word t3=sub(t0,s.reg(24,4),32);
    s.set_flag(519,sless(t3,p1,32));
    s.set_flag(518,equal(t3,p1,32));
    [[maybe_unused]] const Word t6=bit_and(t3,p2,32);
    [[maybe_unused]] const Word t7=popcount(t6,32);
    [[maybe_unused]] const Word t8=bit_and(t7,p3,8);
    s.set_flag(514,equal(t8,p1,8));
    s.retire();
}
void op_CMP_a4831f6bf5598401(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(0,4);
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
void op_CMP_a53f1a68dca1abeb(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(12,4),4);
    [[maybe_unused]] const Word t1=t0;
    s.set_flag(512,less(t1,s.reg(8,4),32));
    s.set_flag(516,((t1^s.reg(8,4)^(t1-s.reg(8,4)))>>4)&1);
    s.set_flag(523,sborrow(t1,s.reg(8,4),32));
    [[maybe_unused]] const Word t4=sub(t1,s.reg(8,4),32);
    s.set_flag(519,sless(t4,p0,32));
    s.set_flag(518,equal(t4,p0,32));
    [[maybe_unused]] const Word t7=bit_and(t4,p1,32);
    [[maybe_unused]] const Word t8=popcount(t7,32);
    [[maybe_unused]] const Word t9=bit_and(t8,p2,8);
    s.set_flag(514,equal(t9,p0,8));
    s.retire();
}
void op_CMP_a567a466b7c1678a(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    [[maybe_unused]] const Word t2=t1;
    s.set_flag(512,less(t2,s.reg(12,1),8));
    s.set_flag(516,((t2^s.reg(12,1)^(t2-s.reg(12,1)))>>4)&1);
    s.set_flag(523,sborrow(t2,s.reg(12,1),8));
    [[maybe_unused]] const Word t5=sub(t2,s.reg(12,1),8);
    s.set_flag(519,sless(t5,p1,8));
    s.set_flag(518,equal(t5,p1,8));
    [[maybe_unused]] const Word t8=bit_and(t5,p2,8);
    [[maybe_unused]] const Word t9=popcount(t8,8);
    [[maybe_unused]] const Word t10=bit_and(t9,p3,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
void op_CMP_a597fc737cf5399f(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(0,4),2);
    [[maybe_unused]] const Word t1=t0;
    s.set_flag(512,less(s.reg(24,2),t1,16));
    s.set_flag(516,((s.reg(24,2)^t1^(s.reg(24,2)-t1))>>4)&1);
    s.set_flag(523,sborrow(s.reg(24,2),t1,16));
    [[maybe_unused]] const Word t4=sub(s.reg(24,2),t1,16);
    s.set_flag(519,sless(t4,p0,16));
    s.set_flag(518,equal(t4,p0,16));
    [[maybe_unused]] const Word t7=bit_and(t4,p1,16);
    [[maybe_unused]] const Word t8=popcount(t7,16);
    [[maybe_unused]] const Word t9=bit_and(t8,p2,8);
    s.set_flag(514,equal(t9,p0,8));
    s.retire();
}
void op_CMP_a5bb7cd7956b194c(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(12,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(24,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,2);
    [[maybe_unused]] const Word t4=t3;
    s.set_flag(512,less(s.reg(0,2),t4,16));
    s.set_flag(516,((s.reg(0,2)^t4^(s.reg(0,2)-t4))>>4)&1);
    s.set_flag(523,sborrow(s.reg(0,2),t4,16));
    [[maybe_unused]] const Word t7=sub(s.reg(0,2),t4,16);
    s.set_flag(519,sless(t7,p2,16));
    s.set_flag(518,equal(t7,p2,16));
    [[maybe_unused]] const Word t10=bit_and(t7,p3,16);
    [[maybe_unused]] const Word t11=popcount(t10,16);
    [[maybe_unused]] const Word t12=bit_and(t11,p4,8);
    s.set_flag(514,equal(t12,p2,8));
    s.retire();
}
void op_CMP_a5c7c3e028caee48(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    [[maybe_unused]] const Word t2=t1;
    s.set_flag(512,less(t2,s.reg(0,4),32));
    s.set_flag(516,((t2^s.reg(0,4)^(t2-s.reg(0,4)))>>4)&1);
    s.set_flag(523,sborrow(t2,s.reg(0,4),32));
    [[maybe_unused]] const Word t5=sub(t2,s.reg(0,4),32);
    s.set_flag(519,sless(t5,p1,32));
    s.set_flag(518,equal(t5,p1,32));
    [[maybe_unused]] const Word t8=bit_and(t5,p2,32);
    [[maybe_unused]] const Word t9=popcount(t8,32);
    [[maybe_unused]] const Word t10=bit_and(t9,p3,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
void op_CMP_a5d8386cd545ef21(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.reg(12,1);
    s.set_flag(512,less(t0,p0,8));
    s.set_flag(516,((t0^p0^(t0-p0))>>4)&1);
    s.set_flag(523,sborrow(t0,p0,8));
    [[maybe_unused]] const Word t3=sub(t0,p0,8);
    s.set_flag(519,sless(t3,p1,8));
    s.set_flag(518,equal(t3,p1,8));
    [[maybe_unused]] const Word t6=bit_and(t3,p0,8);
    [[maybe_unused]] const Word t7=popcount(t6,8);
    [[maybe_unused]] const Word t8=bit_and(t7,p2,8);
    s.set_flag(514,equal(t8,p1,8));
    s.retire();
}
void op_CMP_a5dc3219c408b1e8(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=s.load(s.reg(20,4),4);
    [[maybe_unused]] const Word t1=t0;
    s.set_flag(512,less(t1,p0,32));
    s.set_flag(516,((t1^p0^(t1-p0))>>4)&1);
    s.set_flag(523,sborrow(t1,p0,32));
    [[maybe_unused]] const Word t4=sub(t1,p0,32);
    s.set_flag(519,sless(t4,p1,32));
    s.set_flag(518,equal(t4,p1,32));
    [[maybe_unused]] const Word t7=bit_and(t4,p2,32);
    [[maybe_unused]] const Word t8=popcount(t7,32);
    [[maybe_unused]] const Word t9=bit_and(t8,p0,8);
    s.set_flag(514,equal(t9,p1,8));
    s.retire();
}
void op_CMP_a5f669d2fb4da884(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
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
    [[maybe_unused]] const Word t10=bit_and(t9,p1,8);
    s.set_flag(514,equal(t10,p2,8));
    s.retire();
}
void op_CMP_a620372b8a44ef00(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,1);
    [[maybe_unused]] const Word t3=t2;
    s.set_flag(512,less(t3,s.reg(4,1),8));
    s.set_flag(516,((t3^s.reg(4,1)^(t3-s.reg(4,1)))>>4)&1);
    s.set_flag(523,sborrow(t3,s.reg(4,1),8));
    [[maybe_unused]] const Word t6=sub(t3,s.reg(4,1),8);
    s.set_flag(519,sless(t6,p1,8));
    s.set_flag(518,equal(t6,p1,8));
    [[maybe_unused]] const Word t9=bit_and(t6,p2,8);
    [[maybe_unused]] const Word t10=popcount(t9,8);
    [[maybe_unused]] const Word t11=bit_and(t10,p0,8);
    s.set_flag(514,equal(t11,p1,8));
    s.retire();
}
void op_CMP_a62fbe3e0c9981b4(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(28,4);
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
void op_CMP_a6781830eef87af0(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(8,4),1);
    [[maybe_unused]] const Word t1=t0;
    s.set_flag(512,less(t1,p0,8));
    s.set_flag(516,((t1^p0^(t1-p0))>>4)&1);
    s.set_flag(523,sborrow(t1,p0,8));
    [[maybe_unused]] const Word t4=sub(t1,p0,8);
    s.set_flag(519,sless(t4,p0,8));
    s.set_flag(518,equal(t4,p0,8));
    [[maybe_unused]] const Word t7=bit_and(t4,p1,8);
    [[maybe_unused]] const Word t8=popcount(t7,8);
    [[maybe_unused]] const Word t9=bit_and(t8,p2,8);
    s.set_flag(514,equal(t9,p0,8));
    s.retire();
}
void op_CMP_a6a937d6b36c97d1(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    [[maybe_unused]] const Word t2=t1;
    s.set_flag(512,less(s.reg(4,4),t2,32));
    s.set_flag(516,((s.reg(4,4)^t2^(s.reg(4,4)-t2))>>4)&1);
    s.set_flag(523,sborrow(s.reg(4,4),t2,32));
    [[maybe_unused]] const Word t5=sub(s.reg(4,4),t2,32);
    s.set_flag(519,sless(t5,p1,32));
    s.set_flag(518,equal(t5,p1,32));
    [[maybe_unused]] const Word t8=bit_and(t5,p2,32);
    [[maybe_unused]] const Word t9=popcount(t8,32);
    [[maybe_unused]] const Word t10=bit_and(t9,p3,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
void op_CMP_a7742dace8eb5255(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    [[maybe_unused]] const Word t2=t1;
    s.set_flag(512,less(t2,s.reg(12,4),32));
    s.set_flag(516,((t2^s.reg(12,4)^(t2-s.reg(12,4)))>>4)&1);
    s.set_flag(523,sborrow(t2,s.reg(12,4),32));
    [[maybe_unused]] const Word t5=sub(t2,s.reg(12,4),32);
    s.set_flag(519,sless(t5,p1,32));
    s.set_flag(518,equal(t5,p1,32));
    [[maybe_unused]] const Word t8=bit_and(t5,p2,32);
    [[maybe_unused]] const Word t9=popcount(t8,32);
    [[maybe_unused]] const Word t10=bit_and(t9,p3,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
void op_CMP_a777665d3757540d(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(8,4),4);
    [[maybe_unused]] const Word t1=t0;
    s.set_flag(512,less(t1,p0,32));
    s.set_flag(516,((t1^p0^(t1-p0))>>4)&1);
    s.set_flag(523,sborrow(t1,p0,32));
    [[maybe_unused]] const Word t4=sub(t1,p0,32);
    s.set_flag(519,sless(t4,p1,32));
    s.set_flag(518,equal(t4,p1,32));
    [[maybe_unused]] const Word t7=bit_and(t4,p2,32);
    [[maybe_unused]] const Word t8=popcount(t7,32);
    [[maybe_unused]] const Word t9=bit_and(t8,p3,8);
    s.set_flag(514,equal(t9,p1,8));
    s.retire();
}
void op_CMP_a77ebf19fc3ba2b3(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(4,4),4);
    [[maybe_unused]] const Word t1=t0;
    s.set_flag(512,less(t1,p0,32));
    s.set_flag(516,((t1^p0^(t1-p0))>>4)&1);
    s.set_flag(523,sborrow(t1,p0,32));
    [[maybe_unused]] const Word t4=sub(t1,p0,32);
    s.set_flag(519,sless(t4,p1,32));
    s.set_flag(518,equal(t4,p1,32));
    [[maybe_unused]] const Word t7=bit_and(t4,p2,32);
    [[maybe_unused]] const Word t8=popcount(t7,32);
    [[maybe_unused]] const Word t9=bit_and(t8,p3,8);
    s.set_flag(514,equal(t9,p1,8));
    s.retire();
}
void op_CMP_a81e751a21b7a20f(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    [[maybe_unused]] const Word t2=t1;
    s.set_flag(512,less(s.reg(0,4),t2,32));
    s.set_flag(516,((s.reg(0,4)^t2^(s.reg(0,4)-t2))>>4)&1);
    s.set_flag(523,sborrow(s.reg(0,4),t2,32));
    [[maybe_unused]] const Word t5=sub(s.reg(0,4),t2,32);
    s.set_flag(519,sless(t5,p1,32));
    s.set_flag(518,equal(t5,p1,32));
    [[maybe_unused]] const Word t8=bit_and(t5,p2,32);
    [[maybe_unused]] const Word t9=popcount(t8,32);
    [[maybe_unused]] const Word t10=bit_and(t9,p3,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
void op_CMP_a85fc135f8c914ec(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(12,4),4);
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
void op_CMP_a87bf54d9ed37667(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    [[maybe_unused]] const Word t2=t1;
    s.set_flag(512,less(t2,s.reg(12,4),32));
    s.set_flag(516,((t2^s.reg(12,4)^(t2-s.reg(12,4)))>>4)&1);
    s.set_flag(523,sborrow(t2,s.reg(12,4),32));
    [[maybe_unused]] const Word t5=sub(t2,s.reg(12,4),32);
    s.set_flag(519,sless(t5,p1,32));
    s.set_flag(518,equal(t5,p1,32));
    [[maybe_unused]] const Word t8=bit_and(t5,p2,32);
    [[maybe_unused]] const Word t9=popcount(t8,32);
    [[maybe_unused]] const Word t10=bit_and(t9,p3,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
void op_CMP_a87cef54bebae040(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.reg(8,2);
    s.set_flag(512,less(s.reg(0,2),t0,16));
    s.set_flag(516,((s.reg(0,2)^t0^(s.reg(0,2)-t0))>>4)&1);
    s.set_flag(523,sborrow(s.reg(0,2),t0,16));
    [[maybe_unused]] const Word t3=sub(s.reg(0,2),t0,16);
    s.set_flag(519,sless(t3,p0,16));
    s.set_flag(518,equal(t3,p0,16));
    [[maybe_unused]] const Word t6=bit_and(t3,p1,16);
    [[maybe_unused]] const Word t7=popcount(t6,16);
    [[maybe_unused]] const Word t8=bit_and(t7,p2,8);
    s.set_flag(514,equal(t8,p0,8));
    s.retire();
}
void op_CMP_a8ac1b48756c8444(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,10);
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
void op_CMP_a8b1e8ff6688bae6(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.reg(24,2);
    s.set_flag(512,less(s.reg(8,2),t0,16));
    s.set_flag(516,((s.reg(8,2)^t0^(s.reg(8,2)-t0))>>4)&1);
    s.set_flag(523,sborrow(s.reg(8,2),t0,16));
    [[maybe_unused]] const Word t3=sub(s.reg(8,2),t0,16);
    s.set_flag(519,sless(t3,p0,16));
    s.set_flag(518,equal(t3,p0,16));
    [[maybe_unused]] const Word t6=bit_and(t3,p1,16);
    [[maybe_unused]] const Word t7=popcount(t6,16);
    [[maybe_unused]] const Word t8=bit_and(t7,p2,8);
    s.set_flag(514,equal(t8,p0,8));
    s.retire();
}
void op_CMP_a9631bd64aad7e1d(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(20,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    [[maybe_unused]] const Word t4=t3;
    s.set_flag(512,less(t4,p2,32));
    s.set_flag(516,((t4^p2^(t4-p2))>>4)&1);
    s.set_flag(523,sborrow(t4,p2,32));
    [[maybe_unused]] const Word t7=sub(t4,p2,32);
    s.set_flag(519,sless(t7,p2,32));
    s.set_flag(518,equal(t7,p2,32));
    [[maybe_unused]] const Word t10=bit_and(t7,p3,32);
    [[maybe_unused]] const Word t11=popcount(t10,32);
    [[maybe_unused]] const Word t12=bit_and(t11,p4,8);
    s.set_flag(514,equal(t12,p2,8));
    s.retire();
}
void op_CMP_a96da36c1d3880fd(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    [[maybe_unused]] const Word t2=t1;
    s.set_flag(512,less(s.reg(12,4),t2,32));
    s.set_flag(516,((s.reg(12,4)^t2^(s.reg(12,4)-t2))>>4)&1);
    s.set_flag(523,sborrow(s.reg(12,4),t2,32));
    [[maybe_unused]] const Word t5=sub(s.reg(12,4),t2,32);
    s.set_flag(519,sless(t5,p1,32));
    s.set_flag(518,equal(t5,p1,32));
    [[maybe_unused]] const Word t8=bit_and(t5,p2,32);
    [[maybe_unused]] const Word t9=popcount(t8,32);
    [[maybe_unused]] const Word t10=bit_and(t9,p3,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
void op_CMP_a97cb4a0be2ea13b(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(p0,s.reg(12,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,2);
    [[maybe_unused]] const Word t4=t3;
    s.set_flag(512,less(t4,p1,16));
    s.set_flag(516,((t4^p1^(t4-p1))>>4)&1);
    s.set_flag(523,sborrow(t4,p1,16));
    [[maybe_unused]] const Word t7=sub(t4,p1,16);
    s.set_flag(519,sless(t7,p2,16));
    s.set_flag(518,equal(t7,p2,16));
    [[maybe_unused]] const Word t10=bit_and(t7,p3,16);
    [[maybe_unused]] const Word t11=popcount(t10,16);
    [[maybe_unused]] const Word t12=bit_and(t11,p4,8);
    s.set_flag(514,equal(t12,p2,8));
    s.retire();
}
void op_CMP_a98b1d1fd9875aad(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4,Word p5) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(p0,s.reg(4,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,2);
    [[maybe_unused]] const Word t4=t3;
    s.set_flag(512,less(t4,p2,16));
    s.set_flag(516,((t4^p2^(t4-p2))>>4)&1);
    s.set_flag(523,sborrow(t4,p2,16));
    [[maybe_unused]] const Word t7=sub(t4,p2,16);
    s.set_flag(519,sless(t7,p3,16));
    s.set_flag(518,equal(t7,p3,16));
    [[maybe_unused]] const Word t10=bit_and(t7,p4,16);
    [[maybe_unused]] const Word t11=popcount(t10,16);
    [[maybe_unused]] const Word t12=bit_and(t11,p5,8);
    s.set_flag(514,equal(t12,p3,8));
    s.retire();
}
void op_CMP_a99999bca86e5dc8(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(4,4),4);
    [[maybe_unused]] const Word t1=t0;
    s.set_flag(512,less(t1,p0,32));
    s.set_flag(516,((t1^p0^(t1-p0))>>4)&1);
    s.set_flag(523,sborrow(t1,p0,32));
    [[maybe_unused]] const Word t4=sub(t1,p0,32);
    s.set_flag(519,sless(t4,p1,32));
    s.set_flag(518,equal(t4,p1,32));
    [[maybe_unused]] const Word t7=bit_and(t4,p2,32);
    [[maybe_unused]] const Word t8=popcount(t7,32);
    [[maybe_unused]] const Word t9=bit_and(t8,p0,8);
    s.set_flag(514,equal(t9,p1,8));
    s.retire();
}
void op_CMP_aa126f8215a99513(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,2);
    [[maybe_unused]] const Word t2=t1;
    s.set_flag(512,less(s.reg(28,2),t2,16));
    s.set_flag(516,((s.reg(28,2)^t2^(s.reg(28,2)-t2))>>4)&1);
    s.set_flag(523,sborrow(s.reg(28,2),t2,16));
    [[maybe_unused]] const Word t5=sub(s.reg(28,2),t2,16);
    s.set_flag(519,sless(t5,p1,16));
    s.set_flag(518,equal(t5,p1,16));
    [[maybe_unused]] const Word t8=bit_and(t5,p2,16);
    [[maybe_unused]] const Word t9=popcount(t8,16);
    [[maybe_unused]] const Word t10=bit_and(t9,p3,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
void op_CMP_aaa681c8069c6d2b(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    [[maybe_unused]] const Word t2=t1;
    s.set_flag(512,less(s.reg(8,4),t2,32));
    s.set_flag(516,((s.reg(8,4)^t2^(s.reg(8,4)-t2))>>4)&1);
    s.set_flag(523,sborrow(s.reg(8,4),t2,32));
    [[maybe_unused]] const Word t5=sub(s.reg(8,4),t2,32);
    s.set_flag(519,sless(t5,p1,32));
    s.set_flag(518,equal(t5,p1,32));
    [[maybe_unused]] const Word t8=bit_and(t5,p2,32);
    [[maybe_unused]] const Word t9=popcount(t8,32);
    [[maybe_unused]] const Word t10=bit_and(t9,p3,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
void op_CMP_aac5bbee4068fba0(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(0,1);
    s.set_flag(512,less(s.reg(12,1),t0,8));
    s.set_flag(516,((s.reg(12,1)^t0^(s.reg(12,1)-t0))>>4)&1);
    s.set_flag(523,sborrow(s.reg(12,1),t0,8));
    [[maybe_unused]] const Word t3=sub(s.reg(12,1),t0,8);
    s.set_flag(519,sless(t3,p0,8));
    s.set_flag(518,equal(t3,p0,8));
    [[maybe_unused]] const Word t6=bit_and(t3,p1,8);
    [[maybe_unused]] const Word t7=popcount(t6,8);
    [[maybe_unused]] const Word t8=bit_and(t7,p2,8);
    s.set_flag(514,equal(t8,p0,8));
    s.retire();
}
void op_CMP_ab36a7c0f38336d4(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    [[maybe_unused]] const Word t2=t1;
    s.set_flag(512,less(t2,s.reg(28,4),32));
    s.set_flag(516,((t2^s.reg(28,4)^(t2-s.reg(28,4)))>>4)&1);
    s.set_flag(523,sborrow(t2,s.reg(28,4),32));
    [[maybe_unused]] const Word t5=sub(t2,s.reg(28,4),32);
    s.set_flag(519,sless(t5,p1,32));
    s.set_flag(518,equal(t5,p1,32));
    [[maybe_unused]] const Word t8=bit_and(t5,p2,32);
    [[maybe_unused]] const Word t9=popcount(t8,32);
    [[maybe_unused]] const Word t10=bit_and(t9,p3,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
void op_CMP_ab9c308944dff8d6(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    [[maybe_unused]] const Word t3=t2;
    s.set_flag(512,less(s.reg(4,4),t3,32));
    s.set_flag(516,((s.reg(4,4)^t3^(s.reg(4,4)-t3))>>4)&1);
    s.set_flag(523,sborrow(s.reg(4,4),t3,32));
    [[maybe_unused]] const Word t6=sub(s.reg(4,4),t3,32);
    s.set_flag(519,sless(t6,p1,32));
    s.set_flag(518,equal(t6,p1,32));
    [[maybe_unused]] const Word t9=bit_and(t6,p2,32);
    [[maybe_unused]] const Word t10=popcount(t9,32);
    [[maybe_unused]] const Word t11=bit_and(t10,p3,8);
    s.set_flag(514,equal(t11,p1,8));
    s.retire();
}
void op_CMP_abc784f141b200ad(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(8,4),4);
    [[maybe_unused]] const Word t1=t0;
    s.set_flag(512,less(t1,s.reg(20,4),32));
    s.set_flag(516,((t1^s.reg(20,4)^(t1-s.reg(20,4)))>>4)&1);
    s.set_flag(523,sborrow(t1,s.reg(20,4),32));
    [[maybe_unused]] const Word t4=sub(t1,s.reg(20,4),32);
    s.set_flag(519,sless(t4,p0,32));
    s.set_flag(518,equal(t4,p0,32));
    [[maybe_unused]] const Word t7=bit_and(t4,p1,32);
    [[maybe_unused]] const Word t8=popcount(t7,32);
    [[maybe_unused]] const Word t9=bit_and(t8,p2,8);
    s.set_flag(514,equal(t9,p0,8));
    s.retire();
}
void op_CMP_abff37805d9563c8(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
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
void op_CMP_ad7fa513d917483c(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,1);
    [[maybe_unused]] const Word t3=t2;
    s.set_flag(512,less(t3,s.reg(12,1),8));
    s.set_flag(516,((t3^s.reg(12,1)^(t3-s.reg(12,1)))>>4)&1);
    s.set_flag(523,sborrow(t3,s.reg(12,1),8));
    [[maybe_unused]] const Word t6=sub(t3,s.reg(12,1),8);
    s.set_flag(519,sless(t6,p1,8));
    s.set_flag(518,equal(t6,p1,8));
    [[maybe_unused]] const Word t9=bit_and(t6,p2,8);
    [[maybe_unused]] const Word t10=popcount(t9,8);
    [[maybe_unused]] const Word t11=bit_and(t10,p0,8);
    s.set_flag(514,equal(t11,p1,8));
    s.retire();
}
void op_CMP_ada5606c7cdda8c0(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,8);
    [[maybe_unused]] const Word t0=add(p0,s.reg(28,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    [[maybe_unused]] const Word t4=t3;
    s.set_flag(512,less(t4,p2,32));
    s.set_flag(516,((t4^p2^(t4-p2))>>4)&1);
    s.set_flag(523,sborrow(t4,p2,32));
    [[maybe_unused]] const Word t7=sub(t4,p2,32);
    s.set_flag(519,sless(t7,p2,32));
    s.set_flag(518,equal(t7,p2,32));
    [[maybe_unused]] const Word t10=bit_and(t7,p3,32);
    [[maybe_unused]] const Word t11=popcount(t10,32);
    [[maybe_unused]] const Word t12=bit_and(t11,p4,8);
    s.set_flag(514,equal(t12,p2,8));
    s.retire();
}
void op_CMP_adbe88d441cc11c7(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(24,4),1);
    [[maybe_unused]] const Word t1=t0;
    s.set_flag(512,less(t1,s.reg(0,1),8));
    s.set_flag(516,((t1^s.reg(0,1)^(t1-s.reg(0,1)))>>4)&1);
    s.set_flag(523,sborrow(t1,s.reg(0,1),8));
    [[maybe_unused]] const Word t4=sub(t1,s.reg(0,1),8);
    s.set_flag(519,sless(t4,p0,8));
    s.set_flag(518,equal(t4,p0,8));
    [[maybe_unused]] const Word t7=bit_and(t4,p1,8);
    [[maybe_unused]] const Word t8=popcount(t7,8);
    [[maybe_unused]] const Word t9=bit_and(t8,p2,8);
    s.set_flag(514,equal(t9,p0,8));
    s.retire();
}
void op_CMP_adcbe77578ee86e3(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
    [[maybe_unused]] const Word t1=t0;
    s.set_flag(512,less(t1,s.reg(24,4),32));
    s.set_flag(516,((t1^s.reg(24,4)^(t1-s.reg(24,4)))>>4)&1);
    s.set_flag(523,sborrow(t1,s.reg(24,4),32));
    [[maybe_unused]] const Word t4=sub(t1,s.reg(24,4),32);
    s.set_flag(519,sless(t4,p0,32));
    s.set_flag(518,equal(t4,p0,32));
    [[maybe_unused]] const Word t7=bit_and(t4,p1,32);
    [[maybe_unused]] const Word t8=popcount(t7,32);
    [[maybe_unused]] const Word t9=bit_and(t8,p2,8);
    s.set_flag(514,equal(t9,p0,8));
    s.retire();
}
void op_CMP_add8b905130f5b84(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    [[maybe_unused]] const Word t2=t1;
    s.set_flag(512,less(s.reg(28,4),t2,32));
    s.set_flag(516,((s.reg(28,4)^t2^(s.reg(28,4)-t2))>>4)&1);
    s.set_flag(523,sborrow(s.reg(28,4),t2,32));
    [[maybe_unused]] const Word t5=sub(s.reg(28,4),t2,32);
    s.set_flag(519,sless(t5,p1,32));
    s.set_flag(518,equal(t5,p1,32));
    [[maybe_unused]] const Word t8=bit_and(t5,p2,32);
    [[maybe_unused]] const Word t9=popcount(t8,32);
    [[maybe_unused]] const Word t10=bit_and(t9,p3,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
void op_CMP_ae0a8f6e221f6029(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,2);
    [[maybe_unused]] const Word t2=t1;
    s.set_flag(512,less(s.reg(28,2),t2,16));
    s.set_flag(516,((s.reg(28,2)^t2^(s.reg(28,2)-t2))>>4)&1);
    s.set_flag(523,sborrow(s.reg(28,2),t2,16));
    [[maybe_unused]] const Word t5=sub(s.reg(28,2),t2,16);
    s.set_flag(519,sless(t5,p1,16));
    s.set_flag(518,equal(t5,p1,16));
    [[maybe_unused]] const Word t8=bit_and(t5,p2,16);
    [[maybe_unused]] const Word t9=popcount(t8,16);
    [[maybe_unused]] const Word t10=bit_and(t9,p3,8);
    s.set_flag(514,equal(t10,p1,8));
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
void op_CMP_aeb61b07d570aec0(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    [[maybe_unused]] const Word t2=t1;
    s.set_flag(512,less(t2,s.reg(12,1),8));
    s.set_flag(516,((t2^s.reg(12,1)^(t2-s.reg(12,1)))>>4)&1);
    s.set_flag(523,sborrow(t2,s.reg(12,1),8));
    [[maybe_unused]] const Word t5=sub(t2,s.reg(12,1),8);
    s.set_flag(519,sless(t5,p1,8));
    s.set_flag(518,equal(t5,p1,8));
    [[maybe_unused]] const Word t8=bit_and(t5,p2,8);
    [[maybe_unused]] const Word t9=popcount(t8,8);
    [[maybe_unused]] const Word t10=bit_and(t9,p3,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
void op_CMP_aefdc30ee4a0fb5c(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    [[maybe_unused]] const Word t2=t1;
    s.set_flag(512,less(s.reg(28,4),t2,32));
    s.set_flag(516,((s.reg(28,4)^t2^(s.reg(28,4)-t2))>>4)&1);
    s.set_flag(523,sborrow(s.reg(28,4),t2,32));
    [[maybe_unused]] const Word t5=sub(s.reg(28,4),t2,32);
    s.set_flag(519,sless(t5,p1,32));
    s.set_flag(518,equal(t5,p1,32));
    [[maybe_unused]] const Word t8=bit_and(t5,p2,32);
    [[maybe_unused]] const Word t9=popcount(t8,32);
    [[maybe_unused]] const Word t10=bit_and(t9,p3,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
void op_CMP_af35c65c2a6461f7(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,2);
    [[maybe_unused]] const Word t2=t1;
    s.set_flag(512,less(s.reg(20,2),t2,16));
    s.set_flag(516,((s.reg(20,2)^t2^(s.reg(20,2)-t2))>>4)&1);
    s.set_flag(523,sborrow(s.reg(20,2),t2,16));
    [[maybe_unused]] const Word t5=sub(s.reg(20,2),t2,16);
    s.set_flag(519,sless(t5,p1,16));
    s.set_flag(518,equal(t5,p1,16));
    [[maybe_unused]] const Word t8=bit_and(t5,p2,16);
    [[maybe_unused]] const Word t9=popcount(t8,16);
    [[maybe_unused]] const Word t10=bit_and(t9,p3,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
void op_CMP_af415b66ad53dbf4(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(s.reg(8,4),p0,32);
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
void op_CMP_af4c3ced624bb3dc(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    [[maybe_unused]] const Word t2=t1;
    s.set_flag(512,less(t2,s.reg(12,4),32));
    s.set_flag(516,((t2^s.reg(12,4)^(t2-s.reg(12,4)))>>4)&1);
    s.set_flag(523,sborrow(t2,s.reg(12,4),32));
    [[maybe_unused]] const Word t5=sub(t2,s.reg(12,4),32);
    s.set_flag(519,sless(t5,p1,32));
    s.set_flag(518,equal(t5,p1,32));
    [[maybe_unused]] const Word t8=bit_and(t5,p2,32);
    [[maybe_unused]] const Word t9=popcount(t8,32);
    [[maybe_unused]] const Word t10=bit_and(t9,p3,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
void op_CMP_afbf0cd97c3739f9(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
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
void op_COMISS_a1747c303b057239(Client& m,u32 pc) {
    Step s(m,pc,3);
    cmp32::reg(m,s,pc,cmp32::Op::comiss,4,2);
}
void op_COMISS_a21125b727a25e19(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    cmp32::mem(m,s,pc,cmp32::Op::comiss,0,u32(p0+s.reg(8,4)));
}
void op_COMISS_a4223a554b945ef3(Client& m,u32 pc) {
    Step s(m,pc,3);
    cmp32::reg(m,s,pc,cmp32::Op::comiss,7,4);
}
void op_COMISS_a4a3f6231d4e3734(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    cmp32::mem(m,s,pc,cmp32::Op::comiss,0,u32(p0+s.reg(24,4)+s.reg(4,4)*4));
}
void op_COMISS_a52c7b8a55cfa04c(Client& m,u32 pc) {
    Step s(m,pc,3);
    cmp32::reg(m,s,pc,cmp32::Op::comiss,2,6);
}
void op_COMISS_a8dbc886e7c9069d(Client& m,u32 pc) {
    Step s(m,pc,3);
    cmp32::reg(m,s,pc,cmp32::Op::comiss,5,0);
}
void op_COMISS_ab7500e651bdc01b(Client& m,u32 pc) {
    Step s(m,pc,3);
    cmp32::reg(m,s,pc,cmp32::Op::comiss,4,3);
}
void op_COMISS_abd0debcadb0009f(Client& m,u32 pc) {
    Step s(m,pc,3);
    cmp32::reg(m,s,pc,cmp32::Op::comiss,0,6);
}
void op_COMISS_abd8f8a7a43f0a83(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    cmp32::mem(m,s,pc,cmp32::Op::comiss,4,u32(p0+s.reg(16,4)));
}
void op_COMISS_ac38b33b60c6bfbe(Client& m,u32 pc) {
    Step s(m,pc,3);
    cmp32::reg(m,s,pc,cmp32::Op::comiss,2,7);
}
void op_COMISS_ad2c04a83c94d22d(Client& m,u32 pc) {
    Step s(m,pc,3);
    cmp32::reg(m,s,pc,cmp32::Op::comiss,3,1);
}
void op_COMISS_ae296e993066a4b8(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    cmp32::mem(m,s,pc,cmp32::Op::comiss,2,u32(p0+s.reg(28,4)));
}
void op_CPUID_a15d0afe5a6deae4(Client& m,u32 pc) {
    guest_cpuid(m,pc,m.flag_profile);
}
void op_CVTSI2SS_a2dcc7699b70d433(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    sse32::cvtsi2ss_mem(m,s,pc,0,u32(p0+s.reg(28,4)));
}
void op_CVTSI2SS_ac7738ed32ed2dd6(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::cvtsi2ss_reg(m,s,pc,4,24);
}
void op_CVTTSS2SI_a20ea9caaf6a4963(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::cvttss2si_reg(m,s,pc,8,2);
}
void op_CVTTSS2SI_a8fa7bc58cb8ce1e(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::cvttss2si_reg(m,s,pc,0,3);
}
void op_DIVSS_a25d95a2eea8e294(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::div,3,1);
}
void op_DIVSS_a440951f5652ab0d(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    sse32::mem(m,s,pc,sse32::Op::div,0,u32(p0+s.reg(12,4)));
}
void op_DIVSS_a45c82824f7d2c7a(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    sse32::mem(m,s,pc,sse32::Op::div,5,u32(p0+s.reg(24,4)));
}
void op_DIVSS_a504d3a4fb94b814(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    sse32::mem(m,s,pc,sse32::Op::div,3,u32(p0+s.reg(12,4)));
}
void op_DIVSS_a88c6884b8f209b6(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::div,3,4);
}
void op_DIVSS_aa09719dcd3df50d(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::div,4,3);
}
void op_DIVSS_aba9cb6d86d9b6f9(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::div,7,6);
}
void op_FADD_aa650f41b8ac2914(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,3},1,4,3,2,u32(p0+s.reg(8,4)),4,pcode::FpOp::add,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FADD_af01baeeb893209a(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,3},1,4,3,2,u32(p0+s.reg(12,4)),8,pcode::FpOp::add,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FCOMP_a0af2116760a82b3(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    const Status status=m.x87.with_memory(m.ram).compare_mem(Insn{pc,3},2,6,4,3,u32(p0+s.reg(8,4)+s.reg(24,4)*4),4,true);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FCOMP_a125f8e1c75f647c(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    const Status status=m.x87.with_memory(m.ram).compare_mem(Insn{pc,6},1,5,3,2,u32(p0+s.reg(20,4)),8,true);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FCOMP_ac8dad8ebdd14b7f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).compare_mem(Insn{pc,2},0,4,2,1,u32(p0+s.reg(4,4)),4,true);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FCOM_a1ae2b0838059293(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    const Status status=m.x87.with_memory(m.ram).compare_mem(Insn{pc,3},1,5,3,2,u32(p0+s.reg(28,4)),4,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FCOM_a1bf1a9a32ecbc6e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    const Status status=m.x87.with_memory(m.ram).compare_mem(Insn{pc,6},1,5,3,2,u32(p0+s.reg(24,4)),4,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FDIVRP_acc2c7cf066fbc19(Client& m,u32 pc) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).binary(Insn{pc,2},0,1,pcode::FpOp::divide,6,0,true,true);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FDIVR_aa4622676a4ff41a(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,6},0,2,1,1,u32(p0),4,pcode::FpOp::divide,true);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FDIV_a42b86313f524404(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,6},1,4,3,2,u32(p0+s.reg(24,4)),8,pcode::FpOp::divide,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FISTP_a47a976d5ee3242e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    const Status status=m.x87.with_memory(m.ram).fistp_m32(Insn{pc,4},1,2,11,u32(p0+s.reg(16,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FLDCW_a596fb39fe623b85(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    const Status status=m.x87.with_memory(m.ram).fldcw_m16(Insn{pc,7},1,u32(p0+s.reg(16,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FLD_a37625cff259748a(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    const Status status=m.x87.with_memory(m.ram).fld_m64(Insn{pc,3},1,12,11,u32(p0+s.reg(4,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FLD_a40a88c73116ab86(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    const Status status=m.x87.with_memory(m.ram).fld_m32(Insn{pc,7},3,14,13,u32(p0+s.reg(4,4)+s.reg(8,4)*4));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FLD_a518ebc9085a2a53(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    const Status status=m.x87.with_memory(m.ram).fld_m32(Insn{pc,4},3,14,13,u32(p0+s.reg(16,4)+s.reg(4,4)*8));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FLD_aa2e1c55beb95e9c(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    const Status status=m.x87.with_memory(m.ram).fld_m64(Insn{pc,3},1,12,11,u32(p0+s.reg(12,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FLD_ab944acecf031e6f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).fld_m64(Insn{pc,2},0,11,10,u32(p0+s.reg(28,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FLD_ad199f79b93d5cd5(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    const Status status=m.x87.with_memory(m.ram).fld_m32(Insn{pc,7},2,13,12,u32(p0+s.reg(0,4)*8));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FLD_ada43b7ee0b2e891(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    const Status status=m.x87.with_memory(m.ram).fld_m32(Insn{pc,4},3,14,13,u32(p0+s.reg(20,4)+s.reg(24,4)*4));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FLD_afe61bfde2fa7501(Client& m,u32 pc) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).fld_st(Insn{pc,2},Site::whole_instruction,4);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FNSTCW_a632e059179da4d9(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    const Status status=m.x87.with_memory(m.ram).fnstcw_m16(Insn{pc,4},2,u32(p0+s.reg(16,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FSTP_a37cf0a30e37aff7(Client& m,u32 pc,Word p0) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).fstp_m64(Insn{pc,2},0,1,2,u32(p0+s.reg(24,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FSTP_a5f5de27bda9f7f1(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    const Status status=m.x87.with_memory(m.ram).fstp_m32(Insn{pc,3},1,2,3,u32(p0+s.reg(0,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FSTP_ad862b73863001aa(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    const Status status=m.x87.with_memory(m.ram).fstp_m32(Insn{pc,3},2,3,4,u32(p0+s.reg(4,4)+s.reg(0,4)*1));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FSTP_ae7a99f6f92ef4c8(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    const Status status=m.x87.with_memory(m.ram).fstp_m64(Insn{pc,4},1,2,3,u32(p0+s.reg(16,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FSTP_afa461f06c3e7bfa(Client& m,u32 pc,Word p0) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).fstp_m32(Insn{pc,2},0,1,2,u32(p0+s.reg(24,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FST_a00cb4d615e787cd(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    const Status status=m.x87.with_memory(m.ram).fst_m64(Insn{pc,3},1,2,3,u32(p0+s.reg(24,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FSUBP_afeef4b317a8cb48(Client& m,u32 pc) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).binary(Insn{pc,2},0,1,pcode::FpOp::subtract,4,0,false,true);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FSUBR_a6117cf026998f9a(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,3},1,4,3,2,u32(p0+s.reg(24,4)),4,pcode::FpOp::subtract,true);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FSUBR_ad8a8905567c9310(Client& m,u32 pc,Word p0) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,2},0,3,2,1,u32(p0+s.reg(8,4)),4,pcode::FpOp::subtract,true);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FSUB_a501fa53a5f759dd(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,3},1,4,3,2,u32(p0+s.reg(0,4)),4,pcode::FpOp::subtract,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FSUB_a7373e46c9e2a90c(Client& m,u32 pc,Word p0) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,2},0,3,2,1,u32(p0+s.reg(0,4)),4,pcode::FpOp::subtract,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FSUB_a78a0aa862e2bfac(Client& m,u32 pc) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).binary(Insn{pc,2},0,1,pcode::FpOp::subtract,0,2,false,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FSUB_a7c569b97a807737(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,6},1,4,3,2,u32(p0+s.reg(24,4)),4,pcode::FpOp::subtract,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FSUB_a96e0041bc8a2bfa(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,3},1,4,3,2,u32(p0+s.reg(20,4)),8,pcode::FpOp::subtract,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FSUB_ae6695ddd5c06441(Client& m,u32 pc,Word p0) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,2},0,3,2,1,u32(p0+s.reg(4,4)),4,pcode::FpOp::subtract,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FUCOM_a1270d23676c0cf4(Client& m,u32 pc) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).compare(Insn{pc,2},Site::whole_instruction,1,1,0,true,nullptr);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_IMUL_a22089e62fb8d112(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=sext(s.reg(0,4),32,64);
    [[maybe_unused]] const Word t1=sext(s.reg(4,4),32,64);
    [[maybe_unused]] const Word t2=mul(t0,t1,64);
    s.put(0,4,subpiece(t2,p0,32));
    [[maybe_unused]] const Word t4=subpiece(t2,p1,32);
    [[maybe_unused]] const Word t5=sext(s.reg(0,4),32,64);
    s.set_flag(512,not_equal(t5,t2,64));
    s.set_flag(523,s.flag(512));
    s.invalidate(514);
    s.invalidate(516);
    s.invalidate(518);
    s.invalidate(519);
    s.retire();
}
void op_IMUL_a3b4aae2e98aae31(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=sext(s.reg(0,4),32,64);
    [[maybe_unused]] const Word t1=sext(s.reg(24,4),32,64);
    [[maybe_unused]] const Word t2=mul(t0,t1,64);
    s.put(8,4,subpiece(t2,p0,32));
    s.put(0,4,subpiece(t2,p1,32));
    [[maybe_unused]] const Word t5=sext(s.reg(0,4),32,64);
    s.set_flag(512,not_equal(t5,t2,64));
    s.set_flag(523,s.flag(512));
    s.invalidate(514);
    s.invalidate(516);
    s.invalidate(518);
    s.invalidate(519);
    s.retire();
}
void op_IMUL_a4dfd649a3e1fd90(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=sext(s.reg(4,4),32,64);
    [[maybe_unused]] const Word t1=sext(s.reg(24,4),32,64);
    [[maybe_unused]] const Word t2=mul(t0,t1,64);
    s.put(4,4,subpiece(t2,p0,32));
    [[maybe_unused]] const Word t4=subpiece(t2,p1,32);
    [[maybe_unused]] const Word t5=sext(s.reg(4,4),32,64);
    s.set_flag(512,not_equal(t5,t2,64));
    s.set_flag(523,s.flag(512));
    s.invalidate(514);
    s.invalidate(516);
    s.invalidate(518);
    s.invalidate(519);
    s.retire();
}
void op_IMUL_a78503b93fbd9ecd(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,8);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=sext(s.reg(4,2),16,32);
    [[maybe_unused]] const Word t2=s.load(t0,2);
    [[maybe_unused]] const Word t3=sext(t2,16,32);
    [[maybe_unused]] const Word t4=mul(t1,t3,32);
    s.put(4,2,subpiece(t4,p1,16));
    [[maybe_unused]] const Word t6=subpiece(t4,p2,16);
    [[maybe_unused]] const Word t7=sext(s.reg(4,2),16,32);
    s.set_flag(512,not_equal(t7,t4,32));
    s.set_flag(523,s.flag(512));
    s.invalidate(514);
    s.invalidate(516);
    s.invalidate(518);
    s.invalidate(519);
    s.retire();
}
void op_IMUL_a7d02f0386848582(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=sext(s.reg(0,1),8,16);
    [[maybe_unused]] const Word t2=s.load(t0,1);
    [[maybe_unused]] const Word t3=sext(t2,8,16);
    s.put(0,2,mul(t1,t3,16));
    [[maybe_unused]] const Word t5=sext(s.reg(0,1),8,16);
    s.set_flag(512,not_equal(t5,s.reg(0,2),16));
    s.set_flag(523,s.flag(512));
    s.invalidate(514);
    s.invalidate(516);
    s.invalidate(518);
    s.invalidate(519);
    s.retire();
}
void op_IMUL_a9e3bdf1c4caae35(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=sext(s.reg(4,4),32,64);
    [[maybe_unused]] const Word t1=sext(p0,32,64);
    [[maybe_unused]] const Word t2=mul(t0,t1,64);
    s.put(4,4,subpiece(t2,p1,32));
    [[maybe_unused]] const Word t4=subpiece(t2,p2,32);
    [[maybe_unused]] const Word t5=sext(s.reg(4,4),32,64);
    s.set_flag(512,not_equal(t5,t2,64));
    s.set_flag(523,s.flag(512));
    s.invalidate(514);
    s.invalidate(516);
    s.invalidate(518);
    s.invalidate(519);
    s.retire();
}
void op_IMUL_aae20b94e5ab775f(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=sext(s.reg(4,4),32,64);
    [[maybe_unused]] const Word t1=sext(p0,32,64);
    [[maybe_unused]] const Word t2=mul(t0,t1,64);
    s.put(4,4,subpiece(t2,p1,32));
    [[maybe_unused]] const Word t4=subpiece(t2,p2,32);
    [[maybe_unused]] const Word t5=sext(s.reg(4,4),32,64);
    s.set_flag(512,not_equal(t5,t2,64));
    s.set_flag(523,s.flag(512));
    s.invalidate(514);
    s.invalidate(516);
    s.invalidate(518);
    s.invalidate(519);
    s.retire();
}
void op_IMUL_ac36f8545ca7d8d8(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=sext(s.reg(0,4),32,64);
    [[maybe_unused]] const Word t1=s.load(s.reg(4,4),4);
    [[maybe_unused]] const Word t2=sext(t1,32,64);
    [[maybe_unused]] const Word t3=mul(t0,t2,64);
    s.put(0,4,subpiece(t3,p0,32));
    [[maybe_unused]] const Word t5=subpiece(t3,p1,32);
    [[maybe_unused]] const Word t6=sext(s.reg(0,4),32,64);
    s.set_flag(512,not_equal(t6,t3,64));
    s.set_flag(523,s.flag(512));
    s.invalidate(514);
    s.invalidate(516);
    s.invalidate(518);
    s.invalidate(519);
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
void op_LEA_a0668065f56b7975(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    s.put(4,4,t1);
    s.retire();
}
void op_LEA_a0cd1a93c48f1250(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(4,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(24,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(0,4,t2);
    s.retire();
}
void op_LEA_a0e495a281a7dc4d(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
    s.put(0,4,t1);
    s.retire();
}
void op_LEA_a14a70bae3b82eb1(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    s.put(0,4,t1);
    s.retire();
}
void op_LEA_a1a2c2e9ba94e103(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(4,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(28,4,t2);
    s.retire();
}
void op_LEA_a1d4d433077b39e6(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    s.put(12,4,t1);
    s.retire();
}
void op_LEA_a209692c69527089(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    s.put(8,4,t0);
    s.retire();
}
void op_LEA_a23aad703d0f5936(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(24,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(12,4,t2);
    s.retire();
}
void op_LEA_a242ed4d0966f70b(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    s.put(0,4,t0);
    s.retire();
}
void op_LEA_a24f897d77f9c0b4(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    s.put(24,4,t1);
    s.retire();
}
void op_LEA_a2613d7b539b5937(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(8,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(8,4,t2);
    s.retire();
}
void op_LEA_a2c637264a34e763(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
    s.put(8,4,t1);
    s.retire();
}
void op_LEA_a2fd40efbb14af44(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(8,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(4,4,t2);
    s.retire();
}
void op_LEA_a38ceb618ac767ab(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
    s.put(8,4,t0);
    s.retire();
}
void op_LEA_a38ecc85557fc7ba(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(8,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(24,4,t2);
    s.retire();
}
void op_LEA_a41ff0f55487b8c8(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
    s.put(24,4,t1);
    s.retire();
}
void op_LEA_a449268ff0053080(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(28,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(24,4,t2);
    s.retire();
}
void op_LEA_a44d52f6cd49ad9f(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(12,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(12,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(0,4,t2);
    s.retire();
}
void op_LEA_a4bd276262201abb(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(4,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(24,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(4,4,t2);
    s.retire();
}
void op_LEA_a4e8c12154827920(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(24,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(4,4,t2);
    s.retire();
}
void op_LEA_a511c4e6aa41694f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
    s.put(24,4,t1);
    s.retire();
}
void op_LEA_a51fc14148b8d208(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(12,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(4,4,t2);
    s.retire();
}
void op_LEA_a58ea3a85e56d4aa(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    s.put(0,4,t0);
    s.retire();
}
void op_LEA_a594d48d81c99c26(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(0,4,t2);
    s.retire();
}
void op_LEA_a5de8270d8fdb0cc(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(8,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(4,4,t2);
    s.retire();
}
void op_LEA_a6317cbfb6bd34f4(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(24,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(12,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(0,4,t2);
    s.retire();
}
void op_LEA_a63c04a0a374c64d(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(24,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(12,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(8,4,t2);
    s.retire();
}
void op_LEA_a67556cbd1b53ee6(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(8,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(0,4,t2);
    s.retire();
}
void op_LEA_a68eb2b2cdaab30c(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    s.put(4,4,t1);
    s.retire();
}
void op_LEA_a68f8e15e2cd4d83(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    s.put(24,4,t0);
    s.retire();
}
void op_LEA_a6bddff67f32db7e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    s.put(20,4,t1);
    s.retire();
}
void op_LEA_a6cc674a0bd93db3(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(4,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(4,4,t2);
    s.retire();
}
void op_LEA_a6e5b390c2607358(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.put(8,4,s.reg(20,4));
    s.retire();
}
void op_LEA_a6fbbec356103012(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    s.put(0,4,t1);
    s.retire();
}
void op_LEA_a7d411adb584bfe8(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(8,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(24,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(0,4,t2);
    s.retire();
}
void op_LEA_a88a378cf4045502(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(28,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(24,4,t2);
    s.retire();
}
void op_LEA_a8a6e9abb7200aba(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(28,4,t2);
    s.retire();
}
void op_LEA_a8a73aa10b2d19fa(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(20,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(4,4,t2);
    s.retire();
}
void op_LEA_a8f4edc1977eac66(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
    s.put(24,4,t1);
    s.retire();
}
void op_LEA_a8fff11641247993(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
    s.put(24,4,t0);
    s.retire();
}
void op_LEA_a908cf3b2e5c8d79(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    s.put(0,4,t1);
    s.retire();
}
void op_LEA_a9d238b9c75a30fa(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    s.put(4,4,t1);
    s.retire();
}
void op_LEA_aa2be59431154840(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    s.put(4,4,t0);
    s.retire();
}
void op_LEA_aafda14114235abe(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    s.put(28,4,t1);
    s.retire();
}
void op_LEA_ab3208bebfe7d792(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(24,4,t2);
    s.retire();
}
void op_LEA_ab8d8bbadfdeeb8f(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(20,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(4,4,t2);
    s.retire();
}
void op_LEA_abbfdf2aab0fca17(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    s.put(12,4,t1);
    s.retire();
}
void op_LEA_abc899c1dea0df5c(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(12,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(0,4,t2);
    s.retire();
}
void op_LEA_acc003dc96cd2b00(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(12,4),t0,32);
    s.put(28,4,t1);
    s.retire();
}
void op_LEA_ad59b1cbdb6069ed(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    s.put(24,4,t0);
    s.retire();
}
void op_LEA_ae47c2373df55cee(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    s.put(28,4,t1);
    s.retire();
}
void op_LEA_ae4fc495c45517e8(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    s.put(0,4,t1);
    s.retire();
}
void op_LEA_aebddbdfafd375f7(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(8,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(0,4,t2);
    s.retire();
}
void op_LEA_af3ae33b68b160d3(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
    s.put(4,4,t0);
    s.retire();
}
void op_LEA_af872357edaf2998(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(28,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(28,4,t2);
    s.retire();
}
void op_LEA_afae1fee9716b1a4(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    s.put(8,4,t1);
    s.retire();
}
void op_MOVAPS_a23aabd639aa50f8(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.retire();
    m.xmm[2]=m.xmm[0];
}
void op_MOVAPS_a672d35abcef3be0(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.retire();
    m.xmm[4]=m.xmm[5];
}
void op_MOVAPS_a8a5e8a04f931cb8(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.retire();
    m.xmm[1]=m.xmm[5];
}
void op_MOVAPS_ac2778d0374236c0(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.retire();
    m.xmm[4]=m.xmm[1];
}
void op_MOVAPS_af1ef1b775805993(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.retire();
    m.xmm[1]=m.xmm[3];
}
void op_MOVAPS_affaf4e5b54aa3fa(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.retire();
    m.xmm[2]=m.xmm[1];
}
void op_MOVSS_a08112dd72a8f98b(Client& m,u32 pc,Word p0) {
    Step s(m,pc,9);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(p0,s.reg(16,4),32),4)));
    s.retire();
    m.xmm[6]=loaded;
}
void op_MOVSS_a149473fa867aa6a(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,9);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(p0,mul(s.reg(28,4),p1,32),32),4)));
    s.retire();
    m.xmm[6]=loaded;
}
void op_MOVSS_a15e5f44a3db0c05(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(s.reg(0,4),p0,32),4)));
    s.retire();
    m.xmm[1]=loaded;
}
void op_MOVSS_a204381e574a3666(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,6);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(add(p0,s.reg(0,4),32),mul(s.reg(4,4),p1,32),32),4)));
    s.retire();
    m.xmm[1]=loaded;
}
void op_MOVSS_a23060b521d802dd(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    s.store(add(s.reg(24,4),p0,32),4,xmm_scalar(m.xmm[1],pc));
    s.retire();
}
void op_MOVSS_a23e2f41873b9020(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    s.store(add(p0,s.reg(16,4),32),4,xmm_scalar(m.xmm[0],pc));
    s.retire();
}
void op_MOVSS_a33950d61626933b(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,9);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(add(p0,s.reg(16,4),32),mul(s.reg(12,4),p1,32),32),4)));
    s.retire();
    m.xmm[2]=loaded;
}
void op_MOVSS_a351d3c5232bb7b1(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,9);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(add(p0,s.reg(16,4),32),mul(s.reg(28,4),p1,32),32),4)));
    s.retire();
    m.xmm[0]=loaded;
}
void op_MOVSS_a36e83928a2b9615(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,9);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(p0,mul(s.reg(0,4),p1,32),32),4)));
    s.retire();
    m.xmm[1]=loaded;
}
void op_MOVSS_a3d08b60c21e0f3c(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,6);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(add(p0,s.reg(12,4),32),mul(s.reg(4,4),p1,32),32),4)));
    s.retire();
    m.xmm[7]=loaded;
}
void op_MOVSS_a51a471bb302bb88(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    s.store(p0,4,xmm_scalar(m.xmm[6],pc));
    s.retire();
}
void op_MOVSS_a5a1406beddbe6c2(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(s.reg(0,4),mul(s.reg(8,4),p0,32),32),4)));
    s.retire();
    m.xmm[6]=loaded;
}
void op_MOVSS_a5abf1b5a16dfdc4(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    s.store(add(p0,s.reg(16,4),32),4,xmm_scalar(m.xmm[6],pc));
    s.retire();
}
void op_MOVSS_a5fcb54b2d66b43d(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    s.store(add(s.reg(20,4),p0,32),4,xmm_scalar(m.xmm[0],pc));
    s.retire();
}
void op_MOVSS_a6180c385c622cac(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    s.store(add(s.reg(0,4),p0,32),4,xmm_scalar(m.xmm[6],pc));
    s.retire();
}
void op_MOVSS_a61e5490cafb4f63(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,6);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(add(p0,s.reg(16,4),32),mul(s.reg(4,4),p1,32),32),4)));
    s.retire();
    m.xmm[6]=loaded;
}
void op_MOVSS_a645328c270ee13c(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,9);
    s.store(add(add(p0,s.reg(16,4),32),mul(s.reg(24,4),p1,32),32),4,xmm_scalar(m.xmm[0],pc));
    s.retire();
}
void op_MOVSS_a668646942155c8b(Client& m,u32 pc,Word p0) {
    Step s(m,pc,9);
    s.store(add(p0,s.reg(16,4),32),4,xmm_scalar(m.xmm[2],pc));
    s.retire();
}
void op_MOVSS_a67dad22984022ff(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,9);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(p0,mul(s.reg(8,4),p1,32),32),4)));
    s.retire();
    m.xmm[1]=loaded;
}
void op_MOVSS_a877c06d5fd1ca2c(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    s.store(add(s.reg(28,4),p0,32),4,xmm_scalar(m.xmm[6],pc));
    s.retire();
}
void op_MOVSS_a93d58d593af3f55(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    s.store(add(s.reg(20,4),p0,32),4,xmm_scalar(m.xmm[7],pc));
    s.retire();
}
void op_MOVSS_abb4f6322b7c9a67(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,6);
    s.store(add(add(p0,s.reg(16,4),32),mul(s.reg(0,4),p1,32),32),4,xmm_scalar(m.xmm[5],pc));
    s.retire();
}
void op_MOVSS_ace63fffea99c55c(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    s.store(add(s.reg(28,4),p0,32),4,xmm_scalar(m.xmm[3],pc));
    s.retire();
}
void op_MOVSS_ada694363fae286e(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,6);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(add(p0,s.reg(8,4),32),mul(s.reg(4,4),p1,32),32),4)));
    s.retire();
    m.xmm[1]=loaded;
}
void op_MOVSS_ae74c71a2aaccf12(Client& m,u32 pc) {
    Step s(m,pc,4);
    s.retire();
    m.xmm[1]=xmm_merge_scalar(m.xmm[1],m.xmm[1]);
}
void op_MOVSS_ae854b253c73a97c(Client& m,u32 pc) {
    Step s(m,pc,4);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(s.reg(8,4),4)));
    s.retire();
    m.xmm[1]=loaded;
}
void op_MOVSX_a0025b3fc3a126ba(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(0,4),2);
    s.put(4,4,sext(t0,16,32));
    s.retire();
}
void op_MOVSX_a00b13c43da97d2c(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,1);
    s.put(0,4,sext(t2,8,32));
    s.retire();
}
void op_MOVSX_a13305024bdda0fd(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,2);
    s.put(8,4,sext(t3,16,32));
    s.retire();
}
void op_MOVSX_a13756ca6e2ed7e0(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(24,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,1);
    s.put(8,4,sext(t3,8,32));
    s.retire();
}
void op_MOVSX_a16be8aae9440b02(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,2);
    s.put(24,4,sext(t2,16,32));
    s.retire();
}
void op_MOVSX_a1ddf05496c76bd2(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(8,4,sext(t1,8,32));
    s.retire();
}
void op_MOVSX_a644e739681f380e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,2);
    s.put(0,4,sext(t1,16,32));
    s.retire();
}
void op_MOVSX_a90e5275bd3cf8eb(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.put(4,4,sext(s.reg(0,1),8,32));
    s.retire();
}
void op_MOVSX_a9a71b5e51595824(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(12,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,1);
    s.put(4,4,sext(t3,8,32));
    s.retire();
}
void op_MOVSX_afa9de009c27aa3f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(4,4,sext(t1,8,32));
    s.retire();
}
void op_MOVZX_a03ae7e92bf6bf15(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(0,4,zext(t1,8,32));
    s.retire();
}
void op_MOVZX_a0cab7b241885382(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,2);
    s.put(8,4,zext(t2,16,32));
    s.retire();
}
void op_MOVZX_a0d4d9a578429e66(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(8,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(24,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,2);
    s.put(0,4,zext(t3,16,32));
    s.retire();
}
void op_MOVZX_a3de559ebde47fd5(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(4,4,zext(t1,8,32));
    s.retire();
}
void op_MOVZX_a4b13dfbfdbab5e4(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(8,4,zext(t1,8,32));
    s.retire();
}
void op_MOVZX_a55395aca8820b3e(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.put(28,4,zext(s.reg(0,1),8,32));
    s.retire();
}
void op_MOVZX_a5cd11a426a3f80a(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(8,4,zext(t1,8,32));
    s.retire();
}
void op_MOVZX_a7b9bcaef00b1c8f(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.put(0,4,zext(s.reg(13,1),8,32));
    s.retire();
}
void op_MOVZX_a7be3266ac2458b7(Client& m,u32 pc) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=s.load(s.reg(24,4),1);
    s.put(8,2,zext(t0,8,16));
    s.retire();
}
void op_MOVZX_a820d18dff2349cc(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(12,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,2);
    s.put(4,4,zext(t3,16,32));
    s.retire();
}
void op_MOVZX_a8c619dac108ac94(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.put(12,4,zext(s.reg(8,1),8,32));
    s.retire();
}
void op_MOVZX_a8f5cd26b187177d(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(8,4,zext(t1,8,32));
    s.retire();
}
void op_MOVZX_a980d72c5f6a7b69(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,2);
    s.put(24,4,zext(t1,16,32));
    s.retire();
}
void op_MOVZX_aa29acbeb1ff27e6(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(12,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(24,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,2);
    s.put(28,4,zext(t3,16,32));
    s.retire();
}
void op_MOVZX_aab7ce570993f544(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,2);
    s.put(0,4,zext(t2,16,32));
    s.retire();
}
void op_MOVZX_aad7658c4d6e7c0f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,1);
    s.put(4,4,zext(t2,8,32));
    s.retire();
}
void op_MOVZX_aaf1005cfac607fe(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(20,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,2);
    s.put(0,4,zext(t2,16,32));
    s.retire();
}
void op_MOVZX_ab5ad01a46d2aa32(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.put(4,4,zext(s.reg(24,2),16,32));
    s.retire();
}
void op_MOVZX_abccd6b5215c9aec(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(0,4),2);
    s.put(12,4,zext(t0,16,32));
    s.retire();
}
void op_MOVZX_ac63535fb9c64226(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(28,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,2);
    s.put(4,4,zext(t3,16,32));
    s.retire();
}
void op_MOVZX_acad20ab162610e3(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(8,4),1);
    s.put(4,4,zext(t0,8,32));
    s.retire();
}
void op_MOVZX_ace14477eae250b4(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(12,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,1);
    s.put(4,4,zext(t3,8,32));
    s.retire();
}
void op_MOVZX_ad8298010c3cfa97(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(8,4),2);
    s.put(4,4,zext(t0,16,32));
    s.retire();
}
void op_MOVZX_af64645d87e88793(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.put(8,4,zext(s.reg(12,1),8,32));
    s.retire();
}
void op_MOVZX_af9313895f1af243(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(4,4,zext(t1,8,32));
    s.retire();
}
void op_MOVZX_af9b36764cca4b21(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(8,4),1);
    s.put(12,4,zext(t0,8,32));
    s.retire();
}
void op_MOVZX_afbcd6ee57475d4b(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,1);
    s.put(4,4,zext(t2,8,32));
    s.retire();
}
void op_MOV_a0270e993b5db422(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(12,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(4,4);
    s.store(t1,4,t2);
    s.retire();
}
void op_MOV_a028db9a5d44352e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,1);
    s.put(4,1,t2);
    s.retire();
}
void op_MOV_a03970d6c60ba89f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(0,4);
    s.store(t0,4,t1);
    s.retire();
}
void op_MOV_a087374d6fdaaf2f(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(12,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.reg(4,4);
    s.store(t2,4,t3);
    s.retire();
}
void op_MOV_a08af86112236094(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(20,4);
    s.store(t1,4,t2);
    s.retire();
}
void op_MOV_a0911fa1300080df(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(0,4);
    s.store(s.reg(24,4),4,t0);
    s.retire();
}
void op_MOV_a095b0d4c3bb4a8b(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(20,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.reg(4,4);
    s.store(t2,4,t3);
    s.retire();
}
void op_MOV_a132d17e246cbe56(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.reg(8,1);
    s.store(t0,1,t1);
    s.retire();
}
void op_MOV_a13dc16489f59596(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,2);
    s.put(8,2,t1);
    s.retire();
}
void op_MOV_a1453e1738f074a0(Client& m,u32 pc) {
    Step s(m,pc,2);
    s.put(12,4,s.reg(16,4));
    s.retire();
}
void op_MOV_a15f0fa8061e9a50(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(12,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(8,4,t3);
    s.retire();
}
void op_MOV_a1a2d1f796b1a1eb(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(8,4);
    s.store(t1,4,t2);
    s.retire();
}
void op_MOV_a1c11bb772752f9a(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(4,1,t1);
    s.retire();
}
void op_MOV_a2324edbdd62844f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(28,4,t2);
    s.retire();
}
void op_MOV_a2522c101ec87cdf(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(8,1);
    s.store(t1,1,t2);
    s.retire();
}
void op_MOV_a256673f9b3b81bc(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(0,1);
    s.store(s.reg(28,4),1,t0);
    s.retire();
}
void op_MOV_a26b83d5dc2c4956(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(8,2);
    s.store(t0,2,t1);
    s.retire();
}
void op_MOV_a277cdca451cdfe0(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(12,4);
    s.store(t0,4,t1);
    s.retire();
}
void op_MOV_a27f13d5d96be607(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(24,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.reg(8,4);
    s.store(t2,4,t3);
    s.retire();
}
void op_MOV_a2982a8a5b8b2b5e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(24,4,t2);
    s.retire();
}
void op_MOV_a2b7f4dec100dd2a(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(4,2);
    s.store(t1,2,t2);
    s.retire();
}
void op_MOV_a2c65dfebbd770cb(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(8,4,t2);
    s.retire();
}
void op_MOV_a2e791e7866e0480(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(8,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(24,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.reg(0,1);
    s.store(t2,1,t3);
    s.retire();
}
void op_MOV_a2f715709b541f5f(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(8,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,1);
    s.put(4,1,t3);
    s.retire();
}
void op_MOV_a326c547fd1f9091(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(4,4,t3);
    s.retire();
}
void op_MOV_a36fc4ac4fbcf2da(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(4,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(24,4,t3);
    s.retire();
}
void op_MOV_a37a28edf7f2494f(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,8);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    [[maybe_unused]] const Word t2=s.reg(8,2);
    s.store(t1,2,t2);
    s.retire();
}
void op_MOV_a3be2fe6818638da(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(24,4),2);
    s.put(20,2,t0);
    s.retire();
}
void op_MOV_a3c2784da9de7141(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(20,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(8,4);
    s.store(t1,4,t2);
    s.retire();
}
void op_MOV_a3ea79ce70590a0d(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(24,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(12,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.reg(8,1);
    s.store(t2,1,t3);
    s.retire();
}
void op_MOV_a3fb441740139095(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(8,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.reg(4,1);
    s.store(t2,1,t3);
    s.retire();
}
void op_MOV_a42c28d902d16a71(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=p1;
    s.store(t0,2,t1);
    s.retire();
}
void op_MOV_a455302f1f4cfd4d(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(0,4);
    s.store(s.reg(12,4),4,t0);
    s.retire();
}
void op_MOV_a4554edb3b01e2d4(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(12,4,t2);
    s.retire();
}
void op_MOV_a45847799ddf054d(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(0,1,t1);
    s.retire();
}
void op_MOV_a47e4656c51ba617(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(12,4,t1);
    s.retire();
}
void op_MOV_a488164fed9045c2(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(4,4),2);
    s.put(4,2,t0);
    s.retire();
}
void op_MOV_a4890e9ae773f0c7(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(4,4),4);
    s.put(0,4,t0);
    s.retire();
}
void op_MOV_a491fcb410c2ec4e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(4,4,t2);
    s.retire();
}
void op_MOV_a4c6294bd3f1403e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(28,4,t2);
    s.retire();
}
void op_MOV_a4d3b4cf704cae13(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(28,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(24,4,t3);
    s.retire();
}
void op_MOV_a59e6e7081f426a2(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(0,4);
    s.store(t0,4,t1);
    s.retire();
}
void op_MOV_a5c949b235243d2b(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(28,4,t1);
    s.retire();
}
void op_MOV_a5e162b731f13840(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(12,4,t3);
    s.retire();
}
void op_MOV_a5e417e19378742f(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(4,4);
    s.store(s.reg(4,4),4,t0);
    s.retire();
}
void op_MOV_a5f40f78102b5d78(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(24,4);
    s.store(t1,4,t2);
    s.retire();
}
void op_MOV_a6073c341e751eb1(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(28,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.reg(8,4);
    s.store(t2,4,t3);
    s.retire();
}
void op_MOV_a62e903ce050e854(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(0,1);
    s.store(t1,1,t2);
    s.retire();
}
void op_MOV_a633894201e586da(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=p1;
    s.store(t0,2,t1);
    s.retire();
}
void op_MOV_a650a27b1ab20a4c(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(4,4);
    s.store(t1,4,t2);
    s.retire();
}
void op_MOV_a658ee2dd74e8c8f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(0,1);
    s.store(t0,1,t1);
    s.retire();
}
void op_MOV_a677e8b894af2d45(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(9,1,t1);
    s.retire();
}
void op_MOV_a67fdac4fa5c7106(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(12,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,1);
    s.put(8,1,t2);
    s.retire();
}
void op_MOV_a68c43d2e0c37452(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.reg(24,4);
    s.store(s.reg(20,4),4,t0);
    s.retire();
}
void op_MOV_a68ea157a70b1203(Client& m,u32 pc) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=s.load(s.reg(16,4),2);
    s.put(0,2,t0);
    s.retire();
}
void op_MOV_a6e9fb5420ab10fe(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(0,1,t1);
    s.retire();
}
void op_MOV_a6f26c220dba1a1d(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,1);
    s.put(8,1,t2);
    s.retire();
}
void op_MOV_a6fc91caf22df723(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(4,1);
    s.store(t1,1,t2);
    s.retire();
}
void op_MOV_a726643757e21e44(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(12,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(0,4,t3);
    s.retire();
}
void op_MOV_a7275dd06b6ab763(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(28,4,t2);
    s.retire();
}
void op_MOV_a732ad80781dc012(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(12,1,t1);
    s.retire();
}
void op_MOV_a7412a6077a723c5(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(4,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(12,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.reg(8,4);
    s.store(t2,4,t3);
    s.retire();
}
void op_MOV_a7c7166f2cbc82cf(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(0,4,t2);
    s.retire();
}
void op_MOV_a7d688da82f68ab4(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(28,4);
    s.store(t0,4,t1);
    s.retire();
}
void op_MOV_a7e5eab3a8859ab6(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(0,2);
    s.store(t0,2,t1);
    s.retire();
}
void op_MOV_a84d83c55f8d33be(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(24,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.reg(0,1);
    s.store(t2,1,t3);
    s.retire();
}
void op_MOV_a84d94fe3f7466dd(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(12,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(4,4,t2);
    s.retire();
}
void op_MOV_a858f803122ae78d(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(20,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(24,4,t2);
    s.retire();
}
void op_MOV_a87779e5ad037022(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(8,1,t1);
    s.retire();
}
void op_MOV_a8f97fbe29d5adb3(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=p0;
    s.store(s.reg(0,4),2,t0);
    s.retire();
}
void op_MOV_a911183e99060cd3(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(20,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(0,4,t2);
    s.retire();
}
void op_MOV_a91732aad50560c3(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(24,4,t2);
    s.retire();
}
void op_MOV_a941965a1c6bef30(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(8,4);
    s.store(t0,4,t1);
    s.retire();
}
void op_MOV_a9d43421ceb59bea(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=p0;
    s.store(s.reg(16,4),4,t0);
    s.retire();
}
void op_MOV_aa1527b9ff7cab62(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(24,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(12,4,t3);
    s.retire();
}
void op_MOV_aa2ccf8cb42d58cf(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,1);
    s.put(0,1,t2);
    s.retire();
}
void op_MOV_aa2f7fb1090535f2(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=p1;
    s.store(t0,1,t1);
    s.retire();
}
void op_MOV_aa435bdc1c6635f3(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=p0;
    s.store(s.reg(20,4),4,t0);
    s.retire();
}
void op_MOV_aa4a140d3e0ae917(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(8,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,1);
    s.put(12,1,t3);
    s.retire();
}
void op_MOV_aa6a2dca05abecb7(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(4,4,t2);
    s.retire();
}
void op_MOV_aa79a786a1d17450(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,1);
    s.put(8,1,t2);
    s.retire();
}
void op_MOV_aaaeb11e82de6aa3(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
    [[maybe_unused]] const Word t2=p1;
    s.store(t1,1,t2);
    s.retire();
}
void op_MOV_aad54948a190925e(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(0,4),1);
    s.put(5,1,t0);
    s.retire();
}
void op_MOV_aae861e52d8d39e5(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(12,4,t2);
    s.retire();
}
void op_MOV_aaf2f231b6c3a95f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(8,1,t1);
    s.retire();
}
void op_MOV_aaf9171c20be1240(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,2);
    s.put(0,2,t2);
    s.retire();
}
void op_MOV_ab7bc90586541fbd(Client& m,u32 pc) {
    Step s(m,pc,2);
    s.put(1,1,s.reg(8,1));
    s.retire();
}
void op_MOV_aba74e21e5ecb9f7(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(0,4,t1);
    s.retire();
}
void op_MOV_abc619fe881a9492(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(4,1,t1);
    s.retire();
}
void op_MOV_abdda4908258ec73(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(4,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.reg(12,4);
    s.store(t2,4,t3);
    s.retire();
}
void op_MOV_abff3f6cabbfbdd2(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(24,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(28,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(20,4,t3);
    s.retire();
}
void op_MOV_ac0f8167986fef81(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(28,4,t2);
    s.retire();
}
void op_MOV_ac2e95b2e275ad25(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(12,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(24,4,t2);
    s.retire();
}
void op_MOV_ac993b08473d48d9(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(28,4);
    s.store(s.reg(12,4),4,t0);
    s.retire();
}
void op_MOV_acb63bc8a9140bfa(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(4,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(24,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(4,4,t3);
    s.retire();
}
void op_MOV_acc49b98f622c1af(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(20,4);
    s.store(t1,4,t2);
    s.retire();
}
void op_MOV_acee290b230157de(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(4,4,t2);
    s.retire();
}
void op_MOV_ad1621a60725435c(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(8,4,t2);
    s.retire();
}
void op_MOV_ad37610182ecaf37(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(4,4);
    s.store(t0,4,t1);
    s.retire();
}
void op_MOV_ad4cdbd9f69fc8b0(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(12,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(8,4,t3);
    s.retire();
}
void op_MOV_ad7798f55d8b7d78(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(0,4);
    s.store(t0,4,t1);
    s.retire();
}
void op_MOV_ad9a8cb849a56471(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
    [[maybe_unused]] const Word t2=p1;
    s.store(t1,4,t2);
    s.retire();
}
void op_MOV_ad9dd045e2c4c2f8(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(0,4,t1);
    s.retire();
}
void op_MOV_adaced66eaa31cb9(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(12,1);
    s.store(t1,1,t2);
    s.retire();
}
void op_MOV_ae03542175dbefaf(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(28,4);
    s.store(t1,4,t2);
    s.retire();
}
void op_MOV_ae0e10b9550bbcad(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(28,4,t1);
    s.retire();
}
void op_MOV_ae27bf3969039e8a(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(12,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,2);
    s.put(0,2,t2);
    s.retire();
}
void op_MOV_ae3174fec4b38a84(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(0,1);
    s.store(t0,1,t1);
    s.retire();
}
void op_MOV_ae45acc212ebfe8e(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(28,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.reg(0,4);
    s.store(t2,4,t3);
    s.retire();
}
void op_MOV_ae54bfa5fd535d2a(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,1);
    s.put(9,1,t2);
    s.retire();
}
void op_MOV_ae874f242b026254(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(28,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=p2;
    s.store(t2,1,t3);
    s.retire();
}
void op_MOV_ae8dc4faac12d3aa(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(exception_list_address,p0,32);
    [[maybe_unused]] const Word t1=s.reg(4,4);
    s.store(t0,4,t1);
    s.retire();
}
void op_MOV_ae9a0444389e48bc(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(28,4,t2);
    s.retire();
}
void op_MOV_aea1a9bebbce84b6(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,2);
    s.put(4,2,t1);
    s.retire();
}
void op_MOV_aeb6b2347af1f7de(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(12,4,t1);
    s.retire();
}
void op_MOV_aed0bc34f2f7e251(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(8,4,t2);
    s.retire();
}
void op_MOV_aee81b9fc3a82614(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(24,4);
    s.store(t0,4,t1);
    s.retire();
}
void op_MOV_af15eebb51b11d41(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(12,1);
    s.store(s.reg(24,4),1,t0);
    s.retire();
}
void op_MOV_af5bb329fb6b5980(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(8,4);
    s.store(t0,4,t1);
    s.retire();
}
void op_MOV_afbac333f2ab8029(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.reg(8,1);
    s.store(s.reg(16,4),1,t0);
    s.retire();
}
void op_MOV_afd62fad71bd07e2(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(8,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.reg(0,1);
    s.store(t2,1,t3);
    s.retire();
}
void op_MOV_afdefe118c719de5(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(0,4,t2);
    s.retire();
}
void op_MULSS_a080e27122d8d10b(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    sse32::mem(m,s,pc,sse32::Op::mul,7,u32(p0+s.reg(0,4)));
}
void op_MULSS_a692cd662d573014(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::mul,3,4);
}
void op_MULSS_a792a91d7df68fea(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    sse32::mem(m,s,pc,sse32::Op::mul,0,u32(p0+s.reg(24,4)));
}
void op_MULSS_a7d235219cfecb37(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::mul,6,1);
}
void op_MULSS_a7d884c4379dc5ce(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::mul,1,2);
}
void op_MULSS_a7dde7f88fe4c756(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    sse32::mem(m,s,pc,sse32::Op::mul,0,u32(p0+s.reg(4,4)+s.reg(0,4)*8));
}
void op_MULSS_aae4d7a0616f649d(Client& m,u32 pc,Word p0) {
    Step s(m,pc,9);
    sse32::mem(m,s,pc,sse32::Op::mul,3,u32(p0+s.reg(16,4)));
}
void op_MULSS_abd6b22eebe0492b(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    sse32::mem(m,s,pc,sse32::Op::mul,1,u32(p0+s.reg(8,4)));
}
void op_MULSS_ad496670ca256825(Client& m,u32 pc,Word p0) {
    Step s(m,pc,9);
    sse32::mem(m,s,pc,sse32::Op::mul,1,u32(p0+s.reg(16,4)));
}
void op_NEG_a121007c1678342f(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,not_equal(s.reg(4,1),p0,8));
    s.set_flag(516,((p0^s.reg(4,1)^(p0-s.reg(4,1)))>>4)&1);
    s.set_flag(523,sborrow(p0,s.reg(4,1),8));
    s.put(4,1,negate(s.reg(4,1),8));
    s.set_flag(519,sless(s.reg(4,1),p0,8));
    s.set_flag(518,equal(s.reg(4,1),p0,8));
    [[maybe_unused]] const Word t5=bit_and(s.reg(4,1),p1,8);
    [[maybe_unused]] const Word t6=popcount(t5,8);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.retire();
}
void op_NEG_a4160fdcb4738ec3(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,not_equal(s.reg(12,1),p0,8));
    s.set_flag(516,((p0^s.reg(12,1)^(p0-s.reg(12,1)))>>4)&1);
    s.set_flag(523,sborrow(p0,s.reg(12,1),8));
    s.put(12,1,negate(s.reg(12,1),8));
    s.set_flag(519,sless(s.reg(12,1),p0,8));
    s.set_flag(518,equal(s.reg(12,1),p0,8));
    [[maybe_unused]] const Word t5=bit_and(s.reg(12,1),p1,8);
    [[maybe_unused]] const Word t6=popcount(t5,8);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.retire();
}
void op_NEG_a4db6754f1a59b14(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,not_equal(s.reg(8,4),p0,32));
    s.set_flag(516,((p0^s.reg(8,4)^(p0-s.reg(8,4)))>>4)&1);
    s.set_flag(523,sborrow(p0,s.reg(8,4),32));
    s.put(8,4,negate(s.reg(8,4),32));
    s.set_flag(519,sless(s.reg(8,4),p0,32));
    s.set_flag(518,equal(s.reg(8,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.retire();
}
void op_NOT_a80e8ceeb531f88e(Client& m,u32 pc) {
    Step s(m,pc,2);
    s.put(12,4,invert(s.reg(12,4),32));
    s.retire();
}
void op_OR_a068cf95eef02db8(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    s.set_flag(512,p1);
    s.set_flag(523,p1);
    [[maybe_unused]] const Word t3=s.load(t0,1);
    [[maybe_unused]] const Word t4=bit_or(t3,s.reg(0,1),8);
    s.store(t0,1,t4);
    [[maybe_unused]] const Word t6=s.load(t0,1);
    s.set_flag(519,sless(t6,p1,8));
    s.set_flag(518,equal(t6,p1,8));
    [[maybe_unused]] const Word t9=bit_and(t6,p2,8);
    [[maybe_unused]] const Word t10=popcount(t9,8);
    [[maybe_unused]] const Word t11=bit_and(t10,p3,8);
    s.set_flag(514,equal(t11,p1,8));
    s.invalidate(516);
    s.retire();
}
void op_OR_a0cd64ac5c4f5f86(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(28,4,p1);
    s.set_flag(519,sless(s.reg(28,4),p0,32));
    s.set_flag(518,equal(s.reg(28,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(28,4),p2,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p3,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_OR_a32beb97862b4a0b(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(8,4),p0,32);
    s.set_flag(512,p1);
    s.set_flag(523,p1);
    [[maybe_unused]] const Word t3=s.load(t0,4);
    [[maybe_unused]] const Word t4=bit_or(t3,p2,32);
    s.store(t0,4,t4);
    [[maybe_unused]] const Word t6=s.load(t0,4);
    s.set_flag(519,sless(t6,p1,32));
    s.set_flag(518,equal(t6,p1,32));
    [[maybe_unused]] const Word t9=bit_and(t6,p3,32);
    [[maybe_unused]] const Word t10=popcount(t9,32);
    [[maybe_unused]] const Word t11=bit_and(t10,p4,8);
    s.set_flag(514,equal(t11,p1,8));
    s.invalidate(516);
    s.retire();
}
void op_OR_a67ec2ece0e59b2b(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    s.set_flag(512,p1);
    s.set_flag(523,p1);
    [[maybe_unused]] const Word t3=s.load(t0,2);
    [[maybe_unused]] const Word t4=bit_or(t3,s.reg(8,2),16);
    s.store(t0,2,t4);
    [[maybe_unused]] const Word t6=s.load(t0,2);
    s.set_flag(519,sless(t6,p1,16));
    s.set_flag(518,equal(t6,p1,16));
    [[maybe_unused]] const Word t9=bit_and(t6,p2,16);
    [[maybe_unused]] const Word t10=popcount(t9,16);
    [[maybe_unused]] const Word t11=bit_and(t10,p3,8);
    s.set_flag(514,equal(t11,p1,8));
    s.invalidate(516);
    s.retire();
}
void op_OR_a73d8754045b0989(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(12,1,bit_or(s.reg(12,1),p1,8));
    s.set_flag(519,sless(s.reg(12,1),p0,8));
    s.set_flag(518,equal(s.reg(12,1),p0,8));
    [[maybe_unused]] const Word t5=bit_and(s.reg(12,1),p2,8);
    [[maybe_unused]] const Word t6=popcount(t5,8);
    [[maybe_unused]] const Word t7=bit_and(t6,p3,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_OR_aa202caa5633abac(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    s.set_flag(512,p1);
    s.set_flag(523,p1);
    [[maybe_unused]] const Word t3=s.load(t0,4);
    [[maybe_unused]] const Word t4=bit_or(t3,s.reg(24,4),32);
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
void op_OR_aa601fa85facc127(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    s.set_flag(512,p1);
    s.set_flag(523,p1);
    [[maybe_unused]] const Word t3=s.load(t0,4);
    [[maybe_unused]] const Word t4=bit_or(t3,s.reg(28,4),32);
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
void op_OR_ace2d87a3a0910f6(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    s.set_flag(512,p1);
    s.set_flag(523,p1);
    [[maybe_unused]] const Word t3=s.load(t0,2);
    [[maybe_unused]] const Word t4=bit_or(t3,s.reg(12,2),16);
    s.store(t0,2,t4);
    [[maybe_unused]] const Word t6=s.load(t0,2);
    s.set_flag(519,sless(t6,p1,16));
    s.set_flag(518,equal(t6,p1,16));
    [[maybe_unused]] const Word t9=bit_and(t6,p2,16);
    [[maybe_unused]] const Word t10=popcount(t9,16);
    [[maybe_unused]] const Word t11=bit_and(t10,p3,8);
    s.set_flag(514,equal(t11,p1,8));
    s.invalidate(516);
    s.retire();
}
void op_OR_ae72b57753362437(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
    s.set_flag(512,p1);
    s.set_flag(523,p1);
    [[maybe_unused]] const Word t3=s.load(t0,4);
    [[maybe_unused]] const Word t4=bit_or(t3,p2,32);
    s.store(t0,4,t4);
    [[maybe_unused]] const Word t6=s.load(t0,4);
    s.set_flag(519,sless(t6,p1,32));
    s.set_flag(518,equal(t6,p1,32));
    [[maybe_unused]] const Word t9=bit_and(t6,p3,32);
    [[maybe_unused]] const Word t10=popcount(t9,32);
    [[maybe_unused]] const Word t11=bit_and(t10,p2,8);
    s.set_flag(514,equal(t11,p1,8));
    s.invalidate(516);
    s.retire();
}
void op_OR_aec0464f41edb6b2(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
    s.set_flag(512,p1);
    s.set_flag(523,p1);
    [[maybe_unused]] const Word t3=s.load(t0,4);
    [[maybe_unused]] const Word t4=bit_or(t3,p2,32);
    s.store(t0,4,t4);
    [[maybe_unused]] const Word t6=s.load(t0,4);
    s.set_flag(519,sless(t6,p1,32));
    s.set_flag(518,equal(t6,p1,32));
    [[maybe_unused]] const Word t9=bit_and(t6,p3,32);
    [[maybe_unused]] const Word t10=popcount(t9,32);
    [[maybe_unused]] const Word t11=bit_and(t10,p4,8);
    s.set_flag(514,equal(t11,p1,8));
    s.invalidate(516);
    s.retire();
}
void op_OR_af01bbb95c8af29a(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    s.set_flag(512,p1);
    s.set_flag(523,p1);
    [[maybe_unused]] const Word t3=s.load(t0,4);
    [[maybe_unused]] const Word t4=bit_or(t3,s.reg(20,4),32);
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
void op_OR_af8af70ddbd356f2(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    [[maybe_unused]] const Word t2=s.load(s.reg(8,4),4);
    [[maybe_unused]] const Word t3=bit_or(t2,s.reg(24,4),32);
    s.store(s.reg(8,4),4,t3);
    [[maybe_unused]] const Word t5=s.load(s.reg(8,4),4);
    s.set_flag(519,sless(t5,p0,32));
    s.set_flag(518,equal(t5,p0,32));
    [[maybe_unused]] const Word t8=bit_and(t5,p1,32);
    [[maybe_unused]] const Word t9=popcount(t8,32);
    [[maybe_unused]] const Word t10=bit_and(t9,p2,8);
    s.set_flag(514,equal(t10,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_PUSH_a7e08b55719694fe(Client& m,u32 pc,Word p0) {
    Step s(m,pc,1);
    [[maybe_unused]] const Word t0=s.reg(24,4);
    s.put(16,4,sub(s.reg(16,4),p0,32));
    s.store(s.reg(16,4),4,t0);
    s.retire();
}
void op_RDTSC_a9aae5c0bc7e09f1(Client& m,u32 pc) {
    Step s(m,pc,2);
    guest_rdtsc(m,s,pc);
}
void op_ROL_a256f44f3eb986a7(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    rotate_reg<Rotate::left,4>(s,20,p0);
    s.retire();
}
void op_ROL_a9238cef072d42b9(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    rotate_reg<Rotate::left,4>(s,4,p0);
    s.retire();
}
void op_ROL_adbc2fc474056cbc(Client& m,u32 pc,Word p0) {
    Step s(m,pc,2);
    rotate_reg<Rotate::left,4>(s,8,p0);
    s.retire();
}
void op_SAR_abe189441a202e16(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=bit_and(s.reg(28,4),p0,32);
    s.set_flag(512,not_equal(t0,p1,32));
    s.set_flag(523,p1);
    s.put(28,4,sar(s.reg(28,4),p0,32));
    s.set_flag(519,sless(s.reg(28,4),p1,32));
    s.set_flag(518,equal(s.reg(28,4),p1,32));
    [[maybe_unused]] const Word t6=bit_and(s.reg(28,4),p2,32);
    [[maybe_unused]] const Word t7=popcount(t6,32);
    [[maybe_unused]] const Word t8=bit_and(t7,p0,8);
    s.set_flag(514,equal(t8,p1,8));
    s.invalidate(512);
    s.invalidate(516);
    s.invalidate(523);
    s.retire();
}
void op_SBB_a26ee96097738a21(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    carry_reg<Carry::subtract,4>(s,28,s.load(p0,4));
    s.retire();
}
void op_SBB_ae4044574c8ca1d0(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    carry_reg<Carry::subtract,4>(s,28,s.load(u32(s.reg(16,4)+p0),4));
    s.retire();
}
void op_SBB_afd07d7d6a778e08(Client& m,u32 pc) {
    Step s(m,pc,2);
    carry_reg<Carry::subtract,4>(s,4,s.reg(4,4));
    s.retire();
}
void op_SETNC_a3b47d19e2467895(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=bool_negate(s.flag(512));
    s.put(0,1,t0);
    s.retire();
}
void op_SHR_a18175fc6e7a0552(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=bit_and(s.reg(4,1),p0,8);
    [[maybe_unused]] const Word t1=s.reg(8,2);
    s.put(8,2,shr(s.reg(8,2),t0,16));
    [[maybe_unused]] const Word t3=equal(t0,p1,8);
    [[maybe_unused]] const Word t4=sub(t0,p2,8);
    [[maybe_unused]] const Word t5=shr(t1,t4,16);
    [[maybe_unused]] const Word t6=bit_and(t5,p2,16);
    [[maybe_unused]] const Word t7=not_equal(t6,p1,16);
    [[maybe_unused]] const Word t8=t3;
    [[maybe_unused]] const Word t9=mul(t8,s.prior_flag(512),8);
    [[maybe_unused]] const Word t10=bool_negate(t3);
    [[maybe_unused]] const Word t11=t10;
    [[maybe_unused]] const Word t12=mul(t11,t7,8);
    s.set_flag(512,bit_or(t9,t12,8));
    [[maybe_unused]] const Word t14=equal(t0,p2,8);
    [[maybe_unused]] const Word t15=sless(t1,p1,16);
    [[maybe_unused]] const Word t16=t14;
    [[maybe_unused]] const Word t17=mul(t16,p1,8);
    [[maybe_unused]] const Word t18=bool_negate(t14);
    [[maybe_unused]] const Word t19=t18;
    [[maybe_unused]] const Word t20=mul(t19,t15,8);
    s.set_flag(523,bit_or(t17,t20,8));
    [[maybe_unused]] const Word t22=not_equal(t0,p1,8);
    [[maybe_unused]] const Word t23=sless(s.reg(8,2),p1,16);
    [[maybe_unused]] const Word t24=bool_negate(t22);
    [[maybe_unused]] const Word t25=bit_and(t24,s.prior_flag(519),8);
    [[maybe_unused]] const Word t26=bit_and(t22,t23,8);
    s.set_flag(519,bit_or(t25,t26,8));
    [[maybe_unused]] const Word t28=equal(s.reg(8,2),p1,16);
    [[maybe_unused]] const Word t29=bool_negate(t22);
    [[maybe_unused]] const Word t30=bit_and(t29,s.prior_flag(518),8);
    [[maybe_unused]] const Word t31=bit_and(t22,t28,8);
    s.set_flag(518,bit_or(t30,t31,8));
    [[maybe_unused]] const Word t33=bit_and(s.reg(8,2),p3,16);
    [[maybe_unused]] const Word t34=popcount(t33,16);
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
void op_SHR_a51791bcdf3182c6(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=bit_and(s.reg(4,4),p0,32);
    s.set_flag(512,not_equal(t0,p1,32));
    s.set_flag(523,sless(s.reg(4,4),p1,32));
    s.put(4,4,shr(s.reg(4,4),p0,32));
    s.set_flag(519,sless(s.reg(4,4),p1,32));
    s.set_flag(518,equal(s.reg(4,4),p1,32));
    [[maybe_unused]] const Word t6=bit_and(s.reg(4,4),p2,32);
    [[maybe_unused]] const Word t7=popcount(t6,32);
    [[maybe_unused]] const Word t8=bit_and(t7,p0,8);
    s.set_flag(514,equal(t8,p1,8));
    s.invalidate(512);
    s.invalidate(516);
    s.invalidate(523);
    s.retire();
}
void op_SUBSS_a341f1619370823e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    sse32::mem(m,s,pc,sse32::Op::sub,5,u32(p0+s.reg(4,4)));
}
void op_SUBSS_a61e5c5fac49e035(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::sub,1,4);
}
void op_SUBSS_a68f80e426c0664b(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::sub,3,5);
}
void op_SUBSS_a704956290b42dc0(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    sse32::mem(m,s,pc,sse32::Op::sub,0,u32(p0+s.reg(8,4)));
}
void op_SUBSS_a7f6c52491d45a2f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    sse32::mem(m,s,pc,sse32::Op::sub,1,u32(p0+s.reg(24,4)));
}
void op_SUBSS_a80085cef5a20a44(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    sse32::mem(m,s,pc,sse32::Op::sub,1,u32(p0+s.reg(4,4)));
}
void op_SUBSS_a9ecf1d6cedee783(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    sse32::mem(m,s,pc,sse32::Op::sub,4,u32(p0));
}
void op_SUBSS_aa4a0d0df848c08e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    sse32::mem(m,s,pc,sse32::Op::sub,3,u32(p0+s.reg(12,4)));
}
void op_SUBSS_ac39b62f5108ff41(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::sub,7,4);
}
void op_SUB_a26f56338a9ea436(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.set_flag(512,less(s.reg(8,4),t1,32));
    s.set_flag(516,((s.reg(8,4)^t1^(s.reg(8,4)-t1))>>4)&1);
    s.set_flag(523,sborrow(s.reg(8,4),t1,32));
    s.put(8,4,sub(s.reg(8,4),t1,32));
    s.set_flag(519,sless(s.reg(8,4),p1,32));
    s.set_flag(518,equal(s.reg(8,4),p1,32));
    [[maybe_unused]] const Word t7=bit_and(s.reg(8,4),p2,32);
    [[maybe_unused]] const Word t8=popcount(t7,32);
    [[maybe_unused]] const Word t9=bit_and(t8,p3,8);
    s.set_flag(514,equal(t9,p1,8));
    s.retire();
}
void op_SUB_a2f0bd19f9869afd(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
    s.set_flag(512,less(s.reg(4,4),t0,32));
    s.set_flag(516,((s.reg(4,4)^t0^(s.reg(4,4)-t0))>>4)&1);
    s.set_flag(523,sborrow(s.reg(4,4),t0,32));
    s.put(4,4,sub(s.reg(4,4),t0,32));
    s.set_flag(519,sless(s.reg(4,4),p0,32));
    s.set_flag(518,equal(s.reg(4,4),p0,32));
    [[maybe_unused]] const Word t6=bit_and(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t7=popcount(t6,32);
    [[maybe_unused]] const Word t8=bit_and(t7,p2,8);
    s.set_flag(514,equal(t8,p0,8));
    s.retire();
}
void op_SUB_a32a408d73b37f1d(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.set_flag(512,less(t1,s.reg(0,4),32));
    s.set_flag(516,((t1^s.reg(0,4)^(t1-s.reg(0,4)))>>4)&1);
    s.set_flag(523,sborrow(t1,s.reg(0,4),32));
    [[maybe_unused]] const Word t4=sub(t1,s.reg(0,4),32);
    s.store(t0,4,t4);
    [[maybe_unused]] const Word t6=s.load(t0,4);
    s.set_flag(519,sless(t6,p1,32));
    s.set_flag(518,equal(t6,p1,32));
    [[maybe_unused]] const Word t9=bit_and(t6,p2,32);
    [[maybe_unused]] const Word t10=popcount(t9,32);
    [[maybe_unused]] const Word t11=bit_and(t10,p3,8);
    s.set_flag(514,equal(t11,p1,8));
    s.retire();
}
void op_SUB_a52c6d9b17f83fae(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    s.set_flag(512,less(s.reg(0,2),p0,16));
    s.set_flag(516,((s.reg(0,2)^p0^(s.reg(0,2)-p0))>>4)&1);
    s.set_flag(523,sborrow(s.reg(0,2),p0,16));
    s.put(0,2,sub(s.reg(0,2),p0,16));
    s.set_flag(519,sless(s.reg(0,2),p1,16));
    s.set_flag(518,equal(s.reg(0,2),p1,16));
    [[maybe_unused]] const Word t5=bit_and(s.reg(0,2),p2,16);
    [[maybe_unused]] const Word t6=popcount(t5,16);
    [[maybe_unused]] const Word t7=bit_and(t6,p3,8);
    s.set_flag(514,equal(t7,p1,8));
    s.retire();
}
void op_SUB_a873f0023c57c0a9(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.set_flag(512,less(s.reg(4,4),t1,32));
    s.set_flag(516,((s.reg(4,4)^t1^(s.reg(4,4)-t1))>>4)&1);
    s.set_flag(523,sborrow(s.reg(4,4),t1,32));
    s.put(4,4,sub(s.reg(4,4),t1,32));
    s.set_flag(519,sless(s.reg(4,4),p1,32));
    s.set_flag(518,equal(s.reg(4,4),p1,32));
    [[maybe_unused]] const Word t7=bit_and(s.reg(4,4),p2,32);
    [[maybe_unused]] const Word t8=popcount(t7,32);
    [[maybe_unused]] const Word t9=bit_and(t8,p3,8);
    s.set_flag(514,equal(t9,p1,8));
    s.retire();
}
void op_SUB_a9a655eb0ead9249(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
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
void op_SUB_aa54d0ab4e9e7731(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.set_flag(512,less(s.reg(12,4),t1,32));
    s.set_flag(516,((s.reg(12,4)^t1^(s.reg(12,4)-t1))>>4)&1);
    s.set_flag(523,sborrow(s.reg(12,4),t1,32));
    s.put(12,4,sub(s.reg(12,4),t1,32));
    s.set_flag(519,sless(s.reg(12,4),p1,32));
    s.set_flag(518,equal(s.reg(12,4),p1,32));
    [[maybe_unused]] const Word t7=bit_and(s.reg(12,4),p2,32);
    [[maybe_unused]] const Word t8=popcount(t7,32);
    [[maybe_unused]] const Word t9=bit_and(t8,p3,8);
    s.set_flag(514,equal(t9,p1,8));
    s.retire();
}
void op_SUB_aafd747ed5b4be1e(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    s.set_flag(512,less(s.reg(24,4),p0,32));
    s.set_flag(516,((s.reg(24,4)^p0^(s.reg(24,4)-p0))>>4)&1);
    s.set_flag(523,sborrow(s.reg(24,4),p0,32));
    s.put(24,4,sub(s.reg(24,4),p0,32));
    s.set_flag(519,sless(s.reg(24,4),p1,32));
    s.set_flag(518,equal(s.reg(24,4),p1,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(24,4),p2,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p0,8);
    s.set_flag(514,equal(t7,p1,8));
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
void op_SUB_abce7fe22420f66d(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.set_flag(512,less(s.reg(28,4),t1,32));
    s.set_flag(516,((s.reg(28,4)^t1^(s.reg(28,4)-t1))>>4)&1);
    s.set_flag(523,sborrow(s.reg(28,4),t1,32));
    s.put(28,4,sub(s.reg(28,4),t1,32));
    s.set_flag(519,sless(s.reg(28,4),p1,32));
    s.set_flag(518,equal(s.reg(28,4),p1,32));
    [[maybe_unused]] const Word t7=bit_and(s.reg(28,4),p2,32);
    [[maybe_unused]] const Word t8=popcount(t7,32);
    [[maybe_unused]] const Word t9=bit_and(t8,p3,8);
    s.set_flag(514,equal(t9,p1,8));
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
void op_TEST_a2952ca0a844811c(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    [[maybe_unused]] const Word t2=s.load(s.reg(24,4),1);
    [[maybe_unused]] const Word t3=bit_and(t2,p1,8);
    s.set_flag(519,sless(t3,p0,8));
    s.set_flag(518,equal(t3,p0,8));
    [[maybe_unused]] const Word t6=bit_and(t3,p2,8);
    [[maybe_unused]] const Word t7=popcount(t6,8);
    [[maybe_unused]] const Word t8=bit_and(t7,p1,8);
    s.set_flag(514,equal(t8,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_TEST_a36d2a301640ae14(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    s.set_flag(512,p1);
    s.set_flag(523,p1);
    [[maybe_unused]] const Word t3=s.load(t0,4);
    [[maybe_unused]] const Word t4=bit_and(t3,s.reg(0,4),32);
    s.set_flag(519,sless(t4,p1,32));
    s.set_flag(518,equal(t4,p1,32));
    [[maybe_unused]] const Word t7=bit_and(t4,p2,32);
    [[maybe_unused]] const Word t8=popcount(t7,32);
    [[maybe_unused]] const Word t9=bit_and(t8,p3,8);
    s.set_flag(514,equal(t9,p1,8));
    s.invalidate(516);
    s.retire();
}
void op_TEST_a3a7f58030db4353(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(12,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.set_flag(512,p2);
    s.set_flag(523,p2);
    [[maybe_unused]] const Word t5=s.load(t2,1);
    [[maybe_unused]] const Word t6=bit_and(t5,p3,8);
    s.set_flag(519,sless(t6,p2,8));
    s.set_flag(518,equal(t6,p2,8));
    [[maybe_unused]] const Word t9=bit_and(t6,p4,8);
    [[maybe_unused]] const Word t10=popcount(t9,8);
    [[maybe_unused]] const Word t11=bit_and(t10,p1,8);
    s.set_flag(514,equal(t11,p2,8));
    s.invalidate(516);
    s.retire();
}
void op_TEST_a4f176fc69864c6b(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    [[maybe_unused]] const Word t2=s.load(s.reg(0,4),4);
    [[maybe_unused]] const Word t3=bit_and(t2,s.reg(8,4),32);
    s.set_flag(519,sless(t3,p0,32));
    s.set_flag(518,equal(t3,p0,32));
    [[maybe_unused]] const Word t6=bit_and(t3,p1,32);
    [[maybe_unused]] const Word t7=popcount(t6,32);
    [[maybe_unused]] const Word t8=bit_and(t7,p2,8);
    s.set_flag(514,equal(t8,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_TEST_a5d10c6efde8b9b1(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    [[maybe_unused]] const Word t2=bit_and(s.reg(4,4),p1,32);
    s.set_flag(519,sless(t2,p0,32));
    s.set_flag(518,equal(t2,p0,32));
    [[maybe_unused]] const Word t5=bit_and(t2,p2,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p3,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_TEST_aa3d1aa9d066baa8(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(8,4),p0,32);
    s.set_flag(512,p1);
    s.set_flag(523,p1);
    [[maybe_unused]] const Word t3=s.load(t0,1);
    [[maybe_unused]] const Word t4=bit_and(t3,p2,8);
    s.set_flag(519,sless(t4,p1,8));
    s.set_flag(518,equal(t4,p1,8));
    [[maybe_unused]] const Word t7=bit_and(t4,p3,8);
    [[maybe_unused]] const Word t8=popcount(t7,8);
    [[maybe_unused]] const Word t9=bit_and(t8,p4,8);
    s.set_flag(514,equal(t9,p1,8));
    s.invalidate(516);
    s.retire();
}
void op_TEST_ab977ad477515235(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    [[maybe_unused]] const Word t2=bit_and(s.reg(12,1),s.reg(12,1),8);
    s.set_flag(519,sless(t2,p0,8));
    s.set_flag(518,equal(t2,p0,8));
    [[maybe_unused]] const Word t5=bit_and(t2,p1,8);
    [[maybe_unused]] const Word t6=popcount(t5,8);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_TEST_aed5478240f4bb8b(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    [[maybe_unused]] const Word t2=s.load(s.reg(8,4),4);
    [[maybe_unused]] const Word t3=bit_and(t2,s.reg(0,4),32);
    s.set_flag(519,sless(t3,p0,32));
    s.set_flag(518,equal(t3,p0,32));
    [[maybe_unused]] const Word t6=bit_and(t3,p1,32);
    [[maybe_unused]] const Word t7=popcount(t6,32);
    [[maybe_unused]] const Word t8=bit_and(t7,p2,8);
    s.set_flag(514,equal(t8,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_TEST_af1d3984586fbbb8(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    s.set_flag(512,p1);
    s.set_flag(523,p1);
    [[maybe_unused]] const Word t3=s.load(t0,1);
    [[maybe_unused]] const Word t4=bit_and(t3,p2,8);
    s.set_flag(519,sless(t4,p1,8));
    s.set_flag(518,equal(t4,p1,8));
    [[maybe_unused]] const Word t7=bit_and(t4,p3,8);
    [[maybe_unused]] const Word t8=popcount(t7,8);
    [[maybe_unused]] const Word t9=bit_and(t8,p4,8);
    s.set_flag(514,equal(t9,p1,8));
    s.invalidate(516);
    s.retire();
}
void op_TEST_af1fa38505347fa6(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    [[maybe_unused]] const Word t2=bit_and(s.reg(0,2),s.reg(0,2),16);
    s.set_flag(519,sless(t2,p0,16));
    s.set_flag(518,equal(t2,p0,16));
    [[maybe_unused]] const Word t5=bit_and(t2,p1,16);
    [[maybe_unused]] const Word t6=popcount(t5,16);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_UCOMISS_a3e2eabd6431d856(Client& m,u32 pc) {
    Step s(m,pc,3);
    cmp32::reg(m,s,pc,cmp32::Op::ucomiss,0,7);
}
void op_UCOMISS_a51b2ffde4f17b05(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    cmp32::mem(m,s,pc,cmp32::Op::ucomiss,0,u32(p0+s.reg(24,4)));
}
void op_UCOMISS_a7897cc85a121824(Client& m,u32 pc) {
    Step s(m,pc,3);
    cmp32::reg(m,s,pc,cmp32::Op::ucomiss,1,0);
}
void op_UCOMISS_ae481c59593396fd(Client& m,u32 pc) {
    Step s(m,pc,3);
    cmp32::reg(m,s,pc,cmp32::Op::ucomiss,0,1);
}
void op_XOR_a052666b0e6c58d6(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    s.set_flag(512,p1);
    s.set_flag(523,p1);
    [[maybe_unused]] const Word t3=s.load(t0,4);
    s.put(8,4,bit_xor(s.reg(8,4),t3,32));
    s.set_flag(519,sless(s.reg(8,4),p1,32));
    s.set_flag(518,equal(s.reg(8,4),p1,32));
    [[maybe_unused]] const Word t7=bit_and(s.reg(8,4),p2,32);
    [[maybe_unused]] const Word t8=popcount(t7,32);
    [[maybe_unused]] const Word t9=bit_and(t8,p3,8);
    s.set_flag(514,equal(t9,p1,8));
    s.invalidate(516);
    s.retire();
}
void op_XOR_a2804bb21cd52caa(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(8,4,bit_xor(s.reg(8,4),s.reg(4,4),32));
    s.set_flag(519,sless(s.reg(8,4),p0,32));
    s.set_flag(518,equal(s.reg(8,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_XOR_a762c007abb30642(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(8,4,bit_xor(s.reg(8,4),s.reg(24,4),32));
    s.set_flag(519,sless(s.reg(8,4),p0,32));
    s.set_flag(518,equal(s.reg(8,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_XOR_a7cd37bb8243e3f6(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(24,4,bit_xor(s.reg(24,4),s.reg(28,4),32));
    s.set_flag(519,sless(s.reg(24,4),p0,32));
    s.set_flag(518,equal(s.reg(24,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(24,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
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
void op_XOR_aa1fbbe94b122c51(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(8,2,bit_xor(s.reg(8,2),s.reg(4,2),16));
    s.set_flag(519,sless(s.reg(8,2),p0,16));
    s.set_flag(518,equal(s.reg(8,2),p0,16));
    [[maybe_unused]] const Word t5=bit_and(s.reg(8,2),p1,16);
    [[maybe_unused]] const Word t6=popcount(t5,16);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_XOR_ab738c6ca5801fbc(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    [[maybe_unused]] const Word t2=s.load(s.reg(28,4),4);
    s.put(8,4,bit_xor(s.reg(8,4),t2,32));
    s.set_flag(519,sless(s.reg(8,4),p0,32));
    s.set_flag(518,equal(s.reg(8,4),p0,32));
    [[maybe_unused]] const Word t6=bit_and(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t7=popcount(t6,32);
    [[maybe_unused]] const Word t8=bit_and(t7,p2,8);
    s.set_flag(514,equal(t8,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_XOR_ab8b3827ecaeb73b(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
    s.set_flag(512,p1);
    s.set_flag(523,p1);
    [[maybe_unused]] const Word t3=s.load(t0,4);
    s.put(28,4,bit_xor(s.reg(28,4),t3,32));
    s.set_flag(519,sless(s.reg(28,4),p1,32));
    s.set_flag(518,equal(s.reg(28,4),p1,32));
    [[maybe_unused]] const Word t7=bit_and(s.reg(28,4),p2,32);
    [[maybe_unused]] const Word t8=popcount(t7,32);
    [[maybe_unused]] const Word t9=bit_and(t8,p3,8);
    s.set_flag(514,equal(t9,p1,8));
    s.invalidate(516);
    s.retire();
}
void op_XOR_ae1a743e334b8e36(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    s.set_flag(512,p1);
    s.set_flag(523,p1);
    [[maybe_unused]] const Word t3=s.load(t0,4);
    s.put(20,4,bit_xor(s.reg(20,4),t3,32));
    s.set_flag(519,sless(s.reg(20,4),p1,32));
    s.set_flag(518,equal(s.reg(20,4),p1,32));
    [[maybe_unused]] const Word t7=bit_and(s.reg(20,4),p2,32);
    [[maybe_unused]] const Word t8=popcount(t7,32);
    [[maybe_unused]] const Word t9=bit_and(t8,p3,8);
    s.set_flag(514,equal(t9,p1,8));
    s.invalidate(516);
    s.retire();
}
void op_XOR_ae861d162d50ffe8(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    [[maybe_unused]] const Word t2=s.load(s.reg(24,4),4);
    [[maybe_unused]] const Word t3=bit_xor(t2,s.reg(8,4),32);
    s.store(s.reg(24,4),4,t3);
    [[maybe_unused]] const Word t5=s.load(s.reg(24,4),4);
    s.set_flag(519,sless(t5,p0,32));
    s.set_flag(518,equal(t5,p0,32));
    [[maybe_unused]] const Word t8=bit_and(t5,p1,32);
    [[maybe_unused]] const Word t9=popcount(t8,32);
    [[maybe_unused]] const Word t10=bit_and(t9,p2,8);
    s.set_flag(514,equal(t10,p0,8));
    s.invalidate(516);
    s.retire();
}
}
