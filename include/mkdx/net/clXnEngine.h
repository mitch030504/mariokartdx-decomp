#pragma once
// clXnEngine - Xn vehicle "engine" object (RTTI vtable 0x00A14294, 1
// function in this group).
#include "mkdx/net/net_globals.h"
namespace mkdx {
    namespace net {
class clXnEngine {
public:
    // 0x008757C0 - vtable install plus conditional free; `ret 4`.
    clXnEngine *VtableInit(bool freeObject);

    uint32_t vtable;  // +0x0
};
    }
}
