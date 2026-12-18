// clVfxState.cpp - fx batch B14-fx continuation (cont-particles), group `clVfxState`.
// Reconstructed from the lifted bodies (lift/<VA>.c) following
// docs/validation/decomp/2026-12-17/pilot/METHOD.md.
#include "mkdx/fx/clVfxState.h"
#include "mkdx/fx/guest/clVfxState.h"
namespace mkdx::fx {
using namespace guest;
// ---------------------------------------------------------------------------
// 005E2560 clVfxState__load_and_register_005E2560   [summarized]
// difficulty hard; lifted body 140 lines; this=esi; 4 field
// offsets; 6 branches; 5 indirect dispatches.
// direct calls: std_string_dtor, std_wstring_dtor, clVfxManager__load_texture_table, clVfxManager__load_model_table, clVfxManager__load_model_texture_table, menu__helper_005E3790, shape__helper_005E37C0, std_list_length_error_005E6D90, alias_of_uses_crt_0089A130_0089A260, KEEP_security_check_cookie
// guest globals: 90F850,A57ABC,EC2B58
// Lifted body: lift/005E2560.c   facts: notes/facts/005E2560.md
// ---------------------------------------------------------------------------
// Guest helpers outside this slice, by registered name.
void clVfxManager__load_texture_table(void *self, void *arg);        // 005E2790
void clVfxManager__load_model_table(void *self, void *arg);          // 005E2D40
void clVfxManager__load_model_texture_table(void *self, void *arg);  // 005E31B0
void alias_of_uses_crt_0089A130_0089A260(void *dest, void *src);     // 0089A260 (arg in EAX, source in EDX)
uint32_t menu__helper_005E3790(void *self);                          // 005E3790
void shape__helper_005E37C0(void *self, void *out);                  // 005E37C0
void std_list_length_error_005E6D90(void *vtable, void *handle, void *arg, uint32_t value);  // 005E6D90
void std_string_dtor(void *self);                                     // 00404710
void std_wstring_dtor(void *self);                                    // 0040FAD0
// 005E2560 - state machine of a vfx state slot, `this` in ESI:
//  - state 1: if the object's mode (+0x4C) is 2 or 3, load the texture, model
//    and model-texture tables through the object's slot 1 handle and set
//    state 2; otherwise destroy the object's name string and reset to 0;
//  - state 2: if no list element has +0x54 == 1 and the menu helper reports
//    false, push the shape parameters to the singleton at [0xEC2B58] (when
//    present) and set state 3.
// Returns state_28 == 3.
// @lift 005E2560
// @this esi
// @class clVfxState
// @branches 12
// @indirect 5
// @delegatedGlobals 0x90F850 (SEH scope table), 0xA57ABC (stack cookie) - SEH frame omitted
uint32_t clVfxState__load_and_register(clVfxState *self)
{
    const uint32_t state = self->state_28;  // +0x28

    if (state == 1) {
        clVfxStateObject *object = static_cast<clVfxStateObject *>(self->object_00);
        const uint32_t mode = *reinterpret_cast<uint32_t *>(
            reinterpret_cast<uint8_t *>(object) + 0x4C);
        if (mode == 2 || mode == 3) {
            void *handle = clVfxStateCallSlot1(
                static_cast<clVfxStateObject *>(self->object_00));
            clVfxManager__load_texture_table(handle, self);
            handle = clVfxStateCallSlot1(
                static_cast<clVfxStateObject *>(self->object_00));
            clVfxManager__load_model_table(handle, self);
            handle = clVfxStateCallSlot1(
                static_cast<clVfxStateObject *>(self->object_00));
            clVfxManager__load_model_texture_table(handle, self);
            self->state_28 = 2;  // +0x28
        } else {
            clVfxStateName *named = reinterpret_cast<clVfxStateName *>(object);
            void *name = named->capacity_44 >= 8 ? named->data_30
                                                : reinterpret_cast<void *>(&named->data_30);
            uint8_t buffer[0x48];  // ebp-0x48
            alias_of_uses_crt_0089A130_0089A260(buffer, name);  // 0089A260
            if (self->object_00 != nullptr) {
                clVfxStateObject *owned = static_cast<clVfxStateObject *>(self->object_00);
                clVfxStateCallSlot0(owned, 1);
                self->object_00 = nullptr;
            }
            self->state_28 = 0;  // +0x28
            std_string_dtor(buffer);  // 00404710
        }
    } else if (state == 2) {
        bool found = false;
        for (void **it = self->begin_14; it != self->end_18; ++it) {  // +0x14, +0x18
            if (*reinterpret_cast<uint32_t *>(reinterpret_cast<uint8_t *>(*it) + 0x54) == 1) {
                found = true;
                break;
            }
        }
        if (!found) {
            if (!menu__helper_005E3790(self)) {  // 005E3790
                if (g_EC2B58 != 0) {           // [0xEC2B58]
                    uint8_t shape[0x18];       // ebp-0x2C
                    shape__helper_005E37C0(self, shape);  // 005E37C0
                    void *handle = clVfxStateCallSlot1(
                        static_cast<clVfxStateObject *>(self->object_00));
                    void *singleton = reinterpret_cast<void *>(g_EC2B58);
                    void **singletonVtable = *reinterpret_cast<void ***>(singleton);
                    std_list_length_error_005E6D90(singletonVtable, handle, shape,
                                                   self->field_24);  // +0x24
                    std_wstring_dtor(shape);  // 0040FAD0
                }
                self->state_28 = 3;  // +0x28
            }
        }
    }

    // SEH epilogue (compiler scaffolding, omitted): KEEP_security_check_cookie(cookie);
    return self->state_28 == 3 ? 1 : 0;  // +0x28
}
}
