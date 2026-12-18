// ---------------------------------------------------------------------------
// clDrawCarObj_cont4.cpp - car draw object bodies, fourth slice.
//
// 0x0064E650 - the four-stage state machine of the 0xC40+ car draw context.
// Structure-first: each stage is kept; the 12-entry jump table at 0x64E914 is
// not decoded, only its seven lifted targets are named.
// ---------------------------------------------------------------------------
#include "mkdx/render/clDrawCarObj.h"
namespace xelib {
void ReportChildLine(void *object, const char *module, s32 line); // 0x00678BD0
void LinkChild851B0(void *child);                                  // 0x006851B0
void CarEffectStep(void *self, f32 value);                     // 0x00657540
void DispatchMatrix(f32 *out, u32 mode, const void *matrix);   // 0x00686850
void *OperatorNew(u32 size);                                   // 0x00830CA0
void CreateEffectA(void *self);                                // 0x0064B0B0
void CreateEffectB(void *self);                                // 0x0064B110
void CreateEffectC(void *self);                                // 0x0064B160
void CreateEffectD(void *self);                                // 0x0064B1B0
void CreateEffectE(void *self);                                // 0x0064B250
void CreateEffectF(void *self);                                // 0x0064B290
// The car draw context of this body (this in EAX -> EDI).
struct CarDrawContextView {
    u8 pad000[0xD0];                          // +0x00
    void *ownerD0;                            // +0xD0
    u8 pad0D4[0xB0];                           // +0xD4
    s32 field184[5];                          // +0x184
    s32 field198[0x13];                        // +0x198
    u8 pad1A4[0x1EC];                          // +0x1A4..+0x390
    s32 field390;                             // +0x390
    u8 pad394[0x850];                          // +0x394..+0xBE4
    void *fieldBE4;                           // +0xBE4
    u8 padBE8[0x98];                           // +0xBE8..+0xC80
    s32 stateC80;                             // +0xC80
    u8 padC84[0x44];                          // +0xC84..+0xC3C wrap (C3C before C80 in the lift)
    s32 fieldC3C;                             // +0xC3C
};
// The singleton consulted in stage 3.
static void *const kCarTable = reinterpret_cast<void *>(0x00EAEDA0);
// ---------------------------------------------------------------------------
// 0x0064E650 - one step of the car draw context state machine (this in EAX).
// Stage 0 releases and reports, stage 1 fills the +0x184 / +0x198 id arrays,
// stage 2 dispatches the effect matrix, stage 3 rebuilds the +0xBE4 effect.
// @lift 0064E650
// @this stack
// @branches 25
// @indirect 3
// @delegatedGlobals 0x64E914 0x995C70 0xAA28FC 0xAA2910 0xEAEDA0 0xA57ABC
// ---------------------------------------------------------------------------
void StepCarDrawContext(CarDrawContextView *self)
{
    switch (self->stateC80) {                 // [edi+0xC80]
    case 0:
        self->stateC80 = 1;                   // [edi+0xC80] = 1
        {
            void *owner = self->ownerD0;       // [edi+0xD0]
            void *item = *reinterpret_cast<void **>(static_cast<u8 *>(owner) + 4);
            ReportChildLine(*reinterpret_cast<void **>(static_cast<u8 *>(item) + 8),
                            g_reportModule, 0x3D); // 0x00678BD0
            LinkChild851B0(*reinterpret_cast<void **>(static_cast<u8 *>(item) + 0xC)); // 0x006851B0
        }
        return;
    case 1:
        self->stateC80 = 2;
        for (s32 i = 0; i < 5; ++i) {          // esi 0..0x14 step 4
            void *item = *reinterpret_cast<void **>(
                static_cast<u8 *>(self->ownerD0) + 4);
            void *object = *reinterpret_cast<void **>(static_cast<u8 *>(item) + 8);
            void *context = *reinterpret_cast<void **>(static_cast<u8 *>(object) + 0x108);
            s32 value = -1;
            if (context != nullptr) {
                void *inner = *reinterpret_cast<void **>(context);
                if (inner != nullptr) {
                    void **slots = *reinterpret_cast<void ***>(inner);
                    value = reinterpret_cast<s32 (*)(void *)>(slots[0x5C / 4])(inner);
                }
            }
            self->field184[i] = value;          // [ebx] = eax
        }
        for (s32 i = 0; i < 0x13; ++i) {        // esi 0..0x4C step 4
            void *item = *reinterpret_cast<void **>(
                static_cast<u8 *>(self->ownerD0) + 4);
            void *object = *reinterpret_cast<void **>(static_cast<u8 *>(item) + 0xC);
            void *context = *reinterpret_cast<void **>(static_cast<u8 *>(object) + 0x894);
            void *inner = *reinterpret_cast<void **>(static_cast<u8 *>(context) + 0x108);
            s32 value = -1;
            if (inner != nullptr) {
                void *target = *reinterpret_cast<void **>(inner);
                if (target != nullptr) {
                    void **slots = *reinterpret_cast<void ***>(target);
                    value = reinterpret_cast<s32 (*)(void *)>(slots[0x5C / 4])(target);
                }
            }
            self->field198[i] = value;          // [ebx] = eax
        }
        return;
    case 2:
        self->stateC80 = 3;
        CarEffectStep(self, 1.0f);              // 0x00657540
        {
            u8 *table = static_cast<u8 *>(kCarTable) + self->field390 * 0x18;
            f32 values[4];
            values[0] = *reinterpret_cast<f32 *>(table + 0x6490);
            values[1] = *reinterpret_cast<f32 *>(table + 0x6494);
            values[2] = *reinterpret_cast<f32 *>(table + 0x6498);
            values[3] = *reinterpret_cast<f32 *>(table + 0x649C);
            void *matrix = *reinterpret_cast<void **>(self->ownerD0);
            (void)matrix;
            DispatchMatrix(values, 2, &values[0]);        // 0x00686850
            DispatchMatrix(values, 1, &values[0]);        // 0x00686850
        }
        return;
    case 3:
        self->stateC80 = 4;
        if (self->fieldBE4 != nullptr) {
            void **slotTable = *reinterpret_cast<void ***>(self->fieldBE4);
            reinterpret_cast<void (*)(void *, s32)>(slotTable[0])(self->fieldBE4, 1);
            self->fieldBE4 = nullptr;
        }
        // Jump table at 0x64E914 over field390-0x10 in [0..0xB]:
        //   0x64E861 -> alloc A, 0x0064B0B0
        //   0x64E87E -> alloc A, 0x0064B110
        //   0x64E897 -> alloc A, 0x0064B160
        //   0x64E8B0 -> alloc A, 0x0064B1B0
        //   0x64E8C9 -> alloc A, 0x0064B250
        //   0x64E8E2 -> alloc A, 0x0064B290
        //   0x64E903 -> no allocation
        switch (self->field390 - 0x10) {       // add eax,-0x10 / ja
        case 0: case 1: {
            void *object = OperatorNew(0x18);   // 0x00830CA0
            if (object != nullptr)
                CreateEffectA(self);           // 0x0064B0B0
            self->fieldBE4 = object;
            break;
        }
        case 2: case 3: {
            void *object = OperatorNew(0x18);
            if (object != nullptr)
                CreateEffectB(self);           // 0x0064B110
            self->fieldBE4 = object;
            break;
        }
        case 4: case 5: {
            void *object = OperatorNew(0x18);
            if (object != nullptr)
                CreateEffectC(self);           // 0x0064B160
            self->fieldBE4 = object;
            break;
        }
        case 6: case 7: {
            void *object = OperatorNew(0x18);
            if (object != nullptr)
                CreateEffectD(self);           // 0x0064B1B0
            self->fieldBE4 = object;
            break;
        }
        case 8: case 9: {
            void *object = OperatorNew(0x18);
            if (object != nullptr)
                CreateEffectE(self);           // 0x0064B250
            self->fieldBE4 = object;
            break;
        }
        case 10: case 11: {
            void *object = OperatorNew(0x18);
            if (object != nullptr)
                CreateEffectF(self);           // 0x0064B290
            self->fieldBE4 = object;
            break;
        }
        default:
            break;                             // 0x64E903
        }
        self->fieldC3C = 5;                    // [edi+0xC3C] = 5
        return;
    default:
        return;
    }
}
}
