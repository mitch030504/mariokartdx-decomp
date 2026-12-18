// ---------------------------------------------------------------------------
// msg_head_jnt.cpp - reconstructed glue sources, group "msg_head_jnt" (2 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/msg_head_jnt.h"
namespace mkdx {
    namespace glue {
// 0x0067C540 - msg_head_jnt__helper_0067C540
// symbol-map: likely
// Head-joint message helper.
// @lift 0067C540
// @branches 0
// @indirect 0
uint32_t sub_0067C540(uint32_t in_eax)
{
    double _fp0;
    _fp0 = 0.0;
    field<uint32_t>(in_eax, 0x4) = 0;
    field<uint32_t>(in_eax, 0x8) = 0;
    field<uint32_t>(in_eax, 0xc) = 0;
    field<uint32_t>(in_eax, 0x18) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x14) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x10) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x24) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x20) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x1c) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x30) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x2c) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x28) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x40) = 0;
    field<uint32_t>(in_eax, 0x34) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x38) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x3c) = f2u(_fp0);
    return in_eax;
}
// 0x0068D7E0 - msg_head_jnt__helper_0068D7E0
// symbol-map: likely
// Head-joint message helper.
// @lift 0068D7E0
// @branches 1
// @indirect 1
uint32_t sub_0068D7E0()
{
    uint32_t eax_unk = guest_undefined();
    if (field<uint32_t>(eax_unk, 0x108) != 0) {
    return invoke(field<uint32_t>(field<uint32_t>(eax_unk, 0x108), 0x5c));
    }
    return guest_undefined();
}
    }
}
