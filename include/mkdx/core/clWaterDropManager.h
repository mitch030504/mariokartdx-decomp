// ---------------------------------------------------------------------------
// clWaterDropManager.h - water-drop manager (vtable 0x009F5F28): name string
// access and the deleting destructor.
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// ---------------------------------------------------------------------------
#pragma once
#include "mkdx/core/Common.h"
#include "mkdx/core/HandleBase.h"   // shared GuestString view
namespace mkdx {
// 0x00833670 - xelib task-name string assignment (also declared by the
// batch's clBootCheck.h; same signature).
void TaskNameAssign(void *dst, const char *text);
// Manager object of 0x0076D380 / 0x0076D490 / 0x0076D4E0. The name string at
// +0x1C is lazily assigned from a default literal and returned as text.
class clWaterDropManager {
public:
    const char *Name();                // 0x0076D380 (object in ECX)
    void *Release(bool deleting);      // 0x0076D490 (object in ECX)
    ~clWaterDropManager();             // 0x0076D4E0

    void *vtable;                      // +0x00
    u32 field04;                       // +0x04  task type index
    u32 field08;                       // +0x08
    void *taskPrev;                    // +0x0C
    void *taskNext;                    // +0x10
    u8 pad14[8];
    GuestString name1C;                // +0x1C  (size at +0x2C, capacity at +0x30)
    u8 pad34[4];
    u8 array38[0x700];                 // +0x38  0x40 elements of 0x1C bytes
    u8 pad738[4];                      // +0x738
    float field73C;                    // +0x73C busy flag for the frame
    void UpdateDrops(float); // recovered from clWaterDropManager.cpp
};
// Source of the 0x006B2860 vector scale: two floats.
class WaterScaleSource {
public:
    float x;                   // +0x00
    float y;                   // +0x04
};
// 0x006B2860 - scales a 2-component vector: out = value * scale (out in EAX,
// scale in ECX, value on the stack).
void ScaleVector2(float *out, const WaterScaleSource *scale, float value);
// 0x0076DAF0 - length-normalises the 2-component vector when its length is
// below the epsilon at 0x00990B4C, otherwise zeroes it. Vector in ESI.
void NormalizeDirection2D(WaterScaleSource *v);
// Length epsilon (1e-6).
extern float g_normalizeEps;        // 0x00990B4C
// One water drop of the 0x40-entry array at clWaterDropManager::array38.
// 0x0076D5B0 walks it with EDI = element + 4, so [edi - 4] is the element
// base and [edi + 0x14] is element + 0x18.
class WaterDrop {
public:
    float posX;                // +0x00  position x, integrated
    float posY;                // +0x04  position y, integrated
    float bound08;             // +0x08  parent/target x
    float bound0C;             // +0x0C  parent/target y
    float field10;             // +0x10  decayed value x
    float field14;             // +0x14  decayed value y
    float active;              // +0x18  0 = update this drop
};
// Constants read by 0x0076D5B0.
extern float g_waterRadius01;       // 0x0099265C  0.01f
extern float g_waterHeight01;       // 0x00996C30  0.1f
extern double g_tenthDouble;        // 0x00A17740  0.1
extern double g_hundredthDouble;    // 0x00A17CD8  0.01
}
