// ---------------------------------------------------------------------------
// math6.h - the renderer batch flusher 0x00836850 (continuation pass
// cont-backend6-res).
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// ---------------------------------------------------------------------------
#pragma once

#include "Common.h"

namespace render {

extern GuestPtr g_pRenderBatch;      // 0x00EAF4A8

// --- the batch renderer object [0xEAF4A8] ---------------------------------
struct RenderBatch {
    u32 range4E54;                       // +0x4E54 range descriptor source
    u32 index4E60;                       // +0x4E60 current index
    u32 count4E5C;                       // +0x4E5C index wrap limit
    u32 pending4E64;                     // +0x4E64 entries still to flush
};

// --- one draw item ------------------------------------------------
struct DrawItem {
    f32 f00;                             // +0x00
    f32 f04;                             // +0x04
    f32 f08;                             // +0x08
    f32 f0C;                             // +0x0C
    f32 f10;                             // +0x10
    f32 f14;                             // +0x14
    f32 f18;                             // +0x18
    f32 f1C;                             // +0x1C
    u8 flag20;                           // +0x20  0: 2-vertex path, else 4-vertex
};

// --- out-of-batch functions ----------------------------------------------
void stl_range_copy_008982D0(u32 *out, const u32 *src);   // 0x008982D0
void draw_quad_2v(f32 a0, f32 a1, f32 a2, f32 a3,
                  f32 b0, f32 b1, f32 c0, f32 c1);          // 0x008360E0
void draw_quad_4v(GuestPtr object, s32 i0, s32 i1, s32 i2, s32 i3,
                  s32 one, f32 f0, f32 f1, f32 f2, f32 f3); // 0x00836510
s32 __ftol2(f32 value);                                        // 0x008F1A20 (value in st0 in the guest)

} // namespace render
