// asset7_itemcategory.cpp - cont-asset7 item-category draw submission (see
// include/mkdx/core/asset_cont7.h).
//
// The SEH frame, the /GS cookie and the frame layout are compiler scaffolding
// and are not rebuilt; every guest branch, call target and stored field is
// kept.
#include <cstring>
#include "mkdx/core/asset_cont7.h"
namespace mkdx {
// 0x00AAB680 - the shared item-category table (0x86 dwords), filled once from
// the resource object 0x009A459C; 0x00EAEF61 is its one-shot guard. Declared
// here rather than in the header so the inherited functions of the earlier
// continuations do not have to reference it.
extern u32 g_itemCategoryTable[0x86];      // 0x00AAB680
extern u8 g_itemCategoryReady;            // 0x00EAEF61
void Sub886730(void *object, void *name);   // 0x00886730
u32 Sub7BC860();                        // 0x007BC860
void Sub4032E0(void *name, void *record);   // 0x004032E0
// 0x00EB8F88 - the item-table selector.
// 0x00AAB680 / 0x00EAEF61 - the item table and its one-shot guard (declared in
// asset_cont7.h).
// ---------------------------------------------------------------------------
// 0x0079BB90 - item-category draw submission (symbol map
// asset_itemcategoryparameter_bin_0079BB90). Owner at [ebp+8] (EBX); ret 4.
//
// The +0x1A0 sub-object supplies three indices (+0x24/+0x28/+0x2C) that are
// looked up in three parallel tables and submitted in pairs through
// 0x004032E0 (a 0x14-byte record writer) and the +0x58 vtable list of +0x84.
// A missing index (-1) submits the name literal instead (0x00886730). The
// selector at [0x00EB8F88] chooses between the item table (3/8) and the
// 0x007BC860 lookup. Each entry remaps through 0x007BF400, and the final mode
// is derived from the item table value at 0x00AAB824 (the guest's
// if/else-if chain, reconstructed as a switch).
// ---------------------------------------------------------------------------
// @lift 0079BB90
// @this ebx
// @class ItemCategoryDrawOwner
// @branches 13
// @indirect 10
void ItemCategoryDraw(ItemCategoryDrawOwner *self)
{
    // 0079BBBE: the +0x08 vtable predicate gates the whole body.
    if (((u8(*)(ItemCategoryDrawOwner *)) * (u32 *)(*(u32 *)(uintptr_t)self + 8))(
            self) == 0)
        return;

    u32 mode = 0;
    for (int pass = 0; pass < 3; pass++) {
        u8 *sub = (u8 *)(uintptr_t)self->field1A0;            // +0x1A0
        u32 index = *(u32 *)(sub + 0x24 + pass * 4);          // +0x24/+0x28/+0x2C
        const char *nameA = (pass == 0) ? (const char *)0x009FA59C
                          : (pass == 1) ? (const char *)0x009FA5E4
                                        : (const char *)0x009FA62C;
        const char *nameB = (pass == 0) ? (const char *)0x009FA5C4
                          : (pass == 1) ? (const char *)0x009FA60C
                                        : (const char *)0x009FA654;
        u32 constant = (pass == 0) ? 0x2BC0B3DEu
                     : (pass == 1) ? 0xC0F708DDu : 0x2F3563E3u;
        u32 submitConstant = (pass == 0) ? 0x6B94ACB5u
                           : (pass == 1) ? 0x1C0A7E45u : 0x87AF322Au;

        if (index != 0xFFFFFFFF) {
            // 0079BBE1: pair record from the +0x14 sub-object's +0x40 table.
            u32 table = *(u32 *)(*(u32 *)(sub + 0x14) + 0x40);
            u32 value = *(u32 *)(table + index * 5 * 4);
            Sub4032E0((void *)nameA, (void *)(uintptr_t)value);  // 0x004032E0

            u32 table2 = *(u32 *)(self->field100 + index * 8 + 4);
            u32 table3 = *(u32 *)(self->field94 + 0x40);
            Sub4032E0((void *)nameB,
                      (void *)(uintptr_t)(table3 + table2 * 5 * 4));  // 0x004032E0

            // 0079BC31: submit (constant, esi+0x144) through +0x58.
            u8 *owner = (u8 *)(uintptr_t)self->field84;
            void *list = *(void **)(owner + 0x58);
            u32 arg = index + 0x144;
            ((void (*)(u32, u32)) * (u32 *)((u8 *)*(void **)list + 0x14))(
                (u32)(uintptr_t)list, constant);

            // 0079BC48: remap and submit again.
            u32 remapped = ItemCategoryRemap(index, 0);          // 0x007BF400
            u8 *owner2 = (u8 *)(uintptr_t)self->field84;
            void *list2 = *(void **)(owner2 + 0x58);
            ((void (*)(u32, u32)) * (u32 *)((u8 *)*(void **)list2 + 0x14))(
                (u32)(uintptr_t)list2, submitConstant);
            (void)remapped;
            (void)arg;
        } else {
            // 0079BC6C: no index - submit the literal name.
            Sub886730((void *)(uintptr_t)*(u32 *)(self->field84 + 8),
                      (void *)nameA);                        // 0x00886730
        }
    }

    if (g_itemTableSelector == 3 || g_itemTableSelector == 8) {
        // 0079BDF4: table-driven path.
        u8 *sub = (u8 *)(uintptr_t)self->field1A0;
        u32 table = *(u32 *)(*(u32 *)(sub + 0x14) + 0x40) + 0x834;
        Sub4032E0((void *)0x009FA674, (void *)(uintptr_t)table);  // 0x004032E0

        u32 value = *(u32 *)(self->field100 + 0x34C);
        u32 table3 = *(u32 *)(self->field94 + 0x40);
        Sub4032E0((void *)0x009FA69C,
                  (void *)(uintptr_t)(table3 + value * 5 * 4));    // 0x004032E0

        u8 *owner = (u8 *)(uintptr_t)self->field84;
        void *list = *(void **)(owner + 0x58);
        ((void (*)(u32, u32, u32)) * (u32 *)((u8 *)*(void **)list + 0x14))(
            (u32)(uintptr_t)list, 0xCDE9789A, 0x1AD);

        // 0079BE5F: one-shot item table fill.
        if (g_itemCategoryReady == 0) {
            u32 local[0x18] = {0};
            AssetMapLookupOrOpen((void *)0x009A459C, (ItemCategoryRecord *)local);  // 0x00433E10
            u32 source = local[0x0E];                    // [ebp-0x18]
            u8 *from = (source == 0) ? 0 : (u8 *)(uintptr_t)(source + 0x18);
            memcpy(g_itemCategoryTable, from, 0x86 * 4);
            g_itemCategoryReady = 1;
            WorkerThreadTeardown(local);                 // 0x008494D0
        }

        // 0079BEE0: mode from the table value at 0x00AAB824.
        u32 value2 = g_itemCategoryTable[0x69];          // 0xAAB824
        if (value2 == 0) {
            mode = 2;
        } else if (value2 == 1) {
            mode = 0;
        } else if (value2 == 2) {
            mode = 1;
        } else if (value2 == 3) {
            mode = value2;
        } else {
            mode = (((value2 != 4) ? 1u : 0u) - 1) & 4;
        }
    } else {
        // 0079BF2B: the 0x007BC860 lookup.
        u32 index = Sub7BC860();                              // 0x007BC860
        if (index != 0xFFFFFFFF) {
            u8 *sub = (u8 *)(uintptr_t)self->field1A0;
            u32 table = *(u32 *)(sub + 0x14) + 0x40;
            u32 value = *(u32 *)(table + index * 5 * 4);
            Sub4032E0((void *)0x009FA674, (void *)(uintptr_t)value);  // 0x004032E0

            u32 value2 = *(u32 *)(self->field100 + index * 8 + 4);
            u32 table3 = *(u32 *)(self->field94 + 0x40);
            Sub4032E0((void *)0x009FA69C,
                      (void *)(uintptr_t)(table3 + value2 * 5 * 4));  // 0x004032E0

            u8 *owner = (u8 *)(uintptr_t)self->field84;
            void *list = *(void **)(owner + 0x58);
            ((void (*)(u32, u32)) * (u32 *)((u8 *)*(void **)list + 0x14))(
                (u32)(uintptr_t)list, 0xCDE9789A);
            ItemCategoryRemap(index, 0);                          // 0x007BF400
        } else {
            Sub886730((void *)(uintptr_t)*(u32 *)(self->field84 + 8),
                      (void *)0x009FA674);                     // 0x00886730
        }
    }

    // 0079BFB1: final submit with the mode.
    u8 *owner = (u8 *)(uintptr_t)self->field84;
    void *list = *(void **)(owner + 0x58);
    ((void (*)(u32, u32, u32)) * (u32 *)((u8 *)*(void **)list + 0x14))(
        (u32)(uintptr_t)list, 0xF337DBA5, mode);
}
}
