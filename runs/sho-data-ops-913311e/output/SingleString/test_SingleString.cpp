// Synthetic flat guest RAM and register states only.
#include "string_step.hpp"

#include <array>
#include <cstdio>
#include <cstdlib>

namespace {
using namespace pcode;
using namespace pcode::integer;
using Rights = GuestMemory::Rights;
using Access = GuestMemory::Access;
constexpr u32 pc = 0x1300, page = 0x7000, last = UINT32_MAX;
constexpr unsigned ecx = 4, esi = 24, edi = 28, df = 0x20a;
constexpr Site setup{0, 0, Site::whole_instruction};

#define CHECK(x) do { if (!(x)) { std::fprintf(stderr, "SingleString:%d: %s\n", __LINE__, #x); std::abort(); } } while (false)

void same(const Registers& actual, const Registers& expected) {
    CHECK(actual.gpr == expected.gpr && actual.gpr_known == expected.gpr_known);
    CHECK(actual.flags == expected.flags);
    for (unsigned off = flags_base; off < flags_end; ++off)
        CHECK(actual.known.defined(off) == expected.known.defined(off));
}

template<unsigned size>
void single(Machine& m) {
    Step s(m, pc, size);  // a4 and 66 a5 have instruction lengths 1 and 2 respectively
    whole::single_move_string<size>(s);
    s.retire();
}

struct Fixture {
    Machine m{{}, 0x1000, 0x2000, 0x3000, 0x5000, 10};

