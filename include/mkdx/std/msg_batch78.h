#pragma once
// ---------------------------------------------------------------------------
// msg_batch78.h - msg shapes of the cont-msg17 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// Dinkumware-style locale facet lookup shapes (class names LIKELY).
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#include "std_batch10.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 004BDA20 - facet lookup.  [0xEC5BA0] is a lazily assigned facet id
// (0x00AAA5A8 is the counter it is taken from): the owner's table at
// [arg+0] is indexed by the id; when the entry is empty and the table's
// +0x14 mask is set, the global locale's table is tried; when still empty,
// the cached [0xEC2A48] facet is used, else a new one is built by
// 004BDC40, cached, refcounted under the locale lock and registered.
// The SEH registration (handler 0x008F44E8) is scaffolding and is not
// reproduced; the exception built on failure is.
// ---------------------------------------------------------------------------
class MsgFacet77 {
public:
    char _Reserved0[4];
    std::uint32_t _Refs4;                                     // +0x04
};
class MsgFacetTable77 {
public:
    char _Reserved0[8];
    MsgFacet77 **_Vec8;                                      // +0x08
    std::uint32_t _CountC;                                   // +0x0C
    char _Reserved10[4];
    std::uint8_t _Byte14;                                    // +0x14
};
class MsgFacetOwner77 {
public:
    MsgFacetTable77 *_Table0;                                 // +0x00
};
extern std::uint32_t g_idEC5BA0;                              // 0x00EC5BA0
extern MsgFacet77 *g_ptrEC2A48;                               // 0x00EC2A48
extern std::uint32_t g_counterAAA5A8;                         // 0x00AAA5A8
extern const void *g_text99F6D8;                              // 0x0099F6D8
extern const void *g_typeA326D4;                              // 0x00A326D4
// exception-object constructor (this = the buffer, one argument)
extern void (*g_fn943484)(void *self, const void *what);   // 0x00943484
// 004BDC40 - fills the facet at *out; returns -1 on failure.
int numpunct__vtable_init_004BDC40(MsgFacet77 **out, MsgFacetOwner77 *owner);
// 0x008B3008 - registers a facet with the runtime.
void facet_register(MsgFacet77 *facet);
// 0x008C6E44 - throws the exception object.
void throw_exception(void *exception, const void *type);
MsgFacet77 *facet_lookup_004BDA20(MsgFacetOwner77 *owner);
    }
}
#pragma pack(pop)
