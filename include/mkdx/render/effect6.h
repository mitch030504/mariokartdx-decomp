// ---------------------------------------------------------------------------
// effect6.h - the effect render setup 0x00421EE0 (continuation pass
// cont-backend6-res).
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// 0x00421EE0 is a long straight-line render setup on one big owner object
// (ECX -> ESI): repeated "begin pass block / call interface slot / technique
// pass / end block" sequences over the owner's cached interface pointers.
// The layout below is the exact set of offsets the lift touches through ESI;
// names are offset-based because the interfaces' roles are not established.
// ---------------------------------------------------------------------------
#pragma once

#include "Common.h"
#include "VtableCall6.h"

namespace d3d10_res {

// --- guest globals ---------------------------------------------------------
extern GuestPtr g_pDeviceWrapper;    // 0x00EABAA8
extern GuestPtr g_pSceneRoot;        // 0x00EAD0B0
extern GuestPtr g_pRenderContext;    // 0x00EAF49C
extern f32 g_float9915B4;            // 0x009915B4
extern f32 g_floatA17AA0;            // 0x00A17AA0

// --- the 0x20-byte begin block handed to device vtable +0x60 ---------------
struct PassBeginBlock210 {
    u32 object;                         // +0x00
    u32 zero04;                         // +0x04
    u32 zero08;                         // +0x08
    u32 zero0C;                         // +0x0C
    u32 zero10;                         // +0x10
    u32 zero14;                         // +0x14
    u32 zero18;                         // +0x18
    u32 zero1C;                         // +0x1C
};

// --- the scene root [0xEAD0B0] --------------------------------------------
struct SceneRoot210 {
    u32 pad00[0x1127];                  // +0x00..0x449B
    u32 field449C;                      // +0x449C
    u32 pad44A0[0x106];                 // +0x44A0..0x8B7
    u32 field8B8;                       // +0x8B8
};

// --- the render context [0xEAF49C] ----------------------------------------
struct RenderContext210 {
    u32 field0B4;                       // +0xB4
};

// --- the owner object (ECX -> ESI) -----------------------------------------
struct EffectRenderOwner {
    u32 field008;                       // +0x08
    u32 field018;                       // +0x18
    u32 field02C;                       // +0x2C
    u32 field030;                       // +0x30
    u32 field040;                       // +0x40
    u32 field044;                       // +0x44
    u32 field050;                       // +0x50
    u32 field060;                       // +0x60
    u32 field064;                       // +0x64
    u32 field070;                       // +0x70
    u32 field0B4;                       // +0xB4
    u32 field180;                       // +0x180
    u32 field184;                       // +0x184
    u32 field2C4;                       // +0x2C4
    u32 field2C8;                       // +0x2C8
    u32 field408;                       // +0x408
    u32 field40C;                       // +0x40C
    u32 field54C;                       // +0x54C
    u32 field550;                       // +0x550
    u32 field690;                       // +0x690
    u32 field694;                       // +0x694
    u32 field4AE8;                      // +0x4AE8
    u32 field4FFC;                      // +0x4FFC
    u32 field5028;                      // +0x5028
    u32 field502C;                      // +0x502C
    u32 field5030;                      // +0x5030
    u32 field5034;                      // +0x5034
    u32 field5038;                      // +0x5038
    u32 field503C;                      // +0x503C
    u32 field5040;                      // +0x5040
    u32 field5538;                      // +0x5538
    u32 field553C;                      // +0x553C
    u32 field5540;                      // +0x5540
    u32 field5544;                      // +0x5544
    u32 field5558;                      // +0x5558
    u32 field555C;                      // +0x555C
    u32 field5560;                      // +0x5560
    u32 field556C;                      // +0x556C
    u32 field5578;                      // +0x5578
    u32 field558C;                      // +0x558C
    u32 field5590;                      // +0x5590
    u32 field5594;                      // +0x5594
    u32 field5598;                      // +0x5598
    u32 field55A0;                      // +0x55A0
};

// --- out-of-batch functions ----------------------------------------------
void render_apply_technique_pass(void *target, u32 regEdx, u32 regEax,
                                 u32 a, u32 b, u32 filter); // 0x0040F3E0
void effect_helper_00422780();                              // 0x00422780
void effect_helper_00424360(GuestPtr self, f32 a, f32 b);   // 0x00424360
void effect_helper_00424520(GuestPtr self, u32 flag,
                            u32 out);                      // 0x00424520

} // namespace d3d10_res
