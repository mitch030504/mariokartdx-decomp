// ---------------------------------------------------------------------------
// math_rest_g.cpp - remaining math batch, part G
//
// 0x00420410. Structure-first reconstruction of the 66-dispatch submit:
// the guard, the record selection, the two registry dispatches, the
// homogeneous interface/value submits and the decidable special blocks are
// transcribed. Field offsets are kept numeric with the map in
// math_rest_g.h; the x87 staging is summarised where it resists.
// ---------------------------------------------------------------------------
#include <cstdint>
#include <cstring>
#include "mkdx/math/math_rest_g.h"
namespace mkdx {
namespace {

typedef uint32_t (*SlotFn)(void *, uint32_t, uint32_t, uint32_t, uint32_t,
                           uint32_t, uint32_t);

uint32_t InvokeFrom(void *vtableOwner, void *ecxValue, int slot,
                    uint32_t a1 = 0, uint32_t a2 = 0, uint32_t a3 = 0,
                    uint32_t a4 = 0, uint32_t a5 = 0, uint32_t a6 = 0)
{
    void **vt = *reinterpret_cast<void ***>(vtableOwner);
    return reinterpret_cast<SlotFn>(vt[slot / 4])(ecxValue, a1, a2, a3, a4, a5,
                                                  a6);
}

uint32_t Submit(void *iface, int slot, uint32_t a1 = 0, uint32_t a2 = 0,
                uint32_t a3 = 0, uint32_t a4 = 0)
{
    void *inner = *static_cast<void **>(iface);
    return InvokeFrom(inner, inner, slot, a1, a2, a3, a4);
}

uint32_t Bits(float value)
{
    uint32_t bits;
    memcpy(&bits, &value, sizeof(bits));
    return bits;
}

// Word access by byte offset on the owner (structure-first: the header keeps
// the offset map).
template <class T>
T &At(void *base, uint32_t offset)
{
    return *reinterpret_cast<T *>(static_cast<uint8_t *>(base) + offset);
}

void *IfaceAt(void *base, uint32_t offset)
{
    return At<void *>(base, offset);
}

} // namespace
// ===========================================================================
// 0x00420410 - effect draw-list submit
//
// Guard: owner+0x54 and owner+0x84 must both be set. The record is
// owner->entries32C[owner->index3B8]; its +0x110 word feeds the first
// registry dispatch. [0xEAF49C]+0xB4 = 2 marks the render-state object.
//
// The body then submits about ninety interface/value pairs. The homogeneous
// runs are transcribed below; the remaining staged-float submits are listed
// in the header map and marked at the end of each run.
//
// The x87 part that resists: the block at [ebp-0x3C] (record position),
// the rotation builds 0x00838050 with constants A18280 / A1827C, the
// 0x00837CA0 products and the EC5B2C..EC5B38 accumulators. Those are
// reconstructed at block level only.
//
// @lift 00420410
// @this none   (owner = [ebp+8] -> EBX, never reloaded)
// @branches 13
// @indirect 66
// ===========================================================================
void EffectDrawListSubmit00420410(EffectDrawList *list)
{
    if (list->field54 == 0 || list->field84 == 0) {
        SecurityCheckCookie(g_stackCookie);
        return;
    }

    uint32_t index = list->index3B8;                   // +0x3B8
    EffectDrawEntry *selected =
        static_cast<EffectDrawEntry *>(list->entries32C[index]);
    uint32_t provider = *reinterpret_cast<uint32_t *>(
        reinterpret_cast<uint8_t *>(selected) + 0x110);
    void *renderRoot = g_renderRoot;
    void *registry = g_d3dRegistryA8;

    // ---- 0x00420468: registry dispatch -------------------------------------
    uint32_t block5C[8] = { provider, 0, 0, 0, 0, 0, 0, 0 };
    InvokeFrom(registry, registry, 0x60,
               reinterpret_cast<uint32_t>(registry), 8,
               reinterpret_cast<uint32_t>(block5C),
               *reinterpret_cast<uint32_t *>(
                   reinterpret_cast<uint8_t *>(renderRoot) + 0x8B8)); // 0x0042049C

    *reinterpret_cast<uint32_t *>(
        reinterpret_cast<uint8_t *>(g_objEAF49C) + 0xB4) = 2;  // 0x0042049E

    // ---- 0x004204A8: four 16-dword blocks, slot 0x6C ------------------------
    // Each call pushes (2, 0, block address, iface).
    Submit(IfaceAt(list, 0xBC), 0x6C, 2, 0, reinterpret_cast<uint32_t>(
               reinterpret_cast<uint8_t *>(list) + 0x33C));
    Submit(IfaceAt(list, 0xC0), 0x6C, 2, 0, reinterpret_cast<uint32_t>(
               reinterpret_cast<uint8_t *>(list) + 0x344));
    Submit(IfaceAt(list, 0xD4), 0x6C, 2, 0, reinterpret_cast<uint32_t>(
               reinterpret_cast<uint8_t *>(list) + 0x34C));
    Submit(IfaceAt(list, 0xD8), 0x6C, 2, 0, reinterpret_cast<uint32_t>(
               reinterpret_cast<uint8_t *>(list) + 0x354));
    Submit(IfaceAt(list, 0xDC), 0x6C, 2, 0, reinterpret_cast<uint32_t>(
               reinterpret_cast<uint8_t *>(list) + 0x35C));

    // ---- 0x0042050A: staged floats ----------------------------------------
    Submit(IfaceAt(list, 0xC4), 0x64, Bits(At<float>(list, 0x3A8)));
    Submit(IfaceAt(list, 0xC8), 0x64, Bits(At<float>(list, 0x3AC)));
    Submit(IfaceAt(list, 0xCC), 0x64, Bits(At<float>(list, 0x3B0)));
    Submit(IfaceAt(list, 0xD0), 0x64, Bits(At<float>(list, 0x3B4)));

    // ---- 0x004205B5: interface/value pairs, slot 0x64 ----------------------
    Submit(IfaceAt(list, 0xE0), 0x64, At<uint32_t>(list, 0x84));
    Submit(IfaceAt(list, 0xE4), 0x64, At<uint32_t>(list, 0x88));
    Submit(IfaceAt(list, 0xE8), 0x64, At<uint32_t>(list, 0x8C));
    Submit(IfaceAt(list, 0xEC), 0x64, At<uint32_t>(list, 0x90));
    Submit(IfaceAt(list, 0xF0), 0x64, At<uint32_t>(list, 0x94));
    Submit(IfaceAt(list, 0xFC), 0x64, At<uint32_t>(list, 0xA0));
    Submit(IfaceAt(list, 0x104), 0x64, At<uint32_t>(list, 0x364));
    Submit(IfaceAt(list, 0x108), 0x64, At<uint32_t>(list, 0x368));
    Submit(IfaceAt(list, 0x10C), 0x64, At<uint32_t>(list, 0x36C));
    Submit(IfaceAt(list, 0x114), 0x64, At<uint32_t>(list, 0x370));
    Submit(IfaceAt(list, 0x1C8), 0x64, At<uint32_t>(list, 0x3BC));
    Submit(IfaceAt(list, 0x120), 0x64, At<uint32_t>(list, 0x374));

    // ---- 0x004206C3: two selector submits ----------------------------------
    Submit(IfaceAt(list, 0x110), 0x74, At<uint8_t>(list, 0x37C));

    // The selector is built from four bytes: each != 0 contributes one bit,
    // lowest byte first (setne + lea chains), and is stored at +0x378.
    uint32_t selector = (At<uint8_t>(list, 0x37D) != 0 ? 1u : 0u)
                      + (At<uint8_t>(list, 0x37C) != 0 ? 2u : 0u)
                      + (At<uint8_t>(list, 0x37E) != 0 ? 4u : 0u)
                      + (At<uint8_t>(list, 0x37F) != 0 ? 8u : 0u);
    At<uint32_t>(list, 0x378) = selector;
    Submit(IfaceAt(list, 0x11C), 0x74, selector);

    // ---- 0x00420723: constants and the record block ------------------------
    Submit(IfaceAt(list, 0x118), 0x64, Bits(g_constA94F54));
    Submit(IfaceAt(list, 0xF4), 0x64, At<uint32_t>(list, 0x98));

    // 0x00420750: the record at [mathRoot] + [mathRoot+0xEEC]*0x1A8.
    uint8_t *mathRoot = reinterpret_cast<uint8_t *>(g_mathRoot);
    uint8_t *record = mathRoot
                   + *reinterpret_cast<uint32_t *>(mathRoot + 0xEEC) * 0x1A8;
    float block3C[6];                                  // [ebp-0x3C]
    block3C[0] = *reinterpret_cast<float *>(record);            // +0x00
    block3C[1] = *reinterpret_cast<float *>(record + 4);        // -> [ebp-0x24] -> [ebp-0x38]
    block3C[2] = *reinterpret_cast<float *>(record + 8);        // -> [ebp-0x18] -> [ebp-0x34]
    block3C[3] = 0.0f;                                  // [ebp-0x30], overwritten below
    block3C[3] = *reinterpret_cast<float *>(record + 0x30);     // [ebp-0x30]
    At<uint32_t>(block3C, 0x0C) = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(mathRoot));        // [ebp-0x2C]
    Submit(IfaceAt(list, 0x164), 0x6C,
           reinterpret_cast<uint32_t>(block3C));      // 0x004207A1

