#include "fp_trig.hpp"

#include <cstdint>
#include <cstdio>
#include <cstdlib>

namespace {
using namespace pcode;
using Word = std::uint64_t;

struct Expected {
    u16 se;
    Word sig;
    bool up;
};
struct Vector {
    u16 se;
    Word sig;
    Expected sine, cosine, tangent;
};

// Independent mathematical binary80 fixtures, not processor ROM observations.
// Exact dyadic halvings to (0,1], consecutive alternating partial sums through
// terms 40 and 41 (zero-based), then interval angle doubling on a 384-bit
// fractional grid. Divide the final sin/cos enclosures for tangent. Each
// interval lies strictly in one RNE cell, strictly on one side of the value:
// all nonzero inputs here require PE; up means larger rounded magnitude.
// First six inputs straddle close rounding midpoints for sin, cos, tan in turn.
constexpr Vector vectors[] = {
    {0x3fdf, 0xe89768578d13b79eull,
     {0x3fdf, 0xe89768578d13b79eull, true},
     {0x3ffe, 0xfffffffffffffffeull, false},
     {0x3fdf, 0xe89768578d13b79full, true}},
    {0x3fdf, 0xe89768578d14379eull,
     {0x3fdf, 0xe89768578d14379dull, false},
     {0x3ffe, 0xfffffffffffffffeull, false},
     {0x3fdf, 0xe89768578d14379full, false}},
    {0x3fde, 0xffffffffffff8000ull,
     {0x3fde, 0xffffffffffff8000ull, true},
     {0x3fff, 0x8000000000000000ull, true},
     {0x3fde, 0xffffffffffff8000ull, false}},
    {0x3fdf, 0x8000000000004000ull,
     {0x3fdf, 0x8000000000004000ull, true},
     {0x3ffe, 0xffffffffffffffffull, false},
     {0x3fdf, 0x8000000000004000ull, false}},
    {0x3fdf, 0xb89ba24891f772e6ull,
     {0x3fdf, 0xb89ba24891f772e6ull, true},
     {0x3ffe, 0xffffffffffffffffull, true},
     {0x3fdf, 0xb89ba24891f772e6ull, false}},
    {0x3fdf, 0xb89ba24891f7f2e6ull,
     {0x3fdf, 0xb89ba24891f7f2e6ull, true},
     {0x3ffe, 0xffffffffffffffffull, true},
     {0x3fdf, 0xb89ba24891f7f2e7ull, true}},
    {0x3fdd, 0xffffffffffffffffull,
     {0x3fdd, 0xffffffffffffffffull, true},
     {0x3fff, 0x8000000000000000ull, true},
     {0x3fdd, 0xffffffffffffffffull, false}},
    {0x3fde, 0x8000000000000000ull,
     {0x3fde, 0x8000000000000000ull, true},
     {0x3fff, 0x8000000000000000ull, true},
     {0x3fde, 0x8000000000000000ull, false}},
    {0x3ffd, 0x8000000000000000ull,
     {0x3ffc, 0xfd5776a798abb5d4ull, false},
     {0x3ffe, 0xf80aa4fbef750ba8ull, true},
     {0x3ffd, 0x82bc2d21e262af32ull, true}},
    {0x3ffe, 0xc90fdaa22168c234ull,
     {0x3ffe, 0xb504f333f9de6484ull, true},
     {0x3ffe, 0xb504f333f9de6485ull, true},
     {0x3ffe, 0xfffffffffffffffeull, false}},
    {0x3ffe, 0xc90fdaa22168c235ull,
     {0x3ffe, 0xb504f333f9de6485ull, true},
     {0x3ffe, 0xb504f333f9de6484ull, false},
     {0x3fff, 0x8000000000000000ull, false}},
    {0x3fff, 0x8000000000000000ull,
     {0x3ffe, 0xd76aa47848677021ull, true},
     {0x3ffe, 0x8a51407da8345c92ull, true},
     {0x3fff, 0xc75922e5f71d2dc5ull, false}},
    {0x3fff, 0xc90fda9a2168c235ull,
     {0x3ffe, 0xffffffffffffff80ull, false},
     {0x3fe2, 0xfffffffff898cc27ull, true},
     {0x401b, 0x8000000003b399adull, true}},
    {0x3fff, 0xc90fdaaa2168c235ull,
     {0x3ffe, 0xffffffffffffff80ull, true},
     {0xbfe3, 0x8000000003b399c2ull, true},
     {0xc01a, 0xfffffffff898cbfcull, false}},
    {0x3fff, 0xc90fdaa22168c234ull,
     {0x3fff, 0x8000000000000000ull, true},
     {0x3fbf, 0xc4c6628b80dc1cd1ull, false},
     {0x403e, 0xa686780675d73f75ull, true}},
    {0x3fff, 0xc90fdaa22168c235ull,
     {0x3fff, 0x8000000000000000ull, true},
     {0xbfbd, 0xece675d1fc8f8cbbull, false},
     {0xc040, 0x8a51e04daabda35full, true}},
    {0x4000, 0x8000000000000000ull,
     {0x3ffe, 0xe8c7b7568da22efdull, false},
     {0xbffd, 0xd51132ba9b902522ull, true},
     {0xc000, 0x8bd7b1704a87c1dbull, true}},
    {0x4000, 0xa000000000000000ull,
     {0x3ffe, 0x9935786e7e558405ull, false},
     {0xbffe, 0xcd17bf7c2c5be958ull, false},
     {0xbffe, 0xbf3cda7005d8a565ull, true}},
    {0x4000, 0xc90fdaa22168c234ull,
     {0x3fc0, 0xc4c6628b80dc1cd1ull, false},
     {0xbfff, 0x8000000000000000ull, true},
     {0xbfc0, 0xc4c6628b80dc1cd1ull, false}},
    {0x4000, 0xc90fdaa22168c235ull,
     {0xbfbe, 0xece675d1fc8f8cbbull, false},
     {0xbfff, 0x8000000000000000ull, true},
     {0x3fbe, 0xece675d1fc8f8cbbull, false}},
    {0x4001, 0x8000000000000000ull,
     {0xbffe, 0xc1bdceeee0f57386ull, false},
     {0xbffe, 0xa7553036d9260623ull, false},
     {0x3fff, 0x94337cdf26f09b87ull, true}},
    {0x4001, 0xa000000000000000ull,
     {0xbffe, 0xf57c0faf04c99913ull, false},
     {0x3ffd, 0x913c2b835a56ca9full, false},
     {0xc000, 0xd85a5b9cddd83421ull, false}},
    {0x4001, 0xc000000000000000ull,
     {0xbffd, 0x8f0f8c55851601d3ull, false},
     {0x3ffe, 0xf5cdb84bc117abd7ull, false},
     {0xbffd, 0x94fec375dcadf182ull, true}},
    {0x4002, 0x8000000000000000ull,
     {0x3ffe, 0xfd469501467bd750ull, true},
     {0xbffc, 0x94fdf5fb197c9c7bull, false},
     {0xc001, 0xd9973c7a4d0f1d39ull, true}},
    {0x400b, 0x8000000000000001ull,
     {0xbffe, 0x983a75119b105154ull, false},
     {0x3ffe, 0xcdd2542f367374e5ull, false},
     {0xbffe, 0xbd5748af5b3f691full, true}},
    {0x401d, 0xc90fdaa22168c235ull,
     {0x3fdb, 0xece675d1fc8f8cbbull, false},
     {0x3fff, 0x8000000000000000ull, true},
     {0x3fdb, 0xece675d1fc8f8cbbull, false}},
    {0x401d, 0xc90fdaa545a82cbdull,
     {0x3fff, 0x8000000000000000ull, true},
     {0x3fdc, 0x94d2d6bd27eb4dfeull, false},
     {0x4021, 0xdc2e1e3abe8bde6cull, false}},
    {0x401d, 0xffffffffffffffffull,
     {0xbffe, 0xf8a7c89f6bed850bull, true},
     {0x3ffc, 0xf38616a6a7a31364ull, false},
     {0xc001, 0x82b27fcdd7ddc476ull, false}},
    {0x401e, 0x8000000000000001ull,
     {0xbffe, 0xf8a7c89f109b3c8bull, false},
     {0x3ffc, 0xf38616ac7b91c720ull, true},
     {0xc001, 0x82b27fca87287966ull, false}},
};

F80 ext(u16 se, Word sig) {
    F80 v{};
    for (unsigned i = 0; i < 8; ++i) v.bytes[i] = static_cast<u8>(sig >> (8 * i));
    v.bytes[8] = static_cast<u8>(se);
    v.bytes[9] = static_cast<u8>(se >> 8);
    return v;
}

void check(const Vector& v, TrigOp op, Expected want) {
    for (unsigned flip = 0; flip <= 0x8000; flip += 0x8000) {
        const F80 x = ext(static_cast<u16>(v.se ^ flip), v.sig);
        const auto sign = op == TrigOp::cosine ? 0u : flip;
        const F80 expected = ext(static_cast<u16>(want.se ^ sign), want.sig);
        const bool require_pe = v.sig != 0;
        bool pe = !require_pe, up = !want.up;
        F80 out = ext(0x4001, 0xa123456789abcdefull);
        const auto status = fp_trig_rne(op, x, out, pe, up);
        if (status != Status::ok || out.bytes != expected.bytes || pe != require_pe || up != want.up) {
            std::fprintf(stderr, "op=%u input=%04x:%016llx status=%u PE=%d up=%d\n",
                         static_cast<unsigned>(op), v.se ^ flip, static_cast<unsigned long long>(v.sig),
                         static_cast<unsigned>(status), pe, up);
            std::abort();
        }
    }
}

void all_ops(const Vector& v) {
    check(v, TrigOp::sine, v.sine);
    check(v, TrigOp::cosine, v.cosine);
    check(v, TrigOp::tangent, v.tangent);
}
}  // namespace

int main() {
    all_ops({0, 0, {0, 0, false}, {0x3fff, 0x8000000000000000ull, false}, {0, 0, false}});
    for (const auto& v : vectors) all_ops(v);
}
