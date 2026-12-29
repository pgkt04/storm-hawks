// Invented RAM snapshots only. No call, original code, clock or scheduler.
#include "thread_issuer.hpp"

#include <cstdio>
#include <cstdlib>
#include <type_traits>
#include <utility>

namespace {
using namespace pcode;
using whole::thread_value::Issuer;
constexpr u32 label = static_cast<u32>(whole::thread_value::NtThreadWord::current);
constexpr u32 top = 0xfffff000u;
constexpr Site setup{0x2300, 0, Site::whole_instruction};
using R = GuestMemory::Rights;
static_assert(label == 0xfffffffeu);
static_assert(!std::is_copy_constructible_v<Issuer> && !std::is_move_constructible_v<Issuer> &&
              !std::is_copy_assignable_v<Issuer> && !std::is_move_assignable_v<Issuer>);

void check(bool value, const char* why) {
    if (!value) { std::fprintf(stderr, "ThreadValue: %s\n", why); std::abort(); }
}

void inaccessible_page_only() {
    GuestMemory ram;
    {
        Issuer first(ram), second(ram);
        check(first.ready(ram) && !second.ready(ram), "two issuers claimed one snapshot");
        for (const u32 address : {top, label, UINT32_MAX}) {
            u8 byte = 0xa7;
            check(ram.load(setup, address, byte) == GuestMemory::denied && byte == 0xa7,
                  "reserved page disclosed data");
            check(ram.store(setup, address, u8{0x77}) == GuestMemory::denied,
                  "reserved page accepted data");
        }
        check(ram.map_page(setup, top - GuestMemory::page_size, R::read_write) == Status::ok,
              "reserved the preceding page");
        check(ram.store(setup, top - 1, u8{0x17}) == Status::ok, "preceding page not writable");
        u32 word = 0x12345678;
        check(ram.load(setup, top - 2, word) == GuestMemory::denied && word == 0x12345678,
              "cross-boundary load exposed reserved bytes");
    }
    check(ram.map_page(setup, top, R::read_write) == GuestMemory::alias, "destroyed issuer freed its page");
    Issuer replacement(ram);
    check(!replacement.ready(ram), "destroyed issuer transferred its reservation");
}

void collision_preserves_bytes() {
    GuestMemory ram;
    // Even an accessible subrange not containing the pseudo-handle prevents
    // the issuer from claiming the page. A failed setup cannot evict it.
    check(ram.map_page(setup, top, R::read_write, {}, 9, 10) == Status::ok, "map narrow subrange");
    check(ram.store(setup, top + 9, u8{0xc7}) == Status::ok, "seed narrow mapping");
    Issuer rejected(ram);
    u8 byte{};
    check(!rejected.ready(ram) && ram.load(setup, top + 9, byte) == Status::ok && byte == 0xc7,
          "issuer replaced a narrow preexisting mapping");
}

void snapshot_identity() {
    GuestMemory original, unrelated;
    Issuer issuer(original), foreign(unrelated);
    check(!issuer.ready(unrelated) && !foreign.ready(original), "equal reserved words crossed RAM");
    GuestMemory copy(original);
    Issuer duplicate(copy);
    check(!issuer.ready(copy) && !duplicate.ready(copy) && issuer.ready(original),
          "copy transferred or invalidated original authority");
    original = copy;
    check(!issuer.ready(original), "equal snapshot replacement revived an old issuer");
    GuestMemory moved(std::move(unrelated));
    check(!foreign.ready(moved) && !foreign.ready(unrelated), "move transferred issuer authority");
    Issuer moved_copy(moved), fresh(unrelated);
    check(!moved_copy.ready(moved) && fresh.ready(unrelated) && !foreign.ready(unrelated),
          "fresh snapshot confused with moved reservation");
}
} // namespace

int main() {
    inaccessible_page_only();
    collision_preserves_bytes();
    snapshot_identity();
    std::puts("ThreadValue: ok");
}
