// Direct frame boundary only. No import addresses, real permits, loader or caller bodies.
#include "product_boundary.hpp"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <optional>

namespace {
using namespace whole;
using product_detail::Rule;
using Rights = GuestMemory::Rights;
using matrix_wire::Matrix;
using matrix_wire::Vector;
constexpr auto mul = Service::matrix_product, normal = Service::normal_product;
constexpr Rule narrow{0x1710, normal, 88, 0, 24}, aliased{0x1720, mul, 76, 12, 76};
constexpr Rule rows[]{narrow, aliased};
constexpr CallEdge edge{0x1740, 0x1780, 0x1745};
constexpr Site setup{0x1810, 1, Site::whole_instruction};
constexpr Site label(Rule r) { return {r.pc, 5, Site::whole_instruction}; }
constexpr u32 page = GuestMemory::page_size, bottom = 0x26000, top = bottom + page, sp = bottom + 0x220;
constexpr u32 df = 0x20a, poison = 0x54704c19;
#define CHECK(x) do { if (!(x)) { std::fprintf(stderr, "ProductFrame:%d: %s\n", __LINE__, #x); std::abort(); } } while (false)

constexpr bool metadata_controls() {
    using product_detail::canonical;
    const Rule ends[]{{1, normal, command_page - 12, 12, command_page - 76},
                      {UINT32_MAX - 5, mul, 0, 0, command_page - 64}};
    if (!canonical({}) || !canonical(rows) || !canonical(ends)) return false;
    // Distinct dword starts need not be disjoint. Equal starts are not an
    // alias grant across widths, or between read-only operands of either kind.
    for (const Rule r : {Rule{0, normal, 0, 0, 0}, {UINT32_MAX - 4, mul, 0, 0, 0},
             {16, Service::matrix_transpose, 0, 0, 0}, {16, mul, 8, 0, 0},
             {16, normal, 0, 13, 0}, {16, normal, 0, 0, command_page - 60},
             {16, normal, UINT32_MAX - 3, 0, 0}, {16, normal, 12, 20, 0},
             {16, normal, 64, 0, 12}, {16, normal, 12, 0, 12},
             {16, mul, 0, 12, 72}, {16, mul, 0, 16, 16},
             {16, normal, 0, 16, 16}, {16, mul, 12, 12, 12}})
        if (canonical(std::span{&r, 1u})) return false;
    const Rule duplicate[]{narrow, narrow}, descending[]{aliased, narrow};
    return !canonical(duplicate) && !canonical(descending);
}
static_assert(metadata_controls());

constexpr u32 one = 0x3f800000, two = 0x40000000, four = 0x40800000, eight = 0x41000000, big = 0x42000000;
constexpr Matrix coefficients{one,two,four,eight, two,two,four,eight, four,four,four,eight, big,big,big,big};
constexpr Vector point{one,two,four}, expected_normal{0x41a80000,0x41b00000,0x41e00000}; // 21,22,28
constexpr Matrix ones{one,one,one,one, one,one,one,one, one,one,one,one, one,one,one,one};
constexpr u32 p39 = 0x421c0000, p40 = 0x42200000, p44 = 0x42300000, p56 = 0x42600000;
constexpr Matrix expected_matrix{p39,p40,p44,p56, p39,p40,p44,p56, p39,p40,p44,p56, p39,p40,p44,p56};

struct World : Client {
    void put(u32 address, u32 value) { CHECK(ram.store(setup, address, value) == Status::ok); }
    u32 get(u32 address) { u32 value; CHECK(ram.load(setup, address, value) == Status::ok); return value; }
    template<class Words> void seed(u32 address, const Words& words) {
        for (u32 i = 0; i < words.size(); ++i) put(address + 4*i, words[i]);
    }
    template<class Words> void expect(u32 address, const Words& words) {
        for (u32 i = 0; i < words.size(); ++i) CHECK(get(address + 4*i) == words[i]);
    }
    void set_sp(u32 p) { std::memcpy(regs.gpr.data() + esp, &p, 4); }
    void setup_fp(u16 control = 0x027f, u8 occupied = 0) {
        X87Unit::Image fp{};
        fp.cw = control; fp.sw = 0x1020; fp.known = FpStatus::conditions;
        fp.occupied = occupied; fp.fip = 0x1980; fp.physical[3].bytes[5] = 101;
        CHECK(x87.restore(fp) == Status::ok);
    }
    explicit World(bool initialize_fp = true) : Client({&edge, 1}, 0x1000, 0x2000, bottom, top, 29) {
        stack = {bottom, top};
        CHECK(ram.map_page(setup, bottom, Rights::read_write) == Status::ok);
        CHECK(ram.map_page(setup, exception_list_address, Rights::read_write) == Status::ok);
        put(exception_list_address, UINT32_MAX); put(sp - 4, poison);
        regs.gpr.fill(0x9b); set_sp(sp); regs.gpr_known = 15u << esp;
        regs.known.define(df); regs.flags[df - flags_base] = 0;
        xmm[1].known = xmm_all_lanes; xmm[1].lanes = {11, 17, 23, 29};
        mxcsr = 0x1fa5;
        if (initialize_fp) setup_fp();
    }
    void args(u32 out, u32 a, u32 b) { put(sp,out); put(sp+4,a); put(sp+8,b); }
    void enclose(u32 slot) {
        CHECK(policy.call(CallKind::direct, edge.site, edge.target, edge.resume, slot + 4).status == CallStatus::ok);
        put(slot, static_cast<u32>(edge.resume));
    }
    void refuse(Frame& f, Service service, std::optional<Stop> reason = {}, Status memory = Status::ok,
                std::span<const Rule> permits = rows) {
        const auto before = regs;
        const auto fp = x87.snapshot(); const auto mx = mxcsr; const auto lanes = xmm;
        const auto budget = remaining, shadow = policy.remaining(); const auto depth = policy.depth();
        const bool prior = f.has_result(), high = f.has_high_result();
        const auto protect = policy.has_return_hold(); const auto owner = opaque_owner();
        try { product_detail::apply(*this, f, service, permits); CHECK(false); }
        catch (const Blocked& e) { CHECK(!reason && e.site == f.site.va); }
        catch (const Fault& e) {
            CHECK(reason && *reason == e.reason && e.pc == f.site.va && e.memory == memory);
            if (e.reason == Stop::bad_call) CHECK(e.call == CallStatus::stack_bounds);
        }
        CHECK(f.has_result() == prior && f.has_high_result() == high);
        CHECK(regs.gpr == before.gpr && regs.gpr_known == before.gpr_known && regs.flags == before.flags);
        for (unsigned i = flags_base; i < flags_end; ++i) CHECK(regs.known.defined(i) == before.known.defined(i));
        const auto after = x87.snapshot();
        CHECK(after.cw == fp.cw && after.sw == fp.sw && after.known == fp.known && after.occupied == fp.occupied && after.fip == fp.fip);
        for (unsigned i = 0; i < fp.physical.size(); ++i) CHECK(after.physical[i].bytes == fp.physical[i].bytes);
        CHECK(mxcsr == mx);
        for (unsigned i = 0; i < xmm.size(); ++i) CHECK(xmm[i].known == lanes[i].known && xmm[i].lanes == lanes[i].lanes);
        CHECK(remaining == budget && policy.remaining() == shadow && policy.depth() == depth);
        CHECK(opaque_owner() == owner && policy.has_return_hold() == protect && get(sp - 4) == poison);
    }
    void accept(Frame& f, Rule r) {
        const auto g = regs; const auto budget = remaining, shadow = policy.remaining();
        product_detail::apply(*this, f, r.service, rows);
        CHECK(f.has_result() && !f.has_high_result() && f.result() == get(sp));
        CHECK(regs.gpr == g.gpr && regs.gpr_known == g.gpr_known && get(sp - 4) == poison);
        CHECK(remaining == budget && policy.remaining() == shadow && mxcsr == 0x1fa5);
    }
};

void exact_endpoint() {
    World w;
    // Exactly twelve bytes of live input at a page seam, no fourth word.
    u32 allocation;
    CHECK(GuestHeap::allocate(w.ram, setup, page + 4, allocation) == Status::ok);
    const u32 left = allocation + page - 8, out = sp + 88, right = sp + 24;
    CHECK(GuestHeap::storage_remaining(w.ram, left) == 12);
    w.seed(left, point); w.seed(right, coefficients); w.args(out, left, right);
    w.put(out, poison); w.put(out + 4, poison); w.put(out + 8, poison);
    Frame f(w, w.environment, label(narrow));
    w.enclose(out + 8); // Final four bytes would intersect caller's protected slot.
    w.refuse(f, normal, Stop::bad_call); w.expect(out, Vector{poison,poison,static_cast<u32>(edge.resume)});
    CHECK(w.policy.ret(edge.resume, out + 8).status == CallStatus::ok);
    w.put(out + 8, poison); w.enclose(out + 12);
    w.put(exception_list_address, out + 8); w.refuse(f, normal);
    w.put(exception_list_address, out + 16); w.put(out + 16, top - 8); w.put(top - 8, UINT32_MAX);
    // Even a valid nonrepeating forward FS:[0] chain can fail at its last link.
    w.put(top - 8, top - 4); w.refuse(f, normal); w.put(top - 8, UINT32_MAX);
    w.put(sp + 4, left + 4); w.refuse(f, normal); w.put(sp + 4, left);
    CHECK(w.ram.store_partial(setup, right + 63, {}, 1) == Status::ok);
    w.refuse(f, normal, Stop::memory, GuestMemory::uninitialized); w.expect(out, Vector{poison,poison,poison});
    w.put(right + 60, big);
    w.accept(f, narrow); w.expect(out, expected_normal); w.expect(right, coefficients); w.expect(left, point);
    CHECK(w.get(out + 12) == edge.resume && w.get(out + 16) == top - 8 && w.get(top - 8) == UINT32_MAX);
}

void identity_and_profiles() {
    World w(false), foreign;
    const u32 left = sp + 12, right = sp + 76;
    w.seed(left, ones); w.seed(right, coefficients); w.args(right,left,right);
    Frame f(w, w.environment, label(aliased));
    w.refuse(f, mul); w.setup_fp(0x037f, 1); w.refuse(f, mul); w.setup_fp(0x0b7f); w.refuse(f, mul);
    w.setup_fp(0x037f);
    w.mxcsr.reset(); w.refuse(f, mul);
    for (u32 mode : {0x1fc0u, 0x9f80u, 0x3f80u, 0x1f00u}) { w.mxcsr = mode; w.refuse(f, mul); }
    w.mxcsr = 0x1fa5;
    w.regs.known.invalidate(df); w.refuse(f, mul, Stop::undefined_flag); w.regs.known.define(df);
    w.regs.flags[df-flags_base] = 1; w.refuse(f, mul); w.regs.flags[df-flags_base] = 0;
    w.refuse(f, normal); w.refuse(f, mul, {}, Status::ok, {});
    Frame foreign_ram(foreign, w.environment, label(aliased)), foreign_env(w, foreign.environment, label(aliased));
    w.refuse(foreign_ram, mul); w.refuse(foreign_env, mul);
    for (const Site site : {Site{aliased.pc, 2, Site::whole_instruction}, {aliased.pc, 5, 1}, {UINT32_MAX - 3, 5, Site::whole_instruction}}) {
        Frame wrong(w, w.environment, site); w.refuse(wrong, mul);
    }
    Frame dirty(w, w.environment, label(aliased)); dirty.set_result_pair(57, 91); w.refuse(dirty, mul);
    CHECK(dirty.result() == 57 && dirty.high_result() == 91);
    w.init.emplace(w.ram, w.stack); w.refuse(f, mul); w.init.reset();
    // Borrowed/stale hold: a different policy's nonempty receipt is not a grant.
    foreign.enclose(top - 16); w.init_frame = foreign.policy.hold_return();
    CHECK(w.init_frame.depth() && !w.policy.has_return_hold()); w.refuse(f, mul); w.init_frame = {};
    w.enclose(top - 16); const auto hold = w.policy.hold_return();
    CHECK(!w.init_frame.depth() && w.policy.holds(hold)); w.refuse(f, mul);
    CHECK(w.policy.ret(edge.resume, top - 16, 0, 0, hold).status == CallStatus::ok);
    w.set_sp(sp + 4); w.refuse(f, mul, Stop::bad_call); w.set_sp(sp);
    w.regs.gpr_known &= ~(1u << (esp + 2)); w.refuse(f, mul, Stop::undefined_gpr); w.regs.gpr_known |= 1u << (esp + 2);
    const auto budget = w.remaining; w.remaining = 0; w.refuse(f, mul, Stop::exhausted); w.remaining = budget;
    w.expect(right, coefficients);
    // Full result uses ALL original RHS rows when output aliases RHS.
    w.accept(f, aliased); w.expect(right, expected_matrix); w.expect(left, ones);
}
} // namespace

int main() { exact_endpoint(); identity_and_profiles(); }
