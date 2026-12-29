#include "int_ops.hpp"

namespace {
using namespace pcode;

template<class T, class U>
concept SameWidthBinary = requires(T a, U b) { int_mult(a,b); int_notequal(a,b); };
template<class T, class U>
concept Zext = requires(U x) { int_zext<T>(x); };
template<class T, class U>
concept Sext = requires(U x) { int_sext<T>(x); };
template<class T, std::size_t K, class U>
concept Slice = requires(U x) { subpiece<T,K>(x); };

static_assert(!SameWidthBinary<bool,bool> && !SameWidthBinary<int,int>);
static_assert(!SameWidthBinary<u32,u64>);
static_assert(!Zext<u8,u16> && !Zext<u32,u32> && !Zext<u64,int>);
static_assert(!Sext<u16,u32> && !Sext<u8,u8> && !Sext<int,u8>);
static_assert(!Slice<u64,0,u32> && !Slice<u32,5,u64> && !Slice<u8,8,u64>);
static_assert(!Slice<u16,std::numeric_limits<std::size_t>::max(),u64>);

// Explicit template arguments and deduction patterns used by emitter rules.
static_assert(std::same_as<decltype(int_mult<u64>(u64{},u64{})),u64>);
static_assert(std::same_as<decltype(int_notequal<u64>(u64{},u64{})),u8>);
static_assert(std::same_as<decltype(int_zext<u32>(u16{})),u32>);
static_assert(std::same_as<decltype(int_sext<u64>(u32{})),u64>);
static_assert(std::same_as<decltype(subpiece<u32,4>(u64{})),u32>);

static_assert(int_mult<u8>(0xf1,0xf1) == 0xe1);
static_assert(int_mult<u16>(0xffff,0xffff) == 1); // signed promotion hazard
static_assert(int_mult<u32>(0x80000001,2) == 2);
static_assert(int_mult<u64>(0xffffffffffffffffULL,0xffffffffffffffffULL) == 1);
static_assert(int_notequal<u64>(1,0x100000001ULL) == 1 && int_notequal<u8>(7,7) == 0);
static_assert(int_zext<u64>(u32{0xffffffff}) == 0x00000000ffffffffULL);
static_assert(int_sext<u16>(u8{0x80}) == 0xff80 && int_sext<u16>(u8{0x7f}) == 0x7f);
static_assert(int_sext<u32>(u16{0x8000}) == 0xffff8000);
static_assert(int_sext<u64>(u32{0x80000000}) == 0xffffffff80000000ULL);
static_assert(subpiece<u16,3>(u64{0x0123456789abcdefULL}) == 0x6789);
static_assert(subpiece<u8,7>(u64{0x8123456789abcdefULL}) == 0x81);
static_assert(subpiece<u32,0>(u32{0x89abcdef}) == 0x89abcdef);

// Synthetic signed-product storage: full bits, both halves, and whether the
// signed low word alone represents the exact product. No instruction dispatch.
constexpr bool product_is(u32 x, u32 y, u64 full, u32 low, u32 high, u8 loss) {
    const auto p = int_mult(int_sext<u64>(x),int_sext<u64>(y));
    return p == full && subpiece<u32,0>(p) == low && subpiece<u32,4>(p) == high &&
           int_notequal(p,int_sext<u64>(low)) == loss;
}
static_assert(product_is(0xfffffffd,7,0xffffffffffffffebULL,0xffffffeb,0xffffffff,0));
static_assert(product_is(0x80000000,0xffffffff,0x80000000ULL,0x80000000,0,1));
static_assert(product_is(0x80000000,2,0xffffffff00000000ULL,0,0xffffffff,1));
static_assert(product_is(0x80000000,0x80000000,0x4000000000000000ULL,0,0x40000000,1));
} // namespace

int main() { return 0; } // All controls above are constant-evaluated.
