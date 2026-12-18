// clEffectDeferredRendering.cpp - fx batch B14-fx continuation (cont-particles),
// group `clEffectDeferredRendering`.
// Reconstructed from the lifted bodies (lift/<VA>.c) following
// docs/validation/decomp/2026-12-17/pilot/METHOD.md.
#include "mkdx/fx/clEffectDeferredRendering.h"
#include "mkdx/fx/guest/clEffectDeferredRendering.h"
namespace mkdx::fx {
using namespace guest;
// ---------------------------------------------------------------------------
// 0041D050 clEffectDeferredRendering__update   [summarized]
// difficulty hard; lifted body 474 lines; this=edi; 30 field
// offsets; 15 branches; 36 indirect dispatches.
// direct calls: material_is_cube_texture, KEEP_security_check_cookie
// guest globals: A57ABC,EAD0B0
// Lifted body: lift/0041D050.c   facts: notes/facts/0041D050.md
// ---------------------------------------------------------------------------
// 0041D020 - vtable 0x0099E37C slot 2: forward the pass block to the update
// routine 0x41D050 (the argument is popped by the callee).
// @lift 0041D020
// @this ecx
// @class clEffectDeferredRendering
// @branches 0
// @indirect 0
void clEffectDeferredRendering__vslot2(clEffectDeferredRendering *self, void *passBlock)
{
    clEffectDeferredRendering__update(self, passBlock);   // 0x41D050
}
// 0041D040 - vtable 0x0099E37C slot 10: return the current technique index.
// @lift 0041D040
// @this ecx
// @class clEffectDeferredRendering
// @branches 0
// @indirect 0
uint32_t clEffectDeferredRendering__current_technique_index(clEffectDeferredRendering *self)
{
    return self->zero_init_block_1117C[0];   // +0x1117C
}
// Guest helpers outside this slice, by registered name.
void clEffectBase__ctor(void *self);                                         // 00838B20
void KEEP_ArrayConstruct(void *dest, uint32_t elemSize, uint32_t count,
                         void *elemCtor, void *elemCtorArg);                  // 008C6920
void KEEP_ArrayUnwind(void *dest, uint32_t elemSize, uint32_t count, void *elemDtor);  // 008C69E3
void effect__member(void *self);                                             // 0041AEC0
uint32_t material_is_cube_texture(void *resource);                            // 00836F70
// 0040F810 - constructor-shaped head followed by a teardown tail: stamp the
// derived vtable, run the base helper, unwind the 7-element texture array at
// +0x10624 (stride 0x144), decrement the live-block counter, restore the base
// vtable and release the object through [0x943480]. The catalog calls this a
// vtable init; the body is destructive, so the tail is reported as it is.
// `this` arrives on the stack; ret 4.
// @lift 0040F810
// @this none   (this is [ebp+8]; no this-relative offset is read)
// @branches 0
// @indirect 1
// @delegatedGlobals 0x8F9263 (SEH scope table), 0xA57ABC (stack cookie) - SEH frame omitted
void clEffectDeferredRendering__ctor_0040F810(clEffectDeferredRendering *self)
{
    self->vtable = reinterpret_cast<void *>(kVtableClEffectDeferredRendering);  // +0x0
    effect__member(self);                                                       // 0041AEC0
    KEEP_ArrayUnwind(reinterpret_cast<uint8_t *>(self) + 0x10624, 0x144, 7,
                     reinterpret_cast<void *>(g_836B40));  // 008C69E3
    --g_liveBlockCount;
    self->vtable = reinterpret_cast<void *>(kVtableClEffectBase);  // +0x0
    using FreeFn = void (*)(void *);
    reinterpret_cast<FreeFn>(g_freeFn_943480)(self);
    // SEH epilogue (compiler scaffolding, omitted): KEEP_security_check_cookie(cookie);
}
// 00419740 - clEffectDeferredRendering constructor: runs the base ctor, builds
// the 7 embedded xelib::clTexture objects at +0x10624 (stride 0x144, element
// ctor 0x836AD0 with argument 0x836B40), stamps vtable 0x0099E37C and
// initialises the parameter block with 0.0 / 1.0 / the constant at 0x0099265C.
// `this` arrives on the stack; returns it in EAX; ret 4.
// @lift 00419740
// @this esi   (esi = [ebp+8])
// @class clEffectDeferredRendering
// @branches 0
// @indirect 0
// @delegatedGlobals 0x8F9058 (SEH scope table), 0xA57ABC (stack cookie) - SEH frame omitted
void clEffectDeferredRendering__ctor_00419740(clEffectDeferredRendering *self)
{
    clEffectBase__ctor(self);  // this in EDX
    uint8_t *textures = reinterpret_cast<uint8_t *>(self) + 0x10624;
    KEEP_ArrayConstruct(textures, 0x144, 7,
                        reinterpret_cast<void *>(g_836AD0),
                        reinterpret_cast<void *>(g_836B40));  // 008C6920
    self->vtable = reinterpret_cast<void *>(kVtableClEffectDeferredRendering);  // +0x0

    const float zero = 0.0f;
    const float one = 1.0f;
    const float constant_99265C = *reinterpret_cast<const float *>(&g_99265C);

    self->owned_ptr_10FF4 = nullptr;  // +0x10FF4

    for (uint32_t &v : self->zero_init_block_11030)  // +0x11030..0x11098
        v = 0;
    for (uint32_t &v : self->zero_init_block_110D0)  // +0x110D0..0x110E8
        v = 0;

    memset(reinterpret_cast<uint8_t *>(self) + 0x110E8, 0, 0x50);  // +0x110E8..0x11138

    for (uint32_t &v : self->zero_init_block_11138)  // +0x11138..0x11168
        v = 0;
    for (uint32_t &v : self->zero_init_block_11168)  // +0x11168..0x1117C
        v = 0;
    for (uint32_t &v : self->zero_init_block_1117C)  // +0x1117C..0x11198
        v = 0;

    self->float_params_11198[0] = zero;           // +0x11198
    self->float_params_11198[1] = constant_99265C;  // +0x1119C (0x0099265C)
    self->float_params_11198[2] = one;            // +0x111A0
    self->float_params_11198[3] = zero;           // +0x111A4
    self->float_params_11198[4] = zero;           // +0x111A8
    self->float_params_11198[5] = zero;           // +0x111AC

    for (uint32_t &v : self->owned_ptr_block_111B4)  // +0x111B4..0x111C4
        v = 0;
    for (uint32_t &v : self->zero_init_block_111C4)  // +0x111C4..0x111D0
        v = 0;

    self->unit_scale_111D0[0] = one;   // +0x111D0
    self->unit_scale_111D0[1] = one;   // +0x111D4
    for (float &v : self->zero_floats_111D8)  // +0x111D8..0x111E8
        v = zero;
    for (uint32_t &v : self->zero_init_block_111E8)  // +0x111E8..0x11200
        v = 0;
    for (uint32_t &v : self->zero_init_block_11200)  // +0x11200..0x11208
        v = 0;
    self->mrt_slot = 0;  // +0x11208

    // SEH epilogue (compiler scaffolding, omitted): KEEP_security_check_cookie(cookie);
}
// 0041CFD0 - forward the parameter block to two interface objects: the first
// dword of the argument goes through [+0x10F34]'s slot 0x64; the dword at
// +0x14 is stored at +0x11158; and a selected dword (arg+0x18, else +0x11200,
// else +0x111FC) goes through [+0x10F30]'s slot 0x74. ret 4.
// @lift 0041CFD0
// @this esi   (esi = ecx at entry)
// @class clEffectDeferredRenderingParams
// @branches 2
// @indirect 2
void clEffectDeferredRendering__set_params_0041CFD0(
    clEffectDeferredRenderingParams *self, const uint8_t *arg)
{
    const uint32_t value_00 = *reinterpret_cast<const uint32_t *>(arg);       // [edi]
    void *iface = self->interface_ptr_10F34;                                  // +0x10F34
    void **table = *reinterpret_cast<void ***>(iface);
    using SlotFn = void (*)(void *owner, uint32_t value);
    reinterpret_cast<SlotFn>(table[0x64 / 4])(iface, value_00);

    self->param_11158 = *reinterpret_cast<const uint32_t *>(arg + 0x14);      // +0x11158

    uint32_t selected = *reinterpret_cast<const uint32_t *>(arg + 0x18);
    if (selected == 0) {
        selected = self->param_11200;                                        // +0x11200
        if (selected == 0)
            selected = self->param_111FC;                                    // +0x111FC
    }

    void *target = self->interface_ptr_10F30;                                // +0x10F30
    void **targetTable = *reinterpret_cast<void ***>(target);
    reinterpret_cast<SlotFn>(targetTable[0x74 / 4])(target, selected);
}
// 0041D050 - clEffectDeferredRendering::update: rebinds the deferred-rendering
// interface table (+0x10F0C..+0x10FB0) from the parameter block and rebuilds
// the mode mask at +0x1115C. Every binding is a two-argument virtual call
// (iface, value) on the interface object stored at the +0x10Fxx field: slots
// 0x64/0x6C/0x74 take pointers or floats, slot 0x84 a float. The interface
// pointers live in corpus reserved spans, so they are indexed by their proven
// offsets. `this` is EDI; the stack cookie reads [0xA57ABC] (SEH omitted).
// @lift 0041D050
// @this edi
// @class clEffectDeferredRenderingParams
// @branches 24
// @indirect 36
void clEffectDeferredRendering__update_0041D050(
    clEffectDeferredRenderingParams *self, DeferredUpdateParams *source)
{
    using SlotValueFn = void (*)(void *iface, uintptr_t value);
    using SlotFloatFn = void (*)(void *iface, float value);

    uint8_t *const group_0C = self->_reserved_10F0C;    // +0x10F0C..0x10F30
    uint8_t *const group_64 = self->_reserved_10F64;    // +0x10F64..0x10F94
    uint8_t *const group_A4 = self->_reserved_10FA4;    // +0x10FA4..0x10FB4
    uint8_t *const mode_1115C = self->_reserved_1115C;  // +0x1115C..0x111FC
    SceneRootView *const scene =
        reinterpret_cast<SceneRootView *>(g_PSCENEROOT);  // [0xEAD0B0]

    auto iface = [](uint8_t *group, uint32_t offset) {
        return *reinterpret_cast<void **>(group + offset);
    };
    auto bind = [](void *target, uintptr_t value, uint32_t slot) {
        void **table = *reinterpret_cast<void ***>(target);
        reinterpret_cast<SlotValueFn>(table[slot / 4])(target, value);
    };
    auto bind_float = [](void *target, float value, uint32_t slot) {
        void **table = *reinterpret_cast<void ***>(target);
        reinterpret_cast<SlotFloatFn>(table[slot / 4])(target, value);
    };

    const uintptr_t frame = reinterpret_cast<uintptr_t>(&frame);
    const uintptr_t stack_cookie = static_cast<uintptr_t>(g_A57ABC) ^ frame;  // [0xA57ABC]
    (void)stack_cookie;

    uint32_t *const flags = reinterpret_cast<uint32_t *>(mode_1115C);
    *flags = 0;  // +0x1115C

    uint32_t v_34 = 0;  // [ebp-0x34]
    uint32_t v_40 = 0;  // [ebp-0x40]
    uint32_t v_38 = 0;  // [ebp-0x38]
    uint32_t v_3C = 0;  // [ebp-0x3C]
    uint32_t v_2C = 0;  // [ebp-0x2C]
    uint32_t v_30 = 0;  // [ebp-0x30]

    // ---- object block: five interfaces fed from object_00 ----------------
    if (source->object_00) {
        bind(iface(group_0C, 0x0C), reinterpret_cast<uintptr_t>(source->object_00), 0x6C);       // 10F18
        bind(iface(group_0C, 0x10), reinterpret_cast<uintptr_t>(source->object_00) + 0x10, 0x6C); // 10F1C
        bind(iface(group_0C, 0x08), reinterpret_cast<uintptr_t>(source->object_00) + 0x30, 0x6C); // 10F14
        bind_float(iface(group_0C, 0x14),
                   *reinterpret_cast<float *>(reinterpret_cast<uint8_t *>(source->object_00) + 0x20),
                   0x64);  // 10F20
        bind_float(iface(group_0C, 0x18),
                   *reinterpret_cast<float *>(reinterpret_cast<uint8_t *>(source->object_00) + 0x40),
                   0x64);  // 10F24
    }

    // ---- two vectors, or the raw source vectors when mode_24 == 1 --------
    float one_vec[4];   // [ebp-0x24]
    float zero_vec[4];  // [ebp-0x14]
    for (int i = 0; i < 4; ++i) {
        one_vec[i] = 1.0f;
        zero_vec[i] = 0.0f;
    }
    if (source->mode_24 == 1) {
        bind(iface(group_0C, 0x1C), reinterpret_cast<uintptr_t>(&source->vector_04), 0x6C);  // 10F28
        bind(iface(group_0C, 0x20), reinterpret_cast<uintptr_t>(&source->vector_14), 0x6C);  // 10F2C
    } else {
        bind(iface(group_0C, 0x1C), reinterpret_cast<uintptr_t>(one_vec), 0x6C);   // 10F28
        bind(iface(group_0C, 0x20), reinterpret_cast<uintptr_t>(zero_vec), 0x6C);  // 10F2C
    }

    // ---- pass target: resource_58, or the zero vector ---------------------
    void *pass_target = source->resource_58;  // +0x58
    if (!pass_target)
        pass_target = zero_vec;
    bind(iface(group_0C, 0x04), reinterpret_cast<uintptr_t>(pass_target), 0x6C);  // 10F10

    if (source->mode_64 == 1)  // +0x64
        v_34 = 1;

    // ---- six resource blocks: cube texture picks the first interface, a
    // non-cube the second; a null resource binds both scene targets --------
    auto bind_resource = [&](void *resource, uint32_t cube_offset,
                             uint32_t flat_offset, void *scene_primary,
                             void *scene_secondary) -> bool {
        if (resource) {
            const bool cube = material_is_cube_texture(resource) != 0;
            const uintptr_t handle = *reinterpret_cast<uintptr_t *>(
                reinterpret_cast<uint8_t *>(resource) + 0x10C);
            bind(iface(group_0C, cube ? cube_offset : flat_offset), handle, 0x64);
            return true;
        }
        bind(iface(group_0C, flat_offset), reinterpret_cast<uintptr_t>(scene_primary), 0x64);
        bind(iface(group_0C, cube_offset), reinterpret_cast<uintptr_t>(scene_secondary), 0x64);
        return false;
    };

    if (bind_resource(source->resource_34, 0x74, 0x5C,
                      scene->resource_1414, scene->resource_169C))  // 10F80 / 10F68
        v_30 = 1;
    if (bind_resource(source->resource_38, 0x78, 0x60,
                      scene->resource_1414, scene->resource_169C))  // 10F84 / 10F6C
        v_38 = 1;
    if (bind_resource(source->resource_44, 0x7C, 0x64,
                      scene->resource_1414, scene->resource_169C))  // 10F88 / 10F70
        v_40 = 1;
    if (bind_resource(source->resource_3C, 0x80, 0x68,
                      scene->resource_12D0, scene->resource_1558)) {  // 10F8C / 10F74
        v_3C = 1;
        bind_float(iface(group_0C, 0x00), source->value_F4, 0x64);  // 10F0C
    }

    // ---- resource_40 drives one interface and a 0/1 selector ------------
    if (source->resource_40) {
        const uintptr_t handle = *reinterpret_cast<uintptr_t *>(
            reinterpret_cast<uint8_t *>(source->resource_40) + 0x10C);
        if (material_is_cube_texture(source->resource_40) != 0) {
            bind(iface(group_0C, 0x70), reinterpret_cast<uintptr_t>(scene->resource_12D0), 0x64);  // 10F7C
            bind(iface(group_64, 0x00), 0, 0x74);                                                  // 10F64
        } else {
            bind(iface(group_0C, 0x70), handle, 0x64);  // 10F7C
            bind(iface(group_64, 0x00), 1, 0x74);       // 10F64
        }
    } else {
        bind(iface(group_0C, 0x70), reinterpret_cast<uintptr_t>(scene->resource_12D0), 0x64);  // 10F7C
        bind(iface(group_64, 0x00), 0, 0x74);                                                  // 10F64
    }

    if (bind_resource(source->resource_48, 0x84, 0x6C,
                      scene->resource_1414, scene->resource_169C))  // 10F90 / 10F78
        v_2C = 1;

    // ---- tail: 10FA4..10FB0 and the id copies ---------------------------
    uint32_t *const tail = reinterpret_cast<uint32_t *>(mode_1115C);
    bind(iface(group_A4, 0x00), source->value_80, 0x84);  // 10FA4
    tail[0x10 / 4] = source->value_80;                     // +0x1116C
    tail[0x14 / 4] = source->value_70;                     // +0x11170
    tail[0x18 / 4] = source->value_8C;                     // +0x11174
    bind_float(iface(group_A4, 0x04), source->value_84 ? 1.0f : 0.0f, 0x64);  // 10FA8
    bind(iface(group_A4, 0x08), source->value_B4, 0x74);  // 10FAC
    tail[0x1C / 4] = source->value_B4;                     // +0x11178
    bind(iface(group_A4, 0x0C), source->value_B8, 0x74);  // 10FB0

    // ---- mode mask ------------------------------------------------------
    if (!v_34)
        *flags |= 0x2;
    if (!v_38)
        *flags |= 0x4;
    if (!v_40)
        *flags |= 0x8;
    if (!v_2C)
        *flags |= 0x10;
    if (!v_3C)
        *flags |= 0x20;
    if (!source->value_6C)
        *flags |= 0x80;
    if (!v_30)
        *flags |= 0x100;

    // SEH epilogue (compiler scaffolding, omitted): KEEP_security_check_cookie(cookie ^ ebp);
}
}
#include <cstring>
