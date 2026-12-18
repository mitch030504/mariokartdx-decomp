// B12-render continuation, render group: cached pipeline state + locale facet.
#include <cstdint>
#include "mkdx/render/RenderState.h"
namespace render {
using u32 = uint32_t;
// Reconstructed by the cont-backend pass (0x008B2F71 / 0x008B2F99).
u32* TableAAA538Set(u32* index, u32 value);
void TableAAA538Lookup(u32* index);
// @lift 00847640
// @this esi
// @class render::RenderStateCache
// @branches 3
// @indirect 3   (device vtable +0x74 / +0x68 / +0x64)
// @cc thiscall 0
//
// Re-apply the cached RS / DS / blend objects to the D3D10 device and record
// them as the cached ones. The device pointer is re-read after every call.
void ReapplyCachedState(RenderStateCache* self)
{
    void* device = mkdx::g_d3d10Device;                   // 0x00847643
    void* rs = self->rs;                                 // 0x0084764C +0xA8
    if (device) {                                        // 0x00847654
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*)>(vt[0x74 / 4])(device, rs);
        device = mkdx::g_d3d10Device;                     // 0x0084765F
    }
    uint32_t mode = self->byte44;                         // 0x00847664 +0x44
    self->cachedRS = rs;                                 // 0x00847668 +0x9C
    void* ds = self->ds;                                 // 0x0084766E +0xAC
    if (device) {                                        // 0x00847676
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, uint32_t)>(vt[0x68 / 4])(device, ds, mode);
        device = mkdx::g_d3d10Device;                     // 0x00847682
    }
    self->cachedDS = ds;                                 // 0x00847687 +0xA0
    void* blend = self->blend;                            // 0x0084768D +0xB0
    if (device) {                                        // 0x00847695
        float factors[4] = {0.0f, 0.0f, 0.0f, 0.0f};      // [ebp-0x10]
        void** vt = *reinterpret_cast<void***>(device);
        reinterpret_cast<void (*)(void*, void*, float*, int)>(vt[0x64 / 4])(
            device, blend, factors, -1);
    }
    self->cachedBlend = blend;                            // 0x008476B4 +0xA4
}
// @lift 00898750
// @branches 4
// @indirect 0
// @cc custom 1 (owner in EAX, index at [ebp+8], out in ESI, ret 4)
//
// Resolve a locale facet id. Walks owner->impl->impl and records the facet
// value at +0; the byte slot owner->base8 + index goes to out+8. When a facet
// pointer is null the AAA538 record table is locked and unlocked around the
// read (the second lock uses the address of the incoming index argument).
FacetId* LookupFacetRecord(LocaleFacetOwner* owner, u32 index, FacetId* out)
{
    void* p = owner->impl;                               // 0x00898758 [edi]
    void* value = nullptr;
    u32 lockIndex = 0;                                   // [ebp-4]
    if (p) {
        p = *reinterpret_cast<void**>(p);                 // 0x00898760
        if (p) {
            value = *reinterpret_cast<void**>(p);         // 0x0089877A
        } else {
            TableAAA538Set(&lockIndex, 3);                // 0x0089876B
            TableAAA538Lookup(&lockIndex);                // 0x00898773
        }
    }
    void* slot = static_cast<uint8_t*>(owner->base8) + index; // 0x0089877C/7F
    out->value = nullptr;                                // 0x00898782
    out->field4 = nullptr;                               // 0x00898788
    if (value) {
        value = *reinterpret_cast<void**>(value);         // 0x00898793
        if (value) {
            out->value = *reinterpret_cast<void**>(value); // 0x008987B8/BA
        } else {
            TableAAA538Set(&index, 3);                    // 0x0089879E
            TableAAA538Lookup(&index);                    // 0x008987A6
            out->field8 = slot;                           // 0x008987AB
            return out;
        }
    }
    out->field8 = slot;                                   // 0x008987BC
    return out;
}
}
