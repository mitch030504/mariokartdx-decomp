#pragma once
// ---------------------------------------------------------------------------
// std_batch16.h - std shapes of the cont-msg13 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// The structures are declared packed so the declared layout matches the
// `// +0xNN` offsets.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 008684C0 - map tree growth/insert path (ret 8: two arguments on the stack,
// `this` in edi, and the return value is the incoming esi register - a hidden
// result buffer).  [this+8] is the element count, [this+4] the root node.
// The body compares keys through 0x00461020 at six sites, and calls the
// insert helper 0x00868770 on every exit after a successful comparison, with
// flags 0/1 and one value argument.  When nothing is inserted, the 0x00868630
// helper writes the node through the result buffer.
// The comparator's register convention (eax/ecx/edx all carry pointers) is not
// established; each call below names the operands its registers came from.
// ---------------------------------------------------------------------------
class MapTree;
class MapNode {
public:
    void *_Key0;                                              // +0x00
    char _Reserved4[4];
    void *_Ptr8;                                              // +0x08
};
class MapTree {
public:
    char _Reserved0[4];
    void *_Root4;                                             // +0x04
    std::uint32_t _Size8;                                     // +0x08
};
// 0x00461020 - STL key comparator.  The lift passes pointers in eax, ecx and
// edx; the argument roles are not established.
int stl_runtime_00461020(void *a, void *b);                     // 0x00461020
// 0x00868770 - insert helper (same family as the pending 0x00868770).
// Stack arguments are (result, flag, value); this is the MapTree.
void msg_map_set_t_too_long_00868770(MapTree *self, void *result,
                                     int flag, void *value);   // 0x00868770
// 0x008688E0 - slot/value helper: eax = slot address, ecx = value.
void bad_alloc__helper_008688E0(void *slot, void *value);      // 0x008688E0
// 0x00772860 - one-slot map helper.
void std_map_helper_00772860(void *slot);                       // 0x00772860
// 0x00868630 - returns a pointer whose first word is stored in the result.
void *bad_alloc__member_00868630(MapTree *self, void **out,
                                 void *node);                  // 0x00868630
void **std_map_grow_8684C0(MapTree *self, void **result, void *arg1,
                           void *arg2);
    }
}
#pragma pack(pop)
