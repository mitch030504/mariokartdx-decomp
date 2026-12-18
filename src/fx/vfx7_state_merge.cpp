// vfx7_state_merge.cpp - B14-fx continuation 7, group `vfx`.
// The 004C20E0 / 004C2300 pair: one size accumulator in two ABIs.
#include "mkdx/fx/vfx7.h"
namespace mkdx::fx {
// ---------------------------------------------------------------------------
// 004C20E0 vfx_particle_state_merge_004C20E0   [reconstructed]
// Accumulates the byte size of every draw element of a draw-list source.
// Stack ABI (ret 4): [ebp+8] = owner.
//  - if (!owner->flag_98) return 0;
//  - total = 0; if (!owner->record_base_CC) return total;
//  - limit = min(owner->source_04->count_10, 0x40); if (!limit) return total;
//  - entry = &owner->entries_18 (a 16-bit array walked +2 per element);
//  - for (k = 0; k != limit; ++k) {
//        element = owner->source_04->elements_14[k];
//        descriptor = record_base_CC + (int16_t)*entry;
//        switch (kTypeToCase[element->type_00]) { ... }   // adds to total
//        ++entry;
//    }
//  - return total.
// The classifier g_4C2223 (0x004C2223) maps element type ids onto the 12-slot
// jump table g_4C21F0 (0x004C21F0); ids that map to 12 read the dword at
// 0x004C2220, which is 0 in the image (the original would jump to null).
// Cases: 0 -> 0x4C21C6, 1 -> 0x4C2165, 2 -> 0x4C216C, 3 -> 0x4C217B,
// 4 -> 0x4C218A, 5 -> 0x4C2195, 6 -> 0x4C21A0, 7 -> 0x4C21AB,
// 8 -> 0x4C21D4 (loop tail: no size), 9 -> 0x4C21B7,
// 10 -> 0x4C21BF, 11 -> 0x4C21CD.
// @lift 004C20E0
// @this esi   (esi = the owner argument [ebp+8])
// @class VfxSizeAccumOwner
// @branches 17
// @indirect 0
int32_t vfx_particle_state_merge_004C20E0(VfxSizeAccumOwner *owner)
{
    if (!owner->flag_98)                                        // +0x98
        return 0;

    int32_t total = 0;
    if (!owner->record_base_CC)                                 // +0xCC
        return total;

    VfxDrawListSource *source = owner->source_04;               // +0x04
    int32_t limit = source->count_10;                            // +0x10
    if (limit >= 0x40)
        limit = 0x40;
    if (!limit)
        return total;

    int16_t *entry = &owner->entries_18;                         // +0x18
    for (int32_t k = 0; k != limit; ++k) {
        VfxDrawElement *element = source->elements_14[k];       // +0x14
        VfxElementSize *descriptor = reinterpret_cast<VfxElementSize *>(
            static_cast<uintptr_t>(owner->record_base_CC) +
            static_cast<int32_t>(*entry));
        // Byte classifier g_4C2223: 00 00 0c 01 0c 0c 0c 02 03 04 05 06 07
        // 0c 08 08 08 08 08 08 08 08 0c 09 0a 0c 0c 0c 0c 08 0c 0c 0c 08 0c
        // 08 08 08 0c 0b.
        // Structured form of the jump table g_4C21F0 (0x004C21F0).
        const uint8_t *type_to_case =
            reinterpret_cast<const uint8_t *>(&g_4C2223);       // 0x004C2223
        switch (type_to_case[element->type_00]) {               // +0x00
        case 0:   // g_4C21C6 (0x4C21C6): ECX = descriptor
            total += vfx_particle_state_merge(
                reinterpret_cast<VfxSizeAccumOwner *>(descriptor));
            break;
        case 1:   // g_4C2165 (0x4C2165): ECX = descriptor
            total += vfx_particle_state_merge(
                reinterpret_cast<VfxSizeAccumOwner *>(descriptor));
            break;
        case 2:   // g_4C216C (0x4C216C): 6 * f0C * f28
            total += descriptor->field_28 * descriptor->field_0C * 6;
            break;
        case 3:   // g_4C217B (0x4C217B): 6 * f0C * f28
            total += descriptor->field_28 * descriptor->field_0C * 6;
            break;
        case 4:   // g_4C218A (0x4C218A): 20 * f24
            total += descriptor->field_24 * 20;
            break;
        case 5:   // g_4C2195 (0x4C2195): 8 * fBC
            total += descriptor->field_BC * 8;
            break;
        case 6:   // g_4C21A0 (0x4C21A0): f0C * f28
            total += descriptor->field_28 * descriptor->field_0C;
            break;
        case 7:   // g_4C21AB (0x4C21AB): ESI = descriptor
            total += offset_from_fields_004C2470(descriptor);
            break;
        case 8:   // g_4C21D4 (0x4C21D4): loop tail, no size added
            break;
        case 9:   // g_4C21B7 (0x4C21B7): stack argument = descriptor
            total += vfx_particle_state_merge_004C24B0(descriptor);
            break;
        case 10:  // g_4C21BF (0x4C21BF): ECX = descriptor
            total += vfx_particle_state_merge(
                reinterpret_cast<VfxSizeAccumOwner *>(descriptor));
            break;
        case 11:  // g_4C21CD (0x4C21CD): ECX = descriptor
            total += vfx_particle_state_merge(
                reinterpret_cast<VfxSizeAccumOwner *>(descriptor));
            break;
        default:
            // classifier 12: null jump-table entry in the image
            break;
        }
        ++entry;
    }
    return total;
}
// ---------------------------------------------------------------------------
// 004C2300 vfx_particle_state_merge   [reconstructed]
// The same size accumulator with `this` in ECX (ret 0, no stack arguments).
//  - if (!this->flag_98) return 0;
//  - total = 0; if (!this->record_base_CC) return total;
//  - limit = min(this->source_04->count_10, 0x40); if (!limit) return total;
//  - walk the 16-bit entry array at +0x18 and add each element's size.
// Recursive: cases 0, 1, 10, 11 and 12 call 004C2300 again with ECX set to the
// element descriptor.
// The classifier g_4C243F (0x004C243F) is byte-identical to g_4C2223 and maps
// onto the 12-slot jump table g_4C240C (0x004C240C); its slot 12 (0x4C243C)
// is 0. Cases: 0 -> 0x4C23E6, 1 -> 0x4C2385, 2 -> 0x4C238C, 3 -> 0x4C239B,
// 4 -> 0x4C23AA, 5 -> 0x4C23B5, 6 -> 0x4C23C0, 7 -> 0x4C23CB,
// 8 -> 0x4C23F4 (loop tail), 9 -> 0x4C23D7, 10 -> 0x4C23DF,
// 11 -> 0x4C23ED.
// @lift 004C2300
// @this ecx
// @class VfxSizeAccumOwner
// @delegated 0xC 0x24 0x28 0xBC   (ECX is reassigned to the element descriptor)
// @branches 17
// @indirect 0
int32_t vfx_particle_state_merge(VfxSizeAccumOwner *self)
{
    if (!self->flag_98)                                         // +0x98
        return 0;

    int32_t total = 0;
    if (!self->record_base_CC)                                  // +0xCC
        return total;

    VfxDrawListSource *source = self->source_04;                // +0x04
    int32_t limit = source->count_10;                            // +0x10
    if (limit >= 0x40)
        limit = 0x40;
    if (!limit)
        return total;

    int16_t *entry = &self->entries_18;                          // +0x18
    for (int32_t k = 0; k != limit; ++k) {
        VfxDrawElement *element = source->elements_14[k];       // +0x14
        VfxElementSize *descriptor = reinterpret_cast<VfxElementSize *>(
            static_cast<uintptr_t>(self->record_base_CC) +
            static_cast<int32_t>(*entry));
        // Byte classifier g_4C243F (identical bytes to g_4C2223);
        // structured form of the jump table g_4C240C (0x004C240C).
        const uint8_t *type_to_case =
            reinterpret_cast<const uint8_t *>(&g_4C243F);       // 0x004C243F
        switch (type_to_case[element->type_00]) {               // +0x00
        case 0:   // g_4C23E6 (0x4C23E6): ECX = descriptor
            total += vfx_particle_state_merge(
                reinterpret_cast<VfxSizeAccumOwner *>(descriptor));
            break;
        case 1:   // g_4C2385 (0x4C2385): ECX = descriptor
            total += vfx_particle_state_merge(
                reinterpret_cast<VfxSizeAccumOwner *>(descriptor));
            break;
        case 2:   // g_4C238C (0x4C238C): 6 * f0C * f28
            total += descriptor->field_28 * descriptor->field_0C * 6;
            break;
        case 3:   // g_4C239B (0x4C239B): 6 * f0C * f28
            total += descriptor->field_28 * descriptor->field_0C * 6;
            break;
        case 4:   // g_4C23AA (0x4C23AA): 20 * f24
            total += descriptor->field_24 * 20;
            break;
        case 5:   // g_4C23B5 (0x4C23B5): 8 * fBC
            total += descriptor->field_BC * 8;
            break;
        case 6:   // g_4C23C0 (0x4C23C0): f0C * f28
            total += descriptor->field_28 * descriptor->field_0C;
            break;
        case 7:   // g_4C23CB (0x4C23CB): ESI = descriptor
            total += offset_from_fields_004C2470(descriptor);
            break;
        case 8:   // g_4C23F4 (0x4C23F4): loop tail, no size added
            break;
        case 9:   // g_4C23D7 (0x4C23D7): stack argument = descriptor
            total += vfx_particle_state_merge_004C24B0(descriptor);
            break;
        case 10:  // g_4C23DF (0x4C23DF): ECX = descriptor
            total += vfx_particle_state_merge(
                reinterpret_cast<VfxSizeAccumOwner *>(descriptor));
            break;
        case 11:  // g_4C23ED (0x4C23ED): ECX = descriptor
            total += vfx_particle_state_merge(
                reinterpret_cast<VfxSizeAccumOwner *>(descriptor));
            break;
        default:
            // classifier 12: null jump-table entry in the image
            break;
        }
        ++entry;
    }
    return total;
}
}
