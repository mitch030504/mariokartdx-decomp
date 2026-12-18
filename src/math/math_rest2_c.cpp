// ---------------------------------------------------------------------------
// math_rest2_c.cpp - B01-math continuation (cont-rest2), part C
//
// 0x0041B3C0 - effect render entry, block level.
//
// Reconstructed: the prologue (SEH frame, /GS cookie, viewport matrix copy),
// the 8-element gather loop over the world records (stride 0x240), the
// ordered virtual-dispatch sequence (objects and vtable slots exact), and the
// exception-scope teardown. Not reconstructed: the per-site argument
// assembly and the x87 algebra of the gather; the dispatch arguments are
// pushed by the guest and are not tabulated.
// ---------------------------------------------------------------------------
#include "mkdx/math/math_rest2_c.h"
#include "mkdx/math/vec3.h"
namespace mkdx {
// Ordered dispatches of the post-loop sequence (object field -> vtable byte
// slot), extracted from the lift. Entry 1 of the lift (a call on the object at
// global 0x00EABAA8) is written before the table; the last two sites are
// written after it because they chain into returned objects.
static const EffectPass kEffectPasses[] = {
    { 0x110B8, 0x74 },                                            // 0x0041B92B
    { 0x10730, 0x64 }, { 0x10874, 0x64 }, { 0x109B8, 0x64 },      // 0x0041B93B..
    { 0x10AFC, 0x64 }, { 0x10C40, 0x64 }, { 0x10D84, 0x64 },
    { 0x11010, 0x64 }, { 0x1101C, 0x64 }, { 0x11020, 0x64 },      // 0x0041B9A4..
    { 0x11024, 0x64 }, { 0x11028, 0x64 }, { 0x1102C, 0x64 },
    { 0x11044, 0x64 }, { 0x11048, 0x64 }, { 0x1104C, 0x64 },      // 0x0041BA69..
    { 0x11050, 0x64 }, { 0x11054, 0x64 }, { 0x11058, 0x64 },
    { 0x1105C, 0x64 }, { 0x11060, 0x6C },                         // 0x0041BAF9
    { 0x110C4, 0x84 }, { 0x110C8, 0x64 },                         // 0x0041BB48..
    { 0x110CC, 0x84 }, { 0x110D0, 0x84 }, { 0x110D4, 0x6C },      // 0x0041BC5D..
    { 0x110D8, 0x64 }, { 0x110DC, 0x64 }, { 0x110E0, 0x6C },      // 0x0041BCB7..
    { 0x111C4, 0x64 },                                            // 0x0041BCFC
    { 0x110C4, 0x84 },                                            // 0x0041BD3F
    { 0x11030, 0x64 }, { 0x11034, 0x6C },                         // 0x0041BD52..
    { 0x11064, 0x84 }, { 0x11068, 0x84 }, { 0x1106C, 0x84 },      // 0x0041BD7C..
    { 0x11070, 0x84 }, { 0x11074, 0x6C }, { 0x11088, 0x84 },      // 0x0041BDD0..
    { 0x1108C, 0x7C }, { 0x11090, 0x7C },                         // 0x0041BE21..
    { 0x1107C, 0x6C }, { 0x11080, 0x6C }, { 0x11084, 0x6C },      // 0x0041BE53..
    { 0x11078, 0x84 },                                            // 0x0041BF1B
    { 0x10FF8, 0x64 }, { 0x10FFC, 0x64 }, { 0x11000, 0x64 },      // 0x0041BF69..
    { 0x11004, 0x64 }, { 0x11008, 0x64 }, { 0x1100C, 0x64 },
    { 0x11010, 0x64 }, { 0x1101C, 0x64 }, { 0x11018, 0x64 },      // 0x0041BFD9
    { 0x11018, 0x10 },                                            // 0x0041C000
};
namespace {

// Gather source: the world block. Eight records of stride 0x240 starting at
// +0x08; the field roles are not established, so the rows are named A..E.
struct WorldGatherArrays {
    float rowA[8][4];    // [ebp-0x3b4]
    float rowB[8][4];    // [ebp-0x234]
    float rowC[8][4];    // [ebp-0x1b4]
    float rowD[8][4];    // [ebp-0x2b4]
    float scaleE[8];     // [ebp-0x134]
    uint8_t flagF[8];    // [ebp-0x98]
    uint8_t flagG[8];    // [ebp-0xd8]
    float valueH[8];     // [ebp-0xb8]
    float valueI[8];     // [ebp-0xf8]
    float valueJ[8];     // [ebp-0x118]
};

} // namespace
// ===========================================================================
// 0x0041B3C0 - effect render entry
//
// Signature: ret 4, the owner object is [ebp+8] (loaded into EBX).
// @lift 0041B3C0
// @this none   (self = [ebp+8], moved to ebx)
// @branches 11
// @indirect 57
// ===========================================================================
void EffectRender0041B3C0(void *self)
{
    uint8_t *s = static_cast<uint8_t *>(self);
    uint8_t *world = static_cast<uint8_t *>(g_worldSingleton);        // 0x00EAF4B8
    uint8_t *renderer = static_cast<uint8_t *>(g_rendererSingleton);  // 0x00EAF4B0

    // 0x0041B3C3..0x0041B3E8: SEH registration (-1, handler 0x008F79BA) and
    // the /GS cookie stored at [ebp-0x14].
    uint32_t cookie = g_gsCookie ^ static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(s));
    (void)cookie;

