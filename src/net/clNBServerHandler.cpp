// clNBServerHandler - NB server handler.
#include "mkdx/net/clNBServerHandler.h"
namespace mkdx {
    namespace net {
// @lift 007165E0
// @this ecx
// @class clNBServerHandler
// @branches 0
// @indirect 0
// @extra 0x0 (vtable is stored as [ecx], no explicit displacement)
//
// Stores the vtable 0x009EDDE8 at [ECX]; plain `ret`, no stack arguments.
void clNBServerHandler::InstallVtable()
{
    vtable = 0x009EDDE8;
}
// @lift 007165F0
// @this ecx
// @class clNBServerHandler
// @branches 1
// @indirect 1
// @extra 0x0 (vtable is stored as [ecx], no explicit displacement)
//
// Object in ECX, one stack argument (`ret 4`), object returned in EAX.
// Stores the vtable 0x009EDDE8; when bit 0 of the flag is set it decrements
// the live block counter and frees the object through 0x00943480.
clNBServerHandler *clNBServerHandler::VtableInit(bool freeObject)
{
    vtable = 0x009EDDE8;
    if (freeObject) {
        --g_liveBlockCount;
        g_free(this);
    }
    return this;
}
    }
}
