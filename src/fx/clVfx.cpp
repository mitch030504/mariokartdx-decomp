// clVfx.cpp - fx batch B14-fx continuation (cont-particles), group `clVfx`.
// Reconstructed from the lifted bodies (lift/<VA>.c) following
// docs/validation/decomp/2026-12-17/pilot/METHOD.md.
#include "mkdx/fx/clVfx.h"
#include "mkdx/fx/guest/clVfx.h"
namespace mkdx::fx {
using namespace guest;
// ---------------------------------------------------------------------------
// 00686180 clVfx__create_resource_00686180   [summarized]
// difficulty medium; lifted body 126 lines; this=esi; 5 field
// offsets; 4 branches; 1 indirect dispatches.
// direct calls: clVfxManager__create, clVfx__ctor_a
// guest globals: A95970,EAD0C0
// Lifted body: lift/00686180.c   facts: notes/facts/00686180.md
// ---------------------------------------------------------------------------
// Guest helpers outside this slice, by registered name.
void *clVfxManager__create(void *manager, void *object, uint32_t a, uint32_t b, uint32_t c);  // 005E5900
void *clVfx__ctor_a(void *self, void *manager);                                              // 005E5AB0
// 00686180 - build one draw record for a vfx type id:
//  - the id (EAX, <= 0x184) selects a 0x34-byte entry from the static table
//    at 0xA95970 (out of range -> null);
//  - the manager argument's active slot object offers a virtual (+0x5C)
//    that yields the record's first value (-1 when the slot is empty);
//  - when the entry has an object, a draw node is created through the
//    manager, its fields are filled, and a bit is set/cleared in the node
//    owner's bitset (index = quotient of 0 / count, bit = remainder).
// Arguments on the stack (ret 0xC): manager, arg, float value; the record is
// written through EDI.
// @lift 00686180
// @this esi   (esi = eax at entry, then the table entry)
// @class VfxTypeEntry
// @extra 0x48, 0x4C   (bitset array/count read after esi is reassigned to the draw node's owner object)
// @branches 6
// @indirect 1
void clVfx__create_00686180(uint32_t typeId, void *manager, uint32_t arg,
                            float value, VfxCreateResult *out)
{
    uint8_t *const mgr = reinterpret_cast<uint8_t *>(manager);

    VfxTypeEntry *entry = nullptr;
    if (typeId <= 0x184)
        entry = &reinterpret_cast<VfxTypeEntry *>(&g_A95970)[typeId];  // 0xA95970

    const uint32_t index = *reinterpret_cast<uint32_t *>(mgr + 0x8A4);
    uint8_t *slot = reinterpret_cast<uint8_t **>(mgr + 0x894)[index];
    uint8_t *handle = *reinterpret_cast<uint8_t **>(slot + 0x108);
    void *inner = *reinterpret_cast<void **>(handle);

    int32_t result;
    if (inner != nullptr) {
        // 006861C8: call [vtable+0x5C] with the pushed argument.
        using Fn = int32_t (*)(void *self, uint32_t arg);
        void **vtable = *reinterpret_cast<void ***>(inner);
        result = reinterpret_cast<Fn>(vtable[0x5C / 4])(inner, arg);
    } else {
        result = -1;
    }

    out->value_00 = result;  // +0x0
    out->value_04 = value;   // +0x4

    if (entry->object_00 != nullptr) {
        const uint32_t flag = entry->flag_28 == 0 ? 1 : 0;  // sete cl
        void *created = clVfxManager__create(
            reinterpret_cast<void *>(g_PVFXMANAGER), entry->object_00, 0, flag, 1);
        VfxDrawNode *node = static_cast<VfxDrawNode *>(clVfx__ctor_a(created,
            reinterpret_cast<void *>(g_PVFXMANAGER)));
        out->node_08 = node;  // +0x8

        node->field_60 = entry->value_0C;  // +0x60
        const float scale = entry->value_08;  // +0x8
        node->field_64 = scale * scale;    // +0x64

        if (entry->flag_21 != 0) {  // +0x21
            node->field_68 = 6 + (mgr[0x21E] != 0 ? 1 : 0);  // +0x68
        } else if (mgr[0x21E] != 0) {
            node->field_68 = 5;  // +0x68
        } else {
            node->field_68 = entry->value_24;  // +0x68, +0x24
        }

        node->flag_09 = 1;  // +0x9

        VfxDrawBitset *owner = static_cast<VfxDrawBitset *>(node->owner_00);
        const uint32_t quotient = 0 / owner->count_4C;    // +0x4C
        const uint32_t remainder = 0 % owner->count_4C;   // +0x4C
        uint32_t *slot32 = &owner->array_48[quotient];    // +0x48
        if (mgr[0x215] == 0)
            *slot32 |= 1u << remainder;
        else
            *slot32 &= ~(1u << remainder);
    }
}
}
