// clNBGameNetClientHandler - NB game-net client handler.
#include "mkdx/net/clNBGameNetClientHandler.h"
namespace mkdx {
    namespace net {
// @lift 006F8460
// @this ecx
// @class clNBGameNetClientHandler
// @branches 0
// @indirect 0
// @extra 0x0 (vtable is stored as [ecx], no explicit displacement)
//
// Stores the vtable 0x009ED600 at [ECX]; plain `ret`, no stack arguments.
void clNBGameNetClientHandler::InstallVtable()
{
    vtable = 0x009ED600;
}
// @lift 006F8470
// @this ecx
// @class clNBGameNetClientHandler
// @branches 1
// @indirect 1
// @extra 0x0 (vtable is stored as [ecx], no explicit displacement)
//
// Object in ECX, one stack argument (`ret 4`), object returned in EAX.
// Stores the vtable 0x009ED600; when bit 0 of the flag is set it decrements
// the live block counter and frees the object through 0x00943480.
clNBGameNetClientHandler *clNBGameNetClientHandler::VtableInit(bool freeObject)
{
    vtable = 0x009ED600;
    if (freeObject) {
        --g_liveBlockCount;
        g_free(this);
    }
    return this;
}
    }
}
