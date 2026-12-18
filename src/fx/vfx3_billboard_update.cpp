// vfx3_billboard_update.cpp - B14-fx continuation 3, group `vfx`.
// Billboard position-update family, reconstructed from the lifted bodies
// (lift/<VA>.c) following docs/validation/decomp/2026-12-17/pilot/METHOD.md.
//
// Four instances of one template: identical instruction sequence, differing
// only in the basis-matrix offsets (one divisor dword and four axis floats).
#include "mkdx/fx/vfx3.h"
namespace mkdx::fx {
// ---------------------------------------------------------------------------
// 004C54F0 vfx_billboard_helper_004C54F0   [reconstructed]
// Billboard position update. Register ABI: ECX = object 4x4 matrix,
// EAX = quad/camera matrix, EDI = particle position record, EBX = basis
// matrix ([ebp+0x14]); stack: [ebp+8] = vec3 accumulator, [ebp+0xC] = config
// (byte +0x2D gate, byte +0x60 flag, dword +0x70), [ebp+0x10] = delta.
// This instance's basis fields: divisor +0x04, axis +0x64..
// +0x70. The delta argument is 'v' (the float itself).
//  - t = ECX columns dotted with the basis axis; t.xyz += particle +0x00..08
//    and += accumulator; d = EAX columns dotted with particle +0x40..0x4C;
//  - when config +0x70: if the range test on particle +0x30 fails, skip;
//  - normalize t.xyz, scale by particle +0x50 (divided by the basis divisor
//    when config byte +0x60), multiply by delta, add to particle +0x10..18;
//  - particle +0x00..08 += +0x10..18; accumulator += particle +0x00..08.
// @lift 004C54F0
// @this ebx
// @class VfxBasisMatrix
// @branches 4
// @indirect 0
void vfx_billboard_helper_004C54F0(float *out, VfxBillboardConfig *cfg, float delta,
            const VfxMatrix4 *object, const VfxQuadMatrix *quad,
            VfxParticle *part, VfxBasisMatrix *basis)
{
    if (cfg->flag_2D == 0)                        // +0x2D
        return;

    float t0 = object->m[0x10] * basis->axis_68 +    // +0x68
               object->m[0x00] * basis->axis_64 +    // +0x64
               object->m[0x20] * basis->axis_6C +    // +0x6C
               object->m[0x30] * basis->axis_70;     // +0x70
    float t1 = object->m[0x14] * basis->axis_68 +
               object->m[0x04] * basis->axis_64 +
               object->m[0x24] * basis->axis_6C +
               object->m[0x34] * basis->axis_70;
    float t2 = object->m[0x18] * basis->axis_68 +
               object->m[0x08] * basis->axis_64 +
               object->m[0x28] * basis->axis_6C +
               object->m[0x38] * basis->axis_70;
    float t3 = object->m[0x1C] * basis->axis_68 +
               object->m[0x0C] * basis->axis_64 +
               object->m[0x2C] * basis->axis_6C +
               object->m[0x3C] * basis->axis_70;

    t0 += part->field_00;                        // +0x00
    t1 += part->field_04;                        // +0x04
    t2 += part->field_08;                        // +0x08
    t0 += out[0];
    t1 += out[1];
    t2 += out[2];

    (void)t3;  // computed by the original, not consumed
    float d0 = quad->m[0x50] * part->field_44 +   // +0x50, +0x44
               quad->m[0x40] * part->field_40 +   // +0x40, +0x40
               quad->m[0x60] * part->field_48 +   // +0x60, +0x48
               quad->m[0x70] * part->field_4C;    // +0x70, +0x4C
    float d1 = quad->m[0x44] * part->field_40 +
               quad->m[0x54] * part->field_44 +
               quad->m[0x64] * part->field_48 +
               quad->m[0x74] * part->field_4C;
    float d2 = quad->m[0x48] * part->field_40 +
               quad->m[0x58] * part->field_44 +
               quad->m[0x68] * part->field_48 +
               quad->m[0x78] * part->field_4C;
    float d3 = quad->m[0x4C] * part->field_40 +
               quad->m[0x5C] * part->field_44 +
               quad->m[0x6C] * part->field_48 +
               quad->m[0x7C] * part->field_4C;

    (void)d1; (void)d2; (void)d3;  // computed by the original, not consumed
    if (cfg->field_70 != 0) {                     // +0x70
        if (!guest::vec3_pair_range_test_004D38E0(
                reinterpret_cast<Vec3Fields *>(reinterpret_cast<uint8_t *>(part) + 0x30),
                &d0, &t0))                        // ECX = part+0x30, EDX = d, ESI = t
            goto tail;
    }

    guest::vec3_normalize(&t0);                   // ESI = &t
    {
        float scale = part->scale_50;             // +0x50
        if (cfg->flag_60 != 0)                    // +0x60
            scale /= basis->divisor_04;    // +0x04
        float f = scale * delta;
        float s0 = t0 * f;
        float s1 = t1 * f;
        float s2 = t2 * f;
        part->field_10 += s0;                     // +0x10
        part->field_14 += s1;                     // +0x14
        part->field_18 += s2;                     // +0x18
    }

tail:
    part->field_00 += part->field_10;             // +0x00, +0x10
    part->field_04 += part->field_14;             // +0x04, +0x14
    part->field_08 += part->field_18;             // +0x08, +0x18
    out[0] += part->field_00;
    out[1] += part->field_04;
    out[2] += part->field_08;
}
// ---------------------------------------------------------------------------
// 004D7BB0 vfx_billboard_helper_004D7BB0   [reconstructed]
// Billboard position update. Register ABI: ECX = object 4x4 matrix,
// EAX = quad/camera matrix, EDI = particle position record, EBX = basis
// matrix ([ebp+0x14]); stack: [ebp+8] = vec3 accumulator, [ebp+0xC] = config
// (byte +0x2D gate, byte +0x60 flag, dword +0x70), [ebp+0x10] = delta.
// This instance's basis fields: divisor +0x18, axis +0x78..
// +0x84. The delta argument is 'v' (the float itself).
//  - t = ECX columns dotted with the basis axis; t.xyz += particle +0x00..08
//    and += accumulator; d = EAX columns dotted with particle +0x40..0x4C;
//  - when config +0x70: if the range test on particle +0x30 fails, skip;
//  - normalize t.xyz, scale by particle +0x50 (divided by the basis divisor
//    when config byte +0x60), multiply by delta, add to particle +0x10..18;
//  - particle +0x00..08 += +0x10..18; accumulator += particle +0x00..08.
// @lift 004D7BB0
// @this ebx
// @class VfxBasisMatrix
// @branches 4
// @indirect 0
void vfx_billboard_helper_004D7BB0(float *out, VfxBillboardConfig *cfg, float delta,
            const VfxMatrix4 *object, const VfxQuadMatrix *quad,
            VfxParticle *part, VfxBasisMatrix *basis)
{
    if (cfg->flag_2D == 0)                        // +0x2D
        return;

    float t0 = object->m[0x10] * basis->axis_7C +    // +0x7C
               object->m[0x00] * basis->axis_78 +    // +0x78
               object->m[0x20] * basis->axis_80 +    // +0x80
               object->m[0x30] * basis->axis_84;     // +0x84
    float t1 = object->m[0x14] * basis->axis_7C +
               object->m[0x04] * basis->axis_78 +
               object->m[0x24] * basis->axis_80 +
               object->m[0x34] * basis->axis_84;
    float t2 = object->m[0x18] * basis->axis_7C +
               object->m[0x08] * basis->axis_78 +
               object->m[0x28] * basis->axis_80 +
               object->m[0x38] * basis->axis_84;
    float t3 = object->m[0x1C] * basis->axis_7C +
               object->m[0x0C] * basis->axis_78 +
               object->m[0x2C] * basis->axis_80 +
               object->m[0x3C] * basis->axis_84;

    t0 += part->field_00;                        // +0x00
    t1 += part->field_04;                        // +0x04
    t2 += part->field_08;                        // +0x08
    t0 += out[0];
    t1 += out[1];
    t2 += out[2];

    (void)t3;  // computed by the original, not consumed
    float d0 = quad->m[0x50] * part->field_44 +   // +0x50, +0x44
               quad->m[0x40] * part->field_40 +   // +0x40, +0x40
               quad->m[0x60] * part->field_48 +   // +0x60, +0x48
               quad->m[0x70] * part->field_4C;    // +0x70, +0x4C
    float d1 = quad->m[0x44] * part->field_40 +
               quad->m[0x54] * part->field_44 +
               quad->m[0x64] * part->field_48 +
               quad->m[0x74] * part->field_4C;
    float d2 = quad->m[0x48] * part->field_40 +
               quad->m[0x58] * part->field_44 +
               quad->m[0x68] * part->field_48 +
               quad->m[0x78] * part->field_4C;
    float d3 = quad->m[0x4C] * part->field_40 +
               quad->m[0x5C] * part->field_44 +
               quad->m[0x6C] * part->field_48 +
               quad->m[0x7C] * part->field_4C;

    (void)d1; (void)d2; (void)d3;  // computed by the original, not consumed
    if (cfg->field_70 != 0) {                     // +0x70
        if (!guest::vec3_pair_range_test_004D38E0(
                reinterpret_cast<Vec3Fields *>(reinterpret_cast<uint8_t *>(part) + 0x30),
                &d0, &t0))                        // ECX = part+0x30, EDX = d, ESI = t
            goto tail;
    }

    guest::vec3_normalize(&t0);                   // ESI = &t
    {
        float scale = part->scale_50;             // +0x50
        if (cfg->flag_60 != 0)                    // +0x60
            scale /= basis->divisor_18;    // +0x18
        float f = scale * delta;
        float s0 = t0 * f;
        float s1 = t1 * f;
        float s2 = t2 * f;
        part->field_10 += s0;                     // +0x10
        part->field_14 += s1;                     // +0x14
        part->field_18 += s2;                     // +0x18
    }

tail:
    part->field_00 += part->field_10;             // +0x00, +0x10
    part->field_04 += part->field_14;             // +0x04, +0x14
    part->field_08 += part->field_18;             // +0x08, +0x18
    out[0] += part->field_00;
    out[1] += part->field_04;
    out[2] += part->field_08;
}
// ---------------------------------------------------------------------------
// 005D7290 network__helper_005D7290   [reconstructed]
// Billboard position update. Register ABI: ECX = object 4x4 matrix,
// EAX = quad/camera matrix, EDI = particle position record, EBX = basis
// matrix ([ebp+0x14]); stack: [ebp+8] = vec3 accumulator, [ebp+0xC] = config
// (byte +0x2D gate, byte +0x60 flag, dword +0x70), [ebp+0x10] = delta.
// This instance's basis fields: divisor +0x28, axis +0x88..
// +0x94. The delta argument is 'v' (the float itself).
//  - t = ECX columns dotted with the basis axis; t.xyz += particle +0x00..08
//    and += accumulator; d = EAX columns dotted with particle +0x40..0x4C;
//  - when config +0x70: if the range test on particle +0x30 fails, skip;
//  - normalize t.xyz, scale by particle +0x50 (divided by the basis divisor
//    when config byte +0x60), multiply by delta, add to particle +0x10..18;
//  - particle +0x00..08 += +0x10..18; accumulator += particle +0x00..08.
// @lift 005D7290
// @this ebx
// @class VfxBasisMatrix
// @branches 4
// @indirect 0
void network__helper_005D7290(float *out, VfxBillboardConfig *cfg, float delta,
            const VfxMatrix4 *object, const VfxQuadMatrix *quad,
            VfxParticle *part, VfxBasisMatrix *basis)
{
    if (cfg->flag_2D == 0)                        // +0x2D
        return;

    float t0 = object->m[0x10] * basis->axis_8C +    // +0x8C
               object->m[0x00] * basis->axis_88 +    // +0x88
               object->m[0x20] * basis->axis_90 +    // +0x90
               object->m[0x30] * basis->axis_94;     // +0x94
    float t1 = object->m[0x14] * basis->axis_8C +
               object->m[0x04] * basis->axis_88 +
               object->m[0x24] * basis->axis_90 +
               object->m[0x34] * basis->axis_94;
    float t2 = object->m[0x18] * basis->axis_8C +
               object->m[0x08] * basis->axis_88 +
               object->m[0x28] * basis->axis_90 +
               object->m[0x38] * basis->axis_94;
    float t3 = object->m[0x1C] * basis->axis_8C +
               object->m[0x0C] * basis->axis_88 +
               object->m[0x2C] * basis->axis_90 +
               object->m[0x3C] * basis->axis_94;

    t0 += part->field_00;                        // +0x00
    t1 += part->field_04;                        // +0x04
    t2 += part->field_08;                        // +0x08
    t0 += out[0];
    t1 += out[1];
    t2 += out[2];

    (void)t3;  // computed by the original, not consumed
    float d0 = quad->m[0x50] * part->field_44 +   // +0x50, +0x44
               quad->m[0x40] * part->field_40 +   // +0x40, +0x40
               quad->m[0x60] * part->field_48 +   // +0x60, +0x48
               quad->m[0x70] * part->field_4C;    // +0x70, +0x4C
    float d1 = quad->m[0x44] * part->field_40 +
               quad->m[0x54] * part->field_44 +
               quad->m[0x64] * part->field_48 +
               quad->m[0x74] * part->field_4C;
    float d2 = quad->m[0x48] * part->field_40 +
               quad->m[0x58] * part->field_44 +
               quad->m[0x68] * part->field_48 +
               quad->m[0x78] * part->field_4C;
    float d3 = quad->m[0x4C] * part->field_40 +
               quad->m[0x5C] * part->field_44 +
               quad->m[0x6C] * part->field_48 +
               quad->m[0x7C] * part->field_4C;

    (void)d1; (void)d2; (void)d3;  // computed by the original, not consumed
    if (cfg->field_70 != 0) {                     // +0x70
        if (!guest::vec3_pair_range_test_004D38E0(
                reinterpret_cast<Vec3Fields *>(reinterpret_cast<uint8_t *>(part) + 0x30),
                &d0, &t0))                        // ECX = part+0x30, EDX = d, ESI = t
            goto tail;
    }

    guest::vec3_normalize(&t0);                   // ESI = &t
    {
        float scale = part->scale_50;             // +0x50
        if (cfg->flag_60 != 0)                    // +0x60
            scale /= basis->divisor_28;    // +0x28
        float f = scale * delta;
        float s0 = t0 * f;
        float s1 = t1 * f;
        float s2 = t2 * f;
        part->field_10 += s0;                     // +0x10
        part->field_14 += s1;                     // +0x14
        part->field_18 += s2;                     // +0x18
    }

tail:
    part->field_00 += part->field_10;             // +0x00, +0x10
    part->field_04 += part->field_14;             // +0x04, +0x14
    part->field_08 += part->field_18;             // +0x08, +0x18
    out[0] += part->field_00;
    out[1] += part->field_04;
    out[2] += part->field_08;
}
// ---------------------------------------------------------------------------
// 005D7E10 vfx_billboard_helper_005D7E10   [reconstructed]
// Billboard position update. Register ABI: ECX = object 4x4 matrix,
// EAX = quad/camera matrix, EDI = particle position record, EBX = basis
// matrix ([ebp+0x14]); stack: [ebp+8] = vec3 accumulator, [ebp+0xC] = config
// (byte +0x2D gate, byte +0x60 flag, dword +0x70), [ebp+0x10] = delta.
// This instance's basis fields: divisor +0x28, axis +0x40..
// +0x4C. The delta argument is 'v' (the float itself).
//  - t = ECX columns dotted with the basis axis; t.xyz += particle +0x00..08
//    and += accumulator; d = EAX columns dotted with particle +0x40..0x4C;
//  - when config +0x70: if the range test on particle +0x30 fails, skip;
//  - normalize t.xyz, scale by particle +0x50 (divided by the basis divisor
//    when config byte +0x60), multiply by delta, add to particle +0x10..18;
//  - particle +0x00..08 += +0x10..18; accumulator += particle +0x00..08.
// @lift 005D7E10
// @this ebx
// @class VfxBasisMatrix
// @branches 4
// @indirect 0
void vfx_billboard_helper_005D7E10(float *out, VfxBillboardConfig *cfg, float delta,
            const VfxMatrix4 *object, const VfxQuadMatrix *quad,
            VfxParticle *part, VfxBasisMatrix *basis)
{
    if (cfg->flag_2D == 0)                        // +0x2D
        return;

    float t0 = object->m[0x10] * basis->axis_44 +    // +0x44
               object->m[0x00] * basis->axis_40 +    // +0x40
               object->m[0x20] * basis->axis_48 +    // +0x48
               object->m[0x30] * basis->axis_4C;     // +0x4C
    float t1 = object->m[0x14] * basis->axis_44 +
               object->m[0x04] * basis->axis_40 +
               object->m[0x24] * basis->axis_48 +
               object->m[0x34] * basis->axis_4C;
    float t2 = object->m[0x18] * basis->axis_44 +
               object->m[0x08] * basis->axis_40 +
               object->m[0x28] * basis->axis_48 +
               object->m[0x38] * basis->axis_4C;
    float t3 = object->m[0x1C] * basis->axis_44 +
               object->m[0x0C] * basis->axis_40 +
               object->m[0x2C] * basis->axis_48 +
               object->m[0x3C] * basis->axis_4C;

    t0 += part->field_00;                        // +0x00
    t1 += part->field_04;                        // +0x04
    t2 += part->field_08;                        // +0x08
    t0 += out[0];
    t1 += out[1];
    t2 += out[2];

    (void)t3;  // computed by the original, not consumed
    float d0 = quad->m[0x50] * part->field_44 +   // +0x50, +0x44
               quad->m[0x40] * part->field_40 +   // +0x40, +0x40
               quad->m[0x60] * part->field_48 +   // +0x60, +0x48
               quad->m[0x70] * part->field_4C;    // +0x70, +0x4C
    float d1 = quad->m[0x44] * part->field_40 +
               quad->m[0x54] * part->field_44 +
               quad->m[0x64] * part->field_48 +
               quad->m[0x74] * part->field_4C;
    float d2 = quad->m[0x48] * part->field_40 +
               quad->m[0x58] * part->field_44 +
               quad->m[0x68] * part->field_48 +
               quad->m[0x78] * part->field_4C;
    float d3 = quad->m[0x4C] * part->field_40 +
               quad->m[0x5C] * part->field_44 +
               quad->m[0x6C] * part->field_48 +
               quad->m[0x7C] * part->field_4C;

    (void)d1; (void)d2; (void)d3;  // computed by the original, not consumed
    if (cfg->field_70 != 0) {                     // +0x70
        if (!guest::vec3_pair_range_test_004D38E0(
                reinterpret_cast<Vec3Fields *>(reinterpret_cast<uint8_t *>(part) + 0x30),
                &d0, &t0))                        // ECX = part+0x30, EDX = d, ESI = t
            goto tail;
    }

    guest::vec3_normalize(&t0);                   // ESI = &t
    {
        float scale = part->scale_50;             // +0x50
        if (cfg->flag_60 != 0)                    // +0x60
            scale /= basis->divisor_28;    // +0x28
        float f = scale * delta;
        float s0 = t0 * f;
        float s1 = t1 * f;
        float s2 = t2 * f;
        part->field_10 += s0;                     // +0x10
        part->field_14 += s1;                     // +0x14
        part->field_18 += s2;                     // +0x18
    }

tail:
    part->field_00 += part->field_10;             // +0x00, +0x10
    part->field_04 += part->field_14;             // +0x04, +0x14
    part->field_08 += part->field_18;             // +0x08, +0x18
    out[0] += part->field_00;
    out[1] += part->field_04;
    out[2] += part->field_08;
}
// ---------------------------------------------------------------------------
// 004C5CB0 vfx_billboard_helper_004C5CB0   [reconstructed]
// Billboard position update. Register ABI: ECX = object 4x4 matrix,
// EAX = quad/camera matrix, EDI = particle position record, EBX = basis
// matrix ([ebp+0x14]); stack: [ebp+8] = vec3 accumulator, [ebp+0xC] = config
// (byte +0x2D gate, byte +0x60 flag, dword +0x70), [ebp+0x10] = delta.
// This instance's basis fields: divisor +0x04, axis +0x64..
// +0x70. The delta argument is 'p' (a pointer, [ptr+0x18] is used).
//  - t = ECX columns dotted with the basis axis; t.xyz += particle +0x00..08
//    and += accumulator; d = EAX columns dotted with particle +0x40..0x4C;
//  - when config +0x70: if the range test on particle +0x30 fails, skip;
//  - normalize t.xyz, scale by particle +0x50 (divided by the basis divisor
//    when config byte +0x60), multiply by delta, add to particle +0x10..18;
//  - particle +0x00..08 += +0x10..18; accumulator += particle +0x00..08.
// @lift 004C5CB0
// @this ebx
// @class VfxBasisMatrix
// @branches 4
// @indirect 0
void vfx_billboard_helper_004C5CB0(float *out, VfxBillboardConfig *cfg, VfxDelta * delta,
            const VfxMatrix4 *object, const VfxQuadMatrix *quad,
            VfxParticle *part, VfxBasisMatrix *basis)
{
    if (cfg->flag_2D == 0)                        // +0x2D
        return;

    float t0 = object->m[0x10] * basis->axis_68 +    // +0x68
               object->m[0x00] * basis->axis_64 +    // +0x64
               object->m[0x20] * basis->axis_6C +    // +0x6C
               object->m[0x30] * basis->axis_70;     // +0x70
    float t1 = object->m[0x14] * basis->axis_68 +
               object->m[0x04] * basis->axis_64 +
               object->m[0x24] * basis->axis_6C +
               object->m[0x34] * basis->axis_70;
    float t2 = object->m[0x18] * basis->axis_68 +
               object->m[0x08] * basis->axis_64 +
               object->m[0x28] * basis->axis_6C +
               object->m[0x38] * basis->axis_70;
    float t3 = object->m[0x1C] * basis->axis_68 +
               object->m[0x0C] * basis->axis_64 +
               object->m[0x2C] * basis->axis_6C +
               object->m[0x3C] * basis->axis_70;

    t0 += part->field_00;                        // +0x00
    t1 += part->field_04;                        // +0x04
    t2 += part->field_08;                        // +0x08
    t0 += out[0];
    t1 += out[1];
    t2 += out[2];

    (void)t3;  // computed by the original, not consumed
    float d0 = quad->m[0x50] * part->field_44 +   // +0x50, +0x44
               quad->m[0x40] * part->field_40 +   // +0x40, +0x40
               quad->m[0x60] * part->field_48 +   // +0x60, +0x48
               quad->m[0x70] * part->field_4C;    // +0x70, +0x4C
    float d1 = quad->m[0x44] * part->field_40 +
               quad->m[0x54] * part->field_44 +
               quad->m[0x64] * part->field_48 +
               quad->m[0x74] * part->field_4C;
    float d2 = quad->m[0x48] * part->field_40 +
               quad->m[0x58] * part->field_44 +
               quad->m[0x68] * part->field_48 +
               quad->m[0x78] * part->field_4C;
    float d3 = quad->m[0x4C] * part->field_40 +
               quad->m[0x5C] * part->field_44 +
               quad->m[0x6C] * part->field_48 +
               quad->m[0x7C] * part->field_4C;

    (void)d1; (void)d2; (void)d3;  // computed by the original, not consumed
    if (cfg->field_70 != 0) {                     // +0x70
        if (!guest::vec3_pair_range_test_004D38E0(
                reinterpret_cast<Vec3Fields *>(reinterpret_cast<uint8_t *>(part) + 0x30),
                &d0, &t0))                        // ECX = part+0x30, EDX = d, ESI = t
            goto tail;
    }

    guest::vec3_normalize(&t0);                   // ESI = &t
    {
        float scale = part->scale_50;             // +0x50
        if (cfg->flag_60 != 0)                    // +0x60
            scale /= basis->divisor_04;    // +0x04
        float f = scale * delta->field_18;
        float s0 = t0 * f;
        float s1 = t1 * f;
        float s2 = t2 * f;
        part->field_10 += s0;                     // +0x10
        part->field_14 += s1;                     // +0x14
        part->field_18 += s2;                     // +0x18
    }

tail:
    part->field_00 += part->field_10;             // +0x00, +0x10
    part->field_04 += part->field_14;             // +0x04, +0x14
    part->field_08 += part->field_18;             // +0x08, +0x18
    out[0] += part->field_00;
    out[1] += part->field_04;
    out[2] += part->field_08;
}
// ---------------------------------------------------------------------------
// 004D85F0 vfx_billboard_helper_004D85F0   [reconstructed]
// Billboard position update. Register ABI: ECX = object 4x4 matrix,
// EAX = quad/camera matrix, EDI = particle position record, EBX = basis
// matrix ([ebp+0x14]); stack: [ebp+8] = vec3 accumulator, [ebp+0xC] = config
// (byte +0x2D gate, byte +0x60 flag, dword +0x70), [ebp+0x10] = delta.
// This instance's basis fields: divisor +0x18, axis +0x78..
// +0x84. The delta argument is 'p' (a pointer, [ptr+0x18] is used).
//  - t = ECX columns dotted with the basis axis; t.xyz += particle +0x00..08
//    and += accumulator; d = EAX columns dotted with particle +0x40..0x4C;
//  - when config +0x70: if the range test on particle +0x30 fails, skip;
//  - normalize t.xyz, scale by particle +0x50 (divided by the basis divisor
//    when config byte +0x60), multiply by delta, add to particle +0x10..18;
//  - particle +0x00..08 += +0x10..18; accumulator += particle +0x00..08.
// @lift 004D85F0
// @this ebx
// @class VfxBasisMatrix
// @branches 4
// @indirect 0
void vfx_billboard_helper_004D85F0(float *out, VfxBillboardConfig *cfg, VfxDelta * delta,
            const VfxMatrix4 *object, const VfxQuadMatrix *quad,
            VfxParticle *part, VfxBasisMatrix *basis)
{
    if (cfg->flag_2D == 0)                        // +0x2D
        return;

    float t0 = object->m[0x10] * basis->axis_7C +    // +0x7C
               object->m[0x00] * basis->axis_78 +    // +0x78
               object->m[0x20] * basis->axis_80 +    // +0x80
               object->m[0x30] * basis->axis_84;     // +0x84
    float t1 = object->m[0x14] * basis->axis_7C +
               object->m[0x04] * basis->axis_78 +
               object->m[0x24] * basis->axis_80 +
               object->m[0x34] * basis->axis_84;
    float t2 = object->m[0x18] * basis->axis_7C +
               object->m[0x08] * basis->axis_78 +
               object->m[0x28] * basis->axis_80 +
               object->m[0x38] * basis->axis_84;
    float t3 = object->m[0x1C] * basis->axis_7C +
               object->m[0x0C] * basis->axis_78 +
               object->m[0x2C] * basis->axis_80 +
               object->m[0x3C] * basis->axis_84;

    t0 += part->field_00;                        // +0x00
    t1 += part->field_04;                        // +0x04
    t2 += part->field_08;                        // +0x08
    t0 += out[0];
    t1 += out[1];
    t2 += out[2];

    (void)t3;  // computed by the original, not consumed
    float d0 = quad->m[0x50] * part->field_44 +   // +0x50, +0x44
               quad->m[0x40] * part->field_40 +   // +0x40, +0x40
               quad->m[0x60] * part->field_48 +   // +0x60, +0x48
               quad->m[0x70] * part->field_4C;    // +0x70, +0x4C
    float d1 = quad->m[0x44] * part->field_40 +
               quad->m[0x54] * part->field_44 +
               quad->m[0x64] * part->field_48 +
               quad->m[0x74] * part->field_4C;
    float d2 = quad->m[0x48] * part->field_40 +
               quad->m[0x58] * part->field_44 +
               quad->m[0x68] * part->field_48 +
               quad->m[0x78] * part->field_4C;
    float d3 = quad->m[0x4C] * part->field_40 +
               quad->m[0x5C] * part->field_44 +
               quad->m[0x6C] * part->field_48 +
               quad->m[0x7C] * part->field_4C;

    (void)d1; (void)d2; (void)d3;  // computed by the original, not consumed
    if (cfg->field_70 != 0) {                     // +0x70
        if (!guest::vec3_pair_range_test_004D38E0(
                reinterpret_cast<Vec3Fields *>(reinterpret_cast<uint8_t *>(part) + 0x30),
                &d0, &t0))                        // ECX = part+0x30, EDX = d, ESI = t
            goto tail;
    }

    guest::vec3_normalize(&t0);                   // ESI = &t
    {
        float scale = part->scale_50;             // +0x50
        if (cfg->flag_60 != 0)                    // +0x60
            scale /= basis->divisor_18;    // +0x18
        float f = scale * delta->field_18;
        float s0 = t0 * f;
        float s1 = t1 * f;
        float s2 = t2 * f;
        part->field_10 += s0;                     // +0x10
        part->field_14 += s1;                     // +0x14
        part->field_18 += s2;                     // +0x18
    }

tail:
    part->field_00 += part->field_10;             // +0x00, +0x10
    part->field_04 += part->field_14;             // +0x04, +0x14
    part->field_08 += part->field_18;             // +0x08, +0x18
    out[0] += part->field_00;
    out[1] += part->field_04;
    out[2] += part->field_08;
}
// ---------------------------------------------------------------------------
// 005D8910 vfx_billboard_helper_005D8910   [reconstructed]
// Billboard position update. Register ABI: ECX = object 4x4 matrix,
// EAX = quad/camera matrix, EDI = particle position record, EBX = basis
// matrix ([ebp+0x14]); stack: [ebp+8] = vec3 accumulator, [ebp+0xC] = config
// (byte +0x2D gate, byte +0x60 flag, dword +0x70), [ebp+0x10] = delta.
// This instance's basis fields: divisor +0x28, axis +0x40..
// +0x4C. The delta argument is 'p' (a pointer, [ptr+0x18] is used).
//  - t = ECX columns dotted with the basis axis; t.xyz += particle +0x00..08
//    and += accumulator; d = EAX columns dotted with particle +0x40..0x4C;
//  - when config +0x70: if the range test on particle +0x30 fails, skip;
//  - normalize t.xyz, scale by particle +0x50 (divided by the basis divisor
//    when config byte +0x60), multiply by delta, add to particle +0x10..18;
//  - particle +0x00..08 += +0x10..18; accumulator += particle +0x00..08.
// @lift 005D8910
// @this ebx
// @class VfxBasisMatrix
// @branches 4
// @indirect 0
void vfx_billboard_helper_005D8910(float *out, VfxBillboardConfig *cfg, VfxDelta * delta,
            const VfxMatrix4 *object, const VfxQuadMatrix *quad,
            VfxParticle *part, VfxBasisMatrix *basis)
{
    if (cfg->flag_2D == 0)                        // +0x2D
        return;

    float t0 = object->m[0x10] * basis->axis_44 +    // +0x44
               object->m[0x00] * basis->axis_40 +    // +0x40
               object->m[0x20] * basis->axis_48 +    // +0x48
               object->m[0x30] * basis->axis_4C;     // +0x4C
    float t1 = object->m[0x14] * basis->axis_44 +
               object->m[0x04] * basis->axis_40 +
               object->m[0x24] * basis->axis_48 +
               object->m[0x34] * basis->axis_4C;
    float t2 = object->m[0x18] * basis->axis_44 +
               object->m[0x08] * basis->axis_40 +
               object->m[0x28] * basis->axis_48 +
               object->m[0x38] * basis->axis_4C;
    float t3 = object->m[0x1C] * basis->axis_44 +
               object->m[0x0C] * basis->axis_40 +
               object->m[0x2C] * basis->axis_48 +
               object->m[0x3C] * basis->axis_4C;

    t0 += part->field_00;                        // +0x00
    t1 += part->field_04;                        // +0x04
    t2 += part->field_08;                        // +0x08
    t0 += out[0];
    t1 += out[1];
    t2 += out[2];

    (void)t3;  // computed by the original, not consumed
    float d0 = quad->m[0x50] * part->field_44 +   // +0x50, +0x44
               quad->m[0x40] * part->field_40 +   // +0x40, +0x40
               quad->m[0x60] * part->field_48 +   // +0x60, +0x48
               quad->m[0x70] * part->field_4C;    // +0x70, +0x4C
    float d1 = quad->m[0x44] * part->field_40 +
               quad->m[0x54] * part->field_44 +
               quad->m[0x64] * part->field_48 +
               quad->m[0x74] * part->field_4C;
    float d2 = quad->m[0x48] * part->field_40 +
               quad->m[0x58] * part->field_44 +
               quad->m[0x68] * part->field_48 +
               quad->m[0x78] * part->field_4C;
    float d3 = quad->m[0x4C] * part->field_40 +
               quad->m[0x5C] * part->field_44 +
               quad->m[0x6C] * part->field_48 +
               quad->m[0x7C] * part->field_4C;

    (void)d1; (void)d2; (void)d3;  // computed by the original, not consumed
    if (cfg->field_70 != 0) {                     // +0x70
        if (!guest::vec3_pair_range_test_004D38E0(
                reinterpret_cast<Vec3Fields *>(reinterpret_cast<uint8_t *>(part) + 0x30),
                &d0, &t0))                        // ECX = part+0x30, EDX = d, ESI = t
            goto tail;
    }

    guest::vec3_normalize(&t0);                   // ESI = &t
    {
        float scale = part->scale_50;             // +0x50
        if (cfg->flag_60 != 0)                    // +0x60
            scale /= basis->divisor_28;    // +0x28
        float f = scale * delta->field_18;
        float s0 = t0 * f;
        float s1 = t1 * f;
        float s2 = t2 * f;
        part->field_10 += s0;                     // +0x10
        part->field_14 += s1;                     // +0x14
        part->field_18 += s2;                     // +0x18
    }

tail:
    part->field_00 += part->field_10;             // +0x00, +0x10
    part->field_04 += part->field_14;             // +0x04, +0x14
    part->field_08 += part->field_18;             // +0x08, +0x18
    out[0] += part->field_00;
    out[1] += part->field_04;
    out[2] += part->field_08;
}
// ---------------------------------------------------------------------------
// 005D9B00 network__helper_005D9B00   [reconstructed]
// Billboard position update. Register ABI: ECX = object 4x4 matrix,
// EAX = quad/camera matrix, EDI = particle position record, EBX = basis
// matrix ([ebp+0x14]); stack: [ebp+8] = vec3 accumulator, [ebp+0xC] = config
// (byte +0x2D gate, byte +0x60 flag, dword +0x70), [ebp+0x10] = delta.
// This instance's basis fields: divisor +0x28, axis +0x88..
// +0x94. The delta argument is 'p' (a pointer, [ptr+0x18] is used).
//  - t = ECX columns dotted with the basis axis; t.xyz += particle +0x00..08
//    and += accumulator; d = EAX columns dotted with particle +0x40..0x4C;
//  - when config +0x70: if the range test on particle +0x30 fails, skip;
//  - normalize t.xyz, scale by particle +0x50 (divided by the basis divisor
//    when config byte +0x60), multiply by delta, add to particle +0x10..18;
//  - particle +0x00..08 += +0x10..18; accumulator += particle +0x00..08.
// @lift 005D9B00
// @this ebx
// @class VfxBasisMatrix
// @branches 4
// @indirect 0
void network__helper_005D9B00(float *out, VfxBillboardConfig *cfg, VfxDelta * delta,
            const VfxMatrix4 *object, const VfxQuadMatrix *quad,
            VfxParticle *part, VfxBasisMatrix *basis)
{
    if (cfg->flag_2D == 0)                        // +0x2D
        return;

    float t0 = object->m[0x10] * basis->axis_8C +    // +0x8C
               object->m[0x00] * basis->axis_88 +    // +0x88
               object->m[0x20] * basis->axis_90 +    // +0x90
               object->m[0x30] * basis->axis_94;     // +0x94
    float t1 = object->m[0x14] * basis->axis_8C +
               object->m[0x04] * basis->axis_88 +
               object->m[0x24] * basis->axis_90 +
               object->m[0x34] * basis->axis_94;
    float t2 = object->m[0x18] * basis->axis_8C +
               object->m[0x08] * basis->axis_88 +
               object->m[0x28] * basis->axis_90 +
               object->m[0x38] * basis->axis_94;
    float t3 = object->m[0x1C] * basis->axis_8C +
               object->m[0x0C] * basis->axis_88 +
               object->m[0x2C] * basis->axis_90 +
               object->m[0x3C] * basis->axis_94;

    t0 += part->field_00;                        // +0x00
    t1 += part->field_04;                        // +0x04
    t2 += part->field_08;                        // +0x08
    t0 += out[0];
    t1 += out[1];
    t2 += out[2];

    (void)t3;  // computed by the original, not consumed
    float d0 = quad->m[0x50] * part->field_44 +   // +0x50, +0x44
               quad->m[0x40] * part->field_40 +   // +0x40, +0x40
               quad->m[0x60] * part->field_48 +   // +0x60, +0x48
               quad->m[0x70] * part->field_4C;    // +0x70, +0x4C
    float d1 = quad->m[0x44] * part->field_40 +
               quad->m[0x54] * part->field_44 +
               quad->m[0x64] * part->field_48 +
               quad->m[0x74] * part->field_4C;
    float d2 = quad->m[0x48] * part->field_40 +
               quad->m[0x58] * part->field_44 +
               quad->m[0x68] * part->field_48 +
               quad->m[0x78] * part->field_4C;
    float d3 = quad->m[0x4C] * part->field_40 +
               quad->m[0x5C] * part->field_44 +
               quad->m[0x6C] * part->field_48 +
               quad->m[0x7C] * part->field_4C;

    (void)d1; (void)d2; (void)d3;  // computed by the original, not consumed
    if (cfg->field_70 != 0) {                     // +0x70
        if (!guest::vec3_pair_range_test_004D38E0(
                reinterpret_cast<Vec3Fields *>(reinterpret_cast<uint8_t *>(part) + 0x30),
                &d0, &t0))                        // ECX = part+0x30, EDX = d, ESI = t
            goto tail;
    }

    guest::vec3_normalize(&t0);                   // ESI = &t
    {
        float scale = part->scale_50;             // +0x50
        if (cfg->flag_60 != 0)                    // +0x60
            scale /= basis->divisor_28;    // +0x28
        float f = scale * delta->field_18;
        float s0 = t0 * f;
        float s1 = t1 * f;
        float s2 = t2 * f;
        part->field_10 += s0;                     // +0x10
        part->field_14 += s1;                     // +0x14
        part->field_18 += s2;                     // +0x18
    }

tail:
    part->field_00 += part->field_10;             // +0x00, +0x10
    part->field_04 += part->field_14;             // +0x04, +0x14
    part->field_08 += part->field_18;             // +0x08, +0x18
    out[0] += part->field_00;
    out[1] += part->field_04;
    out[2] += part->field_08;
}
}
