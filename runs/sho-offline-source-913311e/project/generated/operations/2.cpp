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
void op_ADC_260294d30f03edd5(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    carry_reg<Carry::add,4>(s,28,s.load(u32(s.reg(16,4)+p0),4));
    s.retire();
}
void op_ADC_2a060848e092e62a(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    carry_reg<Carry::add,4>(s,0,s.load(u32(s.reg(16,4)+p0),4));
    s.retire();
}
void op_ADDSS_208f98da024cae28(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::add,6,0);
}
void op_ADDSS_22b1e7763b08bcf8(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    sse32::mem(m,s,pc,sse32::Op::add,0,u32(p0+s.reg(12,4)));
}
void op_ADDSS_23361660653cd2eb(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    sse32::mem(m,s,pc,sse32::Op::add,1,u32(p0+s.reg(24,4)));
}
void op_ADDSS_28a586bc5e6f9248(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    sse32::mem(m,s,pc,sse32::Op::add,4,u32(p0+s.reg(12,4)));
}
void op_ADDSS_2e8fd4cd34b524d5(Client& m,u32 pc,Word p0) {
    Step s(m,pc,9);
    sse32::mem(m,s,pc,sse32::Op::add,1,u32(p0+s.reg(16,4)));
}
void op_ADD_21c53417ed2a62b6(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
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
void op_ADD_21def6dda37adb27(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.set_flag(512,carry(s.reg(8,4),t1,32));
    s.set_flag(516,((s.reg(8,4)^t1^(s.reg(8,4)+t1))>>4)&1);
    s.set_flag(523,scarry(s.reg(8,4),t1,32));
    s.put(8,4,add(s.reg(8,4),t1,32));
    s.set_flag(519,sless(s.reg(8,4),p1,32));
    s.set_flag(518,equal(s.reg(8,4),p1,32));
    [[maybe_unused]] const Word t7=bit_and(s.reg(8,4),p2,32);
    [[maybe_unused]] const Word t8=popcount(t7,32);
    [[maybe_unused]] const Word t9=bit_and(t8,p3,8);
    s.set_flag(514,equal(t9,p1,8));
    s.retire();
}
void op_ADD_2227f44554a34ce5(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
    s.set_flag(512,carry(t0,s.reg(4,4),32));
    s.set_flag(516,((t0^s.reg(4,4)^(t0+s.reg(4,4)))>>4)&1);
    s.set_flag(523,scarry(t0,s.reg(4,4),32));
    [[maybe_unused]] const Word t3=add(t0,s.reg(4,4),32);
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
void op_ADD_2268812028ea06d1(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=s.load(s.reg(20,4),1);
    s.set_flag(512,carry(t0,p0,8));
    s.set_flag(516,((t0^p0^(t0+p0))>>4)&1);
    s.set_flag(523,scarry(t0,p0,8));
    [[maybe_unused]] const Word t3=add(t0,p0,8);
    s.store(s.reg(20,4),1,t3);
    [[maybe_unused]] const Word t5=s.load(s.reg(20,4),1);
    s.set_flag(519,sless(t5,p1,8));
    s.set_flag(518,equal(t5,p1,8));
    [[maybe_unused]] const Word t8=bit_and(t5,p2,8);
    [[maybe_unused]] const Word t9=popcount(t8,8);
    [[maybe_unused]] const Word t10=bit_and(t9,p0,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
void op_ADD_236a67608dd3caab(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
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
void op_ADD_24842a269e92acf1(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,carry(s.reg(0,4),s.reg(12,4),32));
    s.set_flag(516,((s.reg(0,4)^s.reg(12,4)^(s.reg(0,4)+s.reg(12,4)))>>4)&1);
    s.set_flag(523,scarry(s.reg(0,4),s.reg(12,4),32));
    s.put(0,4,add(s.reg(0,4),s.reg(12,4),32));
    s.set_flag(519,sless(s.reg(0,4),p0,32));
    s.set_flag(518,equal(s.reg(0,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.retire();
}
void op_ADD_25432986e63cc47a(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    s.set_flag(512,carry(s.reg(24,2),s.reg(24,2),16));
    s.set_flag(516,((s.reg(24,2)^s.reg(24,2)^(s.reg(24,2)+s.reg(24,2)))>>4)&1);
    s.set_flag(523,scarry(s.reg(24,2),s.reg(24,2),16));
    s.put(24,2,add(s.reg(24,2),s.reg(24,2),16));
    s.set_flag(519,sless(s.reg(24,2),p0,16));
    s.set_flag(518,equal(s.reg(24,2),p0,16));
    [[maybe_unused]] const Word t5=bit_and(s.reg(24,2),p1,16);
    [[maybe_unused]] const Word t6=popcount(t5,16);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.retire();
}
void op_ADD_2553dda26ac4e901(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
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
void op_ADD_25b428d007da54bb(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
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
void op_ADD_25cec5f89eacc708(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    s.set_flag(512,carry(s.reg(0,2),p0,16));
    s.set_flag(516,((s.reg(0,2)^p0^(s.reg(0,2)+p0))>>4)&1);
    s.set_flag(523,scarry(s.reg(0,2),p0,16));
    s.put(0,2,add(s.reg(0,2),p0,16));
    s.set_flag(519,sless(s.reg(0,2),p1,16));
    s.set_flag(518,equal(s.reg(0,2),p1,16));
    [[maybe_unused]] const Word t5=bit_and(s.reg(0,2),p2,16);
    [[maybe_unused]] const Word t6=popcount(t5,16);
    [[maybe_unused]] const Word t7=bit_and(t6,p3,8);
    s.set_flag(514,equal(t7,p1,8));
    s.retire();
}
void op_ADD_25da404eee02fb57(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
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
void op_ADD_26ce2adc9767eee6(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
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
    [[maybe_unused]] const Word t11=bit_and(t10,p1,8);
    s.set_flag(514,equal(t11,p2,8));
    s.retire();
}
void op_ADD_273f319ab93bf24b(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,carry(s.reg(12,4),s.reg(8,4),32));
    s.set_flag(516,((s.reg(12,4)^s.reg(8,4)^(s.reg(12,4)+s.reg(8,4)))>>4)&1);
    s.set_flag(523,scarry(s.reg(12,4),s.reg(8,4),32));
    s.put(12,4,add(s.reg(12,4),s.reg(8,4),32));
    s.set_flag(519,sless(s.reg(12,4),p0,32));
    s.set_flag(518,equal(s.reg(12,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(12,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.retire();
}
void op_ADD_278328bd4a630ff0(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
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
void op_ADD_28c7f3fbcac3ded4(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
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
void op_ADD_294ab53bf8034a12(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.set_flag(512,carry(s.reg(24,4),t2,32));
    s.set_flag(516,((s.reg(24,4)^t2^(s.reg(24,4)+t2))>>4)&1);
    s.set_flag(523,scarry(s.reg(24,4),t2,32));
    s.put(24,4,add(s.reg(24,4),t2,32));
    s.set_flag(519,sless(s.reg(24,4),p2,32));
    s.set_flag(518,equal(s.reg(24,4),p2,32));
    [[maybe_unused]] const Word t8=bit_and(s.reg(24,4),p3,32);
    [[maybe_unused]] const Word t9=popcount(t8,32);
    [[maybe_unused]] const Word t10=bit_and(t9,p4,8);
    s.set_flag(514,equal(t10,p2,8));
    s.retire();
}
void op_ADD_2975d2b719bcb728(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
    s.set_flag(512,carry(t0,s.reg(12,4),32));
    s.set_flag(516,((t0^s.reg(12,4)^(t0+s.reg(12,4)))>>4)&1);
    s.set_flag(523,scarry(t0,s.reg(12,4),32));
    [[maybe_unused]] const Word t3=add(t0,s.reg(12,4),32);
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
void op_ADD_29d4009ee43c0a7f(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.set_flag(512,carry(s.reg(8,4),t1,32));
    s.set_flag(516,((s.reg(8,4)^t1^(s.reg(8,4)+t1))>>4)&1);
    s.set_flag(523,scarry(s.reg(8,4),t1,32));
    s.put(8,4,add(s.reg(8,4),t1,32));
    s.set_flag(519,sless(s.reg(8,4),p1,32));
    s.set_flag(518,equal(s.reg(8,4),p1,32));
    [[maybe_unused]] const Word t7=bit_and(s.reg(8,4),p2,32);
    [[maybe_unused]] const Word t8=popcount(t7,32);
    [[maybe_unused]] const Word t9=bit_and(t8,p3,8);
    s.set_flag(514,equal(t9,p1,8));
    s.retire();
}
void op_ADD_2a74a3e89a341e3b(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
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
void op_ADD_2bebfc7dfd6b0e47(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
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
void op_ADD_2d9d9ab38dce0c4c(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    s.set_flag(512,carry(s.reg(8,2),p0,16));
    s.set_flag(516,((s.reg(8,2)^p0^(s.reg(8,2)+p0))>>4)&1);
    s.set_flag(523,scarry(s.reg(8,2),p0,16));
    s.put(8,2,add(s.reg(8,2),p0,16));
    s.set_flag(519,sless(s.reg(8,2),p1,16));
    s.set_flag(518,equal(s.reg(8,2),p1,16));
    [[maybe_unused]] const Word t5=bit_and(s.reg(8,2),p2,16);
    [[maybe_unused]] const Word t6=popcount(t5,16);
    [[maybe_unused]] const Word t7=bit_and(t6,p3,8);
    s.set_flag(514,equal(t7,p1,8));
    s.retire();
}
void op_ADD_2dd2b1dcf1aa05ff(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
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
void op_ADD_2ebbd10fe36c39eb(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,8);
    [[maybe_unused]] const Word t0=add(p0,s.reg(24,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.set_flag(512,carry(t3,p2,32));
    s.set_flag(516,((t3^p2^(t3+p2))>>4)&1);
    s.set_flag(523,scarry(t3,p2,32));
    [[maybe_unused]] const Word t6=add(t3,p2,32);
    s.store(t2,4,t6);
    [[maybe_unused]] const Word t8=s.load(t2,4);
    s.set_flag(519,sless(t8,p3,32));
    s.set_flag(518,equal(t8,p3,32));
    [[maybe_unused]] const Word t11=bit_and(t8,p4,32);
    [[maybe_unused]] const Word t12=popcount(t11,32);
    [[maybe_unused]] const Word t13=bit_and(t12,p2,8);
    s.set_flag(514,equal(t13,p3,8));
    s.retire();
}
void op_ADD_2ed3c94a77f49cc7(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,carry(s.reg(12,1),s.reg(0,1),8));
    s.set_flag(516,((s.reg(12,1)^s.reg(0,1)^(s.reg(12,1)+s.reg(0,1)))>>4)&1);
    s.set_flag(523,scarry(s.reg(12,1),s.reg(0,1),8));
    s.put(12,1,add(s.reg(12,1),s.reg(0,1),8));
    s.set_flag(519,sless(s.reg(12,1),p0,8));
    s.set_flag(518,equal(s.reg(12,1),p0,8));
    [[maybe_unused]] const Word t5=bit_and(s.reg(12,1),p1,8);
    [[maybe_unused]] const Word t6=popcount(t5,8);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.retire();
}
void op_ADD_2f08fe1a045d0006(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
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
void op_ADD_2f22865a3fa6e2c7(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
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
void op_ADD_2f786349becc7010(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,8);
    [[maybe_unused]] const Word t0=add(p0,s.reg(24,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(8,4),p1,32);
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
void op_ADD_2fac11e9905e2209(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,carry(s.reg(24,4),s.reg(12,4),32));
    s.set_flag(516,((s.reg(24,4)^s.reg(12,4)^(s.reg(24,4)+s.reg(12,4)))>>4)&1);
    s.set_flag(523,scarry(s.reg(24,4),s.reg(12,4),32));
    s.put(24,4,add(s.reg(24,4),s.reg(12,4),32));
    s.set_flag(519,sless(s.reg(24,4),p0,32));
    s.set_flag(518,equal(s.reg(24,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(24,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.retire();
}
void op_AND_211105d222c1153c(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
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
void op_AND_27b76ad41da6876a(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(0,1,bit_and(s.reg(0,1),p1,8));
    s.set_flag(519,sless(s.reg(0,1),p0,8));
    s.set_flag(518,equal(s.reg(0,1),p0,8));
    [[maybe_unused]] const Word t5=bit_and(s.reg(0,1),p2,8);
    [[maybe_unused]] const Word t6=popcount(t5,8);
    [[maybe_unused]] const Word t7=bit_and(t6,p1,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_AND_282a88bf0f608792(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    [[maybe_unused]] const Word t2=s.load(s.reg(24,4),4);
    [[maybe_unused]] const Word t3=bit_and(t2,s.reg(20,4),32);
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
void op_AND_284f78ad3d16b368(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    s.set_flag(512,p1);
    s.set_flag(523,p1);
    [[maybe_unused]] const Word t3=s.load(t0,4);
    s.put(8,4,bit_and(s.reg(8,4),t3,32));
    s.set_flag(519,sless(s.reg(8,4),p1,32));
    s.set_flag(518,equal(s.reg(8,4),p1,32));
    [[maybe_unused]] const Word t7=bit_and(s.reg(8,4),p2,32);
    [[maybe_unused]] const Word t8=popcount(t7,32);
    [[maybe_unused]] const Word t9=bit_and(t8,p3,8);
    s.set_flag(514,equal(t9,p1,8));
    s.invalidate(516);
    s.retire();
}
void op_CMOVA_216bc90772a46f84(Client& m,u32 pc) {
    Step s(m,pc,3);
    cmov_reg<Cmov::a,20,28>(s);
    s.retire();
}
void op_CMOVGE_2587af5e3289cda0(Client& m,u32 pc) {
    Step s(m,pc,3);
    cmov_reg<Cmov::ge,24,8>(s);
    s.retire();
}
void op_CMOVG_25aa7731ba8b5609(Client& m,u32 pc) {
    Step s(m,pc,3);
    cmov_reg<Cmov::g,4,0>(s);
    s.retire();
}
void op_CMP_203e388473b74038(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    [[maybe_unused]] const Word t3=t2;
    s.set_flag(512,less(s.reg(4,4),t3,32));
    s.set_flag(516,((s.reg(4,4)^t3^(s.reg(4,4)-t3))>>4)&1);
    s.set_flag(523,sborrow(s.reg(4,4),t3,32));
    [[maybe_unused]] const Word t6=sub(s.reg(4,4),t3,32);
    s.set_flag(519,sless(t6,p2,32));
    s.set_flag(518,equal(t6,p2,32));
    [[maybe_unused]] const Word t9=bit_and(t6,p3,32);
    [[maybe_unused]] const Word t10=popcount(t9,32);
    [[maybe_unused]] const Word t11=bit_and(t10,p4,8);
    s.set_flag(514,equal(t11,p2,8));
    s.retire();
}
void op_CMP_2078128d26248d6a(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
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
void op_CMP_207e01184d5e9cd7(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(20,4),4);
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
void op_CMP_20d2e5d8bb14dcbe(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(0,4),1);
    [[maybe_unused]] const Word t1=t0;
    s.set_flag(512,less(t1,p0,8));
    s.set_flag(516,((t1^p0^(t1-p0))>>4)&1);
    s.set_flag(523,sborrow(t1,p0,8));
    [[maybe_unused]] const Word t4=sub(t1,p0,8);
    s.set_flag(519,sless(t4,p1,8));
    s.set_flag(518,equal(t4,p1,8));
    [[maybe_unused]] const Word t7=bit_and(t4,p0,8);
    [[maybe_unused]] const Word t8=popcount(t7,8);
    [[maybe_unused]] const Word t9=bit_and(t8,p2,8);
    s.set_flag(514,equal(t9,p1,8));
    s.retire();
}
void op_CMP_20f3909c4969c014(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(4,4),4);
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
void op_CMP_2124ba95c99c9d77(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.reg(4,1);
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
void op_CMP_21414050cff5df34(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,7);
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
void op_CMP_216d3455fa179e29(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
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
void op_CMP_21db0f6624702cf7(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=s.reg(4,2);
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
void op_CMP_225558bd27f916f2(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(8,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(4,4),p1,32);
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
void op_CMP_22ad45ccd54e2d05(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(28,4),4);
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
void op_CMP_22c6ab0e0ff12946(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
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
void op_CMP_2329a1f7fcb205cf(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(20,4);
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
void op_CMP_236fbf921629474f(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(24,4);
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
void op_CMP_23a1dc965d4782ba(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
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
void op_CMP_23af9bd1a64b8bb8(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(24,4),1);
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
void op_CMP_2488b61dfbf39e04(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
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
    [[maybe_unused]] const Word t9=bit_and(t8,p3,8);
    s.set_flag(514,equal(t9,p1,8));
    s.retire();
}
void op_CMP_24e81a19d649c43d(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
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
    [[maybe_unused]] const Word t11=bit_and(t10,p1,8);
    s.set_flag(514,equal(t11,p2,8));
    s.retire();
}
void op_CMP_253e71ace47c4209(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=s.load(s.reg(8,4),2);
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
void op_CMP_255927ef9dc008af(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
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
void op_CMP_2597e7c23bcf2ff6(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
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
void op_CMP_25a075638f0c92fe(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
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
    [[maybe_unused]] const Word t11=bit_and(t10,p3,8);
    s.set_flag(514,equal(t11,p1,8));
    s.retire();
}
void op_CMP_25c3b67ae9121209(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(4,4),1);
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
void op_CMP_25febaf26e0716f9(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(0,4),1);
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
void op_CMP_27df1ce1750ee664(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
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
void op_CMP_280f431006c9f50c(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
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
void op_CMP_287af531e94f8674(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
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
void op_CMP_289f0e51a36ec23d(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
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
void op_CMP_28e677f763c2b399(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,7);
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
void op_CMP_295c9850894be67e(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=s.load(s.reg(28,4),2);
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
void op_CMP_29eab4dfce8b223c(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,7);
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
void op_CMP_2a4eb7519fe576af(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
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
void op_CMP_2a59c37516984576(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(8,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(20,4),p0,32);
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
void op_CMP_2a8cb00191bd57d6(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(12,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,1);
    [[maybe_unused]] const Word t4=t3;
    s.set_flag(512,less(t4,s.reg(4,1),8));
    s.set_flag(516,((t4^s.reg(4,1)^(t4-s.reg(4,1)))>>4)&1);
    s.set_flag(523,sborrow(t4,s.reg(4,1),8));
    [[maybe_unused]] const Word t7=sub(t4,s.reg(4,1),8);
    s.set_flag(519,sless(t7,p2,8));
    s.set_flag(518,equal(t7,p2,8));
    [[maybe_unused]] const Word t10=bit_and(t7,p3,8);
    [[maybe_unused]] const Word t11=popcount(t10,8);
    [[maybe_unused]] const Word t12=bit_and(t11,p1,8);
    s.set_flag(514,equal(t12,p2,8));
    s.retire();
}
void op_CMP_2a989c4213e32f94(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    [[maybe_unused]] const Word t3=t2;
    s.set_flag(512,less(s.reg(4,4),t3,32));
    s.set_flag(516,((s.reg(4,4)^t3^(s.reg(4,4)-t3))>>4)&1);
    s.set_flag(523,sborrow(s.reg(4,4),t3,32));
    [[maybe_unused]] const Word t6=sub(s.reg(4,4),t3,32);
    s.set_flag(519,sless(t6,p2,32));
    s.set_flag(518,equal(t6,p2,32));
    [[maybe_unused]] const Word t9=bit_and(t6,p3,32);
    [[maybe_unused]] const Word t10=popcount(t9,32);
    [[maybe_unused]] const Word t11=bit_and(t10,p4,8);
    s.set_flag(514,equal(t11,p2,8));
    s.retire();
}
void op_CMP_2b2da08789a5c3c0(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(20,4),4);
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
void op_CMP_2b5ad020b5728372(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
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
void op_CMP_2b7b85c1d834b9dc(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=s.load(s.reg(24,4),2);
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
void op_CMP_2c4c6a5ddd8597ff(Client& m,u32 pc,Word p0,Word p1,Word p2) {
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
    [[maybe_unused]] const Word t10=bit_and(t9,p0,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
void op_CMP_2cb322cabaec1035(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=s.load(p0,1);
    s.set_flag(512,less(t0,s.reg(4,1),8));
    s.set_flag(516,((t0^s.reg(4,1)^(t0-s.reg(4,1)))>>4)&1);
    s.set_flag(523,sborrow(t0,s.reg(4,1),8));
    [[maybe_unused]] const Word t3=sub(t0,s.reg(4,1),8);
    s.set_flag(519,sless(t3,p1,8));
    s.set_flag(518,equal(t3,p1,8));
    [[maybe_unused]] const Word t6=bit_and(t3,p2,8);
    [[maybe_unused]] const Word t7=popcount(t6,8);
    [[maybe_unused]] const Word t8=bit_and(t7,p3,8);
    s.set_flag(514,equal(t8,p1,8));
    s.retire();
}
void op_CMP_2ce503ef09f67422(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=s.load(s.reg(20,4),2);
    [[maybe_unused]] const Word t1=t0;
    s.set_flag(512,less(s.reg(0,2),t1,16));
    s.set_flag(516,((s.reg(0,2)^t1^(s.reg(0,2)-t1))>>4)&1);
    s.set_flag(523,sborrow(s.reg(0,2),t1,16));
    [[maybe_unused]] const Word t4=sub(s.reg(0,2),t1,16);
    s.set_flag(519,sless(t4,p0,16));
    s.set_flag(518,equal(t4,p0,16));
    [[maybe_unused]] const Word t7=bit_and(t4,p1,16);
    [[maybe_unused]] const Word t8=popcount(t7,16);
    [[maybe_unused]] const Word t9=bit_and(t8,p2,8);
    s.set_flag(514,equal(t9,p0,8));
    s.retire();
}
void op_CMP_2ced75380860c0f8(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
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
    [[maybe_unused]] const Word t9=bit_and(t8,p3,8);
    s.set_flag(514,equal(t9,p1,8));
    s.retire();
}
void op_CMP_2d39d702d831d807(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(0,4),1);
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
void op_CMP_2d54173146e8d76d(Client& m,u32 pc,Word p0,Word p1,Word p2) {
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
    [[maybe_unused]] const Word t8=bit_and(t7,p0,8);
    s.set_flag(514,equal(t8,p1,8));
    s.retire();
}
void op_CMP_2daf33c7677321d7(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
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
void op_CMP_2e755cb096df3092(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=s.reg(24,2);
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
void op_CMP_2e9efbe9d42f671f(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(24,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    [[maybe_unused]] const Word t4=t3;
    s.set_flag(512,less(s.reg(20,4),t4,32));
    s.set_flag(516,((s.reg(20,4)^t4^(s.reg(20,4)-t4))>>4)&1);
    s.set_flag(523,sborrow(s.reg(20,4),t4,32));
    [[maybe_unused]] const Word t7=sub(s.reg(20,4),t4,32);
    s.set_flag(519,sless(t7,p2,32));
    s.set_flag(518,equal(t7,p2,32));
    [[maybe_unused]] const Word t10=bit_and(t7,p3,32);
    [[maybe_unused]] const Word t11=popcount(t10,32);
    [[maybe_unused]] const Word t12=bit_and(t11,p4,8);
    s.set_flag(514,equal(t12,p2,8));
    s.retire();
}
void op_CMP_2ea76ff5c96527c8(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,2);
    [[maybe_unused]] const Word t2=t1;
    s.set_flag(512,less(s.reg(0,2),t2,16));
    s.set_flag(516,((s.reg(0,2)^t2^(s.reg(0,2)-t2))>>4)&1);
    s.set_flag(523,sborrow(s.reg(0,2),t2,16));
    [[maybe_unused]] const Word t5=sub(s.reg(0,2),t2,16);
    s.set_flag(519,sless(t5,p1,16));
    s.set_flag(518,equal(t5,p1,16));
    [[maybe_unused]] const Word t8=bit_and(t5,p2,16);
    [[maybe_unused]] const Word t9=popcount(t8,16);
    [[maybe_unused]] const Word t10=bit_and(t9,p3,8);
    s.set_flag(514,equal(t10,p1,8));
    s.retire();
}
void op_CMP_2eb90b46a324d9b3(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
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
void op_CMP_2f6068b0ed355b4c(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(8,4),4);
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
void op_CMP_2fa177b0572817ae(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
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
void op_CMP_2fd0ba372128a905(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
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
void op_COMISS_206f535b59506f6f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    cmp32::mem(m,s,pc,cmp32::Op::comiss,3,u32(p0+s.reg(0,4)));
}
void op_COMISS_293ce30b6180eae0(Client& m,u32 pc) {
    Step s(m,pc,3);
    cmp32::reg(m,s,pc,cmp32::Op::comiss,1,2);
}
void op_COMISS_293f875923fe6781(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    cmp32::mem(m,s,pc,cmp32::Op::comiss,0,u32(p0+s.reg(12,4)));
}
void op_COMISS_2c7473c19366bcab(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    cmp32::mem(m,s,pc,cmp32::Op::comiss,0,u32(p0+s.reg(24,4)+s.reg(8,4)*4));
}
void op_CVTSI2SS_23a8c33607ccafc4(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::cvtsi2ss_reg(m,s,pc,4,12);
}
void op_CVTSI2SS_281e15344da22857(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::cvtsi2ss_reg(m,s,pc,4,8);
}
void op_CVTSI2SS_2abb2f94a5c6b40f(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::cvtsi2ss_reg(m,s,pc,1,4);
}
void op_CVTTSS2SI_23327cca4bc2b452(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::cvttss2si_reg(m,s,pc,0,0);
}
void op_CVTTSS2SI_266ae9efb78c8900(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::cvttss2si_reg(m,s,pc,12,1);
}
void op_DEC_28bb07c391cc0d69(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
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
void op_DIVSS_266c23a9433c6d1f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    sse32::mem(m,s,pc,sse32::Op::div,0,u32(p0+s.reg(8,4)));
}
void op_DIVSS_26cb31018f024cd4(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    sse32::mem(m,s,pc,sse32::Op::div,1,u32(p0+s.reg(16,4)));
}
void op_DIVSS_29b187513d5ebfc2(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::div,1,4);
}
void op_DIVSS_2b76164621063cd8(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    sse32::mem(m,s,pc,sse32::Op::div,0,u32(p0+s.reg(0,4)));
}
void op_DIVSS_2c5473015ff38b4f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    sse32::mem(m,s,pc,sse32::Op::div,1,u32(p0+s.reg(0,4)));
}
void op_DIV_2eb451d5cd917753(Client& m,u32 pc) {
    Step s(m,pc,2);
    whole::wide_integer<whole::Wide::div>(s,s.reg(24,4),pc);
    s.retire();
}
void op_FADDP_26d1f3e61e93b7b8(Client& m,u32 pc) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).binary(Insn{pc,2},0,1,pcode::FpOp::add,4,0,false,true);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FADD_2900bc987fe2e5bb(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,3},1,4,3,2,u32(p0+s.reg(28,4)),8,pcode::FpOp::add,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FADD_29332ce6f3120916(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,3},1,4,3,2,u32(p0+s.reg(12,4)),4,pcode::FpOp::add,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FCOMP_24a49b09d9d22751(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    const Status status=m.x87.with_memory(m.ram).compare_mem(Insn{pc,3},1,5,3,2,u32(p0+s.reg(8,4)),4,true);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FCOM_2c65381931c3406d(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    const Status status=m.x87.with_memory(m.ram).compare_mem(Insn{pc,3},1,5,3,2,u32(p0+s.reg(4,4)),4,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FDIV_23a827fb3873149b(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,6},1,4,3,2,u32(p0+s.reg(28,4)),4,pcode::FpOp::divide,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FILD_282bb21cd2da838e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    const Status status=m.x87.with_memory(m.ram).fild_m64(Insn{pc,4},1,12,11,u32(p0+s.reg(16,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FLD_2176ce72e1dea67e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    const Status status=m.x87.with_memory(m.ram).fld_m32(Insn{pc,6},1,12,11,u32(p0+s.reg(12,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FLD_21d0aea43523b586(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    const Status status=m.x87.with_memory(m.ram).fld_m32(Insn{pc,6},1,12,11,u32(p0+s.reg(28,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FLD_2494985e30827f00(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    const Status status=m.x87.with_memory(m.ram).fld_m32(Insn{pc,7},3,14,13,u32(p0+s.reg(16,4)+s.reg(24,4)*1));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FLD_256bee9d70ea4d5a(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    const Status status=m.x87.with_memory(m.ram).fld_m32(Insn{pc,4},3,14,13,u32(p0+s.reg(24,4)+s.reg(0,4)*4));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FLD_266c669064b43fff(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    const Status status=m.x87.with_memory(m.ram).fld_m32(Insn{pc,4},3,14,13,u32(p0+s.reg(16,4)+s.reg(24,4)*4));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FLD_2799b64dc16e3d46(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    const Status status=m.x87.with_memory(m.ram).fld_m64(Insn{pc,4},3,14,13,u32(p0+s.reg(20,4)+s.reg(4,4)*8));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FLD_28f29d2c1b3375b8(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    const Status status=m.x87.with_memory(m.ram).fld_m32(Insn{pc,4},3,14,13,u32(p0+s.reg(0,4)+s.reg(24,4)*4));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FLD_2af9b33687e75586(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    const Status status=m.x87.with_memory(m.ram).fld_m32(Insn{pc,6},1,12,11,u32(p0+s.reg(20,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FMULP_225e154e046606a2(Client& m,u32 pc) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).binary(Insn{pc,2},0,1,pcode::FpOp::multiply,2,0,false,true);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FMULP_2f77e28250689ec2(Client& m,u32 pc) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).binary(Insn{pc,2},0,1,pcode::FpOp::multiply,1,0,false,true);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FMUL_209642660143a321(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,6},1,4,3,2,u32(p0+s.reg(0,4)),4,pcode::FpOp::multiply,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FMUL_268ebaa960e1e3a0(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,3},1,4,3,2,u32(p0+s.reg(0,4)),4,pcode::FpOp::multiply,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FMUL_289be5f4034db0a3(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,4},4,3,2,1,u32(p0+s.reg(16,4)),8,pcode::FpOp::multiply,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FMUL_29abb562fcb6e143(Client& m,u32 pc) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).binary(Insn{pc,2},0,1,pcode::FpOp::multiply,1,0,false,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FMUL_2f33c4b3eb4b5c75(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,3},1,4,3,2,u32(p0+s.reg(20,4)),4,pcode::FpOp::multiply,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FSTP_226493a4fbf806de(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    const Status status=m.x87.with_memory(m.ram).fstp_m32(Insn{pc,3},0,1,2,u32(p0+s.reg(16,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FSTP_236d16e6648c6c76(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    const Status status=m.x87.with_memory(m.ram).fstp_m64(Insn{pc,3},1,2,3,u32(p0+s.reg(12,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FSTP_23b2d6944aae67bc(Client& m,u32 pc,Word p0) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).fstp_m32(Insn{pc,2},0,1,2,u32(p0+s.reg(12,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FSTP_2772f113a9ab7462(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    const Status status=m.x87.with_memory(m.ram).fstp_m32(Insn{pc,3},2,3,4,u32(p0+s.reg(0,4)+s.reg(12,4)*4));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FSTP_2a4dc0e7b800ff1b(Client& m,u32 pc,Word p0) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).fstp_m32(Insn{pc,2},0,1,2,u32(p0+s.reg(4,4)));
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FSUB_20140d4bf807d9f5(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,4},1,4,3,2,u32(p0+s.reg(16,4)),8,pcode::FpOp::subtract,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FSUB_21521852e11a683c(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,6},1,4,3,2,u32(p0+s.reg(20,4)),8,pcode::FpOp::subtract,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FSUB_24a4e741e1a00265(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,3},1,4,3,2,u32(p0+s.reg(24,4)),4,pcode::FpOp::subtract,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FSUB_29cb17facd0c7c6d(Client& m,u32 pc,Word p0) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).binary_mem(Insn{pc,2},0,3,2,1,u32(p0+s.reg(8,4)),4,pcode::FpOp::subtract,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FSUB_2e81252cf8bb62dd(Client& m,u32 pc) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).binary(Insn{pc,2},0,1,pcode::FpOp::subtract,0,5,false,false);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_FUCOMP_2cdc61937cbc7499(Client& m,u32 pc) {
    Step s(m,pc,2);
    const Status status=m.x87.with_memory(m.ram).compare(Insn{pc,2},0,2,2,1,true,nullptr);
    if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};
    s.retire();
}
void op_IDIV_222558eb674bcc2d(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    whole::wide_integer<whole::Wide::idiv>(s,s.load(u32(s.reg(28,4)+p0),4),pc);
    s.retire();
}
void op_IMUL_27a809b6daa0db89(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=sext(s.reg(24,4),32,64);
    [[maybe_unused]] const Word t1=sext(s.reg(20,4),32,64);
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
void op_IMUL_27b71c1406220616(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=sext(s.reg(24,4),32,64);
    [[maybe_unused]] const Word t2=s.load(t0,4);
    [[maybe_unused]] const Word t3=sext(t2,32,64);
    [[maybe_unused]] const Word t4=mul(t1,t3,64);
    s.put(24,4,subpiece(t4,p1,32));
    [[maybe_unused]] const Word t6=subpiece(t4,p2,32);
    [[maybe_unused]] const Word t7=sext(s.reg(24,4),32,64);
    s.set_flag(512,not_equal(t7,t4,64));
    s.set_flag(523,s.flag(512));
    s.invalidate(514);
    s.invalidate(516);
    s.invalidate(518);
    s.invalidate(519);
    s.retire();
}
bool op_JNZ_2df0f7a9aa93404c(Client& m,u32 pc) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=bool_negate(s.flag(518));
    const bool taken=t0!=0;
    s.retire();
    return taken;
}
void op_LEA_2008e950c4c3ced6(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
    s.put(12,4,t1);
    s.retire();
}
void op_LEA_2029a9c1269104d9(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(20,4),t0,32);
    s.put(28,4,t1);
    s.retire();
}
void op_LEA_2059de9d8baf813d(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    s.put(20,4,t1);
    s.retire();
}
void op_LEA_20b3f9b8b602df60(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    s.put(24,4,t0);
    s.retire();
}
void op_LEA_214bce1f33e46df9(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(28,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(4,4,t2);
    s.retire();
}
void op_LEA_23a1e6358d20f356(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    s.put(4,4,t1);
    s.retire();
}
void op_LEA_23a5d5bec4656e02(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
    s.put(0,4,t1);
    s.retire();
}
void op_LEA_23e07edd5dbac9d3(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(28,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(12,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(4,4,t2);
    s.retire();
}
void op_LEA_241ad4652988b172(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(4,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(28,4,t2);
    s.retire();
}
void op_LEA_24aa4cefdb91d19f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
    s.put(8,4,t1);
    s.retire();
}
void op_LEA_24f017cb16dec897(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(4,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(0,4,t2);
    s.retire();
}
void op_LEA_25a109100c18af1a(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
    s.put(0,4,t0);
    s.retire();
}
void op_LEA_26947691f752c4b6(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    s.put(20,4,t0);
    s.retire();
}
void op_LEA_26dfff82dad91693(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(28,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(24,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(28,4,t2);
    s.retire();
}
void op_LEA_27075209a959d53a(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    s.put(0,4,t0);
    s.retire();
}
void op_LEA_271ebefc1c45b38d(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(8,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(24,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(8,4,t2);
    s.retire();
}
void op_LEA_2735dd9d7fc82744(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
    s.put(4,4,t1);
    s.retire();
}
void op_LEA_284de145797a50b7(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    s.put(8,4,t1);
    s.retire();
}
void op_LEA_2850289fa972815f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    s.put(28,4,t0);
    s.retire();
}
void op_LEA_28944e4b3f42c896(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    s.put(12,4,t1);
    s.retire();
}
void op_LEA_28f0e7fc07750f71(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    s.put(20,4,t0);
    s.retire();
}
void op_LEA_28fa58e9367de0ef(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=add(p0,t0,32);
    s.put(8,4,t1);
    s.retire();
}
void op_LEA_28fcb4986889647b(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
    s.put(4,4,t1);
    s.retire();
}
void op_LEA_29dae1abfd8d8256(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    s.put(0,4,t1);
    s.retire();
}
void op_LEA_2a0cbe699251a5fc(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    s.put(8,4,t1);
    s.retire();
}
void op_LEA_2a0f5405434f0979(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(24,4,t2);
    s.retire();
}
void op_LEA_2b215e00ec10c74b(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(24,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(12,4,t2);
    s.retire();
}
void op_LEA_2b4f7b208a949515(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    s.put(24,4,t1);
    s.retire();
}
void op_LEA_2b7e79c91936d683(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    s.put(24,4,t0);
    s.retire();
}
void op_LEA_2b9ca027d80630eb(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(12,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(8,4,t2);
    s.retire();
}
void op_LEA_2b9e6fdd5b0d8c47(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(24,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(4,4,t2);
    s.retire();
}
void op_LEA_2c08d986d816a8d5(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
    s.put(0,4,t1);
    s.retire();
}
void op_LEA_2c1865c33fd706b7(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    s.put(0,4,t1);
    s.retire();
}
void op_LEA_2c245b244266a47b(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(8,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(8,4,t2);
    s.retire();
}
void op_LEA_2c35f365a979e11d(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
    s.put(8,4,t1);
    s.retire();
}
void op_LEA_2c8345965eee4997(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(8,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(24,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(0,4,t2);
    s.retire();
}
void op_LEA_2cfb60877563dcfa(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    s.put(4,4,t1);
    s.retire();
}
void op_LEA_2d34be07cf25f389(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(24,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(24,4,t2);
    s.retire();
}
void op_LEA_2d37fe88ebe31763(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    s.put(28,4,t1);
    s.retire();
}
void op_LEA_2d8411013a7e72a3(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    s.put(4,4,t0);
    s.retire();
}
void op_LEA_2d85e6f2f3b1f1d5(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(24,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(4,4,t2);
    s.retire();
}
void op_LEA_2e2584f836896f70(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(28,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(12,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(12,4,t2);
    s.retire();
}
void op_LEA_2e99027598a94c6a(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(28,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(12,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(8,4,t2);
    s.retire();
}
void op_LEA_2e9e4973cc70139b(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    s.put(8,4,t1);
    s.retire();
}
void op_LEA_2fdc70a739978b62(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(4,4,t2);
    s.retire();
}
void op_LEA_2fe39549c35e9056(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    s.put(4,4,t1);
    s.retire();
}
void op_LEA_2fe9a5152c3ec81f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(24,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.put(24,4,t2);
    s.retire();
}
void op_MOVAPS_292ed24ae9c2d875(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.retire();
    m.xmm[0]=m.xmm[2];
}
void op_MOVAPS_2bdcc6362a784e2a(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    packed_move::load_aligned(m,s,pc,3,u32(p0+s.reg(24,4)));
}
void op_MOVAPS_2e97996ceb0f3f43(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.retire();
    m.xmm[0]=m.xmm[1];
}
void op_MOVSS_20339ea12de00531(Client& m,u32 pc) {
    Step s(m,pc,4);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(s.reg(24,4),4)));
    s.retire();
    m.xmm[3]=loaded;
}
void op_MOVSS_209da640c8d3cfe6(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(s.reg(12,4),p0,32),4)));
    s.retire();
    m.xmm[0]=loaded;
}
void op_MOVSS_20e9d32d78c34623(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(s.reg(12,4),p0,32),4)));
    s.retire();
    m.xmm[7]=loaded;
}
void op_MOVSS_212b25fddb2675d3(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    s.store(add(s.reg(28,4),p0,32),4,xmm_scalar(m.xmm[1],pc));
    s.retire();
}
void op_MOVSS_21a5941f54b58e74(Client& m,u32 pc) {
    Step s(m,pc,4);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(s.reg(28,4),4)));
    s.retire();
    m.xmm[7]=loaded;
}
void op_MOVSS_21ebca7adfe345a5(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(s.reg(20,4),mul(s.reg(0,4),p0,32),32),4)));
    s.retire();
    m.xmm[0]=loaded;
}
void op_MOVSS_22acfedf8fdfaac0(Client& m,u32 pc) {
    Step s(m,pc,4);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(s.reg(28,4),4)));
    s.retire();
    m.xmm[5]=loaded;
}
void op_MOVSS_2448ac6ef018d869(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,6);
    s.store(add(add(p0,s.reg(0,4),32),mul(s.reg(4,4),p1,32),32),4,xmm_scalar(m.xmm[0],pc));
    s.retire();
}
void op_MOVSS_25ce21cd4b8d86b5(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(s.reg(0,4),p0,32),4)));
    s.retire();
    m.xmm[0]=loaded;
}
void op_MOVSS_2637b205a5954d3e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(p0,s.reg(16,4),32),4)));
    s.retire();
    m.xmm[5]=loaded;
}
void op_MOVSS_2752756d70a82425(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    s.store(add(s.reg(4,4),mul(s.reg(0,4),p0,32),32),4,xmm_scalar(m.xmm[0],pc));
    s.retire();
}
void op_MOVSS_277e8c006075db81(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(s.reg(0,4),p0,32),4)));
    s.retire();
    m.xmm[1]=loaded;
}
void op_MOVSS_28cc80e5bb37a02e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(add(p0,s.reg(0,4),32),mul(s.reg(24,4),p0,32),32),4)));
    s.retire();
    m.xmm[6]=loaded;
}
void op_MOVSS_292313754379f97f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    s.store(add(p0,s.reg(16,4),32),4,xmm_scalar(m.xmm[2],pc));
    s.retire();
}
void op_MOVSS_298e991cf321f195(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,6);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(add(p0,s.reg(0,4),32),mul(s.reg(12,4),p1,32),32),4)));
    s.retire();
    m.xmm[1]=loaded;
}
void op_MOVSS_2aaeb2ec226f20fc(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(s.reg(8,4),mul(s.reg(0,4),p0,32),32),4)));
    s.retire();
    m.xmm[2]=loaded;
}
void op_MOVSS_2af42475c8f5802b(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(s.reg(4,4),mul(s.reg(12,4),p0,32),32),4)));
    s.retire();
    m.xmm[7]=loaded;
}
void op_MOVSS_2be714c406656883(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,6);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(add(p0,s.reg(8,4),32),mul(s.reg(12,4),p1,32),32),4)));
    s.retire();
    m.xmm[4]=loaded;
}
void op_MOVSS_2c111e9b99d971eb(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    s.store(add(s.reg(20,4),p0,32),4,xmm_scalar(m.xmm[2],pc));
    s.retire();
}
void op_MOVSS_2c8cb44681dec501(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,6);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(add(p0,s.reg(0,4),32),mul(s.reg(4,4),p1,32),32),4)));
    s.retire();
    m.xmm[2]=loaded;
}
void op_MOVSS_2d74ce5f67abf079(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    s.store(add(s.reg(8,4),p0,32),4,xmm_scalar(m.xmm[3],pc));
    s.retire();
}
void op_MOVSS_2daa16c86f1f0e85(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,6);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(add(p0,s.reg(16,4),32),mul(s.reg(28,4),p1,32),32),4)));
    s.retire();
    m.xmm[5]=loaded;
}
void op_MOVSS_2e3a26850f6f0b54(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    s.store(add(s.reg(20,4),p0,32),4,xmm_scalar(m.xmm[1],pc));
    s.retire();
}
void op_MOVSS_2fc34060e1e32b31(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    const XmmRegister loaded=xmm_load_scalar(u32(s.load(add(s.reg(4,4),mul(s.reg(24,4),p0,32),32),4)));
    s.retire();
    m.xmm[0]=loaded;
}
void op_MOVSX_22630992dd991234(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,2);
    s.put(0,4,sext(t2,16,32));
    s.retire();
}
void op_MOVSX_229c0b6eb1a45a52(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,1);
    s.put(24,4,sext(t2,8,32));
    s.retire();
}
void op_MOVSX_23a43628e55f534f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,2);
    s.put(24,4,sext(t2,16,32));
    s.retire();
}
void op_MOVSX_24ef039b4deff3d5(Client& m,u32 pc) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=s.load(s.reg(12,4),1);
    s.put(4,2,sext(t0,8,16));
    s.retire();
}
void op_MOVSX_26fb37e1ab47bceb(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.put(4,4,sext(s.reg(4,2),16,32));
    s.retire();
}
void op_MOVSX_27585fdbf2e511f5(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(28,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,2);
    s.put(24,4,sext(t3,16,32));
    s.retire();
}
void op_MOVSX_2841e8dfb9ab8d24(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(28,4),2);
    s.put(0,4,sext(t0,16,32));
    s.retire();
}
void op_MOVSX_28de438ee6f7bd1d(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(0,4,sext(t1,8,32));
    s.retire();
}
void op_MOVSX_299ace5a61fc5796(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,1);
    s.put(8,4,sext(t2,8,32));
    s.retire();
}
void op_MOVSX_2a31f087ce038040(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,2);
    s.put(0,4,sext(t2,16,32));
    s.retire();
}
void op_MOVSX_2aa68512b8367e09(Client& m,u32 pc) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=s.load(s.reg(20,4),2);
    s.put(0,4,sext(t0,16,32));
    s.retire();
}
void op_MOVSX_2ad957f8dea859f8(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(8,4,sext(t1,8,32));
    s.retire();
}
void op_MOVSX_2ad98358c59df762(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(p0,s.reg(4,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,1);
    s.put(8,2,sext(t3,8,16));
    s.retire();
}
void op_MOVSX_2bb21b1bae47a4ab(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,2);
    s.put(4,4,sext(t1,16,32));
    s.retire();
}
void op_MOVSX_2c86f43a78676e9c(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.put(4,4,sext(s.reg(4,1),8,32));
    s.retire();
}
void op_MOVSX_2fa7fcc3035d1e0f(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(28,4),1);
    s.put(0,4,sext(t0,8,32));
    s.retire();
}
void op_MOVZX_2067ed151e39c4ca(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,2);
    s.put(4,4,zext(t1,16,32));
    s.retire();
}
void op_MOVZX_21502818daf9116a(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,1);
    s.put(20,4,zext(t3,8,32));
    s.retire();
}
void op_MOVZX_215f5a0e200895db(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(28,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,1);
    s.put(0,4,zext(t3,8,32));
    s.retire();
}
void op_MOVZX_2181109b2b6b780b(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(28,4),2);
    s.put(28,4,zext(t0,16,32));
    s.retire();
}
void op_MOVZX_21ec4d33cbc8cfdb(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(0,2,zext(t1,8,16));
    s.retire();
}
void op_MOVZX_2229b2c018026114(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,2);
    s.put(8,4,zext(t2,16,32));
    s.retire();
}
void op_MOVZX_239e56849aa03159(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,1);
    s.put(4,4,zext(t2,8,32));
    s.retire();
}
void op_MOVZX_25228c27ffd9cbbe(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(4,4),1);
    s.put(12,4,zext(t0,8,32));
    s.retire();
}
void op_MOVZX_2572b60acbef334e(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(28,4),1);
    s.put(0,4,zext(t0,8,32));
    s.retire();
}
void op_MOVZX_257f6212c2c769ed(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(12,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,2);
    s.put(8,4,zext(t2,16,32));
    s.retire();
}
void op_MOVZX_26d6d45ae738a68e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(8,4,zext(t1,8,32));
    s.retire();
}
void op_MOVZX_273888007b117064(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.put(12,4,zext(s.reg(12,2),16,32));
    s.retire();
}
void op_MOVZX_28e0df646e10a18b(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,2);
    s.put(4,4,zext(t2,16,32));
    s.retire();
}
void op_MOVZX_28ebd19e59291e39(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,2);
    s.put(0,4,zext(t3,16,32));
    s.retire();
}
void op_MOVZX_290fe37e127f91a8(Client& m,u32 pc) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=s.load(s.reg(20,4),1);
    s.put(8,4,zext(t0,8,32));
    s.retire();
}
void op_MOVZX_2951a16ada08129a(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,1);
    s.put(0,4,zext(t2,8,32));
    s.retire();
}
void op_MOVZX_29f376b6c28b3cef(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(12,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,1);
    s.put(0,4,zext(t3,8,32));
    s.retire();
}
void op_MOVZX_2a6859b34d6f507b(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,2);
    s.put(28,4,zext(t1,16,32));
    s.retire();
}
void op_MOVZX_2af152369449d637(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,2);
    s.put(8,4,zext(t2,16,32));
    s.retire();
}
void op_MOVZX_2b21209c1fa85a1b(Client& m,u32 pc,Word p0) {
    Step s(m,pc,7);
    s.put(8,4,zext(s.load(p0,1),8,32));
    s.retire();
}
void op_MOVZX_2b265d1c5717ecdf(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.load(t0,2);
    s.put(4,4,zext(t1,16,32));
    s.retire();
}
void op_MOVZX_2b79a46d2d1c0794(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,2);
    s.put(0,4,zext(t2,16,32));
    s.retire();
}
void op_MOVZX_2d3f3ae54fc68b59(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(0,4),2);
    s.put(0,4,zext(t0,16,32));
    s.retire();
}
void op_MOVZX_2d916d3e80cd1cc4(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.load(t0,2);
    s.put(24,4,zext(t1,16,32));
    s.retire();
}
void op_MOVZX_2ec18e8020a672f6(Client& m,u32 pc) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=s.load(s.reg(8,4),1);
    s.put(28,2,zext(t0,8,16));
    s.retire();
}
void op_MOVZX_2efa4d34a0b2ee0a(Client& m,u32 pc) {
    Step s(m,pc,4);
    s.put(4,2,zext(s.reg(0,1),8,16));
    s.retire();
}
void op_MOVZX_2fc0e4ce94d288c5(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(28,4),2);
    s.put(4,4,zext(t0,16,32));
    s.retire();
}
void op_MOVZX_2feb45e2aff1c2b0(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(28,4,zext(t1,8,32));
    s.retire();
}
void op_MOV_202930de913d7183(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(12,1);
    s.store(t0,1,t1);
    s.retire();
}
void op_MOV_205dfd1a48f60c7e(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(28,4);
    s.store(t0,4,t1);
    s.retire();
}
void op_MOV_207f7fd60cba9633(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(28,4,t2);
    s.retire();
}
void op_MOV_20b0037a5d6e4aa0(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,1);
    s.put(12,1,t2);
    s.retire();
}
void op_MOV_20c4118af4992754(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(20,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(0,4,t2);
    s.retire();
}
void op_MOV_20dd061348e4ad09(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(20,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(0,4);
    s.store(t1,4,t2);
    s.retire();
}
void op_MOV_20edd971e5a2bda9(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(20,4),4);
    s.put(0,4,t0);
    s.retire();
}
void op_MOV_20f45fe2e23ca33b(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=p1;
    s.store(t0,2,t1);
    s.retire();
}
void op_MOV_21175e371713ab7d(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(8,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(0,4,t3);
    s.retire();
}
void op_MOV_2118c6e733448531(Client& m,u32 pc) {
    Step s(m,pc,2);
    s.put(4,1,s.reg(8,1));
    s.retire();
}
void op_MOV_21338529e6256921(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.reg(28,2);
    s.store(s.reg(4,4),2,t0);
    s.retire();
}
void op_MOV_21418d63f246dc82(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=p0;
    s.store(s.reg(24,4),1,t0);
    s.retire();
}
void op_MOV_2144823340cf090b(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(0,1,t1);
    s.retire();
}
void op_MOV_214acb69ba22a3b2(Client& m,u32 pc,Word p0) {
    HeaderStep s(m,pc,5);
    s.put(0,4,s.load(p0,4));
    s.retire();
}
void op_MOV_2153e684fcc3685b(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.reg(8,4);
    s.store(s.reg(20,4),4,t0);
    s.retire();
}
void op_MOV_2215b457095c420c(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(4,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.reg(4,1);
    s.store(t2,1,t3);
    s.retire();
}
void op_MOV_2251b83d72e68339(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    [[maybe_unused]] const Word t2=s.reg(12,4);
    s.store(t1,4,t2);
    s.retire();
}
void op_MOV_22595f764ac49d83(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(12,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.reg(4,4);
    s.store(t2,4,t3);
    s.retire();
}
void op_MOV_226c48459572eed4(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,1);
    s.put(0,1,t2);
    s.retire();
}
void op_MOV_2279e4682a87b944(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,1);
    s.put(12,1,t2);
    s.retire();
}
void op_MOV_229ece749fbce709(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    s.put(20,4,s.load(p0,4));
    s.retire();
}
void op_MOV_22ae060e703f9f9b(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(8,4,t1);
    s.retire();
}
void op_MOV_22bdc559141fb628(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(8,4,t1);
    s.retire();
}
void op_MOV_22c0a44ac7101943(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.reg(0,2);
    s.store(s.reg(12,4),2,t0);
    s.retire();
}
void op_MOV_22eb1e3babbedf3b(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(24,4),2);
    s.put(12,2,t0);
    s.retire();
}
void op_MOV_233c85fd1f81d553(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(4,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(12,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(12,4,t3);
    s.retire();
}
void op_MOV_23642cbca0e66f48(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(20,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(4,4,t3);
    s.retire();
}
void op_MOV_23af1230511fb015(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(8,4);
    s.store(t0,4,t1);
    s.retire();
}
void op_MOV_23baafede20deab7(Client& m,u32 pc) {
    Step s(m,pc,2);
    s.put(12,4,s.reg(8,4));
    s.retire();
}
void op_MOV_243bf189e43de717(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(4,4,t1);
    s.retire();
}
void op_MOV_2450da1d1bf0c8cd(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(0,1,t1);
    s.retire();
}
void op_MOV_2458c212c60a4b81(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(0,4),2);
    s.put(0,2,t0);
    s.retire();
}
void op_MOV_246410321339df4d(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.put(4,2,s.reg(8,2));
    s.retire();
}
void op_MOV_248b1f7c3fc7cd5a(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(4,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(20,4,t3);
    s.retire();
}
void op_MOV_248dc453c62c2127(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(4,4,t2);
    s.retire();
}
void op_MOV_24ea91414201b72c(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(4,4,t2);
    s.retire();
}
void op_MOV_24f03338e509ab7b(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(12,1,t1);
    s.retire();
}
void op_MOV_2516b5bb206b4205(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,11);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    [[maybe_unused]] const Word t2=p2;
    s.store(t1,4,t2);
    s.retire();
}
void op_MOV_25189981feb5ff26(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(28,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.reg(0,1);
    s.store(t2,1,t3);
    s.retire();
}
void op_MOV_252e6035fd898908(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(12,4,t1);
    s.retire();
}
void op_MOV_254667538da97499(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,1);
    s.put(8,1,t2);
    s.retire();
}
void op_MOV_256a403c786561be(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,1);
    s.put(0,1,t3);
    s.retire();
}
void op_MOV_257dc0dcd7870a7c(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(8,4,t2);
    s.retire();
}
void op_MOV_25ce95df7fa49148(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.reg(20,2);
    s.store(s.reg(4,4),2,t0);
    s.retire();
}
void op_MOV_25dfb9335836c445(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(12,4,t2);
    s.retire();
}
void op_MOV_25e6574bf69c9b99(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(20,4,t2);
    s.retire();
}
void op_MOV_25fe1c6ce3953f0e(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(24,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(28,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(24,4,t3);
    s.retire();
}
void op_MOV_261c44c106316ff2(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(28,4);
    s.store(t0,4,t1);
    s.retire();
}
void op_MOV_264dc375389255d2(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(12,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(0,4,t3);
    s.retire();
}
void op_MOV_26629d655a7b6d8a(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,1);
    s.put(12,1,t2);
    s.retire();
}
void op_MOV_266db90f16566679(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(12,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(0,1);
    s.store(t1,1,t2);
    s.retire();
}
void op_MOV_2697db2b9705d277(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put(0,1,t1);
    s.retire();
}
void op_MOV_26f86c357500c848(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
    s.put(0,4,t0);
    s.retire();
}
void op_MOV_26fbd7deb0c562c2(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(24,4,t2);
    s.retire();
}
void op_MOV_270aecc2f9845892(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(12,4);
    s.store(s.reg(12,4),4,t0);
    s.retire();
}
void op_MOV_270c34913700d294(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(12,4,t2);
    s.retire();
}
void op_MOV_275cb405bd704cc5(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(13,1);
    s.store(t1,1,t2);
    s.retire();
}
void op_MOV_2764b4cf6f05e7bf(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(12,4),4);
    s.put(20,4,t0);
    s.retire();
}
void op_MOV_27681c239cf725eb(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,2);
    s.put(0,2,t2);
    s.retire();
}
void op_MOV_27b85aa26972f7de(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(24,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(12,4,t3);
    s.retire();
}
void op_MOV_27d1a1dfd94dd65d(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=mul(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    [[maybe_unused]] const Word t2=p1;
    s.store(t1,2,t2);
    s.retire();
}
void op_MOV_2805af1bed466eea(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.reg(0,1);
    s.store(s.reg(20,4),1,t0);
    s.retire();
}
void op_MOV_2817d501d93a22aa(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.reg(8,2);
    s.store(t0,2,t1);
    s.retire();
}
void op_MOV_282335f065ef333b(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(12,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(8,4);
    s.store(t1,4,t2);
    s.retire();
}
void op_MOV_282ca9838f969b0d(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.reg(4,2);
    s.store(t2,2,t3);
    s.retire();
}
void op_MOV_28823abae412ce0e(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.reg(4,4);
    s.store(s.reg(20,4),4,t0);
    s.retire();
}
void op_MOV_28bcb895a91bcf94(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(24,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(12,4,t3);
    s.retire();
}
void op_MOV_28e06c2b1ad369b0(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(28,4,t2);
    s.retire();
}
void op_MOV_28e7627b7e63bed6(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(12,4),1);
    s.put(12,1,t0);
    s.retire();
}
void op_MOV_2910eb76dc0a1d1b(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(4,4);
    s.store(t1,4,t2);
    s.retire();
}
void op_MOV_29123d7348e0bea5(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(0,4,t2);
    s.retire();
}
void op_MOV_29259d6d6a22b5bd(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(8,4,t2);
    s.retire();
}
void op_MOV_298bf1e49974f622(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.reg(24,2);
    s.store(s.reg(12,4),2,t0);
    s.retire();
}
void op_MOV_29b490a234c05489(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=s.load(s.reg(4,4),2);
    s.put(0,2,t0);
    s.retire();
}
void op_MOV_29b5b2cbaa3b11e6(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(8,2);
    s.store(t0,2,t1);
    s.retire();
}
void op_MOV_29d2b1b0345d9538(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(4,4,t2);
    s.retire();
}
void op_MOV_29df8d209ec325b5(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(28,4),4);
    s.put(24,4,t0);
    s.retire();
}
void op_MOV_29e815c09897a665(Client& m,u32 pc) {
    Step s(m,pc,2);
    s.put(8,1,s.reg(0,1));
    s.retire();
}
void op_MOV_2a00140148cbbbfc(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(24,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(12,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(0,4,t3);
    s.retire();
}
void op_MOV_2a379d9b33fe2793(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(20,4,t2);
    s.retire();
}
void op_MOV_2a5455d262baa88d(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(4,4,t2);
    s.retire();
}
void op_MOV_2a95bdb8786d65ae(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
    [[maybe_unused]] const Word t2=p1;
    s.store(t1,4,t2);
    s.retire();
}
void op_MOV_2ab38528b7e2bc04(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(4,4,t2);
    s.retire();
}
void op_MOV_2afbb4d836d0ba80(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(24,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(8,4,t3);
    s.retire();
}
void op_MOV_2b1e1c5c51f9afa3(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(20,4,t3);
    s.retire();
}
void op_MOV_2b69080f55f94670(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(28,4);
    s.store(t0,4,t1);
    s.retire();
}
void op_MOV_2b7e89c578ff13d6(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(24,4);
    s.store(t0,4,t1);
    s.retire();
}
void op_MOV_2ba0d2b277ec2b2e(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(24,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,1);
    s.put(4,1,t3);
    s.retire();
}
void op_MOV_2bd5c99abd0d462b(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(28,4),1);
    s.put(8,1,t0);
    s.retire();
}
void op_MOV_2bde750c18ee4521(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
    s.put(0,4,t0);
    s.retire();
}
void op_MOV_2bfdacfff5f47f58(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=s.reg(0,2);
    s.store(t0,2,t1);
    s.retire();
}
void op_MOV_2c08f11d19cc139e(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(12,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(24,4,t3);
    s.retire();
}
void op_MOV_2c1868edcc4087fd(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(28,4);
    s.store(t1,4,t2);
    s.retire();
}
void op_MOV_2c71dec47a045a14(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(8,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(12,2);
    s.store(t0,2,t1);
    s.retire();
}
void op_MOV_2c9d94e04bb3f761(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(8,1);
    s.store(t1,1,t2);
    s.retire();
}
void op_MOV_2ccf7fbb8691bee0(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(12,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(28,4);
    s.store(t1,4,t2);
    s.retire();
}
void op_MOV_2cd723028c89f7d4(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(24,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(0,4,t3);
    s.retire();
}
void op_MOV_2d0eafa093b91b05(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(4,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
    [[maybe_unused]] const Word t2=p1;
    s.store(t1,1,t2);
    s.retire();
}
void op_MOV_2d190929013b9288(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(20,4,t2);
    s.retire();
}
void op_MOV_2d37e52d92e3c95b(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(4,4);
    s.store(t1,4,t2);
    s.retire();
}
void op_MOV_2d3ac6c0f6962629(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(28,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.load(t2,4);
    s.put(0,4,t3);
    s.retire();
}
void op_MOV_2da6d787c898c2b3(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(4,1);
    s.store(t1,1,t2);
    s.retire();
}
void op_MOV_2dc47089a9e3e3fa(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.reg(20,4);
    s.store(s.reg(24,4),4,t0);
    s.retire();
}
void op_MOV_2df85366f2406796(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(8,4),4);
    s.put(24,4,t0);
    s.retire();
}
void op_MOV_2e712f79c888448b(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(4,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    [[maybe_unused]] const Word t3=s.reg(0,4);
    s.store(t2,4,t3);
    s.retire();
}
void op_MOV_2e777cf97318bfce(Client& m,u32 pc) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(0,4),1);
    s.put(8,1,t0);
    s.retire();
}
void op_MOV_2ebc3323a5dbda26(Client& m,u32 pc,Word p0,Word p1) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(4,4,t2);
    s.retire();
}
void op_MOV_2eef2cbc143a44d4(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,4);
    s.put(28,4,t2);
    s.retire();
}
void op_MOV_2f3739f202ba10d4(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(8,2);
    s.store(t1,2,t2);
    s.retire();
}
void op_MOV_2f8a15921336d44f(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
    [[maybe_unused]] const Word t2=s.load(t1,1);
    s.put(0,1,t2);
    s.retire();
}
void op_MOV_2f8dea35f9b4bebe(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=mul(s.reg(12,4),p0,32);
    [[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
    [[maybe_unused]] const Word t2=s.reg(0,4);
    s.store(t1,4,t2);
    s.retire();
}
void op_MOV_2fcdc190fbf3da8b(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
    [[maybe_unused]] const Word t1=s.reg(28,4);
    s.store(t0,4,t1);
    s.retire();
}
void op_MOV_2fedb1b89e3e62d5(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.put(28,4,t1);
    s.retire();
}
void op_MULSS_2004611ffef177c0(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    sse32::mem(m,s,pc,sse32::Op::mul,1,u32(p0));
}
void op_MULSS_23a18fd6f543d4dd(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::mul,0,6);
}
void op_MULSS_24d0e45f3958df5e(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::mul,5,4);
}
void op_MULSS_2680d77b52aa57b9(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    sse32::mem(m,s,pc,sse32::Op::mul,4,u32(p0+s.reg(8,4)));
}
void op_MULSS_26a4501b5a5b34f7(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    sse32::mem(m,s,pc,sse32::Op::mul,2,u32(p0+s.reg(4,4)));
}
void op_MULSS_26b9058d44827a05(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    sse32::mem(m,s,pc,sse32::Op::mul,0,u32(p0+s.reg(24,4)));
}
void op_MULSS_27ae701fd1a1bca7(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    sse32::mem(m,s,pc,sse32::Op::mul,1,u32(p0+s.reg(16,4)));
}
void op_MULSS_29622888d537543b(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::mul,5,2);
}
void op_MULSS_29f99dff6fde80c9(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::mul,4,1);
}
void op_MULSS_2a2624348cbbaddd(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    sse32::mem(m,s,pc,sse32::Op::mul,1,u32(p0+s.reg(24,4)));
}
void op_MULSS_2b4dcd89d7e77327(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::mul,3,7);
}
void op_MULSS_2bfe2396cb7074f4(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    sse32::mem(m,s,pc,sse32::Op::mul,0,u32(p0+s.reg(12,4)));
}
void op_MULSS_2e120ae4cf276fd1(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::mul,1,7);
}
void op_NEG_26a80bf7763013d9(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,not_equal(s.reg(24,4),p0,32));
    s.set_flag(516,((p0^s.reg(24,4)^(p0-s.reg(24,4)))>>4)&1);
    s.set_flag(523,sborrow(p0,s.reg(24,4),32));
    s.put(24,4,negate(s.reg(24,4),32));
    s.set_flag(519,sless(s.reg(24,4),p0,32));
    s.set_flag(518,equal(s.reg(24,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(24,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.retire();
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
void op_NOT_22bc0b0a2afeb37a(Client& m,u32 pc) {
    Step s(m,pc,2);
    s.put(28,4,invert(s.reg(28,4),32));
    s.retire();
}
void op_NOT_2664c980a12f727b(Client& m,u32 pc) {
    Step s(m,pc,2);
    s.put(4,4,invert(s.reg(4,4),32));
    s.retire();
}
void op_NOT_2ea50c5a057c9e3e(Client& m,u32 pc) {
    Step s(m,pc,2);
    s.put(20,4,invert(s.reg(20,4),32));
    s.retire();
}
void op_OR_20849395dc3c9ed6(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(8,4,bit_or(s.reg(8,4),s.reg(20,4),32));
    s.set_flag(519,sless(s.reg(8,4),p0,32));
    s.set_flag(518,equal(s.reg(8,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_OR_2356475ad975d141(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(0,4,bit_or(s.reg(0,4),s.reg(28,4),32));
    s.set_flag(519,sless(s.reg(0,4),p0,32));
    s.set_flag(518,equal(s.reg(0,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(0,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_OR_26814cf5b0e2ee57(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    s.set_flag(512,p1);
    s.set_flag(523,p1);
    [[maybe_unused]] const Word t3=s.load(t0,4);
    s.put(28,4,bit_or(s.reg(28,4),t3,32));
    s.set_flag(519,sless(s.reg(28,4),p1,32));
    s.set_flag(518,equal(s.reg(28,4),p1,32));
    [[maybe_unused]] const Word t7=bit_and(s.reg(28,4),p2,32);
    [[maybe_unused]] const Word t8=popcount(t7,32);
    [[maybe_unused]] const Word t9=bit_and(t8,p3,8);
    s.set_flag(514,equal(t9,p1,8));
    s.invalidate(516);
    s.retire();
}
void op_OR_26ee94d6cd4a04ee(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    s.set_flag(512,p1);
    s.set_flag(523,p1);
    [[maybe_unused]] const Word t3=s.load(t0,4);
    s.put(0,4,bit_or(s.reg(0,4),t3,32));
    s.set_flag(519,sless(s.reg(0,4),p1,32));
    s.set_flag(518,equal(s.reg(0,4),p1,32));
    [[maybe_unused]] const Word t7=bit_and(s.reg(0,4),p2,32);
    [[maybe_unused]] const Word t8=popcount(t7,32);
    [[maybe_unused]] const Word t9=bit_and(t8,p3,8);
    s.set_flag(514,equal(t9,p1,8));
    s.invalidate(516);
    s.retire();
}
void op_OR_27044b470b99d59b(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,4);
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
void op_OR_2a209a610e0e3b97(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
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
    [[maybe_unused]] const Word t11=bit_and(t10,p4,8);
    s.set_flag(514,equal(t11,p1,8));
    s.invalidate(516);
    s.retire();
}
void op_OR_2a5416bae4dbb2ec(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(0,2,p1);
    s.set_flag(519,sless(s.reg(0,2),p0,16));
    s.set_flag(518,equal(s.reg(0,2),p0,16));
    [[maybe_unused]] const Word t5=bit_and(s.reg(0,2),p2,16);
    [[maybe_unused]] const Word t6=popcount(t5,16);
    [[maybe_unused]] const Word t7=bit_and(t6,p3,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_OR_2b1bf855d7915fb4(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(28,4),p0,32);
    [[maybe_unused]] const Word t1=add(p1,t0,32);
    s.set_flag(512,p2);
    s.set_flag(523,p2);
    [[maybe_unused]] const Word t4=s.load(t1,1);
    s.put(4,1,bit_or(s.reg(4,1),t4,8));
    s.set_flag(519,sless(s.reg(4,1),p2,8));
    s.set_flag(518,equal(s.reg(4,1),p2,8));
    [[maybe_unused]] const Word t8=bit_and(s.reg(4,1),p3,8);
    [[maybe_unused]] const Word t9=popcount(t8,8);
    [[maybe_unused]] const Word t10=bit_and(t9,p4,8);
    s.set_flag(514,equal(t10,p2,8));
    s.invalidate(516);
    s.retire();
}
void op_OR_2f734c7ad537b6b6(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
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
void op_ROR_21bd87f69bb7e656(Client& m,u32 pc,Word p0) {
    Step s(m,pc,3);
    rotate_reg<Rotate::right,4>(s,24,p0);
    s.retire();
}
void op_SAR_2adbae853a58be72(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,bit_and(s.reg(8,1),p0,8));
    s.set_flag(523,p1);
    s.put(8,1,sar(s.reg(8,1),p0,8));
    s.set_flag(519,sless(s.reg(8,1),p1,8));
    s.set_flag(518,equal(s.reg(8,1),p1,8));
    [[maybe_unused]] const Word t5=bit_and(s.reg(8,1),p2,8);
    [[maybe_unused]] const Word t6=popcount(t5,8);
    [[maybe_unused]] const Word t7=bit_and(t6,p0,8);
    s.set_flag(514,equal(t7,p1,8));
    s.invalidate(512);
    s.invalidate(516);
    s.invalidate(523);
    s.retire();
}
void op_SAR_2cda8d0dfee30f21(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=bit_and(s.reg(20,4),p0,32);
    s.set_flag(512,not_equal(t0,p1,32));
    s.set_flag(523,p1);
    s.put(20,4,sar(s.reg(20,4),p0,32));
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
void op_SBB_25283276385f01ee(Client& m,u32 pc) {
    Step s(m,pc,2);
    carry_reg<Carry::subtract,4>(s,12,s.reg(8,4));
    s.retire();
}
void op_SETNZ_205316a8e5874ea7(Client& m,u32 pc) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=bool_negate(s.flag(518));
    s.put(8,1,t0);
    s.retire();
}
void op_SHLD_21f7d25a0bef9093(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    double_shift_reg<DoubleShift::left>(s,12,20,p0);
    s.retire();
}
void op_SHLD_2e0bcf8c2b5d5632(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    double_shift_reg<DoubleShift::left>(s,20,8,p0);
    s.retire();
}
void op_SHLD_2f1201badeae26dc(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    double_shift_reg<DoubleShift::left>(s,4,0,p0);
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
void op_SHRD_2c4fc9ad85a0dfd1(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    double_shift_reg<DoubleShift::right>(s,0,8,p0);
    s.retire();
}
void op_SHR_2170fdd3fcb40212(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=bit_and(p0,p1,32);
    [[maybe_unused]] const Word t1=s.reg(4,2);
    s.put(4,2,shr(s.reg(4,2),t0,16));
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
    [[maybe_unused]] const Word t23=sless(s.reg(4,2),p2,16);
    [[maybe_unused]] const Word t24=bool_negate(t22);
    [[maybe_unused]] const Word t25=bit_and(t24,s.prior_flag(519),8);
    [[maybe_unused]] const Word t26=bit_and(t22,t23,8);
    s.set_flag(519,bit_or(t25,t26,8));
    [[maybe_unused]] const Word t28=equal(s.reg(4,2),p2,16);
    [[maybe_unused]] const Word t29=bool_negate(t22);
    [[maybe_unused]] const Word t30=bit_and(t29,s.prior_flag(518),8);
    [[maybe_unused]] const Word t31=bit_and(t22,t28,8);
    s.set_flag(518,bit_or(t30,t31,8));
    [[maybe_unused]] const Word t33=bit_and(s.reg(4,2),p4,16);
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
void op_SHR_2462ec998fe94656(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=bit_and(s.reg(4,1),p0,8);
    [[maybe_unused]] const Word t1=s.reg(12,4);
    s.put(12,4,shr(s.reg(12,4),t0,32));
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
    [[maybe_unused]] const Word t23=sless(s.reg(12,4),p1,32);
    [[maybe_unused]] const Word t24=bool_negate(t22);
    [[maybe_unused]] const Word t25=bit_and(t24,s.prior_flag(519),8);
    [[maybe_unused]] const Word t26=bit_and(t22,t23,8);
    s.set_flag(519,bit_or(t25,t26,8));
    [[maybe_unused]] const Word t28=equal(s.reg(12,4),p1,32);
    [[maybe_unused]] const Word t29=bool_negate(t22);
    [[maybe_unused]] const Word t30=bit_and(t29,s.prior_flag(518),8);
    [[maybe_unused]] const Word t31=bit_and(t22,t28,8);
    s.set_flag(518,bit_or(t30,t31,8));
    [[maybe_unused]] const Word t33=bit_and(s.reg(12,4),p3,32);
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
void op_SUBSS_2353cdc2ab8fac0a(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::sub,0,3);
}
void op_SUBSS_256ba9c5473a6234(Client& m,u32 pc,Word p0) {
    Step s(m,pc,5);
    sse32::mem(m,s,pc,sse32::Op::sub,5,u32(p0+s.reg(0,4)));
}
void op_SUBSS_27bc0606855fd082(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::sub,4,6);
}
void op_SUBSS_280bc241bc6f6f0c(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::sub,5,3);
}
void op_SUBSS_2ad95951925c6489(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    sse32::mem(m,s,pc,sse32::Op::sub,5,u32(p0+s.reg(12,4)));
}
void op_SUBSS_2c2100da3fcd1eae(Client& m,u32 pc) {
    Step s(m,pc,4);
    sse32::reg(m,s,pc,sse32::Op::sub,4,5);
}
void op_SUBSS_2e4998d5ec5cea9d(Client& m,u32 pc,Word p0) {
    Step s(m,pc,6);
    sse32::mem(m,s,pc,sse32::Op::sub,4,u32(p0+s.reg(16,4)+s.reg(4,4)*1));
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
void op_SUB_2546af3f5e2808b2(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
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
void op_SUB_2559d27701624d73(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,less(s.reg(28,4),s.reg(12,4),32));
    s.set_flag(516,((s.reg(28,4)^s.reg(12,4)^(s.reg(28,4)-s.reg(12,4)))>>4)&1);
    s.set_flag(523,sborrow(s.reg(28,4),s.reg(12,4),32));
    s.put(28,4,sub(s.reg(28,4),s.reg(12,4),32));
    s.set_flag(519,sless(s.reg(28,4),p0,32));
    s.set_flag(518,equal(s.reg(28,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(28,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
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
void op_SUB_26cb235b454020e8(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,less(s.reg(20,4),s.reg(0,4),32));
    s.set_flag(516,((s.reg(20,4)^s.reg(0,4)^(s.reg(20,4)-s.reg(0,4)))>>4)&1);
    s.set_flag(523,sborrow(s.reg(20,4),s.reg(0,4),32));
    s.put(20,4,sub(s.reg(20,4),s.reg(0,4),32));
    s.set_flag(519,sless(s.reg(20,4),p0,32));
    s.set_flag(518,equal(s.reg(20,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.retire();
}
void op_SUB_29842907ba35f8ac(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    s.set_flag(512,less(s.load(p0,4),s.reg(0,4),32));
    s.set_flag(516,((s.load(p0,4)^s.reg(0,4)^(s.load(p0,4)-s.reg(0,4)))>>4)&1);
    s.set_flag(523,sborrow(s.load(p0,4),s.reg(0,4),32));
    s.store(p0,4,sub(s.load(p0,4),s.reg(0,4),32));
    s.set_flag(519,sless(s.load(p0,4),p1,32));
    s.set_flag(518,equal(s.load(p0,4),p1,32));
    [[maybe_unused]] const Word t5=bit_and(s.load(p0,4),p2,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p3,8);
    s.set_flag(514,equal(t7,p1,8));
    s.retire();
}
void op_SUB_2a125cd83b742802(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    s.set_flag(512,less(s.reg(0,2),s.reg(28,2),16));
    s.set_flag(516,((s.reg(0,2)^s.reg(28,2)^(s.reg(0,2)-s.reg(28,2)))>>4)&1);
    s.set_flag(523,sborrow(s.reg(0,2),s.reg(28,2),16));
    s.put(0,2,sub(s.reg(0,2),s.reg(28,2),16));
    s.set_flag(519,sless(s.reg(0,2),p0,16));
    s.set_flag(518,equal(s.reg(0,2),p0,16));
    [[maybe_unused]] const Word t5=bit_and(s.reg(0,2),p1,16);
    [[maybe_unused]] const Word t6=popcount(t5,16);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.retire();
}
void op_SUB_2a7615b2d7e778b1(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,3);
    s.set_flag(512,less(s.reg(8,4),p0,32));
    s.set_flag(516,((s.reg(8,4)^p0^(s.reg(8,4)-p0))>>4)&1);
    s.set_flag(523,sborrow(s.reg(8,4),p0,32));
    s.put(8,4,sub(s.reg(8,4),p0,32));
    s.set_flag(519,sless(s.reg(8,4),p0,32));
    s.set_flag(518,equal(s.reg(8,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(8,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.retire();
}
void op_SUB_2a7e9fb546c28495(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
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
void op_SUB_2a957e2049d5ed48(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,4);
    s.set_flag(512,less(t1,s.reg(12,4),32));
    s.set_flag(516,((t1^s.reg(12,4)^(t1-s.reg(12,4)))>>4)&1);
    s.set_flag(523,sborrow(t1,s.reg(12,4),32));
    [[maybe_unused]] const Word t4=sub(t1,s.reg(12,4),32);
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
void op_SUB_2ac2f4651fdaf9e6(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    [[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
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
void op_SUB_2ca998d7582dbcda(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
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
void op_SUB_2e475d1f2c25b756(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(24,4),p0,32);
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
void op_TEST_20d5c7371acd9263(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    [[maybe_unused]] const Word t2=bit_and(s.reg(20,4),s.reg(0,4),32);
    s.set_flag(519,sless(t2,p0,32));
    s.set_flag(518,equal(t2,p0,32));
    [[maybe_unused]] const Word t5=bit_and(t2,p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_TEST_220e494766197712(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    [[maybe_unused]] const Word t2=s.load(s.reg(28,4),4);
    [[maybe_unused]] const Word t3=bit_and(t2,p1,32);
    s.set_flag(519,sless(t3,p0,32));
    s.set_flag(518,equal(t3,p0,32));
    [[maybe_unused]] const Word t6=bit_and(t3,p2,32);
    [[maybe_unused]] const Word t7=popcount(t6,32);
    [[maybe_unused]] const Word t8=bit_and(t7,p3,8);
    s.set_flag(514,equal(t8,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_TEST_245d373634f733ab(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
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
void op_TEST_252c74eff9f3ccca(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    [[maybe_unused]] const Word t2=s.load(s.reg(28,4),4);
    [[maybe_unused]] const Word t3=bit_and(t2,s.reg(20,4),32);
    s.set_flag(519,sless(t3,p0,32));
    s.set_flag(518,equal(t3,p0,32));
    [[maybe_unused]] const Word t6=bit_and(t3,p1,32);
    [[maybe_unused]] const Word t7=popcount(t6,32);
    [[maybe_unused]] const Word t8=bit_and(t7,p2,8);
    s.set_flag(514,equal(t8,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_TEST_26cafab037b729d2(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4,Word p5) {
    Step s(m,pc,5);
    [[maybe_unused]] const Word t0=add(p0,s.reg(0,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(12,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.set_flag(512,p2);
    s.set_flag(523,p2);
    [[maybe_unused]] const Word t5=s.load(t2,1);
    [[maybe_unused]] const Word t6=bit_and(t5,p3,8);
    s.set_flag(519,sless(t6,p2,8));
    s.set_flag(518,equal(t6,p2,8));
    [[maybe_unused]] const Word t9=bit_and(t6,p4,8);
    [[maybe_unused]] const Word t10=popcount(t9,8);
    [[maybe_unused]] const Word t11=bit_and(t10,p5,8);
    s.set_flag(514,equal(t11,p2,8));
    s.invalidate(516);
    s.retire();
}
void op_TEST_287b984e13152ed1(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    [[maybe_unused]] const Word t2=s.load(s.reg(8,4),1);
    [[maybe_unused]] const Word t3=bit_and(t2,s.reg(0,1),8);
    s.set_flag(519,sless(t3,p0,8));
    s.set_flag(518,equal(t3,p0,8));
    [[maybe_unused]] const Word t6=bit_and(t3,p1,8);
    [[maybe_unused]] const Word t7=popcount(t6,8);
    [[maybe_unused]] const Word t8=bit_and(t7,p2,8);
    s.set_flag(514,equal(t8,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_TEST_28cd813b7794b195(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    [[maybe_unused]] const Word t1=mul(s.reg(24,4),p1,32);
    [[maybe_unused]] const Word t2=add(t0,t1,32);
    s.set_flag(512,p2);
    s.set_flag(523,p2);
    [[maybe_unused]] const Word t5=s.load(t2,4);
    [[maybe_unused]] const Word t6=bit_and(t5,s.reg(20,4),32);
    s.set_flag(519,sless(t6,p2,32));
    s.set_flag(518,equal(t6,p2,32));
    [[maybe_unused]] const Word t9=bit_and(t6,p3,32);
    [[maybe_unused]] const Word t10=popcount(t9,32);
    [[maybe_unused]] const Word t11=bit_and(t10,p4,8);
    s.set_flag(514,equal(t11,p2,8));
    s.invalidate(516);
    s.retire();
}
void op_TEST_2a75a19f4273fdeb(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,10);
    [[maybe_unused]] const Word t0=add(s.reg(0,4),p0,32);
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
void op_TEST_2b60558ab8561373(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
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
void op_UCOMISS_2d253ed9530a047a(Client& m,u32 pc,Word p0) {
    Step s(m,pc,8);
    cmp32::mem(m,s,pc,cmp32::Op::ucomiss,1,u32(p0+s.reg(16,4)));
}
void op_UCOMISS_2e19854b5d23dd05(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    cmp32::mem(m,s,pc,cmp32::Op::ucomiss,2,u32(p0+s.reg(12,4)));
}
void op_UCOMISS_2e1d52b4077cac37(Client& m,u32 pc) {
    Step s(m,pc,3);
    cmp32::reg(m,s,pc,cmp32::Op::ucomiss,6,5);
}
void op_UCOMISS_2e3613005876a00b(Client& m,u32 pc,Word p0) {
    Step s(m,pc,4);
    cmp32::mem(m,s,pc,cmp32::Op::ucomiss,0,u32(p0+s.reg(4,4)));
}
void op_XORPS_2a10b3cddc8af271(Client& m,u32 pc) {
    Step s(m,pc,3);
    s.retire();
    m.xmm[4]=xmm_zero;
}
void op_XOR_20845daededc3c68(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(8,1,bit_xor(s.reg(8,1),p1,8));
    s.set_flag(519,sless(s.reg(8,1),p0,8));
    s.set_flag(518,equal(s.reg(8,1),p0,8));
    [[maybe_unused]] const Word t5=bit_and(s.reg(8,1),p2,8);
    [[maybe_unused]] const Word t6=popcount(t5,8);
    [[maybe_unused]] const Word t7=bit_and(t6,p3,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_XOR_21ca82118ae44120(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(28,4),p0,32);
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
void op_XOR_22d6374fb7b54eb1(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(0,1,bit_xor(s.reg(0,1),p1,8));
    s.set_flag(519,sless(s.reg(0,1),p0,8));
    s.set_flag(518,equal(s.reg(0,1),p0,8));
    [[maybe_unused]] const Word t5=bit_and(s.reg(0,1),p2,8);
    [[maybe_unused]] const Word t6=popcount(t5,8);
    [[maybe_unused]] const Word t7=bit_and(t6,p1,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_XOR_233ab932eda2ee19(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3,Word p4) {
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=mul(s.reg(0,4),p0,32);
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
void op_XOR_271e36681dd03854(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(4,4,bit_xor(s.reg(4,4),s.reg(20,4),32));
    s.set_flag(519,sless(s.reg(4,4),p0,32));
    s.set_flag(518,equal(s.reg(4,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_XOR_278117c6c93c6dab(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(4,4,bit_xor(s.reg(4,4),s.reg(24,4),32));
    s.set_flag(519,sless(s.reg(4,4),p0,32));
    s.set_flag(518,equal(s.reg(4,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(4,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_XOR_292a52f046712020(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(28,4,bit_xor(s.reg(28,4),s.reg(24,4),32));
    s.set_flag(519,sless(s.reg(28,4),p0,32));
    s.set_flag(518,equal(s.reg(28,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(28,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_XOR_293faa2b5dbacd98(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(s.reg(20,4),p0,32);
    s.set_flag(512,p1);
    s.set_flag(523,p1);
    [[maybe_unused]] const Word t3=s.load(t0,1);
    [[maybe_unused]] const Word t4=bit_xor(t3,p2,8);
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
void op_XOR_299ae0e822e196ce(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,4);
    [[maybe_unused]] const Word t0=add(p0,s.reg(16,4),32);
    s.set_flag(512,p1);
    s.set_flag(523,p1);
    [[maybe_unused]] const Word t3=s.load(t0,4);
    [[maybe_unused]] const Word t4=bit_xor(t3,s.reg(28,4),32);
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
void op_XOR_2b491229f9fabe87(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,6);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(8,4,bit_xor(s.reg(8,4),p1,32));
    s.set_flag(519,sless(s.reg(8,4),p0,32));
    s.set_flag(518,equal(s.reg(8,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(8,4),p2,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p3,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_XOR_2c36b972352a42b0(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(20,4,bit_xor(s.reg(20,4),s.reg(28,4),32));
    s.set_flag(519,sless(s.reg(20,4),p0,32));
    s.set_flag(518,equal(s.reg(20,4),p0,32));
    [[maybe_unused]] const Word t5=bit_and(s.reg(20,4),p1,32);
    [[maybe_unused]] const Word t6=popcount(t5,32);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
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
void op_XOR_2d8f668fceb35062(Client& m,u32 pc,Word p0,Word p1,Word p2) {
    Step s(m,pc,2);
    s.set_flag(512,p0);
    s.set_flag(523,p0);
    s.put(0,1,bit_xor(s.reg(0,1),s.reg(8,1),8));
    s.set_flag(519,sless(s.reg(0,1),p0,8));
    s.set_flag(518,equal(s.reg(0,1),p0,8));
    [[maybe_unused]] const Word t5=bit_and(s.reg(0,1),p1,8);
    [[maybe_unused]] const Word t6=popcount(t5,8);
    [[maybe_unused]] const Word t7=bit_and(t6,p2,8);
    s.set_flag(514,equal(t7,p0,8));
    s.invalidate(516);
    s.retire();
}
void op_XOR_2e08a960c6dda2e1(Client& m,u32 pc,Word p0,Word p1,Word p2,Word p3) {
    Step s(m,pc,3);
    [[maybe_unused]] const Word t0=add(s.reg(12,4),p0,32);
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
}
