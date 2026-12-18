// asset8_tables.cpp - cont-asset8 table/parameter functions (see
// include/mkdx/core/asset_cont8.h).
//
// The SEH frame, the /GS cookie and the frame layout are compiler scaffolding
// and are not rebuilt; every guest branch, call target and stored field is
// kept. Where the evidence stops the text says so instead of guessing.
#include "mkdx/core/asset_cont8.h"
namespace mkdx {
// 0x00EB8FAC / 0x00EB8FB0 - the row selector and row base of 007A3990.
// Declared here rather than in the header so the inherited functions of the
// earlier continuations do not have to reference them.
extern u32 g_itemRowSelector;     // 0x00EB8FAC
extern u32 g_itemRowBase;         // 0x00EB8FB0
// 0x00433DC0 - initialises the stack name view (called with the view in ECX).
void NameViewInit(void *view);
// 0x0071D870 - state query used as a selector by 007A3990 (returns EAX).
u32 Sub71D870(void);
// The 0x4C-byte stack name view used by 007A3990 ([ebp-0x5C]..[ebp-0x14]).
// Only the fields the lift writes or reads are named; the guest leaves +0x0C
// and +0x24 unwritten.
struct NameView {
    u32 field00;              // +0x00
    u32 field04;              // +0x04
    u32 field08;              // +0x08
    u32 field0C;              // +0x0C (never written)
    u8 field10;               // +0x10
    u8 pad11[3];
    u32 field14;              // +0x14
    u32 field18;              // +0x18
    u32 field1C;              // +0x1C
    u32 field20;              // +0x20
    u32 field24;              // +0x24 (never written)
    u32 field28;              // +0x28
    u32 field2C;              // +0x2C
    u32 field30;              // +0x30
    u32 field34;              // +0x34
    u32 field38;              // +0x38
    u32 field3C;              // +0x3C
    u32 field40;              // +0x40
    u32 field44;              // +0x44 (resolved name data)
    u32 field48;              // +0x48
};
// The exact zeroing sequence the guest performs before a resolve in the
// cases 2/3/4/5/6/7/8: seventeen dwords/bytes, +0x0C and +0x24 left alone.
static void NameViewZero(NameView *v)
{
    v->field00 = 0;
    v->field04 = 0;
    v->field08 = 0;
    v->field10 = 0;
    v->field14 = 0;
    v->field18 = 0;
    v->field1C = 0;
    v->field20 = 0;
    v->field28 = 0;
    v->field2C = 0;
    v->field30 = 0;
    v->field34 = 0;
    v->field38 = 0;
    v->field3C = 0;
    v->field40 = 0;
    v->field44 = 0;
    v->field48 = 0;
}
// The data base the guest derives from the resolved view: zero when the
// resolve returned no name, otherwise name+0x18 (the 0x18-byte prefix is not
// part of the record array).
static u32 NameData(const NameView &v)
{
    return v.field44 == 0 ? 0 : v.field44 + 0x18;
}
// ---------------------------------------------------------------------------
// 0x007A3990 - grand-prix order bonus parameter (symbol map
// asset_grandprixorderbonusparam_b_007A3990). Object in EDI, no stack
// arguments, no return value.
//
// The switch selector [0x00EB8F88] (8-entry jump table at 0x007A3D98, values
// > 8 fall through to the epilogue) picks one of five blocks; each block
// resolves a name view and copies table dwords into +0x9C..+0xB8. The index
// globals are [0x00EB8FA4] (A), [0x00EB8FA8] (B), [0x00EB8FAC] (row) and
// [0x00EB8FB0] (row base). The per-case record strides are transcribed
// exactly; their meaning is not established.
// ---------------------------------------------------------------------------
// @lift 007A3990
// @this edi
// @class GrandPrixOrderBonusOwner
// @branches 18
// @indirect 0
void GrandPrixOrderBonusParamB(GrandPrixOrderBonusOwner *self)
{
    // 007A39BA: selector, 0..8 valid.
    switch (g_itemTableSelector) {                        // 0x00EB8F88
    case 0: {                                             // 007A39D1
        u32 row = g_itemRowSelector;                       // 0x00EB8FAC
        if ((s32)row >= 10)
            row -= 5;                                      // signed (jl) clamp
        u32 rowSel = g_itemRowBase + row * 4;               // 0x00EB8FB0
        u32 col = g_itemTableIndexB;                       // 0x00EB8FA8
        NameView view;
        NameViewInit(&view);                               // 0x00433DC0
        AssetMapLookupOrOpen((void *)0x009A8BB8, (ItemCategoryRecord *)&view);   // 0x00433E10
        u32 rec = (rowSel * 9) << 4;                        // rowSel * 0x90
        rec += NameData(view);
        u32 colOff = col * 6;                              // 3*col then doubled
        self->field9C = *(u32 *)(rec + colOff * 4 + 0x00);
        self->fieldA0 = *(u32 *)(rec + colOff * 4 + 0x04);
        self->fieldA4 = *(u32 *)(rec + colOff * 4 + 0x08);
        self->fieldA8 = *(u32 *)(rec + colOff * 4 + 0x0C);
        self->fieldAC = *(u32 *)(rec + colOff * 4 + 0x10);
        self->fieldB0 = *(u32 *)(rec + colOff * 4 + 0x14);
        AssetMapLookupOrOpen((void *)0x009A8BF0, (ItemCategoryRecord *)&view);   // 0x00433E10
        u32 base = NameData(view);
        // 007A3A8B / 007A3AA2: null base reads low memory, as in the guest.
        self->fieldB4 = (base == 0)
            ? *(u32 *)(rowSel * 0x18 + col * 4)
            : *(u32 *)(base + rowSel * 0x18 + col * 4);
        WorkerThreadTeardown(&view);                       // 0x008494D0
        break;
    }
    case 1: {                                             // 007A3AA7
        u32 a = g_itemTableIndexA;                         // 0x00EB8FA4
        u32 b = g_itemTableIndexB;                         // 0x00EB8FA8
        NameView view;
        NameViewInit(&view);                               // 0x00433DC0
        AssetMapLookupOrOpen((void *)0x009A8AAC, (ItemCategoryRecord *)&view);   // 0x00433E10
        u32 rec = (a * 3) << 5;                             // a * 0x60
        rec += NameData(view);
        u32 colOff = b * 12;                               // 3*b, doubled twice
        self->field9C = *(u32 *)(rec + colOff * 4 + 0x00);
        self->fieldA0 = *(u32 *)(rec + colOff * 4 + 0x04);
        self->fieldA4 = *(u32 *)(rec + colOff * 4 + 0x08);
        self->fieldA8 = *(u32 *)(rec + colOff * 4 + 0x0C);
        AssetMapLookupOrOpen((void *)0x009A8AE4, (ItemCategoryRecord *)&view);   // 0x00433E10
        u32 base = NameData(view);
        self->fieldB4 = (base == 0)
            ? *(u32 *)(colOff + a * 0x18)
            : *(u32 *)(colOff + base + a * 0x18);
        WorkerThreadTeardown(&view);                       // 0x008494D0
        break;
    }
    case 2:                                                // 007A3D19
    case 5:
    case 7: {
        NameView view;
        NameViewZero(&view);
        AssetMapLookupOrOpen((void *)0x009A8C9C, (ItemCategoryRecord *)&view);   // 0x00433E10
        u32 base = NameData(view);
        self->fieldB8 = *(u32 *)base;   // null base dereferences address 0
        WorkerThreadTeardown(&view);                       // 0x008494D0
        break;
    }
    case 3:                                                // 007A3B48
    case 8: {
        u32 a = g_itemTableIndexA;                         // 0x00EB8FA4
        u32 b = g_itemTableIndexB;                         // 0x00EB8FA8
        NameView view;
        NameViewZero(&view);
        AssetMapLookupOrOpen((void *)0x009A8D90, (ItemCategoryRecord *)&view);   // 0x00433E10
        u32 rec = (a * 9) * 8;                              // a * 0x48
        rec += NameData(view);
        u32 colOff = b * 3;                                 // 3*b
        self->field9C = *(u32 *)(rec + colOff * 4 + 0x00);
        self->fieldA0 = *(u32 *)(rec + colOff * 4 + 0x04);
        self->fieldA4 = *(u32 *)(rec + colOff * 4 + 0x08);
        AssetMapLookupOrOpen((void *)0x009A891C, (ItemCategoryRecord *)&view);   // 0x00433E10
        u32 base = NameData(view);
        self->fieldB4 = *(u32 *)(base + a * 0x18 + b * 4);
        WorkerThreadTeardown(&view);                       // 0x008494D0
        break;
    }
    case 4:                                                // 007A3C1E
    case 6: {
        u32 a = g_itemTableIndexA;                         // 0x00EB8FA4
        u32 b = g_itemTableIndexB;                         // 0x00EB8FA8
        NameView view;
        NameViewZero(&view);
        u32 sel = Sub71D870();                             // 0x0071D870
        AssetMapLookupOrOpen(
            (void *)(((s32)sel > 2) ? 0x009A8C28 : 0x009A8D20), (ItemCategoryRecord *)&view);  // 0x00433E10
        u32 rec = (a * 3) << 5;                             // a * 0x60
        rec += NameData(view);
        u32 colOff = b * 4;                                 // 2*b then doubled
        self->field9C = *(u32 *)(rec + colOff * 4 + 0x00);
        self->fieldA0 = *(u32 *)(rec + colOff * 4 + 0x04);
        self->fieldA4 = *(u32 *)(rec + colOff * 4 + 0x08);
        self->fieldA8 = *(u32 *)(rec + colOff * 4 + 0x0C);
        sel = Sub71D870();                                 // 0x0071D870
        AssetMapLookupOrOpen(
            (void *)(((s32)sel > 2) ? 0x009A8C60 : 0x009A8D58), (ItemCategoryRecord *)&view);  // 0x00433E10
        u32 base = NameData(view);
        self->fieldB4 = *(u32 *)(base + a * 0x18 + b * 4);
        WorkerThreadTeardown(&view);                       // 0x008494D0
        break;
    }
    default:
        break;                                             // 007A3D19 epilogue
    }
}
}
