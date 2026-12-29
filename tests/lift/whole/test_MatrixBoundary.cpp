// Direct value boundary, never local_call. All labels, frames and words are invented.
#include "matrix_boundary.hpp"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <optional>

namespace {
using namespace whole;
using matrix_detail::Rule;
using matrix_detail::canonical;
using Matrix = std::array<u32, 16>;
using Rights = GuestMemory::Rights;
#define CHECK(x) do { if (!(x)) { std::fprintf(stderr, "MatrixBoundary:%d: %s\n", __LINE__, #x); std::abort(); } } while (false)

constexpr Rule table[]{
    {0x9010, Service::matrix_scaling, 24, 0},
    {0x9020, Service::matrix_translation, 0, 0},
    {0x9030, Service::matrix_transpose, 24, 88},
    {0x9040, Service::matrix_transpose, 0, 8},
    {0x9050, Service::matrix_transpose, 24, 0},
    {0x9060, Service::matrix_transpose, 24, 24},
};
constexpr auto scale = table[0], translate = table[1], separate = table[2], to_heap = table[3],
               from_heap = table[4], in_place = table[5];
static_assert(canonical(table) && canonical({}));
constexpr bool malformed() {
    for (Rule r : {scale, {scale.pc - 1, scale.service}, {0x9090, Service::memory_set},
                   {0x9090, scale.service, 12}, {0x9090, scale.service, 17}, {0x9090, scale.service, 24, 24},
                   {0x9090, separate.service, 24, 84}, {0x9090, separate.service, UINT32_MAX - 3, 0},
                   {UINT32_MAX - 4, separate.service}}) {
        const Rule rows[]{scale, r};
        if (canonical(rows)) return false;
    }
    return true;
}
static_assert(malformed());

constexpr Site setup{0x9510, 1, Site::whole_instruction};
constexpr Site site(Rule r) { return {r.pc, 5, Site::whole_instruction}; }
constexpr CallEdge edges[]{{0x9320, 0x9630, 0x9325},
                           {0x9380, 0x9670, 0x9385, FrameAction::open, 32, 0x9690, 0x93b0}};
constexpr u32 page = GuestMemory::page_size, low = 0x24000, seam = low + page, high = seam + page;
constexpr u32 sp = seam - 56, out = sp + 24, canary = 0x45ab4312;
constexpr u32 x = 0x00abcdef, y = 0x80000000, z = 0xc00000aa, one = 0x3f800000;
constexpr Matrix scaled{x,0,0,0, 0,y,0,0, 0,0,z,0, 0,0,0,one};
constexpr Matrix translated{one,0,0,0, 0,one,0,0, 0,0,one,0, x,y,z,one};
constexpr Matrix original{x,y,0,one, 0,z,x,0, one,x,y,z, z,0,0,x};
constexpr Matrix swapped{x,0,one,z, y,z,x,0, 0,x,y,0, one,0,z,x};

struct Fixture {
    Client m{edges, 0x9000, 0x9800, low, high, 31};
    void point(u32 p) { std::memcpy(m.regs.gpr.data() + esp, &p, sizeof(p)); }
    void put(u32 p, u32 v) { CHECK(m.ram.store(setup, p, v) == Status::ok); }
    u32 get(u32 p) {
        u32 v;
        CHECK(m.ram.load(setup, p, v) == Status::ok);
        return v;
    }
    void seed(u32 p) {
        for (u32 i = 0; i < original.size(); ++i) put(p + 4*i, original[i]);
    }
    void expect(u32 p, const Matrix& wanted) {
        for (u32 i = 0; i < wanted.size(); ++i) CHECK(get(p + 4*i) == wanted[i]);
    }
    void affine(u32 p, u32 dest) {
        point(p); put(p, dest); put(p + 4, x); put(p + 8, y); put(p + 12, z);
    }
    void profile(u16 cw, u16 sw = 0x1020) {
        X87Unit::Image image{};
        image.cw = cw; image.sw = sw; image.known = FpStatus::conditions;
        CHECK(m.x87.restore(image) == Status::ok);
    }
    explicit Fixture(bool fp = true, Rights suffix = Rights::read_write, u32 first = 0) {
        m.stack = {low, high};
        CHECK(m.ram.map_page(setup, low, Rights::read_write, {}, first) == Status::ok);
        CHECK(m.ram.map_page(setup, seam, suffix) == Status::ok);
        CHECK(m.ram.map_page(setup, exception_list_address, Rights::read_write) == Status::ok);
        put(exception_list_address, UINT32_MAX);
        if (fp) profile(0x027f);
        m.mxcsr = 0x1fa1;
        m.regs.known.define(0x20a);
        m.regs.gpr_known = 0xfu << esp; // ESP alone defined
        if (!first) put(sp - 4, canary);
        affine(sp, out);
        put(out, canary);
    }
    void refuse(Frame& f, Service service, std::optional<Stop> stop = {}, Status why = Status::ok,
                std::span<const Rule> permits = table) {
        const auto before = m.remaining, shadow = m.policy.remaining();
        const bool pair = f.has_high_result(), result = f.has_result();
        try { matrix_detail::apply(m, f, service, permits); CHECK(false); }
        catch (const Blocked& b) { CHECK(!stop && b.site == f.site.va); }
        catch (const Fault& e) {
            CHECK(stop && e.pc == f.site.va && e.reason == *stop && e.memory == why);
            if (*stop == Stop::bad_call) CHECK(e.call == CallStatus::stack_bounds);
        }
        CHECK(f.has_result() == result && f.has_high_result() == pair);
        CHECK(before == m.remaining && shadow == m.policy.remaining());
    }
    void refuse(Rule r, std::optional<Stop> stop = {}, Status why = Status::ok) {
        Frame f(m, m.environment, site(r));
        refuse(f, r.service, stop, why);
    }
    void accept(Rule r, u32 destination) {
        Frame f(m, m.environment, site(r));
        const auto before = m.regs;
        const auto budget = m.remaining, shadow = m.policy.remaining();
        matrix_detail::apply(m, f, r.service, table);
        CHECK(f.has_result() && !f.has_high_result() && f.result() == destination);
        CHECK(m.regs.gpr == before.gpr && m.regs.gpr_known == before.gpr_known);
        CHECK(m.remaining == budget && m.policy.remaining() == shadow && get(sp - 4) == canary);
        CHECK(m.x87.snapshot().known == FpStatus::conditions && m.mxcsr == 0x1fa1);
    }
};

void identity_and_state() {
    Fixture t(false), other;
    auto& m = t.m;
    Frame f(m, m.environment, site(scale));
    t.refuse(f, scale.service); // no x87 snapshot
    t.profile(0x037e, 0x8081); // unmasked pending invalid
    t.refuse(f, scale.service);
    t.profile(0x077f);
    t.refuse(f, scale.service);
    t.profile(0x037f);
    for (u32 unsupported : {0x1fc0u, 0x9f80u, 0x1f00u, 0x11f80u}) {
        m.mxcsr = unsupported; t.refuse(f, scale.service);
    }
    m.mxcsr = 0x1fa1;
    m.regs.known.invalidate(0x20a);
    t.refuse(f, scale.service, Stop::undefined_flag);
    m.regs.known.define(0x20a);
    t.refuse(f, scale.service, {}, Status::ok, {});
    for (auto label : {Site{scale.pc, 6, Site::whole_instruction}, {scale.pc, 5, 0}}) {
        Frame bad(m, m.environment, label); t.refuse(bad, scale.service);
    }
    Frame foreign(other.m, m.environment, site(scale)), env(m, other.m.environment, site(scale));
    t.refuse(foreign, scale.service); t.refuse(env, scale.service);
    CHECK(other.get(out) == canary);
    Frame dirty(m, m.environment, site(scale));
    dirty.set_result_pair(7, 17); t.refuse(dirty, scale.service);
    CHECK(dirty.result() == 7 && dirty.high_result() == 17);
    m.init.emplace(m.ram, m.stack); t.refuse(f, scale.service); m.init.reset();
    t.point(sp + 4); t.refuse(f, scale.service, Stop::bad_call); t.point(sp);
    m.regs.gpr_known &= ~(1u << (esp + 3)); t.refuse(f, scale.service, Stop::undefined_gpr);
    m.regs.gpr_known = 15u << esp;
    m.remaining = 0; t.refuse(f, scale.service, Stop::exhausted); m.remaining = 1;
    CHECK(t.get(out) == canary);
    t.accept(scale, out); t.expect(out, scaled);
}

void mixed_provenance() {
    Fixture t;
    auto& ram = t.m.ram;
    u32 base;
    CHECK(GuestHeap::allocate(ram, setup, page + 32, base) == Status::ok);
    const u32 heap = base + page - 32; // exact 64 bytes remaining, one ledger entry across two pages
    t.put(heap - 4, canary);
    t.affine(sp, heap + 4); t.refuse(translate);
    u32 v;
    CHECK(ram.load(setup, heap + 4, v) == GuestMemory::uninitialized);
    t.affine(sp, heap); t.accept(translate, heap); t.expect(heap, translated);
    t.seed(sp + 8); t.put(sp + 4, sp + 8);
    t.accept(to_heap, heap); t.expect(heap, swapped); t.expect(sp + 8, original);
    t.put(sp, out); t.put(sp + 4, heap);
    t.accept(from_heap, out); t.expect(out, original); t.expect(heap, swapped);
    CHECK(t.get(heap - 4) == canary);
    // A final-byte fault must not publish even the first lane. Shrink, then
    // regrow at the same address; the old suffix is no longer initialized.
    u32 resized;
    CHECK(GuestHeap::resize(ram, setup, base, page + 31, resized) == Status::ok && resized == base);
    t.refuse(from_heap); t.expect(out, original);
    CHECK(GuestHeap::resize(ram, setup, base, page + 32, resized) == Status::ok && resized == base);
    t.refuse(from_heap, Stop::memory, GuestMemory::uninitialized);
    CHECK(ram.last_fault() && ram.last_fault()->failed_at == heap + 63); t.expect(out, original);
    t.put(sp + 4, out); t.accept(in_place, out); t.expect(out, swapped);
    t.put(sp + 4, out + 64); t.seed(out + 64);
    t.accept(separate, out); t.expect(out, swapped); t.expect(out + 64, original);
}

void protected_intervals() {
    Fixture t;
    auto& p = t.m.policy;
    t.put(sp + 4, out + 64); t.seed(out + 64);
    const auto e = edges[0];
    const auto enter = [&](u32 slot) {
        CHECK(p.call(CallKind::direct, e.site, e.target, e.resume, slot + 4).status == CallStatus::ok);
    };
    enter(out + 124); // last source word protected, destination entirely free
    t.refuse(separate, Stop::bad_call); CHECK(t.get(out) == canary);
    CHECK(p.ret(e.resume, out + 124).status == CallStatus::ok);
    enter(out + 128);
    t.put(exception_list_address, out + 132); t.put(out + 132, high - 8); t.put(high - 8, UINT32_MAX);
    t.accept(separate, out); t.expect(out, swapped);

    // Install a synthetic open-helper record. Its protected ceiling, not
    // the far higher stack end, cuts through the final destination word.
    Fixture h;
    auto& open = h.m.policy;
    const auto a = edges[1];
    CHECK(open.call(CallKind::direct, a.site, a.target, a.resume, high - 8).status == CallStatus::ok);
    const u32 ceiling = high - 36 - 32;
    CHECK(open.ret(a.resume, ceiling - 4, 0, a.return_site).status == CallStatus::ok);
    const u32 at = ceiling - 84;
    h.affine(at, at + 24); h.put(ceiling, canary);
    h.refuse(scale, Stop::bad_call); CHECK(h.get(ceiling) == canary);
}

void final_write_and_pending() {
    Fixture denied(true, Rights::read_write, sp - low);
    denied.refuse(scale, Stop::memory, GuestMemory::denied);
    const auto fault = denied.m.ram.last_fault();
    CHECK(fault && fault->address == sp - 4 && fault->size == 4 && denied.get(out) == canary);
    Fixture seam_fault(true, Rights::read);
    auto& ram = seam_fault.m.ram;
    CHECK(ram.store_partial(setup, out + 4, {}, 1) == Status::ok);
    seam_fault.refuse(scale, Stop::memory, GuestMemory::denied);
    const auto bad = ram.last_fault();
    CHECK(bad && bad->address == out && bad->size == 64 && bad->failed_at == seam);
    CHECK(seam_fault.get(out) == canary && seam_fault.get(sp - 4) == canary);
    u8 b;
    CHECK(ram.load(setup, out + 4, b) == GuestMemory::uninitialized);
}
} // namespace

int main() {
    identity_and_state();
    mixed_provenance();
    protected_intervals();
    final_write_and_pending();
}
