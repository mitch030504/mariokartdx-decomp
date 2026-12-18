// vfx5_005D_quad.cpp - B14-fx continuation 5, group `vfx`.
// Quad-triplet helper instances reconstructed from lift/<VA>.c.
#include "mkdx/fx/vfx5_quad.h"
namespace mkdx::fx {
// ---------------------------------------------------------------------------
// 004D3980 vfx_billboard_quad_lerp_004D3980   [reconstructed]
// Quad-triplet lerp helper. Register ABI: EAX = object 4x4 matrix (rows at
// +0x00/+0x10/+0x20/+0x30); stack args: [ebp+8] = vec3 accumulator,
// [ebp+0xC] = quad record, [ebp+0x10] = emitter matrix, [ebp+0x14] =
// particle instance. The particle block is contiguous from B: basis vec4 at
// B..B+0xC and position vec3 at B+0x10..B+0x18; this instance uses
// B = 0x64 and the sub-object pointer at 0xC4.
// p = object * basis + emitter->pos + rec->delta (w = 1); the record normal
// is put through the transpose of the object matrix; the plane distance is
// initialised on first use (0.0 test, NaN-safe); then two prepare calls fill
// a local frame and, when they succeed, the record normal is rescaled by the
// data constant g when the plane distance is negative, projected on the
// frame, and accumulated into rec->delta while the particle position is
// integrated along the normal. Finally rec->delta is added to the vec3
// accumulator.
// @lift 004D3980
// @this eax
// @class VfxMatrix4
// @branches 6
// @indirect 0
// @extra 0xA4 0xA8 0xAC 0xB0
void vfx_billboard_quad_lerp_004D3980(VfxMatrix4 *object, float *out, VfxQuadRecord *rec,
           VfxQuadEmitter *emitter, VfxParticle *part)
{
    float *m = object->m;                                    // EAX
    uint8_t *pb = reinterpret_cast<uint8_t *>(part);
    float *basis = reinterpret_cast<float *>(pb + 0x64);    // B
    float *position = basis + 4;                              // B+0x10

    if (emitter->field_40 != 0)                               // +0x40
        return;

    float v0 = basis[0], v1 = basis[1], v2 = basis[2], v3 = basis[3];
    float p0 = m[0] * v0 + m[4] * v1 + m[8] * v2 + m[12] * v3;
    float p1 = m[1] * v0 + m[5] * v1 + m[9] * v2 + m[13] * v3;
    float p2 = m[2] * v0 + m[6] * v1 + m[10] * v2 + m[14] * v3;
    float p3 = 1.0f;                                         // [ebp-8]
    (void)p3;

    p0 += emitter->pos_00;                                   // +0x00
    p1 += emitter->pos_04;                                   // +0x04
    p2 += emitter->pos_08;                                   // +0x08

    p0 += rec->delta_68;                                     // +0x68
    p1 += rec->delta_6C;                                     // +0x6C
    p2 += rec->delta_70;                                     // +0x70

    float n0 = rec->axis_30 * m[0] + rec->axis_34 * m[4] +
               rec->axis_38 * m[8] + rec->axis_3C * m[12];
    float n1 = rec->axis_30 * m[1] + rec->axis_34 * m[5] +
               rec->axis_38 * m[9] + rec->axis_3C * m[13];
    float n2 = rec->axis_30 * m[2] + rec->axis_34 * m[6] +
               rec->axis_38 * m[10] + rec->axis_3C * m[14];

    if (rec->plane_64 == 0.0f)                                // +0x64
        rec->plane_64 = rec->normal_10 * p0 + rec->normal_14 * p1 +
                        rec->normal_18 * p2;

    uint8_t owner = guest::fpu_leaf_004BEA30(pb + 0xC4);   // +0xC4 this
    if (owner != 0)
        return;

    // Two prepare helpers share one local frame (ebp-0x44..ebp-0x14):
    // the first runs when the owner test was false, the second only when the
    // first returned 0.  EDX = &p0 in both; register args are noted.
    float q[4] = {n0, n1, n2, 1.0f};                         // ebp-0x24..-0x18
    float frame[0x10];                                       // ebp-0x44..-0x08
    float *frame_44 = frame;                                 // ebp-0x44
    float *frame_34 = frame + 4;                              // ebp-0x34

    uint8_t ok = guest::vec3_lerp_004BF540(
        frame_44, frame_34, rec->scale_50, q, &p0);           // +0x50 scale

    bool run_math = true;
    if (ok == 0) {
        uint8_t ok2 = guest::vec3_copy_004BF680(
            frame_44, frame_34, &p0, &rec->normal_10, pb + 0xC4);
        if (ok2 == 0)
            run_math = false;
        else
            part = reinterpret_cast<VfxParticle *>(emitter);  // [ebp+0x14] reload
    }

    if (run_math) {
        // The normal (loaded into the frame slots) is rescaled by g only
        // when 0 > plane distance, then dotted with frame_34.
        double g = *reinterpret_cast<double *>(&g_A17868);
        double h = *reinterpret_cast<double *>(&g_A17E20);
        float s0 = rec->normal_10, s1 = rec->normal_14, s2 = rec->normal_18;
        if (rec->plane_64 < 0.0f) {
            s0 *= g;
            s1 *= g;
            s2 *= g;
        }
        float proj = (frame_34[0] * s0 + frame_34[1] * s1 +
                      frame_34[2] * s2) * h;

        rec->delta_68 += proj * s0;                           // +0x68
        rec->delta_6C += proj * s1;                           // +0x6C
        rec->delta_70 += proj * s2;                           // +0x70

        float t = (position[0] * s0 + position[1] * s1 +
                   position[2] * s2) * g;
        float e0 = emitter->field_A4 + 1.0f;                  // +0xA4
        float e1 = emitter->field_A8 + 1.0f;                  // +0xA8
        float e2 = 1.0f + emitter->field_AC;                  // +0xAC

        position[0] += s0 * e0 * t;                           // B+0x10
        position[1] += s1 * e1 * t;                           // B+0x14
        position[2] += s2 * e2 * t;                           // B+0x18
    }

    out[0] += rec->delta_68;                                  // [ebp+8]
    out[1] += rec->delta_6C;
    out[2] += rec->delta_70;
}
// ---------------------------------------------------------------------------
// 005127F0 vfx_billboard_quad_lerp_005127F0   [reconstructed]
// Quad-triplet lerp helper. Register ABI: EAX = object 4x4 matrix (rows at
// +0x00/+0x10/+0x20/+0x30); stack args: [ebp+8] = vec3 accumulator,
// [ebp+0xC] = quad record, [ebp+0x10] = emitter matrix, [ebp+0x14] =
// particle instance. The particle block is contiguous from B: basis vec4 at
// B..B+0xC and position vec3 at B+0x10..B+0x18; this instance uses
// B = 0x78 and the sub-object pointer at 0xD8.
// p = object * basis + emitter->pos + rec->delta (w = 1); the record normal
// is put through the transpose of the object matrix; the plane distance is
// initialised on first use (0.0 test, NaN-safe); then two prepare calls fill
// a local frame and, when they succeed, the record normal is rescaled by the
// data constant g when the plane distance is negative, projected on the
// frame, and accumulated into rec->delta while the particle position is
// integrated along the normal. Finally rec->delta is added to the vec3
// accumulator.
// @lift 005127F0
// @this eax
// @class VfxMatrix4
// @branches 6
// @indirect 0
// @extra 0xA4 0xA8 0xAC 0xB0
void vfx_billboard_quad_lerp_005127F0(VfxMatrix4 *object, float *out, VfxQuadRecord *rec,
           VfxQuadEmitter *emitter, VfxParticle *part)
{
    float *m = object->m;                                    // EAX
    uint8_t *pb = reinterpret_cast<uint8_t *>(part);
    float *basis = reinterpret_cast<float *>(pb + 0x78);    // B
    float *position = basis + 4;                              // B+0x10

    if (emitter->field_40 != 0)                               // +0x40
        return;

    float v0 = basis[0], v1 = basis[1], v2 = basis[2], v3 = basis[3];
    float p0 = m[0] * v0 + m[4] * v1 + m[8] * v2 + m[12] * v3;
    float p1 = m[1] * v0 + m[5] * v1 + m[9] * v2 + m[13] * v3;
    float p2 = m[2] * v0 + m[6] * v1 + m[10] * v2 + m[14] * v3;
    float p3 = 1.0f;                                         // [ebp-8]
    (void)p3;

    p0 += emitter->pos_00;                                   // +0x00
    p1 += emitter->pos_04;                                   // +0x04
    p2 += emitter->pos_08;                                   // +0x08

    p0 += rec->delta_68;                                     // +0x68
    p1 += rec->delta_6C;                                     // +0x6C
    p2 += rec->delta_70;                                     // +0x70

    float n0 = rec->axis_30 * m[0] + rec->axis_34 * m[4] +
               rec->axis_38 * m[8] + rec->axis_3C * m[12];
    float n1 = rec->axis_30 * m[1] + rec->axis_34 * m[5] +
               rec->axis_38 * m[9] + rec->axis_3C * m[13];
    float n2 = rec->axis_30 * m[2] + rec->axis_34 * m[6] +
               rec->axis_38 * m[10] + rec->axis_3C * m[14];

    if (rec->plane_64 == 0.0f)                                // +0x64
        rec->plane_64 = rec->normal_10 * p0 + rec->normal_14 * p1 +
                        rec->normal_18 * p2;

    uint8_t owner = guest::fpu_leaf_004BEA30(pb + 0xD8);   // +0xD8 this
    if (owner != 0)
        return;

    // Two prepare helpers share one local frame (ebp-0x44..ebp-0x14):
    // the first runs when the owner test was false, the second only when the
    // first returned 0.  EDX = &p0 in both; register args are noted.
    float q[4] = {n0, n1, n2, 1.0f};                         // ebp-0x24..-0x18
    float frame[0x10];                                       // ebp-0x44..-0x08
    float *frame_44 = frame;                                 // ebp-0x44
    float *frame_34 = frame + 4;                              // ebp-0x34

    uint8_t ok = guest::vec3_lerp_004BF540(
        frame_44, frame_34, rec->scale_50, q, &p0);           // +0x50 scale

    bool run_math = true;
    if (ok == 0) {
        uint8_t ok2 = guest::vec3_copy_004BF680(
            frame_44, frame_34, &p0, &rec->normal_10, pb + 0xD8);
        if (ok2 == 0)
            run_math = false;
        else
            part = reinterpret_cast<VfxParticle *>(emitter);  // [ebp+0x14] reload
    }

    if (run_math) {
        // The normal (loaded into the frame slots) is rescaled by g only
        // when 0 > plane distance, then dotted with frame_34.
        double g = *reinterpret_cast<double *>(&g_A17868);
        double h = *reinterpret_cast<double *>(&g_A17E20);
        float s0 = rec->normal_10, s1 = rec->normal_14, s2 = rec->normal_18;
        if (rec->plane_64 < 0.0f) {
            s0 *= g;
            s1 *= g;
            s2 *= g;
        }
        float proj = (frame_34[0] * s0 + frame_34[1] * s1 +
                      frame_34[2] * s2) * h;

        rec->delta_68 += proj * s0;                           // +0x68
        rec->delta_6C += proj * s1;                           // +0x6C
        rec->delta_70 += proj * s2;                           // +0x70

        float t = (position[0] * s0 + position[1] * s1 +
                   position[2] * s2) * g;
        float e0 = emitter->field_A4 + 1.0f;                  // +0xA4
        float e1 = emitter->field_A8 + 1.0f;                  // +0xA8
        float e2 = 1.0f + emitter->field_AC;                  // +0xAC

        position[0] += s0 * e0 * t;                           // B+0x10
        position[1] += s1 * e1 * t;                           // B+0x14
        position[2] += s2 * e2 * t;                           // B+0x18
    }

    out[0] += rec->delta_68;                                  // [ebp+8]
    out[1] += rec->delta_6C;
    out[2] += rec->delta_70;
}
// ---------------------------------------------------------------------------
// 005DBCD0 vfx_billboard_quad_lerp_005DBCD0   [reconstructed]
// Quad-triplet lerp helper. Register ABI: EAX = object 4x4 matrix (rows at
// +0x00/+0x10/+0x20/+0x30); stack args: [ebp+8] = vec3 accumulator,
// [ebp+0xC] = quad record, [ebp+0x10] = emitter matrix, [ebp+0x14] =
// particle instance. The particle block is contiguous from B: basis vec4 at
// B..B+0xC and position vec3 at B+0x10..B+0x18; this instance uses
// B = 0x88 and the sub-object pointer at 0x1AC.
// p = object * basis + emitter->pos + rec->delta (w = 1); the record normal
// is put through the transpose of the object matrix; the plane distance is
// initialised on first use (0.0 test, NaN-safe); then two prepare calls fill
// a local frame and, when they succeed, the record normal is rescaled by the
// data constant g when the plane distance is negative, projected on the
// frame, and accumulated into rec->delta while the particle position is
// integrated along the normal. Finally rec->delta is added to the vec3
// accumulator.
// @lift 005DBCD0
// @this eax
// @class VfxMatrix4
// @branches 6
// @indirect 0
// @extra 0xA4 0xA8 0xAC 0xB0
void vfx_billboard_quad_lerp_005DBCD0(VfxMatrix4 *object, float *out, VfxQuadRecord *rec,
           VfxQuadEmitter *emitter, VfxParticle *part)
{
    float *m = object->m;                                    // EAX
    uint8_t *pb = reinterpret_cast<uint8_t *>(part);
    float *basis = reinterpret_cast<float *>(pb + 0x88);    // B
    float *position = basis + 4;                              // B+0x10

    if (emitter->field_40 != 0)                               // +0x40
        return;

    float v0 = basis[0], v1 = basis[1], v2 = basis[2], v3 = basis[3];
    float p0 = m[0] * v0 + m[4] * v1 + m[8] * v2 + m[12] * v3;
    float p1 = m[1] * v0 + m[5] * v1 + m[9] * v2 + m[13] * v3;
    float p2 = m[2] * v0 + m[6] * v1 + m[10] * v2 + m[14] * v3;
    float p3 = 1.0f;                                         // [ebp-8]
    (void)p3;

    p0 += emitter->pos_00;                                   // +0x00
    p1 += emitter->pos_04;                                   // +0x04
    p2 += emitter->pos_08;                                   // +0x08

    p0 += rec->delta_68;                                     // +0x68
    p1 += rec->delta_6C;                                     // +0x6C
    p2 += rec->delta_70;                                     // +0x70

    float n0 = rec->axis_30 * m[0] + rec->axis_34 * m[4] +
               rec->axis_38 * m[8] + rec->axis_3C * m[12];
    float n1 = rec->axis_30 * m[1] + rec->axis_34 * m[5] +
               rec->axis_38 * m[9] + rec->axis_3C * m[13];
    float n2 = rec->axis_30 * m[2] + rec->axis_34 * m[6] +
               rec->axis_38 * m[10] + rec->axis_3C * m[14];

    if (rec->plane_64 == 0.0f)                                // +0x64
        rec->plane_64 = rec->normal_10 * p0 + rec->normal_14 * p1 +
                        rec->normal_18 * p2;

    uint8_t owner = guest::fpu_leaf_004BEA30(pb + 0x1AC);   // +0x1AC this
    if (owner != 0)
        return;

    // Two prepare helpers share one local frame (ebp-0x44..ebp-0x14):
    // the first runs when the owner test was false, the second only when the
    // first returned 0.  EDX = &p0 in both; register args are noted.
    float q[4] = {n0, n1, n2, 1.0f};                         // ebp-0x24..-0x18
    float frame[0x10];                                       // ebp-0x44..-0x08
    float *frame_44 = frame;                                 // ebp-0x44
    float *frame_34 = frame + 4;                              // ebp-0x34

    uint8_t ok = guest::vec3_lerp_004BF540(
        frame_44, frame_34, rec->scale_50, q, &p0);           // +0x50 scale

    bool run_math = true;
    if (ok == 0) {
        uint8_t ok2 = guest::vec3_copy_004BF680(
            frame_44, frame_34, &p0, &rec->normal_10, pb + 0x1AC);
        if (ok2 == 0)
            run_math = false;
        else
            part = reinterpret_cast<VfxParticle *>(emitter);  // [ebp+0x14] reload
    }

    if (run_math) {
        // The normal (loaded into the frame slots) is rescaled by g only
        // when 0 > plane distance, then dotted with frame_34.
        double g = *reinterpret_cast<double *>(&g_A17868);
        double h = *reinterpret_cast<double *>(&g_A17E20);
        float s0 = rec->normal_10, s1 = rec->normal_14, s2 = rec->normal_18;
        if (rec->plane_64 < 0.0f) {
            s0 *= g;
            s1 *= g;
            s2 *= g;
        }
        float proj = (frame_34[0] * s0 + frame_34[1] * s1 +
                      frame_34[2] * s2) * h;

        rec->delta_68 += proj * s0;                           // +0x68
        rec->delta_6C += proj * s1;                           // +0x6C
        rec->delta_70 += proj * s2;                           // +0x70

        float t = (position[0] * s0 + position[1] * s1 +
                   position[2] * s2) * g;
        float e0 = emitter->field_A4 + 1.0f;                  // +0xA4
        float e1 = emitter->field_A8 + 1.0f;                  // +0xA8
        float e2 = 1.0f + emitter->field_AC;                  // +0xAC

        position[0] += s0 * e0 * t;                           // B+0x10
        position[1] += s1 * e1 * t;                           // B+0x14
        position[2] += s2 * e2 * t;                           // B+0x18
    }

    out[0] += rec->delta_68;                                  // [ebp+8]
    out[1] += rec->delta_6C;
    out[2] += rec->delta_70;
}
// ---------------------------------------------------------------------------
// 005DC8F0 vfx_billboard_quad_lerp_005DC8F0   [reconstructed]
// Quad-triplet lerp helper. Register ABI: EAX = object 4x4 matrix (rows at
// +0x00/+0x10/+0x20/+0x30); stack args: [ebp+8] = vec3 accumulator,
// [ebp+0xC] = quad record, [ebp+0x10] = emitter matrix, [ebp+0x14] =
// particle instance. The particle block is contiguous from B: basis vec4 at
// B..B+0xC and position vec3 at B+0x10..B+0x18; this instance uses
// B = 0x88 and the sub-object pointer at 0x12C.
// p = object * basis + emitter->pos + rec->delta (w = 1); the record normal
// is put through the transpose of the object matrix; the plane distance is
// initialised on first use (0.0 test, NaN-safe); then two prepare calls fill
// a local frame and, when they succeed, the record normal is rescaled by the
// data constant g when the plane distance is negative, projected on the
// frame, and accumulated into rec->delta while the particle position is
// integrated along the normal. Finally rec->delta is added to the vec3
// accumulator.
// @lift 005DC8F0
// @this eax
// @class VfxMatrix4
// @branches 6
// @indirect 0
// @extra 0xA4 0xA8 0xAC 0xB0
void vfx_billboard_quad_lerp_005DC8F0(VfxMatrix4 *object, float *out, VfxQuadRecord *rec,
           VfxQuadEmitter *emitter, VfxParticle *part)
{
    float *m = object->m;                                    // EAX
    uint8_t *pb = reinterpret_cast<uint8_t *>(part);
    float *basis = reinterpret_cast<float *>(pb + 0x88);    // B
    float *position = basis + 4;                              // B+0x10

    if (emitter->field_40 != 0)                               // +0x40
        return;

    float v0 = basis[0], v1 = basis[1], v2 = basis[2], v3 = basis[3];
    float p0 = m[0] * v0 + m[4] * v1 + m[8] * v2 + m[12] * v3;
    float p1 = m[1] * v0 + m[5] * v1 + m[9] * v2 + m[13] * v3;
    float p2 = m[2] * v0 + m[6] * v1 + m[10] * v2 + m[14] * v3;
    float p3 = 1.0f;                                         // [ebp-8]
    (void)p3;

    p0 += emitter->pos_00;                                   // +0x00
    p1 += emitter->pos_04;                                   // +0x04
    p2 += emitter->pos_08;                                   // +0x08

    p0 += rec->delta_68;                                     // +0x68
    p1 += rec->delta_6C;                                     // +0x6C
    p2 += rec->delta_70;                                     // +0x70

    float n0 = rec->axis_30 * m[0] + rec->axis_34 * m[4] +
               rec->axis_38 * m[8] + rec->axis_3C * m[12];
    float n1 = rec->axis_30 * m[1] + rec->axis_34 * m[5] +
               rec->axis_38 * m[9] + rec->axis_3C * m[13];
    float n2 = rec->axis_30 * m[2] + rec->axis_34 * m[6] +
               rec->axis_38 * m[10] + rec->axis_3C * m[14];

    if (rec->plane_64 == 0.0f)                                // +0x64
        rec->plane_64 = rec->normal_10 * p0 + rec->normal_14 * p1 +
                        rec->normal_18 * p2;

    uint8_t owner = guest::fpu_leaf_004BEA30(pb + 0x12C);   // +0x12C this
    if (owner != 0)
        return;

    // Two prepare helpers share one local frame (ebp-0x44..ebp-0x14):
    // the first runs when the owner test was false, the second only when the
    // first returned 0.  EDX = &p0 in both; register args are noted.
    float q[4] = {n0, n1, n2, 1.0f};                         // ebp-0x24..-0x18
    float frame[0x10];                                       // ebp-0x44..-0x08
    float *frame_44 = frame;                                 // ebp-0x44
    float *frame_34 = frame + 4;                              // ebp-0x34

    uint8_t ok = guest::vec3_lerp_004BF540(
        frame_44, frame_34, rec->scale_50, q, &p0);           // +0x50 scale

    bool run_math = true;
    if (ok == 0) {
        uint8_t ok2 = guest::vec3_copy_004BF680(
            frame_44, frame_34, &p0, &rec->normal_10, pb + 0x12C);
        if (ok2 == 0)
            run_math = false;
        else
            part = reinterpret_cast<VfxParticle *>(emitter);  // [ebp+0x14] reload
    }

    if (run_math) {
        // The normal (loaded into the frame slots) is rescaled by g only
        // when 0 > plane distance, then dotted with frame_34.
        double g = *reinterpret_cast<double *>(&g_A17868);
        double h = *reinterpret_cast<double *>(&g_A17E20);
        float s0 = rec->normal_10, s1 = rec->normal_14, s2 = rec->normal_18;
        if (rec->plane_64 < 0.0f) {
            s0 *= g;
            s1 *= g;
            s2 *= g;
        }
        float proj = (frame_34[0] * s0 + frame_34[1] * s1 +
                      frame_34[2] * s2) * h;

        rec->delta_68 += proj * s0;                           // +0x68
        rec->delta_6C += proj * s1;                           // +0x6C
        rec->delta_70 += proj * s2;                           // +0x70

        float t = (position[0] * s0 + position[1] * s1 +
                   position[2] * s2) * g;
        float e0 = emitter->field_A4 + 1.0f;                  // +0xA4
        float e1 = emitter->field_A8 + 1.0f;                  // +0xA8
        float e2 = 1.0f + emitter->field_AC;                  // +0xAC

        position[0] += s0 * e0 * t;                           // B+0x10
        position[1] += s1 * e1 * t;                           // B+0x14
        position[2] += s2 * e2 * t;                           // B+0x18
    }

    out[0] += rec->delta_68;                                  // [ebp+8]
    out[1] += rec->delta_6C;
    out[2] += rec->delta_70;
}
// ---------------------------------------------------------------------------
// 005DD510 vfx_billboard_quad_lerp_005DD510   [reconstructed]
// Quad-triplet lerp helper. Register ABI: EAX = object 4x4 matrix (rows at
// +0x00/+0x10/+0x20/+0x30); stack args: [ebp+8] = vec3 accumulator,
// [ebp+0xC] = quad record, [ebp+0x10] = emitter matrix, [ebp+0x14] =
// particle instance. The particle block is contiguous from B: basis vec4 at
// B..B+0xC and position vec3 at B+0x10..B+0x18; this instance uses
// B = 0x40 and the sub-object pointer at 0xA4.
// p = object * basis + emitter->pos + rec->delta (w = 1); the record normal
// is put through the transpose of the object matrix; the plane distance is
// initialised on first use (0.0 test, NaN-safe); then two prepare calls fill
// a local frame and, when they succeed, the record normal is rescaled by the
// data constant g when the plane distance is negative, projected on the
// frame, and accumulated into rec->delta while the particle position is
// integrated along the normal. Finally rec->delta is added to the vec3
// accumulator.
// @lift 005DD510
// @this eax
// @class VfxMatrix4
// @branches 6
// @indirect 0
// @extra 0xA4 0xA8 0xAC 0xB0
void vfx_billboard_quad_lerp_005DD510(VfxMatrix4 *object, float *out, VfxQuadRecord *rec,
           VfxQuadEmitter *emitter, VfxParticle *part)
{
    float *m = object->m;                                    // EAX
    uint8_t *pb = reinterpret_cast<uint8_t *>(part);
    float *basis = reinterpret_cast<float *>(pb + 0x40);    // B
    float *position = basis + 4;                              // B+0x10

    if (emitter->field_40 != 0)                               // +0x40
        return;

    float v0 = basis[0], v1 = basis[1], v2 = basis[2], v3 = basis[3];
    float p0 = m[0] * v0 + m[4] * v1 + m[8] * v2 + m[12] * v3;
    float p1 = m[1] * v0 + m[5] * v1 + m[9] * v2 + m[13] * v3;
    float p2 = m[2] * v0 + m[6] * v1 + m[10] * v2 + m[14] * v3;
    float p3 = 1.0f;                                         // [ebp-8]
    (void)p3;

    p0 += emitter->pos_00;                                   // +0x00
    p1 += emitter->pos_04;                                   // +0x04
    p2 += emitter->pos_08;                                   // +0x08

    p0 += rec->delta_68;                                     // +0x68
    p1 += rec->delta_6C;                                     // +0x6C
    p2 += rec->delta_70;                                     // +0x70

    float n0 = rec->axis_30 * m[0] + rec->axis_34 * m[4] +
               rec->axis_38 * m[8] + rec->axis_3C * m[12];
    float n1 = rec->axis_30 * m[1] + rec->axis_34 * m[5] +
               rec->axis_38 * m[9] + rec->axis_3C * m[13];
    float n2 = rec->axis_30 * m[2] + rec->axis_34 * m[6] +
               rec->axis_38 * m[10] + rec->axis_3C * m[14];

    if (rec->plane_64 == 0.0f)                                // +0x64
        rec->plane_64 = rec->normal_10 * p0 + rec->normal_14 * p1 +
                        rec->normal_18 * p2;

    uint8_t owner = guest::fpu_leaf_004BEA30(pb + 0xA4);   // +0xA4 this
    if (owner != 0)
        return;

    // Two prepare helpers share one local frame (ebp-0x44..ebp-0x14):
    // the first runs when the owner test was false, the second only when the
    // first returned 0.  EDX = &p0 in both; register args are noted.
    float q[4] = {n0, n1, n2, 1.0f};                         // ebp-0x24..-0x18
    float frame[0x10];                                       // ebp-0x44..-0x08
    float *frame_44 = frame;                                 // ebp-0x44
    float *frame_34 = frame + 4;                              // ebp-0x34

    uint8_t ok = guest::vec3_lerp_004BF540(
        frame_44, frame_34, rec->scale_50, q, &p0);           // +0x50 scale

    bool run_math = true;
    if (ok == 0) {
        uint8_t ok2 = guest::vec3_copy_004BF680(
            frame_44, frame_34, &p0, &rec->normal_10, pb + 0xA4);
        if (ok2 == 0)
            run_math = false;
        else
            part = reinterpret_cast<VfxParticle *>(emitter);  // [ebp+0x14] reload
    }

    if (run_math) {
        // The normal (loaded into the frame slots) is rescaled by g only
        // when 0 > plane distance, then dotted with frame_34.
        double g = *reinterpret_cast<double *>(&g_A17868);
        double h = *reinterpret_cast<double *>(&g_A17E20);
        float s0 = rec->normal_10, s1 = rec->normal_14, s2 = rec->normal_18;
        if (rec->plane_64 < 0.0f) {
            s0 *= g;
            s1 *= g;
            s2 *= g;
        }
        float proj = (frame_34[0] * s0 + frame_34[1] * s1 +
                      frame_34[2] * s2) * h;

        rec->delta_68 += proj * s0;                           // +0x68
        rec->delta_6C += proj * s1;                           // +0x6C
        rec->delta_70 += proj * s2;                           // +0x70

        float t = (position[0] * s0 + position[1] * s1 +
                   position[2] * s2) * g;
        float e0 = emitter->field_A4 + 1.0f;                  // +0xA4
        float e1 = emitter->field_A8 + 1.0f;                  // +0xA8
        float e2 = 1.0f + emitter->field_AC;                  // +0xAC

        position[0] += s0 * e0 * t;                           // B+0x10
        position[1] += s1 * e1 * t;                           // B+0x14
        position[2] += s2 * e2 * t;                           // B+0x18
    }

    out[0] += rec->delta_68;                                  // [ebp+8]
    out[1] += rec->delta_6C;
    out[2] += rec->delta_70;
}
// ---------------------------------------------------------------------------
// 005DE070 vfx_billboard_quad_lerp_005DE070   [reconstructed]
// Quad-triplet lerp helper. Register ABI: EAX = object 4x4 matrix (rows at
// +0x00/+0x10/+0x20/+0x30); stack args: [ebp+8] = vec3 accumulator,
// [ebp+0xC] = quad record, [ebp+0x10] = emitter matrix, [ebp+0x14] =
// particle instance. The particle block is contiguous from B: basis vec4 at
// B..B+0xC and position vec3 at B+0x10..B+0x18; this instance uses
// B = 0x88 and the sub-object pointer at 0xFC.
// p = object * basis + emitter->pos + rec->delta (w = 1); the record normal
// is put through the transpose of the object matrix; the plane distance is
// initialised on first use (0.0 test, NaN-safe); then two prepare calls fill
// a local frame and, when they succeed, the record normal is rescaled by the
// data constant g when the plane distance is negative, projected on the
// frame, and accumulated into rec->delta while the particle position is
// integrated along the normal. Finally rec->delta is added to the vec3
// accumulator.
// @lift 005DE070
// @this eax
// @class VfxMatrix4
// @branches 6
// @indirect 0
// @extra 0xA4 0xA8 0xAC 0xB0
void vfx_billboard_quad_lerp_005DE070(VfxMatrix4 *object, float *out, VfxQuadRecord *rec,
           VfxQuadEmitter *emitter, VfxParticle *part)
{
    float *m = object->m;                                    // EAX
    uint8_t *pb = reinterpret_cast<uint8_t *>(part);
    float *basis = reinterpret_cast<float *>(pb + 0x88);    // B
    float *position = basis + 4;                              // B+0x10

    if (emitter->field_40 != 0)                               // +0x40
        return;

    float v0 = basis[0], v1 = basis[1], v2 = basis[2], v3 = basis[3];
    float p0 = m[0] * v0 + m[4] * v1 + m[8] * v2 + m[12] * v3;
    float p1 = m[1] * v0 + m[5] * v1 + m[9] * v2 + m[13] * v3;
    float p2 = m[2] * v0 + m[6] * v1 + m[10] * v2 + m[14] * v3;
    float p3 = 1.0f;                                         // [ebp-8]
    (void)p3;

    p0 += emitter->pos_00;                                   // +0x00
    p1 += emitter->pos_04;                                   // +0x04
    p2 += emitter->pos_08;                                   // +0x08

    p0 += rec->delta_68;                                     // +0x68
    p1 += rec->delta_6C;                                     // +0x6C
    p2 += rec->delta_70;                                     // +0x70

    float n0 = rec->axis_30 * m[0] + rec->axis_34 * m[4] +
               rec->axis_38 * m[8] + rec->axis_3C * m[12];
    float n1 = rec->axis_30 * m[1] + rec->axis_34 * m[5] +
               rec->axis_38 * m[9] + rec->axis_3C * m[13];
    float n2 = rec->axis_30 * m[2] + rec->axis_34 * m[6] +
               rec->axis_38 * m[10] + rec->axis_3C * m[14];

    if (rec->plane_64 == 0.0f)                                // +0x64
        rec->plane_64 = rec->normal_10 * p0 + rec->normal_14 * p1 +
                        rec->normal_18 * p2;

    uint8_t owner = guest::fpu_leaf_004BEA30(pb + 0xFC);   // +0xFC this
    if (owner != 0)
        return;

    // Two prepare helpers share one local frame (ebp-0x44..ebp-0x14):
    // the first runs when the owner test was false, the second only when the
    // first returned 0.  EDX = &p0 in both; register args are noted.
    float q[4] = {n0, n1, n2, 1.0f};                         // ebp-0x24..-0x18
    float frame[0x10];                                       // ebp-0x44..-0x08
    float *frame_44 = frame;                                 // ebp-0x44
    float *frame_34 = frame + 4;                              // ebp-0x34

    uint8_t ok = guest::vec3_lerp_004BF540(
        frame_44, frame_34, rec->scale_50, q, &p0);           // +0x50 scale

    bool run_math = true;
    if (ok == 0) {
        uint8_t ok2 = guest::vec3_copy_004BF680(
            frame_44, frame_34, &p0, &rec->normal_10, pb + 0xFC);
        if (ok2 == 0)
            run_math = false;
        else
            part = reinterpret_cast<VfxParticle *>(emitter);  // [ebp+0x14] reload
    }

    if (run_math) {
        // The normal (loaded into the frame slots) is rescaled by g only
        // when 0 > plane distance, then dotted with frame_34.
        double g = *reinterpret_cast<double *>(&g_A17868);
        double h = *reinterpret_cast<double *>(&g_A17E20);
        float s0 = rec->normal_10, s1 = rec->normal_14, s2 = rec->normal_18;
        if (rec->plane_64 < 0.0f) {
            s0 *= g;
            s1 *= g;
            s2 *= g;
        }
        float proj = (frame_34[0] * s0 + frame_34[1] * s1 +
                      frame_34[2] * s2) * h;

        rec->delta_68 += proj * s0;                           // +0x68
        rec->delta_6C += proj * s1;                           // +0x6C
        rec->delta_70 += proj * s2;                           // +0x70

        float t = (position[0] * s0 + position[1] * s1 +
                   position[2] * s2) * g;
        float e0 = emitter->field_A4 + 1.0f;                  // +0xA4
        float e1 = emitter->field_A8 + 1.0f;                  // +0xA8
        float e2 = 1.0f + emitter->field_AC;                  // +0xAC

        position[0] += s0 * e0 * t;                           // B+0x10
        position[1] += s1 * e1 * t;                           // B+0x14
        position[2] += s2 * e2 * t;                           // B+0x18
    }

    out[0] += rec->delta_68;                                  // [ebp+8]
    out[1] += rec->delta_6C;
    out[2] += rec->delta_70;
}
// ---------------------------------------------------------------------------
// 005DEBB0 vfx_billboard_quad_lerp_005DEBB0   [reconstructed]
// Quad-triplet lerp helper. Register ABI: EAX = object 4x4 matrix (rows at
// +0x00/+0x10/+0x20/+0x30); stack args: [ebp+8] = vec3 accumulator,
// [ebp+0xC] = quad record, [ebp+0x10] = emitter matrix, [ebp+0x14] =
// particle instance. The particle block is contiguous from B: basis vec4 at
// B..B+0xC and position vec3 at B+0x10..B+0x18; this instance uses
// B = 0x88 and the sub-object pointer at 0x13C.
// p = object * basis + emitter->pos + rec->delta (w = 1); the record normal
// is put through the transpose of the object matrix; the plane distance is
// initialised on first use (0.0 test, NaN-safe); then two prepare calls fill
// a local frame and, when they succeed, the record normal is rescaled by the
// data constant g when the plane distance is negative, projected on the
// frame, and accumulated into rec->delta while the particle position is
// integrated along the normal. Finally rec->delta is added to the vec3
// accumulator.
// @lift 005DEBB0
// @this eax
// @class VfxMatrix4
// @branches 6
// @indirect 0
// @extra 0xA4 0xA8 0xAC 0xB0
void vfx_billboard_quad_lerp_005DEBB0(VfxMatrix4 *object, float *out, VfxQuadRecord *rec,
           VfxQuadEmitter *emitter, VfxParticle *part)
{
    float *m = object->m;                                    // EAX
    uint8_t *pb = reinterpret_cast<uint8_t *>(part);
    float *basis = reinterpret_cast<float *>(pb + 0x88);    // B
    float *position = basis + 4;                              // B+0x10

    if (emitter->field_40 != 0)                               // +0x40
        return;

    float v0 = basis[0], v1 = basis[1], v2 = basis[2], v3 = basis[3];
    float p0 = m[0] * v0 + m[4] * v1 + m[8] * v2 + m[12] * v3;
    float p1 = m[1] * v0 + m[5] * v1 + m[9] * v2 + m[13] * v3;
    float p2 = m[2] * v0 + m[6] * v1 + m[10] * v2 + m[14] * v3;
    float p3 = 1.0f;                                         // [ebp-8]
    (void)p3;

    p0 += emitter->pos_00;                                   // +0x00
    p1 += emitter->pos_04;                                   // +0x04
    p2 += emitter->pos_08;                                   // +0x08

    p0 += rec->delta_68;                                     // +0x68
    p1 += rec->delta_6C;                                     // +0x6C
    p2 += rec->delta_70;                                     // +0x70

    float n0 = rec->axis_30 * m[0] + rec->axis_34 * m[4] +
               rec->axis_38 * m[8] + rec->axis_3C * m[12];
    float n1 = rec->axis_30 * m[1] + rec->axis_34 * m[5] +
               rec->axis_38 * m[9] + rec->axis_3C * m[13];
    float n2 = rec->axis_30 * m[2] + rec->axis_34 * m[6] +
               rec->axis_38 * m[10] + rec->axis_3C * m[14];

    if (rec->plane_64 == 0.0f)                                // +0x64
        rec->plane_64 = rec->normal_10 * p0 + rec->normal_14 * p1 +
                        rec->normal_18 * p2;

    uint8_t owner = guest::fpu_leaf_004BEA30(pb + 0x13C);   // +0x13C this
    if (owner != 0)
        return;

    // Two prepare helpers share one local frame (ebp-0x44..ebp-0x14):
    // the first runs when the owner test was false, the second only when the
    // first returned 0.  EDX = &p0 in both; register args are noted.
    float q[4] = {n0, n1, n2, 1.0f};                         // ebp-0x24..-0x18
    float frame[0x10];                                       // ebp-0x44..-0x08
    float *frame_44 = frame;                                 // ebp-0x44
    float *frame_34 = frame + 4;                              // ebp-0x34

    uint8_t ok = guest::vec3_lerp_004BF540(
        frame_44, frame_34, rec->scale_50, q, &p0);           // +0x50 scale

    bool run_math = true;
    if (ok == 0) {
        uint8_t ok2 = guest::vec3_copy_004BF680(
            frame_44, frame_34, &p0, &rec->normal_10, pb + 0x13C);
        if (ok2 == 0)
            run_math = false;
        else
            part = reinterpret_cast<VfxParticle *>(emitter);  // [ebp+0x14] reload
    }

    if (run_math) {
        // The normal (loaded into the frame slots) is rescaled by g only
        // when 0 > plane distance, then dotted with frame_34.
        double g = *reinterpret_cast<double *>(&g_A17868);
        double h = *reinterpret_cast<double *>(&g_A17E20);
        float s0 = rec->normal_10, s1 = rec->normal_14, s2 = rec->normal_18;
        if (rec->plane_64 < 0.0f) {
            s0 *= g;
            s1 *= g;
            s2 *= g;
        }
        float proj = (frame_34[0] * s0 + frame_34[1] * s1 +
                      frame_34[2] * s2) * h;

        rec->delta_68 += proj * s0;                           // +0x68
        rec->delta_6C += proj * s1;                           // +0x6C
        rec->delta_70 += proj * s2;                           // +0x70

        float t = (position[0] * s0 + position[1] * s1 +
                   position[2] * s2) * g;
        float e0 = emitter->field_A4 + 1.0f;                  // +0xA4
        float e1 = emitter->field_A8 + 1.0f;                  // +0xA8
        float e2 = 1.0f + emitter->field_AC;                  // +0xAC

        position[0] += s0 * e0 * t;                           // B+0x10
        position[1] += s1 * e1 * t;                           // B+0x14
        position[2] += s2 * e2 * t;                           // B+0x18
    }

    out[0] += rec->delta_68;                                  // [ebp+8]
    out[1] += rec->delta_6C;
    out[2] += rec->delta_70;
}
// ---------------------------------------------------------------------------
// 004D3CE0 vfx_billboard_quad_basis_004D3CE0   [reconstructed]
// Quad-triplet basis helper. Register ABI: EAX = object 4x4 matrix; stack
// args: [ebp+8] = vec3 accumulator, [ebp+0xC] = quad record,
// [ebp+0x10] = emitter matrix, [ebp+0x14] = particle instance. Particle
// block: basis vec4 at B, position vec3 at B+0x10; this instance uses
// B = 0x64, sub-object pointer 0xC4.
// p = object * basis + out + rec->delta; the record axis is put through the
// transpose of the object matrix; the plane distance is corrected from the
// difference vector when it is not positive. Then the owner test, two frame
// helpers (mat3_interpolate / render_object_helper) and the projection of
// the frame on the (conditionally rescaled) normal, which is accumulated
// into rec->delta while the particle position is integrated along it.
// @lift 004D3CE0
// @this eax
// @class VfxMatrix4
// @branches 6
// @indirect 0
// @extra 0x74 0x78 0x7C 0xA4 0xA8 0xAC 0xB0
void vfx_billboard_quad_basis_004D3CE0(VfxMatrix4 *object, float *out, VfxQuadRecord *rec,
           VfxQuadEmitter *emitter, VfxParticle *part)
{
    float *m = object->m;                                    // EAX
    uint8_t *pb = reinterpret_cast<uint8_t *>(part);
    float *basis = reinterpret_cast<float *>(pb + 0x64);    // B
    float *position = basis + 4;                              // B+0x10

    if (emitter->field_40 != 1)                               // +0x40
        return;

    float v0 = basis[0], v1 = basis[1], v2 = basis[2], v3 = basis[3];
    float p0 = m[0] * v0 + m[4] * v1 + m[8] * v2 + m[12] * v3;
    float p1 = m[1] * v0 + m[5] * v1 + m[9] * v2 + m[13] * v3;
    float p2 = m[2] * v0 + m[6] * v1 + m[10] * v2 + m[14] * v3;
    float p3 = 1.0f;                                         // [ebp-8]
    (void)p3;

    p0 += out[0];
    p1 += out[1];
    p2 += out[2];

    p0 += rec->delta_68;
    p1 += rec->delta_6C;
    p2 += rec->delta_70;

    float n0 = rec->axis_30 * m[0] + rec->axis_34 * m[4] +
               rec->axis_38 * m[8] + rec->axis_3C * m[12];
    float n1 = rec->axis_30 * m[1] + rec->axis_34 * m[5] +
               rec->axis_38 * m[9] + rec->axis_3C * m[13];
    float n2 = rec->axis_30 * m[2] + rec->axis_34 * m[6] +
               rec->axis_38 * m[10] + rec->axis_3C * m[14];

    // Plane correction runs unless the distance is positive (or NaN).
    if (!(rec->plane_64 > 0.0f)) {
        float a0 = n0 - p0;
        float a1 = n1 - p1;
        float a2 = n2 - p2;
        float s = rec->vec_20 + a1 * a1 + a2 * a2;          // +0x20
        rec->plane_64 = a0 * a0 - s * s;
    }

    uint8_t owner = guest::fpu_leaf_004BEA30(pb + 0xC4);
    if (owner != 0)
        return;

    float nrm[4] = {n0, n1, n2, 1.0f};                      // ebp-0x14
    float frame_24[4];                                     // ebp-0x24
    float frame_34[4];                                     // ebp-0x34
    float frame_44[4];                                     // ebp-0x44
    frame_34[0] = frame_34[1] = frame_34[2] = frame_34[3] = 0.0f;

    uint8_t ok = guest::vec3_basis_interpolate(
        nrm, frame_24, frame_34, frame_44, &rec->scale_50, &rec->axis_30);

    bool run_math = true;
    if (ok == 0) {
        uint8_t ok2 = guest::render_object_helper_004BF8A0(
            nrm, frame_24, frame_44, rec->axis_30, pb + 0xC4);
        if (ok2 == 0)
            run_math = false;
    }

    if (run_math) {
        double g = *reinterpret_cast<double *>(&g_A17868);
        double h = *reinterpret_cast<double *>(&g_A17E20);
        n0 = frame_44[0] - rec->axis_30;
        n1 = frame_44[1] - rec->axis_34;
        n2 = frame_44[2] - rec->axis_38;
        guest::vec3_normalize(nrm);                            // ecx = esi = nrm
        n0 = nrm[0];
        n1 = nrm[1];
        n2 = nrm[2];
        if (rec->plane_64 < 0.0f) {
            n0 *= g;
            n1 *= g;
            n2 *= g;
        }

        float proj = (frame_34[0] * n0 + frame_34[1] * n1 +
                      frame_34[2] * n2) * h;
        rec->delta_68 += proj * n0;
        rec->delta_6C += proj * n1;
        rec->delta_70 += proj * n2;

        float t = (position[0] * n0 + position[1] * n1 +
                   position[2] * n2) * g;
        float e0 = emitter->field_A4 + 1.0f;
        float e1 = emitter->field_A8 + 1.0f;
        float e2 = 1.0f + emitter->field_AC;
        position[0] += n0 * e0 * t;
        position[1] += n1 * e1 * t;
        position[2] += n2 * e2 * t;
    }

    out[0] += rec->delta_68;
    out[1] += rec->delta_6C;
    out[2] += rec->delta_70;
}
// ---------------------------------------------------------------------------
// 00512B80 vfx_billboard_quad_basis_00512B80   [reconstructed]
// Quad-triplet basis helper. Register ABI: EAX = object 4x4 matrix; stack
// args: [ebp+8] = vec3 accumulator, [ebp+0xC] = quad record,
// [ebp+0x10] = emitter matrix, [ebp+0x14] = particle instance. Particle
// block: basis vec4 at B, position vec3 at B+0x10; this instance uses
// B = 0x78, sub-object pointer 0xD8.
// p = object * basis + out + rec->delta; the record axis is put through the
// transpose of the object matrix; the plane distance is corrected from the
// difference vector when it is not positive. Then the owner test, two frame
// helpers (mat3_interpolate / render_object_helper) and the projection of
// the frame on the (conditionally rescaled) normal, which is accumulated
// into rec->delta while the particle position is integrated along it.
// @lift 00512B80
// @this eax
// @class VfxMatrix4
// @branches 6
// @indirect 0
// @extra 0x88 0x8C 0x90 0xA4 0xA8 0xAC 0xB0
void vfx_billboard_quad_basis_00512B80(VfxMatrix4 *object, float *out, VfxQuadRecord *rec,
           VfxQuadEmitter *emitter, VfxParticle *part)
{
    float *m = object->m;                                    // EAX
    uint8_t *pb = reinterpret_cast<uint8_t *>(part);
    float *basis = reinterpret_cast<float *>(pb + 0x78);    // B
    float *position = basis + 4;                              // B+0x10

    if (emitter->field_40 != 1)                               // +0x40
        return;

    float v0 = basis[0], v1 = basis[1], v2 = basis[2], v3 = basis[3];
    float p0 = m[0] * v0 + m[4] * v1 + m[8] * v2 + m[12] * v3;
    float p1 = m[1] * v0 + m[5] * v1 + m[9] * v2 + m[13] * v3;
    float p2 = m[2] * v0 + m[6] * v1 + m[10] * v2 + m[14] * v3;
    float p3 = 1.0f;                                         // [ebp-8]
    (void)p3;

    p0 += out[0];
    p1 += out[1];
    p2 += out[2];

    p0 += rec->delta_68;
    p1 += rec->delta_6C;
    p2 += rec->delta_70;

    float n0 = rec->axis_30 * m[0] + rec->axis_34 * m[4] +
               rec->axis_38 * m[8] + rec->axis_3C * m[12];
    float n1 = rec->axis_30 * m[1] + rec->axis_34 * m[5] +
               rec->axis_38 * m[9] + rec->axis_3C * m[13];
    float n2 = rec->axis_30 * m[2] + rec->axis_34 * m[6] +
               rec->axis_38 * m[10] + rec->axis_3C * m[14];

    // Plane correction runs unless the distance is positive (or NaN).
    if (!(rec->plane_64 > 0.0f)) {
        float a0 = n0 - p0;
        float a1 = n1 - p1;
        float a2 = n2 - p2;
        float s = rec->vec_20 + a1 * a1 + a2 * a2;          // +0x20
        rec->plane_64 = a0 * a0 - s * s;
    }

    uint8_t owner = guest::fpu_leaf_004BEA30(pb + 0xD8);
    if (owner != 0)
        return;

    float nrm[4] = {n0, n1, n2, 1.0f};                      // ebp-0x14
    float frame_24[4];                                     // ebp-0x24
    float frame_34[4];                                     // ebp-0x34
    float frame_44[4];                                     // ebp-0x44
    frame_34[0] = frame_34[1] = frame_34[2] = frame_34[3] = 0.0f;

    uint8_t ok = guest::vec3_basis_interpolate(
        nrm, frame_24, frame_34, frame_44, &rec->scale_50, &rec->axis_30);

    bool run_math = true;
    if (ok == 0) {
        uint8_t ok2 = guest::render_object_helper_004BF8A0(
            nrm, frame_24, frame_44, rec->axis_30, pb + 0xD8);
        if (ok2 == 0)
            run_math = false;
    }

    if (run_math) {
        double g = *reinterpret_cast<double *>(&g_A17868);
        double h = *reinterpret_cast<double *>(&g_A17E20);
        n0 = frame_44[0] - rec->axis_30;
        n1 = frame_44[1] - rec->axis_34;
        n2 = frame_44[2] - rec->axis_38;
        guest::vec3_normalize(nrm);                            // ecx = esi = nrm
        n0 = nrm[0];
        n1 = nrm[1];
        n2 = nrm[2];
        if (rec->plane_64 < 0.0f) {
            n0 *= g;
            n1 *= g;
            n2 *= g;
        }

        float proj = (frame_34[0] * n0 + frame_34[1] * n1 +
                      frame_34[2] * n2) * h;
        rec->delta_68 += proj * n0;
        rec->delta_6C += proj * n1;
        rec->delta_70 += proj * n2;

        float t = (position[0] * n0 + position[1] * n1 +
                   position[2] * n2) * g;
        float e0 = emitter->field_A4 + 1.0f;
        float e1 = emitter->field_A8 + 1.0f;
        float e2 = 1.0f + emitter->field_AC;
        position[0] += n0 * e0 * t;
        position[1] += n1 * e1 * t;
        position[2] += n2 * e2 * t;
    }

    out[0] += rec->delta_68;
    out[1] += rec->delta_6C;
    out[2] += rec->delta_70;
}
// ---------------------------------------------------------------------------
// 005DC070 vfx_billboard_quad_basis_005DC070   [reconstructed]
// Quad-triplet basis helper. Register ABI: EAX = object 4x4 matrix; stack
// args: [ebp+8] = vec3 accumulator, [ebp+0xC] = quad record,
// [ebp+0x10] = emitter matrix, [ebp+0x14] = particle instance. Particle
// block: basis vec4 at B, position vec3 at B+0x10; this instance uses
// B = 0x88, sub-object pointer 0x1AC.
// p = object * basis + out + rec->delta; the record axis is put through the
// transpose of the object matrix; the plane distance is corrected from the
// difference vector when it is not positive. Then the owner test, two frame
// helpers (mat3_interpolate / render_object_helper) and the projection of
// the frame on the (conditionally rescaled) normal, which is accumulated
// into rec->delta while the particle position is integrated along it.
// @lift 005DC070
// @this eax
// @class VfxMatrix4
// @branches 6
// @indirect 0
// @extra 0x98 0x9C 0xA0 0xA4 0xA8 0xAC 0xB0
void vfx_billboard_quad_basis_005DC070(VfxMatrix4 *object, float *out, VfxQuadRecord *rec,
           VfxQuadEmitter *emitter, VfxParticle *part)
{
    float *m = object->m;                                    // EAX
    uint8_t *pb = reinterpret_cast<uint8_t *>(part);
    float *basis = reinterpret_cast<float *>(pb + 0x88);    // B
    float *position = basis + 4;                              // B+0x10

    if (emitter->field_40 != 1)                               // +0x40
        return;

    float v0 = basis[0], v1 = basis[1], v2 = basis[2], v3 = basis[3];
    float p0 = m[0] * v0 + m[4] * v1 + m[8] * v2 + m[12] * v3;
    float p1 = m[1] * v0 + m[5] * v1 + m[9] * v2 + m[13] * v3;
    float p2 = m[2] * v0 + m[6] * v1 + m[10] * v2 + m[14] * v3;
    float p3 = 1.0f;                                         // [ebp-8]
    (void)p3;

    p0 += out[0];
    p1 += out[1];
    p2 += out[2];

    p0 += rec->delta_68;
    p1 += rec->delta_6C;
    p2 += rec->delta_70;

    float n0 = rec->axis_30 * m[0] + rec->axis_34 * m[4] +
               rec->axis_38 * m[8] + rec->axis_3C * m[12];
    float n1 = rec->axis_30 * m[1] + rec->axis_34 * m[5] +
               rec->axis_38 * m[9] + rec->axis_3C * m[13];
    float n2 = rec->axis_30 * m[2] + rec->axis_34 * m[6] +
               rec->axis_38 * m[10] + rec->axis_3C * m[14];

    // Plane correction runs unless the distance is positive (or NaN).
    if (!(rec->plane_64 > 0.0f)) {
        float a0 = n0 - p0;
        float a1 = n1 - p1;
        float a2 = n2 - p2;
        float s = rec->vec_20 + a1 * a1 + a2 * a2;          // +0x20
        rec->plane_64 = a0 * a0 - s * s;
    }

    uint8_t owner = guest::fpu_leaf_004BEA30(pb + 0x1AC);
    if (owner != 0)
        return;

    float nrm[4] = {n0, n1, n2, 1.0f};                      // ebp-0x14
    float frame_24[4];                                     // ebp-0x24
    float frame_34[4];                                     // ebp-0x34
    float frame_44[4];                                     // ebp-0x44
    frame_34[0] = frame_34[1] = frame_34[2] = frame_34[3] = 0.0f;

    uint8_t ok = guest::vec3_basis_interpolate(
        nrm, frame_24, frame_34, frame_44, &rec->scale_50, &rec->axis_30);

    bool run_math = true;
    if (ok == 0) {
        uint8_t ok2 = guest::render_object_helper_004BF8A0(
            nrm, frame_24, frame_44, rec->axis_30, pb + 0x1AC);
        if (ok2 == 0)
            run_math = false;
    }

    if (run_math) {
        double g = *reinterpret_cast<double *>(&g_A17868);
        double h = *reinterpret_cast<double *>(&g_A17E20);
        n0 = frame_44[0] - rec->axis_30;
        n1 = frame_44[1] - rec->axis_34;
        n2 = frame_44[2] - rec->axis_38;
        guest::vec3_normalize(nrm);                            // ecx = esi = nrm
        n0 = nrm[0];
        n1 = nrm[1];
        n2 = nrm[2];
        if (rec->plane_64 < 0.0f) {
            n0 *= g;
            n1 *= g;
            n2 *= g;
        }

        float proj = (frame_34[0] * n0 + frame_34[1] * n1 +
                      frame_34[2] * n2) * h;
        rec->delta_68 += proj * n0;
        rec->delta_6C += proj * n1;
        rec->delta_70 += proj * n2;

        float t = (position[0] * n0 + position[1] * n1 +
                   position[2] * n2) * g;
        float e0 = emitter->field_A4 + 1.0f;
        float e1 = emitter->field_A8 + 1.0f;
        float e2 = 1.0f + emitter->field_AC;
        position[0] += n0 * e0 * t;
        position[1] += n1 * e1 * t;
        position[2] += n2 * e2 * t;
    }

    out[0] += rec->delta_68;
    out[1] += rec->delta_6C;
    out[2] += rec->delta_70;
}
// ---------------------------------------------------------------------------
// 005DCC90 vfx_billboard_quad_basis_005DCC90   [reconstructed]
// Quad-triplet basis helper. Register ABI: EAX = object 4x4 matrix; stack
// args: [ebp+8] = vec3 accumulator, [ebp+0xC] = quad record,
// [ebp+0x10] = emitter matrix, [ebp+0x14] = particle instance. Particle
// block: basis vec4 at B, position vec3 at B+0x10; this instance uses
// B = 0x88, sub-object pointer 0x12C.
// p = object * basis + out + rec->delta; the record axis is put through the
// transpose of the object matrix; the plane distance is corrected from the
// difference vector when it is not positive. Then the owner test, two frame
// helpers (mat3_interpolate / render_object_helper) and the projection of
// the frame on the (conditionally rescaled) normal, which is accumulated
// into rec->delta while the particle position is integrated along it.
// @lift 005DCC90
// @this eax
// @class VfxMatrix4
// @branches 6
// @indirect 0
// @extra 0x98 0x9C 0xA0 0xA4 0xA8 0xAC 0xB0
void vfx_billboard_quad_basis_005DCC90(VfxMatrix4 *object, float *out, VfxQuadRecord *rec,
           VfxQuadEmitter *emitter, VfxParticle *part)
{
    float *m = object->m;                                    // EAX
    uint8_t *pb = reinterpret_cast<uint8_t *>(part);
    float *basis = reinterpret_cast<float *>(pb + 0x88);    // B
    float *position = basis + 4;                              // B+0x10

    if (emitter->field_40 != 1)                               // +0x40
        return;

    float v0 = basis[0], v1 = basis[1], v2 = basis[2], v3 = basis[3];
    float p0 = m[0] * v0 + m[4] * v1 + m[8] * v2 + m[12] * v3;
    float p1 = m[1] * v0 + m[5] * v1 + m[9] * v2 + m[13] * v3;
    float p2 = m[2] * v0 + m[6] * v1 + m[10] * v2 + m[14] * v3;
    float p3 = 1.0f;                                         // [ebp-8]
    (void)p3;

    p0 += out[0];
    p1 += out[1];
    p2 += out[2];

    p0 += rec->delta_68;
    p1 += rec->delta_6C;
    p2 += rec->delta_70;

    float n0 = rec->axis_30 * m[0] + rec->axis_34 * m[4] +
               rec->axis_38 * m[8] + rec->axis_3C * m[12];
    float n1 = rec->axis_30 * m[1] + rec->axis_34 * m[5] +
               rec->axis_38 * m[9] + rec->axis_3C * m[13];
    float n2 = rec->axis_30 * m[2] + rec->axis_34 * m[6] +
               rec->axis_38 * m[10] + rec->axis_3C * m[14];

    // Plane correction runs unless the distance is positive (or NaN).
    if (!(rec->plane_64 > 0.0f)) {
        float a0 = n0 - p0;
        float a1 = n1 - p1;
        float a2 = n2 - p2;
        float s = rec->vec_20 + a1 * a1 + a2 * a2;          // +0x20
        rec->plane_64 = a0 * a0 - s * s;
    }

    uint8_t owner = guest::fpu_leaf_004BEA30(pb + 0x12C);
    if (owner != 0)
        return;

    float nrm[4] = {n0, n1, n2, 1.0f};                      // ebp-0x14
    float frame_24[4];                                     // ebp-0x24
    float frame_34[4];                                     // ebp-0x34
    float frame_44[4];                                     // ebp-0x44
    frame_34[0] = frame_34[1] = frame_34[2] = frame_34[3] = 0.0f;

    uint8_t ok = guest::vec3_basis_interpolate(
        nrm, frame_24, frame_34, frame_44, &rec->scale_50, &rec->axis_30);

    bool run_math = true;
    if (ok == 0) {
        uint8_t ok2 = guest::render_object_helper_004BF8A0(
            nrm, frame_24, frame_44, rec->axis_30, pb + 0x12C);
        if (ok2 == 0)
            run_math = false;
    }

    if (run_math) {
        double g = *reinterpret_cast<double *>(&g_A17868);
        double h = *reinterpret_cast<double *>(&g_A17E20);
        n0 = frame_44[0] - rec->axis_30;
        n1 = frame_44[1] - rec->axis_34;
        n2 = frame_44[2] - rec->axis_38;
        guest::vec3_normalize(nrm);                            // ecx = esi = nrm
        n0 = nrm[0];
        n1 = nrm[1];
        n2 = nrm[2];
        if (rec->plane_64 < 0.0f) {
            n0 *= g;
            n1 *= g;
            n2 *= g;
        }

        float proj = (frame_34[0] * n0 + frame_34[1] * n1 +
                      frame_34[2] * n2) * h;
        rec->delta_68 += proj * n0;
        rec->delta_6C += proj * n1;
        rec->delta_70 += proj * n2;

        float t = (position[0] * n0 + position[1] * n1 +
                   position[2] * n2) * g;
        float e0 = emitter->field_A4 + 1.0f;
        float e1 = emitter->field_A8 + 1.0f;
        float e2 = 1.0f + emitter->field_AC;
        position[0] += n0 * e0 * t;
        position[1] += n1 * e1 * t;
        position[2] += n2 * e2 * t;
    }

    out[0] += rec->delta_68;
    out[1] += rec->delta_6C;
    out[2] += rec->delta_70;
}
// ---------------------------------------------------------------------------
// 005DD870 vfx_billboard_quad_basis_005DD870   [reconstructed]
// Quad-triplet basis helper. Register ABI: EAX = object 4x4 matrix; stack
// args: [ebp+8] = vec3 accumulator, [ebp+0xC] = quad record,
// [ebp+0x10] = emitter matrix, [ebp+0x14] = particle instance. Particle
// block: basis vec4 at B, position vec3 at B+0x10; this instance uses
// B = 0x40, sub-object pointer 0xA4.
// p = object * basis + out + rec->delta; the record axis is put through the
// transpose of the object matrix; the plane distance is corrected from the
// difference vector when it is not positive. Then the owner test, two frame
// helpers (mat3_interpolate / render_object_helper) and the projection of
// the frame on the (conditionally rescaled) normal, which is accumulated
// into rec->delta while the particle position is integrated along it.
// @lift 005DD870
// @this eax
// @class VfxMatrix4
// @branches 6
// @indirect 0
// @extra 0x50 0x54 0x58 0xA4 0xA8 0xAC 0xB0
void vfx_billboard_quad_basis_005DD870(VfxMatrix4 *object, float *out, VfxQuadRecord *rec,
           VfxQuadEmitter *emitter, VfxParticle *part)
{
    float *m = object->m;                                    // EAX
    uint8_t *pb = reinterpret_cast<uint8_t *>(part);
    float *basis = reinterpret_cast<float *>(pb + 0x40);    // B
    float *position = basis + 4;                              // B+0x10

    if (emitter->field_40 != 1)                               // +0x40
        return;

    float v0 = basis[0], v1 = basis[1], v2 = basis[2], v3 = basis[3];
    float p0 = m[0] * v0 + m[4] * v1 + m[8] * v2 + m[12] * v3;
    float p1 = m[1] * v0 + m[5] * v1 + m[9] * v2 + m[13] * v3;
    float p2 = m[2] * v0 + m[6] * v1 + m[10] * v2 + m[14] * v3;
    float p3 = 1.0f;                                         // [ebp-8]
    (void)p3;

    p0 += out[0];
    p1 += out[1];
    p2 += out[2];

    p0 += rec->delta_68;
    p1 += rec->delta_6C;
    p2 += rec->delta_70;

    float n0 = rec->axis_30 * m[0] + rec->axis_34 * m[4] +
               rec->axis_38 * m[8] + rec->axis_3C * m[12];
    float n1 = rec->axis_30 * m[1] + rec->axis_34 * m[5] +
               rec->axis_38 * m[9] + rec->axis_3C * m[13];
    float n2 = rec->axis_30 * m[2] + rec->axis_34 * m[6] +
               rec->axis_38 * m[10] + rec->axis_3C * m[14];

    // Plane correction runs unless the distance is positive (or NaN).
    if (!(rec->plane_64 > 0.0f)) {
        float a0 = n0 - p0;
        float a1 = n1 - p1;
        float a2 = n2 - p2;
        float s = rec->vec_20 + a1 * a1 + a2 * a2;          // +0x20
        rec->plane_64 = a0 * a0 - s * s;
    }

    uint8_t owner = guest::fpu_leaf_004BEA30(pb + 0xA4);
    if (owner != 0)
        return;

    float nrm[4] = {n0, n1, n2, 1.0f};                      // ebp-0x14
    float frame_24[4];                                     // ebp-0x24
    float frame_34[4];                                     // ebp-0x34
    float frame_44[4];                                     // ebp-0x44
    frame_34[0] = frame_34[1] = frame_34[2] = frame_34[3] = 0.0f;

    uint8_t ok = guest::vec3_basis_interpolate(
        nrm, frame_24, frame_34, frame_44, &rec->scale_50, &rec->axis_30);

    bool run_math = true;
    if (ok == 0) {
        uint8_t ok2 = guest::render_object_helper_004BF8A0(
            nrm, frame_24, frame_44, rec->axis_30, pb + 0xA4);
        if (ok2 == 0)
            run_math = false;
    }

    if (run_math) {
        double g = *reinterpret_cast<double *>(&g_A17868);
        double h = *reinterpret_cast<double *>(&g_A17E20);
        n0 = frame_44[0] - rec->axis_30;
        n1 = frame_44[1] - rec->axis_34;
        n2 = frame_44[2] - rec->axis_38;
        guest::vec3_normalize(nrm);                            // ecx = esi = nrm
        n0 = nrm[0];
        n1 = nrm[1];
        n2 = nrm[2];
        if (rec->plane_64 < 0.0f) {
            n0 *= g;
            n1 *= g;
            n2 *= g;
        }

        float proj = (frame_34[0] * n0 + frame_34[1] * n1 +
                      frame_34[2] * n2) * h;
        rec->delta_68 += proj * n0;
        rec->delta_6C += proj * n1;
        rec->delta_70 += proj * n2;

        float t = (position[0] * n0 + position[1] * n1 +
                   position[2] * n2) * g;
        float e0 = emitter->field_A4 + 1.0f;
        float e1 = emitter->field_A8 + 1.0f;
        float e2 = 1.0f + emitter->field_AC;
        position[0] += n0 * e0 * t;
        position[1] += n1 * e1 * t;
        position[2] += n2 * e2 * t;
    }

    out[0] += rec->delta_68;
    out[1] += rec->delta_6C;
    out[2] += rec->delta_70;
}
// ---------------------------------------------------------------------------
// 005DE410 vfx_billboard_quad_basis_005DE410   [reconstructed]
// Quad-triplet basis helper. Register ABI: EAX = object 4x4 matrix; stack
// args: [ebp+8] = vec3 accumulator, [ebp+0xC] = quad record,
// [ebp+0x10] = emitter matrix, [ebp+0x14] = particle instance. Particle
// block: basis vec4 at B, position vec3 at B+0x10; this instance uses
// B = 0x88, sub-object pointer 0xFC.
// p = object * basis + out + rec->delta; the record axis is put through the
// transpose of the object matrix; the plane distance is corrected from the
// difference vector when it is not positive. Then the owner test, two frame
// helpers (mat3_interpolate / render_object_helper) and the projection of
// the frame on the (conditionally rescaled) normal, which is accumulated
// into rec->delta while the particle position is integrated along it.
// @lift 005DE410
// @this eax
// @class VfxMatrix4
// @branches 6
// @indirect 0
// @extra 0x98 0x9C 0xA0 0xA4 0xA8 0xAC 0xB0
void vfx_billboard_quad_basis_005DE410(VfxMatrix4 *object, float *out, VfxQuadRecord *rec,
           VfxQuadEmitter *emitter, VfxParticle *part)
{
    float *m = object->m;                                    // EAX
    uint8_t *pb = reinterpret_cast<uint8_t *>(part);
    float *basis = reinterpret_cast<float *>(pb + 0x88);    // B
    float *position = basis + 4;                              // B+0x10

    if (emitter->field_40 != 1)                               // +0x40
        return;

    float v0 = basis[0], v1 = basis[1], v2 = basis[2], v3 = basis[3];
    float p0 = m[0] * v0 + m[4] * v1 + m[8] * v2 + m[12] * v3;
    float p1 = m[1] * v0 + m[5] * v1 + m[9] * v2 + m[13] * v3;
    float p2 = m[2] * v0 + m[6] * v1 + m[10] * v2 + m[14] * v3;
    float p3 = 1.0f;                                         // [ebp-8]
    (void)p3;

    p0 += out[0];
    p1 += out[1];
    p2 += out[2];

    p0 += rec->delta_68;
    p1 += rec->delta_6C;
    p2 += rec->delta_70;

    float n0 = rec->axis_30 * m[0] + rec->axis_34 * m[4] +
               rec->axis_38 * m[8] + rec->axis_3C * m[12];
    float n1 = rec->axis_30 * m[1] + rec->axis_34 * m[5] +
               rec->axis_38 * m[9] + rec->axis_3C * m[13];
    float n2 = rec->axis_30 * m[2] + rec->axis_34 * m[6] +
               rec->axis_38 * m[10] + rec->axis_3C * m[14];

    // Plane correction runs unless the distance is positive (or NaN).
    if (!(rec->plane_64 > 0.0f)) {
        float a0 = n0 - p0;
        float a1 = n1 - p1;
        float a2 = n2 - p2;
        float s = rec->vec_20 + a1 * a1 + a2 * a2;          // +0x20
        rec->plane_64 = a0 * a0 - s * s;
    }

    uint8_t owner = guest::fpu_leaf_004BEA30(pb + 0xFC);
    if (owner != 0)
        return;

    float nrm[4] = {n0, n1, n2, 1.0f};                      // ebp-0x14
    float frame_24[4];                                     // ebp-0x24
    float frame_34[4];                                     // ebp-0x34
    float frame_44[4];                                     // ebp-0x44
    frame_34[0] = frame_34[1] = frame_34[2] = frame_34[3] = 0.0f;

    uint8_t ok = guest::vec3_basis_interpolate(
        nrm, frame_24, frame_34, frame_44, &rec->scale_50, &rec->axis_30);

    bool run_math = true;
    if (ok == 0) {
        uint8_t ok2 = guest::render_object_helper_004BF8A0(
            nrm, frame_24, frame_44, rec->axis_30, pb + 0xFC);
        if (ok2 == 0)
            run_math = false;
    }

    if (run_math) {
        double g = *reinterpret_cast<double *>(&g_A17868);
        double h = *reinterpret_cast<double *>(&g_A17E20);
        n0 = frame_44[0] - rec->axis_30;
        n1 = frame_44[1] - rec->axis_34;
        n2 = frame_44[2] - rec->axis_38;
        guest::vec3_normalize(nrm);                            // ecx = esi = nrm
        n0 = nrm[0];
        n1 = nrm[1];
        n2 = nrm[2];
        if (rec->plane_64 < 0.0f) {
            n0 *= g;
            n1 *= g;
            n2 *= g;
        }

        float proj = (frame_34[0] * n0 + frame_34[1] * n1 +
                      frame_34[2] * n2) * h;
        rec->delta_68 += proj * n0;
        rec->delta_6C += proj * n1;
        rec->delta_70 += proj * n2;

        float t = (position[0] * n0 + position[1] * n1 +
                   position[2] * n2) * g;
        float e0 = emitter->field_A4 + 1.0f;
        float e1 = emitter->field_A8 + 1.0f;
        float e2 = 1.0f + emitter->field_AC;
        position[0] += n0 * e0 * t;
        position[1] += n1 * e1 * t;
        position[2] += n2 * e2 * t;
    }

    out[0] += rec->delta_68;
    out[1] += rec->delta_6C;
    out[2] += rec->delta_70;
}
// ---------------------------------------------------------------------------
// 005DEF50 vfx_billboard_quad_basis_005DEF50   [reconstructed]
// Quad-triplet basis helper. Register ABI: EAX = object 4x4 matrix; stack
// args: [ebp+8] = vec3 accumulator, [ebp+0xC] = quad record,
// [ebp+0x10] = emitter matrix, [ebp+0x14] = particle instance. Particle
// block: basis vec4 at B, position vec3 at B+0x10; this instance uses
// B = 0x88, sub-object pointer 0x13C.
// p = object * basis + out + rec->delta; the record axis is put through the
// transpose of the object matrix; the plane distance is corrected from the
// difference vector when it is not positive. Then the owner test, two frame
// helpers (mat3_interpolate / render_object_helper) and the projection of
// the frame on the (conditionally rescaled) normal, which is accumulated
// into rec->delta while the particle position is integrated along it.
// @lift 005DEF50
// @this eax
// @class VfxMatrix4
// @branches 6
// @indirect 0
// @extra 0x98 0x9C 0xA0 0xA4 0xA8 0xAC 0xB0
void vfx_billboard_quad_basis_005DEF50(VfxMatrix4 *object, float *out, VfxQuadRecord *rec,
           VfxQuadEmitter *emitter, VfxParticle *part)
{
    float *m = object->m;                                    // EAX
    uint8_t *pb = reinterpret_cast<uint8_t *>(part);
    float *basis = reinterpret_cast<float *>(pb + 0x88);    // B
    float *position = basis + 4;                              // B+0x10

    if (emitter->field_40 != 1)                               // +0x40
        return;

    float v0 = basis[0], v1 = basis[1], v2 = basis[2], v3 = basis[3];
    float p0 = m[0] * v0 + m[4] * v1 + m[8] * v2 + m[12] * v3;
    float p1 = m[1] * v0 + m[5] * v1 + m[9] * v2 + m[13] * v3;
    float p2 = m[2] * v0 + m[6] * v1 + m[10] * v2 + m[14] * v3;
    float p3 = 1.0f;                                         // [ebp-8]
    (void)p3;

    p0 += out[0];
    p1 += out[1];
    p2 += out[2];

    p0 += rec->delta_68;
    p1 += rec->delta_6C;
    p2 += rec->delta_70;

    float n0 = rec->axis_30 * m[0] + rec->axis_34 * m[4] +
               rec->axis_38 * m[8] + rec->axis_3C * m[12];
    float n1 = rec->axis_30 * m[1] + rec->axis_34 * m[5] +
               rec->axis_38 * m[9] + rec->axis_3C * m[13];
    float n2 = rec->axis_30 * m[2] + rec->axis_34 * m[6] +
               rec->axis_38 * m[10] + rec->axis_3C * m[14];

    // Plane correction runs unless the distance is positive (or NaN).
    if (!(rec->plane_64 > 0.0f)) {
        float a0 = n0 - p0;
        float a1 = n1 - p1;
        float a2 = n2 - p2;
        float s = rec->vec_20 + a1 * a1 + a2 * a2;          // +0x20
        rec->plane_64 = a0 * a0 - s * s;
    }

    uint8_t owner = guest::fpu_leaf_004BEA30(pb + 0x13C);
    if (owner != 0)
        return;

    float nrm[4] = {n0, n1, n2, 1.0f};                      // ebp-0x14
    float frame_24[4];                                     // ebp-0x24
    float frame_34[4];                                     // ebp-0x34
    float frame_44[4];                                     // ebp-0x44
    frame_34[0] = frame_34[1] = frame_34[2] = frame_34[3] = 0.0f;

    uint8_t ok = guest::vec3_basis_interpolate(
        nrm, frame_24, frame_34, frame_44, &rec->scale_50, &rec->axis_30);

    bool run_math = true;
    if (ok == 0) {
        uint8_t ok2 = guest::render_object_helper_004BF8A0(
            nrm, frame_24, frame_44, rec->axis_30, pb + 0x13C);
        if (ok2 == 0)
            run_math = false;
    }

    if (run_math) {
        double g = *reinterpret_cast<double *>(&g_A17868);
        double h = *reinterpret_cast<double *>(&g_A17E20);
        n0 = frame_44[0] - rec->axis_30;
        n1 = frame_44[1] - rec->axis_34;
        n2 = frame_44[2] - rec->axis_38;
        guest::vec3_normalize(nrm);                            // ecx = esi = nrm
        n0 = nrm[0];
        n1 = nrm[1];
        n2 = nrm[2];
        if (rec->plane_64 < 0.0f) {
            n0 *= g;
            n1 *= g;
            n2 *= g;
        }

        float proj = (frame_34[0] * n0 + frame_34[1] * n1 +
                      frame_34[2] * n2) * h;
        rec->delta_68 += proj * n0;
        rec->delta_6C += proj * n1;
        rec->delta_70 += proj * n2;

        float t = (position[0] * n0 + position[1] * n1 +
                   position[2] * n2) * g;
        float e0 = emitter->field_A4 + 1.0f;
        float e1 = emitter->field_A8 + 1.0f;
        float e2 = 1.0f + emitter->field_AC;
        position[0] += n0 * e0 * t;
        position[1] += n1 * e1 * t;
        position[2] += n2 * e2 * t;
    }

    out[0] += rec->delta_68;
    out[1] += rec->delta_6C;
    out[2] += rec->delta_70;
}
// ---------------------------------------------------------------------------
// 004D4050 vfx_billboard_quad_from_camera_004D4050   [reconstructed]
// Quad-triplet from-camera helper. Register ABI: EAX = object 4x4 matrix;
// stack args: [ebp+8] = vec3 accumulator, [ebp+0xC] = quad record,
// [ebp+0x10] = emitter matrix, [ebp+0x14] = particle instance. Particle
// block: basis vec4 at B, position vec3 at B+0x10; this instance uses
// B = 0x64, sub-object pointer 0xC4.
// p = object * basis + out + rec->delta; the record axis is put through the
// transpose of the object matrix; a min/max box is built around rec+0x20;
// when the plane distance is zero the box is tested by 004BFA90 and the
// distance becomes 1.0 or the data constant; 004BFAF0 interpolates a frame
// from the box; its three components are clamped by comparing them with the
// box bounds (data constant at the min bound, 1.0 at the max bound, 0
// otherwise); the frame-normal difference is normalized and projected, and
// the result scales rec->delta while the particle position is integrated.
// @lift 004D4050
// @this eax
// @class VfxMatrix4
// @branches 10
// @indirect 0
// @extra 0x74 0x78 0x7C 0xA4 0xA8 0xAC 0xB0
void vfx_billboard_quad_from_camera_004D4050(VfxMatrix4 *object, float *out, VfxQuadRecord *rec,
           VfxQuadEmitter *emitter, VfxParticle *part)
{
    float *m = object->m;                                    // EAX
    uint8_t *pb = reinterpret_cast<uint8_t *>(part);
    float *basis = reinterpret_cast<float *>(pb + 0x64);    // B
    float *position = basis + 4;                              // B+0x10

    float g992668 = *reinterpret_cast<float *>(&g_992668);    // data constant
    double gd = *reinterpret_cast<double *>(&g_A17868);       // data constant

    if (emitter->field_40 != 2)                               // +0x40
        return;

    float v0 = basis[0], v1 = basis[1], v2 = basis[2], v3 = basis[3];
    float p0 = m[0] * v0 + m[4] * v1 + m[8] * v2 + m[12] * v3;
    float p1 = m[1] * v0 + m[5] * v1 + m[9] * v2 + m[13] * v3;
    float p2 = m[2] * v0 + m[6] * v1 + m[10] * v2 + m[14] * v3;
    float p3 = 1.0f;                                         // [ebp-8]
    (void)p3;

    p0 += out[0];
    p1 += out[1];
    p2 += out[2];

    p0 += rec->delta_68;
    p1 += rec->delta_6C;
    p2 += rec->delta_70;

    float n0 = rec->axis_30 * m[0] + rec->axis_34 * m[4] +
               rec->axis_38 * m[8] + rec->axis_3C * m[12];
    float n1 = rec->axis_30 * m[1] + rec->axis_34 * m[5] +
               rec->axis_38 * m[9] + rec->axis_3C * m[13];
    float n2 = rec->axis_30 * m[2] + rec->axis_34 * m[6] +
               rec->axis_38 * m[10] + rec->axis_3C * m[14];

    float nrm[4] = {n0, n1, n2, 1.0f};                      // ebp-0x14
    float box_min[3];                                     // ebp-0x34
    float box_max[3];                                     // ebp-0x44
    float frame[4];                                       // ebp-0x54
    box_min[0] = n0 - rec->vec_20;
    box_min[1] = n1 - rec->vec_24;
    box_min[2] = n2 - rec->vec_28;
    box_max[0] = n0 + rec->vec_20;
    box_max[1] = n1 + rec->vec_24;
    box_max[2] = n2 + rec->vec_28;

    if (rec->plane_64 == 0.0f) {
        uint8_t hit = guest::fpu_leaf_004BFA90(nrm, box_min, box_max);
        rec->plane_64 = hit ? 1.0f : g992668;
    }

    uint8_t ok = guest::mat3_interpolate(
        frame, box_min, box_max, &rec->scale_50, nrm, pb + 0xC4);
    if (ok == 0)
        goto finish;   // 005DC7E7

    {
        float c0 = 0.0f, c1 = 0.0f, c2 = 0.0f;                // ebp-0x24/-0x20/-0x1c
        if (frame[0] == box_min[0])
            c0 = g992668;
        else if (frame[1] == box_min[1])
            c1 = g992668;
        else if (frame[2] == box_min[2])
            c2 = g992668;
        else {
            if (frame[0] == box_max[0])
                c0 = 1.0f;
            if (frame[1] == box_max[1])
                c1 = 1.0f;
            if (frame[2] == box_max[2])
                c2 = 1.0f;
        }

        // fsubrp/fsubr transfer pairs (lift order: st(N) := st0 - st(N)).
        rec->delta_68 = p0 - frame[0];
        rec->delta_6C = p1 - frame[2];
        rec->delta_70 = p2 - frame[1];
        rec->delta_74 = rec->delta_74;   // +0x74 read into the local vec4

        float local[4] = {rec->delta_68, rec->delta_6C,
                          rec->delta_70, rec->delta_74};    // ebp-0x44
        guest::vec3_normalize(local);                          // ecx = esi = local

        float proj = (local[0] * c0 + local[1] * c1 + local[2] * c2) * static_cast<float>(gd);
        rec->delta_68 *= proj;
        rec->delta_6C *= proj;
        rec->delta_70 *= proj;

        float t = (position[0] * c0 + position[1] * c1 +
                   position[2] * c2) * static_cast<float>(gd);
        float e0 = emitter->field_A4 + 1.0f;
        float e1 = emitter->field_A8 + 1.0f;
        float e2 = 1.0f + emitter->field_AC;
        position[0] += c0 * e0 * t;
        position[1] += c1 * e1 * t;
        position[2] += c2 * e2 * t;
    }

finish:
    out[0] += rec->delta_68;
    out[1] += rec->delta_6C;
    out[2] += rec->delta_70;
}
// ---------------------------------------------------------------------------
// 00512F20 vfx_billboard_quad_from_camera_f   [reconstructed]
// Quad-triplet from-camera helper. Register ABI: EAX = object 4x4 matrix;
// stack args: [ebp+8] = vec3 accumulator, [ebp+0xC] = quad record,
// [ebp+0x10] = emitter matrix, [ebp+0x14] = particle instance. Particle
// block: basis vec4 at B, position vec3 at B+0x10; this instance uses
// B = 0x78, sub-object pointer 0xD8.
// p = object * basis + out + rec->delta; the record axis is put through the
// transpose of the object matrix; a min/max box is built around rec+0x20;
// when the plane distance is zero the box is tested by 004BFA90 and the
// distance becomes 1.0 or the data constant; 004BFAF0 interpolates a frame
// from the box; its three components are clamped by comparing them with the
// box bounds (data constant at the min bound, 1.0 at the max bound, 0
// otherwise); the frame-normal difference is normalized and projected, and
// the result scales rec->delta while the particle position is integrated.
// @lift 00512F20
// @this eax
// @class VfxMatrix4
// @branches 10
// @indirect 0
// @extra 0x88 0x8C 0x90 0xA4 0xA8 0xAC 0xB0
void vfx_billboard_quad_from_camera_f(VfxMatrix4 *object, float *out, VfxQuadRecord *rec,
           VfxQuadEmitter *emitter, VfxParticle *part)
{
    float *m = object->m;                                    // EAX
    uint8_t *pb = reinterpret_cast<uint8_t *>(part);
    float *basis = reinterpret_cast<float *>(pb + 0x78);    // B
    float *position = basis + 4;                              // B+0x10

    float g992668 = *reinterpret_cast<float *>(&g_992668);    // data constant
    double gd = *reinterpret_cast<double *>(&g_A17868);       // data constant

    if (emitter->field_40 != 2)                               // +0x40
        return;

    float v0 = basis[0], v1 = basis[1], v2 = basis[2], v3 = basis[3];
    float p0 = m[0] * v0 + m[4] * v1 + m[8] * v2 + m[12] * v3;
    float p1 = m[1] * v0 + m[5] * v1 + m[9] * v2 + m[13] * v3;
    float p2 = m[2] * v0 + m[6] * v1 + m[10] * v2 + m[14] * v3;
    float p3 = 1.0f;                                         // [ebp-8]
    (void)p3;

    p0 += out[0];
    p1 += out[1];
    p2 += out[2];

    p0 += rec->delta_68;
    p1 += rec->delta_6C;
    p2 += rec->delta_70;

    float n0 = rec->axis_30 * m[0] + rec->axis_34 * m[4] +
               rec->axis_38 * m[8] + rec->axis_3C * m[12];
    float n1 = rec->axis_30 * m[1] + rec->axis_34 * m[5] +
               rec->axis_38 * m[9] + rec->axis_3C * m[13];
    float n2 = rec->axis_30 * m[2] + rec->axis_34 * m[6] +
               rec->axis_38 * m[10] + rec->axis_3C * m[14];

    float nrm[4] = {n0, n1, n2, 1.0f};                      // ebp-0x14
    float box_min[3];                                     // ebp-0x34
    float box_max[3];                                     // ebp-0x44
    float frame[4];                                       // ebp-0x54
    box_min[0] = n0 - rec->vec_20;
    box_min[1] = n1 - rec->vec_24;
    box_min[2] = n2 - rec->vec_28;
    box_max[0] = n0 + rec->vec_20;
    box_max[1] = n1 + rec->vec_24;
    box_max[2] = n2 + rec->vec_28;

    if (rec->plane_64 == 0.0f) {
        uint8_t hit = guest::fpu_leaf_004BFA90(nrm, box_min, box_max);
        rec->plane_64 = hit ? 1.0f : g992668;
    }

    uint8_t ok = guest::mat3_interpolate(
        frame, box_min, box_max, &rec->scale_50, nrm, pb + 0xD8);
    if (ok == 0)
        goto finish;   // 005DC7E7

    {
        float c0 = 0.0f, c1 = 0.0f, c2 = 0.0f;                // ebp-0x24/-0x20/-0x1c
        if (frame[0] == box_min[0])
            c0 = g992668;
        else if (frame[1] == box_min[1])
            c1 = g992668;
        else if (frame[2] == box_min[2])
            c2 = g992668;
        else {
            if (frame[0] == box_max[0])
                c0 = 1.0f;
            if (frame[1] == box_max[1])
                c1 = 1.0f;
            if (frame[2] == box_max[2])
                c2 = 1.0f;
        }

        // fsubrp/fsubr transfer pairs (lift order: st(N) := st0 - st(N)).
        rec->delta_68 = p0 - frame[0];
        rec->delta_6C = p1 - frame[2];
        rec->delta_70 = p2 - frame[1];
        rec->delta_74 = rec->delta_74;   // +0x74 read into the local vec4

        float local[4] = {rec->delta_68, rec->delta_6C,
                          rec->delta_70, rec->delta_74};    // ebp-0x44
        guest::vec3_normalize(local);                          // ecx = esi = local

        float proj = (local[0] * c0 + local[1] * c1 + local[2] * c2) * static_cast<float>(gd);
        rec->delta_68 *= proj;
        rec->delta_6C *= proj;
        rec->delta_70 *= proj;

        float t = (position[0] * c0 + position[1] * c1 +
                   position[2] * c2) * static_cast<float>(gd);
        float e0 = emitter->field_A4 + 1.0f;
        float e1 = emitter->field_A8 + 1.0f;
        float e2 = 1.0f + emitter->field_AC;
        position[0] += c0 * e0 * t;
        position[1] += c1 * e1 * t;
        position[2] += c2 * e2 * t;
    }

finish:
    out[0] += rec->delta_68;
    out[1] += rec->delta_6C;
    out[2] += rec->delta_70;
}
// ---------------------------------------------------------------------------
// 005DC420 vfx_billboard_quad_from_camera_b   [reconstructed]
// Quad-triplet from-camera helper. Register ABI: EAX = object 4x4 matrix;
// stack args: [ebp+8] = vec3 accumulator, [ebp+0xC] = quad record,
// [ebp+0x10] = emitter matrix, [ebp+0x14] = particle instance. Particle
// block: basis vec4 at B, position vec3 at B+0x10; this instance uses
// B = 0x88, sub-object pointer 0x1AC.
// p = object * basis + out + rec->delta; the record axis is put through the
// transpose of the object matrix; a min/max box is built around rec+0x20;
// when the plane distance is zero the box is tested by 004BFA90 and the
// distance becomes 1.0 or the data constant; 004BFAF0 interpolates a frame
// from the box; its three components are clamped by comparing them with the
// box bounds (data constant at the min bound, 1.0 at the max bound, 0
// otherwise); the frame-normal difference is normalized and projected, and
// the result scales rec->delta while the particle position is integrated.
// @lift 005DC420
// @this eax
// @class VfxMatrix4
// @branches 10
// @indirect 0
// @extra 0x98 0x9C 0xA0 0xA4 0xA8 0xAC 0xB0
void vfx_billboard_quad_from_camera_b(VfxMatrix4 *object, float *out, VfxQuadRecord *rec,
           VfxQuadEmitter *emitter, VfxParticle *part)
{
    float *m = object->m;                                    // EAX
    uint8_t *pb = reinterpret_cast<uint8_t *>(part);
    float *basis = reinterpret_cast<float *>(pb + 0x88);    // B
    float *position = basis + 4;                              // B+0x10

    float g992668 = *reinterpret_cast<float *>(&g_992668);    // data constant
    double gd = *reinterpret_cast<double *>(&g_A17868);       // data constant

    if (emitter->field_40 != 2)                               // +0x40
        return;

    float v0 = basis[0], v1 = basis[1], v2 = basis[2], v3 = basis[3];
    float p0 = m[0] * v0 + m[4] * v1 + m[8] * v2 + m[12] * v3;
    float p1 = m[1] * v0 + m[5] * v1 + m[9] * v2 + m[13] * v3;
    float p2 = m[2] * v0 + m[6] * v1 + m[10] * v2 + m[14] * v3;
    float p3 = 1.0f;                                         // [ebp-8]
    (void)p3;

    p0 += out[0];
    p1 += out[1];
    p2 += out[2];

    p0 += rec->delta_68;
    p1 += rec->delta_6C;
    p2 += rec->delta_70;

    float n0 = rec->axis_30 * m[0] + rec->axis_34 * m[4] +
               rec->axis_38 * m[8] + rec->axis_3C * m[12];
    float n1 = rec->axis_30 * m[1] + rec->axis_34 * m[5] +
               rec->axis_38 * m[9] + rec->axis_3C * m[13];
    float n2 = rec->axis_30 * m[2] + rec->axis_34 * m[6] +
               rec->axis_38 * m[10] + rec->axis_3C * m[14];

    float nrm[4] = {n0, n1, n2, 1.0f};                      // ebp-0x14
    float box_min[3];                                     // ebp-0x34
    float box_max[3];                                     // ebp-0x44
    float frame[4];                                       // ebp-0x54
    box_min[0] = n0 - rec->vec_20;
    box_min[1] = n1 - rec->vec_24;
    box_min[2] = n2 - rec->vec_28;
    box_max[0] = n0 + rec->vec_20;
    box_max[1] = n1 + rec->vec_24;
    box_max[2] = n2 + rec->vec_28;

    if (rec->plane_64 == 0.0f) {
        uint8_t hit = guest::fpu_leaf_004BFA90(nrm, box_min, box_max);
        rec->plane_64 = hit ? 1.0f : g992668;
    }

    uint8_t ok = guest::mat3_interpolate(
        frame, box_min, box_max, &rec->scale_50, nrm, pb + 0x1AC);
    if (ok == 0)
        goto finish;   // 005DC7E7

    {
        float c0 = 0.0f, c1 = 0.0f, c2 = 0.0f;                // ebp-0x24/-0x20/-0x1c
        if (frame[0] == box_min[0])
            c0 = g992668;
        else if (frame[1] == box_min[1])
            c1 = g992668;
        else if (frame[2] == box_min[2])
            c2 = g992668;
        else {
            if (frame[0] == box_max[0])
                c0 = 1.0f;
            if (frame[1] == box_max[1])
                c1 = 1.0f;
            if (frame[2] == box_max[2])
                c2 = 1.0f;
        }

        // fsubrp/fsubr transfer pairs (lift order: st(N) := st0 - st(N)).
        rec->delta_68 = p0 - frame[0];
        rec->delta_6C = p1 - frame[2];
        rec->delta_70 = p2 - frame[1];
        rec->delta_74 = rec->delta_74;   // +0x74 read into the local vec4

        float local[4] = {rec->delta_68, rec->delta_6C,
                          rec->delta_70, rec->delta_74};    // ebp-0x44
        guest::vec3_normalize(local);                          // ecx = esi = local

        float proj = (local[0] * c0 + local[1] * c1 + local[2] * c2) * static_cast<float>(gd);
        rec->delta_68 *= proj;
        rec->delta_6C *= proj;
        rec->delta_70 *= proj;

        float t = (position[0] * c0 + position[1] * c1 +
                   position[2] * c2) * static_cast<float>(gd);
        float e0 = emitter->field_A4 + 1.0f;
        float e1 = emitter->field_A8 + 1.0f;
        float e2 = 1.0f + emitter->field_AC;
        position[0] += c0 * e0 * t;
        position[1] += c1 * e1 * t;
        position[2] += c2 * e2 * t;
    }

finish:
    out[0] += rec->delta_68;
    out[1] += rec->delta_6C;
    out[2] += rec->delta_70;
}
// ---------------------------------------------------------------------------
// 005DD040 vfx_billboard_quad_from_camera_c   [reconstructed]
// Quad-triplet from-camera helper. Register ABI: EAX = object 4x4 matrix;
// stack args: [ebp+8] = vec3 accumulator, [ebp+0xC] = quad record,
// [ebp+0x10] = emitter matrix, [ebp+0x14] = particle instance. Particle
// block: basis vec4 at B, position vec3 at B+0x10; this instance uses
// B = 0x88, sub-object pointer 0x12C.
// p = object * basis + out + rec->delta; the record axis is put through the
// transpose of the object matrix; a min/max box is built around rec+0x20;
// when the plane distance is zero the box is tested by 004BFA90 and the
// distance becomes 1.0 or the data constant; 004BFAF0 interpolates a frame
// from the box; its three components are clamped by comparing them with the
// box bounds (data constant at the min bound, 1.0 at the max bound, 0
// otherwise); the frame-normal difference is normalized and projected, and
// the result scales rec->delta while the particle position is integrated.
// @lift 005DD040
// @this eax
// @class VfxMatrix4
// @branches 10
// @indirect 0
// @extra 0x98 0x9C 0xA0 0xA4 0xA8 0xAC 0xB0
void vfx_billboard_quad_from_camera_c(VfxMatrix4 *object, float *out, VfxQuadRecord *rec,
           VfxQuadEmitter *emitter, VfxParticle *part)
{
    float *m = object->m;                                    // EAX
    uint8_t *pb = reinterpret_cast<uint8_t *>(part);
    float *basis = reinterpret_cast<float *>(pb + 0x88);    // B
    float *position = basis + 4;                              // B+0x10

    float g992668 = *reinterpret_cast<float *>(&g_992668);    // data constant
    double gd = *reinterpret_cast<double *>(&g_A17868);       // data constant

    if (emitter->field_40 != 2)                               // +0x40
        return;

    float v0 = basis[0], v1 = basis[1], v2 = basis[2], v3 = basis[3];
    float p0 = m[0] * v0 + m[4] * v1 + m[8] * v2 + m[12] * v3;
    float p1 = m[1] * v0 + m[5] * v1 + m[9] * v2 + m[13] * v3;
    float p2 = m[2] * v0 + m[6] * v1 + m[10] * v2 + m[14] * v3;
    float p3 = 1.0f;                                         // [ebp-8]
    (void)p3;

    p0 += out[0];
    p1 += out[1];
    p2 += out[2];

    p0 += rec->delta_68;
    p1 += rec->delta_6C;
    p2 += rec->delta_70;

    float n0 = rec->axis_30 * m[0] + rec->axis_34 * m[4] +
               rec->axis_38 * m[8] + rec->axis_3C * m[12];
    float n1 = rec->axis_30 * m[1] + rec->axis_34 * m[5] +
               rec->axis_38 * m[9] + rec->axis_3C * m[13];
    float n2 = rec->axis_30 * m[2] + rec->axis_34 * m[6] +
               rec->axis_38 * m[10] + rec->axis_3C * m[14];

    float nrm[4] = {n0, n1, n2, 1.0f};                      // ebp-0x14
    float box_min[3];                                     // ebp-0x34
    float box_max[3];                                     // ebp-0x44
    float frame[4];                                       // ebp-0x54
    box_min[0] = n0 - rec->vec_20;
    box_min[1] = n1 - rec->vec_24;
    box_min[2] = n2 - rec->vec_28;
    box_max[0] = n0 + rec->vec_20;
    box_max[1] = n1 + rec->vec_24;
    box_max[2] = n2 + rec->vec_28;

    if (rec->plane_64 == 0.0f) {
        uint8_t hit = guest::fpu_leaf_004BFA90(nrm, box_min, box_max);
        rec->plane_64 = hit ? 1.0f : g992668;
    }

    uint8_t ok = guest::mat3_interpolate(
        frame, box_min, box_max, &rec->scale_50, nrm, pb + 0x12C);
    if (ok == 0)
        goto finish;   // 005DC7E7

    {
        float c0 = 0.0f, c1 = 0.0f, c2 = 0.0f;                // ebp-0x24/-0x20/-0x1c
        if (frame[0] == box_min[0])
            c0 = g992668;
        else if (frame[1] == box_min[1])
            c1 = g992668;
        else if (frame[2] == box_min[2])
            c2 = g992668;
        else {
            if (frame[0] == box_max[0])
                c0 = 1.0f;
            if (frame[1] == box_max[1])
                c1 = 1.0f;
            if (frame[2] == box_max[2])
                c2 = 1.0f;
        }

        // fsubrp/fsubr transfer pairs (lift order: st(N) := st0 - st(N)).
        rec->delta_68 = p0 - frame[0];
        rec->delta_6C = p1 - frame[2];
        rec->delta_70 = p2 - frame[1];
        rec->delta_74 = rec->delta_74;   // +0x74 read into the local vec4

        float local[4] = {rec->delta_68, rec->delta_6C,
                          rec->delta_70, rec->delta_74};    // ebp-0x44
        guest::vec3_normalize(local);                          // ecx = esi = local

        float proj = (local[0] * c0 + local[1] * c1 + local[2] * c2) * static_cast<float>(gd);
        rec->delta_68 *= proj;
        rec->delta_6C *= proj;
        rec->delta_70 *= proj;

        float t = (position[0] * c0 + position[1] * c1 +
                   position[2] * c2) * static_cast<float>(gd);
        float e0 = emitter->field_A4 + 1.0f;
        float e1 = emitter->field_A8 + 1.0f;
        float e2 = 1.0f + emitter->field_AC;
        position[0] += c0 * e0 * t;
        position[1] += c1 * e1 * t;
        position[2] += c2 * e2 * t;
    }

finish:
    out[0] += rec->delta_68;
    out[1] += rec->delta_6C;
    out[2] += rec->delta_70;
}
// ---------------------------------------------------------------------------
// 005DDBE0 vfx_billboard_quad_from_camera_d   [reconstructed]
// Quad-triplet from-camera helper. Register ABI: EAX = object 4x4 matrix;
// stack args: [ebp+8] = vec3 accumulator, [ebp+0xC] = quad record,
// [ebp+0x10] = emitter matrix, [ebp+0x14] = particle instance. Particle
// block: basis vec4 at B, position vec3 at B+0x10; this instance uses
// B = 0x40, sub-object pointer 0xA4.
// p = object * basis + out + rec->delta; the record axis is put through the
// transpose of the object matrix; a min/max box is built around rec+0x20;
// when the plane distance is zero the box is tested by 004BFA90 and the
// distance becomes 1.0 or the data constant; 004BFAF0 interpolates a frame
// from the box; its three components are clamped by comparing them with the
// box bounds (data constant at the min bound, 1.0 at the max bound, 0
// otherwise); the frame-normal difference is normalized and projected, and
// the result scales rec->delta while the particle position is integrated.
// @lift 005DDBE0
// @this eax
// @class VfxMatrix4
// @branches 10
// @indirect 0
// @extra 0x50 0x54 0x58 0xA4 0xA8 0xAC 0xB0
void vfx_billboard_quad_from_camera_d(VfxMatrix4 *object, float *out, VfxQuadRecord *rec,
           VfxQuadEmitter *emitter, VfxParticle *part)
{
    float *m = object->m;                                    // EAX
    uint8_t *pb = reinterpret_cast<uint8_t *>(part);
    float *basis = reinterpret_cast<float *>(pb + 0x40);    // B
    float *position = basis + 4;                              // B+0x10

    float g992668 = *reinterpret_cast<float *>(&g_992668);    // data constant
    double gd = *reinterpret_cast<double *>(&g_A17868);       // data constant

    if (emitter->field_40 != 2)                               // +0x40
        return;

    float v0 = basis[0], v1 = basis[1], v2 = basis[2], v3 = basis[3];
    float p0 = m[0] * v0 + m[4] * v1 + m[8] * v2 + m[12] * v3;
    float p1 = m[1] * v0 + m[5] * v1 + m[9] * v2 + m[13] * v3;
    float p2 = m[2] * v0 + m[6] * v1 + m[10] * v2 + m[14] * v3;
    float p3 = 1.0f;                                         // [ebp-8]
    (void)p3;

    p0 += out[0];
    p1 += out[1];
    p2 += out[2];

    p0 += rec->delta_68;
    p1 += rec->delta_6C;
    p2 += rec->delta_70;

    float n0 = rec->axis_30 * m[0] + rec->axis_34 * m[4] +
               rec->axis_38 * m[8] + rec->axis_3C * m[12];
    float n1 = rec->axis_30 * m[1] + rec->axis_34 * m[5] +
               rec->axis_38 * m[9] + rec->axis_3C * m[13];
    float n2 = rec->axis_30 * m[2] + rec->axis_34 * m[6] +
               rec->axis_38 * m[10] + rec->axis_3C * m[14];

    float nrm[4] = {n0, n1, n2, 1.0f};                      // ebp-0x14
    float box_min[3];                                     // ebp-0x34
    float box_max[3];                                     // ebp-0x44
    float frame[4];                                       // ebp-0x54
    box_min[0] = n0 - rec->vec_20;
    box_min[1] = n1 - rec->vec_24;
    box_min[2] = n2 - rec->vec_28;
    box_max[0] = n0 + rec->vec_20;
    box_max[1] = n1 + rec->vec_24;
    box_max[2] = n2 + rec->vec_28;

    if (rec->plane_64 == 0.0f) {
        uint8_t hit = guest::fpu_leaf_004BFA90(nrm, box_min, box_max);
        rec->plane_64 = hit ? 1.0f : g992668;
    }

    uint8_t ok = guest::mat3_interpolate(
        frame, box_min, box_max, &rec->scale_50, nrm, pb + 0xA4);
    if (ok == 0)
        goto finish;   // 005DC7E7

    {
        float c0 = 0.0f, c1 = 0.0f, c2 = 0.0f;                // ebp-0x24/-0x20/-0x1c
        if (frame[0] == box_min[0])
            c0 = g992668;
        else if (frame[1] == box_min[1])
            c1 = g992668;
        else if (frame[2] == box_min[2])
            c2 = g992668;
        else {
            if (frame[0] == box_max[0])
                c0 = 1.0f;
            if (frame[1] == box_max[1])
                c1 = 1.0f;
            if (frame[2] == box_max[2])
                c2 = 1.0f;
        }

        // fsubrp/fsubr transfer pairs (lift order: st(N) := st0 - st(N)).
        rec->delta_68 = p0 - frame[0];
        rec->delta_6C = p1 - frame[2];
        rec->delta_70 = p2 - frame[1];
        rec->delta_74 = rec->delta_74;   // +0x74 read into the local vec4

        float local[4] = {rec->delta_68, rec->delta_6C,
                          rec->delta_70, rec->delta_74};    // ebp-0x44
        guest::vec3_normalize(local);                          // ecx = esi = local

        float proj = (local[0] * c0 + local[1] * c1 + local[2] * c2) * static_cast<float>(gd);
        rec->delta_68 *= proj;
        rec->delta_6C *= proj;
        rec->delta_70 *= proj;

        float t = (position[0] * c0 + position[1] * c1 +
                   position[2] * c2) * static_cast<float>(gd);
        float e0 = emitter->field_A4 + 1.0f;
        float e1 = emitter->field_A8 + 1.0f;
        float e2 = 1.0f + emitter->field_AC;
        position[0] += c0 * e0 * t;
        position[1] += c1 * e1 * t;
        position[2] += c2 * e2 * t;
    }

finish:
    out[0] += rec->delta_68;
    out[1] += rec->delta_6C;
    out[2] += rec->delta_70;
}
// ---------------------------------------------------------------------------
// 005DE7C0 vfx_billboard_quad_from_camera_e   [reconstructed]
// Quad-triplet from-camera helper. Register ABI: EAX = object 4x4 matrix;
// stack args: [ebp+8] = vec3 accumulator, [ebp+0xC] = quad record,
// [ebp+0x10] = emitter matrix, [ebp+0x14] = particle instance. Particle
// block: basis vec4 at B, position vec3 at B+0x10; this instance uses
// B = 0x88, sub-object pointer 0xFC.
// p = object * basis + out + rec->delta; the record axis is put through the
// transpose of the object matrix; a min/max box is built around rec+0x20;
// when the plane distance is zero the box is tested by 004BFA90 and the
// distance becomes 1.0 or the data constant; 004BFAF0 interpolates a frame
// from the box; its three components are clamped by comparing them with the
// box bounds (data constant at the min bound, 1.0 at the max bound, 0
// otherwise); the frame-normal difference is normalized and projected, and
// the result scales rec->delta while the particle position is integrated.
// @lift 005DE7C0
// @this eax
// @class VfxMatrix4
// @branches 10
// @indirect 0
// @extra 0x98 0x9C 0xA0 0xA4 0xA8 0xAC 0xB0
void vfx_billboard_quad_from_camera_e(VfxMatrix4 *object, float *out, VfxQuadRecord *rec,
           VfxQuadEmitter *emitter, VfxParticle *part)
{
    float *m = object->m;                                    // EAX
    uint8_t *pb = reinterpret_cast<uint8_t *>(part);
    float *basis = reinterpret_cast<float *>(pb + 0x88);    // B
    float *position = basis + 4;                              // B+0x10

    float g992668 = *reinterpret_cast<float *>(&g_992668);    // data constant
    double gd = *reinterpret_cast<double *>(&g_A17868);       // data constant

    if (emitter->field_40 != 2)                               // +0x40
        return;

    float v0 = basis[0], v1 = basis[1], v2 = basis[2], v3 = basis[3];
    float p0 = m[0] * v0 + m[4] * v1 + m[8] * v2 + m[12] * v3;
    float p1 = m[1] * v0 + m[5] * v1 + m[9] * v2 + m[13] * v3;
    float p2 = m[2] * v0 + m[6] * v1 + m[10] * v2 + m[14] * v3;
    float p3 = 1.0f;                                         // [ebp-8]
    (void)p3;

    p0 += out[0];
    p1 += out[1];
    p2 += out[2];

    p0 += rec->delta_68;
    p1 += rec->delta_6C;
    p2 += rec->delta_70;

    float n0 = rec->axis_30 * m[0] + rec->axis_34 * m[4] +
               rec->axis_38 * m[8] + rec->axis_3C * m[12];
    float n1 = rec->axis_30 * m[1] + rec->axis_34 * m[5] +
               rec->axis_38 * m[9] + rec->axis_3C * m[13];
    float n2 = rec->axis_30 * m[2] + rec->axis_34 * m[6] +
               rec->axis_38 * m[10] + rec->axis_3C * m[14];

    float nrm[4] = {n0, n1, n2, 1.0f};                      // ebp-0x14
    float box_min[3];                                     // ebp-0x34
    float box_max[3];                                     // ebp-0x44
    float frame[4];                                       // ebp-0x54
    box_min[0] = n0 - rec->vec_20;
    box_min[1] = n1 - rec->vec_24;
    box_min[2] = n2 - rec->vec_28;
    box_max[0] = n0 + rec->vec_20;
    box_max[1] = n1 + rec->vec_24;
    box_max[2] = n2 + rec->vec_28;

    if (rec->plane_64 == 0.0f) {
        uint8_t hit = guest::fpu_leaf_004BFA90(nrm, box_min, box_max);
        rec->plane_64 = hit ? 1.0f : g992668;
    }

    uint8_t ok = guest::mat3_interpolate(
        frame, box_min, box_max, &rec->scale_50, nrm, pb + 0xFC);
    if (ok == 0)
        goto finish;   // 005DC7E7

    {
        float c0 = 0.0f, c1 = 0.0f, c2 = 0.0f;                // ebp-0x24/-0x20/-0x1c
        if (frame[0] == box_min[0])
            c0 = g992668;
        else if (frame[1] == box_min[1])
            c1 = g992668;
        else if (frame[2] == box_min[2])
            c2 = g992668;
        else {
            if (frame[0] == box_max[0])
                c0 = 1.0f;
            if (frame[1] == box_max[1])
                c1 = 1.0f;
            if (frame[2] == box_max[2])
                c2 = 1.0f;
        }

        // fsubrp/fsubr transfer pairs (lift order: st(N) := st0 - st(N)).
        rec->delta_68 = p0 - frame[0];
        rec->delta_6C = p1 - frame[2];
        rec->delta_70 = p2 - frame[1];
        rec->delta_74 = rec->delta_74;   // +0x74 read into the local vec4

        float local[4] = {rec->delta_68, rec->delta_6C,
                          rec->delta_70, rec->delta_74};    // ebp-0x44
        guest::vec3_normalize(local);                          // ecx = esi = local

        float proj = (local[0] * c0 + local[1] * c1 + local[2] * c2) * static_cast<float>(gd);
        rec->delta_68 *= proj;
        rec->delta_6C *= proj;
        rec->delta_70 *= proj;

        float t = (position[0] * c0 + position[1] * c1 +
                   position[2] * c2) * static_cast<float>(gd);
        float e0 = emitter->field_A4 + 1.0f;
        float e1 = emitter->field_A8 + 1.0f;
        float e2 = 1.0f + emitter->field_AC;
        position[0] += c0 * e0 * t;
        position[1] += c1 * e1 * t;
        position[2] += c2 * e2 * t;
    }

finish:
    out[0] += rec->delta_68;
    out[1] += rec->delta_6C;
    out[2] += rec->delta_70;
}
// ---------------------------------------------------------------------------
// 005DF300 vfx_billboard_quad_from_camera_g   [reconstructed]
// Quad-triplet from-camera helper. Register ABI: EAX = object 4x4 matrix;
// stack args: [ebp+8] = vec3 accumulator, [ebp+0xC] = quad record,
// [ebp+0x10] = emitter matrix, [ebp+0x14] = particle instance. Particle
// block: basis vec4 at B, position vec3 at B+0x10; this instance uses
// B = 0x88, sub-object pointer 0x13C.
// p = object * basis + out + rec->delta; the record axis is put through the
// transpose of the object matrix; a min/max box is built around rec+0x20;
// when the plane distance is zero the box is tested by 004BFA90 and the
// distance becomes 1.0 or the data constant; 004BFAF0 interpolates a frame
// from the box; its three components are clamped by comparing them with the
// box bounds (data constant at the min bound, 1.0 at the max bound, 0
// otherwise); the frame-normal difference is normalized and projected, and
// the result scales rec->delta while the particle position is integrated.
// @lift 005DF300
// @this eax
// @class VfxMatrix4
// @branches 10
// @indirect 0
// @extra 0x98 0x9C 0xA0 0xA4 0xA8 0xAC 0xB0
void vfx_billboard_quad_from_camera_g(VfxMatrix4 *object, float *out, VfxQuadRecord *rec,
           VfxQuadEmitter *emitter, VfxParticle *part)
{
    float *m = object->m;                                    // EAX
    uint8_t *pb = reinterpret_cast<uint8_t *>(part);
    float *basis = reinterpret_cast<float *>(pb + 0x88);    // B
    float *position = basis + 4;                              // B+0x10

    float g992668 = *reinterpret_cast<float *>(&g_992668);    // data constant
    double gd = *reinterpret_cast<double *>(&g_A17868);       // data constant

    if (emitter->field_40 != 2)                               // +0x40
        return;

    float v0 = basis[0], v1 = basis[1], v2 = basis[2], v3 = basis[3];
    float p0 = m[0] * v0 + m[4] * v1 + m[8] * v2 + m[12] * v3;
    float p1 = m[1] * v0 + m[5] * v1 + m[9] * v2 + m[13] * v3;
    float p2 = m[2] * v0 + m[6] * v1 + m[10] * v2 + m[14] * v3;
    float p3 = 1.0f;                                         // [ebp-8]
    (void)p3;

    p0 += out[0];
    p1 += out[1];
    p2 += out[2];

    p0 += rec->delta_68;
    p1 += rec->delta_6C;
    p2 += rec->delta_70;

    float n0 = rec->axis_30 * m[0] + rec->axis_34 * m[4] +
               rec->axis_38 * m[8] + rec->axis_3C * m[12];
    float n1 = rec->axis_30 * m[1] + rec->axis_34 * m[5] +
               rec->axis_38 * m[9] + rec->axis_3C * m[13];
    float n2 = rec->axis_30 * m[2] + rec->axis_34 * m[6] +
               rec->axis_38 * m[10] + rec->axis_3C * m[14];

    float nrm[4] = {n0, n1, n2, 1.0f};                      // ebp-0x14
    float box_min[3];                                     // ebp-0x34
    float box_max[3];                                     // ebp-0x44
    float frame[4];                                       // ebp-0x54
    box_min[0] = n0 - rec->vec_20;
    box_min[1] = n1 - rec->vec_24;
    box_min[2] = n2 - rec->vec_28;
    box_max[0] = n0 + rec->vec_20;
    box_max[1] = n1 + rec->vec_24;
    box_max[2] = n2 + rec->vec_28;

    if (rec->plane_64 == 0.0f) {
        uint8_t hit = guest::fpu_leaf_004BFA90(nrm, box_min, box_max);
        rec->plane_64 = hit ? 1.0f : g992668;
    }

    uint8_t ok = guest::mat3_interpolate(
        frame, box_min, box_max, &rec->scale_50, nrm, pb + 0x13C);
    if (ok == 0)
        goto finish;   // 005DC7E7

    {
        float c0 = 0.0f, c1 = 0.0f, c2 = 0.0f;                // ebp-0x24/-0x20/-0x1c
        if (frame[0] == box_min[0])
            c0 = g992668;
        else if (frame[1] == box_min[1])
            c1 = g992668;
        else if (frame[2] == box_min[2])
            c2 = g992668;
        else {
            if (frame[0] == box_max[0])
                c0 = 1.0f;
            if (frame[1] == box_max[1])
                c1 = 1.0f;
            if (frame[2] == box_max[2])
                c2 = 1.0f;
        }

        // fsubrp/fsubr transfer pairs (lift order: st(N) := st0 - st(N)).
        rec->delta_68 = p0 - frame[0];
        rec->delta_6C = p1 - frame[2];
        rec->delta_70 = p2 - frame[1];
        rec->delta_74 = rec->delta_74;   // +0x74 read into the local vec4

        float local[4] = {rec->delta_68, rec->delta_6C,
                          rec->delta_70, rec->delta_74};    // ebp-0x44
        guest::vec3_normalize(local);                          // ecx = esi = local

        float proj = (local[0] * c0 + local[1] * c1 + local[2] * c2) * static_cast<float>(gd);
        rec->delta_68 *= proj;
        rec->delta_6C *= proj;
        rec->delta_70 *= proj;

        float t = (position[0] * c0 + position[1] * c1 +
                   position[2] * c2) * static_cast<float>(gd);
        float e0 = emitter->field_A4 + 1.0f;
        float e1 = emitter->field_A8 + 1.0f;
        float e2 = 1.0f + emitter->field_AC;
        position[0] += c0 * e0 * t;
        position[1] += c1 * e1 * t;
        position[2] += c2 * e2 * t;
    }

finish:
    out[0] += rec->delta_68;
    out[1] += rec->delta_6C;
    out[2] += rec->delta_70;
}
}