    // 0x0041B404..0x0041B41E: the 16 dwords of viewport + 0x34 are copied to
    // [ebp-0x3f4]; [ebp-0x404] keeps the world block and [ebp-0x40C] the
    // object at global 0x00EAD0B0.
    uint8_t *viewport = *reinterpret_cast<uint8_t **>(renderer + 0xEE8);
    float viewCopy[16];
    for (int i = 0; i < 16; ++i)
        viewCopy[i] = F32(viewport + 0x34 + i * 4);
    (void)viewCopy;

    // 0x0041B42C..0x0041B4C9: a four-vector normalisation.
    Vec4f normalise;
    normalise.x = F32(viewport + 0x0);
    normalise.y = F32(viewport + 0x4);
    normalise.z = F32(viewport + 0x8);
    normalise.w = 0.0f;
    EffectVecSetup00418890(&normalise);               // 0x00418890
    Vec3NormalizeRec4(&normalise);                     // 0x004187F0

    // 0x0041B4D0..0x0041B565: seven 8-element arrays of 0x10-byte rows,
    // constructed with ctor 0x00418B50 and dtor 0x00625D90.
    float rows0[8 * 4];   // [ebp-0x3b4]
    float rows1[8 * 4];   // [ebp-0x234]
    float rows2[8 * 4];   // [ebp-0x1b4]
    float rows3[8 * 4];   // [ebp-0x2b4]
    float rows4[8 * 4];   // [ebp-0x334]
    float rows5[8 * 4];   // [ebp-0x47c]
    uint32_t rows6[8 * 4]; // [ebp-0x44]
    ArrayConstruct(rows0, 0x10, 8, reinterpret_cast<void *>(0x00418B50),
                   reinterpret_cast<void *>(0x00625D90));  // 0x008C6920
    ArrayConstruct(rows1, 0x10, 8, reinterpret_cast<void *>(0x00418B50),
                   reinterpret_cast<void *>(0x00625D90));
    ArrayConstruct(rows2, 0x10, 8, reinterpret_cast<void *>(0x00418B50),
                   reinterpret_cast<void *>(0x00625D90));
    ArrayConstruct(rows3, 0x10, 8, reinterpret_cast<void *>(0x00418B50),
                   reinterpret_cast<void *>(0x00625D90));
    ArrayConstruct(rows4, 0x10, 8, reinterpret_cast<void *>(0x00418B50),
                   reinterpret_cast<void *>(0x00625D90));
    ArrayConstruct(rows5, 0x10, 8, reinterpret_cast<void *>(0x00418B50),
                   reinterpret_cast<void *>(0x00625D90));

    // 0x0041B569..0x0041B5D8: the base row comes from self + 0x111D8..0x111E4.
    // The lift stores it into the four words at [ebp-0x48c..-0x480] (the block
    // at [ebp-0x49c] normalised above); the exact stack aliasing between the
    // frame blocks is not reconstructed.
    float baseRow[4] = { F32(s + 0x111D8), F32(s + 0x111DC),
                         F32(s + 0x111E0), F32(s + 0x111E4) };
    (void)baseRow;

