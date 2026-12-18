// vfx9_particle_update_c.cpp - B14-fx continuation 9, group `vfx`.
// The 004C3650 / 004CEFF0 template instances: the per-element draw-record
// builder of the vfx7/vfx8 particle-update families, walking an owner's
// instance-index list instead of an array of 0x1D4-byte instances.
#include "mkdx/fx/vfx9.h"
namespace mkdx::fx {
// ---------------------------------------------------------------------------
// 004C3650 Font::helper   [reconstructed]
// Per-element draw-record builder. For every instance index of
// owner->indices_C8 it derives the output cursor
// out = owner->out_base_D0 + owner->out_stride_14 * index and appends one
// variable-size record per draw element of owner->source_04, up to
// min(source->count_10, 0x40) elements, dispatching on the element type id.
// Stack ABI (ret 8): [ebp+8] = owner, [ebp+0xC] = writer context. The context
// is handed to the writers in a different register per case (ECX, EAX or EDX);
// each case comment names the register and the stack arguments exactly.
// The byte classifier g_4C37F7 (4C37F7) maps element type ids onto the 8-slot
// jump table g_4C37D4 (4C37D4); its contents are
// 0, 0, 8, 0, 8, 8, 8, 0, 0, 0, 0, 0, 0, 0, 8, 1, 2, 3, 4, 5, 6, 7, 8, 0, 8.
// Type ids 2, 4, 5, 6, 14 and 24 select slot 8, which is past the table: the
// dword at 0x4C37F4 is 0 in the image, so the original would jump to null.
// Jump targets: slot 0 g_4C37A8 (4C37A8, no record emitted), slot 1
// g_4C36E4 (4C36E4), slot 2 g_4C36FC (4C36FC), slot 3 g_4C3711 (4C3711),
// slot 4 g_4C3726 (4C3726), slot 5 g_4C373B (4C373B), slot 6 g_4C3751
// (4C3751), slot 7 g_4C3756 (4C3756).
// @lift 004C3650
// @this ebx   (ebx = the owner, the incoming stack argument)
// @class VfxDrawListWalkOwner
// @branches 15
// @indirect 0
void vfx_draw_list_build_004C3650(VfxDrawListWalkOwner *owner,
                                  VfxElementContext *context)
{
    if (owner->out_stride_14 == 0)                                // +0x14
        return;

    VfxDrawListSource *source = owner->source_04;                 // +0x04
    // limit = min(source->count_10, 0x40), signed (the original's jns on
    // count - 0x40). A negative count skips the inner walk (jle).
    int32_t limit = source->count_10;                             // +0x10
    if (limit > 0x40)
        limit = 0x40;

    for (int32_t outer = 0; outer < owner->instance_count_B8; ++outer) {  // +0xB8
        const int32_t index = owner->indices_C8[outer];           // +0xC8
        // Stack temp: zero here, filled through the writers' pointer.
        float temp = 0.0f;
        uint8_t *out = reinterpret_cast<uint8_t *>(owner->out_base_D0)  // +0xD0
                     + owner->out_stride_14 * index;
        // Computed and stored to a stack slot the original never reads back.
        (void)(owner->records_C4 + index * 0xE4);                 // +0xC4

        for (int32_t j = 0; j < limit; ++j) {
            VfxDrawElement *element = source->elements_14[j];    // +0x14
            // Byte classifier g_4C37F7: 0, 0, 8, 0, 8, 8, 8, 0, 0, 0, 0, 0, 0, 0, 8, 1, 2, 3, 4, 5, 6, 7, 8, 0, 8.
            // Structured form of the jump table g_4C37D4 (4C37D4).
            const uint8_t *type_to_case =
                reinterpret_cast<const uint8_t *>(&g_4C37F7);
            switch (type_to_case[element->type_00]) {             // +0x00
            case 0:  // g_4C37A8 (4C37A8): no record emitted
                break;
            case 1:  // g_4C36E4 (4C36E4)
                // ECX = context; stack: out, &temp
                guest::vfx_curve_billboard_quad(context,
                            reinterpret_cast<float *>(out), &temp);
                out += 0x18;
                break;
            case 2:  // g_4C36FC (4C36FC)
                // stack: element, &temp
                guest::vfx_curve_object_004DB320(element, &temp);
                out += 0x58;
                break;
            case 3:  // g_4C3711 (4C3711)
                // stack: element, &temp
                guest::vfx_curve_object_004D9C40(element, &temp);
                out += 0x4C;
                break;
            case 4:  // g_4C3726 (4C3726)
                // EAX = context; stack: element, &temp
                guest::vfx_curve_object_004DA660(context, element, &temp);
                out += 0x38;
                break;
            case 5:  // g_4C373B (4C373B)
                // EDX = context, ECX = element; stack: &temp
                guest::calls_only_vfx_curve_eval_004D9CB0(context, element, &temp);
                out += 0x14;
                break;
            case 6:  // g_4C3751 (4C3751)
                out += 0x78;
                break;
            case 7: {  // g_4C3756 (4C3756)
                VfxDrawElementView *view =
                    static_cast<VfxDrawElementView *>(element);
                if (view->flag_98 == 1) {                         // +0x98
                    // EAX = &view->transform_AC; stack: temp (the pushed ECX
                    // slot is overwritten by fstp); ECX = type id - 1.
                    VfxTransformRecord *record =
                        reinterpret_cast<VfxTransformRecord *>(out);
                    VfxVec4 *v = guest::render_object_helper_004D4490(
                        view->transform_AC, temp);
                    record->x = v->x;                             // +0x00
                    record->y = v->y;                             // +0x04
                    record->z = v->z;                             // +0x08
                    record->w = v->w;                             // +0x0C
                    record->x += record->dx;                      // +0x10
                    record->y += record->dy;                      // +0x14
                    record->z += record->dz;                      // +0x18
                }
                out += 0x20;
                break;
            }
            default:  // slot 8: the jump-table dword at 0x4C37F4 is null
                break;
            }
        }
    }
}
// ---------------------------------------------------------------------------
// 004CEFF0 vfx_curve_billboard_004CEFF0   [reconstructed]
// The same per-element draw-record builder over VfxDrawListWalkOwnerB. The
// differences from 004C3650:
//  - the source is owner+0x08, the stride owner+0xAC, the indices owner+0xB8,
//    the instance count owner+0xBC, the record array owner+0xB4 (0x80 stride)
//    and the output base owner+0xE4;
//  - the stack temp is seeded once per instance from the per-index record:
//    temp = 1.0f - record->fade_18 (x87: fld [eax+0x18]; fld1; fsubrp st(1));
//  - the classifier residual is type id - 3 (sub ecx, 3) instead of type id - 1.
// Stack ABI (ret 8): [ebp+8] = owner, [ebp+0xC] = writer context.
// The byte classifier g_4CF19D (4CF19D) maps element type ids onto the 8-slot
// jump table g_4CF17C (4CF17C); its contents are
// 0, 0, 0, 0, 8, 8, 8, 0, 0, 0, 0, 0, 0, 0, 8, 1, 2, 3, 4, 5, 6, 7, 8, 0, 0
// (the two bytes past the 25-entry table are 0xCC padding).
// Type ids 4, 5, 6 and 14 select slot 8, which is past the table.
// Jump targets: slot 0 g_4CF152 (4CF152, no record emitted), slot 1
// g_4CF08E (4CF08E), slot 2 g_4CF0A6 (4CF0A6), slot 3 g_4CF0BB (4CF0BB),
// slot 4 g_4CF0D0 (4CF0D0), slot 5 g_4CF0E5 (4CF0E5), slot 6 g_4CF0FB
// (4CF0FB), slot 7 g_4CF100 (4CF100).
// @lift 004CEFF0
// @this ebx   (ebx = the owner, the incoming stack argument)
// @class VfxDrawListWalkOwnerB
// @branches 15
// @indirect 0
void vfx_draw_list_build_004CEFF0(VfxDrawListWalkOwnerB *owner,
                                  VfxElementContext *context)
{
    if (owner->out_stride_AC == 0)                                // +0xAC
        return;

    VfxDrawListSource *source = owner->source_08;                 // +0x08
    // limit = min(source->count_10, 0x40), signed.
    int32_t limit = source->count_10;                             // +0x10
    if (limit > 0x40)
        limit = 0x40;

    for (int32_t outer = 0; outer < owner->instance_count_BC; ++outer) {  // +0xBC
        const int32_t index = owner->indices_B8[outer];           // +0xB8
        VfxIndexRecord80 *record =
            reinterpret_cast<VfxIndexRecord80 *>(owner->records_B4)  // +0xB4
            + index;                                             // stride 0x80
        // fld [eax+0x18]; fld1; fsubrp st(1); fstp [ebp-0x14]
        float temp = 1.0f - record->fade_18;                      // +0x18
        uint8_t *out = reinterpret_cast<uint8_t *>(owner->out_base_E4)  // +0xE4
                     + owner->out_stride_AC * index;

        for (int32_t j = 0; j < limit; ++j) {
            VfxDrawElement *element = source->elements_14[j];    // +0x14
            // Byte classifier g_4CF19D: 0, 0, 0, 0, 8, 8, 8, 0, 0, 0, 0, 0, 0, 0, 8, 1, 2, 3, 4, 5, 6, 7, 8, 0, 0.
            // Structured form of the jump table g_4CF17C (4CF17C).
            const uint8_t *type_to_case =
                reinterpret_cast<const uint8_t *>(&g_4CF19D);
            switch (type_to_case[element->type_00]) {             // +0x00
            case 0:  // g_4CF152 (4CF152): no record emitted
                break;
            case 1:  // g_4CF08E (4CF08E)
                // ECX = context; stack: out, &temp
                guest::vfx_curve_billboard_quad(context,
                            reinterpret_cast<float *>(out), &temp);
                out += 0x18;
                break;
            case 2:  // g_4CF0A6 (4CF0A6)
                // stack: element, &temp
                guest::vfx_curve_object_004DB320(element, &temp);
                out += 0x58;
                break;
            case 3:  // g_4CF0BB (4CF0BB)
                // stack: element, &temp
                guest::vfx_curve_object_004D9C40(element, &temp);
                out += 0x4C;
                break;
            case 4:  // g_4CF0D0 (4CF0D0)
                // EAX = context; stack: element, &temp
                guest::vfx_curve_object_004DA660(context, element, &temp);
                out += 0x38;
                break;
            case 5:  // g_4CF0E5 (4CF0E5)
                // EDX = context, ECX = element; stack: &temp
                guest::calls_only_vfx_curve_eval_004D9CB0(context, element, &temp);
                out += 0x14;
                break;
            case 6:  // g_4CF0FB (4CF0FB)
                out += 0x78;
                break;
            case 7: {  // g_4CF100 (4CF100)
                VfxDrawElementView *view =
                    static_cast<VfxDrawElementView *>(element);
                if (view->flag_98 == 1) {                         // +0x98
                    // EAX = &view->transform_AC; stack: temp (the pushed ECX
                    // slot is overwritten by fstp); ECX = type id - 3.
                    VfxTransformRecord *out_record =
                        reinterpret_cast<VfxTransformRecord *>(out);
                    VfxVec4 *v = guest::render_object_helper_004D4490(
                        view->transform_AC, temp);
                    out_record->x = v->x;                        // +0x00
                    out_record->y = v->y;                        // +0x04
                    out_record->z = v->z;                        // +0x08
                    out_record->w = v->w;                        // +0x0C
                    out_record->x += out_record->dx;              // +0x10
                    out_record->y += out_record->dy;              // +0x14
                    out_record->z += out_record->dz;              // +0x18
                }
                out += 0x20;
                break;
            }
            default:  // slot 8: past the 8-slot table
                break;
            }
        }
    }
}
}
