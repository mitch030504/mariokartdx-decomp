// RequestResourceInterface - request-resource interface object.
#include "mkdx/net/RequestResourceInterface.h"
namespace mkdx {
    namespace net {
// @lift 005F3C80
// @this ecx
// @class RequestResourceInterface
// @branches 1
// @indirect 1
// @extra 0x0 (vtable is stored as [ecx], no explicit displacement)
//
// Object in ECX, one stack argument (`ret 4`), object returned in EAX.
// Stores the vtable 0x009B4D34; when bit 0 of the flag is set it decrements
// the live block counter and frees the object through 0x00943480. The free
// import is the only indirect call.
RequestResourceInterface *RequestResourceInterface::VtableInit(bool freeObject)
{
    vtable = 0x009B4D34;
    if (freeObject) {
        --g_liveBlockCount;
        g_free(this);
    }
    return this;
}
// @lift 005F3CB0
// @this eax
// @class RequestResourceInterface
// @branches 0
// @indirect 0
// @extra 0x0 (vtable is stored as [eax], no explicit displacement)
//
// Stores the vtable 0x009B4D34 at [EAX]; no stack arguments, plain `ret`.
void RequestResourceInterface::InstallVtable()
{
    vtable = 0x009B4D34;
}
    }
}
