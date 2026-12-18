// vfx6_dispatch.cpp - B14-fx continuation 6, group `vfx`.
// Type-table dispatchers reconstructed from lift/<VA>.c.
#include "mkdx/fx/vfx6.h"
namespace mkdx::fx {
// ---------------------------------------------------------------------------
// 004D0D70 vfx_element_dispatch_004D0D70   [reconstructed]
// Stack ABI (ret 8): [ebp+8] = type table, [ebp+0xC] = context.
// Walks the int16 selector words at self+0x0C (self->field_98 of them),
// resolves each element through self->field_94 (element array at +0x04), and
// dispatches on the element type id through the byte classifier g_4D0E8D
// (24 entries) and the jump table g_4D0E6C (8 slots; slot 8 is null in the
// image, the original would fault). The target address of element i is
// self->field_8C + selector[i].
// The case bodies call the vfx element writers with the target in the
// register their own ABI expects (documented per case).
// @lift 004D0D70
// @this edi
// @class VfxTypeTable
// @branches 14
// @indirect 0
void vfx_element_dispatch_004D0D70(VfxTypeTable *self,
                                   VfxElementContext *context)
{
    if (self->field_8C == 0)
        return;
    if (self->field_98 == 0)
        return;

    VfxTypeElementArray *elements =
        static_cast<VfxTypeElementArray *>(self->field_94);   // +0x94
    uint16_t *selector = &self->block_0C;                       // +0x0C
    uint32_t i = 0;
    do {
        VfxTypeElement *e = elements->items_04[i];              // +0x04
        VfxTypeElement *target = reinterpret_cast<VfxTypeElement *>(
            self->field_8C + static_cast<int32_t>(
                static_cast<int16_t>(selector[i])));            // +0x8C
        // Classifier g_4D0E8D: 00 00 00 00 08 08 08 01 02 03 04 05 06 08 07 07
        // 07 07 07 07 07 07 08 07; structured form of the jump table
        // g_4D0E6C (slots: g_4D0DC8 g_4D0DD5 g_4D0DE1 g_4D0DED g_4D0DF9
        // g_4D0E32 g_4D0E3E g_4D0E4B, slot 8 null).
        const uint8_t *type_to_case =
            reinterpret_cast<const uint8_t *>(&g_4D0E8D);      // 0x4D0E8D
        switch (type_to_case[e->type_00]) {                     // +0x00
        case 0:
            // g_4D0DC8: ECX = target
            guest::vfx_billboard_from_screen_004C46A0(target, context);
            break;
        case 1:
            // g_4D0DD5: ESI = target, EDI = context
            guest::vfx__helper(target, context);
            break;
        case 2:
            // g_4D0DE1: EAX = target, ESI = context
            guest::vfx__helper_004C4770(target, context);
            break;
        case 3:
            // g_4D0DED: EAX = target, ESI = context
            guest::get_field_0x24_004C47C0(target, context);
            break;
        case 4:
            // g_4D0DF9: ESI = context, target passed in EAX/EBX
            if (context->flag_11C != 0) {                       // +0x11C
                if (target->field_114 != 0) {                   // +0x114
                    if (target->field_BC > 0)                   // +0xBC
                        guest::vfx_particle_ground_build(target);
                    target->field_114 = 0;
                }
            }
            // ESI = target; stack: target+0xC, context
            guest::vfx__helper_004CE8D0(
                target, reinterpret_cast<uint8_t *>(target) + 0xC, context);
            break;
        case 5:
            // g_4D0E32: ESI = target, EDI = context
            guest::vfx__helper_004C4840(target, context);
            break;
        case 6:
            // g_4D0E3E: ESI = target, EDI = context
            guest::get_field_0x34_004C4890(target, context);
            break;
        default:
            // case 7 / classifier 8: nothing (g_4D0E4B, or the null slot)
            break;
        }
        ++i;
    } while (i != self->field_98);
}
}
