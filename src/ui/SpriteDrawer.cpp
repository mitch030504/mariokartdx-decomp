// ---------------------------------------------------------------------------
// SpriteDrawer.cpp - sprite batch drawer, reconstructed from the lift.
//
// Every function carries the guest VA it was reconstructed from. MAPPING.tsv
// is the VA -> symbol table, SELFCHECK.md the cross-check; the immutable lift
// bodies live under lift/<VA>.c.
// ---------------------------------------------------------------------------
#include "mkdx/ui/SpriteDrawer.h"
namespace mkdx {
    namespace ui {
// 0x0088EB90 - draw override: forwards the pack, the batch, the caller's
// argument and the element range to the instanced sprite flush.
// Original ABI: this in ECX, one stack argument (`ret 4`).
// @lift 0088EB90
// @this ecx
// @class SpriteDrawer
// @branches 0
// @indirect 0
uint32_t SpriteDrawer::Flush(uint32_t arg)
{
    // The flush receives the pack itself as its receiver (ECX = [this+4]).
    return sub_008885D0(p_sprite_pack, p_sprite_pack->sprite_batch,
                        arg, index_begin, index_count);   // 0x008885D0
}
// 0x0088ED70 - vector deleting destructor. Bit 1 selects the vector form
// (destroy `count` 0x10-byte elements and free the allocation base, which is
// 4 bytes before the element data); bit 0 frees the object.
// Original ABI: this in ECX, one stack argument (`ret 4`).
// @lift 0088ED70
// @this esi   (esi = ecx at entry)
// @class SpriteDrawer
// @branches 3
// @indirect 2
// @extra 0x00 (vtable store)
// @delegated 0xFFFFFFFC (element count word read as data - 4)
// @delegatedGlobals 0x943480 (IAT slot of the CRT free)
uint32_t SpriteDrawer::VectorDeletingDtor(uint32_t flags)
{
    if ((flags & 2) != 0) {                       // vector form
        uint8_t *data = reinterpret_cast<uint8_t *>(this);
        int32_t count = *reinterpret_cast<int32_t *>(data - 4);  // [esi-4]
        sub_008C69E3(data, 0x10, count, sub_0088EDF0);           // 0x008C69E3
        if ((flags & 1) != 0) {
            --g_liveBlockCount;                  // 0x00EAF02C
            free(data - 4);                      // [0x00943480] CRT free
        }
        return reinterpret_cast<uint32_t>(data - 4);
    }
    vtable = reinterpret_cast<uint32_t *>(0x00A1478C);
    if ((flags & 1) != 0) {
        --g_liveBlockCount;                      // 0x00EAF02C
        free(this);                              // [0x00943480] CRT free
    }
    return reinterpret_cast<uint32_t>(this);
}
// 0x0088EDE0 - constructor: install the SpriteDrawer vtable only.
// @lift 0088EDE0
// @this ecx
// @class SpriteDrawer
// @branches 0
// @indirect 0
// @extra 0x00 (vtable store)
SpriteDrawer::SpriteDrawer()
{
    vtable = reinterpret_cast<uint32_t *>(0x00A14B54);
}
    }
}
