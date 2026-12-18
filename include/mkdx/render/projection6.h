// ---------------------------------------------------------------------------
// projection6.h - the projection-record consumer 0x0042AD20 and the pass
// submitter 0x0042CFC0 (continuation pass cont-backend6-res).
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// ---------------------------------------------------------------------------
#pragma once

#include "Common.h"
#include "VtableCall6.h"

namespace d3d10_res {

// --- guest globals ---------------------------------------------------------
extern GuestPtr g_pDeviceWrapper;    // 0x00EABAA8
extern GuestPtr g_pSceneRoot;        // 0x00EAD0B0
extern GuestPtr g_pRenderContext;    // 0x00EAF49C
extern GuestPtr g_pRenderer;         // 0x00EAF4B0
extern f32 g_float992264;            // 0x00992264
extern f32 g_float98BE38;            // 0x0098BE38
extern f32 g_floatA17D8C;            // 0x00A17D8C

// --- 0x0042AD20: the owner of the 0x48-byte projection record -------------
// The record at +0x14 is built by 0x42AC40 (cont-backend5-res); +0x24..+0x34
// hold the five 0x144-byte texture slots created here.
struct ProjectionRecordOwner {
    u32 target18;                       // +0x18  write target of the first call
    u32 texture24;                      // +0x24  first texture slot
    u32 source3C;                       // +0x3C  object whose +0x10620 is called
};

// the same object seen as the five texture slots (reached through EDI)
struct TextureSlotOwner {
    u32 texture24;                      // +0x24
    u32 texture28;                      // +0x28
    u32 texture2C;                      // +0x2C
    u32 texture30;                      // +0x30
    u32 texture34;                      // +0x34
};

// 0x144-byte texture slot (the fields this pass touches)
struct clTextureSlot {
    u32 pad00[0x43];                   // +0x00..0x10B
    u32 view10C;                        // +0x10C
    u32 view110;                        // +0x110
    u8 pad114[0x21];                    // +0x114..0x134
    u8 created135;                      // +0x135
    u16 pad136;                         // +0x136
    u32 texture138;                     // +0x138
    u32 width13C;                       // +0x13C
    u32 height140;                      // +0x140
};

// the owner layout that 0x0042AC40 expects (cont-backend5-res)
struct FloatRecordOwner {
    u32 pad00[2];                       // +0x00
    s32 count08;                        // +0x08
    u32 pad0C[2];                       // +0x0C
    u32 output14;                       // +0x14
};

struct Object10620 {
    u32 field10620;                     // +0x10620
};

struct PassObject10C {
    u32 field10C;                       // +0x10C
};

struct SceneRoot1414 {
    u32 pad00[0x505];                   // +0x00..0x1413
    u32 field1414;                      // +0x1414
};

// --- 0x0042CFC0: the 0x60-byte pass records -------------------------------
// Record base = arg8 + index*0x60 + 0x2C.
struct EffectPassRecord {
    u32 field00;                        // +0x00
    u32 field04;                        // +0x04
    u32 pad08[4];                       // +0x08..0x17
    u32 field18;                        // +0x18
    u32 field1C;                        // +0x1C
    u32 field20;                        // +0x20
};

// The object at [ebp+8] (annotated as EBX): a table of 0x60-byte records at
// +0x2C plus six interface pointers.
struct EffectPassList {
    u32 interface04;                    // +0x04
    u32 interface08;                    // +0x08
    u32 interface0C;                    // +0x0C
    u32 interface10;                    // +0x10
    u32 interface14;                    // +0x14
    u32 interface18;                    // +0x18
};

// the 4-float source of 0x0042CFC0 (incoming ECX)
struct PassMatrixSource {
    f32 m00;                            // +0x00
    f32 m01;                            // +0x04
    f32 m02;                            // +0x08
    f32 m03;                            // +0x0C
};

// --- out-of-batch functions ----------------------------------------------
void render_apply_cached_state(GuestPtr self);         // 0x00847640
void d3d10_resource_helper_004216D0(f32 width, f32 height); // 0x004216D0
void BuildProjectionRecord(FloatRecordOwner *owner, s32 width,
                           s32 height);                 // 0x0042AC40

} // namespace d3d10_res
