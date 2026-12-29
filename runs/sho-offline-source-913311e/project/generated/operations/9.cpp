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
void op_ADC_94860caf5b99ccf4(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,5);
    carry_mem<Carry::add,4>(s,u32(s.reg(16,4)+p0),p1);
    s.retire();
}
void op_ADC_9d9ebb02bd0177be(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    carry_reg<Carry::add,4>(s,28,s.load(u32(s.reg(16,4)+p0),4));
    s.retire();
}
void op_ADC_9ec93b761d992378(Client& m,u32 pc) {
    Step s(m,pc,2);
    carry_reg<Carry::add,4>(s,8,s.reg(24,4));
    s.retire();
}
void op_ADDSS_91216015b0a3e714(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    sse32::mem(m,s,pc,sse32::Op::add,0,u32(p0+s.reg(28,4)));
}
void op_ADDSS_92fd6d67f9f3f340(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::add,5,4);
}
void op_ADDSS_95d84418850d198e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    sse32::mem(m,s,pc,sse32::Op::add,0,u32(p0+s.reg(0,4)));
}
void op_ADDSS_96f79acb1148f990(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::add,4,6);
}
void op_ADDSS_9767013bbe5c04f1(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::add,2,1);
}
void op_ADDSS_9be7ebf834599157(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    sse32::mem(m,s,pc,sse32::Op::add,4,u32(p0+s.reg(4,4)));
}
void op_ADD_909ef7799580ff5e(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.set_flag(512,carry(t1,p1,8));
    s.set_flag(516,((t1^p1^(t1+p1))>>4)&1);
    s.set_flag(523,scarry(t1,p1,8));
    [[maybe_unused]] const Word t4=add(t1,p1,8);
    s.store(t0,1,t4);
    [[maybe_unused]] const Word t6=s.load(t0,1);
    s.set_flag(519,sless(t6,p2,8));
    s.set_flag(518,equal(t6,p2,8));
    [[maybe_unused]] const Word t9=bit_and(t6,p3,8);
    [[maybe_unused]] const Word t10=popcount(t9,8);
    [[maybe_unused]] const Word t11=bit_and(t10,p1,8);
    s.set_flag(514,equal(t11,p2,8));
    s.retire();
}
void op_ADD_93ed130be51576b4(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,carry(s.reg(24,4),s.reg(28,4),32));
    s.set_flag(516,((s.reg(24,4)^s.reg(28,4)^(s.reg(24,4)+s.reg(28,4)))>>4)&1);
    s.set_flag(523,scarry(s.reg(24,4),s.reg(28,4),32));
    s.put(24,4,add(s.reg(24,4),s.reg(28,4),32));
    s.set_flag(519,sless(s.reg(24,4),p0,32));
    s.set_flag(518,equal(s.reg(24,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(24,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.retire();
}
void op_ADD_94567ea21602e401(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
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
void op_ADD_947a7cb85e17cd62(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(12,4),4);
    s.set_flag(512,carry(t0,s.reg(28,4),32));
    s.set_flag(516,((t0^s.reg(28,4)^(t0+s.reg(28,4)))>>4)&1);
    s.set_flag(523,scarry(t0,s.reg(28,4),32));
    [[maybe_unused]] const Word t3=add(t0,s.reg(28,4),32);
    s.store(s.reg(12,4),4,t3);
    [[maybe_unused]] const Word t5=s.load(s.reg(12,4),4);
    s.set_flag(519,sless(t5,p0,32));
    s.set_flag(518,equal(t5,p0,32));
    [[maybe_unused]] const Word t8=bit_and(t5,p1,32);
    [[maybe_unused]] const Word t9=popcount(t8,32);
    [[maybe_unused]] const Word t10=bit_and(t9,p2,8);
    s.set_flag(514,equal(t10,p0,8));
    s.retire();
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
void op_ADD_9545bb0999d8a182(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(12,4),4);
    s.set_flag(512,carry(s.reg(28,4),t0,32));
    s.set_flag(516,((s.reg(28,4)^t0^(s.reg(28,4)+t0))>>4)&1);
    s.set_flag(523,scarry(s.reg(28,4),t0,32));
    s.put(28,4,add(s.reg(28,4),t0,32));
    s.set_flag(519,sless(s.reg(28,4),p0,32));
    s.set_flag(518,equal(s.reg(28,4),p0,32));
    [[maybe_unused]] const Word t6=bit_and(s.reg(28,4),p1,32);
    [[maybe_unused]] const Word t7=popcount(t6,32);
    [[maybe_unused]] const Word t8=bit_and(t7,p2,8);
    s.set_flag(514,equal(t8,p0,8));
    s.retire();
}
void op_ADD_961f181625a7b201(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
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
void op_ADD_9712d41e7d2f8f9f(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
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
void op_ADD_97edb0d1a3d64dac(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,carry(s.reg(8,4),s.reg(8,4),32));
    s.set_flag(516,((s.reg(8,4)^s.reg(8,4)^(s.reg(8,4)+s.reg(8,4)))>>4)&1);
    s.set_flag(523,scarry(s.reg(8,4),s.reg(8,4),32));
    s.put(8,4,add(s.reg(8,4),s.reg(8,4),32));
    s.set_flag(519,sless(s.reg(8,4),p0,32));
    s.set_flag(518,equal(s.reg(8,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.retire();
}
void op_ADD_98a05adfbc044c38(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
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
void op_ADD_98d91438d6bbee45(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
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
void op_ADD_98f496639e01ecac(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,4);
    s.set_flag(512,carry(s.reg(4,2),p0,16));
    s.set_flag(516,((s.reg(4,2)^p0^(s.reg(4,2)+p0))>>4)&1);
    s.set_flag(523,scarry(s.reg(4,2),p0,16));
    s.put(4,2,add(s.reg(4,2),p0,16));
    s.set_flag(519,sless(s.reg(4,2),p1,16));
    s.set_flag(518,equal(s.reg(4,2),p1,16));
    [[maybe_unused]] const Word t5=bit_and(s.reg(4,2),p2,16);
    [[maybe_unused]] const Word t6=popcount(t5,16);
    [[maybe_unused]] const Word t7=bit_and(t6,p0,8);
    s.set_flag(514,equal(t7,p1,8));
    s.retire();
}
void op_ADD_99b0f29ff186e0da(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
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
void op_ADD_99db97b4b5f0dbe1(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,2);
    s.set_flag(512,carry(s.reg(8,2),t3,16));
    s.set_flag(516,((s.reg(8,2)^t3^(s.reg(8,2)+t3))>>4)&1);
    s.set_flag(523,scarry(s.reg(8,2),t3,16));
    s.put(8,2,add(s.reg(8,2),t3,16));
    s.set_flag(519,sless(s.reg(8,2),p2,16));
    s.set_flag(518,equal(s.reg(8,2),p2,16));
    [[maybe_unused]] const Word t9=bit_and(s.reg(8,2),p3,16);
    [[maybe_unused]] const Word t10=popcount(t9,16);
    [[maybe_unused]] const Word t11=bit_and(t10,p1,8);
    s.set_flag(514,equal(t11,p2,8));
    s.retire();
}
void op_ADD_9a395b22c72143ca(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,2);
    s.set_flag(512,carry(t1,s.reg(8,2),16));
    s.set_flag(516,((t1^s.reg(8,2)^(t1+s.reg(8,2)))>>4)&1);
    s.set_flag(523,scarry(t1,s.reg(8,2),16));
    [[maybe_unused]] const Word t4=add(t1,s.reg(8,2),16);
    s.store(t0,2,t4);
    [[maybe_unused]] const Word t6=s.load(t0,2);
    s.set_flag(519,sless(t6,p1,16));
    s.set_flag(518,equal(t6,p1,16));
    [[maybe_unused]] const Word t9=bit_and(t6,p2,16);
    [[maybe_unused]] const Word t10=popcount(t9,16);
    [[maybe_unused]] const Word t11=bit_and(t10,p3,8);
    s.set_flag(514,equal(t11,p1,8));
    s.retire();
}
void op_ADD_9a76f9a85c6228f8(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(4,4),2);
    s.set_flag(512,carry(t0,s.reg(0,2),16));
    s.set_flag(516,((t0^s.reg(0,2)^(t0+s.reg(0,2)))>>4)&1);
    s.set_flag(523,scarry(t0,s.reg(0,2),16));
    [[maybe_unused]] const Word t3=add(t0,s.reg(0,2),16);
    s.store(s.reg(4,4),2,t3);
    [[maybe_unused]] const Word t5=s.load(s.reg(4,4),2);
    s.set_flag(519,sless(t5,p0,16));
    s.set_flag(518,equal(t5,p0,16));
    [[maybe_unused]] const Word t8=bit_and(t5,p1,16);
    [[maybe_unused]] const Word t9=popcount(t8,16);
    [[maybe_unused]] const Word t10=bit_and(t9,p2,8);
    s.set_flag(514,equal(t10,p0,8));
    s.retire();
}
void op_ADD_9ac03be5b6cf141a(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
    s.set_flag(512,carry(t0,s.reg(0,4),32));
    s.set_flag(516,((t0^s.reg(0,4)^(t0+s.reg(0,4)))>>4)&1);
    s.set_flag(523,scarry(t0,s.reg(0,4),32));
    [[maybe_unused]] const Word t3=add(t0,s.reg(0,4),32);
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
void op_ADD_9d4332bee02a3a71(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=s.load(s.reg(24,4),2);
    s.set_flag(512,carry(t0,p0,16));
    s.set_flag(516,((t0^p0^(t0+p0))>>4)&1);
    s.set_flag(523,scarry(t0,p0,16));
    [[maybe_unused]] const Word t3=add(t0,p0,16);
    s.store(s.reg(24,4),2,t3);
    [[maybe_unused]] const Word t5=s.load(s.reg(24,4),2);
    s.set_flag(519,sless(t5,p1,16));
    s.set_flag(518,equal(t5,p1,16));
    [[maybe_unused]] const Word t8=bit_and(t5,p2,16);
    [[maybe_unused]] const Word t9=popcount(t8,16);
    [[maybe_unused]] const Word t10=bit_and(t9,p3,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
void op_ADD_9d6554dd475b7ec2(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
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
void op_ADD_9dd4994d198ddd26(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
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
void op_ADD_9df1e611f5deb5a0(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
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
void op_ADD_9e2351919dc3a574(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,carry(s.reg(20,4),s.reg(28,4),32));
    s.set_flag(516,((s.reg(20,4)^s.reg(28,4)^(s.reg(20,4)+s.reg(28,4)))>>4)&1);
    s.set_flag(523,scarry(s.reg(20,4),s.reg(28,4),32));
    s.put(20,4,add(s.reg(20,4),s.reg(28,4),32));
    s.set_flag(519,sless(s.reg(20,4),p0,32));
    s.set_flag(518,equal(s.reg(20,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.retire();
}
void op_ADD_9f3f7a7ce38cca1d(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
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
void op_ADD_9f42fe7f3ba763fa(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,7);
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
void op_ADD_9f480ff130cb50ec(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(8,4),p0,32);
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
void op_ADD_LOCK_921e19a045f0a650(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,5);
    whole::locked_add32(s,pc,u32(s.reg(4,4)+p0),p1);
    s.retire();
}
void op_AND_91efb880fa15ed1b(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    s.set_flag(512,p1);
    s.set_flag(523,p1);
    [[maybe_unused]] const Word t3=s.load(t0,2);
    s.put(0,2,bit_and(s.reg(0,2),t3,16));
    s.set_flag(519,sless(s.reg(0,2),p1,16));
    s.set_flag(518,equal(s.reg(0,2),p1,16));
    [[maybe_unused]] const Word t7=bit_and(s.reg(0,2),p2,16);
    [[maybe_unused]] const Word t8=popcount(t7,16);
    [[maybe_unused]] const Word t9=bit_and(t8,p3,8);
    s.set_flag(514,equal(t9,p1,8));
    s.invalidate(516);
    s.retire();
}
void op_AND_920b13e02402ee74(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    s.set_flag(512,p1);
    s.set_flag(523,p1);
    [[maybe_unused]] const Word t3=s.load(t0,1);
    s.put(8,1,bit_and(s.reg(8,1),t3,8));
    s.set_flag(519,sless(s.reg(8,1),p1,8));
    s.set_flag(518,equal(s.reg(8,1),p1,8));
    [[maybe_unused]] const Word t7=bit_and(s.reg(8,1),p2,8);
    [[maybe_unused]] const Word t8=popcount(t7,8);
    [[maybe_unused]] const Word t9=bit_and(t8,p3,8);
    s.set_flag(514,equal(t9,p1,8));
    s.invalidate(516);
    s.retire();
}
void op_AND_935b1f383bb49ae2(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    [[maybe_unused]] const Word t2=s.load(s.reg(16,4),4);
    s.put(4,4,bit_and(s.reg(4,4),t2,32));
    s.set_flag(519,sless(s.reg(4,4),p0,32));
    s.set_flag(518,equal(s.reg(4,4),p0,32));
    [[maybe_unused]] const Word t6=bit_and(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t7=popcount(t6,32);
    [[maybe_unused]] const Word t8=bit_and(t7,p2,8);
    s.set_flag(514,equal(t8,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_AND_93ee36191491a39b(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(24,4,bit_and(s.reg(24,4),p1,32));
    s.set_flag(519,sless(s.reg(24,4),p0,32));
    s.set_flag(518,equal(s.reg(24,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(24,4),p2,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p3,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_AND_9c6653beec15bcd0(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(12,4,bit_and(s.reg(12,4),s.reg(0,4),32));
    s.set_flag(519,sless(s.reg(12,4),p0,32));
    s.set_flag(518,equal(s.reg(12,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(12,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_AND_9d7c1d796a4b6cf8(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(20,4,bit_and(s.reg(20,4),s.reg(8,4),32));
    s.set_flag(519,sless(s.reg(20,4),p0,32));
    s.set_flag(518,equal(s.reg(20,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_AND_9d9b3e401e7e7553(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(8,1,bit_and(s.reg(8,1),p1,8));
    s.set_flag(519,sless(s.reg(8,1),p0,8));
    s.set_flag(518,equal(s.reg(8,1),p0,8));
    [[maybe_unused]] const Word t5=bit_and(s.reg(8,1),p2,8);
    [[maybe_unused]] const Word t6=popcount(t5,8);
    [[maybe_unused]] const Word t7=bit_and(t6,p1,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_CMOVL_9461298453547ad5(Client& m,u32 pc) {
    Step s(m,pc,3);
    cmov_reg<Cmov::l,12,24>(s);
    s.retire();
}
void op_CMOVL_9df1479bb1f8ad39(Client& m,u32 pc) {
    Step s(m,pc,3);
    cmov_reg<Cmov::l,0,4>(s);
    s.retire();
}
void op_CMP_9027954742b1e1e1(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(12,4),4);
    [[maybe_unused]] const Word t1=t0;
    s.set_flag(512,less(t1,s.reg(28,4),32));
    s.set_flag(516,((t1^s.reg(28,4)^(t1-s.reg(28,4)))>>4)&1);
    s.set_flag(523,sborrow(t1,s.reg(28,4),32));
    [[maybe_unused]] const Word t4=sub(t1,s.reg(28,4),32);
    s.set_flag(519,sless(t4,p0,32));
    s.set_flag(518,equal(t4,p0,32));
    [[maybe_unused]] const Word t7=bit_and(t4,p1,32);
    [[maybe_unused]] const Word t8=popcount(t7,32);
    [[maybe_unused]] const Word t9=bit_and(t8,p2,8);
    s.set_flag(514,equal(t9,p0,8));
    s.retire();
}
void op_CMP_90bb5140d4478b79(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,8);
    [[maybe_unused]] const Word t0=add(p0,s.reg(28,4),32);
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
void op_CMP_90c6b4b359f17400(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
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
void op_CMP_90dc7298fddf8651(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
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
void op_CMP_912484ea90db6dfa(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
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
void op_CMP_912a3ce27dd07eae(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(12,4),4);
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
void op_CMP_916633036c9432b9(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
    [[maybe_unused]] const Word t1=t0;
    s.set_flag(512,less(t1,s.reg(28,4),32));
    s.set_flag(516,((t1^s.reg(28,4)^(t1-s.reg(28,4)))>>4)&1);
    s.set_flag(523,sborrow(t1,s.reg(28,4),32));
    [[maybe_unused]] const Word t4=sub(t1,s.reg(28,4),32);
    s.set_flag(519,sless(t4,p0,32));
    s.set_flag(518,equal(t4,p0,32));
    [[maybe_unused]] const Word t7=bit_and(t4,p1,32);
    [[maybe_unused]] const Word t8=popcount(t7,32);
    [[maybe_unused]] const Word t9=bit_and(t8,p2,8);
    s.set_flag(514,equal(t9,p0,8));
    s.retire();
}
void op_CMP_91898fcf68fca60a(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(28,4),1);
    [[maybe_unused]] const Word t1=t0;
    s.set_flag(512,less(s.reg(8,1),t1,8));
    s.set_flag(516,((s.reg(8,1)^t1^(s.reg(8,1)-t1))>>4)&1);
    s.set_flag(523,sborrow(s.reg(8,1),t1,8));
    [[maybe_unused]] const Word t4=sub(s.reg(8,1),t1,8);
    s.set_flag(519,sless(t4,p0,8));
    s.set_flag(518,equal(t4,p0,8));
    [[maybe_unused]] const Word t7=bit_and(t4,p1,8);
    [[maybe_unused]] const Word t8=popcount(t7,8);
    [[maybe_unused]] const Word t9=bit_and(t8,p2,8);
    s.set_flag(514,equal(t9,p0,8));
    s.retire();
}
void op_CMP_9196b1733ba86b65(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(8,4),4);
    [[maybe_unused]] const Word t1=t0;
    s.set_flag(512,less(t1,s.reg(4,4),32));
    s.set_flag(516,((t1^s.reg(4,4)^(t1-s.reg(4,4)))>>4)&1);
    s.set_flag(523,sborrow(t1,s.reg(4,4),32));
    [[maybe_unused]] const Word t4=sub(t1,s.reg(4,4),32);
    s.set_flag(519,sless(t4,p0,32));
    s.set_flag(518,equal(t4,p0,32));
    [[maybe_unused]] const Word t7=bit_and(t4,p1,32);
    [[maybe_unused]] const Word t8=popcount(t7,32);
    [[maybe_unused]] const Word t9=bit_and(t8,p2,8);
    s.set_flag(514,equal(t9,p0,8));
    s.retire();
}
void op_CMP_91b01019dd3fd2b4(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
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
void op_CMP_91c139ef488fd4ad(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(28,4),32);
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
void op_CMP_920f5d5db289744f(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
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
void op_CMP_9239bfd64adc28af(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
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
void op_CMP_92643107145ad993(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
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
void op_CMP_926827b0b00ce229(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=s.load(s.reg(4,4),2);
    [[maybe_unused]] const Word t1=t0;
    s.set_flag(512,less(t1,p0,16));
    s.set_flag(516,((t1^p0^(t1-p0))>>4)&1);
    s.set_flag(523,sborrow(t1,p0,16));
    [[maybe_unused]] const Word t4=sub(t1,p0,16);
    s.set_flag(519,sless(t4,p1,16));
    s.set_flag(518,equal(t4,p1,16));
    [[maybe_unused]] const Word t7=bit_and(t4,p2,16);
    [[maybe_unused]] const Word t8=popcount(t7,16);
    [[maybe_unused]] const Word t9=bit_and(t8,p0,8);
    s.set_flag(514,equal(t9,p1,8));
    s.retire();
}
void op_CMP_92692be6a47beb23(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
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
void op_CMP_92a77f94dbb8c9ca(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    [[maybe_unused]] const Word t2=t1;
    s.set_flag(512,less(t2,s.reg(8,1),8));
    s.set_flag(516,((t2^s.reg(8,1)^(t2-s.reg(8,1)))>>4)&1);
    s.set_flag(523,sborrow(t2,s.reg(8,1),8));
    [[maybe_unused]] const Word t5=sub(t2,s.reg(8,1),8);
    s.set_flag(519,sless(t5,p1,8));
    s.set_flag(518,equal(t5,p1,8));
    [[maybe_unused]] const Word t8=bit_and(t5,p2,8);
    [[maybe_unused]] const Word t9=popcount(t8,8);
    [[maybe_unused]] const Word t10=bit_and(t9,p3,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
void op_CMP_92e08c078711cc03(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4,Word p5) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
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
void op_CMP_9311dcb84c305f3a(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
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
    [[maybe_unused]] const Word t9=bit_and(t8,p3,8);
    s.set_flag(514,equal(t9,p1,8));
    s.retire();
}
void op_CMP_93138cd994274194(Client& m,u32 pc,Word p0,Word p1,Word p2) {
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
    [[maybe_unused]] const Word t9=bit_and(t8,p0,8);
    s.set_flag(514,equal(t9,p1,8));
    s.retire();
}
void op_CMP_939b984458feb5c5(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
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
void op_CMP_93a9a755fd3fbac0(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.reg(1,1);
    s.set_flag(512,less(t0,p0,8));
    s.set_flag(516,((t0^p0^(t0-p0))>>4)&1);
    s.set_flag(523,sborrow(t0,p0,8));
    [[maybe_unused]] const Word t3=sub(t0,p0,8);
    s.set_flag(519,sless(t3,p1,8));
    s.set_flag(518,equal(t3,p1,8));
    [[maybe_unused]] const Word t6=bit_and(t3,p2,8);
    [[maybe_unused]] const Word t7=popcount(t6,8);
    [[maybe_unused]] const Word t8=bit_and(t7,p3,8);
    s.set_flag(514,equal(t8,p1,8));
    s.retire();
}
void op_CMP_93df5fee74ce51bf(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(28,4);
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
void op_CMP_93f946580142b200(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(20,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p1,32);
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
void op_CMP_93fef81225b7a3e5(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(8,4);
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
void op_CMP_94012cdb841641d7(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(12,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(20,4),p1,32);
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
    [[maybe_unused]] const Word t12=bit_and(t11,p1,8);
    s.set_flag(514,equal(t12,p2,8));
    s.retire();
}
void op_CMP_94299b279e4d0f2d(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,1);
    [[maybe_unused]] const Word t3=t2;
    s.set_flag(512,less(s.reg(0,1),t3,8));
    s.set_flag(516,((s.reg(0,1)^t3^(s.reg(0,1)-t3))>>4)&1);
    s.set_flag(523,sborrow(s.reg(0,1),t3,8));
    [[maybe_unused]] const Word t6=sub(s.reg(0,1),t3,8);
    s.set_flag(519,sless(t6,p2,8));
    s.set_flag(518,equal(t6,p2,8));
    [[maybe_unused]] const Word t9=bit_and(t6,p3,8);
    [[maybe_unused]] const Word t10=popcount(t9,8);
    [[maybe_unused]] const Word t11=bit_and(t10,p4,8);
    s.set_flag(514,equal(t11,p2,8));
    s.retire();
}
void op_CMP_94f5200366ab6ab2(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,7);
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
void op_CMP_95b0a8151f8a376b(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,4);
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
void op_CMP_95c3e699d09dd14a(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(12,4),4);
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
void op_CMP_95dbe403617677ab(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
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
void op_CMP_95e9ed827778af60(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(28,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    [[maybe_unused]] const Word t4=t3;
    s.set_flag(512,less(s.reg(8,4),t4,32));
    s.set_flag(516,((s.reg(8,4)^t4^(s.reg(8,4)-t4))>>4)&1);
    s.set_flag(523,sborrow(s.reg(8,4),t4,32));
    [[maybe_unused]] const Word t7=sub(s.reg(8,4),t4,32);
    s.set_flag(519,sless(t7,p2,32));
    s.set_flag(518,equal(t7,p2,32));
    [[maybe_unused]] const Word t10=bit_and(t7,p3,32);
    [[maybe_unused]] const Word t11=popcount(t10,32);
    [[maybe_unused]] const Word t12=bit_and(t11,p4,8);
    s.set_flag(514,equal(t12,p2,8));
    s.retire();
}
void op_CMP_96156e1a8ebeff82(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    [[maybe_unused]] const Word t3=t2;
    s.set_flag(512,less(s.reg(24,4),t3,32));
    s.set_flag(516,((s.reg(24,4)^t3^(s.reg(24,4)-t3))>>4)&1);
    s.set_flag(523,sborrow(s.reg(24,4),t3,32));
    [[maybe_unused]] const Word t6=sub(s.reg(24,4),t3,32);
    s.set_flag(519,sless(t6,p2,32));
    s.set_flag(518,equal(t6,p2,32));
    [[maybe_unused]] const Word t9=bit_and(t6,p3,32);
    [[maybe_unused]] const Word t10=popcount(t9,32);
    [[maybe_unused]] const Word t11=bit_and(t10,p4,8);
    s.set_flag(514,equal(t11,p2,8));
    s.retire();
}
void op_CMP_9657e7bc824d4610(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(8,4);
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
void op_CMP_97602b0c727c55cc(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,10);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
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
void op_CMP_9782eb7288f6d81b(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(20,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(4,4),p1,32);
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
void op_CMP_978e8cff9bf4ee78(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=s.load(p0,4);
    s.set_flag(512,less(s.reg(8,4),t0,32));
    s.set_flag(516,((s.reg(8,4)^t0^(s.reg(8,4)-t0))>>4)&1);
    s.set_flag(523,sborrow(s.reg(8,4),t0,32));
    [[maybe_unused]] const Word t3=sub(s.reg(8,4),t0,32);
    s.set_flag(519,sless(t3,p1,32));
    s.set_flag(518,equal(t3,p1,32));
    [[maybe_unused]] const Word t6=bit_and(t3,p2,32);
    [[maybe_unused]] const Word t7=popcount(t6,32);
    [[maybe_unused]] const Word t8=bit_and(t7,p3,8);
    s.set_flag(514,equal(t8,p1,8));
    s.retire();
}
void op_CMP_97f96295fbf39b40(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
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
void op_CMP_984fbac29fcdaffc(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(24,4);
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
void op_CMP_98c9577b343dc2c4(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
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
void op_CMP_98e6bd24ba021b87(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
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
void op_CMP_98ea9287499878ae(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(4,4),4);
    [[maybe_unused]] const Word t1=t0;
    s.set_flag(512,less(s.reg(20,4),t1,32));
    s.set_flag(516,((s.reg(20,4)^t1^(s.reg(20,4)-t1))>>4)&1);
    s.set_flag(523,sborrow(s.reg(20,4),t1,32));
    [[maybe_unused]] const Word t4=sub(s.reg(20,4),t1,32);
    s.set_flag(519,sless(t4,p0,32));
    s.set_flag(518,equal(t4,p0,32));
    [[maybe_unused]] const Word t7=bit_and(t4,p1,32);
    [[maybe_unused]] const Word t8=popcount(t7,32);
    [[maybe_unused]] const Word t9=bit_and(t8,p2,8);
    s.set_flag(514,equal(t9,p0,8));
    s.retire();
}
void op_CMP_995c47d12a90523b(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,2);
    [[maybe_unused]] const Word t3=t2;
    s.set_flag(512,less(t3,s.reg(8,2),16));
    s.set_flag(516,((t3^s.reg(8,2)^(t3-s.reg(8,2)))>>4)&1);
    s.set_flag(523,sborrow(t3,s.reg(8,2),16));
    [[maybe_unused]] const Word t6=sub(t3,s.reg(8,2),16);
    s.set_flag(519,sless(t6,p1,16));
    s.set_flag(518,equal(t6,p1,16));
    [[maybe_unused]] const Word t9=bit_and(t6,p2,16);
    [[maybe_unused]] const Word t10=popcount(t9,16);
    [[maybe_unused]] const Word t11=bit_and(t10,p3,8);
    s.set_flag(514,equal(t11,p1,8));
    s.retire();
}
void op_CMP_999f38579af11020(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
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
void op_CMP_99e823fa4e519892(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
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
void op_CMP_9b056106c4f1dd02(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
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
void op_CMP_9b1a4bd2f4592b5d(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=s.load(p0,4);
    s.set_flag(512,less(t0,s.reg(20,4),32));
    s.set_flag(516,((t0^s.reg(20,4)^(t0-s.reg(20,4)))>>4)&1);
    s.set_flag(523,sborrow(t0,s.reg(20,4),32));
    [[maybe_unused]] const Word t3=sub(t0,s.reg(20,4),32);
    s.set_flag(519,sless(t3,p1,32));
    s.set_flag(518,equal(t3,p1,32));
    [[maybe_unused]] const Word t6=bit_and(t3,p2,32);
    [[maybe_unused]] const Word t7=popcount(t6,32);
    [[maybe_unused]] const Word t8=bit_and(t7,p3,8);
    s.set_flag(514,equal(t8,p1,8));
    s.retire();
}
void op_CMP_9b5821c4f78cafc8(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,5);
    s.set_flag(512,less(s.reg(0,4),p0,32));
    s.set_flag(516,((s.reg(0,4)^p0^(s.reg(0,4)-p0))>>4)&1);
    s.set_flag(523,sborrow(s.reg(0,4),p0,32));
    [[maybe_unused]] const Word t2=sub(s.reg(0,4),p0,32);
    s.set_flag(519,sless(t2,p1,32));
    s.set_flag(518,equal(t2,p1,32));
    [[maybe_unused]] const Word t5=bit_and(t2,p0,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p1,8));
    s.retire();
}
void op_CMP_9b70637e4d3180ff(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(24,4);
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
void op_CMP_9b9dbd426bab3ee4(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    [[maybe_unused]] const Word t2=t1;
    s.set_flag(512,less(t2,s.reg(0,1),8));
    s.set_flag(516,((t2^s.reg(0,1)^(t2-s.reg(0,1)))>>4)&1);
    s.set_flag(523,sborrow(t2,s.reg(0,1),8));
    [[maybe_unused]] const Word t5=sub(t2,s.reg(0,1),8);
    s.set_flag(519,sless(t5,p1,8));
    s.set_flag(518,equal(t5,p1,8));
    [[maybe_unused]] const Word t8=bit_and(t5,p2,8);
    [[maybe_unused]] const Word t9=popcount(t8,8);
    [[maybe_unused]] const Word t10=bit_and(t9,p3,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
void op_CMP_9bac006d64af0080(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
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
void op_CMP_9be718154c7e7856(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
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
void op_CMP_9c489e7c8fff4c0f(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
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
void op_CMP_9c90e37c0016e6b9(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,5);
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
void op_CMP_9cbd7e930240dae9(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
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
void op_CMP_9cec1f2b58a52a21(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=s.reg(12,4);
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
void op_CMP_9d24dcd053ce9cde(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,less(s.reg(0,1),p0,8));
    s.set_flag(516,((s.reg(0,1)^p0^(s.reg(0,1)-p0))>>4)&1);
    s.set_flag(523,sborrow(s.reg(0,1),p0,8));
    [[maybe_unused]] const Word t2=sub(s.reg(0,1),p0,8);
    s.set_flag(519,sless(t2,p1,8));
    s.set_flag(518,equal(t2,p1,8));
    [[maybe_unused]] const Word t5=bit_and(t2,p2,8);
    [[maybe_unused]] const Word t6=popcount(t5,8);
    [[maybe_unused]] const Word t7=bit_and(t6,p0,8);
    s.set_flag(514,equal(t7,p1,8));
    s.retire();
}
void op_CMP_9d5a6b313eff708f(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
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
void op_CMP_9d5e471818abd8d5(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,less(s.reg(0,1),p0,8));
    s.set_flag(516,((s.reg(0,1)^p0^(s.reg(0,1)-p0))>>4)&1);
    s.set_flag(523,sborrow(s.reg(0,1),p0,8));
    [[maybe_unused]] const Word t2=sub(s.reg(0,1),p0,8);
    s.set_flag(519,sless(t2,p1,8));
    s.set_flag(518,equal(t2,p1,8));
    [[maybe_unused]] const Word t5=bit_and(t2,p0,8);
    [[maybe_unused]] const Word t6=popcount(t5,8);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p1,8));
    s.retire();
}
void op_CMP_9dcdff6c9ce01b9f(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(12,4),4);
    [[maybe_unused]] const Word t1=t0;
    s.set_flag(512,less(s.reg(0,4),t1,32));
    s.set_flag(516,((s.reg(0,4)^t1^(s.reg(0,4)-t1))>>4)&1);
    s.set_flag(523,sborrow(s.reg(0,4),t1,32));
    [[maybe_unused]] const Word t4=sub(s.reg(0,4),t1,32);
    s.set_flag(519,sless(t4,p0,32));
    s.set_flag(518,equal(t4,p0,32));
    [[maybe_unused]] const Word t7=bit_and(t4,p1,32);
    [[maybe_unused]] const Word t8=popcount(t7,32);
    [[maybe_unused]] const Word t9=bit_and(t8,p2,8);
    s.set_flag(514,equal(t9,p0,8));
    s.retire();
}
void op_CMP_9f08a74ebba2fd7c(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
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
void op_CMP_9f7ca84022a71dd2(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(4,4),4);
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
void op_CMP_9fbf6fff6406fa0c(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    [[maybe_unused]] const Word t3=t2;
    s.set_flag(512,less(s.reg(28,4),t3,32));
    s.set_flag(516,((s.reg(28,4)^t3^(s.reg(28,4)-t3))>>4)&1);
    s.set_flag(523,sborrow(s.reg(28,4),t3,32));
    [[maybe_unused]] const Word t6=sub(s.reg(28,4),t3,32);
    s.set_flag(519,sless(t6,p1,32));
    s.set_flag(518,equal(t6,p1,32));
    [[maybe_unused]] const Word t9=bit_and(t6,p2,32);
    [[maybe_unused]] const Word t10=popcount(t9,32);
    [[maybe_unused]] const Word t11=bit_and(t10,p0,8);
    s.set_flag(514,equal(t11,p1,8));
    s.retire();
}
void op_CMP_9ffed0a1fd0f46bb(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(12,1);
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
void op_COMISS_90e6db0bf917c70c(Client& m,u32 pc) {
    Step s(m,pc,3);
    cmp32::reg(m,s,pc,cmp32::Op::comiss,6,3);
}
void op_COMISS_92ad49703665d13c(Client& m,u32 pc) {
    Step s(m,pc,3);
    cmp32::reg(m,s,pc,cmp32::Op::comiss,1,6);
}
void op_COMISS_93e0137faf26cf2c(Client& m,u32 pc) {
    Step s(m,pc,3);
    cmp32::reg(m,s,pc,cmp32::Op::comiss,5,1);
}
void op_COMISS_976a806f9ced58d5(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    cmp32::mem(m,s,pc,cmp32::Op::comiss,0,u32(p0+s.reg(24,4)));
}
void op_COMISS_97c84fc922296d40(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    cmp32::mem(m,s,pc,cmp32::Op::comiss,2,u32(p0+s.reg(24,4)));
}
void op_COMISS_9821200b602c833a(Client& m,u32 pc) {
    Step s(m,pc,3);
    cmp32::reg(m,s,pc,cmp32::Op::comiss,5,2);
}
void op_COMISS_982dc1b3754cbea4(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    cmp32::mem(m,s,pc,cmp32::Op::comiss,2,u32(p0+s.reg(24,4)));
}
void op_COMISS_9a4c2d30fef1830e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    cmp32::mem(m,s,pc,cmp32::Op::comiss,2,u32(p0+s.reg(16,4)+s.reg(28,4)*4));
}
void op_COMISS_9a734ce7e2023897(Client& m,u32 pc) {
    Step s(m,pc,3);
    cmp32::reg(m,s,pc,cmp32::Op::comiss,0,7);
}
void op_COMISS_9bace3bbf764b2e9(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    cmp32::mem(m,s,pc,cmp32::Op::comiss,4,u32(p0+s.reg(0,4)));
}
void op_CVTSI2SS_9152074b42fa11d3(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::cvtsi2ss_reg(m,s,pc,2,0);
}
void op_CVTSI2SS_9288ba7c8398bfb1(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::cvtsi2ss_reg(m,s,pc,5,28);
}
void op_CVTTSS2SI_9850125f57fb2941(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    sse32::cvttss2si_mem(m,s,pc,8,u32(p0+s.reg(0,4)));
}
void op_DIVSS_902551b45afaf76c(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    sse32::mem(m,s,pc,sse32::Op::div,0,u32(p0+s.reg(16,4)));
}
void op_DIVSS_90fcb0f093ece661(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::div,0,1);
}
void op_DIVSS_93a8f60063687533(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    sse32::mem(m,s,pc,sse32::Op::div,0,u32(p0+s.reg(24,4)));
}
void op_DIVSS_95f9a044a2ae0052(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::div,6,0);
}
void op_DIVSS_96ec286a1c118d17(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::div,0,6);
}
void op_DIVSS_9bb00f304050c264(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    sse32::mem(m,s,pc,sse32::Op::div,3,u32(p0+s.reg(16,4)));
}
void op_DIVSS_9bc02b375049232d(Client& m,u32 pc,Word p0) {
    Step s(m,pc,9);
    sse32::mem(m,s,pc,sse32::Op::div,0,u32(p0+s.reg(16,4)));
}
void op_DIVSS_9c97f768fe78bec2(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    sse32::mem(m,s,pc,sse32::Op::div,2,u32(p0+s.reg(16,4)));
}
void op_DIVSS_9ea7162613299c79(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    sse32::mem(m,s,pc,sse32::Op::div,3,u32(p0+s.reg(0,4)));
}
void op_DIV_946c8af407f3dee5(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    whole::wide_integer<whole::Wide::div>(s,s.load(u32(s.reg(20,4)+p0),4),pc);
    s.retire();
}
void op_FABS_9f6b4f6fd97cacc3(Client& m,u32 pc) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).fabs(Insn{pc,2},0);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FADDP_9747254fc31bc6f6(Client& m,u32 pc) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).binary(Insn{pc,2},0,1,pcode::FpOp::add,5,0,false,true);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FADDP_9a6b5f335fc3a54e(Client& m,u32 pc) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).binary(Insn{pc,2},0,1,pcode::FpOp::add,6,0,false,true);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FADD_929b604149327c32(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,6},0,2,1,1,u32(p0),8,pcode::FpOp::add,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FADD_9a63acf720163a64(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,6},1,4,3,2,u32(p0+s.reg(28,4)),4,pcode::FpOp::add,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FADD_9ab5d2d2d815fb44(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,3},1,4,3,2,u32(p0+s.reg(24,4)),8,pcode::FpOp::add,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FCOMP_93b0466fbebce48e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    const Status status=m.x87.with_memory(m.ram).compare_mem(Insn{pc,6},1,5,3,2,u32(p0+s.reg(12,4)),4,true);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FCOMP_9ad06a0c1951f429(Client& m,u32 pc,Word p0) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).compare_mem(Insn{pc,2},0,4,2,1,u32(p0+s.reg(8,4)),4,true);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FCOM_9bb06bc0ad769c57(Client& m,u32 pc,Word p0) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).compare_mem(Insn{pc,2},0,4,2,1,u32(p0+s.reg(24,4)),4,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FCOM_9d4b7cd36e73e69d(Client& m,u32 pc) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).compare(Insn{pc,2},0,2,3,0,false,nullptr);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FCOM_9f732e7e116d6b8f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    const Status status=m.x87.with_memory(m.ram).compare_mem(Insn{pc,4},1,5,3,2,u32(p0+s.reg(16,4)),4,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FDIVP_9431060b6aad7226(Client& m,u32 pc) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).binary(Insn{pc,2},0,1,pcode::FpOp::divide,1,0,false,true);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FDIVR_9979c4878c526f8a(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,3},1,4,3,2,u32(p0+s.reg(24,4)),4,pcode::FpOp::divide,true);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FDIV_9194684069558925(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,6},0,2,1,1,u32(p0),8,pcode::FpOp::divide,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FDIV_9a59971376899c36(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,3},1,4,3,2,u32(p0+s.reg(12,4)),4,pcode::FpOp::divide,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FILD_9bbb7cfcb67bb8d0(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    const Status status=m.x87.with_memory(m.ram).fild_m32(Insn{pc,6},1,12,11,u32(p0+s.reg(4,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FLD_93605ddf09987487(Client& m,u32 pc) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).fld_st(Insn{pc,2},Site::whole_instruction,3);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FLD_9525221a347c347b(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    const Status status=m.x87.with_memory(m.ram).fld_m32(Insn{pc,3},2,13,12,u32(p0+s.reg(0,4)+s.reg(12,4)*4));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FLD_97447c994c032f95(Client& m,u32 pc,Word p0) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).fld_m64(Insn{pc,2},0,11,10,u32(p0+s.reg(8,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FMUL_90666e984362dd1e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,6},2,1,0,0,u32(p0),8,pcode::FpOp::multiply,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FMUL_9216bd338892635a(Client& m,u32 pc) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).binary(Insn{pc,2},0,1,pcode::FpOp::multiply,2,0,false,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FMUL_98a6dca4cd2a58b7(Client& m,u32 pc) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).binary(Insn{pc,2},0,1,pcode::FpOp::multiply,0,5,false,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FMUL_9d307e986731937b(Client& m,u32 pc) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).binary(Insn{pc,2},0,1,pcode::FpOp::multiply,0,4,false,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FSTP_9bde7409f91b7f41(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    const Status status=m.x87.with_memory(m.ram).fstp_m32(Insn{pc,4},1,2,3,u32(p0+s.reg(16,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FSTP_9fcdb7c26d0103ad(Client& m,u32 pc) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).fstp_st(Insn{pc,2},0,4);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FST_9a9aa31bef549940(Client& m,u32 pc,Word p0) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).fst_m32(Insn{pc,2},0,1,2,u32(p0+s.reg(12,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FSUBP_9cc32dfe7aa6f3e7(Client& m,u32 pc) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).binary(Insn{pc,2},0,1,pcode::FpOp::subtract,3,0,false,true);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FSUBR_90f0b51ce14489e4(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,7},1,4,3,2,u32(p0+s.reg(16,4)),4,pcode::FpOp::subtract,true);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FSUBR_920c515e6133ebb4(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,3},1,4,3,2,u32(p0+s.reg(28,4)),8,pcode::FpOp::subtract,true);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FSUBR_959a1ded4c7de24d(Client& m,u32 pc,Word p0) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,2},0,3,2,1,u32(p0+s.reg(24,4)),4,pcode::FpOp::subtract,true);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FSUBR_9e24e62afa768413(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,6},1,4,3,2,u32(p0+s.reg(24,4)),8,pcode::FpOp::subtract,true);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FSUB_9245e0bbca8a20a5(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,6},1,4,3,2,u32(p0+s.reg(12,4)),4,pcode::FpOp::subtract,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FSUB_9742376541d454d0(Client& m,u32 pc) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).binary(Insn{pc,2},0,1,pcode::FpOp::subtract,2,0,false,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FSUB_98bdeaa249f031d1(Client& m,u32 pc,Word p0) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,2},0,3,2,1,u32(p0+s.reg(12,4)),4,pcode::FpOp::subtract,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FSUB_9f6578a42ec08df1(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,6},1,4,3,2,u32(p0+s.reg(4,4)),8,pcode::FpOp::subtract,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FXCH_9418470a3f0c3314(Client& m,u32 pc) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).fxch(Insn{pc,2},0,4);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_IDIV_95671c274bb98a1f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    whole::wide_integer<whole::Wide::idiv>(s,s.load(u32(s.reg(12,4)+p0),4),pc);
    s.retire();
}
void op_IMUL_927ca346db10e396(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=sext(s.reg(20,4),32,64);
    [[maybe_unused]] const Word t1=sext(s.reg(12,4),32,64);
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
void op_IMUL_933a7515b2fc51b1(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=sext(s.reg(0,4),32,64);
    [[maybe_unused]] const Word t2=s.load(t0,4);
    [[maybe_unused]] const Word t3=sext(t2,32,64);
    [[maybe_unused]] const Word t4=mul(t1,t3,64);
    s.put(0,4,subpiece(t4,p1,32));
    [[maybe_unused]] const Word t6=subpiece(t4,p2,32);
    [[maybe_unused]] const Word t7=sext(s.reg(0,4),32,64);
    s.set_flag(512,not_equal(t7,t4,64));
    s.set_flag(523,s.flag(512));
    s.invalidate(514);
    s.invalidate(516);
    s.invalidate(518);
    s.invalidate(519);
    s.retire();
}
void op_IMUL_938a6f6725add712(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=sext(s.reg(8,4),32,64);
    [[maybe_unused]] const Word t2=s.load(t0,4);
    [[maybe_unused]] const Word t3=sext(t2,32,64);
    [[maybe_unused]] const Word t4=mul(t1,t3,64);
    s.put(8,4,subpiece(t4,p1,32));
    [[maybe_unused]] const Word t6=subpiece(t4,p2,32);
    [[maybe_unused]] const Word t7=sext(s.reg(8,4),32,64);
    s.set_flag(512,not_equal(t7,t4,64));
    s.set_flag(523,s.flag(512));
    s.invalidate(514);
    s.invalidate(516);
    s.invalidate(518);
    s.invalidate(519);
    s.retire();
}
void op_IMUL_952f13e1eb327aa4(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=sext(s.reg(8,2),16,32);
    [[maybe_unused]] const Word t1=sext(s.reg(20,2),16,32);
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
void op_IMUL_978844f72db4e4c8(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=sext(s.reg(8,4),32,64);
    [[maybe_unused]] const Word t2=s.load(t0,4);
    [[maybe_unused]] const Word t3=sext(t2,32,64);
    [[maybe_unused]] const Word t4=mul(t1,t3,64);
    s.put(8,4,subpiece(t4,p1,32));
    [[maybe_unused]] const Word t6=subpiece(t4,p2,32);
    [[maybe_unused]] const Word t7=sext(s.reg(8,4),32,64);
    s.set_flag(512,not_equal(t7,t4,64));
    s.set_flag(523,s.flag(512));
    s.invalidate(514);
    s.invalidate(516);
    s.invalidate(518);
    s.invalidate(519);
    s.retire();
}
void op_IMUL_986ef9de02cae66d(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=sext(s.reg(12,4),32,64);
    [[maybe_unused]] const Word t1=sext(s.reg(8,4),32,64);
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
void op_IMUL_98f19ce10433e3f6(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=sext(s.reg(8,4),32,64);
    [[maybe_unused]] const Word t2=s.load(t0,4);
    [[maybe_unused]] const Word t3=sext(t2,32,64);
    [[maybe_unused]] const Word t4=mul(t1,t3,64);
    s.put(8,4,subpiece(t4,p1,32));
    [[maybe_unused]] const Word t6=subpiece(t4,p0,32);
    [[maybe_unused]] const Word t7=sext(s.reg(8,4),32,64);
    s.set_flag(512,not_equal(t7,t4,64));
    s.set_flag(523,s.flag(512));
    s.invalidate(514);
    s.invalidate(516);
    s.invalidate(518);
    s.invalidate(519);
    s.retire();
}
void op_IMUL_99c09ffe0f53270d(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=sext(s.reg(0,4),32,64);
    [[maybe_unused]] const Word t1=sext(s.reg(0,4),32,64);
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
void op_IMUL_9a100c6e9c1a9282(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=sext(s.reg(8,4),32,64);
    [[maybe_unused]] const Word t2=s.load(t0,4);
    [[maybe_unused]] const Word t3=sext(t2,32,64);
    [[maybe_unused]] const Word t4=mul(t1,t3,64);
    s.put(8,4,subpiece(t4,p1,32));
    [[maybe_unused]] const Word t6=subpiece(t4,p2,32);
    [[maybe_unused]] const Word t7=sext(s.reg(8,4),32,64);
    s.set_flag(512,not_equal(t7,t4,64));
    s.set_flag(523,s.flag(512));
    s.invalidate(514);
    s.invalidate(516);
    s.invalidate(518);
    s.invalidate(519);
    s.retire();
}
void op_IMUL_9b87e9af43df542b(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=sext(s.reg(28,4),32,64);
    [[maybe_unused]] const Word t1=sext(s.reg(20,4),32,64);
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
void op_IMUL_9be890b74d51c9e4(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=sext(s.reg(0,2),16,32);
    [[maybe_unused]] const Word t2=s.load(t0,2);
    [[maybe_unused]] const Word t3=sext(t2,16,32);
    [[maybe_unused]] const Word t4=mul(t1,t3,32);
    s.put(0,2,subpiece(t4,p1,16));
    [[maybe_unused]] const Word t6=subpiece(t4,p2,16);
    [[maybe_unused]] const Word t7=sext(s.reg(0,2),16,32);
    s.set_flag(512,not_equal(t7,t4,32));
    s.set_flag(523,s.flag(512));
    s.invalidate(514);
    s.invalidate(516);
    s.invalidate(518);
    s.invalidate(519);
    s.retire();
}
void op_IMUL_9e37f7c79827c774(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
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
void op_IMUL_9e84d6a997b27604(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=sext(s.reg(0,4),32,64);
    [[maybe_unused]] const Word t2=s.load(t0,4);
    [[maybe_unused]] const Word t3=sext(t2,32,64);
    [[maybe_unused]] const Word t4=mul(t1,t3,64);
    s.put(0,4,subpiece(t4,p1,32));
    [[maybe_unused]] const Word t6=subpiece(t4,p2,32);
    [[maybe_unused]] const Word t7=sext(s.reg(0,4),32,64);
    s.set_flag(512,not_equal(t7,t4,64));
    s.set_flag(523,s.flag(512));
    s.invalidate(514);
    s.invalidate(516);
    s.invalidate(518);
    s.invalidate(519);
    s.retire();
}
void op_INC_98eff38763d4a73b(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,1);
    s.set_flag(516,((s.reg(4,4)^p0^(s.reg(4,4)+p0))>>4)&1);
    s.set_flag(523,scarry(s.reg(4,4),p0,32));
    s.put(4,4,add(s.reg(4,4),p0,32));
    s.set_flag(519,sless(s.reg(4,4),p1,32));
    s.set_flag(518,equal(s.reg(4,4),p1,32));
    [[maybe_unused]] const Word t4=bit_and(s.reg(4,4),p2,32);
    [[maybe_unused]] const Word t5=popcount(t4,32);
    [[maybe_unused]] const Word t6=bit_and(t5,p0,8);
    s.set_flag(514,equal(t6,p1,8));
    s.retire();
}
void op_LEA_900a4bd159b0ddca(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    s.put(20,4,t1);
    s.retire();
}
void op_LEA_902d45e36b868cf4(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    s.put(0,4,t1);
    s.retire();
}
void op_LEA_90940afaa5848e69(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(4,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(24,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(24,4,t2);
    s.retire();
}
void op_LEA_9161f55c6f63dc0c(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(4,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(28,4,t2);
    s.retire();
}
void op_LEA_91bc43244fb56432(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(12,4),t0,32);
    s.put(4,4,t1);
    s.retire();
}
void op_LEA_91df5c5b39566014(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(8,4),p0,32);
    s.put(0,4,t0);
    s.retire();
}
void op_LEA_92e307540da14ae6(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
    s.put(20,4,t1);
    s.retire();
}
void op_LEA_935a0e4b5bf664c9(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(20,4),t0,32);
    s.put(20,4,t1);
    s.retire();
}
void op_LEA_936beec34ecc9769(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.put(4,4,s.reg(16,4));
    s.retire();
}
void op_LEA_939b04cab3d1f00f(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(20,4,t2);
    s.retire();
}
void op_LEA_93a444821355a51c(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
    s.put(24,4,t1);
    s.retire();
}
void op_LEA_93e41f7b94c2e4ae(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    s.put(24,4,t1);
    s.retire();
}
void op_LEA_952298380f0740fb(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(4,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(24,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(24,4,t2);
    s.retire();
}
void op_LEA_9523559d65a40d3c(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(0,4,t2);
    s.retire();
}
void op_LEA_95733952efa40b4f(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(12,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(28,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(28,4,t2);
    s.retire();
}
void op_LEA_95744422ee7173bc(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(28,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(28,4,t2);
    s.retire();
}
void op_LEA_968db453e68ad8a8(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(8,4),p0,32);
    s.put(20,4,t0);
    s.retire();
}
void op_LEA_97586441567715c2(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(8,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(12,4,t2);
    s.retire();
}
void op_LEA_977b86acd72d11fa(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    s.put(24,4,t1);
    s.retire();
}
void op_LEA_97dba306424729de(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
    s.put(12,4,t1);
    s.retire();
}
void op_LEA_9814bf957a0875df(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(20,4),t0,32);
    s.put(4,4,t1);
    s.retire();
}
void op_LEA_98c529b717ebea6c(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    s.put(8,4,t1);
    s.retire();
}
void op_LEA_98c9070b9330b975(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(24,4,t2);
    s.retire();
}
void op_LEA_9939a280af9ed65f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    s.put(4,4,t1);
    s.retire();
}
void op_LEA_99d077bd2d2b9fd1(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(20,4),t0,32);
    s.put(4,4,t1);
    s.retire();
}
void op_LEA_9a5316d380a42fd8(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(28,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(28,4,t2);
    s.retire();
}
void op_LEA_9a6e1bf7f5afb46e(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(4,4,t2);
    s.retire();
}
void op_LEA_9a7a3ce5bc3cd4fc(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(4,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(28,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(8,4,t2);
    s.retire();
}
void op_LEA_9ae384cf88130051(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(12,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(4,4,t2);
    s.retire();
}
void op_LEA_9b0553e05530e7e2(Client& m,u32 pc) {
    Step s(m,pc,6);
    s.put(12,4,s.reg(12,4));
    s.retire();
}
void op_LEA_9bf8fc0c0da98b57(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(20,4),t0,32);
    s.put(4,4,t1);
    s.retire();
}
void op_LEA_9c0be9f2615d8be1(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    s.put(0,4,t1);
    s.retire();
}
void op_LEA_9c69ac37d7f8f2e4(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(24,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(0,4,t2);
    s.retire();
}
void op_LEA_9d5be0110ce63349(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    s.put(28,4,t1);
    s.retire();
}
void op_LEA_9d7005648dd4ddab(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(12,4),t0,32);
    s.put(24,4,t1);
    s.retire();
}
void op_LEA_9d83c15525d0c6ff(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(24,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(24,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(0,4,t2);
    s.retire();
}
void op_LEA_9e5692deacb03aee(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(12,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(12,4,t2);
    s.retire();
}
void op_LEA_9e644553a966df8f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(12,4),t0,32);
    s.put(20,4,t1);
    s.retire();
}
void op_LEA_9e94f1406c7d1ccb(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(4,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(12,4,t2);
    s.retire();
}
void op_LEA_9eceaacd10b22782(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(4,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(4,4,t2);
    s.retire();
}
void op_LEA_9f77b1090dae0a59(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(20,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(8,4,t2);
    s.retire();
}
void op_LEA_9ff85b2f7eafff9b(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    s.put(12,4,t1);
    s.retire();
}
void op_MOVAPS_90efcf93d2a80590(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.retire();
    m.xmm[3]=m.xmm[4];
}
void op_MOVAPS_93ea9e75b027497a(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.retire();
    m.xmm[3]=m.xmm[5];
}
void op_MOVAPS_99c8d37b9be1e71d(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.retire();
    m.xmm[5]=m.xmm[3];
}
void op_MOVAPS_9e814f20a4a8f96a(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    packed_move::load_aligned(m,s,pc,2,u32(p0+s.reg(24,4)));
}
void op_MOVSS_902a7c54eacdaab5(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,6);
    s.store(add(add(p0,s.reg(24,4),32),mul(s.reg(28,4),p1,32),32),4,xmm_scalar(m.xmm[2],pc));
    s.retire();
}
void op_MOVSS_924f141fa3807cf0(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,9);
    s.store(add(add(p0,s.reg(16,4),32),mul(s.reg(12,4),p1,32),32),4,xmm_scalar(m.xmm[0],pc));
    s.retire();
}
void op_MOVSS_93a88112b5e02578(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(s.reg(20,4),mul(s.reg(4,4),p0,32),32),4)));
    s.retire();
    m.xmm[1]=loaded;
}
void op_MOVSS_93ea5ed5d1b78591(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,6);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(add(p0,s.reg(16,4),32),mul(s.reg(4,4),p1,32),32),4)));
    s.retire();
    m.xmm[1]=loaded;
}
void op_MOVSS_94211cbe409ec0ca(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    s.store(add(s.reg(28,4),p0,32),4,xmm_scalar(m.xmm[5],pc));
    s.retire();
}
void op_MOVSS_95804bd6cddd6cac(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(s.reg(4,4),mul(s.reg(12,4),p0,32),32),4)));
    s.retire();
    m.xmm[0]=loaded;
}
void op_MOVSS_96036e6ac0f6f52a(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    s.store(p0,4,xmm_scalar(m.xmm[5],pc));
    s.retire();
}
void op_MOVSS_964e1c5e6bce8c20(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,6);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(add(p0,s.reg(16,4),32),mul(s.reg(12,4),p1,32),32),4)));
    s.retire();
    m.xmm[4]=loaded;
}
void op_MOVSS_96575494fcc09926(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(s.reg(8,4),p0,32),4)));
    s.retire();
    m.xmm[3]=loaded;
}
void op_MOVSS_967391cfdba613c4(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,6);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(add(p0,s.reg(16,4),32),mul(s.reg(4,4),p1,32),32),4)));
    s.retire();
    m.xmm[0]=loaded;
}
void op_MOVSS_96bd2bdb66eefb57(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    s.store(add(s.reg(4,4),p0,32),4,xmm_scalar(m.xmm[1],pc));
    s.retire();
}
void op_MOVSS_99b36a8671e41ac8(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(s.reg(4,4),p0,32),4)));
    s.retire();
    m.xmm[4]=loaded;
}
void op_MOVSS_99c65a7bced8e8c1(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,9);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(p0,mul(s.reg(8,4),p1,32),32),4)));
    s.retire();
    m.xmm[7]=loaded;
}
void op_MOVSS_9a1f3aeaa26a7b48(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,9);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(add(p0,s.reg(16,4),32),mul(s.reg(24,4),p1,32),32),4)));
    s.retire();
    m.xmm[0]=loaded;
}
void op_MOVSS_9a651ff7def60853(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(s.reg(28,4),p0,32),4)));
    s.retire();
    m.xmm[6]=loaded;
}
void op_MOVSS_9ad50c6d78c8b218(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    s.store(add(s.reg(0,4),mul(s.reg(28,4),p0,32),32),4,xmm_scalar(m.xmm[0],pc));
    s.retire();
}
void op_MOVSS_9b4c261db401ff9e(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,6);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(add(p0,s.reg(16,4),32),mul(s.reg(24,4),p1,32),32),4)));
    s.retire();
    m.xmm[3]=loaded;
}
void op_MOVSS_9bf71f7e284048f3(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,6);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(add(p0,s.reg(4,4),32),mul(s.reg(0,4),p1,32),32),4)));
    s.retire();
    m.xmm[1]=loaded;
}
void op_MOVSS_9c7af265935c7f43(Client& m,u32 pc) {
    Step s(m,pc,4);
    s.store(s.reg(28,4),4,xmm_scalar(m.xmm[5],pc));
    s.retire();
}
void op_MOVSS_9db6a88ac0943d8d(Client& m,u32 pc) {
    Step s(m,pc,4);
    s.store(s.reg(4,4),4,xmm_scalar(m.xmm[4],pc));
    s.retire();
}
void op_MOVSS_9e4c2c39c4cde469(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,6);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(add(p0,s.reg(8,4),32),mul(s.reg(0,4),p1,32),32),4)));
    s.retire();
    m.xmm[0]=loaded;
}
void op_MOVSS_9e6c085131fec7ec(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(s.reg(28,4),p0,32),4)));
    s.retire();
    m.xmm[1]=loaded;
}
void op_MOVSS_9e839f7468360326(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(s.reg(0,4),p0,32),4)));
    s.retire();
    m.xmm[6]=loaded;
}
void op_MOVSS_9eceb8d3c3ac11a4(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(s.reg(0,4),p0,32),4)));
    s.retire();
    m.xmm[6]=loaded;
}
void op_MOVSS_9fffe93e07f9e732(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,6);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(add(p0,s.reg(16,4),32),mul(s.reg(28,4),p1,32),32),4)));
    s.retire();
    m.xmm[2]=loaded;
}
void op_MOVSX_920e64dc01748b8a(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(4,2,sext(t1,8,16));
    s.retire();
}
void op_MOVSX_957a9d756d07b613(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,2);
    s.put(4,4,sext(t1,16,32));
    s.retire();
}
void op_MOVSX_95ef561bc0a7ffe4(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,2);
    s.put(4,4,sext(t2,16,32));
    s.retire();
}
void op_MOVSX_96723dc132fba3f4(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(24,4),2);
    s.put(8,4,sext(t0,16,32));
    s.retire();
}
void op_MOVSX_9bdac59b028d4f74(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(0,4),1);
    s.put(0,4,sext(t0,8,32));
    s.retire();
}
void op_MOVSX_9c61dc8ff03ebeff(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(24,4,sext(t1,8,32));
    s.retire();
}
void op_MOVSX_9e056c2a4548d2af(Client& m,u32 pc) {
    Step s(m,pc,4);
    s.put(4,2,sext(s.reg(4,1),8,16));
    s.retire();
}
void op_MOVUPS_9b05c35046e84c42(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    packed_move::load(m,s,pc,0,u32(p0+s.reg(16,4)));
}
void op_MOVZX_9077cbed55ce2fdc(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.put(24,4,zext(s.reg(28,2),16,32));
    s.retire();
}
void op_MOVZX_907ec4a9630c9d6e(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(4,4),2);
    s.put(20,4,zext(t0,16,32));
    s.retire();
}
void op_MOVZX_90a72466aa977d1b(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,1);
    s.put(24,4,zext(t2,8,32));
    s.retire();
}
void op_MOVZX_90e9c1cf364f3487(Client& m,u32 pc) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=s.load(s.reg(20,4),2);
    s.put(4,4,zext(t0,16,32));
    s.retire();
}
void op_MOVZX_9156bebfec4bbe41(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,2);
    s.put(8,4,zext(t1,16,32));
    s.retire();
}
void op_MOVZX_91777903022f948e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(4,4,zext(t1,8,32));
    s.retire();
}
void op_MOVZX_91a76e09f0277d33(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,1);
    s.put(4,4,zext(t3,8,32));
    s.retire();
}
void op_MOVZX_91eb173e7e76fd43(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(28,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(24,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,2);
    s.put(8,4,zext(t3,16,32));
    s.retire();
}
void op_MOVZX_92ad2a4e530a1bc5(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(24,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,2);
    s.put(0,4,zext(t3,16,32));
    s.retire();
}
void op_MOVZX_92d08a4d7ded0641(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,2);
    s.put(12,4,zext(t2,16,32));
    s.retire();
}
void op_MOVZX_9364005eb7dd8dac(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(0,4,zext(t1,8,32));
    s.retire();
}
void op_MOVZX_938dbc4b5de5a7c5(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(12,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,1);
    s.put(24,4,zext(t3,8,32));
    s.retire();
}
void op_MOVZX_9435f059fd0f197a(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,2);
    s.put(12,4,zext(t1,16,32));
    s.retire();
}
void op_MOVZX_943d73008938b2e1(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,2);
    s.put(8,4,zext(t2,16,32));
    s.retire();
}
void op_MOVZX_946bf36e10ad8906(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(8,4),2);
    s.put(28,4,zext(t0,16,32));
    s.retire();
}
void op_MOVZX_94bc08b86c2a8356(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(4,4),2);
    s.put(28,4,zext(t0,16,32));
    s.retire();
}
void op_MOVZX_95288284093e7cae(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(12,4),1);
    s.put(24,4,zext(t0,8,32));
    s.retire();
}
void op_MOVZX_96de6b279651fc5d(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.put(20,4,zext(s.reg(8,2),16,32));
    s.retire();
}
void op_MOVZX_96f79d4dd8f85ea0(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(4,4,zext(t1,8,32));
    s.retire();
}
void op_MOVZX_97839ff7eb56f541(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.put(4,4,zext(s.reg(12,1),8,32));
    s.retire();
}
void op_MOVZX_998cd5334630032a(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(4,4),2);
    s.put(4,4,zext(t0,16,32));
    s.retire();
}
void op_MOVZX_999d6bc76b45a2e9(Client& m,u32 pc) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=s.load(s.reg(20,4),1);
    s.put(24,4,zext(t0,8,32));
    s.retire();
}
void op_MOVZX_99c6c981fd1e51c4(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.put(8,4,zext(s.reg(28,2),16,32));
    s.retire();
}
void op_MOVZX_9b378666e5a5ecef(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(4,2,zext(t1,8,16));
    s.retire();
}
void op_MOVZX_9b96902e5c4929ba(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,1);
    s.put(8,4,zext(t2,8,32));
    s.retire();
}
void op_MOVZX_9cc618979c18ae49(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(8,4),2);
    s.put(8,4,zext(t0,16,32));
    s.retire();
}
void op_MOVZX_9d48bce711d47481(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(12,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,2);
    s.put(4,4,zext(t3,16,32));
    s.retire();
}
void op_MOVZX_9d6b1e7e61058418(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    s.put(0,4,zext(s.load(p0,1),8,32));
    s.retire();
}
void op_MOVZX_9dde4887ceda2fe9(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,1);
    s.put(8,4,zext(t2,8,32));
    s.retire();
}
void op_MOVZX_9ed093ed010a9a40(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.put(8,4,zext(s.reg(4,2),16,32));
    s.retire();
}
void op_MOV_901ddb9051910b30(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(24,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.reg(12,4);
    s.store(t2,4,t3);
    s.retire();
}
void op_MOV_9044884366bb847d(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(8,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.reg(24,4);
    s.store(t2,4,t3);
    s.retire();
}
void op_MOV_904a2fe3514f9ed6(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,1);
    s.put(0,1,t2);
    s.retire();
}
void op_MOV_904d0caab88476f7(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(28,4);
    s.store(s.reg(0,4),4,t0);
    s.retire();
}
void op_MOV_90b5bcf35237bb56(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(20,4,t2);
    s.retire();
}
void op_MOV_90b6edd13bb7de46(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(4,4,t1);
    s.retire();
}
void op_MOV_90e028f8bbed966e(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(0,4);
    s.store(s.reg(0,4),4,t0);
    s.retire();
}
void op_MOV_910dac3d7781eca9(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    s.put(0,2,s.load(p0,2));
    s.retire();
}
void op_MOV_912570f611d049f6(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(0,4,t2);
    s.retire();
}
void op_MOV_917a77156cb6cb95(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(28,4,t2);
    s.retire();
}
void op_MOV_919dc008bf0b744c(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
    [[maybe_unused]] const Word t2=p1;
    s.store(t1,1,t2);
    s.retire();
}
void op_MOV_91b0836e9cbafa2a(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(0,1);
    s.store(t1,1,t2);
    s.retire();
}
void op_MOV_91b6bb8e797c7ba0(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    s.put(20,4,p0);
    s.retire();
}
void op_MOV_91db794c93bd77ed(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(12,4,t1);
    s.retire();
}
void op_MOV_91de496c2831c529(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(12,4,t1);
    s.retire();
}
void op_MOV_91e594d61855e12d(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(8,4,t2);
    s.retire();
}
void op_MOV_91e696b684d5b0b8(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(12,4),1);
    s.put(4,1,t0);
    s.retire();
}
void op_MOV_91fc0c6ae504919b(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(4,4,t2);
    s.retire();
}
void op_MOV_9218ee3b866a0694(Client& m,u32 pc) {
    Step s(m,pc,2);
    s.put(4,1,s.reg(12,1));
    s.retire();
}
void op_MOV_9249399ea0bc2a11(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(12,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(4,4,t3);
    s.retire();
}
void op_MOV_92c101bcda0d9013(Client& m,u32 pc) {
    Step s(m,pc,2);
    s.put(28,4,s.reg(0,4));
    s.retire();
}
void op_MOV_92c35f0c835da05f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(0,1,t1);
    s.retire();
}
void op_MOV_92c9a5df1a27cb87(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(24,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.reg(0,4);
    s.store(t2,4,t3);
    s.retire();
}
void op_MOV_92ed2582f94a2001(Client& m,u32 pc) {
    Step s(m,pc,2);
    s.put(8,4,s.reg(16,4));
    s.retire();
}
void op_MOV_92f2868aae54504a(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(24,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(8,4,t3);
    s.retire();
}
void op_MOV_93104c3b4c630daf(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    s.store(p0,4,s.reg(8,4));
    s.retire();
}
void op_MOV_935b02514efa478d(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(12,4),4);
    s.put(28,4,t0);
    s.retire();
}
void op_MOV_936b07ba2d216f96(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(8,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.reg(12,1);
    s.store(t2,1,t3);
    s.retire();
}
void op_MOV_937b21ae89df5a4e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(0,4,t2);
    s.retire();
}
void op_MOV_938ec261d2d46511(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,8);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    [[maybe_unused]] const Word t2=p2;
    s.store(t1,1,t2);
    s.retire();
}
void op_MOV_939db6b1904b645f(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(28,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(4,4,t3);
    s.retire();
}
void op_MOV_93b88cb63c77bc3e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(24,4,t3);
    s.retire();
}
void op_MOV_9402fe89cd64a825(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(4,1);
    s.store(t0,1,t1);
    s.retire();
}
void op_MOV_944b799f65abb0ee(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(12,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(4,1);
    s.store(t1,1,t2);
    s.retire();
}
void op_MOV_94ba49116df10a94(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(0,4,t2);
    s.retire();
}
void op_MOV_94d84a73d34eaa4f(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(4,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(4,4,t3);
    s.retire();
}
void op_MOV_94fe08d38aafbe4a(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(24,4,t1);
    s.retire();
}
void op_MOV_9500f879906a2c92(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(4,2);
    s.store(t1,2,t2);
    s.retire();
}
void op_MOV_950a4c79bab7ea62(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(28,4);
    s.store(t0,4,t1);
    s.retire();
}
void op_MOV_95298278f66f38a9(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(4,4,t2);
    s.retire();
}
void op_MOV_952c4a97f92a1f4b(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(12,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(8,4,t2);
    s.retire();
}
void op_MOV_95393bff3caf8bf1(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.load(t0,2);
    s.put(20,2,t1);
    s.retire();
}
void op_MOV_953aaa4828035bd2(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(20,4,t2);
    s.retire();
}
void op_MOV_954fd6bcff530f8d(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(0,2);
    s.store(t1,2,t2);
    s.retire();
}
void op_MOV_95cd8bb23c452d1b(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.reg(8,2);
    s.store(s.reg(24,4),2,t0);
    s.retire();
}
void op_MOV_95e3c10eebf494fc(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(9,1);
    s.store(s.reg(0,4),1,t0);
    s.retire();
}
void op_MOV_95f824a53d104b78(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    [[maybe_unused]] const Word t2=p1;
    s.store(t1,4,t2);
    s.retire();
}
void op_MOV_961e6cec2628fafb(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(24,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.reg(12,1);
    s.store(t2,1,t3);
    s.retire();
}
void op_MOV_964eecff916fcdf8(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(8,1);
    s.store(t0,1,t1);
    s.retire();
}
void op_MOV_968f181b7989625f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(4,4);
    s.store(t0,4,t1);
    s.retire();
}
void op_MOV_96aca4da299f62dd(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(4,4,t1);
    s.retire();
}
void op_MOV_96c7e4dd16da67a2(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.reg(0,4);
    s.store(t2,4,t3);
    s.retire();
}
void op_MOV_97134b8250c46d5e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(20,4,t1);
    s.retire();
}
void op_MOV_973b0c9fcd47f93c(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(4,4);
    s.store(t1,4,t2);
    s.retire();
}
void op_MOV_9762b64c6585c6b1(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(12,4,t1);
    s.retire();
}
void op_MOV_9784bc8e5fa8fce2(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    [[maybe_unused]] const Word t2=s.reg(20,4);
    s.store(t1,4,t2);
    s.retire();
}
void op_MOV_978cea6fb2a22c0b(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.reg(8,4);
    s.store(s.reg(16,4),4,t0);
    s.retire();
}
void op_MOV_97a3ac3c9ab2ad08(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(8,1,t1);
    s.retire();
}
void op_MOV_97df14bf55943ead(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(4,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(12,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(0,4,t3);
    s.retire();
}
void op_MOV_98169d46a3910d5f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(0,1);
    s.store(t0,1,t1);
    s.retire();
}
void op_MOV_98527279e354d023(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,2);
    s.put(4,2,t2);
    s.retire();
}
void op_MOV_985e691959eb017f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(12,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,1);
    s.put(4,1,t2);
    s.retire();
}
void op_MOV_9861cf1b80a56123(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.reg(4,4);
    s.store(t2,4,t3);
    s.retire();
}
void op_MOV_9873af6f55401a02(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,2);
    s.put(20,2,t2);
    s.retire();
}
void op_MOV_989fab3a0d194a07(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=p1;
    s.store(t0,4,t1);
    s.retire();
}
void op_MOV_99207963f3e3d6bb(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(12,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(28,4,t2);
    s.retire();
}
void op_MOV_994a26bd823ee112(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(24,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,1);
    s.put(0,1,t3);
    s.retire();
}
void op_MOV_9997fbbdacc27cb2(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(20,4);
    s.store(t1,4,t2);
    s.retire();
}
void op_MOV_99d201c89c9273ab(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(0,1);
    s.store(t1,1,t2);
    s.retire();
}
void op_MOV_99d287eb564fff5e(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(20,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(12,4,t3);
    s.retire();
}
void op_MOV_99d2b73af22d532e(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(28,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,2);
    s.put(8,2,t3);
    s.retire();
}
void op_MOV_99ed20cfa64eff7c(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    [[maybe_unused]] const Word t2=s.reg(24,4);
    s.store(t1,4,t2);
    s.retire();
}
void op_MOV_99fdcf888eefbf32(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.put(4,4,tls_block(s,pc,s.reg(8,4),s.reg(4,4)));
    s.retire();
}
void op_MOV_9a225ed07f88c3cf(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(0,1);
    s.store(t1,1,t2);
    s.retire();
}
void op_MOV_9a3bbbb1fbfdbcaa(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(8,1,t1);
    s.retire();
}
void op_MOV_9a4fcbadfd6bd6c2(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(12,1);
    s.store(t1,1,t2);
    s.retire();
}
void op_MOV_9a741e514a0d5640(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(0,4,t2);
    s.retire();
}
void op_MOV_9aa0d93803a9b0dc(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(12,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=p2;
    s.store(t2,2,t3);
    s.retire();
}
void op_MOV_9ab5a97755a31ee9(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(12,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.reg(8,1);
    s.store(t2,1,t3);
    s.retire();
}
void op_MOV_9b10c90d8efc1464(Client& m,u32 pc) {
    Step s(m,pc,2);
    s.put(12,4,s.reg(4,4));
    s.retire();
}
void op_MOV_9b14c199764d332b(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,2);
    s.put(28,2,t1);
    s.retire();
}
void op_MOV_9b2fb5de05f1dd51(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,1);
    s.put(12,1,t3);
    s.retire();
}
void op_MOV_9b5954ba282053ad(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(24,4,t2);
    s.retire();
}
void op_MOV_9b62b400edca4173(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(12,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,2);
    s.put(12,2,t2);
    s.retire();
}
void op_MOV_9b7af8ddd3d48f83(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(8,4);
    s.store(t0,4,t1);
    s.retire();
}
void op_MOV_9b7d17221db89f03(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(8,4),2);
    s.put(12,2,t0);
    s.retire();
}
void op_MOV_9bb54ee9eeddfbbd(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(0,4),1);
    s.put(4,1,t0);
    s.retire();
}
void op_MOV_9be6bb5b299f8fd6(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(4,4);
    s.store(t0,4,t1);
    s.retire();
}
void op_MOV_9c01d3eb79a76416(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(28,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.reg(8,4);
    s.store(t2,4,t3);
    s.retire();
}
void op_MOV_9cc65f9f740b5b73(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(24,4);
    s.store(t0,4,t1);
    s.retire();
}
void op_MOV_9d59a91d41f8e128(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(20,4),1);
    s.put(0,1,t0);
    s.retire();
}
void op_MOV_9d711caa31684f0e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(8,4,t2);
    s.retire();
}
void op_MOV_9d8e5f39fccfe931(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,2);
    s.put(0,2,t1);
    s.retire();
}
void op_MOV_9d9395d5fced838f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(12,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(4,4,t2);
    s.retire();
}
void op_MOV_9da322fed941dcd9(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(12,4);
    s.store(t1,4,t2);
    s.retire();
}
void op_MOV_9da7b5d8c1adb11f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(28,4);
    s.store(t1,4,t2);
    s.retire();
}
void op_MOV_9da99c972542574d(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(24,4,t1);
    s.retire();
}
void op_MOV_9db49498c46dc1b8(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.reg(12,2);
    s.store(t0,2,t1);
    s.retire();
}
void op_MOV_9db87699c8c2d356(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(4,4,t2);
    s.retire();
}
void op_MOV_9ddbc09e40075d93(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(28,4,t1);
    s.retire();
}
void op_MOV_9df9536b65a2b86f(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(24,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(12,4,t3);
    s.retire();
}
void op_MOV_9efa89defa0c8e79(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(12,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,2);
    s.put(20,2,t3);
    s.retire();
}
void op_MOV_9f90aacf51ca61fe(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=p1;
    s.store(t0,1,t1);
    s.retire();
}
void op_MOV_9fae5d78a615b5cf(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(4,4,t1);
    s.retire();
}
void op_MOV_9fb6abac9b3840fd(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(20,4,t3);
    s.retire();
}
void op_MULSS_927e97ba4b466c42(Client& m,u32 pc,Word p0) {
    Step s(m,pc,9);
    sse32::mem(m,s,pc,sse32::Op::mul,5,u32(p0+s.reg(16,4)));
}
void op_MULSS_94f12fc644d5688d(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    sse32::mem(m,s,pc,sse32::Op::mul,0,u32(p0+s.reg(4,4)+s.reg(0,4)*4));
}
void op_MULSS_95292857875fe4a2(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    sse32::mem(m,s,pc,sse32::Op::mul,0,u32(p0+s.reg(0,4)));
}
void op_MULSS_956c345a77c88a31(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::mul,4,4);
}
void op_MULSS_97a7cd47322d823e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    sse32::mem(m,s,pc,sse32::Op::mul,2,u32(p0));
}
void op_MULSS_9a6ef718d705d3f0(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::mul,2,7);
}
void op_MULSS_9a9e2e3d4c0a70b2(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::mul,1,4);
}
void op_MULSS_9d3ba1eef3aca590(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::mul,7,1);
}
void op_MULSS_9d4d9ebda1c69696(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    sse32::mem(m,s,pc,sse32::Op::mul,1,u32(p0+s.reg(20,4)));
}
void op_MUL_954f74d90ef5f4fc(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    whole::wide_integer<whole::Wide::mul>(s,s.load(u32(s.reg(16,4)+p0),4),pc);
    s.retire();
}
void op_NEG_9050265e73476902(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,not_equal(s.reg(8,1),p0,8));
    s.set_flag(516,((p0^s.reg(8,1)^(p0-s.reg(8,1)))>>4)&1);
    s.set_flag(523,sborrow(p0,s.reg(8,1),8));
    s.put(8,1,negate(s.reg(8,1),8));
    s.set_flag(519,sless(s.reg(8,1),p0,8));
    s.set_flag(518,equal(s.reg(8,1),p0,8));
    [[maybe_unused]] const Word t5=bit_and(s.reg(8,1),p1,8);
    [[maybe_unused]] const Word t6=popcount(t5,8);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.retire();
}
void op_OR_93e8e05818a05f2f(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(4,4,bit_or(s.reg(4,4),s.reg(0,4),32));
    s.set_flag(519,sless(s.reg(4,4),p0,32));
    s.set_flag(518,equal(s.reg(4,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_OR_950b017eafdf3d22(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(0,4,bit_or(s.reg(0,4),p1,32));
    s.set_flag(519,sless(s.reg(0,4),p0,32));
    s.set_flag(518,equal(s.reg(0,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(0,4),p2,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p1,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_OR_95720b66f1102b76(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,10);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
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
void op_OR_95dddb9c58699087(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(28,4,bit_or(s.reg(28,4),s.reg(20,4),32));
    s.set_flag(519,sless(s.reg(28,4),p0,32));
    s.set_flag(518,equal(s.reg(28,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(28,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_OR_965c7d783e3f9773(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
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
void op_OR_977253d946d896ed(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    s.set_flag(512,p1);
    s.set_flag(523,p1);
    [[maybe_unused]] const Word t3=s.load(t0,4);
    [[maybe_unused]] const Word t4=bit_or(t3,s.reg(12,4),32);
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
void op_OR_97b6b1978847fee1(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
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
void op_OR_9961868f848725ac(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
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
void op_OR_99cbe082a0bae3c5(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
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
    [[maybe_unused]] const Word t11=bit_and(t10,p2,8);
    s.set_flag(514,equal(t11,p1,8));
    s.invalidate(516);
    s.retire();
}
void op_OR_9a49ff66f44b0a0c(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(12,4,bit_or(s.reg(12,4),s.reg(8,4),32));
    s.set_flag(519,sless(s.reg(12,4),p0,32));
    s.set_flag(518,equal(s.reg(12,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(12,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_OR_9fc68bc0329d7249(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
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
void op_OR_9ffbecfc08414271(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(0,1,bit_or(s.reg(0,1),p1,8));
    s.set_flag(519,sless(s.reg(0,1),p0,8));
    s.set_flag(518,equal(s.reg(0,1),p0,8));
    [[maybe_unused]] const Word t5=bit_and(s.reg(0,1),p2,8);
    [[maybe_unused]] const Word t6=popcount(t5,8);
    [[maybe_unused]] const Word t7=bit_and(t6,p3,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_POP_904bf570551a38d5(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,1);
    [[maybe_unused]] const Word t0=p0;
    [[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
    s.put(16,4,add(s.reg(16,4),p1,32));
    s.put(8,4,t1);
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
void op_PUSHFD_93e7668ed20e7410(Client& m,u32 pc,Word p0) {
    pushfd(m,pc,p0);
}
void op_PUSH_90fe3d9afa1051a6(Client& m,u32 pc,Word p0) {
    Step s(m,pc,1);
    [[maybe_unused]] const Word t0=s.reg(8,4);
    s.put(16,4,sub(s.reg(16,4),p0,32));
    s.store(s.reg(16,4),4,t0);
    s.retire();
}
void op_ROL_9ce93b0233bd53e9(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    rotate_reg<Rotate::left,4>(s,8,p0);
    s.retire();
}
void op_SAR_92ff5f4389821244(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=bit_and(p0,p1,32);
    [[maybe_unused]] const Word t1=s.reg(8,1);
    s.put(8,1,sar(s.reg(8,1),t0,8));
    [[maybe_unused]] const Word t3=equal(t0,p2,32);
    [[maybe_unused]] const Word t4=sub(t0,p3,32);
    [[maybe_unused]] const Word t5=sar(t1,t4,8);
    [[maybe_unused]] const Word t6=bit_and(t5,p3,8);
    [[maybe_unused]] const Word t7=not_equal(t6,p2,8);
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
    [[maybe_unused]] const Word t22=sless(s.reg(8,1),p2,8);
    [[maybe_unused]] const Word t23=bool_negate(t21);
    [[maybe_unused]] const Word t24=bit_and(t23,s.prior_flag(519),8);
    [[maybe_unused]] const Word t25=bit_and(t21,t22,8);
    s.set_flag(519,bit_or(t24,t25,8));
    [[maybe_unused]] const Word t27=equal(s.reg(8,1),p2,8);
    [[maybe_unused]] const Word t28=bool_negate(t21);
    [[maybe_unused]] const Word t29=bit_and(t28,s.prior_flag(518),8);
    [[maybe_unused]] const Word t30=bit_and(t21,t27,8);
    s.set_flag(518,bit_or(t29,t30,8));
    [[maybe_unused]] const Word t32=bit_and(s.reg(8,1),p4,8);
    [[maybe_unused]] const Word t33=popcount(t32,8);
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
void op_SAR_93fd11d722b55bb6(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4,Word p5) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=bit_and(p1,p2,32);
    [[maybe_unused]] const Word t2=s.load(t0,2);
    [[maybe_unused]] const Word t3=t2;
    [[maybe_unused]] const Word t4=s.load(t0,2);
    [[maybe_unused]] const Word t5=sar(t4,t1,16);
    s.store(t0,2,t5);
    [[maybe_unused]] const Word t7=equal(t1,p3,32);
    [[maybe_unused]] const Word t8=sub(t1,p4,32);
    [[maybe_unused]] const Word t9=sar(t3,t8,16);
    [[maybe_unused]] const Word t10=bit_and(t9,p4,16);
    [[maybe_unused]] const Word t11=not_equal(t10,p3,16);
    [[maybe_unused]] const Word t12=t7;
    [[maybe_unused]] const Word t13=mul(t12,s.prior_flag(512),8);
    [[maybe_unused]] const Word t14=bool_negate(t7);
    [[maybe_unused]] const Word t15=t14;
    [[maybe_unused]] const Word t16=mul(t15,t11,8);
    s.set_flag(512,bit_or(t13,t16,8));
    [[maybe_unused]] const Word t18=equal(t1,p4,32);
    [[maybe_unused]] const Word t19=t18;
    [[maybe_unused]] const Word t20=mul(t19,p3,8);
    [[maybe_unused]] const Word t21=bool_negate(t18);
    [[maybe_unused]] const Word t22=t21;
    [[maybe_unused]] const Word t23=mul(t22,s.prior_flag(523),8);
    s.set_flag(523,bit_or(t20,t23,8));
    [[maybe_unused]] const Word t25=not_equal(t1,p3,32);
    [[maybe_unused]] const Word t26=s.load(t0,2);
    [[maybe_unused]] const Word t27=sless(t26,p3,16);
    [[maybe_unused]] const Word t28=bool_negate(t25);
    [[maybe_unused]] const Word t29=bit_and(t28,s.prior_flag(519),8);
    [[maybe_unused]] const Word t30=bit_and(t25,t27,8);
    s.set_flag(519,bit_or(t29,t30,8));
    [[maybe_unused]] const Word t32=s.load(t0,2);
    [[maybe_unused]] const Word t33=equal(t32,p3,16);
    [[maybe_unused]] const Word t34=bool_negate(t25);
    [[maybe_unused]] const Word t35=bit_and(t34,s.prior_flag(518),8);
    [[maybe_unused]] const Word t36=bit_and(t25,t33,8);
    s.set_flag(518,bit_or(t35,t36,8));
    [[maybe_unused]] const Word t38=s.load(t0,2);
    [[maybe_unused]] const Word t39=bit_and(t38,p5,16);
    [[maybe_unused]] const Word t40=popcount(t39,16);
    [[maybe_unused]] const Word t41=bit_and(t40,p4,8);
    [[maybe_unused]] const Word t42=equal(t41,p3,8);
    [[maybe_unused]] const Word t43=bool_negate(t25);
    [[maybe_unused]] const Word t44=bit_and(t43,s.prior_flag(514),8);
    [[maybe_unused]] const Word t45=bit_and(t25,t42,8);
    s.set_flag(514,bit_or(t44,t45,8));
    s.invalidate(512);
    s.invalidate(516);
    s.invalidate(523);
    s.keep_unknown(514,t1);
    s.keep_unknown(518,t1);
    s.keep_unknown(519,t1);
    s.retire();
}
void op_SBB_986ae9f8759ba3f9(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    carry_reg<Carry::subtract,4>(s,8,s.load(u32(s.reg(16,4)+p0),4));
    s.retire();
}
void op_SETC_99360a1af93f33e1(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.flag(512);
    s.store(t0,1,t1);
    s.retire();
}
void op_SETC_9c2a876050656e6e(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.put(12,1,s.flag(512));
    s.retire();
}
void op_SETGE_9ebc5bf5bac10147(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
    s.put(8,1,t0);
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
void op_SHLD_900e3067b5f336ac(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    double_shift_reg<DoubleShift::left>(s,20,24,p0);
    s.retire();
}
void op_SHL_90073c3775a6b51d(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.set_flag(512,sless(t1,p1,32));
    [[maybe_unused]] const Word t3=s.load(t0,4);
    [[maybe_unused]] const Word t4=shl(t3,p2,32);
    s.store(t0,4,t4);
    [[maybe_unused]] const Word t6=s.load(t0,4);
    [[maybe_unused]] const Word t7=sless(t6,p1,32);
    s.set_flag(523,bit_xor(s.flag(512),t7,8));
    [[maybe_unused]] const Word t9=s.load(t0,4);
    s.set_flag(519,sless(t9,p1,32));
    [[maybe_unused]] const Word t11=s.load(t0,4);
    s.set_flag(518,equal(t11,p1,32));
    [[maybe_unused]] const Word t13=s.load(t0,4);
    [[maybe_unused]] const Word t14=bit_and(t13,p3,32);
    [[maybe_unused]] const Word t15=popcount(t14,32);
    [[maybe_unused]] const Word t16=bit_and(t15,p2,8);
    s.set_flag(514,equal(t16,p1,8));
    s.invalidate(512);
    s.invalidate(516);
    s.invalidate(523);
    s.retire();
}
void op_SHL_981faee5a7737edd(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(28,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=bit_and(p2,p3,32);
    [[maybe_unused]] const Word t4=s.load(t2,1);
    [[maybe_unused]] const Word t5=t4;
    [[maybe_unused]] const Word t6=s.load(t2,1);
    [[maybe_unused]] const Word t7=shl(t6,t3,8);
    s.store(t2,1,t7);
    [[maybe_unused]] const Word t9=equal(t3,p2,32);
    [[maybe_unused]] const Word t10=sub(t3,p1,32);
    [[maybe_unused]] const Word t11=shl(t5,t10,8);
    [[maybe_unused]] const Word t12=sless(t11,p2,8);
    [[maybe_unused]] const Word t13=t9;
    [[maybe_unused]] const Word t14=mul(t13,s.prior_flag(512),8);
    [[maybe_unused]] const Word t15=bool_negate(t9);
    [[maybe_unused]] const Word t16=t15;
    [[maybe_unused]] const Word t17=mul(t16,t12,8);
    s.set_flag(512,bit_or(t14,t17,8));
    [[maybe_unused]] const Word t19=equal(t3,p1,32);
    [[maybe_unused]] const Word t20=s.load(t2,1);
    [[maybe_unused]] const Word t21=sless(t20,p2,8);
    [[maybe_unused]] const Word t22=bit_xor(s.flag(512),t21,8);
    [[maybe_unused]] const Word t23=t19;
    [[maybe_unused]] const Word t24=mul(t23,t22,8);
    [[maybe_unused]] const Word t25=bool_negate(t19);
    [[maybe_unused]] const Word t26=t25;
    [[maybe_unused]] const Word t27=mul(t26,s.prior_flag(523),8);
    s.set_flag(523,bit_or(t24,t27,8));
    [[maybe_unused]] const Word t29=not_equal(t3,p2,32);
    [[maybe_unused]] const Word t30=s.load(t2,1);
    [[maybe_unused]] const Word t31=sless(t30,p2,8);
    [[maybe_unused]] const Word t32=bool_negate(t29);
    [[maybe_unused]] const Word t33=bit_and(t32,s.prior_flag(519),8);
    [[maybe_unused]] const Word t34=bit_and(t29,t31,8);
    s.set_flag(519,bit_or(t33,t34,8));
    [[maybe_unused]] const Word t36=s.load(t2,1);
    [[maybe_unused]] const Word t37=equal(t36,p2,8);
    [[maybe_unused]] const Word t38=bool_negate(t29);
    [[maybe_unused]] const Word t39=bit_and(t38,s.prior_flag(518),8);
    [[maybe_unused]] const Word t40=bit_and(t29,t37,8);
    s.set_flag(518,bit_or(t39,t40,8));
    [[maybe_unused]] const Word t42=s.load(t2,1);
    [[maybe_unused]] const Word t43=bit_and(t42,p4,8);
    [[maybe_unused]] const Word t44=popcount(t43,8);
    [[maybe_unused]] const Word t45=bit_and(t44,p1,8);
    [[maybe_unused]] const Word t46=equal(t45,p2,8);
    [[maybe_unused]] const Word t47=bool_negate(t29);
    [[maybe_unused]] const Word t48=bit_and(t47,s.prior_flag(514),8);
    [[maybe_unused]] const Word t49=bit_and(t29,t46,8);
    s.set_flag(514,bit_or(t48,t49,8));
    s.invalidate(512);
    s.invalidate(516);
    s.invalidate(523);
    s.keep_unknown(514,t3);
    s.keep_unknown(518,t3);
    s.keep_unknown(519,t3);
    s.retire();
}
void op_SHRD_99e1883c7abffd90(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    double_shift_reg<DoubleShift::right>(s,0,4,p0);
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
void op_SHUFPS_994cdd9e95c50f56(Client& m,u32 pc) {
    Step s(m,pc,4);
    packed_move::shuffle(m,s,pc,1,0,85);
}
void op_SUBSS_9359c3cadeff979f(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::sub,0,6);
}
void op_SUBSS_944362a394c0eed7(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    sse32::mem(m,s,pc,sse32::Op::sub,2,u32(p0+s.reg(20,4)));
}
void op_SUBSS_94de0e54d811c4ce(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    sse32::mem(m,s,pc,sse32::Op::sub,0,u32(p0));
}
void op_SUBSS_969d465f34789668(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::sub,1,2);
}
void op_SUBSS_9726e7d152d32bd4(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    sse32::mem(m,s,pc,sse32::Op::sub,1,u32(p0+s.reg(16,4)));
}
void op_SUBSS_98b432f2a198171b(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    sse32::mem(m,s,pc,sse32::Op::sub,5,u32(p0+s.reg(24,4)));
}
void op_SUBSS_9a4a847240005753(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    sse32::mem(m,s,pc,sse32::Op::sub,1,u32(p0+s.reg(4,4)));
}
void op_SUBSS_9c35cb736c659aac(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    sse32::mem(m,s,pc,sse32::Op::sub,4,u32(p0+s.reg(0,4)));
}
void op_SUBSS_9c4c1fe1742084cd(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    sse32::mem(m,s,pc,sse32::Op::sub,7,u32(p0+s.reg(16,4)));
}
void op_SUBSS_9f3b58c37d0ab845(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::sub,6,5);
}
void op_SUB_9272e3a99f037086(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    s.set_flag(512,less(s.reg(4,4),p0,32));
    s.set_flag(516,((s.reg(4,4)^p0^(s.reg(4,4)-p0))>>4)&1);
    s.set_flag(523,sborrow(s.reg(4,4),p0,32));
    s.put(4,4,sub(s.reg(4,4),p0,32));
    s.set_flag(519,sless(s.reg(4,4),p1,32));
    s.set_flag(518,equal(s.reg(4,4),p1,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(4,4),p2,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p3,8);
    s.set_flag(514,equal(t7,p1,8));
    s.retire();
}
void op_SUB_9288ccf24b47ca44(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,less(s.reg(12,4),s.reg(28,4),32));
    s.set_flag(516,((s.reg(12,4)^s.reg(28,4)^(s.reg(12,4)-s.reg(28,4)))>>4)&1);
    s.set_flag(523,sborrow(s.reg(12,4),s.reg(28,4),32));
    s.put(12,4,sub(s.reg(12,4),s.reg(28,4),32));
    s.set_flag(519,sless(s.reg(12,4),p0,32));
    s.set_flag(518,equal(s.reg(12,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(12,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.retire();
}
void op_SUB_92bd6a78e197becc(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.set_flag(512,less(t1,s.reg(8,4),32));
    s.set_flag(516,((t1^s.reg(8,4)^(t1-s.reg(8,4)))>>4)&1);
    s.set_flag(523,sborrow(t1,s.reg(8,4),32));
    [[maybe_unused]] const Word t4=sub(t1,s.reg(8,4),32);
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
void op_SUB_95bec5cca7375c88(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    s.set_flag(512,less(s.load(p0,4),s.reg(12,4),32));
    s.set_flag(516,((s.load(p0,4)^s.reg(12,4)^(s.load(p0,4)-s.reg(12,4)))>>4)&1);
    s.set_flag(523,sborrow(s.load(p0,4),s.reg(12,4),32));
    s.store(p0,4,sub(s.load(p0,4),s.reg(12,4),32));
    s.set_flag(519,sless(s.load(p0,4),p1,32));
    s.set_flag(518,equal(s.load(p0,4),p1,32));
    [[maybe_unused]] const Word t5=bit_and(s.load(p0,4),p2,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p3,8);
    s.set_flag(514,equal(t7,p1,8));
    s.retire();
}
void op_SUB_96c066b53179c2c9(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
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
void op_SUB_9776e0c6401d4d0c(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,less(s.reg(0,1),p0,8));
    s.set_flag(516,((s.reg(0,1)^p0^(s.reg(0,1)-p0))>>4)&1);
    s.set_flag(523,sborrow(s.reg(0,1),p0,8));
    s.put(0,1,sub(s.reg(0,1),p0,8));
    s.set_flag(519,sless(s.reg(0,1),p1,8));
    s.set_flag(518,equal(s.reg(0,1),p1,8));
    [[maybe_unused]] const Word t5=bit_and(s.reg(0,1),p2,8);
    [[maybe_unused]] const Word t6=popcount(t5,8);
    [[maybe_unused]] const Word t7=bit_and(t6,p0,8);
    s.set_flag(514,equal(t7,p1,8));
    s.retire();
}
void op_SUB_9786a06f4815bd13(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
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
void op_SUB_984b0fc9788813aa(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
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
void op_SUB_9aa541510b4dcb36(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    s.set_flag(512,less(s.reg(28,4),p0,32));
    s.set_flag(516,((s.reg(28,4)^p0^(s.reg(28,4)-p0))>>4)&1);
    s.set_flag(523,sborrow(s.reg(28,4),p0,32));
    s.put(28,4,sub(s.reg(28,4),p0,32));
    s.set_flag(519,sless(s.reg(28,4),p1,32));
    s.set_flag(518,equal(s.reg(28,4),p1,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(28,4),p2,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p3,8);
    s.set_flag(514,equal(t7,p1,8));
    s.retire();
}
void op_SUB_9b1cae9dacb7efef(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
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
void op_SUB_9dd397faf4694f24(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    s.set_flag(512,less(s.reg(8,1),p0,8));
    s.set_flag(516,((s.reg(8,1)^p0^(s.reg(8,1)-p0))>>4)&1);
    s.set_flag(523,sborrow(s.reg(8,1),p0,8));
    s.put(8,1,sub(s.reg(8,1),p0,8));
    s.set_flag(519,sless(s.reg(8,1),p1,8));
    s.set_flag(518,equal(s.reg(8,1),p1,8));
    [[maybe_unused]] const Word t5=bit_and(s.reg(8,1),p2,8);
    [[maybe_unused]] const Word t6=popcount(t5,8);
    [[maybe_unused]] const Word t7=bit_and(t6,p3,8);
    s.set_flag(514,equal(t7,p1,8));
    s.retire();
}
void op_TEST_911875e766568365(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    [[maybe_unused]] const Word t2=bit_and(s.reg(24,4),s.reg(0,4),32);
    s.set_flag(519,sless(t2,p0,32));
    s.set_flag(518,equal(t2,p0,32));
    [[maybe_unused]] const Word t5=bit_and(t2,p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_TEST_925567d39d7f8c67(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
    s.set_flag(512,p1);
    s.set_flag(523,p1);
    [[maybe_unused]] const Word t3=s.load(t0,4);
    [[maybe_unused]] const Word t4=bit_and(t3,s.reg(24,4),32);
    s.set_flag(519,sless(t4,p1,32));
    s.set_flag(518,equal(t4,p1,32));
    [[maybe_unused]] const Word t7=bit_and(t4,p2,32);
    [[maybe_unused]] const Word t8=popcount(t7,32);
    [[maybe_unused]] const Word t9=bit_and(t8,p3,8);
    s.set_flag(514,equal(t9,p1,8));
    s.invalidate(516);
    s.retire();
}
void op_TEST_94bdcbd95efd6e8c(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    [[maybe_unused]] const Word t2=s.load(s.reg(4,4),1);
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
void op_TEST_94dfedb52db434b5(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,7);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    [[maybe_unused]] const Word t2=bit_and(s.load(p1,1),p2,8);
    s.set_flag(519,sless(t2,p0,8));
    s.set_flag(518,equal(t2,p0,8));
    [[maybe_unused]] const Word t5=bit_and(t2,p3,8);
    [[maybe_unused]] const Word t6=popcount(t5,8);
    [[maybe_unused]] const Word t7=bit_and(t6,p4,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_TEST_959a5d3d94692a91(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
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
void op_TEST_96de206dd99169c9(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    [[maybe_unused]] const Word t2=bit_and(s.reg(12,1),s.reg(4,1),8);
    s.set_flag(519,sless(t2,p0,8));
    s.set_flag(518,equal(t2,p0,8));
    [[maybe_unused]] const Word t5=bit_and(t2,p1,8);
    [[maybe_unused]] const Word t6=popcount(t5,8);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_TEST_971e24c66027cf7a(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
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
void op_TEST_997fb8e6a982be86(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    [[maybe_unused]] const Word t2=bit_and(s.reg(12,4),s.reg(24,4),32);
    s.set_flag(519,sless(t2,p0,32));
    s.set_flag(518,equal(t2,p0,32));
    [[maybe_unused]] const Word t5=bit_and(t2,p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_TEST_9997ed71d14c57ef(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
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
void op_TEST_9ae7a2b6ce8e4d45(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    [[maybe_unused]] const Word t2=bit_and(s.reg(8,4),s.reg(4,4),32);
    s.set_flag(519,sless(t2,p0,32));
    s.set_flag(518,equal(t2,p0,32));
    [[maybe_unused]] const Word t5=bit_and(t2,p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_TEST_9d48587b6f9fec8c(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    s.set_flag(512,p1);
    s.set_flag(523,p1);
    [[maybe_unused]] const Word t3=s.load(t0,4);
    [[maybe_unused]] const Word t4=bit_and(t3,s.reg(24,4),32);
    s.set_flag(519,sless(t4,p1,32));
    s.set_flag(518,equal(t4,p1,32));
    [[maybe_unused]] const Word t7=bit_and(t4,p2,32);
    [[maybe_unused]] const Word t8=popcount(t7,32);
    [[maybe_unused]] const Word t9=bit_and(t8,p3,8);
    s.set_flag(514,equal(t9,p1,8));
    s.invalidate(516);
    s.retire();
}
void op_UCOMISS_946bd15f6bc376cc(Client& m,u32 pc) {
    Step s(m,pc,3);
    cmp32::reg(m,s,pc,cmp32::Op::ucomiss,0,2);
}
void op_UCOMISS_94ea01b268ce3f74(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    cmp32::mem(m,s,pc,cmp32::Op::ucomiss,0,u32(p0+s.reg(24,4)));
}
void op_UCOMISS_9b95126a0dff8c53(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    cmp32::mem(m,s,pc,cmp32::Op::ucomiss,0,u32(p0+s.reg(8,4)));
}
void op_UCOMISS_9e5364f0b4c04274(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    cmp32::mem(m,s,pc,cmp32::Op::ucomiss,0,u32(p0+s.reg(12,4)));
}
void op_XOR_9090ca1a9f2f1377(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(4,4,bit_xor(s.reg(4,4),p1,32));
    s.set_flag(519,sless(s.reg(4,4),p0,32));
    s.set_flag(518,equal(s.reg(4,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(4,4),p2,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p3,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_XOR_91ab5f928959b829(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(8,1,Word{0});
    s.set_flag(519,sless(s.reg(8,1),p0,8));
    s.set_flag(518,equal(s.reg(8,1),p0,8));
    [[maybe_unused]] const Word t5=bit_and(s.reg(8,1),p1,8);
    [[maybe_unused]] const Word t6=popcount(t5,8);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_XOR_93c0540966103cf8(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    s.set_flag(512,p2);
    s.set_flag(523,p2);
    [[maybe_unused]] const Word t4=s.load(t1,4);
    s.put(8,4,bit_xor(s.reg(8,4),t4,32));
    s.set_flag(519,sless(s.reg(8,4),p2,32));
    s.set_flag(518,equal(s.reg(8,4),p2,32));
    [[maybe_unused]] const Word t8=bit_and(s.reg(8,4),p3,32);
    [[maybe_unused]] const Word t9=popcount(t8,32);
    [[maybe_unused]] const Word t10=bit_and(t9,p4,8);
    s.set_flag(514,equal(t10,p2,8));
    s.invalidate(516);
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
void op_XOR_9c240478f9695302(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(24,4,bit_xor(s.reg(24,4),s.reg(20,4),32));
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
