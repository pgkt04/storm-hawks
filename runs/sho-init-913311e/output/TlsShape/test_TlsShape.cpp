#include "tls_layout.hpp"

#include <limits>

using namespace whole::tls32;
namespace {
constexpr Range stack{0x100000, 0x200000};
constexpr GuestVa command{0x300000};
constexpr std::array conflict{Range{0x7ffdaffc, 0x7ffdb004}};
constexpr std::array clear{Range{0x7ffdc000, 0x7ffdd000}};  // proposed _acmdln cell page
constexpr auto huge = std::numeric_limits<std::uint64_t>::max();
static_assert(placement_ok(stack, command, clear));
static_assert(!placement_ok(stack, command, conflict));
static_assert(!placement_ok(stack, vector_page.base));
static_assert(!placement_ok({stack.begin, 0x401000}, command));
static_assert(!placement_ok({0x7ffda000, 0x7ffdb000}, {0x7ffdd000}));
static_assert(!placement_ok({0x100001, 0x200000}, command));
static_assert(!placement_ok({0xfffff000, 0x100001000ull}, command));
static_assert(little_endian_word(teb_vector.value.value) == std::array<std::uint8_t, 4>{0, 0xb0, 0xfd, 0x7f});
static_assert(module_slot.value == block_page.base && initial_block[60] == 1 && initial_block[92] == 0);
static_assert(index_binding.location.value == 0xa6b0f4 && index_binding.value == 0);
static_assert(checked_slot(teb, vector_page.base, 0) == module_slot.location);
static_assert(!checked_slot(teb, vector_page.base, 1));
static_assert(!checked_slot(teb, vector_page.base, 0x40000000));  // 32-bit scaled index would wrap
static_assert(!checked_slot(teb, vector_page.base, huge));
static_assert(!checked_slot({0}, vector_page.base, 0));
static_assert(!checked_slot(teb, block_page.base, 0));
static_assert(checked_range(block_page.base, 0, 104) == block_page.base);
static_assert(checked_range(block_page.base, 100, 4)->value == block_page.base.value + 100);
static_assert(checked_range(block_page.base, 103, 1)->value == block_page.base.value + 103);
static_assert(!checked_range(block_page.base, 101, 4));
static_assert(!checked_range(block_page.base, 104, 1));
static_assert(!checked_range(block_page.base, 0, 0));
static_assert(!checked_range(block_page.base, huge, 1));
static_assert(!checked_range(block_page.base, 1, huge));
static_assert(!checked_range(directory.template_begin, 4, 1));
static_assert(checked_access(teb, vector_page.base, 0, block_page.base, 92, 1)->value == 0x7ffda05c);
static_assert(!checked_access(teb, vector_page.base, 1, block_page.base, 92, 1));
static_assert(!checked_access(teb, vector_page.base, 0, {0}, 92, 1));
}  // namespace

int main() {}