    // ---- 0x004207A3: one-time global initialisation ------------------------
    // [0xEC5B4C] bit 0 gates it; the four floats are zeroed and 0x00941FD0
    // is registered with 0x008C6AED.
    if ((g_renderFlagsEC5B4C & 1u) == 0) {
        g_renderFlagsEC5B4C |= 1u;
        g_renderFloatEC5B48 = 0.0f;
        g_renderFloatEC5B44 = 0.0f;
        g_renderFloatEC5B40 = 0.0f;
        g_renderFloatEC5B3C = 0.0f;
        FsRegisterFunction(g_atExit941FD0);           // 0x008C6AED
    }

    // ---- 0x004207DA: the +0x1E0 record block ------------------------------
    if (list->record1E0 != nullptr) {
        uint8_t *rec = static_cast<uint8_t *>(list->record1E0);
        Submit(IfaceAt(list, 0x168), 0x6C, static_cast<uint32_t>(
                   reinterpret_cast<uintptr_t>(rec + 4)));       // 0x004207F8
        Submit(IfaceAt(list, 0x16C), 0x64,
               Bits(*reinterpret_cast<float *>(rec + 0x14)));    // 0x00420813
        Submit(IfaceAt(list, 0x170), 0x64,
               Bits(*reinterpret_cast<float *>(rec + 0x18)
                    + *reinterpret_cast<float *>(rec + 0x14)));  // 0x00420837
        Submit(IfaceAt(list, 0x178), 0x84, *rec);                // 0x00420852
        Submit(IfaceAt(list, 0x17C), 0x84, At<uint8_t>(list, 0x338)); // 0x0042086B
        Submit(IfaceAt(list, 0x194), 0x64, At<uint32_t>(list, 0x2F0)); // 0x00420880
        Submit(IfaceAt(list, 0x198), 0x64,
               *reinterpret_cast<uint32_t *>(
                   static_cast<uint8_t *>(list->field328) + 0x10C)); // 0x0042089B

        // 0x00420912: second one-time block (bit 1 of the same flags).
        if ((g_renderFlagsEC5B4C & 2u) == 0) {
            g_renderFlagsEC5B4C |= 2u;
            g_renderFloatEC5B38 = 0.0f;
            g_renderFloatEC5B34 = 0.0f;
            g_renderFloatEC5B30 = 0.0f;
            g_renderFloatEC5B2C = 0.0f;
            FsRegisterFunction(g_atExit941FC0);   // 0x008C6AED
        }
        Submit(IfaceAt(list, 0x180), 0x64, Bits(g_constA94F58));  // 0x004208B3
        Submit(IfaceAt(list, 0x18C), 0x64, Bits(g_constEAD0D4));  // 0x004208CB
        Submit(IfaceAt(list, 0x188), 0x64, Bits(g_constA94F5C));  // 0x004208E3
        Submit(IfaceAt(list, 0x190), 0x64, Bits(g_constA94F60));  // 0x004208FB
        Submit(IfaceAt(list, 0x19C), 0x74, g_constEAD0D8);        // 0x00420910

        // 0x00420949: vec3 normalise + build two rotations and products;
        // only the block-level shape is reconstructed (see the header note).
        Fn41FA70(reinterpret_cast<uint32_t *>(&block3C[3]),
                 reinterpret_cast<float *>(block3C + 4));  // 0x0042094F (ECX, ESI)
        Vec3NormalizeInPlace(reinterpret_cast<Vec3f *>(block3C + 4)); // 0x00420959
        // [ebp-0x24] is staged from [0xEC29BC]+4 and scaled into [ebp-0x20].
        At<float>(block3C, 8) = *reinterpret_cast<float *>(
            static_cast<uint8_t *>(g_objEC29BC) + 4);
        float angle = At<float>(block3C, 8) * g_constAAAC40;     // [ebp-0x20]
        At<float>(block3C, 0x0C) *= g_constAAAC40;               // [ebp-0x1C]
        At<float>(block3C, 0x08) *= g_constAAAC40;               // [ebp-0x18]
        Mat4RotY(reinterpret_cast<Mat4 *>(block3C + 6), g_constA18280); // 0x004209A2
        Mat4MulVec4(reinterpret_cast<Vec3f *>(block3C + 2),
                    reinterpret_cast<Mat4 *>(block3C + 6),
                    reinterpret_cast<Vec3f *>(block3C + 4));  // 0x004209B4
        ScaleVec3(reinterpret_cast<Vec3f *>(block3C + 5),
                  reinterpret_cast<Vec3f *>(block3C + 2),
                  At<float>(block3C, 0x10));             // 0x004209BE
        (void)angle;
        Mat4RotY(reinterpret_cast<Mat4 *>(block3C + 6), g_constA1827C); // 0x004209D9
        Mat4MulVec4(reinterpret_cast<Vec3f *>(block3C + 6),
                    reinterpret_cast<Mat4 *>(block3C + 6),
                    reinterpret_cast<Vec3f *>(block3C + 4));  // 0x004209EB
        ScaleVec3(reinterpret_cast<Vec3f *>(block3C + 4),
                  reinterpret_cast<Vec3f *>(block3C + 6),
                  At<float>(block3C, 0x10));             // 0x004209F5
        // 0x004209FA: the two accumulators are decremented.
        g_renderFloatEC5B2C -= At<float>(block3C, 1);   // [ebp-0x14]
        g_renderFloatEC5B30 -= At<float>(block3C, 0);   // [ebp-0x10]
        g_renderFloatEC5B34 -= At<float>(block3C, 4) * g_constA179A8;
        g_renderFloatEC5B38 -= At<float>(block3C, 2) * g_constA179A8;
        Submit(IfaceAt(list, 0x184), 0x6C, 0);          // 0x00420A53
    }

