// ---------------------------------------------------------------------------
// clMakeCarBase.h - clMakeCarBase (RTTI clMakeCarBase, vtable 0x009BE504,
// 75 slots, base xelib::clTaskBase) and the kart-object prefix shared by the
// B21-race kart family.
//
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Layout : the type corpus (docs/validation/RE/types/full-1141/mkdx_types.h,
//          section "clMakeCarBase - CONFIRMED"), same member names, same
//          CONFIRMED offsets. Own fields start at +0x1C. The parent model's
//          xelib::clTaskBase in race_common.h is larger than the corpus's true
//          0x1C-byte task node, so the +0x1C..+0x38 names overlap there; only
//          the corpus offsets are authoritative in this header.
//
// Layout comments (+0xNN) are byte offsets in the guest object.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/race/race_common.h"

namespace mkdx {

struct clMakeCarBase : xelib::clTaskBase {
public:
    // --- reconstructed methods (src/race/clMakeCarBase.cpp) ----------------
    uint32_t GetField2CC();                       // 0x0065E8E0
    void *EnableConditionFlag();                 // 0x0065CE40
    void *GetIndex320TableA();                   // 0x0065EFB0
    void *GetIndex320TableB();                   // 0x0065EFC0
    clMakeCarBase *OwnerFromSubobject1C();       // 0x006D66A0
    virtual clMakeCarBase *Destroy(bool deleteThis); // 0x0064DEC0 (deleting dtor, vtable slot 0)
    bool State24Is2EOr4F(clMakeCarBase *self);  // 0x0065E330 (guest this in EAX)
    bool State24Is2F(clMakeCarBase *self);       // 0x0065E350 (guest this in EAX)
    void SetTwoBits(uint32_t unused);             // 0x006581A0 (ret 4, guest this in ESI)
    void RefreshVec3();                          // 0x00655EA0 (guest this in ESI)
    void CallSlot40();                           // 0x0065B840
    bool CheckAudioState();                      // 0x00668610 (guest this in ESI)
    void ForwardFloatToSlots(float value);        // 0x00656080 (ret 4)
    bool CheckB0BCB4();                          // 0x006CF520
    float GetFloatFromF0();                      // 0x006D5820
    void SyncFromGlobal();                       // 0x00648B70 (guest this in ESI)
    bool IsSlotFree();                           // 0x0066C380 (guest this in EAX, used in ECX)
    void UpdateSlotFromIndex();                  // 0x00689E30 (guest this in EAX)
    void ForwardFloatToSlot1(float value);        // 0x0065DF70 (ret 4, guest this in ESI)
    bool HasSlotBits();                          // 0x00664220
    void ApplyIndexedValue(uint32_t index, float value); // 0x0076B750 (ret 4)
    void *ReleaseSelfToDemo();                   // 0x00660180 (guest this in ESI)
    void ResetTransformFloats();                  // 0x00881BB0 (guest this in ESI)
    float GetScaledValue();                      // 0x006D57B0
    void StoreSubValue(float value);             // 0x00676BF0 (ret 4, guest this in EAX)
    int32_t GetStateFromFloats();                // 0x006581F0
    void CallSlot42(uint32_t code);               // shared body of 0x0065D070/D080/D090
    void CallSlot42CaseA();                     // 0x0065D070
    void CallSlot42CaseB();                     // 0x0065D080
    void CallSlot42CaseC();                     // 0x0065D090
    void CallSubObjects(clMakeCarBase *other);    // 0x0066F300
    void DispatchMaskedValue(float divisor, uint32_t b, float value); // 0x00658070 (ret 0xC)
    void NotifyDamageState(uint32_t state, float value); // 0x00662D90 (ret 8)

    // --- layout (type corpus, CONFIRMED offsets) ---------------------------
    uint32_t m_vtable_collision_gate; // +0x001C CONFIRMED clHasCollisionGate subobject vtable 0x009BE634; RTTI vtable 10217012 at offset 28, 5 slots
    uint32_t m_vtable_has_collision; // +0x0020 CONFIRMED xelib::iHasCollision subobject vtable 0x009BE64C; RTTI vtable 10217036 at offset 32, 1 slot
    uint32_t field_24; // +0x0024 CONFIRMED 4-byte field: runtime census 6 instances, 4B reads 389x and one init write.
    uint32_t field_28; // +0x0028 CONFIRMED 4-byte hot field: runtime census 4B reads 14,619x.
    uint32_t field_2C; // +0x002C CONFIRMED 4-byte hot field: runtime census 4B reads 14,226x.
    uint32_t field_30; // +0x0030 CONFIRMED 4-byte field: runtime census 4B reads 393x.
    uint32_t field_34; // +0x0034 CONFIRMED 4-byte field: runtime census one init write, no read on the route.
    uint8_t field_38; // +0x0038 CONFIRMED byte flag: runtime census 1B reads 14,225x and 1B writes 5,915x.
    uint8_t _reserved_39[0x3]; // +0x0039 +0x39..0x3C never accessed in the census.
    uint32_t field_3C; // +0x003C CONFIRMED 4-byte field: runtime census 4B reads 77x.
    uint32_t field_40; // +0x0040 CONFIRMED 4-byte field: runtime census 4B reads 79x; last member before m_pos_x.
    float m_pos_x; // +0x0044 CONFIRMED
    float m_pos_y; // +0x0048 CONFIRMED
    float m_quat_x; // +0x004C CONFIRMED
    float m_quat_y; // +0x0050 CONFIRMED
    float m_quat_z; // +0x0054 CONFIRMED
    float m_quat_w; // +0x0058 CONFIRMED
    float m_floats_05C[0xE]; // +0x005C CONFIRMED 14 consecutive float elements initialized in clMakeCarBase ctor 0x0064BD30
    float m_scale; // +0x0094 CONFIRMED
    uint32_t m_ptr_90; // +0x0090 alias: effect handle stored by 0x0066A4A0 (before m_scale)
    uint16_t m_state_flags; // +0x0098 CONFIRMED
    uint8_t m_state_flags_hi; // +0x009A CONFIRMED
    uint8_t _reserved_009B[0x1]; // +0x009B..0x009C
    uint32_t m_counter_9c; // +0x009C CONFIRMED
    uint32_t m_counter_a0; // +0x00A0 CONFIRMED
    float m_timer_a4; // +0x00A4 CONFIRMED
    float m_timer_a8; // +0x00A8 CONFIRMED
    uint32_t m_lap_limit; // +0x00AC CONFIRMED initialised to 0x3E7 (999)
    uint32_t m_counter_b0; // +0x00B0 CONFIRMED
    uint32_t m_dwords_0B4[9]; // +0x00B4 CONFIRMED 9 consecutive uint32_t elements initialized in clMakeCarBase ctor 0x0064BD30
    uint32_t m_ptr_d0; // +0x00D0 alias of m_dwords_0B4[7] (pointer used by 0x00666AB0)
    uint32_t m_value_c4; // +0x00C4 alias of m_dwords_0B4[4] (read by 0x006CF450)
    uint32_t m_value_d4; // +0x00D4 alias of m_dwords_0B4[8] (divisor in 0x006581A0)
    uint32_t m_value_bc; // +0x00BC alias of m_dwords_0B4[2] (read by 0x006CF520)
    uint32_t m_ptr_68; // +0x0068 alias of m_floats_05C[3] (pointer read by 0x006D5820)
    uint8_t m_b_51; // +0x0051 alias: byte 1 of m_quat_y (written by 0x0076B750)
    float m_f868; // +0x0868 alias of m_floats_864[1] (compared by 0x006581F0)
    float m_f86C; // +0x086C alias of m_floats_864[2] (compared by 0x006581F0)
    uint8_t m_b_46D; // +0x046D alias: high byte of m_flags_46c (tested by 0x00662D90)
    uint32_t m_ptr_cc; // +0x00CC alias of m_dwords_0B4[6] (pointer released by 0x00655EA0)
    uint32_t m_ptr_d8; // +0x00D8 CONFIRMED
    uint32_t m_index_dc; // +0x00DC CONFIRMED initialised to -1
    float m_float_dc; // +0x00DC alias of m_index_dc (float accumulator in 0x0066E010)
    uint32_t m_index_e0; // +0x00E0 CONFIRMED initialised to -1
    uint8_t m_flag_e4; // +0x00E4 CONFIRMED
    uint8_t _reserved_00E5[0x3]; // +0x00E5..0x00E8
    uint32_t m_ptr_e8; // +0x00E8 CONFIRMED
    uint32_t m_flag_array; // +0x00EC CONFIRMED bitmask array base; indexed by (15 % m_flag_array_count) in dtor 0x0064DF4F
    uint32_t m_flag_array_count; // +0x00F0 CONFIRMED divisor for the flag-array index; ctor stores 0x20
    uint32_t field_0F4; // +0x00F4 CONFIRMED lifted wr32 in L_0064DF00
    uint32_t m_ptr_f8; // +0x00F8 CONFIRMED owned heap object, released in dtor 0x0064E060..0x0064E0A0
    uint32_t m_counter_fc; // +0x00FC CONFIRMED
    uint32_t m_counter_100; // +0x0100 CONFIRMED
    float m_matrix_104[0x10]; // +0x0104 CONFIRMED 16 consecutive floats zeroed by ctor (0x104..0x140)
    uint32_t m_ptr_114; // +0x0114 alias of m_matrix_104[4] (anchor table pointer read/indexed by 0x0067C350 and 0x0067BDD0)
    uint32_t m_index_124; // +0x0124 alias of m_matrix_104[8] (fallback anchor index in 0x0067C350/0x0067BDD0)
    uint32_t m_index_128; // +0x0128 alias of m_matrix_104[9] (alternate anchor index selected by m_index_12C == 1)
    uint32_t m_index_12C; // +0x012C alias of m_matrix_104[10] (anchor index selector)
    float m_matrix_144[0x10]; // +0x0144 CONFIRMED 16 consecutive floats zeroed by ctor (0x144..0x180)
    uint32_t m_dwords_184[5]; // +0x0184 CONFIRMED 5 consecutive uint32_t elements initialized in clMakeCarBase ctor 0x0064BD30
    uint32_t m_dwords_198[0x13]; // +0x0198 CONFIRMED first of four interleaved 19-dword planes tiling 0x198..0x2C8. Ctor L_0064BD30 at 0x0064CC30 sets eax=this+0x1E4 and runs 19 iterations writing [eax-0x4C], [eax], [eax+0x4C], [eax+0x98] (plane stride 0x4C) before eax+=4; dtor L_0064DF00 at 0x0064DC18 re-initialises the same planes with 0xFFFFFFFF.
    uint32_t m_anchor_1A8; // +0x01A8 alias of m_dwords_198[4] (first dword of the 5-dword anchor copied by 0x0067C350)
    uint32_t m_anchor_1AC; // +0x01AC alias of m_dwords_198[5]
    uint32_t m_anchor_1B0; // +0x01B0 alias of m_dwords_198[6]
    uint32_t m_anchor_1B4; // +0x01B4 alias of m_dwords_198[7]
    uint32_t m_anchor_1B8; // +0x01B8 alias of m_dwords_198[8]
    uint8_t m_flag_1BC; // +0x01BC alias: low byte of m_dwords_198[9]; set to 1 after an anchor copy, tested by 0x0067BDD0
    uint32_t m_state_1C0; // +0x01C0 alias of m_dwords_198[10] (state checked by 0x0067BDD0 against 9 and 0xB)
    uint32_t m_dwords_1E4[0x13]; // +0x01E4 CONFIRMED second of the four 19-dword planes (see m_dwords_198); written [eax] in the same loop and cleared to -1 by the dtor.
    uint32_t m_ptr_228; // +0x0228 alias of m_dwords_1E4[17] (pointer indexed through a byte table by 0x00689D20)
    uint32_t m_dwords_230[0x13]; // +0x0230 CONFIRMED third of the four 19-dword planes (see m_dwords_198); written [eax+0x4C] in the same loop.
    uint32_t m_dwords_27C[0x13]; // +0x027C CONFIRMED fourth of the four 19-dword planes (see m_dwords_198); written [eax+0x98] in the same loop; ends exactly at m_counter_2c8.
    uint32_t m_counter_2c8; // +0x02C8 CONFIRMED
    uint32_t m_counter_2cc; // +0x02CC CONFIRMED
    uint8_t m_flag_2d0; // +0x02D0 CONFIRMED
    uint8_t _reserved_02D1[0x3]; // +0x02D1..0x02D4
    float m_timer_2d4; // +0x02D4 CONFIRMED
    float m_timer_2d8; // +0x02D8 CONFIRMED
    uint32_t m_counter_2dc; // +0x02DC CONFIRMED
    uint32_t field_2E0; // +0x02E0 CONFIRMED 4-byte hot field: runtime census 4B reads 35,430x (6 instances).
    uint8_t _reserved_2E4[0x3C]; // +0x02E4 +0x2E4..0x320 never accessed in the census.
    uint32_t m_index_320; // +0x0320 CONFIRMED initialised to -1
    uint32_t m_index_324; // +0x0324 CONFIRMED initialised to -1
    uint32_t m_ptr_328; // +0x0328 CONFIRMED
    float m_float_32c; // +0x032C CONFIRMED
    float m_float_330; // +0x0330 CONFIRMED
    uint32_t m_u32_334; // +0x0334 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint32_t m_ptr_338; // +0x0338 CONFIRMED
    uint32_t m_ptr_33c; // +0x033C CONFIRMED
    uint8_t m_flag_340; // +0x0340 CONFIRMED tested by vtable slot 17 (0x006560C0) as an enable gate
    uint8_t _reserved_0341[0x3]; // +0x0341..0x0344
    uint32_t m_config_344; // +0x0344 CONFIRMED copied from ctor stack arg [ebp+0x10]
    uint8_t m_config_348; // +0x0348 CONFIRMED copied from ctor stack arg [ebp+0x14]
    uint8_t _reserved_0349[0x3]; // +0x0349..0x034C
    uint32_t m_counter_34c; // +0x034C CONFIRMED
    uint32_t m_counter_350; // +0x0350 CONFIRMED
    float m_float_354; // +0x0354 CONFIRMED
    float m_float_358; // +0x0358 CONFIRMED
    float m_float_35c; // +0x035C CONFIRMED
    float m_floats_360[0xA]; // +0x0360 CONFIRMED 10 consecutive float elements initialized in clMakeCarBase ctor 0x0064BD30
    uint32_t m_v36C; // +0x036C alias of m_floats_360[3]
    uint32_t m_v370; // +0x0370 alias of m_floats_360[4]
    uint32_t m_v374; // +0x0374 alias of m_floats_360[5]
    uint32_t m_v378; // +0x0378 alias of m_floats_360[6]
    uint32_t m_v37C; // +0x037C alias of m_floats_360[7]
    uint32_t m_v380; // +0x0380 alias of m_floats_360[8]
    uint32_t m_count_388; // +0x0388 CONFIRMED initialised to 6
    uint32_t m_count_38c; // +0x038C CONFIRMED initialised to 0x16 (22)
    uint32_t m_u32_390; // +0x0390 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint8_t m_flag_394; // +0x0394 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint8_t _reserved_0395[0x3]; // +0x0395..0x0398
    uint32_t m_dwords_398[5]; // +0x0398 CONFIRMED 5 consecutive uint32_t elements initialized in clMakeCarBase ctor 0x0064BD30
    float m_floats_3AC[0xD]; // +0x03AC CONFIRMED 13 consecutive float elements initialized in clMakeCarBase ctor 0x0064BD30
    uint8_t m_flag_3E0; // +0x03E0 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint8_t _reserved_03E1[0x7]; // +0x03E1..0x03E8
    uint32_t m_u32_3E8; // +0x03E8 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint32_t m_u32_3EC; // +0x03EC CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint8_t m_flag_3F0; // +0x03F0 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint8_t _reserved_03F1[0x3]; // +0x03F1..0x03F4
    float m_view_3f4; // +0x03F4 CONFIRMED loaded from global 0x00946784
    float m_view_3f8; // +0x03F8 CONFIRMED
    float m_view_3fc; // +0x03FC CONFIRMED loaded from global 0x00996C30
    float m_view_400; // +0x0400 CONFIRMED
    float m_view_404; // +0x0404 CONFIRMED
    float m_view_408; // +0x0408 CONFIRMED
    float m_view_40c; // +0x040C CONFIRMED set to 1.0
    float m_view_410; // +0x0410 CONFIRMED set to 1.0
    float m_f32_414; // +0x0414 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    float m_f32_418; // +0x0418 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint32_t m_u32_41C; // +0x041C CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint8_t m_flag_420; // +0x0420 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint8_t _reserved_0421[0x3]; // +0x0421..0x0424
    float m_f32_424; // +0x0424 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    float m_f32_428; // +0x0428 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint8_t m_flag_42C; // +0x042C CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint8_t _reserved_042D[0x3]; // +0x042D..0x0430
    float m_f32_430; // +0x0430 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint8_t m_flag_434; // +0x0434 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint8_t _reserved_0435[0x3]; // +0x0435..0x0438
    float m_floats_438[9]; // +0x0438 CONFIRMED 9 consecutive float elements initialized in clMakeCarBase ctor 0x0064BD30
    uint32_t unk_45c; // +0x045C CONFIRMED
    float m_f32_460; // +0x0460 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint16_t m_flags_464; // +0x0464 CONFIRMED initialised to 0x100
    uint8_t _reserved_0466[0x2]; // +0x0466..0x0468
    float m_f32_468; // +0x0468 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint16_t m_flags_46c; // +0x046C CONFIRMED
    uint8_t _reserved_046E[0x2]; // +0x046E..0x0470
    float m_f32_470; // +0x0470 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    float m_f32_474; // +0x0474 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    float m_f32_478; // +0x0478 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint32_t m_u32_47C; // +0x047C CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint32_t m_condition_handle; // +0x0480 CONFIRMED heap object built at 0x0064DDE8, released in dtor
    uint32_t m_handle_484; // +0x0484 CONFIRMED released via vtable slot +0x18 in dtor
    uint32_t m_handle_488; // +0x0488 CONFIRMED released via vtable slot +0x18 in dtor
    uint32_t m_counter_48c; // +0x048C CONFIRMED
    uint32_t m_capacity_490; // +0x0490 CONFIRMED initialised to 0x20
    uint32_t m_capacity_494; // +0x0494 CONFIRMED initialised to 0x20
    float m_matrix_498[0x10]; // +0x0498 CONFIRMED 4x4 identity: 1.0 at 0x498/0x4AC/0x4C0/0x4D4
    float m_matrix_4d8[0x10]; // +0x04D8 CONFIRMED 4x4 identity: 1.0 at 0x4D8/0x4EC/0x500/0x514
    float m_gear_ratio_518; // +0x0518 CONFIRMED set to 1.0; reciprocal used by vtable slot 17 (0x006560C0)
    float m_floats_51C[4]; // +0x051C CONFIRMED 4 consecutive float elements initialized in clMakeCarBase ctor 0x0064BD30
    float m_gear_ratio_52c; // +0x052C CONFIRMED set to 1.0; reciprocal used by 0x006560C0
    float m_floats_530[4]; // +0x0530 CONFIRMED 4 consecutive float elements initialized in clMakeCarBase ctor 0x0064BD30
    float m_gear_ratio_540; // +0x0540 CONFIRMED set to 1.0; reciprocal used by 0x006560C0
    float m_floats_544[5]; // +0x0544 CONFIRMED 5 consecutive float elements initialized in clMakeCarBase ctor 0x0064BD30
    uint32_t m_flags_558; // +0x0558 CONFIRMED bit 0 tested by 0x006560C0
    float m_floats_55C[0x59]; // +0x055C CONFIRMED 89 consecutive float elements initialized in clMakeCarBase ctor 0x0064BD30
    float m_f5A8; // +0x05A8 alias of m_floats_55C[0x13] (x87 multiply operand in 0x0064EA30)
    float m_ratio_6c0; // +0x06C0 CONFIRMED set to 1.0; compared against 1.0 in 0x006560C0
    float m_ratio_6c4; // +0x06C4 CONFIRMED
    float m_ratio_6c8; // +0x06C8 CONFIRMED
    float m_floats_6CC[0x23]; // +0x06CC CONFIRMED 35 consecutive float elements initialized in clMakeCarBase ctor 0x0064BD30
    uint32_t m_ptr_758; // +0x0758 CONFIRMED
    uint8_t _reserved_075C[0x4]; // +0x075C..0x0760
    uint32_t field_760; // +0x0760 CONFIRMED lifted rd32 in L_0066F320
    uint32_t field_764; // +0x0764 CONFIRMED lifted rd32 in L_0066F320
    uint32_t field_768; // +0x0768 CONFIRMED lifted rd32 in L_0066F320
    uint8_t _reserved_076C[0xC]; // +0x076C..0x0778
    uint32_t field_778; // +0x0778 CONFIRMED lifted rd32 in L_0066F320
    uint32_t field_77C; // +0x077C CONFIRMED lifted rd32 in L_0066F320
    uint32_t field_780; // +0x0780 CONFIRMED lifted rd32 in L_0066F320
    uint8_t _reserved_0784[0x8]; // +0x0784..0x078C
    uint32_t field_78C; // +0x078C CONFIRMED lifted wr32 in L_0066F320
    uint8_t _reserved_0790[0x6C]; // +0x0790..0x07FC
    uint32_t field_7FC; // +0x07FC CONFIRMED lifted wr32 in L_0066F320
    uint32_t field_800; // +0x0800 CONFIRMED lifted wr32 in L_0066F320
    uint32_t field_804; // +0x0804 CONFIRMED lifted wr32 in L_0066F320
    uint32_t m_ptr_808; // +0x0808 CONFIRMED
    uint32_t m_index_80c; // +0x080C CONFIRMED initialised to -1
    uint32_t m_u32_810; // +0x0810 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint32_t m_u32_814; // +0x0814 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    float m_floats_818[7]; // +0x0818 CONFIRMED 7 consecutive float elements initialized in clMakeCarBase ctor 0x0064BD30
    uint32_t m_dwords_834[4]; // +0x0834 CONFIRMED 4 consecutive uint32_t elements initialized in clMakeCarBase ctor 0x0064BD30
    uint32_t m_ptr_844; // +0x0844 CONFIRMED
    uint32_t m_audio_handle; // +0x0848 CONFIRMED refcounted object released via vtable slots +0x0C and +0x00
    uint32_t m_audio_count; // +0x084C CONFIRMED initialised to 0x50
    uint32_t m_u32_850; // +0x0850 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint32_t m_u32_854; // +0x0854 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint32_t m_u32_858; // +0x0858 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint32_t m_effect_handle; // +0x085C CONFIRMED released via 0x00660120 in dtor
    float m_float_860; // +0x0860 CONFIRMED set to 1.0
    float m_floats_864[4]; // +0x0864 CONFIRMED 4 consecutive float elements initialized in clMakeCarBase ctor 0x0064BD30
    uint8_t m_flag_874; // +0x0874 CONFIRMED temporarily set/cleared around the 0x006560C0 state copy
    uint8_t _reserved_0875[0x3]; // +0x0875..0x0878
    uint32_t m_count_878; // +0x0878 CONFIRMED initialised to 9
    uint16_t m_flags_87c; // +0x087C CONFIRMED initialised to 1
    uint8_t _reserved_087E[0x2]; // +0x087E..0x0880
    float m_floats_880[4]; // +0x0880 CONFIRMED 4 consecutive float elements initialized in clMakeCarBase ctor 0x0064BD30
    uint32_t m_ptr_890; // +0x0890 CONFIRMED heap object released in ~clMakeCarBase
    uint32_t m_ptr_894; // +0x0894 CONFIRMED released via 0x00660180 in ~clMakeCarBase
    uint32_t m_ptr_898; // +0x0898 CONFIRMED released via 0x006601D0 in ~clMakeCarBase
    uint32_t m_ptr_89c; // +0x089C CONFIRMED heap object released in ~clMakeCarBase
    uint32_t m_u32_8A0; // +0x08A0 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    float m_floats_8A4[0xB]; // +0x08A4 CONFIRMED 11 consecutive float elements initialized in clMakeCarBase ctor 0x0064BD30
    uint32_t m_index_8A4; // +0x08A4 alias of m_floats_8A4[0] (index read by 0x00689D20)
    uint32_t m_dwords_8D0[4]; // +0x08D0 CONFIRMED 4 consecutive uint32_t elements initialized in clMakeCarBase ctor 0x0064BD30
    float m_floats_8E0[0x40]; // +0x08E0 CONFIRMED 64 consecutive float elements initialized in clMakeCarBase ctor 0x0064BD30
    uint32_t m_u32_9E0; // +0x09E0 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint32_t m_counter_9e4; // +0x09E4 CONFIRMED
    uint32_t m_counter_9e8; // +0x09E8 CONFIRMED
    float m_value_9ec; // +0x09EC CONFIRMED seeded from global 0x00A8CFE4
    uint8_t m_flag_9f0; // +0x09F0 CONFIRMED
    uint8_t _reserved_09F1[0x3]; // +0x09F1..0x09F4
    float m_value_9f4; // +0x09F4 CONFIRMED
    float m_value_9f8; // +0x09F8 CONFIRMED
    uint8_t _reserved_09FC[0xAC]; // +0x09FC..0x0AA8
    uint32_t m_counter_aa8; // +0x0AA8 CONFIRMED
    uint32_t m_counter_aac; // +0x0AAC CONFIRMED
    float m_floats_AB0[4]; // +0x0AB0 CONFIRMED 4 consecutive float elements initialized in clMakeCarBase ctor 0x0064BD30
    uint32_t m_u32_AC0; // +0x0AC0 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    float m_floats_AC4[0xA]; // +0x0AC4 CONFIRMED 10 consecutive float elements initialized in clMakeCarBase ctor 0x0064BD30
    uint16_t m_u16_AEC; // +0x0AEC CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint8_t m_flag_AEE; // +0x0AEE CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint8_t _reserved_0AEF[0x1]; // +0x0AEF..0x0AF0
    float m_f32_AF0; // +0x0AF0 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    float m_f32_AF4; // +0x0AF4 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    float m_f32_AF8; // +0x0AF8 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint32_t m_ptr_afc; // +0x0AFC CONFIRMED owned heap object released in dtor
    uint32_t unk_b00; // +0x0B00 CONFIRMED
    uint32_t unk_b04; // +0x0B04 CONFIRMED
    uint32_t m_sub_vtable; // +0x0B08 CONFIRMED embedded sub-object vtable 0x009B3B00
    uint32_t m_u32_B0C; // +0x0B0C CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint32_t m_u32_B10; // +0x0B10 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint32_t m_sub_fn_b14; // +0x0B14 CONFIRMED constant 0x00876500 stored by ctor; callback-shaped
    uint8_t m_sub_flag_b18; // +0x0B18 CONFIRMED
    uint8_t _reserved_0B19[0x3]; // +0x0B19..0x0B1C
    uint32_t m_sub_ptr_b1c; // +0x0B1C CONFIRMED constant 0x009B3708 stored by ctor
    uint32_t m_u32_B20; // +0x0B20 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint32_t m_u32_B24; // +0x0B24 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint32_t m_sub_fn_b28; // +0x0B28 CONFIRMED constant 0x00876500 stored by ctor; callback-shaped
    uint8_t m_sub_flag_b2c; // +0x0B2C CONFIRMED
    uint8_t _reserved_0B2D[0x3]; // +0x0B2D..0x0B30
    uint8_t m_sub_flag_b30; // +0x0B30 CONFIRMED
    uint8_t _reserved_0B31[0x3]; // +0x0B31..0x0B34
    uint32_t m_u32_B34; // +0x0B34 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint32_t unk_b38; // +0x0B38 CONFIRMED
    uint32_t m_dwords_B3C[4]; // +0x0B3C CONFIRMED 4 consecutive uint32_t elements initialized in clMakeCarBase ctor 0x0064BD30
    uint8_t m_flag_B4C; // +0x0B4C CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint8_t _reserved_0B4D[0x3]; // +0x0B4D..0x0B50
    uint32_t m_dwords_B50[4]; // +0x0B50 CONFIRMED 4 consecutive uint32_t elements initialized in clMakeCarBase ctor 0x0064BD30
    uint8_t m_flag_B60; // +0x0B60 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint8_t _reserved_0B61[0x3]; // +0x0B61..0x0B64
    uint8_t unk_b64; // +0x0B64 CONFIRMED
    uint8_t _reserved_0B65[0x3]; // +0x0B65..0x0B68
    uint32_t m_u32_B68; // +0x0B68 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint32_t unk_b6c; // +0x0B6C CONFIRMED
    uint32_t m_u32_B70; // +0x0B70 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint32_t m_u32_B74; // +0x0B74 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint32_t m_u32_B78; // +0x0B78 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint8_t m_flag_B7C; // +0x0B7C CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint8_t _reserved_0B7D[0x3]; // +0x0B7D..0x0B80
    float m_floats_B80[0x10]; // +0x0B80 CONFIRMED 16 consecutive float elements initialized in clMakeCarBase ctor 0x0064BD30
    uint32_t m_u32_BC0; // +0x0BC0 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    float m_floats_BC4[8]; // +0x0BC4 CONFIRMED 8 consecutive float elements initialized in clMakeCarBase ctor 0x0064BD30
    float m_fBDC; // +0x0BDC alias of m_floats_BC4[6] (x87 multiply operand in 0x0064EA30)
    uint32_t m_u32_BE4; // +0x0BE4 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint32_t m_ptr_be8; // +0x0BE8 CONFIRMED result of the 0x20-byte allocation at 0x0064CFE6
    uint32_t m_ptr_bec; // +0x0BEC CONFIRMED result of the 0x20-byte allocation at 0x0064D0D2
    uint8_t m_flag_BF0; // +0x0BF0 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint8_t _reserved_0BF1[0x3]; // +0x0BF1..0x0BF4
    uint32_t m_u32_BF4; // +0x0BF4 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint32_t m_u32_BF8; // +0x0BF8 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    float m_f32_BFC; // +0x0BFC CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    float m_f32_C00; // +0x0C00 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint32_t m_u32_C04; // +0x0C04 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint32_t m_u32_C08; // +0x0C08 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    float m_f32_C0C; // +0x0C0C CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint32_t m_u32_C10; // +0x0C10 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    float m_f32_C14; // +0x0C14 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    float m_f32_C18; // +0x0C18 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint32_t m_u32_C1C; // +0x0C1C CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint16_t unk_c20; // +0x0C20 CONFIRMED
    uint8_t m_b_c20; // +0x0C20 alias: low byte of unk_c20 (tested by 0x006632D0)
    uint8_t m_b_c21; // +0x0C21 alias: high byte of unk_c20 (tested by 0x006668D0)
    uint16_t unk_c22; // +0x0C22 CONFIRMED
    uint32_t m_u32_C24; // +0x0C24 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    float m_f32_C28; // +0x0C28 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    float m_f32_C2C; // +0x0C2C CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint8_t m_flag_C30; // +0x0C30 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint8_t _reserved_0C31[0x3]; // +0x0C31..0x0C34
    float m_f32_C34; // +0x0C34 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint8_t m_flag_C38; // +0x0C38 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint16_t m_u16_C39; // +0x0C39 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint8_t _reserved_0C3B[0x1]; // +0x0C3B..0x0C3C
    uint32_t m_u32_C3C; // +0x0C3C CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint32_t m_ptr_c40; // +0x0C40 CONFIRMED highest proven member; zeroed by ctor at 0x0064D76E and released by dtor at 0x0064E0A6
    uint32_t m_u32_C44; // +0x0C44 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint32_t m_u32_C48; // +0x0C48 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint8_t m_flag_C4C; // +0x0C4C CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint8_t m_flag_C4D; // +0x0C4D CONFIRMED cleared in clMakeCarBase ctor 0x0064BD30
    uint16_t m_u16_C4E; // +0x0C4E CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    float m_f32_C50; // +0x0C50 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint32_t m_dwords_C54[8]; // +0x0C54 CONFIRMED 8 consecutive uint32_t elements initialized in clMakeCarBase ctor 0x0064BD30
    uint32_t m_pair0_id;  // +0x0C54 alias of m_dwords_C54[0] (slot pair 0 id, maintained by 0x006729C0)
    uint32_t m_pair0_obj; // +0x0C58 alias of m_dwords_C54[1] (slot pair 0 object)
    uint32_t m_pair1_id;  // +0x0C5C alias of m_dwords_C54[2] (slot pair 1 id)
    uint32_t m_pair1_obj; // +0x0C60 alias of m_dwords_C54[3] (slot pair 1 object)
    uint32_t m_pair2_id;  // +0x0C64 alias of m_dwords_C54[4] (slot pair 2 id)
    uint32_t m_pair2_obj; // +0x0C68 alias of m_dwords_C54[5] (slot pair 2 object)
    uint32_t m_pair3_id;  // +0x0C6C alias of m_dwords_C54[6] (slot pair 3 id)
    uint32_t m_pair3_obj; // +0x0C70 alias of m_dwords_C54[7] (slot pair 3 object)
    float m_f32_C74; // +0x0C74 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint16_t m_u16_C78; // +0x0C78 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint8_t _reserved_0C7A[0x2]; // +0x0C7A..0x0C7C
    float m_f32_C7C; // +0x0C7C CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint32_t m_u32_C80; // +0x0C80 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint8_t m_flag_C84; // +0x0C84 CONFIRMED cleared in clMakeCarBase ctor 0x0064BD30
    uint8_t _reserved_0C85[0x3]; // +0x0C85..0x0C88
    uint32_t m_u32_C88; // +0x0C88 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    uint32_t m_u32_C8C; // +0x0C8C CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    float m_f32_C90; // +0x0C90 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30
    float m_f32_C94; // +0x0C94 CONFIRMED initialized in clMakeCarBase ctor 0x0064BD30

    // --- methods reconstructed after the first batch ---------------------
    void DispatchIndexRange(uint32_t index, uint32_t arg); // 0x0065D660 (ret 8)
    void *ReleaseDemoObject();                             // 0x006601D0 (guest this in ESI)
    bool IsStateGateOpen();                                // 0x0064B6E0
    void *ReleaseGlobalPairTable();                        // 0x00660120
    void CallDynamicCastMessage();                         // 0x0065CBC0

    // --- methods reconstructed by the cont-kart2 continuation -------------
    bool CheckCarSlotState();                              // 0x0065E5F0
    void SetAnchor5Dword(const uint32_t *source);           // 0x0067C350 (guest this in ESI, source in EDI)
    void UpdateSlotTimer(float delta);                    // 0x0066E010 (guest this in ESI, ret 4)
    void ReleaseAudioHandles();                           // 0x00671850 (guest this in ESI)
    void DispatchSlotAnchor();                            // 0x00689D20 (guest this in ESI, object arrives in EAX)
    void QueueAnchorCommand37();                          // 0x0067BC10 (guest this in ESI)
    void QueueAnchorCommand39();                          // 0x0067BD40 (guest this in ESI)
    void QueueAnchorCommand3A();                          // 0x0067BDD0 (guest this in ESI)

    // --- methods reconstructed by the cont-kart3 continuation -------------
    void AccumulateAngle(uint32_t ecxIn, float angle, clMakeCarBase *other); // 0x006417F0 (ret 8, guest this in ESI)

    // --- aliases established by the cont-kart3 continuation ---------------
    float m_angle_0C;         // +0x000C alias of clTaskBase::taskPrev (angle accumulated by 0x006417F0)
    uint32_t m_state_flags_18; // +0x0018 alias of clTaskBase::taskFlags (bit 0 active, bit 1 gated, bit 2 refreshed by 0x006417F0)
    uint32_t m_dword_38;      // +0x0038 alias of field_38 (32-bit write in 0x006427E0)
    uint32_t m_ptr_e4;        // +0x00E4 alias of m_flag_e4 (read as a pointer to a +0x78 subobject in 0x006DEFD0; the owning class is not established)
    uint32_t m_state_200;     // +0x0200 alias inside the m_dwords_1E4 plane (compared against 4 in 0x006DEFD0)
    uint8_t m_latch_216;      // +0x0216 alias inside the m_dwords_1E4 plane (one-shot latch set by 0x006DEFD0)
    uint32_t m_ptr_234;       // +0x0234 alias of m_dwords_230[1] (refcounted pointer assigned by 0x00668BD0)
    uint32_t m_field_3A0;     // +0x03A0 alias of m_dwords_398[2] (read, then shadowed, in 0x0065E460)
    uint8_t m_b_465;          // +0x0465 alias (byte compared by 0x0065B290)
    float m_f8B0;            // +0x08B0 float compared by 0x0065B290 (x87-only)
    uint32_t m_ptr_120;      // +0x0120 alias inside the m_matrix_104 plane (pointer rebound by 0x00669420)
    uint32_t m_ptr_2AC;      // +0x02AC sub-object validated by 0x0066F1C0
    float m_f2FC;            // +0x02FC float stored by 0x0067B890 (x87-only)
    uint32_t m_ptr_138;      // +0x0138 object resolved by 0x0067BAF0
    uint32_t m_u32_1C4;      // +0x01C4 alias inside m_dwords_198 (zeroed by 0x00873AA0)
    uint32_t m_u32_1D4;      // +0x01D4 alias inside m_dwords_198 (set to -1 by 0x00873AA0)
    uint32_t m_u32_1D8;      // +0x01D8 alias inside m_dwords_198 (set to -1 by 0x00873AA0)
    uint32_t m_u32_1E8;      // +0x01E8 alias inside m_dwords_1E4 (zeroed by 0x00873AA0)
    uint32_t m_field_1EC;    // +0x01EC alias inside m_dwords_198 (stored by 0x0065E950)
    uint32_t m_field_1F0;    // +0x01F0 alias inside m_dwords_198 (stored by 0x0065E950)
    uint32_t m_field_1F4;    // +0x01F4 alias inside m_dwords_198 (stored by 0x0065E950)
    uint32_t m_field_1F8;    // +0x01F8 alias inside m_dwords_198 (stored by 0x0065E950)
    uint32_t m_field_1FC;    // +0x01FC alias inside m_dwords_198 (stored by 0x0065E950)
    uint32_t m_field_204;    // +0x0204 alias inside the m_dwords_1E4 plane (stored by 0x0065E950)
    uint32_t m_field_208;    // +0x0208 alias inside the m_dwords_1E4 plane (stored by 0x0065E950)
    uint32_t m_field_20C;    // +0x020C alias inside the m_dwords_1E4 plane (stored by 0x0065E950)
    float m_float_364;       // +0x0364 alias of m_floats_360[1] (saved from +0x358 by 0x00655F10)
    float m_float_368;       // +0x0368 alias of m_floats_360[2] (saved from +0x35C by 0x00655F10)
    uint32_t m_a_618;        // +0x0618 read into the sample block by 0x00662F30
    uint32_t m_b_61C;        // +0x061C read into the sample block by 0x00662F30
    uint32_t m_c_620;        // +0x0620 read into the sample block by 0x00662F30

    // --- aliases established by the cont-kart4 continuation ---------------
    float m_matrix_640[0x10]; // +0x0640 alias of m_floats_55C[0x39] (4x4 matrix copied and re-based by 0x006571C0)
    uint32_t m_v39C;         // +0x039C alias of m_dwords_398[1] (published to [0xEB8FA0] by 0x00664280)
    uint32_t m_v81C;         // +0x081C alias of m_floats_818[1] (written by 0x00658290)
    uint32_t m_v820;         // +0x0820 alias of m_floats_818[2]
    uint32_t m_v824;         // +0x0824 alias of m_floats_818[3]
    uint32_t m_ptr_3A4;      // +0x03A4 alias of m_dwords_398[3] (source vec3 pointer read by 0x00655480)
    uint32_t m_x_BD0;        // +0x0BD0 alias of m_floats_BC4[3] (contact vector x written by 0x0064EB00)
    uint32_t m_y_BD4;        // +0x0BD4 alias of m_floats_BC4[4]
    uint32_t m_z_BD8;        // +0x0BD8 alias of m_floats_BC4[5]
    float m_f8CC;            // +0x08CC alias of m_floats_8A4[0xA] (smoothed value maintained by 0x00656490)
    float m_f8A8;            // +0x08A8 alias of m_floats_8A4[1] (oscillator target in 0x00651210)
    uint32_t m_vB40;         // +0x0B40 alias of m_dwords_B3C[1] (handle slot queried by 0x0065F550)
    float m_f32_830;         // +0x0830 alias of m_floats_818[6] (accumulated by 0x00671970, reset to [0x992668])

    // --- methods reconstructed by the cont-kart4 continuation -------------
    void UpdateEffectTransforms();                        // 0x006571C0 (guest this in EBX)
    bool QueueAnchorCommand3E(uint32_t object, uint32_t index); // 0x0067B590 (guest this in ESI, index in EAX)
};

extern uint32_t g_object_EAEE90; // 0x00EAEE90 object queried by 0x0065E460 through vtable +0x3C
extern uint32_t g_object_EAEE98; // 0x00EAEE98 second argument of 0x0060AD50 in 0x006681F0
extern uint8_t g_flag_EB739D;   // 0x00EB739D mode byte tested by 0x0067B890
extern uint8_t g_flag_EB90A8;   // 0x00EB90A8 mode byte tested by 0x0066E8F0
extern uint32_t g_u32_EB8F88;  // 0x00EB8F88 selector switched by 0x00671F10
extern float g_float_946780;    // 0x00946780 stored at +4 by 0x00873AA0
extern float g_float_94677C;    // 0x0094677C stored at +0x1C by 0x00873AA0

// Float block produced by 0x0060AD50 and read by the 0x006681F0 switch
// (not an RTTI class).
struct CarEventView {
    float m_float_0;  // +0x0000
    float m_float_4;  // +0x0004
    float m_float_8;  // +0x0008
    float m_float_C;  // +0x000C
    float m_float_10; // +0x0010
};
extern uint32_t g_object_EAD0BC; // 0x00EAD0BC context object passed to 0x00410E40 by 0x00669420
extern uint32_t g_object_EC2A3C; // 0x00EC2A3C global tested by 0x00642B30 before the 0x00493BB0 follow-up

// Argument pair of 0x00668BD0: object pointer at +0, refcount block pointer at
// +4 (the counter lives at ref + 8).
struct RefCountedPair {
    uint32_t m_object; // +0x0000
    uint32_t m_ref;    // +0x0004
};

// 0x20-byte smoothing state handled by 0x00648DA0 (not an RTTI class; the
// five float channels are only reached through x87).
struct CarLerpState {
    float m_value_00;  // +0x0000
    float m_value_04;  // +0x0004
    float m_value_08;  // +0x0008
    float m_value_0C;  // +0x000C
    float m_rate_10;   // +0x0010
    uint8_t pad_0014[4]; // +0x0014
    uint32_t m_mode_18; // +0x0018
    uint8_t m_flag_1C;  // +0x001C
    uint8_t m_flag_1D;  // +0x001D
};

// Speed/integration state handled by 0x00649180 (four float channels, only
// reached through x87).
struct CarSpeedState {
    float m_value_00; // +0x0000
    float m_value_04; // +0x0004
    float m_value_08; // +0x0008
    float m_value_0C; // +0x000C
};

// Float constants of 0x00649180.
extern float g_float_A17820;   // 0x00A17820
extern float g_float_992264;   // 0x00992264
extern float g_float_A17D18;   // 0x00A17D18
extern double g_double_A179A0; // 0x00A179A0
extern double g_double_A17810; // 0x00A17810
extern double g_double_A176C0; // 0x00A176C0

// Partial view of the object handled by 0x0076B460. Identity not
// established; only the fields the lift touches are named.
struct CarCallbackState {
    uint32_t m_vtable_0;  // +0x0000
    uint32_t m_state_04;  // +0x0004 counter compared with 0x86
    uint8_t m_phase_08;   // +0x0008 byte index into g_callbackTable_A79B44
    uint8_t pad_09[0x23]; // +0x0009
    uint8_t m_phase_2C;   // +0x002C byte index
    uint8_t pad_2D[0x23]; // +0x002D
    uint8_t m_phase_50;   // +0x0050 byte index
    uint8_t pad_51[0x23]; // +0x0051
    uint8_t m_phase_74;   // +0x0074 byte index
    uint8_t pad_75[0x23]; // +0x0075
    float m_value_98;    // +0x0098 float returned through [ebp+8] (x87-only)
    uint8_t pad_9C[0x8];  // +0x009C
    uint8_t m_flag_A4;    // +0x00A4
    uint8_t pad_A5[0x3];  // +0x00A5
    uint32_t m_count_A8;  // +0x00A8
    uint32_t m_count_AC;  // +0x00AC
    uint32_t m_count_B0;  // +0x00B0
    uint32_t m_count_B4;  // +0x00B4
};

// Callback table indexed by the phase bytes above.
extern uint32_t g_callbackTable_A79B44[]; // 0x00A79B44

// Three-dword source block read by 0x0066EA50 (not an RTTI class).
struct CarTripleView {
    uint32_t m_field_0; // +0x0000
    uint32_t m_field_4; // +0x0004
    uint32_t m_field_8; // +0x0008
};

extern uint32_t g_object_EAEE68; // 0x00EAEE68 object whose vtable slot 0 is queried by 0x0066EA50
extern uint32_t g_object_EAEE64; // 0x00EAEE64 task object released by the clPlayerCar destructor 0x00661000
extern uint32_t g_object_EAEEB8; // 0x00EAEEB8 counter holder touched by 0x0065B360
extern uint32_t g_object_EAEE5C; // 0x00EAEE5C mirrored counter holder touched by 0x0065B360
extern uint32_t g_entryBase_EAEDA0; // 0x00EAEDA0 table base added to the computed car entry offsets in 0x0065B8A0
extern int32_t g_int_A79B1C;      // 0x00A79B1C integer scale loaded by 0x006074B0
extern int32_t g_int_A79B20;      // 0x00A79B20 integer scale loaded by 0x006074B0
extern char g_buffer_EC5598[];    // 0x00EC5598 text buffer filled by 0x006074B0
extern uint32_t g_vsnprintf_943394; // 0x00943394 function pointer (format call in 0x006074B0)
extern double g_double_A17A50;  // 0x00A17A50 speed factor in 0x0066C170

// Partial views used by 0x00671DC0. None is an RTTI class; only the fields the
// lift touches are named, at their exact offsets.
struct CarSourceView {
    uint8_t pad_0000[0x2C]; // +0x0000
    uint32_t m_flags_2C;    // +0x002C tested with 0x02000000
    uint8_t pad_0030[0x6C]; // +0x0030
    uint32_t m_object_9C;   // +0x009C pointer fed to the RTTI cast
};

struct CarCastView {
    uint8_t pad_0000[0x44]; // +0x0000
    int32_t m_id_44;       // +0x0044 fallback car id
    int32_t m_id_48;       // +0x0048 primary car id (-1 = absent)
};

struct CarHandleView {
    uint8_t pad_0000[0x10]; // +0x0000
    uint32_t m_flags_10;   // +0x0010 OR-ed with 1 when m_id_24 is 0x30
    uint8_t pad_0014[0x10]; // +0x0014
    uint32_t m_id_24;      // +0x0024 index into g_carIdTable
};

// Partial view of the matrix target of 0x0066B550: a 4x4 float matrix at
// +0xC and a reference float at +0x5C (not an RTTI class).
struct EffectTargetView {
    uint8_t pad_0000[0xC];   // +0x0000
    float m_matrix_0C[0x10]; // +0x000C 4x4 matrix
    uint8_t pad_004C[0x10];  // +0x004C
    float m_float_5C;       // +0x005C mirrored into matrix elements 0/5/10 when positive
};

// Source-file name strings and the scale constant used by 0x0066B550.
extern char g_str_MakeCarBase_Effect[]; // 0x009BE9E8 "..\\Game\\CarCore\\MakeCar\\MakeCarBaseSub\\clMakeCarBase_Effect.cpp"
extern char g_str_clVfx[];              // 0x009B4198 "..\\AppSystem\\VFX\\clVfx.cpp"
extern double g_double_A17740;          // 0x00A17740 0.1 added to the matrix element before the copy
extern uint32_t g_securityCookie_A57ABC; // 0x00A57ABC SEH/security cookie XORed with the frame pointer

// Type descriptors passed to the dynamic cast in 0x006427E0 (names LIKELY:
// they are RTTI type_info/type_descriptor addresses, not proven classes).
extern uint32_t g_typeDescriptor_AA2494; // 0x00AA2494
extern uint32_t g_typeDescriptor_AA24C0; // 0x00AA24C0
// Lock/list plumbing used by 0x008ED120 (names LIKELY: the lift proves the
// addresses and the call-through, not the roles).
extern uint32_t g_criticalSection_EABAC8; // 0x00EABAC8
extern uint32_t g_listHead_EAFA64;        // 0x00EAFA64
extern uint32_t g_lockAcquire_9431C0;     // 0x009431C0 function pointer
extern uint32_t g_lockRelease_943180;     // 0x00943180 function pointer
extern double g_double_A17C68;          // 0x00A17C68 scale applied to the sampled value in 0x006DEFD0
extern float g_float_A17C24;            // 0x00A17C24 threshold compared against the scaled value in 0x006DEFD0
extern float g_float_A8CFE4;            // 0x00A8CFE4 float argument of 0x008745D0 in 0x00662F30
extern double g_double_A17F38;          // 0x00A17F38 compared against the sample in 0x00662F30
extern double g_double_A177D8;          // 0x00A177D8 subtracted from the sample in 0x00662F30

// ---------------------------------------------------------------------------
// Partial views used by the car-table helpers below. They are not RTTI
// classes: only the fields the lifts touch are named, at their proven offsets.
// ---------------------------------------------------------------------------

// One 0xF8-byte entry of the table walked by 0x00486990: a vec3 at +0xB8 and
// its previous value at +0xC4.
class clCarTableEntry {
public:
    uint32_t m_x;       // +0x00B8
    uint32_t m_y;       // +0x00BC
    uint32_t m_z;       // +0x00C0
    uint32_t m_prev_x;  // +0x00C4
    uint32_t m_prev_y;  // +0x00C8
    uint32_t m_prev_z;  // +0x00CC
};

// Slot table reached through [0x00EAEE80]: a count source at +0 and the
// entry base at +4 (entry stride 20 in the lifts).
class clCarSlotTable {
public:
    void *m_countArray;  // +0x0000
    void *m_entries;     // +0x0004

    void *IndexToEntry(const int32_t *value);   // 0x006495A0 (guest this in ECX)
    void *EntryForValue(const int32_t *value);  // 0x00431240 (guest this in ESI)
};

// ---------------------------------------------------------------------------
// Partial view of the object queried by 0x0068D830 (identity unknown).
struct CarEntryIndexView {
    uint8_t pad_0000[0x114]; // +0x0000
    uint32_t *m_table;      // +0x0114
    uint8_t pad_0118[0xC];   // +0x0118
    uint32_t m_index_124;   // +0x0124
    uint32_t m_index_128;   // +0x0128
    uint32_t m_index_12C;   // +0x012C
};

// 0x0068D830 - byte at +4 of m_table[m_index_124 or m_index_128] (index
// selected by m_index_12C); guest object in EAX.
uint8_t GetTableByte(CarEntryIndexView *view);

// 0x00874140 - copies the three dwords at src into +0x554/+0x558/+0x55C of
// the object reached through [[object]+0x6C]; identity unknown.
void CopyTargetVec3(void *object, const uint32_t *src);

// Address-only globals used by this group (contents not decoded).
// ---------------------------------------------------------------------------
extern void *g_cipowJump;                    // 0x00943430 (indirect jump target)
extern const char g_msgUnknown[];            // 0x009B90DC (literal 'UnKnown!')
extern uint8_t g_data_A95920[];              // 0x00A95920 (address returned as-is)
extern void *g_table_9BE4CC[];               // 0x009BE4CC (indexed by +0x320)
extern void *g_table_9BE4E4[];               // 0x009BE4E4 (indexed by +0x320)
extern void *g_operatorDelete;               // 0x00943480 (operator delete entry)

// Out-of-slice callees used by this group (named in tools/externals-fragment.tsv).
void clmakecarbase__00658290(void *self);              // 0x00658290
void copy_vec3_from_nested(void *self, void *out);      // 0x00430150
uint32_t helper_clItemObsess_0064B720();                // 0x0064B720
bool handle_bitmap_test_00405AF0(void *object);         // 0x00405AF0
void render_set_effect_flags(uint32_t flags);            // 0x0040F4E0 (argument in EDX)
void helper_clPlayerCar_006580F0();                      // 0x006580F0
void clCarActDamageInSky__update(void *a, void *b);      // 0x00648AB0 (ecx/EBX order swapped between the two calls)
void car_contact_transform_build_0087E540();            // 0x0087E540
float clCarActDamage__vslot5_notify(uint32_t flags);     // 0x0076AA20
int32_t __ftol2(double value);                           // 0x008F1A20 (CRT: x87 st0 -> int eax)
void helper_clDrawKartObj_0068A1E0(void *params);        // 0x0068A1E0
void kart_transform_helper_00682F80(void *entry, float value); // 0x00682F80
void clPlayerCar__helper_0066EBE0(void *self, uint32_t arg, float scale, float value); // 0x0066EBE0
void clRaceCameraBase__member_0061EC00(void *self, uint32_t state, uint32_t arg, float value); // 0x0061EC00

// Free helpers reconstructed in this group.
const char *UnknownMessage();               // 0x00606B80
void *AddressA95920();                      // 0x0064B690
void CopyEntryVec3(int index, clCarTableEntry *table, const uint32_t *src); // 0x00486990
int32_t CarIdToIndex(uint32_t carId);        // 0x00672B00

// Address-only globals used by this group (contents not decoded).
extern uint32_t g_carGlobalPairs[12];        // 0x00EAEDC0 (six 0/-1 pairs)
extern uint32_t g_carIdTable[0x50];          // 0x00996AD0 (car-id search table)
extern void *g_carGlobal;                 // 0x00EAEE80
extern uint8_t g_rtti_AA1BFC[];              // 0x00AA1BFC (__RTDynamicCast source type)
extern uint8_t g_rtti_AA1F34[];              // 0x00AA1F34 (__RTDynamicCast target type)
extern void *g_object_EAEEB4;                // 0x00EAEEB4
extern void *g_object_EC2A08;                // 0x00EC2A08 (shared object with a +0x138 word block)
extern void *g_carTableBase;                 // 0x00EAED9C (car table base; entries of 17 dwords at +0x4F0)
extern int32_t g_counter_EB8FA8;             // 0x00EB8FA8 (source of the %3 index in 0x0065B840)
extern const double g_double_A176A0;         // 0x00A176A0 (x87 compare constant)
extern uint8_t g_flags_EAF4C8;               // 0x00EAF4C8
extern uint8_t g_byteTable_EAEF50[];         // 0x00EAEF50 (indexed by task type)
extern void *g_object_EAFF00;                // 0x00EAFF00
extern float g_float_EAFF44;                 // 0x00EAFF44
extern float g_float_A5C384;                 // 0x00A5C384
extern float g_float_992668;                 // 0x00992668
extern void *g_table_A79B28[];               // 0x00A79B28 (dispatch table indexed by a byte)
extern const double g_double_A17738;         // 0x00A17738 (x87 multiply constant)
extern uint8_t g_byteTable_65826C[];         // 0x0065826C (switch selector table)
extern void *g_jumpTable_658260[];           // 0x00658260 (switch target table)
void *GetCarTableEntry(uint32_t id);         // 0x00625970
bool IsIdInRange36(uint32_t id);             // 0x0067E050
float CarScaleRatio(void *object);          // 0x00873EC0

// Address-only globals used by the anchor/state helpers.
extern uint8_t g_flag_EAF507;                // 0x00EAF507 (byte gate in 0x008F1550/0x008F15E0)
extern uint32_t g_id_EAFA0C;                 // 0x00EAFA0C (id compared with CarSubObjectView::m_id)
extern uint32_t g_object_EAEE9C;             // 0x00EAEE9C (object queried by 0x0065E5F0 through vtable +0x30)

// Out-of-slice callees of the continuation.
uint32_t sub_008ED120(void *object, const float *vec, uint32_t code); // 0x008ED120 (code is a 4CC: 'velo' / 'pos ')
void sub_00677930(void *out);                // 0x00677930 (initialises the 0x14-byte descriptor passed to 0x0067C350)

// Polymorphic view of the object selected by m_ptr_114[...]: 0x0067C350 calls
// only vtable slot 3 (vtable +0xC) and gates the anchor copy on its AL result.
class clAnchorTarget {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual bool Slot3();
};

// Polymorphic view of CarSubObjectView::m_owner: 0x008F1550/0x008F15E0 call
// only vtable slot 2 (vtable +0x8) and gate on its AL result.
class clProbeTarget {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual bool Slot2();
};

// Polymorphic view of the object at 0x00EAEE9C (identity unknown): only
// vtable slot 12 (offset 0x30) is called, with one stack argument.
class clGlobalEAEE9CView {
public:
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Slot4(); virtual void Slot5(); virtual void Slot6(); virtual void Slot7();
    virtual void Slot8(); virtual void Slot9(); virtual void Slot10(); virtual void Slot11();
    virtual bool Slot12(uint32_t value); // vtable +0x30
};

// Polymorphic view of the object held in clMakeCarBase::m_u32_C44 (identity
// unknown): only vtable slot 22 (offset 0x58) is called, as bool().
class clCarSlotStateView {
public:
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Slot4(); virtual void Slot5(); virtual void Slot6(); virtual void Slot7();
    virtual void Slot8(); virtual void Slot9(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21();
    virtual bool Slot22(); // vtable +0x58
};

// Polymorphic view of the object at m_ptr_d0: 0x006632D0 calls vtable slot 3
// with the stack argument 0.
class clSlot3ArgView {
public:
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2();
    virtual void Slot3(uint32_t arg); // vtable +0xC
};

// Polymorphic view of the object at m_handle_484: 0x00663370 tail-jumps to
// vtable slot 7 (offset 0x1C) after popping its own frame register.
class clSlot7View {
public:
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Slot4(); virtual void Slot5(); virtual void Slot6();
    virtual void Slot7(); // vtable +0x1C
};

// Out-of-slice callee.
bool sub_0064EA30(void *object);            // 0x0064EA30 (argument pushed)

// Address-only globals of the flag-array helpers.
extern void *g_object_EAD0B0;                // 0x00EAD0B0 (object with a +0x5FB0 counter)
extern uint8_t g_byteTable_995620[];         // 0x00995620 (indexed by m_ptr_228)
extern uint8_t g_byteTable_9932AC[];         // 0x009932AC (indexed by m_index_8A4)

// Polymorphic view of the +0x848 audio, +0x85C effect and +0x484 handle
// objects (slot N = vtable + N*4). Only the slots each function calls are
// given a real signature; the rest exist to keep the indices right.
class clCarHandleView {
public:
    virtual void Slot0(uint32_t arg); virtual void Slot1(); virtual void Slot2();
    virtual void Slot3(void *arg); virtual void Slot4(); virtual void Slot5();
    virtual void Slot6(void *arg); virtual void Slot7(); virtual void Slot8();
    virtual void Slot9(); virtual void Slot10(); virtual void Slot11();
    virtual bool Slot12(); // vtable +0x30
};

// Partial view of the object handled by 0x0066E010 (identity unknown; it is
// not proven to be clMakeCarBase even though the offsets fall in its range).
struct clEffectTimerView {
    uint32_t m_link_00;     // +0x0000 first pointer: [m_link_00 + 0xCC] is followed
    uint8_t pad_0004[0x98];  // +0x0004
    uint32_t m_array_9C;    // +0x009C bitmask array
    uint32_t m_divisor_A0;  // +0x00A0 divisor of the 6-based index
    uint8_t pad_00A4[0x38];  // +0x00A4
    float m_accum_DC;       // +0x00DC accumulator compared with 0x00990F70
};

// Partial view of the vec4 written by 0x00837D20 (identity unknown).
struct Vec4View {
    float m_x; // +0x0000
    float m_y; // +0x0004
    float m_z; // +0x0008
    float m_w; // +0x000C
};

// 0x00837D20 - out = M * v for a 4x4 column-major matrix (column stride 0x10)
// and a vec4; out arrives in EAX, matrix in EDX, vector in ECX.
void TransformVector4(Vec4View *out, const float *matrix, const float *vector);

// Partial view of the slot object handled by 0x0066EBE0 (identity unknown).
struct clSmallSlotView {
    uint8_t pad_0000[0x4]; // +0x0000
    float m_value_04;     // +0x0004
    float m_value_08;     // +0x0008
    uint32_t m_mask_0C;   // +0x000C
};

// 0x0066EBE0 - updates one bit of m_mask_0C: the bit (1 << index) is set/cleared
// when the bit state equals (value != 0); a zero value also stores extra at +8.
void UpdateMaskedSlot(clSmallSlotView *slot, uint32_t index, float value, float extra);

// Out-of-slice callees of the flag/audio helpers.
void sub_0064EB00(void *object);            // 0x0064EB00 (object in ESI)
void sub_00837BC0(float *out, void *matrix, void *vector); // 0x00837BC0 (out in EDX, matrix in ECX, vector pushed)
bool sub_008323A0(float value, uint32_t ecxArg); // 0x008323A0 (float pushed, ECX register argument)
void sub_00642870(uint32_t arg);            // 0x00642870 (argument pushed)
uint32_t sub_00658F50();                    // 0x00658F50 (this = [this], EDX = 1)
void sub_006696F0(void *self, void *block, uint32_t value, uint32_t one, uint32_t ecxReg); // 0x006696F0 (5th parameter is passed in ECX; EDX = 0xF4)

// Address-only globals of the flag/audio helpers.
extern void *g_object_EAF4B0;                // 0x00EAF4B0 (owner of the +0xEE8 object queried by 0x0064EA30)
extern float g_float_990F70;                 // 0x00990F70 (timer threshold)
extern float g_float_A17D3C;                 // 0x00A17D3C (compared with [inner+0x72C])

// 0x14-byte descriptor filled by sub_00677930 and passed to
// clMakeCarBase::SetAnchor5Dword by 0x0067BDD0 (code 0x3A).
struct AnchorDescriptor {
    uint32_t m_code;    // +0x00 set to 0x3A after the init call
    uint32_t m_field4;  // +0x04
    uint16_t m_field8;  // +0x08 zeroed after the init call
    uint16_t pad_000A;  // +0x0A
    uint32_t m_fieldC;  // +0x0C
    uint32_t m_field10; // +0x10
};

// 0x0067DF40 - state classifier queried by 0x0067BC10/0x0067BD40/0x0067BDD0.
// Returns 0, 1, 2 or 4 in EAX for the index; ECX is untouched, so the callers'
// +0x12C selector reload after the call re-reads the same local.
uint32_t sub_0067DF40(uint32_t index);

// Partial view of the object handled by 0x008F1550/0x008F15E0. It is not
// clMakeCarBase: only +0x04/+0x08/+0x0C/+0x10 are touched. +0x0C is a type tag
// compared with 0x876500, +0x08 an id compared with [0xEAFA0C], +0x04 a
// pointer whose vtable slot 2 is queried, +0x10 a byte that must be zero.
struct CarSubObjectView {
    uint8_t pad_0000[0x4]; // +0x0000
    uint32_t m_owner;     // +0x0004 object whose vtable slot 2 (vtable +0x8) is called
    uint32_t m_id;        // +0x0008 compared against g_id_EAFA0C
    uint32_t m_tag;       // +0x000C compared against 0x876500
    uint8_t m_flag_10;    // +0x0010 must be zero
};

// 0x008F1550 - gate then sub_008ED120(object, {x,y,z}, 'velo'); returns
// 0x80000019 when the gate fails. Guest object arrives in EAX.
uint32_t ProbeCarSubobjectVelocity(CarSubObjectView *object, float x, float y, float z);

// 0x008F15E0 - same gate, code 'pos ' ('position').
uint32_t ProbeCarSubobjectPosition(CarSubObjectView *object, float x, float y, float z);

// 0x008F1C0C - tail thunk: jmp dword ptr [0x00943430].
void CipowThunk();

extern double g_double_A17CD8;          // 0x00A17CD8 threshold compared against |+0x8B0| in 0x0065B290

// Partial view of the object handled by 0x0064A3D0 (identity unknown: a
// spring/oscillator state, not an RTTI class).
struct CarSpringState {
    uint8_t m_active;      // +0x0000 flag cleared on every exit path
    uint8_t pad_0001[0x7];  // +0x0001
    float m_value_08;      // +0x0008
    float m_value_0C;      // +0x000C accumulated position
    float m_value_10;      // +0x0010
    uint8_t pad_0014[0x4];  // +0x0014
    float m_value_18;      // +0x0018 velocity
};

// Partial view of the line-point record handled by 0x00649270 (identity
// unknown beyond the symbol map's line-manager role; not an RTTI class).
struct CarLinePoint {
    uint32_t m_id;        // +0x0000 car slot id
    uint32_t m_field_4;   // +0x0004 word copied from the line entry
    float m_point_8;      // +0x0008
    float m_point_C;      // +0x000C
    float m_point_10;     // +0x0010
    float m_tangent_14;   // +0x0014
    float m_tangent_18;   // +0x0018
    float m_tangent_1C;   // +0x001C
    uint32_t m_array_20;  // +0x0020
    uint32_t m_count_24;  // +0x0024
    uint32_t m_cursor_28;  // +0x0028
    uint8_t m_flag_2C;    // +0x002C
};

// Partial view of the clMakeCarBase_Effect sub-object handled by 0x0066C3E0
// (RTTI class not resolved; its +0 dword is the clMakeCarBase it belongs to).
struct CarEffectObject {
    clMakeCarBase *m_car;     // +0x0000 owner car
    uint8_t pad_0004[0x68];    // +0x0004
    uint32_t m_handle_6C;     // +0x006C effect handle
    uint8_t pad_0070[0x8];     // +0x0070
    uint32_t m_instance_78;   // +0x0078 clVfx instance
    uint8_t pad_007C[0x20];    // +0x007C
    uint32_t m_mask_9C;       // +0x009C bitmask array
    uint32_t m_maskCount_A0;  // +0x00A0 bitmask divisor
    uint8_t pad_00A4[0x28];    // +0x00A4
    uint32_t m_angle_CC;      // +0x00CC
    uint32_t m_angle_D0;      // +0x00D0
    uint32_t m_angle_D4;      // +0x00D4
    uint32_t m_state_D8;      // +0x00D8 mode compared with the +0x9E4 flags
};

// Partial view of the car-update object handled by 0x006CE820 (its +0 dword is
// the clMakeCarBase): motion state fields at +0xA8..+0xC4 and a small ring at
// +0x2B4..+0x2C0.
struct CarUpdateState {
    uint8_t pad_0000[0xA8]; // +0x0000
    float m_fA8;           // +0x00A8
    float m_fAC;           // +0x00AC
    float m_fB0;           // +0x00B0
    float m_fB4;           // +0x00B4
    float m_fB8;           // +0x00B8
    uint32_t m_vBC;        // +0x00BC
    uint32_t m_vC0;        // +0x00C0
    uint32_t m_vC4;        // +0x00C4
    uint8_t pad_00C8[0x1EC]; // +0x00C8
    uint32_t m_v2B4;       // +0x02B4
    uint32_t m_v2B8;       // +0x02B8
    uint32_t m_v2BC;       // +0x02BC
    uint32_t m_v2C0;       // +0x02C0
};

// Partial view of the object handled by 0x0066E160 (identity unknown: its +0
// dword is a clMakeCarBase pointer, so it is not itself a clMakeCarBase).
struct CarEffectState {
    clMakeCarBase *m_car;  // +0x0000 car whose +0x36C vec3 and +0x5E8 matrix are read
    uint8_t pad_0004[0xA4]; // +0x0004
    uint32_t m_mode_A8;    // +0x00A8 must be 7 for the update to run
    uint32_t m_mode_AC;    // +0x00AC must be 7
    uint8_t pad_00B0[0x8];  // +0x00B0
    float m_accum_B8;      // +0x00B8 delta accumulator, reset to rand()%2
};

// Partial view of the object at [ebp+8] handled by 0x0066BE50: its +0 dword
// is the car and it owns two handle slots with 16-dword matrix blocks.
struct CarEffectMatrices {
    clMakeCarBase *m_car;     // +0x0000
    uint8_t pad_0004[0x1A0];   // +0x0004
    uint32_t m_handle_1A4;     // +0x01A4
    uint32_t m_handle_1A8;     // +0x01A8
    float m_matrix_1AC[0x10];  // +0x01AC
    float m_matrix_1EC[0x10];  // +0x01EC
};

// Partial view of the handle objects at +0x1A4/+0x1A8 (identity unknown):
// +0 is an object, +8 a flag byte and +9 a mark byte.
struct CarHandleObject {
    uint32_t m_object_0; // +0x0000
    uint32_t m_table_4;  // +0x0004
    uint8_t m_flag_8;    // +0x0008
    uint8_t m_mark_9;    // +0x0009
};

// cont-kart4 globals.
extern double g_double_A176D0;          // 0x00A176D0 subtracted from the entry sample in 0x006571C0
extern double g_double_A17F60;          // 0x00A17F60 multiplier of the entry rate in 0x006571C0
extern double g_double_A17F58;          // 0x00A17F58 offset added to the entry rate in 0x006571C0
extern char g_str_9BE4A0[];             // 0x009BE4A0 source-file name passed to the trace helper by 0x006571C0
extern uint32_t g_rand_9434D0;           // 0x009434D0 rand@IAT function pointer (called four times by 0x0066E160)
extern float g_float_98BE38;             // 0x0098BE38 z component seeded into the offset vector by 0x0066E160
extern float g_float_98C118;             // 0x0098C118 third float argument of 0x0076E820 in 0x0066E160
extern double g_double_A176E0;          // 0x00A176E0 threshold compared against the +0xB8 accumulator in 0x0066E160
extern double g_double_A17F10;          // 0x00A17F10 offset of the second random sample in 0x0066E160
extern uint32_t g_object_EAEE84;         // 0x00EAEE84 global holder: +0x38 object gets the ripple, released through 0x00741350
extern double g_double_A17D10;          // 0x00A17D10 velocity decrement of the spring state in 0x0064A3D0
extern float g_float_94678C;             // 0x0094678C second float argument of 0x008330B0 in 0x0064A3D0
extern float g_float_99318C;             // 0x0099318C first float argument of 0x008330B0 in 0x0064A3D0
extern float g_float_992374;             // 0x00992374 60.0 period reloaded into +0xC50 by 0x00663000
extern uint32_t g_object_EAEEA0;         // 0x00EAEEA0 pointer to a state object whose first dword is set to 0xD/0 by 0x00663000
extern uint32_t g_u32_EB8FA0;            // 0x00EB8FA0 receives +0x39C at the end of 0x00664280
extern float g_float_A17F80;             // 0x00A17F80 probe value / compare constant in 0x00649270
extern double g_double_A177E8;          // 0x00A177E8 multiplier of the slot-14 result in 0x00671970
extern double g_double_A177F0;          // 0x00A177F0 second multiplier of the slot-14 result in 0x00671970
extern uint32_t g_fn_9434CC;             // 0x009434CC error-report function pointer used by 0x00655480
extern uint32_t g_fn_943658;             // 0x00943658 error-output function pointer used by 0x00655480
extern char g_str_A102E0[];              // 0x00A102E0 format string of the angle error report in 0x00655480
extern char g_str_A10334[];              // 0x00A10334 message string of the angle error output in 0x00655480
extern double g_double_A17D20;          // 0x00A17D20 +pi/2 bound of the angle wrap in 0x00655480
extern double g_double_A18208;          // 0x00A18208 -pi/2 bound of the angle wrap in 0x00655480
extern float g_float_98BCBC;             // 0x0098BCBC float argument of 0x0066EEA0 in 0x0066BE50
extern float g_float_A177AC;            // 0x00A177AC matrix element written by 0x0066BE50
extern int32_t g_liveBlockCount;         // 0x00EAF02C live-block counter guarded around the allocations of 0x00660CBC
extern uint32_t g_operatorNew_943374;    // 0x00943374 operator new function pointer
extern uint32_t g_fn_94365C;             // 0x0094365C function pointer called by 0x00660CBC
extern float g_float_991618;             // 0x00991618 float passed to vtable slot 71 by 0x00660CBC
extern char g_str_EAB8A0[];              // 0x00EAB8A0 text buffer of the allocation report in 0x00660CBC
extern char g_str_A10178[];              // 0x00A10178 format string of the allocation report in 0x00660CBC
extern char g_str_A10168[];              // 0x00A10168 message string of the allocation output in 0x00660CBC
extern double g_double_A179A8;          // 0x00A179A8 scale of the +0x18 sample in 0x0064EB00
extern double g_double_A17AE8;          // 0x00A17AE8 scale of the final normal length in 0x0064EB00
extern float g_float_A18158;            // 0x00A18158 X-axis rotation angle in 0x0066C3E0
extern float g_float_993134;            // 0x00993134 float passed to 0x008745D0 by 0x00657590
extern float g_float_A182AC;            // 0x00A182AC angle limit selected by 0x00657590
extern float g_float_A177A0;            // 0x00A177A0 compare constant of the smoothing ratio in 0x00656490
extern double g_double_A17750;         // 0x00A17750 multiplier of the step correction in 0x00656490
extern float g_float_A17CE0;            // 0x00A17CE0 upper clamp of +0x8CC in 0x00656490
extern float g_float_A17CE8;            // 0x00A17CE8 argument of the first CipowThunk call in 0x00656490
extern float g_float_98FE1C;            // 0x0098FE1C final compare constant of 0x00656490
extern uint32_t g_object_EAEE58;         // 0x00EAEE58 object whose +0x3C word gates the mode flag of 0x006CE820
extern float g_float_9915B4;            // 0x009915B4 angle fallback in 0x00651210
extern double g_double_A17C60;          // 0x00A17C60 scale of the sine step in 0x00651210
extern double g_double_A18480;          // 0x00A18480 compare constant of 0x00651210
extern float g_float_99B7E0;            // 0x0099B7E0 compare constant of 0x0065F550
extern float g_float_99B7E4;            // 0x0099B7E4 replacement constant of 0x0065F550
extern char g_str_9B3AC4[];             // 0x009B3AC4 source-file name passed to the trace helper by 0x0065F550
extern double g_double_A17918;          // 0x00A17918 compare constant of 0x0065F550
extern uint32_t g_object_EC2A30;        // 0x00EC2A30 car table object indexed by +0x320 in 0x0065F550
extern uint32_t g_object_EC2A34;        // 0x00EC2A34 global table indexed by the +0xB00 id in 0x0065F550
extern uint32_t g_object_EC2A38;        // 0x00EC2A38 global gating the 0x004887B0 call in 0x0065F550
extern uint32_t g_object_EAEEA4;        // 0x00EAEEA4 counter object (+0x28 byte sum, +0x284 count) in 0x00655750
extern double g_double_A177E0;         // 0x00A177E0 angle divisor constant in 0x00654B4A
// cont-kart4 globals of 0x00658290.
extern float g_float_948D5C;           // 0x00948D5C
extern float g_float_992688;           // 0x00992688
extern float g_float_992690;           // 0x00992690
extern float g_float_996E7C;           // 0x00996E7C
extern float g_float_99A784;           // 0x0099A784
extern uint32_t g_table_9BE6BC[];      // 0x009BE6BC
extern double g_double_A17A68;        // 0x00A17A68
extern float g_float_A17BB0;          // 0x00A17BB0
extern float g_float_A187D0;          // 0x00A187D0
extern float g_float_A187D4;          // 0x00A187D4
extern double g_double_A187D8;        // 0x00A187D8
extern uint8_t g_rtti_AA1FA4[];       // 0x00AA1FA4 (__RTDynamicCast source type)
extern uint8_t g_rtti_AA1FC8[];       // 0x00AA1FC8 (__RTDynamicCast target type)
extern float g_float_EAEDF0;          // 0x00EAEDF0
extern uint32_t g_object_EAEEA8;      // 0x00EAEEA8
} // namespace mkdx
