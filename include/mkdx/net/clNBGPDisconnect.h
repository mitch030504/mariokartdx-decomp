#pragma once
// clNBGPDisconnect - NBGP disconnect state holder (RTTI vftable 0x009EDE28,
// 1 function in this group).
#include <stdint.h>
namespace mkdx {
    namespace net {
class clNBGPDisconnect {
public:
    // vtable slot 1 (0x009EDE28); stdcall, `ret 8` = two stack arguments.
    int NormalizeCode(int code);
};
    }
}
