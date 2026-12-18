// ---------------------------------------------------------------------------
// clEventScreenVfxArea.h - event screen-VFX area (group clEventScreenVfxArea).
//
// RTTI  : clEventScreenVfxArea (type entry mkdx_cl_event_screen_vfx_area),
//         vtable 0x009D8FCC; the +0x28 subobject has vtable 0x009D8FC0.
// Layout: from the four bodies of this group; the +0x480 block is a dynamic
// bitset (words + bits-per-word) shared with other render classes.
// ---------------------------------------------------------------------------
#pragma once

#include "Common.h"

namespace xelib {

class clEventScreenVfxArea {
public:
    clEventScreenVfxArea();                   // 0x00696570 (this in ECX)
    clEventScreenVfxArea *Init();             // 0x006966A0 (this in ESI)
    void *Release(bool deleteThis);           // 0x006966D0 (slot 0)
    void Execute(s32 arg);                    // 0x00696710 (ret 4)

    void SetMaskBit(u32 index);               // inlined div/shl/or sequence

    void *vtable;                             // +0x00 (0x009D8FCC)
    u8 pad04[0x24];                           // +0x04
    void *subobject28;                        // +0x28 (vtable 0x009D8FC0)
    u8 pad2C[0x1C];                           // +0x2C
    f32 field48;                              // +0x48
    f32 field4C;                              // +0x4C
    f32 field50;                              // +0x50
    void *field54;                            // +0x54 (points at +0x4A0)
    u32 field58;                              // +0x58 (0x10)
    u8 pad5C[0x370];                          // +0x5C..+0x3CC
    u32 field3CC;                             // +0x3CC (set to 1)
    u8 pad3D0[0xB0];                          // +0x3D0..+0x480
    u32 *maskWords;                           // +0x480
    u32 maskBitsPerWord;                      // +0x484
    u8 pad488[0x18];                          // +0x488..+0x4A0
    u32 handle4A0;                            // +0x4A0
    u32 field4A4;                             // +0x4A4
    u32 field4A8;                             // +0x4A8
    u32 field4AC;                             // +0x4AC
    u8 flag4B0;                               // +0x4B0
};

// Guest globals used by the Execute body.
extern void *g_raceScratch;                    // 0x00EAEE68 (has screen effect at +0xC28)
extern void *g_managerEAEE80;                  // 0x00EAEE80 (identity not established)

} // namespace xelib
