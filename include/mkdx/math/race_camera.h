// ---------------------------------------------------------------------------
// race_camera.h - B01-math continuation (cont-rest5)
//
// 0x0061CEE0 RaceCameraUpdate, mid-section 0x0061D418..0x0061E93B.
// The first sections (SEH prologue, smoothing, equal-angle gate, angle block,
// sorted table, projection loop, the 0x200/0x204/0x208 block) and the tail
// (release + epilogue) are reconstructed in
// ../cont-rest3/src/math/math_rest_d.cpp and only delegated here.
//
// The camera object is the argument at [ebp+8] (EBX for the whole body). The
// layout below keeps the matrix/record-table region as raw float arrays
// because the mid-section addresses it with a per-index stride and several
// overlapping row bases; every named scalar after +0x174 is a direct access.
// ---------------------------------------------------------------------------
#pragma once

#include <cstdint>
#include "mkdx/math/math.h"
#include "mkdx/math/vec3.h"

namespace mkdx {

// The camera object of 0x0061CEE0 ([ebp+8], kept in EBX).
struct RaceCamera {
    float matrix0[16];           // +0x00  4x4 matrix; +0x04 is also the record index
    uint8_t pad040[0x28];         // +0x40
    float records68[0x54];       // +0x68  per-index 12-stride records (+0x68/+0x70/+0x78/+0xA0/+0xA4/+0xA8/+0xB8)
    uint8_t pad0BC[0x38];         // +0xBC
    Mat4 matrix0F4;              // +0x0F4  working matrix
    Mat4 matrix134;              // +0x134  working matrix
    float field174;              // +0x174
    float field178;              // +0x178
    uint8_t pad17C[0x04];         // +0x17C
    float field180;              // +0x180
    float field184;              // +0x184
    float field188;              // +0x188
    float field18C;              // +0x18C
    float field190;              // +0x190
    float field194;              // +0x194
    Vec3f field198;              // +0x198
    float field1A4;              // +0x1A4
    uint8_t pad1A8[0x04];         // +0x1A8
    uint32_t field1AC;            // +0x1AC
    uint32_t field1B0;            // +0x1B0
    float field1B4;              // +0x1B4
    float field1B8;              // +0x1B8
    Vec3f field1BC;              // +0x1BC
    uint32_t field1C8;            // +0x1C8  camera mode (0/1/2)
    float field1CC;              // +0x1CC
    float field1D0;              // +0x1D0
    uint8_t pad1D4[0x10];         // +0x1D4
    float field1E4;              // +0x1E4
    uint8_t pad1E8[0x04];         // +0x1E8
    void *field1EC;              // +0x1EC  optional object with a vtable
    uint32_t field1F0;            // +0x1F0  option bits (2/4/1 sections)
    Vec3f field1F4;              // +0x1F4  accumulated offset
    float field200;              // +0x200
    float field204;              // +0x204
    float field208;              // +0x208
    float field20C;              // +0x20C
    uint8_t field210;            // +0x210
    uint8_t pad211[0x03];         // +0x211
    float field214;              // +0x214
    uint8_t pad218[0x18];         // +0x218
    Mat4 field230;               // +0x230  matrix handed to 0x006383A0
    uint8_t pad270[0x54];         // +0x270
    uint8_t field2C4;            // +0x2C4
    uint8_t field2C5;            // +0x2C5
    uint8_t pad2C6[0x02];         // +0x2C6
    float field2C8;              // +0x2C8
    float field2CC;              // +0x2CC
    float field2D0;              // +0x2D0
};

// The frame owner (the ECX argument of 0x0061CEE0, saved at [esp+0x98]).
// Only the offsets the mid-section reads are modelled.
struct RaceCameraOwner {
    Vec3f vector00;              // +0x00
    uint8_t pad0C[0x04];          // +0x0C
    Vec3f vector10;              // +0x10
    uint8_t pad1C[0x14];          // +0x1C
    Vec3f vector30;              // +0x30  (its y dword is also read as an angle)
};

// ---------------------------------------------------------------------------
// Guest helpers called by the mid-section (VA in the comment).
// ---------------------------------------------------------------------------
void Fn838840(void *vector, uint32_t line);                    // 0x00838840
void Fn8386E0(const void *matrix);                             // 0x008386E0
void Fn6383A0(void *object);                                   // 0x006383A0
void Fn874160(void *out, const void *source);                  // 0x00874160
void Fn8745D0(void *context, void *out, const void *in);       // 0x008745D0
float Fn8F1C0C(float value);                                   // 0x008F1C0C
void Fn61EC60(void *camera, float value);                      // 0x0061EC60
void Fn41F220(float value);                                    // 0x0041F220
// Four arguments at both call sites; their positions come from the push
// sequence in the .cpp, the parameter names are descriptive.
void *Fn838240(void *out, const void *in, float value, float scale); // 0x00838240
void Fn837340(void *out = nullptr);                           // 0x00837340
void Mat4MulInPlace(Mat4 *a, const Mat4 *b);                   // 0x005E3EB0
void ReleaseEntries(void *base, int count, int width, void *context); // 0x008C69E3

// ---------------------------------------------------------------------------
// Globals touched by 0x0061CEE0 (the four declared here are the ones the
// mid-section reads; the delegated prologue/epilogue reads the cookie).
// ---------------------------------------------------------------------------
extern void *g_mathRoot;         // 0x00EAF4B0  math singleton
extern uint32_t g_stackCookie;    // 0x00A57ABC  __security_cookie
extern void *g_contextEAEEAC;     // 0x00EAEEAC  context passed to 0x008745D0
extern uint32_t g_stateEAEF40;    // 0x00EAEF40  state machine around 0x008745D0

} // namespace mkdx
