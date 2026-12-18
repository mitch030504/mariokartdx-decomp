// ---------------------------------------------------------------------------
// clDrawKartObj_cont5.cpp - kart draw object bodies, fifth slice.
//
// 0x00682C50 (matrix build + context dispatch) and 0x006862C0 (visibility bit
// update). Both are structure-first: the matrix pipeline is kept in order and
// the context slots are named by their vtable index.
// ---------------------------------------------------------------------------
#include "mkdx/render/clDrawKartObj.h"
namespace xelib {
void Mat4Mul(f32 *out, const f32 *a, const f32 *b);            // 0x004188E0
void MatrixVectorTransform(f32 *out, const f32 *matrix);       // 0x005E3EB0 (this in ECX)
void MatrixNanCheckMessageBox(const f32 *matrix, s32 line, const char *module); // 0x008386E0
// Source object of 0x00682C50 ([ebp+8]).
struct KartMatrixSource {
    u8 pad000[4];                             // +0x00
    u8 matrix04[0x80];                        // +0x04  first matrix operand
    u8 matrix84[0x80];                        // +0x84  second matrix operand (clDrawObj matrixParent)
    u32 field34;                             // +0x34  (overlapping view of matrix04)
    u32 field38;                             // +0x38
    u32 field3C;                             // +0x3C
    void *context108;                        // +0x108
};
// ---------------------------------------------------------------------------
// 0x00682C50 - build a temporary matrix block from the object's fields,
// chain two multiplications (operands at +0x04 and +0x84), copy the result,
// check it for NaN and notify the +0x108 context sub-objects through their
// vtable slots (0xE8, 0x5C, 0x10, 0x28).
// @lift 00682C50
// @this stack
// @branches 7
// @indirect 6
// @delegatedGlobals 0x9CD3E8 0xA57ABC
// ---------------------------------------------------------------------------
void UpdateKartMatrixContext(KartMatrixSource *self, f32 scale)
{
    // The lift keeps two overlapping 16-float blocks on the stack:
    //   blockA at [ebp-0x4C], blockB at [ebp-0x8C].
    f32 blockA[16] = {0.0f};
    f32 blockB[16] = {0.0f};
    blockA[0] = 1.0f;                          // fld1 -> [ebp-0x10] and the diagonal
    blockA[4] = scale;                         // [ebp-0x4C] = [ebp+0xC]
    blockA[13] = scale;                        // [ebp-0x38]
    blockA[10] = scale;                        // [ebp-0x24]
    blockB[12] = static_cast<f32>(self->field34); // [ebp-0x5C]
    blockB[13] = static_cast<f32>(self->field38); // [ebp-0x58]
    blockB[14] = static_cast<f32>(self->field3C); // [ebp-0x54]

    Mat4Mul(blockB, blockA, reinterpret_cast<const f32 *>(self->matrix04)); // 0x004188E0
    Mat4Mul(blockA, blockB, reinterpret_cast<const f32 *>(self->matrix84)); // 0x004188E0
    for (s32 i = 0; i < 16; ++i)               // rep movsd blockA -> blockB
        blockB[i] = blockA[i];

    MatrixNanCheckMessageBox(blockB, 0xABE,
                             reinterpret_cast<const char *>(0x009CD3E8)); // 0x008386E0

    void *context = self->context108;          // +0x108
    void *slot = *reinterpret_cast<void **>(context);
    if (slot != nullptr) {
        void **slotTable = *reinterpret_cast<void ***>(slot);
        reinterpret_cast<void (*)(void *, f32 *)>(slotTable[0xE8 / 4])(slot, blockB);
    }
    slot = *reinterpret_cast<void **>(static_cast<u8 *>(context) + 4);
    if (slot != nullptr) {
        void **slotTable = *reinterpret_cast<void ***>(slot);
        reinterpret_cast<void (*)(void *, f32 *)>(slotTable[0xE8 / 4])(slot, blockB);
    }
    slot = *reinterpret_cast<void **>(static_cast<u8 *>(context) + 8);
    if (slot != nullptr) {
        void **slotTable = *reinterpret_cast<void ***>(slot);
        reinterpret_cast<void (*)(void *, f32 *)>(slotTable[0x5C / 4])(slot, blockB);
    }

    void *first = *reinterpret_cast<void **>(context);
    if (*reinterpret_cast<u8 *>(static_cast<u8 *>(context) + 0x19) != 0 &&
        *reinterpret_cast<void **>(static_cast<u8 *>(context) + 8) != nullptr) {
        void *target = *reinterpret_cast<void **>(static_cast<u8 *>(context) + 8);
        void **slotTable = *reinterpret_cast<void ***>(target);
        reinterpret_cast<void (*)(void *, f32)>(slotTable[0x10 / 4])(target, scale);
    }
    if (first != nullptr) {
        void **slotTable = *reinterpret_cast<void ***>(first);
        reinterpret_cast<void (*)(void *, f32)>(slotTable[0x28 / 4])(first, scale);
    }
    void *second = *reinterpret_cast<void **>(static_cast<u8 *>(context) + 4);
    if (second != nullptr) {
        void **slotTable = *reinterpret_cast<void ***>(second);
        reinterpret_cast<void (*)(void *, f32)>(slotTable[0x28 / 4])(second, scale);
    }
}
// ---------------------------------------------------------------------------
// 0x006862C0 - visibility bit update. Builds a matrix from the owner's
// +0x894 child context, transforms it, then sets or clears bit
// `index % [child+0x4C]` of the word array at [child+0x48].
// @lift 006862C0
// @this stack
// @branches 7
// @indirect 1
// @delegatedGlobals 0x9CD3E8 0x9B4198 0xA57ABC
// ---------------------------------------------------------------------------
void UpdateVisibilityBit(void *owner, void *child, bool visible)
{
    if (*reinterpret_cast<void **>(static_cast<u8 *>(child) + 8) == nullptr) // [ebx+8]
        return;

    f32 matrix[16];
    void *source = *reinterpret_cast<void **>(static_cast<u8 *>(owner) + 0x894); // [eax+0x894]
    void *context = *reinterpret_cast<void **>(static_cast<u8 *>(source) + 0x108); // [eax+0x108]
    // The transformed matrix is produced with `context` in ECX.
    MatrixVectorTransform(matrix, reinterpret_cast<const f32 *>(context)); // 0x005E3EB0
    MatrixNanCheckMessageBox(matrix, 0x1028,
                             reinterpret_cast<const char *>(0x009CD3E8)); // 0x008386E0
    MatrixNanCheckMessageBox(matrix, 0x1B0,
                             reinterpret_cast<const char *>(0x009B4198)); // 0x008386E0

    void *target = *reinterpret_cast<void **>(static_cast<u8 *>(child) + 8); // [ebx+8]
    if (target == nullptr)
        return;
    void *data = *reinterpret_cast<void **>(target); // [ecx]
    u32 count = *reinterpret_cast<u32 *>(static_cast<u8 *>(data) + 0x4C); // [esi+0x4C]
    u32 *words = *reinterpret_cast<u32 **>(static_cast<u8 *>(data) + 0x48); // [esi+0x48]
    u32 index = 0;
    if (count != 0)
        index = index % count;                // div dword ptr [esi+0x4C]
    u32 mask = 1u << index;                    // shl edx, cl
    if (visible)
        words[index / 32] |= mask;             // or dword ptr [eax], edx
    else
        words[index / 32] &= ~mask;            // and dword ptr [eax], edx
}
}
