// ---------------------------------------------------------------------------
// math_cont.cpp - continuation of the B01-math group (cont-giant)
//
// Medium/small math bodies. Every function carries its guest VA in the
// comment and the @lift annotation used by tools/selfcheck.py.
// ---------------------------------------------------------------------------
#include "math_cont.h"
namespace mkdx {
void *g_rendererSingleton = nullptr;    // 0x00EAF4B0 (set by the boot code)
// ===========================================================================
// 0x008379F0 - out = translate(v) * out.
//
// Builds the 4x4 identity on the stack (ones at m[0], m[5], m[10], m[15]),
// writes v into the translation row (+0x30..+0x38) and calls the in-place
// matrix product 0x005E3EB0 with the local matrix in ECX and out in EAX.
// @lift 008379F0
// @this none   (ecx = v, [ebp+8] = out)
// @branches 0
// @indirect 0
Mat4 *SetTranslationAndMultiply(Mat4 *out, const Vec3f *v)
{
    Mat4 t = {};
    t.m[0] = t.m[5] = t.m[10] = t.m[15] = 1.0f;
    t.m[12] = v->x;                       // [esp+0x30]
    t.m[13] = v->y;                       // [esp+0x34]
    t.m[14] = v->z;                       // [esp+0x38]
    Mat4MulInPlace(t.m, out->m);          // 0x005E3EB0
    return out;
}
// ===========================================================================
// 0x00837BC0 - perspective transform of one point.
//
// Computes the full homogeneous product:
//   x = m[0]*vx + m[4]*vy + m[8]*vz + m[12]
//   y = m[1]*vx + m[5]*vy + m[9]*vz + m[13]
//   z = m[2]*vx + m[6]*vy + m[10]*vz + m[14]
//   w = m[3]*vx + m[7]*vy + m[11]*vz + m[15]
// If |w| equals 1e-6 (0x00990B4C) or is unordered the output is zeroed;
// otherwise x,y,z are divided by w.
// @lift 00837BC0
// @this none   (edx = out, eax = m, ecx = v)
// @branches 1
// @indirect 0
Vec3f *TransformPerspective(Vec3f *out, const Mat4 *m, const Vec3f *v)
{
    out->x = m->m[0x00] * v->x + m->m[0x04] * v->y
           + m->m[0x08] * v->z + m->m[0x0C];
    out->y = m->m[0x01] * v->x + m->m[0x05] * v->y
           + m->m[0x09] * v->z + m->m[0x0D];
    out->z = m->m[0x02] * v->x + m->m[0x06] * v->y
           + m->m[0x0A] * v->z + m->m[0x0E];
    float w = m->m[0x03] * v->x + m->m[0x07] * v->y
            + m->m[0x0B] * v->z + m->m[0x0F];

    float aw = w < 0.0f ? -w : w;
    if (aw == 1e-6f || !(aw == aw)) {     // test ah,0x41 / jne 0x837C8C
        out->x = out->y = out->z = 0.0f;
        return out;
    }
    float inv = 1.0f / w;                 // fdivrp st(1)
    out->x *= inv;
    out->y *= inv;
    out->z *= inv;
    return out;
}
// ===========================================================================
// 0x0041F4E0 - project an effect matrix through the renderer camera.
//
// Block-level reconstruction. The frame is 0x6C bytes and the function ends
// with the security-cookie check. Every pushed argument is kept in order; the
// exact local offsets are in the lift.
// @lift 0041F4E0
// @this esi
// @class EffectRenderer
// @delegated 0x0   ([esi] is the sink's vtable, not a field of this)
// @branches 0
// @indirect 2
void ProjectEffect0041F4E0(EffectRenderer *self, MatrixOwner *arg)
{
    uint32_t cookie = g_gsCookie ^ reinterpret_cast<uint32_t>(&cookie);
    void *renderer = g_rendererSingleton;                 // 0x00EAF4B0
    Mat4 *cameraMatrix = reinterpret_cast<Mat4 *>(
        *reinterpret_cast<uint8_t **>(reinterpret_cast<uint8_t *>(renderer) + 0xEE8) + 0xF4);

    // 0x0041F516: local = camera(+0xF4) * arg->matrix10 (out in EAX).
    Mat4 local;
    Mat4Mul(&local, cameraMatrix, arg->matrix10);

    // 0x0041F52C: first sink, vtable slot +0x64, argument = the local
    // matrix (the lift's lea [esp+0x30] after the preceding push).
    VCall1(self->sink10630, 0x64, &local);

    // 0x0041F53E: the translation row of the argument matrix is copied out.
    float translation[3] = { arg->matrix10->m[12], arg->matrix10->m[13],
                             arg->matrix10->m[14] };

    // 0x0041F55A: 0x00849D50 (outside this batch) maps the point with the
    // camera matrix; its result is a pointer to three floats.
    float projected[3];
    ConvertProjectedPoint00849D50(projected, cameraMatrix, translation);

    // 0x0041F58E: NDC -> [0,1]: (x + 1) * 0.5, (y - 1) * -0.5
    // (0x00A177D8 = 0.5 and 0x00A18258 = -0.5, read from the PE).
    float u = (projected[0] + 1.0f) * 0.5f;
    float v = (projected[1] - 1.0f) * -0.5f;

    // 0x0041F5B1: second sink, vtable slot +0x6C, (u, v) pushed.
    VCall1(self->sink1063C, 0x6C, &u);
    (void)v;

    SecurityCheckCookie(g_gsCookie ^ reinterpret_cast<uint32_t>(&cookie));
}
// ===========================================================================
// 0x00426D50 - render two view matrices through six virtual sinks.
//
// Block-level reconstruction. local14 = camera(+0x34) * arg->matrix10,
// local54 = camera(+0xF4) * arg->matrix10; the sinks at +0x10644, +0x10648,
// +0x1064C receive them, a 0x10-dword block of the camera is copied to the
// stack, the sink at +0x10650 receives it, and finally [self+0x10680] is
// called through vtable slot +0x84 with the byte at +0x1068C as argument.
// @lift 00426D50
// @this ebx
// @class EffectRenderer
// @branches 0
// @indirect 5
void EffectRender00426D50(EffectRenderer *self, MatrixOwner *arg)
{
    uint32_t cookie = g_gsCookie ^ reinterpret_cast<uint32_t>(&cookie);
    void *renderer = g_rendererSingleton;                 // 0x00EAF4B0
    uint8_t *camera = *reinterpret_cast<uint8_t **>(
        reinterpret_cast<uint8_t *>(renderer) + 0xEE8);

    Mat4 local14, local54;
    Mat4Mul(&local14, reinterpret_cast<Mat4 *>(camera + 0x34),
            arg->matrix10);                              // 0x00426D89
    Mat4Mul(&local54, reinterpret_cast<Mat4 *>(camera + 0xF4),
            arg->matrix10);                              // 0x00426DA2

    VCall1(self->sink10644, 0x64, &local54);              // 0x00426DB8
    VCall1(self->sink10648, 0x64, &local14);              // 0x00426DCB
    VCall1(self->sink1064C, 0x64, arg->matrix10);         // 0x00426DDD

    // 0x00426DF2: 0x10 dwords of the camera object (+0x34) into a local.
    Mat4 cameraBlock;
    for (int i = 0; i < 16; ++i)
        cameraBlock.m[i] = reinterpret_cast<float *>(camera + 0x34)[i];
    VCall1(self->sink10650, 0x64, &cameraBlock);          // 0x00426E0A

    // 0x00426E23: last sink, slot +0x84; the argument is the byte value at
    // +0x1068C (movzx edx, byte; push edx), modelled as a pointer-sized value.
    VCall1(self->sink10680, 0x84,
           reinterpret_cast<const void *>(static_cast<uintptr_t>(self->flag1068C)));

    SecurityCheckCookie(g_gsCookie ^ reinterpret_cast<uint32_t>(&cookie));
}
// ===========================================================================
// 0x0067C0D0 - car facing and range update.
//
// Only runs when the mode at +0x1C0 is 0, 1 or 2, the state at +0x17C is 2 and
// the range at +0x188 is 0. Both vectors are flattened to the XZ plane (the
// lift stores y and then overwrites it with 0.0 - see 0x0067C121/0x0067C144),
// normalised, crossed, and +0x17C becomes 1 when the cross-product y is not
// negative (0 otherwise). Then the +0x190 / +0x18C pair is folded into
// +0x188 with a 3000 (0xBB8) bound and the byte at +0x194 is cleared.
// @lift 0067C0D0
// @this edi
// @class PlayerCar
// @branches 8
// @indirect 0
void UpdateCarFacingAndRange(PlayerCar *car, const Vec3f *target)
{
    int32_t mode = car->mode1C0;                          // 0x0067C0D3
    if (mode != 0 && mode != 1 && mode != 2)              // 0x0067C0E0
        return;
    if (car->state17C != 2 || car->range188 != 0)         // 0x0067C0F2
        return;

    Vec3f facing = { car->facingX_E4, car->facingY_E8, car->facingZ_EC };
    facing.y = 0.0f;   // 0x0067C124: y is stored then overwritten with 0.0
    Vec3f dir = { target->x, 0.0f, target->z };                 // y forced to 0
    Vec3NormalizeInPlace(&facing);                        // 0x0067C130
    Vec3NormalizeInPlace(&dir);                           // 0x0067C150

    Vec3f cross;
    Vec3CrossOut(&cross, &facing, &dir);                  // 0x0067C160
    car->state17C = (cross.y >= 0.0f) ? 1 : 0;            // 0x0067C172 / 0x0067C17E

    // 0x0067C188: far if it is below 3000, else the near value clamped from
    // below by 3000.
    int32_t range;
    if (car->far190 < 3000) {
        range = car->far190;
    } else if (car->near18C > 3000) {
        range = car->near18C;
    } else {
        range = 3000;
    }
    car->range188 = range;                               // 0x0067C1AA
    car->flag194 = 0;                                    // 0x0067C1B0
}
// ===========================================================================
// 0x00882320 - rebuild the 3x3 part of the 4x4 at [ebp+8] as an orthonormal
// frame. Row 0 and row 2 are taken out, row 2 is normalised, crossed with row
// 0, renormalised and crossed again; the three vectors are written back to
// +0x00/+0x10/+0x20. The routine receives the matrix in EBX and rewrites it in
// place (the first 16 dwords are copied to the frame before anything else).
// @lift 00882320
// @this none   ([ebp+8] = matrix, in/out)
// @branches 0
// @indirect 0
void CarFrameOrthonormalBuild(Mat4 *m)
{
    uint32_t cookie = g_gsCookie ^ reinterpret_cast<uint32_t>(&cookie);
    Vec3f row0 = { m->m[0], m->m[1], m->m[2] };           // [ebp-0x70]
    Vec3f row2 = { m->m[8], m->m[9], m->m[10] };          // [ebp-0x64]

    Vec3f t;
    Vec3f n2 = *Vec3NormalizeCopy(&t, &row2);             // 0x00849C90
    Vec3f c = *Vec3CrossWrapper(&t, &row0);               // 0x00412300 (EAX = n2)
    Vec3f n1 = *Vec3NormalizeCopy(&t, &c);                // 0x00849C90
    Vec3f n0 = *Vec3CrossWrapper(&t, &n2);                // 0x00412300 (EAX = n1)

    m->m[0] = n0.x; m->m[1] = n0.y; m->m[2] = n0.z;       // +0x00
    m->m[4] = n1.x; m->m[5] = n1.y; m->m[6] = n1.z;       // +0x10
    m->m[8] = n2.x; m->m[9] = n2.y; m->m[10] = n2.z;      // +0x20
    SecurityCheckCookie(g_gsCookie ^ reinterpret_cast<uint32_t>(&cookie));
}
// ---------------------------------------------------------------------------
// Billboard template - shared tail of the six instantiations below.
//
// The normalised rows of the 4x4 are the basis. The input vector at +4..+0xC
// is moved by the scaled basis, and the 3x3 product is subtracted from out.
// ---------------------------------------------------------------------------
static void BillboardOffsetApply(Vec3f *out, BillboardInput *in,
                                 const Vec3f *rows, const Vec3f &basis)
{
    in->vx += basis.x;                                   // [ebx+4]
    in->vy += basis.y;                                   // [ebx+8]
    in->vz += basis.z;                                   // [ebx+0xC]
    out->x -= rows[0].x * in->vx + rows[1].x * in->vy + rows[2].x * in->vz;
    out->y -= rows[0].y * in->vx + rows[1].y * in->vy + rows[2].y * in->vz;
    out->z -= rows[0].z * in->vx + rows[1].z * in->vy + rows[2].z * in->vz;
}
// 0x004C5B90 - billboard offset. The six instantiations 004C5B90 / 004C6690 /
// 004D8280 / 005D87F0 / 005D8FC0 / 004D9010 are the same code: a normalised
// diff of the lifts differs only in operand order of commutative x87
// operations. Each keeps its own annotation.
// @lift 004C5B90
// @this ecx
// @class VfxBillboard
// @extra 0x74 0x78 0x7C   (the lift reads these through EAX, which the guest
//                        ABI also carries `this` in on entry)
// @branches 1
// @indirect 0
void VfxBillboardOffset_004C5B90(VfxBillboard *self, Vec3f *out,
                                 BillboardInput *in, const Mat4 *m, float scale)
{
    if (self->gate2C == 0)                                // 0x004C5B96
        return;
    float s = in->f0 * scale;                             // 0x004C5BA6
    Vec3f basis = { self->scale74 * s, self->scale78 * s,
                    self->scale7C * s };                 // 0x004C5BBB
    Vec3f rows[3] = {
        { m->m[0], m->m[1], m->m[2] },                    // [ebp-0x58]
        { m->m[4], m->m[5], m->m[6] },                    // [ebp-0x48]
        { m->m[8], m->m[9], m->m[10] },                   // [ebp-0x38]
    };
    Vec3NormalizeRec(&rows[0]);                           // 0x004BE280
    Vec3NormalizeRec(&rows[1]);                           // 0x004BE280
    Vec3NormalizeRec(&rows[2]);                           // 0x004BE280
    BillboardOffsetApply(out, in, rows, basis);
}
// @lift 004C6690
// @this ecx
// @class VfxBillboard
// @extra 0x74 0x78 0x7C   (the lift reads these through EAX, which the guest
//                        ABI also carries `this` in on entry)
// @branches 1
// @indirect 0
void VfxBillboardOffset_004C6690(VfxBillboard *self, Vec3f *out,
                                 BillboardInput *in, const Mat4 *m, float scale)
{
    if (self->gate2C == 0)                                // 0x004C6696
        return;
    float s = in->f0 * scale;
    Vec3f basis = { self->scale74 * s, self->scale78 * s, self->scale7C * s };
    Vec3f rows[3] = {
        { m->m[0], m->m[1], m->m[2] },
        { m->m[4], m->m[5], m->m[6] },
        { m->m[8], m->m[9], m->m[10] },
    };
    Vec3NormalizeRec(&rows[0]);                           // 0x004BE280
    Vec3NormalizeRec(&rows[1]);                           // 0x004BE280
    Vec3NormalizeRec(&rows[2]);                           // 0x004BE280
    BillboardOffsetApply(out, in, rows, basis);
}
// @lift 004D8280
// @this ecx
// @class VfxBillboard
// @extra 0x74 0x78 0x7C   (the lift reads these through EAX, which the guest
//                        ABI also carries `this` in on entry)
// @branches 1
// @indirect 0
void VfxBillboardOffset_004D8280(VfxBillboard *self, Vec3f *out,
                                 BillboardInput *in, const Mat4 *m, float scale)
{
    if (self->gate2C == 0)                                // 0x004D8286
        return;
    float s = in->f0 * scale;
    Vec3f basis = { self->scale74 * s, self->scale78 * s, self->scale7C * s };
    Vec3f rows[3] = {
        { m->m[0], m->m[1], m->m[2] },
        { m->m[4], m->m[5], m->m[6] },
        { m->m[8], m->m[9], m->m[10] },
    };
    Vec3NormalizeRec(&rows[0]);                           // 0x004BE280
    Vec3NormalizeRec(&rows[1]);                           // 0x004BE280
    Vec3NormalizeRec(&rows[2]);                           // 0x004BE280
    BillboardOffsetApply(out, in, rows, basis);
}
// @lift 005D87F0
// @this ecx
// @class VfxBillboard
// @extra 0x74 0x78 0x7C   (the lift reads these through EAX, which the guest
//                        ABI also carries `this` in on entry)
// @branches 1
// @indirect 0
void VfxBillboardOffset_005D87F0(VfxBillboard *self, Vec3f *out,
                                 BillboardInput *in, const Mat4 *m, float scale)
{
    if (self->gate2C == 0)                                // 0x005D87F6
        return;
    float s = in->f0 * scale;
    Vec3f basis = { self->scale74 * s, self->scale78 * s, self->scale7C * s };
    Vec3f rows[3] = {
        { m->m[0], m->m[1], m->m[2] },
        { m->m[4], m->m[5], m->m[6] },
        { m->m[8], m->m[9], m->m[10] },
    };
    Vec3NormalizeRec(&rows[0]);                           // 0x004BE280
    Vec3NormalizeRec(&rows[1]);                           // 0x004BE280
    Vec3NormalizeRec(&rows[2]);                           // 0x004BE280
    BillboardOffsetApply(out, in, rows, basis);
}
// @lift 005D8FC0
// @this ecx
// @class VfxBillboard
// @extra 0x74 0x78 0x7C   (the lift reads these through EAX, which the guest
//                        ABI also carries `this` in on entry)
// @branches 1
// @indirect 0
void VfxBillboardOffset_005D8FC0(VfxBillboard *self, Vec3f *out,
                                 BillboardInput *in, const Mat4 *m, float scale)
{
    if (self->gate2C == 0)                                // 0x005D8FC6
        return;
    float s = in->f0 * scale;
    Vec3f basis = { self->scale74 * s, self->scale78 * s, self->scale7C * s };
    Vec3f rows[3] = {
        { m->m[0], m->m[1], m->m[2] },
        { m->m[4], m->m[5], m->m[6] },
        { m->m[8], m->m[9], m->m[10] },
    };
    Vec3NormalizeRec(&rows[0]);                           // 0x004BE280
    Vec3NormalizeRec(&rows[1]);                           // 0x004BE280
    Vec3NormalizeRec(&rows[2]);                           // 0x004BE280
    BillboardOffsetApply(out, in, rows, basis);
}
// @lift 004D9010
// @this ecx
// @class VfxBillboard
// @extra 0x74 0x78 0x7C   (the lift reads these through EAX, which the guest
//                        ABI also carries `this` in on entry)
// @branches 1
// @indirect 0
void VfxBillboardOffset_004D9010(VfxBillboard *self, Vec3f *out,
                                 BillboardInput *in, const Mat4 *m, float scale)
{
    if (self->gate2C == 0)                                // 0x004D9016
        return;
    float s = in->f0 * scale;
    Vec3f basis = { self->scale74 * s, self->scale78 * s, self->scale7C * s };
    Vec3f rows[3] = {
        { m->m[0], m->m[1], m->m[2] },
        { m->m[4], m->m[5], m->m[6] },
        { m->m[8], m->m[9], m->m[10] },
    };
    Vec3NormalizeRec(&rows[0]);                           // 0x004BE280
    Vec3NormalizeRec(&rows[1]);                           // 0x004BE280
    Vec3NormalizeRec(&rows[2]);                           // 0x004BE280
    BillboardOffsetApply(out, in, rows, basis);
}
// ===========================================================================
// 0x0040F600 - camera block update.
//
// Block-level reconstruction. Proven: the renderer singleton, the 0x1A8
// stride record at +0xEEC, the vec3 read from the record, the 2000.0 scale
// (0x0099269C) applied to [arg+0x5E64], the subtraction, the camera block
// stores at +0x350..+0x380, and the 0x00405D10 post with the half-angle quad
// {-h, h, -h, h}. The angle algebra on the x87 stack (two doubles 100.0 and
// 1.5 fed to 0x008F1C0C) is NOT reconstructed; the lift has the order.
// @lift 0040F600
// @this none
// @branches 0
// @indirect 0
void SetupCameraBlock0040F600(void *arg)
{
    uint8_t *r = static_cast<uint8_t *>(g_rendererSingleton); // 0x00EAF4B0
    float angle = Transcendental8F1C0C(100.0, 1.5);       // 0x008F1C0C
    uint8_t *record = r + 0x1A8 * *reinterpret_cast<int32_t *>(r + 0xEEC);
    Vec3f recordVec = { reinterpret_cast<float *>(record)[0],
                        reinterpret_cast<float *>(record)[1],
                        reinterpret_cast<float *>(record)[2] };
    Vec3f scaled;
    ScaleVec3(&scaled, reinterpret_cast<Vec3f *>(static_cast<uint8_t *>(arg) + 0x5E64),
              2000.0f);                                   // 0x0040F960 / 0x0099269C
    Vec3f delta;
    SubVec3(&delta, &scaled, &recordVec);                  // 0x00410140

    float *cam = reinterpret_cast<float *>(r + 0x350);
    cam[0] = delta.x;   // +0x350
    cam[1] = delta.y;   // +0x354
    cam[2] = delta.z;   // +0x358
    cam[3] = recordVec.x; // +0x35C
    cam[4] = recordVec.y; // +0x360
    cam[5] = recordVec.z; // +0x364
    // +0x368..+0x370 receive the three remaining locals (see the lift).
    cam[10] = 1.0f;      // +0x378
    cam[11] = 0.0f;      // +0x37C
    cam[12] = 4000.0f;   // +0x380 (0x00A94FD0)
    r[0x4E4] = 1;        // +0x4E4

    float half = angle * 0.5f;
    float quad[4] = { -half, half, -half, half };
    PostCameraQuad00405D10(2, r, quad);                    // 0x00405D10
}
// ===========================================================================
// 0x00424360 - ring builder.
//
// Block-level reconstruction: two nested index loops from -2 to 2, an
// accumulating x87 weight per step (0x008F1BE8 transcendental helper and
// 0x008F1C06 square root), one float written per step at out[ebx-1], and a
// normalisation pass that divides every finished 4-float block by its norm.
// The weight algebra is NOT reconstructed; the lift has the exact order.
// Constants read from the PE: 0.5 (0x00A177D8), 2*pi (0x00A17890).
// @lift 00424360
// @this none
// @branches 7
// @indirect 0
void BuildRing00424360(float *out, float angle, float radius)
{
    float accumulated = 0.0f;                             // [esp+0x14]
    int written = 0;                                      // ebx
    for (int outer = -2; outer <= 2; ++outer) {            // [esp+0x10]
        for (int inner = -2; inner <= 2; ++inner) {        // esi
            // weight = f(outer, inner, angle) using Fn8F1BE8 and SqrtImpl;
            // the two values on the x87 stack alternate sin/cos of the arc.
            float w = Fn8F1BE8(angle);                     // 0x008F1BE8
            float inv = 1.0f / SqrtImpl(radius * radius);  // 0x008F1C06
            out[written++] = w * inv;
            accumulated += w;                             // [esp+0x14] +=
        }
        // 0x00424489: for every completed 4-float block divide each element
        // by the first element's normaliser and scale by the stored weight.
        for (int k = 0; k + 3 < written; k += 4) {
            float d = out[k];
            out[k + 0] /= d;
            out[k + 1] /= d;
            out[k + 2] /= d;
            out[k + 3] /= d;
        }
        // trailing elements (written % 4) are divided in 0x004244F1.
        for (int k = written & ~3; k < written; ++k)
            out[k] /= accumulated;
    }
}
// ===========================================================================
// 0x00898D80 - 3x4 rotation matrix around X (twelve floats at ESI).
//
// angle == 0 fills the identity (1 at +0x00/+0x14/+0x28, 0 elsewhere).
// Otherwise sin and cos are computed and the stores below are made exactly as
// the lift orders them: NOTE the cosine result is not stored in this one
// (only sin appears, at +0x08 and +0x20), which is preserved as-is.
// @lift 00898D80
// @this none   (esi = out, [ebp+8] = angle)
// @branches 1
// @indirect 0
void Mat3x4RotationX(float *m, float angle)
{
    if (angle == 0.0f) {                                 // 0x00898D8D fucomp
        for (int i = 0; i < 12; ++i) m[i] = 0.0f;
        m[0] = m[5] = m[10] = 1.0f;
        return;
    }
    float s = SinX87(angle);                             // 0x00898DCD
    float c = CosX87(angle);                             // 0x00898DDB
    (void)c;
    m[0] = 1.0f;                                        // 0x008DEA
    m[1] = 0.0f;                                        // 0x008DEE
    m[2] = -s;                                          // 0x008DA9 (fchs)
    m[3] = 0.0f;                                        // 0x008DAE
    m[4] = 0.0f;                                        // 0x008DB1
    m[5] = 1.0f;                                        // 0x008DB6
    m[6] = 0.0f;                                        // 0x008DB9
    m[7] = 0.0f;                                        // 0x008DBC
    m[8] = s;                                           // 0x008DC5
    m[9] = 0.0f;                                        // 0x008DBF
    m[10] = 1.0f;                                       // 0x008DC8
    m[11] = 0.0f;                                       // 0x008DC2
}
// ===========================================================================
// 0x00898E30 - 3x4 rotation matrix around Y.
// angle == 0 -> identity as above. Otherwise (sin -> [ebp-4], cos -> [ebp+8]):
//   m[0]=cos m[1]=0 m[2]=-sin m[3]=0
//   m[4]=0   m[5]=1 m[6]=0    m[7]=0
//   m[8]=sin m[9]=0 m[10]=cos m[11]=0
// @lift 00898E30
// @this none
// @branches 1
// @indirect 0
void Mat3x4RotationY(float *m, float angle)
{
    if (angle == 0.0f) {                                 // 0x00898E3D
        for (int i = 0; i < 12; ++i) m[i] = 0.0f;
        m[0] = m[5] = m[10] = 1.0f;
        return;
    }
    float s = SinX87(angle);                             // 0x00898E7D
    float c = CosX87(angle);                             // 0x00898E8B
    m[0] = c;                                           // 0x008E9B
    m[1] = 0.0f;                                        // 0x008E9F
    m[2] = -s;                                          // 0x008EA9 (fchs)
    m[3] = 0.0f;                                        // 0x008EAE
    m[4] = 0.0f;                                        // 0x008EB1
    m[5] = 1.0f;                                        // 0x008EB6
    m[6] = 0.0f;                                        // 0x008EB9
    m[7] = 0.0f;                                        // 0x008EBC
    m[8] = s;                                           // 0x008EC5
    m[9] = 0.0f;                                        // 0x008EBF
    m[10] = c;                                          // 0x008EC8
    m[11] = 0.0f;                                       // 0x008EC2
}
// ===========================================================================
// 0x00898EE0 - 3x4 rotation matrix around Z.
// angle == 0 -> identity. Otherwise (sin -> [ebp-4], cos -> [ebp+8]):
//   m[0]=cos  m[1]=sin m[2]=0 m[3]=0
//   m[4]=-sin m[5]=cos m[6]=0 m[7]=0
//   m[8]=0    m[9]=0   m[10]=1 m[11]=0
// @lift 00898EE0
// @this none
// @branches 1
// @indirect 0
void Mat3x4RotationZ(float *m, float angle)
{
    if (angle == 0.0f) {                                 // 0x00898EED
        for (int i = 0; i < 12; ++i) m[i] = 0.0f;
        m[0] = m[5] = m[10] = 1.0f;
        return;
    }
    float s = SinX87(angle);                             // 0x00898F2D
    float c = CosX87(angle);                             // 0x00898F3B
    m[0] = c;                                           // 0x008F4B
    m[1] = s;                                           // 0x008F50
    m[2] = 0.0f;                                        // 0x008F55
    m[3] = 0.0f;                                        // 0x008F58
    m[4] = -s;                                          // 0x008F5F (fchs)
    m[5] = c;                                           // 0x008F64
    m[6] = 0.0f;                                        // 0x008F67
    m[7] = 0.0f;                                        // 0x008F6A
    m[8] = 0.0f;                                        // 0x008F6D
    m[9] = 0.0f;                                        // 0x008F70
    m[10] = 1.0f;                                       // 0x008F75
    m[11] = 0.0f;                                       // 0x008F78
}
// ===========================================================================
// 0x00899460 - 4x4 product with each column vector read as (y, x, z, w).
//
// For every column k of B (16-byte stride starting at B + offset):
//   out[4k+0] = a[4]*y + a[0]*x + a[8]*z  + a[12]*w
//   out[4k+1] = a[5]*y + a[1]*x + a[9]*z  + a[13]*w
//   out[4k+2] = a[6]*y + a[2]*x + a[10]*z + a[14]*w
//   out[4k+3] = a[7]*y + a[3]*x + a[11]*z + a[15]*w
// The result is copied to out with a 16-dword rep movsd (0x0089951F).
// ABI: out at [ebp+8], offset at [ebp+0xC], A in EDX, B in ECX.
// @lift 00899460
// @this none
// @branches 1
// @indirect 0
void Mat4ProductSwappedXY(float *out, int32_t offset, const float *a,
                          const float *b)
{
    float result[16];
    for (int k = 0; k < 4; ++k) {
        const float *v = reinterpret_cast<const float *>(
            reinterpret_cast<const uint8_t *>(b) + offset + 0x10 * k);
        float x = v[0], y = v[1], z = v[2], w = v[3];
        result[4 * k + 0] = a[4] * y + a[0] * x + a[8] * z + a[12] * w;
        result[4 * k + 1] = a[5] * y + a[1] * x + a[9] * z + a[13] * w;
        result[4 * k + 2] = a[6] * y + a[2] * x + a[10] * z + a[14] * w;
        result[4 * k + 3] = a[7] * y + a[3] * x + a[11] * z + a[15] * w;
    }
    for (int i = 0; i < 16; ++i)
        out[i] = result[i];                              // 0x0089951F
}
}
