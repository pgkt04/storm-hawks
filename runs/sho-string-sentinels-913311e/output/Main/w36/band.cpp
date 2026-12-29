// Invented compiler-shape witness only. Build for static inspection; never launch.
#include "program.hpp"
namespace whole {
void probe_band(Client& m, u32 pc) {
    switch (pc) {
    case 0x100: load_npos_cell(m, 0x100); [[fallthrough]];
    case 0x105: load_npos_cell(m, 0x105); [[fallthrough]];
    case 0x10b: load_npos_cell(m, 0x10b); break;
    default: throw Blocked{pc, "probe", "out of range"};
    }
}
auto* volatile keep_probe_band = &probe_band;
}
int main() { return whole::keep_probe_band == nullptr; }
