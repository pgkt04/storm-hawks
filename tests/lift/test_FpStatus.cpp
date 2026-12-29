#include "fp_status.hpp"

namespace {
using namespace pcode;
using S = FpStatus;
constexpr Status ok = Status::ok;
constexpr std::uint64_t j = std::uint64_t{1} << 63;
constexpr F80 raw(u16 se, std::uint64_t sig) {
    F80 x{};
    for (unsigned i=0; i<8; ++i) x.bytes[i] = static_cast<u8>(sig >> (8*i));
    x.bytes[8] = static_cast<u8>(se); x.bytes[9] = static_cast<u8>(se >> 8);
    return x;
}
constexpr F80 one = raw(0x3fff,j), minus_one = raw(0xbfff,j), zero = raw(0,0);

constexpr bool controls() {
    S s;
    if (s.begin() != S::bad_phase || s.initialized()) return false;
    // No reserved PC, legacy infinity-control, missing canonical bit, or SF w/o IE.
    for (unsigned rc=0; rc!=4; ++rc) for (unsigned pc=0; pc!=4; ++pc) {
        const auto cw = static_cast<u16>(0x007f | pc<<8 | rc<<10);
        if (pc==1) { if (s.restore(cw,0) != S::bad_control) return false; continue; }
        if (s.restore(cw,0) != ok || unsigned(s.rounding()) != rc ||
            s.precision_bits() != (pc==0 ? 24u : pc==2 ? 53u : 64u)) return false;
    }
    const auto old = s.control();
    return s.restore(0x137f,0) == S::bad_control && s.restore(0x033f,0) == S::bad_control &&
           s.restore(0x037f,0x40) == S::bad_status && s.restore(0x037f,0x80) == S::bad_status &&
           s.restore(0x037e,1) == S::bad_status && s.restore(0x037e,0x81) == S::bad_status &&
           s.control() == old && s.status() == 0;
}
static_assert(controls());

constexpr bool exceptions() {
    S s;
    // TOS=7, C3+C0, C1 set. Keep these and masked old OE sticky across faults.
    constexpr u16 old = 0x7b08;
    if (s.restore(0x037d,old)!=ok || s.begin()!=ok || s.begin()!=S::bad_phase ||
        s.set_control(0x037f)!=S::bad_phase || s.restore(0x037f,0)!=S::bad_phase ||
        s.admit_operand(S::OperandException::denormal)!=S::result_suppressed ||
        s.commit()!=S::bad_phase || s.pending()!=0 || s.status()!=old) return false;
    s.abort();
    if (s.status()!=old || s.begin()!=ok ||
        s.admit_operand(S::OperandException::denormal)!=S::result_suppressed ||
        s.commit_fault()!=ok || s.status()!=(old|0x8082) || s.pending()!=2 ||
        s.begin()!=S::pending_exception || s.set_control(0x037f)!=ok ||
        s.sticky()!=10 || s.pending()!=0 || s.status()!=(old|2)) return false;
    // Unmask an already-sticky OE: pending state is reconstructed without an operation.
    if (s.set_control(0x0377)!=ok || s.pending()!=8 || s.begin()!=S::pending_exception) return false;
    if (s.restore(0x037f,old)!=ok || s.begin()!=ok ||
        s.admit_operand(S::OperandException::denormal)!=ok || s.admit_exact_result()!=ok ||
        s.commit_with_top(7,0)!=ok || s.status()!=0x410a) return false;
    if (s.begin()!=ok || s.admit_arithmetic_rne(ok,true,true)!=ok || s.status()!=0x410a ||
        s.commit()!=ok || s.status()!=0x432a) return false;
    if (s.begin()!=ok || s.admit_arithmetic_rne(ok,true,false)!=ok || s.commit()!=ok ||
        s.status()!=0x412a) return false;
    if (s.begin()!=ok || s.admit_exact_result()!=ok || s.commit_with_top(4,3)!=S::unsupported ||
        s.commit()!=S::bad_phase) return false;
    s.abort();
    return s.status()==0x412a;
}
static_assert(exceptions());

// Sufficient (deliberately incomplete) exactness proofs across PC/RC.
constexpr bool exact() {
    S s;
    for (unsigned rc=0; rc!=4; ++rc) {
        if (s.restore(static_cast<u16>(0x007f | rc<<10),0)!=ok || s.begin()!=ok) return false;
        if (s.qualify_widen(F32{0x80000000u})!=ok || s.qualify_widen(F32{0x7f7fffffu})!=ok ||
            s.qualify_narrow(raw(0x407e,0xffffff0000000000ULL))!=ok ||
            s.qualify_add(one,raw(0x3fe8,j))!=ok || // 1 + 2^-23, exactly binary24
            s.qualify_mul(raw(0x3fff,j|(j>>1)),raw(0x3fff,j|(j>>1)))!=ok) return false;
        const auto cancel = s.qualify_add(one,minus_one);
        if (cancel != (rc==1 ? S::unsupported : ok)) return false;
        s.abort();
    }
    if (s.restore(0x037f,0)!=ok || s.begin()!=ok || s.qualify_add(one,raw(0x3fc0,j))!=ok ||
        s.qualify_add(one,raw(0x3fbf,j))!=S::unsupported || s.commit()!=S::bad_phase) return false;
    s.abort();
    if (s.restore(0x027f,0)!=ok || s.begin()!=ok || s.qualify_add(one,raw(0x3fca,j|1))!=S::unsupported) return false;
    s.abort();
    if (s.restore(0x007f,0)!=ok || s.begin()!=ok || s.qualify_mul(raw(0x3fff,j|1),one)!=S::unsupported) return false;
    s.abort();
    for (const auto v : {raw(0,j),raw(1,1),raw(0,1),raw(0x7fff,j),raw(0x7fff,j|1)}) {
        if (s.begin()!=ok || s.qualify_mul(v,zero)!=S::unsupported) return false;
        s.abort();
    }
    for (const auto v : {raw(0x3fff,j|1),raw(0x3f80,j),raw(0x407f,j)}) {
        if (s.begin()!=ok || s.qualify_narrow(v)!=S::unsupported) return false;
        s.abort();
    }
    for (const auto b : {0x007fffffu,0x7f800000u,0xffc00001u}) {
        if (s.begin()!=ok || s.qualify_widen(F32{b})!=S::unsupported) return false;
        s.abort();
    }
    if (s.begin()!=ok || s.qualify_mul(raw(0x7ffe,j),raw(0x4000,j))!=S::unsupported) return false;
    s.abort();
    return s.begin()==ok && s.qualify_mul(raw(1,j),raw(0x3ffe,j))==S::unsupported;
}
static_assert(exact());

constexpr bool no_false_rne() {
    S s;
    for (auto cw : {0x027f,0x077f,0x0b7f,0x0f7f,0x035f}) {
        if (s.restore(static_cast<u16>(cw),0)!=ok || s.begin()!=ok ||
            s.admit_arithmetic_rne(ok,true,false)!=S::unsupported || s.commit()!=S::bad_phase ||
            s.commit_fault()!=S::bad_phase || s.status()!=0) return false;
        s.abort();
    }
    if (s.restore(0x037f,0)!=ok || s.begin()!=ok ||
        s.admit_arithmetic_rne(ok,false,true)!=S::unsupported) return false;
    s.abort();
    constexpr auto backend = static_cast<Status>(0x221);
    if (s.begin()!=ok || s.admit_arithmetic_rne(backend,false,false)!=backend || s.commit()!=S::bad_phase) return false;
    s.abort();
    if (s.begin()!=ok || s.admit_inexact(true)!=ok ||
        s.admit_operand(S::OperandException::invalid)!=S::unsupported || s.commit()!=S::bad_phase) return false;
    s.abort();
    return s.status()==0;
}
static_assert(no_false_rne());
} // namespace

int main() {}
