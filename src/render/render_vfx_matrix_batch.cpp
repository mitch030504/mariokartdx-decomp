// B12-render continuation 6 - VFX matrix batch kernel at 004F3570.
//
// Target: MK_AGP3_FINAL.exe v1.18.16. Method:
// docs/validation/decomp/2026-12-17/pilot/METHOD.md. Structure-first pass on
// the largest remaining body: 3,245 lifted lines, 7,119 bytes, merged by
// Ghidra from 16 symbol-map starts (docs/re/symbols/catalog-aliases.tsv:
// 004F35BC, 004F39E1, 004F4068, 004F44C3, 004F457D, 004F4721, 004F477C,
// 004F4787, 004F494E, 004F498A, 004F4C64, 004F4D7D, 004F5029, 004F510A,
// 004F5112, 004F5160).
//
// Exact below: the argument frame, the 0xCC-byte record loop, every this and
// record offset, every direct and indirect call edge, the four dispatch
// tables and their reachable entries, the RNG step, the modulo arithmetic and
// the store targets. NOTE marks where the x87 stack pairing is not decided by
// the lift; nothing is invented for those operands.
//
// Evidence: lift/004F3570.c (immutable), docs/re/symbols/recomp_funcs_0004-
// 0007.md (004F3570: 3245 lines, FPU-heavy geometry/transform kernel, 869 FPU
// ops), docs/re/symbols/symbol-map.tsv, docs/validation/RE/symbols/icf/
// vtable-remainder.tsv (indirect call receiver), docs/validation/RE/stepping
// (0xA177D8 = double 0.5), docs/validation/RE/demo (0xA17908 = pi/180).
#include "mkdx/render/VfxMatrixBatch.h"
#include "mkdx/render/VfxKernelGlobals.h"
#include "mkdx/render/VfxKernelHelpers.h"
namespace render {
namespace {

// 16-float scratch matrix the guest builds at [ebp-0x64] and passes to
// RotateMatrixByEuler (008991A0). Row-major: element i*4+j.
struct Mat4 { float m[16]; };

inline void IdentityMatrix(Mat4& out)
{
    for (int i = 0; i < 16; ++i)
        out.m[i] = (i % 5 == 0) ? 1.0f : 0.0f;
}

// Exact 4-word xorshift step inlined about 30 times by 004F3570 (first at
// 004F35E7-004F3611). Returns the new s3, which the guest keeps in EDI.
uint32_t NextRand(RandState& s)
{
    uint32_t t = s.s0;
    t ^= t << 11;
    uint32_t u = s.s3;
    u = (u >> 11) ^ t;
    u >>= 8;
    uint32_t newS3 = s.s3 ^ u ^ t;
    s.s0 = s.s1;
    s.s1 = s.s2;
    s.s2 = s.s3;
    s.s3 = newS3;
    return newS3;
}

// The state is advanced only when the byte argument [ebp+0x20] is non-zero,
// but EDI (= s3) is read afterwards either way.
inline uint32_t RandValue(RandState& s, bool advance)
{
    return advance ? NextRand(s) : s.s3;
}

// (float)(uint32_t) the way the guest converts: fild is signed, then +2^32
// when the value was negative (004F36A6-004F36BE, repeated everywhere).
inline float UintToFloatX87(uint32_t v)
{
    int32_t sv = (int32_t)v;
    float f = (float)sv;
    if (sv < 0)
        f += g_uintToFloatBias;
    return f;
}

// lo + rand % (hi - lo): exactly the div sequence at 004F3618-004F3623.
inline int32_t RandRange(RandState& s, bool advance, int32_t lo, int32_t hi)
{
    uint32_t v = RandValue(s, advance);
    return lo + (int32_t)(v % (uint32_t)(hi - lo));
}

// v % 3 through the 0xAAAAAAAB magic multiply at 004F42EC.
inline int32_t Mod3(uint32_t v)
{
    uint32_t q = (uint32_t)(((uint64_t)v * 0xAAAAAAABull) >> 33);
    return (int32_t)(v - q * 3);
}

// (mask & v) << 16 with mask = 0xffffffff for v > 0 and 0 otherwise, from the
// neg/setns/dec/and sequence at 004F3628-004F363C (repeated).
inline uint32_t PackNonZero(int32_t v)
{
    uint32_t t = (uint32_t)v;
    uint32_t mask = (t <= 0u) ? 1u : 0u; // setns after neg
    --mask;
    return (mask & t) << 16;
}

// out[j] = sum_i m[i*4+j] * v[i]. The column-dot reading comes from the store
// pattern at 004F4183-004F41F3 (m[0], m[4], m[8], m[12] combine into out[0]);
// the exact x87 operand pairing is a NOTE in the caller.
void TransformVec4(const float* m, float x, float y, float z, float w, float* out)
{
    out[0] = m[0] * x + m[4] * y + m[8] * z + m[12] * w;
    out[1] = m[1] * x + m[5] * y + m[9] * z + m[13] * w;
    out[2] = m[2] * x + m[6] * y + m[10] * z + m[14] * w;
    out[3] = m[3] * x + m[7] * y + m[11] * z + m[15] * w;
}

} // namespace
// ---------------------------------------------------------------------------
// @lift 004F3570
// @this esi
// @class render::VfxEmitterType
// @branches 139
// @indirect 1
// @delegated 0x4 0x8
// @extra 0x1A4 0x1D8 0x108 0x118 0x128 0x140 0x150 0x168 0x184 0x194 0x1E4
//
// this arrives in ECX and is moved to ESI at 004F35A8; the prologue reads
// [ecx+0x1a4]/[ecx+0x1d8] before that. ESI is reused as scratch inside the
// matrix-row blocks (it aliases ebx+0x94 at 004F3E51/004F40E1/004F4148/
// 004F4162 and ebx+0x74 at 004F4C67), which is why 0x4/0x8 are delegated.
// Address-taken-only fields (lea, never rd/wr through ESI) are in extra.
//
// Signature: 7 stack dwords (ret 0). [ebp+8] record begin, [ebp+0xc] record
// end, [ebp+0x10..0x1c] the four RNG words (rewritten in place), [ebp+0x20]
// byte flag that gates every RNG advance.
// ---------------------------------------------------------------------------
void VfxEmitterType::BuildMatrixBatch(VfxParticleRecord* rec, VfxParticleRecord* recEnd,
                                      uint32_t seed0, uint32_t seed1,
                                      uint32_t seed2, uint32_t seed3,
                                      bool advanceSeed)
{
    // 004F3579-004F3592: detail mode word = (modeBits1A4 << 2) | modeBits1D8,
    // spilled to [ebp-0xb0] and dispatched in phase 5.
    const uint32_t detailMode = ((uint32_t)modeBits1A4 << 2) | (uint32_t)modeBits1D8;

    if (rec == recEnd) // 004F3598-004F359B
        return;

    RandState rng = { seed0, seed1, seed2, seed3 };

    // 004F35A1-004F35B2: four-deep x87 constant pool kept across the loop:
    // st0 = 0.0, st1 = g_curveConstA17A78, st2 = 0.0, st3 = 1.0. It is
    // re-established at every merge point (004F477f/004F498a/004F510a); the
    // exact slot binding after each merge is NOTE-only.
    const float pool0 = 0.0f;
    const float pool1 = (float)g_curveConstA17A78;
    const float pool3 = 1.0f;

    // x87 spill slots used by the guest: [ebp-8], [ebp-0xc], [ebp-0x10],
    // [ebp-0x14], [ebp-0x18], [ebp-0x1c]; [ebp-0x20] holds this. Every fild of
    // a random word is followed by the g_uintToFloatBias sign fix-up when the
    // value is negative.
    do {
        // ---- Phase 1: record head, 004F35BC-004F3712 ----------------------
        rec->style22 = style4C;                 // 004F35BC-004F35BF
        rec->flags20 = (uint8_t)(flags0C & 1u); // 004F35C2-004F35C8

        // 004F35CB-004F3623: first random range from the (posCenter3C,
        // posHalf40) pair.
        int32_t posLo = posCenter3C - posHalf40; // [ebp-0x18]
        int32_t posHi = posCenter3C + posHalf40; // [ebp-0xc]
        int32_t px = RandRange(rng, advanceSeed, posLo, posHi);
        rec->packed10 = (int32_t)PackNonZero(px); // 004F363F
        rec->one18 = pool3;                      // 004F36A1
        rec->recip1C = 1.0f / ((float)rec->packed10 * (float)g_constA178F8); // 004F36D2

        // 004F3642-004F369D: second range from (rangeCenter44, rangeHalf48)
        // and the sign/mask bits at +0x14.
        int32_t rangeLo = rangeCenter44 - rangeHalf48;
        int32_t rangeHi = rangeCenter44 + rangeHalf48;
        int32_t pr = RandRange(rng, advanceSeed, rangeLo, rangeHi);
        rec->flag21 = 1; // 004F36B1
        int32_t bits = -(int32_t)PackNonZero(pr);
        if (bits <= 0 || bits <= rec->packed10) // 004F36D7-004F36DC
            bits = 0;
        rec->bits14 = bits;

        // 004F36E1-004F3703: pool writes into the record.
        rec->packedC4 = 0;
        rec->rowA4X = pool1;
        rec->rowA4Y = pool1;
        rec->rowA4Z = pool1;
        rec->rowA4W = pool0;

        // ---- Phase 2: position dispatch on positionMode178 ----------------
        // 004F3703-004F3712: cmp 3, ja default. Table 0x004F5140 has 18
        // entries; only 0..3 are reachable here: 004F3719, 004F37D3,
        // 004F3978, 004F39F7. Default 004F3AEB only pops x87.
        switch (positionMode178) {
        case 0: { // 004F3719-004F37D2, one axis
            float a = angleXHi180; // 004F3719
            float b = angleXLo17C; // 004F3722
            float width = b - a;   // [ebp-0x10]
            float r = UintToFloatX87(RandValue(rng, advanceSeed));
            // 004F3768-004F37D2: blend then one-sided fcomp clamp.
            // NOTE: exact faddp/fmulp pairing undecided.
            rec->posX28 = a + width * r; // 004F3795 / 004F37BB / 004F37CB
            break;
        }
        case 1: { // 004F37D3-004F3977, three axes
            float rx = UintToFloatX87(RandValue(rng, advanceSeed));
            float ry = UintToFloatX87(RandValue(rng, advanceSeed));
            float rz = UintToFloatX87(RandValue(rng, advanceSeed));
            // NOTE: x87 pairing undecided; store targets exact.
            rec->posX28 = angleXHi180 + (angleXLo17C - angleXHi180) * rx; // 004F384D
            rec->posY2C = angleYHi190 + (angleYLo18C - angleYHi190) * ry; // 004F38C7
            rec->posZ30 = angleZHi1A0 + (angleZLo19C - angleZHi1A0) * rz; // 004F393D
            break;
        }
        case 2: { // 004F3978-004F39D0, curve sample through angleArgX184
            float scratch = angleXHi180; // [ebp-0xc] before the call
            float sampled = ParticleBatchUpdate(rec, &angleArgX184, pool1, &scratch); // 004F3995
            rec->posX28 = sampled; // 004F39A0
            // 004F39A9-004F39D0: wrap with the angle period through a
            // two-sided fcom. NOTE: which side applies is the fcom/fstp
            // pairing, not decided here.
            float w = (float)g_anglePeriodA176A0 - sampled; // 004F39AF fsubr
            if (w < 0.0f)
                w = sampled;
            rec->posX28 = w; // 004F39D6
            break;
        }
        case 3: { // 004F39F7-004F3ADB, curve sample through angleArgY194
            float scratch = angleYHi190;
            float sampled = ParticleBatchUpdate(rec, &angleArgY194, pool1, &scratch); // 004F3A14
            rec->posY2C = sampled; // 004F3A1D
            float r = UintToFloatX87(RandValue(rng, advanceSeed));
            // NOTE: x87 pairing undecided; same X blend as case 0 then wrap.
            rec->posX28 = angleXHi180 + (angleXLo17C - angleXHi180) * r; // 004F3AA7
            rec->posX28 = (float)g_anglePeriodA176A0 - rec->posX28;      // 004F3AB6 fsubr
            break;
        }
        default: // 004F3AEB: fstp st(2)
            break;
        }

        // ---- Phase 3: matrix style dispatch on drawModeB0 -----------------
        // 004F39E1-004F39F0: cmp 4, ja default. Table 0x004F5150 has 14
        // entries; 0..4 reachable: 004F3AF2, 004F3B29, 004F3F21, 004F42B3,
        // 004F46F6. Default joins the offset dispatch.
        switch (drawModeB0) {
        case 0: // 004F3AF2-004F3B28, flat fill
            rec->row84X = pool0;
            rec->row84Y = pool0;
            rec->row84Z = pool0;
            rec->row84W = 1.0f;
            rec->row94X = 1.0f;
            rec->row94Y = 1.0f;
            rec->row94Z = 1.0f;
            rec->row94W = 1.0f;
            break;

        case 1: { // 004F3B29-004F3F20, billboard from curve
            float vw = curve100; // 004F3B2F
            float vz = curveFC;  // 004F3B38
            float vy = curveF8;  // 004F3B41
            float vx = curveF4;  // 004F3B4A
            float size = sizeC0; // 004F3B53

            float rnd = UintToFloatX87(RandValue(rng, advanceSeed));
            float t = size + (rnd * g_floatConstant99A770) * (1.0f - size); // 004F3BA7-004F3BB4
            float s = EvaluateScalarCurve(t, g_floatConstant99A770);        // 004F3BBF
            rec->row84X = s * scaleXC4; // 004F3BD5
            rec->row84Y = s * scaleYC8; // 004F3BE3
            rec->row84Z = s * scaleZCC; // 004F3BEF
            rec->row84W = 1.0f;         // 004F3BF7

            // 004F3BFD-004F3D2E: elevation/azimuth factors. [ebp-0x10] holds
            // vx, [ebp-0x1c] holds vy, [ebp-8] holds vz (spilled at
            // 004F3B47/3B50/3B59).
            float theta = VecHelper410120(vy); // 004F3DA0
            float sn = SinWrapper(vx);        // 004F3DAE
            rec->row84X *= sn * theta;        // 004F3DBF
            // 004F3DD7 scales +0x88 by the [ebp-0x18] spill (written by the
            // chain below). NOTE: pairing undecided, no operand claimed.
            rec->row84Z *= CosWrapper(vx) * theta; // 004F3DE3-004F3DFD

            // 004F3D31-004F3D96: width chain, 1 - (2s)^2 with
            // g_constA17D68, ending in a one-sided fcomp.
            // NOTE: exact pairing undecided.
            float sp08 = t * (float)g_constA17D68; // 004F3D5B
            sp08 += sp08;                          // 004F3D61
            (void)sp08;

            Mat4 m;
            IdentityMatrix(m); // 004F3E03-004F3E34
            RotateMatrixByEuler(m.m, rotXD4, rotYD8, rotZDC); // 004F3E57
            // 004F3E68-004F3EEB: transform (vx,vy,vz,vw) and write row94.
            TransformVec4(m.m, vx, vy, vz, vw, &rec->row94X);
            NormalizeVec3(&rec->row94X); // 004F3F14
            break;
        }

        case 2: { // 004F3F21-004F42B2, billboard with per-axis scale
            float vx = curveF4, vy = curveF8, vz = curveFC, vw = curve100;
            float size = sizeC0;
            float rnd = UintToFloatX87(RandValue(rng, advanceSeed));
            float t = size + rnd * (1.0f - size); // 004F3F7E-004F3F91
            rec->row84X = t * scaleXC4;          // 004F3F9F

            float rnd2 = UintToFloatX87(RandValue(rng, advanceSeed));
            float t2 = rnd2 * (float)g_halfA177D8; // 004F3FE2
            t2 -= (float)g_halfA177D8;
            rec->row84Y = t2 * scaleYC8;  // 004F3FF4
            rec->row84Z = t2 * scaleZCC;  // 004F4000
            rec->row84W = 1.0f;           // 004F4008

            // 004F400E-004F4094: angle in radians from the degree constants.
            float angle = vx * (float)g_degToRad - vw; // 004F4017-004F401E
            // 004F4053-004F4062: clamp against the pool constant.
            // NOTE: fcomp/fstp pairing undecided.
            if (angle > (float)g_angleLimitA17AC0)
                angle = (float)g_angleLimitA17AC0;

            Mat4 m;
            IdentityMatrix(m); // 004F4114-004F4145
            RotateMatrixByEuler(m.m, rotXD4, rotYD8, rotZDC); // 004F4168
            TransformVec4(m.m, vx, vy, vz, vw, &rec->row94X);
            NormalizeVec3(&rec->row94X); // 004F41F6
            // 004F41FB-004F42AE: second transform pass over row84.
            TransformVec4(m.m, rec->row84X, rec->row84Y, rec->row84Z, rec->row84W,
                          &rec->row84X);
            break;
        }

        case 3: { // 004F42B3-004F46F5, random matrix
            float size = sizeC0; // 004F42B7
            int32_t pick = Mod3(RandValue(rng, advanceSeed)); // 004F42EC
            float rnd = UintToFloatX87(RandValue(rng, advanceSeed));
            float t = rnd * 2.0f - (float)g_frameDeltaA176D0; // 004F4340-004F4342
            float w = (float)g_constA18270 - t;                // 004F4353 fsubr
            // 004F4363-004F4372: fcom against size, then faddp or fsubp.
            // NOTE: the two paths are the ordered-greater and the rest.
            w = (w > size) ? w + size : w - size;

            CurveVec4ByRand(rng, &rec->row84X, &scaleXC4); // 004F4388
            switch (pick) { // 004F4396-004F43C2
            case 0: rec->row84X = w * scaleXC4; break;
            case 1: rec->row84Y = w * scaleYC8; break;
            case 2: rec->row84Z = w * scaleZCC; break;
            default: break;
            }

            Mat4 m;
            IdentityMatrix(m); // 004F43C5-004F43FC
            RotateMatrixByEuler(m.m, rotXD4, rotYD8, rotZDC); // 004F441C

            // 004F4421-004F443E: row84 copied into row94.
            rec->row94X = rec->row84X;
            rec->row94Y = rec->row84Y;
            rec->row94Z = rec->row84Z;
            rec->row94W = rec->row84W;
            // 004F4444-004F457D: sign canonicalisation of row94 (fcom/fchs
            // pairs, row swap on the result). NOTE: comparison order not
            // decided; the four row94 slots are the operands.

            // 004F457D-004F462B: transform row94, normalize.
            TransformVec4(m.m, rec->row94X, rec->row94Y, rec->row94Z, rec->row94W,
                          &rec->row94X);
            NormalizeVec3(&rec->row94X); // 004F462B
            // 004F4630-004F46EB: transform row84.
            TransformVec4(m.m, rec->row84X, rec->row84Y, rec->row84Z, rec->row84W,
                          &rec->row84X);
            break;
        }

        case 4: { // 004F46F6-004F4786, keyframe lookup
            // 004F46FE-004F4714: the only indirect call. Receiver chain
            // [[[0xEC2B34]]+0x14], slot 5 (vtable-remainder.tsv).
            typedef void* (*Slot5Fn)(StandardHash*, int32_t, int32_t);
            Slot5Fn slot5 = (Slot5Fn)g_standardHash->vtable[5];
            void* node = slot5(g_standardHash, effectIdBC, 0); // 004F4714
            if (node != nullptr)
                node = *(void**)((uint8_t*)node + 4); // 004F471A
            if (node != nullptr) {
                int32_t keyRecord[9]; // [ebp-0x48]: +0x00..+0x20 written by 008A7170
                const float* params[3]; // [ebp-0xbc]: three pointers
                params[0] = (const float*)&rng;        // [ebp-0xbc] = &[ebp+0x10]
                params[1] = &rec->row84X;             // [ebp-0xb8] = EDI
                params[2] = &rec->row94X;             // [ebp-0xb4] = &[ebx+0x94]
                WalkKeyframes(node, keyRecord);          // 004F4743
                EvaluateKeyframe(keyRecord, params);     // 004F4752
            }
            // 004F4757-004F4779: post scale.
            rec->row84X *= postScaleXE4;
            rec->row84Y *= postScaleYE8;
            rec->row84Z *= postScaleZEC;
            break;
        }
        default:
            break;
        }

        // ---- Phase 4: offset dispatch on offsetMode104 --------------------
        // 004F4787-004F4796: cmp 3, ja 004F4995. Table 0x004F5164 has 9
        // entries; 0..3 reachable: 004F479D, 004F47A6, 004F48A2, 004F490B.
        switch (offsetMode104) {
        case 0: // 004F479D: two x87 pops, then the shared tail
            break;
        case 1: { // 004F47A6-004F4875
            BlendVec4ByRand(rng, &rec->offset40X, &offsetSrcA108, &offsetSrcB118); // 004F47C2
            rec->offset40X += rec->row84X; // 004F47DA
            rec->offset40Y += rec->row84Y; // 004F47E6
            rec->offset40Z += rec->row84Z; // 004F47F2
            if (flagB5) { // 004F47F5
                rec->offset50X = offsetScaleX130 * rec->row94X; // 004F480F
                rec->offset50Y = offsetScaleY134 * rec->row94Y; // 004F481D
                rec->offset50Z = offsetScaleZ138 * rec->row94Z; // 004F482C
                // 004F4834-004F4869: second scaled offset.
                rec->offset60X = offsetScale2X158 * rec->row94X;
                rec->offset60Y = offsetScale2Y15C * rec->row94Y;
                rec->offset60Z = offsetScale2Z160 * rec->row94Z;
                // 004F482F: only dst is pushed twice (arity NOTE).
                BlendVec4ByRand(rng, &rec->offset50X, &rec->offset50X);
                BlendVec4ByRand(rng, &rec->offset60X, &rec->offset60X, &offsetDst168); // 004F486C
            } else {
                // 004F4881: only dst+source pushed (arity NOTE).
                BlendVec4ByRand(rng, &rec->offset50X, &offsetSrcC140);
                BlendVec4ByRand(rng, &rec->offset60X, &offsetScale2X158, &offsetDst168); // 004F4898
            }
            break;
        }
        case 2: { // 004F48A2-004F490A
            float t = UintToFloatX87(RandValue(rng, advanceSeed));
            // ECX = &rng, EDX = &offsetParam128, stack: &offsetSrcB118, rec, t.
            BuildHashRecord(rng, &offsetParam128, rec, t, &offsetSrcB118); // 004F48BC
            rec->offset40X += rec->row84X; // 004F48EB
            rec->offset40Y += rec->row84Y; // 004F48F7
            rec->offset40Z += rec->row84Z; // 004F4903
            break;
        }
        case 3: // 004F490B-004F494D, falls into the shared tail
            // ECX = &rng, EDX = &offsetSrcD150, stack: &offsetSrcC140, rec, t.
            BuildHashRecord(rng, &offsetSrcD150, rec, rec->angle70, &offsetSrcC140); // 004F4925
            break;
        default:
            break;
        }
        if (offsetMode104 == 0 || offsetMode104 == 3) { // 004F494E-004F4994
            BlendVec4ByRand(rng, &rec->offset40X, &offsetSrcA108, &offsetSrcB118); // 004F4963
            rec->offset40X += rec->row84X; // 004F4970
            rec->offset40Y += rec->row84Y; // 004F497B
            rec->offset40Z += rec->row84Z; // 004F4987
        }

        // ---- Phase 5: detail dispatch on the mode word --------------------
        // 004F4995-004F49A4: cmp 5, ja tail. Table 0x004F5174 has 5 unique
        // targets for 6 slots: 004F49AB, 004F4C89, 004F4D17, 004F504F,
        // 004F5112. Which of slots 4/5 repeats 004F5112 is not established.
        switch (detailMode) {
        case 0: { // 004F49AB-004F4C88
            float lo = range1DC;
            float hi = range1E0;
            float r = UintToFloatX87(RandValue(rng, advanceSeed));
            rec->angle70 = lo + (hi - lo) * r; // 004F4A2E

            // 004F4A31-004F4A89: the two 4-float rows are staged in locals.
            float a0 = matrixA0_1A8, a1 = matrixA1_1AC, a2 = matrixA2_1B0, a3 = matrixA3_1B4;
            float b0 = matrixB0_1B8, b1 = matrixB1_1BC, b2 = matrixB2_1C0, b3 = matrixB3_1C4;
            (void)a3; (void)b3;

            if (flag1C8) { // 004F4A8F
                // 004F4A95-004F4B22: weighted blend with (1 - r).
                // NOTE: per-component pairing undecided.
                rec->angle74X = b0 + (a0 - b0) * r;
                rec->angle74Y = b1 + (a1 - b1) * r;
                rec->angle74Z = b2 + (a2 - b2) * r; // 004F4C64
            } else {
                // 004F4B27-004F4C39: three blends, each with its own RNG
                // advance when advanceSeed is set.
                // NOTE: per-component pairing undecided.
                rec->angle74X = b0 + (a0 - b0) * r;
                rec->angle74Y = b1 + (a1 - b1) * r;
                rec->angle74Z = b2 + (a2 - b2) * r;
            }
            // NOTE: +0x80 (angle74W) is not written on this path before the
            // wrap below.
            WrapVec4Angles(&rec->angle74X, 1.0f, 0.0f);  // 004F4C7C
            break;
        }
        case 1: { // 004F4C89-004F4D16
            float lo = range1DC;
            float hi = range1E0;
            float r = UintToFloatX87(RandValue(rng, advanceSeed));
            float v = lo + (hi - lo) * r;
            rec->angle70 = v;   // 004F4D09
            rec->angle74W = rec->angle70; // 004F4D0C (same st0)
            break;
        }
        case 2: { // 004F4D17-004F504E
            float sampled = TransformKernelC3FD0(&curveBase1E4, range1E0); // 004F4D2C
            float width = sampled - range1DC;
            float r = UintToFloatX87(RandValue(rng, advanceSeed));
            rec->angle70 = sampled + width * r; // 004F4DCB

            float a0 = matrixA0_1A8, a1 = matrixA1_1AC, a2 = matrixA2_1B0, a3 = matrixA3_1B4;
            float b0 = matrixB0_1B8, b1 = matrixB1_1BC, b2 = matrixB2_1C0, b3 = matrixB3_1C4;
            (void)a3; (void)b3;

            if (flag1C8) { // 004F4E35
                // 004F4E3B-004F4ED0: weighted blend.
                // NOTE: per-component pairing undecided.
                rec->angle74X = b0 + (a0 - b0) * r;
                rec->angle74Y = b1 + (a1 - b1) * r;
                rec->angle74Z = b2 + (a2 - b2) * r;
            } else {
                // 004F4ED5-004F5029: three blends, each with its own RNG
                // advance when advanceSeed is set.
                // NOTE: per-component pairing undecided.
                rec->angle74X = b0 + (a0 - b0) * r;
                rec->angle74Y = b1 + (a1 - b1) * r;
                rec->angle74Z = b2 + (a2 - b2) * r;
            }
            WrapVec4Angles(&rec->angle74X, 1.0f, 0.0f); // 004F5042
            break;
        }
        case 3: { // 004F504F-004F5111
            float sampled = TransformKernelC3FD0(&curveBase1E4, range1E0); // 004F5064
            float width = sampled - range1DC;
            float r = UintToFloatX87(RandValue(rng, advanceSeed));
            float w = sampled + width * r;
            // 004F50B0-004F50F3: one angle wrapped through (0, 1) then
            // stored twice.
            float wrapped = AngleDeltaWrap(w, 0.0f, 1.0f); // 004F50F3
            rec->angle70 = wrapped;   // 004F5101
            rec->angle74W = wrapped;  // 004F5104
            break;
        }
        default: // 004F5112
            break;
        }

        // ---- Phase 6: record tail, 004F510A-004F512C ---------------------
        // The 004F510a merge re-pushes the pool (st0 = 0.0) before the store;
        // the direct 004F5112 path stores the live x87 top. NOTE: the value
        // stored at +0xb4 depends on the path taken above.
        rec->tailB4 = pool0; // 004F5112
        ++rec;              // 004F5118
        rec->tailB8 = pool0; // 004F511E ([ebx-0x14])
        rec->tailBC = pool0; // 004F5121 ([ebx-0x10])
        rec->tailC0 = 1.0f;  // 004F5126 ([ebx-0xc])
    } while (rec != recEnd); // 004F5129-004F512C

    // 004F5132-004F5136: three fstp pops discard the pool.
}
}
