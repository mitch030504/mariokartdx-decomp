// network_chunk4q - B17-net continuation slice 4c3.
// 0x0066 car effect update.
// Reconstructed from B17-net/lift/<VA>.c.
#include "mkdx/net/network_chunk4c3.h"
#include <cstring>
namespace mkdx {
    namespace net {
extern uint32_t car_world_matrix_or_identity(uint32_t object, void *out);  // 00658EB0
extern uint32_t alias_of_car_state_slot_array_get_00658F50(uint32_t object);  // 00658F50
extern uint32_t clmakecarbase_effect__006696F0(uint32_t a, uint32_t b, uint32_t c,
                                               uint32_t d, uint32_t e);  // 006696F0
extern void set_field_0x9_006697D0(uint32_t a, uint32_t b, uint32_t c);  // 006697D0
extern uint32_t clCarAct__effect_begin(uint32_t mode);  // 00669830
extern uint32_t effect_state_predicate_0066A6F0(uint32_t object);  // 0066A6F0
extern uint32_t effect_state_predicate_b_0066A710(uint32_t object);  // 0066A710
extern void car_effect_update_impl_0066CEE0(uint32_t object, void *params,
                                            uint32_t mode);  // 0066CEE0
extern uint32_t camera_effect_transform_batch(uint32_t object, const float *matrix);  // 00837340
extern void vec3_transform_affine(float *out, const float *matrix, const float *vector);  // 00837CA0
// @lift 0066C750
// @branches 41
// @indirect 1
// @delegatedGlobals 0x00A57ABC
//
// Car effect update (ret 4, object [ebp+8] in EBX). It early-outs when the
// inner object's +0x868/+0x86C floats are equal and +0x878 is 6, builds the
// 0x14-step parameter block at [esp+0x1C] and calls 0x0066CEE0 twice, tests the
// +0x9C bit array at index 7%[+0xA0], then drives the effect begin/update path:
// 0x00669830, 0x006696F0, 0x00658EB0, 0x00837340, 0x00837CA0, 0x00658F50,
// 0x006697D0, 0x0066A710, 0x0066A6F0 with the transform matrices, ending in the
// +0x32C..+0x358 field stores. The 4x4 blocks are built by fld/fst sequences
// (annotated in the body); the single indirect call is the +0x70 vtable slot.
void car_effect_update_0066C750(NetCarEffectObject *self)
{
    NetCarInner *const inner =
        reinterpret_cast<NetCarInner *>(uintptr_t(*reinterpret_cast<uint32_t *>(self)));
    if (inner->field_868 == inner->field_86C && inner->field_878 == 6)
        return;

    // Parameter block written at [esp+0x1C]: two marker values (0x14/0x186)
    // repeated with the -1 sentinel and two 1.0 floats at +0x38/+0x3C.
    NetEffectParams params = {};
    params.field_00 = 0xFFFFFFFFu;
    params.field_04 = 0x14;
    params.field_08 = 0x186;
    params.field_0C = 0x14;
    params.field_10 = 0x186;
    params.field_18 = 0xFFFFFFFFu;
    params.field_1C = 0x14;
    params.field_20 = 0x186;
    params.field_24 = 0x14;
    params.field_28 = 0x186;
    params.field_38 = 1.0f;
    params.field_3C = 1.0f;
    car_effect_update_impl_0066CEE0(reinterpret_cast<uint32_t>(uintptr_t(self)), &params, 1);
    car_effect_update_impl_0066CEE0(reinterpret_cast<uint32_t>(uintptr_t(self)), nullptr, 0);

    const uint32_t divisor = self->field_A0;
    const uint32_t bitIndex = 7 % divisor;
    const uint32_t mask = 1u << bitIndex;
    const uint32_t *const bits = reinterpret_cast<const uint32_t *>(uintptr_t(self->field_9C));
    const uint32_t entry = params.field_04;

    if ((bits[7 / divisor] & mask) != 0) {
        if (entry != params.field_08 && self->field_A8 != entry) {
            clCarAct__effect_begin(0);
            uint32_t *const holder = reinterpret_cast<uint32_t *>(uintptr_t(self->field_C4));
            uint32_t *const receiver =
                holder != nullptr ? reinterpret_cast<uint32_t *>(uintptr_t(*holder)) : nullptr;
            uint32_t result = 0;
            if (receiver != nullptr) {
                typedef uint32_t (*SlotFn)(void *, uint32_t);
                result = reinterpret_cast<SlotFn>(
                    (*reinterpret_cast<void ***>(receiver))[0x70 / 4])(receiver,
                                                                      self->field_C8);
            }
            const uint32_t slot = self->field_00;
            const uint32_t dword = *reinterpret_cast<uint32_t *>(uintptr_t(slot) + 0x6D8);
            clmakecarbase_effect__006696F0(reinterpret_cast<uint32_t>(uintptr_t(self)),
                                           slot + 0x6D8, result, 1,
                                           *(uint8_t *)(slot + 0x348));
            self->field_08 = clmakecarbase_effect__006696F0(
                reinterpret_cast<uint32_t>(uintptr_t(self)), slot + 0x6D8, result, 1,
                *(uint8_t *)(slot + 0x348));
            (void)dword;
            if (self->field_08 != 0) {
                *reinterpret_cast<uint8_t *>(uintptr_t(self->field_08) + 9) = 1;
                self->field_A8 = entry;
                self->field_AC = params.field_08;
            }
        }
    } else if (self->field_A8 != entry) {
        if (self->field_08 != entry) {
            clCarAct__effect_begin(2);
            const uint32_t slot = self->field_00;
            const uint32_t value = car_world_matrix_or_identity(
                reinterpret_cast<uint32_t>(uintptr_t(self)), reinterpret_cast<uint8_t *>(self) + 0x2AC);
            clmakecarbase_effect__006696F0(reinterpret_cast<uint32_t>(uintptr_t(self)),
                                           slot + 0x6D8, value, 1,
                                           *(uint8_t *)(slot + 0x348));
            self->field_08 = clmakecarbase_effect__006696F0(
                reinterpret_cast<uint32_t>(uintptr_t(self)), slot + 0x6D8, value, 1,
                *(uint8_t *)(slot + 0x348));
            if (self->field_08 != 0)
                *reinterpret_cast<uint8_t *>(uintptr_t(self->field_08) + 9) = 1;
        }
        self->field_A8 = entry;
    }

    // Matrix path: [self+0x0]->+0xCC->+0x7C->+0x4 is the reference float;
    // the two 4x4 blocks at [esp+0xB0] are filled with 0/1 and the reference
    // value, then transformed through 0x00837340 and 0x00837CA0 and copied to
    // +0x2AC and +0x2EC.
    const uint32_t object = *reinterpret_cast<uint32_t *>(uintptr_t(self));
    const uint32_t chain = *reinterpret_cast<uint32_t *>(uintptr_t(object) + 0xCC);
    const uint32_t vector = *reinterpret_cast<uint32_t *>(uintptr_t(chain) + 0x7C);
    const float reference = *reinterpret_cast<float *>(uintptr_t(vector) + 4);
    (void)reference;

    float block[16] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};
    const uint32_t handle = self->field_08;
    if (handle != 0) {
        *reinterpret_cast<float *>(uintptr_t(handle) + 0x58) = reference;
        // the second 4x4 block is built from 1.0 and the transformed vector
        camera_effect_transform_batch(reinterpret_cast<uint32_t>(uintptr_t(self)), block);
        vec3_transform_affine(block, block, block);
        std::memcpy(reinterpret_cast<uint8_t *>(self) + 0x2AC, block, sizeof(block));
    } else {
        std::memcpy(reinterpret_cast<uint8_t *>(self) + 0x2AC, block, sizeof(block));
    }

