// ---------------------------------------------------------------------------
// clHudEffectMissileSight.h - missile-sight HUD effect (group
// clHudEffectMissileSight)
//
// Two functions of the class: a small reset (0x006A1F60) and the per-frame
// projection update (0x006A1F80). Field roles beyond the accessed offsets are
// not established; the code keeps the lift's structure.
// ---------------------------------------------------------------------------
#pragma once

#include "ui_common.h"

namespace mkdx {

extern void *g_eaee90;                 // 0x00EAEE90 - service with vtable slot at +0x20
extern int32_t g_eaee88;               // 0x00EAEE88 - non-zero enables the projection write
extern double g_a17b20;                // 0x00A17B20 - projection scale

// Stubs for the direct call targets (outside this chunk).
void fn_00885CC0(void *object, int mode);        // 0x00885CC0
void *fn_00658EB0(void *object);                 // 0x00658EB0
struct Vec3;
void fn_0040FA40(Vec3 *vec);                    // 0x0040FA40
void *fn_0065E510(int mode, void *out);          // 0x0065E510
void fn_0040F9C0(Vec3 *vec, void *out, void *arg);  // 0x0040F9C0 (ECX=vec, EAX=out)
void fn_0076D2D0(void *in, float *out);          // 0x0076D2D0 (ECX=in, ESI=out)

struct Vec3 {
    float x;                           // +0x0
    float y;                           // +0x4
    float z;                           // +0x8
};

struct HudService {
    virtual void *Slot8();             // vtable +0x20
};

// Object returned by fn_00658EB0; only the vector at +0x20 is used.
struct ProjectionSource {
    uint8_t pad00[0x20];               // +0x0..0x20
    Vec3 v20;                         // +0x20
};

// Object written at the end of the update; only these offsets are touched.
struct HudProjectionTarget {
    uint8_t pad00[0x14];               // +0x0..0x14
    float f14;                        // +0x14
    float f18;                        // +0x18
    uint8_t pad1C[0x21];               // +0x1C..0x3D
    uint8_t b3D;                      // +0x3D
};

class clHudEffectMissileSight {
public:
    void Reset();                      // 0x006A1F60
    void Update();                     // 0x006A1F80

    void *vtable;                      // +0x0
    uint8_t b10;                       // +0x10
    void *sub1C;                       // +0x1C
    uint8_t b88;                       // +0x88
};

} // namespace mkdx
