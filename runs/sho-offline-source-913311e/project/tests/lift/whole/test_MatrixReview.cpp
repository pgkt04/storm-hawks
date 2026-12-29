// Only the frozen permit's labels and stack displacements are metadata. All
// callers, addresses, RAM, words and CPU state below are invented. Link the
// unmodified production service.cpp, not an image, generated body or loader.
#include "matrix_boundary.hpp"
#include "guest_heap.hpp"
#include "text_calls.hpp"

#include <algorithm>
#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iterator>
#include <optional>
#include <utility>

namespace whole {
LocalInput sample_input() { std::abort(); } // Any sampler use is a test failure.
}

namespace {
using namespace whole;
using matrix_detail::Rule;
using R = GuestMemory::Rights;
using Words = std::array<u32, 16>;
constexpr Site setup{0x1310, 1, Site::whole_instruction};
constexpr CallEdge edge{0x1440, 0x1520, 0x1445};
constexpr u32 page = GuestMemory::page_size, low = 0x160000, seam = low + page, high = low + 4 * page;
constexpr unsigned df = 0x20a, arithmetic[]{512, 514, 516, 518, 519, 523};
constexpr u32 one = 0x3f800000, x = 0x80000000, y = 0x00800003, z = 0xff7fffff, poison = 0xa11ce777;
constexpr Words translation{one,0,0,0, 0,one,0,0, 0,0,one,0, x,y,z,one};
constexpr Words scaling{x,0,0,0, 0,y,0,0, 0,0,z,0, 0,0,0,one};
constexpr Words source{0x40000001,0x40000002,0x40000003,0x40000004,
                       0x40000005,0x40000006,0x40000007,0x40000008,
                       0x40000009,0x4000000a,0x4000000b,0x4000000c,
                       0x4000000d,0x4000000e,0x4000000f,0x80000000};
constexpr Words transposed{source[0],source[4],source[8],source[12],source[1],source[5],source[9],source[13],
                           source[2],source[6],source[10],source[14],source[3],source[7],source[11],source[15]};
constexpr Service move_words = Service::matrix_transpose;
constexpr Rule invented[]{{0x1a10, Service::matrix_translation, 0x40, 0},
                          {0x1a20, Service::matrix_scaling, 0, 0},
                          {0x1a30, move_words, 0, 0}, {0x1a40, move_words, 0x58, 0x58}};
// Intersection upper bound, NOT permits. Displacements here were independently
// identified by the frame reviewers. Do not manufacture successful operands
// from the implementation's out_delta/in_delta (that would bless a bad table).
constexpr Rule reviewed[]{{0x49facb, Service::matrix_translation, 0x20, 0},
                          {0x502cb1, Service::matrix_translation, 0x20, 0},
                          {0x528771, Service::matrix_translation, 0x20, 0},
                          {0x528f2b, Service::matrix_scaling, 0xa0, 0},
                          {0x528fbe, Service::matrix_translation, 0x60, 0},
                          {0x5b42e6, Service::matrix_scaling, 0x60, 0},
                          {0x5e89e8, move_words, 0x58, 0x58}, {0x60dd8b, move_words, 0x18, 0x18}};
#define CHECK(x_) do { if (!(x_)) { std::fprintf(stderr, "MatrixReview:%d: %s\n", __LINE__, #x_); std::abort(); } } while (false)

bool same_fp(const X87Unit::Image& a, const X87Unit::Image& b) {
    if (a.cw != b.cw || a.sw != b.sw || a.occupied != b.occupied || a.fip != b.fip || a.known != b.known) return false;
    for (std::size_t i = 0; i < a.physical.size(); ++i)
        if (a.physical[i].bytes != b.physical[i].bytes) return false;
    return true;
}

struct World : Client {
    Rule row;
    u32 sp, outer, heap{}, out, in;
    bool transpose() const { return row.service == move_words; }
    u32 args() const { return transpose() ? 8 : 16; }
    void put(u32 where, u32 value) { CHECK(ram.store(setup, where, value) == Status::ok); }
    u32 word(u32 where) {
        u32 result = 0;
        CHECK(ram.load(setup, where, result) == Status::ok);
        return result;
    }
    void pointer(u32 value) { std::memcpy(regs.gpr.data() + esp, &value, 4); }
    u32 regword(unsigned offset) const {
        u32 value;
        std::memcpy(&value, regs.gpr.data() + offset, 4);
        return value;
    }
    void data(u32 where, const Words& words) {
        for (unsigned i = 0; i < words.size(); ++i) put(where + 4*i, words[i]);
    }
    Words data(u32 where) {
        Words result;
        for (unsigned i = 0; i < result.size(); ++i) result[i] = word(where + 4*i);
        return result;
    }
    explicit World(Rule permit, u32 shadow_room = 0, bool pending_denied = false, bool suffix_denied = false)
        : Client({&edge, 1}, 0x1000, 0x2000, low, high, 24), row(permit),
          sp(suffix_denied ? seam + page - 32 - row.out_delta :
             seam + ((0u - (row.out_delta ? row.out_delta : row.in_delta)) & 15u)),
          outer(suffix_denied ? seam + 2 * page + 32 :
                sp + (shadow_room ? shadow_room : 0x300u + std::max(row.out_delta, row.in_delta))),
          out(0), in(0) {
        CHECK(outer + 4 <= high);
        stack = {low, high};
        for (u32 p = low; p < high; p += page) {
            const bool read_only = (pending_denied && p < seam) || (suffix_denied && p == seam + page);
            const R rights = read_only ? R::read : R::read_write;
            const u32 begin = pending_denied && p == seam ? sp - seam : 0;
            CHECK(ram.map_page(setup, p, rights, {}, begin) == Status::ok);
        }
        CHECK(ram.map_page(setup, exception_list_address, R::read_write) == Status::ok);
        put(exception_list_address, UINT32_MAX);
        put(exception_list_address + tib_self, exception_list_address);
        put(exception_list_address + tib_stack_limit, low);
        put(exception_list_address + tib_stack_base, high);
        CHECK(policy.call(CallKind::direct, edge.site, edge.target, edge.resume, outer + 4).status == CallStatus::ok);
        callers[0] = 0x1390;
        CHECK(GuestHeap::allocate(ram, setup, 256, heap) == Status::ok);
        out = row.out_delta ? sp + row.out_delta : heap + 16;
        in = row.in_delta ? sp + row.in_delta : heap + 112;
        if (!pending_denied) put(sp - 4, ~poison);
        put(out - 4, ~poison);
        if (!suffix_denied) put(out + 64, poison);
        for (unsigned i = 0; i < (suffix_denied ? 8u : 16u); ++i) put(out + 4*i, poison);
        if (transpose()) data(in, source);
        put(sp, out);
        if (transpose()) put(sp + 4, in);
        else { put(sp + 4, x); put(sp + 8, y); put(sp + 12, z); }
        put(outer, static_cast<u32>(edge.resume));
        regs.gpr.fill(0xa9);
        pointer(sp);
        regs.gpr_known &= ~0xfffu; // Caller-saved dwords are not service arguments.
        for (auto f : arithmetic) { regs.known.define(f); regs.flags[f - flags_base] = 1; }
        regs.known.define(df); regs.flags[df - flags_base] = 0;
        xmm[2].lanes = {3, 11, 17, 29}; xmm[2].known = xmm_all_lanes;
        mxcsr = 0x1f80;
        X87Unit::Image image{};
        image.cw = 0x037f; image.known = FpStatus::conditions;
        CHECK(x87.restore(image) == Status::ok);
        environment.input = {97, 101, 103, 107, 109, 113}; counter_high_water = 127;
    }

