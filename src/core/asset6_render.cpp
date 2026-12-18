// asset6_render.cpp - cont-asset6 render-side asset functions (see
// include/mkdx/core/asset_cont6.h).
//
// The SEH frame, the /GS cookie and the frame layout are compiler scaffolding
// and are not rebuilt; the x87 stack is transcribed the way the lift models it
// (_fp0/_fp1 assignments) and is not re-derived from the mnemonics.
#include "mkdx/core/asset_cont6.h"
namespace mkdx {
// One 0x14-byte record written by 00785390.
struct RollSlot {
    u32 owner;                // +0x00
    float f04;                // +0x04
    float f08;                // +0x08
    float f0C;                // +0x0C
    float f10;                // +0x10
};
// Object whose vtable slot 9 hands out the record index (fields +0x00 and
// +0x1C only).
class RollVtableObject {
public:
    void **vtable;            // +0x00
    u8 pad04[0x18];
    u32 field1C;              // +0x1C
};
// [cont-asset6: next function]
// 0x00785390 - roll-item slot writer (symbol map
// msg_popup_yn06_swtex_roll_item_00785390). Object in EAX -> ESI, one stack
// argument (ret 4).
// @lift 00785390
// @this esi
// @class RollItemOwner
// @branches 5
// @indirect 3
// @extra 0x48 (indexed table access [esi + edx*4 + 0x48], invisible to the field check)
void RollItemUpdate(RollItemOwner *self, s32 arg)
{
    // 0078539A: render manager -> +0x14 -> +0xC04.
    u8 *render = (u8 *)(uintptr_t)g_renderManager;      // 0x00EAEE6C
    u32 table = *(u32 *)(*(u8 **)(render + 0x14) + 0xC04);

    // 007853A2: two clamped indices from +0x44 - arg.
    s32 remaining = (s32)self->field44 - arg;
    u32 selected1 = (remaining > 0) ? (u32)remaining : 0;
    s32 rest = remaining - 1;
    u32 selected2 = (rest > 0) ? (u32)rest : 0;

    float fp0 = 0.0f;
    float fp1 = 0.0f;
    float st0 = 0.0f;                     // the lift's st[0] model
    float st1 = 0.0f;                     // the lift's st[1] model
    float f18, f14, f10, f0C;

    // ---- 007853D9: block 1 (selected1) -------------------------------------
    u32 owner1 = *(u32 *)(uintptr_t)(self->field18 + 0x40) +
                 *(u32 *)(uintptr_t)(0x00A8EBA0 + self->field48[selected1] * 4) * 0x14;

    fp0 = 0.0f;                          // fldz
    f18 = fp0;                           // fst [ebp-0x18]
    f14 = fp0;                           // fst [ebp-0x14]
    fp1 = 1.0f;                          // fld1
    f10 = fp1;                           // fst [ebp-0x10]
    f0C = fp1;                           // fst [ebp-0xC]
    st0 = fp1;                           // x87 sync
    st1 = fp0;

    u32 holder = *(u32 *)(table + 0x44);
    RollVtableObject *vobj = *(RollVtableObject **)(*(u32 *)(holder + 8) + 0x70);
    if (vobj != nullptr) {
        // 00785417: vtable slot 9 (offset 0x24), record index result.
        u32 index = ((u32 (*)(RollVtableObject *, const char *))
                         vobj->vtable[9])(vobj, (const char *)0x009F730C);
        RollSlot *slot = (RollSlot *)(uintptr_t)(vobj->field1C + index * 0x14);
        slot->owner = owner1;
        slot->f04 = f18;
        slot->f08 = f14;
        slot->f0C = f10;
        slot->f10 = f0C;
        // 00785487: x87 flush
        st0 = fp1;
        st1 = fp0;
    }

    // ---- 0078544F: block 2 (selected2) -------------------------------------
    u32 owner2 = *(u32 *)(uintptr_t)(self->field18 + 0x40) +
                 *(u32 *)(uintptr_t)(0x00A8EBA0 + self->field48[selected2] * 4) * 0x14;

    fp0 = st0;                           // x87 load
    fp1 = st1;
    f18 = fp1;                           // fst [ebp-0x18]
    f14 = fp1;                           // fst [ebp-0x14]
    f10 = fp0;                           // fst [ebp-0x10]
    f0C = fp0;                           // fst [ebp-0xC]

    holder = *(u32 *)(table + 0x44);
    vobj = *(RollVtableObject **)(*(u32 *)(holder + 8) + 0x70);
    if (vobj != nullptr) {
        fp1 = fp0;                       // fstp st(1)
        fp1 = fp1;                       // fstp st(0)
        u32 index = ((u32 (*)(RollVtableObject *, const char *))
                         vobj->vtable[9])(vobj, (const char *)0x009F732C);
        RollSlot *slot = (RollSlot *)(uintptr_t)(vobj->field1C + index * 0x14);
        slot->owner = owner2;
        slot->f04 = f18;
        slot->f08 = f14;
        slot->f0C = f10;
        slot->f10 = f0C;
        // 0078549B: x87 flush
        st0 = fp1;
        st1 = fp0;
    }

    // ---- 007854C5: block 3 (selected1 again, +0x138 table) -----------------
    u32 owner3 = *(u32 *)(uintptr_t)(self->field20 + 0x40) +
                 *(u32 *)(uintptr_t)(self->field138 + self->field48[selected1] * 8 + 4) * 0x14;

    fp0 = st0;                           // x87 load
    fp1 = st1;
    f18 = fp1;                           // fst [ebp-0x18]
    f14 = fp1;                           // fstp [ebp-0x14]
    f10 = fp0;                           // fst [ebp-0x10]
    f0C = fp0;                           // fstp [ebp-0xC]

    holder = *(u32 *)(table + 0x44);
    vobj = *(RollVtableObject **)(*(u32 *)(holder + 8) + 0x70);
    if (vobj != nullptr) {
        u32 index = ((u32 (*)(RollVtableObject *, const char *))
                         vobj->vtable[9])(vobj, (const char *)0x009F734C);
        RollSlot *slot = (RollSlot *)(uintptr_t)(vobj->field1C + index * 0x14);
        slot->owner = owner3;
        slot->f04 = f18;
        slot->f08 = f14;
        slot->f0C = f10;
        slot->f10 = f0C;
    }
}
}
