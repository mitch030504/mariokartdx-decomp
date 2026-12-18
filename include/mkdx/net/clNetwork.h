#pragma once
// clNetwork - network singleton object (RTTI vtable 0x009EDE94, 3 functions
// in this group). The type corpus has mkdx_cl_network: vtable, engine,
// field_08, field_0C, field_10.
#include "mkdx/net/net_globals.h"
namespace mkdx {
    namespace net {
class clNetwork {
public:
    // 0x00716BD0 - constructor, takes the object as its first stack argument.
    clNetwork *Construct(int arg0, int arg1, void *extra, void *slotValue);
    // 0x00716D00 - destructor body (vtable 0x009EDE94).
    void Destroy();

    uint32_t vtable;    // +0x0
    void *engine;       // +0x4  network engine (0x1A0-byte object)
    uint32_t field_08;  // +0x8
    uint32_t field_0C;  // +0xC
    uint32_t field_10;  // +0x10
};
// 0x00716B50: create the singleton when absent (two stack arguments).
void EnsureNetwork(int arg0, int arg1);
    }
}
