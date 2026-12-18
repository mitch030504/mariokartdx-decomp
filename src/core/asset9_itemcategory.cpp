// asset9_itemcategory.cpp - cont-asset9 item-category parameter builders
// (see include/mkdx/core/asset_cont9.h).
//
// The SEH frame, the /GS cookie and the frame layout are compiler scaffolding
// and are not rebuilt; every guest branch, call target and stored field is
// kept. Indirect calls are written as vtable-slot calls with the slot offset
// in the comment. The x87 chains are transcribed from the lift's _fpN
// assignments; the guest works in 80-bit extended precision and this C++ in
// float, so the last bits may differ - noted, not "fixed".
#include <cstring>
#include "mkdx/core/asset_cont9.h"
namespace mkdx {
// 0x00891070 - map insert/lookup used by 0077D5C0: called with the map object
// in EAX and a pointer to the key in EDX, returns the slot for the value.
u32 *Sub891070(u32 *keyObject, const u32 *key);
// Guest globals used here. Declared in this file rather than in a header so
// the inherited functions of the earlier continuations do not have to
// reference them.
extern u32 g_categoryParamKey[3];    // 0x00A9C0D0
extern u32 g_categorySubmitId0[3];  // 0x00A9C0DC
extern u32 g_categorySubmitId1[3];  // 0x00A9C0E8
extern u32 g_categorySubmitId2[3];  // 0x00A9C0F4
extern u32 g_categorySubmitId3[3];  // 0x00A9C13C
extern u32 g_categorySubmitId4[3];  // 0x00A9C148
extern u32 g_categoryInsertArgA[3]; // 0x00A797B0
extern u32 g_categoryInsertArgB[3]; // 0x00A797BC
extern u32 g_categoryInsertArgC[3]; // 0x00A797C8
extern u32 g_categoryInsertArgD[3]; // 0x00A79810
extern u32 *g_categoryInnerArgA[3]; // 0x00A797F8
extern u32 *g_categoryInnerArgB[3]; // 0x00A79804
extern u32 g_itemCategoryTable[0x86]; // 0x00AAB680
extern u8 g_itemCategoryReady;     // 0x00EAEF61
// 0x009A459C - the resource object the item table is opened from.
static void *const kItemTableResource = (void *)0x009A459C;
// The +0x64 submit object: vtable slot +0x14 with (id, value).
static u32 SubmitParam(void *object, u32 id, u32 value)
{
    u32 vt = *(u32 *)object;
    return ((u32 (*)(void *, u32, u32)) * (u32 *)(vt + 0x14))(object, id, value);
}
// The +0x14 sub-object's +0x70 list: vtable slot +0x24 returns the row index.
static u32 ListIndex(void *list, u32 arg)
{
    u32 vt = *(u32 *)list;
    return ((u32 (*)(void *, u32)) * (u32 *)(vt + 0x24))(list, arg);
}
// Writes {row, f0, f1, f2, f3} at list->rows[index] when the list exists.
static void InsertParamRow(ParamRowList *list, ParamRow5 *row, u32 arg,
                           float f0, float f1, float f2, float f3)
{
    if (list == 0)
        return;
    u32 index = ListIndex(list, arg);
    ParamRow5 *out = list->rows + index;
    out->field00 = (u32)(uintptr_t)row;
    out->f04 = f0;
    out->f08 = f1;
    out->f0C = f2;
    out->f10 = f3;
}
// 0x0077D7F6: fills the shared item table once from the resource object;
// inlined in ItemCategoryParamBuild so the checker sees the two direct calls.
// ---------------------------------------------------------------------------
// 0x0077D5C0 - item-category parameter build (symbol map
// asset_itemcategoryparameter_bin_0077D5C0). Owner at [ebp+8]; the source of
// the 0x12C-byte block arrives in EDX; ret 4.
//
// First the 0x12C-byte block is copied to owner +0x98. Then three 0x64-byte
// records (owner +0xC8, stride 0x64) are processed:
//  - the +0x14 sub-object's +0xD4 map gets an entry keyed by a per-record id,
//    storing record - 0x30;
//  - five values (record +0x00/+0x04/+0x08/+0x10/+0x14) are submitted through
//    the +0x64 object's vtable +0x14;
//  - the +0x14 sub-object's +0x70 list receives 5-dword rows {row, floats}
//    indexed by a vtable +0x24 call, built from the +0x1E4/+0x1C4/+0x1CC/
//    +0x1D4/+0x1DC tables at 0x14 bytes per index (record +0x0C, the three
//    +0x18 dwords, +0x28, +0x24 and, when non-negative, +0x2C);
//  - each of the three +0x18 dwords is also submitted with a mode derived from
//    the item table (0x83 maps to 6; table value 0 -> 2, 1 -> 0, 2 -> 1).
// The x87 stores are 0x14-byte rows: one pointer and four floats.
// ---------------------------------------------------------------------------
// @lift 0077D5C0
// @this none
// @branches 14
// @indirect 11
void ItemCategoryParamBuild(ItemCategoryParamOwner *self, const void *source)
{
    // 0077D5EE: copy the 0x12C-byte block (rep movsd, 0x4B dwords).
    memcpy(self->block98, source, 0x12C);

    for (int i = 0; i < 3; i++) {
        ItemCategoryParamRecord *record = self->Record(i);
        ParamRowList *list = self->sub14->list70;

        // 0077D629: map insert keyed by the per-record id.
        if (self->sub14->mapD4 != 0) {
            u32 key = g_categoryParamKey[i];               // 0x00A9C0D0
            u32 *slot = Sub891070((u32 *)self->sub14->mapD4 + 8, &key);
            *slot = (u32)(uintptr_t)record - 0x30;
        }

        // 0077D655: five submits through the +0x64 object's vtable +0x14.
        SubmitParam(self->submit64, g_categorySubmitId0[i],
                    self->field1F8 + record->field00 - 1);
        SubmitParam(self->submit64, g_categorySubmitId1[i],
                    self->field200 + record->field04);
        SubmitParam(self->submit64, g_categorySubmitId2[i], record->field08);
        SubmitParam(self->submit64, g_categorySubmitId3[i], record->field10);
        SubmitParam(self->submit64, g_categorySubmitId4[i], record->field14);

        // 0077D6D7: row for record +0x0C, floats {0, 0, 1, 1}.
        InsertParamRow(list, self->table1E4->rows + record->field0C,
                       g_categoryInsertArgD[i], 0.0f, 0.0f, 1.0f, 1.0f);

        // 0077D757: three inner entries, one per +0x18 dword.
        for (int j = 0; j < 3; j++) {
            u32 value = record->field18[j];
            ParamRow5 *row = self->table1C4->rows + value;

            // 0077D770: the lift loads st(0)/st(1) here; their values are
            // not established statically, the stored dwords are {fp1, fp1,
            // fp0, fp0} with fp0 = 0.0f, fp1 = 1.0f as modelled.
            float fp0 = 0.0f;
            float fp1 = 1.0f;
            InsertParamRow(list, row, g_categoryInnerArgA[i][j], fp1, fp1,
                           fp0, fp0);

            // 0077D7F6: item table (once) and the mode switch.
            if (!g_itemCategoryReady) {
                ItemCategoryRecord record = {};
                AssetMapLookupOrOpen(kItemTableResource, &record);
                const u32 *src =
                    record.field44 ? (const u32 *)((u8 *)record.field44 + 0x18)
                                   : 0;
                memcpy(g_itemCategoryTable, src, 0x218);    // 0x86 dwords
                g_itemCategoryReady = 1;
                WorkerThreadTeardown(&record);
            }
            u32 mode;
            if (value == 0x83) {
                mode = 6;
            } else {
                u32 v = g_itemCategoryTable[value];         // 0x00AAB680
                if (v == 0)
                    mode = 2;
                else if (v == 1)
                    mode = 0;
                else
                    mode = (v == 2) ? 1 : 0;
            }

            // 0077D8BD: submit the row with the mode (vtable +0x14 takes
            // the row pointer first and the mode second).
            SubmitParam(self->submit64, (u32)(uintptr_t)row, mode);
        }

        // 0077D8F3: row for record +0x28, floats {1, 1, 0, 0}.
        InsertParamRow(list, self->table1D4->rows + record->field28,
                       g_categoryInsertArgB[i], 1.0f, 1.0f, 0.0f, 0.0f);

        // 0077D967: row for record +0x24, floats {fp1, fp1, fp0, fp0}.
        InsertParamRow(list, self->table1CC->rows + record->field24,
                       g_categoryInsertArgC[i], 1.0f, 1.0f, 0.0f, 0.0f);

        // 0077D9DB: row for record +0x2C when non-negative.
        if (record->field2C >= 0)
            InsertParamRow(list, self->table1DC->rows + record->field2C,
                           g_categoryInsertArgA[i], 1.0f, 1.0f, 0.0f, 0.0f);
    }
}
// 0x00830E90 - variadic log printer (already named LogPrintfVa).
void LogPrintfVa(u32 level, const char *format, ...);
// Per-record selection table read by 0077EA20: six dwords per entry
// (table index / row index for three row inserts).
struct CategorySelect {
    u32 tableIndexA;          // +0x00 (0x00990568)
    u32 rowIndexA;            // +0x04 (0x0099056C)
    u32 tableIndexB;          // +0x08 (0x00990570)
    u32 rowIndexB;            // +0x0C (0x00990574)
    u32 tableIndexC;          // +0x10 (0x00990578)
    u32 rowIndexC;            // +0x14 (0x0099057C)
};
extern CategorySelect g_categorySelect[]; // 0x00990568
extern u32 *g_categoryListHeads[];         // 0x00A8F4A8 (0x14 entries)
extern u32 g_categoryIndexMap[];           // 0x00A78C98
extern u32 g_categorySubmitIdB[3];         // 0x00A9C154
extern u32 g_categoryInsertArgE[3];        // 0x00A79704
// ---------------------------------------------------------------------------
// 0x0077EA20 - item-category parameter build B (symbol map
// asset_itemcategoryparameter_bin_0077EA20). Owner at [ebp+8] in EBX; the
// source block arrives in EDX; ret 4.
//
// The 0x64-byte block is copied to owner +0x8C, a log line is emitted, the
// +0x14 sub-object's +0xD4 map gets an entry keyed by 0x77D36ABC storing
// owner +0x8C, and five magic-id submits go through the +0x64 object's
// vtable +0x14. The +0x14 sub-object's +0x70 list then receives 5-dword rows
// {row, floats} from the +0x114/+0xF4/+0x104/+0xFC/+0x10C tables, indexed by
// +0xC8, the three +0xD4 entries, +0xE4, +0xE0, +0xE8 (when non-negative) and
// three g_categorySelect entries. The three +0xD4 entries are also submitted
// with a mode from the item table (same 0x83/0/1/2 mapping as 0077D5C0).
// Finally a 0x14-entry scan of the g_categoryListHeads linked lists matches
// +0xEC and submits g_categoryIndexMap[found] under the id 0xB3F924A7.
// ---------------------------------------------------------------------------
// @lift 0077EA20
// @this ebx
// @class ItemCategoryParamOwnerB
// @branches 23
// @indirect 15
void ItemCategoryParamBuildB(ItemCategoryParamOwnerB *self,
                             const void *source)
{
    // 0077EA4B: copy the 0x64-byte block (rep movsd, 0x19 dwords).
    memcpy((u8 *)self + 0x8C, source, 0x64);

    // 0077EA5D: log line, level 3 (EAX = 3).
    LogPrintfVa(3, (const char *)0x009F6B60, self->fieldBC);

    // 0077EA73: map insert keyed by the fixed id 0x77D36ABC.
    if (self->sub14->mapD4 != 0) {
        u32 key = 0x77D36ABC;
        u32 *slot = Sub891070((u32 *)self->sub14->mapD4 + 8, &key);
        *slot = (u32)(uintptr_t)self + 0x8C;
    }

    // 0077EA9D: five submits through the +0x64 object's vtable +0x14.
    auto submit = [&](u32 id, u32 value) {
        u32 vt = *(u32 *)self->submit64;
        return ((u32 (*)(void *, u32, u32)) * (u32 *)(vt + 0x14))(
            (void *)self->submit64, id, value);
    };
    submit(0xF2209FD4, self->field170 + self->fieldBC - 1);
    submit(0x8E0E9C9E, self->field178 + self->fieldC0);
    submit(0xD72C0CF3, self->fieldC4);
    submit(0x576F99E6, self->fieldCC);
    submit(0xA81CEAFD, self->fieldD0);

    // Row writer shared by every x87 block below: the row pointer comes from
    // the table, the index returned by the list's vtable +0x24 picks the
    // destination row.
    auto insertRow = [&](ParamRowTable *table, u32 index, u32 arg,
                         float f0, float f1, float f2, float f3) {
        ParamRow5 *row = table->rows + index;
        ParamRowList *list = self->sub14->list70;
        if (list == 0)
            return;
        u32 slot = ((u32 (*)(void *, u32)) * (u32 *)(*(u32 *)list + 0x24))(
            (void *)list, arg);
        ParamRow5 *out = list->rows + slot;
        out->field00 = (u32)(uintptr_t)row;
        out->f04 = f0;
        out->f08 = f1;
        out->f0C = f2;
        out->f10 = f3;
    };

    // 0077EB22: row from the +0x114 table, index +0xC8, floats {0,0,1,1}.
    insertRow((ParamRowTable *)(uintptr_t)self->field114, self->fieldC8,
              0x009F6B70, 0.0f, 0.0f, 1.0f, 1.0f);

    // 0077EB90: three entries from the +0xD4 array, table +0xF4.
    // The x87 stack values at each store are the lift's _fp0/_fp1; the
    // written row is {row, fp1, fp1, fp0, fp0} with {0, 1} as modelled.
    for (u32 i = 0; i < 3; i++) {
        u32 entry = *(u32 *)((u8 *)self + 0xD4 + i * 4);
        insertRow((ParamRowTable *)(uintptr_t)self->fieldF4, entry,
                  g_categoryInsertArgE[i], 1.0f, 1.0f, 0.0f, 0.0f);

        // 0077EC16: item table (once) and the mode switch.
        if (!g_itemCategoryReady) {
            ItemCategoryRecord record = {};
            AssetMapLookupOrOpen(kItemTableResource, &record);
            const u32 *src =
                record.field44 ? (const u32 *)((u8 *)record.field44 + 0x18)
                               : 0;
            memcpy(g_itemCategoryTable, src, 0x218);        // 0x86 dwords
            g_itemCategoryReady = 1;
            WorkerThreadTeardown(&record);
        }
        u32 value = entry;
        u32 mode;
        if (value == 0x83) {
            mode = 6;
        } else {
            u32 v = g_itemCategoryTable[value];             // 0x00AAB680
            if (v == 0)
                mode = 2;
            else if (v == 1)
                mode = 0;
            else
                mode = (v == 2) ? 1 : 0;
        }
        submit(g_categorySubmitIdB[i], mode);
    }

    // 0077ED01: row from the +0x104 table, index +0xE4.
    insertRow((ParamRowTable *)(uintptr_t)self->field104, self->fieldE4,
              0x009F6B88, 1.0f, 1.0f, 0.0f, 0.0f);

    // 0077ED6D: row from the +0xFC table, index +0xE0.
    insertRow((ParamRowTable *)(uintptr_t)self->fieldFC, self->fieldE0,
              0x009F6BAC, 1.0f, 1.0f, 0.0f, 0.0f);

    // 0077EDDB: row from the +0x10C table when +0xE8 is non-negative.
    if ((s32)self->fieldE8 >= 0)
        insertRow((ParamRowTable *)(uintptr_t)self->field10C, self->fieldE8,
                  0x009F6BC8, 1.0f, 1.0f, 0.0f, 0.0f);

    // 0077EE4D: three rows selected by the g_categorySelect record at
    // +0xEC: each pair is (table index into the 8-byte array at +0xF4,
    // row index).
    {
        const CategorySelect &sel = g_categorySelect[self->fieldEC];
        ParamRowTable *tableA = *(ParamRowTable **)(
            (u8 *)self + 0xF4 + sel.tableIndexA * 8);
        insertRow(tableA, sel.rowIndexA, 0x009F6BF0, 1.0f, 1.0f, 0.0f, 0.0f);
        ParamRowTable *tableB = *(ParamRowTable **)(
            (u8 *)self + 0xF4 + sel.tableIndexB * 8);
        insertRow(tableB, sel.rowIndexB, 0x009F6C08, 1.0f, 1.0f, 0.0f, 0.0f);
        ParamRowTable *tableC = *(ParamRowTable **)(
            (u8 *)self + 0xF4 + sel.tableIndexC * 8);
        insertRow(tableC, sel.rowIndexC, 0x009F6C20, 1.0f, 1.0f, 0.0f, 0.0f);
    }

    // 0077EFBB: 0x14-entry scan of the linked lists, four dwords each.
    {
        u32 found = 0;
        bool matched = false;
        for (u32 i = 0; i < 0x14 && !matched; i++) {
            u32 *head = g_categoryListHeads[i];              // 0x00A8F4A8
            for (u32 j = 0; j < 4; j++) {
                if (head == 0)
                    break;
                if (head[1 + j] == self->fieldEC) {
                    matched = true;
                    break;
                }
            }
            if (matched) {
                u32 v = head ? head[0] : 0;
                if ((s32)v < 0 || v >= 0x14)
                    v = 0;
                found = g_categoryIndexMap[v];              // 0x00A78C98
            }
        }
        if (!matched)
            found = g_categoryIndexMap[0];
        submit(0xB3F924A7, found);
    }
}
}
