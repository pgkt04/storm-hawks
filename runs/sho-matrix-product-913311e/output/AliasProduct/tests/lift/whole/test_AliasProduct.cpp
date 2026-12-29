// Invented RAM, callers, arguments and raw words. Frozen rules, if any, are
// metadata only, tested through the ordinary linked service.cpp entry point.
#include "product_boundary.hpp"

#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iterator>
#include <optional>
#include <utility>

namespace whole {
LocalInput sample_input() { std::abort(); } // A product must never sample anything.
}

namespace {
using namespace whole;
using product_detail::Rule;
using Access = GuestMemory::Access;
using Rights = GuestMemory::Rights;
#define CHECK(expr) do { if (!(expr)) { std::fprintf(stderr, "AliasProduct:%d: %s\n", __LINE__, #expr); std::abort(); } } while (false)

constexpr auto mm = Service::matrix_product, vn = Service::normal_product;
constexpr Rule heap_m{0x2410, mm, 0, 0, 0}, heap_v{0x2420, vn, 0, 0, 0};
constexpr Rule locals{0x2430, mm, 12, 76, 140}, last_out{0x2440, vn, 88, 76, 12},
               last_in{0x2450, vn, 76, 88, 12}, last_rhs{0x2460, vn, 12, 24, 36};
constexpr Rule seam_m{0x2470, mm, 12, 0, 0}, seam_v{0x2480, vn, 12, 0, 0};
constexpr Rule spare_m{0x2490, mm, 76, 140, 204}, spare_v{0x24a0, vn, 76, 88, 100};
constexpr Rule invented[]{heap_m, heap_v, locals, last_out, last_in, last_rhs, seam_m, seam_v, spare_m, spare_v};
constexpr Site seed{0x2100, 1, Site::whole_instruction};
constexpr CallEdge outer{0x2200, 0x2280, 0x2205};
constexpr CallEdge open{0x2300, 0x2380, 0x2305, FrameAction::open, 32, 0x2390, 0x2330};
constexpr CallEdge edges[]{outer, open};
constexpr u32 page = GuestMemory::page_size, low = 0x150000, seam = low + page, high = low + 4 * page;
constexpr u32 df = 0x20a, arithmetic[]{512, 514, 516, 518, 519, 523};
constexpr u32 a = 0x3f800000, b = 0x40000000, c = 0x40400000, d = 0x40800000;
// Noncommuting inputs; the vector is the first three words of L. In R the
// final row must not translate the vector, and the last column is not stored.
constexpr u32 L[]{a,b,c,d, d,c,b,a, b,a,d,c, c,d,a,b};
constexpr u32 R[]{a,a,0,d, b,0,a,0, 0,a,b,a, a,a,a,a};
constexpr u32 matrix_answer[]{0x41100000,0x41000000,0x41400000,0x41300000, // 9,8,12,11
                              0x41300000,0x40e00000,0x41000000,0x41980000, // 11,7,8,19
                              0x40e00000,0x41100000,0x41400000,0x41700000, // 7,9,12,15
                              0x41500000,0x40c00000,0x41000000,0x41700000}; // 13,6,8,15
constexpr u32 normal_answer[]{0x40a00000,0x40800000,0x41000000}; // 5,4,8

enum class Entry { direct, linked };
struct World : Client {
    Rule row;
    Entry entry;
    u32 sp, heap{}, p[3]{};
    u32 width(unsigned role) const { return role == 2 || row.service == mm ? 64 : 12; }
    void put(u32 at, u32 value) { CHECK(ram.store(seed, at, value) == Status::ok); }
    void bind(unsigned role, u32 at) { p[role] = at; put(sp + 4 * role, at); }
    void fill_inputs() {
        for (u32 offset = 0; offset < width(1); offset += 4) put(p[1] + offset, L[offset / 4]);
        for (u32 offset = 0; offset < 64; offset += 4) put(p[2] + offset, R[offset / 4]);
    }
    void enclose(u32 slot) {
        CHECK(policy.call(CallKind::direct, outer.site, outer.target, outer.resume, slot + 4).status == CallStatus::ok);
        callers[policy.depth() - 1] = 0x2180;
        put(slot, static_cast<u32>(outer.resume));
    }
    explicit World(Rule r, Entry e = Entry::direct, u32 start = seam + 128, u32 read_only = 0)
        : Client(edges, 0x2000, 0x3000, low, high, 19), row(r), entry(e), sp(start) {
        stack = {low, high};
        for (u32 base = low; base < high; base += page)
            CHECK(ram.map_page(seed, base, base == read_only ? Rights::read : Rights::read_write) == Status::ok);
        CHECK(ram.map_page(seed, exception_list_address, Rights::read_write) == Status::ok);
        put(exception_list_address, UINT32_MAX);
        put(exception_list_address + tib_stack_base, high); put(exception_list_address + tib_stack_limit, low);
        CHECK(GuestHeap::allocate(ram, seed, 576, heap) == Status::ok);
        if ((sp - 4) / page != read_only / page) put(sp - 4, 0xdead0021);
        bind(0, r.out_delta ? sp + r.out_delta : heap + 4);
        bind(1, r.left_delta ? sp + r.left_delta : heap + 340);
        bind(2, r.right_delta ? sp + r.right_delta : heap + 436);
        fill_inputs();
        regs.gpr.fill(0xd7); regs.gpr_known = 0xfffff59au; // mixed stale and known caller-saved bytes
        std::memcpy(regs.gpr.data() + esp, &sp, sizeof(sp));
        for (unsigned bit : arithmetic) { regs.known.define(bit); regs.flags[bit - flags_base] = 1; }
        regs.known.define(df); regs.known.define(0x209); regs.flags[0x209 - flags_base] = 1;
        xmm[6].lanes = {3,5,7,11}; xmm[6].known = 13;
        mxcsr = 0x1fa5;
        X87Unit::Image fp{};
        fp.cw = r.service == mm ? 0x027f : 0x037f; fp.sw = 0x1720; fp.known = FpStatus::conditions;
        fp.physical[5].bytes[2] = 0x58;
        CHECK(x87.restore(fp) == Status::ok);
        environment.input = {17,19,23,29,31,37}; counter_high_water = 41;
    }