    // ---- 0x00420A58: the +0x1DC record block ------------------------------
    if (list->record1DC != nullptr) {
        uint8_t *rec = static_cast<uint8_t *>(list->record1DC);
        Submit(IfaceAt(list, 0x1A0), 0x64,
               Bits(*reinterpret_cast<float *>(rec + 0x1C)));    // 0x00420A79
        Submit(IfaceAt(list, 0x1A8), 0x64,
               Bits(*reinterpret_cast<float *>(rec + 0x20)));    // 0x00420A94
        Submit(IfaceAt(list, 0x1A4), 0x64,
               Bits(*reinterpret_cast<float *>(record - mathRoot + 0x30))); // 0x00420AA9
        Submit(IfaceAt(list, 0x178), 0x84, *rec);                // 0x00420AC4
        Submit(IfaceAt(list, 0x168), 0x6C, static_cast<uint32_t>(
                   reinterpret_cast<uintptr_t>(rec + 4)));       // 0x00420ADC
        Submit(IfaceAt(list, 0x16C), 0x64,
               Bits(*reinterpret_cast<float *>(rec + 0x14)));    // 0x00420AF7
        Submit(IfaceAt(list, 0x170), 0x64,
               Bits(*reinterpret_cast<float *>(rec + 0x18)
                    + *reinterpret_cast<float *>(rec + 0x14)));  // 0x00420B1B

        // 0x00420B1D: fcom 0.0 with [rec+0x18]; the ordered path keeps
        // 1.0/[rec+0x18], the unordered (or parity) path loads A17A70.
        float inverse;
        {
            float divisor = *reinterpret_cast<float *>(rec + 0x18);
            inverse = (divisor == 0.0f) ? g_constA17A70 : 1.0f / divisor;
        }
        Submit(IfaceAt(list, 0x174), 0x64, Bits(inverse));      // 0x00420B56
    }

