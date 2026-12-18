// clEffectCascadeDepthBufferShadow.cpp - fx batch B14-fx continuation
// (cont-particles), group `clEffectCascadeDepthBufferShadow`.
// Reconstructed from the lifted bodies (lift/<VA>.c) following
// docs/validation/decomp/2026-12-17/pilot/METHOD.md.
#include "mkdx/fx/clEffectCascadeDepthBufferShadow.h"
#include "mkdx/fx/guest/clEffectCascadeDepthBufferShadow.h"
namespace mkdx::fx {
using namespace guest;
// ---------------------------------------------------------------------------
// 00418C30 clEffectCascadeDepthBufferShadow__vtable_init_00418C30   [summarized]
// difficulty medium; lifted body 49 lines; this=edi; 1 field
// offsets; 1 branches; 1 indirect dispatches.
// direct calls: clTexture__vtable_init_00836B40, KEEP_ArrayUnwind
// guest globals: 625D90,8F9096,943480,99D8F4,A10394,A57ABC,EAF02C
// Lifted body: lift/00418C30.c   facts: notes/facts/00418C30.md
// ---------------------------------------------------------------------------
// 00419720 - vtable 0x0099E37C: set the parameter at +0x10764 from the
// caller's argument block (the catalog calls this a deleting destructor; the
// body dispatches the param object's vtable+0x64 with arg->[0] instead).
// @lift 00419720
// @this ecx
// @class clEffectDeferredRendering
// @branches 0
// @indirect 1
// @delegated 0x64 (vtable slot of the param object, not a field of this)
// @extra 0x10764 (corpus models no field there; raw pointer slot)
void clEffectDeferredRendering__set_param_10764(clEffectDeferredRendering *self, const uint32_t *arg)
{
    D3D10EffectVariable *param = *reinterpret_cast<D3D10EffectVariable **>(
        reinterpret_cast<uint8_t *>(self) + 0x10764);
    effectVarCall(param, 0x64, *arg);   // +0x10764, arg->[0]
}
// Guest helpers outside this slice, by registered name.
void clEffectBase__ctor(void *self);                                       // 00838B20
void clTexture__vtable_init_00836AD0(void *self);                           // 00836AD0
void clTexture__vtable_init_00836B40(void *self);                           // 00836B40
void *operator_new(uint32_t size);                                          // 00830CA0
void KEEP_ArrayConstruct(void *dest, uint32_t elemSize, uint32_t count,
                         void *elemCtor, void *elemCtorArg);                // 008C6920
void KEEP_ArrayUnwind(void *dest, uint32_t elemSize, uint32_t count, void *elemDtor);  // 008C69E3
// 00418B60 - constructor: base ctor, vtable 0x0099D8F4, embedded clTexture at
// +0x10620, scalar defaults (cascade count 3, shadow-map size 0x400), then a
// 0x4FC-byte block holding 3 elements of 0x1A8 (count at [ptr-4]) built with
// element ctor 0x008314E0 and dtor 0x00625D90; +0x1076C receives the element
// pointer (or 0 when allocation failed). `this` on the stack; returns it.
// @lift 00418B60
// @this esi   (esi = [ebp+8])
// @class clEffectCascadeDepthBufferShadow
// @branches 1
// @indirect 0
// @delegatedGlobals 0x8F90E1 (SEH scope table), 0xA57ABC (stack cookie) - SEH frame omitted
clEffectCascadeDepthBufferShadow *clEffectCascadeDepthBufferShadow__ctor(
    clEffectCascadeDepthBufferShadow *self)
{
    clEffectBase__ctor(self);  // this in EDX

    self->vtable = reinterpret_cast<void *>(g_99D8F4);  // +0x0
    clTexture__vtable_init_00836AD0(&self->shadow_texture);  // +0x10620

    self->depth_target = nullptr;    // +0x10764
    self->cascade_target = nullptr;  // +0x10768
    self->cascade_array = nullptr;   // +0x1076C
    self->cascade_count = 3;         // +0x10770
    self->shadow_map_size = 0x400;   // +0x10774
    self->cascade_index = 0;         // +0x10778

    uint8_t *block = static_cast<uint8_t *>(operator_new(0x4FC));
    if (block != nullptr) {
        *reinterpret_cast<uint32_t *>(block) = 3;  // element count at [ptr-4]
        KEEP_ArrayConstruct(block + 4, 0x1A8, 3,
                            reinterpret_cast<void *>(g_8314E0),
                            reinterpret_cast<void *>(g_625D90));  // 008C6920
        self->cascade_array = block + 4;  // +0x1076C
    }
    // SEH epilogue (compiler scaffolding, omitted): KEEP_security_check_cookie(cookie);
    return self;
}
// 00418C30 - destructor: release the cascade array (unwind 3 x 0x1A8 with
// element dtor 0x00625D90, then free the block), destroy the embedded texture
// and restore the base vtable. The catalog name (`vtable_init`) does not
// describe it. `this` on the stack; ret 4.
// @lift 00418C30
// @this edi   (edi = [ebp+8])
// @class clEffectCascadeDepthBufferShadow
// @branches 1
// @indirect 1
// @delegatedGlobals 0x8F9096 (SEH scope table), 0xA57ABC (stack cookie) - SEH frame omitted
void clEffectCascadeDepthBufferShadow__dtor(clEffectCascadeDepthBufferShadow *self)
{
    self->vtable = reinterpret_cast<void *>(g_99D8F4);  // +0x0

    uint8_t *elements = static_cast<uint8_t *>(self->cascade_array);  // +0x1076C
    if (elements != nullptr) {
        const uint32_t count = *reinterpret_cast<uint32_t *>(elements - 4);
        uint8_t *block = elements - 4;
        KEEP_ArrayUnwind(elements, 0x1A8, count,
                         reinterpret_cast<void *>(g_625D90));  // 008C69E3
        --g_liveBlockCount;
        using FreeFn = void (*)(void *);
        reinterpret_cast<FreeFn>(g_freeFn_943480)(block);
        self->cascade_array = nullptr;  // +0x1076C
    }

    clTexture__vtable_init_00836B40(&self->shadow_texture);  // +0x10620
    self->vtable = reinterpret_cast<void *>(kVtableClEffectBase);  // +0x0
}
}