    // Second half: same shape with the +0xC object, copied to +0x2EC.
    float block2[16] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};
    const uint32_t handle2 = self->field_0C;
    if (handle2 != 0) {
        *reinterpret_cast<float *>(uintptr_t(handle2) + 0x58) = reference;
        camera_effect_transform_batch(reinterpret_cast<uint32_t>(uintptr_t(self)), block2);
        vec3_transform_affine(block2, block2, block2);
        std::memcpy(reinterpret_cast<uint8_t *>(self) + 0x2EC, block2, sizeof(block2));
    } else {
        std::memcpy(reinterpret_cast<uint8_t *>(self) + 0x2EC, block2, sizeof(block2));
    }

    // Conditional state notifications (predicates read the object flags).
    if (effect_state_predicate_b_0066A710(reinterpret_cast<uint32_t>(uintptr_t(self))) == 0 &&
        params.field_0C != 0x186) {
        set_field_0x9_006697D0(reinterpret_cast<uint32_t>(uintptr_t(self)), params.field_0C, 5);
    }
    if (effect_state_predicate_0066A6F0(reinterpret_cast<uint32_t>(uintptr_t(self))) == 0 &&
        params.field_1C != 0x186) {
        set_field_0x9_006697D0(reinterpret_cast<uint32_t>(uintptr_t(self)), params.field_1C, 6);
    }
    alias_of_car_state_slot_array_get_00658F50(reinterpret_cast<uint32_t>(uintptr_t(self)));
    self->field_32C = params.field_00;
    self->field_330 = params.field_04;
    self->field_334 = params.field_08;
    self->field_338 = params.field_0C;
    self->field_344 = params.field_10;
    self->field_33C = params.field_18;
    self->field_348 = params.field_1C;
    self->field_340 = params.field_20;
    self->field_34C = params.field_24;
    self->field_350 = params.field_28;
    self->field_354 = params.field_2C;
    self->field_358 = params.field_30;
}
    }
}
