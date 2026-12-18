#pragma once
// clXnGear - Xbox/Xn vehicle "gear" object (RTTI vtable 0x00A142B4, 1
// function in this group).
#include "mkdx/net/net_globals.h"
namespace mkdx {
    namespace net {
// MSVCR100!free import pointer (IAT slot).
// Live guest block counter shared by the Xn objects.
class clXnGear {
public:
    // 0x00874FA0 - vtable install plus conditional free; `ret 4`.
    clXnGear *VtableInit(bool freeObject);

    uint32_t vtable;  // +0x0
};
    }
}
