#include "anon_mutex.hpp"

#include <algorithm>
#include <array>
#include <cstdio>
#include <optional>
#include <type_traits>

namespace {
using namespace whole::anon_mutex;
using R = Refusal;
constexpr Word thread = 17, other = 29;
static_assert(!std::is_copy_constructible_v<WordSpace> && !std::is_move_constructible_v<WordSpace>);
static_assert(!std::is_copy_constructible_v<Table> && !std::is_move_constructible_v<Table>);
static_assert(!std::is_constructible_v<Table::Handle, Word> && !std::is_convertible_v<Table::Handle, Word>);
static_assert(!std::is_convertible_v<Nonzero, Word>);

#define CHECK(expr) do { if (!(expr)) { std::fprintf(stderr, "failed at %d: %s\n", __LINE__, #expr); return false; } } while (false)

template<class T> bool denied(const T& result, R reason) {
    const auto* err = std::get_if<R>(&result);
    return err && *err == reason;
}

bool checked_operations() {
    WordSpace space;
    Table missing_thread{space, 0}, table{space, thread};
    CHECK(denied(missing_thread.create(0, 0, 0, 0), R::unknown_thread));
    CHECK(denied(missing_thread.create(thread, 0, 0, 0), R::unknown_thread));
    CHECK(denied(table.create(other, 0, 0, 0), R::unknown_thread));
    CHECK(denied(table.create(0, 0, 0, 0), R::unknown_thread));
    for (Word nonzero : {1u, 0x80000000u, 0xffffffffu}) {
        CHECK(denied(table.create(thread, nonzero, 0, 0), R::unsupported_create));
        CHECK(denied(table.create(thread, 0, nonzero, 0), R::unsupported_create));
        CHECK(denied(table.create(thread, 0, 0, nonzero), R::unsupported_create));
    }
    const auto first = table.create(thread, 0, 0, 0), second = table.create(thread, 0, 0, 0);
    CHECK(std::holds_alternative<Table::Handle>(first) && std::holds_alternative<Table::Handle>(second));
    const auto& a = std::get<Table::Handle>(first);
    const auto& b = std::get<Table::Handle>(second);
    CHECK(a.word() != b.word());
    CHECK(denied(table.release(thread, a, a.word()), R::not_owned));
    CHECK(denied(table.wait(thread, {}, a.word(), Table::infinite), R::bad_handle));
    for (Word wrong : {0u, b.word(), 0x90000004u, 0xfffffffEu, 0xffffffffu, a.word() + 1u}) {
        CHECK(denied(table.wait(thread, a, wrong, Table::infinite), R::bad_handle));
        CHECK(denied(table.release(thread, a, wrong), R::bad_handle));
        CHECK(denied(table.close(thread, a, wrong), R::bad_handle));
    }
    for (Word finite : {0u, 1u, 0xfffffffeu}) {
        CHECK(denied(table.wait(thread, a, a.word(), finite), R::unsupported_timeout));
    }
    CHECK(denied(table.release(thread, a, a.word()), R::not_owned));
    const auto acquired = table.wait(thread, a, a.word(), Table::infinite);
    CHECK(std::holds_alternative<Acquired>(acquired));
    CHECK(std::get<Acquired>(acquired).wait_object_0 == 0);
    CHECK(denied(table.close(thread, a, a.word()), R::still_owned));
    CHECK(denied(table.wait(other, a, a.word(), Table::infinite), R::unknown_thread));
    CHECK(denied(table.wait(0, b, b.word(), Table::infinite), R::unknown_thread));
    CHECK(denied(table.release(other, a, a.word()), R::unknown_thread));
    CHECK(denied(table.close(other, b, b.word()), R::unknown_thread));
    CHECK(denied(table.wait(thread, a, a.word(), Table::infinite), R::depth_limit));
    CHECK(denied(table.release(thread, b, b.word()), R::not_owned));
    // Refusals left the first owner intact; a second handle has independent state.
    CHECK(std::holds_alternative<Acquired>(table.wait(thread, b, b.word(), Table::infinite)));
    CHECK(std::holds_alternative<Nonzero>(table.release(thread, a, a.word())));
    CHECK(denied(table.release(thread, a, a.word()), R::not_owned));
    CHECK(denied(table.close(thread, b, b.word()), R::still_owned));
    CHECK(std::holds_alternative<Nonzero>(table.close(thread, a, a.word())));
    CHECK(denied(table.close(thread, a, a.word()), R::bad_handle));
    CHECK(std::holds_alternative<Nonzero>(table.release(thread, b, b.word())));
    CHECK(std::holds_alternative<Nonzero>(table.close(thread, b, b.word())));
    return true;
}

bool isolation_and_replacement() {
    WordSpace space, separate_universe;
    std::optional<Table> holder;
    auto& original = holder.emplace(space, thread);
    const auto made = original.create(thread, 0, 0, 0);
    CHECK(std::holds_alternative<Table::Handle>(made));
    const auto& old = std::get<Table::Handle>(made);

    Table sibling{space, thread}, independent{separate_universe, thread};
    const auto made_s = sibling.create(thread, 0, 0, 0), made_i = independent.create(thread, 0, 0, 0);
    CHECK(std::holds_alternative<Table::Handle>(made_s) && std::holds_alternative<Table::Handle>(made_i));
    const auto& s = std::get<Table::Handle>(made_s);
    const auto& i = std::get<Table::Handle>(made_i);
    CHECK(old.word() != s.word());
    CHECK(denied(sibling.wait(thread, old, old.word(), Table::infinite), R::bad_handle));
    CHECK(denied(original.wait(thread, s, s.word(), Table::infinite), R::bad_handle));
    // Matching numeric arguments (even if the two universes issue the same word)
    // never turn a receipt from the wrong issuer into provenance for this table.
    CHECK(denied(independent.close(thread, old, i.word()), R::bad_handle));
    CHECK(denied(original.close(thread, i, old.word()), R::bad_handle));
    CHECK(std::holds_alternative<Nonzero>(independent.close(thread, i, i.word())));

    // Even the unclosed handle of a destroyed table can't revive after in-place reconstruction.
    auto& replacement = holder.emplace(space, thread);
    const auto made_r = replacement.create(thread, 0, 0, 0);
    CHECK(std::holds_alternative<Table::Handle>(made_r));
    const auto& r = std::get<Table::Handle>(made_r);
    CHECK(old.word() != r.word() && s.word() != r.word());
    CHECK(denied(replacement.close(thread, old, old.word()), R::bad_handle));
    CHECK(denied(replacement.close(thread, old, r.word()), R::bad_handle));
    CHECK(std::holds_alternative<Nonzero>(replacement.close(thread, r, r.word())));
    CHECK(std::holds_alternative<Nonzero>(sibling.close(thread, s, s.word())));
    return true;
}

bool full_and_stale() {
    WordSpace space;
    Table t{space, thread};
    std::array<Table::Handle, Table::capacity> live{};
    for (auto& h : live) {
        const auto out = t.create(thread, 0, 0, 0);
        CHECK(std::holds_alternative<Table::Handle>(out));
        h = std::get<Table::Handle>(out);
    }
    CHECK(denied(t.create(thread, 0, 0, 0), R::no_slot));
    const auto retired = live[live.size() / 2];
    CHECK(std::holds_alternative<Nonzero>(t.close(thread, retired, retired.word())));
    const auto out = t.create(thread, 0, 0, 0);
    CHECK(std::holds_alternative<Table::Handle>(out));
    const auto& fresh = std::get<Table::Handle>(out);
    CHECK(fresh.word() != retired.word());
    CHECK(denied(t.wait(thread, retired, retired.word(), Table::infinite), R::bad_handle));
    CHECK(denied(t.release(thread, retired, fresh.word()), R::bad_handle));
    CHECK(denied(t.close(thread, fresh, retired.word()), R::bad_handle));
    CHECK(std::holds_alternative<Nonzero>(t.close(thread, fresh, fresh.word())));
    for (const auto& h : live) {
        if (h.word() == retired.word()) continue;
        CHECK(std::holds_alternative<Nonzero>(t.close(thread, h, h.word())));
    }
    return true;
}

bool identity_budget() {
    WordSpace space;
    Table t{space, thread}, sibling{space, other};
    std::array<Word, WordSpace::lifetime_limit> seen{};
    // Full-table refusals must not burn any issued identities.
    std::array<Table::Handle, Table::capacity> batch{};
    for (std::size_t n = 0; n < seen.size();) {
        const auto count = std::min(batch.size(), seen.size() - n);
        for (std::size_t k = 0; k != count; ++k) {
            CHECK(denied(t.create(thread, 0, 0, 31), R::unsupported_create));
            const auto out = t.create(thread, 0, 0, 0);
            CHECK(std::holds_alternative<Table::Handle>(out));
            batch[k] = std::get<Table::Handle>(out);
            const Word word = batch[k].word();
            CHECK(word >= WordSpace::band_begin && word < WordSpace::band_end);
            seen[n++] = word;
        }
        if (count == batch.size()) CHECK(denied(t.create(thread, 0, 0, 0), R::no_slot));
        for (std::size_t k = 0; k != count; ++k) {
            CHECK(std::holds_alternative<Nonzero>(t.close(thread, batch[k], batch[k].word())));
        }
    }
    std::sort(seen.begin(), seen.end());
    CHECK(std::adjacent_find(seen.begin(), seen.end()) == seen.end());
    CHECK(denied(t.create(thread, 0, 0, 0), R::word_exhausted));
    CHECK(denied(sibling.create(other, 0, 0, 0), R::word_exhausted));
    CHECK(denied(t.close(thread, batch.front(), batch.front().word()), R::bad_handle));
    return true;
}

bool synthetic_recursion_only() {
    // Independent depth stress, NOT a caller profile. The public Table above rejects re-entry.
    using Synthetic = detail::Ledger<255>;
    WordSpace space;
    Synthetic t{space, thread};
    const auto out = t.create(thread, 0, 0, 0);
    CHECK(std::holds_alternative<Synthetic::Handle>(out));
    const auto& h = std::get<Synthetic::Handle>(out);
    for (unsigned n = 0; n != 255; ++n) {
        CHECK(std::holds_alternative<Acquired>(t.wait(thread, h, h.word(), Synthetic::infinite)));
    }
    CHECK(denied(t.wait(thread, h, h.word(), Synthetic::infinite), R::depth_limit));
    CHECK(denied(t.release(other, h, h.word()), R::unknown_thread));
    for (unsigned n = 0; n != 255; ++n) {
        CHECK(denied(t.close(thread, h, h.word()), R::still_owned));
        CHECK(std::holds_alternative<Nonzero>(t.release(thread, h, h.word())));
    }
    CHECK(denied(t.release(thread, h, h.word()), R::not_owned));
    CHECK(std::holds_alternative<Nonzero>(t.close(thread, h, h.word())));
    return true;
}
} // namespace

int main() {
    return checked_operations() && isolation_and_replacement() && full_and_stale() && identity_budget() &&
           synthetic_recursion_only() ? 0 : 1;
}
