#pragma once
// clNBGameNetClientHandler - NB game-net client handler (RTTI vtable
// 0x009ED600, 2 functions in this group).
#include "mkdx/net/net_globals.h"
namespace mkdx {
    namespace net {
class clNBGameNetClientHandler {
public:
    // 0x006F8460 - plain vtable install, object in ECX.
    void InstallVtable();
    // 0x006F8470 - vtable install plus conditional free; `ret 4`.
    clNBGameNetClientHandler *VtableInit(bool freeObject);

    uint32_t vtable;  // +0x0
};
    }
}
