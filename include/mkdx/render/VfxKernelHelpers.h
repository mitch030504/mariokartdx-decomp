#pragma once
// Out-of-batch callees of 004F3570. Every name maps 1:1 to a DCALL target in
// the lift; the signatures are reconstructed from the argument setup at the
// call sites (registers noted per row) and are only guaranteed to typecheck.
#include <stdint.h>
#include "mkdx/render/VfxMatrixBatch.h"
namespace render {
struct StandardHash {
    void** vtable; // +0x00 slot 5 is the lookup called by 004F3570
};
// 0040F9A0 - two float arguments on the stack, float result in st(0).
float EvaluateScalarCurve(float t, float k);
// 00410120 - one float argument, "3-component vector arithmetic helper" in
// the symbol notes; called here on a single pushed scalar.
float VecHelper410120(float v);
// 00415590 / 00415570 - sin/cos wrappers around the MSVCR100 implementations.
float SinWrapper(float radians);
float CosWrapper(float radians);
// 004C1FC0 - wraps one angle component between a and b; 004DCA30 applies it to
// the four components of an angle vector.
float AngleDeltaWrap(float x, float a, float b);
void  WrapVec4Angles(float* angles, float a, float b);
// 004BE280 - normalizes a 3-vector in place. The pointer is in ESI at every
// call site of 004F3570; the exact parameter register is not established.
void NormalizeVec3(float* v);
// 008991A0 - builds a rotation matrix: EAX = matrix, three float angles on the
// stack (ret 0xC).
void RotateMatrixByEuler(float* m, float ax, float ay, float az);
// 004BE650 - writes a 4-float result into dst from source float4s and the
// RNG state (ECX = &state, stack: dst, srcA, srcB). LIKELY a random blend; the
// hash-record builder 004DC2B0 also calls it four times. Two call sites in
// 004F3570 (004F482F, 004F4881) push only two stack arguments - the overload
// records that arity without inventing the missing source.
void BlendVec4ByRand(RandState& s, float* dst, const float* a, const float* b);
void BlendVec4ByRand(RandState& s, float* dst, const float* a);
// 004BE7E0 - same argument shape as 004BE650 (ECX = &state, stack: dst, scale).
void CurveVec4ByRand(RandState& s, float* dst, const float* scale);
// 004BF010 - evaluates one walked keyframe record into the caller's struct.
void EvaluateKeyframe(const int32_t* keyRecord, const float* const* params);
// 004C3FD0 - FPU-heavy transform kernel. EDX = base pointer, one float on the
// stack; returns a float.
float TransformKernelC3FD0(float* base, float x);
// 004DC2B0 - hash-record builder (ECX = &state, EDX = parameter block, stack:
// source B, record, source A float).
void BuildHashRecord(RandState& s, const float* param, VfxParticleRecord* rec,
                     float t, const float* src);
// 005D4060 - particle batch update (render, thiscall, 8 args per the symbol
// map). EAX = record, ECX = &VfxEmitterType field, stack: float, float*.
// Returns a float in st(0).
float ParticleBatchUpdate(VfxParticleRecord* rec, float* field, float arg, float* out);
// 008A7170 - tagged keyframe-list walk: EAX = node, ECX = output record.
void WalkKeyframes(void* node, int32_t* outRecord);
}
