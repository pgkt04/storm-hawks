// Negative-only: competing frame and argument faults at a split argument page.
#include "product_boundary.hpp"

#include <array>
#include <cstdlib>
#include <cstring>

namespace {
using namespace whole;
using product_detail::Rule;
constexpr Site seed{0x1850, 1, Site::whole_instruction};
constexpr u32 low = 0x45000, seam = low + GuestMemory::page_size, high = seam + GuestMemory::page_size;
constexpr std::array permits{
    Rule{0x190b, Service::matrix_product, 28, 28, 172},
    Rule{0x1931, Service::normal_product, 36, 36, 88}};
static_assert(product_detail::canonical(permits));

void require(bool ok) { if (!ok) std::abort(); }

void split(const Rule& r, u32 first_page_words, bool clipped) {
    Client c{{}, 0x1800, 0x1a00, low, high, 17};
    c.stack = {low, high};
    for (const u32 page : {low, seam, exception_list_address})
        require(c.ram.map_page(seed, page, GuestMemory::Rights::read_write) == Status::ok);
    const u32 sp = seam - first_page_words * 4;
    std::memcpy(c.regs.gpr.data() + esp, &sp, sizeof(sp));
    c.regs.gpr_known = 15u << esp;
    c.regs.known.define(0x20a);
    c.regs.flags[0x20a - flags_base] = 0;
    X87Unit::Image fp{};
    fp.cw = 0x027f;
    fp.known = FpStatus::conditions;
    require(c.x87.restore(fp) == Status::ok);
    c.mxcsr = 0x1f80;
    const auto put = [&](u32 a, u32 v) { require(c.ram.store(seed, a, v) == Status::ok); };
    const u32 endpoint = sp + r.right_delta + 64, link = endpoint - (clipped ? 4u : 0u);
    put(exception_list_address, link);
    put(link, UINT32_MAX);
    put(sp - 4, 0xd63c6b81u);
    put(sp, sp + r.out_delta);
    put(sp + 4, sp + r.left_delta);
    put(sp + 8, sp + r.right_delta);
    put(sp + r.out_delta, 0xa513119eu);
    // The first pointer word across the seam has a missing interior byte;
    // a later data fault must never mask a skipped pointer read.
    require(c.ram.store_partial(seed, seam + 1, {}, 1) == Status::ok);
    require(c.ram.store_partial(seed, sp + r.right_delta, {}, 4) == Status::ok);
    Frame f(c, c.environment, {r.pc, 5, Site::whole_instruction});
    try { product_detail::apply(c, f, r.service, permits); std::abort(); }
    catch (const Blocked& e) {
        // A registration overlapping just the final RHS dword preempts both reads.
        require(clipped && e.site == r.pc && !c.ram.last_fault());
    }
    catch (const Fault& e) {
        const auto fault = c.ram.last_fault();
        require(!clipped && e.pc == r.pc && e.reason == Stop::memory && e.memory == GuestMemory::uninitialized &&
                fault && fault->failed_at == seam + 1 && fault->access == GuestMemory::Access::load);
    }
    u32 value{};
    require(!f.has_result() && !f.has_high_result());
    require(c.ram.load(seed, sp - 4, value) == Status::ok && value == 0xd63c6b81u);
    require(c.ram.load(seed, sp + r.out_delta, value) == Status::ok && value == 0xa513119eu);
    require(c.ram.load(seed, link, value) == Status::ok && value == UINT32_MAX);
}
} // namespace

int main() {
    for (const auto& r : permits)
        for (u32 words : {1u, 2u})
            for (bool clipped : {false, true}) split(r, words, clipped);
}
