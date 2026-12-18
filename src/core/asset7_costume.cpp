// asset7_costume.cpp - cont-asset7 costume parameter loader (see
// include/mkdx/core/asset_cont7.h).
//
// The SEH frame, the /GS cookie and the frame layout are compiler scaffolding
// and are not rebuilt; every guest branch, call target and stored field is
// kept. The x87 chain is transcribed from the lift's _fpN assignments: values
// loaded from the entry x87 stack are marked "not established".
#include <cstring>
#include "mkdx/core/asset_cont5.h"
#include "mkdx/core/asset_cont7.h"
namespace mkdx {
// The vtable-style calls below go through the object at [self+0x84]; the
// slot +0x14 is the dispatcher used by every submit in this function.
// A 0x14-byte record: one pointer and four floats (two copies of the two
// entry x87 values).
struct Slot14 {
    u32 field00;              // +0x00
    float field04;            // +0x04
    float field08;            // +0x08
    float field0C;            // +0x0C
    float field10;            // +0x10
};
// ---------------------------------------------------------------------------
// 0x00785DF0 - costume parameter load (symbol map
// asset_costumeparam_bin_00785DF0). Object in ESI.
//
// The parameter singleton at [0x00EAEE5C] holds 8-byte entries at +0x5D0; the
// current index at [0x00EB8F98] selects one and its eight bytes are scattered
// into +0x112..+0x119 in the order 0,1,3,5,2,6,4,7. The name at 0x009A43DC is
// loaded into +0x8C, +0xF0 is +0xE8+0x30 (or null), and the entry limit is
// [table+index*24]+1. The function then compacts the non-zero flags into
// +0x11C, fills +0xFC with shifted indices, selects the active entry and feeds
// the render list: per entry it submits a pointer/float record through the
// +0x58 vtable of [self+0x84] and consumes x87 stack values it never pushes
// itself (marked not established).
// ---------------------------------------------------------------------------
// @lift 00785DF0
// @this esi
// @class CostumeParamOwner
// @branches 18
// @indirect 8
// @extra 0x04 (fst) 0xFC 0x11C (indexed writes)
void CostumeParamLoad(CostumeParamOwner *self)
{
    // 00785DF8: the eight parameter bytes of the current entry.
    u32 index = *(u32 *)0x00EB8F98;
    u8 *param = (u8 *)(uintptr_t)g_assetParamManager;       // 0x00EAEE5C
    u8 *entry = param + index * 8 + 0x5D0;
    self->field112 = entry[0];                              // +0x112
    self->field116 = entry[1];                              // +0x116
    self->field113 = entry[2];                              // +0x113
    self->field117 = entry[3];                              // +0x117
    self->field114 = entry[4];                              // +0x114
    self->field118 = entry[5];                              // +0x118
    self->field115 = entry[6];                              // +0x115
    self->field119 = entry[7];                              // +0x119

    // 00785EA7: load the resource name into +0x8C (descriptor 0x009A43DC in
    // ECX, this in EDX).
    AssetBinLoadString((void *)((u8 *)self + 0x8C), (void *)0x009A43DC);  // 0x00433F80

    // 00785EB9: +0xF0 = the +0x30 sub-object of [self+0xE8], or null.
    u32 base = self->fieldE8;
    self->fieldF0 = (base == 0) ? 0 : base + 0x30;

    // 00785ECA: entry limit = [table + index*24] + 1 (the table is the
    // +0xF0 pointer; each record is 8 dwords).
    index = *(u32 *)0x00EB8F98;
    u32 limit = *(u32 *)(self->fieldF0 + (index * 3) * 8) + 1;   // [ebp-0xC]
    self->field10C = 0;

    // 00785EE9: compact the non-zero flag indices.
    if ((s32)limit > 0) {
        for (u32 i = 0; (s32)i < (s32)limit; i++) {
            if (((u8 *)self)[0x112 + i] != 0) {
                self->field11C[self->field10C] = i;
                self->field10C++;
            }
        }
    }

    // 00785F12: fill +0xFC with the indices shifted by the remaining count.
    u32 shift = 0xA - self->field10C;
    if ((s32)limit > 0) {
        for (u32 i = 0; (s32)i < (s32)limit; i++)
            self->fieldFC[i] = i + shift;
    }

    // 00785F3F: submit the selected entry through the +0x58 vtable.
    u32 selected = self->fieldFC[self->fieldF4];
    u8 *table = (u8 *)0x00A9CB70 + selected * 7 * 8;
    u32 manager84 = self->field84;
    void *list = *(void **)(manager84 + 0x58);
    void (*submit)(void *, u32) =
        *(void (**)(void *, u32))((u8 *)*(void **)list + 0x14);
    submit(list, *(u32 *)(table + 0x0C));

    self->fieldF4 = 0;                                     // 00785F72

    // 00785F78: when the render object is active, remember which compacted
    // entry matches [0x00EB8FE0].
    if (*(u8 *)((uintptr_t)g_renderManager + 0x60) != 0 &&
        (s32)self->field10C > 0) {
        for (u32 i = 0; (s32)i < (s32)self->field10C; i++) {
            if (self->field11C[i] == *(u32 *)0x00EB8FE0) {
                self->fieldF4 = i;
                break;
            }
        }
    }

    // 00785FB8: fldz; fst [esi+4] (the float at +0x04); then the state reset.
    self->field04 = 0.0f;
    self->fieldF8 = 0;
    self->field110 = 0;
    self->field08 = 1;
    u32 skipped = 0;                      // [ebp-8]
    u32 i = 0;                            // [ebp-4]
    // fld1: st0 = 1.0 (kept on the stack across the loop).
    if ((s32)limit <= 0)
        goto tail;

    for (; (s32)i < (s32)limit; i++) {
        if (((u8 *)self)[0x112 + i] == 0) {
            skipped++;
            continue;
        }

        // 00785FFA: the per-entry table pointer (zero when i == 0).
        u32 ecx = *(u32 *)0x00EB8F98;
        if (i != 0)
            ecx = *(u32 *)(self->fieldF0 + (i + 6 * ecx) * 4);

        // 00786013: the destination record and the x87 values the guest
        // consumes (entry stack, not established).
        u32 tableIndex = self->fieldFC[i];
        u8 *sub = (u8 *)(uintptr_t)self->field12C;
        void *list40 = *(void **)(sub + 0x40);
        float st0 = 0.0f;                 // _fp0 = st(0), not established
        float st1 = 0.0f;                 // _fp1 = st(1), not established
        u32 scaled = tableIndex * 7;
        u8 *obj = (u8 *)(uintptr_t)self->field84;
        u32 owner = *(u32 *)(obj + 0x08);
        u32 tableValue = *(u32 *)(0x00A9CBA4 + scaled * 8);
        u8 *dst = (u8 *)list40 + (ecx + ecx * 4) * 4;     // [ebp-0x20]
        void *stream = *(void **)(owner + 0x70);

        if (stream != 0) {
            void *vt = *(void **)stream;
            u32 ret = ((u32(*)(void *, u32)) * (u32 *)((u8 *)vt + 0x24))(stream, tableValue);
            u8 *slots = *(u8 **)((u8 *)stream + 0x1C);
            Slot14 *slot = (Slot14 *)(slots + ret * 5 * 4);
            slot->field00 = (u32)(uintptr_t)dst;
            slot->field04 = st1;         // fst  [ebp-0x1C]
            slot->field08 = st1;         // fstp [ebp-0x18]
            slot->field0C = st0;         // fst  [ebp-0x14]
            slot->field10 = st0;         // fstp [ebp-0x10]
        }

        // 00786085: submit the entry's +0x14 value through the +0x58 vtable.
        tableIndex = self->fieldFC[i];
        u8 *table2 = (u8 *)0x00A9CB70 + tableIndex * 7 * 8;
        u32 m84 = self->field84;
        void *list2 = *(void **)(m84 + 0x58);
        ((void (*)(void *, u32)) * (u32 *)((u8 *)*(void **)list2 + 0x14))(
            list2, *(u32 *)(table2 + 0x14));

        // 007860AE: the flag of this entry decides the 0/1 submitted next.
        u32 flag = ((u8 *)self)[0x112 + i];
        u32 one = (flag == 0) ? 1 : 0;
        tableIndex = self->fieldFC[i];
        u8 *table3 = (u8 *)0x00A9CB70 + tableIndex * 7 * 8;
        u32 m84b = self->field84;
        void *list3 = *(void **)(m84b + 0x58);
        ((void (*)(void *, u32, u32)) * (u32 *)((u8 *)*(void **)list3 + 0x14))(
            list3, *(u32 *)(table3 + 0x28), one);

        // 007860E9: fld1 / fldz: the loop keeps two more values on the x87
        // stack (_fp0 = 1.0, _fp1 = 0.0) for the next iteration.
    }

    // 00786104: fstp st(1), then 00786108 fstp st(0): unwind the two loop
    // values (the entry-stack pairing is not established).
    tail:
    // 00786108: submit with 0xEF0A6777.
    {
        u32 m84 = self->field84;
        void *list4 = *(void **)(m84 + 0x58);
        ((void (*)(void *, u32)) * (u32 *)((u8 *)*(void **)list4 + 0x14))(
            list4, 0xEF0A6777);
    }
    // 00786122: skipped count, then submit with 0x38116F66.
    { 
        u32 remain = limit - skipped;      // [ebp-0xC] - [ebp-8]
        remain--;
        u32 m84 = self->field84;
        void *list5 = *(void **)(m84 + 0x58);
        ((void (*)(void *, u32, u32)) * (u32 *)((u8 *)*(void **)list5 + 0x14))(
            list5, 0x38116F66, remain);
    }

    // 00786140: two ten-entry submissions from the tables at 0x00A9C1A8 and
    // 0x00A9C1F8.
    for (u32 t = 0; (s32)t < 0x50; t += 4) {
        u32 m84 = self->field84;
        void *list6 = *(void **)(m84 + 0x58);
        ((void (*)(void *, u32)) * (u32 *)((u8 *)*(void **)list6 + 0x14))(
            list6, *(u32 *)(0x00A9C1A8 + t));
        u32 m84b = self->field84;
        void *list7 = *(void **)(m84b + 0x58);
        ((void (*)(void *, u32)) * (u32 *)((u8 *)*(void **)list7 + 0x14))(
            list7, *(u32 *)(0x00A9C1F8 + t));
    }
}
}
