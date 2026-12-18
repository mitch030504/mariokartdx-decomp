// vfx11_clvfx.cpp - B14-fx continuation 11, group `vfx`.
// The clVfx instance lifecycle methods 004C0D30 (update), 004C0FA0 (draw) and
// 004C1230 (submit). All three operate on a clVfxInstance and its 0xDC state
// block; draw and submit share the camera-apply block.
#include "mkdx/fx/vfx11.h"
namespace mkdx::fx {
namespace {

// The +0x48/+0x4C pair of the instance-state block is a bit set: bit `index`
// is flags[index / divisor] & (1 << (index % divisor)). The index arithmetic
// is unsigned in the lift (`div`, edx zeroed first).
bool state_bit_test(const VfxInstanceStateView *state, uint32_t index)
{
    uint32_t word = index / state->divisor;
    uint32_t mask = 1u << (index % state->divisor);
    return (state->flags[word] & mask) != 0;
}

void state_bit_update(VfxInstanceStateView *state, uint32_t index, bool set)
{
    uint32_t word = index / state->divisor;
    uint32_t mask = 1u << (index % state->divisor);
    if (set)
        state->flags[word] |= mask;
    else
        state->flags[word] &= ~mask;
}

// Releases one reference of a {object, control} pair. The two virtual calls
// are control-block slots 0 and 1, reached only when the strong count (at +4)
// and then the weak count (at +8) drop to zero.
void ref_pair_release(VfxRefPair *pair)
{
    using VtableFn = void (*)(void *);
    VfxRefControl *control = pair->control;
    if (control == nullptr)
        return;
    pair->control = nullptr;
    if (--control->strong == 0) {
        reinterpret_cast<VtableFn>(control->vtable[0])(control);
        if (--control->weak == 0)
            reinterpret_cast<VtableFn>(control->vtable[1])(control);
    }
}

// +0x70 of the instance falls in the corpus reserved 0x6C..0x74 gap.
inline uint8_t &field_070(clVfxInstance *self)
{
    return reinterpret_cast<uint8_t *>(self)[0x70];
}

// +0x238 of the instance is the draw-layer object released through its
// vtable by 004C0CC0 (VfxInstanceExt::field_238).
inline void *&field_238(clVfxInstance *self)
{
    return *reinterpret_cast<void **>(reinterpret_cast<uint8_t *>(self) + 0x238);
}

inline float global_f32(uintptr_t addr)
{
    return *reinterpret_cast<const float *>(addr);
}

inline double global_f64(uintptr_t addr)
{
    return *reinterpret_cast<const double *>(addr);
}

// x87 unordered test (parity flag): true when either operand is NaN.
inline bool is_unordered(float a, float b)
{
    return a != a || b != b;
}

} // namespace
// ---------------------------------------------------------------------------
// 004C0D30 vfx_instance_update_004C0D30   [reconstructed]
// ECX = clVfxInstance, [ebp+8] = frame delta time (float); ret 4.
//
// 1. clamp: a delta that is not greater than 0.0 ([0xA176E0]) becomes 2.0f
//    ([0x946780], both read from the image);
// 2. clVfxState__init_asset must succeed, and state bits 2 and 5 must not both
//    be set;
// 3. clVfx__step(instance, delta) advances the effect;
// 4. the world matrix is checked (matrix_nan_check_messagebox, line 0xBB,
//    source string at 0x9B4198) and then copied through 004C07D0 + 004BEC30;
// 5. an UpdateInfo is built: its +0x18/+0x1C pair is either the fixed
//    1.0 / 0x10000 (state bit 7) or (delta, (int)(delta * 1000.0))
//    ([0xA17900] is the double 1000.0); 004C2680 copies the state's
//    field_00 object into it;
// 6. a {object, control} reference pair is taken from instance+0x230 and
//    released again; the remaining block maintains the +0x238 draw-layer
//    object and sets/clears state bit 1 from 00405AF0's result (the lift
//    reloads edi from [edi] there, so the bit update touches the state
//    block's flags/divisor pair, annotated @delegated 0x48 0x4C);
// 7. the UpdateInfo is destroyed (base vtable 0x9B41E8, then 004C1F70).
// @lift 004C0D30
// @this edi   (edi = the incoming ecx)
// @class clVfxInstance
// @delegated 0x48 0x4C
// @extra 0x238
// @branches 15
// @indirect 2
void vfx_instance_update_004C0D30(clVfxInstance *self, float delta_time)
{
    // The lift's SEH frame and stack cookie (g_A57ABC, handler g_910BE6) are
    // compiler bookkeeping and are not reconstructed.
    // 004C0D5D: fcomp qword [0xA176E0] (0.0), test ah, 0x41, jne: not greater.
    if (!(delta_time > global_f64(g_A176E0)))
        delta_time = global_f32(g_946780);                            // 2.0f

    // 004C0D76: ECX = self.
    if (!guest::clVfxState__init_asset(reinterpret_cast<VfxStateHolder *>(self)))
        return;

    VfxInstanceStateView *state =
        reinterpret_cast<VfxInstanceStateView *>(self->state);        // +0x00
    if (state_bit_test(state, 2) && state_bit_test(state, 5))
        return;

    // 004C0DCB: push self, push delta_time.
    guest::clVfx__step(self, delta_time);

    // 004C0DDF: EDX = &state->world_matrix, ESI = source string, 0xBB pushed.
    guest::matrix_nan_check_messagebox(
        0xBB, reinterpret_cast<const char *>(g_9B4198), state->world_matrix);

    float transformed[0x10];
    // 004C0DEC: ECX = &state->world_matrix, EAX = &transformed.
    guest::fpu_leaf_004C07D0(state->world_matrix, transformed);
    // 004C0DF7: ESI = state->field_00, EDX = &transformed; [field_00 + 0xC0]
    // is pushed as the copy source.
    uint8_t *owner = *reinterpret_cast<uint8_t **>(state);
    guest::mem_copy_004BEC30(transformed, owner + 0xC0);

    VfxUpdateInfo info;
    // 004C0E11: EAX = &info.
    guest::UpdateInfo__vtable_init_004BF2E0(&info);

    // 004C0E26: state bit 7 selects the fixed time pair.
    if (state_bit_test(state, 7)) {
        info.seconds_18 = 1.0f;                                      // +0x18
        info.milliseconds_1C = 0x10000;                              // +0x1C
    } else {
        info.seconds_18 = delta_time;
        double milliseconds =
            static_cast<double>(delta_time) * global_f64(g_A17900);  // 1000.0
        info.milliseconds_1C = static_cast<int32_t>(
            guest::KEEP_ftol2(milliseconds));                        // __ftol2
    }

    // 004C0E76: EAX = &info, ECX = state->field_00.
    guest::mem_copy_004C2680(&info, *reinterpret_cast<void **>(state));

    // 004C0E84: ECX = &pair, EAX = &self->pair_230. The callee zeroes the
    // pair, takes a reference on self->pair_230.control and hands it to
    // Ref_count__helper (006AA5B0); the release sequence below proves the
    // pair holds {object, control} with the strong/weak counts at +4/+8.
    VfxRefPair pair = {nullptr, nullptr};
    guest::clVfxState__set_field_4(
        reinterpret_cast<VfxStateHolder *>(&pair),
        reinterpret_cast<uint32_t *>(&self->field_230));              // +0x230
    bool has_object = pair.object != nullptr;
    ref_pair_release(&pair);

    // 004C0EC2: a live object whose dword at +4 is nonzero marks the
    // instance and goes straight to the bit update.
    VfxRefPair *self_pair = reinterpret_cast<VfxRefPair *>(&self->field_230);
    bool mark_bit = false;
    if (has_object && *reinterpret_cast<uint32_t *>(
                          static_cast<uint8_t *>(self_pair->object) + 4) != 0) {
        self->flag_23C = 1;                                          // +0x23C
        mark_bit = true;
    }

    if (!mark_bit) {
        if (self->flag_23C == 0) {
            if (field_238(self) == nullptr) {
                // 004C0EF0: operator_new(0x24) then the layer-interface
                // vtable init; a failed allocation leaves the pointer null.
                void *object = guest::operator_new(0x24);
                if (object != nullptr)
                    guest::clDrawLayerInterface__vtable_init_00405A20(object);
                field_238(self) = object;                            // +0x238
            }
            // 004C0F21: the state's +0x84 block is the argument.
            guest::line_geometry_subsystem_00405B40(
                reinterpret_cast<uint8_t *>(state) + 0x84);
            mark_bit = field_238(self) != nullptr;
        }
    }

    if (mark_bit) {
        // 004C0F30: 00405AF0 returns the byte that decides set or clear of
        // state bit 1. The lift then reloads edi from [edi]: the bit update
        // runs on the state block's field_048/field_04C pair.
        bool visible = static_cast<bool>(guest::handle_bitmap_test_00405AF0());
        VfxInstanceStateView *live =
            reinterpret_cast<VfxInstanceStateView *>(self->state);
        state_bit_update(live, 1, !visible);
    }

    // 004C0F61: destroy the UpdateInfo.
    info.vtable_00 = reinterpret_cast<void *>(g_9B41E8);
    guest::clVfx__free_draw_nodes(&info.list_04);
    // 004C0F79: KEEP_security_check_cookie(cookie) on the frame cookie.
}
// ---------------------------------------------------------------------------
// 004C0FA0 vfx_instance_draw_004C0FA0   [reconstructed]
// The single stack argument ([ebp+8], loaded into EBX) is the clVfxInstance;
// ret 4, returns the byte in AL (1 when the instance is skipped or drawn,
// 0 only from the fade-distance path).
//
// 1. field_008 == 0 returns 1;
// 2. state bit 2 is cleared; if state bit 0 or bit 1 is set, bit 2 is set
//    again and the function returns 1;
// 3. a camera parameter block is built (clAppCameraBase__ctor) and applied
//    when field_070 is set;
// 4. 0 vs cull_distance_sq: unordered skips to the fade path; otherwise the
//    squared distance between field_03C and the camera at [g_EAF4B0+0xEE8]
//    is computed by 005E1F90 and compared with cull_distance_sq: less,
//    equal or unordered goes to the fade path, greater sets state bit 2 and
//    returns 1;
// 5. fade path: 0 vs fade_distance (unordered skips); the distance is
//    checked by 008323A0; a nonzero result sets state bit 2 and returns 1,
//    otherwise the camera is applied and 0 is returned.
// @lift 004C0FA0
// @this ebx   (the object is the single stack argument, not an incoming ecx)
// @class clVfxInstance
// @extra 0x70
// @branches 11
// @indirect 0
uint8_t vfx_instance_draw_004C0FA0(clVfxInstance *self)
{
    // The lift's SEH frame and stack cookie (g_A57ABC) are compiler
    // bookkeeping and are not reconstructed.
    if (self->field_008 == 0)                                        // +0x08
        return 1;

    VfxInstanceStateView *state =
        reinterpret_cast<VfxInstanceStateView *>(self->state);        // +0x00
    state_bit_update(state, 2, false);
    if (state_bit_test(state, 0) || state_bit_test(state, 1)) {
        state_bit_update(state, 2, true);
        return 1;
    }

    uint8_t *camera_manager =
        reinterpret_cast<uint8_t *>(g_EAF4B0);                         // [0xEAF4B0]
    VfxCameraParams local_camera;
    // 004C1044: ECX = &local_camera.
    guest::clAppCameraBase__ctor(&local_camera);
    if (field_070(self) != 0) {
        uint32_t index = *reinterpret_cast<uint32_t *>(camera_manager + 0xEEC);
        // EDX = &camera[index], EAX = &local_camera.
        guest::camera_effect_state_copy(camera_manager + index * 0x1A8,
                                        &local_camera);
        index = *reinterpret_cast<uint32_t *>(camera_manager + 0xEEC);
        // EDX = &self->subobj_074, EAX = &camera[index].
        guest::camera_effect_state_copy(&self->subobj_074,
                                        camera_manager + index * 0x1A8);
        guest::clAppCameraManager__update(camera_manager);
    }

    // 004C1086: fcomp cull_distance_sq; jp on the unordered case.
    if (!is_unordered(0.0f, self->cull_distance_sq)) {              // +0x64
        // 004C109D: ECX = &self->field_03C, EAX = [camera_manager + 0xEE8].
        float distance_sq = guest::alias_of_3_component_vector_subtract_00410140_005E1F90(
            &self->field_03C,
            *reinterpret_cast<void **>(camera_manager + 0xEE8));
        // 004C10BC: float NaN check, line 0xF9, EDX = value, ECX = string.
        guest::float_nan_check_messagebox(
            0xF9, reinterpret_cast<const char *>(g_9B4198), distance_sq);
        // 004C10CD: fcompp distance vs cull, test ah, 0x41, jne: not greater.
        if (!(distance_sq > self->cull_distance_sq)) {
            state = reinterpret_cast<VfxInstanceStateView *>(self->state);
            state_bit_update(state, 2, true);
            if (field_070(self) != 0) {
                uint32_t index =
                    *reinterpret_cast<uint32_t *>(camera_manager + 0xEEC);
                guest::camera_effect_state_copy(
                    camera_manager + index * 0x1A8, &local_camera);
                index = *reinterpret_cast<uint32_t *>(camera_manager + 0xEEC);
                guest::camera_effect_state_copy(
                    &self->subobj_074, camera_manager + index * 0x1A8);
                guest::clAppCameraManager__update(camera_manager);
            }
            return 1;
        }
    }

    // L_004C1121: fade path.
    if (!is_unordered(0.0f, self->fade_distance)) {                 // +0x60
        // 004C113E: EDX = &self->field_00C, ESI = source string, 0x106 pushed.
        guest::matrix_nan_check_messagebox(
            0x106, reinterpret_cast<const char *>(g_9B4198), &self->field_00C);
        // 004C1166: ECX = [camera_manager + 0xEE8], ESI = &self->field_03C,
        // the fade distance is pushed.
        bool accepted = static_cast<bool>(guest::fpu_leaf_008323A0(
            *reinterpret_cast<void **>(camera_manager + 0xEE8),
            &self->field_03C, self->fade_distance));
        if (accepted) {
            state = reinterpret_cast<VfxInstanceStateView *>(self->state);
            state_bit_update(state, 2, true);
            if (field_070(self) != 0) {
                uint32_t index =
                    *reinterpret_cast<uint32_t *>(camera_manager + 0xEEC);
                guest::camera_effect_state_copy(
                    camera_manager + index * 0x1A8, &local_camera);
                index = *reinterpret_cast<uint32_t *>(camera_manager + 0xEEC);
                guest::camera_effect_state_copy(
                    &self->subobj_074, camera_manager + index * 0x1A8);
                guest::clAppCameraManager__update(camera_manager);
            }
            return 1;
        }
    }

    if (field_070(self) != 0) {
        uint32_t index = *reinterpret_cast<uint32_t *>(camera_manager + 0xEEC);
        guest::camera_effect_state_copy(camera_manager + index * 0x1A8,
                                        &local_camera);
        index = *reinterpret_cast<uint32_t *>(camera_manager + 0xEEC);
        guest::camera_effect_state_copy(&self->subobj_074,
                                        camera_manager + index * 0x1A8);
        guest::clAppCameraManager__update(camera_manager);
    }
    // 004C11E8: al = 0, then KEEP_security_check_cookie(cookie).
    return 0;
}
// ---------------------------------------------------------------------------
// 004C1230 vfx_instance_submit_004C1230   [reconstructed]
// ECX = clVfxInstance; no stack arguments (ret 0).
// 1. field_008 == 0 returns;
// 2. camera block: [0xEAF4B0] is the camera manager, clAppCameraBase__ctor
//    builds the local block, and field_070 gates the apply;
// 3. the draw record is submitted: 004C25C0 with ECX = state and the state's
//    field_00 pushed; [0xEC2B5C]+0xD8 is loaded into EAX (role not
//    established, it is not read by the callee's documented ABI);
// 4. the camera block is applied a second time when field_070 is set.
// @lift 004C1230
// @this edi   (edi = the incoming ecx)
// @class clVfxInstance
// @extra 0x70
// @branches 3
// @indirect 0
void vfx_instance_submit_004C1230(clVfxInstance *self)
{
    // The lift's SEH frame and stack cookie (g_A57ABC) are compiler
    // bookkeeping and are not reconstructed.
    if (self->field_008 == 0)                                        // +0x08
        return;

    uint8_t *camera_manager =
        reinterpret_cast<uint8_t *>(g_EAF4B0);                         // [0xEAF4B0]
    uint8_t *submit_record =
        reinterpret_cast<uint8_t *>(g_EC2B5C);                         // [0xEC2B5C]
    VfxCameraParams local_camera;
    // 004C1270: ECX = &local_camera.
    guest::clAppCameraBase__ctor(&local_camera);
    if (field_070(self) != 0) {
        uint32_t index = *reinterpret_cast<uint32_t *>(camera_manager + 0xEEC);
        // EDX = &camera[index], EAX = &local_camera.
        guest::camera_effect_state_copy(camera_manager + index * 0x1A8,
                                        &local_camera);
        index = *reinterpret_cast<uint32_t *>(camera_manager + 0xEEC);
        // EDX = &self->subobj_074, EAX = &camera[index].
        guest::camera_effect_state_copy(&self->subobj_074,
                                        camera_manager + index * 0x1A8);
        guest::clAppCameraManager__update(camera_manager);

        // 004C12B4: snapshot the active camera's three matrices and hand
        // them to the renderer and to the +0xE0/+0x120/+0x160 slots.
        uint8_t *camera = *reinterpret_cast<uint8_t **>(camera_manager + 0xEE8);
        float cam_world[0x10], cam_view[0x10], cam_proj[0x10];
        // ECX = camera + 0x34 / +0x74 / +0xB4, EAX = the local matrix.
        guest::fpu_leaf_004C07D0(camera + 0x34, cam_world);
        guest::fpu_leaf_004C07D0(camera + 0x74, cam_view);
        guest::fpu_leaf_004C07D0(camera + 0xB4, cam_proj);

        uint8_t *render = *reinterpret_cast<uint8_t **>(submit_record + 0x04);
        for (int i = 0; i < 0x10; ++i)
            reinterpret_cast<float *>(render + 0x30C)[i] = cam_world[i];
        for (int i = 0; i < 0x10; ++i)
            reinterpret_cast<float *>(render + 0x34C)[i] = cam_proj[i];
        guest::effect__member_008A8690(render);
        guest::clMenuAnimationBase__member_008A8710();
        // ECX = render.
        guest::vfx_param_block_reset(render);
        for (int i = 0; i < 0x10; ++i)
            reinterpret_cast<float *>(submit_record + 0xE0)[i] = cam_view[i];
        for (int i = 0; i < 0x10; ++i)
            reinterpret_cast<float *>(submit_record + 0x120)[i] = cam_world[i];
        for (int i = 0; i < 0x10; ++i)
            reinterpret_cast<float *>(submit_record + 0x160)[i] = cam_proj[i];
    }

    VfxInstanceStateView *state =
        reinterpret_cast<VfxInstanceStateView *>(self->state);        // +0x00
    // 004C136E: ECX = state, [state] is pushed; EAX = submit_record + 0xD8.
    guest::vfx_submit_record_004C25C0(
        reinterpret_cast<VfxSubmitState *>(state),
        *reinterpret_cast<void **>(state));

    if (field_070(self) != 0) {
        uint32_t index = *reinterpret_cast<uint32_t *>(camera_manager + 0xEEC);
        guest::camera_effect_state_copy(camera_manager + index * 0x1A8,
                                        &local_camera);
        index = *reinterpret_cast<uint32_t *>(camera_manager + 0xEEC);
        guest::camera_effect_state_copy(&self->subobj_074,
                                        camera_manager + index * 0x1A8);
        guest::clAppCameraManager__update(camera_manager);

        // 004C13A5: the same matrix snapshot as above, second copy.
        uint8_t *camera = *reinterpret_cast<uint8_t **>(camera_manager + 0xEE8);
        float cam_world[0x10], cam_view[0x10], cam_proj[0x10];
        guest::fpu_leaf_004C07D0(camera + 0x34, cam_world);
        guest::fpu_leaf_004C07D0(camera + 0x74, cam_view);
        guest::fpu_leaf_004C07D0(camera + 0xB4, cam_proj);
        uint8_t *render = *reinterpret_cast<uint8_t **>(submit_record + 0x04);
        for (int i = 0; i < 0x10; ++i)
            reinterpret_cast<float *>(render + 0x30C)[i] = cam_world[i];
        for (int i = 0; i < 0x10; ++i)
            reinterpret_cast<float *>(render + 0x34C)[i] = cam_proj[i];
        guest::effect__member_008A8690(render);
        guest::clMenuAnimationBase__member_008A8710();
        guest::vfx_param_block_reset(render);
        for (int i = 0; i < 0x10; ++i)
            reinterpret_cast<float *>(submit_record + 0xE0)[i] = cam_view[i];
        for (int i = 0; i < 0x10; ++i)
            reinterpret_cast<float *>(submit_record + 0x120)[i] = cam_world[i];
        for (int i = 0; i < 0x10; ++i)
            reinterpret_cast<float *>(submit_record + 0x160)[i] = cam_proj[i];
    }
    // 004C1459: KEEP_security_check_cookie(cookie).
}
}
