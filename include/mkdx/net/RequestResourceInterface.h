#pragma once
// RequestResourceInterface - request-resource interface object (RTTI vtable
// 0x009B4D34, 2 functions in this group).
#include "mkdx/net/net_globals.h"
namespace mkdx {
    namespace net {
class RequestResourceInterface {
public:
    // 0x005F3C80 - vtable install plus conditional free; `ret 4`.
    RequestResourceInterface *VtableInit(bool freeObject);
    // 0x005F3CB0 - plain vtable install, object in EAX.
    void InstallVtable();

    uint32_t vtable;  // +0x0
};
    }
}
