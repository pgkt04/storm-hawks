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
void op_ADC_41cc411d8163abe1(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    carry_reg<Carry::add,4>(s,8,s.load(u32(s.reg(16,4)+p0),4));
    s.retire();
}
void op_ADC_42bf6d865d5dad1d(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    carry_reg<Carry::add,4>(s,8,p0);
    s.retire();
}
void op_ADDSS_42fc5ff0adca9e26(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    sse32::mem(m,s,pc,sse32::Op::add,4,u32(p0+s.reg(0,4)));
}
void op_ADDSS_484306e0ac07eef4(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    sse32::mem(m,s,pc,sse32::Op::add,3,u32(p0+s.reg(28,4)));
}
void op_ADDSS_49878361b37a023e(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::add,7,6);
}
void op_ADDSS_4f1ad8c164169148(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    sse32::mem(m,s,pc,sse32::Op::add,6,u32(p0+s.reg(12,4)));
}
void op_ADD_40a62660cab2b64a(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.set_flag(512,carry(s.reg(20,4),t1,32));
    s.set_flag(516,((s.reg(20,4)^t1^(s.reg(20,4)+t1))>>4)&1);
    s.set_flag(523,scarry(s.reg(20,4),t1,32));
    s.put(20,4,add(s.reg(20,4),t1,32));
    s.set_flag(519,sless(s.reg(20,4),p1,32));
    s.set_flag(518,equal(s.reg(20,4),p1,32));
    [[maybe_unused]] const Word t7=bit_and(s.reg(20,4),p2,32);
    [[maybe_unused]] const Word t8=popcount(t7,32);
    [[maybe_unused]] const Word t9=bit_and(t8,p3,8);
    s.set_flag(514,equal(t9,p1,8));
    s.retire();
}
void op_ADD_40bd194d82d328a6(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    s.set_flag(512,carry(s.reg(0,4),s.load(p0,4),32));
    s.set_flag(516,((s.reg(0,4)^s.load(p0,4)^(s.reg(0,4)+s.load(p0,4)))>>4)&1);
    s.set_flag(523,scarry(s.reg(0,4),s.load(p0,4),32));
    s.put(0,4,add(s.reg(0,4),s.load(p0,4),32));
    s.set_flag(519,sless(s.reg(0,4),p1,32));
    s.set_flag(518,equal(s.reg(0,4),p1,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(0,4),p2,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p3,8);
    s.set_flag(514,equal(t7,p1,8));
    s.retire();
}
void op_ADD_41d4f4404bd6c375(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    s.set_flag(512,carry(s.reg(20,4),p0,32));
    s.set_flag(516,((s.reg(20,4)^p0^(s.reg(20,4)+p0))>>4)&1);
    s.set_flag(523,scarry(s.reg(20,4),p0,32));
    s.put(20,4,add(s.reg(20,4),p0,32));
    s.set_flag(519,sless(s.reg(20,4),p1,32));
    s.set_flag(518,equal(s.reg(20,4),p1,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(20,4),p2,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p3,8);
    s.set_flag(514,equal(t7,p1,8));
    s.retire();
}
void op_ADD_4235162f7392753f(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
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
void op_ADD_42b165c81a5cc373(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,8);
    [[maybe_unused]] const Word t0=add(p0,s.reg(20,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,2);
    s.set_flag(512,carry(t3,s.reg(8,2),16));
    s.set_flag(516,((t3^s.reg(8,2)^(t3+s.reg(8,2)))>>4)&1);
    s.set_flag(523,scarry(t3,s.reg(8,2),16));
    [[maybe_unused]] const Word t6=add(t3,s.reg(8,2),16);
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
void op_ADD_430f5a49c7154f6f(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,carry(s.reg(4,4),s.reg(12,4),32));
    s.set_flag(516,((s.reg(4,4)^s.reg(12,4)^(s.reg(4,4)+s.reg(12,4)))>>4)&1);
    s.set_flag(523,scarry(s.reg(4,4),s.reg(12,4),32));
    s.put(4,4,add(s.reg(4,4),s.reg(12,4),32));
    s.set_flag(519,sless(s.reg(4,4),p0,32));
    s.set_flag(518,equal(s.reg(4,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.retire();
}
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
void op_ADD_4405d7f68b54e420(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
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
void op_ADD_4460dafee341e8b9(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4,Word p5) {
    Step s(m,pc,8);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.set_flag(512,carry(t2,p2,32));
    s.set_flag(516,((t2^p2^(t2+p2))>>4)&1);
    s.set_flag(523,scarry(t2,p2,32));
    [[maybe_unused]] const Word t5=add(t2,p2,32);
    s.store(t1,4,t5);
    [[maybe_unused]] const Word t7=s.load(t1,4);
    s.set_flag(519,sless(t7,p3,32));
    s.set_flag(518,equal(t7,p3,32));
    [[maybe_unused]] const Word t10=bit_and(t7,p4,32);
    [[maybe_unused]] const Word t11=popcount(t10,32);
    [[maybe_unused]] const Word t12=bit_and(t11,p5,8);
    s.set_flag(514,equal(t12,p3,8));
    s.retire();
}
void op_ADD_45a165909fef242f(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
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
void op_ADD_45e9fd4b128687f0(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(20,4),4);
    s.set_flag(512,carry(t0,s.reg(24,4),32));
    s.set_flag(516,((t0^s.reg(24,4)^(t0+s.reg(24,4)))>>4)&1);
    s.set_flag(523,scarry(t0,s.reg(24,4),32));
    [[maybe_unused]] const Word t3=add(t0,s.reg(24,4),32);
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
void op_ADD_482c73ebaf025016(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
    s.set_flag(512,carry(s.reg(8,4),t0,32));
    s.set_flag(516,((s.reg(8,4)^t0^(s.reg(8,4)+t0))>>4)&1);
    s.set_flag(523,scarry(s.reg(8,4),t0,32));
    s.put(8,4,add(s.reg(8,4),t0,32));
    s.set_flag(519,sless(s.reg(8,4),p0,32));
    s.set_flag(518,equal(s.reg(8,4),p0,32));
    [[maybe_unused]] const Word t6=bit_and(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t7=popcount(t6,32);
    [[maybe_unused]] const Word t8=bit_and(t7,p2,8);
    s.set_flag(514,equal(t8,p0,8));
    s.retire();
}
void op_ADD_48f7e889d538a062(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,carry(s.reg(8,4),s.reg(20,4),32));
    s.set_flag(516,((s.reg(8,4)^s.reg(20,4)^(s.reg(8,4)+s.reg(20,4)))>>4)&1);
    s.set_flag(523,scarry(s.reg(8,4),s.reg(20,4),32));
    s.put(8,4,add(s.reg(8,4),s.reg(20,4),32));
    s.set_flag(519,sless(s.reg(8,4),p0,32));
    s.set_flag(518,equal(s.reg(8,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.retire();
}
void op_ADD_4906d5f7cac23b9c(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,carry(s.reg(0,1),s.reg(0,1),8));
    s.set_flag(516,((s.reg(0,1)^s.reg(0,1)^(s.reg(0,1)+s.reg(0,1)))>>4)&1);
    s.set_flag(523,scarry(s.reg(0,1),s.reg(0,1),8));
    s.put(0,1,add(s.reg(0,1),s.reg(0,1),8));
    s.set_flag(519,sless(s.reg(0,1),p0,8));
    s.set_flag(518,equal(s.reg(0,1),p0,8));
    [[maybe_unused]] const Word t5=bit_and(s.reg(0,1),p1,8);
    [[maybe_unused]] const Word t6=popcount(t5,8);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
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
void op_ADD_496e58f5a9bb995e(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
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
void op_ADD_499ab3d82db0bc88(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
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
void op_ADD_499b778da6ca1d15(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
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
    [[maybe_unused]] const Word t11=bit_and(t10,p1,8);
    s.set_flag(514,equal(t11,p2,8));
    s.retire();
}
void op_ADD_49c121db1437748f(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.set_flag(512,carry(t1,p0,32));
    s.set_flag(516,((t1^p0^(t1+p0))>>4)&1);
    s.set_flag(523,scarry(t1,p0,32));
    [[maybe_unused]] const Word t4=add(t1,p0,32);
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
void op_ADD_49f7a9b17b08aa92(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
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
void op_ADD_4a4f6a70e229ab63(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    s.set_flag(512,carry(s.load(p0,4),s.reg(28,4),32));
    s.set_flag(516,((s.load(p0,4)^s.reg(28,4)^(s.load(p0,4)+s.reg(28,4)))>>4)&1);
    s.set_flag(523,scarry(s.load(p0,4),s.reg(28,4),32));
    s.store(p0,4,add(s.load(p0,4),s.reg(28,4),32));
    s.set_flag(519,sless(s.load(p0,4),p1,32));
    s.set_flag(518,equal(s.load(p0,4),p1,32));
    [[maybe_unused]] const Word t5=bit_and(s.load(p0,4),p2,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p3,8);
    s.set_flag(514,equal(t7,p1,8));
    s.retire();
}
void op_ADD_4bad1b53374cc00d(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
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
void op_ADD_4bed2128952e8fcd(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,carry(s.reg(24,4),s.reg(20,4),32));
    s.set_flag(516,((s.reg(24,4)^s.reg(20,4)^(s.reg(24,4)+s.reg(20,4)))>>4)&1);
    s.set_flag(523,scarry(s.reg(24,4),s.reg(20,4),32));
    s.put(24,4,add(s.reg(24,4),s.reg(20,4),32));
    s.set_flag(519,sless(s.reg(24,4),p0,32));
    s.set_flag(518,equal(s.reg(24,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(24,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.retire();
}
void op_ADD_4cc450744fba4ee1(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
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
void op_ADD_4dab882cbca4431d(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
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
void op_ADD_4f367387fb713459(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(24,4),1);
    s.set_flag(512,carry(t0,p0,8));
    s.set_flag(516,((t0^p0^(t0+p0))>>4)&1);
    s.set_flag(523,scarry(t0,p0,8));
    [[maybe_unused]] const Word t3=add(t0,p0,8);
    s.store(s.reg(24,4),1,t3);
    [[maybe_unused]] const Word t5=s.load(s.reg(24,4),1);
    s.set_flag(519,sless(t5,p1,8));
    s.set_flag(518,equal(t5,p1,8));
    [[maybe_unused]] const Word t8=bit_and(t5,p0,8);
    [[maybe_unused]] const Word t9=popcount(t8,8);
    [[maybe_unused]] const Word t10=bit_and(t9,p2,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
void op_ADD_4f3b59806e03b155(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,7);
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
    [[maybe_unused]] const Word t11=bit_and(t10,p1,8);
    s.set_flag(514,equal(t11,p2,8));
    s.retire();
}
void op_AND_40d52aef753e956a(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,6);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(4,4,bit_and(s.reg(4,4),p1,32));
    s.set_flag(519,sless(s.reg(4,4),p0,32));
    s.set_flag(518,equal(s.reg(4,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_AND_40f4fc257eb046cc(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(24,4,bit_and(s.reg(24,4),s.reg(20,4),32));
    s.set_flag(519,sless(s.reg(24,4),p0,32));
    s.set_flag(518,equal(s.reg(24,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(24,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_AND_411bade7f36bdff7(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(4,4,bit_and(s.reg(4,4),p1,32));
    s.set_flag(519,sless(s.reg(4,4),p0,32));
    s.set_flag(518,equal(s.reg(4,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(4,4),p2,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p1,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_AND_4145680e8412b1f9(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(0,4,bit_and(s.reg(0,4),s.reg(12,4),32));
    s.set_flag(519,sless(s.reg(0,4),p0,32));
    s.set_flag(518,equal(s.reg(0,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_AND_4319ec8bf8603060(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(8,4,bit_and(s.reg(8,4),s.reg(12,4),32));
    s.set_flag(519,sless(s.reg(8,4),p0,32));
    s.set_flag(518,equal(s.reg(8,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_AND_48146416b8ba63dd(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(12,1,bit_and(s.reg(12,1),s.reg(8,1),8));
    s.set_flag(519,sless(s.reg(12,1),p0,8));
    s.set_flag(518,equal(s.reg(12,1),p0,8));
    [[maybe_unused]] const Word t5=bit_and(s.reg(12,1),p1,8);
    [[maybe_unused]] const Word t6=popcount(t5,8);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_AND_491c6d8b30e0fcef(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    s.set_flag(512,p1);
    s.set_flag(523,p1);
    [[maybe_unused]] const Word t3=s.load(t0,4);
    [[maybe_unused]] const Word t4=bit_and(t3,s.reg(12,4),32);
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
void op_AND_4945d64abe5228cf(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(0,4,bit_and(s.reg(0,4),s.reg(4,4),32));
    s.set_flag(519,sless(s.reg(0,4),p0,32));
    s.set_flag(518,equal(s.reg(0,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_AND_4b01375bce2f6693(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(12,1,bit_and(s.reg(12,1),p1,8));
    s.set_flag(519,sless(s.reg(12,1),p0,8));
    s.set_flag(518,equal(s.reg(12,1),p0,8));
    [[maybe_unused]] const Word t5=bit_and(s.reg(12,1),p2,8);
    [[maybe_unused]] const Word t6=popcount(t5,8);
    [[maybe_unused]] const Word t7=bit_and(t6,p3,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_AND_4be6fc37373a7e59(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
    s.set_flag(512,p1);
    s.set_flag(523,p1);
    [[maybe_unused]] const Word t3=s.load(t0,1);
    [[maybe_unused]] const Word t4=bit_and(t3,s.reg(0,1),8);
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
void op_AND_4c5e7953a6cbe161(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(12,4,bit_and(s.reg(12,4),p1,32));
    s.set_flag(519,sless(s.reg(12,4),p0,32));
    s.set_flag(518,equal(s.reg(12,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(12,4),p2,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p1,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_CMOVA_4bb021c0dac276f1(Client& m,u32 pc) {
    Step s(m,pc,3);
    cmov_reg<Cmov::a,20,4>(s);
    s.retire();
}
void op_CMOVG_43ac4c3dcd49c1e9(Client& m,u32 pc) {
    Step s(m,pc,3);
    cmov_reg<Cmov::g,24,20>(s);
    s.retire();
}
void op_CMOVG_480890c4cb93d314(Client& m,u32 pc) {
    Step s(m,pc,3);
    cmov_reg<Cmov::g,24,28>(s);
    s.retire();
}
void op_CMP_40366feb74c920be(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(8,4),1);
    [[maybe_unused]] const Word t1=t0;
    s.set_flag(512,less(s.reg(12,1),t1,8));
    s.set_flag(516,((s.reg(12,1)^t1^(s.reg(12,1)-t1))>>4)&1);
    s.set_flag(523,sborrow(s.reg(12,1),t1,8));
    [[maybe_unused]] const Word t4=sub(s.reg(12,1),t1,8);
    s.set_flag(519,sless(t4,p0,8));
    s.set_flag(518,equal(t4,p0,8));
    [[maybe_unused]] const Word t7=bit_and(t4,p1,8);
    [[maybe_unused]] const Word t8=popcount(t7,8);
    [[maybe_unused]] const Word t9=bit_and(t8,p2,8);
    s.set_flag(514,equal(t9,p0,8));
    s.retire();
}
void op_CMP_4052fe183e7dcf4c(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    [[maybe_unused]] const Word t2=t1;
    s.set_flag(512,less(s.reg(4,1),t2,8));
    s.set_flag(516,((s.reg(4,1)^t2^(s.reg(4,1)-t2))>>4)&1);
    s.set_flag(523,sborrow(s.reg(4,1),t2,8));
    [[maybe_unused]] const Word t5=sub(s.reg(4,1),t2,8);
    s.set_flag(519,sless(t5,p1,8));
    s.set_flag(518,equal(t5,p1,8));
    [[maybe_unused]] const Word t8=bit_and(t5,p2,8);
    [[maybe_unused]] const Word t9=popcount(t8,8);
    [[maybe_unused]] const Word t10=bit_and(t9,p3,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
void op_CMP_408c3434c5f10a2b(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(0,4);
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
void op_CMP_40fd245f6257a78c(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(28,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(24,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,1);
    [[maybe_unused]] const Word t4=t3;
    s.set_flag(512,less(t4,s.reg(12,1),8));
    s.set_flag(516,((t4^s.reg(12,1)^(t4-s.reg(12,1)))>>4)&1);
    s.set_flag(523,sborrow(t4,s.reg(12,1),8));
    [[maybe_unused]] const Word t7=sub(t4,s.reg(12,1),8);
    s.set_flag(519,sless(t7,p2,8));
    s.set_flag(518,equal(t7,p2,8));
    [[maybe_unused]] const Word t10=bit_and(t7,p3,8);
    [[maybe_unused]] const Word t11=popcount(t10,8);
    [[maybe_unused]] const Word t12=bit_and(t11,p1,8);
    s.set_flag(514,equal(t12,p2,8));
    s.retire();
}
void op_CMP_4122c02bebe9f530(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(4,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,1);
    [[maybe_unused]] const Word t4=t3;
    s.set_flag(512,less(s.reg(0,1),t4,8));
    s.set_flag(516,((s.reg(0,1)^t4^(s.reg(0,1)-t4))>>4)&1);
    s.set_flag(523,sborrow(s.reg(0,1),t4,8));
    [[maybe_unused]] const Word t7=sub(s.reg(0,1),t4,8);
    s.set_flag(519,sless(t7,p1,8));
    s.set_flag(518,equal(t7,p1,8));
    [[maybe_unused]] const Word t10=bit_and(t7,p2,8);
    [[maybe_unused]] const Word t11=popcount(t10,8);
    [[maybe_unused]] const Word t12=bit_and(t11,p0,8);
    s.set_flag(514,equal(t12,p1,8));
    s.retire();
}
void op_CMP_41eb7c31bba8a732(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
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
void op_CMP_420348698a1b3b90(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(12,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,1);
    [[maybe_unused]] const Word t4=t3;
    s.set_flag(512,less(s.reg(8,1),t4,8));
    s.set_flag(516,((s.reg(8,1)^t4^(s.reg(8,1)-t4))>>4)&1);
    s.set_flag(523,sborrow(s.reg(8,1),t4,8));
    [[maybe_unused]] const Word t7=sub(s.reg(8,1),t4,8);
    s.set_flag(519,sless(t7,p2,8));
    s.set_flag(518,equal(t7,p2,8));
    [[maybe_unused]] const Word t10=bit_and(t7,p3,8);
    [[maybe_unused]] const Word t11=popcount(t10,8);
    [[maybe_unused]] const Word t12=bit_and(t11,p1,8);
    s.set_flag(514,equal(t12,p2,8));
    s.retire();
}
void op_CMP_425d4c9731cc7f6c(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(28,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    [[maybe_unused]] const Word t4=t3;
    s.set_flag(512,less(s.reg(0,4),t4,32));
    s.set_flag(516,((s.reg(0,4)^t4^(s.reg(0,4)-t4))>>4)&1);
    s.set_flag(523,sborrow(s.reg(0,4),t4,32));
    [[maybe_unused]] const Word t7=sub(s.reg(0,4),t4,32);
    s.set_flag(519,sless(t7,p2,32));
    s.set_flag(518,equal(t7,p2,32));
    [[maybe_unused]] const Word t10=bit_and(t7,p3,32);
    [[maybe_unused]] const Word t11=popcount(t10,32);
    [[maybe_unused]] const Word t12=bit_and(t11,p4,8);
    s.set_flag(514,equal(t12,p2,8));
    s.retire();
}
void op_CMP_428347f9d9350d54(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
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
void op_CMP_4284735cec29c249(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=s.reg(12,4);
    s.set_flag(512,less(t0,p0,32));
    s.set_flag(516,((t0^p0^(t0-p0))>>4)&1);
    s.set_flag(523,sborrow(t0,p0,32));
    [[maybe_unused]] const Word t3=sub(t0,p0,32);
    s.set_flag(519,sless(t3,p1,32));
    s.set_flag(518,equal(t3,p1,32));
    [[maybe_unused]] const Word t6=bit_and(t3,p0,32);
    [[maybe_unused]] const Word t7=popcount(t6,32);
    [[maybe_unused]] const Word t8=bit_and(t7,p2,8);
    s.set_flag(514,equal(t8,p1,8));
    s.retire();
}
void op_CMP_42907ec9be8211f5(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(8,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(4,4),p1,32);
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
    [[maybe_unused]] const Word t12=bit_and(t11,p1,8);
    s.set_flag(514,equal(t12,p3,8));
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
void op_CMP_432c5615e8f9e2fc(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(8,4),4);
    [[maybe_unused]] const Word t1=t0;
    s.set_flag(512,less(s.reg(4,4),t1,32));
    s.set_flag(516,((s.reg(4,4)^t1^(s.reg(4,4)-t1))>>4)&1);
    s.set_flag(523,sborrow(s.reg(4,4),t1,32));
    [[maybe_unused]] const Word t4=sub(s.reg(4,4),t1,32);
    s.set_flag(519,sless(t4,p0,32));
    s.set_flag(518,equal(t4,p0,32));
    [[maybe_unused]] const Word t7=bit_and(t4,p1,32);
    [[maybe_unused]] const Word t8=popcount(t7,32);
    [[maybe_unused]] const Word t9=bit_and(t8,p2,8);
    s.set_flag(514,equal(t9,p0,8));
    s.retire();
}
void op_CMP_433873959b06fb49(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,2);
    [[maybe_unused]] const Word t2=t1;
    s.set_flag(512,less(t2,s.reg(28,2),16));
    s.set_flag(516,((t2^s.reg(28,2)^(t2-s.reg(28,2)))>>4)&1);
    s.set_flag(523,sborrow(t2,s.reg(28,2),16));
    [[maybe_unused]] const Word t5=sub(t2,s.reg(28,2),16);
    s.set_flag(519,sless(t5,p1,16));
    s.set_flag(518,equal(t5,p1,16));
    [[maybe_unused]] const Word t8=bit_and(t5,p2,16);
    [[maybe_unused]] const Word t9=popcount(t8,16);
    [[maybe_unused]] const Word t10=bit_and(t9,p3,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
void op_CMP_43626bc345799939(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    [[maybe_unused]] const Word t3=t2;
    s.set_flag(512,less(t3,p1,32));
    s.set_flag(516,((t3^p1^(t3-p1))>>4)&1);
    s.set_flag(523,sborrow(t3,p1,32));
    [[maybe_unused]] const Word t6=sub(t3,p1,32);
    s.set_flag(519,sless(t6,p1,32));
    s.set_flag(518,equal(t6,p1,32));
    [[maybe_unused]] const Word t9=bit_and(t6,p2,32);
    [[maybe_unused]] const Word t10=popcount(t9,32);
    [[maybe_unused]] const Word t11=bit_and(t10,p3,8);
    s.set_flag(514,equal(t11,p1,8));
    s.retire();
}
void op_CMP_436e8bbc155966d3(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(12,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(24,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,1);
    [[maybe_unused]] const Word t4=t3;
    s.set_flag(512,less(t4,p2,8));
    s.set_flag(516,((t4^p2^(t4-p2))>>4)&1);
    s.set_flag(523,sborrow(t4,p2,8));
    [[maybe_unused]] const Word t7=sub(t4,p2,8);
    s.set_flag(519,sless(t7,p2,8));
    s.set_flag(518,equal(t7,p2,8));
    [[maybe_unused]] const Word t10=bit_and(t7,p3,8);
    [[maybe_unused]] const Word t11=popcount(t10,8);
    [[maybe_unused]] const Word t12=bit_and(t11,p1,8);
    s.set_flag(514,equal(t12,p2,8));
    s.retire();
}
void op_CMP_4387d52959db1bdd(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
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
void op_CMP_440802662623f233(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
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
void op_CMP_442a6554f3634edb(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    [[maybe_unused]] const Word t2=t1;
    s.set_flag(512,less(t2,p1,8));
    s.set_flag(516,((t2^p1^(t2-p1))>>4)&1);
    s.set_flag(523,sborrow(t2,p1,8));
    [[maybe_unused]] const Word t5=sub(t2,p1,8);
    s.set_flag(519,sless(t5,p2,8));
    s.set_flag(518,equal(t5,p2,8));
    [[maybe_unused]] const Word t8=bit_and(t5,p3,8);
    [[maybe_unused]] const Word t9=popcount(t8,8);
    [[maybe_unused]] const Word t10=bit_and(t9,p1,8);
    s.set_flag(514,equal(t10,p2,8));
    s.retire();
}
void op_CMP_444260bca38b7388(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    [[maybe_unused]] const Word t2=t1;
    s.set_flag(512,less(t2,s.reg(8,4),32));
    s.set_flag(516,((t2^s.reg(8,4)^(t2-s.reg(8,4)))>>4)&1);
    s.set_flag(523,sborrow(t2,s.reg(8,4),32));
    [[maybe_unused]] const Word t5=sub(t2,s.reg(8,4),32);
    s.set_flag(519,sless(t5,p1,32));
    s.set_flag(518,equal(t5,p1,32));
    [[maybe_unused]] const Word t8=bit_and(t5,p2,32);
    [[maybe_unused]] const Word t9=popcount(t8,32);
    [[maybe_unused]] const Word t10=bit_and(t9,p3,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
void op_CMP_44b314eb5d393abe(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(4,4),2);
    [[maybe_unused]] const Word t1=t0;
    s.set_flag(512,less(t1,s.reg(8,2),16));
    s.set_flag(516,((t1^s.reg(8,2)^(t1-s.reg(8,2)))>>4)&1);
    s.set_flag(523,sborrow(t1,s.reg(8,2),16));
    [[maybe_unused]] const Word t4=sub(t1,s.reg(8,2),16);
    s.set_flag(519,sless(t4,p0,16));
    s.set_flag(518,equal(t4,p0,16));
    [[maybe_unused]] const Word t7=bit_and(t4,p1,16);
    [[maybe_unused]] const Word t8=popcount(t7,16);
    [[maybe_unused]] const Word t9=bit_and(t8,p2,8);
    s.set_flag(514,equal(t9,p0,8));
    s.retire();
}
void op_CMP_44b895dfced3f204(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(12,4),4);
    [[maybe_unused]] const Word t1=t0;
    s.set_flag(512,less(s.reg(8,4),t1,32));
    s.set_flag(516,((s.reg(8,4)^t1^(s.reg(8,4)-t1))>>4)&1);
    s.set_flag(523,sborrow(s.reg(8,4),t1,32));
    [[maybe_unused]] const Word t4=sub(s.reg(8,4),t1,32);
    s.set_flag(519,sless(t4,p0,32));
    s.set_flag(518,equal(t4,p0,32));
    [[maybe_unused]] const Word t7=bit_and(t4,p1,32);
    [[maybe_unused]] const Word t8=popcount(t7,32);
    [[maybe_unused]] const Word t9=bit_and(t8,p2,8);
    s.set_flag(514,equal(t9,p0,8));
    s.retire();
}
void op_CMP_44dcfffe306d71ea(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    [[maybe_unused]] const Word t2=t1;
    s.set_flag(512,less(t2,p1,8));
    s.set_flag(516,((t2^p1^(t2-p1))>>4)&1);
    s.set_flag(523,sborrow(t2,p1,8));
    [[maybe_unused]] const Word t5=sub(t2,p1,8);
    s.set_flag(519,sless(t5,p2,8));
    s.set_flag(518,equal(t5,p2,8));
    [[maybe_unused]] const Word t8=bit_and(t5,p3,8);
    [[maybe_unused]] const Word t9=popcount(t8,8);
    [[maybe_unused]] const Word t10=bit_and(t9,p0,8);
    s.set_flag(514,equal(t10,p2,8));
    s.retire();
}
void op_CMP_44dfd0ffc9a2e232(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    [[maybe_unused]] const Word t3=t2;
    s.set_flag(512,less(t3,s.reg(12,4),32));
    s.set_flag(516,((t3^s.reg(12,4)^(t3-s.reg(12,4)))>>4)&1);
    s.set_flag(523,sborrow(t3,s.reg(12,4),32));
    [[maybe_unused]] const Word t6=sub(t3,s.reg(12,4),32);
    s.set_flag(519,sless(t6,p2,32));
    s.set_flag(518,equal(t6,p2,32));
    [[maybe_unused]] const Word t9=bit_and(t6,p3,32);
    [[maybe_unused]] const Word t10=popcount(t9,32);
    [[maybe_unused]] const Word t11=bit_and(t10,p4,8);
    s.set_flag(514,equal(t11,p2,8));
    s.retire();
}
void op_CMP_4533721d523debba(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    [[maybe_unused]] const Word t2=t1;
    s.set_flag(512,less(s.reg(12,1),t2,8));
    s.set_flag(516,((s.reg(12,1)^t2^(s.reg(12,1)-t2))>>4)&1);
    s.set_flag(523,sborrow(s.reg(12,1),t2,8));
    [[maybe_unused]] const Word t5=sub(s.reg(12,1),t2,8);
    s.set_flag(519,sless(t5,p1,8));
    s.set_flag(518,equal(t5,p1,8));
    [[maybe_unused]] const Word t8=bit_and(t5,p2,8);
    [[maybe_unused]] const Word t9=popcount(t8,8);
    [[maybe_unused]] const Word t10=bit_and(t9,p3,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
void op_CMP_45f4030a5feccb9c(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(12,1);
    s.set_flag(512,less(s.reg(4,1),t0,8));
    s.set_flag(516,((s.reg(4,1)^t0^(s.reg(4,1)-t0))>>4)&1);
    s.set_flag(523,sborrow(s.reg(4,1),t0,8));
    [[maybe_unused]] const Word t3=sub(s.reg(4,1),t0,8);
    s.set_flag(519,sless(t3,p0,8));
    s.set_flag(518,equal(t3,p0,8));
    [[maybe_unused]] const Word t6=bit_and(t3,p1,8);
    [[maybe_unused]] const Word t7=popcount(t6,8);
    [[maybe_unused]] const Word t8=bit_and(t7,p2,8);
    s.set_flag(514,equal(t8,p0,8));
    s.retire();
}
void op_CMP_465da47c82821b3a(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    [[maybe_unused]] const Word t3=t2;
    s.set_flag(512,less(t3,p1,32));
    s.set_flag(516,((t3^p1^(t3-p1))>>4)&1);
    s.set_flag(523,sborrow(t3,p1,32));
    [[maybe_unused]] const Word t6=sub(t3,p1,32);
    s.set_flag(519,sless(t6,p1,32));
    s.set_flag(518,equal(t6,p1,32));
    [[maybe_unused]] const Word t9=bit_and(t6,p2,32);
    [[maybe_unused]] const Word t10=popcount(t9,32);
    [[maybe_unused]] const Word t11=bit_and(t10,p3,8);
    s.set_flag(514,equal(t11,p1,8));
    s.retire();
}
void op_CMP_4750767f88737ded(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,1);
    [[maybe_unused]] const Word t4=t3;
    s.set_flag(512,less(t4,p2,8));
    s.set_flag(516,((t4^p2^(t4-p2))>>4)&1);
    s.set_flag(523,sborrow(t4,p2,8));
    [[maybe_unused]] const Word t7=sub(t4,p2,8);
    s.set_flag(519,sless(t7,p2,8));
    s.set_flag(518,equal(t7,p2,8));
    [[maybe_unused]] const Word t10=bit_and(t7,p3,8);
    [[maybe_unused]] const Word t11=popcount(t10,8);
    [[maybe_unused]] const Word t12=bit_and(t11,p1,8);
    s.set_flag(514,equal(t12,p2,8));
    s.retire();
}
void op_CMP_481863556befb3b6(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=s.reg(8,2);
    s.set_flag(512,less(t0,p0,16));
    s.set_flag(516,((t0^p0^(t0-p0))>>4)&1);
    s.set_flag(523,sborrow(t0,p0,16));
    [[maybe_unused]] const Word t3=sub(t0,p0,16);
    s.set_flag(519,sless(t3,p1,16));
    s.set_flag(518,equal(t3,p1,16));
    [[maybe_unused]] const Word t6=bit_and(t3,p2,16);
    [[maybe_unused]] const Word t7=popcount(t6,16);
    [[maybe_unused]] const Word t8=bit_and(t7,p3,8);
    s.set_flag(514,equal(t8,p1,8));
    s.retire();
}
void op_CMP_484d5d5a89cff99c(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(0,4),1);
    [[maybe_unused]] const Word t1=t0;
    s.set_flag(512,less(s.reg(12,1),t1,8));
    s.set_flag(516,((s.reg(12,1)^t1^(s.reg(12,1)-t1))>>4)&1);
    s.set_flag(523,sborrow(s.reg(12,1),t1,8));
    [[maybe_unused]] const Word t4=sub(s.reg(12,1),t1,8);
    s.set_flag(519,sless(t4,p0,8));
    s.set_flag(518,equal(t4,p0,8));
    [[maybe_unused]] const Word t7=bit_and(t4,p1,8);
    [[maybe_unused]] const Word t8=popcount(t7,8);
    [[maybe_unused]] const Word t9=bit_and(t8,p2,8);
    s.set_flag(514,equal(t9,p0,8));
    s.retire();
}
void op_CMP_4882212062e33d8c(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    [[maybe_unused]] const Word t3=t2;
    s.set_flag(512,less(t3,s.reg(28,4),32));
    s.set_flag(516,((t3^s.reg(28,4)^(t3-s.reg(28,4)))>>4)&1);
    s.set_flag(523,sborrow(t3,s.reg(28,4),32));
    [[maybe_unused]] const Word t6=sub(t3,s.reg(28,4),32);
    s.set_flag(519,sless(t6,p1,32));
    s.set_flag(518,equal(t6,p1,32));
    [[maybe_unused]] const Word t9=bit_and(t6,p2,32);
    [[maybe_unused]] const Word t10=popcount(t9,32);
    [[maybe_unused]] const Word t11=bit_and(t10,p3,8);
    s.set_flag(514,equal(t11,p1,8));
    s.retire();
}
void op_CMP_48e5748a09f47ff6(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    [[maybe_unused]] const Word t4=t3;
    s.set_flag(512,less(t4,s.reg(12,4),32));
    s.set_flag(516,((t4^s.reg(12,4)^(t4-s.reg(12,4)))>>4)&1);
    s.set_flag(523,sborrow(t4,s.reg(12,4),32));
    [[maybe_unused]] const Word t7=sub(t4,s.reg(12,4),32);
    s.set_flag(519,sless(t7,p2,32));
    s.set_flag(518,equal(t7,p2,32));
    [[maybe_unused]] const Word t10=bit_and(t7,p3,32);
    [[maybe_unused]] const Word t11=popcount(t10,32);
    [[maybe_unused]] const Word t12=bit_and(t11,p4,8);
    s.set_flag(514,equal(t12,p2,8));
    s.retire();
}
void op_CMP_48ee1f942b51d26c(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    [[maybe_unused]] const Word t2=t1;
    s.set_flag(512,less(s.reg(8,1),t2,8));
    s.set_flag(516,((s.reg(8,1)^t2^(s.reg(8,1)-t2))>>4)&1);
    s.set_flag(523,sborrow(s.reg(8,1),t2,8));
    [[maybe_unused]] const Word t5=sub(s.reg(8,1),t2,8);
    s.set_flag(519,sless(t5,p1,8));
    s.set_flag(518,equal(t5,p1,8));
    [[maybe_unused]] const Word t8=bit_and(t5,p2,8);
    [[maybe_unused]] const Word t9=popcount(t8,8);
    [[maybe_unused]] const Word t10=bit_and(t9,p0,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
void op_CMP_48f07c074d299522(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=s.load(s.reg(12,4),2);
    [[maybe_unused]] const Word t1=t0;
    s.set_flag(512,less(t1,p0,16));
    s.set_flag(516,((t1^p0^(t1-p0))>>4)&1);
    s.set_flag(523,sborrow(t1,p0,16));
    [[maybe_unused]] const Word t4=sub(t1,p0,16);
    s.set_flag(519,sless(t4,p1,16));
    s.set_flag(518,equal(t4,p1,16));
    [[maybe_unused]] const Word t7=bit_and(t4,p2,16);
    [[maybe_unused]] const Word t8=popcount(t7,16);
    [[maybe_unused]] const Word t9=bit_and(t8,p3,8);
    s.set_flag(514,equal(t9,p1,8));
    s.retire();
}
void op_CMP_4925e32273d01628(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.reg(0,2);
    s.set_flag(512,less(s.reg(20,2),t0,16));
    s.set_flag(516,((s.reg(20,2)^t0^(s.reg(20,2)-t0))>>4)&1);
    s.set_flag(523,sborrow(s.reg(20,2),t0,16));
    [[maybe_unused]] const Word t3=sub(s.reg(20,2),t0,16);
    s.set_flag(519,sless(t3,p0,16));
    s.set_flag(518,equal(t3,p0,16));
    [[maybe_unused]] const Word t6=bit_and(t3,p1,16);
    [[maybe_unused]] const Word t7=popcount(t6,16);
    [[maybe_unused]] const Word t8=bit_and(t7,p2,8);
    s.set_flag(514,equal(t8,p0,8));
    s.retire();
}
void op_CMP_4947df29a324447a(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=s.reg(24,4);
    s.set_flag(512,less(t0,p0,32));
    s.set_flag(516,((t0^p0^(t0-p0))>>4)&1);
    s.set_flag(523,sborrow(t0,p0,32));
    [[maybe_unused]] const Word t3=sub(t0,p0,32);
    s.set_flag(519,sless(t3,p1,32));
    s.set_flag(518,equal(t3,p1,32));
    [[maybe_unused]] const Word t6=bit_and(t3,p0,32);
    [[maybe_unused]] const Word t7=popcount(t6,32);
    [[maybe_unused]] const Word t8=bit_and(t7,p2,8);
    s.set_flag(514,equal(t8,p1,8));
    s.retire();
}
void op_CMP_496e0f222b02e9a5(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=s.load(s.reg(12,4),2);
    [[maybe_unused]] const Word t1=t0;
    s.set_flag(512,less(t1,p0,16));
    s.set_flag(516,((t1^p0^(t1-p0))>>4)&1);
    s.set_flag(523,sborrow(t1,p0,16));
    [[maybe_unused]] const Word t4=sub(t1,p0,16);
    s.set_flag(519,sless(t4,p1,16));
    s.set_flag(518,equal(t4,p1,16));
    [[maybe_unused]] const Word t7=bit_and(t4,p2,16);
    [[maybe_unused]] const Word t8=popcount(t7,16);
    [[maybe_unused]] const Word t9=bit_and(t8,p3,8);
    s.set_flag(514,equal(t9,p1,8));
    s.retire();
}
void op_CMP_49990840718a5556(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    [[maybe_unused]] const Word t2=t1;
    s.set_flag(512,less(s.reg(8,1),t2,8));
    s.set_flag(516,((s.reg(8,1)^t2^(s.reg(8,1)-t2))>>4)&1);
    s.set_flag(523,sborrow(s.reg(8,1),t2,8));
    [[maybe_unused]] const Word t5=sub(s.reg(8,1),t2,8);
    s.set_flag(519,sless(t5,p1,8));
    s.set_flag(518,equal(t5,p1,8));
    [[maybe_unused]] const Word t8=bit_and(t5,p2,8);
    [[maybe_unused]] const Word t9=popcount(t8,8);
    [[maybe_unused]] const Word t10=bit_and(t9,p3,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
void op_CMP_49a12e8fd6d10f54(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(4,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,2);
    [[maybe_unused]] const Word t4=t3;
    s.set_flag(512,less(s.reg(24,2),t4,16));
    s.set_flag(516,((s.reg(24,2)^t4^(s.reg(24,2)-t4))>>4)&1);
    s.set_flag(523,sborrow(s.reg(24,2),t4,16));
    [[maybe_unused]] const Word t7=sub(s.reg(24,2),t4,16);
    s.set_flag(519,sless(t7,p2,16));
    s.set_flag(518,equal(t7,p2,16));
    [[maybe_unused]] const Word t10=bit_and(t7,p3,16);
    [[maybe_unused]] const Word t11=popcount(t10,16);
    [[maybe_unused]] const Word t12=bit_and(t11,p4,8);
    s.set_flag(514,equal(t12,p2,8));
    s.retire();
}
void op_CMP_49c4cb8004f4e276(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(0,4),2);
    [[maybe_unused]] const Word t1=t0;
    s.set_flag(512,less(s.reg(4,2),t1,16));
    s.set_flag(516,((s.reg(4,2)^t1^(s.reg(4,2)-t1))>>4)&1);
    s.set_flag(523,sborrow(s.reg(4,2),t1,16));
    [[maybe_unused]] const Word t4=sub(s.reg(4,2),t1,16);
    s.set_flag(519,sless(t4,p0,16));
    s.set_flag(518,equal(t4,p0,16));
    [[maybe_unused]] const Word t7=bit_and(t4,p1,16);
    [[maybe_unused]] const Word t8=popcount(t7,16);
    [[maybe_unused]] const Word t9=bit_and(t8,p2,8);
    s.set_flag(514,equal(t9,p0,8));
    s.retire();
}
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
void op_CMP_4ab6f58640da0fb7(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(28,4),4);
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
void op_CMP_4af496da421a916a(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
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
void op_CMP_4bbc0f018ec9f089(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(28,4),4);
    [[maybe_unused]] const Word t1=t0;
    s.set_flag(512,less(t1,s.reg(12,4),32));
    s.set_flag(516,((t1^s.reg(12,4)^(t1-s.reg(12,4)))>>4)&1);
    s.set_flag(523,sborrow(t1,s.reg(12,4),32));
    [[maybe_unused]] const Word t4=sub(t1,s.reg(12,4),32);
    s.set_flag(519,sless(t4,p0,32));
    s.set_flag(518,equal(t4,p0,32));
    [[maybe_unused]] const Word t7=bit_and(t4,p1,32);
    [[maybe_unused]] const Word t8=popcount(t7,32);
    [[maybe_unused]] const Word t9=bit_and(t8,p2,8);
    s.set_flag(514,equal(t9,p0,8));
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
void op_CMP_4c1af3c22e6adeec(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
    [[maybe_unused]] const Word t1=t0;
    s.set_flag(512,less(t1,s.reg(12,4),32));
    s.set_flag(516,((t1^s.reg(12,4)^(t1-s.reg(12,4)))>>4)&1);
    s.set_flag(523,sborrow(t1,s.reg(12,4),32));
    [[maybe_unused]] const Word t4=sub(t1,s.reg(12,4),32);
    s.set_flag(519,sless(t4,p0,32));
    s.set_flag(518,equal(t4,p0,32));
    [[maybe_unused]] const Word t7=bit_and(t4,p1,32);
    [[maybe_unused]] const Word t8=popcount(t7,32);
    [[maybe_unused]] const Word t9=bit_and(t8,p2,8);
    s.set_flag(514,equal(t9,p0,8));
    s.retire();
}
void op_CMP_4ca3d05958c36914(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(24,4);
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
void op_CMP_4d689ace1e3fe883(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(28,4),4);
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
void op_CMP_4d6cd3099ae63202(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(8,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    [[maybe_unused]] const Word t4=t3;
    s.set_flag(512,less(s.reg(24,4),t4,32));
    s.set_flag(516,((s.reg(24,4)^t4^(s.reg(24,4)-t4))>>4)&1);
    s.set_flag(523,sborrow(s.reg(24,4),t4,32));
    [[maybe_unused]] const Word t7=sub(s.reg(24,4),t4,32);
    s.set_flag(519,sless(t7,p1,32));
    s.set_flag(518,equal(t7,p1,32));
    [[maybe_unused]] const Word t10=bit_and(t7,p2,32);
    [[maybe_unused]] const Word t11=popcount(t10,32);
    [[maybe_unused]] const Word t12=bit_and(t11,p3,8);
    s.set_flag(514,equal(t12,p1,8));
    s.retire();
}
void op_CMP_4db9011dae10858d(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(8,4),p0,32);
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
void op_CMP_4ddd3f7699391b45(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    [[maybe_unused]] const Word t2=t1;
    s.set_flag(512,less(t2,s.reg(20,4),32));
    s.set_flag(516,((t2^s.reg(20,4)^(t2-s.reg(20,4)))>>4)&1);
    s.set_flag(523,sborrow(t2,s.reg(20,4),32));
    [[maybe_unused]] const Word t5=sub(t2,s.reg(20,4),32);
    s.set_flag(519,sless(t5,p1,32));
    s.set_flag(518,equal(t5,p1,32));
    [[maybe_unused]] const Word t8=bit_and(t5,p2,32);
    [[maybe_unused]] const Word t9=popcount(t8,32);
    [[maybe_unused]] const Word t10=bit_and(t9,p3,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
void op_CMP_4e3e099ba8cd0978(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,1);
    [[maybe_unused]] const Word t3=t2;
    s.set_flag(512,less(t3,p1,8));
    s.set_flag(516,((t3^p1^(t3-p1))>>4)&1);
    s.set_flag(523,sborrow(t3,p1,8));
    [[maybe_unused]] const Word t6=sub(t3,p1,8);
    s.set_flag(519,sless(t6,p2,8));
    s.set_flag(518,equal(t6,p2,8));
    [[maybe_unused]] const Word t9=bit_and(t6,p3,8);
    [[maybe_unused]] const Word t10=popcount(t9,8);
    [[maybe_unused]] const Word t11=bit_and(t10,p0,8);
    s.set_flag(514,equal(t11,p2,8));
    s.retire();
}
void op_CMP_4ea91d85872ef3df(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(24,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,1);
    [[maybe_unused]] const Word t4=t3;
    s.set_flag(512,less(t4,p2,8));
    s.set_flag(516,((t4^p2^(t4-p2))>>4)&1);
    s.set_flag(523,sborrow(t4,p2,8));
    [[maybe_unused]] const Word t7=sub(t4,p2,8);
    s.set_flag(519,sless(t7,p3,8));
    s.set_flag(518,equal(t7,p3,8));
    [[maybe_unused]] const Word t10=bit_and(t7,p4,8);
    [[maybe_unused]] const Word t11=popcount(t10,8);
    [[maybe_unused]] const Word t12=bit_and(t11,p1,8);
    s.set_flag(514,equal(t12,p3,8));
    s.retire();
}
void op_CMP_4f53f2f20c7b0452(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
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
    [[maybe_unused]] const Word t10=bit_and(t9,p1,8);
    s.set_flag(514,equal(t10,p2,8));
    s.retire();
}
void op_CMP_4f61d540479e1720(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=s.load(s.reg(16,4),4);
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
void op_CMP_4f8d4494a1ce7e03(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=s.reg(28,2);
    s.set_flag(512,less(t0,p0,16));
    s.set_flag(516,((t0^p0^(t0-p0))>>4)&1);
    s.set_flag(523,sborrow(t0,p0,16));
    [[maybe_unused]] const Word t3=sub(t0,p0,16);
    s.set_flag(519,sless(t3,p1,16));
    s.set_flag(518,equal(t3,p1,16));
    [[maybe_unused]] const Word t6=bit_and(t3,p2,16);
    [[maybe_unused]] const Word t7=popcount(t6,16);
    [[maybe_unused]] const Word t8=bit_and(t7,p3,8);
    s.set_flag(514,equal(t8,p1,8));
    s.retire();
}
void op_CMP_4fa4cb5a9123d177(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(12,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    [[maybe_unused]] const Word t4=t3;
    s.set_flag(512,less(t4,p1,32));
    s.set_flag(516,((t4^p1^(t4-p1))>>4)&1);
    s.set_flag(523,sborrow(t4,p1,32));
    [[maybe_unused]] const Word t7=sub(t4,p1,32);
    s.set_flag(519,sless(t7,p1,32));
    s.set_flag(518,equal(t7,p1,32));
    [[maybe_unused]] const Word t10=bit_and(t7,p2,32);
    [[maybe_unused]] const Word t11=popcount(t10,32);
    [[maybe_unused]] const Word t12=bit_and(t11,p3,8);
    s.set_flag(514,equal(t12,p1,8));
    s.retire();
}
void op_CMP_4fc8f7b9dd04c514(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(24,4),1);
    [[maybe_unused]] const Word t1=t0;
    s.set_flag(512,less(t1,p0,8));
    s.set_flag(516,((t1^p0^(t1-p0))>>4)&1);
    s.set_flag(523,sborrow(t1,p0,8));
    [[maybe_unused]] const Word t4=sub(t1,p0,8);
    s.set_flag(519,sless(t4,p1,8));
    s.set_flag(518,equal(t4,p1,8));
    [[maybe_unused]] const Word t7=bit_and(t4,p2,8);
    [[maybe_unused]] const Word t8=popcount(t7,8);
    [[maybe_unused]] const Word t9=bit_and(t8,p3,8);
    s.set_flag(514,equal(t9,p1,8));
    s.retire();
}
void op_CMP_4ffcae4b0a92b954(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(4,4),1);
    [[maybe_unused]] const Word t1=t0;
    s.set_flag(512,less(t1,s.reg(8,1),8));
    s.set_flag(516,((t1^s.reg(8,1)^(t1-s.reg(8,1)))>>4)&1);
    s.set_flag(523,sborrow(t1,s.reg(8,1),8));
    [[maybe_unused]] const Word t4=sub(t1,s.reg(8,1),8);
    s.set_flag(519,sless(t4,p0,8));
    s.set_flag(518,equal(t4,p0,8));
    [[maybe_unused]] const Word t7=bit_and(t4,p1,8);
    [[maybe_unused]] const Word t8=popcount(t7,8);
    [[maybe_unused]] const Word t9=bit_and(t8,p2,8);
    s.set_flag(514,equal(t9,p0,8));
    s.retire();
}
void op_COMISS_432c343ba0442116(Client& m,u32 pc) {
    Step s(m,pc,3);
    cmp32::reg(m,s,pc,cmp32::Op::comiss,6,1);
}
void op_COMISS_44f9a71785f3075d(Client& m,u32 pc) {
    Step s(m,pc,3);
    cmp32::reg(m,s,pc,cmp32::Op::comiss,1,7);
}
void op_COMISS_49cf33dec5e35565(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    cmp32::mem(m,s,pc,cmp32::Op::comiss,1,u32(p0+s.reg(0,4)));
}
void op_COMISS_4d2a0e8c7233150c(Client& m,u32 pc) {
    Step s(m,pc,3);
    cmp32::reg(m,s,pc,cmp32::Op::comiss,0,5);
}
void op_COMISS_4dbb4b572f4fbaaa(Client& m,u32 pc) {
    Step s(m,pc,3);
    cmp32::reg(m,s,pc,cmp32::Op::comiss,1,0);
}
void op_CVTSI2SS_479d6df3b71eb0df(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    sse32::cvtsi2ss_mem(m,s,pc,7,u32(p0+s.reg(28,4)));
}
void op_CVTSI2SS_4cc2d8e96d81f285(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::cvtsi2ss_reg(m,s,pc,1,12);
}
void op_CVTTSS2SI_469fe8ae8f65b9d6(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    sse32::cvttss2si_mem(m,s,pc,0,u32(p0+s.reg(24,4)));
}
void op_CVTTSS2SI_4f2a83f0cb728a92(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::cvttss2si_reg(m,s,pc,28,0);
}
void op_DIVSS_410ea67292d35828(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    sse32::mem(m,s,pc,sse32::Op::div,4,u32(p0+s.reg(16,4)));
}
void op_DIVSS_43377709f1b2971f(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::div,7,2);
}
void op_DIVSS_47b0356dff4aca42(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    sse32::mem(m,s,pc,sse32::Op::div,0,u32(p0+s.reg(24,4)));
}
void op_DIVSS_48868fd5e42d4ffe(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::div,1,0);
}
void op_DIVSS_4908450a8986f5c2(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    sse32::mem(m,s,pc,sse32::Op::div,0,u32(p0+s.reg(28,4)));
}
void op_DIVSS_4c755cf5937f70ef(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::div,3,6);
}
void op_DIV_48e004dae38209cc(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    whole::wide_integer<whole::Wide::div>(s,s.load(u32(s.reg(24,4)+p0),4),pc);
    s.retire();
}
void op_DIV_4ff09c320aed41d8(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    whole::wide_integer<whole::Wide::div>(s,s.load(p0,4),pc);
    s.retire();
}
void op_FADD_47b86abfaa3016ed(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,4},1,4,3,2,u32(p0+s.reg(16,4)),4,pcode::FpOp::add,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FADD_499b805f58e7ffe3(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,7},1,4,3,2,u32(p0+s.reg(16,4)),4,pcode::FpOp::add,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FADD_4bd9453d990a126b(Client& m,u32 pc) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).binary(Insn{pc,2},0,1,pcode::FpOp::add,2,0,false,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FADD_4e3da75c5441d76e(Client& m,u32 pc) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).binary(Insn{pc,2},0,1,pcode::FpOp::add,0,5,false,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FCOMIP_4ea5a2864aba1574(Client& m,u32 pc) {
    Step s(m,pc,2);
    u8 flags{};
    const Status status=m.x87.with_memory(m.ram).compare(Insn{pc,2},0,1,3,1,false,&flags);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.set_flag(512,(flags>>0)&1u);
    s.set_flag(514,(flags>>2)&1u);
    s.set_flag(518,(flags>>6)&1u);
    s.set_flag(523,0);
    s.set_flag(516,0);
    s.set_flag(519,0);
    s.retire();
}
void op_FCOMP_4234a46ba79a462e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    const Status status=m.x87.with_memory(m.ram).compare_mem(Insn{pc,6},1,5,3,2,u32(p0+s.reg(12,4)),8,true);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FCOMP_4a5d8fcc7fc5dce2(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    const Status status=m.x87.with_memory(m.ram).compare_mem(Insn{pc,7},1,5,3,2,u32(p0+s.reg(16,4)),4,true);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FCOMP_4e5d4db9da20cc92(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    const Status status=m.x87.with_memory(m.ram).compare_mem(Insn{pc,6},1,5,3,2,u32(p0+s.reg(4,4)),8,true);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FDIV_43a1df1558932b55(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,3},1,4,3,2,u32(p0+s.reg(24,4)),4,pcode::FpOp::divide,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FDIV_46ae733fe7ec8ecd(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,4},1,4,3,2,u32(p0+s.reg(16,4)),8,pcode::FpOp::divide,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FDIV_4ae92aed49d69a25(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,6},1,4,3,2,u32(p0+s.reg(24,4)),4,pcode::FpOp::divide,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FIDIV_4621d220b27a33d1(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    const Status status=m.x87.with_memory(m.ram).binary_int_mem(Insn{pc,3},1,4,3,2,u32(p0+s.reg(4,4)),4,pcode::FpOp::divide);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FIMUL_4d0d81dbca49854c(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    const Status status=m.x87.with_memory(m.ram).binary_int_mem(Insn{pc,3},1,4,3,2,u32(p0+s.reg(28,4)),4,pcode::FpOp::multiply);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FIMUL_4dca23b733345b05(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    const Status status=m.x87.with_memory(m.ram).binary_int_mem(Insn{pc,4},1,4,3,2,u32(p0+s.reg(16,4)),4,pcode::FpOp::multiply);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FISTP_4ca5f43373660c0d(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    const Status status=m.x87.with_memory(m.ram).fistp_m64(Insn{pc,7},1,2,11,u32(p0+s.reg(16,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FLDZ_435f850761dbc3a5(Client& m,u32 pc) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).fldz(Insn{pc,2},0,1);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FLD_46ab17f952d2b877(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    const Status status=m.x87.with_memory(m.ram).fld_m32(Insn{pc,7},2,13,12,u32(p0+s.reg(0,4)*4));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FLD_4c04251ecabfe4a6(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    const Status status=m.x87.with_memory(m.ram).fld_m64(Insn{pc,4},3,14,13,u32(p0+s.reg(20,4)+s.reg(0,4)*8));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FLD_4efc0fe86aeff4e7(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    const Status status=m.x87.with_memory(m.ram).fld_m64(Insn{pc,4},3,14,13,u32(p0+s.reg(4,4)+s.reg(0,4)*8));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FLD_4ff1b93af82c6494(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    const Status status=m.x87.with_memory(m.ram).fld_m32(Insn{pc,7},1,12,11,u32(p0+s.reg(16,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FMULP_45bd1edfb93ee5d4(Client& m,u32 pc) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).binary(Insn{pc,2},0,1,pcode::FpOp::multiply,7,0,false,true);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FMUL_445c4e18f3d59a3a(Client& m,u32 pc,Word p0) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,2},0,3,2,1,u32(p0+s.reg(28,4)),4,pcode::FpOp::multiply,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FMUL_49bee11e0d201ebd(Client& m,u32 pc) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).binary(Insn{pc,2},0,1,pcode::FpOp::multiply,0,7,false,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FMUL_4a2148149270970e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,3},1,4,3,2,u32(p0+s.reg(4,4)),4,pcode::FpOp::multiply,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FSIN_41220ad5389b1151(Client& m,u32 pc) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).fsin(Insn{pc,2},0,1);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FSTP_401458f1b072f89a(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    const Status status=m.x87.with_memory(m.ram).fstp_m64(Insn{pc,7},2,3,4,u32(p0+s.reg(12,4)*8));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FSTP_4098afd5776ccff0(Client& m,u32 pc,Word p0) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).fstp_m64(Insn{pc,2},0,1,2,u32(p0+s.reg(28,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FSTP_415b70f6051e489f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    const Status status=m.x87.with_memory(m.ram).fstp_m32(Insn{pc,3},2,3,4,u32(p0+s.reg(8,4)+s.reg(24,4)*4));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FSTP_443b04f2550f2ef9(Client& m,u32 pc) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).fstp_st(Insn{pc,2},0,0);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FSUBRP_4bb0454f70de27ba(Client& m,u32 pc) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).binary(Insn{pc,2},0,1,pcode::FpOp::subtract,5,0,true,true);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FSUBR_4166798b3bc035f6(Client& m,u32 pc) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).binary(Insn{pc,2},0,1,pcode::FpOp::subtract,0,2,true,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FSUB_4b894986672d7198(Client& m,u32 pc,Word p0) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,2},0,3,2,1,u32(p0+s.reg(24,4)),4,pcode::FpOp::subtract,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FUCOMIP_4b989799ae665d3a(Client& m,u32 pc) {
    Step s(m,pc,2);
    u8 flags{};
    const Status status=m.x87.with_memory(m.ram).compare(Insn{pc,2},0,1,1,1,true,&flags);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.set_flag(512,(flags>>0)&1u);
    s.set_flag(514,(flags>>2)&1u);
    s.set_flag(518,(flags>>6)&1u);
    s.set_flag(523,0);
    s.set_flag(516,0);
    s.set_flag(519,0);
    s.retire();
}
void op_FUCOMP_4f2398c7e4c6d3ef(Client& m,u32 pc) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).compare(Insn{pc,2},0,2,1,1,true,nullptr);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_IMUL_4567b279b4ace09b(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=sext(s.reg(28,4),32,64);
    [[maybe_unused]] const Word t1=sext(p0,32,64);
    [[maybe_unused]] const Word t2=mul(t0,t1,64);
    s.put(28,4,subpiece(t2,p1,32));
    [[maybe_unused]] const Word t4=subpiece(t2,p2,32);
    [[maybe_unused]] const Word t5=sext(s.reg(28,4),32,64);
    s.set_flag(512,not_equal(t5,t2,64));
    s.set_flag(523,s.flag(512));
    s.invalidate(514);
    s.invalidate(516);
    s.invalidate(518);
    s.invalidate(519);
    s.retire();
}
void op_IMUL_458b91b2b53c3d44(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=sext(s.reg(8,2),16,32);
    [[maybe_unused]] const Word t1=sext(s.reg(12,2),16,32);
    [[maybe_unused]] const Word t2=mul(t0,t1,32);
    s.put(8,2,subpiece(t2,p0,16));
    [[maybe_unused]] const Word t4=subpiece(t2,p1,16);
    [[maybe_unused]] const Word t5=sext(s.reg(8,2),16,32);
    s.set_flag(512,not_equal(t5,t2,32));
    s.set_flag(523,s.flag(512));
    s.invalidate(514);
    s.invalidate(516);
    s.invalidate(518);
    s.invalidate(519);
    s.retire();
}
void op_IMUL_47d32204e3f009c4(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=sext(s.reg(0,4),32,64);
    [[maybe_unused]] const Word t2=s.load(t0,4);
    [[maybe_unused]] const Word t3=sext(t2,32,64);
    [[maybe_unused]] const Word t4=mul(t1,t3,64);
    s.put(0,4,subpiece(t4,p1,32));
    [[maybe_unused]] const Word t6=subpiece(t4,p0,32);
    [[maybe_unused]] const Word t7=sext(s.reg(0,4),32,64);
    s.set_flag(512,not_equal(t7,t4,64));
    s.set_flag(523,s.flag(512));
    s.invalidate(514);
    s.invalidate(516);
    s.invalidate(518);
    s.invalidate(519);
    s.retire();
}
void op_IMUL_47f45b8cd2eb9aa8(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=sext(s.reg(12,4),32,64);
    [[maybe_unused]] const Word t2=s.load(t0,4);
    [[maybe_unused]] const Word t3=sext(t2,32,64);
    [[maybe_unused]] const Word t4=mul(t1,t3,64);
    s.put(12,4,subpiece(t4,p1,32));
    [[maybe_unused]] const Word t6=subpiece(t4,p2,32);
    [[maybe_unused]] const Word t7=sext(s.reg(12,4),32,64);
    s.set_flag(512,not_equal(t7,t4,64));
    s.set_flag(523,s.flag(512));
    s.invalidate(514);
    s.invalidate(516);
    s.invalidate(518);
    s.invalidate(519);
    s.retire();
}
void op_IMUL_4880741ac1c4ebc5(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=sext(s.reg(20,4),32,64);
    [[maybe_unused]] const Word t1=sext(p0,32,64);
    [[maybe_unused]] const Word t2=mul(t0,t1,64);
    s.put(20,4,subpiece(t2,p1,32));
    [[maybe_unused]] const Word t4=subpiece(t2,p2,32);
    [[maybe_unused]] const Word t5=sext(s.reg(20,4),32,64);
    s.set_flag(512,not_equal(t5,t2,64));
    s.set_flag(523,s.flag(512));
    s.invalidate(514);
    s.invalidate(516);
    s.invalidate(518);
    s.invalidate(519);
    s.retire();
}
void op_IMUL_4975c3983cb8b2c7(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=sext(s.reg(0,4),32,64);
    [[maybe_unused]] const Word t1=sext(s.reg(12,4),32,64);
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
void op_IMUL_4bcc8c1fbddef939(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=sext(s.reg(28,4),32,64);
    [[maybe_unused]] const Word t1=sext(s.reg(4,4),32,64);
    [[maybe_unused]] const Word t2=mul(t0,t1,64);
    s.put(28,4,subpiece(t2,p0,32));
    [[maybe_unused]] const Word t4=subpiece(t2,p1,32);
    [[maybe_unused]] const Word t5=sext(s.reg(28,4),32,64);
    s.set_flag(512,not_equal(t5,t2,64));
    s.set_flag(523,s.flag(512));
    s.invalidate(514);
    s.invalidate(516);
    s.invalidate(518);
    s.invalidate(519);
    s.retire();
}
void op_IMUL_4c5f4caa0a628757(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=sext(s.reg(0,1),8,16);
    [[maybe_unused]] const Word t1=sext(s.reg(8,1),8,16);
    s.put(0,2,mul(t0,t1,16));
    [[maybe_unused]] const Word t3=sext(s.reg(0,1),8,16);
    s.set_flag(512,not_equal(t3,s.reg(0,2),16));
    s.set_flag(523,s.flag(512));
    s.invalidate(514);
    s.invalidate(516);
    s.invalidate(518);
    s.invalidate(519);
    s.retire();
}
bool op_JGE_484ab18ea135d162(Client& m,u32 pc) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
    const bool taken=t0!=0;
    s.retire();
    return taken;
}
void op_LEA_40198dc3b12f2414(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(24,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(0,4,t2);
    s.retire();
}
void op_LEA_404dd8ad21e01716(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    s.put(12,4,t0);
    s.retire();
}
void op_LEA_408434d40fc412fe(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(24,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(28,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(8,4,t2);
    s.retire();
}
void op_LEA_40c88715bcaa062d(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    s.put(4,4,t1);
    s.retire();
}
void op_LEA_40d375cd8470afe6(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(12,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(24,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(24,4,t2);
    s.retire();
}
void op_LEA_411b01ae1cc0d0e3(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(28,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(0,4,t2);
    s.retire();
}
void op_LEA_412a686e184dcc04(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(4,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(28,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(0,4,t2);
    s.retire();
}
void op_LEA_4246017baa0e42e1(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(20,4),t0,32);
    s.put(20,4,t1);
    s.retire();
}
void op_LEA_424d0daed698f60c(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    s.put(8,4,t1);
    s.retire();
}
void op_LEA_42676b44cda9e5d8(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    s.put(4,4,t0);
    s.retire();
}
void op_LEA_43f087e91bbdb923(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(24,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(0,4,t2);
    s.retire();
}
void op_LEA_4417fb230e981c0f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(12,4),t0,32);
    s.put(0,4,t1);
    s.retire();
}
void op_LEA_44fa01e539717096(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    s.put(8,4,t1);
    s.retire();
}
void op_LEA_450d49b9fa62334e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    s.put(4,4,t1);
    s.retire();
}
void op_LEA_454e679dbc659ea4(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(8,4,t2);
    s.retire();
}
void op_LEA_455a47dda4632dea(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(12,4),t0,32);
    s.put(24,4,t1);
    s.retire();
}
void op_LEA_45bf54f201debe38(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(8,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(8,4,t2);
    s.retire();
}
void op_LEA_462e59af05671531(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    s.put(0,4,t1);
    s.retire();
}
void op_LEA_4664913c2c76f4ce(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(p0,t0,32);
    s.put(0,4,t1);
    s.retire();
}
void op_LEA_4666da2c94455e6c(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    s.put(8,4,t1);
    s.retire();
}
void op_LEA_46d2cbf4e34a1aa8(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(24,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(0,4,t2);
    s.retire();
}
void op_LEA_471cec46e0745dd7(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(24,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(8,4,t2);
    s.retire();
}
void op_LEA_47382ef4505b04bb(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    s.put(8,4,t1);
    s.retire();
}
void op_LEA_47737a35e8704282(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(8,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(0,4,t2);
    s.retire();
}
void op_LEA_47de41aa592994fa(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
    s.put(8,4,t1);
    s.retire();
}
void op_LEA_47ed413d2b050a9a(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(28,4,t2);
    s.retire();
}
void op_LEA_48c7740b6b323799(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    s.put(24,4,t1);
    s.retire();
}
void op_LEA_48ff98a2a0feafef(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(28,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(24,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(0,4,t2);
    s.retire();
}
void op_LEA_499be2b6de5667d8(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(p0,t0,32);
    s.put(4,4,t1);
    s.retire();
}
void op_LEA_4a8e9a4ce56fdb04(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
    s.put(4,4,t0);
    s.retire();
}
void op_LEA_4b0e1d6fbb9708a8(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(20,4),t0,32);
    s.put(0,4,t1);
    s.retire();
}
void op_LEA_4bb3f436f0cb56ac(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(24,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(8,4,t2);
    s.retire();
}
void op_LEA_4be34db0e74505c0(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
    s.put(24,4,t1);
    s.retire();
}
void op_LEA_4c8b1d8e183be21c(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(28,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(28,4,t2);
    s.retire();
}
void op_LEA_4ca7940eac680392(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    s.put(8,4,t1);
    s.retire();
}
void op_LEA_4cedfccadff6b0ea(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    s.put(20,4,t1);
    s.retire();
}
void op_LEA_4dce7c7e019454eb(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    s.put(12,4,t1);
    s.retire();
}
void op_LEA_4de290ab283086c9(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    s.put(0,4,t1);
    s.retire();
}
void op_LEA_4f60b5f43124f5eb(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(28,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(24,4,t2);
    s.retire();
}
void op_MAXPS_426287dbac9872f0(Client& m,u32 pc) {
    Step s(m,pc,3);
    packed_math::reg(m,s,pc,packed_math::Op::max,0,1);
}
void op_MOVAPS_404b4a4aae900103(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.retire();
    m.xmm[6]=m.xmm[7];
}
void op_MOVAPS_469ad38bce08a4ed(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.retire();
    m.xmm[2]=m.xmm[5];
}
void op_MOVAPS_4aca93186a6fc766(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.retire();
    m.xmm[1]=m.xmm[6];
}
void op_MOVAPS_4d83ba315cd632b7(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.retire();
    m.xmm[0]=m.xmm[3];
}
void op_MOVSS_400187d37b721c82(Client& m,u32 pc) {
    Step s(m,pc,4);
    s.store(s.reg(12,4),4,xmm_scalar(m.xmm[2],pc));
    s.retire();
}
void op_MOVSS_40e2fcd36c864bef(Client& m,u32 pc) {
    Step s(m,pc,4);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(s.reg(4,4),4)));
    s.retire();
    m.xmm[6]=loaded;
}
void op_MOVSS_4105ed1506b0ddfc(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(s.reg(20,4),p0,32),4)));
    s.retire();
    m.xmm[7]=loaded;
}
void op_MOVSS_412ca859e5f67feb(Client& m,u32 pc) {
    Step s(m,pc,4);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(s.reg(28,4),4)));
    s.retire();
    m.xmm[0]=loaded;
}
void op_MOVSS_420ec3cc401d1992(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(s.reg(20,4),p0,32),4)));
    s.retire();
    m.xmm[3]=loaded;
}
void op_MOVSS_4212d463802a334b(Client& m,u32 pc) {
    Step s(m,pc,4);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(s.reg(28,4),4)));
    s.retire();
    m.xmm[2]=loaded;
}
void op_MOVSS_4355c06157083fa2(Client& m,u32 pc) {
    Step s(m,pc,4);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(s.reg(4,4),4)));
    s.retire();
    m.xmm[0]=loaded;
}
void op_MOVSS_43a809b8cf66db1b(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(s.reg(0,4),p0,32),4)));
    s.retire();
    m.xmm[5]=loaded;
}
void op_MOVSS_446ec3f896c2b8bb(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(s.reg(0,4),mul(s.reg(20,4),p0,32),32),4)));
    s.retire();
    m.xmm[0]=loaded;
}
void op_MOVSS_454f722ba544bc87(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(s.reg(4,4),p0,32),4)));
    s.retire();
    m.xmm[1]=loaded;
}
void op_MOVSS_4661b7c4d52c8040(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    s.store(add(s.reg(12,4),p0,32),4,xmm_scalar(m.xmm[1],pc));
    s.retire();
}
void op_MOVSS_46ff3f242c74eb2d(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    s.store(add(s.reg(0,4),p0,32),4,xmm_scalar(m.xmm[0],pc));
    s.retire();
}
void op_MOVSS_47282ecf0dd56432(Client& m,u32 pc,Word p0) {
    Step s(m,pc,9);
    s.store(add(p0,s.reg(16,4),32),4,xmm_scalar(m.xmm[5],pc));
    s.retire();
}
void op_MOVSS_4778f338ba1b3526(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,6);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(add(p0,s.reg(28,4),32),mul(s.reg(12,4),p1,32),32),4)));
    s.retire();
    m.xmm[0]=loaded;
}
void op_MOVSS_47ad2923ac83d2e9(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,6);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(add(p0,s.reg(16,4),32),mul(s.reg(4,4),p1,32),32),4)));
    s.retire();
    m.xmm[5]=loaded;
}
void op_MOVSS_47b38f8e0b55b873(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(s.reg(20,4),p0,32),4)));
    s.retire();
    m.xmm[1]=loaded;
}
void op_MOVSS_47dd50b2cbef6dd4(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    s.store(add(s.reg(4,4),mul(s.reg(12,4),p0,32),32),4,xmm_scalar(m.xmm[0],pc));
    s.retire();
}
void op_MOVSS_49224b9eed8e3cbb(Client& m,u32 pc) {
    Step s(m,pc,4);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(s.reg(12,4),4)));
    s.retire();
    m.xmm[6]=loaded;
}
void op_MOVSS_4a7e559a92aca1ae(Client& m,u32 pc) {
    Step s(m,pc,4);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(s.reg(8,4),4)));
    s.retire();
    m.xmm[7]=loaded;
}
void op_MOVSS_4bfa8408bb84825f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    s.store(add(s.reg(24,4),p0,32),4,xmm_scalar(m.xmm[0],pc));
    s.retire();
}
void op_MOVSS_4c06e2fec7233fbb(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    s.store(add(s.reg(20,4),p0,32),4,xmm_scalar(m.xmm[4],pc));
    s.retire();
}
void op_MOVSS_4c1b4dfa4a503106(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    s.store(p0,4,xmm_scalar(m.xmm[2],pc));
    s.retire();
}
void op_MOVSS_4c34e57fb17eb173(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,6);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(add(p0,s.reg(12,4),32),mul(s.reg(20,4),p1,32),32),4)));
    s.retire();
    m.xmm[0]=loaded;
}
void op_MOVSS_4cd10eba0e22be34(Client& m,u32 pc) {
    Step s(m,pc,4);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(s.reg(12,4),4)));
    s.retire();
    m.xmm[1]=loaded;
}
void op_MOVSS_4cf095cb299e9c54(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,6);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(add(p0,s.reg(0,4),32),mul(s.reg(12,4),p1,32),32),4)));
    s.retire();
    m.xmm[0]=loaded;
}
void op_MOVSS_4e1e272d618e06cc(Client& m,u32 pc) {
    Step s(m,pc,4);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(s.reg(28,4),4)));
    s.retire();
    m.xmm[1]=loaded;
}
void op_MOVSS_4e5a735e025c00f3(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(s.reg(8,4),mul(s.reg(28,4),p0,32),32),4)));
    s.retire();
    m.xmm[6]=loaded;
}
void op_MOVSS_4e5f8f361faa821f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(s.reg(28,4),p0,32),4)));
    s.retire();
    m.xmm[3]=loaded;
}
void op_MOVSS_4eb2f8fa6ad5a839(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,6);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(add(p0,s.reg(12,4),32),mul(s.reg(4,4),p1,32),32),4)));
    s.retire();
    m.xmm[1]=loaded;
}
void op_MOVSS_4ec33e70f5c6d84e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    s.store(add(s.reg(24,4),p0,32),4,xmm_scalar(m.xmm[2],pc));
    s.retire();
}
void op_MOVSS_4ef47a011dbc6508(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(s.reg(4,4),p0,32),4)));
    s.retire();
    m.xmm[0]=loaded;
}
void op_MOVSS_4f094bb75add68ed(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    s.store(add(s.reg(20,4),p0,32),4,xmm_scalar(m.xmm[3],pc));
    s.retire();
}
void op_MOVSS_4f78399881955db6(Client& m,u32 pc) {
    Step s(m,pc,5);
    s.store(s.reg(20,4),4,xmm_scalar(m.xmm[2],pc));
    s.retire();
}
void op_MOVSX_40455b0aca80e0ef(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(4,4),2);
    s.put(0,4,sext(t0,16,32));
    s.retire();
}
void op_MOVSX_42284049054f1fb8(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(12,4),1);
    s.put(0,4,sext(t0,8,32));
    s.retire();
}
void op_MOVSX_4253645195435743(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,1);
    s.put(24,4,sext(t2,8,32));
    s.retire();
}
void op_MOVSX_42dce32da8aef54a(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.put(8,4,sext(s.reg(0,1),8,32));
    s.retire();
}
void op_MOVSX_43fd565bbbb97181(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,2);
    s.put(8,4,sext(t2,16,32));
    s.retire();
}
void op_MOVSX_4b327ddf348525be(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(24,4),1);
    s.put(0,4,sext(t0,8,32));
    s.retire();
}
void op_MOVSX_4c7e64097b169eaa(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,2);
    s.put(20,4,sext(t1,16,32));
    s.retire();
}
void op_MOVSX_4e6992f7ddf3ac30(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,1);
    s.put(24,4,sext(t2,8,32));
    s.retire();
}
void op_MOVZX_401643598a403031(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(24,4,zext(t1,8,32));
    s.retire();
}
void op_MOVZX_403e986f81f7ad03(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(24,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,2);
    s.put(8,4,zext(t3,16,32));
    s.retire();
}
void op_MOVZX_40496ab9d3c40b0e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,2);
    s.put(24,4,zext(t2,16,32));
    s.retire();
}
void op_MOVZX_40bc3dfdf2b219ae(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(12,4),1);
    s.put(20,4,zext(t0,8,32));
    s.retire();
}
void op_MOVZX_40beba33c1834c9a(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,2);
    s.put(28,4,zext(t2,16,32));
    s.retire();
}
void op_MOVZX_40bf6490ac03a5fb(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.put(12,4,zext(s.reg(0,2),16,32));
    s.retire();
}
void op_MOVZX_40dd2047a3b9a83e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(4,4,zext(t1,8,32));
    s.retire();
}
void op_MOVZX_416fd49ed5a290c3(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,1);
    s.put(20,4,zext(t2,8,32));
    s.retire();
}
void op_MOVZX_41d867fdaf9f47d7(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,2);
    s.put(8,4,zext(t1,16,32));
    s.retire();
}
void op_MOVZX_42a1364afcc657b7(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(24,4),2);
    s.put(4,4,zext(t0,16,32));
    s.retire();
}
void op_MOVZX_42f5cc3acde54290(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,2);
    s.put(0,4,zext(t2,16,32));
    s.retire();
}
void op_MOVZX_432f15cc7f9b44ed(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(24,4),1);
    s.put(0,4,zext(t0,8,32));
    s.retire();
}
void op_MOVZX_4352af17fbedbc25(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.put(20,4,zext(s.reg(28,2),16,32));
    s.retire();
}
void op_MOVZX_436cd9bf7383719a(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(0,4),1);
    s.put(4,4,zext(t0,8,32));
    s.retire();
}
void op_MOVZX_4378f8ca9ae320cf(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,2);
    s.put(8,4,zext(t1,16,32));
    s.retire();
}
void op_MOVZX_4490116e25c28555(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(8,4),2);
    s.put(24,4,zext(t0,16,32));
    s.retire();
}
void op_MOVZX_44cd6ccbda0c2625(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(4,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,1);
    s.put(4,4,zext(t3,8,32));
    s.retire();
}
void op_MOVZX_44f9165e2956f7a3(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(12,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,2);
    s.put(4,4,zext(t2,16,32));
    s.retire();
}
void op_MOVZX_451cc93a43beb30e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(12,4,zext(t1,8,32));
    s.retire();
}
void op_MOVZX_460b913816445ff0(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(8,4,zext(t1,8,32));
    s.retire();
}
void op_MOVZX_4642c24d149884ad(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(12,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,1);
    s.put(4,4,zext(t3,8,32));
    s.retire();
}
void op_MOVZX_46f58f603afa9a06(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(8,4,zext(t1,8,32));
    s.retire();
}
void op_MOVZX_475561ccb8b171c2(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(24,2,zext(t1,8,16));
    s.retire();
}
void op_MOVZX_4768c9a94de28046(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.put(20,4,zext(s.reg(12,2),16,32));
    s.retire();
}
void op_MOVZX_4813b9f9efe99129(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(28,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,1);
    s.put(4,4,zext(t3,8,32));
    s.retire();
}
void op_MOVZX_486ab6a784f36ce3(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,2);
    s.put(8,4,zext(t2,16,32));
    s.retire();
}
void op_MOVZX_4898ccb61df2c25f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,2);
    s.put(20,4,zext(t1,16,32));
    s.retire();
}
void op_MOVZX_48a9448ee4fb64b0(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(8,4,zext(t1,8,32));
    s.retire();
}
void op_MOVZX_4a472c01ee882987(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.put(0,4,zext(s.reg(20,2),16,32));
    s.retire();
}
void op_MOVZX_4a90a264da443469(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,2);
    s.put(28,4,zext(t1,16,32));
    s.retire();
}
void op_MOVZX_4b0b31b12cfa03cf(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,1);
    s.put(8,4,zext(t2,8,32));
    s.retire();
}
void op_MOVZX_4b0f20858708e569(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(20,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,1);
    s.put(4,4,zext(t2,8,32));
    s.retire();
}
void op_MOVZX_4bada325ac5ff17e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,1);
    s.put(0,4,zext(t2,8,32));
    s.retire();
}
void op_MOVZX_4c24400bc1362b51(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,1);
    s.put(0,4,zext(t2,8,32));
    s.retire();
}
void op_MOVZX_4c7501c550df9bba(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(0,4),1);
    s.put(12,4,zext(t0,8,32));
    s.retire();
}
void op_MOVZX_4cd40a312eade62f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(0,4,zext(t1,8,32));
    s.retire();
}
void op_MOVZX_4d82424be5adc35d(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,2);
    s.put(12,4,zext(t2,16,32));
    s.retire();
}
void op_MOVZX_4e1e477a343e9c74(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(28,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,1);
    s.put(0,4,zext(t3,8,32));
    s.retire();
}
void op_MOVZX_4ec59c3c6c28d599(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(12,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,2);
    s.put(4,4,zext(t2,16,32));
    s.retire();
}
void op_MOVZX_4ee0780fc0a97794(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,2);
    s.put(0,4,zext(t2,16,32));
    s.retire();
}
void op_MOV_4002941b63b3cdab(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(12,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.reg(0,1);
    s.store(t2,1,t3);
    s.retire();
}
void op_MOV_400b6a435c361178(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(20,4);
    s.store(t0,4,t1);
    s.retire();
}
void op_MOV_4028005827e07ff9(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(24,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(28,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(8,4,t3);
    s.retire();
}
void op_MOV_4048d6a92eab3010(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.reg(24,4);
    s.store(t0,4,t1);
    s.retire();
}
void op_MOV_406b21aa05741b40(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.put(0,2,s.reg(20,2));
    s.retire();
}
void op_MOV_407666ed39ee6637(Client& m,u32 pc) {
    Step s(m,pc,2);
    s.put(8,4,s.reg(28,4));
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
void op_MOV_40e2afcb7eb2e67c(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(8,4),1);
    s.put(5,1,t0);
    s.retire();
}
void op_MOV_40e76125be54e6c4(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(4,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(4,4,t3);
    s.retire();
}
void op_MOV_40fc2607f7219334(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
    [[maybe_unused]] const Word t2=p1;
    s.store(t1,1,t2);
    s.retire();
}
void op_MOV_40fd1d05d4b683e8(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(4,4,t2);
    s.retire();
}
void op_MOV_411e2bfd48d2bdc0(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.reg(0,4);
    s.store(t2,4,t3);
    s.retire();
}
void op_MOV_411ef8f067107d09(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(8,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(24,4,t3);
    s.retire();
}
void op_MOV_412ad247bd9e9e9f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(24,4);
    s.store(t0,4,t1);
    s.retire();
}
void op_MOV_412c90f80a37571e(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(20,4);
    s.store(s.reg(12,4),4,t0);
    s.retire();
}
void op_MOV_41651cf0d476bf94(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(8,1,t1);
    s.retire();
}
void op_MOV_416980d8b14bad4f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,1);
    s.put(0,1,t2);
    s.retire();
}
void op_MOV_419687d85112277e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,1);
    s.put(0,1,t2);
    s.retire();
}
void op_MOV_41a341881bb85b34(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(4,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.reg(8,4);
    s.store(t2,4,t3);
    s.retire();
}
void op_MOV_41a500f7c8caf60a(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(24,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=p2;
    s.store(t2,1,t3);
    s.retire();
}
void op_MOV_41d7ef5dc076bf6d(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(0,4);
    s.store(t1,4,t2);
    s.retire();
}
void op_MOV_41e0014e1faaa555(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(8,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(0,4,t3);
    s.retire();
}
void op_MOV_420a0d5dae67c62d(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(12,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(8,4,t3);
    s.retire();
}
void op_MOV_42196adb7bed8929(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.reg(4,4);
    s.store(t0,4,t1);
    s.retire();
}
void op_MOV_42984f0101457992(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(0,4,t2);
    s.retire();
}
void op_MOV_42ad39acdc902417(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,1);
    s.put(4,1,t2);
    s.retire();
}
void op_MOV_42c19937c8c8f071(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(8,4);
    s.store(s.reg(4,4),4,t0);
    s.retire();
}
void op_MOV_42f79585fd58bbb3(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(0,4,t2);
    s.retire();
}
void op_MOV_4313b18f5283cd1a(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(28,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.reg(24,4);
    s.store(t2,4,t3);
    s.retire();
}
void op_MOV_43198f48973a6bfe(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(4,1,t1);
    s.retire();
}
void op_MOV_43272d032a4c0f01(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(24,4,t2);
    s.retire();
}
void op_MOV_432cb6b6fef678e2(Client& m,u32 pc) {
    Step s(m,pc,2);
    s.put(24,4,s.reg(16,4));
    s.retire();
}
void op_MOV_43359cb3c875b678(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(0,4,t1);
    s.retire();
}
void op_MOV_4361e5924dcc7288(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(4,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(12,4,t3);
    s.retire();
}
void op_MOV_438feb8ab0bc200e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(20,2);
    s.store(t0,2,t1);
    s.retire();
}
void op_MOV_43ad8ea2256d4e47(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(4,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(12,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,1);
    s.put(8,1,t3);
    s.retire();
}
void op_MOV_43c719961485927b(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(16,4),4);
    s.put(4,4,t0);
    s.retire();
}
void op_MOV_43d008eb4bcc4174(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(12,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(4,4);
    s.store(t1,4,t2);
    s.retire();
}
void op_MOV_443cf04996e6fe1f(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(24,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(24,4,t3);
    s.retire();
}
void op_MOV_444ed888180c43c3(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(12,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(28,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.reg(24,4);
    s.store(t2,4,t3);
    s.retire();
}
void op_MOV_4476d499199e58e6(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(8,1);
    s.store(t1,1,t2);
    s.retire();
}
void op_MOV_44841fb18efd8698(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=p0;
    s.store(t0,2,t1);
    s.retire();
}
void op_MOV_44a5f5bbd031b246(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(12,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(0,4,t2);
    s.retire();
}
void op_MOV_44aa2cbab34670cd(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(8,1);
    s.store(t0,1,t1);
    s.retire();
}
void op_MOV_44bc0663c082147e(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(28,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.reg(4,2);
    s.store(t2,2,t3);
    s.retire();
}
void op_MOV_44c5d5fcb52e4873(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(28,4,t2);
    s.retire();
}
void op_MOV_4531a5f92716fac0(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=mul(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(20,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,2);
    s.put(12,2,t2);
    s.retire();
}
void op_MOV_4542bde142d4d234(Client& m,u32 pc) {
    Step s(m,pc,2);
    s.put(28,4,s.reg(12,4));
    s.retire();
}
void op_MOV_456269fcb4e3d7d3(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.load(t0,2);
    s.put(12,2,t1);
    s.retire();
}
void op_MOV_456fb27316bde6e5(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(8,4);
    s.store(t0,4,t1);
    s.retire();
}
void op_MOV_45ad4733712e58b3(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(24,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(12,4,t3);
    s.retire();
}
void op_MOV_45b426d0f00eb726(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=p1;
    s.store(t0,1,t1);
    s.retire();
}
void op_MOV_45b931a1b4b2023f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(24,4);
    s.store(t0,4,t1);
    s.retire();
}
void op_MOV_45d21725fde5e9bf(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(24,4),1);
    s.put(12,1,t0);
    s.retire();
}
void op_MOV_462e4399a40bab29(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(12,4);
    s.store(s.reg(0,4),4,t0);
    s.retire();
}
void op_MOV_46737df4cb12f8c1(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(12,1);
    s.store(t1,1,t2);
    s.retire();
}
void op_MOV_46a8cf8eab3aa2eb(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    s.put(0,4,p0);
    s.retire();
}
void op_MOV_46b1436a282d659a(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,2);
    s.put(12,2,t1);
    s.retire();
}
void op_MOV_46b9be77ba185eac(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(24,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.reg(8,4);
    s.store(t2,4,t3);
    s.retire();
}
void op_MOV_46d24268b2e236cd(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(24,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(4,4,t3);
    s.retire();
}
void op_MOV_4703992dcf4ebe66(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(0,2);
    s.store(t0,2,t1);
    s.retire();
}
void op_MOV_4721a1738c4a1ba3(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(28,4,t2);
    s.retire();
}
void op_MOV_472290f2c29da7b7(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    s.put(4,1,s.load(p0,1));
    s.retire();
}
void op_MOV_4724c3096412d2c1(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(8,4,t2);
    s.retire();
}
void op_MOV_474486c94b55a317(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=p0;
    s.store(s.reg(0,4),4,t0);
    s.retire();
}
void op_MOV_47578892f4f6d5b4(Client& m,u32 pc) {
    Step s(m,pc,2);
    s.put(4,1,s.reg(0,1));
    s.retire();
}
void op_MOV_475bb0e3e4e7911d(Client& m,u32 pc) {
    Step s(m,pc,2);
    s.put(24,4,s.reg(28,4));
    s.retire();
}
void op_MOV_476cb916d26367f2(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(24,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.reg(8,1);
    s.store(t2,1,t3);
    s.retire();
}
void op_MOV_479e620c7fbc62b1(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(4,1,t1);
    s.retire();
}
void op_MOV_47a61381c6e2c7a2(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(4,4,t1);
    s.retire();
}
void op_MOV_47d907a8591c869c(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(20,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(0,4);
    s.store(t1,4,t2);
    s.retire();
}
void op_MOV_47db7277557165cf(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(8,4);
    s.store(t1,4,t2);
    s.retire();
}
void op_MOV_480467449e141e08(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(12,1,t1);
    s.retire();
}
void op_MOV_48204b22241ef6ba(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(0,4,t1);
    s.retire();
}
void op_MOV_4821fe64f682c05c(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=p1;
    s.store(t0,2,t1);
    s.retire();
}
void op_MOV_4825d4830d2439bb(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(24,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,1);
    s.put(8,1,t3);
    s.retire();
}
void op_MOV_482a9ae42bd2454a(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(24,4,t2);
    s.retire();
}
void op_MOV_4831321ef282cb2d(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(28,4),2);
    s.put(4,2,t0);
    s.retire();
}
void op_MOV_48464bc5a1c0dc08(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(20,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,2);
    s.put(0,2,t2);
    s.retire();
}
void op_MOV_4888d67ad8598da4(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(12,4,t2);
    s.retire();
}
void op_MOV_48a01ed275ddf596(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,2);
    s.put(4,2,t1);
    s.retire();
}
void op_MOV_48fc1d40c24cf342(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(4,4,t2);
    s.retire();
}
void op_MOV_495b440e54617263(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(0,4,t2);
    s.retire();
}
void op_MOV_4986f515e2b56a8e(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(4,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.reg(0,4);
    s.store(t2,4,t3);
    s.retire();
}
void op_MOV_498e2e23684d05c6(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    [[maybe_unused]] const Word t2=s.reg(24,4);
    s.store(t1,4,t2);
    s.retire();
}
void op_MOV_49970973e29a47f4(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(8,4);
    s.store(t1,4,t2);
    s.retire();
}
void op_MOV_49b21b871426424e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(5,1,t1);
    s.retire();
}
void op_MOV_49d6943dcca2bc3d(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(12,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=p2;
    s.store(t2,1,t3);
    s.retire();
}
void op_MOV_49ff062bc1715ade(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(12,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.reg(8,2);
    s.store(t2,2,t3);
    s.retire();
}
void op_MOV_4a06f24dde57175c(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,1);
    s.put(8,1,t2);
    s.retire();
}
void op_MOV_4a0a52618ddcc5b1(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(4,1);
    s.store(t0,1,t1);
    s.retire();
}
void op_MOV_4a241f60ed2f6896(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(20,4,t2);
    s.retire();
}
void op_MOV_4a3cc24f1bfa04ff(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    [[maybe_unused]] const Word t2=p1;
    s.store(t1,2,t2);
    s.retire();
}
void op_MOV_4a57706c6ce64ce5(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.reg(4,2);
    s.store(t0,2,t1);
    s.retire();
}
void op_MOV_4a651e5be24d2dca(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,1);
    s.put(4,1,t2);
    s.retire();
}
void op_MOV_4a68a8a38cdb7266(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(4,2);
    s.store(t0,2,t1);
    s.retire();
}
void op_MOV_4ae90511455b843f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(0,4,t2);
    s.retire();
}
void op_MOV_4b45981a583a1eff(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(0,1);
    s.store(t0,1,t1);
    s.retire();
}
void op_MOV_4b4b83c43ab988ac(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.reg(8,4);
    s.store(t0,4,t1);
    s.retire();
}
void op_MOV_4b4fc91b977cffc9(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    s.put(4,4,s.load(p0,4));
    s.retire();
}
void op_MOV_4b5b2d7845e35e70(Client& m,u32 pc) {
    Step s(m,pc,2);
    s.put(12,4,s.reg(20,4));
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
void op_MOV_4b8f6bffc3deb219(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(28,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(4,4,t3);
    s.retire();
}
void op_MOV_4ba85273ab9dca06(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.reg(24,2);
    s.store(t0,2,t1);
    s.retire();
}
void op_MOV_4bad8abcb64b0049(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.put(24,4,tls_block(s,pc,s.reg(8,4),s.reg(4,4)));
    s.retire();
}
void op_MOV_4bb80da46af0f32c(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,1);
    s.put(0,1,t2);
    s.retire();
}
void op_MOV_4bbbffe7577ee1ab(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(8,4);
    s.store(t0,4,t1);
    s.retire();
}
void op_MOV_4c07d3292dd6c588(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(28,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(24,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(0,4,t3);
    s.retire();
}
void op_MOV_4c1ad4a88eecd268(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(20,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(4,4);
    s.store(t1,4,t2);
    s.retire();
}
void op_MOV_4c5ae4723aba7825(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,1);
    s.put(4,1,t2);
    s.retire();
}
void op_MOV_4c69156e0e90c394(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(20,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(8,4,t3);
    s.retire();
}
void op_MOV_4c7344e470a7047f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(0,4,t1);
    s.retire();
}
void op_MOV_4d387a554788e82a(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(8,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(0,4,t3);
    s.retire();
}
void op_MOV_4d4974c218300244(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,2);
    s.put(12,2,t2);
    s.retire();
}
void op_MOV_4d5e33e33feae2a8(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(20,4);
    s.store(s.reg(0,4),4,t0);
    s.retire();
}
void op_MOV_4ddd177398038277(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,8);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,2);
    s.put(8,2,t3);
    s.retire();
}
void op_MOV_4dec484df8e1095b(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(1,1,t1);
    s.retire();
}
void op_MOV_4df704ca7a63d596(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.reg(0,2);
    s.store(s.reg(28,4),2,t0);
    s.retire();
}
void op_MOV_4e28d188a59dca7a(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(20,4);
    s.store(s.reg(28,4),4,t0);
    s.retire();
}
void op_MOV_4e2f039b74f3d8f8(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(12,4,t3);
    s.retire();
}
void op_MOV_4e9d4f7702412746(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,2);
    s.put(28,2,t2);
    s.retire();
}
void op_MOV_4ea754972de37a01(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(8,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(0,4,t3);
    s.retire();
}
void op_MOV_4ee98a29c4308bb1(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(8,1,t1);
    s.retire();
}
void op_MOV_4f075b6074a13322(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(12,1,t1);
    s.retire();
}
void op_MOV_4f309cec383d9bb9(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=p1;
    s.store(t0,2,t1);
    s.retire();
}
void op_MOV_4fc541df99588007(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(24,4,t2);
    s.retire();
}
void op_MOV_4fd5dc124273ee32(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    [[maybe_unused]] const Word t2=s.reg(8,4);
    s.store(t1,4,t2);
    s.retire();
}
void op_MOV_4ff55da9fffb74ba(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
    s.put(20,4,t0);
    s.retire();
}
void op_MULSS_42c364e508444c8d(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    sse32::mem(m,s,pc,sse32::Op::mul,0,u32(p0+s.reg(0,4)));
}
void op_MULSS_43e4e9a0254675da(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    sse32::mem(m,s,pc,sse32::Op::mul,3,u32(p0+s.reg(20,4)));
}
void op_MULSS_44b4597fb9b893f2(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    sse32::mem(m,s,pc,sse32::Op::mul,1,u32(p0+s.reg(4,4)));
}
void op_MULSS_44f3bf48b592a0ab(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::mul,5,3);
}
void op_MULSS_45201a1677f3a8fe(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::mul,1,3);
}
void op_MULSS_4e6dc7d0bd433363(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::mul,3,3);
}
void op_MULSS_4ec267af310a0d98(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    sse32::mem(m,s,pc,sse32::Op::mul,3,u32(p0+s.reg(8,4)));
}
void op_MULSS_4ff63122a245ffe3(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    sse32::mem(m,s,pc,sse32::Op::mul,0,u32(p0+s.reg(8,4)+s.reg(0,4)*8));
}
void op_MUL_418e554678bbafee(Client& m,u32 pc) {
    Step s(m,pc,2);
    whole::wide_integer<whole::Wide::mul>(s,s.reg(12,4),pc);
    s.retire();
}
void op_MUL_4c75b4c5eb964e2f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    whole::wide_integer<whole::Wide::mul>(s,s.load(u32(s.reg(24,4)+p0),4),pc);
    s.retire();
}
void op_NOT_481c679462c663db(Client& m,u32 pc) {
    Step s(m,pc,2);
    s.put(0,1,invert(s.reg(0,1),8));
    s.retire();
}
void op_OR_4016b5d7c488415a(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    s.set_flag(512,p1);
    s.set_flag(523,p1);
    [[maybe_unused]] const Word t3=s.load(t0,1);
    [[maybe_unused]] const Word t4=bit_or(t3,p2,8);
    s.store(t0,1,t4);
    [[maybe_unused]] const Word t6=s.load(t0,1);
    s.set_flag(519,sless(t6,p1,8));
    s.set_flag(518,equal(t6,p1,8));
    [[maybe_unused]] const Word t9=bit_and(t6,p3,8);
    [[maybe_unused]] const Word t10=popcount(t9,8);
    [[maybe_unused]] const Word t11=bit_and(t10,p2,8);
    s.set_flag(514,equal(t11,p1,8));
    s.invalidate(516);
    s.retire();
}
void op_OR_42aeeeadf7cede4b(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    s.set_flag(512,p1);
    s.set_flag(523,p1);
    [[maybe_unused]] const Word t3=s.load(t0,2);
    [[maybe_unused]] const Word t4=bit_or(t3,p2,16);
    s.store(t0,2,t4);
    [[maybe_unused]] const Word t6=s.load(t0,2);
    s.set_flag(519,sless(t6,p1,16));
    s.set_flag(518,equal(t6,p1,16));
    [[maybe_unused]] const Word t9=bit_and(t6,p3,16);
    [[maybe_unused]] const Word t10=popcount(t9,16);
    [[maybe_unused]] const Word t11=bit_and(t10,p4,8);
    s.set_flag(514,equal(t11,p1,8));
    s.invalidate(516);
    s.retire();
}
void op_OR_440b14d3457521ba(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(0,4,bit_or(s.reg(0,4),s.reg(8,4),32));
    s.set_flag(519,sless(s.reg(0,4),p0,32));
    s.set_flag(518,equal(s.reg(0,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_OR_4435cf4395d4e9a4(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    s.set_flag(512,p1);
    s.set_flag(523,p1);
    [[maybe_unused]] const Word t3=s.load(t0,1);
    s.put(0,1,bit_or(s.reg(0,1),t3,8));
    s.set_flag(519,sless(s.reg(0,1),p1,8));
    s.set_flag(518,equal(s.reg(0,1),p1,8));
    [[maybe_unused]] const Word t7=bit_and(s.reg(0,1),p2,8);
    [[maybe_unused]] const Word t8=popcount(t7,8);
    [[maybe_unused]] const Word t9=bit_and(t8,p3,8);
    s.set_flag(514,equal(t9,p1,8));
    s.invalidate(516);
    s.retire();
}
void op_OR_47148caa36e831b2(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(24,4,bit_or(s.reg(24,4),s.reg(20,4),32));
    s.set_flag(519,sless(s.reg(24,4),p0,32));
    s.set_flag(518,equal(s.reg(24,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(24,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_OR_48b0afb67824414b(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    s.set_flag(512,p1);
    s.set_flag(523,p1);
    [[maybe_unused]] const Word t3=s.load(t0,4);
    s.put(8,4,bit_or(s.reg(8,4),t3,32));
    s.set_flag(519,sless(s.reg(8,4),p1,32));
    s.set_flag(518,equal(s.reg(8,4),p1,32));
    [[maybe_unused]] const Word t7=bit_and(s.reg(8,4),p2,32);
    [[maybe_unused]] const Word t8=popcount(t7,32);
    [[maybe_unused]] const Word t9=bit_and(t8,p3,8);
    s.set_flag(514,equal(t9,p1,8));
    s.invalidate(516);
    s.retire();
}
void op_OR_49268f7e08fb7aa1(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,8);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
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
void op_OR_49e2e88bfdd10533(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    [[maybe_unused]] const Word t2=s.load(s.reg(0,4),4);
    [[maybe_unused]] const Word t3=bit_or(t2,s.reg(8,4),32);
    s.store(s.reg(0,4),4,t3);
    [[maybe_unused]] const Word t5=s.load(s.reg(0,4),4);
    s.set_flag(519,sless(t5,p0,32));
    s.set_flag(518,equal(t5,p0,32));
    [[maybe_unused]] const Word t8=bit_and(t5,p1,32);
    [[maybe_unused]] const Word t9=popcount(t8,32);
    [[maybe_unused]] const Word t10=bit_and(t9,p2,8);
    s.set_flag(514,equal(t10,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_OR_4ae46d26b5506783(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    s.set_flag(512,p1);
    s.set_flag(523,p1);
    [[maybe_unused]] const Word t3=s.load(t0,1);
    [[maybe_unused]] const Word t4=bit_or(t3,s.reg(4,1),8);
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
void op_OR_4b7c78a6aa00a842(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(0,4,bit_or(s.reg(0,4),s.reg(0,4),32));
    s.set_flag(519,sless(s.reg(0,4),p0,32));
    s.set_flag(518,equal(s.reg(0,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_OR_4beacd6955ff07e8(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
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
void op_OR_4c7eee157af8eb01(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.store(p1,4,bit_or(s.load(p1,4),s.reg(20,4),32));
    s.set_flag(519,sless(s.load(p1,4),p0,32));
    s.set_flag(518,equal(s.load(p1,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.load(p1,4),p2,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p3,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_OR_4c8302abe77c791e(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    s.set_flag(512,p1);
    s.set_flag(523,p1);
    [[maybe_unused]] const Word t3=s.load(t0,1);
    [[maybe_unused]] const Word t4=bit_or(t3,p2,8);
    s.store(t0,1,t4);
    [[maybe_unused]] const Word t6=s.load(t0,1);
    s.set_flag(519,sless(t6,p1,8));
    s.set_flag(518,equal(t6,p1,8));
    [[maybe_unused]] const Word t9=bit_and(t6,p3,8);
    [[maybe_unused]] const Word t10=popcount(t9,8);
    [[maybe_unused]] const Word t11=bit_and(t10,p4,8);
    s.set_flag(514,equal(t11,p1,8));
    s.invalidate(516);
    s.retire();
}
void op_OR_4d203163876c6874(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    [[maybe_unused]] const Word t2=s.load(s.reg(0,4),4);
    [[maybe_unused]] const Word t3=bit_or(t2,s.reg(12,4),32);
    s.store(s.reg(0,4),4,t3);
    [[maybe_unused]] const Word t5=s.load(s.reg(0,4),4);
    s.set_flag(519,sless(t5,p0,32));
    s.set_flag(518,equal(t5,p0,32));
    [[maybe_unused]] const Word t8=bit_and(t5,p1,32);
    [[maybe_unused]] const Word t9=popcount(t8,32);
    [[maybe_unused]] const Word t10=bit_and(t9,p2,8);
    s.set_flag(514,equal(t10,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_OR_4df5bae28b218d15(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(24,4,bit_or(s.reg(24,4),p1,32));
    s.set_flag(519,sless(s.reg(24,4),p0,32));
    s.set_flag(518,equal(s.reg(24,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(24,4),p2,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p3,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_OR_4fe9bd75e87bed98(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    s.set_flag(512,p1);
    s.set_flag(523,p1);
    [[maybe_unused]] const Word t3=s.load(t0,4);
    s.put(24,4,bit_or(s.reg(24,4),t3,32));
    s.set_flag(519,sless(s.reg(24,4),p1,32));
    s.set_flag(518,equal(s.reg(24,4),p1,32));
    [[maybe_unused]] const Word t7=bit_and(s.reg(24,4),p2,32);
    [[maybe_unused]] const Word t8=popcount(t7,32);
    [[maybe_unused]] const Word t9=bit_and(t8,p3,8);
    s.set_flag(514,equal(t9,p1,8));
    s.invalidate(516);
    s.retire();
}
void op_OR_4ffb7b1dd3d628fe(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(24,4,bit_or(s.reg(24,4),s.reg(0,4),32));
    s.set_flag(519,sless(s.reg(24,4),p0,32));
    s.set_flag(518,equal(s.reg(24,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(24,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_ROL_448a4ce71af70c9e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    rotate_reg<Rotate::left,4>(s,24,p0);
    s.retire();
}
void op_ROR_42060d9ec8e0418c(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    rotate_reg<Rotate::right,4>(s,4,p0);
    s.retire();
}
void op_SAR_45f7879a2d578d5d(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=bit_and(s.reg(4,1),p0,8);
    [[maybe_unused]] const Word t1=s.reg(8,2);
    s.put(8,2,sar(s.reg(8,2),t0,16));
    [[maybe_unused]] const Word t3=equal(t0,p1,8);
    [[maybe_unused]] const Word t4=sub(t0,p2,8);
    [[maybe_unused]] const Word t5=sar(t1,t4,16);
    [[maybe_unused]] const Word t6=bit_and(t5,p2,16);
    [[maybe_unused]] const Word t7=not_equal(t6,p1,16);
    [[maybe_unused]] const Word t8=t3;
    [[maybe_unused]] const Word t9=mul(t8,s.prior_flag(512),8);
    [[maybe_unused]] const Word t10=bool_negate(t3);
    [[maybe_unused]] const Word t11=t10;
    [[maybe_unused]] const Word t12=mul(t11,t7,8);
    s.set_flag(512,bit_or(t9,t12,8));
    [[maybe_unused]] const Word t14=equal(t0,p2,8);
    [[maybe_unused]] const Word t15=t14;
    [[maybe_unused]] const Word t16=mul(t15,p1,8);
    [[maybe_unused]] const Word t17=bool_negate(t14);
    [[maybe_unused]] const Word t18=t17;
    [[maybe_unused]] const Word t19=mul(t18,s.prior_flag(523),8);
    s.set_flag(523,bit_or(t16,t19,8));
    [[maybe_unused]] const Word t21=not_equal(t0,p1,8);
    [[maybe_unused]] const Word t22=sless(s.reg(8,2),p1,16);
    [[maybe_unused]] const Word t23=bool_negate(t21);
    [[maybe_unused]] const Word t24=bit_and(t23,s.prior_flag(519),8);
    [[maybe_unused]] const Word t25=bit_and(t21,t22,8);
    s.set_flag(519,bit_or(t24,t25,8));
    [[maybe_unused]] const Word t27=equal(s.reg(8,2),p1,16);
    [[maybe_unused]] const Word t28=bool_negate(t21);
    [[maybe_unused]] const Word t29=bit_and(t28,s.prior_flag(518),8);
    [[maybe_unused]] const Word t30=bit_and(t21,t27,8);
    s.set_flag(518,bit_or(t29,t30,8));
    [[maybe_unused]] const Word t32=bit_and(s.reg(8,2),p3,16);
    [[maybe_unused]] const Word t33=popcount(t32,16);
    [[maybe_unused]] const Word t34=bit_and(t33,p2,8);
    [[maybe_unused]] const Word t35=equal(t34,p1,8);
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
void op_SETGE_4d9e2a6c9cea665d(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
    s.put(12,1,t0);
    s.retire();
}
void op_SETL_40dc721b70f4734c(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
    s.put(8,1,t0);
    s.retire();
}
void op_SETNZ_4ec6c5ddd01d0ec7(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=bool_negate(s.flag(518));
    s.put(4,1,t0);
    s.retire();
}
void op_SETO_444963ddb0553764(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.put(4,1,s.flag(523));
    s.retire();
}
void op_SETS_4a6df2d50b894fa1(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.put(0,1,s.flag(519));
    s.retire();
}
void op_SHL_4a9ef7552b38f7cc(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=bit_and(p0,p1,32);
    [[maybe_unused]] const Word t1=s.reg(12,4);
    s.put(12,4,shl(s.reg(12,4),t0,32));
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
    [[maybe_unused]] const Word t14=sless(s.reg(12,4),p2,32);
    [[maybe_unused]] const Word t15=bit_xor(s.flag(512),t14,8);
    [[maybe_unused]] const Word t16=t13;
    [[maybe_unused]] const Word t17=mul(t16,t15,8);
    [[maybe_unused]] const Word t18=bool_negate(t13);
    [[maybe_unused]] const Word t19=t18;
    [[maybe_unused]] const Word t20=mul(t19,s.prior_flag(523),8);
    s.set_flag(523,bit_or(t17,t20,8));
    [[maybe_unused]] const Word t22=not_equal(t0,p2,32);
    [[maybe_unused]] const Word t23=sless(s.reg(12,4),p2,32);
    [[maybe_unused]] const Word t24=bool_negate(t22);
    [[maybe_unused]] const Word t25=bit_and(t24,s.prior_flag(519),8);
    [[maybe_unused]] const Word t26=bit_and(t22,t23,8);
    s.set_flag(519,bit_or(t25,t26,8));
    [[maybe_unused]] const Word t28=equal(s.reg(12,4),p2,32);
    [[maybe_unused]] const Word t29=bool_negate(t22);
    [[maybe_unused]] const Word t30=bit_and(t29,s.prior_flag(518),8);
    [[maybe_unused]] const Word t31=bit_and(t22,t28,8);
    s.set_flag(518,bit_or(t30,t31,8));
    [[maybe_unused]] const Word t33=bit_and(s.reg(12,4),p4,32);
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
void op_SHL_4ceade41a0c6216c(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=bit_and(p0,p1,32);
    [[maybe_unused]] const Word t1=s.reg(20,4);
    s.put(20,4,shl(s.reg(20,4),t0,32));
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
    [[maybe_unused]] const Word t14=sless(s.reg(20,4),p2,32);
    [[maybe_unused]] const Word t15=bit_xor(s.flag(512),t14,8);
    [[maybe_unused]] const Word t16=t13;
    [[maybe_unused]] const Word t17=mul(t16,t15,8);
    [[maybe_unused]] const Word t18=bool_negate(t13);
    [[maybe_unused]] const Word t19=t18;
    [[maybe_unused]] const Word t20=mul(t19,s.prior_flag(523),8);
    s.set_flag(523,bit_or(t17,t20,8));
    [[maybe_unused]] const Word t22=not_equal(t0,p2,32);
    [[maybe_unused]] const Word t23=sless(s.reg(20,4),p2,32);
    [[maybe_unused]] const Word t24=bool_negate(t22);
    [[maybe_unused]] const Word t25=bit_and(t24,s.prior_flag(519),8);
    [[maybe_unused]] const Word t26=bit_and(t22,t23,8);
    s.set_flag(519,bit_or(t25,t26,8));
    [[maybe_unused]] const Word t28=equal(s.reg(20,4),p2,32);
    [[maybe_unused]] const Word t29=bool_negate(t22);
    [[maybe_unused]] const Word t30=bit_and(t29,s.prior_flag(518),8);
    [[maybe_unused]] const Word t31=bit_and(t22,t28,8);
    s.set_flag(518,bit_or(t30,t31,8));
    [[maybe_unused]] const Word t33=bit_and(s.reg(20,4),p4,32);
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
void op_SHRD_40091299c0b27d26(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    double_shift_reg<DoubleShift::right>(s,24,12,p0);
    s.retire();
}
void op_SHR_42e0110fbc2fc127(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=bit_and(p0,p1,32);
    [[maybe_unused]] const Word t1=s.reg(20,4);
    s.put(20,4,shr(s.reg(20,4),t0,32));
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
    [[maybe_unused]] const Word t23=sless(s.reg(20,4),p2,32);
    [[maybe_unused]] const Word t24=bool_negate(t22);
    [[maybe_unused]] const Word t25=bit_and(t24,s.prior_flag(519),8);
    [[maybe_unused]] const Word t26=bit_and(t22,t23,8);
    s.set_flag(519,bit_or(t25,t26,8));
    [[maybe_unused]] const Word t28=equal(s.reg(20,4),p2,32);
    [[maybe_unused]] const Word t29=bool_negate(t22);
    [[maybe_unused]] const Word t30=bit_and(t29,s.prior_flag(518),8);
    [[maybe_unused]] const Word t31=bit_and(t22,t28,8);
    s.set_flag(518,bit_or(t30,t31,8));
    [[maybe_unused]] const Word t33=bit_and(s.reg(20,4),p4,32);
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
void op_SHR_451e4c894104c545(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=bit_and(s.reg(0,4),p0,32);
    s.set_flag(512,not_equal(t0,p1,32));
    s.set_flag(523,sless(s.reg(0,4),p1,32));
    s.put(0,4,shr(s.reg(0,4),p0,32));
    s.set_flag(519,sless(s.reg(0,4),p1,32));
    s.set_flag(518,equal(s.reg(0,4),p1,32));
    [[maybe_unused]] const Word t6=bit_and(s.reg(0,4),p2,32);
    [[maybe_unused]] const Word t7=popcount(t6,32);
    [[maybe_unused]] const Word t8=bit_and(t7,p0,8);
    s.set_flag(514,equal(t8,p1,8));
    s.invalidate(512);
    s.invalidate(516);
    s.invalidate(523);
    s.retire();
}
void op_SHR_46ed5c5e0cff299f(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=bit_and(s.reg(4,1),p0,8);
    [[maybe_unused]] const Word t1=s.reg(28,2);
    s.put(28,2,shr(s.reg(28,2),t0,16));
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
    [[maybe_unused]] const Word t23=sless(s.reg(28,2),p1,16);
    [[maybe_unused]] const Word t24=bool_negate(t22);
    [[maybe_unused]] const Word t25=bit_and(t24,s.prior_flag(519),8);
    [[maybe_unused]] const Word t26=bit_and(t22,t23,8);
    s.set_flag(519,bit_or(t25,t26,8));
    [[maybe_unused]] const Word t28=equal(s.reg(28,2),p1,16);
    [[maybe_unused]] const Word t29=bool_negate(t22);
    [[maybe_unused]] const Word t30=bit_and(t29,s.prior_flag(518),8);
    [[maybe_unused]] const Word t31=bit_and(t22,t28,8);
    s.set_flag(518,bit_or(t30,t31,8));
    [[maybe_unused]] const Word t33=bit_and(s.reg(28,2),p3,16);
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
void op_SHR_4b093bcf3ed84f3f(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=bit_and(s.reg(4,1),p0,8);
    [[maybe_unused]] const Word t1=s.reg(28,4);
    s.put(28,4,shr(s.reg(28,4),t0,32));
    [[maybe_unused]] const Word t3=equal(t0,p1,8);
    [[maybe_unused]] const Word t4=sub(t0,p2,8);
    [[maybe_unused]] const Word t5=shr(t1,t4,32);
    [[maybe_unused]] const Word t6=bit_and(t5,p2,32);
    [[maybe_unused]] const Word t7=not_equal(t6,p1,32);
    [[maybe_unused]] const Word t8=t3;
    [[maybe_unused]] const Word t9=mul(t8,s.prior_flag(512),8);
    [[maybe_unused]] const Word t10=bool_negate(t3);
    [[maybe_unused]] const Word t11=t10;
    [[maybe_unused]] const Word t12=mul(t11,t7,8);
    s.set_flag(512,bit_or(t9,t12,8));
    [[maybe_unused]] const Word t14=equal(t0,p2,8);
    [[maybe_unused]] const Word t15=sless(t1,p1,32);
    [[maybe_unused]] const Word t16=t14;
    [[maybe_unused]] const Word t17=mul(t16,p1,8);
    [[maybe_unused]] const Word t18=bool_negate(t14);
    [[maybe_unused]] const Word t19=t18;
    [[maybe_unused]] const Word t20=mul(t19,t15,8);
    s.set_flag(523,bit_or(t17,t20,8));
    [[maybe_unused]] const Word t22=not_equal(t0,p1,8);
    [[maybe_unused]] const Word t23=sless(s.reg(28,4),p1,32);
    [[maybe_unused]] const Word t24=bool_negate(t22);
    [[maybe_unused]] const Word t25=bit_and(t24,s.prior_flag(519),8);
    [[maybe_unused]] const Word t26=bit_and(t22,t23,8);
    s.set_flag(519,bit_or(t25,t26,8));
    [[maybe_unused]] const Word t28=equal(s.reg(28,4),p1,32);
    [[maybe_unused]] const Word t29=bool_negate(t22);
    [[maybe_unused]] const Word t30=bit_and(t29,s.prior_flag(518),8);
    [[maybe_unused]] const Word t31=bit_and(t22,t28,8);
    s.set_flag(518,bit_or(t30,t31,8));
    [[maybe_unused]] const Word t33=bit_and(s.reg(28,4),p3,32);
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
void op_SHR_4fccb204781ec7ec(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=bit_and(p0,p1,32);
    [[maybe_unused]] const Word t1=s.reg(8,4);
    s.put(8,4,shr(s.reg(8,4),t0,32));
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
    [[maybe_unused]] const Word t23=sless(s.reg(8,4),p2,32);
    [[maybe_unused]] const Word t24=bool_negate(t22);
    [[maybe_unused]] const Word t25=bit_and(t24,s.prior_flag(519),8);
    [[maybe_unused]] const Word t26=bit_and(t22,t23,8);
    s.set_flag(519,bit_or(t25,t26,8));
    [[maybe_unused]] const Word t28=equal(s.reg(8,4),p2,32);
    [[maybe_unused]] const Word t29=bool_negate(t22);
    [[maybe_unused]] const Word t30=bit_and(t29,s.prior_flag(518),8);
    [[maybe_unused]] const Word t31=bit_and(t22,t28,8);
    s.set_flag(518,bit_or(t30,t31,8));
    [[maybe_unused]] const Word t33=bit_and(s.reg(8,4),p4,32);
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
void op_SUBSS_447a074960f91c18(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    sse32::mem(m,s,pc,sse32::Op::sub,0,u32(p0+s.reg(12,4)));
}
void op_SUBSS_44c54e08d9016d8c(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::sub,3,7);
}
void op_SUBSS_454d13f98c2220a6(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::sub,0,7);
}
void op_SUBSS_476d3d604f4aead9(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::sub,7,2);
}
void op_SUBSS_4e0193af36bbd762(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    sse32::mem(m,s,pc,sse32::Op::sub,0,u32(p0+s.reg(16,4)+s.reg(4,4)*1));
}
void op_SUBSS_4e81c3ad7c039481(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    sse32::mem(m,s,pc,sse32::Op::sub,1,u32(p0+s.reg(28,4)));
}
void op_SUB_409fee3b8545284d(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.set_flag(512,less(t1,s.reg(28,4),32));
    s.set_flag(516,((t1^s.reg(28,4)^(t1-s.reg(28,4)))>>4)&1);
    s.set_flag(523,sborrow(t1,s.reg(28,4),32));
    [[maybe_unused]] const Word t4=sub(t1,s.reg(28,4),32);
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
void op_SUB_41b76637cd674d61(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    s.set_flag(512,less(s.reg(0,4),s.load(p0,4),32));
    s.set_flag(516,((s.reg(0,4)^s.load(p0,4)^(s.reg(0,4)-s.load(p0,4)))>>4)&1);
    s.set_flag(523,sborrow(s.reg(0,4),s.load(p0,4),32));
    s.put(0,4,sub(s.reg(0,4),s.load(p0,4),32));
    s.set_flag(519,sless(s.reg(0,4),p1,32));
    s.set_flag(518,equal(s.reg(0,4),p1,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(0,4),p2,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p3,8);
    s.set_flag(514,equal(t7,p1,8));
    s.retire();
}
void op_SUB_41f9b9bd634a19cd(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    s.set_flag(512,less(s.reg(20,4),p0,32));
    s.set_flag(516,((s.reg(20,4)^p0^(s.reg(20,4)-p0))>>4)&1);
    s.set_flag(523,sborrow(s.reg(20,4),p0,32));
    s.put(20,4,sub(s.reg(20,4),p0,32));
    s.set_flag(519,sless(s.reg(20,4),p1,32));
    s.set_flag(518,equal(s.reg(20,4),p1,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(20,4),p2,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p3,8);
    s.set_flag(514,equal(t7,p1,8));
    s.retire();
}
void op_SUB_42a8134676ee6cbb(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.set_flag(512,less(s.reg(24,4),t1,32));
    s.set_flag(516,((s.reg(24,4)^t1^(s.reg(24,4)-t1))>>4)&1);
    s.set_flag(523,sborrow(s.reg(24,4),t1,32));
    s.put(24,4,sub(s.reg(24,4),t1,32));
    s.set_flag(519,sless(s.reg(24,4),p1,32));
    s.set_flag(518,equal(s.reg(24,4),p1,32));
    [[maybe_unused]] const Word t7=bit_and(s.reg(24,4),p2,32);
    [[maybe_unused]] const Word t8=popcount(t7,32);
    [[maybe_unused]] const Word t9=bit_and(t8,p3,8);
    s.set_flag(514,equal(t9,p1,8));
    s.retire();
}
void op_SUB_434fcebaacc21264(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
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
void op_SUB_454e2ea5a9e6c8c1(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,2);
    s.set_flag(512,less(s.reg(8,2),t1,16));
    s.set_flag(516,((s.reg(8,2)^t1^(s.reg(8,2)-t1))>>4)&1);
    s.set_flag(523,sborrow(s.reg(8,2),t1,16));
    s.put(8,2,sub(s.reg(8,2),t1,16));
    s.set_flag(519,sless(s.reg(8,2),p1,16));
    s.set_flag(518,equal(s.reg(8,2),p1,16));
    [[maybe_unused]] const Word t7=bit_and(s.reg(8,2),p2,16);
    [[maybe_unused]] const Word t8=popcount(t7,16);
    [[maybe_unused]] const Word t9=bit_and(t8,p3,8);
    s.set_flag(514,equal(t9,p1,8));
    s.retire();
}
void op_SUB_464ac23a9fc83a5a(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    s.set_flag(512,less(s.reg(28,2),s.reg(0,2),16));
    s.set_flag(516,((s.reg(28,2)^s.reg(0,2)^(s.reg(28,2)-s.reg(0,2)))>>4)&1);
    s.set_flag(523,sborrow(s.reg(28,2),s.reg(0,2),16));
    s.put(28,2,sub(s.reg(28,2),s.reg(0,2),16));
    s.set_flag(519,sless(s.reg(28,2),p0,16));
    s.set_flag(518,equal(s.reg(28,2),p0,16));
    [[maybe_unused]] const Word t5=bit_and(s.reg(28,2),p1,16);
    [[maybe_unused]] const Word t6=popcount(t5,16);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.retire();
}
void op_SUB_46fb414254289d2f(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(4,4),4);
    s.set_flag(512,less(s.reg(0,4),t0,32));
    s.set_flag(516,((s.reg(0,4)^t0^(s.reg(0,4)-t0))>>4)&1);
    s.set_flag(523,sborrow(s.reg(0,4),t0,32));
    s.put(0,4,sub(s.reg(0,4),t0,32));
    s.set_flag(519,sless(s.reg(0,4),p0,32));
    s.set_flag(518,equal(s.reg(0,4),p0,32));
    [[maybe_unused]] const Word t6=bit_and(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t7=popcount(t6,32);
    [[maybe_unused]] const Word t8=bit_and(t7,p2,8);
    s.set_flag(514,equal(t8,p0,8));
    s.retire();
}
void op_SUB_4713d32466e6b4a8(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    s.set_flag(512,less(s.reg(24,4),p0,32));
    s.set_flag(516,((s.reg(24,4)^p0^(s.reg(24,4)-p0))>>4)&1);
    s.set_flag(523,sborrow(s.reg(24,4),p0,32));
    s.put(24,4,sub(s.reg(24,4),p0,32));
    s.set_flag(519,sless(s.reg(24,4),p0,32));
    s.set_flag(518,equal(s.reg(24,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(24,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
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
void op_SUB_49aa2a73b978ff64(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(8,4),p0,32);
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
void op_SUB_4bc4dc445e6d8f49(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
    s.set_flag(512,less(s.reg(0,4),t0,32));
    s.set_flag(516,((s.reg(0,4)^t0^(s.reg(0,4)-t0))>>4)&1);
    s.set_flag(523,sborrow(s.reg(0,4),t0,32));
    s.put(0,4,sub(s.reg(0,4),t0,32));
    s.set_flag(519,sless(s.reg(0,4),p0,32));
    s.set_flag(518,equal(s.reg(0,4),p0,32));
    [[maybe_unused]] const Word t6=bit_and(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t7=popcount(t6,32);
    [[maybe_unused]] const Word t8=bit_and(t7,p2,8);
    s.set_flag(514,equal(t8,p0,8));
    s.retire();
}
void op_SUB_4cb808dbb4c7fceb(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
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
void op_SUB_4def544991531d9e(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(12,4),4);
    s.set_flag(512,less(s.reg(0,4),t0,32));
    s.set_flag(516,((s.reg(0,4)^t0^(s.reg(0,4)-t0))>>4)&1);
    s.set_flag(523,sborrow(s.reg(0,4),t0,32));
    s.put(0,4,sub(s.reg(0,4),t0,32));
    s.set_flag(519,sless(s.reg(0,4),p0,32));
    s.set_flag(518,equal(s.reg(0,4),p0,32));
    [[maybe_unused]] const Word t6=bit_and(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t7=popcount(t6,32);
    [[maybe_unused]] const Word t8=bit_and(t7,p2,8);
    s.set_flag(514,equal(t8,p0,8));
    s.retire();
}
void op_SUB_4f808a35461497e5(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,less(s.reg(8,4),s.reg(12,4),32));
    s.set_flag(516,((s.reg(8,4)^s.reg(12,4)^(s.reg(8,4)-s.reg(12,4)))>>4)&1);
    s.set_flag(523,sborrow(s.reg(8,4),s.reg(12,4),32));
    s.put(8,4,sub(s.reg(8,4),s.reg(12,4),32));
    s.set_flag(519,sless(s.reg(8,4),p0,32));
    s.set_flag(518,equal(s.reg(8,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.retire();
}
void op_TEST_442f2054ba085051(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    [[maybe_unused]] const Word t2=s.load(s.reg(12,4),1);
    [[maybe_unused]] const Word t3=bit_and(t2,p1,8);
    s.set_flag(519,sless(t3,p0,8));
    s.set_flag(518,equal(t3,p0,8));
    [[maybe_unused]] const Word t6=bit_and(t3,p2,8);
    [[maybe_unused]] const Word t7=popcount(t6,8);
    [[maybe_unused]] const Word t8=bit_and(t7,p3,8);
    s.set_flag(514,equal(t8,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_TEST_4503acf3a3f94ab3(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    s.set_flag(512,p1);
    s.set_flag(523,p1);
    [[maybe_unused]] const Word t3=s.load(t0,4);
    [[maybe_unused]] const Word t4=bit_and(t3,s.reg(4,4),32);
    s.set_flag(519,sless(t4,p1,32));
    s.set_flag(518,equal(t4,p1,32));
    [[maybe_unused]] const Word t7=bit_and(t4,p2,32);
    [[maybe_unused]] const Word t8=popcount(t7,32);
    [[maybe_unused]] const Word t9=bit_and(t8,p3,8);
    s.set_flag(514,equal(t9,p1,8));
    s.invalidate(516);
    s.retire();
}
void op_TEST_463d20f53b551e20(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
    s.set_flag(512,p1);
    s.set_flag(523,p1);
    [[maybe_unused]] const Word t3=s.load(t0,1);
    [[maybe_unused]] const Word t4=bit_and(t3,p2,8);
    s.set_flag(519,sless(t4,p1,8));
    s.set_flag(518,equal(t4,p1,8));
    [[maybe_unused]] const Word t7=bit_and(t4,p3,8);
    [[maybe_unused]] const Word t8=popcount(t7,8);
    [[maybe_unused]] const Word t9=bit_and(t8,p2,8);
    s.set_flag(514,equal(t9,p1,8));
    s.invalidate(516);
    s.retire();
}
void op_TEST_49ed12d2fd6c8d37(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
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
    [[maybe_unused]] const Word t9=bit_and(t8,p2,8);
    s.set_flag(514,equal(t9,p1,8));
    s.invalidate(516);
    s.retire();
}
void op_TEST_4c1e8b8150b3e369(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
    s.set_flag(512,p1);
    s.set_flag(523,p1);
    [[maybe_unused]] const Word t3=s.load(t0,1);
    [[maybe_unused]] const Word t4=bit_and(t3,s.reg(0,1),8);
    s.set_flag(519,sless(t4,p1,8));
    s.set_flag(518,equal(t4,p1,8));
    [[maybe_unused]] const Word t7=bit_and(t4,p2,8);
    [[maybe_unused]] const Word t8=popcount(t7,8);
    [[maybe_unused]] const Word t9=bit_and(t8,p3,8);
    s.set_flag(514,equal(t9,p1,8));
    s.invalidate(516);
    s.retire();
}
void op_TEST_4d213914cc55ef4e(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,5);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    [[maybe_unused]] const Word t2=bit_and(s.reg(0,4),p1,32);
    s.set_flag(519,sless(t2,p0,32));
    s.set_flag(518,equal(t2,p0,32));
    [[maybe_unused]] const Word t5=bit_and(t2,p2,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p3,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_TEST_4f813458c1f40b0d(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    [[maybe_unused]] const Word t2=bit_and(s.reg(4,1),s.reg(4,1),8);
    s.set_flag(519,sless(t2,p0,8));
    s.set_flag(518,equal(t2,p0,8));
    [[maybe_unused]] const Word t5=bit_and(t2,p1,8);
    [[maybe_unused]] const Word t6=popcount(t5,8);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_TEST_4faaea0046bfffd6(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    [[maybe_unused]] const Word t2=bit_and(s.reg(12,4),p1,32);
    s.set_flag(519,sless(t2,p0,32));
    s.set_flag(518,equal(t2,p0,32));
    [[maybe_unused]] const Word t5=bit_and(t2,p2,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p3,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_UCOMISS_408d415a381f2c11(Client& m,u32 pc) {
    Step s(m,pc,3);
    cmp32::reg(m,s,pc,cmp32::Op::ucomiss,0,5);
}
void op_XOR_4003ef5f2d16a160(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(28,4,bit_xor(s.reg(28,4),s.reg(8,4),32));
    s.set_flag(519,sless(s.reg(28,4),p0,32));
    s.set_flag(518,equal(s.reg(28,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(28,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_XOR_431b2381565dc87d(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(4,1,bit_xor(s.reg(4,1),p1,8));
    s.set_flag(519,sless(s.reg(4,1),p0,8));
    s.set_flag(518,equal(s.reg(4,1),p0,8));
    [[maybe_unused]] const Word t5=bit_and(s.reg(4,1),p2,8);
    [[maybe_unused]] const Word t6=popcount(t5,8);
    [[maybe_unused]] const Word t7=bit_and(t6,p3,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_XOR_4792d43c346e7717(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(28,4,bit_xor(s.reg(28,4),s.reg(4,4),32));
    s.set_flag(519,sless(s.reg(28,4),p0,32));
    s.set_flag(518,equal(s.reg(28,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(28,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_XOR_4a320745cacde2fc(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(4,4,bit_xor(s.reg(4,4),s.reg(8,4),32));
    s.set_flag(519,sless(s.reg(4,4),p0,32));
    s.set_flag(518,equal(s.reg(4,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_XOR_4cb5f58100923478(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(0,4,bit_xor(s.reg(0,4),p1,32));
    s.set_flag(519,sless(s.reg(0,4),p0,32));
    s.set_flag(518,equal(s.reg(0,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(0,4),p2,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p1,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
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
