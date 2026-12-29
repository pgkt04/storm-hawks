// Invented compiler layout only; no exported game records or imported implementations.
#include "program.hpp"
#include "table_branch.hpp"
namespace whole {
Transfer fn_00001320(Client& m, u32 pc) {
    switch (pc) {
    case 0x1320: return table_branch<0x1330,0x1340,0x1350,0x1340>(m,0x1320,0x1320,0x0);
    case 0x1330: return table_branch<0x1350,0x1360>(m,0x1330,0x1320,0x14);
    case 0x1340: return table_branch<0x1360,0x1370,0x1380,0x1350,0x1360>(m,0x1340,0x1320,0xc);
    case 0x1350: return {0x1320,0x1330};
    case 0x1360: return {0x1320,0x1370};
    case 0x1370: return {0x1320,0x1380};
    case 0x1380: return {0x1320,0x1340};
    default: throw Fault{Stop::unsupported,pc};
    }
}
auto* volatile retained = &fn_00001320;
}
int main() { return whole::retained == nullptr; }
