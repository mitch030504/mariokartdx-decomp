// ---------------------------------------------------------------------------
// float.cpp - reconstructed glue sources, group "float" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/float.h"
namespace mkdx {
    namespace glue {
// 0x0085FBD0 - float_block_reset_0085FBD0
// symbol-map: likely
// zeroes the float fields +0x10..+0x94 and memsets 0x30 bytes at +0x98
// @lift 0085FBD0
// @this ecx
// @branches 0
// @indirect 0
// @calls 008C6F7E
uint32_t float_block_reset_0085FBD0(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    double _fp0;
    _fp0 = 0.0;
    field<uint32_t>(self, 0x4c) = f2u(_fp0);
    field<uint32_t>(self, 0x48) = f2u(_fp0);
    field<uint32_t>(self, 0x44) = f2u(_fp0);
    field<uint32_t>(self, 0x40) = f2u(_fp0);
    field<uint32_t>(self, 0x3c) = f2u(_fp0);
    field<uint32_t>(self, 0x38) = f2u(_fp0);
    field<uint32_t>(self, 0x34) = f2u(_fp0);
    field<uint32_t>(self, 0x30) = f2u(_fp0);
    field<uint32_t>(self, 0x2c) = f2u(_fp0);
    field<uint32_t>(self, 0x28) = f2u(_fp0);
    field<uint32_t>(self, 0x24) = f2u(_fp0);
    field<uint32_t>(self, 0x20) = f2u(_fp0);
    field<uint32_t>(self, 0x1c) = f2u(_fp0);
    field<uint32_t>(self, 0x18) = f2u(_fp0);
    field<uint32_t>(self, 0x14) = f2u(_fp0);
    field<uint32_t>(self, 0x10) = f2u(_fp0);
    field<uint32_t>(self, 0x54) = f2u(_fp0);
    field<uint32_t>(self, 0x58) = f2u(_fp0);
    field<uint32_t>(self, 0x5c) = f2u(_fp0);
    field<uint32_t>(self, 0x60) = f2u(_fp0);
    field<uint32_t>(self, 0x64) = f2u(_fp0);
    field<uint32_t>(self, 0x68) = f2u(_fp0);
    field<uint32_t>(self, 0x6c) = f2u(_fp0);
    field<uint32_t>(self, 0x70) = f2u(_fp0);
    field<uint32_t>(self, 0x74) = f2u(_fp0);
    field<uint32_t>(self, 0x78) = f2u(_fp0);
    field<uint32_t>(self, 0x7c) = f2u(_fp0);
    field<uint32_t>(self, 0x80) = f2u(_fp0);
    field<uint32_t>(self, 0x84) = f2u(_fp0);
    field<uint32_t>(self, 0x88) = f2u(_fp0);
    field<uint32_t>(self, 0x8c) = f2u(_fp0);
    field<uint32_t>(self, 0x90) = f2u(_fp0);
    field<uint32_t>(self, 0x94) = f2u(_fp0);
    sub_008C6F7E(self, self + 0x98, 0, 0x30, in_edi, in_esi);
    _fp0 = 1.0;
    field<uint32_t>(self, 0x98) = f2u(_fp0);
    gmem<uint32_t>(self + 0x98 + 4) = f2u(_fp0);
    gmem<uint32_t>(self + 0x98 + 8) = f2u(_fp0);
    gmem<uint32_t>(self + 0x98 + 12) = f2u(_fp0);
    return self;
}
    }
}
