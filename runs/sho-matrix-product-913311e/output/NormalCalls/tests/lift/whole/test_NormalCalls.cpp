// A pointer borrowed from an enclosing frame is neither a live heap object
// nor a service-local positive displacement across the saved return. Every
// path stops before arithmetic; the two rejected pointers are fully readable.
#include "product_boundary.hpp"

#include <array>
#include <cstdlib>
#include <cstring>

namespace {
using namespace whole;
using product_detail::Rule;
void check(bool value) { if (!value) std::abort(); }
constexpr u32 low = 0x44000, high = low + GuestMemory::page_size, sp = low + 64;
constexpr u32 slot = sp + 128, borrowed = sp + 160, tag = 0x47f19b02;
constexpr CallEdge parents[]{{0x3400, 0x3500, 0x3405}};
constexpr Site setup{0x3480, 1, Site::whole_instruction};
constexpr std::array permits{
    Rule{0x3510, Service::normal_product, 32, 48, 0},
    Rule{0x3520, Service::normal_product, 32, 48, 160}};
static_assert(product_detail::canonical(permits));

enum class Probe { heap, borrowed_as_heap, borrowed_as_local };
void probe(Probe mode) {
    Client c{parents, 0x3000, 0x3800, low, high, 12};
    c.stack = {low, high};
    check(c.ram.map_page(setup, low, GuestMemory::Rights::read_write) == Status::ok);
    check(c.ram.map_page(setup, exception_list_address, GuestMemory::Rights::read_write) == Status::ok);
    const auto put = [&](u32 at, u32 v) { check(c.ram.store(setup, at, v) == Status::ok); };
    put(exception_list_address, UINT32_MAX);
    check(c.policy.call(CallKind::direct, parents[0].site, parents[0].target,
                        parents[0].resume, slot + 4).status == CallStatus::ok);
    c.callers[c.policy.depth() - 1] = 0x3300;
    put(slot, static_cast<u32>(parents[0].resume));
    std::memcpy(c.regs.gpr.data() + esp, &sp, sizeof(sp));
    c.regs.gpr_known = 15u << esp;
    c.regs.known.define(0x20a);
    X87Unit::Image fp{};
    fp.cw = 0x037f; fp.known = FpStatus::conditions;
    check(c.x87.restore(fp) == Status::ok);
    c.mxcsr = 0x1f80;
    u32 block{};
    check(GuestHeap::allocate(c.ram, setup, 64, block) == Status::ok);
    const u32 rhs = mode == Probe::heap ? block : borrowed;
    for (u32 i = 0; i < 64; i += 4) put(rhs + i, 0);
    put(sp - 4, tag); put(sp, sp + 32); put(sp + 4, sp + 48); put(sp + 8, rhs);
    for (u32 i = 0; i < 12; i += 4) put(sp + 32 + i, tag + i);
    // New pages may have known zeros. Explicitly withdraw the first vector
    // word so the valid-domain control must fault before any arithmetic.
    check(c.ram.store_partial(setup, sp + 48, {}, sizeof(u32)) == Status::ok);
    const auto& issuer = permits[mode == Probe::borrowed_as_local ? 1 : 0];
    Frame f(c, c.environment, {issuer.pc, 5, Site::whole_instruction});
    try { product_detail::apply(c, f, issuer.service, permits); std::abort(); }
    catch (const Blocked& b) {
        check(mode == Probe::borrowed_as_heap && b.site == issuer.pc && !c.ram.last_fault());
    }
    catch (const Fault& x) {
        check(x.pc == issuer.pc &&
              ((mode == Probe::heap && x.reason == Stop::memory && x.memory == GuestMemory::uninitialized &&
                c.ram.last_fault() && c.ram.last_fault()->failed_at == sp + 48) ||
               (mode == Probe::borrowed_as_local && x.reason == Stop::bad_call &&
                x.call == CallStatus::stack_bounds && !c.ram.last_fault())));
    }
    const auto word = [&](u32 at) { u32 v{}; check(c.ram.load(setup, at, v) == Status::ok); return v; };
    check(!f.has_result() && !f.has_high_result() && c.policy.depth() == 1 &&
          word(slot) == parents[0].resume && word(sp - 4) == tag);
    for (u32 i = 0; i < 12; i += 4) check(word(sp + 32 + i) == tag + i);
}
}
int main() {
    probe(Probe::heap);
    probe(Probe::borrowed_as_heap);
    probe(Probe::borrowed_as_local);
}
