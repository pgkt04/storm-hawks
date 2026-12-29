// Neither branch performs a product. Invented labels with the same service and
// destination must not inherit a neighbouring issuer's source permission.
#include "product_boundary.hpp"

#include <array>
#include <cstdlib>
#include <cstring>

namespace {
using namespace whole;
using product_detail::Rule;
constexpr u32 base = 0x37000, page = GuestMemory::page_size, sp = base + 0x60;
constexpr Site setup{0x2310, 1, Site::whole_instruction};
constexpr std::array rules{
    Rule{0x2351, Service::matrix_product, 44, 44, 112},
    Rule{0x2363, Service::matrix_product, 44, 44, 240}};
static_assert(product_detail::canonical(rules));
void check(bool ok) { if (!ok) std::abort(); }

void packet(const Rule& issuer, const Rule& arguments) {
    Client c{{}, 0x2200, 0x2400, base, base + page, 31};
    c.stack = {base, base + page};
    const auto put = [&](u32 p, u32 value) { check(c.ram.store(setup, p, value) == Status::ok); };
    check(c.ram.map_page(setup, base, GuestMemory::Rights::read_write) == Status::ok);
    check(c.ram.map_page(setup, exception_list_address, GuestMemory::Rights::read_write) == Status::ok);
    put(exception_list_address, UINT32_MAX);
    std::memcpy(c.regs.gpr.data() + esp, &sp, sizeof(sp));
    c.regs.gpr_known = 15u << esp;
    c.regs.known.define(0x20a);
    X87Unit::Image fp{};
    fp.cw = 0x037f;
    fp.known = FpStatus::conditions;
    check(c.x87.restore(fp) == Status::ok);
    c.mxcsr = 0x1f80;
    constexpr u32 sentinel = 0x13579bdf;
    put(sp - 4, sentinel);
    put(sp, sp + arguments.out_delta);
    put(sp + 4, sp + arguments.left_delta);
    put(sp + 8, sp + arguments.right_delta);
    put(sp + arguments.out_delta, sentinel);
    for (const auto& alternative : rules)
        check(c.ram.store_partial(setup, sp + alternative.right_delta, {}, sizeof(u32)) == Status::ok);
    Frame frame(c, c.environment, {issuer.pc, 5, Site::whole_instruction});
    // Both alternative RHS buffers are aligned, disjoint from the output and
    // below all ceilings. Their first words are explicitly undefined. Thus a correct
    // issuer binding reaches memory validation; a swapped binding must stop sooner.
    try { product_detail::apply(c, frame, issuer.service, rules); std::abort(); }
    catch (const Blocked& b) {
        check(issuer.pc != arguments.pc && b.site == issuer.pc && !c.ram.last_fault());
    }
    catch (const Fault& f) {
        check(issuer.pc == arguments.pc && f.pc == issuer.pc && f.reason == Stop::memory &&
              f.memory == GuestMemory::uninitialized && c.ram.last_fault() &&
              c.ram.last_fault()->failed_at == sp + issuer.right_delta);
    }
    u32 out{}, pending{};
    check(!frame.has_result() && !frame.has_high_result() &&
          c.ram.load(setup, sp + arguments.out_delta, out) == Status::ok && out == sentinel &&
          c.ram.load(setup, sp - 4, pending) == Status::ok && pending == sentinel);
}
}

int main() {
    for (const auto& issuer : rules)
        for (const auto& arguments : rules) packet(issuer, arguments);
}
