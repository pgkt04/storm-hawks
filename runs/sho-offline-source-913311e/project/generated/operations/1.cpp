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
void op_ADC_127fdc70b8f92b47(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    carry_mem<Carry::add,4>(s,u32(s.reg(28,4)+p0),s.reg(4,4));
    s.retire();
}
void op_ADC_1740935f179cf390(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    carry_mem<Carry::add,4>(s,u32(s.reg(16,4)+p0),s.reg(24,4));
    s.retire();
}
void op_ADC_18057fcd4d7f59ce(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    carry_reg<Carry::add,4>(s,24,s.load(u32(s.reg(0,4)+p0),4));
    s.retire();
}
void op_ADC_1c02c088abc8cc4a(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    carry_reg<Carry::add,4>(s,28,p0);
    s.retire();
}
void op_ADC_1c7c75231deff9f4(Client& m,u32 pc) {
    Step s(m,pc,2);
    carry_reg<Carry::add,4>(s,8,s.reg(20,4));
    s.retire();
}
void op_ADDSS_1134206a4053be2d(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::add,5,2);
}
void op_ADDSS_169eaaf817928749(Client& m,u32 pc,Word p0) {
    Step s(m,pc,9);
    sse32::mem(m,s,pc,sse32::Op::add,4,u32(p0+s.reg(16,4)));
}
void op_ADDSS_16e2d3e928b98ca4(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::add,5,7);
}
void op_ADDSS_1d5d2fbcd69737a5(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    sse32::mem(m,s,pc,sse32::Op::add,2,u32(p0+s.reg(0,4)));
}
void op_ADDSS_1da5d7327dd99d85(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    sse32::mem(m,s,pc,sse32::Op::add,1,u32(p0+s.reg(0,4)));
}
void op_ADDSS_1e3d5d6941a2170a(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::add,0,3);
}
void op_ADD_102a2bc410668084(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
    s.set_flag(512,carry(t0,s.reg(20,4),32));
    s.set_flag(516,((t0^s.reg(20,4)^(t0+s.reg(20,4)))>>4)&1);
    s.set_flag(523,scarry(t0,s.reg(20,4),32));
    [[maybe_unused]] const Word t3=add(t0,s.reg(20,4),32);
    s.store(s.reg(0,4),4,t3);
    [[maybe_unused]] const Word t5=s.load(s.reg(0,4),4);
    s.set_flag(519,sless(t5,p0,32));
    s.set_flag(518,equal(t5,p0,32));
    [[maybe_unused]] const Word t8=bit_and(t5,p1,32);
    [[maybe_unused]] const Word t9=popcount(t8,32);
    [[maybe_unused]] const Word t10=bit_and(t9,p2,8);
    s.set_flag(514,equal(t10,p0,8));
    s.retire();
}
void op_ADD_10857ca1ab61e5ed(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    s.set_flag(512,carry(s.load(p0,4),s.reg(8,4),32));
    s.set_flag(516,((s.load(p0,4)^s.reg(8,4)^(s.load(p0,4)+s.reg(8,4)))>>4)&1);
    s.set_flag(523,scarry(s.load(p0,4),s.reg(8,4),32));
    s.store(p0,4,add(s.load(p0,4),s.reg(8,4),32));
    s.set_flag(519,sless(s.load(p0,4),p1,32));
    s.set_flag(518,equal(s.load(p0,4),p1,32));
    [[maybe_unused]] const Word t5=bit_and(s.load(p0,4),p2,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p3,8);
    s.set_flag(514,equal(t7,p1,8));
    s.retire();
}
void op_ADD_10c1976e36c8f4a1(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
    s.set_flag(512,carry(s.reg(20,4),t0,32));
    s.set_flag(516,((s.reg(20,4)^t0^(s.reg(20,4)+t0))>>4)&1);
    s.set_flag(523,scarry(s.reg(20,4),t0,32));
    s.put(20,4,add(s.reg(20,4),t0,32));
    s.set_flag(519,sless(s.reg(20,4),p0,32));
    s.set_flag(518,equal(s.reg(20,4),p0,32));
    [[maybe_unused]] const Word t6=bit_and(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t7=popcount(t6,32);
    [[maybe_unused]] const Word t8=bit_and(t7,p2,8);
    s.set_flag(514,equal(t8,p0,8));
    s.retire();
}
void op_ADD_123b6557105923bd(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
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
void op_ADD_12cddf467edd80c7(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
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
void op_ADD_1335204bd9ab8351(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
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
void op_ADD_1366ea1f6251d4ce(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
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
void op_ADD_15f9c79a21b0beba(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    s.set_flag(512,carry(s.reg(4,2),s.reg(20,2),16));
    s.set_flag(516,((s.reg(4,2)^s.reg(20,2)^(s.reg(4,2)+s.reg(20,2)))>>4)&1);
    s.set_flag(523,scarry(s.reg(4,2),s.reg(20,2),16));
    s.put(4,2,add(s.reg(4,2),s.reg(20,2),16));
    s.set_flag(519,sless(s.reg(4,2),p0,16));
    s.set_flag(518,equal(s.reg(4,2),p0,16));
    [[maybe_unused]] const Word t5=bit_and(s.reg(4,2),p1,16);
    [[maybe_unused]] const Word t6=popcount(t5,16);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.retire();
}
void op_ADD_1612c11a8c24dd59(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    s.set_flag(512,carry(s.reg(24,2),s.reg(4,2),16));
    s.set_flag(516,((s.reg(24,2)^s.reg(4,2)^(s.reg(24,2)+s.reg(4,2)))>>4)&1);
    s.set_flag(523,scarry(s.reg(24,2),s.reg(4,2),16));
    s.put(24,2,add(s.reg(24,2),s.reg(4,2),16));
    s.set_flag(519,sless(s.reg(24,2),p0,16));
    s.set_flag(518,equal(s.reg(24,2),p0,16));
    [[maybe_unused]] const Word t5=bit_and(s.reg(24,2),p1,16);
    [[maybe_unused]] const Word t6=popcount(t5,16);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.retire();
}
void op_ADD_172c99c04961d120(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.load(t0,2);
    s.set_flag(512,carry(s.reg(0,2),t1,16));
    s.set_flag(516,((s.reg(0,2)^t1^(s.reg(0,2)+t1))>>4)&1);
    s.set_flag(523,scarry(s.reg(0,2),t1,16));
    s.put(0,2,add(s.reg(0,2),t1,16));
    s.set_flag(519,sless(s.reg(0,2),p1,16));
    s.set_flag(518,equal(s.reg(0,2),p1,16));
    [[maybe_unused]] const Word t7=bit_and(s.reg(0,2),p2,16);
    [[maybe_unused]] const Word t8=popcount(t7,16);
    [[maybe_unused]] const Word t9=bit_and(t8,p3,8);
    s.set_flag(514,equal(t9,p1,8));
    s.retire();
}
void op_ADD_1754c31881bf7f55(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    s.set_flag(512,carry(s.load(p0,4),s.reg(24,4),32));
    s.set_flag(516,((s.load(p0,4)^s.reg(24,4)^(s.load(p0,4)+s.reg(24,4)))>>4)&1);
    s.set_flag(523,scarry(s.load(p0,4),s.reg(24,4),32));
    s.store(p0,4,add(s.load(p0,4),s.reg(24,4),32));
    s.set_flag(519,sless(s.load(p0,4),p1,32));
    s.set_flag(518,equal(s.load(p0,4),p1,32));
    [[maybe_unused]] const Word t5=bit_and(s.load(p0,4),p2,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p3,8);
    s.set_flag(514,equal(t7,p1,8));
    s.retire();
}
void op_ADD_18ed1654b1995ef5(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,8);
    [[maybe_unused]] const Word t0=add(p0,s.reg(24,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,2);
    s.set_flag(512,carry(t3,s.reg(20,2),16));
    s.set_flag(516,((t3^s.reg(20,2)^(t3+s.reg(20,2)))>>4)&1);
    s.set_flag(523,scarry(t3,s.reg(20,2),16));
    [[maybe_unused]] const Word t6=add(t3,s.reg(20,2),16);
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
void op_ADD_1949268b6fb880b2(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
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
void op_ADD_1a46b6a33cb50470(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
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
void op_ADD_1a8f64d6f13b2448(Client& m,u32 pc,Word p0,Word p1,Word p2) {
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
    [[maybe_unused]] const Word t10=bit_and(t9,p0,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
void op_ADD_1ac5d5d0c080dc19(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.set_flag(512,carry(t1,s.reg(12,4),32));
    s.set_flag(516,((t1^s.reg(12,4)^(t1+s.reg(12,4)))>>4)&1);
    s.set_flag(523,scarry(t1,s.reg(12,4),32));
    [[maybe_unused]] const Word t4=add(t1,s.reg(12,4),32);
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
void op_ADD_1b519f0eedba36dc(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
    s.set_flag(512,carry(t0,s.reg(8,4),32));
    s.set_flag(516,((t0^s.reg(8,4)^(t0+s.reg(8,4)))>>4)&1);
    s.set_flag(523,scarry(t0,s.reg(8,4),32));
    [[maybe_unused]] const Word t3=add(t0,s.reg(8,4),32);
    s.store(s.reg(24,4),4,t3);
    [[maybe_unused]] const Word t5=s.load(s.reg(24,4),4);
    s.set_flag(519,sless(t5,p0,32));
    s.set_flag(518,equal(t5,p0,32));
    [[maybe_unused]] const Word t8=bit_and(t5,p1,32);
    [[maybe_unused]] const Word t9=popcount(t8,32);
    [[maybe_unused]] const Word t10=bit_and(t9,p2,8);
    s.set_flag(514,equal(t10,p0,8));
    s.retire();
}
void op_ADD_1c6bc3453fcf229b(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.set_flag(512,carry(s.reg(20,4),t2,32));
    s.set_flag(516,((s.reg(20,4)^t2^(s.reg(20,4)+t2))>>4)&1);
    s.set_flag(523,scarry(s.reg(20,4),t2,32));
    s.put(20,4,add(s.reg(20,4),t2,32));
    s.set_flag(519,sless(s.reg(20,4),p2,32));
    s.set_flag(518,equal(s.reg(20,4),p2,32));
    [[maybe_unused]] const Word t8=bit_and(s.reg(20,4),p3,32);
    [[maybe_unused]] const Word t9=popcount(t8,32);
    [[maybe_unused]] const Word t10=bit_and(t9,p4,8);
    s.set_flag(514,equal(t10,p2,8));
    s.retire();
}
void op_ADD_1d8b7ed4bfbaff7a(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,carry(s.reg(20,4),s.reg(12,4),32));
    s.set_flag(516,((s.reg(20,4)^s.reg(12,4)^(s.reg(20,4)+s.reg(12,4)))>>4)&1);
    s.set_flag(523,scarry(s.reg(20,4),s.reg(12,4),32));
    s.put(20,4,add(s.reg(20,4),s.reg(12,4),32));
    s.set_flag(519,sless(s.reg(20,4),p0,32));
    s.set_flag(518,equal(s.reg(20,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.retire();
}
void op_ADD_1e1486d0d17622b1(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(4,4),4);
    s.set_flag(512,carry(t0,s.reg(0,4),32));
    s.set_flag(516,((t0^s.reg(0,4)^(t0+s.reg(0,4)))>>4)&1);
    s.set_flag(523,scarry(t0,s.reg(0,4),32));
    [[maybe_unused]] const Word t3=add(t0,s.reg(0,4),32);
    s.store(s.reg(4,4),4,t3);
    [[maybe_unused]] const Word t5=s.load(s.reg(4,4),4);
    s.set_flag(519,sless(t5,p0,32));
    s.set_flag(518,equal(t5,p0,32));
    [[maybe_unused]] const Word t8=bit_and(t5,p1,32);
    [[maybe_unused]] const Word t9=popcount(t8,32);
    [[maybe_unused]] const Word t10=bit_and(t9,p2,8);
    s.set_flag(514,equal(t10,p0,8));
    s.retire();
}
void op_ADD_1e3f417348208e95(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,2);
    s.set_flag(512,carry(s.reg(4,2),t1,16));
    s.set_flag(516,((s.reg(4,2)^t1^(s.reg(4,2)+t1))>>4)&1);
    s.set_flag(523,scarry(s.reg(4,2),t1,16));
    s.put(4,2,add(s.reg(4,2),t1,16));
    s.set_flag(519,sless(s.reg(4,2),p1,16));
    s.set_flag(518,equal(s.reg(4,2),p1,16));
    [[maybe_unused]] const Word t7=bit_and(s.reg(4,2),p2,16);
    [[maybe_unused]] const Word t8=popcount(t7,16);
    [[maybe_unused]] const Word t9=bit_and(t8,p3,8);
    s.set_flag(514,equal(t9,p1,8));
    s.retire();
}
void op_ADD_1f38a01e3bd6cb22(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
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
    [[maybe_unused]] const Word t11=bit_and(t10,p1,8);
    s.set_flag(514,equal(t11,p2,8));
    s.retire();
}
void op_AND_108d2e535c22b527(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,4);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(0,2,bit_and(s.reg(0,2),p1,16));
    s.set_flag(519,sless(s.reg(0,2),p0,16));
    s.set_flag(518,equal(s.reg(0,2),p0,16));
    [[maybe_unused]] const Word t5=bit_and(s.reg(0,2),p1,16);
    [[maybe_unused]] const Word t6=popcount(t5,16);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_AND_142b7f24eb131757(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(0,1,bit_and(s.reg(0,1),s.reg(8,1),8));
    s.set_flag(519,sless(s.reg(0,1),p0,8));
    s.set_flag(518,equal(s.reg(0,1),p0,8));
    [[maybe_unused]] const Word t5=bit_and(s.reg(0,1),p1,8);
    [[maybe_unused]] const Word t6=popcount(t5,8);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_AND_14aa2a22dcca75db(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(28,4,bit_and(s.reg(28,4),s.reg(24,4),32));
    s.set_flag(519,sless(s.reg(28,4),p0,32));
    s.set_flag(518,equal(s.reg(28,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(28,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_AND_1a8259d24b503b92(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,6);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(12,4,bit_and(s.reg(12,4),p1,32));
    s.set_flag(519,sless(s.reg(12,4),p0,32));
    s.set_flag(518,equal(s.reg(12,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(12,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_AND_1ab37b1921d30704(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(8,4,bit_and(s.reg(8,4),p1,32));
    s.set_flag(519,sless(s.reg(8,4),p0,32));
    s.set_flag(518,equal(s.reg(8,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(8,4),p2,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p1,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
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
void op_AND_1d08248e58eda2e0(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
    s.set_flag(512,p1);
    s.set_flag(523,p1);
    [[maybe_unused]] const Word t3=s.load(t0,4);
    [[maybe_unused]] const Word t4=bit_and(t3,p2,32);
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
void op_AND_1d9468998723a31a(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    s.set_flag(512,p1);
    s.set_flag(523,p1);
    [[maybe_unused]] const Word t3=s.load(t0,4);
    s.put(0,4,bit_and(s.reg(0,4),t3,32));
    s.set_flag(519,sless(s.reg(0,4),p1,32));
    s.set_flag(518,equal(s.reg(0,4),p1,32));
    [[maybe_unused]] const Word t7=bit_and(s.reg(0,4),p2,32);
    [[maybe_unused]] const Word t8=popcount(t7,32);
    [[maybe_unused]] const Word t9=bit_and(t8,p3,8);
    s.set_flag(514,equal(t9,p1,8));
    s.invalidate(516);
    s.retire();
}
void op_CMOVA_1eae0fcfa9cda505(Client& m,u32 pc) {
    Step s(m,pc,3);
    cmov_reg<Cmov::a,0,8>(s);
    s.retire();
}
void op_CMOVL_1a8bafc8041530f6(Client& m,u32 pc) {
    Step s(m,pc,3);
    cmov_reg<Cmov::l,4,0>(s);
    s.retire();
}
void op_CMOVNZ_1168287f20d344ef(Client& m,u32 pc) {
    Step s(m,pc,3);
    cmov_reg<Cmov::nz,12,24>(s);
    s.retire();
}
void op_CMOVNZ_1fd20db88cc38596(Client& m,u32 pc) {
    Step s(m,pc,3);
    cmov_reg<Cmov::nz,20,0>(s);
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
void op_CMP_10619e9f0b7a851f(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(8,4),1);
    [[maybe_unused]] const Word t1=t0;
    s.set_flag(512,less(s.reg(0,1),t1,8));
    s.set_flag(516,((s.reg(0,1)^t1^(s.reg(0,1)-t1))>>4)&1);
    s.set_flag(523,sborrow(s.reg(0,1),t1,8));
    [[maybe_unused]] const Word t4=sub(s.reg(0,1),t1,8);
    s.set_flag(519,sless(t4,p0,8));
    s.set_flag(518,equal(t4,p0,8));
    [[maybe_unused]] const Word t7=bit_and(t4,p1,8);
    [[maybe_unused]] const Word t8=popcount(t7,8);
    [[maybe_unused]] const Word t9=bit_and(t8,p2,8);
    s.set_flag(514,equal(t9,p0,8));
    s.retire();
}
void op_CMP_10e88415e380363d(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(28,4);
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
void op_CMP_11398b2ca795dc00(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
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
void op_CMP_11899017cc8b36b9(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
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
void op_CMP_119cf54420d6abd8(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(8,4),4);
    [[maybe_unused]] const Word t1=t0;
    s.set_flag(512,less(s.reg(28,4),t1,32));
    s.set_flag(516,((s.reg(28,4)^t1^(s.reg(28,4)-t1))>>4)&1);
    s.set_flag(523,sborrow(s.reg(28,4),t1,32));
    [[maybe_unused]] const Word t4=sub(s.reg(28,4),t1,32);
    s.set_flag(519,sless(t4,p0,32));
    s.set_flag(518,equal(t4,p0,32));
    [[maybe_unused]] const Word t7=bit_and(t4,p1,32);
    [[maybe_unused]] const Word t8=popcount(t7,32);
    [[maybe_unused]] const Word t9=bit_and(t8,p2,8);
    s.set_flag(514,equal(t9,p0,8));
    s.retire();
}
void op_CMP_11aa9a218b630c34(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(8,4),p0,32);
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
void op_CMP_11dd96fa0e1701e5(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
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
void op_CMP_1214d2914e36c190(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    [[maybe_unused]] const Word t2=t1;
    s.set_flag(512,less(t2,s.reg(4,1),8));
    s.set_flag(516,((t2^s.reg(4,1)^(t2-s.reg(4,1)))>>4)&1);
    s.set_flag(523,sborrow(t2,s.reg(4,1),8));
    [[maybe_unused]] const Word t5=sub(t2,s.reg(4,1),8);
    s.set_flag(519,sless(t5,p1,8));
    s.set_flag(518,equal(t5,p1,8));
    [[maybe_unused]] const Word t8=bit_and(t5,p2,8);
    [[maybe_unused]] const Word t9=popcount(t8,8);
    [[maybe_unused]] const Word t10=bit_and(t9,p3,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
void op_CMP_1248f2c53db95e02(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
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
void op_CMP_125b921aff708f1d(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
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
void op_CMP_127b4edd56fd292f(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(8,4),4);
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
void op_CMP_12a558f613e10812(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,7);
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
void op_CMP_12cd1890d11c5f71(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(28,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(24,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,1);
    [[maybe_unused]] const Word t4=t3;
    s.set_flag(512,less(s.reg(0,1),t4,8));
    s.set_flag(516,((s.reg(0,1)^t4^(s.reg(0,1)-t4))>>4)&1);
    s.set_flag(523,sborrow(s.reg(0,1),t4,8));
    [[maybe_unused]] const Word t7=sub(s.reg(0,1),t4,8);
    s.set_flag(519,sless(t7,p2,8));
    s.set_flag(518,equal(t7,p2,8));
    [[maybe_unused]] const Word t10=bit_and(t7,p3,8);
    [[maybe_unused]] const Word t11=popcount(t10,8);
    [[maybe_unused]] const Word t12=bit_and(t11,p1,8);
    s.set_flag(514,equal(t12,p2,8));
    s.retire();
}
void op_CMP_13c1513fdb494ea1(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(0,1);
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
void op_CMP_13feb5ff4ca2e641(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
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
void op_CMP_14040bb7d1b81f66(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,7);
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
void op_CMP_141579f545af8681(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(28,4),2);
    [[maybe_unused]] const Word t1=t0;
    s.set_flag(512,less(s.reg(12,2),t1,16));
    s.set_flag(516,((s.reg(12,2)^t1^(s.reg(12,2)-t1))>>4)&1);
    s.set_flag(523,sborrow(s.reg(12,2),t1,16));
    [[maybe_unused]] const Word t4=sub(s.reg(12,2),t1,16);
    s.set_flag(519,sless(t4,p0,16));
    s.set_flag(518,equal(t4,p0,16));
    [[maybe_unused]] const Word t7=bit_and(t4,p1,16);
    [[maybe_unused]] const Word t8=popcount(t7,16);
    [[maybe_unused]] const Word t9=bit_and(t8,p2,8);
    s.set_flag(514,equal(t9,p0,8));
    s.retire();
}
void op_CMP_1470fd58758aaec2(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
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
void op_CMP_14a9a75fe9956210(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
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
void op_CMP_1573d783307f94cb(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,4);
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
    [[maybe_unused]] const Word t10=bit_and(t9,p4,8);
    s.set_flag(514,equal(t10,p2,8));
    s.retire();
}
void op_CMP_1607d9f7e57fee6e(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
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
void op_CMP_1625a1b35b5990d3(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.reg(28,2);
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
void op_CMP_167b1c2396bc70d7(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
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
void op_CMP_16a631770deb41c7(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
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
void op_CMP_1734b732b6d90e62(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
    [[maybe_unused]] const Word t1=t0;
    s.set_flag(512,less(s.reg(12,4),t1,32));
    s.set_flag(516,((s.reg(12,4)^t1^(s.reg(12,4)-t1))>>4)&1);
    s.set_flag(523,sborrow(s.reg(12,4),t1,32));
    [[maybe_unused]] const Word t4=sub(s.reg(12,4),t1,32);
    s.set_flag(519,sless(t4,p0,32));
    s.set_flag(518,equal(t4,p0,32));
    [[maybe_unused]] const Word t7=bit_and(t4,p1,32);
    [[maybe_unused]] const Word t8=popcount(t7,32);
    [[maybe_unused]] const Word t9=bit_and(t8,p2,8);
    s.set_flag(514,equal(t9,p0,8));
    s.retire();
}
void op_CMP_1748fbb3d75d217d(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    [[maybe_unused]] const Word t2=t1;
    s.set_flag(512,less(t2,p0,32));
    s.set_flag(516,((t2^p0^(t2-p0))>>4)&1);
    s.set_flag(523,sborrow(t2,p0,32));
    [[maybe_unused]] const Word t5=sub(t2,p0,32);
    s.set_flag(519,sless(t5,p1,32));
    s.set_flag(518,equal(t5,p1,32));
    [[maybe_unused]] const Word t8=bit_and(t5,p2,32);
    [[maybe_unused]] const Word t9=popcount(t8,32);
    [[maybe_unused]] const Word t10=bit_and(t9,p3,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
void op_CMP_177db76cf118aba1(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(20,4),1);
    [[maybe_unused]] const Word t1=t0;
    s.set_flag(512,less(s.reg(0,1),t1,8));
    s.set_flag(516,((s.reg(0,1)^t1^(s.reg(0,1)-t1))>>4)&1);
    s.set_flag(523,sborrow(s.reg(0,1),t1,8));
    [[maybe_unused]] const Word t4=sub(s.reg(0,1),t1,8);
    s.set_flag(519,sless(t4,p0,8));
    s.set_flag(518,equal(t4,p0,8));
    [[maybe_unused]] const Word t7=bit_and(t4,p1,8);
    [[maybe_unused]] const Word t8=popcount(t7,8);
    [[maybe_unused]] const Word t9=bit_and(t8,p2,8);
    s.set_flag(514,equal(t9,p0,8));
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
void op_CMP_18ac5b34fe0674b9(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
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
void op_CMP_1914d551034eb58a(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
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
void op_CMP_1a78518e6403a44e(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,2);
    [[maybe_unused]] const Word t3=t2;
    s.set_flag(512,less(t3,p1,16));
    s.set_flag(516,((t3^p1^(t3-p1))>>4)&1);
    s.set_flag(523,sborrow(t3,p1,16));
    [[maybe_unused]] const Word t6=sub(t3,p1,16);
    s.set_flag(519,sless(t6,p2,16));
    s.set_flag(518,equal(t6,p2,16));
    [[maybe_unused]] const Word t9=bit_and(t6,p3,16);
    [[maybe_unused]] const Word t10=popcount(t9,16);
    [[maybe_unused]] const Word t11=bit_and(t10,p0,8);
    s.set_flag(514,equal(t11,p2,8));
    s.retire();
}
void op_CMP_1ab3dee94a6b7101(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.load(t0,2);
    [[maybe_unused]] const Word t2=t1;
    s.set_flag(512,less(t2,s.reg(4,2),16));
    s.set_flag(516,((t2^s.reg(4,2)^(t2-s.reg(4,2)))>>4)&1);
    s.set_flag(523,sborrow(t2,s.reg(4,2),16));
    [[maybe_unused]] const Word t5=sub(t2,s.reg(4,2),16);
    s.set_flag(519,sless(t5,p1,16));
    s.set_flag(518,equal(t5,p1,16));
    [[maybe_unused]] const Word t8=bit_and(t5,p2,16);
    [[maybe_unused]] const Word t9=popcount(t8,16);
    [[maybe_unused]] const Word t10=bit_and(t9,p3,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
void op_CMP_1bf6518c5148a329(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(4,4),32);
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
void op_CMP_1c165e61d5337e69(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,2);
    [[maybe_unused]] const Word t2=t1;
    s.set_flag(512,less(s.reg(12,2),t2,16));
    s.set_flag(516,((s.reg(12,2)^t2^(s.reg(12,2)-t2))>>4)&1);
    s.set_flag(523,sborrow(s.reg(12,2),t2,16));
    [[maybe_unused]] const Word t5=sub(s.reg(12,2),t2,16);
    s.set_flag(519,sless(t5,p1,16));
    s.set_flag(518,equal(t5,p1,16));
    [[maybe_unused]] const Word t8=bit_and(t5,p2,16);
    [[maybe_unused]] const Word t9=popcount(t8,16);
    [[maybe_unused]] const Word t10=bit_and(t9,p3,8);
    s.set_flag(514,equal(t10,p1,8));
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
void op_CMP_1d0a2e59dd460673(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.reg(4,2);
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
void op_CMP_1d0a91d786f6478e(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(8,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,1);
    [[maybe_unused]] const Word t4=t3;
    s.set_flag(512,less(t4,p1,8));
    s.set_flag(516,((t4^p1^(t4-p1))>>4)&1);
    s.set_flag(523,sborrow(t4,p1,8));
    [[maybe_unused]] const Word t7=sub(t4,p1,8);
    s.set_flag(519,sless(t7,p2,8));
    s.set_flag(518,equal(t7,p2,8));
    [[maybe_unused]] const Word t10=bit_and(t7,p3,8);
    [[maybe_unused]] const Word t11=popcount(t10,8);
    [[maybe_unused]] const Word t12=bit_and(t11,p0,8);
    s.set_flag(514,equal(t12,p2,8));
    s.retire();
}
void op_CMP_1d0c2e3948763071(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=s.reg(28,4);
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
void op_CMP_1d1151baa49345bf(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(12,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    [[maybe_unused]] const Word t3=t2;
    s.set_flag(512,less(t3,s.reg(20,4),32));
    s.set_flag(516,((t3^s.reg(20,4)^(t3-s.reg(20,4)))>>4)&1);
    s.set_flag(523,sborrow(t3,s.reg(20,4),32));
    [[maybe_unused]] const Word t6=sub(t3,s.reg(20,4),32);
    s.set_flag(519,sless(t6,p1,32));
    s.set_flag(518,equal(t6,p1,32));
    [[maybe_unused]] const Word t9=bit_and(t6,p2,32);
    [[maybe_unused]] const Word t10=popcount(t9,32);
    [[maybe_unused]] const Word t11=bit_and(t10,p0,8);
    s.set_flag(514,equal(t11,p1,8));
    s.retire();
}
void op_CMP_1d316e9936a556e4(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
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
void op_CMP_1d470cd88014e445(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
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
void op_CMP_1d91609c1c9e4db6(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    [[maybe_unused]] const Word t3=t2;
    s.set_flag(512,less(s.reg(8,4),t3,32));
    s.set_flag(516,((s.reg(8,4)^t3^(s.reg(8,4)-t3))>>4)&1);
    s.set_flag(523,sborrow(s.reg(8,4),t3,32));
    [[maybe_unused]] const Word t6=sub(s.reg(8,4),t3,32);
    s.set_flag(519,sless(t6,p2,32));
    s.set_flag(518,equal(t6,p2,32));
    [[maybe_unused]] const Word t9=bit_and(t6,p3,32);
    [[maybe_unused]] const Word t10=popcount(t9,32);
    [[maybe_unused]] const Word t11=bit_and(t10,p4,8);
    s.set_flag(514,equal(t11,p2,8));
    s.retire();
}
void op_CMP_1e2ce5846a93a3a1(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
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
void op_CMP_1eb25961ce0af67d(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(28,4),2);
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
void op_CMP_1ecd61deff638171(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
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
    [[maybe_unused]] const Word t10=bit_and(t9,p3,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
void op_CMP_1f4cc6b23cf44469(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,1);
    [[maybe_unused]] const Word t3=t2;
    s.set_flag(512,less(t3,s.reg(8,1),8));
    s.set_flag(516,((t3^s.reg(8,1)^(t3-s.reg(8,1)))>>4)&1);
    s.set_flag(523,sborrow(t3,s.reg(8,1),8));
    [[maybe_unused]] const Word t6=sub(t3,s.reg(8,1),8);
    s.set_flag(519,sless(t6,p1,8));
    s.set_flag(518,equal(t6,p1,8));
    [[maybe_unused]] const Word t9=bit_and(t6,p2,8);
    [[maybe_unused]] const Word t10=popcount(t9,8);
    [[maybe_unused]] const Word t11=bit_and(t10,p0,8);
    s.set_flag(514,equal(t11,p1,8));
    s.retire();
}
void op_CMP_1f61bcbed98d865b(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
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
void op_COMISS_103f71322632c508(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    cmp32::mem(m,s,pc,cmp32::Op::comiss,0,u32(p0+s.reg(0,4)));
}
void op_COMISS_10e1fe5e8c1a76f9(Client& m,u32 pc) {
    Step s(m,pc,3);
    cmp32::reg(m,s,pc,cmp32::Op::comiss,6,0);
}
void op_COMISS_119f27954d3d68b0(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    cmp32::mem(m,s,pc,cmp32::Op::comiss,0,u32(p0+s.reg(20,4)));
}
void op_COMISS_127b94b3d3738ca7(Client& m,u32 pc) {
    Step s(m,pc,3);
    cmp32::reg(m,s,pc,cmp32::Op::comiss,6,7);
}
void op_COMISS_152cfa63d5f4a2f5(Client& m,u32 pc) {
    Step s(m,pc,3);
    cmp32::reg(m,s,pc,cmp32::Op::comiss,3,2);
}
void op_COMISS_159af81a86fce08c(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    cmp32::mem(m,s,pc,cmp32::Op::comiss,4,u32(p0+s.reg(20,4)));
}
void op_COMISS_1609eb26bb644295(Client& m,u32 pc) {
    Step s(m,pc,3);
    cmp32::reg(m,s,pc,cmp32::Op::comiss,7,3);
}
void op_COMISS_1a617cb28af8e87e(Client& m,u32 pc) {
    Step s(m,pc,3);
    cmp32::reg(m,s,pc,cmp32::Op::comiss,4,7);
}
void op_COMISS_1c1ea027d151d250(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    cmp32::mem(m,s,pc,cmp32::Op::comiss,0,u32(p0));
}
void op_COMISS_1f79c6484eacd36e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    cmp32::mem(m,s,pc,cmp32::Op::comiss,0,u32(p0+s.reg(4,4)));
}
void op_CVTSI2SS_16a61945e47e2261(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::cvtsi2ss_reg(m,s,pc,0,20);
}
void op_CVTSI2SS_1b12f77ee77df876(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::cvtsi2ss_reg(m,s,pc,1,0);
}
void op_CVTSI2SS_1d8395a3ed873d3e(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::cvtsi2ss_reg(m,s,pc,6,4);
}
void op_CVTTSD2SI_184125fe76df5360(Client& m,u32 pc) {
    Step s(m,pc,5);
    sse32::cvttsd2si_mem(m,s,pc,0,s.reg(16,4));
}
void op_DEC_110f2ee78e425540(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,1);
    s.set_flag(516,((s.reg(24,4)^p0^(s.reg(24,4)-p0))>>4)&1);
    s.set_flag(523,sborrow(s.reg(24,4),p0,32));
    s.put(24,4,sub(s.reg(24,4),p0,32));
    s.set_flag(519,sless(s.reg(24,4),p1,32));
    s.set_flag(518,equal(s.reg(24,4),p1,32));
    [[maybe_unused]] const Word t4=bit_and(s.reg(24,4),p2,32);
    [[maybe_unused]] const Word t5=popcount(t4,32);
    [[maybe_unused]] const Word t6=bit_and(t5,p0,8);
    s.set_flag(514,equal(t6,p1,8));
    s.retire();
}
void op_DIV_11660e3abd455007(Client& m,u32 pc) {
    Step s(m,pc,2);
    whole::wide_integer<whole::Wide::div>(s,s.reg(12,4),pc);
    s.retire();
}
void op_FADD_1118d9a53603beb2(Client& m,u32 pc,Word p0) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,2},0,3,2,1,u32(p0+s.reg(24,4)),4,pcode::FpOp::add,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FCOMI_196d22e63eddb8bb(Client& m,u32 pc) {
    Step s(m,pc,2);
    u8 flags{};
    const Status status=m.x87.with_memory(m.ram).compare(Insn{pc,2},0,1,1,0,false,&flags);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.set_flag(512,(flags>>0)&1u);
    s.set_flag(514,(flags>>2)&1u);
    s.set_flag(518,(flags>>6)&1u);
    s.set_flag(523,0);
    s.set_flag(516,0);
    s.set_flag(519,0);
    s.retire();
}
void op_FCOMP_17ef801a49f90cc4(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    const Status status=m.x87.with_memory(m.ram).compare_mem(Insn{pc,6},1,5,3,2,u32(p0+s.reg(24,4)),4,true);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FCOMP_19f460013536cf6b(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    const Status status=m.x87.with_memory(m.ram).compare_mem(Insn{pc,3},1,5,3,2,u32(p0+s.reg(0,4)),4,true);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FDIVR_1513d6763ae28197(Client& m,u32 pc,Word p0) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,2},0,3,2,1,u32(p0+s.reg(0,4)),8,pcode::FpOp::divide,true);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FDIV_120b833d5522fccd(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,3},1,4,3,2,u32(p0+s.reg(28,4)),4,pcode::FpOp::divide,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FDIV_1381ea4135e588b4(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,3},1,4,3,2,u32(p0+s.reg(8,4)),4,pcode::FpOp::divide,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FDIV_17b54cd483702b9b(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,3},1,4,3,2,u32(p0+s.reg(24,4)),8,pcode::FpOp::divide,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FDIV_1f485197d08d3e21(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,4},1,4,3,2,u32(p0+s.reg(16,4)),4,pcode::FpOp::divide,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FILD_1a0a6ed4c14dc5bf(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    const Status status=m.x87.with_memory(m.ram).fild_m32(Insn{pc,3},0,11,10,u32(p0+s.reg(16,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FISUB_1dfc0c469ab153f3(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    const Status status=m.x87.with_memory(m.ram).binary_int_mem(Insn{pc,4},1,4,3,2,u32(p0+s.reg(16,4)),4,pcode::FpOp::subtract);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FLD_11f2eece85c22015(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    const Status status=m.x87.with_memory(m.ram).fld_m32(Insn{pc,6},1,12,11,u32(p0+s.reg(4,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FLD_13930a703d7d46d6(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    const Status status=m.x87.with_memory(m.ram).fld_m32(Insn{pc,4},3,14,13,u32(p0+s.reg(20,4)+s.reg(28,4)*4));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FLD_15a7c833aabf7e05(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    const Status status=m.x87.with_memory(m.ram).fld_m32(Insn{pc,4},3,14,13,u32(p0+s.reg(24,4)+s.reg(8,4)*1));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FLD_19aeb807c1fe1ae5(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    const Status status=m.x87.with_memory(m.ram).fld_m32(Insn{pc,4},3,14,13,u32(p0+s.reg(8,4)+s.reg(0,4)*1));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FLD_1de7df994014ed5e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    const Status status=m.x87.with_memory(m.ram).fld_m64(Insn{pc,6},1,12,11,u32(p0+s.reg(0,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FLD_1fe6faf7bdb8a310(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    const Status status=m.x87.with_memory(m.ram).fld_m64(Insn{pc,7},1,12,11,u32(p0+s.reg(16,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FMUL_1a32690ce403dc21(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,3},0,3,2,1,u32(p0+s.reg(16,4)),4,pcode::FpOp::multiply,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FMUL_1bd69ce5c851a69f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,3},1,4,3,2,u32(p0+s.reg(8,4)),4,pcode::FpOp::multiply,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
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
void op_FSTP_1231099385d9b7fc(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    const Status status=m.x87.with_memory(m.ram).fstp_m32(Insn{pc,3},0,1,2,u32(p0+s.reg(20,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FSTP_18a9603f0980983a(Client& m,u32 pc,Word p0) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).fstp_m64(Insn{pc,2},0,1,2,u32(p0+s.reg(12,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FSTP_1a837117d9001702(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    const Status status=m.x87.with_memory(m.ram).fstp_m64(Insn{pc,6},1,2,3,u32(p0+s.reg(24,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FSTP_1aec3d7049046be7(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    const Status status=m.x87.with_memory(m.ram).fstp_m32(Insn{pc,7},1,2,3,u32(p0+s.reg(16,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FST_106176c704aabdf4(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    const Status status=m.x87.with_memory(m.ram).fst_m32(Insn{pc,7},3,4,5,u32(p0+s.reg(12,4)+s.reg(4,4)*4));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FST_174054482367bbd8(Client& m,u32 pc,Word p0) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).fst_m64(Insn{pc,2},0,1,2,u32(p0+s.reg(12,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FST_1ef2fcc2cb9af805(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    const Status status=m.x87.with_memory(m.ram).fst_m64(Insn{pc,3},1,2,3,u32(p0+s.reg(20,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FSUBRP_15806e5dfe7a1900(Client& m,u32 pc) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).binary(Insn{pc,2},0,1,pcode::FpOp::subtract,7,0,true,true);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FSUB_13e88698b59badfc(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,3},0,3,2,1,u32(p0+s.reg(20,4)),4,pcode::FpOp::subtract,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FSUB_14faa5507457eda5(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,6},1,4,3,2,u32(p0+s.reg(28,4)),8,pcode::FpOp::subtract,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FSUB_1825d32c18f84102(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,6},0,2,1,1,u32(p0),8,pcode::FpOp::subtract,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FSUB_1d891d98e400dc9c(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,6},1,4,3,2,u32(p0+s.reg(24,4)),8,pcode::FpOp::subtract,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FUCOMIP_1a7c827c127f570f(Client& m,u32 pc) {
    Step s(m,pc,2);
    u8 flags{};
    const Status status=m.x87.with_memory(m.ram).compare(Insn{pc,2},0,1,2,1,true,&flags);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.set_flag(512,(flags>>0)&1u);
    s.set_flag(514,(flags>>2)&1u);
    s.set_flag(518,(flags>>6)&1u);
    s.set_flag(523,0);
    s.set_flag(516,0);
    s.set_flag(519,0);
    s.retire();
}
void op_FXCH_16dce41d77ca7515(Client& m,u32 pc) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).fxch(Insn{pc,2},0,1);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_IMUL_1042289b6454f829(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=sext(s.reg(8,4),32,64);
    [[maybe_unused]] const Word t1=sext(s.reg(12,4),32,64);
    [[maybe_unused]] const Word t2=mul(t0,t1,64);
    s.put(8,4,subpiece(t2,p0,32));
    [[maybe_unused]] const Word t4=subpiece(t2,p1,32);
    [[maybe_unused]] const Word t5=sext(s.reg(8,4),32,64);
    s.set_flag(512,not_equal(t5,t2,64));
    s.set_flag(523,s.flag(512));
    s.invalidate(514);
    s.invalidate(516);
    s.invalidate(518);
    s.invalidate(519);
    s.retire();
}
void op_IMUL_10b5ff2bd9c15951(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=sext(s.reg(4,4),32,64);
    [[maybe_unused]] const Word t1=sext(s.reg(28,4),32,64);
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
void op_IMUL_112e0ab3d7b468ca(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=sext(s.reg(24,4),32,64);
    [[maybe_unused]] const Word t1=sext(s.reg(8,4),32,64);
    [[maybe_unused]] const Word t2=mul(t0,t1,64);
    s.put(24,4,subpiece(t2,p0,32));
    [[maybe_unused]] const Word t4=subpiece(t2,p1,32);
    [[maybe_unused]] const Word t5=sext(s.reg(24,4),32,64);
    s.set_flag(512,not_equal(t5,t2,64));
    s.set_flag(523,s.flag(512));
    s.invalidate(514);
    s.invalidate(516);
    s.invalidate(518);
    s.invalidate(519);
    s.retire();
}
void op_IMUL_135b7d681b2e346a(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=sext(s.reg(20,4),32,64);
    [[maybe_unused]] const Word t1=sext(s.reg(24,4),32,64);
    [[maybe_unused]] const Word t2=mul(t0,t1,64);
    s.put(20,4,subpiece(t2,p0,32));
    [[maybe_unused]] const Word t4=subpiece(t2,p1,32);
    [[maybe_unused]] const Word t5=sext(s.reg(20,4),32,64);
    s.set_flag(512,not_equal(t5,t2,64));
    s.set_flag(523,s.flag(512));
    s.invalidate(514);
    s.invalidate(516);
    s.invalidate(518);
    s.invalidate(519);
    s.retire();
}
void op_IMUL_14938bf760f9efdd(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=sext(s.reg(8,4),32,64);
    [[maybe_unused]] const Word t1=sext(p0,32,64);
    [[maybe_unused]] const Word t2=mul(t0,t1,64);
    s.put(8,4,subpiece(t2,p1,32));
    [[maybe_unused]] const Word t4=subpiece(t2,p2,32);
    [[maybe_unused]] const Word t5=sext(s.reg(8,4),32,64);
    s.set_flag(512,not_equal(t5,t2,64));
    s.set_flag(523,s.flag(512));
    s.invalidate(514);
    s.invalidate(516);
    s.invalidate(518);
    s.invalidate(519);
    s.retire();
}
void op_IMUL_1965a55d5a6a6626(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=sext(s.reg(24,4),32,64);
    [[maybe_unused]] const Word t1=sext(s.reg(0,4),32,64);
    [[maybe_unused]] const Word t2=mul(t0,t1,64);
    s.put(24,4,subpiece(t2,p0,32));
    [[maybe_unused]] const Word t4=subpiece(t2,p1,32);
    [[maybe_unused]] const Word t5=sext(s.reg(24,4),32,64);
    s.set_flag(512,not_equal(t5,t2,64));
    s.set_flag(523,s.flag(512));
    s.invalidate(514);
    s.invalidate(516);
    s.invalidate(518);
    s.invalidate(519);
    s.retire();
}
void op_IMUL_1ac8d9e813bd7126(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=sext(s.reg(12,4),32,64);
    [[maybe_unused]] const Word t1=sext(s.reg(0,4),32,64);
    [[maybe_unused]] const Word t2=mul(t0,t1,64);
    s.put(12,4,subpiece(t2,p0,32));
    [[maybe_unused]] const Word t4=subpiece(t2,p1,32);
    [[maybe_unused]] const Word t5=sext(s.reg(12,4),32,64);
    s.set_flag(512,not_equal(t5,t2,64));
    s.set_flag(523,s.flag(512));
    s.invalidate(514);
    s.invalidate(516);
    s.invalidate(518);
    s.invalidate(519);
    s.retire();
}
void op_IMUL_1c7b989230f6320d(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=sext(s.reg(4,4),32,64);
    [[maybe_unused]] const Word t1=sext(s.reg(0,4),32,64);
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
void op_IMUL_1d104cddd8e2c534(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=sext(s.reg(8,4),32,64);
    [[maybe_unused]] const Word t1=sext(p0,32,64);
    [[maybe_unused]] const Word t2=mul(t0,t1,64);
    s.put(8,4,subpiece(t2,p1,32));
    [[maybe_unused]] const Word t4=subpiece(t2,p2,32);
    [[maybe_unused]] const Word t5=sext(s.reg(8,4),32,64);
    s.set_flag(512,not_equal(t5,t2,64));
    s.set_flag(523,s.flag(512));
    s.invalidate(514);
    s.invalidate(516);
    s.invalidate(518);
    s.invalidate(519);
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
bool op_JG_1f3856d26b7134c8(Client& m,u32 pc) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=bool_negate(s.flag(518));
    [[maybe_unused]] const Word t1=equal(s.flag(523),s.flag(519),8);
    [[maybe_unused]] const Word t2=bool_and(t0,t1);
    const bool taken=t2!=0;
    s.retire();
    return taken;
}
bool op_JZ_1350cc0dd448a91b(Client& m,u32 pc) {
    Step s(m,pc,6);
    const bool taken=s.flag(518)!=0;
    s.retire();
    return taken;
}
void op_LEA_1001d15d0e5357ce(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(12,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(24,4,t2);
    s.retire();
}
void op_LEA_1026a87bdaaf2b22(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(28,4,t2);
    s.retire();
}
void op_LEA_11c9a589d35af738(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(12,4),t0,32);
    s.put(4,4,t1);
    s.retire();
}
void op_LEA_11ff4a9518c02f8f(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(28,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(8,4,t2);
    s.retire();
}
void op_LEA_122f6d080a61b113(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
    s.put(8,4,t1);
    s.retire();
}
void op_LEA_124f0698d014cd16(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    s.put(12,4,t1);
    s.retire();
}
void op_LEA_1275810aeddd37dc(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(24,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(28,4,t2);
    s.retire();
}
void op_LEA_12a49a6cba4b5c53(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(28,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(12,4,t2);
    s.retire();
}
void op_LEA_12c9db1f2dbd879d(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(28,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(20,4,t2);
    s.retire();
}
void op_LEA_12dc2ea1f1e0413c(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
    s.put(8,4,t0);
    s.retire();
}
void op_LEA_130ecc3140f7774b(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    s.put(0,4,t0);
    s.retire();
}
void op_LEA_1353e557e9cc6352(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(28,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(4,4,t2);
    s.retire();
}
void op_LEA_13542f0545cdabd7(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    s.put(28,4,t0);
    s.retire();
}
void op_LEA_13a8ef776b12a167(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(12,4),t0,32);
    s.put(12,4,t1);
    s.retire();
}
void op_LEA_141155092a8a225f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    s.put(4,4,t1);
    s.retire();
}
void op_LEA_1411ad6d320b5dfb(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(12,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(0,4,t2);
    s.retire();
}
void op_LEA_14b87001d9eee30e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(24,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(24,4,t2);
    s.retire();
}
void op_LEA_15086f864d7e9818(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    s.put(0,4,t1);
    s.retire();
}
void op_LEA_1516cf3bc0c904f5(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(24,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(8,4,t2);
    s.retire();
}
void op_LEA_155bb76f87423224(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
    s.put(20,4,t0);
    s.retire();
}
void op_LEA_156e7fa800e5ef20(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    s.put(12,4,t1);
    s.retire();
}
void op_LEA_1576951f4c1c97e1(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(8,4,t2);
    s.retire();
}
void op_LEA_15c966e1b6d13e5d(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.put(4,4,s.reg(4,4));
    s.retire();
}
void op_LEA_15de9f278e3a80e4(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    s.put(4,4,t1);
    s.retire();
}
void op_LEA_160a83728c452fe9(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(0,4,t2);
    s.retire();
}
void op_LEA_162343d7849f4cbd(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    s.put(8,4,t1);
    s.retire();
}
void op_LEA_163e6eff8bc226cf(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(24,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(20,4,t2);
    s.retire();
}
void op_LEA_16481c777365797d(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    s.put(12,4,t1);
    s.retire();
}
void op_LEA_165c576752a88d92(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(28,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(8,4,t2);
    s.retire();
}
void op_LEA_16743faa0ac4bada(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(28,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(24,4,t2);
    s.retire();
}
void op_LEA_16dafc2e397b517c(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    s.put(12,4,t1);
    s.retire();
}
void op_LEA_16ddff66a3af28f2(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(0,4,t2);
    s.retire();
}
void op_LEA_170312c04eb60b05(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(8,4),p0,32);
    s.put(28,4,t0);
    s.retire();
}
void op_LEA_174f46368e2a9337(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    s.put(0,4,t0);
    s.retire();
}
void op_LEA_1775545f089c7147(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(12,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(12,4,t2);
    s.retire();
}
void op_LEA_17affc94b5ba5daf(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    s.put(20,4,t1);
    s.retire();
}
void op_LEA_17c52e529b3e35f5(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(0,4,t2);
    s.retire();
}
void op_LEA_17cded0e6e3cbb78(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(24,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(4,4,t2);
    s.retire();
}
void op_LEA_17e44740e192b1c8(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(4,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(12,4,t2);
    s.retire();
}
void op_LEA_18b66da150c2cd2b(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    s.put(28,4,t1);
    s.retire();
}
void op_LEA_1973081970b96d08(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    s.put(28,4,t1);
    s.retire();
}
void op_LEA_1978723ffbe6b8eb(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(8,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(28,4,t2);
    s.retire();
}
void op_LEA_1a6acad0ba2211a5(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(28,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(0,4,t2);
    s.retire();
}
void op_LEA_1a8adf9ad45408c8(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    s.put(0,4,t0);
    s.retire();
}
void op_LEA_1a948d335b5cb0a8(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(8,4,t2);
    s.retire();
}
void op_LEA_1aa37b772f7fc946(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(28,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(0,4,t2);
    s.retire();
}
void op_LEA_1b7aeee12cb5905a(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    s.put(28,4,t1);
    s.retire();
}
void op_LEA_1c4e43b80ec1d130(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(28,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(0,4,t2);
    s.retire();
}
void op_LEA_1cb5c0d76c4b4558(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(8,4),p0,32);
    s.put(4,4,t0);
    s.retire();
}
void op_LEA_1cc45be556c594aa(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    s.put(8,4,t1);
    s.retire();
}
void op_LEA_1d16223472f53826(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(28,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(8,4,t2);
    s.retire();
}
void op_LEA_1d46d22c75901c23(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(24,4,t2);
    s.retire();
}
void op_LEA_1d49d81047446be3(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    s.put(8,4,t1);
    s.retire();
}
void op_LEA_1d7fc5f67240f259(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(8,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(28,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(4,4,t2);
    s.retire();
}
void op_LEA_1ea7f83968a18d24(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
    s.put(24,4,t1);
    s.retire();
}
void op_LEA_1ed9baf183360730(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    s.put(4,4,t1);
    s.retire();
}
void op_LEA_1f697f279d30e9cb(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(4,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(24,4,t2);
    s.retire();
}
void op_LEA_1f6b19e11214b6b6(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    s.put(28,4,t1);
    s.retire();
}
void op_LEA_1f6ce63984388542(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    s.put(8,4,t1);
    s.retire();
}
void op_MOVAPS_103b5ca53811313b(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.retire();
    m.xmm[2]=m.xmm[4];
}
void op_MOVAPS_145d1f611511ab83(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.retire();
    m.xmm[1]=m.xmm[4];
}
void op_MOVAPS_19e4156a6bba0103(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.retire();
    m.xmm[4]=m.xmm[2];
}
void op_MOVAPS_1d3f5e2ddef1df11(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.retire();
    m.xmm[0]=m.xmm[4];
}
void op_MOVSS_1153cb3f7ef0a00a(Client& m,u32 pc) {
    Step s(m,pc,5);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(s.reg(16,4),4)));
    s.retire();
    m.xmm[2]=loaded;
}
void op_MOVSS_11b14193180329a6(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    s.store(add(s.reg(24,4),mul(s.reg(28,4),p0,32),32),4,xmm_scalar(m.xmm[0],pc));
    s.retire();
}
void op_MOVSS_1207ca8392343189(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    s.store(p0,4,xmm_scalar(m.xmm[3],pc));
    s.retire();
}
void op_MOVSS_1352fa7b111f62f5(Client& m,u32 pc) {
    Step s(m,pc,4);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(s.reg(8,4),4)));
    s.retire();
    m.xmm[4]=loaded;
}
void op_MOVSS_13ce2a195924e145(Client& m,u32 pc) {
    Step s(m,pc,4);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(s.reg(0,4),4)));
    s.retire();
    m.xmm[5]=loaded;
}
void op_MOVSS_141dcb5dc80de011(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(s.reg(28,4),mul(s.reg(24,4),p0,32),32),4)));
    s.retire();
    m.xmm[1]=loaded;
}
void op_MOVSS_14a5edb630cec47e(Client& m,u32 pc) {
    Step s(m,pc,4);
    s.store(s.reg(24,4),4,xmm_scalar(m.xmm[4],pc));
    s.retire();
}
void op_MOVSS_14eced6e1f0ff6d0(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(s.reg(12,4),p0,32),4)));
    s.retire();
    m.xmm[2]=loaded;
}
void op_MOVSS_154c85f3c9e0c53b(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(s.reg(4,4),mul(s.reg(0,4),p0,32),32),4)));
    s.retire();
    m.xmm[1]=loaded;
}
void op_MOVSS_16a51d671dec2bee(Client& m,u32 pc) {
    Step s(m,pc,5);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(s.reg(16,4),4)));
    s.retire();
    m.xmm[0]=loaded;
}
void op_MOVSS_18cf383cd9fbe67e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(s.reg(8,4),p0,32),4)));
    s.retire();
    m.xmm[5]=loaded;
}
void op_MOVSS_18d329e2a7c341a3(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    s.store(p0,4,xmm_scalar(m.xmm[1],pc));
    s.retire();
}
void op_MOVSS_19a9a169a3e78058(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,6);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(add(p0,s.reg(0,4),32),mul(s.reg(8,4),p1,32),32),4)));
    s.retire();
    m.xmm[0]=loaded;
}
void op_MOVSS_19d17ca610a27cf3(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(s.reg(20,4),p0,32),4)));
    s.retire();
    m.xmm[0]=loaded;
}
void op_MOVSS_1b6ea11119d7a0ab(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    s.store(add(s.reg(4,4),p0,32),4,xmm_scalar(m.xmm[3],pc));
    s.retire();
}
void op_MOVSS_1b87b3786ddcdeb0(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(s.reg(0,4),p0,32),4)));
    s.retire();
    m.xmm[4]=loaded;
}
void op_MOVSS_1b9d7560f85c16df(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(s.reg(4,4),p0,32),4)));
    s.retire();
    m.xmm[7]=loaded;
}
void op_MOVSS_1bbb7ef0b9128f7a(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(p0,4)));
    s.retire();
    m.xmm[5]=loaded;
}
void op_MOVSS_1bfb0babd5578128(Client& m,u32 pc) {
    Step s(m,pc,4);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(s.reg(0,4),4)));
    s.retire();
    m.xmm[3]=loaded;
}
void op_MOVSS_1c4c6e306fa42947(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(s.reg(4,4),mul(s.reg(24,4),p0,32),32),4)));
    s.retire();
    m.xmm[6]=loaded;
}
void op_MOVSS_1dc2187cfe134248(Client& m,u32 pc) {
    Step s(m,pc,5);
    s.store(s.reg(16,4),4,xmm_scalar(m.xmm[0],pc));
    s.retire();
}
void op_MOVSS_1ec041eeb628290d(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    s.store(add(s.reg(0,4),p0,32),4,xmm_scalar(m.xmm[0],pc));
    s.retire();
}
void op_MOVSS_1f29210fea0bc9e4(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    s.store(add(s.reg(24,4),p0,32),4,xmm_scalar(m.xmm[5],pc));
    s.retire();
}
void op_MOVSS_1f3bbb1a5b04f8be(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(s.reg(20,4),p0,32),4)));
    s.retire();
    m.xmm[6]=loaded;
}
void op_MOVSS_1fbd43a8f4e88497(Client& m,u32 pc) {
    Step s(m,pc,5);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(s.reg(20,4),4)));
    s.retire();
    m.xmm[4]=loaded;
}
void op_MOVSS_1fc9f8e824983a8e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(s.reg(24,4),p0,32),4)));
    s.retire();
    m.xmm[7]=loaded;
}
void op_MOVSX_11489198a485e0cd(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,2);
    s.put(8,4,sext(t1,16,32));
    s.retire();
}
void op_MOVSX_167fd6d6d95e2104(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(24,4),2);
    s.put(0,4,sext(t0,16,32));
    s.retire();
}
void op_MOVSX_1710ba141569b31e(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.put(4,4,sext(s.reg(0,2),16,32));
    s.retire();
}
void op_MOVSX_1a8654b17af607c0(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(0,4),2);
    s.put(28,4,sext(t0,16,32));
    s.retire();
}
void op_MOVSX_1e684cbfce2b6cf3(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,1);
    s.put(28,4,sext(t2,8,32));
    s.retire();
}
void op_MOVUPS_1ba29c79ac9c9b67(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    packed_move::store(m,s,pc,1,u32(p0+s.reg(28,4)));
}
void op_MOVZX_1027eb7aca3d7293(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,2);
    s.put(12,4,zext(t1,16,32));
    s.retire();
}
void op_MOVZX_104581f8af2b0ccb(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,2);
    s.put(4,4,zext(t1,16,32));
    s.retire();
}
void op_MOVZX_108cbdb64021cda1(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(0,4),1);
    s.put(0,4,zext(t0,8,32));
    s.retire();
}
void op_MOVZX_108fdee8107a2ea8(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(8,2,zext(t1,8,16));
    s.retire();
}
void op_MOVZX_10e00246e669bfee(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,8);
    [[maybe_unused]] const Word t0=add(p0,s.reg(28,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,2);
    s.put(28,4,zext(t3,16,32));
    s.retire();
}
void op_MOVZX_1270290dc961c2fd(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(0,4,zext(t1,8,32));
    s.retire();
}
void op_MOVZX_12777c2ef847b6df(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,2);
    s.put(12,4,zext(t2,16,32));
    s.retire();
}
void op_MOVZX_135af89f15212725(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,2);
    s.put(8,4,zext(t1,16,32));
    s.retire();
}
void op_MOVZX_13ed4b860d180f00(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(24,4),2);
    s.put(12,4,zext(t0,16,32));
    s.retire();
}
void op_MOVZX_143bd914c0f5ab6c(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,2);
    s.put(8,4,zext(t1,16,32));
    s.retire();
}
void op_MOVZX_14d6f2b8eb6b29df(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(0,4),2);
    s.put(8,4,zext(t0,16,32));
    s.retire();
}
void op_MOVZX_152bf7bc6e8dc487(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(8,2,zext(t1,8,16));
    s.retire();
}
void op_MOVZX_153ba2cf08fb1a31(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.put(20,4,zext(s.reg(0,1),8,32));
    s.retire();
}
void op_MOVZX_15951f4b21d1b574(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.put(24,4,zext(s.reg(12,1),8,32));
    s.retire();
}
void op_MOVZX_15c121302b0e593a(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,2);
    s.put(4,4,zext(t3,16,32));
    s.retire();
}
void op_MOVZX_168e038d343a6b64(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,2);
    s.put(0,4,zext(t2,16,32));
    s.retire();
}
void op_MOVZX_16d22ecff99bb977(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.put(4,4,zext(s.reg(4,1),8,32));
    s.retire();
}
void op_MOVZX_16e6f99519824270(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,1);
    s.put(12,4,zext(t2,8,32));
    s.retire();
}
void op_MOVZX_170026b600416424(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(12,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,2);
    s.put(4,4,zext(t3,16,32));
    s.retire();
}
void op_MOVZX_181705029e62f678(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(24,4,zext(t1,8,32));
    s.retire();
}
void op_MOVZX_18cc43909f2091b7(Client& m,u32 pc) {
    Step s(m,pc,4);
    s.put(4,2,zext(s.reg(4,1),8,16));
    s.retire();
}
void op_MOVZX_19bbb2a7e1abf5dd(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.put(12,4,zext(s.reg(9,1),8,32));
    s.retire();
}
void op_MOVZX_1a1800af1e553186(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(12,4,zext(t1,8,32));
    s.retire();
}
void op_MOVZX_1aa2f450e04a1f2e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(20,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,2);
    s.put(4,4,zext(t3,16,32));
    s.retire();
}
void op_MOVZX_1b7966452512d89c(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.put(12,4,zext(s.reg(28,2),16,32));
    s.retire();
}
void op_MOVZX_1c0a4895af4840dc(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(28,4),2);
    s.put(8,4,zext(t0,16,32));
    s.retire();
}
void op_MOVZX_1d73b52b3a93f09f(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.put(0,4,zext(s.reg(0,1),8,32));
    s.retire();
}
void op_MOVZX_1dce2101cce48966(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,1);
    s.put(0,4,zext(t2,8,32));
    s.retire();
}
void op_MOVZX_1de1f2482caf0465(Client& m,u32 pc) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=s.load(s.reg(20,4),2);
    s.put(0,4,zext(t0,16,32));
    s.retire();
}
void op_MOVZX_1eff36059ef06e93(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.put(24,4,zext(s.reg(4,1),8,32));
    s.retire();
}
void op_MOVZX_1f403f2caaf07ded(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(8,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,2);
    s.put(8,4,zext(t3,16,32));
    s.retire();
}
void op_MOVZX_1f458f149cbce223(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(28,4,zext(t1,8,32));
    s.retire();
}
void op_MOVZX_1f463402295092ba(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,2);
    s.put(24,4,zext(t1,16,32));
    s.retire();
}
void op_MOV_10ae31025426e42a(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(28,4,t2);
    s.retire();
}
void op_MOV_10b5927363ad8582(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(0,2);
    s.store(t1,2,t2);
    s.retire();
}
void op_MOV_10b640767b5c5d54(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(24,4);
    s.store(s.reg(28,4),4,t0);
    s.retire();
}
void op_MOV_10d6161a5fe13524(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(12,4),1);
    s.put(8,1,t0);
    s.retire();
}
void op_MOV_10ed356b3c734145(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.load(t0,2);
    s.put(24,2,t1);
    s.retire();
}
void op_MOV_10ff59973a04b2e9(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(12,1);
    s.store(t0,1,t1);
    s.retire();
}
void op_MOV_1129ad355d734f04(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(0,4);
    s.store(t0,4,t1);
    s.retire();
}
void op_MOV_112b761de9656bac(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(4,4),2);
    s.put(8,2,t0);
    s.retire();
}
void op_MOV_1189b4edff698e33(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    s.put(28,4,p0);
    s.retire();
}
void op_MOV_1195298056d050f5(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(4,4);
    s.store(t1,4,t2);
    s.retire();
}
void op_MOV_11ab0c447b4ba67e(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(20,4),4);
    s.put(4,4,t0);
    s.retire();
}
void op_MOV_11d4669cf833b35a(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(4,2);
    s.store(t0,2,t1);
    s.retire();
}
void op_MOV_120288190f76bd5c(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.put(20,4,tls_block(s,pc,s.reg(8,4),s.reg(4,4)));
    s.retire();
}
void op_MOV_122bc52f69f0e26f(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.reg(24,2);
    s.store(s.reg(28,4),2,t0);
    s.retire();
}
void op_MOV_123277eb13eeea97(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(28,2);
    s.store(t0,2,t1);
    s.retire();
}
void op_MOV_1257964b3c7cd4b8(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(0,4);
    s.store(t0,4,t1);
    s.retire();
}
void op_MOV_129b80eb9c30c5bf(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(12,1);
    s.store(t1,1,t2);
    s.retire();
}
void op_MOV_12c9f1e80a49d04d(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.reg(4,1);
    s.store(s.reg(16,4),1,t0);
    s.retire();
}
void op_MOV_12d0aab69f7ca3f9(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(8,4,t2);
    s.retire();
}
void op_MOV_13357df77a4f7f6d(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
    s.put(28,4,t0);
    s.retire();
}
void op_MOV_1336de3d4cabd5cc(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(0,1,t1);
    s.retire();
}
void op_MOV_133e0e833c9b600e(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,10);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=p1;
    s.store(t0,4,t1);
    s.retire();
}
void op_MOV_133ed91e95a793d5(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,1);
    s.put(0,1,t2);
    s.retire();
}
void op_MOV_134ebda11908b6c5(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,1);
    s.put(0,1,t2);
    s.retire();
}
void op_MOV_135c6bf3a206c82e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(12,1);
    s.store(t0,1,t1);
    s.retire();
}
void op_MOV_135cbc8151d7c864(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(28,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(24,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.reg(4,4);
    s.store(t2,4,t3);
    s.retire();
}
void op_MOV_1391b2b147c35e6d(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(24,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(28,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(12,4,t3);
    s.retire();
}
void op_MOV_139c654d422067be(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(0,1);
    s.store(s.reg(8,4),1,t0);
    s.retire();
}
void op_MOV_13b08dafb92395c1(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(0,4),2);
    s.put(4,2,t0);
    s.retire();
}
void op_MOV_13b2a36ec11690f5(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(5,1);
    s.store(t0,1,t1);
    s.retire();
}
void op_MOV_13bc9a6dbe4ba602(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(8,4),4);
    s.put(28,4,t0);
    s.retire();
}
void op_MOV_13cdf2ec95eb60bb(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.reg(4,2);
    s.store(s.reg(28,4),2,t0);
    s.retire();
}
void op_MOV_13d12be63ab4623a(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,2);
    s.put(28,2,t2);
    s.retire();
}
void op_MOV_13f23fea9651a3d7(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(4,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(12,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(8,4,t3);
    s.retire();
}
void op_MOV_13f4fcfb384da96f(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(8,4),2);
    s.put(24,2,t0);
    s.retire();
}
void op_MOV_1419395a5b3a63fe(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(28,4);
    s.store(s.reg(24,4),4,t0);
    s.retire();
}
void op_MOV_141b0902e70addc7(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(4,1,t1);
    s.retire();
}
void op_MOV_142e4f3d36237120(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(12,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(0,4,t2);
    s.retire();
}
void op_MOV_142f76f1e69db3fb(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(12,4,t1);
    s.retire();
}
void op_MOV_14681ba938d2f6cb(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.reg(8,4);
    s.store(t2,4,t3);
    s.retire();
}
void op_MOV_1477f567a0e30c76(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(24,4),2);
    s.put(0,2,t0);
    s.retire();
}
void op_MOV_14e1cdf83f54c717(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    [[maybe_unused]] const Word t2=s.reg(4,4);
    s.store(t1,4,t2);
    s.retire();
}
void op_MOV_15737224210fe304(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(28,4);
    s.store(s.reg(4,4),4,t0);
    s.retire();
}
void op_MOV_1583eb160189bc8f(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(12,4);
    s.store(s.reg(8,4),4,t0);
    s.retire();
}
void op_MOV_1596a445355f97a3(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.reg(12,4);
    s.store(t0,4,t1);
    s.retire();
}
void op_MOV_1596ff910c7431e5(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,2);
    s.put(20,2,t2);
    s.retire();
}
void op_MOV_15990467991479d3(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(0,4);
    s.store(t1,4,t2);
    s.retire();
}
void op_MOV_15f014cb0bbf8e06(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,1);
    s.put(4,1,t2);
    s.retire();
}
void op_MOV_161f8aaaa2c9f60c(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.reg(12,1);
    s.store(t0,1,t1);
    s.retire();
}
void op_MOV_1634be71082c8b5b(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(0,4);
    s.store(t1,4,t2);
    s.retire();
}
void op_MOV_163cf1557aedc241(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(24,4,t2);
    s.retire();
}
void op_MOV_165ab576a0ceceba(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(8,4),1);
    s.put(12,1,t0);
    s.retire();
}
void op_MOV_1666d87e900f3b36(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(24,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,1);
    s.put(0,1,t3);
    s.retire();
}
void op_MOV_16873ad75572ad6b(Client& m,u32 pc) {
    Step s(m,pc,2);
    s.put(8,4,s.reg(4,4));
    s.retire();
}
void op_MOV_169478d20a5eadec(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(24,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.reg(0,2);
    s.store(t2,2,t3);
    s.retire();
}
void op_MOV_16b4b561f95b9a97(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(4,4),1);
    s.put(8,1,t0);
    s.retire();
}
void op_MOV_16c0caed3dd4f6f9(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(8,1);
    s.store(t1,1,t2);
    s.retire();
}
void op_MOV_16d3c54fc7810a11(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(0,4,t2);
    s.retire();
}
void op_MOV_16e890e2c9ec165f(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(12,1);
    s.store(s.reg(8,4),1,t0);
    s.retire();
}
void op_MOV_16f9ab20255d33b5(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(24,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.reg(4,1);
    s.store(t2,1,t3);
    s.retire();
}
void op_MOV_170684eb37f36359(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    [[maybe_unused]] const Word t2=s.reg(0,4);
    s.store(t1,4,t2);
    s.retire();
}
void op_MOV_1737adac9b77acca(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(20,4);
    s.store(t0,4,t1);
    s.retire();
}
void op_MOV_177e38e0f44798b0(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,1);
    s.put(0,1,t2);
    s.retire();
}
void op_MOV_1792d534e07a1711(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(12,1);
    s.store(t0,1,t1);
    s.retire();
}
void op_MOV_179837d5b2ae6744(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,1);
    s.put(8,1,t2);
    s.retire();
}
void op_MOV_17a713f6fb52b85b(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(24,4,t1);
    s.retire();
}
void op_MOV_17bd9685ddd02075(Client& m,u32 pc) {
    Step s(m,pc,2);
    s.put(24,4,s.reg(20,4));
    s.retire();
}
void op_MOV_17d81e834200da78(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,2);
    s.put(8,2,t1);
    s.retire();
}
void op_MOV_17dabf7025650c63(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(24,4,t1);
    s.retire();
}
void op_MOV_17e05e901c47a8fd(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.reg(16,4);
    s.store(t0,4,t1);
    s.retire();
}
void op_MOV_1821a717f4d4f4d0(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    [[maybe_unused]] const Word t2=s.reg(4,1);
    s.store(t1,1,t2);
    s.retire();
}
void op_MOV_1829d8086c8cb077(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(28,4);
    s.store(s.reg(8,4),4,t0);
    s.retire();
}
void op_MOV_1846db9b063c8631(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(20,4,t1);
    s.retire();
}
void op_MOV_1848ac6199f66c99(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(4,1,t1);
    s.retire();
}
void op_MOV_188d53809c536447(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(24,4,t2);
    s.retire();
}
void op_MOV_1895491b93dbded4(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=p2;
    s.store(t2,1,t3);
    s.retire();
}
void op_MOV_18ebe7c7330fc5cd(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(28,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(4,4,t3);
    s.retire();
}
void op_MOV_19014dadba8790d0(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(28,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(28,4,t3);
    s.retire();
}
void op_MOV_193b4d198471c618(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(28,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=p1;
    s.store(t2,1,t3);
    s.retire();
}
void op_MOV_19851de42a8db1eb(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(4,4);
    s.store(s.reg(24,4),4,t0);
    s.retire();
}
void op_MOV_199a65b2c4fc7291(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(20,4);
    s.store(t1,4,t2);
    s.retire();
}
void op_MOV_19b68f2caf41006d(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(0,4,t2);
    s.retire();
}
void op_MOV_19be348fbf2901e1(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(24,4,t1);
    s.retire();
}
void op_MOV_19c76efdbd48e438(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(4,4,t2);
    s.retire();
}
void op_MOV_19cedeff8e049378(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(0,2);
    s.store(t1,2,t2);
    s.retire();
}
void op_MOV_19ea67fffe873c10(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(20,4,t2);
    s.retire();
}
void op_MOV_19ed77755f7e0324(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(28,4),4);
    s.put(0,4,t0);
    s.retire();
}
void op_MOV_19f5453de7d3e74f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(28,4);
    s.store(t1,4,t2);
    s.retire();
}
void op_MOV_1a0d1b479356c422(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(0,4,t2);
    s.retire();
}
void op_MOV_1aa12b935c208c6c(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
    [[maybe_unused]] const Word t2=p1;
    s.store(t1,2,t2);
    s.retire();
}
void op_MOV_1aa4c3d278821926(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(28,4,t1);
    s.retire();
}
void op_MOV_1ace91277efba84f(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(28,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.reg(24,4);
    s.store(t2,4,t3);
    s.retire();
}
void op_MOV_1b11c1f2d973ec23(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    s.store(p0,4,s.reg(12,4));
    s.retire();
}
void op_MOV_1b1282a60d0f7cbd(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,10);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=p1;
    s.store(t0,2,t1);
    s.retire();
}
void op_MOV_1b28d22a90febc46(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(28,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(8,4,t3);
    s.retire();
}
void op_MOV_1b42239d14c4f145(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.reg(28,4);
    s.store(t2,4,t3);
    s.retire();
}
void op_MOV_1b43cedbe6fbda22(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(0,1);
    s.store(t0,1,t1);
    s.retire();
}
void op_MOV_1b65e03fdae09e3f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,1);
    s.put(12,1,t2);
    s.retire();
}
void op_MOV_1ba325fe9ebc2a48(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(28,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.reg(4,4);
    s.store(t2,4,t3);
    s.retire();
}
void op_MOV_1c2a599f68579002(Client& m,u32 pc) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=s.load(s.reg(20,4),2);
    s.put(4,2,t0);
    s.retire();
}
void op_MOV_1c2c75a428cb9c34(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(12,1);
    s.store(t1,1,t2);
    s.retire();
}
void op_MOV_1c54a1a61706d4a1(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(12,4);
    s.store(s.reg(24,4),4,t0);
    s.retire();
}
void op_MOV_1c66a60077e38fdd(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(4,4),2);
    s.put(24,2,t0);
    s.retire();
}
void op_MOV_1c6afa5997bea9eb(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.reg(4,2);
    s.store(s.reg(8,4),2,t0);
    s.retire();
}
void op_MOV_1ce27e42bbe49710(Client& m,u32 pc,Word p0) {
    Step s(m,pc,2);
    s.put(4,1,p0);
    s.retire();
}
void op_MOV_1d159fe81393808f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(0,1);
    s.store(t1,1,t2);
    s.retire();
}
void op_MOV_1d3ca0939d21b4b9(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,8);
    [[maybe_unused]] const Word t0=add(p0,s.reg(8,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=p2;
    s.store(t2,4,t3);
    s.retire();
}
void op_MOV_1d4436bc98870c7a(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.reg(28,2);
    s.store(t0,2,t1);
    s.retire();
}
void op_MOV_1d4b61ecc3d67c61(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(4,1);
    s.store(s.reg(24,4),1,t0);
    s.retire();
}
void op_MOV_1d898b291f2ee11b(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(4,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.reg(8,4);
    s.store(t2,4,t3);
    s.retire();
}
void op_MOV_1db76d45c26de10e(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(4,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(28,4,t3);
    s.retire();
}
void op_MOV_1db9c585436b7220(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(20,4,t2);
    s.retire();
}
void op_MOV_1e041cb11d5661f9(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=p0;
    s.store(s.reg(20,4),2,t0);
    s.retire();
}
void op_MOV_1e0d0a5b41aff5e1(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(12,1);
    s.store(t0,1,t1);
    s.retire();
}
void op_MOV_1e2b8f79179b93fe(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(12,1);
    s.store(t0,1,t1);
    s.retire();
}
void op_MOV_1e3b574621eb1174(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(8,4,t3);
    s.retire();
}
void op_MOV_1e79f79ffac5c514(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    s.put(8,1,s.load(p0,1));
    s.retire();
}
void op_MOV_1e8d57e4435c6bc2(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(12,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=p2;
    s.store(t2,1,t3);
    s.retire();
}
void op_MOV_1e8f2a5d66ec171e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(28,4);
    s.store(t0,4,t1);
    s.retire();
}
void op_MOV_1e9f67e3607afe32(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(8,4,t2);
    s.retire();
}
void op_MOV_1ed520081b9bb20d(Client& m,u32 pc) {
    Step s(m,pc,2);
    s.put(4,4,s.reg(12,4));
    s.retire();
}
void op_MOV_1efefb960c8ae8a4(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.reg(24,2);
    s.store(s.reg(4,4),2,t0);
    s.retire();
}
void op_MOV_1f200763c3e7b21c(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,8);
    [[maybe_unused]] const Word t0=add(p0,s.reg(28,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,2);
    s.put(28,2,t3);
    s.retire();
}
void op_MOV_1f3ba11c451f01d8(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(20,4,t1);
    s.retire();
}
void op_MOV_1f3cf8afb5d43f86(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,8);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,2);
    s.put(12,2,t3);
    s.retire();
}
void op_MOV_1f614cc8f33589c0(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(1,1,t1);
    s.retire();
}
void op_MOV_1f68533ff0108fad(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(20,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(0,4,t2);
    s.retire();
}
void op_MOV_1f8836a181d5cf0b(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(28,4),1);
    s.put(0,1,t0);
    s.retire();
}
void op_MOV_1fa91e0d6d118cf6(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=p1;
    s.store(t0,4,t1);
    s.retire();
}
void op_MOV_1fabfe891f024aef(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,2);
    s.put(0,2,t2);
    s.retire();
}
void op_MOV_1fbd17fbc07a6a2e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,2);
    s.put(0,2,t1);
    s.retire();
}
void op_MOV_1fddd2f86dbd6b03(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(24,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.reg(8,1);
    s.store(t2,1,t3);
    s.retire();
}
void op_MOV_1fe89a0b2b2ec5a1(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(20,4,t1);
    s.retire();
}
void op_MOV_1fe9731f649f3e2c(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(24,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(28,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.reg(0,4);
    s.store(t2,4,t3);
    s.retire();
}
void op_MULSS_102a57a7b063b746(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::mul,5,7);
}
void op_MULSS_110fd9070ebd7a48(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    sse32::mem(m,s,pc,sse32::Op::mul,0,u32(p0+s.reg(24,4)));
}
void op_MULSS_113847f56b6a5edd(Client& m,u32 pc,Word p0) {
    Step s(m,pc,9);
    sse32::mem(m,s,pc,sse32::Op::mul,0,u32(p0+s.reg(16,4)));
}
void op_MULSS_113b74d6ae65fd0d(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::mul,7,6);
}
void op_MULSS_17a4b96b1f207a8e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    sse32::mem(m,s,pc,sse32::Op::mul,0,u32(p0+s.reg(4,4)+s.reg(12,4)*4));
}
void op_MULSS_17c80180ac297025(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::mul,2,1);
}
void op_MULSS_1ee788e6a20a8602(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    sse32::mem(m,s,pc,sse32::Op::mul,1,u32(p0+s.reg(0,4)));
}
void op_MULSS_1ef90027b2d2065e(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::mul,4,2);
}
void op_MUL_1476f2a28321511e(Client& m,u32 pc) {
    Step s(m,pc,2);
    whole::wide_integer<whole::Wide::mul>(s,s.reg(8,4),pc);
    s.retire();
}
void op_NOT_11b456061cb5557a(Client& m,u32 pc) {
    Step s(m,pc,2);
    s.put(24,4,invert(s.reg(24,4),32));
    s.retire();
}
void op_OR_10ad8b424f41cdf4(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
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
void op_OR_115ea3f176236dcb(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(28,4,bit_or(s.reg(28,4),s.reg(0,4),32));
    s.set_flag(519,sless(s.reg(28,4),p0,32));
    s.set_flag(518,equal(s.reg(28,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(28,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_OR_1340b8e008391273(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(20,4,bit_or(s.reg(20,4),p1,32));
    s.set_flag(519,sless(s.reg(20,4),p0,32));
    s.set_flag(518,equal(s.reg(20,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(20,4),p2,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p3,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_OR_14703ec295c4cd9e(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(24,4,p1);
    s.set_flag(519,sless(s.reg(24,4),p0,32));
    s.set_flag(518,equal(s.reg(24,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(24,4),p2,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p3,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_OR_186b592e9eddb1fb(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    [[maybe_unused]] const Word t2=s.load(s.reg(0,4),4);
    [[maybe_unused]] const Word t3=bit_or(t2,p1,32);
    s.store(s.reg(0,4),4,t3);
    [[maybe_unused]] const Word t5=s.load(s.reg(0,4),4);
    s.set_flag(519,sless(t5,p0,32));
    s.set_flag(518,equal(t5,p0,32));
    [[maybe_unused]] const Word t8=bit_and(t5,p2,32);
    [[maybe_unused]] const Word t9=popcount(t8,32);
    [[maybe_unused]] const Word t10=bit_and(t9,p3,8);
    s.set_flag(514,equal(t10,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_OR_199a203854b1da1f(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(20,4,p1);
    s.set_flag(519,sless(s.reg(20,4),p0,32));
    s.set_flag(518,equal(s.reg(20,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(20,4),p2,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p3,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_OR_1a19ea85a91b4fe6(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(28,4,bit_or(s.reg(28,4),s.reg(8,4),32));
    s.set_flag(519,sless(s.reg(28,4),p0,32));
    s.set_flag(518,equal(s.reg(28,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(28,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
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
void op_OR_1c8300d2b9a67dda(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(8,1,bit_or(s.reg(8,1),s.reg(12,1),8));
    s.set_flag(519,sless(s.reg(8,1),p0,8));
    s.set_flag(518,equal(s.reg(8,1),p0,8));
    [[maybe_unused]] const Word t5=bit_and(s.reg(8,1),p1,8);
    [[maybe_unused]] const Word t6=popcount(t5,8);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_OR_1d38891a67db1ccc(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(12,4,bit_or(s.reg(12,4),s.reg(12,4),32));
    s.set_flag(519,sless(s.reg(12,4),p0,32));
    s.set_flag(518,equal(s.reg(12,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(12,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_OR_1de48285b7eea802(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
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
void op_OR_1ed8ab25aaf7a94d(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(0,4,bit_or(s.reg(0,4),p1,32));
    s.set_flag(519,sless(s.reg(0,4),p0,32));
    s.set_flag(518,equal(s.reg(0,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(0,4),p2,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p3,8);
    s.set_flag(514,equal(t7,p0,8));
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
void op_SAR_1463acab778b5c29(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=bit_and(s.reg(24,4),p0,32);
    s.set_flag(512,not_equal(t0,p1,32));
    s.set_flag(523,p1);
    s.put(24,4,sar(s.reg(24,4),p0,32));
    s.set_flag(519,sless(s.reg(24,4),p1,32));
    s.set_flag(518,equal(s.reg(24,4),p1,32));
    [[maybe_unused]] const Word t6=bit_and(s.reg(24,4),p2,32);
    [[maybe_unused]] const Word t7=popcount(t6,32);
    [[maybe_unused]] const Word t8=bit_and(t7,p0,8);
    s.set_flag(514,equal(t8,p1,8));
    s.invalidate(512);
    s.invalidate(516);
    s.invalidate(523);
    s.retire();
}
void op_SBB_103239d956040050(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    carry_reg<Carry::subtract,4>(s,8,s.load(u32(s.reg(24,4)+p0),4));
    s.retire();
}
void op_SETLE_187b77cbb1169600(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=not_equal(s.flag(523),s.flag(519),8);
    [[maybe_unused]] const Word t2=bool_or(s.flag(518),t1);
    [[maybe_unused]] const Word t3=t2;
    s.store(t0,1,t3);
    s.retire();
}
void op_SETNZ_1fce7c504ea2653b(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=bool_negate(s.flag(518));
    [[maybe_unused]] const Word t2=t1;
    s.store(t0,1,t2);
    s.retire();
}
void op_SETZ_13cc13c1af341d42(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.put(4,1,s.flag(518));
    s.retire();
}
void op_SHLD_1824fe46189d0f83(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    double_shift_reg<DoubleShift::left>(s,20,4,p0);
    s.retire();
}
void op_SHLD_1da3fe9b76759c4f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    double_shift_reg<DoubleShift::left>(s,20,0,p0);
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
void op_SHRD_1b39e754e899abf1(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    double_shift_reg<DoubleShift::right>(s,0,20,p0);
    s.retire();
}
void op_SHR_13d52482fdddfc71(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=bit_and(s.reg(4,1),p0,8);
    [[maybe_unused]] const Word t1=s.reg(0,2);
    s.put(0,2,shr(s.reg(0,2),t0,16));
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
    [[maybe_unused]] const Word t23=sless(s.reg(0,2),p1,16);
    [[maybe_unused]] const Word t24=bool_negate(t22);
    [[maybe_unused]] const Word t25=bit_and(t24,s.prior_flag(519),8);
    [[maybe_unused]] const Word t26=bit_and(t22,t23,8);
    s.set_flag(519,bit_or(t25,t26,8));
    [[maybe_unused]] const Word t28=equal(s.reg(0,2),p1,16);
    [[maybe_unused]] const Word t29=bool_negate(t22);
    [[maybe_unused]] const Word t30=bit_and(t29,s.prior_flag(518),8);
    [[maybe_unused]] const Word t31=bit_and(t22,t28,8);
    s.set_flag(518,bit_or(t30,t31,8));
    [[maybe_unused]] const Word t33=bit_and(s.reg(0,2),p3,16);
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
void op_SHR_175cd9ba41576632(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=bit_and(s.reg(20,4),p0,32);
    s.set_flag(512,not_equal(t0,p1,32));
    s.set_flag(523,sless(s.reg(20,4),p1,32));
    s.put(20,4,shr(s.reg(20,4),p0,32));
    s.set_flag(519,sless(s.reg(20,4),p1,32));
    s.set_flag(518,equal(s.reg(20,4),p1,32));
    [[maybe_unused]] const Word t6=bit_and(s.reg(20,4),p2,32);
    [[maybe_unused]] const Word t7=popcount(t6,32);
    [[maybe_unused]] const Word t8=bit_and(t7,p0,8);
    s.set_flag(514,equal(t8,p1,8));
    s.invalidate(512);
    s.invalidate(516);
    s.invalidate(523);
    s.retire();
}
void op_SHR_1d850fac070ae333(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=bit_and(s.reg(12,4),p0,32);
    s.set_flag(512,not_equal(t0,p1,32));
    s.set_flag(523,sless(s.reg(12,4),p1,32));
    s.put(12,4,shr(s.reg(12,4),p0,32));
    s.set_flag(519,sless(s.reg(12,4),p1,32));
    s.set_flag(518,equal(s.reg(12,4),p1,32));
    [[maybe_unused]] const Word t6=bit_and(s.reg(12,4),p2,32);
    [[maybe_unused]] const Word t7=popcount(t6,32);
    [[maybe_unused]] const Word t8=bit_and(t7,p0,8);
    s.set_flag(514,equal(t8,p1,8));
    s.invalidate(512);
    s.invalidate(516);
    s.invalidate(523);
    s.retire();
}
void op_SHR_1f9fe69d5492c398(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=bit_and(s.reg(24,4),p0,32);
    s.set_flag(512,not_equal(t0,p1,32));
    s.set_flag(523,sless(s.reg(24,4),p1,32));
    s.put(24,4,shr(s.reg(24,4),p0,32));
    s.set_flag(519,sless(s.reg(24,4),p1,32));
    s.set_flag(518,equal(s.reg(24,4),p1,32));
    [[maybe_unused]] const Word t6=bit_and(s.reg(24,4),p2,32);
    [[maybe_unused]] const Word t7=popcount(t6,32);
    [[maybe_unused]] const Word t8=bit_and(t7,p0,8);
    s.set_flag(514,equal(t8,p1,8));
    s.invalidate(512);
    s.invalidate(516);
    s.invalidate(523);
    s.retire();
}
void op_SUBSS_105868456191be4e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    sse32::mem(m,s,pc,sse32::Op::sub,2,u32(p0+s.reg(24,4)));
}
void op_SUBSS_10f815a80972af21(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::sub,3,6);
}
void op_SUBSS_1243080e98b8a3d8(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    sse32::mem(m,s,pc,sse32::Op::sub,3,u32(p0+s.reg(24,4)));
}
void op_SUBSS_1367dda748959df2(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::sub,0,1);
}
void op_SUBSS_1540d2b300f1b2e8(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    sse32::mem(m,s,pc,sse32::Op::sub,4,u32(p0+s.reg(4,4)));
}
void op_SUBSS_1606c857554ce3f4(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::sub,2,7);
}
void op_SUBSS_17a26b71f5b17b01(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    sse32::mem(m,s,pc,sse32::Op::sub,0,u32(p0+s.reg(4,4)+s.reg(0,4)*4));
}
void op_SUBSS_19d64468c1673d33(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    sse32::mem(m,s,pc,sse32::Op::sub,7,u32(p0+s.reg(28,4)));
}
void op_SUBSS_1a104908b0e32aeb(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    sse32::mem(m,s,pc,sse32::Op::sub,5,u32(p0));
}
void op_SUBSS_1e067fe18f1cc4d9(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::sub,1,5);
}
void op_SUBSS_1ebf469e2540d07d(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    sse32::mem(m,s,pc,sse32::Op::sub,3,u32(p0+s.reg(0,4)));
}
void op_SUBSS_1f73c895d045232d(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::sub,2,3);
}
void op_SUBSS_1f88e7b74e5208f7(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    sse32::mem(m,s,pc,sse32::Op::sub,2,u32(p0+s.reg(28,4)));
}
void op_SUB_10d8265c8f58ca25(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.set_flag(512,less(t1,s.reg(20,4),32));
    s.set_flag(516,((t1^s.reg(20,4)^(t1-s.reg(20,4)))>>4)&1);
    s.set_flag(523,sborrow(t1,s.reg(20,4),32));
    [[maybe_unused]] const Word t4=sub(t1,s.reg(20,4),32);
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
void op_SUB_11e83d035c1e309d(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(12,4),4);
    s.set_flag(512,less(s.reg(24,4),t0,32));
    s.set_flag(516,((s.reg(24,4)^t0^(s.reg(24,4)-t0))>>4)&1);
    s.set_flag(523,sborrow(s.reg(24,4),t0,32));
    s.put(24,4,sub(s.reg(24,4),t0,32));
    s.set_flag(519,sless(s.reg(24,4),p0,32));
    s.set_flag(518,equal(s.reg(24,4),p0,32));
    [[maybe_unused]] const Word t6=bit_and(s.reg(24,4),p1,32);
    [[maybe_unused]] const Word t7=popcount(t6,32);
    [[maybe_unused]] const Word t8=bit_and(t7,p2,8);
    s.set_flag(514,equal(t8,p0,8));
    s.retire();
}
void op_SUB_121ad37b250f11f8(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.set_flag(512,less(t1,s.reg(24,4),32));
    s.set_flag(516,((t1^s.reg(24,4)^(t1-s.reg(24,4)))>>4)&1);
    s.set_flag(523,sborrow(t1,s.reg(24,4),32));
    [[maybe_unused]] const Word t4=sub(t1,s.reg(24,4),32);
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
void op_SUB_13d9ddc338ed4d9f(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.set_flag(512,less(s.reg(4,4),t2,32));
    s.set_flag(516,((s.reg(4,4)^t2^(s.reg(4,4)-t2))>>4)&1);
    s.set_flag(523,sborrow(s.reg(4,4),t2,32));
    s.put(4,4,sub(s.reg(4,4),t2,32));
    s.set_flag(519,sless(s.reg(4,4),p1,32));
    s.set_flag(518,equal(s.reg(4,4),p1,32));
    [[maybe_unused]] const Word t8=bit_and(s.reg(4,4),p2,32);
    [[maybe_unused]] const Word t9=popcount(t8,32);
    [[maybe_unused]] const Word t10=bit_and(t9,p3,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
void op_SUB_14e1ae133276699f(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    s.set_flag(512,less(s.reg(4,1),p0,8));
    s.set_flag(516,((s.reg(4,1)^p0^(s.reg(4,1)-p0))>>4)&1);
    s.set_flag(523,sborrow(s.reg(4,1),p0,8));
    s.put(4,1,sub(s.reg(4,1),p0,8));
    s.set_flag(519,sless(s.reg(4,1),p1,8));
    s.set_flag(518,equal(s.reg(4,1),p1,8));
    [[maybe_unused]] const Word t5=bit_and(s.reg(4,1),p2,8);
    [[maybe_unused]] const Word t6=popcount(t5,8);
    [[maybe_unused]] const Word t7=bit_and(t6,p0,8);
    s.set_flag(514,equal(t7,p1,8));
    s.retire();
}
void op_SUB_14e1ec5d0b60d040(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,less(s.reg(0,4),s.reg(12,4),32));
    s.set_flag(516,((s.reg(0,4)^s.reg(12,4)^(s.reg(0,4)-s.reg(12,4)))>>4)&1);
    s.set_flag(523,sborrow(s.reg(0,4),s.reg(12,4),32));
    s.put(0,4,sub(s.reg(0,4),s.reg(12,4),32));
    s.set_flag(519,sless(s.reg(0,4),p0,32));
    s.set_flag(518,equal(s.reg(0,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.retire();
}
void op_SUB_173db1211a33c5ad(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,less(s.reg(4,1),s.reg(0,1),8));
    s.set_flag(516,((s.reg(4,1)^s.reg(0,1)^(s.reg(4,1)-s.reg(0,1)))>>4)&1);
    s.set_flag(523,sborrow(s.reg(4,1),s.reg(0,1),8));
    s.put(4,1,sub(s.reg(4,1),s.reg(0,1),8));
    s.set_flag(519,sless(s.reg(4,1),p0,8));
    s.set_flag(518,equal(s.reg(4,1),p0,8));
    [[maybe_unused]] const Word t5=bit_and(s.reg(4,1),p1,8);
    [[maybe_unused]] const Word t6=popcount(t5,8);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.retire();
}
void op_SUB_18fb9909f74f75b9(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.set_flag(512,less(t1,s.reg(0,1),8));
    s.set_flag(516,((t1^s.reg(0,1)^(t1-s.reg(0,1)))>>4)&1);
    s.set_flag(523,sborrow(t1,s.reg(0,1),8));
    [[maybe_unused]] const Word t4=sub(t1,s.reg(0,1),8);
    s.store(t0,1,t4);
    [[maybe_unused]] const Word t6=s.load(t0,1);
    s.set_flag(519,sless(t6,p1,8));
    s.set_flag(518,equal(t6,p1,8));
    [[maybe_unused]] const Word t9=bit_and(t6,p2,8);
    [[maybe_unused]] const Word t10=popcount(t9,8);
    [[maybe_unused]] const Word t11=bit_and(t10,p3,8);
    s.set_flag(514,equal(t11,p1,8));
    s.retire();
}
void op_SUB_1ceaddb7fd7b71f3(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,less(s.reg(20,4),s.reg(12,4),32));
    s.set_flag(516,((s.reg(20,4)^s.reg(12,4)^(s.reg(20,4)-s.reg(12,4)))>>4)&1);
    s.set_flag(523,sborrow(s.reg(20,4),s.reg(12,4),32));
    s.put(20,4,sub(s.reg(20,4),s.reg(12,4),32));
    s.set_flag(519,sless(s.reg(20,4),p0,32));
    s.set_flag(518,equal(s.reg(20,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.retire();
}
void op_SUB_1d3ec1a5cd48c9c7(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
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
void op_SUB_1d41193f0e5c1f11(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,less(s.reg(28,4),s.reg(20,4),32));
    s.set_flag(516,((s.reg(28,4)^s.reg(20,4)^(s.reg(28,4)-s.reg(20,4)))>>4)&1);
    s.set_flag(523,sborrow(s.reg(28,4),s.reg(20,4),32));
    s.put(28,4,sub(s.reg(28,4),s.reg(20,4),32));
    s.set_flag(519,sless(s.reg(28,4),p0,32));
    s.set_flag(518,equal(s.reg(28,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(28,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.retire();
}
void op_SUB_1d7b4c01ff02c0e2(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.set_flag(512,less(s.reg(20,4),t1,32));
    s.set_flag(516,((s.reg(20,4)^t1^(s.reg(20,4)-t1))>>4)&1);
    s.set_flag(523,sborrow(s.reg(20,4),t1,32));
    s.put(20,4,sub(s.reg(20,4),t1,32));
    s.set_flag(519,sless(s.reg(20,4),p1,32));
    s.set_flag(518,equal(s.reg(20,4),p1,32));
    [[maybe_unused]] const Word t7=bit_and(s.reg(20,4),p2,32);
    [[maybe_unused]] const Word t8=popcount(t7,32);
    [[maybe_unused]] const Word t9=bit_and(t8,p3,8);
    s.set_flag(514,equal(t9,p1,8));
    s.retire();
}
void op_SUB_1ec54d95626a7273(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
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
void op_TEST_12c9cfdecf805d5f(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    s.set_flag(512,p1);
    s.set_flag(523,p1);
    [[maybe_unused]] const Word t3=s.load(t0,1);
    [[maybe_unused]] const Word t4=bit_and(t3,p0,8);
    s.set_flag(519,sless(t4,p1,8));
    s.set_flag(518,equal(t4,p1,8));
    [[maybe_unused]] const Word t7=bit_and(t4,p2,8);
    [[maybe_unused]] const Word t8=popcount(t7,8);
    [[maybe_unused]] const Word t9=bit_and(t8,p3,8);
    s.set_flag(514,equal(t9,p1,8));
    s.invalidate(516);
    s.retire();
}
void op_TEST_15fda6f7b87b2a7f(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    s.set_flag(512,p1);
    s.set_flag(523,p1);
    [[maybe_unused]] const Word t3=s.load(t0,1);
    [[maybe_unused]] const Word t4=bit_and(t3,s.reg(12,1),8);
    s.set_flag(519,sless(t4,p1,8));
    s.set_flag(518,equal(t4,p1,8));
    [[maybe_unused]] const Word t7=bit_and(t4,p2,8);
    [[maybe_unused]] const Word t8=popcount(t7,8);
    [[maybe_unused]] const Word t9=bit_and(t8,p3,8);
    s.set_flag(514,equal(t9,p1,8));
    s.invalidate(516);
    s.retire();
}
void op_TEST_180347face958bc8(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    s.set_flag(512,p1);
    s.set_flag(523,p1);
    [[maybe_unused]] const Word t3=s.load(t0,4);
    [[maybe_unused]] const Word t4=bit_and(t3,p2,32);
    s.set_flag(519,sless(t4,p1,32));
    s.set_flag(518,equal(t4,p1,32));
    [[maybe_unused]] const Word t7=bit_and(t4,p3,32);
    [[maybe_unused]] const Word t8=popcount(t7,32);
    [[maybe_unused]] const Word t9=bit_and(t8,p4,8);
    s.set_flag(514,equal(t9,p1,8));
    s.invalidate(516);
    s.retire();
}
void op_TEST_1fcd70061ca29111(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    [[maybe_unused]] const Word t2=s.load(s.reg(8,4),1);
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
void op_XOR_111d3b71f77bc8ab(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(4,4,bit_xor(s.reg(4,4),s.reg(28,4),32));
    s.set_flag(519,sless(s.reg(4,4),p0,32));
    s.set_flag(518,equal(s.reg(4,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_XOR_124ac88a5925bcf5(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(20,4,bit_xor(s.reg(20,4),s.reg(4,4),32));
    s.set_flag(519,sless(s.reg(20,4),p0,32));
    s.set_flag(518,equal(s.reg(20,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_XOR_15beb0aa2013c1aa(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(20,4,bit_xor(s.reg(20,4),s.reg(8,4),32));
    s.set_flag(519,sless(s.reg(20,4),p0,32));
    s.set_flag(518,equal(s.reg(20,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_XOR_17fcc89d2a194d07(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    s.set_flag(512,p1);
    s.set_flag(523,p1);
    [[maybe_unused]] const Word t3=s.load(t0,4);
    [[maybe_unused]] const Word t4=bit_xor(t3,s.reg(4,4),32);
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
void op_XOR_1a4b8e615cc8ecc2(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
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
}
