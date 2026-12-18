// vfx2_004F.cpp - B14-fx continuation 2, group `vfx`.
// Functions in the 004F range reconstructed from the lifted bodies
// (lift/<VA>.c) following docs/validation/decomp/2026-12-17/pilot/METHOD.md.
#include "mkdx/fx/vfx2.h"
namespace mkdx::fx {
// ---------------------------------------------------------------------------
// 004F5F70 vfx_particle_position_update_004F5F70   [reconstructed]
// Register ABI: ESI = owner, EDI = first element, EAX = a context pointer that
// is stored twice in the 4-dword frame passed to the owner's vtable slots 1
// and 2; [ebp+8] = end element, [ebp+0xC] = value stored for each emitted
// element, [ebp+0x10] = output cursor. Elements are 0x80 bytes. For each one:
// advance the +0x14 counter by the owner's +0x1C, decay the +0x18 float by
// (+0x1C float * owner +0x18); when the counter crosses the +0x10 value and
// the +0x20 flag is set, clamp the counter and reset the float to 1.0; when the
// counter is in (0, +0x10] emit: store the value, set +0x74, copy owner +0xE4
// to +0x24, bump the output cursor and copy owner +0x18 to +0x7C. Returns the
// number of emitted elements.
// @lift 004F5F70
// @this esi
// @class VfxParticleUpdater
// @branches 6
// @indirect 2
uint32_t vfx_particle_position_update_004F5F70(VfxParticleUpdater *self,
                                               void *ctx,
                                               VfxParticleElement *begin,
                                               VfxParticleElement *end,
                                               uint32_t value,
                                               uint32_t *out)
{
    // frame = {ctx, ctx, begin, end} ([ebp-0x18..-0xC])
    uint32_t frame[4] = {reinterpret_cast<uint32_t>(ctx),
                         reinterpret_cast<uint32_t>(ctx),
                         reinterpret_cast<uint32_t>(begin),
                         reinterpret_cast<uint32_t>(end)};

    void **vtable = *reinterpret_cast<void ***>(self);
    using NotifyFn = void (*)(VfxParticleUpdater *, uint32_t *);
    reinterpret_cast<NotifyFn>(vtable[1])(self, frame);  // ECX = self

    uint32_t emitted = 0;
    if (begin == end) {
        reinterpret_cast<NotifyFn>(vtable[2])(self, frame);  // ECX = self
        return emitted;
    }

    VfxParticleElement *element = begin;
    do {
        int32_t previous = element->field_10;              // +0x10
        int32_t current = element->field_14;               // +0x14
        float position = element->field_18;                // +0x18
        element->field_14 = current + self->field_1C;      // +0x1C
        float decay = element->field_1C * self->field_18;  // +0x1C, +0x18
        element->field_18 = position - decay;              // +0x18

        if (previous < current) {
            if (element->flag_20) {                        // +0x20
                element->field_18 = 1.0f;                  // +0x18
                element->field_14 = current - previous;    // +0x14
            }
        }

        if (element->field_14 > 0 && element->field_14 <= previous) {  // +0x14
            *out++ = value;
            element->flag_74 = 1;                         // +0x74
            element->field_24 = self->field_E4;            // +0x24 <- owner +0xE4
            ++emitted;
            element->field_7C = self->field_18;            // +0x7C <- owner +0x18
        }

        ++value;
        ++element;
    } while (element != end);

    reinterpret_cast<NotifyFn>(vtable[2])(self, frame);  // ECX = self
    return emitted;
}
}
