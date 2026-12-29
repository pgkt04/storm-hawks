#include "call_policy.hpp"

#include <array>
#include <cstddef>
#include <iostream>
#include <span>

namespace {
using namespace pcode::integer;

// Entirely synthetic metadata. No instruction bytes, memory, or guest dispatch.
constexpr Word text_lo = 0x1000, text_hi = 0x2000;
constexpr Word stack_lo = 0x10000, stack_hi = 0x40000, sp = 0x20000;
constexpr Word high = Word{1} << 32;
constexpr std::array<CallEdge, 3> edges{{
    {0x1120, 0x1180, 0x1125}, {0x1180, 0x11d0, 0x1185},
    {0x11d0, 0x1120, 0x11d5},
}};
constexpr CallEdge a = edges[0], b = edges[1], c = edges[2];

template<std::size_t N = 2>
auto policy(Word budget = 10, Word lo = stack_lo, Word hi = stack_hi) {
    return CallPolicy<N>{text_lo, text_hi, lo, hi, budget, std::span<const CallEdge>{edges}};
}

template<class Policy>
auto direct(Policy& p, CallEdge e, Word esp) {
    return p.call(CallKind::direct, e.site, e.target, e.resume, esp);
}

struct Checks {
    unsigned total = 0, failed = 0;

    bool check(bool condition, const char* name, CallResult r, std::size_t depth, Word budget) {
        ++total;
        if (condition) return true;
        ++failed;
        std::cerr << name << ": status=" << static_cast<int>(r.status)
                  << " pc=" << r.pc << " esp=" << r.esp
                  << " depth=" << depth << " budget=" << budget << '\n';
        return false;
    }

    template<class P, class F>
    bool deny(const char* name, P& p, CallStatus reason, F transition) {
        const auto depth = p.depth();
        const auto budget = p.remaining();
        const auto r = transition();
        return check(r.status == reason && r.pc == 0 && r.esp == 0 &&
                     p.depth() == depth && p.remaining() == budget,
                     name, r, p.depth(), p.remaining());
    }

