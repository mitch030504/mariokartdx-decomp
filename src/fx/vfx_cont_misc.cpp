// vfx_cont_misc.cpp - B14-fx continuation, group `vfx`.
// Assorted vfx helpers reconstructed from the lifted bodies (lift/<VA>.c)
// following docs/validation/decomp/2026-12-17/pilot/METHOD.md.
#include "mkdx/fx/vfx_cont.h"
#include "mkdx/fx/guest/vfx.h"
namespace mkdx::fx {
// ---------------------------------------------------------------------------
// 004CDA10 array60_check_all_004CDA10   [reconstructed]
// Scans the +0x40-element array of 0x60-byte records starting at +0x2C and
// returns whether +0x28 is zero after the scan. A record is acceptable when:
//   type 0: the +0x04 owner has bit 0 at +0x130, or record+0x90 is 0 and the
//           element's first dword is < its second;
//   type 1: the owner has bit 0, or record+0xA0 is 0 and element+0x10 is 0;
//   any other type fails the scan immediately.
// @lift 004CDA10
// @this esi
// @class VfxTypeUpdate
// @branches 11
// @indirect 0
uint8_t array60_check_all_004CDA10(VfxTypeUpdate *self)
{
    const uint32_t count = self->field_40;      // +0x40
    if (!count)
        return 0;

    uint32_t *elem = reinterpret_cast<uint32_t *>(self->field_2C);  // +0x2C
    uint32_t *end = elem + count * (0x60 / 4);
    if (elem == end)
        return self->field_28 == 0;             // +0x28

    uint8_t *owner = reinterpret_cast<uint8_t *>(self->field_04);   // +0x04
    uint8_t *desc = reinterpret_cast<uint8_t *>(self->field_08);    // +0x08
    elem += 1;

    do {
        const uint32_t type = *reinterpret_cast<uint32_t *>(desc + 0x7C);
        if (!type) {
            if (owner[0x130] & 1)
                goto next;
            if (desc[0x90] != static_cast<uint8_t>(type))
                return 0;
            if (elem[0] >= elem[1])
                return 0;
        } else if (type == 1) {
            if (owner[0x130] & static_cast<uint8_t>(type))
                goto next;
            if (desc[0xA0])
                return 0;
            if (elem[0x10 / 4])
                return 0;
        } else {
            return 0;
        }
    next:
        elem += 0x60 / 4;
    } while (elem - 1 != end);

    return self->field_28 == 0;                 // +0x28
}
// ---------------------------------------------------------------------------
// 004CE530 array60_check_all_004CE530   [reconstructed]
// Same scan as 004CDA10 over the +0x3C-element array at +0x28, final
// condition +0x24.
// @lift 004CE530
// @this esi
// @class VfxTypeUpdate
// @branches 11
// @indirect 0
uint8_t array60_check_all_004CE530(VfxTypeUpdate *self)
{
    const uint32_t count = self->field_3C;      // +0x3C
    if (!count)
        return 0;

    uint32_t *elem = reinterpret_cast<uint32_t *>(self->field_28);  // +0x28
    uint32_t *end = elem + count * (0x60 / 4);
    if (elem == end)
        return self->field_24 == 0;             // +0x24

    uint8_t *owner = reinterpret_cast<uint8_t *>(self->field_04);   // +0x04
    uint8_t *desc = reinterpret_cast<uint8_t *>(self->field_08);    // +0x08
    elem += 1;

    do {
        const uint32_t type = *reinterpret_cast<uint32_t *>(desc + 0x7C);
        if (!type) {
            if (owner[0x130] & 1)
                goto next;
            if (desc[0x90] != static_cast<uint8_t>(type))
                return 0;
            if (elem[0] >= elem[1])
                return 0;
        } else if (type == 1) {
            if (owner[0x130] & static_cast<uint8_t>(type))
                goto next;
            if (desc[0xA0])
                return 0;
            if (elem[0x10 / 4])
                return 0;
        } else {
            return 0;
        }
    next:
        elem += 0x60 / 4;
    } while (elem - 1 != end);

    return self->field_24 == 0;                 // +0x24
}
// ---------------------------------------------------------------------------
// 004D0850 array60_check_all_004D0850   [reconstructed]
// Same scan over the +0x4C-element array at +0x38, record+0x8C/+0x9C,
// final condition +0x34.
// @lift 004D0850
// @this esi
// @class VfxTypeUpdate
// @branches 11
// @indirect 0
uint8_t array60_check_all_004D0850(VfxTypeUpdate *self)
{
    const uint32_t count = self->field_4C;      // +0x4C
    if (!count)
        return 0;

    uint32_t *elem = reinterpret_cast<uint32_t *>(self->field_38);  // +0x38
    uint32_t *end = elem + count * (0x60 / 4);
    if (elem == end)
        return self->field_34 == 0;             // +0x34

    uint8_t *owner = reinterpret_cast<uint8_t *>(self->field_04);   // +0x04
    uint8_t *desc = reinterpret_cast<uint8_t *>(self->field_08);    // +0x08
    elem += 1;

    do {
        const uint32_t type = *reinterpret_cast<uint32_t *>(desc + 0x78);
        if (!type) {
            if (owner[0x130] & 1)
                goto next;
            if (desc[0x8C] != static_cast<uint8_t>(type))
                return 0;
            if (elem[0] >= elem[1])
                return 0;
        } else if (type == 1) {
            if (owner[0x130] & static_cast<uint8_t>(type))
                goto next;
            if (desc[0x9C])
                return 0;
            if (elem[0x10 / 4])
                return 0;
        } else {
            return 0;
        }
    next:
        elem += 0x60 / 4;
    } while (elem - 1 != end);

    return self->field_34 == 0;                 // +0x34
}
// ---------------------------------------------------------------------------
// 004D68F0 vfx_hash_table_register_004D68F0   [reconstructed]
// Registration with stride 0x160 and base self+0x2C: the 5-dword record at
// +0x64 is copied to the stack, the kernel 004FC610 takes
// (base + j*stride, +0x08, record, +0x78 + extra) with ECX = base + i*stride.
// When +0x24 is set the second kernel 005D6580 runs with the same shape.
// @lift 004D68F0
// @this esi
// @class VfxHashReg2
// @branches 1
// @indirect 0
void vfx_hash_table_register_004D68F0(VfxHashReg2 *self, int32_t index_a, int32_t index_b,
                                      uint32_t extra)
{
    const uint32_t stride = 0x160;
    const uint32_t base = self->field_2C;       // +0x2C
    uint32_t record[5] = { self->field_64, self->field_68, self->field_6C,
                           self->field_70, self->field_74 };
    const uint32_t tail = self->field_78 + extra;   // +0x78

    guest::vfx_hash_table_register_004FC610(base + index_b * stride,  // stack arg 1 (top)
                                            self->field_08,           // stack arg 2
                                            record,                   // stack block
                                            tail);                    // stack arg after the block
    // ECX = base + index_a * stride

    if (self->field_24) {                       // +0x24
        const uint32_t offset = self->field_5C + self->field_24 * index_a;  // +0x5C
        guest::vfx_particle_update_variant_e_005D6580(base + index_b * stride,
                                                     offset,
                                                     self->field_08,
                                                     &self->field_64);
        // ECX = base + index_a * stride
    }
}
// ---------------------------------------------------------------------------
// 004C1ED0 clVfx__alloc_draw_node   [reconstructed]
// Allocates a 0x68-byte block from allocator [0xEC2B50] (vtable slot 1, args
// 0x68, 0), writes its 0x10-byte header (size 0x58), charges [0xEC2B28],
// initialises the 0x58-byte node at block+0x10 (identity-ish floats), links it
// before the list sentinel at list+0xC, copies 0x14 dwords from `src` into
// node+0x8 and increments the list count. Returns the list.
// @lift 004C1ED0
// @this ebx   (ebx = the node's backward link at the end of the lift)
// @class VfxDrawNode
// @branches 2
// @indirect 1
VfxDrawList *clVfx__alloc_draw_node(VfxDrawList *list, const uint32_t *src)
{
    void *allocator = reinterpret_cast<void *>(g_EC2B50);          // 0xEC2B50
    void **allocator_vtable = *reinterpret_cast<void ***>(allocator);
    using AllocFn = void *(*)(void *, uint32_t, uint32_t);
    void *mem = reinterpret_cast<AllocFn>(allocator_vtable[1])(allocator, 0x68, 0);
    if (!mem)
        return list;                            // the lift leaves EAX untouched

    uint32_t *header = reinterpret_cast<uint32_t *>(mem);
    header[0] = 0x58;
    header[1] = 0;
    g_EC2B28 += 0x58;                            // 0xEC2B28

    uint32_t *node = header + 4;                 // block + 0x10
    if (!node)
        return list;

    node[0x18 / 4] = 0x3F800000u;                // +0x18 = 1.0f
    VfxDrawNode *sentinel = &list->sentinel_0C;  // list + 0xC
    node[0x1C / 4] = 0;
    node[0x20 / 4] = 0;
    node[0x24 / 4] = 0;
    node[0x28 / 4] = 0;
    node[0x30 / 4] = 0;
    node[0x34 / 4] = 0;
    node[0x38 / 4] = 0;
    node[0x3C / 4] = 0;
    node[0x44 / 4] = 0;
    node[0x48 / 4] = 0;
    node[0x4C / 4] = 0;
    node[0x50 / 4] = 0;
    node[0x2C / 4] = 0x3F800000u;                // +0x2C = 1.0f
    node[0x40 / 4] = 0x3F800000u;                // +0x40 = 1.0f
    node[0x54 / 4] = 0x3F800000u;                // +0x54 = 1.0f

    VfxDrawNode *back = sentinel->prev;          // [edx]
    reinterpret_cast<VfxDrawNode *>(node)->prev = back;
    reinterpret_cast<VfxDrawNode *>(node)->next = sentinel;
    for (int i = 0; i < 0x14; ++i)               // rep movsd
        node[2 + i] = src[i];

    sentinel->prev = reinterpret_cast<VfxDrawNode *>(node);
    back->next = reinterpret_cast<VfxDrawNode *>(node);
    ++list->count_00;                           // +0x00
    return list;
}
// ---------------------------------------------------------------------------
// 004C5460 vfx_billboard_quad_copy   [reconstructed]
// When the source's +0x2C gate is set, builds a basis (008997A0) and adds a
// scaled, basis-composed vector to the three output floats:
//   s = in[0]; v = (in[2], in[3], in[4]) * s; out[i] += v[i] * basis[i].
// ABI: EAX = source, [ebp+8] = out (EBX), [ebp+0xC] = in.
// @lift 004C5460
// @branches 1
// @indirect 0
void vfx_billboard_quad_copy(void *eax_obj, float *out, const float *in)
{
    if (!reinterpret_cast<VfxQuadSrc *>(eax_obj)->flag_2C)  // +0x2C
        return;

    float basis[4];
    guest::render_basis_from_three_vec3(eax_obj, basis);     // EDI = &basis

    const float s = in[0];
    float x = in[2] * s;
    float y = in[3] * s;
    float z = in[4] * s;

    x *= basis[0];
    y *= basis[1];
    z *= basis[2];

    out[0] += x;
    out[1] += y;
    out[2] += z;
}
// ---------------------------------------------------------------------------
// 00690620 clInitialDataLoad__vfx_00690620   [reconstructed]
// Preloads the 389 effect definitions into the caller's two handle arrays:
// for every record with +0x28 non-zero, a missing +0x000 handle for a
// non-NULL name is created through 005E5900(manager, name, 1, 0, +0x2C), and
// a missing +0x614 handle for a non-NULL alias through
// 005E5900(manager, alias, 1, 0, +0x30). Tracks whether anything was created
// and stores 2 (nothing created) or 1 (something created) at +0xC2C.
// @lift 00690620
// @this edi
// @class VfxHandleArray
// @branches 6
// @indirect 0
uint8_t clInitialDataLoad__vfx_00690620(VfxHandleArray *handles)
{
    clVfxManager *manager = reinterpret_cast<clVfxManager *>(g_PVFXMANAGER);  // 0xEAD0C0
    uint8_t changed = 0;                       // cl
    const uint8_t *def = reinterpret_cast<const uint8_t *>(g_A95970);  // 0xA95970
    uint32_t index = 0;

    do {
        if (def[0x28]) {
            if (!handles->handles_000[index]) {
                const uint32_t name = *reinterpret_cast<const uint32_t *>(def);
                if (name) {
                    handles->handles_000[index] =
                        static_cast<uint32_t>(guest::clVfxManager__create(
                            manager, name, 1, 0, *reinterpret_cast<const uint32_t *>(def + 0x2C)));
                    changed = 1;
                }
            }
            if (!handles->handles_614[index]) {
                const uint32_t alias = *reinterpret_cast<const uint32_t *>(def + 4);
                if (alias) {
                    handles->handles_614[index] =
                        static_cast<uint32_t>(guest::clVfxManager__create(
                            manager, alias, 1, 0, *reinterpret_cast<const uint32_t *>(def + 0x30)));
                    changed = 1;
                }
            }
        }
        def += 0x34;
        ++index;
    } while (static_cast<int32_t>(reinterpret_cast<uintptr_t>(def)) < static_cast<int32_t>(g_A9A874));  // 0xA9A874, signed

    uint32_t result = (changed == 0) ? 1u : 0u; // sete al
    ++result;                                  // inc eax
    handles->field_C2C = result;                // +0xC2C
    return static_cast<uint8_t>(result);
}
// ---------------------------------------------------------------------------
// 008A3DF0 vfx__helper_008A3DF0   [reconstructed]
// Compacts a list of sort entries: after sorting the range
// (008A42F0, which is passed an *uninitialised* stack dword - preserved), it
// merges adjacent entries with equal +0x20 keys (accumulating +0x14 into
// +0x10 and counting merged entries at +0x1C), keeping the survivors packed
// from the front, and stores the new count at +0x08.
// @lift 008A3DF0
// @this esi
// @class VfxCompactList
// @branches 4
// @indirect 0
void vfx__helper_008A3DF0(VfxCompactList *self)
{
    if (static_cast<int32_t>(self->count_08) <= 1)  // +0x08
        return;

    uint32_t *begin = self->begin_04;               // +0x04
    const uint32_t count = self->count_08;
    uint32_t uninitialised;                        // [ebp-4] is read before it is written
    guest::sort_objects_b(begin, begin + count, count, uninitialised);

    VfxSortEntry *first = reinterpret_cast<VfxSortEntry *>(begin[0]);
    uint32_t kept = 0;
    if (static_cast<int32_t>(self->count_08) > 1) {
        uint32_t i = 1;
        do {
            VfxSortEntry *entry = reinterpret_cast<VfxSortEntry *>(begin[i]);
            if (first->field_20 == entry->field_20) {   // +0x20
                ++first->field_1C;                     // +0x1C
                first->field_10 += first->field_14;     // +0x10, +0x14
            } else {
                ++kept;
                begin[kept] = reinterpret_cast<uint32_t>(entry);
                first = entry;
            }
            ++i;
        } while (static_cast<int32_t>(i) < static_cast<int32_t>(count));
    }

    self->count_08 = kept + 1;                     // +0x08
}
}
