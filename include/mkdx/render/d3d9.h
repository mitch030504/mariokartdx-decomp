// ---------------------------------------------------------------------------
// d3d9.h - D3D9/D3D10-era glue in the render family (group d3d9).
//
// Four unrelated bodies: an off-centre projection matrix builder, two
// singleton accessors guarded by a critical section, and a texture-creation
// helper.
// ---------------------------------------------------------------------------
#pragma once

#include "Common.h"

namespace render {

// Critical-section guarded singleton state.
extern u8 g_lockInitialized;                  // 0x00A5C33F
extern u8 g_criticalSection[0x18];             // 0x00EABAAC
extern void (*g_enterCriticalSection)(void *); // 0x00943170 (import slot)
extern void (*g_leaveCriticalSection)(void *); // 0x0094316C (import slot)
extern void *g_singletonFactory;               // 0x00EAF990
extern void *g_deviceDescriptorSource;         // 0x00EAF488

// Returns the process singleton object (lazily built) - 0x0083AFA0.
void *GetProcessSingleton();

// 0x00838670 - off-centre perspective projection matrix.
// Original ABI: all arguments on the stack, destination pointer first.
void BuildProjectionOffCenter(float *out, float l, float r, float b,
                              float t, float zn, float zf);

// 0x0083B490 - fetch [singleton] under the lock.
void *GetSingletonValue();                    // 0x0083B490

// 0x0083EE10 - get-or-create the singleton object.
void *GetOrCreateSingleton();                 // 0x0083EE10

// 0x00857240 - create one texture (0x20-byte mip chain at this+0x28).
s32 CreateDeviceTexture(void *device);        // 0x00857240

} // namespace render
