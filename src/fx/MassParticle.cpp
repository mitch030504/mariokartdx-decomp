// MassParticle.cpp - fx batch B14-fx continuation (cont-particles), group `MassParticle`.
// Reconstructed from the lifted bodies (lift/<VA>.c) following
// docs/validation/decomp/2026-12-17/pilot/METHOD.md.
#include "mkdx/fx/MassParticle.h"
#include "mkdx/fx/guest/MassParticle.h"
namespace mkdx::fx {
using namespace guest;
// ---------------------------------------------------------------------------
// 005E5DF0 MassParticle__helper_005E5DF0   [summarized]
// difficulty hard; lifted body 276 lines; this=edx; 4 field
// offsets; 15 branches; 13 indirect dispatches.
// direct calls: fn_3_component_vector_arithmetic_00410120, Bm3RequestResource__helper_004BE130, vfx_curve_track_sample_005E6120, vfx_curve_vertex_build_005E6290, vfx_curve_vertex_build_b_005E6420, vfx_hash_table_register_008A7170, KEEP_ftol2
// guest globals: A17D60,EC2B34,EC2B68
// Lifted body: lift/005E5DF0.c   facts: notes/facts/005E5DF0.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005E6080 MassParticle__helper_005E6080   [summarized]
// difficulty medium; lifted body 96 lines; this=ebx; 2 field
// offsets; 0 branches; 0 indirect dispatches.
// direct calls: (none)
// guest globals: A177D8
// Lifted body: lift/005E6080.c   facts: notes/facts/005E6080.md
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// 005E9680 MassParticle__helper_005E9680   [summarized]
// difficulty hard; lifted body 426 lines; this=edx; 8 field
// offsets; 16 branches; 32 indirect dispatches.
// direct calls: MassParticle__helper, MassParticle__helper_005E6080, clTaskBase__member_005E9BB0, UpdateInfo__vtable_init_005E9E10
// guest globals: EC2B68
// Lifted body: lift/005E9680.c   facts: notes/facts/005E9680.md
// ---------------------------------------------------------------------------
// 0089C8E0 - release the two resource pairs held by the mass primitive and
// mark it released. Called from Bm3EmitterMassParticle vtable slot 3.
// @lift 0089C8E0
// @this esi   (the primitive sub-object, this+0xC at the caller)
// @class Bm3MassPrimitive9c
// @branches 5
// @indirect 2
// @delegatedGlobals 0xEC2B68 (allocator singleton read by massReleaseViaAllocator)
void massPrimitiveRelease(Bm3MassPrimitive9c *self)
{
    // +0x01 (high byte of field_00): released flag; a second pass does nothing.
    if ((self->field_00 >> 8) == 0)
        return;

    // The resource slots live in dwords_04 (+0x04..+0x74). Pairs:
    // (arg1 +0x38, arg2 +0x30) and (arg1 +0x40, arg2 +0x34), both through
    // allocator vtable slot 0x3C.
    uint32_t *slots = self->dwords_04;
    massReleaseViaAllocator(slots[0x0D], slots[0x0B], 0x3C);   // +0x38, +0x30
    massReleaseViaAllocator(slots[0x0F], slots[0x0C], 0x3C);   // +0x40, +0x34

    slots[0x08] = 1;                                          // +0x24
}
// 0089C930 - release every resource slot of the mass primitive (+0x28..+0x70)
// through the global resource allocator. Called from Bm3EmitterMassParticle
// vtable slot 4 with the primitive in EAX.
// @lift 0089C930
// @this esi   (eax at entry = the primitive sub-object)
// @class Bm3MassPrimitive9c
// @branches 19
// @indirect 19
// @delegatedGlobals 0xEC2B68 (allocator singleton read by massReleaseViaAllocator)
void massPrimitiveReleaseAll(Bm3MassPrimitive9c *self)
{
    // One (slot index, allocator vtable slot) pair per released resource, in
    // the original order. The allocator slot encodes the resource kind:
    // 0x48 for +0x28, 0x58/0x60 for the rest.
    static const struct { uint8_t index; uint8_t vtableSlot; } entries[] = {
        {0x09, 0x48},   // +0x28
        {0x0A, 0x58},   // +0x2C
        {0x0B, 0x60},   // +0x30
        {0x0C, 0x60},   // +0x34
        {0x0D, 0x60},   // +0x38
        {0x0E, 0x60},   // +0x3C
        {0x0F, 0x60},   // +0x40
        {0x10, 0x60},   // +0x44
        {0x11, 0x60},   // +0x48
        {0x12, 0x58},   // +0x4C
        {0x13, 0x58},   // +0x50
        {0x14, 0x60},   // +0x54
        {0x15, 0x58},   // +0x58
        {0x16, 0x58},   // +0x5C
        {0x17, 0x58},   // +0x60
        {0x18, 0x60},   // +0x64
        {0x19, 0x58},   // +0x68
        {0x1A, 0x58},   // +0x6C
        {0x1B, 0x58},   // +0x70
    };
    uint32_t *slots = self->dwords_04;   // +0x04 .. +0x74
    for (const auto &e : entries) {
        uint32_t resource = slots[e.index];
        if (resource != 0)
            massReleaseViaAllocator(resource, e.vtableSlot);
    }
}
// 0089DA40 - MassParticle vtable 0x00A16724 slot 2 (getter).
// @lift 0089DA40
// @this ecx
// @class Bm3EmitterMassParticle
// @branches 0
// @indirect 0
uint32_t Bm3EmitterMassParticle__get_type(Bm3EmitterMassParticle *)
{
    return 3;
}
// 0089DA50 - vtable slot 3: tear down the embedded mass primitive at +0xC.
// @lift 0089DA50
// @this ecx
// @class Bm3EmitterMassParticle
// @branches 0
// @indirect 0
void Bm3EmitterMassParticle__destroy_primitive(Bm3EmitterMassParticle *self)
{
    // 0x89DA51: esi = this + 0xC (the Bm3MassPrimitive9c sub-object)
    MassParticle__helper_0089C8E0(&self->primitive_element);
}
// 0089DA60 - vtable slot 4: proxy to the primitive at +0xC; tail call.
// @lift 0089DA60
// @this ecx
// @class Bm3EmitterMassParticle
// @branches 0
// @indirect 0
void Bm3EmitterMassParticle__primitive_query(Bm3EmitterMassParticle *self)
{
    // 0x89DA60: eax = this + 0xC; jmp 0x89C930
    MassParticle__helper_0089C930(&self->primitive_element);
}
// 0089DA70 - vtable slot 5: update the primitive with the group's current
// count (field_08) and the "visible" flag.
// @lift 0089DA70
// @this ecx
// @class Bm3EmitterMassParticle
// @branches 0
// @indirect 0
void Bm3EmitterMassParticle__update_primitive(Bm3EmitterMassParticle *self)
{
    // 0x89DA70: push 1; push [ecx+8]; push ecx+0xC; call 0x5E9680
    MassParticle__helper_005E9680(&self->primitive_element, reinterpret_cast<void *>(self->field_08), 1);
}
// 0089DA80 - vtable slot 8: predicate on the argument object's selector
// field (+0x58). The argument class is not established (see MassParticle.h).
// @lift 0089DA80
// @this ecx
// @class MassParticleTypeArg
// @branches 0
// @indirect 0
bool Bm3EmitterMassParticle__is_selector_2(MassParticleTypeArg *arg)
{
    // 0x89DA88: cmp dword ptr [ecx + 0x58], 2; sete al
    return arg->type_58 == 2;
}
// 0089DAA0 - vtable slot 6: allocate the element block for this emitter
// (thunk: the real work is 0x89EF70, called with this on the stack).
// @lift 0089DAA0
// @this ecx
// @class Bm3EmitterMassParticle
// @branches 0
// @indirect 0
void Bm3EmitterMassParticle__allocate_elements(Bm3EmitterMassParticle *self)
{
    // 0x89DAA0: push ecx; call 0x89EF70; ret 4
    MassParticle__helper_0089EF70(self);
}
// ---------------------------------------------------------------------------
// 0089DAC0 table_dispatch_0089DAC0   [summarized]
// difficulty easy; lifted body 21 lines; this=eax; 3 field
// offsets; 0 branches; 0 indirect dispatches.
// direct calls: (none)
// guest globals: -
// Lifted body: lift/0089DAC0.c   facts: notes/facts/0089DAC0.md
// ---------------------------------------------------------------------------
// 0089EF70 - allocate and construct the mass-particle element block for one
// emitter. Three 0x18C-byte elements per group, one group per registered
// emitter slot ([0xEC2AF4]); the block carries a 0x10-byte allocator header.
// @lift 0089EF70
// @this ebx   (ebx = [ebp+8]: the Bm3EmitterMassParticle)
// @class Bm3EmitterMassParticle
// @branches 6
// @indirect 1
// @delegated 0x04,0x08
bool massPrimitiveAllocateElements(Bm3EmitterMassParticle *self)
{
    const uint32_t groupCount = g_EC2AF4;          // registered emitter groups
    const uint32_t bytes = groupCount * 0x4A4;     // 3 elements * 0x18C + holes
    self->element_group_stride = 0x4A4;            // +0x108

    uint8_t *elements = nullptr;
    if (static_cast<int32_t>(bytes) > 0) {
        // Allocator singleton [0xEC2B50]: vtable slot 4 is
        // allocate(this, bytes + 0x10, 0). The 0x10-byte header stores the
        // payload size and a zero, and the payload is charged to the global
        // byte counter [0xEC2B28].
        void *allocator = reinterpret_cast<void *>(g_EC2B50);
        void **vtable = *reinterpret_cast<void ***>(&g_EC2B50);
        using AllocFn = void *(*)(void *, uint32_t, uint32_t);
        uint8_t *block = static_cast<uint8_t *>(
            reinterpret_cast<AllocFn>(vtable[1])(allocator, bytes + 0x10, 0));
        if (block == nullptr)
            return false;
        *reinterpret_cast<uint32_t *>(block) = bytes;
        *reinterpret_cast<uint32_t *>(block + 4) = 0;
        g_EC2B28 += bytes;
        elements = block + 0x10;
    }
    if (elements == nullptr)
        return false;

    self->element_block = elements;               // +0x104
    for (uint32_t i = 0; i < groupCount * 3; ++i) {
        MassParticleElement__MassParticleElement(elements, self->field_08);
        elements += 0x18C;
    }
    return true;
}
// 0089DAC0 - Bm3EmitterMassParticle vtable slot 12: address of one particle
// record. The record index is the third stack argument; the check is a
// signed compare of (stride + index*8) against the capacity dword at +0x110
// (the corpus types it float, the lift compares it as an integer). On
// success returns index_buffer (+0x10C) advanced by the current stride
// (+0x114) - the index itself is used only for the bounds check.
// @lift 0089DAC0
// @this eax
// @class Bm3EmitterMassParticle
// @branches 1
// @indirect 0
uint32_t Bm3EmitterMassParticle__element_address(
    Bm3EmitterMassParticle *self, uint32_t, uint32_t, uint32_t index, uint32_t)
{
    const uint32_t stride = self->particle_stride;          // +0x114
    const uint32_t offset = stride + index * 8;
    const int32_t capacity =
        static_cast<int32_t>(*reinterpret_cast<uint32_t *>(&self->particle_capacity));  // +0x110
    if (static_cast<int32_t>(offset) > capacity)
        return 0;
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self->index_buffer)) + stride;  // +0x10C
}
// 005E6080 - fills the per-element sample table. `out` is an implicit register
// argument (EAX): the caller (005E9680) leaves the destination buffer there.
// Each written entry is two floats:
//     weight   = acc * (1/count) + 0.5/count
//     row_base = (acc at the start of the row) * (1/count) + 0.5/count
// The inner counter and `acc` are NOT reset per outer row: the inner loop runs
// until the shared counter reaches element_capacity, so the table holds
// element_capacity entries in total and later rows only refresh row_base.
// @lift 005E6080
// @this ebx
// @class MassParticleState
// @branches 5
// @indirect 0
void MassParticle__helper_005E6080(MassParticleState *self, float *out)
{
    const int32_t count = self->element_count;                 // +0x1C
    if (count <= 0)
        return;

    // [0xA177D8] is the double 0.5: half a normalized step.
    const double half = *reinterpret_cast<const double *>(&g_A177D8);
    const float half_step = static_cast<float>(half / count);
    const float step = static_cast<float>(1.0 / count);

    int32_t acc = 0;
    int32_t written = 0;
    for (int32_t row = 0; row < count; ++row) {
        const float row_base = acc * step + half_step;
        while (written < static_cast<int32_t>(self->element_capacity)) {  // +0x10
            *out++ = acc * step + half_step;
            *out++ = row_base;
            ++acc;
            ++written;
        }
    }
}
namespace {

// 005E5E47: value+1 rounded up to a multiple of 4. The guest computes the sign
// with cdq *after* the +-3 adjustment, so negatives are rounded toward zero.
int32_t round_up_to_4(int32_t value)
{
    if (value == 0)
        return 0;
    int32_t adjusted = value > 0 ? value + 3 : value - 3;
    const int32_t sign = adjusted < 0 ? -1 : 0;  // cdq
    adjusted += sign & 3;
    return (adjusted >> 2) * 4;
}

// [ebp-0x40] in 005E5DF0: 4 key dwords + a validity byte.
struct VfxCurveSample {
    uint32_t vec[4];  // +0x00
    uint8_t valid;    // +0x10
};

} // namespace
// 005E5DF0 - mass-particle stream builder. Resolves the descriptor held in
// `resource_slot` through the registry at [0xEC2B34], registers a vfx curve
// track, derives the parameter block +0x7C..+0x98 (quad_select picks the first
// or second quadruple) and then registers/releases two resource streams
// through [0xEC2B68], emitting curve vertices for each.
// Custom convention: `resource_slot` arrives in EAX (the only register input
// besides the stack arguments); the registry object is in ECX for the virtual
// calls, and vfx_curve_vertex_build_005E6290 reads its track pointer from EDX.
// @lift 005E5DF0
// @this edx
// @class ParticleResourceVTable
// @branches 17
// @indirect 13
void MassParticle__helper(MassParticleState *self, void *curve_owner,
                          void *resource_slot, void *source_a, void *source_b,
                          void *source_c, uint8_t quad_select, uint8_t bind_select)
{
    using RegistryBindFn = uint32_t (*)(void *, const ResourceRequest *, void *);
    using RegistryLookupFn = void *(*)(void *, const void *, uint32_t);
    using RegistryReleaseFn = uint32_t (*)(void *, uint32_t);

    ParticleResourceVTable *lookup_ops =
        *reinterpret_cast<ParticleResourceVTable **>(&g_EC2B34);
    ParticleResourceVTable *bind_ops =
        *reinterpret_cast<ParticleResourceVTable **>(&g_EC2B68);
    void *const registry = reinterpret_cast<void *>(g_EC2B68);

    // eax = [eax]: the resource slot holds a descriptor pointer.
    void *descriptor = *static_cast<void **>(resource_slot);
    void *found = reinterpret_cast<RegistryLookupFn>(lookup_ops->slot_14)(
        reinterpret_cast<void *>(g_EC2B34), descriptor, 0);
    if (found)
        found = static_cast<void **>(found)[1];
    if (!found)
        return;

    VfxCurveTrackView track;  // [ebp-0x64]
    vfx_hash_table_register_008A7170(&track);

    // [ebp-0x64] (int) -> float, kept in [ebp-0xC] and fed to the vector
    // helper; the helper's result is not consumed here.
    const float sample_index = static_cast<float>(track.sample_index);
    fn_3_component_vector_arithmetic_00410120(sample_index);

    // [ebp-8] = round_up_4(ftol2() + 1); its float form is written over the
    // quad_select argument slot (the byte was already tested above).
    const int32_t aligned = round_up_to_4(KEEP_ftol2() + 1);
    const float aligned_f = static_cast<float>(aligned);

    // [0xA17D60] is the double 1/3.
    const float one_third = static_cast<float>(*reinterpret_cast<const double *>(&g_A17D60));
    if (quad_select) {
        self->param_7C = aligned_f;                  // +0x7C
        self->param_80 = sample_index * one_third;   // +0x80
        self->param_84 = track.key_scale;            // +0x84
        self->param_88 = 1.0f / aligned_f;           // +0x88
    } else {
        self->param_8C = aligned_f;                  // +0x8C
        self->param_90 = sample_index * one_third;   // +0x90
        self->param_94 = track.key_scale;            // +0x94
        self->param_98 = 1.0f / aligned_f;           // +0x98
    }

    ResourceRequest req;  // [ebp-0x1C]
    uint8_t ok = 0;       // [ebp+0xB] survives from stream A to streams B/C
    // `slot_ptr` is ESI: after stream A it is the resource object, while the
    // else paths of streams B and C overwrite it with the source pointer
    // itself - the guest really does dereference different things there.
    uint32_t *slot_ptr = nullptr;

    // ---- stream A: descriptor {0, 3, count, count} ----------------------
    req.param0 = 0;
    req.param1 = 3;
    req.param2 = static_cast<uint32_t>(self->element_count);  // +0x1C
    req.param3 = static_cast<uint32_t>(self->element_count);
    bool run_a = true;
    if (bind_select) {
        ok = static_cast<uint8_t>(reinterpret_cast<RegistryBindFn>(bind_ops->slot_54)(
            registry, &req, source_a));
        run_a = ok != 0;
    } else {
        reinterpret_cast<RegistryBindFn>(bind_ops->slot_24)(registry, &req, source_a);
    }
    if (run_a) {
        slot_ptr = static_cast<uint32_t *>(*static_cast<void **>(source_a));
        uint32_t key_data[4];  // [ebp-0x2C]
        uint8_t valid = 1;     // [ebp-0x30]
        Bm3RequestResource__helper_004BE130(key_data, slot_ptr);
        VfxCurveSample sample;  // [ebp-0x40]
        for (int i = 0; i < 4; ++i)
            sample.vec[i] = key_data[i];
        sample.valid = valid;
        if (slot_ptr)
            reinterpret_cast<RegistryReleaseFn>(bind_ops->slot_2C)(
                registry, reinterpret_cast<uint32_t>(slot_ptr));
        vfx_curve_track_sample_005E6120(self, &track, &sample);
        const uint32_t handle = *slot_ptr;
        if (handle)
            reinterpret_cast<RegistryReleaseFn>(bind_ops->slot_30)(registry, handle);
    }

    // ---- stream B: descriptor {0, 5, aligned, aligned} -------------------
    req.param0 = 0;
    req.param1 = 5;
    req.param2 = static_cast<uint32_t>(aligned);
    req.param3 = static_cast<uint32_t>(aligned);
    if (bind_select) {
        ok = static_cast<uint8_t>(reinterpret_cast<RegistryBindFn>(bind_ops->slot_54)(
            registry, &req, source_b));
    } else {
        reinterpret_cast<RegistryBindFn>(bind_ops->slot_24)(registry, &req, source_b);
        slot_ptr = static_cast<uint32_t *>(source_b);
        ok = ok;  // bl = [ebp+0xB]
    }
    if (ok) {
        uint32_t value = 0;
        if (*slot_ptr)
            value = reinterpret_cast<RegistryReleaseFn>(bind_ops->slot_2C)(registry, *slot_ptr);
        vfx_curve_vertex_build_005E6290(curve_owner, value, static_cast<uint32_t>(aligned),
                                        static_cast<uint32_t>(aligned), &track);
        const uint32_t handle = *slot_ptr;
        if (handle)
            reinterpret_cast<RegistryReleaseFn>(bind_ops->slot_30)(registry, handle);
    }

    // ---- stream C: descriptor {0, 5, aligned, aligned} -------------------
    req.param0 = 0;
    req.param1 = 5;
    req.param2 = static_cast<uint32_t>(aligned);
    req.param3 = static_cast<uint32_t>(aligned);
    if (bind_select) {
        ok = static_cast<uint8_t>(reinterpret_cast<RegistryBindFn>(bind_ops->slot_54)(
            registry, &req, source_c));
    } else {
        reinterpret_cast<RegistryBindFn>(bind_ops->slot_24)(registry, &req, source_c);
        slot_ptr = static_cast<uint32_t *>(source_c);
    }
    if (!ok)
        return;
    if (*slot_ptr)
        reinterpret_cast<RegistryReleaseFn>(bind_ops->slot_2C)(registry, *slot_ptr);
    vfx_curve_vertex_build_b_005E6420(&track, static_cast<uint32_t>(aligned),
                                      static_cast<uint32_t>(aligned));
    const uint32_t handle = *slot_ptr;
    if (handle)
        reinterpret_cast<RegistryReleaseFn>(bind_ops->slot_30)(registry, handle);
}
// 005E9680 - (re)registers the resource slots of `self` with the registry at
// [0xEC2B68] and rebuilds the particle streams. `source` supplies the stream
// counts (+0x80, +0x1AC) and key tables; bind_select picks registration
// through slots 0x44/0x54/0x5C (true) or 0x04/0x24/0x34 (false).
// The lift repeats the {1, 4, count, count, 1, 1} registration for +0x30..+0x48
// seven times; it is written once as a loop. One `ok` byte ([esp+0xF]) lives
// across the blocks: the fallback paths of the last two registrations test the
// stale value instead of a fresh result, exactly as the guest does.
// @lift 005E9680
// @this edx
// @class ParticleResourceVTable
// @branches 22
// @indirect 32
void MassParticle__helper_005E9680(MassParticleState *self,
                                   MassParticleSourceView *source,
                                   uint8_t bind_select)
{
    using RegistryBindFn = uint32_t (*)(void *, const ResourceRequest *, void *);
    using RegistryReleaseFn = uint32_t (*)(void *, uint32_t);

    ParticleResourceVTable *ops =
        *reinterpret_cast<ParticleResourceVTable **>(&g_EC2B68);
    void *const registry = reinterpret_cast<void *>(g_EC2B68);

    ResourceRequest req;
    uint8_t ok = 1;  // [esp+0xF]

    // +0x28: descriptor {capacity, 8, 0x10}, registered through 0x44 or 0x04.
    req.param0 = self->element_capacity;  // +0x10
    req.param1 = 8;
    req.param2 = 0x10;
    bool run_body = true;
    if (bind_select) {
        ok = static_cast<uint8_t>(reinterpret_cast<RegistryBindFn>(ops->slot_44)(
            registry, &req, &self->resource_28));
        run_body = ok != 0;
    } else {
        reinterpret_cast<RegistryBindFn>(ops->slot_04)(registry, &req, &self->resource_28);
    }
    if (run_body) {
        // The buffer returned by slot 0x0C is the implicit EAX argument of
        // 005E6080; when the slot is empty the guest passes null (and would
        // fault if the table loop ran).
        uint32_t buffer = 0;
        if (self->resource_28)
            buffer = reinterpret_cast<RegistryReleaseFn>(ops->slot_0C)(
                registry, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self->resource_28)));
        MassParticle__helper_005E6080(self, reinterpret_cast<float *>(buffer));
        if (self->resource_28)
            reinterpret_cast<RegistryReleaseFn>(ops->slot_10)(
                registry, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self->resource_28)));
    }

    // +0x2C: descriptor {2, 1, 0x80, 0x80}.
    req.param0 = 2;
    req.param1 = 1;
    req.param2 = 0x80;
    req.param3 = 0x80;
    if (bind_select) {
        reinterpret_cast<RegistryBindFn>(ops->slot_54)(registry, &req, &self->resource_2C);
    } else {
        reinterpret_cast<RegistryBindFn>(ops->slot_24)(registry, &req, &self->resource_2C);
    }

    // +0x30..+0x48: descriptor {1, 4, count, count, 1, 1} (lift repeats it 7x).
    void *const indexed_targets[7] = {
        &self->resource_30, &self->resource_34, &self->resource_38,
        &self->resource_3C, &self->resource_40, &self->resource_44,
        &self->resource_48,
    };
    for (void *target : indexed_targets) {
        req.param0 = 1;
        req.param1 = 4;
        req.param2 = static_cast<uint32_t>(self->element_count);
        req.param3 = static_cast<uint32_t>(self->element_count);
        req.param4 = 1;
        req.param5 = 1;
        if (bind_select) {
            reinterpret_cast<RegistryBindFn>(ops->slot_5C)(registry, &req, target);
        } else {
            reinterpret_cast<RegistryBindFn>(ops->slot_34)(registry, &req, target);
        }
    }

    // +0x4C: descriptor {0, 0, 0x100, 1}.
    req.param0 = 0;
    req.param1 = 0;
    req.param2 = 0x100;
    req.param3 = 1;
    if (bind_select) {
        ok = static_cast<uint8_t>(reinterpret_cast<RegistryBindFn>(ops->slot_54)(
            registry, &req, &self->resource_4C));
    } else {
        reinterpret_cast<RegistryBindFn>(ops->slot_24)(registry, &req, &self->resource_4C);
    }
    if (ok) {
        uint32_t handle = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self->resource_4C));
        if (handle)
            handle = reinterpret_cast<RegistryReleaseFn>(ops->slot_2C)(registry, handle);
        else
            handle = 0;
        clTaskBase__member_005E9BB0(reinterpret_cast<void *>(handle));  // this in ECX
        if (self->resource_4C)
            reinterpret_cast<RegistryReleaseFn>(ops->slot_30)(
                registry, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self->resource_4C)));
    }

    // +0x50: descriptor {0, 2, 0x100, 1}.
    req.param0 = 0;
    req.param1 = 2;
    req.param2 = 0x100;
    req.param3 = 1;
    if (bind_select) {
        ok = static_cast<uint8_t>(reinterpret_cast<RegistryBindFn>(ops->slot_54)(
            registry, &req, &self->resource_50));
    } else {
        reinterpret_cast<RegistryBindFn>(ops->slot_24)(registry, &req, &self->resource_50);
    }
    if (ok) {
        uint32_t handle = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self->resource_50));
        if (handle)
            handle = reinterpret_cast<RegistryReleaseFn>(ops->slot_2C)(registry, handle);
        else
            handle = 0;
        UpdateInfo__vtable_init_005E9E10(handle);
        if (self->resource_50)
            reinterpret_cast<RegistryReleaseFn>(ops->slot_30)(
                registry, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self->resource_50)));
    }

    // First count-driven stream: source +0x80.
    const int32_t count_80 = source->slot_count_80;  // esi = source
    if (count_80 > 0) {
        if (count_80 > 3) {
            if (count_80 == 4) {
                MassParticle__helper(
                    self, static_cast<void *>(source->resource_A4),
                    &source->resource_8C, &self->resource_58, &self->resource_5C,
                    &self->resource_60, 1, bind_select);
            }
        } else {
            // Register +0x54: descriptor {0, 4, count, count, 1, 1}.
            req.param0 = 0;
            req.param1 = 4;
            req.param2 = static_cast<uint32_t>(self->element_count);
            req.param3 = static_cast<uint32_t>(self->element_count);
            req.param4 = 1;
            req.param5 = 1;
            if (bind_select) {
                reinterpret_cast<RegistryBindFn>(ops->slot_5C)(registry, &req, &self->resource_54);
            } else {
                reinterpret_cast<RegistryBindFn>(ops->slot_34)(registry, &req, &self->resource_54);
            }
        }
    }

    // Second count-driven stream: source +0x1AC.
    const int32_t count_1AC = source->slot_count_1AC;  // esi = source
    if (count_1AC > 0) {
        if (count_1AC > 3) {
            if (count_1AC == 4) {
                MassParticle__helper(
                    self, static_cast<void *>(source->resource_1CC),
                    &source->resource_1B4, &self->resource_68, &self->resource_6C,
                    &self->resource_70, 0, bind_select);
                return;
            }
        } else {
            // Register +0x64 (EBX is advanced by 0x64): same descriptor.
            req.param0 = 0;
            req.param1 = 4;
            req.param2 = static_cast<uint32_t>(self->element_count);
            req.param3 = static_cast<uint32_t>(self->element_count);
            req.param4 = 1;
            req.param5 = 1;
            if (bind_select) {
                reinterpret_cast<RegistryBindFn>(ops->slot_5C)(registry, &req, &self->resource_64);
            } else {
                reinterpret_cast<RegistryBindFn>(ops->slot_34)(registry, &req, &self->resource_64);
            }
        }
    }
}
}
