// asset9_menu.cpp - cont-asset9 item-category menu update (see
// include/mkdx/core/asset_cont9.h).
//
// The SEH frame, the /GS cookie and the frame layout are compiler scaffolding
// and are not rebuilt; every guest branch, call target and stored field is
// kept. Indirect calls are written as vtable-slot calls with the slot offset
// in the comment.
#include <cstring>
#include "mkdx/core/asset_cont9.h"
#include "mkdx/core/clAbnmlHandleVirus.h"
namespace mkdx {
// Out-of-batch helpers. The register conventions are those of the lift.
u8 SubsystemIsReady(void *chain);        // 0x00775C60
void ForwardToSub4B75D0(void *handle, u32 type, u32 object, u32 value); // 0x004B75D0
void Sub6006D0();                        // 0x006006D0
void Sub784080(void *self, u32 arg);      // 0x00784080 (EAX self, ECX arg)
void Sub7842F0(void *self, u32 arg);      // 0x007842F0
void Sub775DC0(float value);             // 0x00775DC0
u8 Sub775CD0(void *object, u32 id);       // 0x00775CD0
u32 Sub785990(void *self, float dt);      // 0x00785990
void Sub738C90(u32 a, u32 b);             // 0x00738C90
void Sub8F0E60(void *object, u32 value);     // 0x008F0E60
void Sub775CB0(void *object, u32 id, u32 value); // 0x00775CB0
void Sub7FB330(u32 a, void *object);      // 0x007FB330
void Sub7B5690(void *object);             // 0x007B5690
void ItemTypeMessage(void *self, u32 id); // 0x00785540
void RollItemMessage(void *self, u32 id); // 0x00785390
// Guest globals used here. Declared in this file rather than in a header so
// the inherited functions of the earlier continuations do not have to
// reference them.
extern u32 g_renderManager;         // 0x00EAEE6C
extern u32 g_uiGlobalEC2A34;        // 0x00EC2A34
extern u32 g_itemCategoryTable[0x86]; // 0x00AAB680
extern u8 g_itemCategoryReady;      // 0x00EAEF61
extern float g_float98FE1C;         // 0x0098FE1C
// Submit through the UI object: this is ui->+0x44 + 0x58, slot +0x14.
static u32 SubmitHash(u32 ui, u32 id, u32 arg)
{
    u32 owner = *(u32 *)(ui + 0x44);
    u32 vt = *(u32 *)(owner + 0x58);
    return ((u32 (*)(void *, u32, u32)) * (u32 *)(vt + 0x14))(
        (void *)(uintptr_t)(owner + 0x58), id, arg);
}
// The +0x14 sub-object of the render manager (many raw fields are written).
struct RenderEngine {
    u8 pad000[0x47C];
    float field47C;          // +0x47C
    u8 field480;             // +0x480
    u8 field481;             // +0x481
    u8 pad482[0x43B];
    u8 fieldEBD;             // +0xEBD
    u8 padEBE[2];
    u8 fieldEC0;             // +0xEC0
    u8 padEC1;
    u8 fieldEC2;             // +0xEC2
    u8 padEC3;
    u8 fieldEC4;             // +0xEC4
};
// ---------------------------------------------------------------------------
// 0x00784B90 - item-category menu update (symbol map
// asset_itemcategoryparameter_bin_00784B90). Owner at [ebp+8] in EBX, float
// delta at [ebp+0xC], ret 8.
//
// The +0xC04 UI object of renderManager->+0x14 drives submission; the owner's
// +0x38 state selects one of the nine jump-table blocks at 0x00785278 (PE
// read: state 0..8 -> 0x784D90, 0x784D98, 0x784DD1, 0x784F2D, 0x784F8E,
// 0x78510E, 0x78518B, 0x7851E5, 0x78523F). After the switch the UI object's
// vtable +0x30 result is compared against 6/0x12/0x33, and for the +0x2C
// values 7/8 a float timer accumulates.
// ---------------------------------------------------------------------------
// @lift 00784B90
// @this ebx
// @class ItemCategoryMenuOwner
// @branches 55
// @indirect 22
// @extra 0x40 (float) 0x13C (lea) 0x15C (float)
void ItemCategoryMenuUpdate(ItemCategoryMenuOwner *self, float dt)
{
    // 00784BBB: the UI object, no null check in the guest.
    u32 ui = *(u32 *)(*(u32 *)(g_renderManager + 0x14) + 0xC04);
    RenderEngine *engine =
        (RenderEngine *)(uintptr_t)(*(u32 *)(g_renderManager + 0x14));
    u32 step = 1;                                          // ESI

    if (!SubsystemIsReady((void *)(uintptr_t)ui))          // 0x00775C60
        goto end;

    // 00784BDE: engine flags set on entry.
    engine->fieldEC0 = 1;

    // 00784BEE: initial submit block, skipped by the +0x31 latch.
    if (self->field31 == 0) {
        u32 obj = (u32)(uintptr_t)g_abnormalState;         // 0x00EC2A08
        u32 value = *(u32 *)(obj + 0xC);
        Sub6006D0();                                       // 0x006006D0
        value = *(u32 *)(obj + 0xC);

        SubmitHash(ui, 0x5E52F837, value);
        SubmitHash(ui, 0xB26966A8, value);
        SubmitHash(ui, 0x29CC2AC7, value);
        if (*(u32 *)(*(u32 *)(obj + 4) + 0x1C) >= 1) {
            SubmitHash(ui, 0xDA0CA431, 1);
            SubmitHash(ui, 0x36373AAE, 1);
            SubmitHash(ui, 0xAD9276C1, 1);
        } else {
            SubmitHash(ui, 0xDA0CA431, 0);
            SubmitHash(ui, 0x36373AAE, 0);
            SubmitHash(ui, 0xAD9276C1, 0);
        }
    } else {
        // 00784CF8: the latch path keeps esi = 1.
    }

    if (self->field30 != 0) {
        // 00784CD4: pending selection.
        if (self->field2C != 7 && self->field2C != 8)
            Sub784080(self, 0);                            // 0x00784080
        Sub7842F0(self, step);                             // 0x007842F0
        if (self->field34 != step) {
            engine->fieldEC2 = 1;
            engine->fieldEBD = 1;
            if (engine->field481 != 0) {
                engine->field481 = 0;
            } else {
                engine->field480 = 1;
                engine->field47C = 0.0f;
            }
        }
        self->field30 = 0;
    }

    // 00784D39: the jump table applies when the current value is the step.
    if (self->field34 == step) {
        if ((s32)self->field38 < 8)
            engine->fieldEC4 = 0;
        u8 oldEC4 = engine->fieldEC4;
        if (oldEC4 == 0 && engine->fieldEC4 == oldEC4)
            Sub775DC0(1.0f);                               // 0x00775DC0
        switch (self->field38) {
        case 0:                                            // 00784D90
            self->field38 = step;
            break;
        case 1:                                            // 00784D98
            if (g_uiGlobalEC2A34 != 0)
                ForwardToSub4B75D0((void *)((u8 *)self + 0x13C), 8,
                                   g_uiGlobalEC2A34, 0);
            SubmitHash(ui, 0x5E82A1C0, step);
            self->field38 += step;
            break;
        case 2:                                            // 00784DD1
            ItemTypeMessage(self, 2);                      // 0x00785540
            if (Sub775CD0((void *)(uintptr_t)ui, 0x5E82A1C0))
                break;
            if ((u8)self->field3C != 0) {
                // 00784DF3: the indexed dword of the +0x3C array.
                u32 eax = *(u32 *)((u8 *)self + 0x3C + self->field44 * 4);
                self->field44 = 7;
                self->field5C = eax;
                SubmitHash(ui, 0x5E82A1C0, 2);
                self->field38 = 3;
            } else {
                self->field44--;
                if (self->field44 == 0x25)
                    SubmitHash(ui, 0xC53B627F, 2);
                if ((s32)self->field44 <= 0xA) {
                    SubmitHash(ui, 0x5E82A1C0, 2);
                    self->field38 += step;
                } else {
                    SubmitHash(ui, 0x5E82A1C0, step);
                }
            }
            break;
        case 3:                                            // 00784F2D
            ItemTypeMessage(self, 2);
            if (Sub775CD0((void *)(uintptr_t)ui, 0x5E82A1C0))
                break;
            if ((u8)self->field3C != 0 && (s32)self->field44 > 7) {
                u32 eax = *(u32 *)((u8 *)self + 0x3C + self->field44 * 4);
                self->field44 = 7;
                self->field5C = eax;
                SubmitHash(ui, 0x5E82A1C0, 2);
                self->field38 = 3;
            } else {
                self->field44--;
                if ((s32)self->field44 <= 2)
                    SubmitHash(ui, 0x5E82A1C0, 3);
                self->field38 += step;
            }
            break;
        case 4:                                            // 00784F8E
            ItemTypeMessage(self, 2);
            if (Sub775CD0((void *)(uintptr_t)ui, 0x5E82A1C0))
                break;
            SubmitHash(ui, 0x4A56939C, step);
            SubmitHash(ui, 0x5E82A1C0, 0);
            self->field44--;
            self->field38 += step;
            RollItemMessage(self, step);                   // 0x00785390
            ItemTypeMessage(self, step);
            {
                // 00784FEB: selected dword, then the item table (once).
                u32 selected = self->field3C != 0 ? self->fieldE8
                                                 : self->field48;
                if (!g_itemCategoryReady) {
                    ItemCategoryRecord record = {};
                    AssetMapLookupOrOpen((void *)0x009A459C, &record);
                    const u32 *src =
                        record.field44
                            ? (const u32 *)((u8 *)record.field44 + 0x18)
                            : 0;
                    memcpy(g_itemCategoryTable, src, 0x218);
                    g_itemCategoryReady = 1;
                    WorkerThreadTeardown(&record);
                }
                // 00785088: mode from the item table.
                u32 mode;
                if (selected == 0x83) {
                    mode = 6;
                } else {
                    u32 v = g_itemCategoryTable[selected];  // 0x00AAB680
                    if (v == 0)
                        mode = 3;
                    else if (v == step)
                        mode = step;
                    else if (v == 2)
                        mode = 2;
                    else if (v == 3)
                        mode = 4;
                    else if (v == 4)
                        mode = 5;
                    else
                        mode = 0;
                }
                Sub775CB0((void *)(uintptr_t)ui, 0x5D48C615, mode);
                Sub8F0E60((void *)((u8 *)self + 0x13C), 0);
                if (g_uiGlobalEC2A34 != 0)
                    ForwardToSub4B75D0((void *)0, 0x12, g_uiGlobalEC2A34,
                                       mode);
            }
            break;
        case 5:                                            // 0078510E
            if (Sub775CD0((void *)(uintptr_t)ui, 0x4A56939C))
                break;
            self->field40 -= dt;
            if (self->field40 < 0.0f) {
                SubmitHash(ui, 0xB724633A, 2);
                SubmitHash(ui, 0x4A56939C, 0);
                SubmitHash(ui, 0x5E82A1C0, 0);
                self->field38 += step;
            }
            break;
        case 6:                                            // 0078518B
            if (Sub775CD0((void *)(uintptr_t)ui, 0xB724633A))
                break;
            SubmitHash(ui, 0xB724633A, 3);
            Sub7FB330(2, (void *)(uintptr_t)(*(u32 *)(g_renderManager + 0x14)));
            Sub7B5690((void *)(uintptr_t)(*(u32 *)(g_renderManager + 0x14) +
                                          0x51C));
            self->field38++;
            break;
        case 7:                                            // 007851E5
            if (Sub775CD0((void *)(uintptr_t)ui, 0xB724633A))
                break;
            engine->fieldEC2 = 1;
            engine->fieldEBD = 1;
            if (engine->field481 != 0) {
                engine->field481 = 0;
                self->field38 += step;
            } else {
                engine->field480 = 1;
                engine->field47C = 0.0f;
                self->field38 += step;
            }
            break;
        case 8:                                            // 0078523F
            engine->fieldEC4 = 1;
            break;
        default:
            break;
        }
    }

    // 00784E78: common tail.
    {
        u32 owner = *(u32 *)(ui + 0x44);
        u32 vt = *(u32 *)(owner + 0x58);
        u32 kind = ((u32 (*)(void *)) * (u32 *)(vt + 0x30))(
            (void *)(uintptr_t)(owner + 0x58));
        if (kind == 6 || kind == 0x12 || kind == 0x33)
            RollItemMessage(self, 2);                      // 0x00785390
    }

    // 00784EA4: per-frame update, then the +0x2C 7/8 timer.
    Sub785990(self, dt);                                   // 0x00785990
    if (self->field2C == 7 || self->field2C == 8) {
        float old = self->field15C;
        self->field15C = old + dt;
        if (g_float98FE1C > old) {                          // 0x0098FE1C
            u32 result = 0;
            Sub738C90(2, 0);                               // 0x00738C90
            if (g_uiGlobalEC2A34 != 0)
                ForwardToSub4B75D0((void *)0, 0x12, g_uiGlobalEC2A34,
                                   result);
        }
    }

end:
    return;
}
}
