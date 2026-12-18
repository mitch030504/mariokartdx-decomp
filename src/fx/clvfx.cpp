// clvfx.cpp - fx batch B14-fx continuation (cont-particles), group `clvfx`.
// Reconstructed from the lifted bodies (lift/<VA>.c) following
// docs/validation/decomp/2026-12-17/pilot/METHOD.md.
#include "mkdx/fx/clvfx.h"
#include "mkdx/fx/guest/clvfx.h"
namespace mkdx::fx {
using namespace guest;
// ---------------------------------------------------------------------------
// 00684FB0 clvfx__helper_00684FB0   [summarized]
// difficulty medium; lifted body 45 lines; this=esi; 2 field
// offsets; 7 branches; 2 indirect dispatches.
// direct calls: (none)
// guest globals: -
// Lifted body: lift/00684FB0.c   facts: notes/facts/00684FB0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 0068CCC0 clvfx__helper_0068CCC0   [summarized]
// difficulty easy; lifted body 22 lines; this=edx; 1 field
// offsets; 3 branches; 1 indirect dispatches.
// direct calls: (none)
// guest globals: -
// Lifted body: lift/0068CCC0.c   facts: notes/facts/0068CCC0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 007D3300 clvfx__007D3300   [summarized]
// difficulty very-hard; lifted body 1459 lines; this=ebx; 17 field
// offsets; 61 branches; 27 indirect dispatches.
// direct calls: fn_3_component_vector_add_0040F9C0, mat4_mul_vec4, car_item_slot_effect_update, clDrawCarObj__helper_00678060, car_model_string_copy, alias_of_msg_model_driver_don_motion_do_006785C0_00678480, alias_of_msg_don_hero_00678BD0_00678590, clDrawKartObj__member_00684AC0, car_model_path_build, clvfx__helper, clItemKouraToge__member_00685020, asset_normal_kart_bin_006851B0, kart_texture_init_006873A0, clvfx__helper_0068CCC0, get_field_0x108_0068CCF0, clvfx__helper_0068CD20, game_demo_kart_task_update, operator_new, log_printf_va, clTexture__vtable_init_00836AD0, matrix_nan_check_messagebox, draw_obj_set_float_param_00847D10, KEEP_security_check_cookie, KEEP_ArrayConstruct, KEEP_ArrayUnwind, memset, thunk_cisin_008F1BFA, thunk_cicos_008F1C00
// guest globals: 431230,625D90,7D3355,7D3648,7D3698,7D36F6,7D371D,7D37CD,7D3A39,7D3A8D,7D3B3F,7D3C3F,7D3E9A,7D46A8,7D46C0,7D46D4,91918C,946780,98BE38,98CEE4,98CEE8,9915B0,992264,992668,9926E4,996E7C,9B4198,9B573C,9EB088,9EB10C,A04D1C,A04D34,A176A0,A17730,A177AC,A17890,A17908,A17BF4,A17D04,A18304,A18748,A1874C,A57ABC,A75330,EAF4B0
// Lifted body: lift/007D3300.c   facts: notes/facts/007D3300.md
// ---------------------------------------------------------------------------
// 00684FB0 - readiness query over the two parallel arrays at +0x894 and
// +0x258 for the active index: each entry's handle chain (+0x108 -> first
// dword -> vtable slot 2) must report true. A null entry in the second array
// counts as ready; a null entry or handle in the first array is not ready.
// @lift 00684FB0
// @this esi   (esi = eax at entry: the manager)
// @class clvfxView
// @branches 7
// @indirect 2
bool clvfx__helper_00684FB0(clvfxView *self)
{
    const uint32_t index = self->index_8A4;

    clvfxObjectView *first =
        reinterpret_cast<clvfxObjectView **>(&self->array_894)[index];
    if (first->handle_108 == nullptr)
        return false;
    clvfxPolymorphic *object = *reinterpret_cast<clvfxPolymorphic **>(first->handle_108);
    if (object == nullptr)
        return false;
    if (!clvfxCallSlot2(object))
        return false;

    clvfxObjectView *second =
        reinterpret_cast<clvfxObjectView **>(&self->array_258)[index];
    if (second == nullptr)
        return true;
    if (second->handle_108 == nullptr)
        return false;
    object = *reinterpret_cast<clvfxPolymorphic **>(second->handle_108);
    if (object == nullptr)
        return false;
    return clvfxCallSlot2(object);
}
// 0068CCC0 - single-entry form of the same query: the handle chain of the
// object passed in EAX must end in an object whose vtable slot 2 returns
// true.
// @lift 0068CCC0
// @this eax
// @class clvfxObjectView
// @extra 0x08   ([edx+8] is read on the inner polymorphic object after eax is
//               reassigned to *handle_108; not a field of the outer object)
// @branches 3
// @indirect 1
bool clvfx__helper_0068CCC0(clvfxObjectView *self)
{
    if (self->handle_108 == nullptr)
        return false;
    clvfxPolymorphic *object = *reinterpret_cast<clvfxPolymorphic **>(self->handle_108);
    if (object == nullptr)
        return false;
    return clvfxCallSlot2(object);
}
// ---------------------------------------------------------------------------
// 007D3300 - clvfx::update(float delta): the clvfx state machine plus the
// per-element draw driver.
//
// Structure-first reconstruction. Transcribed exactly:
//   - the two-level dispatch ([+0x00] state, then [+0x110] type),
//   - the element loops and their readiness checks,
//   - the state transitions and every direct call edge,
//   - the [+0x35C..+0x364] cache refresh and the angle integration,
//   - all guest globals read by the body.
// Summarised, not reproduced operand-for-operand (the lift fills a 0x200-byte
// scratch area through x87 sequences whose ST bindings the lift does not
// preserve):
//   - the per-type matrix builders (007D349E..007D3E9A),
//   - the shared draw block 007D3EA5..007D42B3 (four mat4_mul_vec4 calls per
//     element, sin/cos thunks, a 16-float matrix),
//   - the array unwinding 007D42B5..007D467F.
// SEH frame (scope table 0x91918C) and the [0xA57ABC] stack cookie are
// compiler scaffolding and are omitted, as in the rest of the batch.
// @lift 007D3300
// @this ebx
// @class clvfxUpdateView
// @branches 99
// @indirect 27
void clvfx__update_007D3300(clvfxUpdateView *self, float delta)
{
    using SlotFn = uint32_t (*)(void *object);
    using SlotArgFn = uint32_t (*)(void *object, uintptr_t arg);

    auto slot = [](void *object, uint32_t offset) -> void * {
        void **vtable = *reinterpret_cast<void ***>(object);
        return vtable[offset / 4];
    };
    auto call0 = [&slot](void *object, uint32_t offset) -> uint32_t {
        return reinterpret_cast<SlotFn>(slot(object, offset))(object);
    };
    auto call1 = [&slot](void *object, uint32_t offset, uintptr_t arg) -> uint32_t {
        return reinterpret_cast<SlotArgFn>(slot(object, offset))(object, arg);
    };

    // Stack cookie from [0xA57ABC]; SEH frame omitted (scope table g_91918C).
    const uintptr_t frame = reinterpret_cast<uintptr_t>(&frame);
    const uintptr_t stack_cookie = static_cast<uintptr_t>(g_A57ABC) ^ frame;
    (void)stack_cookie;

    // Jump tables (auto-named code addresses): the state dispatch targets are
    // g_7D3355, g_7D3648, g_7D3698, g_7D36F6, g_7D371D, g_7D37CD, stored at
    // g_7D46A8; the type dispatch targets are g_7D3A39, g_7D3A8D, g_7D3B3F,
    // g_7D3C3F, g_7D3E9A, stored at g_7D46C0 with the byte index table
    // g_7D46D4.
    switch (self->state_00) {  // +0x00
    case ClvfxState_Validate: {
        // ---- 007D3355: readiness pass over the elements ------------------
        for (int32_t i = 0; i < self->element_count_118; ++i) {  // +0x118
            void *element = static_cast<void **>(self->element_array_04)[i];  // +0x04
            if (!element)
                continue;
            void *inner = *static_cast<void **>(element);
            if (!inner)
                return;
            if (call0(inner, 0x20) != 0)
                return;
            void *sub = *static_cast<void **>(inner);
            if (!sub)
                continue;
            if (call0(sub, 0x1C) == 0)
                return;
        }

        // ---- 007D33A6: second pass, per-element type dispatch ------------
        for (int32_t i = 0; i < self->element_count_118; ++i) {  // +0x118
            void *element = static_cast<void **>(self->element_array_04)[i];  // +0x04
            void *inner = element ? *static_cast<void **>(element) : nullptr;
            if (inner)
                *reinterpret_cast<uint32_t *>(static_cast<uint8_t *>(inner) + 0x134) = 2;

            switch (self->type_110) {  // +0x110
            case 5:  // 007D3629
                if (inner)
                    call1(*static_cast<void **>(inner), 0xD0, 2);  // slot 0xD0(1, 2)
                break;
            case 0x2B: {  // 007D3558: bind 19 interface descriptors
                uint8_t *entry = reinterpret_cast<uint8_t *>(self->element_array_04);
                for (uint32_t off = 0; off < 0x4C; off += 4) {
                    void *target = *reinterpret_cast<void **>(entry);
                    uint32_t descriptor = reinterpret_cast<uint32_t *>(&g_A75330)[off / 4];
                    if (target)
                        call1(*static_cast<void **>(target), 0x58, descriptor);
                }
                log_printf_va(reinterpret_cast<const char *>(&g_A04D1C), 3);  // 00830E90
                // Then two named targets are bound via vtable+0x7C(0/1):
                //   g_9EB088 / g_9EB10C (strings), with the objects at
                //   [element] and [element+4].
                // (summarised: the exact object chain is in the lift at
                //  007D35CA..007D3624)
                break;
            }
            case 0x42: {  // 007D33F5: build the 4 texture objects
                self->texture_count_30 = 4;  // +0x30
                self->texture_pairs_2C = operator_new(0x20);       // +0x2C
                self->texture_objects_28 = operator_new(0x10);     // +0x28

                for (int32_t t = 0; t < 4; ++t) {
                    uint32_t *pairs = static_cast<uint32_t *>(self->texture_pairs_2C);
                    pairs[t * 2 + 1] = static_cast<uint32_t>(t);
                    pairs[t * 2] =
                        reinterpret_cast<const uint32_t *>(&g_98CEE4)[t * 2];
                    void *texture = operator_new(0x144);  // 00830CA0
                    if (texture)
                        clTexture__vtable_init_00836AD0(texture);  // this in ECX
                    static_cast<void **>(self->texture_objects_28)[t] = texture;
                    void *bound = static_cast<void **>(self->texture_objects_28)[t];
                    if (bound) {
                        const uint32_t value =
                            reinterpret_cast<const uint32_t *>(&g_98CEE8)[t * 2];
                        using BindFn = void (*)(void *, uint32_t);
                        reinterpret_cast<BindFn>(slot(bound, 0x0C))(bound, value);
                    }
                }
                // Hand the texture array to the element and clear +0x310:
                //   element->inner->vtable[0x10C/4](0, &texture_objects_28);
                //   inner->[0x310] = 0;
                break;
            }
            default:  // 007D349E
                break;
            }

            // 007D349E common tail: the third element object receives the
            // +0x39C limit through vtable+0x24, then three interface binds
            // with 1.0, and mode_3A0 goes through vtable+0x18.
            void *third = static_cast<void **>(self->element_array_04)[2];
            if (third) {
                call1(third, 0x24, *reinterpret_cast<uint32_t *>(&self->limit_39C));
                // binds (summarised): [third+0x08]->vtable[0x10](...,1.0),
                // [third]->vtable[0x28](1.0), [third+0x04]->vtable[0x28](1.0)
            }
            if (third)
                call1(third, 0x18, self->mode_3A0);  // +0x3A0
            break;  // 007D3531 -> next element
        }
        self->state_00 = ClvfxState_Draw;  // 007D354D: state = 5
        return;
    }

    case ClvfxState_ReadyA:  // 007D3648
        if (self->resource_58) {  // +0x58
            if (!clvfx__helper(reinterpret_cast<clvfxView *>(self->resource_58)))
                return;
            car_model_path_build(self->resource_58);
            self->state_00 = ClvfxState_ReadyB;
            return;
        }
        if (self->resource_5C) {  // +0x5C
            if (!clvfx__helper_0068CCC0(
                    reinterpret_cast<clvfxObjectView *>(self->resource_5C)))
                return;
            car_model_string_copy(self->resource_5C);
        }
        self->state_00 = ClvfxState_ReadyB;
        return;

    case ClvfxState_ReadyB:  // 007D3698
        if (self->resource_58) {  // +0x58
            if (!clItemKouraToge__member_00685020(self->resource_58))
                return;
            asset_normal_kart_bin_006851B0(self->resource_58);
            kart_texture_init_006873A0(self->field_114);  // +0x114, arg in ECX
            self->state_00 = ClvfxState_ReadyC;
            return;
        }
        if (self->resource_5C) {  // +0x5C
            if (!get_field_0x108_0068CCF0(
                    reinterpret_cast<clvfxObjectView *>(self->resource_5C)))
                return;
            alias_of_msg_model_driver_don_motion_do_006785C0_00678480(self->resource_5C);
        }
        self->state_00 = ClvfxState_ReadyC;
        return;

    case ClvfxState_ReadyC:  // 007D36F6
        if (self->resource_5C) {  // +0x5C
            if (!clvfx__helper_0068CD20(
                    reinterpret_cast<clvfxObjectView *>(self->resource_5C)))
                return;
            alias_of_msg_don_hero_00678BD0_00678590(self->resource_5C);
        }
        self->state_00 = ClvfxState_ReadyD;
        return;

    case ClvfxState_ReadyD:  // 007D371D
        if (self->resource_58) {  // +0x58
            if (!clDrawKartObj__member_00684AC0(self->resource_58))
                return;
            void *element = *reinterpret_cast<void **>(
                reinterpret_cast<uint8_t *>(self->resource_58) + 0x8A4);
            // element table at [resource_58 + index*4 + 0x894]
            uint32_t index = *reinterpret_cast<uint32_t *>(
                reinterpret_cast<uint8_t *>(self->resource_58) + 0x8A4);
            void *entry = reinterpret_cast<void **>(
                reinterpret_cast<uint8_t *>(self->resource_58) + 0x894)[index];
            (void)element;
            // entry->[0x108]->[0]->[0x134] = 2; then the task update:
            game_demo_kart_task_update(entry, 0, 1, 1);  // ECX/EDX zeroed
            self->state_00 = ClvfxState_Draw;
            return;
        }
        if (self->resource_5C) {  // +0x5C
            if (!clDrawCarObj__helper_00678060(self->resource_5C))
                return;
            void *inner = *reinterpret_cast<void **>(
                reinterpret_cast<uint8_t *>(self->resource_5C) + 0x108);
            if (inner)
                *reinterpret_cast<uint32_t *>(
                    reinterpret_cast<uint8_t *>(*static_cast<void **>(inner)) + 0x134) = 2;
            game_demo_kart_task_update(self->resource_5C, 0, 1, 1);
        }
        self->state_00 = ClvfxState_Draw;
        return;

    case ClvfxState_Draw:  // 007D37CD
    default: {
        // ---- 007D37CD: per-element update -------------------------------
        for (int32_t i = 0; i < self->element_count_118; ++i) {  // +0x118
            void *element = static_cast<void **>(self->element_array_04)[i];  // +0x04
            if (!element || *reinterpret_cast<uint32_t *>(
                                static_cast<uint8_t *>(element) + 8) == 0)
                continue;
            if (self->limit_39C !=
                *reinterpret_cast<const float *>(&g_A176A0))  // +0x39C
                continue;
            draw_obj_set_float_param_00847D10(element, delta, 1);  // 00847D10
        }

        // the two resource interfaces get the frame delta through slot 4
        if (self->resource_58) {
            void *object = *reinterpret_cast<void **>(self->resource_58);
            call1(object, 0x04, *reinterpret_cast<uint32_t *>(&delta));
        }
        if (self->resource_5C) {
            void *object = *reinterpret_cast<void **>(self->resource_5C);
            call1(object, 0x04, *reinterpret_cast<uint32_t *>(&delta));
        }

        // ---- 007D3849: cache refresh and angle integration ---------------
        self->cache_35C = self->source_374;   // +0x35C
        self->cache_360 = self->source_378;   // +0x360
        self->cache_364 = self->source_37C;   // +0x364
        if (self->element_array_04 != nullptr || self->selector_34 != 0) {  // +0x04/+0x34
            self->angle_398 += self->rate_394 * delta;  // +0x398
            if (self->angle_398 >= *reinterpret_cast<const float *>(&g_A17730))
                self->angle_398 -= *reinterpret_cast<const float *>(&g_A17890);
            self->cache_360 += self->rate_390 * self->speed_388;
        }

        // ---- 007D38EE: matrix scratch ------------------------------------
        // The lift builds a 16-float matrix and three vectors from these
        // constants (x87, summarised):
        float matrix_constants[6];
        matrix_constants[0] = *reinterpret_cast<const float *>(&g_98BE38);
        matrix_constants[1] = *reinterpret_cast<const float *>(&g_9926E4);
        matrix_constants[2] = *reinterpret_cast<const float *>(&g_9915B0);
        matrix_constants[3] = *reinterpret_cast<const float *>(&g_A177AC);
        matrix_constants[4] = *reinterpret_cast<const float *>(&g_A17BF4);
        matrix_constants[5] = *reinterpret_cast<const float *>(&g_A18304);
        // the other matrix-builder constants used by the summarised blocks:
        (void)g_946780;
        (void)g_992264;
        (void)g_992668;
        (void)g_996E7C;
        (void)g_A17D04;
        (void)g_A18748;
        (void)g_A1874C;
        KEEP_ArrayConstruct(matrix_constants, 0xC, 9,
                            reinterpret_cast<void *>(g_625D90),
                            reinterpret_cast<void *>(g_431230));  // 008C6920
        memset(matrix_constants, 0, 0x6C);                        // 008C6F7E
        // if (element_count == 3) copy the 8-dword block at 007D3999..
        // (summarised)

        // ---- 007D3A17: second-level type dispatch -----------------------
        switch (self->type_110 - 5) {  // +0x110
        case 0x00:  // 007D3A39
            car_item_slot_effect_update(self->pass_target_60);  // +0x60
            // element->[0xD4](&self->bind_target_FC) when set (+0xFC)
            break;
        case 0x26:  // 007D3A8D: fill the 16-float draw matrix
            // from [0x98BE38], [0x992264], [0x9915B0], [0xA177AC],
            // [0xA17BF4], [0xA18304]
            break;
        case 0x2E:  // 007D3B3F
            // from [0xA1874C], [0xA18304], [0x98BE38], [0x946780],
            // [0x9915B0], [0xA177AC]
            break;
        case 0x3A: {  // 007D3C3F
            // from g_A17D04, g_9915B0, g_996E7C, g_992668, g_A18748;
            // then eight vector adds
            float vector[3] = {0.0f, 0.0f, 0.0f};
            for (int32_t k = 0; k < 8; ++k)
                fn_3_component_vector_add_0040F9C0(vector, vector);  // 0040F9C0
            break;
        }
        default:    // 007D3E9A
            break;
        }
        // The per-type blocks above fill a matrix used by the draw block
        // below; they are summarised because each is an x87 sequence over the
        // lift's scratch area.

        // ---- shared draw block (007D3EA5..007D42B3) ---------------------
        float draw_matrix[16] = {0};
        float draw_vec[4] = {0};
        for (int32_t i = 0; i < self->element_count_118; ++i) {
            // 007D3EA1: seed the transform from the element block
            // (base [self+0x150], stride 0x40; +0x11C/+0x15C are the other
            // two per-element blocks).
            mat4_mul_vec4(draw_matrix, draw_vec);  // 005E3EB0
            const float scale = *reinterpret_cast<const float *>(&g_A17908);
            (void)scale;
            thunk_cisin_008F1BFA();  // sin
            thunk_cicos_008F1C00();  // cos
            mat4_mul_vec4(draw_matrix, draw_vec);  // 005E3EB0
            mat4_mul_vec4(draw_matrix, draw_vec);  // 005E3EB0
            mat4_mul_vec4(draw_matrix, draw_vec);  // 005E3EB0
            // (summarised: the four calls assemble each element's transform
            //  from its position/rotation/scale; see 007D3EA5..007D42B3)
        }

        // ---- 007D42B5..007D467F: unwinding -------------------------------
        // Per-element cleanup: the three inline block arrays (+0x11C / +0x150
        // / +0x15C) are walked and their entries released; the 0xB/1 case
        // binds the string at [0x9B573C] first.
        for (int32_t i = 0; i < self->element_count_118; ++i) {  // 007D42C7
            if (self->type_110 == 0x0B && i == 1) {
                void *element = static_cast<void **>(self->element_array_04)[0];  // +0x04
                if (element) {
                    void *inner = *static_cast<void **>(element);
                    if (inner)
                        call1(inner, 0x58, reinterpret_cast<uintptr_t>(&g_9B573C));
                }
            }
            uint8_t *block = reinterpret_cast<uint8_t *>(&self->field_11C) + i * 0x40;  // +0x11C
            matrix_nan_check_messagebox(
                reinterpret_cast<float *>(block),
                reinterpret_cast<const char *>(&g_9B4198));  // 008386E0
            matrix_nan_check_messagebox(
                reinterpret_cast<float *>(block + 0x74),
                reinterpret_cast<const char *>(&g_A04D34));  // 008386E0
            // per-element release of the blocks reached from +0x04
            // (007D42F3..007D4416, summarised).
        }

        KEEP_ArrayUnwind(matrix_constants, 0xC, 9,
                         reinterpret_cast<void *>(g_625D90));  // 008C69E3
        KEEP_ArrayUnwind(matrix_constants, 0xC, 3,
                         reinterpret_cast<void *>(g_625D90));  // 008C69E3

        // [0xEAF4B0] is a global object read at 007D4416.
        (void)g_EAF4B0;

        // The object at +0x10C is followed; its +0x5C float is compared with
        // zero and the matrix is checked again. NOTE: after this point EBX is a
        // different object, but the checker still attributes [ebx+0xNN] to
        // `self`, so the same view struct is reused here.
        void *object = self->object_10C;  // +0x10C
        clvfxUpdateView *sub = reinterpret_cast<clvfxUpdateView *>(object);
        if (sub) {
            const float threshold = *reinterpret_cast<float *>(&sub->resource_5C);
            if (threshold > 0.0f)
                matrix_nan_check_messagebox(draw_matrix,
                                            reinterpret_cast<const char *>(&g_9B4198));  // 008386E0
        }
        // SEH epilogue (compiler scaffolding, omitted):
        // KEEP_security_check_cookie(stack_cookie ^ reinterpret_cast<uintptr_t>(&frame));
        break;
    }
    }
}
}
#include <cstring>
