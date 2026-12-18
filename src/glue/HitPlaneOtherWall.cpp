// ---------------------------------------------------------------------------
// HitPlaneOtherWall.cpp - reconstructed glue sources, group "HitPlaneOtherWall" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/HitPlaneOtherWall.h"
#include "mkdx/glue/HitPlane.h"
namespace mkdx {
    namespace glue {
// 0x00872910 - HitPlaneOtherWall__vtable_init_00872910
// symbol-map: class HitPlaneOtherWall, confirmed, thiscall
// installs the HitPlaneOtherWall vtable 0xa13ab0 (constructor/destructor)
// @lift 00872910
// @this ecx
// @branches 0
// @indirect 0
// @calls 0085B3F0
uint32_t sub_00872910(uint32_t self, uint32_t in_esi)
{
    sub_0085B3F0(self, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), in_esi);
    gmem<uint32_t>(self) = 0xA13AB0;
    field<uint32_t>(self, 0x78) = 0;
    return self;
}
    }
}
