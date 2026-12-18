// vfx14.h - B14-fx continuation 14, group `vfx`.
// Views established by this slice:
//   005E597D  standalone entry of the clVfxManager resource-cache tail;
//   005E5F02  mid-entry fragment of MassParticle__helper_005E5DF0;
//   005E6120  curve-track sampler (binary search over a key table);
//   00859FC0  quaternion -> 4x4 frame builder.
// Field offsets are the ones the lifted bodies and the PE opcodes prove;
// names are by role and marked LIKELY where no corpus class exists.
#pragma once

#include "common.h"
#include "globals.h"
#include "guest/vfx.h"
#include "types.h"
#include "vfx11.h"
#include "vfx_cont.h"

namespace mkdx::fx {

// ---------------------------------------------------------------------------
// 008F1A20: MSVC __ftol2, float-to-long conversion. It pops st(0) and
// truncates toward zero (the x87 path does fistp/fild with a rounding
// correction). Only declared here; the runtime provides it.
int32_t KEEP_ftol2(double value);

// Floating constants read from the image (read-only data).
// ---------------------------------------------------------------------------
// 0xA17D60: double 0.3333333432674408 (float 1/3 widened to double).
inline constexpr double kOneThird = 0.3333333432674408;
// 0xA17A78: double 2^-32 = 2.3283064365386963e-10 (32-bit -> [0,1) scale).
inline constexpr double kTwoPowNeg32 = 2.3283064365386963e-10;
// 0xA17688: float 2^32 (added to a negative 32-bit value before scaling).
inline constexpr float kTwoPow32 = 4294967296.0f;

// ---------------------------------------------------------------------------
// 005E6120 curve-track sampler.
//
// `owner` (005E6120 [ebp+8]) carries two counts:
//   +0x10  element limit of the inner emission loop (read as a dword here;
//          005E5F02 tests only its low byte at the same offset).
//   +0x1C  row count of the outer loop, also the per-row emission cap.
// The first 0x14 bytes of the same object are the xorshift128 state
// 005E5F02 advances (VfxHashState: w0..w3 at +0x00..+0x0C, byte gate at +0x10),
// so +0x10 is one offset read two ways by two functions - not resolved.
// ---------------------------------------------------------------------------
struct VfxCurveSampleOwner {
    VfxHashState rng;            // +0x00 xorshift128 state + advance gate
    int32_t count_10;          // +0x10 inner element limit (dword)
    uint8_t _reserved_14[0x8];    // +0x14
    int32_t count_1C;          // +0x1C row count / per-row cap
};

// `src` (005E6120 [ebp+0xC]): the curve track read by the sampler.
struct VfxCurveTrack {
    int32_t field_00;          // +0x00 value cast to double, * 1/3, truncated
    uint16_t *table_04;         // +0x04 3-word records indexed by the result
    uint8_t _reserved_08[0x8];    // +0x08
    int32_t count_10;          // +0x10 compared against the cursor
    uint8_t _reserved_14[0x4];    // +0x14
    float duration_18;         // +0x18 multiplied into the [0,1) sample time
    float *times_1C;           // +0x1C float time table the search runs on
};

// The 8-byte vertex the sampler writes per emitted element: three 16-bit
// channel words from table_04 plus a zero word.
struct VfxCurveVertex {
    uint16_t w0;               // +0x00
    uint16_t w1;               // +0x02
    uint16_t w2;               // +0x04
    uint16_t w3;               // +0x06 always 0
};

// ---------------------------------------------------------------------------
// 00859FC0 quaternion -> 4x4 frame.
// ---------------------------------------------------------------------------
struct VfxQuat {
    float x;                   // +0x00
    float y;                   // +0x04
    float z;                   // +0x08
    float w;                   // +0x0C
};

// Row-major 4x4, written by 00859FC0 as 16 dwords at [edi+0x00..0x3C].
struct VfxFrameMatrix {
    float m[16];               // +0x00
};

// ---------------------------------------------------------------------------
// 005E597D: the stack frame of clVfxManager__create_resource_005E5900 the
// mid-entry inherits (stdcall, ret 0x14). `node` is [ebp+8]: the manager on
// entry, overwritten by the function with the cache entry / node pointer.
// ---------------------------------------------------------------------------
struct VfxCreateResourceArgs {
    void *node;                // +0x08 manager in, entry/node out
    void *name;                // +0x0C name key
    uint32_t arg_10;           // +0x10
    uint8_t flag_14;           // +0x14
    uint8_t _reserved_15[0x3];    // +0x15
    uint32_t arg_18;           // +0x18
};

// ---------------------------------------------------------------------------
// 005E5F02: the stack frame of MassParticle__helper_005E5DF0 (stdcall,
// ret 0x1C) that the fragment inherits. EBX = arg_08 (set by the head),
// EDI is a live-in computed by the head, ESI/EBP are the head's.
// ---------------------------------------------------------------------------
struct MassParticleEvalArgs {
    void *arg_08;              // +0x08 stored to EBX; byte +0x0B is scratch
    uint32_t arg_0C;           // +0x0C passed in ECX to 005E6290
    void **arg_10;             // +0x10 pointer to the entry pointer
    uint32_t arg_14;           // +0x14 handed to the vtable dispatches
    uint32_t arg_18;           // +0x18 handed to the vtable dispatches
    float arg_1C;             // +0x1C byte flag on entry, overwritten by a float
    uint8_t _reserved_1D[0x3];    // +0x1D
    uint8_t arg_20;            // +0x20 byte flag
    uint8_t _reserved_21[0x3];    // +0x21
};

// The 0x24-byte block at [ebp-0x64]: the curve track 005E6120 samples (its
// layout is VfxCurveTrack) followed by one more dword.
struct MassParticleCurveBlock {
    VfxCurveTrack track;       // +0x00
    uint32_t tail_20;          // +0x20
};

// The 0x0C-byte descriptor at [ebp-0x1C] handed to the clVfx vtable slots.
struct VfxDispatchDesc {
    uint32_t field_00;         // +0x00 0
    uint32_t field_04;         // +0x04 5
    uint32_t field_08;         // +0x08 EDI
    uint32_t field_0C;         // +0x0C EDI
};

// LIKELY: the clVfx singleton at [0xEC2B68] and the vtable slots 005E5F02
// dispatches through. Slot roles are by call shape only: +0x24 and +0x54 take
// (desc, arg) and +0x54 returns a byte in AL; +0x2C takes one arg and its EAX
// is handed on as the destination pointer; +0x30 takes one arg.
struct VfxSingletonVtable {
    uint8_t _reserved_00[0x24];  // +0x00
    uint32_t (*slot_24)(void *self, VfxDispatchDesc *desc, uint32_t arg); // +0x24
    uint32_t (*slot_2C)(void *self, uint32_t arg);                        // +0x2C
    uint32_t (*slot_30)(void *self, uint32_t arg);                        // +0x30
    uint8_t _reserved_34[0x20];  // +0x34
    uint8_t (*slot_54)(void *self, VfxDispatchDesc *desc, uint32_t arg); // +0x54
};

struct VfxSingleton {
    VfxSingletonVtable *vtable; // +0x00
};

// Mid-entry reconstructions.
uint8_t *vfx_cache_commit_005E597D(clVfxManager *self, VfxCreateResourceArgs &args,
                                   uint8_t *entry);
void MassParticle__helper_005E5F02(MassParticleEvalArgs &args, uint32_t edi);

// Full reconstructions.
void vfx_curve_track_sample_005E6120(VfxCurveVertex *out,
                                     VfxCurveSampleOwner *owner,
                                     VfxCurveTrack *src, void *unused);
void vfx_frame_from_quat_00859FC0(VfxQuat *q, VfxFrameMatrix *out);

} // namespace mkdx::fx
