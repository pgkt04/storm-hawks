// Synthetic host memory and service boundaries only. No guest code or IR runs.
#include "ctor_storage.hpp"
#include <cstdio>
#include <cstdlib>

namespace whole { LocalInput sample_input() { std::abort(); } }

namespace {
using namespace whole;
using namespace whole::ctor_pair::detail;
#define CHECK(x) do { if (!(x)) { std::fprintf(stderr, "CtorPair:%d: %s\n", __LINE__, #x); std::abort(); } } while (false)

void receipt_identity() {
    // Only addresses of these two blank hosts are used. All scalar inputs,
    // including the seven-row interval, are unrelated to the reviewed sites.
    const Machine one({}, 0x2000, 0x2800, 0x9000, 0xa000, 99);
    const Machine two({}, 0x2000, 0x2800, 0x9000, 0xa000, 99);
    const Stamp issued{&one, 3, 91, 57, 0x9180, 0xba10};
    const Stamp seen{&one, 3, 84, 57, 0x9180, 0xba10};
    CHECK(retained(issued, seen, 7));
    CHECK(!retained({}, seen, 7));
    CHECK(!retained(issued, seen, 6));
    CHECK(!retained(issued, seen, 8));
    for (const int delta : {-1, 1}) {
        auto off = seen;
        off.steps = delta < 0 ? 83 : 85;
        CHECK(!retained(issued, off, 7));
    }
    auto changed = seen;
    changed.issuer = &two;
    CHECK(!retained(issued, changed, 7));
    changed = seen;
    ++changed.epoch;
    CHECK(!retained(issued, changed, 7));
    changed = seen;
    changed.calls -= 2; // Same visible slots after an intervening call and return.
    CHECK(!retained(issued, changed, 7));
    changed = seen;
    changed.sp -= 12;
    CHECK(!retained(issued, changed, 7));
    changed = seen;
    changed.origin = 0xbdd0; // An unrelated, equally plausible allocation.
    CHECK(!retained(issued, changed, 7));
    auto empty = issued;
    empty.origin = changed.origin = 0;
    CHECK(!retained(empty, changed, 7));
    empty = issued;
    changed = seen;
    empty.issuer = changed.issuer = nullptr;
    CHECK(!retained(empty, changed, 7));
    empty = issued;
    changed = seen;
    empty.steps = 2;
    changed.steps = UINT64_MAX - 4;
    CHECK(!retained(empty, changed, 7));
}

void join_and_ranges() {
    constexpr Source rows[]{{0x110, 0x630, 0x2040}, {0x180, 0x440, 0x2070}, {0x1a0, 0x820, 0x2020}};
    for (const auto& i : rows) {
        for (const auto& j : rows) {
            const auto* match = binding(rows, i.wrapper, j.root);
            if (&i == &j) CHECK(match && match->base == i.base);
            else CHECK(!match);
        }
    }
    CHECK(!binding({}, 0x110, 0x630));
    CHECK(!binding(rows, 0x17f, 0x440));
    CHECK(!binding(rows, 0x1a1, 0x820));
    CHECK(!binding(rows, 0x100, 0x630));
    // Adjacent domains are legal; a one-byte collision at either end is not.
    CHECK(separate(315, 5, 320, 3));
    CHECK(separate(320, 3, 315, 5));
    CHECK(!separate(315, 5, 319, 3));
    CHECK(!separate(319, 3, 315, 5));
    CHECK(!separate(315, 5, 316, 1));
    CHECK(!separate(315, 5, 315, 5));
    CHECK(!separate(315, 0, 315, 5));
    CHECK(separate(UINT32_MAX - 2, 3, 5, 7));
    CHECK(!separate(UINT32_MAX - 2, 5, 5, 7));
    CHECK(!separate(5, 7, UINT32_MAX - 2, 5));
    CHECK(!separate(Word{UINT32_MAX} + 1, 1, 5, 7));
    CHECK(!separate(2, UINT64_MAX, 15, 5));
}
// The two policy edges are identities, not calls into a generated owner.
constexpr Source binding_row{0x439830, 0x88f720, 0xa55788};
constexpr u32 s = 0x10500, object = binding_row.base + 40;
constexpr Site setup{0x500000, 1, Site::whole_instruction};
constexpr CallEdge outer{binding_row.root + 5, binding_row.wrapper, binding_row.root + 10};
constexpr CallEdge inner{binding_row.wrapper + 70, 0x68b550, binding_row.wrapper + 75};
constexpr CallEdge edges[]{inner, outer};
constexpr StorageRule rules[]{{ctor_pair::first, 40, Service::allocate_new},
                              {ctor_pair::second, 40, Service::allocate_new}};

struct Boundary {
    Client m{edges, 0x400000, 0x900000, 0x10000, 0x11000, 100};
    u32 origin;
    void word(u32 where, u32 v) { CHECK(m.ram.store(setup, where, v) == Status::ok); }
    u32 word(u32 where) {
        u32 result;
        CHECK(m.ram.load(setup, where, result) == Status::ok);
        return result;
    }
    void frame(const CallEdge& edge, u32 at, u32 caller) {
        CHECK(m.policy.call(CallKind::direct, edge.site, edge.target, edge.resume, at+4).status == CallStatus::ok);
        m.callers[m.policy.depth()-1] = caller;
        word(at, u32(edge.resume));
    }
    Boundary() {
        m.stack = {0x10000, 0x11000};
        m.storage = rules;
        for (auto page : {0x10000u, object & ~4095u})
            CHECK(m.ram.map_page(setup, page, GuestMemory::Rights::read_write) == Status::ok);
        frame(outer, s+68, binding_row.root);
        frame(inner, s+36, binding_row.wrapper);
        Step seed(m, setup.va, 1);
        seed.put(esp, 4, s);
        seed.put(24, 4, object);
        seed.put(28, 4, object+16);
        seed.retire();
        word(s, 40);
        local_call(m, ctor_pair::first, Service::allocate_new);
        origin = u32(Step(m, setup.va, 1).reg(0, 4));
        CHECK(GuestHeap::live_scalar_size(m.ram, origin) == 40);
        // Supply the boundary's field values, including deliberately undefined
        // padding. Nothing interprets the original constructor or its branches.
        word(s+12, binding_row.base);
        word(s+52, binding_row.base);
        word(s+20, object);
        word(s+32, 1);
        word(object+32, origin);
        word(origin, 0x8ac4b8);
        word(origin+4, 0);
        CHECK(m.ram.store(setup, origin+8, u8{0}) == Status::ok);
        word(origin+12, object);
        for (unsigned offset=16; offset<40; offset+=4) word(origin+offset, 0);
        m.remaining -= 16;
    }
    void second() { local_call(m, ctor_pair::second, Service::allocate_new); }
    void refuse() {
        const auto before = m.remaining;
        const auto saved = m.regs;
        const auto pending = word(s-4);
        try { second(); std::abort(); }
        catch (const Blocked& b) { CHECK(b.site == ctor_pair::second); }
        CHECK(m.remaining == before && m.regs.gpr == saved.gpr && m.regs.gpr_known == saved.gpr_known);
        CHECK(word(s-4) == pending && !GuestHeap::live_scalar_size(m.ram, origin+GuestMemory::page_size));
    }
};

void publication_boundary() {
    Boundary good;
    good.second();
    const u32 next = u32(Step(good.m, setup.va, 1).reg(0, 4));
    CHECK(next != good.origin && GuestHeap::live_scalar_size(good.m.ram, next) == 40);
    CHECK(good.word(s-4) == ctor_pair::second+5 && good.word(s) == 40 && good.word(object+32) == good.origin);
    CHECK(!good.m.ctor_receipt.matches(good.m, s, good.origin));
    { Boundary b; b.m.ctor_receipt = {}; b.refuse(); }
    { Boundary b; b.m.remaining += 10; b.refuse(); } // shorter alternative is not a receipt
    { Boundary b; auto snapshot = b.m.ram; b.m.ram = snapshot; b.refuse(); }
    { Boundary b; b.m.callers[0] += 16; b.refuse(); }
    for (auto off : {0u, 12u, 20u, 32u, 36u, 52u, 68u}) {
        Boundary b;
        b.word(s+off, b.word(s+off) ^ 1);
        b.refuse();
    }
    { Boundary b; b.word(b.origin+36, 1); b.refuse(); }
    { Boundary b; b.word(object+32, b.origin+4); b.refuse(); }
    { Boundary b; CHECK(GuestHeap::release_new_storage(b.m.ram, setup, b.origin) == Status::ok); b.refuse(); }
}
} // namespace

int main() {
    receipt_identity();
    join_and_ranges();
    publication_boundary();
}
