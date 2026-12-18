#pragma once
// ---------------------------------------------------------------------------
// msg_batch46.h - msg shapes of the cont-msg15 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// The structures are declared packed so the declared layout matches the
// `// +0xNN` offsets.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
class VtblHost;
class Node108;
class GuardOwner;
// ---------------------------------------------------------------------------
// 006F7880 - one-shot initialisation guard around a bit set.
// `this` arrives in eax and is copied to esi; no stack arguments; returns al.
//   q = 1 / [this+0x60]; r = 1 % [this+0x60]; mask = 1 << r;
//   if (([this+0x5C][q] & mask) == 0) {
//     flag = 0;
//     for 4 slots at +0x38: if (0x0068D240(slot)) flag = 1;
//     if ([0xEB8FA8] >= 3 || [0xEB8F8C] == 2) {
//       if ([[this+0x80]+0]->+0x130 < 0) flag = 1;
//       if ([[this+0x80]+4]->+0x130 < 0) flag = 1;
//       if ([[this+0x80]+8]->+0x130 < 0) skip the rest;
//     }
//     if (!flag) {
//       0x006F7BB0(this);
//       [this+0x6C] = node ? vtable+0x5C(node, 0x009BE494) : -1;
//       [this+0x5C][q] |= mask;
//     }
//   }
//   return ([this+0x5C][q] & mask) != 0;
// ---------------------------------------------------------------------------
class MsgInitGuard {
public:
    char _Reserved0[0x38];
    void *_Slots38[4];                        // +0x38 (slot 0 doubles as a Manager38)
    char _Reserved48[0x5C - 0x48];
    std::uint32_t *_Bits5C;                   // +0x5C
    std::uint32_t _Count60;                   // +0x60
    char _Reserved64[0x6C - 0x64];
    std::int32_t _Word6C;                     // +0x6C
    char _Reserved70[0x80 - 0x70];
    struct GuardOwner *_Owner80;              // +0x80
};
class GuardEntry {
public:
    char _Reserved0[0x130];
    std::int32_t _Value130;                   // +0x130
};
class GuardOwner {
public:
    GuardEntry *_Field0;                      // +0x00
    GuardEntry *_Field4;                      // +0x04
    GuardEntry *_Field8;                      // +0x08
};
class Manager38 {
public:
    char _Reserved0[0x108];
    struct Node108 *_Node108;                 // +0x108
};
class Node108 {
public:
    struct VtblHost *_Ptr0;                   // +0x00
};
class VtblHost {
public:
    void **_Vtbl0;                            // +0x00
};
extern char g_text9BE494[];                   // 0x009BE494
extern std::int32_t g_wordEB8F8C;             // 0x00EB8F8C (compared with 2)
extern std::int32_t g_wordEB8FA8;             // 0x00EB8FA8 (compared with 3)
// 0x0068D240 - called per slot with the slot in edi, no stack arguments.
std::uint8_t kart_obj_helper_0068D240(void *object);
// 0x006F7BB0 - called with edi = this, no stack arguments.
void clJugemu__reset_006F7BB0(void *self);
bool init_guard_006F7880(MsgInitGuard *self);
    }
}
#pragma pack(pop)
