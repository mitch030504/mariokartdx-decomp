// clXnGear - Xn vehicle "gear" object.
#include "mkdx/net/clXnGear.h"
namespace mkdx {
    namespace net {
// @lift 00874FA0
// @this ecx
// @class clXnGear
// @branches 1
// @indirect 1
// @extra 0x0 (vtable is stored as [ecx], no explicit displacement)
//
// Non-standard ABI: the object arrives in ECX, one stack argument
// (`ret 4`), and the object is returned in EAX. The body stores the vtable
// 0x00A142B4, and when bit 0 of the flag is set it decrements the live block
// counter and frees the object through 0x00943480 (MSVCR100 free), then
// returns the object.
// The only indirect call is the free import at 0x00943480. No destructor
// body is inlined here, so the function is the vtable-install half of a
// deleting destructor (the symbol map calls it vtable_init).
clXnGear *clXnGear::VtableInit(bool freeObject)
{
    vtable = 0x00A142B4;
    if (freeObject) {
        --g_liveBlockCount;
        g_free(this);
    }
    return this;
}
    }
}
