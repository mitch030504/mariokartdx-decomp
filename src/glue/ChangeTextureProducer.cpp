// ---------------------------------------------------------------------------
// ChangeTextureProducer.cpp - reconstructed glue sources, group "ChangeTextureProducer" (9 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/ChangeTextureProducer.h"
namespace mkdx {
    namespace glue {
// 0x0088FDA0 - ChangeTextureProducer__vslot2_00A14BFC
// symbol-map: class ChangeTextureProducer, confirmed, cdecl
// vtable slot 2 of ChangeTextureProducer (RTTI vftable 0xa14bfc)
// @lift 0088FDA0
// @branches 0
// @indirect 1
uint32_t ChangeTextureProducer__vslot2_00A14BFC()
{
    uint32_t ecx_unk = guest_undefined();
    return invoke(field<uint32_t>(field<uint32_t>(ecx_unk, 0x4), 0x8));
}
// 0x0088FDB0 - ChangeTextureProducer__vslot4_00A14BFC
// symbol-map: class ChangeTextureProducer, confirmed, cdecl
// vtable slot 4 of ChangeTextureProducer (RTTI vftable 0xa14bfc)
// @lift 0088FDB0
// @branches 0
// @indirect 1
uint32_t ChangeTextureProducer__vslot4_00A14BFC()
{
    uint32_t ecx_unk = guest_undefined();
    return invoke(field<uint32_t>(field<uint32_t>(ecx_unk, 0x4), 0x10));
}
// 0x0088FDC0 - ChangeTextureProducer__vslot3_00A14BFC
// symbol-map: class ChangeTextureProducer, confirmed, cdecl
// vtable slot 3 of ChangeTextureProducer (RTTI vftable 0xa14bfc)
// @lift 0088FDC0
// @branches 0
// @indirect 1
uint32_t ChangeTextureProducer__vslot3_00A14BFC()
{
    uint32_t ecx_unk = guest_undefined();
    return invoke(field<uint32_t>(field<uint32_t>(ecx_unk, 0x4), 0xc));
}
// 0x0088FDD0 - ChangeTextureProducer__vslot5_00A14BFC
// symbol-map: class ChangeTextureProducer, confirmed, cdecl
// vtable slot 5 of ChangeTextureProducer (RTTI vftable 0xa14bfc)
// @lift 0088FDD0
// @branches 0
// @indirect 1
uint32_t ChangeTextureProducer__vslot5_00A14BFC()
{
    uint32_t ecx_unk = guest_undefined();
    return invoke(field<uint32_t>(field<uint32_t>(ecx_unk, 0x4), 0x14));
}
// 0x0088FDE0 - ChangeTextureProducer__vslot6_00A14BFC
// symbol-map: class ChangeTextureProducer, confirmed, cdecl
// vtable slot 6 of ChangeTextureProducer (RTTI vftable 0xa14bfc)
// @lift 0088FDE0
// @branches 0
// @indirect 1
uint32_t ChangeTextureProducer__vslot6_00A14BFC()
{
    uint32_t ecx_unk = guest_undefined();
    return invoke(field<uint32_t>(field<uint32_t>(ecx_unk, 0x4), 0x18));
}
// 0x0088FDF0 - ChangeTextureProducer__vslot8_00A14BFC
// symbol-map: class ChangeTextureProducer, confirmed, thiscall, 8 args
// vtable slot 8 of ChangeTextureProducer (RTTI vftable 0xa14bfc)
// @lift 0088FDF0
// @this ecx
// @branches 0
// @indirect 1
uint32_t ChangeTextureProducer__vslot8_00A14BFC(uint32_t self, uint32_t a3, uint32_t a0, uint32_t a1)
{
    uint32_t r2;
    r2 = invoke(field<uint32_t>(field<uint32_t>(self, 0x4), 0x20), a0, a1, a3);
    return r2 & 0xFFFFFF00 | (uint8_t)r2 != 0 & 0xFF;
}
// 0x0088FE10 - ChangeTextureProducer__vslot7_00A14BFC
// symbol-map: class ChangeTextureProducer, confirmed, thiscall, 8 args
// vtable slot 7 of ChangeTextureProducer (RTTI vftable 0xa14bfc)
// @lift 0088FE10
// @this ecx
// @branches 0
// @indirect 1
uint32_t ChangeTextureProducer__vslot7_00A14BFC(uint32_t self, uint32_t a3, uint32_t a0, uint32_t a1)
{
    uint32_t r2;
    r2 = invoke(field<uint32_t>(field<uint32_t>(self, 0x4), 0x1c), a0, a1, a3);
    return r2 & 0xFFFFFF00 | (uint8_t)r2 != 0 & 0xFF;
}
// 0x0088FE30 - ChangeTextureProducer__vslot9_00A14BFC
// symbol-map: class ChangeTextureProducer, confirmed, cdecl
// vtable slot 9 of ChangeTextureProducer (RTTI vftable 0xa14bfc)
// @lift 0088FE30
// @branches 0
// @indirect 1
uint32_t ChangeTextureProducer__vslot9_00A14BFC()
{
    uint32_t ecx_unk = guest_undefined();
    return invoke(field<uint32_t>(field<uint32_t>(ecx_unk, 0x4), 0x24));
}
// 0x0088FE40 - ChangeTextureProducer__vslot10_00A14BFC
// symbol-map: class ChangeTextureProducer, confirmed, cdecl
// vtable slot 10 of ChangeTextureProducer (RTTI vftable 0xa14bfc)
// @lift 0088FE40
// @branches 0
// @indirect 1
uint32_t ChangeTextureProducer__vslot10_00A14BFC()
{
    uint32_t ecx_unk = guest_undefined();
    return invoke(field<uint32_t>(field<uint32_t>(ecx_unk, 0x4), 0x28));
}
    }
}
