// ---------------------------------------------------------------------------
// ItemTypes.h - shared guest-layout types for the B22-items family.
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// The layouts come from the validated type corpus
// (docs/validation/RE/types/full-1141/mkdx_types.h); field comments keep the
// corpus evidence marks and every member carries its guest byte offset as
// `// +0xNN`, which is what the self-check resolves names through.
//
// Guest objects are polymorphic: the first dword is a vtable pointer and a
// virtual call loads a function pointer from a byte offset in that table.
// The reconstruction keeps that shape instead of inventing C++ virtual
// declarations whose slot order would be a guess: CallVirtual() names the
// byte offset, which is the one fact the lift proves.
// ---------------------------------------------------------------------------
#pragma once

#include <cstdint>

namespace mkdx {

// ---------------------------------------------------------------------------
// Guest object/vtable shape
// ---------------------------------------------------------------------------
struct GuestVTable;

// Any polymorphic guest object: the vtable pointer is the first dword.
struct GuestObject {
    GuestVTable *vtable; // +0x00
};

// A guest vtable seen as an array of dwords (function pointers). 0x200 bytes
// covers every slot this family dispatches to; `slots[off / 4]` is the entry
// at byte offset `off`.
struct GuestVTable {
    void *slots[0x200 / 4]; // +0x00..+0x200
};

// Calls the guest virtual function at byte offset `off` of `self`'s vtable
// with the guest thiscall convention: `self` is the receiver (ECX), the
// remaining arguments are pushed on the stack.
void CallVirtual(void *self, unsigned off);
template <typename A1>
void CallVirtual(void *self, unsigned off, A1 a1);
template <typename A1, typename A2>
void CallVirtual(void *self, unsigned off, A1 a1, A2 a2);
template <typename A1, typename A2, typename A3>
void CallVirtual(void *self, unsigned off, A1 a1, A2 a2, A3 a3);

// Same for a virtual call that returns a value (integer or float).
template <typename R>
R CallVirtualR(void *self, unsigned off);
template <typename R, typename A1>
R CallVirtualR(void *self, unsigned off, A1 a1);
template <typename R, typename A1, typename A2>
R CallVirtualR(void *self, unsigned off, A1 a1, A2 a2);

// ---------------------------------------------------------------------------
// xelib::clTaskBase - the prefix of every item (corpus mkdx_xelib_cl_task_base).
// RTTI xelib::clTaskBase, vtable 0x00A101D0, 7 slots: the item classes are task
// nodes in the xelib task manager's per-type lists.
// ---------------------------------------------------------------------------
struct clTaskBase : GuestObject {
    int32_t task_type;          // +0x04  task-type index (list array index = type * 12)
    int32_t task_state;         // +0x08
    void *task_prev;            // +0x0C  intrusive list prev
    void *task_next;            // +0x10  intrusive list next
    int32_t task_flags;         // +0x14
    uint16_t task_state_flags;  // +0x18
    uint8_t _reserved_001A[0x2]; // +0x1A..0x1C
};

// ---------------------------------------------------------------------------
// clItemBase - the common item object (corpus mkdx_cl_item_base, size 0x1C0).
// RTTI clItemBase, main vtable 0x009DE6F4 (97 slots) plus two secondary
// vtables at +0x1C and +0x20. The corpus records 5 bases
// (xelib::clTaskBase, clHasCollisionGate, xelib::iHasCollision,
// clDrawLayerInterface); only the task prefix has a validated layout here.
// ---------------------------------------------------------------------------
struct clItemBase : clTaskBase {
    void *vtable_secondary_1; // +0x001C
    void *vtable_secondary_2; // +0x0020
    uint32_t field_024; // +0x0024
    uint32_t field_028; // +0x0028
    uint32_t field_02C; // +0x002C
    uint8_t _reserved_0030[0x8]; // +0x0030..0x0038
    uint8_t field_038; // +0x0038
    uint8_t _reserved_0039[0x3]; // +0x0039..0x003C
    float field_03C; // +0x003C
    uint8_t _reserved_0040[0x4]; // +0x0040..0x0044
    uint32_t item_id; // +0x0044
    uint32_t item_id_resolved; // +0x0048
    uint32_t item_param_index; // +0x004C
    uint32_t instance_id; // +0x0050
    uint32_t gate_state; // +0x0054
    uint32_t item_state_58; // +0x0058
    uint32_t item_state_5c; // +0x005C
    uint32_t item_state_60; // +0x0060
    uint32_t active_state; // +0x0064
    void *owner; // +0x0068  the kart/actor that owns this item
    uint32_t item_flags_6c; // +0x006C
    uint32_t item_flags_70; // +0x0070
    uint32_t item_flags_74; // +0x0074
    uint32_t item_flags_78; // +0x0078
    void *effect_instance; // +0x007C
    void *event_handler_1; // +0x0080
    void *event_handler_2; // +0x0084
    void *event_handler_3; // +0x0088
    void *event_handler_4; // +0x008C
    void *resource_ptr; // +0x0090
    float item_vec_94_x; // +0x0094
    float item_vec_94_y; // +0x0098
    float item_vec_94_z; // +0x009C
    float item_vec_a0_x; // +0x00A0
    float item_vec_a0_y; // +0x00A4
    float item_vec_a0_z; // +0x00A8
    float item_vec_ac_x; // +0x00AC
    float item_vec_ac_y; // +0x00B0
    float item_vec_ac_z; // +0x00B4
    float item_vec_b8_x; // +0x00B8
    float item_vec_b8_y; // +0x00BC
    float item_vec_b8_z; // +0x00C0
    float item_vec_c4_x; // +0x00C4
    float item_vec_c4_y; // +0x00C8
    float item_vec_c4_z; // +0x00CC
    float item_vec_d0_x; // +0x00D0
    float item_vec_d0_y; // +0x00D4
    float item_vec_d0_z; // +0x00D8
    uint8_t item_flag_dc; // +0x00DC
    uint8_t item_flag_dd; // +0x00DD
    uint8_t item_flag_de; // +0x00DE
    uint32_t item_flags_df; // +0x00DF  (corpus: one 32-bit field 0xDF..0xE3)
    uint8_t field_E0; // +0x00E0  (overlaps item_flags_df; read as a byte by 0x006E7D50)
    uint8_t _reserved_00E1[0x2]; // +0x00E1..0xE3
    uint8_t item_flag_e3; // +0x00E3
    void *item_effect_handle; // +0x00E4
    uint32_t item_state_e8; // +0x00E8
    uint32_t item_state_ec; // +0x00EC
    void *item_param_ptr; // +0x00F0
    void *item_param_table_ptr; // +0x00F4
    void *item_speed_ptr; // +0x00F8
    void *item_effect_ptr; // +0x00FC
    void *item_resource_100; // +0x0100
    void *item_resource_104; // +0x0104
    uint32_t item_array_108_type; // +0x0108
    void *item_array_108_data; // +0x010C
    uint8_t _reserved_0110[0xC]; // +0x0110..0x011C
    uint32_t item_array_108_size; // +0x011C
    uint32_t item_array_108_capacity; // +0x0120
    uint8_t _reserved_0124[0x4]; // +0x0124..0x0128
    uint32_t item_array_128_type; // +0x0128
    void *item_array_128_data; // +0x012C
    uint8_t _reserved_0130[0xC]; // +0x0130..0x013C
    uint32_t item_array_128_size; // +0x013C
    uint32_t item_array_128_capacity; // +0x0140
    uint8_t _reserved_0144[0x4]; // +0x0144..0x0148
    void *item_subobject_148_vtable; // +0x0148
    uint32_t field_14C; // +0x014C
    uint8_t _reserved_0150[0x2C]; // +0x0150..0x017C
    uint32_t field_17C; // +0x017C
    float timer; // +0x0180
    float field_184; // +0x0184
    float field_188; // +0x0188
    float item_float_18c; // +0x018C
    float item_float_190; // +0x0190
    float item_float_194; // +0x0194
    float item_float_198; // +0x0198
    float item_float_19c; // +0x019C
    float item_float_1a0; // +0x01A0
    uint16_t field_1A4; // +0x01A4
    uint8_t _reserved_01A6[0x2]; // +0x01A6..0x01A8
    float field_1A8; // +0x01A8
    float field_1AC; // +0x01AC
    uint16_t field_1B0; // +0x01B0
    uint8_t field_1B2; // +0x01B2
    uint8_t _reserved_01B3[0x1]; // +0x01B3..0x01B4
    float field_1B4; // +0x01B4
    float field_1B8; // +0x01B8
    uint8_t field_1BC; // +0x01BC
    uint8_t _reserved_01BD[0x3]; // +0x01BD..0x01C0
};

// clItemPowerUp - corpus mkdx_cl_item_power_up: no own fields over clItemBase.
struct clItemPowerUp : clItemBase {};

// clItemPut - corpus mkdx_cl_item_put: the placed/held item state (put_state
// dispatches 0..3) and the position vectors copied at spawn.
struct clItemPut : clItemBase {
    int32_t put_state; // +0x01C0  ctor writes -1; 0x006D9020 dispatches on it
    float cur_pos[3]; // +0x01C4
    float spawn_pos[3]; // +0x01D0
    float vec2[3]; // +0x01DC
    float vec3[3]; // +0x01E8
    float init_value; // +0x01F4
    float owner_value; // +0x01F8
    uint8_t placed_flag; // +0x01FC
    uint8_t _reserved_01FD[0x3]; // +0x01FD..0x0200
};

// clItemRollUp - corpus mkdx_cl_item_roll_up: no own fields over clItemBase.
struct clItemRollUp : clItemBase {};

// clItemCloud - corpus mkdx_cl_item_cloud: no own fields (real chain
// clItemCloud -> clItemObsess -> clItemFrontFloat -> clItemFront -> clItemBase;
// only the item base is mirrored here until a function touches more).
struct clItemCloud : clItemBase {};

// clItemFront - corpus mkdx_cl_item_front: the "held in front" item payload
// (item parameter copy, a ref-counted resource handle, an effect id and a
// std::string-like name at +0x1D4).
struct clItemFront : clItemBase {
    float item_param_x; // +0x01C0
    float item_param_y; // +0x01C4
    int32_t state_marker; // +0x01C8
    void *resource_handle; // +0x01CC
    uint32_t effect_id; // +0x01D0
    void *name_buffer; // +0x01D4
    uint8_t _reserved_01D8[0xC]; // +0x01D8..0x01E4
    uint32_t name_length; // +0x01E4
    uint32_t name_capacity; // +0x01E8
    uint8_t _reserved_01EC[0x4]; // +0x01EC..0x01F0
    int32_t timer_marker; // +0x01F0
};

// clItemFrontFloat - corpus mkdx_cl_item_front_float.
struct clItemFrontFloat : clItemFront {
    float float_value; // +0x01F4
    float field_1F8; // +0x01F8  not in the corpus; written by 0x006D7BE0
    float field_1FC; // +0x01FC  not in the corpus; written by 0x006D7BE0
};

// clItemFrontBack - corpus mkdx_cl_item_front_back: no own fields.
struct clItemFrontBack : clItemFront {};

// clItemBack - corpus mkdx_cl_item_back: no own fields.
struct clItemBack : clItemFront {};

// clItemSwing - corpus mkdx_cl_item_swing.
struct clItemSwing : clItemBase {
    float swing_angle; // +0x01C0
    float swing_timer; // +0x01C4
};

// clItemKoura - corpus mkdx_cl_item_koura (base chain collapsed to the item
// base: clItemFrontBack -> clItemFront -> clItemBase; only the fields below are
// read by this batch).
struct clItemKoura : clItemFrontBack {
    uint32_t variant_id; // +0x01F4
    uint32_t remaining_hits; // +0x01F8
    float roll_angle; // +0x01FC
    uint32_t state; // +0x0200
    uint32_t effect_id; // +0x0204
};

// clItemKouraBomb - corpus mkdx_cl_item_koura_bomb: bomb payload fields on top
// of the shell (the corpus listed them without a base chain; the real base is
// clItemKoura).
struct clItemKouraBomb : clItemKoura {
    uint32_t bomb_state; // +0x0208
    float scale; // +0x020C
    float blast_radius; // +0x0210
    uint32_t variant_id_214; // +0x0214  (corpus name: variant_id)
    uint32_t bounce_count; // +0x0218
    float bounce_vec_x; // +0x021C
    float bounce_vec_y; // +0x0220
    float bounce_vec_z; // +0x0224
};

// clItemPie - corpus mkdx_cl_item_pie (base clItemBack).
struct clItemPie : clItemBack {
    float timer_accum; // +0x01F4
    float elapsed_time; // +0x01F8
    float elapsed_threshold; // +0x01FC
    float duration_limit; // +0x0200
    float duration_divisor; // +0x0204
    float fade_step; // +0x0208
    float timer_rate; // +0x020C
};

// clItemObsess - corpus mkdx_cl_item_obsess (base clItemFrontFloat).
struct clItemObsess : clItemFrontFloat {
    float height_offset; // +0x01F8
    float speed; // +0x01FC
    int32_t state_index; // +0x0200
    void *owner_actor; // +0x0204
    float target_position_x; // +0x0208
    float target_position_y; // +0x020C
    float target_position_z; // +0x0210
    float current_position_x; // +0x0214
    float current_position_y; // +0x0218
    float current_position_z; // +0x021C
    float start_position_x; // +0x0220
    float start_position_y; // +0x0224
    float start_position_z; // +0x0228
    float elapsed_time; // +0x022C
    float duration; // +0x0230
    float default_duration; // +0x0234
    float countdown_timer; // +0x0238
    int32_t int_value_23C; // +0x023C
    uint8_t _reserved_0240[0x4]; // +0x0240..0x0244
    float vec3_244_x; // +0x0244
    float vec3_244_y; // +0x0248
    float vec3_244_z; // +0x024C
    float float_value_250; // +0x0250
    void *actor_data_a; // +0x0254
    void *actor_data_b; // +0x0258
};

// clItemVirus - corpus mkdx_cl_item_virus (base clItemObsess).
struct clItemVirus : clItemObsess {};

// clItemTire - corpus mkdx_cl_item_tire (base clItemFrontFloat).
struct clItemTire : clItemFrontFloat {
    float speed; // +0x01F8
    float lifetime; // +0x01FC
};

// clItemTarai - corpus mkdx_cl_item_tarai (base clItemFront).
struct clItemTarai : clItemFront {
    uint32_t m_reserved_1F4; // +0x01F4
    float m_vec1_x; // +0x01F8
    float m_vec1_y; // +0x01FC
    float m_vec1_z; // +0x0200
    float m_vec2_x; // +0x0204
    float m_timer; // +0x0208
    float m_vec2_z; // +0x020C
    float m_vec3_x; // +0x0210
    float m_vec3_y; // +0x0214
    float m_vec3_z; // +0x0218
    float m_scalar_21C; // +0x021C
    float m_state_param; // +0x0220
    uint32_t m_state_counter; // +0x0224
    void *m_pTarget; // +0x0228
    float m_offset_x; // +0x022C
    float m_offset_y; // +0x0230
    float m_offset_z; // +0x0234
    float m_direction_x; // +0x0238
    float m_direction_y; // +0x023C
    float m_direction_z; // +0x0240
};

// clItemHandle - corpus mkdx_cl_item_handle. The corpus did not prove an item
// base here (reserved 0x00..0x1C), so the layout starts with the reserved
// prefix and the fields the lift touches.
struct clItemHandle {
    void *vtable; // +0x0000  (corpus had 0x00..0x1C reserved; the lift stores a vtable here)
    uint8_t _reserved_0004[0x18]; // +0x0004..0x001C
    uint32_t field_01C; // +0x001C
    uint32_t field_020; // +0x0020
    uint8_t _reserved_0024[0x3C]; // +0x0024..0x0060
    uint32_t field_060; // +0x0060
    uint8_t _reserved_0064[0x60]; // +0x0064..0x00C4
    float field_0C4; // +0x00C4
    uint8_t _reserved_00C8[0x40]; // +0x00C8..0x0108
    uint32_t field_108; // +0x0108
    uint8_t _reserved_010C[0xC4]; // +0x010C..0x01D0
    uint32_t field_1D0; // +0x01D0
    uint8_t _reserved_01D4[0x20]; // +0x01D4..0x01F4
    float timer; // +0x01F4
    float source_value; // +0x01F8
    float default_limit; // +0x01FC
};

// ---------------------------------------------------------------------------
// Guest helpers referenced by several item groups
// ---------------------------------------------------------------------------
// 0x0076A420 - CHandle constructor/initialiser (installs vtable 0x009B3700);
// called on a sub-object with (id, -1).
void *CHandleInit(void *handle, int id, int arg);

// 0x006D62E0 (group clItemBananaGld): effect spawn helper. Non-standard ABI:
// ECX = 0, EAX = effect id, stack arguments (item, name, 0). Returns the
// effect object.
void *ItemEffectSpawn(int effectId, void *item, const char *name, int arg);

// 0x00943480 - heap release import pointer (operator delete).
extern void (*g_operatorDelete)(void *); // 0x00943480

// Live allocated-block counter: incremented by constructors, decremented by
// the deleting destructors before the block is freed.
extern int32_t g_liveBlockCount; // 0x00EAF02C

} // namespace mkdx
