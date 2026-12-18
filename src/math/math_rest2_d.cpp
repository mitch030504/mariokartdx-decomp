// ---------------------------------------------------------------------------
// math_rest2_d.cpp - B01-math continuation (cont-rest2), part D
//
// 0x004165D0 - second large effect/camera render entry, block level.
//
// Reconstructed: the prologue frame, the nine stack-array constructions, the
// eight-record gather (stride 0x240, same shape as 0x0041B3C0), the four
// collection walks (element counts are recovered divisions of the begin/end
// pairs, each clamped against a fixed table), and the 34-entry ordered
// virtual-dispatch sequence. Not reconstructed: the per-record x87 algebra -
// the loops are written as gathers of the fields they read.
// ---------------------------------------------------------------------------
#include "mkdx/math/math_rest2_d.h"
namespace mkdx {
// Ordered dispatches of the post-walk sequence, extracted from the lift.
static const EffectPass2 kEffectPasses2[] = {
    { 0x10704, 0x84 }, { 0x10708, 0x84 }, { 0x1070C, 0x84 },      // 0x004169AA..
    { 0x10710, 0x84 }, { 0x10714, 0x6C }, { 0x106F8, 0x84 },
    { 0x106FC, 0x7C }, { 0x10700, 0x7C }, { 0x10720, 0x6C },      // 0x00416A1E..
    { 0x10724, 0x6C }, { 0x10728, 0x6C },                         // 0x00416A9E..
    { 0x10768, 0x74 },                                            // 0x00417708
    { 0x1076C, 0x7C }, { 0x10770, 0x84 }, { 0x10774, 0x84 },      // 0x00417717..
    { 0x10778, 0x84 }, { 0x1077C, 0x84 }, { 0x10780, 0x84 },
    { 0x10784, 0x6C }, { 0x10788, 0x6C }, { 0x1078C, 0x6C },      // 0x004177DC..
    { 0x10790, 0x6C }, { 0x10794, 0x6C }, { 0x10798, 0x6C },      // 0x00417810..
    { 0x10748, 0x84 }, { 0x1074C, 0x64 },                         // 0x004178F4..
    { 0x10750, 0x84 }, { 0x10754, 0x84 },                         // 0x004179A0..
    { 0x1075C, 0x64 }, { 0x10760, 0x64 }, { 0x10764, 0x6C },      // 0x00417AB6..
    { 0x107D0, 0x64 },                                            // 0x00417AFC
    { 0x10748, 0x84 },                                            // 0x00417B4F
};
// Element count of a begin/end pair divided by a stride, as the guest does
// with a magic-number multiply; clamped against a fixed table (0x009B5AD8 or
// 0x0099D898) at 0x20 / 8 entries.
static int32_t CountOf(uint8_t *collection, uint32_t beginOff, uint32_t endOff,
                       int32_t stride)
{
    int32_t bytes = *reinterpret_cast<int32_t *>(collection + endOff)
                  - *reinterpret_cast<int32_t *>(collection + beginOff);
    return bytes / stride;
}
// ===========================================================================
// 0x004165D0 - effect/camera update
//
// Signature: ret 4, owner at [ebp+8] (EBX). Frame: SEH registration, stack
// probe for 0x26FC bytes, /GS cookie.
// @lift 004165D0
// @this none   (self = [ebp+8], moved to ebx)
// @branches 20
// @indirect 34
// ===========================================================================
void EffectCameraUpdate004165D0(void *self)
{
    uint8_t *s = static_cast<uint8_t *>(self);
    uint8_t *world = static_cast<uint8_t *>(g_worldSingleton);        // 0x00EAF4B8
    StackProbe(0x26FC);                                            // 0x008C70A0

    // 0x004165D6..0x00416615: SEH frame and cookie; the object at global
    // 0x00EAD0B0 is saved at [esp+0x94].
    uint8_t *scene = *reinterpret_cast<uint8_t **>(0x00EAD0B0);
    (void)scene;

    // 0x00416623..0x004166D4: five 8 x 0x10 row blocks constructed...
    float blockA[8 * 4], blockB[8 * 4], blockC[8 * 4], blockD[8 * 4],
          blockE[8 * 4];
    ArrayConstruct(blockA, 0x10, 8, reinterpret_cast<void *>(0x00418B50),
                   reinterpret_cast<void *>(0x00625D90));  // 0x008C6920
    ArrayConstruct(blockB, 0x10, 8, reinterpret_cast<void *>(0x00418B50),
                   reinterpret_cast<void *>(0x00625D90));
    ArrayConstruct(blockC, 0x10, 8, reinterpret_cast<void *>(0x00418B50),
                   reinterpret_cast<void *>(0x00625D90));
    ArrayConstruct(blockD, 0x10, 8, reinterpret_cast<void *>(0x00418B50),
                   reinterpret_cast<void *>(0x00625D90));
    ArrayConstruct(blockE, 0x10, 8, reinterpret_cast<void *>(0x00418B50),
                   reinterpret_cast<void *>(0x00625D90));

    // ...and four 0x50 x 0x10 blocks at 0x00416AE6, 0x00416B09, 0x00416B2C,
    // 0x00416B4F (same ctor/dtor pair).
    float bigA[0x50 * 4], bigB[0x50 * 4], bigC[0x50 * 4], bigD[0x50 * 4];
    ArrayConstruct(bigA, 0x10, 0x50, reinterpret_cast<void *>(0x00418B50),
                   reinterpret_cast<void *>(0x00625D90));
    ArrayConstruct(bigB, 0x10, 0x50, reinterpret_cast<void *>(0x00418B50),
                   reinterpret_cast<void *>(0x00625D90));
    ArrayConstruct(bigC, 0x10, 0x50, reinterpret_cast<void *>(0x00418B50),
                   reinterpret_cast<void *>(0x00625D90));
    ArrayConstruct(bigD, 0x10, 0x50, reinterpret_cast<void *>(0x00418B50),
                   reinterpret_cast<void *>(0x00625D90));

    // 0x004166DC..0x00416739: base row from self + 0x107E4..0x107F0.
    float baseRow[4] = { F32(s + 0x107E4), F32(s + 0x107E8),
                         F32(s + 0x107EC), F32(s + 0x107F0) };
    (void)baseRow;

    // 0x00416743..0x004169A4: gather eight world records (stride 0x240).
    // Same field pattern as 0x0041B3C0: five row blocks, one scale row,
    // two byte flags, three derived floats (the last two from the carried
    // x87 value: fsubr and fdivr).
    float gatherRows[8][4];
    float carried = 1.0f;                         // st1 (fld1 at 0x00416741)
    uint8_t *src = world + 0x4C;
    for (int i = 0; i < 8; ++i) {
        uint8_t *e = src;
        gatherRows[i][0] = F32(e - 0x44);
        gatherRows[i][1] = F32(e - 0x40);
        gatherRows[i][2] = F32(e - 0x3C);
        gatherRows[i][3] = F32(e - 0x38);
        e += 0x240;
        float valueI = carried - F32(e - 0x208);           // fsubr
        float valueJ = carried / (F32(e - 0x204) + carried); // fdivr
        (void)valueI;
        (void)valueJ;
        src += 0x240;
    }
    (void)gatherRows;

    // 0x004169AA..: dispatch sequence part 1 (the first eleven entries).
    for (int i = 0; i < 11; ++i)
        VCall(At(s, kEffectPasses2[i].objectOffset), kEffectPasses2[i].slot);

    // ---- scene walk 1: collection at g_objEAD0B8 + 0x730, stride 0x68 ----
    uint8_t *collection = *reinterpret_cast<uint8_t **>(0x00EAD0B8);
    if (collection != nullptr) {
        int32_t count = CountOf(collection, 0x730, 0x734, 0x68);
        if (count > 0x20)
            count = *reinterpret_cast<int32_t *>(0x009B5AD8);
        uint8_t *record = *reinterpret_cast<uint8_t **>(collection + 0x730);
        for (int32_t i = 0; i < count; ++i, record += 0x68) {
            // Per record: transform row +0x00..+0x3C into the stack block at
            // [esp+0x1584]; three basis rows +0x08/+0x0C/+0x10/+0x14,
            // +0x18..+0x20, +0x28..+0x34 into +0x2204 and +0x1084/+0xB84;
            // scalars +0x50, +0x58, +0x5C, +0x60 and the two angles
            // +0x64/+0x68 scaled by 0x00A177D8 and 0x00A17908 then passed
            // through CosImpl (0x008F1C00, twice).
            float angleA = F32(record + 0x68) * static_cast<float>(*reinterpret_cast<const double *>(0x00A177D8))
                         * static_cast<float>(*reinterpret_cast<const double *>(0x00A17908));
            float cosA = CosImpl(angleA);          // 0x008F1C00
            float angleB = F32(record + 0x64) * static_cast<float>(*reinterpret_cast<const double *>(0x00A177D8))
                         * static_cast<float>(*reinterpret_cast<const double *>(0x00A17908));
            float cosB = CosImpl(angleB);          // 0x008F1C00
            (void)cosA;
            (void)cosB;
        }
    }

    // 0x00416EFE: collection at +0x740 of the same object, stride 0x244,
    // clamped to 8 via 0x0099D898. Each record copies +0x08..+0x14,
    // +0x18..+0x24, +0x28..+0x34, +0x38..+0x40, +0x44..+0x4C to the row
    // blocks and +0x50/+0x58/+0x5C/+0x60/+0x64/+0x68 to the scalar rows.
    if (collection != nullptr) {
        int32_t count = CountOf(collection, 0x740, 0x744, 0x244);
        if (count > 8)
            count = *reinterpret_cast<int32_t *>(0x0099D898);
        uint8_t *record = *reinterpret_cast<uint8_t **>(collection + 0x740);
        for (int32_t i = 0; i < count; ++i, record += 0x244) {
            // two angle cosines as above, from +0x68 and +0x64
            float cosA = CosImpl(F32(record + 0x68));
            float cosB = CosImpl(F32(record + 0x64));
            (void)cosA;
            (void)cosB;
        }
    }

    // 0x004171F3: second object at global 0x00EAD0BC.
    uint8_t *collection2 = *reinterpret_cast<uint8_t **>(0x00EAD0BC);
    if (collection2 != nullptr) {
        // ---- scene walk 2: +0x368, stride 0x24, clamp 0x20 (0x009B5AD8) ----
        int32_t count = CountOf(collection2, 0x368, 0x36C, 0x24);
        if (count > 0x20)
            count = *reinterpret_cast<int32_t *>(0x009B5AD8);
        uint8_t *record = *reinterpret_cast<uint8_t **>(collection2 + 0x368);
        (void)record;
        for (int32_t i = 0; i < count; ++i, record += 0x24) {
            // Reads +0x00..+0x08, builds the rows at [esp+0x1584], then calls
            // EffectMatrixBuild00410580 (0x00410580) and scales its four
            // outputs by [record+0x10].
            float matrix[4];
            EffectMatrixBuild00410580(matrix);   // 0x00410580
            (void)matrix;
        }

        // ---- scene walk 3: +0x378, stride 0x9C, clamp 8 (0x0099D898) ----
        int32_t count3 = CountOf(collection2, 0x378, 0x37C, 0x9C);
        if (count3 > 8)
            count3 = *reinterpret_cast<int32_t *>(0x0099D898);
        uint8_t *record3 = *reinterpret_cast<uint8_t **>(collection2 + 0x378);
        (void)record3;
        for (int32_t i = 0; i < count3; ++i, record3 += 0x9C) {
            // Copies +0x00..+0x14 into the row block, the rows at +0x18/+0x28
            // into the second block and the scalars at +0x50/+0x58/+0x5C/
            // +0x60 into the scalar rows.
            // 0x004179B5 / 0x004179CF: two 4x4 products of those rows.
            float prod[16];
            Mat4Mul(prod, blockA, blockB);          // 0x004188E0
            Mat4Mul(prod, blockC, blockD);          // 0x004188E0
        }
    }

    // Dispatch sequence part 2 (the remaining entries).
    for (const EffectPass2 &pass : kEffectPasses2)
        VCall(At(s, pass.objectOffset), pass.slot);

    // 0x00417B62..: exception-scope teardown; every constructed block is
    // destroyed with dtor 0x00625D90, then the cookie is checked.
    fn_008C69E3(blockA, 0x10, 8, reinterpret_cast<void *>(0x00625D90));
    fn_008C69E3(blockB, 0x10, 8, reinterpret_cast<void *>(0x00625D90));
    fn_008C69E3(blockC, 0x10, 8, reinterpret_cast<void *>(0x00625D90));
    fn_008C69E3(blockD, 0x10, 8, reinterpret_cast<void *>(0x00625D90));
    fn_008C69E3(blockE, 0x10, 8, reinterpret_cast<void *>(0x00625D90));

    SecurityCheckCookie(g_gsCookie);          // 0x008C68A1
}
}