    // ---- 0x00420B58: the 0x1CC camera-dependent block ---------------------
    // fcom 0.0 with [owner+0x380]; ordered selects the mapping path, the
    // parity path stages the constant at 0x98BCBC and the carried st(0).
    float block14[4];                                  // [ebp-0x14]
    if (At<float>(list, 0x380) != 0.0f) {
        InvokeFrom(g_objEAEE90, g_objEAEE90, 0x20);     // 0x00420B74
        Fn65E510(0, 1, block14);                        // 0x00420B7F
        MapViewportPoint(reinterpret_cast<Vec2f *>(block14 + 2),
                        reinterpret_cast<const Vec3f *>(block14));         // 0x0076D2D0
        block14[0] = block14[2] / static_cast<float>(g_countA79B1C);
        block14[1] = block14[3] / static_cast<float>(g_countA79B20);
        block14[2] = block14[0];
        block14[3] = block14[1];
    } else {
        block14[0] = g_const98BCBC;
        block14[1] = g_const98BCBC;
        block14[2] = block14[1];
        block14[3] = 0.0f;
    }
    Submit(IfaceAt(list, 0x1CC), 0x6C,
           reinterpret_cast<uint32_t>(block14));       // 0x00420BCB / 0x00420BF1

    // ---- 0x00420BF3: two nested submits -----------------------------------
    Submit(IfaceAt(list, 0x1D0), 0x64, Bits(At<float>(list, 0x39C))); // 0x00420C09
    void *chain = g_objEAEE84;
    uint32_t nested = 0;
    if (chain != nullptr) {
        void *p = *reinterpret_cast<void **>(static_cast<uint8_t *>(chain) + 0x38);
        if (p != nullptr && *reinterpret_cast<void **>(static_cast<uint8_t *>(p) + 0x2580) != nullptr)
            nested = *reinterpret_cast<uint32_t *>(
                *reinterpret_cast<void **>(static_cast<uint8_t *>(p) + 0x2580)) ;
    }
    Submit(IfaceAt(list, 0x1D4), 0x74, nested);        // 0x00420C3D
    nested = 0;
    if (chain != nullptr) {
        void *p = *reinterpret_cast<void **>(static_cast<uint8_t *>(chain) + 0x38);
        if (p != nullptr && *reinterpret_cast<void **>(static_cast<uint8_t *>(p) + 0x2584) != nullptr)
            nested = *reinterpret_cast<uint32_t *>(
                *reinterpret_cast<void **>(static_cast<uint8_t *>(p) + 0x2584)) ;
    }
    Submit(IfaceAt(list, 0x1D8), 0x74, nested);        // 0x00420C67

