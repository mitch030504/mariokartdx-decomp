// ---------------------------------------------------------------------------
// resource8.h - the renderer resource setup 0x004236F0 (continuation pass
// cont-backend6-res).
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// 0x004236F0 initializes a series of 0x144-byte texture slots on the owner
// object (ECX at entry). No this register is annotated: EDI moves through the
// slot arrays, so a single class would conflate different bases. The class
// below is a sparse field view: only the offsets named are claimed, the gaps
// are unnamed (the slot arrays live in them and are viewed with Slot144).
// ---------------------------------------------------------------------------
#pragma once

#include "Common.h"
#include "VtableCall6.h"

namespace d3d10_res {

extern GuestPtr g_pDeviceWrapper;    // 0x00EABAA8
extern GuestPtr g_projectionEC29C8;  // 0x00EC29C8

// --- the projection source [0xEC29C8] -------------------------------------
struct ProjectionSource6 {
    u32 field28;                        // +0x28
    u32 field2C;                        // +0x2C
};

// --- the object of 0x00408810 (this in ECX, moved to ESI) -----------------
// Sparse view: each named member is a sub-object base of the texture-slot
// arrays (the slots themselves are viewed with Slot144).
struct Renderer4088 {
    u32 object3D8;                      // +0x3D8
    u32 object51C;                      // +0x51C
    u32 object660;                      // +0x660
    u32 object8E8;                      // +0x8E8
    u32 object4468;                     // +0x4468
    u32 object4494;                     // +0x4494
};

// out-of-batch: the slot creator called at the end of 0x00408810
u32 d3d10_resource_effect_registry_0041D7D0(GuestPtr self, u32 width,
                                            u32 height); // 0x0041D7D0

// --- owner fields reached directly through EDI ----------------------------
// Sparse view: only these offsets are claimed. The 0x144-byte slot arrays
// between them are viewed with Slot144 below.
struct Renderer236F0 {
    u32 f74;                            // +0x74
    u32 pad78[0x13EF];                // +0x78..0x5033
    u32 f5034;                          // +0x5034
    u32 f5038;                          // +0x5038
    u32 f503C;                          // +0x503C
    u32 f5040;                          // +0x5040
    u32 pad5044[0x14E];               // +0x5044..0x557B
    u32 f557C;                          // +0x557C
    u32 f5580;                          // +0x5580
};

// --- one 0x144-byte texture slot (view; created flag at +0x135) -----------
struct Slot144 {
    u32 object;                        // +0x00
    u32 pad004[0x42];                  // +0x04..0x10B
    u32 view10C;                       // +0x10C
    u32 view110;                       // +0x110
    u8 pad114[0x21];                   // +0x114..0x134
    u8 created135;                     // +0x135
    u16 pad136;                        // +0x136
    u32 texture138;                    // +0x138
    u32 width13C;                      // +0x13C
    u32 height140;                     // +0x140
};

// --- the first texture block, based at owner+0x180 ----------------------
struct TextureBlock180 {
    u32 view00;                        // +0x00  (owner +0x180)
    u32 view04;                        // +0x04  (owner +0x184)
    u8 pad08[0x21];                    // +0x08..0x28
    u8 created29;                      // +0x29  (owner +0x1A9)
    u16 pad2A;                         // +0x2A
    u32 texture2C;                     // +0x2C  (owner +0x1AC)
    u32 width30;                       // +0x30  (owner +0x1B0)
    u32 height34;                      // +0x34  (owner +0x1B4)
};

// --- the last texture block, based at owner+0x49A4 -----------------------
struct TextureBlock49A4 {
    u32 view00;                        // +0x00  (owner +0x49A4)
    u32 view04;                        // +0x04  (owner +0x49A8)
    u8 pad08[0x21];                    // +0x08..0x28
    u8 created29;                      // +0x29  (owner +0x49CD)
    u16 pad2A;                         // +0x2A
    u32 texture2C;                     // +0x2C  (owner +0x49D0)
    u32 width30;                       // +0x30  (owner +0x49D4)
    u32 height34;                      // +0x34  (owner +0x49D8)
};

struct Texture2DDesc6 {
    u32 width00;                       // +0x00
    u32 height04;                      // +0x04
    u32 mipLevels08;                   // +0x08
    u32 arraySize0C;                   // +0x0C
    u32 format10;                      // +0x10
    u32 sampleCount14;                 // +0x14
    u32 sampleQuality18;               // +0x18
    u32 usage1C;                       // +0x1C
    u32 bindFlags20;                   // +0x20
    u32 cpuAccess24;                   // +0x24
    u32 misc28;                        // +0x28
};

struct ViewDesc6 {
    u32 format00;                      // +0x00
    u32 dimension04;                   // +0x04
    u32 mostDetailedMip08;             // +0x08
    u32 mipLevels0C;                   // +0x0C
};

} // namespace d3d10_res
