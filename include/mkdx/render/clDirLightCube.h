// ---------------------------------------------------------------------------
// clDirLightCube.h - directional-light cube (group clDirLightCube).
//
// RTTI  : clDirLightCube, vtable 0x009D716C, 2 slots, base clEffects.
// Layout: docs/validation/RE/types/full-1141/mkdx_types.h (CONFIRMED):
//   +0x04 id (monotonic), +0x08 flag, +0x0C 0x54-byte corner row,
//   +0x60 corner index.
// The object mirrors light parameters into four global light slots:
//   g_lightRecordTable 0x00EAD0B0 (pointer to records, stride 0x68)
//   g_lightSlotOwner   0x00A8F5F8 (4 owner pointers)
//   g_lightState       0x00EB85B8 (4 x 0x54 blended state)
//   g_lightSnapshot    0x00EB8468 (4 x 0x54 previous state)
// ---------------------------------------------------------------------------
#pragma once

#include "Common.h"

namespace render {

// The 0x54-byte corner descriptor (corpus: mkdx_cube_row_54, 21 floats).
// The lift only proves float accesses; the chunk comments give the reads the
// light code makes of it.
struct CubeRow54 {
    f32 raw[0x15];                           // +0x00..+0x54
};

// One 0x54-byte light state: six 3/4-component vectors plus 2 uninitialised
// dwords the original leaves as stack garbage (preserved, see 0x0068F6F0).
struct LightState {
    f32 vecA[3];                             // +0x00
    f32 vecB[3];                             // +0x0C
    f32 vecC[3];                             // +0x18
    f32 vecD[3];                             // +0x24
    f32 vecE[3];                             // +0x30
    f32 vecF[4];                             // +0x3C
    u32 uninit4C;                            // +0x4C (never written before the copy)
    u32 uninit50;                            // +0x50 (never written before the copy)
};

// One record of the table at 0xEAD0B0. The stride is 0x68 (imul) while the
// code reads/writes up to +0x71; the layout follows the accesses and the
// overlap is an open item (REPORT.md).
struct LightRecord {
    u8 pad00[0x0C];                          // +0x00..+0x0C
    f32 vec0C[3];                            // +0x0C (blended light vector)
    f32 matrix10[16];                        // +0x10..+0x4C 4x4 matrix (rows with w = 1)
    f32 vec50[3];                            // +0x50
    f32 one5C;                               // +0x5C (written 1.0)
    f32 vec60[4];                            // +0x60..+0x6C
    u8 flag70;                               // +0x70
    u8 flag71;                               // +0x71
};

class clDirLightCube {
public:
    void Update(float blend);                // 0x0068F800 (this in ECX)
    void GatherLightStates();                // 0x0068F6F0 (this in ECX)

    void *vtable;                            // +0x00 (clEffects base)
    u32 id;                                  // +0x04
    u8 flag;                                 // +0x08
    u8 pad09[3];                             // +0x09
    CubeRow54 cornerData;                    // +0x0C (0x54 bytes)
    u32 cornerIndex;                         // +0x60
};

// Copy a LightState (0x0068F670): dst in EAX, src in ECX.
void CopyLightState(LightState *dst, const LightState *src);

} // namespace render