    // ---- 0x00420C69: the tail submits -------------------------------------
    Submit(IfaceAt(list, 0x1AC), 0x64, Bits(At<float>(list, 0x380))); // 0x00420C7F
    Submit(IfaceAt(list, 0x1B0), 0x64, Bits(At<float>(list, 0x384))); // 0x00420C97
    Submit(IfaceAt(list, 0x1B4), 0x64, Bits(At<float>(list, 0x388))); // 0x00420CAF
    Submit(IfaceAt(list, 0x1B8), 0x6C,
           reinterpret_cast<uint32_t>(reinterpret_cast<uint8_t *>(list) + 0x38C)); // 0x00420CC4
    Submit(IfaceAt(list, 0x1BC), 0x64,
           *reinterpret_cast<uint32_t *>(
               *reinterpret_cast<uint8_t **>(
                   reinterpret_cast<uint8_t *>(renderRoot) + 0x4490) + 0x1C) ); // 0x00420CE2
    // 0x00420D05: entry (0xCC - index) of the same table, +0x10C.
    uint32_t tableEntry = At<uint32_t>(list, (0xCC - index) * 4);
    Submit(IfaceAt(list, 0x1C4), 0x64,
           *reinterpret_cast<uint32_t *>(tableEntry + 0x10C));

    // 0x00420D07: direct truncate call. EAX = [0xEC29C0]+8 and
    // EDX = [0xEC29C0]+4 are preloaded; pushed arguments are [0xEAD0B0],
    // 0, 0, -1.
    uint32_t frameLow = At<uint32_t>(g_objEC29C0, 4);
    uint32_t frameHigh = At<uint32_t>(g_objEC29C0, 8);
    (void)frameLow;
    (void)frameHigh;
    EffectTruncate0040F3E0(reinterpret_cast<uint32_t>(g_renderRoot), 0, 0, 0xFFFFFFFFu); // 0x00420D1D
    Submit(IfaceAt(list, 0xE0), 0x64, 0);               // 0x00420D30
    void *tail = list->field04;
    void *tailVt = *static_cast<void **>(tail);
    void *result = reinterpret_cast<void *>(InvokeFrom(tail, tailVt, 0x10, 0)); // 0x00420D3D
    InvokeFrom(result, tailVt, 0x1C, 0);                // 0x00420D47

