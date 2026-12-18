// clXnEngine - Xn vehicle "engine" object.
#include "mkdx/net/clXnEngine.h"
namespace mkdx {
    namespace net {
// @lift 008757C0
// @this ecx
// @class clXnEngine
// @branches 1
// @indirect 1
// @extra 0x0 (vtable is stored as [ecx], no explicit displacement)
//
// Same shape as clXnGear::VtableInit: object in ECX, `ret 4`, result in EAX.
// Stores the vtable 0x00A14294, decrements the live block counter and frees
// the object through 0x00943480 when bit 0 of the flag is set, returns the
// object. The only indirect call is the free import.
clXnEngine *clXnEngine::VtableInit(bool freeObject)
{
    vtable = 0x00A14294;
    if (freeObject) {
        --g_liveBlockCount;
        g_free(this);
    }
    return this;
}
    }
}
