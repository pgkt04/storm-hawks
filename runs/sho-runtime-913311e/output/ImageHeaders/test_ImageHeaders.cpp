#include "header_field_view.hpp"

// Numeric synthetic reads only. Deliberately omit the real generated table.
namespace {
using whole::header_detail::HeaderField;
using whole::header_detail::read_field;
constexpr HeaderField sample[] = {
    {0x31, 0x2020, 4, 0xf1e2d3c4},
    {0x42, 0x2024, 2, 0},
};
static_assert(read_field(sample, 0x31, 0x2020, 4) == 0xf1e2d3c4u);
static_assert(read_field(sample, 0x42, 0x2024, 2) == 0u);  // known zero, not missing
static_assert(!read_field(sample, 0x31, 0x2024, 2));  // valid field but wrong site
static_assert(!read_field(sample, 0x42, 0x2023, 2));  // straddles both fields
static_assert(!read_field(sample, 0x31, 0x2021, 1));  // interior byte
static_assert(!read_field(sample, 0x31, 0x2020, 2));  // prefix
static_assert(!read_field(sample, 0x31, 0x2020, 8));  // crosses end
static_assert(!read_field(sample, 0x31, 0x2020, 0));
static_assert(!read_field(sample, 0x31, 0x100002020ull, 4));  // no truncated address alias
static_assert(!read_field(sample, 0x31, 0x20ff, 1));  // unobserved same-page byte
static_assert(!read_field(sample, 0x33, 0x2020, 4));
}  // namespace

int main() {}