    // ---- 0x00420D49: second registry dispatch ------------------------------
    uint32_t blockA4[8] = { At<uint32_t>(list, 0x449C), 0, 0, 0, 0, 0, 0, 0 };
    InvokeFrom(registry, registry, 0x60,
               reinterpret_cast<uint32_t>(registry), 8,
               reinterpret_cast<uint32_t>(blockA4),
               At<uint32_t>(renderRoot, 0x8B8));    // 0x00420D8B
    *reinterpret_cast<uint32_t *>(
        reinterpret_cast<uint8_t *>(g_objEAF49C) + 0xB4) = 1;  // 0x00420D90

    // 0x00420D9A: 16 dwords from camera+0xF4 to owner+0x124.
    uint8_t *camera = *reinterpret_cast<uint8_t **>(
        reinterpret_cast<uint8_t *>(g_mathRoot) + 0xEE8);
    memcpy(reinterpret_cast<uint8_t *>(list) + 0x124, camera + 0xF4, 0x40);

    // 0x00420DB9: the four staged floats land in the globals.
    g_renderFloatEC5B3C = At<float>(block3C, 0);        // [ebp-0x3C]
    g_renderFloatEC5B40 = At<float>(block3C, 1);        // [ebp-0x38]
    g_renderFloatEC5B44 = At<float>(block3C, 2);        // [ebp-0x34]
    g_renderFloatEC5B48 = At<float>(block3C, 3);        // [ebp-0x30]

    // 0x00420DD6: index becomes 1 - index.
    list->index3B8 = 1 - list->index3B8;

    SecurityCheckCookie(g_stackCookie);                // 0x00420DEF
}
}
