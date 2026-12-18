#pragma once
// clHttpAdministrator - HTTP administrator singleton (RTTI vtable
// 0x009ED830, 3 functions in this group).
#include "mkdx/net/net_globals.h"
namespace mkdx {
    namespace net {
class clHttpAdministrator;
extern clHttpAdministrator *g_httpAdministrator;  // 0x00EC2A28
// Minimal polymorphic object shape used for vtable-slot releases.
class VtableObject {
public:
    virtual void Destroy(int flags) = 0;

    uint32_t vtable;  // +0x0
};
class clHttpAdministrator {
public:
    // vtable slot 0 (0x009ED830): destroy the owned object, then optionally
    // free this; `ret 4`.
    clHttpAdministrator *Dtor(bool freeObject);

    uint32_t vtable;   // +0x0
    uint32_t field_04; // +0x4
    uint16_t field_08; // +0x8
    void *field_0C;    // +0xC owned helper object (destroyed by Dtor)
};
// 0x006FD670: release 3 slots at owner+0x50 and 20 slots at owner+0.
void ReleaseObjectTable(void *owner);
// 0x00771D50: lazily create the singleton.
void EnsureHttpAdministrator();
    }
}
