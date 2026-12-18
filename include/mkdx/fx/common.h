// common.h - shared foundation for the fx batch (B14-fx).
//
// Target: MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86).
// Everything here is a reconstruction aid: guest objects are modelled with
// their corpus field names and byte offsets (see types.h), and foreign
// functions are declared by name with their guest VA.
#pragma once
#include <cstddef>
#include <cstdint>
#include "globals.h"
namespace mkdx::fx {
// ---------------------------------------------------------------------------
// xelib task node - the common prefix of the manager classes.
// Corpus: mkdx_xelib_cl_task_base (see types.h for the full layout).
// ---------------------------------------------------------------------------
struct clTaskBase;
// Guest pointer (32-bit address in the emulated process).
using GuestPtr = void *;
// ---------------------------------------------------------------------------
// Foreign functions (outside this batch), by guest VA.
// ---------------------------------------------------------------------------
void GuestFn_00830CA0();   // operator new
void GuestFn_00830D10();   // operator delete
// ---------------------------------------------------------------------------
// LIKELY: the D3D10 effect-variable param objects stored in the clEffect*
// classes. Only the vtable dispatch is proven (slots 0x64/0x68/0x74/0x84 are
// called with one argument); the concrete interface is outside this batch.
// ---------------------------------------------------------------------------
struct D3D10EffectVariable {
    void **vtable;   // +0x00
};
inline void effectVarCall(D3D10EffectVariable *var, uint32_t slot, uintptr_t arg)
{
    using Fn = void (*)(void *, uintptr_t);
    reinterpret_cast<Fn>(var->vtable[slot / 4])(var, arg);
}
// Bit pattern of a float, for the places where the lift moves a float through
// a dword slot and masks bytes of it (e.g. 005D3530).
inline uint32_t float_bits(float value)
{
    uint32_t bits;
    __builtin_memcpy(&bits, &value, sizeof bits);
    return bits;
}
// ---------------------------------------------------------------------------
// LIKELY: the scene-root singleton [0xEAD0B0] (g_PSCENEROOT). The offsets are
// the ones the fx lifts read; the class itself is outside this batch.
// ---------------------------------------------------------------------------
struct SceneRootView {
    uint8_t _reserved_0000[0x12D0];  // +0x00..0x12D0
    void *resource_12D0;            // +0x12D0
    uint8_t _reserved_12D4[0x140];   // +0x12D4..0x1414
    void *resource_1414;            // +0x1414
    uint8_t _reserved_1418[0x140];   // +0x1418..0x1558
    void *resource_1558;            // +0x1558
    uint8_t _reserved_155C[0x140];   // +0x155C..0x169C
    void *resource_169C;            // +0x169C
};
}
