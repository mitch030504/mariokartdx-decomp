// clvfx.h - fx batch B14-fx continuation (cont-particles), group `clvfx`
// The clvfx class has no corpus entry; only the offsets the lifts prove are
// modelled here (marked LIKELY).
#pragma once

#include "types.h"

namespace mkdx::fx {

// LIKELY view of the outer object of 0x00684FB0 / 0x0068CCC0: it carries an
// active index and parallel pointer arrays, and the objects in those arrays
// start with a handle pointer at +0x108.
struct clvfxObjectView {
    uint8_t _reserved_000[0x108];  // +0x0..0x108
    void *handle_108;             // +0x108 points to a handle whose first dword is a polymorphic object
};

// LIKELY view of the manager-level fields: active index at +0x8A4 and two
// parallel arrays indexed by it (+0x894 and +0x258). Indexed accesses are not
// this-relative field reads in the lift, so only the base offsets are named.
struct clvfxView : clvfxObjectView {
    uint8_t _reserved_10C[0x14C];  // +0x10C..0x258
    void *array_258;              // +0x258 indexed by index_8A4
    uint8_t _reserved_25C[0x638];  // +0x25C..0x894
    void *array_894;              // +0x894 indexed by index_8A4
    uint8_t _reserved_898[0xC];    // +0x898..0x8A4
    uint32_t index_8A4;           // +0x8A4
};

// A polymorphic guest object: first dword is its vtable.
struct clvfxPolymorphic {
    void *vtable;  // +0x0
};

// 00684FD7 / 00685005: call the object's vtable slot 2 (byte offset +8) and
// return its bool result.
inline bool clvfxCallSlot2(clvfxPolymorphic *object)
{
    using BoolMethod = bool (*)(clvfxPolymorphic *);
    void **vtable = reinterpret_cast<void **>(object->vtable);
    return reinterpret_cast<BoolMethod>(vtable[2])(object);
}

bool clvfx__helper_00684FB0(clvfxView *self);  // 00684FB0
bool clvfx__helper_0068CCC0(clvfxObjectView *self);  // 0068CCC0

// ---------------------------------------------------------------------------
// 007D3300 (clvfx update) reads a different region of the same object than
// clvfxView above: +0x00..+0x3A0. The two views are disjoint in the offsets
// they prove, so both are kept rather than merged. No RTTI reaches the body;
// the field roles are LIKELY and only the offsets are proven.
// ---------------------------------------------------------------------------
struct clvfxUpdateView {
    uint32_t state_00;            // +0x00 state machine value (switch)
    void *element_array_04;      // +0x04 array of element pointers (count at +0x118)
    uint8_t _reserved_08[0x4];    // +0x08..0x0C
    float field_0C;              // +0x0C written as float in the cleanup path
    uint8_t _reserved_10[0x10];   // +0x10..0x20
    float field_20;              // +0x20 written as float in the cleanup path
    uint8_t _reserved_24[0x4];    // +0x24..0x28
    void *texture_objects_28;     // +0x28 array of 4 texture objects
    void *texture_pairs_2C;       // +0x2C array of 4 {texture, index} pairs
    uint32_t texture_count_30;    // +0x30 set to 4 when the arrays are built
    uint32_t selector_34;        // +0x34 checked at the end of the draw block
    uint8_t _reserved_38[0x20];   // +0x38..0x58
    void *resource_58;          // +0x58 stream resource A
    void *resource_5C;          // +0x5C stream resource B
    void *pass_target_60;       // +0x60 address passed to 0064BBF0
    uint8_t _reserved_64[0x98];   // +0x64..0xFC
    void *bind_target_FC;       // +0xFC address passed to a virtual slot
    uint8_t _reserved_100[0xC];   // +0x100..0x10C
    void *object_10C;           // +0x10C object used by the cleanup path
    int32_t type_110;           // +0x110 type selector (second dispatch level)
    uint32_t field_114;         // +0x114 passed to kart_texture_init in ECX
    int32_t element_count_118;  // +0x118 number of elements in element_array_04
    uint32_t field_11C;         // +0x11C base of a per-element block array
    uint8_t _reserved_120[0x30];  // +0x120..0x150
    uint32_t field_150;         // +0x150 base of a per-element block array
    uint8_t _reserved_154[0x8];   // +0x154..0x15C
    uint32_t field_15C;         // +0x15C base of a per-element block array
    uint8_t _reserved_160[0x1FC]; // +0x160..0x35C
    uint32_t cache_35C;         // +0x35C copied from +0x374
    float cache_360;           // +0x360 advanced by the draw block
    uint32_t cache_364;         // +0x364 copied from +0x37C
    uint8_t _reserved_368[0xC];   // +0x368..0x374
    uint32_t source_374;        // +0x374
    uint32_t source_378;        // +0x378
    uint32_t source_37C;        // +0x37C
    float speed_380;           // +0x380
    float speed_384;           // +0x384
    float speed_388;           // +0x388
    float speed_38C;           // +0x38C
    float rate_390;            // +0x390
    float rate_394;            // +0x394
    float angle_398;           // +0x398 accumulated angle
    float limit_39C;           // +0x39C compared with [0xA176A0]
    uint8_t mode_3A0;          // +0x3A0 byte passed to a virtual slot
};

// State machine values switched on at +0x00 by 007D3300.
enum ClvfxState : uint32_t {
    ClvfxState_Validate = 0,  // validate elements, then the type dispatch
    ClvfxState_ReadyA = 1,    // bring up resource_58 / resource_5C
    ClvfxState_ReadyB = 2,
    ClvfxState_ReadyC = 3,
    ClvfxState_ReadyD = 4,
    ClvfxState_Draw = 5,      // per-element update + draw
};

void clvfx__update_007D3300(clvfxUpdateView *self, float delta);  // 007D3300

// Cross-batch externals called by 007D3300, by registered name.
void *operator_new(uint32_t size);                                          // 00830CA0
void clTexture__vtable_init_00836AD0(void *self);                            // 00836AD0 (this in ECX)
void log_printf_va(const char *format, ...);                                 // 00830E90
void fn_3_component_vector_add_0040F9C0(float *out, const float *in);        // 0040F9C0
void mat4_mul_vec4(float *matrix, float *vec);                               // 005E3EB0
void car_item_slot_effect_update(void *target);                              // 0064BBF0
bool clDrawCarObj__helper_00678060(void *object);                            // 00678060
void car_model_string_copy(void *object);                                    // 00678180
void alias_of_msg_model_driver_don_motion_do_006785C0_00678480(void *object);  // 00678480
void alias_of_msg_don_hero_00678BD0_00678590(void *object);                  // 00678590
bool clDrawKartObj__member_00684AC0(void *object);                           // 00684AC0
void car_model_path_build(void *object);                                     // 00684BE0
bool clvfx__helper(clvfxView *self);                                         // 00684FB0 (registry name)
bool clItemKouraToge__member_00685020(void *object);                         // 00685020
void asset_normal_kart_bin_006851B0(void *object);                           // 006851B0
void kart_texture_init_006873A0(uint32_t value);                             // 006873A0 (arg in ECX)
bool get_field_0x108_0068CCF0(clvfxObjectView *self);                        // 0068CCF0
bool clvfx__helper_0068CD20(clvfxObjectView *self);                          // 0068CD20
void game_demo_kart_task_update(void *target, uint32_t a, uint32_t b, uint32_t c);  // 0068D2A0
void matrix_nan_check_messagebox(const float *matrix, const char *message);  // 008386E0
void draw_obj_set_float_param_00847D10(void *object, float value, uint32_t flag);  // 00847D10
void KEEP_security_check_cookie(uintptr_t cookie);                           // 008C68A1
void KEEP_ArrayConstruct(void *dest, uint32_t elemSize, uint32_t count,
                         void *elemCtor, void *elemCtorArg);                  // 008C6920
void KEEP_ArrayUnwind(void *dest, uint32_t elemSize, uint32_t count, void *elemDtor);  // 008C69E3
void thunk_cisin_008F1BFA();                                                 // 008F1BFA
void thunk_cicos_008F1C00();                                                 // 008F1C00

// The batch registry name for 00684FB0 is `clvfx__helper`; the group source
// defines it as clvfx__helper_00684FB0, so call sites use this alias.
inline bool clvfx__helper(clvfxView *self)
{
    return clvfx__helper_00684FB0(self);
}

} // namespace mkdx::fx
