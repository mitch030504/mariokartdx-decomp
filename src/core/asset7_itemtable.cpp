// asset7_itemtable.cpp - cont-asset7 item-category table builders (see
// include/mkdx/core/asset_cont7.h).
//
// The SEH frame, the /GS cookie and the frame layout are compiler scaffolding
// and are not rebuilt. The x87 chain is transcribed from the lift's _fpN
// assignments; values read from the entry x87 stack are marked not
// established.
#include <cstring>
#include "mkdx/core/asset_cont7.h"
namespace mkdx {
// 0x00AAB680 - the shared item-category table (0x86 dwords), filled once from
// the resource object 0x009A459C; 0x00EAEF61 is its one-shot guard. Declared
// here rather than in the header so the inherited functions of the earlier
// continuations do not have to reference it.
extern u32 g_itemCategoryTable[0x86];      // 0x00AAB680
extern u8 g_itemCategoryReady;            // 0x00EAEF61
// 0x00885CC0 - object helper called with ECX = 0xE.
void Sub885CC0(u32 value);
// 0x00433E10 - asset table lookup / open (this in ECX, output in ESI).
void AssetMapLookupOrOpen(void *object, void *out);
// ---------------------------------------------------------------------------
// 0x00791EF0 - item-category table build (symbol map
// asset_itemcategoryparameter_bin_00791EF0). Seven argument slots:
// owner [ebp+8] (EBX) and index [ebp+0xC] (EDX); ret 8.
//
// owner+0x3C is a render object, +0x44/+0x4C/+0x54 further sub-objects and
// +0xA8 the parameter base ([+0xA8]+0x18, or null). The index selects an
// 8-byte entry whose two dwords feed two 0x14-byte records written through the
// +0x70 stream of the render object; the record payload is {pointer, float,
// float, float, float} where the floats come from fldz/fld1 stores and from
// values the guest never pushes here (marked not established). On first use
// the table at 0x00AAB680 is filled from the resource object 0x009A459C.
// ---------------------------------------------------------------------------
// @lift 00791EF0
// @this ebx
// @class ItemParamTableOwner
// @branches 9
// @indirect 6
void ItemCategoryTableBuild(ItemParamTableOwner *owner, u32 index)
{
    u8 *render = (u8 *)(uintptr_t)owner->field3C;          // edi
    u8 *streamBase = *(u8 **)(render + 0x08);              // esi

    // 00791F27: object helper with ECX = 0xE.
    Sub885CC0(0xE);                                       // 0x00885CC0

    // 00791F3A: submit the constant 0x94B8F392 through +0x58.
    u8 *list = render + 0x58;
    ((void (*)(void *, u32, u32)) * (u32 *)((u8 *)*(void **)list + 0x14))(
        list, 0x94B8F392, 1);

    // 00791F53: parameter base.
    u32 param = owner->fieldA8;
    u8 *entryBase = (param == 0) ? 0 : (u8 *)(uintptr_t)(param + 0x18);
    u32 entry = *(u32 *)(entryBase + index * 8);           // [ecx+edx*8]

    // 00791F68: first record - float stores of fldz twice then fld1 twice.
    float fZ0 = 0.0f;                     // fldz -> [ebp-0x74]
    float fZ1 = 0.0f;                     // fldz -> [ebp-0x70]
    float fO0 = 1.0f;                     // fld1 -> [ebp-0x6C]
    float fO1 = 1.0f;                     // fld1 -> [ebp-0x68]
    u8 *sub44 = (u8 *)(uintptr_t)(*(u32 *)((u8 *)(uintptr_t)owner->field44 + 0x40));
    u8 *recordA = sub44 + (entry * 5) * 4;                 // 0x14-byte record

    streamBase = *(u8 **)(*(u8 **)(render + 0x08) + 0x70);
    if (streamBase != 0) {
        void *vt = *(void **)streamBase;
        u32 ret = ((u32(*)(void *, void *)) * (u32 *)((u8 *)vt + 0x24))(
            streamBase, (void *)0x009FA054);
        u8 *slot = *(u8 **)(streamBase + 0x1C) + (ret * 5) * 4;
        *(u32 *)(slot + 0x00) = (u32)(uintptr_t)recordA;
        *(u32 *)(slot + 0x04) = *(u32 *)&fZ0;
        *(u32 *)(slot + 0x08) = *(u32 *)&fZ1;
        *(u32 *)(slot + 0x0C) = *(u32 *)&fO0;
        *(u32 *)(slot + 0x10) = *(u32 *)&fO1;
    }

    // 00791FD6: second record from the entry's second dword - fst stores of
    // the two entry x87 values (not established).
    float e0 = 0.0f;                     // _fp0 = st(0), not established
    float e1 = 0.0f;                     // _fp1 = st(1), not established
    u32 entry2 = *(u32 *)(entryBase + index * 8 + 4);
    u8 *sub4C = (u8 *)(uintptr_t)(*(u32 *)((u8 *)(uintptr_t)owner->field4C + 0x40));
    u8 *recordB = sub4C + (entry2 * 5) * 4;                // 0x14-byte record

    streamBase = *(u8 **)(*(u8 **)(render + 0x08) + 0x70);
    if (streamBase != 0) {
        void *vt = *(void **)streamBase;
        u32 ret = ((u32(*)(void *, void *)) * (u32 *)((u8 *)vt + 0x24))(
            streamBase, (void *)0x009FA070);
        u8 *slot = *(u8 **)(streamBase + 0x1C) + (ret * 5) * 4;
        *(u32 *)(slot + 0x00) = (u32)(uintptr_t)recordB;
        *(u32 *)(slot + 0x04) = *(u32 *)&e1;
        *(u32 *)(slot + 0x08) = *(u32 *)&e1;
        *(u32 *)(slot + 0x0C) = *(u32 *)&e0;
        *(u32 *)(slot + 0x10) = *(u32 *)&e0;
    }

    // 0079204B: one-shot fill of the item table from the resource object at
    // 0x009A459C.
    if (g_itemCategoryReady == 0) {
        // The 0x60-byte local at [ebp-0x60] is a resource descriptor; it is
        // zeroed field by field in the lift.
        u32 local[0x18] = {0};
        AssetMapLookupOrOpen((void *)0x009A459C, local);   // 0x00433E10
        u32 source = local[0x0E];                          // [ebp-0x1C]
        u8 *from = (source == 0) ? 0 : (u8 *)(uintptr_t)(source + 0x18);
        memcpy(g_itemCategoryTable, from, 0x86 * 4);
        g_itemCategoryReady = 1;
        WorkerThreadTeardown(local);                      // 0x008494D0
    }

    // 007920DE: table selector for the current index.
    u32 selector;
    if (index == 0x83) {
        selector = index - 0x7D;
    } else {
        u32 value = g_itemCategoryTable[index];
        if (value == 0)
            selector = 2;
        else if (value == 1)
            selector = 0;
        else
            selector = (value == 2) ? 1 : 0;
    }

    // 0079210D: third record - fst stores of the two entry x87 values.
    float g0 = 0.0f;                    // _fp0, not established
    float g1 = 0.0f;                    // _fp1, not established
    u8 *sub54 = (u8 *)(uintptr_t)(*(u32 *)((u8 *)(uintptr_t)owner->field54 + 0x40));
    u8 *recordC = sub54 + (selector * 5) * 4;
    streamBase = *(u8 **)(*(u8 **)(render + 0x08) + 0x70);
    if (streamBase != 0) {
        void *vt = *(void **)streamBase;
        u32 ret = ((u32(*)(void *, void *)) * (u32 *)((u8 *)vt + 0x24))(
            streamBase, (void *)0x009FA018);
        u8 *slot = *(u8 **)(streamBase + 0x1C) + (ret * 5) * 4;
        *(u32 *)(slot + 0x00) = (u32)(uintptr_t)recordC;
        *(u32 *)(slot + 0x04) = *(u32 *)&g1;
        *(u32 *)(slot + 0x08) = *(u32 *)&g1;
        *(u32 *)(slot + 0x0C) = *(u32 *)&g0;
        *(u32 *)(slot + 0x10) = *(u32 *)&g0;
    }

    // 00792165: two more submissions on the +0x58 list.
    {
        u8 *list2 = render + 0x58;
        ((void (*)(void *, u32, u32)) * (u32 *)((u8 *)*(void **)list2 + 0x14))(
            list2, 0xE1DE2535, index);
        ((void (*)(void *, u32, u32)) * (u32 *)((u8 *)*(void **)list2 + 0x14))(
            list2, 0x4CB4C676, index + 0x6C);
    }
}
// ---------------------------------------------------------------------------
// 0x007B0CE0 - item-category table build (symbol map
// asset_itemcategoryparameter_bin_007B0CE0). Seven argument slots:
// owner [ebp+8] (EBX) and index [ebp+0xC] (EDX); ret 8.
//
// owner+0x3C is a render object, +0x44/+0x4C/+0x54 further sub-objects and
// +0xA8 the parameter base ([+0xA8]+0x18, or null). The index selects an
// 8-byte entry whose two dwords feed two 0x14-byte records written through the
// +0x70 stream of the render object; the record payload is {pointer, float,
// float, float, float} where the floats come from fldz/fld1 stores and from
// values the guest never pushes here (marked not established). On first use
// the table at 0x00AAB680 is filled from the resource object 0x009A459C.
// ---------------------------------------------------------------------------
// @lift 007B0CE0
// @this ebx
// @class ItemParamTableOwner
// @branches 9
// @indirect 6
void ItemCategoryTableBuildB(ItemParamTableOwner *owner, u32 index)
{
    u8 *render = (u8 *)(uintptr_t)owner->field3C;          // edi
    u8 *streamBase = *(u8 **)(render + 0x08);              // esi

    // 00791F27: object helper with ECX = 0xE.
    Sub885CC0(0xE);                                       // 0x00885CC0

    // 00791F3A: submit the constant 0x94B8F392 through +0x58.
    u8 *list = render + 0x58;
    ((void (*)(void *, u32, u32)) * (u32 *)((u8 *)*(void **)list + 0x14))(
        list, 0x94B8F392, 1);

    // 00791F53: parameter base.
    u32 param = owner->fieldA8;
    u8 *entryBase = (param == 0) ? 0 : (u8 *)(uintptr_t)(param + 0x18);
    u32 entry = *(u32 *)(entryBase + index * 8);           // [ecx+edx*8]

    // 00791F68: first record - float stores of fldz twice then fld1 twice.
    float fZ0 = 0.0f;                     // fldz -> [ebp-0x74]
    float fZ1 = 0.0f;                     // fldz -> [ebp-0x70]
    float fO0 = 1.0f;                     // fld1 -> [ebp-0x6C]
    float fO1 = 1.0f;                     // fld1 -> [ebp-0x68]
    u8 *sub44 = (u8 *)(uintptr_t)(*(u32 *)((u8 *)(uintptr_t)owner->field44 + 0x40));
    u8 *recordA = sub44 + (entry * 5) * 4;                 // 0x14-byte record

    streamBase = *(u8 **)(*(u8 **)(render + 0x08) + 0x70);
    if (streamBase != 0) {
        void *vt = *(void **)streamBase;
        u32 ret = ((u32(*)(void *, void *)) * (u32 *)((u8 *)vt + 0x24))(
            streamBase, (void *)0x009FA054);
        u8 *slot = *(u8 **)(streamBase + 0x1C) + (ret * 5) * 4;
        *(u32 *)(slot + 0x00) = (u32)(uintptr_t)recordA;
        *(u32 *)(slot + 0x04) = *(u32 *)&fZ0;
        *(u32 *)(slot + 0x08) = *(u32 *)&fZ1;
        *(u32 *)(slot + 0x0C) = *(u32 *)&fO0;
        *(u32 *)(slot + 0x10) = *(u32 *)&fO1;
    }

    // 00791FD6: second record from the entry's second dword - fst stores of
    // the two entry x87 values (not established).
    float e0 = 0.0f;                     // _fp0 = st(0), not established
    float e1 = 0.0f;                     // _fp1 = st(1), not established
    u32 entry2 = *(u32 *)(entryBase + index * 8 + 4);
    u8 *sub4C = (u8 *)(uintptr_t)(*(u32 *)((u8 *)(uintptr_t)owner->field4C + 0x40));
    u8 *recordB = sub4C + (entry2 * 5) * 4;                // 0x14-byte record

    streamBase = *(u8 **)(*(u8 **)(render + 0x08) + 0x70);
    if (streamBase != 0) {
        void *vt = *(void **)streamBase;
        u32 ret = ((u32(*)(void *, void *)) * (u32 *)((u8 *)vt + 0x24))(
            streamBase, (void *)0x009FA070);
        u8 *slot = *(u8 **)(streamBase + 0x1C) + (ret * 5) * 4;
        *(u32 *)(slot + 0x00) = (u32)(uintptr_t)recordB;
        *(u32 *)(slot + 0x04) = *(u32 *)&e1;
        *(u32 *)(slot + 0x08) = *(u32 *)&e1;
        *(u32 *)(slot + 0x0C) = *(u32 *)&e0;
        *(u32 *)(slot + 0x10) = *(u32 *)&e0;
    }

    // 0079204B: one-shot fill of the item table from the resource object at
    // 0x009A459C.
    if (g_itemCategoryReady == 0) {
        // The 0x60-byte local at [ebp-0x60] is a resource descriptor; it is
        // zeroed field by field in the lift.
        u32 local[0x18] = {0};
        AssetMapLookupOrOpen((void *)0x009A459C, local);   // 0x00433E10
        u32 source = local[0x0E];                          // [ebp-0x1C]
        u8 *from = (source == 0) ? 0 : (u8 *)(uintptr_t)(source + 0x18);
        memcpy(g_itemCategoryTable, from, 0x86 * 4);
        g_itemCategoryReady = 1;
        WorkerThreadTeardown(local);                      // 0x008494D0
    }

    // 007920DE: table selector for the current index.
    u32 selector;
    if (index == 0x83) {
        selector = index - 0x7D;
    } else {
        u32 value = g_itemCategoryTable[index];
        if (value == 0)
            selector = 2;
        else if (value == 1)
            selector = 0;
        else
            selector = (value == 2) ? 1 : 0;
    }

    // 0079210D: third record - fst stores of the two entry x87 values.
    float g0 = 0.0f;                    // _fp0, not established
    float g1 = 0.0f;                    // _fp1, not established
    u8 *sub54 = (u8 *)(uintptr_t)(*(u32 *)((u8 *)(uintptr_t)owner->field54 + 0x40));
    u8 *recordC = sub54 + (selector * 5) * 4;
    streamBase = *(u8 **)(*(u8 **)(render + 0x08) + 0x70);
    if (streamBase != 0) {
        void *vt = *(void **)streamBase;
        u32 ret = ((u32(*)(void *, void *)) * (u32 *)((u8 *)vt + 0x24))(
            streamBase, (void *)0x009FA018);
        u8 *slot = *(u8 **)(streamBase + 0x1C) + (ret * 5) * 4;
        *(u32 *)(slot + 0x00) = (u32)(uintptr_t)recordC;
        *(u32 *)(slot + 0x04) = *(u32 *)&g1;
        *(u32 *)(slot + 0x08) = *(u32 *)&g1;
        *(u32 *)(slot + 0x0C) = *(u32 *)&g0;
        *(u32 *)(slot + 0x10) = *(u32 *)&g0;
    }

    // 00792165: two more submissions on the +0x58 list.
    {
        u8 *list2 = render + 0x58;
        ((void (*)(void *, u32, u32)) * (u32 *)((u8 *)*(void **)list2 + 0x14))(
            list2, 0xE1DE2535, index);
        ((void (*)(void *, u32, u32)) * (u32 *)((u8 *)*(void **)list2 + 0x14))(
            list2, 0x4CB4C676, index + 0x6C);
    }
}
}
