#pragma once
// clNBServerHandler - NB server handler (RTTI vtable 0x009EDDE8, 2 functions
// in this group).
#include "mkdx/net/net_globals.h"
namespace mkdx {
    namespace net {
class clNBServerHandler {
public:
    // 0x007165E0 - plain vtable install, object in ECX.
    void InstallVtable();
    // 0x007165F0 - vtable install plus conditional free; `ret 4`.
    clNBServerHandler *VtableInit(bool freeObject);

    uint32_t vtable;  // +0x0
};
    }
}