    // Include the byte definition mask, not just readable dwords. Intersecting
    // windows are intentional (in-place objects, adjacent slots and arguments).
    auto watch(bool predict_success) {
        const u32 starts[]{sp - 8, p[0] - 4, p[1] - 4, p[2] - 4, exception_list_address, high - 72};
        std::array<std::array<std::pair<Status, u8>, 72>, std::size(starts)> bytes{};
        for (unsigned i = 0; i < bytes.size(); ++i) {
            for (unsigned j = 0; j < bytes[i].size(); ++j) {
                auto& [status, value] = bytes[i][j];
                const Word pos = Word{starts[i]} + j;
                if (predict_success && pos >= p[0] && pos - p[0] < width(0)) {
                    const auto k = pos - p[0];
                    const u32 answer = row.service == mm ? matrix_answer[k / 4] : normal_answer[k / 4];
                    status = Status::ok; value = u8(answer >> (8 * (k % 4)));
                } else if (predict_success && entry == Entry::linked && pos >= sp - 4 && pos < sp) {
                    status = Status::ok; value = u8((row.pc + 5) >> (8 * (pos - (sp - 4))));
                } else status = pos > UINT32_MAX ? GuestMemory::wrap : ram.load(seed, u32(pos), value);
            }
        }
        return bytes;
    }
    auto sampled() const {
        const auto& in = environment.input;
        return std::array<Word, 7>{in.filetime,in.ticks_ms,in.counter,in.frequency,in.process_id,in.thread_id,counter_high_water};
    }
    void expect(bool success, std::optional<Stop> why = {}, Status memory = Status::ok, u32 at = 0) {
        const auto bytes = watch(success);
        const auto before = regs; const auto lanes = xmm; const auto fp = x87.snapshot(); const auto mx = mxcsr;
        const auto owner = opaque_owner(); const auto env = sampled(); const auto ticks = remaining;
        const auto depth = policy.depth(); const auto budget = policy.remaining(); const bool hold = policy.has_return_hold();
        const auto caller = callers[depth ? depth - 1 : 0];
        const auto epoch = ram.snapshot_epoch(); const auto live = GuestHeap::storage_remaining(ram, heap);
        std::optional<Frame> frame;
        try {
            if (entry == Entry::linked) local_call(*this, row.pc, row.service);
            else {
                frame.emplace(*this, environment, Site{row.pc, 5, Site::whole_instruction});
                product_detail::apply(*this, *frame, row.service, invented);
            }
            CHECK(success);
        } catch (const Blocked& e) {
            CHECK(!success && !why && e.site == row.pc);
        } catch (const Fault& e) {
            CHECK(!success && why && e.pc == row.pc && e.reason == *why && e.memory == memory);
            if (*why == Stop::bad_call) CHECK(e.call == CallStatus::stack_bounds);
            if (*why == Stop::memory) {
                const auto fault = ram.last_fault();
                CHECK(fault && fault->site.va == row.pc && fault->status == memory && fault->failed_at == at);
                if (memory == GuestMemory::uninitialized) CHECK(fault->access == Access::load);
                else {
                    CHECK(fault->access == Access::store);
                    CHECK(fault->address == (at == sp - 4 ? at : p[0]) && fault->size == (at == sp - 4 ? 4 : width(0)));
                }
            }
        }
        if (frame) {
            CHECK(frame->has_result() == success && !frame->has_high_result());
            if (success) CHECK(frame->result() == p[0]);
        }
        CHECK(watch(false) == bytes && epoch == ram.snapshot_epoch() && GuestHeap::storage_remaining(ram, heap) == live);
        CHECK(sampled() == env && opaque_owner() == owner && policy.remaining() == budget);
        CHECK(policy.depth() == depth && policy.has_return_hold() == hold);
        CHECK(callers[depth ? depth - 1 : 0] == caller);
        const bool retired = success && entry == Entry::linked;
        CHECK(remaining + unsigned(retired) == ticks && mxcsr == mx);
        const auto after = x87.snapshot();
        CHECK(after.cw == fp.cw && after.sw == fp.sw && after.occupied == fp.occupied && after.fip == fp.fip);
        CHECK(after.known == (retired ? 0 : fp.known));
        for (unsigned i = 0; i < fp.physical.size(); ++i) CHECK(after.physical[i].bytes == fp.physical[i].bytes);
        for (unsigned i = 0; i < lanes.size(); ++i) {
            if (retired) CHECK(!xmm[i].known);
            else CHECK(xmm[i].known == lanes[i].known && xmm[i].lanes == lanes[i].lanes);
        }
        if (retired) {
            u32 eax, next;
            std::memcpy(&eax, regs.gpr.data(), 4); std::memcpy(&next, regs.gpr.data() + esp, 4);
            CHECK(eax == p[0] && next == sp + 12 && regs.gpr_known == ((before.gpr_known & ~0xfffu) | 15u));
            for (unsigned i = 12; i < before.gpr.size(); ++i)
                if (i < esp || i >= esp + 4) CHECK(before.gpr[i] == regs.gpr[i]);
            for (auto flag : arithmetic) CHECK(!regs.known.defined(flag));
            CHECK(regs.known.defined(df) && !regs.flags[df - flags_base]);
            CHECK(regs.known.defined(0x209) && regs.flags[0x209 - flags_base]);
        } else {
            CHECK(regs.gpr == before.gpr && regs.gpr_known == before.gpr_known && regs.flags == before.flags);
            for (unsigned i = flags_base; i < flags_end; ++i) CHECK(regs.known.defined(i) == before.known.defined(i));
        }
    }
    void stale(u32 at) {
        u8 saved{};
        CHECK(ram.load(seed, at, saved) == Status::ok);
        CHECK(ram.store_partial(seed, at, {}, 1) == Status::ok);
        expect(false, Stop::memory, GuestMemory::uninitialized, at);
        CHECK(ram.store(seed, at, saved) == Status::ok);
    }
};

void overlaps(Rule r) {
    World w(r);
    // Fully defined, admissible words even on the overlapping portions. An
    // accidental load/FP rejection must not hide an absent overlap check.
    for (u32 i = 0; i < 576; i += 4) w.put(w.heap + i, a);
    const u32 mid = w.heap + 200;
    for (unsigned i = 0; i < 2; ++i) for (unsigned j = i + 1; j < 3; ++j) {
        const u32 old_i = w.p[i], old_j = w.p[j];
        w.bind(j, mid);
        for (u32 x = mid - w.width(i) + 4; x < mid + w.width(j); x += 4) {
            if (x == mid && !i && w.width(i) == w.width(j)) continue;
            w.bind(i, x); w.expect(false);
        }
        w.bind(i, old_i); w.bind(j, old_j);
    }
    for (unsigned i = 0; i < 3; ++i) w.bind(i, mid);
    w.expect(false);
    for (unsigned alias : {0u, 1u, 2u}) {
        if (alias == 2 && r.service == vn) continue;
        World good(r);
        good.bind(1, good.heap + 4); good.bind(2, good.p[1] + good.width(1));
        good.bind(0, alias ? good.p[alias] : good.p[2] + 64);
        good.fill_inputs(); good.expect(true);
    }
}

void subspans(Rule r) {
    World w(r);
    u32 first, second;
    CHECK(GuestHeap::allocate(w.ram, seed, page, first) == Status::ok);
    CHECK(GuestHeap::allocate(w.ram, seed, page, second) == Status::ok && second == first + page);
    for (unsigned i = 0; i < 3; ++i) {
        const auto original = w.p[i];
        for (u32 bad : {second - 4, second - w.width(i) + 4, w.sp + 400}) {
            w.bind(i, bad); w.fill_inputs(); w.expect(false); // two live origins, or ordinary RW local
        }
        w.bind(i, original);
    }
    w.fill_inputs();
    CHECK(GuestHeap::release(w.ram, seed, first) == Status::ok);
    w.bind(0, first); w.expect(false);
    const u32 n = w.width(1);
    u32 block, resized;
    CHECK(GuestHeap::allocate(w.ram, seed, page + 8, block) == Status::ok);
    w.bind(1, block + page + 8 - n); w.bind(0, w.p[1]); w.fill_inputs();
    CHECK(GuestHeap::resize(w.ram, seed, block, page + 7, resized) == Status::ok && resized == block);
    w.expect(false); // complete extent required even at exact address equality
    CHECK(GuestHeap::resize(w.ram, seed, block, page + 8, resized) == Status::ok && resized == block);
    w.expect(false, Stop::memory, GuestMemory::uninitialized, block + page + 7);
    w.fill_inputs(); w.expect(true); // right at end of one origin, no fourth vector word
}

void ceilings(Rule r, u32 end) {
    for (u32 clip : {0u, 4u}) {
        World shadow(r);
        shadow.enclose(shadow.sp + end - clip);
        CHECK(shadow.policy.fits_service(shadow.sp, 12));
        World loader(r, Entry::direct, seam - end + clip);
        loader.stack.end = seam;
        CHECK(loader.policy.fits_service(loader.sp, end));
        // Open-helper RET leaves the policy ceiling 36 + 32 bytes below
        // the outer end. The loader stack and argument-only checks still fit.
        World helper(r, Entry::direct, high - 68 - end + clip);
        auto& policy = helper.policy;
        CHECK(policy.call(CallKind::direct, open.site, open.target, open.resume, high - 8).status == CallStatus::ok);
        CHECK(policy.ret(open.resume, high - 72, 0, open.return_site).status == CallStatus::ok);
        CHECK(policy.fits_service(helper.sp, 12));
        for (World* t : {&shadow, &loader, &helper}) {
            if (clip) t->expect(false, Stop::bad_call);
            else t->expect(true);
        }
    }
    World chain(r);
    const u32 node = chain.sp + end;
    for (u32 head : {node - 4, node + 1, high - 4, chain.sp - 4}) {
        chain.put(exception_list_address, head); chain.expect(false);
    }
    chain.put(exception_list_address, node);
    for (u32 next : {node - 4, node, node + 4}) { chain.put(node, next); chain.expect(false); }
    chain.put(node, high - 8); chain.put(high - 8, UINT32_MAX);
    chain.stale(high - 5); chain.expect(true);
}

void final_store(Rule r) {
    World blocked(r, Entry::direct, seam - 20, seam); // first eight bytes writable; suffix read-only
    blocked.put(blocked.p[0], 0xfdecba98);
    CHECK(blocked.ram.store_partial(seed, blocked.p[0] + 3, {}, 1) == Status::ok);
    blocked.expect(false, Stop::memory, GuestMemory::denied, seam);
    World writable(r, Entry::direct, seam - 20);
    CHECK(writable.ram.store_partial(seed, writable.p[0], {}, writable.width(0)) == Status::ok);
    writable.expect(true); // do not read output before overwriting it
}

void late_value(Rule r) {
    World w(r);
    w.bind(0, w.p[1]);
    for (u32 bad : {0x80000001u, 0x7f800000u, 0x7fc00001u}) {
        w.put(w.p[2] + 60, bad); w.expect(false); // even the ignored normal row must be admissible
    }
    w.fill_inputs();
    if (r.service == mm) {
        for (u32 i : {12u, 28u, 44u}) w.put(w.p[1] + i, 0);
        w.put(w.p[1] + 60, c); w.put(w.p[2] + 60, a + 1); // only the last dot has an inexact product
    } else w.put(w.p[2] + 44, a + 1); // inexact 3*(1+2^-23) only in discarded column
    w.expect(false);
}

void wrong_local() {
    // Preserve the exact set of occupied bytes, just swap same-width roles.
    for (auto r : {locals, last_out}) {
        World w(r);
        const unsigned other = r.service == mm ? 2 : 0;
        const u32 left = w.p[1];
        w.bind(1, w.p[other]); w.bind(other, left);
        w.fill_inputs(); w.expect(false);
    }
    // Isolate each pointer check: [S+12,S+76) is a fully valid spare
    // subspan inside the footprint, but not the local named by any role.
    for (auto r : {spare_m, spare_v}) for (unsigned i = 0; i < 3; ++i) {
        World w(r);
        w.bind(i, w.sp + 12); w.fill_inputs(); w.expect(false);
    }
}

void guards(Rule r, Entry entry) {
    World w(r, entry);
    w.enclose(high - 16);
    for (unsigned i = 0; i < 3; ++i) {
        w.stale(w.sp + 4 * i + 3);
        if (i) w.stale(w.p[i] + w.width(i) - 1);
        const u32 saved = w.p[i];
        for (u32 bad : {w.sp - 4, w.sp, saved + 1, exception_list_address, 0xfffffffcu}) {
            w.bind(i, bad); w.expect(false);
        }
        w.bind(i, saved >= GuestHeap::base ? w.sp + 0x800 : w.heap + 128);
        w.fill_inputs(); w.expect(false); // live storage in the wrong domain
        w.bind(i, saved);
    }
    const auto service = w.row.service;
    w.row.service = service == mm ? vn : mm; w.expect(false); w.row.service = service;
    for (unsigned i = 0; i < 4; ++i) {
        const u32 bit = 1u << (esp + i);
        w.regs.gpr_known &= ~bit; w.expect(false, Stop::undefined_gpr); w.regs.gpr_known |= bit;
    }
    w.regs.known.invalidate(df); w.expect(false, Stop::undefined_flag); w.regs.known.define(df);
    w.regs.flags[df - flags_base] = 1; w.expect(false); w.regs.flags[df - flags_base] = 0;
    w.mxcsr = 0x9fa5; w.expect(false); w.mxcsr = 0x1fa5;
    auto fp = w.x87.snapshot(); fp.occupied = 0x80; CHECK(w.x87.restore(fp) == Status::ok); w.expect(false);
    fp.occupied = 0; CHECK(w.x87.restore(fp) == Status::ok);
    w.remaining = 0; w.expect(false, Stop::exhausted);
    w.remaining = 1; w.expect(true);
    World clipped(r, entry);
    clipped.enclose(clipped.sp + 8); clipped.expect(false, Stop::bad_call);
    World denied(r, entry, seam, low);
    denied.expect(false, Stop::memory, GuestMemory::denied, seam - 4);
    World held(r, entry);
    held.enclose(high - 16);
    const auto receipt = held.policy.hold_return(); CHECK(receipt.depth() == 1);
    held.enclose(high - 32); held.expect(false); CHECK(held.policy.holds(receipt));
    World tagged(r, entry);
    const ImportDefinition tag{0x2010, 0x2030, 0x3030, 24};
    Step(tagged, tag.load_pc, 6).retire_import(tag);
    tagged.expect(false); CHECK(Step(tagged, 0x2040, 1).holds_import(tag));
}
} // namespace

int main() {
    for (const auto r : {heap_m, heap_v}) { overlaps(r); subspans(r); late_value(r); }
    wrong_local();
    ceilings(locals, 204);
    for (const auto r : {last_out, last_in, last_rhs}) ceilings(r, 100);
    for (const auto r : {seam_m, seam_v}) final_store(r);
    for (const auto r : invented) {
        guards(r, Entry::direct);
        World unapproved(r, Entry::linked); unapproved.expect(false);
    }
    for (const auto r : product_detail::rules) guards(r, Entry::linked);
}
