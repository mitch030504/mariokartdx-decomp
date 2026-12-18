// vfx9_state_merge.cpp - B14-fx continuation 9, group `vfx`.
// 004C24B0: the 8-case per-element size accumulator (resisted in cont-vfx7
// before VfxElementSize existed).
#include "mkdx/fx/vfx9.h"
namespace mkdx::fx {
// ---------------------------------------------------------------------------
// 004C24B0 vfx_particle_state_merge_004C24B0   [reconstructed]
// Walks the element list of a descriptor and accumulates one byte size per
// element, dispatching on the element type id. The size entry is selected per
// element by the int16 offset table at descriptor+0xC:
//   entry = (VfxElementSize *)(descriptor->size_base_8C + offset[i])
// Case sizes: 1/2 = 6 * field_28 * field_0C, 3 = 20 * field_24,
// 4 = 8 * field_BC, 5 = field_28 * field_0C, 6 = 004C2470(entry),
// 0 = 004C2300(entry), 7 = nothing. The +0xC multiplier is read as a signed
// 16-bit value by the original.
// The parameter keeps the VfxElementSize declaration of vfx7.h (the same
// guest object seen through the 004C20E0 family); this slice's richer view is
// VfxElementDescriptor, so the body reinterprets it.
// Stack ABI (ret 4): [ebp+8] = descriptor; EBX = descriptor, EDI = total.
// The byte classifier g_4C259D (4C259D) maps element type ids onto the 8-slot
// jump table g_4C257C (4C257C); its contents are
// 0, 0, 0, 0, 8, 8, 8, 1, 2, 3, 4, 5, 6, 8, 7, 7, 7, 7, 7, 7, 7, 7, 7, 8, 7.
// Type ids 4, 5, 6 and 13 select slot 8, which is past the table: the dword at
// g_4C259C (0x4C259C) is 0 in the image, so the original would jump to null.
// Jump targets: slot 0 g_4C2508 (4C2508), slot 1 g_4C250F (4C250F), slot 2
// g_4C251E (4C251E), slot 3 g_4C252D (4C252D), slot 4 g_4C2538 (4C2538),
// slot 5 g_4C2543 (4C2543), slot 6 g_4C254E (4C254E), slot 7 g_4C255A
// (4C255A, the loop increment).
// @lift 004C24B0
// @this ebx   (ebx = the descriptor, the incoming stack argument)
// @class VfxElementDescriptor
// @branches 11
// @indirect 0
int32_t vfx_particle_state_merge_004C24B0(VfxElementSize *descriptor_arg)
{
    VfxElementDescriptor *descriptor =
        reinterpret_cast<VfxElementDescriptor *>(descriptor_arg);
    if (descriptor->size_base_8C == 0)                           // +0x8C
        return 0;

    int32_t total = 0;
    // The int16 offset table starts at +0xC and is walked +2 per element.
    const int16_t *offset = &descriptor->offset_0C;               // +0x0C
    for (int32_t i = 0; i != descriptor->count_98; ++i) {         // +0x98
        VfxDrawElement *element = descriptor->list_94->array_04[i];  // +0x94
        VfxElementSize *entry = reinterpret_cast<VfxElementSize *>(
            descriptor->size_base_8C + offset[i]);
        // Byte classifier g_4C259D: 0, 0, 0, 0, 8, 8, 8, 1, 2, 3, 4, 5, 6, 8, 7, 7, 7, 7, 7, 7, 7, 7, 7, 8, 7.
        // Structured form of the jump table g_4C257C (4C257C).
        const uint8_t *type_to_case =
            reinterpret_cast<const uint8_t *>(&g_4C259D);
        switch (type_to_case[element->type_00]) {                 // +0x00
        case 0:  // g_4C2508 (4C2508): ECX = entry
            total += vfx_particle_state_merge(
                reinterpret_cast<VfxSizeAccumOwner *>(entry));
            break;
        case 1:  // g_4C250F (4C250F)
            total += 6 * (entry->field_28 * entry->field_0C);
            break;
        case 2:  // g_4C251E (4C251E)
            total += 6 * (entry->field_28 * entry->field_0C);
            break;
        case 3:  // g_4C252D (4C252D)
            total += 20 * entry->field_24;
            break;
        case 4:  // g_4C2538 (4C2538)
            total += 8 * entry->field_BC;
            break;
        case 5:  // g_4C2543 (4C2543)
            total += entry->field_28 * entry->field_0C;
            break;
        case 6:  // g_4C254E (4C254E): ESI = entry
            total += offset_from_fields_004C2470(entry);
            break;
        case 7:  // g_4C255A (4C255A): loop increment, nothing added
            break;
        default:  // slot 8: the jump-table dword at 0x4C259C is null
            break;
        }
    }
    return total;
}
}
