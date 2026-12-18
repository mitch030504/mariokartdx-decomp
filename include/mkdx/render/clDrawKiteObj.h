// ---------------------------------------------------------------------------
// clDrawKiteObj.h - kite draw object (group clDrawKiteObj).
//
// RTTI  : clDrawKiteObj, vtable 0x009D3800; derives from clDrawObj
//         (vtable 0x009D714C, 0x138 bytes).
// Layout: from the lifts of this group (ctor 0x0068A6C0, dtor 0x0068A860,
//         deleting dtor 0x0068A830, slot 2 0x0068B6B0). No type-corpus entry,
//         so every member beyond the base is named from its use and marked
//         LIKELY.
// ---------------------------------------------------------------------------
#pragma once

#include "clDrawObj.h"

namespace xelib {

class clDrawKiteObj : public clDrawObj {
public:
    clDrawKiteObj(void *owner);               // 0x0068A6C0 (this in EAX, owner in ESI)
    ~clDrawKiteObj();                         // 0x0068A860
    void *Release(bool deleteThis);           // 0x0068A830 (slot 0)
    void Slot2(GuestPtr arg);                 // 0x0068B6B0 (slot 2)
    void DrawKite(float delta);               // 0x0068B120 (per-frame draw, structure-first)

    void *drawContext2;                       // +0x0138  LIKELY second draw context (0x847CA0/0x847D70)
    u8 flag13C;                                // +0x013C
    f32 field140;                             // +0x0140  copied from owner[0]
    f32 field144;                             // +0x0144  copied from owner[4]
    u32 field148;                             // +0x0148  not written by the ctor
    f32 field14C;                             // +0x014C  copied from owner[8]
    f32 field150;                             // +0x0150  copied from owner[0xC]
    s32 mode154;                              // +0x0154  ctor writes 4
    s32 count158;                             // +0x0158  ctor writes 8
    u16 flags15C;                             // +0x015C
    f32 field160;                             // +0x0160
    f32 field164;                             // +0x0164  ctor reads [0x992668]
    u8 flag168;                               // +0x0168
    void **array16C;                          // +0x016C  heap array, elements released
    void *array170;                           // +0x0170  heap block, freed
    s32 count174;                             // +0x0174  element count of +0x016C
    void *slot17C;                            // +0x017C  registry entry (dtor loop, 2 slots)
    void *slot180;                            // +0x0180
    s32 field184;                             // +0x0184
    s32 field188;                             // +0x0188
};

// The bitset header a +0x17C entry points at through its first dword
// (dtor: div by +0x4C, bit set in the word array at +0x48).
struct KiteRegistryBits {
    void *vtable;                             // +0x00
    u8 pad04[0x44];                           // +0x04..+0x48
    u32 *bits;                                // +0x48
    u32 wordCount;                            // +0x4C
};

extern f32 g_kiteScale;                       // 0x00992668
extern const char g_renderModule[];            // 0x009D37A8 (same address as g_kartModule)
extern u8 g_screenFlags;                      // 0x00EAF4C8
extern GuestPtr g_screenOwner;                // 0x00EAF4C4
extern GuestPtr g_screenConfig;               // 0x00EAF4B0

} // namespace xelib
