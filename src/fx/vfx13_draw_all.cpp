// vfx13_draw_all.cpp - B14-fx continuation 13, group `vfx`.
// 004C1470 clVfx::draw_all_instances: per-instance draw: updates the camera
// block, fills the instance state's matrix and two sub-object pointers, and
// runs the FrameBuffer init for the instance.
#include "mkdx/fx/vfx13.h"
#include "mkdx/fx/guest/vfx.h"
#include <cstring>
namespace mkdx::fx {
namespace {

// The 0x2C-byte local block at [ebp-0x1EC..-0x1C0]. Only the first six dwords
// (manager +0x2B4..0x2C8) and the four at +0x20 (instance +0x220..0x22C) are
// written; +0x18 and +0x1C are stack temporaries. 004C0830 is called with
// &field_20 at 004C16BC and with the block base at 004C18D9.
struct VfxDrawLocalBlock {
    uint32_t manager_00[6];  // -0x1EC..-0x1D4
    uint32_t field_18;      // -0x1D4
    uint32_t field_1C;      // -0x1D0
    uint32_t instance_20[4]; // -0x1CC..-0x1BC
};

inline void copy_0x40(uint32_t *dst, const uint32_t *src)
{
    std::memcpy(dst, src, 0x40);   // rep movsd, 16 dwords
}

} // namespace
// ---------------------------------------------------------------------------
// 004C1470 clVfx__draw_all_instances_004C1470   [reconstructed]
// ECX = self, [ebp+8] = arg08 (a FrameBuffer init argument); ret 4. Returns the
// byte in AL: 0 on the early outs, 1 at the end. The SEH cookie (g_A57ABC) is
// compiler bookkeeping and is not reconstructed.
//
// 1. if self+0x08 is 0 -> false; if 004C1B30(self) != 0 -> false;
// 2. state = [self]; if state->table[2/divisor] & (1 << (2 % divisor)) -> false
//    (divisor = state+0x4C, table = state+0x48);
// 3. build a camera block at [ebp-0x1B4] from [0xEAF4B0] (008314E0 ctor,
//    then 00405160 copies);
// 4. when self+0x70 != 0: copy the camera into self+0x74, update the camera
//    manager (008324F0), build three 0x40-byte matrices with 004C07D0, store
//    two into the manager (+0x30C/+0x34C) and three into the global
//    (+0xE0/+0x120/+0x160), around 008A8690/008A8710/008A87B0;
// 5. fill state+0x0C..0x38 with {state+0x94..0xA0, G, G, G, 1, 0, 0, 0, 0}
//    (G = g_992658) and, when self+0x21C != 0, the block plus 004C0830;
// 6. state+0x44 = &global+0x1F8, state+0x40 = &global+0x260;
// 7. 005EF6B0(arg08, manager, global + index*0x10 + 0xC,
//    index*0x20 + state->[0]->+0xC0, state + 4);
// 8. when self+0x70 != 0 the camera sequence runs a second time;
// 9. when self+0x21C != 0, 004C0830(&local block); return true.
// @lift 004C1470
// @this esi   (esi = the incoming ecx, the clVfx instance)
// @class VfxInstanceDrawView
// @branches 7
// @indirect 0
bool clVfx__draw_all_instances_004C1470(VfxInstanceDrawView *self, void *arg08)
{
    if (self->flag_08 == 0)                                       // +0x08
        return false;

    // 004C14B4: clVfx is-alive test, EAX = self.
    if (static_cast<uint32_t>(
            guest::clVfx__is_alive(reinterpret_cast<uintptr_t>(self))) != 0)
        return false;

    VfxInstanceStateDraw *state =
        *reinterpret_cast<VfxInstanceStateDraw **>(self);         // +0x00
    // 004C14BD: bit test on the state's table.
    if ((state->table_48[2 / state->divisor_4C] &
         (1u << (2 % state->divisor_4C))) != 0)                    // +0x48 +0x4C
        return false;

    // 004C14EB: camera block.
    uintptr_t cameraManager = g_EAF4B0;                           // 0xEAF4B0
    uint32_t camera_block[0x1A8 / 4];                              // [ebp-0x1B4]
    guest::clAppCameraBase__ctor(camera_block);

    VfxDrawGlobal *global = reinterpret_cast<VfxDrawGlobal *>(g_EC2B5C);
    VfxDrawManagerView *manager = global->manager_04;             // +0x04

    if (self->flag_70 != 0) {                                     // +0x70
        uint32_t *camera = reinterpret_cast<uint32_t *>(
            cameraManager +
            *reinterpret_cast<uint32_t *>(cameraManager + 0xEEC) * 0x1A8);
        // 00405160 with EAX = block, EDX = camera; the argument roles are
        // not established (the corpus only says it copies 24 dwords).
        guest::camera_effect_state_copy(camera_block, camera);
        guest::camera_effect_state_copy(
            camera, reinterpret_cast<uint32_t *>(&self->camera_74)); // +0x74

        guest::clAppCameraManager__update(cameraManager);

        uintptr_t sub = *reinterpret_cast<uint32_t *>(cameraManager + 0xEE8);
        uint32_t matrix_0[16];                                     // [ebp-0x274]
        uint32_t matrix_2[16];                                     // [ebp-0x2B4]
        uint32_t matrix_1[16];                                     // [ebp-0x234]
        guest::fpu_leaf_004C07D0(matrix_0, sub + 0x34);           // ECX = src, EAX = dst
        guest::fpu_leaf_004C07D0(matrix_2, sub + 0x74);
        guest::fpu_leaf_004C07D0(matrix_1, sub + 0xB4);

        copy_0x40(manager->matrix_30C, matrix_0);                  // +0x30C
        copy_0x40(manager->matrix_34C, matrix_1);                  // +0x34C

        guest::effect__member_008A8690(manager);
        guest::clMenuAnimationBase__member_008A8710(manager);
        guest::vfx_param_block_reset(manager);

        copy_0x40(global->matrix_E0, matrix_2);                    // +0xE0
        copy_0x40(global->matrix_120, matrix_0);                   // +0x120
        copy_0x40(global->matrix_160, matrix_1);                   // +0x160
    }

    // 004C15F9: the 0x2C-byte local block.
    VfxDrawLocalBlock block;
    for (int i = 0; i < 6; ++i)
        block.manager_00[i] = 0;
    for (int i = 0; i < 4; ++i)
        block.instance_20[i] = 0;

    if (self->byte_21C != 0) {                                    // +0x21C
        block.manager_00[0] = manager->field_2B4;                  // +0x2B4
        block.manager_00[1] = manager->field_2B8;                  // +0x2B8
        block.manager_00[2] = manager->field_2BC;                  // +0x2BC
        block.manager_00[3] = manager->field_2C0;                  // +0x2C0
        block.manager_00[4] = manager->field_2C4;                  // +0x2C4
        block.manager_00[5] = manager->field_2C8;                  // +0x2C8
        block.instance_20[0] = self->field_220;                    // +0x220
        block.instance_20[1] = self->field_224;                    // +0x224
        block.instance_20[2] = self->field_228;                    // +0x228
        block.instance_20[3] = self->field_22C;                    // +0x22C
        // 004C16BC: 004C0830(ECX = &block.instance_20).
        guest::alias_of_FrameBuffer__member_008A80E0_004C0830(
            &block.instance_20[0]);
    }

    // 004C16C3: matrix at state+0x0C..0x38:
    //   row 0 = state+0x94..0xA0, row 1 = (G, G, G, 1), row 2 = (0, 0, 0, 0)
    // with G = g_992658. The final four entries come from the x87 top after
    // the 004C16C1 flush, which the lift models as 0.0.
    state->byte_05 = 0;                                          // +0x05
    float G = *reinterpret_cast<float *>(&g_992658);              // 0x992658
    state->block_0C[0] = reinterpret_cast<uint32_t &>(state->floats_94[0]); // +0x94
    state->block_0C[1] = reinterpret_cast<uint32_t &>(state->floats_94[1]); // +0x98
    state->block_0C[2] = reinterpret_cast<uint32_t &>(state->floats_94[2]); // +0x9C
    state->block_0C[3] = reinterpret_cast<uint32_t &>(state->floats_94[3]); // +0xA0
    state->block_0C[4] = reinterpret_cast<uint32_t &>(G);
    state->block_0C[5] = reinterpret_cast<uint32_t &>(G);
    state->block_0C[6] = reinterpret_cast<uint32_t &>(G);
    state->block_0C[7] = 0x3F800000u;                              // 1.0f
    state->block_0C[8] = 0;                                        // 0.0f
    state->block_0C[9] = 0;                                        // 0.0f
    state->block_0C[10] = 0;                                       // 0.0f
    state->block_0C[11] = 0;                                       // 0.0f

    // 004C17A3: two sub-object addresses handed to the state.
    state->field_44 = &global->block_1F8;                          // +0x44
    state->field_40 = &global->block_260;                          // +0x40

    // 004C17B9: FrameBuffer init.
    uint32_t index = global->index_00;                             // +0x00
    uint32_t *entry = reinterpret_cast<uint32_t *>(
        reinterpret_cast<uint8_t *>(global) + index * 0x10 + 0xC); // +0x0C
    uint32_t computed = index * 0x20 +
        (*reinterpret_cast<VfxInstanceStateDraw **>(self))->field_C0; // +0xC0
    guest::FrameBuffer__vtable_init_005EF6B0(arg08, manager, entry, computed,
                                    reinterpret_cast<uint8_t *>(state) + 4);

    if (self->flag_70 != 0) {                                     // +0x70
        // 004C17F6: second camera pass.
        uint32_t *camera = reinterpret_cast<uint32_t *>(
            cameraManager +
            *reinterpret_cast<uint32_t *>(cameraManager + 0xEEC) * 0x1A8);
        guest::camera_effect_state_copy(camera, camera_block);

        guest::clAppCameraManager__update(cameraManager);

        uintptr_t sub = *reinterpret_cast<uint32_t *>(cameraManager + 0xEE8);
        uint32_t matrix_0[16];                                     // [ebp-0x274]
        uint32_t matrix_2[16];                                     // [ebp-0x2B4]
        uint32_t matrix_1[16];                                     // [ebp-0x234]
        guest::fpu_leaf_004C07D0(matrix_1, sub + 0x34);
        guest::fpu_leaf_004C07D0(matrix_0, sub + 0x74);
        guest::fpu_leaf_004C07D0(matrix_2, sub + 0xB4);

        copy_0x40(manager->matrix_30C, matrix_1);                  // +0x30C
        copy_0x40(manager->matrix_34C, matrix_0);                  // +0x34C

        guest::effect__member_008A8690(manager);
        guest::clMenuAnimationBase__member_008A8710(manager);
        guest::vfx_param_block_reset(manager);

        copy_0x40(global->matrix_E0, matrix_2);                    // +0xE0
        copy_0x40(global->matrix_120, matrix_1);                   // +0x120
        copy_0x40(global->matrix_160, matrix_0);                   // +0x160
    }

    // 004C18C7: final block commit.
    if (self->byte_21C != 0)                                      // +0x21C
        guest::alias_of_FrameBuffer__member_008A80E0_004C0830(&block);

    // 004C18E8: KEEP_security_check_cookie(g_A57ABC ^ ebp).
    guest::KEEP_security_check_cookie(g_A57ABC);
    return true;
}
}