    template<class P, class F>
    bool allow(const char* name, P& p, Word pc, Word esp, std::size_t depth, F transition) {
        const auto budget = p.remaining();
        const auto r = transition();
        return check(r.status == CallStatus::ok && r.pc == pc && r.esp == esp &&
                     p.depth() == depth && budget != 0 && p.remaining() == budget - 1,
                     name, r, p.depth(), p.remaining());
    }
};

void edge_matrix(Checks& s) {
    constexpr std::array kinds{CallKind::direct, CallKind::external,
                               CallKind::unknown, CallKind::indirect};
    for (auto kind : kinds) {
        for (std::size_t i = 0; i < edges.size(); ++i) {
            for (std::size_t j = 0; j < edges.size(); ++j) {
                for (std::size_t k = 0; k < edges.size(); ++k) {
                    auto p = policy();
                    auto request = [&] { return p.call(kind, edges[i].site, edges[j].target,
                                                       edges[k].resume, sp); };
                    const bool expected = kind == CallKind::direct && i == j && j == k;
                    const bool ok = expected
                        ? s.allow("exact direct triple", p, edges[j].target, sp - 4, 1, request)
                        : s.deny("mixed triple or wrong kind", p, kind == CallKind::external
                                 ? CallStatus::external : CallStatus::unknown, request);
                    if (!ok) std::cerr << "  matrix kind=" << static_cast<int>(kind)
                                       << " site/target/resume indexes=" << i << '/' << j << '/' << k << '\n';
                }
            }
        }
    }
}

void argument_widths(Checks& s) {
    auto p = policy();
    // Each value has the low bits of an otherwise valid argument. Reject before narrowing.
    s.deny("wide site", p, CallStatus::unknown, [&] { return direct(p, {high+a.site,a.target,a.resume}, sp); });
    s.deny("wide target", p, CallStatus::external, [&] { return direct(p, {a.site,high+a.target,a.resume}, sp); });
    s.deny("wide resume", p, CallStatus::unknown, [&] { return direct(p, {a.site,a.target,high+a.resume}, sp); });
    s.deny("wide push ESP", p, CallStatus::stack_bounds, [&] { return direct(p, a, high+sp); });
    s.deny("one missing return-slot byte", p, CallStatus::stack_bounds, [&] { return direct(p, a, stack_lo+3); });
    s.deny("unlisted plausible next byte", p, CallStatus::unknown, [&] { return direct(p, {a.site,a.target,a.resume+1}, sp); });
    s.deny("unlisted local target", p, CallStatus::unknown, [&] { return direct(p, {a.site,a.target+1,a.resume}, sp); });
    s.deny("text end is not guest code", p, CallStatus::external, [&] { return direct(p, {a.site,text_hi,a.resume}, sp); });
    s.allow("push after refusals", p, a.target, sp-4, 1, [&] { return direct(p, a, sp); });
    s.deny("wide observed return", p, CallStatus::return_mismatch, [&] { return p.ret(high+a.resume, sp-4); });
    s.deny("wide pop ESP", p, CallStatus::stack_bounds, [&] { return p.ret(a.resume, high+sp-4); });
    // 0x10004 would fit this stack in full; it is not an encodable RET imm16.
    s.deny("cleanup cannot truncate to imm16", p, CallStatus::stack_bounds, [&] { return p.ret(a.resume, sp-4, 0x10004); });
    s.deny("cleanup cannot truncate to u32", p, CallStatus::stack_bounds, [&] { return p.ret(a.resume, sp-4, high+4); });
    s.deny("unbounded cleanup cannot wrap", p, CallStatus::stack_bounds, [&] { return p.ret(a.resume, sp-4, ~Word{0}); });
    s.allow("max unsigned imm16 in bytes", p, a.resume, sp+0xffff, 0, [&] { return p.ret(a.resume, sp-4, 0xffff); });
}

void shadow_discipline(Checks& s) {
    auto p = policy();
    s.deny("no host fallback on unframed return", p, CallStatus::empty_shadow, [&] { return p.ret(a.resume, sp-4); });
    s.allow("enter outer", p, a.target, sp-4, 1, [&] { return direct(p, a, sp); });
    s.deny("host-kind call neither enters nor falls through", p, CallStatus::external,
           [&] { return p.call(CallKind::external, b.site, b.target, b.resume, sp-4); });
    s.deny("inner slot would alias outer", p, CallStatus::stack_bounds, [&] { return direct(p, b, sp); });
    s.allow("enter inner below locals", p, b.target, sp-16, 2, [&] { return direct(p, b, sp-12); });
    s.deny("depth refusal preserves both frames", p, CallStatus::depth_limit, [&] { return direct(p, c, sp-16); });
    s.deny("outer frame cannot return before inner", p, CallStatus::return_mismatch, [&] { return p.ret(a.resume, sp-4); });
    s.deny("right PC at wrong slot", p, CallStatus::return_mismatch, [&] { return p.ret(b.resume, sp-4); });
    s.deny("wrong PC at right slot", p, CallStatus::return_mismatch, [&] { return p.ret(a.resume, sp-16); });
    s.deny("cleanup crosses outer slot", p, CallStatus::stack_bounds, [&] { return p.ret(b.resume, sp-16, 9); });
    s.allow("cleanup ends exactly at outer slot", p, b.resume, sp-4, 1, [&] { return p.ret(b.resume, sp-16, 8); });
    s.deny("cannot replay popped frame", p, CallStatus::return_mismatch, [&] { return p.ret(b.resume, sp-16); });
    s.allow("outer frame survives inner refusal", p, a.resume, sp, 0, [&] { return p.ret(a.resume, sp-4); });
    s.deny("retired outer resume not an entry point", p, CallStatus::empty_shadow, [&] { return p.ret(a.resume, sp-4); });
}

void finite_bounds(Checks& s) {
    auto tiny = policy<1>(2, stack_lo, stack_lo+4);
    s.allow("exactly one slot", tiny, c.target, stack_lo, 1, [&] { return direct(tiny, c, stack_lo+4); });
    s.deny("cleanup one past stack", tiny, CallStatus::stack_bounds, [&] { return tiny.ret(c.resume, stack_lo, 1); });
    s.allow("one-past end ESP is representable", tiny, c.resume, stack_lo+4, 0, [&] { return tiny.ret(c.resume, stack_lo); });
    s.deny("only successful transitions spent budget", tiny, CallStatus::budget_exhausted, [&] { return direct(tiny, c, stack_lo+4); });

    auto top = policy<1>(1, high-0x100, high);
    s.deny("one-past address space is not ESP", top, CallStatus::stack_bounds, [&] { return direct(top, a, high); });
    s.allow("last representable ESP", top, a.target, high-5, 1, [&] { return direct(top, a, high-1); });
    s.deny("RET cannot bypass budget", top, CallStatus::budget_exhausted, [&] { return top.ret(a.resume, high-5); });

    auto wrap = policy<1>(2, high-0x100, high);
    s.allow("upper stack push", wrap, a.target, high-5, 1, [&] { return direct(wrap, a, high-1); });
    s.deny("RET result cannot wrap to zero", wrap, CallStatus::stack_bounds, [&] { return wrap.ret(a.resume, high-5, 1); });
    s.allow("exact top return after overflow refusal", wrap, a.resume, high-1, 0, [&] { return wrap.ret(a.resume, high-5); });
}
} // namespace

int main() {
    Checks s;
    edge_matrix(s);
    argument_widths(s);
    shadow_discipline(s);
    finite_bounds(s);
    std::cout << "CallReview: " << s.failed << " failed / " << s.total << " transitions\n";
    return s.failed != 0;
}
