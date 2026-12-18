// ---------------------------------------------------------------------------
// SpriteLayer.cpp - sprite layer node, reconstructed from the lift.
//
// Every function carries the guest VA it was reconstructed from. MAPPING.tsv
// is the VA -> symbol table, SELFCHECK.md the cross-check; the immutable lift
// bodies live under lift/<VA>.c.
// ---------------------------------------------------------------------------
#include "mkdx/ui/SpriteLayer.h"
namespace mkdx {
    namespace ui {
// 0x0089DD30 - returns the NodeUpdaterInterface subobject, or null when the
// receiver is null. Original ABI: this in ECX.
// @lift 0089DD30
// @this ecx
// @class SpriteLayer
// @branches 1
// @indirect 0
// @extra 0xF8 (subobject address formed with lea)
NodeUpdaterInterface *SpriteLayer::GetNodeUpdaterInterface()
{
    if (this != nullptr)
        return &node_updater;                  // lea eax, [ecx+0xF8]
    return nullptr;
}
// 0x0089FE10 - deleting destructor. Resets the embedded interface vtable and
// the layer vtable, releases the updater source, then frees on bit 0.
// Original ABI: this in ECX, one stack argument (`ret 4`).
// @lift 0089FE10
// @this esi   (esi = ecx at entry)
// @class SpriteLayer
// @branches 2
// @indirect 1
// @extra 0x00 (vtable stores),0x08 (write-only),0xF8 (interface subobject)
// @delegatedGlobals 0x943480 (IAT slot of the CRT free)
uint32_t SpriteLayer::DeletingDtor(uint32_t flags)
{
    node_updater.vtable = reinterpret_cast<uint32_t *>(0x00A164F8); // [esi+0xF8]
    vtable = reinterpret_cast<uint32_t *>(0x00A168B8);              // [esi]
    if (field04 != nullptr) {                                        // [esi+4]
        sub_008A3140(this);            // 0x008A3140
        sub_004C28E0();                // 0x004C28E0
        sub_008A2900();                // 0x008A2900
        field04 = nullptr;
        field08 = 0;
    }
    if ((flags & 1) != 0) {
        --g_liveBlockCount;            // 0x00EAF02C
        free(this);                    // [0x00943480] CRT free
    }
    return reinterpret_cast<uint32_t>(this);
}
// 0x008A3DE0 - adjustor thunk: rebase the interface pointer to the SpriteLayer
// and tail-jump into its deleting destructor.
// @lift 008A3DE0
// @this ecx
// @branches 0
// @indirect 0
uint32_t sub_008A3DE0(NodeUpdaterInterface *self, uint32_t flags)
{
    SpriteLayer *layer = reinterpret_cast<SpriteLayer *>(
        reinterpret_cast<uint8_t *>(self) - 0xF8);
    return sub_0089FE10(layer, flags);   // 0x0089FE10
}
    }
}
