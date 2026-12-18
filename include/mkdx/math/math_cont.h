// ---------------------------------------------------------------------------
// math_cont.h - continuation of the B01-math group (cont-giant)
//
// Medium/small math bodies reconstructed from the lifts already extracted in
// the parent batch. Each declaration names the guest VA.
// ---------------------------------------------------------------------------
#pragma once

#include <cstdint>
#include "math.h"             // Mat4, Vec3f, Vec4f (parent batch)
#include "runtime_support.h"

namespace mkdx {

extern uint32_t g_gsCookie;             // 0x00A57ABC
void SecurityCheckCookie(uint32_t value); // 0x008C68A1

// 0x005E3EB0 - in-place 4x4 product (reconstructed in the parent batch).
void Mat4MulInPlace(float *a, float *b);

// 0x00849D50 - point mapping used by the effect projection (outside this
// batch; operand roles from the pushes: out block, camera matrix, point).
void ConvertProjectedPoint00849D50(float *out, const void *camera,
                                   const float *point);

// Renderer singleton used by the effect helpers ([0x00EAF4B0], documented in
// docs/native-status.md as the rendering singleton).
extern void *g_rendererSingleton;    // 0x00EAF4B0

// 0x008379F0 / 0x00837BC0 - small matrix/vector helpers.
Mat4  *SetTranslationAndMultiply(Mat4 *out, const Vec3f *v);             // 0x008379F0
Vec3f *TransformPerspective(Vec3f *out, const Mat4 *m, const Vec3f *v);   // 0x00837BC0

// The big effect-render manager behind ECX in the 0x0041Fxxx / 0x00426xxx
// cluster. Only the fields touched by this group are modelled.
struct EffectRenderer {
    uint8_t pad00[0x10630];
    void   *sink10630;          // +0x10630
    uint8_t pad10634[0x8];
    void   *sink1063C;          // +0x1063C
    uint8_t pad10640[0x4];
    void   *sink10644;          // +0x10644
    void   *sink10648;          // +0x10648
    void   *sink1064C;          // +0x1064C
    void   *sink10650;          // +0x10650
    uint8_t pad10654[0x2C];
    void   *sink10680;          // +0x10680
    uint8_t pad10684[0x8];
    uint8_t flag1068C;          // +0x1068C
};

// The one stack argument of the two effect helpers: +0x10 holds a pointer to
// a 4x4 matrix (the lift pushes the pointer value).
struct MatrixOwner {
    uint8_t pad00[0x10];
    Mat4   *matrix10;          // +0x10
};

void ProjectEffect0041F4E0(EffectRenderer *self, MatrixOwner *arg);       // 0x0041F4E0
void EffectRender00426D50(EffectRenderer *self, MatrixOwner *arg);        // 0x00426D50

// The car object of 0x0067C0D0 (clPlayerCar per the catalog partition;
// LIKELY, no RTTI recovered). Facing components, range state, gate flags.
struct PlayerCar {
    uint8_t pad00[0xE4];
    float   facingX_E4;        // +0xE4
    float   facingY_E8;        // +0xE8
    float   facingZ_EC;        // +0xEC
    uint8_t padF0[0x8C];
    int32_t state17C;          // +0x17C
    uint8_t pad180[0x8];
    int32_t range188;          // +0x188
    int32_t near18C;           // +0x18C
    int32_t far190;            // +0x190
    uint8_t flag194;           // +0x194
    uint8_t pad195[0x2B];
    int32_t mode1C0;           // +0x1C0
};

void UpdateCarFacingAndRange(PlayerCar *car, const Vec3f *target);        // 0x0067C0D0

// 0x00882320 - orthonormal frame rebuild.
void CarFrameOrthonormalBuild(Mat4 *m);                                  // 0x00882320

// Billboard template (six identical instantiations, see the .cpp):
//   this: gate byte at +0x2C, basis scales at +0x74/+0x78/+0x7C
//   args: out vec3, input record, 4x4 matrix, scale
struct VfxBillboard {
    uint8_t pad00[0x2C];
    uint8_t gate2C;            // +0x2C
    uint8_t pad2D[0x47];
    float   scale74;          // +0x74
    float   scale78;          // +0x78
    float   scale7C;          // +0x7C
};

struct BillboardInput {
    float f0;
    float vx;                 // +0x04
    float vy;                 // +0x08
    float vz;                 // +0x0C
    float w;                  // +0x10
};

void VfxBillboardOffset_004C5B90(VfxBillboard *self, Vec3f *out,
                                 BillboardInput *in, const Mat4 *m, float scale);
void VfxBillboardOffset_004C6690(VfxBillboard *self, Vec3f *out,
                                 BillboardInput *in, const Mat4 *m, float scale);
void VfxBillboardOffset_004D8280(VfxBillboard *self, Vec3f *out,
                                 BillboardInput *in, const Mat4 *m, float scale);
void VfxBillboardOffset_005D87F0(VfxBillboard *self, Vec3f *out,
                                 BillboardInput *in, const Mat4 *m, float scale);
void VfxBillboardOffset_005D8FC0(VfxBillboard *self, Vec3f *out,
                                 BillboardInput *in, const Mat4 *m, float scale);
void VfxBillboardOffset_004D9010(VfxBillboard *self, Vec3f *out,
                                 BillboardInput *in, const Mat4 *m, float scale);

// Block-level entries (documented in the .cpp, x87 detail not reconstructed).
void SetupCameraBlock0040F600(void *arg);                                // 0x0040F600
void BuildRing00424360(float *out, float angle, float radius);           // 0x00424360
float Transcendental8F1C0C(double a, double b);                          // 0x008F1C0C
void PostCameraQuad00405D10(int mode, void *renderer, const float *quad); // 0x00405D10
float Fn8F1BE8(float v);                                                 // 0x008F1BE8
float SqrtImpl(float v);                                                // 0x008F1C06

// 3x4 rotation matrices (twelve floats written, ret 4).
void Mat3x4RotationX(float *m, float angle);                             // 0x00898D80
void Mat3x4RotationY(float *m, float angle);                             // 0x00898E30
void Mat3x4RotationZ(float *m, float angle);                             // 0x00898EE0

// 4x4 product with each column read as (y, x, z, w).
void Mat4ProductSwappedXY(float *out, int32_t offset, const float *a,
                          const float *b);                              // 0x00899460

// Virtual call through a byte-offset vtable slot with one argument.
typedef void (*VSlot1)(void *self, const void *arg);
inline void VCall1(void *object, int byteOffset, const void *arg)
{
    VSlot1 fn = reinterpret_cast<VSlot1>(
        (*static_cast<void ***>(object))[byteOffset / 4]);
    fn(object, arg);
}

} // namespace mkdx