    Fixture(u32 from, u32 to, bool reverse = false, u32 count = 0) {
        Step seed(m, pc, 1);
        seed.put(ecx, 4, count);
        seed.put(esi, 4, from);
        seed.put(edi, 4, to);
        seed.set_flag(df, reverse);
        seed.set_flag(0x200, 1);
        seed.set_flag(0x206, 0);
        seed.set_flag(0x202, 1);
        seed.invalidate(0x202);  // retain even an undefined flag's backing byte
        seed.retire();
    }
    void map(u32 base, Rights rights = Rights::read_write) {
        CHECK(m.ram.map_page(setup, base, rights) == Status::ok);
    }
    template<class T> T read(u32 at) {
        T value{};
        CHECK(m.ram.load(setup, at, value) == Status::ok);
        return value;
    }
    template<unsigned size> void success(u32 next_from, u32 next_to) {
        auto expected = m.regs;
        const auto budget = m.remaining;
        Step s(m, pc, size);
        whole::single_move_string<size>(s);
        same(m.regs, expected);
        CHECK(m.remaining == budget);
        s.retire();
        for (unsigned i = 0; i < 4; ++i) {
            expected.gpr[esi + i] = u8(next_from >> (i * 8));
            expected.gpr[edi + i] = u8(next_to >> (i * 8));
        }
        same(m.regs, expected);
        CHECK(m.remaining == budget - 1);
    }
    template<class Op> void refused(Op op, Stop reason, Status status = Status::ok) {
        const auto before = m.regs;
        const auto budget = m.remaining;
        try {
            op(m);
        } catch (const Fault& f) {
            CHECK(f.pc == pc && f.reason == reason && f.memory == status);
            CHECK(m.remaining == budget);
            same(m.regs, before);
            return;
        }
        CHECK(false);
    }
    template<unsigned size> void fault(Status status, Access access, u32 at, Word bad) {
        refused(single<size>, Stop::memory, status);
        const auto f = m.ram.last_fault();
        CHECK(f && f->site.va == pc && f->site.length == size && f->site.op == Site::whole_instruction);
        CHECK(f->status == status && f->access == access && f->size == size && f->address == at && f->failed_at == bad);
    }
};

void bytes() {
    Fixture f(last, 0);  // ECX=0 is not a skip
    f.map(0xfffff000);
    f.map(0);
    CHECK(f.m.ram.store(setup, last, u8{0xa5}) == Status::ok);
    CHECK(f.m.ram.store(setup, 0, u16{0x6c43}) == Status::ok);
    f.m.remaining = 1;
    f.success<1>(0, 1);
    CHECK(f.read<u16>(0) == 0x6ca5);
    f.refused(single<1>, Stop::exhausted);
    CHECK(f.read<u16>(0) == 0x6ca5);

    Fixture reverse(0, page, true, 0xfedcba98);
    reverse.map(0);
    reverse.map(page);
    CHECK(reverse.m.ram.store(setup, 0, u8{0x37}) == Status::ok);
    reverse.success<1>(last, page - 1);
    CHECK(reverse.read<u8>(page) == 0x37);
}

void overlap() {
    Fixture f(page + 1, page + 2, false, 0x81234567);
    f.map(page);
    Step clobber(f.m, pc, 1);
    clobber.invalidate_volatile();  // ECX is unreadable and must stay so
    clobber.retire();
    CHECK(f.m.ram.store(setup, page + 1, u32{0x44332211}) == Status::ok);
    f.success<2>(page + 3, page + 4);
    CHECK(f.read<u32>(page + 1) == 0x44221111);

    Fixture reverse(1, 0, true, last);
    reverse.map(0);
    CHECK(reverse.m.ram.store(setup, 0, u32{0x44332211}) == Status::ok);
    reverse.success<2>(last, last - 1);
    CHECK(reverse.read<u32>(0) == 0x44333322);

    Fixture alias(page, page);
    alias.map(page, Rights::read);
    alias.fault<1>(GuestMemory::denied, Access::store, page, page);
}

void required_inputs() {
    for (unsigned index : {edi, esi}) {
        Fixture f(page, 0, false, 1);
        f.m.regs.gpr_known &= ~(u32{1} << (index + 3));
        f.refused(single<2>, Stop::undefined_gpr);
        f.m.regs.known.invalidate(df);
        f.refused(single<2>, index == edi ? Stop::undefined_gpr : Stop::undefined_flag);
        f.refused([](Machine& m) { whole::move_string<1>(m, pc); }, Stop::undefined_flag);
        f.m.remaining = 0;
        f.refused(single<2>, Stop::exhausted);
        CHECK(!f.m.ram.last_fault());

        Fixture tagged(page, 0);
        const ImportDefinition def{0x1200, 0x1210, 0x3000, index};
        Step(tagged.m, def.load_pc, 6).retire_import(def);
        tagged.refused(single<1>, Stop::unsupported);
        CHECK(Step(tagged.m, pc, 1).holds_import(def) && !tagged.m.ram.last_fault());
    }
    Fixture unknown(0, 0);
    unknown.m.regs.known.invalidate(df);
    unknown.refused(single<1>, Stop::undefined_flag);
    CHECK(!unknown.m.ram.last_fault());
}

void word_faults() {
    constexpr u32 end = page + GuestMemory::page_size;
    Fixture f(page, end - 1);
    f.fault<2>(GuestMemory::unmapped, Access::load, page, page);
    f.map(page);
    constexpr std::array<u8, 1> prefix{0xac};
    CHECK(f.m.ram.store_partial(setup, page, prefix, 2) == Status::ok);
    CHECK(f.m.ram.store(setup, end - 1, u8{0x9f}) == Status::ok);
    f.fault<2>(GuestMemory::uninitialized, Access::load, page, page + 1);
    CHECK(f.m.ram.store(setup, page + 1, u8{0xb7}) == Status::ok);
    f.fault<2>(GuestMemory::unmapped, Access::store, end - 1, end);
    CHECK(f.read<u8>(end - 1) == 0x9f);
    f.map(end);
    f.success<2>(page + 2, end + 1);
    CHECK(f.read<u16>(end - 1) == 0xb7ac);

    // Both pages exist. A pointer may wrap; a word itself must not straddle 2^32.
    Fixture wrap(last - 1, 0);
    wrap.map(0xfffff000);
    wrap.map(0);
    CHECK(wrap.m.ram.store(setup, last - 1, u16{0x2a51}) == Status::ok);
    CHECK(wrap.m.ram.store_partial(setup, 0, {}, 2) == Status::ok);
    wrap.success<2>(0, 2);
    CHECK(wrap.read<u16>(0) == 0x2a51);
    for (bool source : {false, true}) {
        Fixture edge(source ? last : 0, source ? 0 : last);
        edge.map(0xfffff000);
        edge.map(0);
        CHECK(edge.m.ram.store(setup, 0, u16{0x7654}) == Status::ok);
        CHECK(edge.m.ram.store(setup, last, u8{0x98}) == Status::ok);
        edge.fault<2>(GuestMemory::wrap, source ? Access::load : Access::store, last, Word{1} << 32);
        CHECK(edge.read<u8>(last) == 0x98 && edge.read<u16>(0) == 0x7654);
    }
}
}  // namespace

int main() {
    bytes();
    overlap();
    required_inputs();
    word_faults();
}
