#pragma once
// ---------------------------------------------------------------------------
// msg_batch80.h - msg shapes of the cont-msg17 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#include "mkdx/std/msg_batch40.h"
#include "mkdx/std/msg_misc12.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 0065ED90 - collects ten facet results into one node (this in esi, no stack
// arguments).  Each of the ten blocks resolves the same chain
//   [this+0xD0] -> +4 -> +0xC -> +0x8A0 -> +0x108 -> [..]
// to a facet pointer and calls its vtable slot +0x5C with one string
// argument; a null facet stores -1.  The stored offsets are, in order,
// +0x284 +0x288 +0x28C +0x290 +0x280 +0x294 +0x298 +0x29C +0x2A0 +0x2A4.
// The meanings of the strings and of the results are not established.
// ---------------------------------------------------------------------------
class FacetVtbl80;
class Facet80 {
public:
    FacetVtbl80 *_Vtbl0;                                     // +0x00
};
class FacetVtbl80 {
public:
    void *_Reserved0[0x17];                                   // slots 0..0x16
    int (*_Slot5C)(Facet80 *self, const char *text);          // +0x5C
};
class Node10880 {
public:
    Facet80 *_Facet0;                                        // +0x00
};
class Node89C80 {
public:
    char _Reserved0[0x8A0];
    Node10880 *_Ptr108;                                      // +0x089C
};
class NodeD0Inner80 {
public:
    char _Reserved0[0xC];
    Node89C80 *_PtrC;                                        // +0x0C
};
class NodeD080 {
public:
    char _Reserved0[4];
    NodeD0Inner80 *_Inner4;                                   // +0x04
};
class MsgNode80 {
public:
    char _Reserved0[0xD0];
    NodeD080 *_OwnerD0;                                      // +0x0D0
    char _ReservedD4[0x234 - 0xD4];
    std::uint32_t _Result280;                                // +0x280
    std::uint32_t _Result284;                                // +0x284
    std::uint32_t _Result288;                                // +0x288
    std::uint32_t _Result28C;                                // +0x28C
    std::uint32_t _Result290;                                // +0x290
    std::uint32_t _Result294;                                // +0x294
    std::uint32_t _Result298;                                // +0x298
    std::uint32_t _Result29C;                                // +0x29C
    std::uint32_t _Result2A0;                                // +0x2A0
    std::uint32_t _Result2A4;                                // +0x2A4
};
extern const char g_str9BE454[];                             // 0x009BE454
extern const char g_str9BE44C[];                             // 0x009BE44C
extern const char g_str9BB534[];                             // 0x009BB534
extern const char g_str9BB528[];                             // 0x009BB528
extern const char g_str9BE440[];                             // 0x009BE440
extern const char g_str9BE434[];                             // 0x009BE434
extern const char g_str9BE420[];                             // 0x009BE420
void facet_results_0065ED90(MsgNode80 *self);
    }
}
#pragma pack(pop)