    // Inspect status and value byte-by-byte; an undefined/denied last byte
    // must not hide a prefix write. Ignore RAM's diagnostic last_fault only.
    template<std::size_t N>
    auto window(Word start) {
        std::array<std::pair<Status, u8>, N> result{};
        for (std::size_t i = 0; i < N; ++i) {
            auto& [status, value] = result[i];
            status = start + i > UINT32_MAX ? GuestMemory::wrap : ram.load(setup, u32(start + i), value);
        }
        return result;
    }
    auto flags() const {
        std::array<bool, flags_end - flags_base> defined{};
        for (unsigned i = 0; i < defined.size(); ++i) defined[i] = regs.known.defined(flags_base + i);
        return defined;
    }
    auto inputs() const {
        const auto& t = environment.input;
        return std::array<Word, 7>{t.filetime,t.ticks_ms,t.counter,t.frequency,t.process_id,t.thread_id,counter_high_water};
    }
    void still_enclosed(Word budget) {
        CHECK(policy.remaining() == budget && policy.depth() == 1 && word(outer) == edge.resume);
    }
    template<class Action>
    void unchanged(u32 label, u32 also_watch, Action action, std::optional<Stop> why = {}, Status memory = Status::ok) {
        const auto g = regs; const auto known = flags();
        const auto lanes = xmm; const auto fp = x87.snapshot(); const auto mx = mxcsr;
        const auto budget = remaining, shadow = policy.remaining(); const auto owner = opaque_owner();
        const auto frame = window<28>(sp - 8); const auto dest = window<72>(out - 4); const auto src = window<64>(in);
        const auto extra = window<64>(also_watch); const auto env = inputs();
        const auto tib = window<32>(exception_list_address); const auto before_outer = window<4>(outer);
        const auto available = GuestHeap::storage_remaining(ram, heap);
        const auto caller = callers[0]; const bool direct = policy.direct_frame(edge.site, edge.target, edge.resume, outer);
        try { action(); CHECK(false); }
        catch (const Blocked& e) { CHECK(e.site == label && !why); }
        catch (const Fault& e) {
            CHECK(e.pc == label && why && e.reason == *why && e.memory == memory);
            if (*why == Stop::bad_call) CHECK(e.call == CallStatus::stack_bounds);
        }
        CHECK(remaining == budget && policy.remaining() == shadow && policy.depth() == 1 && opaque_owner() == owner);
        CHECK(regs.gpr == g.gpr && regs.gpr_known == g.gpr_known && regs.flags == g.flags && flags() == known);
        CHECK(same_fp(fp, x87.snapshot()) && mxcsr == mx && inputs() == env);
        for (unsigned i = 0; i < xmm.size(); ++i) CHECK(xmm[i].known == lanes[i].known && xmm[i].lanes == lanes[i].lanes);
        CHECK(window<28>(sp - 8) == frame && window<72>(out - 4) == dest && window<64>(in) == src);
        CHECK(window<64>(also_watch) == extra && window<32>(exception_list_address) == tib && window<4>(outer) == before_outer);
        CHECK(GuestHeap::storage_remaining(ram, heap) == available);
        CHECK(callers[0] == caller && policy.direct_frame(edge.site, edge.target, edge.resume, outer) == direct);
    }
};

// Never use a supplied span at the production entry; invented labels exercise
// the same boundary directly even if the frozen table selects no such family.
struct Attempt {
    World& w;
    bool fused;
    void run(u32 pc, Service family) {
        if (fused) { local_call(w, pc, family); return; }
        Frame frame(w, w.environment, {pc, 5, Site::whole_instruction});
        try { matrix_detail::apply(w, frame, family, invented); }
        catch (...) { CHECK(!frame.has_result() && !frame.has_high_result()); throw; }
        CHECK(frame.has_result() && !frame.has_high_result() && frame.result() == w.word(w.sp));
    }
    void refuse(u32 watch = 0, std::optional<Stop> why = {}, Status status = Status::ok) {
        w.unchanged(w.row.pc, watch, [&] { run(w.row.pc, w.row.service); }, why, status);
    }
};

void success(Rule row, bool fused) {
    World w(row);
    w.regs.gpr_known |= 0x590u; // ECX and EDX each have known AND unknown bytes; neither is a readable dword.
    const auto before = w.regs; const auto fp = w.x87.snapshot(); const auto mx = w.mxcsr;
    const auto args = w.window<16>(w.sp); const auto src = w.window<64>(w.in);
    const auto env = w.inputs(); const auto old_ret = w.word(w.sp - 4);
    const auto prefix = w.word(w.out - 4), suffix = w.word(w.out + 64);
    const auto shadow = w.policy.remaining();
    w.remaining = 1;
    Attempt{w, fused}.run(row.pc, row.service);
    CHECK(w.data(w.out) == (w.transpose() ? transposed : row.service == Service::matrix_scaling ? scaling : translation));
    CHECK(w.word(w.out - 4) == prefix && w.word(w.out + 64) == suffix && w.window<16>(w.sp) == args);
    CHECK(w.in == w.out || w.window<64>(w.in) == src);
    const auto after_fp = w.x87.snapshot();
    CHECK(w.mxcsr == mx && w.inputs() == env);
    if (fused) CHECK(after_fp.cw == fp.cw && after_fp.occupied == fp.occupied && !((after_fp.sw ^ fp.sw) & ~FpStatus::conditions));
    else CHECK(same_fp(fp, after_fp));
    w.still_enclosed(shadow);
    if (!fused) {
        CHECK(w.remaining == 1 && w.word(w.sp - 4) == old_ret && w.regs.gpr == before.gpr && w.regs.gpr_known == before.gpr_known);
        return;
    }
    CHECK(!w.remaining && w.word(w.sp - 4) == row.pc + 5 && w.regword(esp) == w.sp + w.args() && w.regword(0) == w.out);
    CHECK(w.regs.gpr_known == ((before.gpr_known & ~0xfffu) | 15));
    for (unsigned i = 12; i < before.gpr.size(); ++i)
        if (i < esp || i >= esp + 4) CHECK(before.gpr[i] == w.regs.gpr[i]);
    for (auto bit : arithmetic) CHECK(!w.regs.known.defined(bit));
    CHECK(w.regs.known.defined(df) && !w.regs.flags[df - flags_base] && !w.x87.snapshot().known);
    for (const auto& lane : w.xmm) CHECK(!lane.known);
}

void refusals(Rule row, bool fused) {
    World w(row); Attempt a{w, fused};
    const Service other = row.service == Service::matrix_translation ? Service::matrix_scaling : Service::matrix_translation;
    w.unchanged(row.pc, w.out, [&] { a.run(row.pc, other); });
    w.unchanged(row.pc + 1, w.out, [&] { a.run(row.pc + 1, row.service); });
    const u32 last_input = w.transpose() ? w.in + 60 : w.sp + 12;
    const u32 saved = w.word(last_input);
    for (u32 bad : {0x00000001u, 0xff800000u, 0x7fc00001u}) { w.put(last_input, bad); a.refuse(); }
    w.put(last_input, saved);
    CHECK(w.ram.store_partial(setup, last_input + 3, {}, 1) == Status::ok);
    a.refuse(0, Stop::memory, GuestMemory::uninitialized);
    w.put(last_input, saved);

    // Enough ordinary stack space is not permission for a different local.
    // Relocate BOTH matching transpose arguments together: no partial alias,
    // no new alignment issue, no extent, rights, or shadow failure is involved.
    const u32 alternate = w.sp + std::max(row.out_delta, row.in_delta) + 0x100;
    w.put(w.sp, alternate);
    if (w.transpose() && w.in == w.out) w.put(w.sp + 4, alternate);
    a.refuse(alternate);
    w.put(w.sp, w.out); if (w.transpose()) w.put(w.sp + 4, w.in);
    if (row.out_delta) {
        const u32 substitute = w.heap + 16;
        w.data(substitute, source); w.put(w.sp, substitute);
        if (w.transpose() && w.in == w.out) w.put(w.sp + 4, substitute);
        a.refuse(substitute); // A live heap never substitutes for an identified stack local.
        w.put(w.sp, w.out); if (w.transpose()) w.put(w.sp + 4, w.in);
    }
    if (w.transpose()) {
        w.data(alternate, source); w.put(w.sp + 4, alternate);
        a.refuse(alternate); // Right destination, initialized source at the wrong stack offset.
        w.put(w.sp + 4, w.in);
    }
    for (u32 outside : {w.sp - 4, w.sp, w.out + 1, exception_list_address, 0xfffffff0u}) {
        w.put(w.sp, outside); a.refuse(outside);
    }
    w.put(w.sp, w.out);
    const auto hold = w.policy.hold_return(); CHECK(hold.depth() == 1);
    a.refuse(); CHECK(w.policy.holds(hold)); // No receipt was copied to Client::init_frame.
}

void heap_edges() {
    // Both adjacent ledgers are live, RW and fully mapped. A cross-origin
    // 64-byte output must not touch the valid suffix of the first allocation.
    World w(invented[1]); Attempt a{w, false}; u32 first{}, second{};
    CHECK(GuestHeap::allocate(w.ram, setup, page, first) == Status::ok);
    CHECK(GuestHeap::allocate(w.ram, setup, page, second) == Status::ok && second == first + page);
    w.data(first + page - 32, source); w.put(w.sp, first + page - 32); a.refuse(first + page - 32);
    CHECK(GuestHeap::release(w.ram, setup, first) == Status::ok);
    CHECK(w.ram.map_page(setup, first, R::read_write) == GuestMemory::alias); // Retired arena VAs stay reserved.
    w.put(w.sp, first); a.refuse(first);
    constexpr u32 mapped = 0x142000;
    CHECK(w.ram.map_page(setup, mapped, R::read_write) == Status::ok);
    w.data(mapped, source); w.put(w.sp, mapped); a.refuse(mapped); // Fully accessible non-ledger output.
    World t(invented[2]); Attempt b{t, false};
    for (u32 offset : {4u, 16u, 60u}) {
        t.put(t.sp, t.in + offset); b.refuse(t.in + offset);
        t.put(t.sp, t.in - offset); b.refuse(t.in - offset);
    }
    t.put(t.sp, t.out);
    CHECK(t.ram.map_page(setup, mapped, R::read_write) == Status::ok);
    t.data(mapped, source); t.put(t.sp + 4, mapped); b.refuse(mapped);
    t.put(t.sp + 4, t.in); t.put(t.sp, t.in + 64);
    b.run(t.row.pc, t.row.service); CHECK(t.data(t.in + 64) == transposed && t.data(t.in) == source);
    t.put(t.sp, t.in); b.run(t.row.pc, t.row.service); CHECK(t.data(t.in) == transposed);
}

void protected_and_partial() {
    World short_local(invented[0], invented[0].out_delta + 60);
    CHECK(short_local.policy.fits_service(short_local.sp, short_local.args()));
    Attempt{short_local, false}.refuse(short_local.out, Stop::bad_call);
    World exact(invented[3], invented[3].out_delta + 64);
    Attempt{exact, false}.run(exact.row.pc, exact.row.service);
    CHECK(exact.data(exact.out) == transposed && exact.word(exact.outer) == edge.resume);

    World clipped(invented[0], 0, false, true);
    CHECK(clipped.out + 32 == seam + page && clipped.policy.fits_service(clipped.sp, clipped.row.out_delta + 64));
    Attempt{clipped, false}.refuse(clipped.out, Stop::memory, GuestMemory::denied);

    World writable(invented[1]);
    CHECK(writable.ram.store_partial(setup, writable.out, {}, 64) == Status::ok);
    Attempt{writable, false}.run(writable.row.pc, writable.row.service);
    CHECK(writable.data(writable.out) == scaling); // initialized input, output may be undefined
    writable.put(writable.sp, writable.heap + 20); // legal dword, not a 16-byte alignment promise
    Attempt{writable, false}.run(writable.row.pc, writable.row.service);
    CHECK(writable.data(writable.heap + 20) == scaling);

    World w(invented[0]); Attempt a{w, false};
    w.put(exception_list_address, w.out + 60); // overlaps just the last complete word
    a.refuse();
    const u32 node = w.outer + 64;
    w.put(exception_list_address, node); w.put(node + 4, 0x1820);
    w.put(node, w.out + 60); a.refuse(); // apparently harmless head hides backward link
    w.put(node, node); a.refuse(); // invalid chain, even without direct data overlap
    w.put(exception_list_address, UINT32_MAX);
    w.regs.flags[df - flags_base] = 1; a.refuse(); w.regs.flags[df - flags_base] = 0;
    w.regs.known.invalidate(df); a.refuse(0, Stop::undefined_flag); w.regs.known.define(df);
    w.mxcsr.reset(); a.refuse(); w.mxcsr = 0x1f80;
    auto fp = w.x87.snapshot(); fp.occupied = 0x80;
    CHECK(w.x87.restore(fp) == Status::ok); a.refuse();
    fp.occupied = 0; CHECK(w.x87.restore(fp) == Status::ok);
    a.run(w.row.pc, w.row.service); CHECK(w.data(w.out) == translation);
}

void fused_guards(Rule row) {
    { World w(row, 0, true); Attempt{w, true}.refuse(0, Stop::memory, GuestMemory::denied); }
    { World w(row); w.regs.gpr_known &= ~(1u << (esp + 2)); Attempt{w, true}.refuse(0, Stop::undefined_gpr); }
    { World w(row); w.remaining = 0; Attempt{w, true}.refuse(0, Stop::exhausted); }
    { World w(row, row.service == move_words ? 4 : 12); Attempt{w, true}.refuse(0, Stop::bad_call); }
    for (u32 slot : {0x8a49c0u, 0x8a49acu, 0x8a49b4u}) {
        World w(row); const ImportDefinition def{0x1810, 0x1820, slot, 24};
        Step(w, def.load_pc, 6).retire_import(def); // Invented nonnumeric tag; slot is metadata, never read or called.
        Attempt{w, true}.refuse();
        w.unchanged(row.pc, w.out, [&] { text_calls::invoke(w, def.owner, row.pc, {def, row.pc}); });
    }
}
} // namespace

int main() {
    for (const Rule r : invented) {
        success(r, false); refusals(r, false);
        World w(r); Attempt{w, true}.refuse(); // No invented permit reaches the frozen wrapper.
        for (u32 label : {0x696cfau, 0x696d18u, 0x696d0cu, 0x8a49c0u, 0x8a49acu, 0x8a49b4u})
            w.unchanged(label, w.out, [&] { local_call(w, label, r.service); });
    }
    heap_edges(); protected_and_partial();
    for (const Rule r : matrix_detail::rules) {
        const auto it = std::ranges::find(reviewed, r.pc, &Rule::pc);
        CHECK(it != std::end(reviewed));
        success(*it, true); refusals(*it, true); fused_guards(*it);
    }
    for (const Rule r : reviewed)
        if (std::ranges::find(matrix_detail::rules, r.pc, &Rule::pc) == std::end(matrix_detail::rules)) {
            World w(r); Attempt{w, true}.refuse(); // A narrower final selection remains a stop.
        }
}
