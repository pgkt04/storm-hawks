#include "guest_heap.hpp"
#include "stream_words.hpp"

#include <array>
#include <span>
#include <string_view>
#include <variant>

namespace {
using namespace pcode;
using namespace whole;
using Ram = GuestMemory;
using Table = StreamWords;
constexpr Site site{0x2300, 6, Site::whole_instruction};
constexpr auto ok = Status::ok;
constexpr u32 page = Ram::page_size;
constexpr std::string_view name = "C:/Storm Hawks Sky Race/dev/game/paths.xml";
constexpr std::string_view mode = "rb";
constexpr u8 other_bytes[]{0x37};
constexpr VfsKey keys[]{{VfsOrigin::res, "unrelated.xml", VfsApproval::data}};
constexpr VfsReader::Payload blobs[]{other_bytes};
constexpr VfsReader catalog{keys, blobs};
static_assert(catalog.valid());
constexpr auto module = [] {
    std::array<u8, VfsReader::max_file_bytes> bytes{};
    for (std::size_t i = 0; i < bytes.size(); ++i)
        bytes[i] = static_cast<u8>((i * 29 + i / page + 1) % 256);
    return bytes;
}();
constexpr u32 size = static_cast<u32>(module.size());
static_assert(size == 2 * page);

template<class Result, class T>
bool is(const Result& result, T expected) {
    const auto* actual = std::get_if<T>(&result);
    return actual && *actual == expected;
}

bool write(Ram& ram, u32 at, std::string_view text) {
    return ram.store_bytes(site, at, std::span{reinterpret_cast<const u8*>(text.data()), text.size()}) == ok;
}

bool byte(Ram& ram, u32 at, u8 expected) {
    u8 value{};
    return ram.load(site, at, value) == ok && value == expected;
}

bool unknown(Ram& ram, u32 at) {
    u8 value{0xa5};
    return ram.load(site, at, value) == Ram::uninitialized && value == 0xa5;
}

// A string plus its terminator may span two pages, but not two owners.
// All bytes are initialized in the split cases: the only fault is origin.
bool names() {
    Ram ram;
    Table table{ram, module, catalog};
    u32 left{}, right{}, common{};
    if (GuestHeap::allocate(ram, site, page, left) != ok || GuestHeap::allocate(ram, site, page, right) != ok ||
        GuestHeap::allocate(ram, site, size, common) != ok || right != left + page) return false;
    const auto n = static_cast<u32>(name.size());
    const auto valid = common + page - n;
    if (!write(ram, valid, name) || ram.store(site, valid + n, u8{0}) != ok ||
        !write(ram, right - n, name) || ram.store(site, right, u8{0}) != ok ||
        !write(ram, common, mode) || ram.store(site, common + 2, u8{0}) != ok ||
        !is(table.open(site, right - n, common), Ram::denied)) return false;
    if (!write(ram, right - 2, mode) || !is(table.open(site, valid, right - 2), Ram::denied)) return false;
    const auto opened = table.open(site, valid, common);
    const auto* word = std::get_if<u32>(&opened);
    return word && *word && std::holds_alternative<std::monostate>(table.close(*word));
}

u32 open(Ram& ram, Table& table) {
    if (ram.map_page(site, 0x3000, Ram::Rights::read_write) != ok ||
        !write(ram, 0x3000, name) || !write(ram, 0x3100, mode)) return 0;
    const auto result = table.open(site, 0x3000, 0x3100);
    const auto* word = std::get_if<u32>(&result);
    return word ? *word : 0;
}

// A reserved page must introduce no readable or writable byte. Even a word
// or span starting outside it may not leak or partially publish a prefix.
bool reservation() {
    Ram ram;
    Table table{ram, module, catalog};
    const auto word = open(ram, table);
    if (!word) return false;
    const auto base = word - word % page;
    if (ram.map_page(site, base - page, Ram::Rights::read_write) != ok ||
        ram.map_page(site, base + page, Ram::Rights::read_write) != ok ||
        ram.store(site, base - 1, u8{0x63}) != ok || ram.store(site, base + page, u8{0xd1}) != ok) return false;
    for (u32 i = 0; i < page; ++i) {
        u8 before{0x5a};
        if (ram.load(site, base + i, before) != Ram::denied || before != 0x5a ||
            ram.store(site, base + i, u8{0x23}) != Ram::denied) return false;
    }
    u16 pair{0xabcd};
    if (ram.load(site, base - 1, pair) != Ram::denied || pair != 0xabcd ||
        ram.store(site, base + page - 1, u16{0}) != Ram::denied || !byte(ram, base + page, 0xd1) ||
        !is(table.read(site, base - 1, size, 1, word), Ram::denied) || !byte(ram, base - 1, 0x63) ||
        !is(table.tell(word), u32{0}) || !std::holds_alternative<std::monostate>(table.close(word))) return false;
    Ram restored = ram;
    u8 last{0x71};
    return restored.load(site, base + page - 1, last) == Ram::denied && last == 0x71 &&
           restored.map_page(site, base, Ram::Rights::read_write) == Ram::alias;
}

// Only the last byte would spill into a second allocation. No prefix data or
// initialization bits may change there, and a corrected request must still work.
bool whole_element() {
    Ram ram;
    Table table{ram, module, catalog};
    const auto word = open(ram, table);
    u32 data{}, neighbor{};
    if (!word || GuestHeap::reserve_new_array_storage(ram, site, size, data) != ok ||
        GuestHeap::allocate(ram, site, 1, neighbor) != ok || neighbor != data + size ||
        ram.store(site, data + page, u8{0x6d}) != ok || ram.store(site, neighbor, u8{0x93}) != ok) return false;
    if (!is(table.read(site, data + 1, size, 1, word), Ram::denied) ||
        !unknown(ram, data + 1) || !unknown(ram, data + page - 1) || !byte(ram, data + page, 0x6d) ||
        !unknown(ram, neighbor - 1) || !byte(ram, neighbor, 0x93) || !is(table.tell(word), u32{0})) return false;
    if (!is(table.read(site, data, size, 1, word), u32{1}) || !is(table.tell(word), size)) return false;
    for (u32 i = 0; i < size; ++i)
        if (!byte(ram, data + i, module[i])) return false;
    return byte(ram, neighbor, 0x93) && std::holds_alternative<std::monostate>(table.close(word));
}
} // namespace

int main() {
    if (!names()) return 1;
    if (!reservation()) return 2;
    if (!whole_element()) return 3;
    return 0;
}
