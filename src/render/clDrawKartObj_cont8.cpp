// ---------------------------------------------------------------------------
// clDrawKartObj_cont8.cpp - kart draw object bodies, eighth slice.
//
// 0x00688B30 - child-slot registry and matrix update. Structure-first: the
// two selector branches, the two reset loops and the matrix block are kept in
// the lift's order.
// ---------------------------------------------------------------------------
#include "mkdx/render/clDrawKartObj.h"
namespace render {
extern s32 g_sceneGraphEnabled;               // 0x00EAEE84
}
namespace xelib {
void ResetSlot(void *object, s32 index, void *arg);            // 0x00688F30
void *GetSlotSourceA(void *object);                            // 0x00741400
void *GetSlotSourceB(void *object);                            // 0x007413F0
void BuildQuaternion(f32 x, f32 y, f32 z);                     // 0x0040FA40
void *BuildSinTable(f32 value);                                // 0x00838050
void MatrixVectorTransform(f32 *out, const f32 *matrix);       // 0x005E3EB0 (this in ECX)
void *BuildCosTable(f32 value);                                // 0x008380C0
void Mat4Mul(f32 *out, const f32 *a, const f32 *b);            // 0x004188E0
// Local view of the fields this function touches.
struct KartRegistryView {
    u8 pad000[4];                             // +0x00
    void *field04;                            // +0x04
    u8 pad008[0x30];                           // +0x08
    void *field38;                            // +0x38
    u8 pad03C[0x58];                           // +0x3C
    u8 matrix94[16 * 0x40];                    // +0x94 (0x40-stride matrix entries)
    u8 pad494[0xB4];                           // +0x494
    u8 entries548[2 * 0x24];                   // +0x548 (0x24-stride entries)
    u8 pad590[0x27C];                          // +0x590
    u32 field80C;                             // +0x80C
};
// ---------------------------------------------------------------------------
// 0x00688B30 - when the scene graph is enabled, rebuild the +0x80C slot table
// from the +0x04 child source (selector flags at +0xBF4) and update the two
// 0x24-byte entries at +0x548 with the interpolated matrices.
// @lift 00688B30
// @this stack
// @branches 22
// @indirect 3
// @delegatedGlobals 0x98BE38 0xA17740 0xA57ABC
// ---------------------------------------------------------------------------
void UpdateKartRegistry(clDrawKartObj *self, f32 delta)
{
    KartRegistryView *view = reinterpret_cast<KartRegistryView *>(self);
    if (view->field04 == nullptr)              // [ebx+4]
        return;
    if (render::g_sceneGraphEnabled == 0)      // [0xEAEE84]
        return;

    u32 flags = *reinterpret_cast<u32 *>(static_cast<u8 *>(view->field04) + 0xBF4);
    bool pathB = (flags & 8) != 0 || (flags & 0xC000) != 0; // test al,8 / test eax,0xc000
    u32 base;
    if (!pathB) {
        base = view->field38 != nullptr
                   ? reinterpret_cast<u32>(static_cast<u8 *>(view->field38) + 0x267C)
                   : 0;
    } else {
        base = view->field38 != nullptr
                   ? reinterpret_cast<u32>(static_cast<u8 *>(view->field38) + 0xC77BC)
                   : 0;
    }
    if (view->field80C != base) {              // cmp [ebx+0x80C], eax
        for (s32 i = 2; i < 4; ++i) {          // mov esi,2 / cmp esi,4 / jl
            void *slot = pathB ? GetSlotSourceB(reinterpret_cast<void *>(render::g_sceneGraphEnabled))
                               : GetSlotSourceA(reinterpret_cast<void *>(render::g_sceneGraphEnabled));
            ResetSlot(slot, i, self);          // 0x00688F30
        }
        u32 newBase;
        if (view->field38 != nullptr)
            newBase = pathB
                ? reinterpret_cast<u32>(static_cast<u8 *>(view->field38) + 0xC77BC)
                : reinterpret_cast<u32>(static_cast<u8 *>(view->field38) + 0x267C);
        else
            newBase = 0;
        view->field80C = newBase;              // [ebx+0x80C] = eax
    }
    if (view->field80C == 0)                   // cmp [ebx+0x80C],0
        return;

    // Matrix block over the two 0x24-byte entries at +0x548, fed from the
    // 0x40-stride entries at +0x94 (indices counted by edi from 0x3A4).
    u8 *entry = view->entries548;              // esi
    u8 *matrix = view->matrix94;               // eax at the first index
    s32 index = 0x3A4;                         // edi
    do {
        if (*reinterpret_cast<u8 *>(entry + 0x18) != 0 &&
            *reinterpret_cast<u32 *>(entry + 0x14) != 5) {
            *reinterpret_cast<f32 *>(entry) = *reinterpret_cast<f32 *>(entry) -
                delta;                        // [esi] -= [ebp+0xC]
        } else {
            f32 current = *reinterpret_cast<f32 *>(entry); // [esi]
            f32 table = *reinterpret_cast<f32 *>(0x0098BE38);
            if (current == table)             // fcomp st(1) / test ah,0x41
                *reinterpret_cast<f32 *>(entry) = current - delta;
        }

        // Build the interpolation matrix on the stack: zeros everywhere,
        // ones on the diagonal, then the two matrix rows from the entry and
        // the source block.
        f32 block[16] = {0.0f};
        block[0] = block[5] = block[10] = block[15] = 1.0f; // fld1 stores
        f32 sourceRow[3];
        sourceRow[0] = *reinterpret_cast<f32 *>(matrix + 0);
        sourceRow[1] = *reinterpret_cast<f32 *>(matrix + 4);
        sourceRow[2] = *reinterpret_cast<f32 *>(matrix + 8);
        BuildQuaternion(sourceRow[0], sourceRow[1], sourceRow[2]); // 0x0040FA40
        BuildQuaternion(sourceRow[0], sourceRow[1], sourceRow[2]); // 0x0040FA40
        f32 dot = sourceRow[0] * *reinterpret_cast<f32 *>(entry + 0) +
                  sourceRow[1] * *reinterpret_cast<f32 *>(entry + 4) +
                  sourceRow[2] * *reinterpret_cast<f32 *>(entry + 8);
        BuildSinTable(dot);                // 0x00838050
        MatrixVectorTransform(block, block); // 0x005E3EB0
        f32 height = *reinterpret_cast<f32 *>(entry + 0x14) +
                     *reinterpret_cast<f32 *>(entry + 0x10); // [eax+0xE4] + [eax+0xE0]
        BuildCosTable(-height);            // 0x008380C0
        MatrixVectorTransform(block, block); // 0x005E3EB0
        Mat4Mul(block, block, reinterpret_cast<const f32 *>(entry + 0x10)); // 0x004188E0
        Mat4Mul(block, block, reinterpret_cast<const f32 *>(view->field80C)); // 0x004188E0
        // Dispatch the packed matrix through the slot at [edx+0x28].
        void *source = *reinterpret_cast<void **>(&view->field80C); // [ecx]
        void **slotTable = *reinterpret_cast<void ***>(source);
        reinterpret_cast<void (*)(void *, f32 *, f32 *, f32 *)>(
            slotTable[0x28 / 4])(source, block,
                                reinterpret_cast<f32 *>(entry + 0x14),
                                reinterpret_cast<f32 *>(entry - 4));
        *reinterpret_cast<u32 *>(entry + 0x14) = 5; // [esi+0x14] = 5
        entry += 0x24;                    // esi += 0x24
        matrix += 0x40;                   // [esp+0x10] += 0x40
        index += 4;                       // edi += 4
    } while (index < 0x3AC);               // cmp edi,0x3ac / jl
}
}
