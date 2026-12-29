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
void op_ADC_c3c500e5d35ac46d(Client& m,u32 pc) {
    Step s(m,pc,2);
    carry_reg<Carry::add,4>(s,24,s.reg(12,4));
    s.retire();
}
void op_ADC_c9308dd5fcd108d2(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    carry_mem<Carry::add,4>(s,u32(s.reg(0,4)+p0),s.reg(8,4));
    s.retire();
}
void op_ADC_cc961fef32997a4c(Client& m,u32 pc) {
    Step s(m,pc,2);
    carry_reg<Carry::add,4>(s,4,s.reg(20,4));
    s.retire();
}
void op_ADDSS_c03d9b367b0441cb(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::add,2,3);
}
void op_ADDSS_c11432998ecfca48(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    sse32::mem(m,s,pc,sse32::Op::add,0,u32(p0+s.reg(24,4)));
}
void op_ADDSS_c36127da01f14ab4(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    sse32::mem(m,s,pc,sse32::Op::add,0,u32(p0));
}
void op_ADDSS_c466af584a09fbdb(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    sse32::mem(m,s,pc,sse32::Op::add,4,u32(p0+s.reg(16,4)));
}
void op_ADDSS_c4b45b1698f66125(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::add,1,0);
}
void op_ADDSS_c81f10ee9e494964(Client& m,u32 pc,Word p0) {
    Step s(m,pc,9);
    sse32::mem(m,s,pc,sse32::Op::add,0,u32(p0+s.reg(16,4)));
}
void op_ADDSS_cb17b1a50ff49408(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::add,0,4);
}
void op_ADDSS_cbb327b36bd5844d(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    sse32::mem(m,s,pc,sse32::Op::add,2,u32(p0+s.reg(24,4)));
}
void op_ADDSS_ccf41fd7abf78eda(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    sse32::mem(m,s,pc,sse32::Op::add,2,u32(p0+s.reg(24,4)));
}
void op_ADDSS_cf8ba32c785ae7c4(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::add,0,5);
}
void op_ADD_c07daff87690499b(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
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
void op_ADD_c13984f906a79f90(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,carry(s.reg(0,1),s.reg(4,1),8));
    s.set_flag(516,((s.reg(0,1)^s.reg(4,1)^(s.reg(0,1)+s.reg(4,1)))>>4)&1);
    s.set_flag(523,scarry(s.reg(0,1),s.reg(4,1),8));
    s.put(0,1,add(s.reg(0,1),s.reg(4,1),8));
    s.set_flag(519,sless(s.reg(0,1),p0,8));
    s.set_flag(518,equal(s.reg(0,1),p0,8));
    [[maybe_unused]] const Word t5=bit_and(s.reg(0,1),p1,8);
    [[maybe_unused]] const Word t6=popcount(t5,8);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.retire();
}
void op_ADD_c1c47c58f1eca98c(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,9);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(4,4),p1,32);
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
    [[maybe_unused]] const Word t13=bit_and(t12,p2,8);
    s.set_flag(514,equal(t13,p3,8));
    s.retire();
}
void op_ADD_c1f2212bdd586735(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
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
void op_ADD_c2aaabb2f2715db0(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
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
    [[maybe_unused]] const Word t11=bit_and(t10,p1,8);
    s.set_flag(514,equal(t11,p2,8));
    s.retire();
}
void op_ADD_c2abae6c3b4976db(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    s.set_flag(512,carry(s.reg(4,2),s.reg(0,2),16));
    s.set_flag(516,((s.reg(4,2)^s.reg(0,2)^(s.reg(4,2)+s.reg(0,2)))>>4)&1);
    s.set_flag(523,scarry(s.reg(4,2),s.reg(0,2),16));
    s.put(4,2,add(s.reg(4,2),s.reg(0,2),16));
    s.set_flag(519,sless(s.reg(4,2),p0,16));
    s.set_flag(518,equal(s.reg(4,2),p0,16));
    [[maybe_unused]] const Word t5=bit_and(s.reg(4,2),p1,16);
    [[maybe_unused]] const Word t6=popcount(t5,16);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.retire();
}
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
void op_ADD_c4de7645d109ccd3(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(8,4),4);
    s.set_flag(512,carry(t0,p0,32));
    s.set_flag(516,((t0^p0^(t0+p0))>>4)&1);
    s.set_flag(523,scarry(t0,p0,32));
    [[maybe_unused]] const Word t3=add(t0,p0,32);
    s.store(s.reg(8,4),4,t3);
    [[maybe_unused]] const Word t5=s.load(s.reg(8,4),4);
    s.set_flag(519,sless(t5,p1,32));
    s.set_flag(518,equal(t5,p1,32));
    [[maybe_unused]] const Word t8=bit_and(t5,p2,32);
    [[maybe_unused]] const Word t9=popcount(t8,32);
    [[maybe_unused]] const Word t10=bit_and(t9,p3,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
void op_ADD_c5122e95d2d51c33(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,2);
    s.set_flag(512,carry(s.reg(4,2),t2,16));
    s.set_flag(516,((s.reg(4,2)^t2^(s.reg(4,2)+t2))>>4)&1);
    s.set_flag(523,scarry(s.reg(4,2),t2,16));
    s.put(4,2,add(s.reg(4,2),t2,16));
    s.set_flag(519,sless(s.reg(4,2),p1,16));
    s.set_flag(518,equal(s.reg(4,2),p1,16));
    [[maybe_unused]] const Word t8=bit_and(s.reg(4,2),p2,16);
    [[maybe_unused]] const Word t9=popcount(t8,16);
    [[maybe_unused]] const Word t10=bit_and(t9,p3,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
void op_ADD_c523e49a30679100(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,2);
    s.set_flag(512,carry(s.reg(4,2),t2,16));
    s.set_flag(516,((s.reg(4,2)^t2^(s.reg(4,2)+t2))>>4)&1);
    s.set_flag(523,scarry(s.reg(4,2),t2,16));
    s.put(4,2,add(s.reg(4,2),t2,16));
    s.set_flag(519,sless(s.reg(4,2),p1,16));
    s.set_flag(518,equal(s.reg(4,2),p1,16));
    [[maybe_unused]] const Word t8=bit_and(s.reg(4,2),p2,16);
    [[maybe_unused]] const Word t9=popcount(t8,16);
    [[maybe_unused]] const Word t10=bit_and(t9,p0,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
void op_ADD_c5e84d3eef201966(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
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
void op_ADD_cbe2b16688be6bb6(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(4,4),p1,32);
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
    [[maybe_unused]] const Word t13=bit_and(t12,p2,8);
    s.set_flag(514,equal(t13,p3,8));
    s.retire();
}
void op_ADD_cbf1e35526bf8d04(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,carry(s.reg(20,4),s.reg(8,4),32));
    s.set_flag(516,((s.reg(20,4)^s.reg(8,4)^(s.reg(20,4)+s.reg(8,4)))>>4)&1);
    s.set_flag(523,scarry(s.reg(20,4),s.reg(8,4),32));
    s.put(20,4,add(s.reg(20,4),s.reg(8,4),32));
    s.set_flag(519,sless(s.reg(20,4),p0,32));
    s.set_flag(518,equal(s.reg(20,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.retire();
}
void op_ADD_ccc6d27225c578ef(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
    s.set_flag(512,carry(s.reg(4,4),t0,32));
    s.set_flag(516,((s.reg(4,4)^t0^(s.reg(4,4)+t0))>>4)&1);
    s.set_flag(523,scarry(s.reg(4,4),t0,32));
    s.put(4,4,add(s.reg(4,4),t0,32));
    s.set_flag(519,sless(s.reg(4,4),p0,32));
    s.set_flag(518,equal(s.reg(4,4),p0,32));
    [[maybe_unused]] const Word t6=bit_and(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t7=popcount(t6,32);
    [[maybe_unused]] const Word t8=bit_and(t7,p2,8);
    s.set_flag(514,equal(t8,p0,8));
    s.retire();
}
void op_ADD_cd082939f454dbff(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,7);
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
void op_ADD_cdb7bbe4cc0889ec(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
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
void op_ADD_ce5057c5aceca8c0(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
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
void op_AND_c2ac1b7503282afe(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(4,4,bit_and(s.reg(4,4),s.reg(24,4),32));
    s.set_flag(519,sless(s.reg(4,4),p0,32));
    s.set_flag(518,equal(s.reg(4,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_AND_c2f8297d633559ef(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    s.set_flag(512,p1);
    s.set_flag(523,p1);
    [[maybe_unused]] const Word t3=s.load(t0,1);
    [[maybe_unused]] const Word t4=bit_and(t3,p2,8);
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
void op_AND_c30866969f629af2(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    [[maybe_unused]] const Word t2=s.load(s.reg(0,4),4);
    [[maybe_unused]] const Word t3=bit_and(t2,p1,32);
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
void op_AND_c3f55521b16f3d7f(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,5);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(0,4,bit_and(s.reg(0,4),p1,32));
    s.set_flag(519,sless(s.reg(0,4),p0,32));
    s.set_flag(518,equal(s.reg(0,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_AND_c786ae6344e2f751(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    s.set_flag(512,p1);
    s.set_flag(523,p1);
    [[maybe_unused]] const Word t4=s.load(t1,4);
    [[maybe_unused]] const Word t5=bit_and(t4,p2,32);
    s.store(t1,4,t5);
    [[maybe_unused]] const Word t7=s.load(t1,4);
    s.set_flag(519,sless(t7,p1,32));
    s.set_flag(518,equal(t7,p1,32));
    [[maybe_unused]] const Word t10=bit_and(t7,p3,32);
    [[maybe_unused]] const Word t11=popcount(t10,32);
    [[maybe_unused]] const Word t12=bit_and(t11,p0,8);
    s.set_flag(514,equal(t12,p1,8));
    s.invalidate(516);
    s.retire();
}
void op_AND_c8459ada3e52ce47(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(8,4,bit_and(s.reg(8,4),s.reg(20,4),32));
    s.set_flag(519,sless(s.reg(8,4),p0,32));
    s.set_flag(518,equal(s.reg(8,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_AND_c84c881e93649f90(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(4,4,bit_and(s.reg(4,4),s.reg(8,4),32));
    s.set_flag(519,sless(s.reg(4,4),p0,32));
    s.set_flag(518,equal(s.reg(4,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_AND_c8f5177377176d07(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,6);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(20,4,bit_and(s.reg(20,4),p1,32));
    s.set_flag(519,sless(s.reg(20,4),p0,32));
    s.set_flag(518,equal(s.reg(20,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_AND_ce281be6e0952c67(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(28,4,bit_and(s.reg(28,4),s.reg(4,4),32));
    s.set_flag(519,sless(s.reg(28,4),p0,32));
    s.set_flag(518,equal(s.reg(28,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(28,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_AND_cf341b0b62f7bc0b(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(8,4,bit_and(s.reg(8,4),s.reg(28,4),32));
    s.set_flag(519,sless(s.reg(8,4),p0,32));
    s.set_flag(518,equal(s.reg(8,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_CMOVG_cd746f1330f097a5(Client& m,u32 pc) {
    Step s(m,pc,3);
    cmov_reg<Cmov::g,12,0>(s);
    s.retire();
}
void op_CMOVL_cc6ec4a841b8bf8c(Client& m,u32 pc) {
    Step s(m,pc,3);
    cmov_reg<Cmov::l,28,12>(s);
    s.retire();
}
void op_CMP_c0261e4876810967(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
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
void op_CMP_c0eadfce56816c2a(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.reg(24,2);
    s.set_flag(512,less(s.reg(28,2),t0,16));
    s.set_flag(516,((s.reg(28,2)^t0^(s.reg(28,2)-t0))>>4)&1);
    s.set_flag(523,sborrow(s.reg(28,2),t0,16));
    [[maybe_unused]] const Word t3=sub(s.reg(28,2),t0,16);
    s.set_flag(519,sless(t3,p0,16));
    s.set_flag(518,equal(t3,p0,16));
    [[maybe_unused]] const Word t6=bit_and(t3,p1,16);
    [[maybe_unused]] const Word t7=popcount(t6,16);
    [[maybe_unused]] const Word t8=bit_and(t7,p2,8);
    s.set_flag(514,equal(t8,p0,8));
    s.retire();
}
void op_CMP_c0ffe3b8c05b3718(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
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
void op_CMP_c116bf0216411dac(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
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
void op_CMP_c173d73a63d3804b(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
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
void op_CMP_c1cb26bffa140948(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,10);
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
void op_CMP_c1daa94782b5f6e5(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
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
void op_CMP_c2f36f5d8da153b0(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(12,4),1);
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
void op_CMP_c32564fa23f71198(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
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
void op_CMP_c3351e4c4a69d315(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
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
void op_CMP_c3c9875ed60e0c25(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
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
void op_CMP_c420f4c80f2eb43c(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=s.load(p0,4);
    s.set_flag(512,less(s.reg(0,4),t0,32));
    s.set_flag(516,((s.reg(0,4)^t0^(s.reg(0,4)-t0))>>4)&1);
    s.set_flag(523,sborrow(s.reg(0,4),t0,32));
    [[maybe_unused]] const Word t3=sub(s.reg(0,4),t0,32);
    s.set_flag(519,sless(t3,p1,32));
    s.set_flag(518,equal(t3,p1,32));
    [[maybe_unused]] const Word t6=bit_and(t3,p2,32);
    [[maybe_unused]] const Word t7=popcount(t6,32);
    [[maybe_unused]] const Word t8=bit_and(t7,p3,8);
    s.set_flag(514,equal(t8,p1,8));
    s.retire();
}
void op_CMP_c442533801997e2c(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(24,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p1,32);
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
void op_CMP_c4c0613007a3977c(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=s.load(p0,1);
    s.set_flag(512,less(t0,p1,8));
    s.set_flag(516,((t0^p1^(t0-p1))>>4)&1);
    s.set_flag(523,sborrow(t0,p1,8));
    [[maybe_unused]] const Word t3=sub(t0,p1,8);
    s.set_flag(519,sless(t3,p1,8));
    s.set_flag(518,equal(t3,p1,8));
    [[maybe_unused]] const Word t6=bit_and(t3,p2,8);
    [[maybe_unused]] const Word t7=popcount(t6,8);
    [[maybe_unused]] const Word t8=bit_and(t7,p3,8);
    s.set_flag(514,equal(t8,p1,8));
    s.retire();
}
void op_CMP_c514aa2677637470(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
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
    [[maybe_unused]] const Word t10=bit_and(t9,p4,8);
    s.set_flag(514,equal(t10,p2,8));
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
void op_CMP_c5b67845546851eb(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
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
void op_CMP_c5cb52e519852ca5(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(4,4),4);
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
void op_CMP_c6864bd71845ff58(Client& m,u32 pc,Word p0,Word p1,Word p2) {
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
    [[maybe_unused]] const Word t8=bit_and(t7,p0,8);
    s.set_flag(514,equal(t8,p1,8));
    s.retire();
}
void op_CMP_c69561e2f879b78b(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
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
void op_CMP_c6ca0ae3924a6f6b(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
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
void op_CMP_c6d86d4aba32d008(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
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
void op_CMP_c6e049c681472115(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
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
    [[maybe_unused]] const Word t9=bit_and(t8,p0,8);
    s.set_flag(514,equal(t9,p1,8));
    s.retire();
}
void op_CMP_c716acad109fab68(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(12,4),t0,32);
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
void op_CMP_c71b2e07d51e465b(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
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
void op_CMP_c742d5d4d23c034d(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(28,4),2);
    [[maybe_unused]] const Word t1=t0;
    s.set_flag(512,less(t1,s.reg(20,2),16));
    s.set_flag(516,((t1^s.reg(20,2)^(t1-s.reg(20,2)))>>4)&1);
    s.set_flag(523,sborrow(t1,s.reg(20,2),16));
    [[maybe_unused]] const Word t4=sub(t1,s.reg(20,2),16);
    s.set_flag(519,sless(t4,p0,16));
    s.set_flag(518,equal(t4,p0,16));
    [[maybe_unused]] const Word t7=bit_and(t4,p1,16);
    [[maybe_unused]] const Word t8=popcount(t7,16);
    [[maybe_unused]] const Word t9=bit_and(t8,p2,8);
    s.set_flag(514,equal(t9,p0,8));
    s.retire();
}
void op_CMP_c7b08b57a15b31e7(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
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
void op_CMP_c7d497a63f8562fc(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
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
void op_CMP_c874d6a95a329308(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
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
void op_CMP_c919efca1492dd49(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(12,4),2);
    [[maybe_unused]] const Word t1=t0;
    s.set_flag(512,less(t1,s.reg(0,2),16));
    s.set_flag(516,((t1^s.reg(0,2)^(t1-s.reg(0,2)))>>4)&1);
    s.set_flag(523,sborrow(t1,s.reg(0,2),16));
    [[maybe_unused]] const Word t4=sub(t1,s.reg(0,2),16);
    s.set_flag(519,sless(t4,p0,16));
    s.set_flag(518,equal(t4,p0,16));
    [[maybe_unused]] const Word t7=bit_and(t4,p1,16);
    [[maybe_unused]] const Word t8=popcount(t7,16);
    [[maybe_unused]] const Word t9=bit_and(t8,p2,8);
    s.set_flag(514,equal(t9,p0,8));
    s.retire();
}
void op_CMP_c921b8ef8bbbb819(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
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
void op_CMP_c9436fa7ab2ce9f1(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(8,4),p0,32);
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
void op_CMP_ca05bdee256f1829(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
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
    [[maybe_unused]] const Word t10=bit_and(t7,p4,8);
    [[maybe_unused]] const Word t11=popcount(t10,8);
    [[maybe_unused]] const Word t12=bit_and(t11,p1,8);
    s.set_flag(514,equal(t12,p3,8));
    s.retire();
}
void op_CMP_ca3a6e2db1ed7e36(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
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
void op_CMP_ca5fc86fbb20da6e(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(0,4),1);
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
void op_CMP_caeae542832d20a0(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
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
void op_CMP_cb16965b7b05691e(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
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
void op_CMP_cb33aed29385630f(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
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
void op_CMP_cb61ba1d02818b71(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    [[maybe_unused]] const Word t4=t3;
    s.set_flag(512,less(s.reg(4,4),t4,32));
    s.set_flag(516,((s.reg(4,4)^t4^(s.reg(4,4)-t4))>>4)&1);
    s.set_flag(523,sborrow(s.reg(4,4),t4,32));
    [[maybe_unused]] const Word t7=sub(s.reg(4,4),t4,32);
    s.set_flag(519,sless(t7,p2,32));
    s.set_flag(518,equal(t7,p2,32));
    [[maybe_unused]] const Word t10=bit_and(t7,p3,32);
    [[maybe_unused]] const Word t11=popcount(t10,32);
    [[maybe_unused]] const Word t12=bit_and(t11,p1,8);
    s.set_flag(514,equal(t12,p2,8));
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
void op_CMP_cbf8bcb7b3430ace(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(20,4),4);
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
void op_CMP_cc233625c9e0c657(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=s.load(p0,4);
    s.set_flag(512,less(s.reg(28,4),t0,32));
    s.set_flag(516,((s.reg(28,4)^t0^(s.reg(28,4)-t0))>>4)&1);
    s.set_flag(523,sborrow(s.reg(28,4),t0,32));
    [[maybe_unused]] const Word t3=sub(s.reg(28,4),t0,32);
    s.set_flag(519,sless(t3,p1,32));
    s.set_flag(518,equal(t3,p1,32));
    [[maybe_unused]] const Word t6=bit_and(t3,p2,32);
    [[maybe_unused]] const Word t7=popcount(t6,32);
    [[maybe_unused]] const Word t8=bit_and(t7,p3,8);
    s.set_flag(514,equal(t8,p1,8));
    s.retire();
}
void op_CMP_cc3d7a66b01cb056(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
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
void op_CMP_cc4ca4498c82f8d8(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.reg(20,2);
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
void op_CMP_cca42cccba6544a2(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(8,4),p0,32);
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
    [[maybe_unused]] const Word t10=bit_and(t9,p0,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
void op_CMP_ccb2cce6e49e464f(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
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
void op_CMP_cd07fd06597917fa(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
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
void op_CMP_cd504ca39ee8ea34(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(28,4),4);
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
void op_CMP_cd960f0d9c77672a(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(24,4);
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
void op_CMP_cdb938da703100ad(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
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
    [[maybe_unused]] const Word t11=bit_and(t10,p0,8);
    s.set_flag(514,equal(t11,p1,8));
    s.retire();
}
void op_CMP_cde7c2d4f33fd0fb(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(4,4),1);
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
void op_CMP_ce789465742d07f2(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(8,4);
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
void op_CMP_ceb3c66778a0cb00(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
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
void op_CMP_cf0cca0400ad5ca2(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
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
void op_CMP_cfaec5362ab86a65(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,2);
    [[maybe_unused]] const Word t2=t1;
    s.set_flag(512,less(s.reg(4,2),t2,16));
    s.set_flag(516,((s.reg(4,2)^t2^(s.reg(4,2)-t2))>>4)&1);
    s.set_flag(523,sborrow(s.reg(4,2),t2,16));
    [[maybe_unused]] const Word t5=sub(s.reg(4,2),t2,16);
    s.set_flag(519,sless(t5,p1,16));
    s.set_flag(518,equal(t5,p1,16));
    [[maybe_unused]] const Word t8=bit_and(t5,p2,16);
    [[maybe_unused]] const Word t9=popcount(t8,16);
    [[maybe_unused]] const Word t10=bit_and(t9,p3,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
void op_COMISS_c1318e63f8702190(Client& m,u32 pc) {
    Step s(m,pc,3);
    cmp32::reg(m,s,pc,cmp32::Op::comiss,3,4);
}
void op_COMISS_c265882e14969a69(Client& m,u32 pc) {
    Step s(m,pc,3);
    cmp32::reg(m,s,pc,cmp32::Op::comiss,4,5);
}
void op_COMISS_c2eba279f165bd49(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    cmp32::mem(m,s,pc,cmp32::Op::comiss,0,u32(p0+s.reg(8,4)+s.reg(20,4)*1));
}
void op_COMISS_c4df80064f4f16f2(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    cmp32::mem(m,s,pc,cmp32::Op::comiss,0,u32(p0+s.reg(28,4)));
}
void op_COMISS_c5761d5048e8c72b(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    cmp32::mem(m,s,pc,cmp32::Op::comiss,1,u32(p0+s.reg(16,4)));
}
void op_COMISS_c5b1390a811fc00c(Client& m,u32 pc) {
    Step s(m,pc,3);
    cmp32::reg(m,s,pc,cmp32::Op::comiss,0,3);
}
void op_COMISS_c5ec739f57a0f4df(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    cmp32::mem(m,s,pc,cmp32::Op::comiss,3,u32(p0+s.reg(16,4)));
}
void op_COMISS_c82b1a85760b441d(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    cmp32::mem(m,s,pc,cmp32::Op::comiss,1,u32(p0+s.reg(24,4)));
}
void op_COMISS_c9c08b474f0fd6ba(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    cmp32::mem(m,s,pc,cmp32::Op::comiss,0,u32(p0+s.reg(16,4)));
}
void op_COMISS_cb06e83564a45af3(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    cmp32::mem(m,s,pc,cmp32::Op::comiss,0,u32(p0+s.reg(16,4)));
}
void op_COMISS_cb0e9cb1f8e5610d(Client& m,u32 pc) {
    Step s(m,pc,3);
    cmp32::reg(m,s,pc,cmp32::Op::comiss,4,0);
}
void op_COMISS_ccde907a68c70b68(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    cmp32::mem(m,s,pc,cmp32::Op::comiss,0,u32(p0+s.reg(4,4)));
}
void op_CVTSI2SS_c242926ce23b2b70(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    sse32::cvtsi2ss_mem(m,s,pc,0,u32(p0+s.reg(28,4)));
}
void op_CVTSI2SS_c66f8d9e3ca67710(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::cvtsi2ss_reg(m,s,pc,2,24);
}
void op_CVTSI2SS_c72978a20dadf449(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::cvtsi2ss_reg(m,s,pc,4,4);
}
void op_CVTSI2SS_cbdc9746b7275490(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::cvtsi2ss_reg(m,s,pc,1,24);
}
void op_CVTTSS2SI_c8f54a779c3d2e98(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    sse32::cvttss2si_mem(m,s,pc,8,u32(p0+s.reg(24,4)));
}
void op_DEC_c1f193a380448e43(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.set_flag(516,((t1^p1^(t1-p1))>>4)&1);
    s.set_flag(523,sborrow(t1,p1,32));
    [[maybe_unused]] const Word t3=sub(t1,p1,32);
    s.store(t0,4,t3);
    [[maybe_unused]] const Word t5=s.load(t0,4);
    s.set_flag(519,sless(t5,p2,32));
    s.set_flag(518,equal(t5,p2,32));
    [[maybe_unused]] const Word t8=bit_and(t5,p3,32);
    [[maybe_unused]] const Word t9=popcount(t8,32);
    [[maybe_unused]] const Word t10=bit_and(t9,p1,8);
    s.set_flag(514,equal(t10,p2,8));
    s.retire();
}
void op_DEC_cff92bdc3ebda45f(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,1);
    s.set_flag(516,((s.reg(0,4)^p0^(s.reg(0,4)-p0))>>4)&1);
    s.set_flag(523,sborrow(s.reg(0,4),p0,32));
    s.put(0,4,sub(s.reg(0,4),p0,32));
    s.set_flag(519,sless(s.reg(0,4),p1,32));
    s.set_flag(518,equal(s.reg(0,4),p1,32));
    [[maybe_unused]] const Word t4=bit_and(s.reg(0,4),p2,32);
    [[maybe_unused]] const Word t5=popcount(t4,32);
    [[maybe_unused]] const Word t6=bit_and(t5,p0,8);
    s.set_flag(514,equal(t6,p1,8));
    s.retire();
}
void op_DIVSS_c103ac5780599f2e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    sse32::mem(m,s,pc,sse32::Op::div,1,u32(p0));
}
void op_DIVSS_c32245c0a79b1bf7(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    sse32::mem(m,s,pc,sse32::Op::div,1,u32(p0+s.reg(28,4)));
}
void op_DIVSS_cd51a5f1ee8a6781(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    sse32::mem(m,s,pc,sse32::Op::div,3,u32(p0+s.reg(28,4)));
}
void op_DIVSS_cda0ccb8cbb9ff46(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::div,3,2);
}
void op_FADD_c9f5ec00cd37654d(Client& m,u32 pc) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).binary(Insn{pc,2},0,1,pcode::FpOp::add,0,2,false,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FADD_cc618c95e3241d67(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,3},1,4,3,2,u32(p0+s.reg(20,4)),4,pcode::FpOp::add,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FADD_cdf861f6fb5307d7(Client& m,u32 pc) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).binary(Insn{pc,2},0,1,pcode::FpOp::add,0,3,false,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FCOMIP_c6074665e9cbf5b5(Client& m,u32 pc) {
    Step s(m,pc,2);
    u8 flags{};
    const Status status=m.x87.with_memory(m.ram).compare(Insn{pc,2},0,1,4,1,false,&flags);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.set_flag(512,(flags>>0)&1u);
    s.set_flag(514,(flags>>2)&1u);
    s.set_flag(518,(flags>>6)&1u);
    s.set_flag(523,0);
    s.set_flag(516,0);
    s.set_flag(519,0);
    s.retire();
}
void op_FCOM_c8d39230d04473a6(Client& m,u32 pc,Word p0) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).compare_mem(Insn{pc,2},0,4,2,1,u32(p0+s.reg(0,4)),8,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FCOM_cab5ede3dcf215ca(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    const Status status=m.x87.with_memory(m.ram).compare_mem(Insn{pc,6},1,5,3,2,u32(p0+s.reg(12,4)),8,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FCOM_cfbd1c785af9ee65(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    const Status status=m.x87.with_memory(m.ram).compare_mem(Insn{pc,3},1,5,3,2,u32(p0+s.reg(20,4)),4,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FDIVRP_c3cd37c03c4584a4(Client& m,u32 pc) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).binary(Insn{pc,2},0,1,pcode::FpOp::divide,2,0,true,true);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FDIVR_c9015b3e19c9ae65(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,4},1,4,3,2,u32(p0+s.reg(16,4)),8,pcode::FpOp::divide,true);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FILD_c4ef29081bcf573b(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    const Status status=m.x87.with_memory(m.ram).fild_m32(Insn{pc,6},0,10,10,u32(p0));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FILD_c9027d8f6b5f5099(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    const Status status=m.x87.with_memory(m.ram).fild_m32(Insn{pc,3},1,12,11,u32(p0+s.reg(0,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FILD_cec503d9170df871(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    const Status status=m.x87.with_memory(m.ram).fild_m32(Insn{pc,7},1,12,11,u32(p0+s.reg(16,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FILD_cf88340b6dada371(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    const Status status=m.x87.with_memory(m.ram).fild_m32(Insn{pc,6},1,12,11,u32(p0+s.reg(24,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FLD_c1429adca09b7ea4(Client& m,u32 pc) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).fld_st(Insn{pc,2},Site::whole_instruction,6);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FLD_c304ee2f0c13a46f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    const Status status=m.x87.with_memory(m.ram).fld_m32(Insn{pc,4},3,14,13,u32(p0+s.reg(16,4)+s.reg(0,4)*4));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FLD_c366d3a4a26df43f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).fld_m64(Insn{pc,2},0,11,10,u32(p0+s.reg(0,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FLD_c3e20b142717da42(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    const Status status=m.x87.with_memory(m.ram).fld_m64(Insn{pc,6},1,12,11,u32(p0+s.reg(4,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FLD_c47058632638e22c(Client& m,u32 pc) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).fld_st(Insn{pc,2},Site::whole_instruction,5);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FLD_c4a789629d116afb(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    const Status status=m.x87.with_memory(m.ram).fld_m64(Insn{pc,6},1,12,11,u32(p0+s.reg(12,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FLD_c5cc7645f1435a75(Client& m,u32 pc,Word p0) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).fld_m32(Insn{pc,2},0,11,10,u32(p0+s.reg(12,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FLD_c856dcd3f6c8702e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    const Status status=m.x87.with_memory(m.ram).fld_m32(Insn{pc,7},3,14,13,u32(p0+s.reg(16,4)+s.reg(0,4)*1));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FLD_cb9464296f26ce7d(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    const Status status=m.x87.with_memory(m.ram).fld_m32(Insn{pc,3},2,13,12,u32(p0+s.reg(0,4)+s.reg(28,4)*4));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FMUL_c9fbcb6275dd8970(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,3},1,4,3,2,u32(p0+s.reg(24,4)),4,pcode::FpOp::multiply,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FSTP_c6152807640ed992(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    const Status status=m.x87.with_memory(m.ram).fstp_m64(Insn{pc,3},1,2,3,u32(p0+s.reg(4,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FSTP_cca695b826d8e072(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    const Status status=m.x87.with_memory(m.ram).fstp_m32(Insn{pc,6},1,2,3,u32(p0+s.reg(12,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FSTP_cee941934970bba9(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    const Status status=m.x87.with_memory(m.ram).fstp_m64(Insn{pc,3},1,2,3,u32(p0+s.reg(28,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FST_c7e91ffa25c05d6d(Client& m,u32 pc,Word p0) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).fst_m32(Insn{pc,2},0,1,2,u32(p0+s.reg(0,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FST_c85c8a614c744722(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    const Status status=m.x87.with_memory(m.ram).fst_m32(Insn{pc,6},0,1,1,u32(p0));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FST_c85dc37ca2824b27(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    const Status status=m.x87.with_memory(m.ram).fst_m32(Insn{pc,3},1,2,3,u32(p0+s.reg(0,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FSUBR_c54ddd3cd23e48a3(Client& m,u32 pc,Word p0) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,2},0,3,2,1,u32(p0+s.reg(28,4)),4,pcode::FpOp::subtract,true);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FSUB_c394f23517f6bd91(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,3},1,4,3,2,u32(p0+s.reg(8,4)),4,pcode::FpOp::subtract,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_IMUL_c280205055e49641(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
    [[maybe_unused]] const Word t2=sext(s.reg(0,4),32,64);
    [[maybe_unused]] const Word t3=s.load(t1,4);
    [[maybe_unused]] const Word t4=sext(t3,32,64);
    [[maybe_unused]] const Word t5=mul(t2,t4,64);
    s.put(0,4,subpiece(t5,p1,32));
    [[maybe_unused]] const Word t7=subpiece(t5,p2,32);
    [[maybe_unused]] const Word t8=sext(s.reg(0,4),32,64);
    s.set_flag(512,not_equal(t8,t5,64));
    s.set_flag(523,s.flag(512));
    s.invalidate(514);
    s.invalidate(516);
    s.invalidate(518);
    s.invalidate(519);
    s.retire();
}
void op_IMUL_c45a539247e6767c(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=sext(s.reg(0,4),32,64);
    [[maybe_unused]] const Word t2=s.load(t0,4);
    [[maybe_unused]] const Word t3=sext(t2,32,64);
    [[maybe_unused]] const Word t4=mul(t1,t3,64);
    s.put(8,4,subpiece(t4,p1,32));
    s.put(0,4,subpiece(t4,p2,32));
    [[maybe_unused]] const Word t7=sext(s.reg(0,4),32,64);
    s.set_flag(512,not_equal(t7,t4,64));
    s.set_flag(523,s.flag(512));
    s.invalidate(514);
    s.invalidate(516);
    s.invalidate(518);
    s.invalidate(519);
    s.retire();
}
void op_IMUL_c710a0ef3eefeea1(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=sext(s.reg(8,4),32,64);
    [[maybe_unused]] const Word t1=sext(s.reg(20,4),32,64);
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
void op_IMUL_c7b96673f9e073a7(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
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
void op_IMUL_c901dee6a48d08ab(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,7);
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
void op_IMUL_ca5d5709bd24bb0d(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=sext(s.reg(28,4),32,64);
    [[maybe_unused]] const Word t1=sext(s.reg(12,4),32,64);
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
void op_IMUL_cba2eead458e3b65(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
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
void op_IMUL_ccbabf9de5ff8c1b(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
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
void op_IMUL_cef733c3b22921d2(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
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
bool op_JC_c3d75f5a64e79d9e(Client& m,u32 pc) {
    Step s(m,pc,6);
    const bool taken=s.flag(512)!=0;
    s.retire();
    return taken;
}
bool op_JS_c69a577488684642(Client& m,u32 pc) {
    Step s(m,pc,2);
    const bool taken=s.flag(519)!=0;
    s.retire();
    return taken;
}
void op_LEA_c08fe94a99c95850(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(8,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(0,4,t2);
    s.retire();
}
void op_LEA_c0e7d4fe6e483ec0(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    s.put(28,4,t1);
    s.retire();
}
void op_LEA_c18b9ef95d2f77cf(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(p0,t0,32);
    s.put(0,4,t1);
    s.retire();
}
void op_LEA_c1e6ad27b300e58d(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
    s.put(28,4,t0);
    s.retire();
}
void op_LEA_c20788113fe6c272(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    s.put(4,4,t0);
    s.retire();
}
void op_LEA_c2b3b4491c62bbda(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(12,4,t2);
    s.retire();
}
void op_LEA_c2bca1c86b08a68c(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    s.put(8,4,t1);
    s.retire();
}
void op_LEA_c2f7f60cb0e471b7(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
    s.put(4,4,t1);
    s.retire();
}
void op_LEA_c3158a5414158239(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    s.put(20,4,t0);
    s.retire();
}
void op_LEA_c33dac7f58e0e8ce(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(28,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(24,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(24,4,t2);
    s.retire();
}
void op_LEA_c38ca3bc6a366713(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(8,4,t2);
    s.retire();
}
void op_LEA_c390f8b7a9b342a2(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
    s.put(24,4,t1);
    s.retire();
}
void op_LEA_c399f5b08c240f42(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    s.put(20,4,t0);
    s.retire();
}
void op_LEA_c3c945c16ea6e8e5(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
    s.put(28,4,t0);
    s.retire();
}
void op_LEA_c42e76f0fd36538f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    s.put(4,4,t1);
    s.retire();
}
void op_LEA_c4741c271f62efcf(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    s.put(24,4,t1);
    s.retire();
}
void op_LEA_c4b25e5e9c0cf6f4(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    s.put(12,4,t0);
    s.retire();
}
void op_LEA_c4ea991647563972(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(28,4,t2);
    s.retire();
}
void op_LEA_c50dfbc0fb17e40f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    s.put(8,4,t0);
    s.retire();
}
void op_LEA_c57948a31ba1ac4a(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(8,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(8,4,t2);
    s.retire();
}
void op_LEA_c5a8974630caec65(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(4,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(4,4,t2);
    s.retire();
}
void op_LEA_c5b728be18d09643(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    s.put(20,4,t1);
    s.retire();
}
void op_LEA_c5b731e9b5a43ce9(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(28,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(4,4,t2);
    s.retire();
}
void op_LEA_c60375e0967319fc(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(20,4),t0,32);
    s.put(8,4,t1);
    s.retire();
}
void op_LEA_c62da560d32caa50(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    s.put(12,4,t0);
    s.retire();
}
void op_LEA_c66ba319044251b2(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(28,4,t2);
    s.retire();
}
void op_LEA_c6911ea4a1f4a756(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    s.put(24,4,t1);
    s.retire();
}
void op_LEA_c785faf3b9605242(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
    s.put(0,4,t1);
    s.retire();
}
void op_LEA_c7c0dd9ed5bd95ab(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(12,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(20,4,t2);
    s.retire();
}
void op_LEA_c8062f83c8fbc943(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    s.put(0,4,t1);
    s.retire();
}
void op_LEA_c93d4d0d42d33447(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(8,4),p0,32);
    s.put(4,4,t0);
    s.retire();
}
void op_LEA_c9c964af53ee50ba(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    s.put(24,4,t1);
    s.retire();
}
void op_LEA_c9e8fc9eda77259c(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(12,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(8,4,t2);
    s.retire();
}
void op_LEA_ca01bef749ad06d6(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    s.put(12,4,t0);
    s.retire();
}
void op_LEA_cae674a33b74526e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    s.put(24,4,t1);
    s.retire();
}
void op_LEA_cb81a3d3293ef8ae(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
    s.put(24,4,t0);
    s.retire();
}
void op_LEA_cbe149931f5b1dfa(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    s.put(4,4,t1);
    s.retire();
}
void op_LEA_cbfc31fd63e0a4b5(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(12,4),t0,32);
    s.put(0,4,t1);
    s.retire();
}
void op_LEA_cc945b1125a3fcec(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
    s.put(12,4,t1);
    s.retire();
}
void op_LEA_cc98cc57e48c2123(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(8,4,t2);
    s.retire();
}
void op_LEA_cc9bf01496867d9f(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    s.put(20,4,t1);
    s.retire();
}
void op_LEA_cd5bb98c20b52986(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    s.put(4,4,t1);
    s.retire();
}
void op_LEA_cd7ca4903d4ad98d(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(8,4),p0,32);
    s.put(0,4,t0);
    s.retire();
}
void op_LEA_cdb500556ddc82d0(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    s.put(20,4,t0);
    s.retire();
}
void op_LEA_cdf6023213d5e38f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    s.put(20,4,t1);
    s.retire();
}
void op_LEA_ce63caf70e4c400f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
    s.put(12,4,t0);
    s.retire();
}
void op_LEA_ce8e1f703103a3a8(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(24,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(4,4,t2);
    s.retire();
}
void op_LEA_cecfd678e4a5d38a(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(8,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(12,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(4,4,t2);
    s.retire();
}
void op_LEA_cf997155fdfdf977(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    s.put(20,4,t0);
    s.retire();
}
void op_LEA_cf9bc6f0a830d5d5(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(24,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(12,4,t2);
    s.retire();
}
void op_LEA_cfafc8fe6b97493d(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    s.put(4,4,t1);
    s.retire();
}
void op_MOVAPS_c119ccf320d6f10f(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.retire();
    m.xmm[6]=m.xmm[5];
}
void op_MOVAPS_c4774d1b4cbdf522(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.retire();
    m.xmm[5]=m.xmm[7];
}
void op_MOVAPS_c50083cb90510a4b(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.retire();
    m.xmm[3]=m.xmm[6];
}
void op_MOVAPS_c7ce0fff96b95b4c(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.retire();
    m.xmm[0]=m.xmm[7];
}
void op_MOVSB_c117c24e2e66d5c5(Client& m,u32 pc) {
    Step s(m,pc,1);
    single_move_string<1>(s);
    s.retire();
}
void op_MOVSS_c04d3dc69a30f32f(Client& m,u32 pc) {
    Step s(m,pc,4);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(s.reg(0,4),4)));
    s.retire();
    m.xmm[4]=loaded;
}
void op_MOVSS_c063008f07b9c95e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(add(p0,s.reg(0,4),32),mul(s.reg(28,4),p0,32),32),4)));
    s.retire();
    m.xmm[0]=loaded;
}
void op_MOVSS_c0c1cb9ce74ae3f0(Client& m,u32 pc) {
    Step s(m,pc,4);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(s.reg(0,4),4)));
    s.retire();
    m.xmm[2]=loaded;
}
void op_MOVSS_c1429a9f7f11ccc9(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(p0,4)));
    s.retire();
    m.xmm[7]=loaded;
}
void op_MOVSS_c1a6acec0ac5c8f7(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(s.reg(0,4),mul(s.reg(28,4),p0,32),32),4)));
    s.retire();
    m.xmm[0]=loaded;
}
void op_MOVSS_c1b7fac25414f0ed(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(s.reg(20,4),mul(s.reg(4,4),p0,32),32),4)));
    s.retire();
    m.xmm[2]=loaded;
}
void op_MOVSS_c27b0418f4a2ca77(Client& m,u32 pc) {
    Step s(m,pc,4);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(s.reg(4,4),4)));
    s.retire();
    m.xmm[5]=loaded;
}
void op_MOVSS_c312d2faf5b19e86(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    s.store(add(s.reg(0,4),p0,32),4,xmm_scalar(m.xmm[1],pc));
    s.retire();
}
void op_MOVSS_c4d9a5188ff30e2f(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,6);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(add(p0,s.reg(16,4),32),mul(s.reg(24,4),p1,32),32),4)));
    s.retire();
    m.xmm[0]=loaded;
}
void op_MOVSS_c5087d7b45cb518a(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(s.reg(24,4),p0,32),4)));
    s.retire();
    m.xmm[1]=loaded;
}
void op_MOVSS_c589938c36f7a678(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    s.store(add(s.reg(24,4),p0,32),4,xmm_scalar(m.xmm[0],pc));
    s.retire();
}
void op_MOVSS_c5fed20d85926a7f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(s.reg(0,4),p0,32),4)));
    s.retire();
    m.xmm[0]=loaded;
}
void op_MOVSS_c65d692c65bb0545(Client& m,u32 pc) {
    Step s(m,pc,4);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(s.reg(24,4),4)));
    s.retire();
    m.xmm[2]=loaded;
}
void op_MOVSS_c6ae6e0a55419468(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(p0,s.reg(16,4),32),4)));
    s.retire();
    m.xmm[6]=loaded;
}
void op_MOVSS_c76e482bc99b0f91(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(s.reg(8,4),mul(s.reg(12,4),p0,32),32),4)));
    s.retire();
    m.xmm[0]=loaded;
}
void op_MOVSS_c7913b10b6471f9d(Client& m,u32 pc) {
    Step s(m,pc,5);
    s.store(s.reg(20,4),4,xmm_scalar(m.xmm[0],pc));
    s.retire();
}
void op_MOVSS_c7ddc609badb7594(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(s.reg(24,4),p0,32),4)));
    s.retire();
    m.xmm[1]=loaded;
}
void op_MOVSS_c80de172b9d5af0a(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(s.reg(28,4),p0,32),4)));
    s.retire();
    m.xmm[1]=loaded;
}
void op_MOVSS_c80ead8e4e03490c(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(s.reg(12,4),p0,32),4)));
    s.retire();
    m.xmm[4]=loaded;
}
void op_MOVSS_c80f71751d8a36e0(Client& m,u32 pc) {
    Step s(m,pc,4);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(s.reg(12,4),4)));
    s.retire();
    m.xmm[7]=loaded;
}
void op_MOVSS_c8c671ea4a54133b(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    s.store(add(s.reg(12,4),mul(s.reg(8,4),p0,32),32),4,xmm_scalar(m.xmm[1],pc));
    s.retire();
}
void op_MOVSS_ca17cdcd0fba7f59(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    s.store(add(s.reg(28,4),p0,32),4,xmm_scalar(m.xmm[7],pc));
    s.retire();
}
void op_MOVSS_ca442ea2a4d9da3a(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,6);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(add(p0,s.reg(16,4),32),mul(s.reg(8,4),p1,32),32),4)));
    s.retire();
    m.xmm[0]=loaded;
}
void op_MOVSS_cae8e53bfef48b92(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    s.store(add(s.reg(20,4),mul(s.reg(0,4),p0,32),32),4,xmm_scalar(m.xmm[0],pc));
    s.retire();
}
void op_MOVSS_cb6f937608f54e81(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(p0,4)));
    s.retire();
    m.xmm[0]=loaded;
}
void op_MOVSS_cc18212a4b467251(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,6);
    s.store(add(add(p0,s.reg(16,4),32),mul(s.reg(0,4),p1,32),32),4,xmm_scalar(m.xmm[3],pc));
    s.retire();
}
void op_MOVSS_cc1d31bc6c9020b0(Client& m,u32 pc) {
    Step s(m,pc,4);
    s.store(s.reg(8,4),4,xmm_scalar(m.xmm[4],pc));
    s.retire();
}
void op_MOVSS_cc5a00662e308729(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(s.reg(0,4),p0,32),4)));
    s.retire();
    m.xmm[4]=loaded;
}
void op_MOVSS_ccada6275d6c7548(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    s.store(add(s.reg(8,4),mul(s.reg(4,4),p0,32),32),4,xmm_scalar(m.xmm[0],pc));
    s.retire();
}
void op_MOVSS_cdd130eac130f267(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(s.reg(4,4),mul(s.reg(28,4),p0,32),32),4)));
    s.retire();
    m.xmm[1]=loaded;
}
void op_MOVSS_cde05a2ab03beee4(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(s.reg(0,4),mul(s.reg(20,4),p0,32),32),4)));
    s.retire();
    m.xmm[6]=loaded;
}
void op_MOVSS_ce1ad1c75d48180c(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    s.store(add(s.reg(12,4),mul(s.reg(28,4),p0,32),32),4,xmm_scalar(m.xmm[0],pc));
    s.retire();
}
void op_MOVSS_ceeea748ff24c148(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,6);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(add(p0,s.reg(16,4),32),mul(s.reg(28,4),p1,32),32),4)));
    s.retire();
    m.xmm[1]=loaded;
}
void op_MOVSS_cf2db4cfa4600169(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(s.reg(0,4),p0,32),4)));
    s.retire();
    m.xmm[5]=loaded;
}
void op_MOVSS_cfcf8ce842306580(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,6);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(add(p0,s.reg(24,4),32),mul(s.reg(12,4),p1,32),32),4)));
    s.retire();
    m.xmm[4]=loaded;
}
void op_MOVSS_cfd6487f209dcc4f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(p0,s.reg(16,4),32),4)));
    s.retire();
    m.xmm[1]=loaded;
}
void op_MOVSW_c035d14f506df5a4(Client& m,u32 pc) {
    Step s(m,pc,2);
    single_move_string<2>(s);
    s.retire();
}
void op_MOVSX_c0df606094f03e85(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(12,4),1);
    s.put(8,4,sext(t0,8,32));
    s.retire();
}
void op_MOVSX_c242ae599357056d(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.put(0,4,sext(s.reg(4,1),8,32));
    s.retire();
}
void op_MOVSX_c2e4155b80fd4a45(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,2);
    s.put(20,4,sext(t1,16,32));
    s.retire();
}
void op_MOVSX_c33a8f8698cdc1c7(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(0,4,sext(t1,8,32));
    s.retire();
}
void op_MOVSX_c34dd6dc9ccd6453(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.put(0,4,sext(s.reg(0,2),16,32));
    s.retire();
}
void op_MOVSX_c8c1df9bcd9527f2(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.put(0,4,sext(s.reg(4,2),16,32));
    s.retire();
}
void op_MOVSX_c913fcb479be7ff2(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.put(0,4,sext(s.reg(8,2),16,32));
    s.retire();
}
void op_MOVSX_cb75cc84d67d8493(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(24,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,2);
    s.put(28,4,sext(t3,16,32));
    s.retire();
}
void op_MOVSX_cb92c7c1b65de0fc(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,1);
    s.put(0,4,sext(t3,8,32));
    s.retire();
}
void op_MOVSX_ce11d8ac86f81edf(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(12,4),1);
    s.put(20,4,sext(t0,8,32));
    s.retire();
}
void op_MOVZX_c0496ae999d09371(Client& m,u32 pc) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=s.load(s.reg(4,4),1);
    s.put(12,2,zext(t0,8,16));
    s.retire();
}
void op_MOVZX_c0862457c2922fb7(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(12,4),2);
    s.put(4,4,zext(t0,16,32));
    s.retire();
}
void op_MOVZX_c0ba0cb3e8ac2f04(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.load(t0,2);
    s.put(8,4,zext(t1,16,32));
    s.retire();
}
void op_MOVZX_c0ece1d232fff14e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,2);
    s.put(12,4,zext(t1,16,32));
    s.retire();
}
void op_MOVZX_c1148f9cc9b43cc1(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(0,4),2);
    s.put(4,4,zext(t0,16,32));
    s.retire();
}
void op_MOVZX_c1605c9cfbbad713(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(0,4),1);
    s.put(24,4,zext(t0,8,32));
    s.retire();
}
void op_MOVZX_c22c050eecb1e71e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,1);
    s.put(12,4,zext(t2,8,32));
    s.retire();
}
void op_MOVZX_c29305beb3b8bf6e(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(28,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,2);
    s.put(4,4,zext(t3,16,32));
    s.retire();
}
void op_MOVZX_c373ddd9b1f6dc5a(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(0,4,zext(t1,8,32));
    s.retire();
}
void op_MOVZX_c4c5674f166570b1(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(8,4),1);
    s.put(8,4,zext(t0,8,32));
    s.retire();
}
void op_MOVZX_c5093e534513ab23(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(28,4,zext(t1,8,32));
    s.retire();
}
void op_MOVZX_c5151aea01c7d9bf(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(4,4,zext(t1,8,32));
    s.retire();
}
void op_MOVZX_c5b80386b24d0d58(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(24,4),2);
    s.put(24,4,zext(t0,16,32));
    s.retire();
}
void op_MOVZX_c5ba5e96f3ad89e5(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.load(t0,2);
    s.put(0,4,zext(t1,16,32));
    s.retire();
}
void op_MOVZX_c68aae704858b38e(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(12,4),1);
    s.put(0,4,zext(t0,8,32));
    s.retire();
}
void op_MOVZX_c6b0496ae6b6a5f2(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(24,4),1);
    s.put(12,4,zext(t0,8,32));
    s.retire();
}
void op_MOVZX_c6c7cdd43268dc15(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(28,4),1);
    s.put(8,4,zext(t0,8,32));
    s.retire();
}
void op_MOVZX_c771d6da592ac63f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(12,4,zext(t1,8,32));
    s.retire();
}
void op_MOVZX_c803d6c979b1b151(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.put(8,4,zext(s.reg(13,1),8,32));
    s.retire();
}
void op_MOVZX_c819ef0f66d531a3(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,2);
    s.put(12,4,zext(t2,16,32));
    s.retire();
}
void op_MOVZX_c88882d5b852988d(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.put(12,4,zext(s.reg(8,2),16,32));
    s.retire();
}
void op_MOVZX_c8a76cb166589647(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.put(4,4,zext(s.reg(0,2),16,32));
    s.retire();
}
void op_MOVZX_ca0d11ca00ba7719(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,2);
    s.put(4,4,zext(t2,16,32));
    s.retire();
}
void op_MOVZX_cc0589cfb77af081(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.put(12,4,zext(s.reg(1,1),8,32));
    s.retire();
}
void op_MOVZX_ccb0bddfe323e54c(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,2);
    s.put(0,4,zext(t2,16,32));
    s.retire();
}
void op_MOVZX_cd249356ecc94ef0(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,2);
    s.put(0,4,zext(t1,16,32));
    s.retire();
}
void op_MOVZX_ce2c532dd0abcbcf(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(8,4),1);
    s.put(0,4,zext(t0,8,32));
    s.retire();
}
void op_MOVZX_ce9f090804947e25(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.put(0,4,zext(s.reg(28,2),16,32));
    s.retire();
}
void op_MOVZX_cfbb38eafc76e43a(Client& m,u32 pc) {
    Step s(m,pc,4);
    s.put(8,2,zext(s.reg(1,1),8,16));
    s.retire();
}
void op_MOVZX_cfc1c4599351441c(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.put(8,4,zext(s.reg(1,1),8,32));
    s.retire();
}
void op_MOV_c00beda1ef1cc889(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(4,1);
    s.store(t0,1,t1);
    s.retire();
}
void op_MOV_c01d7a2b9ae37306(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(4,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(24,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.reg(0,2);
    s.store(t2,2,t3);
    s.retire();
}
void op_MOV_c052f7e368294647(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(0,4,t2);
    s.retire();
}
void op_MOV_c06c291ceeb25a29(Client& m,u32 pc) {
    Step s(m,pc,2);
    s.put(4,4,s.reg(0,4));
    s.retire();
}
void op_MOV_c0733b1379fa519f(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(4,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(28,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(0,4,t3);
    s.retire();
}
void op_MOV_c0c06d68cc91e6a6(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(24,4,t2);
    s.retire();
}
void op_MOV_c0cb1752509ac5d3(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    [[maybe_unused]] const Word t2=p1;
    s.store(t1,4,t2);
    s.retire();
}
void op_MOV_c0d03af67d5b702a(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(4,4,t2);
    s.retire();
}
void op_MOV_c0d3c46ff9816fca(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(24,4,t2);
    s.retire();
}
void op_MOV_c105f5af171a0cb8(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(12,4),t0,32);
    [[maybe_unused]] const Word t2=p1;
    s.store(t1,1,t2);
    s.retire();
}
void op_MOV_c10e8d003e762b09(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    s.store(p0,2,s.reg(0,2));
    s.retire();
}
void op_MOV_c113d64bec075db3(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    s.put(12,1,s.load(p0,1));
    s.retire();
}
void op_MOV_c1432c96af89f14b(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(12,1,t1);
    s.retire();
}
void op_MOV_c151dff3ce99c28f(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    [[maybe_unused]] const Word t2=s.reg(8,4);
    s.store(t1,4,t2);
    s.retire();
}
void op_MOV_c15a48fe661f6bff(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(4,1,t1);
    s.retire();
}
void op_MOV_c1cddf1ba9921437(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(12,4);
    s.store(t0,4,t1);
    s.retire();
}
void op_MOV_c1cffcf3b6d3a938(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(9,1,t1);
    s.retire();
}
void op_MOV_c1e3757a356c3fe9(Client& m,u32 pc) {
    Step s(m,pc,2);
    s.put(24,4,s.reg(4,4));
    s.retire();
}
void op_MOV_c1f007d5d7bc3fb5(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,8);
    [[maybe_unused]] const Word t0=add(p0,s.reg(12,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=p2;
    s.store(t2,4,t3);
    s.retire();
}
void op_MOV_c234c9301c924df8(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.load(t0,2);
    s.put(4,2,t1);
    s.retire();
}
void op_MOV_c23749691d3d4c17(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(20,4,t1);
    s.retire();
}
void op_MOV_c23f280fb5f43fea(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,1);
    s.put(1,1,t2);
    s.retire();
}
void op_MOV_c243555d0baabad9(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(28,4,t2);
    s.retire();
}
void op_MOV_c279e82b8ee83eca(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(16,4);
    s.store(t0,4,t1);
    s.retire();
}
void op_MOV_c2a7f527a5a3cda2(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    s.put(0,4,s.load(p0,4));
    s.retire();
}
void op_MOV_c2c52d01a87dce36(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,2);
    s.put(4,2,t2);
    s.retire();
}
void op_MOV_c2fff80eebafbc6b(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(20,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(12,4);
    s.store(t1,4,t2);
    s.retire();
}
void op_MOV_c3594cfad9059fbd(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(12,1,t1);
    s.retire();
}
void op_MOV_c36c9fdef42fd82f(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(24,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(0,4,t3);
    s.retire();
}
void op_MOV_c3910d0ec0dd2ddd(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(0,4);
    s.store(t1,4,t2);
    s.retire();
}
void op_MOV_c39e3e629e6bf038(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(12,1);
    s.store(t1,1,t2);
    s.retire();
}
void op_MOV_c3abd2f51badd304(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(24,4),1);
    s.put(0,1,t0);
    s.retire();
}
void op_MOV_c3b73c3084cdb0bc(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(20,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.reg(0,4);
    s.store(t2,4,t3);
    s.retire();
}
void op_MOV_c3c61c2a4f4f3bce(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(0,4,t1);
    s.retire();
}
void op_MOV_c3eef87c41ea04a2(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(12,4,t1);
    s.retire();
}
void op_MOV_c40f94960217bf7a(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(12,4,t2);
    s.retire();
}
void op_MOV_c4103f113a7ed468(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(12,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(24,4,t2);
    s.retire();
}
void op_MOV_c4218368a8890b96(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=p1;
    s.store(t0,4,t1);
    s.retire();
}
void op_MOV_c44e57ed66fe62b2(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(0,4,t1);
    s.retire();
}
void op_MOV_c4b8ae0830936a79(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(28,4),4);
    s.put(28,4,t0);
    s.retire();
}
void op_MOV_c4bf360a5be7c9f7(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(0,1);
    s.store(t0,1,t1);
    s.retire();
}
void op_MOV_c4ca0b97e8ee7b28(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(4,1);
    s.store(t0,1,t1);
    s.retire();
}
void op_MOV_c4e17592cf35a77e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
    [[maybe_unused]] const Word t2=p0;
    s.store(t1,1,t2);
    s.retire();
}
void op_MOV_c4f1e3d27f12587e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(12,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(0,4);
    s.store(t1,4,t2);
    s.retire();
}
void op_MOV_c4fc96cd66c29fd3(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(8,4);
    s.store(t0,4,t1);
    s.retire();
}
void op_MOV_c55b2c7980d239b8(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(12,1,t1);
    s.retire();
}
void op_MOV_c5d78dd0e28d100f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(12,4);
    s.store(t1,4,t2);
    s.retire();
}
void op_MOV_c61c5675f6a3aef0(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(1,1,t1);
    s.retire();
}
void op_MOV_c628d8f9a98c7738(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    [[maybe_unused]] const Word t2=p1;
    s.store(t1,4,t2);
    s.retire();
}
void op_MOV_c653c60b547e5f91(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.reg(4,2);
    s.store(t0,2,t1);
    s.retire();
}
void op_MOV_c672700c3e2cd9ef(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,1);
    s.put(8,1,t2);
    s.retire();
}
void op_MOV_c6799e2995a0dafa(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.put(4,4,tls_block(s,pc,s.reg(4,4),s.reg(8,4)));
    s.retire();
}
void op_MOV_c6ac91af59c8305e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(5,1);
    s.store(t1,1,t2);
    s.retire();
}
void op_MOV_c718fa45b6fe03a6(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(24,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.reg(0,4);
    s.store(t2,4,t3);
    s.retire();
}
void op_MOV_c7368957aadf5b86(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.reg(0,4);
    s.store(s.reg(16,4),4,t0);
    s.retire();
}
void op_MOV_c74db8e5db0e4bf8(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(4,1);
    s.store(t1,1,t2);
    s.retire();
}
void op_MOV_c763a298bddd98b0(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(28,4);
    s.store(t1,4,t2);
    s.retire();
}
void op_MOV_c77b1eb5ab03817e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(8,1,t1);
    s.retire();
}
void op_MOV_c77db5a475d2c1f9(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(20,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(4,4,t2);
    s.retire();
}
void op_MOV_c7d45e04f1b77e88(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(20,4,t2);
    s.retire();
}
void op_MOV_c805e7cf25e5209f(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(20,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(0,4,t3);
    s.retire();
}
void op_MOV_c83e06032c58640f(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,8);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=p1;
    s.store(t0,4,t1);
    s.retire();
}
void op_MOV_c8612b5792a1e067(Client& m,u32 pc) {
    Step s(m,pc,6);
    s.put(8,4,tls_index(s,pc));
    s.retire();
}
void op_MOV_c86a5e03fc2461a3(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.reg(20,4);
    s.store(t2,4,t3);
    s.retire();
}
void op_MOV_c87602c393c28f89(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    [[maybe_unused]] const Word t2=s.reg(8,4);
    s.store(t1,4,t2);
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
void op_MOV_c8f93ddba4bb1c71(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(0,1);
    s.store(t0,1,t1);
    s.retire();
}
void op_MOV_c90d1331c4fde579(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(8,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(28,4,t3);
    s.retire();
}
void op_MOV_c90e89147843fcd4(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(0,1);
    s.store(t0,1,t1);
    s.retire();
}
void op_MOV_c913413ec7146472(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(28,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=p2;
    s.store(t2,1,t3);
    s.retire();
}
void op_MOV_c924a07e155dad9d(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.reg(8,2);
    s.store(t2,2,t3);
    s.retire();
}
void op_MOV_c92a6f9ecefec048(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(24,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(20,4,t3);
    s.retire();
}
void op_MOV_c93499e91840e7bb(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(4,1);
    s.store(t0,1,t1);
    s.retire();
}
void op_MOV_c93cd09cac6b1247(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(8,2);
    s.store(t1,2,t2);
    s.retire();
}
void op_MOV_c955567167e4ba56(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(0,2);
    s.store(t0,2,t1);
    s.retire();
}
void op_MOV_c955ec04599deff4(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(12,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(0,4,t3);
    s.retire();
}
void op_MOV_c9612f07f94b25ef(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(4,4);
    s.store(s.reg(8,4),4,t0);
    s.retire();
}
void op_MOV_c989985ae583bfa6(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(28,4),4);
    s.put(20,4,t0);
    s.retire();
}
void op_MOV_c98caae454454302(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    [[maybe_unused]] const Word t2=p0;
    s.store(t1,1,t2);
    s.retire();
}
void op_MOV_c98ecbd8686e0e29(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(24,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.reg(0,4);
    s.store(t2,4,t3);
    s.retire();
}
void op_MOV_c9952b65dbfd36c4(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(12,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(0,4,t2);
    s.retire();
}
void op_MOV_c9ad7d51c4a8d5ac(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(24,4,t3);
    s.retire();
}
void op_MOV_c9e8d4ad3d5eb2bf(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(4,4);
    s.store(t1,4,t2);
    s.retire();
}
void op_MOV_c9f58e0c96257130(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(4,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.reg(0,4);
    s.store(t2,4,t3);
    s.retire();
}
void op_MOV_ca5a751be159f4dd(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(28,4,t2);
    s.retire();
}
void op_MOV_ca751fad8c3b7f97(Client& m,u32 pc,Word p0) {
    Step s(m,pc,2);
    s.put(8,1,p0);
    s.retire();
}
void op_MOV_ca754ee2cb08f945(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(0,4,t3);
    s.retire();
}
void op_MOV_ca7bdfd34a0383e5(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.reg(28,2);
    s.store(s.reg(0,4),2,t0);
    s.retire();
}
void op_MOV_ca89158952cbce74(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(28,4,t3);
    s.retire();
}
void op_MOV_ca9fa572efde5612(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(12,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(28,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(24,4,t3);
    s.retire();
}
void op_MOV_caad5e5e9785bb89(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(20,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(8,4,t2);
    s.retire();
}
void op_MOV_cac1c75513e9a6d4(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(12,1);
    s.store(t1,1,t2);
    s.retire();
}
void op_MOV_cae99e29876776ff(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(20,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(0,4,t3);
    s.retire();
}
void op_MOV_cb2d794c7594ea3c(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(28,2);
    s.store(t0,2,t1);
    s.retire();
}
void op_MOV_cb31fc23f65a3a3c(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(8,4,t1);
    s.retire();
}
void op_MOV_cb34c66e93b28c80(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    s.store(p0,4,s.reg(20,4));
    s.retire();
}
void op_MOV_cb44adac1f0b3fd4(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(8,1);
    s.store(s.reg(12,4),1,t0);
    s.retire();
}
void op_MOV_cb9366774fb013d8(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(28,4,t2);
    s.retire();
}
void op_MOV_cb9c3a2d3090a314(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=p1;
    s.store(t0,4,t1);
    s.retire();
}
void op_MOV_cbb8ddffccea3413(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(4,4);
    s.store(t0,4,t1);
    s.retire();
}
void op_MOV_cbde1fadfebf2ebb(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(4,1,t1);
    s.retire();
}
void op_MOV_cc95eef52e71f695(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(12,1,t1);
    s.retire();
}
void op_MOV_cca93f2c55bb566d(Client& m,u32 pc) {
    Step s(m,pc,2);
    s.put(8,4,s.reg(24,4));
    s.retire();
}
void op_MOV_ccf78dc76f5efe82(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(24,4,t2);
    s.retire();
}
void op_MOV_cd18ccdb34e6f349(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(0,4);
    s.store(t1,4,t2);
    s.retire();
}
void op_MOV_cdc90dad48f01c54(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,8);
    [[maybe_unused]] const Word t0=add(p0,s.reg(24,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=p2;
    s.store(t2,4,t3);
    s.retire();
}
void op_MOV_cdfd78a3c3e6551f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(12,4,t2);
    s.retire();
}
void op_MOV_ce4377ef9f4ea970(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(24,4,t2);
    s.retire();
}
void op_MOV_ce468df61f721758(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(20,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(0,2);
    s.store(t1,2,t2);
    s.retire();
}
void op_MOV_ce598320b02dea48(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(24,4);
    s.store(t0,4,t1);
    s.retire();
}
void op_MOV_ce623611be371c8f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(4,4);
    s.store(t1,4,t2);
    s.retire();
}
void op_MOV_ce6d646df9ea6ee9(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=p0;
    s.store(s.reg(20,4),1,t0);
    s.retire();
}
void op_MOV_ce7e854176d93d6f(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=p1;
    s.store(t0,1,t1);
    s.retire();
}
void op_MOV_cea76863a7361804(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(28,4,t1);
    s.retire();
}
void op_MOV_cee11dfcfe7737fc(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(8,4),1);
    s.put(8,1,t0);
    s.retire();
}
void op_MOV_cf346cd68f05fee2(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(4,1);
    s.store(t0,1,t1);
    s.retire();
}
void op_MOV_cf58125db5611eb2(Client& m,u32 pc,Word p0) {
    Step s(m,pc,2);
    s.put(0,1,p0);
    s.retire();
}
void op_MOV_cf67252d7caca7eb(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(12,1);
    s.store(t0,1,t1);
    s.retire();
}
void op_MOV_cf784ecd654c77be(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(12,1);
    s.store(t1,1,t2);
    s.retire();
}
void op_MOV_cf7dfa4f38e7130d(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(12,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(4,4,t3);
    s.retire();
}
void op_MOV_cf8460a22073dc32(Client& m,u32 pc) {
    Step s(m,pc,2);
    s.put(4,1,s.reg(1,1));
    s.retire();
}
void op_MOV_cf8ea94c18aef12d(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
    [[maybe_unused]] const Word t2=p1;
    s.store(t1,4,t2);
    s.retire();
}
void op_MOV_cfe3c5b281d71c3a(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    [[maybe_unused]] const Word t2=s.reg(28,4);
    s.store(t1,4,t2);
    s.retire();
}
void op_MOV_cfea8e884244a13b(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,1);
    s.put(12,1,t2);
    s.retire();
}
void op_MULPS_cfe3750303c5462f(Client& m,u32 pc) {
    Step s(m,pc,3);
    packed_math::reg(m,s,pc,packed_math::Op::mul,0,1);
}
void op_MULSS_c170ee31c75a8aa3(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::mul,7,3);
}
void op_MULSS_c3f5485f98355274(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    sse32::mem(m,s,pc,sse32::Op::mul,1,u32(p0+s.reg(0,4)));
}
void op_MULSS_c506753e484658de(Client& m,u32 pc,Word p0) {
    Step s(m,pc,9);
    sse32::mem(m,s,pc,sse32::Op::mul,0,u32(p0+s.reg(16,4)+s.reg(12,4)*1));
}
void op_MULSS_c5c207271d93a89e(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::mul,4,7);
}
void op_MULSS_c6f19b2953220901(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    sse32::mem(m,s,pc,sse32::Op::mul,1,u32(p0+s.reg(8,4)));
}
void op_MULSS_c813743bc85f46cb(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    sse32::mem(m,s,pc,sse32::Op::mul,1,u32(p0+s.reg(24,4)));
}
void op_MULSS_ce2842236a26282c(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::mul,0,1);
}
void op_MULSS_cf7c6c3ffdfc43f5(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    sse32::mem(m,s,pc,sse32::Op::mul,2,u32(p0+s.reg(24,4)));
}
void op_MULSS_cfa082463829d927(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::mul,0,3);
}
void op_MUL_c4f899c17f7227b0(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    whole::wide_integer<whole::Wide::mul>(s,s.load(u32(s.reg(20,4)+p0),4),pc);
    s.retire();
}
void op_OR_c1447ce4df2c3781(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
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
void op_OR_c31b3e277af98b35(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    [[maybe_unused]] const Word t2=s.load(s.reg(8,4),4);
    s.put(4,4,bit_or(s.reg(4,4),t2,32));
    s.set_flag(519,sless(s.reg(4,4),p0,32));
    s.set_flag(518,equal(s.reg(4,4),p0,32));
    [[maybe_unused]] const Word t6=bit_and(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t7=popcount(t6,32);
    [[maybe_unused]] const Word t8=bit_and(t7,p2,8);
    s.set_flag(514,equal(t8,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_OR_c69c7c156c0d6970(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(20,4,bit_or(s.reg(20,4),s.reg(28,4),32));
    s.set_flag(519,sless(s.reg(20,4),p0,32));
    s.set_flag(518,equal(s.reg(20,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_OR_c843b9e4de36f239(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(4,1,bit_or(s.reg(4,1),s.reg(8,1),8));
    s.set_flag(519,sless(s.reg(4,1),p0,8));
    s.set_flag(518,equal(s.reg(4,1),p0,8));
    [[maybe_unused]] const Word t5=bit_and(s.reg(4,1),p1,8);
    [[maybe_unused]] const Word t6=popcount(t5,8);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_OR_cb95f895a1e74664(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    s.set_flag(512,p1);
    s.set_flag(523,p1);
    [[maybe_unused]] const Word t3=s.load(t0,4);
    s.put(4,4,bit_or(s.reg(4,4),t3,32));
    s.set_flag(519,sless(s.reg(4,4),p1,32));
    s.set_flag(518,equal(s.reg(4,4),p1,32));
    [[maybe_unused]] const Word t7=bit_and(s.reg(4,4),p2,32);
    [[maybe_unused]] const Word t8=popcount(t7,32);
    [[maybe_unused]] const Word t9=bit_and(t8,p3,8);
    s.set_flag(514,equal(t9,p1,8));
    s.invalidate(516);
    s.retire();
}
void op_OR_cd6b708331c88dc3(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(0,1,bit_or(s.reg(0,1),p1,8));
    s.set_flag(519,sless(s.reg(0,1),p0,8));
    s.set_flag(518,equal(s.reg(0,1),p0,8));
    [[maybe_unused]] const Word t5=bit_and(s.reg(0,1),p2,8);
    [[maybe_unused]] const Word t6=popcount(t5,8);
    [[maybe_unused]] const Word t7=bit_and(t6,p1,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_OR_cd949be5ce5bbe62(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4,Word p5) {
    Step s(m,pc,8);
    [[maybe_unused]] const Word t0=add(p0,s.reg(12,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.set_flag(512,p2);
    s.set_flag(523,p2);
    [[maybe_unused]] const Word t5=s.load(t2,4);
    [[maybe_unused]] const Word t6=bit_or(t5,p3,32);
    s.store(t2,4,t6);
    [[maybe_unused]] const Word t8=s.load(t2,4);
    s.set_flag(519,sless(t8,p2,32));
    s.set_flag(518,equal(t8,p2,32));
    [[maybe_unused]] const Word t11=bit_and(t8,p4,32);
    [[maybe_unused]] const Word t12=popcount(t11,32);
    [[maybe_unused]] const Word t13=bit_and(t12,p5,8);
    s.set_flag(514,equal(t13,p2,8));
    s.invalidate(516);
    s.retire();
}
void op_OR_ced7ee8813831afb(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(20,4,bit_or(s.reg(20,4),p1,32));
    s.set_flag(519,sless(s.reg(20,4),p0,32));
    s.set_flag(518,equal(s.reg(20,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(20,4),p2,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p1,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_OR_cf29da5c59e54cfb(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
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
void op_POP_c9591e7b2ab3b66e(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,1);
    [[maybe_unused]] const Word t0=p0;
    [[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
    s.put(16,4,add(s.reg(16,4),p1,32));
    s.put(20,4,t1);
    s.retire();
}
void op_PUSH_c15229b6a5cb3bd6(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    [[maybe_unused]] const Word t2=t1;
    s.put(16,4,sub(s.reg(16,4),p1,32));
    s.store(s.reg(16,4),4,t2);
    s.retire();
}
void op_RCR_c18f468db4200ad4(Client& m,u32 pc,Word p0) {
    Step s(m,pc,2);
    whole::rcr_reg<4>(s,4,p0);
    s.retire();
}
void op_RCR_c1aefe425e214540(Client& m,u32 pc,Word p0) {
    Step s(m,pc,2);
    whole::rcr_reg<4>(s,0,p0);
    s.retire();
}
void op_ROL_c8ef6f01fa8e0149(Client& m,u32 pc,Word p0) {
    Step s(m,pc,2);
    rotate_reg<Rotate::left,4>(s,20,p0);
    s.retire();
}
void op_SAR_c14ba3364fa7b1f4(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=bit_and(p0,p1,32);
    [[maybe_unused]] const Word t1=s.reg(12,1);
    s.put(12,1,sar(s.reg(12,1),t0,8));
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
    [[maybe_unused]] const Word t22=sless(s.reg(12,1),p2,8);
    [[maybe_unused]] const Word t23=bool_negate(t21);
    [[maybe_unused]] const Word t24=bit_and(t23,s.prior_flag(519),8);
    [[maybe_unused]] const Word t25=bit_and(t21,t22,8);
    s.set_flag(519,bit_or(t24,t25,8));
    [[maybe_unused]] const Word t27=equal(s.reg(12,1),p2,8);
    [[maybe_unused]] const Word t28=bool_negate(t21);
    [[maybe_unused]] const Word t29=bit_and(t28,s.prior_flag(518),8);
    [[maybe_unused]] const Word t30=bit_and(t21,t27,8);
    s.set_flag(518,bit_or(t29,t30,8));
    [[maybe_unused]] const Word t32=bit_and(s.reg(12,1),p4,8);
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
void op_SAR_c5b8ae7ff62f248a(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=bit_and(p0,p1,32);
    [[maybe_unused]] const Word t1=s.reg(12,4);
    s.put(12,4,sar(s.reg(12,4),t0,32));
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
    [[maybe_unused]] const Word t22=sless(s.reg(12,4),p2,32);
    [[maybe_unused]] const Word t23=bool_negate(t21);
    [[maybe_unused]] const Word t24=bit_and(t23,s.prior_flag(519),8);
    [[maybe_unused]] const Word t25=bit_and(t21,t22,8);
    s.set_flag(519,bit_or(t24,t25,8));
    [[maybe_unused]] const Word t27=equal(s.reg(12,4),p2,32);
    [[maybe_unused]] const Word t28=bool_negate(t21);
    [[maybe_unused]] const Word t29=bit_and(t28,s.prior_flag(518),8);
    [[maybe_unused]] const Word t30=bit_and(t21,t27,8);
    s.set_flag(518,bit_or(t29,t30,8));
    [[maybe_unused]] const Word t32=bit_and(s.reg(12,4),p4,32);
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
void op_SAR_cf844c24b6e32029(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=bit_and(s.reg(12,4),p0,32);
    s.set_flag(512,not_equal(t0,p1,32));
    s.set_flag(523,p1);
    s.put(12,4,sar(s.reg(12,4),p0,32));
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
void op_SBB_c34486d61b50114a(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    carry_reg<Carry::subtract,4>(s,8,s.load(u32(s.reg(28,4)+p0),4));
    s.retire();
}
void op_SBB_c7d73d119f74868a(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    carry_reg<Carry::subtract,4>(s,0,s.load(u32(s.reg(16,4)+p0),4));
    s.retire();
}
void op_SETA_c7dbc3aff1fa3df6(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
    [[maybe_unused]] const Word t1=bool_negate(t0);
    s.put(0,1,t1);
    s.retire();
}
void op_SETLE_c6a4e0edbcfb7f77(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
    [[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
    s.put(0,1,t1);
    s.retire();
}
void op_SETL_cdeaf8b6703dbad4(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
    s.put(12,1,t0);
    s.retire();
}
void op_SETNZ_c09e15c47b3935dd(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=bool_negate(s.flag(518));
    s.put(12,1,t0);
    s.retire();
}
void op_SHRD_cb6eac7d9795a319(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    double_shift_reg<DoubleShift::right>(s,8,28,p0);
    s.retire();
}
void op_SHR_c20645c60edfbe5f(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=bit_and(p0,p1,32);
    [[maybe_unused]] const Word t1=s.reg(12,4);
    s.put(12,4,shr(s.reg(12,4),t0,32));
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
void op_SHR_c9abd63e2e57a9fe(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=bit_and(p0,p0,32);
    [[maybe_unused]] const Word t1=s.reg(28,4);
    s.put(28,4,shr(s.reg(28,4),t0,32));
    [[maybe_unused]] const Word t3=equal(t0,p1,32);
    [[maybe_unused]] const Word t4=sub(t0,p2,32);
    [[maybe_unused]] const Word t5=shr(t1,t4,32);
    [[maybe_unused]] const Word t6=bit_and(t5,p2,32);
    [[maybe_unused]] const Word t7=not_equal(t6,p1,32);
    [[maybe_unused]] const Word t8=t3;
    [[maybe_unused]] const Word t9=mul(t8,s.prior_flag(512),8);
    [[maybe_unused]] const Word t10=bool_negate(t3);
    [[maybe_unused]] const Word t11=t10;
    [[maybe_unused]] const Word t12=mul(t11,t7,8);
    s.set_flag(512,bit_or(t9,t12,8));
    [[maybe_unused]] const Word t14=equal(t0,p2,32);
    [[maybe_unused]] const Word t15=sless(t1,p1,32);
    [[maybe_unused]] const Word t16=t14;
    [[maybe_unused]] const Word t17=mul(t16,p1,8);
    [[maybe_unused]] const Word t18=bool_negate(t14);
    [[maybe_unused]] const Word t19=t18;
    [[maybe_unused]] const Word t20=mul(t19,t15,8);
    s.set_flag(523,bit_or(t17,t20,8));
    [[maybe_unused]] const Word t22=not_equal(t0,p1,32);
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
void op_SUBSS_c1b70fcd17ad1a86(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    sse32::mem(m,s,pc,sse32::Op::sub,7,u32(p0+s.reg(24,4)));
}
void op_SUBSS_c49200fe04d7c99a(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    sse32::mem(m,s,pc,sse32::Op::sub,0,u32(p0+s.reg(24,4)));
}
void op_SUBSS_c5c044ad5768e3a2(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    sse32::mem(m,s,pc,sse32::Op::sub,0,u32(p0+s.reg(4,4)));
}
void op_SUBSS_c6a0868e7cda785e(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::sub,5,7);
}
void op_SUBSS_c6f6db279d55bf2c(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    sse32::mem(m,s,pc,sse32::Op::sub,1,u32(p0+s.reg(28,4)));
}
void op_SUBSS_c866f017e9f9e090(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    sse32::mem(m,s,pc,sse32::Op::sub,3,u32(p0));
}
void op_SUBSS_ca9317cfcee546d9(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    sse32::mem(m,s,pc,sse32::Op::sub,0,u32(p0+s.reg(20,4)));
}
void op_SUBSS_cfea55fbb4d67a93(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    sse32::mem(m,s,pc,sse32::Op::sub,4,u32(p0+s.reg(24,4)));
}
void op_SUB_c39490a16e1c5073(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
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
void op_SUB_c414ac4b8395f84a(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(8,4),p0,32);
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
void op_SUB_c4762c0d2d433746(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,less(s.reg(4,4),s.reg(12,4),32));
    s.set_flag(516,((s.reg(4,4)^s.reg(12,4)^(s.reg(4,4)-s.reg(12,4)))>>4)&1);
    s.set_flag(523,sborrow(s.reg(4,4),s.reg(12,4),32));
    s.put(4,4,sub(s.reg(4,4),s.reg(12,4),32));
    s.set_flag(519,sless(s.reg(4,4),p0,32));
    s.set_flag(518,equal(s.reg(4,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.retire();
}
void op_SUB_c5ada59c8e5b1d41(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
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
void op_SUB_c5e6ba31e221d4fd(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(4,4),2);
    s.set_flag(512,less(s.reg(12,2),t0,16));
    s.set_flag(516,((s.reg(12,2)^t0^(s.reg(12,2)-t0))>>4)&1);
    s.set_flag(523,sborrow(s.reg(12,2),t0,16));
    s.put(12,2,sub(s.reg(12,2),t0,16));
    s.set_flag(519,sless(s.reg(12,2),p0,16));
    s.set_flag(518,equal(s.reg(12,2),p0,16));
    [[maybe_unused]] const Word t6=bit_and(s.reg(12,2),p1,16);
    [[maybe_unused]] const Word t7=popcount(t6,16);
    [[maybe_unused]] const Word t8=bit_and(t7,p2,8);
    s.set_flag(514,equal(t8,p0,8));
    s.retire();
}
void op_SUB_c657ac13167cdbfe(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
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
void op_SUB_c94fec022808cc9f(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
    s.set_flag(512,less(t0,s.reg(0,4),32));
    s.set_flag(516,((t0^s.reg(0,4)^(t0-s.reg(0,4)))>>4)&1);
    s.set_flag(523,sborrow(t0,s.reg(0,4),32));
    [[maybe_unused]] const Word t3=sub(t0,s.reg(0,4),32);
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
void op_SUB_cecf898961581849(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,less(s.reg(12,4),s.reg(24,4),32));
    s.set_flag(516,((s.reg(12,4)^s.reg(24,4)^(s.reg(12,4)-s.reg(24,4)))>>4)&1);
    s.set_flag(523,sborrow(s.reg(12,4),s.reg(24,4),32));
    s.put(12,4,sub(s.reg(12,4),s.reg(24,4),32));
    s.set_flag(519,sless(s.reg(12,4),p0,32));
    s.set_flag(518,equal(s.reg(12,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(12,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.retire();
}
void op_SUB_ceeac01e51933413(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,7);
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
void op_TEST_c0eb043f1f36d35d(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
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
void op_TEST_c16b5162d6b33df0(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(8,4),p0,32);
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
void op_TEST_c1c72f34b9939d46(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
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
void op_TEST_c237446783b39dcd(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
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
void op_TEST_c265b22a2f1f9ffc(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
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
void op_TEST_c2afb1fd0b5194b6(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,8);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(28,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.set_flag(512,p2);
    s.set_flag(523,p2);
    [[maybe_unused]] const Word t5=s.load(t2,1);
    [[maybe_unused]] const Word t6=bit_and(t5,p1,8);
    s.set_flag(519,sless(t6,p2,8));
    s.set_flag(518,equal(t6,p2,8));
    [[maybe_unused]] const Word t9=bit_and(t6,p3,8);
    [[maybe_unused]] const Word t10=popcount(t9,8);
    [[maybe_unused]] const Word t11=bit_and(t10,p1,8);
    s.set_flag(514,equal(t11,p2,8));
    s.invalidate(516);
    s.retire();
}
void op_TEST_c6a2ff481516064d(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    [[maybe_unused]] const Word t2=bit_and(s.reg(4,2),s.reg(4,2),16);
    s.set_flag(519,sless(t2,p0,16));
    s.set_flag(518,equal(t2,p0,16));
    [[maybe_unused]] const Word t5=bit_and(t2,p1,16);
    [[maybe_unused]] const Word t6=popcount(t5,16);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_TEST_cbd8dcbdcefc01df(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,8);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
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
void op_TEST_ce3d3a5e6a0a3600(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    [[maybe_unused]] const Word t2=bit_and(s.reg(1,1),p1,8);
    s.set_flag(519,sless(t2,p0,8));
    s.set_flag(518,equal(t2,p0,8));
    [[maybe_unused]] const Word t5=bit_and(t2,p2,8);
    [[maybe_unused]] const Word t6=popcount(t5,8);
    [[maybe_unused]] const Word t7=bit_and(t6,p1,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_UCOMISS_c088af376305e470(Client& m,u32 pc) {
    Step s(m,pc,3);
    cmp32::reg(m,s,pc,cmp32::Op::ucomiss,2,1);
}
void op_UCOMISS_c2219812b95da131(Client& m,u32 pc) {
    Step s(m,pc,3);
    cmp32::reg(m,s,pc,cmp32::Op::ucomiss,4,1);
}
void op_UCOMISS_c5e56125061769fa(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    cmp32::mem(m,s,pc,cmp32::Op::ucomiss,0,u32(p0+s.reg(20,4)));
}
void op_UCOMISS_cc9977e02d48f294(Client& m,u32 pc) {
    Step s(m,pc,3);
    cmp32::reg(m,s,pc,cmp32::Op::ucomiss,0,3);
}
void op_UCOMISS_ce1ceb13f1b8d3f6(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    cmp32::mem(m,s,pc,cmp32::Op::ucomiss,7,u32(p0));
}
void op_UCOMISS_cf58ff49f864e9b0(Client& m,u32 pc) {
    Step s(m,pc,3);
    cmp32::reg(m,s,pc,cmp32::Op::ucomiss,1,7);
}
void op_XADD_LOCK_cf00e3830d78079a(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    whole::locked_xadd32<0>(s,pc,u32(s.reg(4,4)+p0));
    s.retire();
}
void op_XCHG_cb996b961899e82d(Client& m,u32 pc) {
    Step s(m,pc,1);
    whole::xchg_reg32<0,16>(s);
    s.retire();
}
void op_XORPS_c5e851ee0a644607(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.retire();
    m.xmm[3]=xmm_zero;
}
void op_XOR_c077c9e876ba230b(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(0,4,bit_xor(s.reg(0,4),s.reg(4,4),32));
    s.set_flag(519,sless(s.reg(0,4),p0,32));
    s.set_flag(518,equal(s.reg(0,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_XOR_c380a400545785a3(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(0,2,bit_xor(s.reg(0,2),s.reg(8,2),16));
    s.set_flag(519,sless(s.reg(0,2),p0,16));
    s.set_flag(518,equal(s.reg(0,2),p0,16));
    [[maybe_unused]] const Word t5=bit_and(s.reg(0,2),p1,16);
    [[maybe_unused]] const Word t6=popcount(t5,16);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_XOR_c3f26e4e1a89b5a4(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(20,4,bit_xor(s.reg(20,4),s.reg(24,4),32));
    s.set_flag(519,sless(s.reg(20,4),p0,32));
    s.set_flag(518,equal(s.reg(20,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_XOR_c52dae3168f53853(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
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
void op_XOR_c7eb689a8ef39621(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(20,4,Word{0});
    s.set_flag(519,sless(s.reg(20,4),p0,32));
    s.set_flag(518,equal(s.reg(20,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_XOR_ca4de73162da7937(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(8,4,bit_xor(s.reg(8,4),s.reg(12,4),32));
    s.set_flag(519,sless(s.reg(8,4),p0,32));
    s.set_flag(518,equal(s.reg(8,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_XOR_cb2e5193ab8dfa09(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(0,4,bit_xor(s.reg(0,4),s.reg(8,4),32));
    s.set_flag(519,sless(s.reg(0,4),p0,32));
    s.set_flag(518,equal(s.reg(0,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_XOR_cb6cbbe73dd0a7bc(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(0,1,bit_xor(s.reg(0,1),p1,8));
    s.set_flag(519,sless(s.reg(0,1),p0,8));
    s.set_flag(518,equal(s.reg(0,1),p0,8));
    [[maybe_unused]] const Word t5=bit_and(s.reg(0,1),p2,8);
    [[maybe_unused]] const Word t6=popcount(t5,8);
    [[maybe_unused]] const Word t7=bit_and(t6,p3,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_XOR_cb7e38bec55f5160(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    s.set_flag(512,p1);
    s.set_flag(523,p1);
    [[maybe_unused]] const Word t3=s.load(t0,4);
    [[maybe_unused]] const Word t4=bit_xor(t3,s.reg(0,4),32);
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
}
