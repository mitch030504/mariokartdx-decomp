#pragma once
// ---------------------------------------------------------------------------
// msg_batch79.h - msg shapes of the cont-msg17 continuation (B04-std).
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
// 0065EB70 - collects ten facet results into one node (this in esi, no stack
// arguments).  Each of the ten blocks resolves the same chain
//   [this+0xD0] -> +4 -> +0xC -> +0x89C -> +0x108 -> [..]
// to a facet pointer and calls its vtable slot +0x5C with one string
// argument; a null facet stores -1.  The stored offsets are, in order,
// +0x238 +0x23C +0x240 +0x244 +0x234 +0x248 +0x24C +0x250 +0x254 +0x258.
// The meanings of the strings and of the results are not established.
// ---------------------------------------------------------------------------
class FacetVtbl79;
class Facet79 {
public:
    FacetVtbl79 *_Vtbl0;                                     // +0x00
};
class FacetVtbl79 {
public:
    void *_Reserved0[0x17];                                   // slots 0..0x16
    int (*_Slot5C)(Facet79 *self, const char *text);          // +0x5C
};
class Node10879 {
public:
    Facet79 *_Facet0;                                        // +0x00
};
class Node89C79 {
public:
    char _Reserved0[0x89C];
    Node10879 *_Ptr108;                                      // +0x089C
};
class NodeD0Inner79 {
public:
    char _Reserved0[0xC];
    Node89C79 *_PtrC;                                        // +0x0C
};
class NodeD079 {
public:
    char _Reserved0[4];
    NodeD0Inner79 *_Inner4;                                   // +0x04
};
class MsgNode79 {
public:
    char _Reserved0[0xD0];
    NodeD079 *_OwnerD0;                                      // +0x0D0
    char _ReservedD4[0x234 - 0xD4];
    std::uint32_t _Result234;                                // +0x234
    std::uint32_t _Result238;                                // +0x238
    std::uint32_t _Result23C;                                // +0x23C
    std::uint32_t _Result240;                                // +0x240
    std::uint32_t _Result244;                                // +0x244
    std::uint32_t _Result248;                                // +0x248
    std::uint32_t _Result24C;                                // +0x24C
    std::uint32_t _Result250;                                // +0x250
    std::uint32_t _Result254;                                // +0x254
    std::uint32_t _Result258;                                // +0x258
};
extern const char g_str9BE454[];                             // 0x009BE454
extern const char g_str9BE44C[];                             // 0x009BE44C
extern const char g_str9BB534[];                             // 0x009BB534
extern const char g_str9BB528[];                             // 0x009BB528
extern const char g_str9BE440[];                             // 0x009BE440
extern const char g_str9BE434[];                             // 0x009BE434
extern const char g_str9BE420[];                             // 0x009BE420
void facet_results_0065EB70(MsgNode79 *self);
    }
}
#pragma pack(pop)
