// vfx8_misc.cpp - B14-fx continuation 8, group `vfx`.
// Single-VA reconstructions of the B14 vfx backlog.
#include "mkdx/fx/vfx8.h"
namespace mkdx::fx {
// ---------------------------------------------------------------------------
// 004C6880 fpu_leaf_004C6880   [reconstructed]
// Billboard quad builder, the same skeleton as the 004C6360 family without
// the length/fade step: transform the position into view space, subtract the
// projected direction and add the difference back scaled by a linear range
// factor.
// Stack ABI (ret 0): [ebp+8] = position, [ebp+0xC] = config;
// ESI = matrix (rows +0x00/+0x10/+0x20/+0x30), ECX = view vector
// (+0x64..+0x70), EDX = projection matrix (4x4 at +0x90), EDI = vec4.
// The vector products are column dots: component k is one column of the
// matrix dotted with the vector (the lift reads rows 0x10 apart).
// @lift 004C6880
// @this esi
// @class VfxMatrix4
// @branches 3
// @indirect 0
void fpu_leaf_004C6880(Vec3Fields *position /* [ebp+8] EBX */,
                       VfxBillboardQuadConfig *config /* [ebp+0xC] EAX */,
                       VfxMatrix4 *matrix /* ESI */,
                       VfxViewVector *view /* ECX */,
                       VfxViewMatrix2 *proj /* EDX */,
                       VfxFloat4 *vec /* EDI */)
{
    // Gate, then `fldz; fcomp [config+0x90]`: the `test ah,1` + jne idiom is
    // "less or unordered", so it returns unless 0 >= range_90.
    if (config->gate_2D == 0)                                     // +0x2D
        return;
    if (!(0.0f >= config->range_90))                              // +0x90
        return;

    // t = M_esi^T * view + position
    float t0 = matrix->m[0x0] * view->v64 + matrix->m[0x4] * view->v68
             + matrix->m[0x8] * view->v6C + matrix->m[0xC] * view->v70;
    float t1 = matrix->m[0x1] * view->v64 + matrix->m[0x5] * view->v68
             + matrix->m[0x9] * view->v6C + matrix->m[0xD] * view->v70;
    float t2 = matrix->m[0x2] * view->v64 + matrix->m[0x6] * view->v68
             + matrix->m[0xA] * view->v6C + matrix->m[0xE] * view->v70;
    t0 += position->x;
    t1 += position->y;
    t2 += position->z;

    // u = M_proj^T * vec
    float u0 = proj->matrix_90.m[0x0] * vec->x + proj->matrix_90.m[0x4] * vec->y
             + proj->matrix_90.m[0x8] * vec->z + proj->matrix_90.m[0xC] * vec->w;
    float u1 = proj->matrix_90.m[0x1] * vec->x + proj->matrix_90.m[0x5] * vec->y
             + proj->matrix_90.m[0x9] * vec->z + proj->matrix_90.m[0xD] * vec->w;
    float u2 = proj->matrix_90.m[0x2] * vec->x + proj->matrix_90.m[0x6] * vec->y
             + proj->matrix_90.m[0xA] * vec->z + proj->matrix_90.m[0xE] * vec->w;

    // The x87 chain computes factor = (0 - range_90) / (range_94 - range_90)
    // when range_94 is ordered (not NaN); a NaN range_94 leaves factor 1.
    // With range_94 == 0 the formula is exactly 1.
    float factor = 1.0f;
    if (config->range_94 == config->range_94)                     // +0x94
        factor = (0.0f - config->range_90) / (config->range_94 - config->range_90);

    position->x += (u0 - t0) * factor;
    position->y += (u1 - t1) * factor;
    position->z += (u2 - t2) * factor;
}
// ---------------------------------------------------------------------------
// 005E6ED0 vfx_particle_buffer_helper_005E6ED0   [reconstructed]
// Tears down every buffer record of owner->list_04: for each record it runs
// the vtable teardown of the two subobjects at +0x34 and +0x4C, then clears
// the four embedded lists at +0x28/+0x34/+0x40/+0x4C, freeing every node
// through the global free slot 0x943480. Finally the record list itself is
// released through 005E77F0 and the bucket table through 005E7770(8).
// Stack ABI (ret 4): [ebp+8] = owner.
// @lift 005E6ED0
// @this esi   (esi = the buffer record inside the loop)
// @class VfxBufferRecord
// @branches 10
// @indirect 4
void vfx_particle_buffer_helper_005E6ED0(VfxBufferOwner *owner)
{
    // The original keeps the live-block counter in a register and stores it
    // back after each list; modelled the same way.
    uint32_t live = g_liveBlockCount;

    auto clear_list = [&live](VfxListNode *head, uint32_t &size) {
        VfxListNode *node = head->next;
        head->next = head;
        head->prev = head;
        size = 0;
        while (node != head) {
            VfxListNode *next = node->next;
            --live;
            reinterpret_cast<void (*)(void *)>(g_freeFn_943480)(node);
            node = next;
        }
        g_liveBlockCount = live;
    };

    VfxListNode *head = owner->list_04;                           // +0x04
    for (VfxListNode *link = head->next; link != head; link = link->next) {
        VfxBufferRecord *record = reinterpret_cast<VfxBufferRecord *>(link);
        // The owner byte is stored to a stack slot and re-read as a dword;
        // the original pushes the slot's undefined upper bytes.
        uint32_t owner_byte = owner->byte_2C;                     // +0x2C
        guest::Base__vtable_init_005E84F0(*record->list_34, record->list_34, owner_byte);
        guest::Base__vtable_init_005E84F0(*record->list_4C, record->list_4C, owner_byte);
        clear_list(record->list_28, record->size_2C);              // +0x28
        clear_list(record->list_34, record->size_38);              // +0x34
        clear_list(record->list_40, record->size_44);              // +0x40
        clear_list(record->list_4C, record->size_50);              // +0x4C
    }
    guest::calls_only_get_field_0x4_005E7590_005E77F0(&owner->list_04);
    guest::hash_map_bucket_grow_005E7770(8);
}
}