    // 0x0041B5E6..0x0041B8C7: gather eight world records.
    WorldGatherArrays gather;
    float carried = 1.0f;                              // st1, fld1 0x0041B5E4
    uint8_t *src = world + 0x4C;                        // eax, advanced by 0x240
    for (int i = 0; i < 8; ++i) {                       // ecx < 0x80 step 0x10
        uint8_t *e = src;                              // [eax-0x44] = e - 0x44
        gather.rowA[i][0] = F32(e - 0x44);              // +0x08
        gather.rowA[i][1] = F32(e - 0x40);
        gather.rowA[i][2] = F32(e - 0x3C);
        gather.rowA[i][3] = F32(e - 0x38);              // +0x14
        gather.rowB[i][0] = F32(e - 0x34);              // +0x18
        gather.rowB[i][1] = F32(e - 0x30);
        gather.rowB[i][2] = F32(e - 0x2C);
        gather.rowB[i][3] = F32(e - 0x28);              // +0x24
        gather.rowC[i][0] = F32(e - 0x24);              // +0x28
        gather.rowC[i][1] = F32(e - 0x20);
        gather.rowC[i][2] = F32(e - 0x1C);
        gather.rowC[i][3] = F32(e - 0x18);              // +0x34
        gather.rowD[i][0] = F32(e - 8);                 // +0x44
        gather.rowD[i][1] = F32(e - 4);                 // +0x48
        gather.rowD[i][2] = F32(e);                     // +0x4C
        gather.rowD[i][3] = 0.0f;                       // fldz
        gather.scaleE[i] = F32(e + 0xC);                // +0x58
        e += 0x240;                                    // add eax, 0x240
        // row E (three floats at e-0x218..) is stored at [ebp+ecx-0x344].
        gather.rowA[i][0] = F32(e - 0x218);
        gather.rowA[i][1] = F32(e - 0x214);
        gather.rowA[i][2] = F32(e - 0x210);
        // rows E/F/G/H/I/J from the next record window
        gather.flagF[i] = *reinterpret_cast<uint8_t *>(e - 0x220);  // +0x6C
        gather.flagG[i] = *reinterpret_cast<uint8_t *>(e - 0x200);  // +0x8C
        gather.valueH[i] = F32(e - 0x20C);                          // +0x80
        gather.valueI[i] = carried - F32(e - 0x208);                // fsubr, +0x84
        gather.valueJ[i] = carried / (F32(e - 0x204) + carried);    // fdivr, +0x88
        // (row E = e-0x218.., three floats, stored at [ebp+ecx-0x344])
        src += 0x240;
    }
    (void)gather;

    // 0x0041B8CD..0x0041B919: first object comes from a global, not self.
    if (g_objEAF49C != nullptr) {
        // [ebp-0x40C] = g_objEAF49C; the dispatch target is [0x00EABAA8].
    }
    VCall(*reinterpret_cast<void **>(0x00EABAA8), 0x60, 8);       // 0x0041B90E

    // [ebp-0x40C] -> +0xB4 is set to 1 right after (0x0041B921).
    *reinterpret_cast<uint32_t *>(static_cast<uint8_t *>(g_objEAF49C) + 0xB4) = 1;

    // 0x0041BF3D: two words of g_objEC29C0 are fed to the next two slots.
    uint32_t ec29c0a = U32(static_cast<uint8_t *>(g_objEC29C0) + 8);
    uint32_t ec29c0b = U32(static_cast<uint8_t *>(g_objEC29C0) + 4);
    (void)ec29c0a; (void)ec29c0b;

    // The ordered pass sequence (objects and slots exact).
    for (const EffectPass &pass : kEffectPasses)
        VCall(At(s, pass.objectOffset), pass.slot);

    // 0x0041BB73..0x0041BBE5: the branch block that runs when
    // [+0x111C4] != 0 and [+0x111CC] > 0. Two 4x4 products feed the rows the
    // constructors above built; the array rows are reused at their second
    // base ([ebp-0x47c], rows5).
    if (*reinterpret_cast<int32_t *>(s + 0x111C4) != 0
        && *reinterpret_cast<int32_t *>(s + 0x111CC) > 0) {
        float p0[16], p1[16];
        Mat4Mul(p0, reinterpret_cast<const float *>(s + 0x354),
                reinterpret_cast<const float *>(rows5));       // 0x004188E0
        Mat4Mul(p1, reinterpret_cast<const float *>(s + 0x394),
                reinterpret_cast<const float *>(rows4));       // 0x004188E0
        EffectMatrixFetch0041D980(p0);                         // 0x0041D980
        EffectMatrixFetch0041D980(p1);                         // 0x0041D980
        EffectTruncate0040F3E0();                              // 0x0040F3E0
    }

    // 0x0041BFE9..0x0041C012: chained dispatch through the selected object.
    uint32_t select = 0;   // esi: 0 or 1 (set from the +0x11184 null test)
    void *item = *reinterpret_cast<void **>(s + 0x10FC4 + select * 4);
    uint32_t handle = VCallReturn(item, 0x10, 0);
    VCall(reinterpret_cast<void *>(handle), 0x1C, 0);

    // 0x0041C014..0x0041C0AD: exception-scope teardown; each constructed
    // array is destroyed with dtor 0x00625D90.
    fn_008C69E3(rows6, 0x10, 2, reinterpret_cast<void *>(0x00625D90)); // 0x008C69E3
    fn_008C69E3(rows4, 0x10, 8, reinterpret_cast<void *>(0x00625D90));
    fn_008C69E3(rows2, 0x10, 8, reinterpret_cast<void *>(0x00625D90));
    fn_008C69E3(rows1, 0x10, 8, reinterpret_cast<void *>(0x00625D90));
    fn_008C69E3(rows3, 0x10, 8, reinterpret_cast<void *>(0x00625D90));
    fn_008C69E3(rows0, 0x10, 8, reinterpret_cast<void *>(0x00625D90));

    // 0x0041C0AD..0x0041C0C8: SEH restore and cookie check.
    SecurityCheckCookie(g_gsCookie);
}
}
