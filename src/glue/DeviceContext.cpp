// ---------------------------------------------------------------------------
// DeviceContext.cpp - reconstructed glue sources, group "DeviceContext" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/DeviceContext.h"
namespace mkdx {
    namespace glue {
// 0x008A77A0 - DeviceContext__vtable_init_008A77A0
// symbol-map: class DeviceContext, confirmed, cdecl
// installs the DeviceContext vtable 0xa169d4 (constructor/destructor)
// @lift 008A77A0
// @branches 0
// @indirect 0
// @calls 008A74B0
uint32_t sub_008A77A0(uint32_t in_esi)
{
    double _fp0;
    double _fp1;
    sub_008A74B0();
    _fp0 = 0.0;
    gmem<uint32_t>(in_esi) = 0xA169D4;
    field<uint32_t>(in_esi, 0x1f0) = 1;
    field<uint8_t>(in_esi, 0x1ec) = 0;
    field<uint16_t>(in_esi, 0x1f4) = 0x101;
    field<uint32_t>(in_esi, 0x1f8) = 4;
    field<uint8_t>(in_esi, 0x1fc) = 0;
    field<uint32_t>(in_esi, 0x200) = 0;
    field<uint8_t>(in_esi, 0x204) = 0;
    field<uint32_t>(in_esi, 0x210) = f2u(_fp0);
    field<uint8_t>(in_esi, 0x208) = 0;
    field<uint32_t>(in_esi, 0x20c) = 7;
    field<uint32_t>(in_esi, 0x214) = 1;
    field<uint32_t>(in_esi, 0x218) = 1;
    field<uint32_t>(in_esi, 0x21c) = 1;
    field<uint32_t>(in_esi, 0x220) = 1;
    field<uint32_t>(in_esi, 0x224) = 0;
    field<uint32_t>(in_esi, 0x228) = 1;
    field<uint32_t>(in_esi, 0x22c) = 1;
    field<uint32_t>(in_esi, 0x230) = 1;
    field<uint32_t>(in_esi, 0x234) = 1;
    field<uint32_t>(in_esi, 0x238) = 0;
    field<uint32_t>(in_esi, 0x23c) = 1;
    field<uint32_t>(in_esi, 0x240) = 1;
    field<uint32_t>(in_esi, 0x244) = 1;
    field<uint32_t>(in_esi, 0x248) = 1;
    field<uint32_t>(in_esi, 0x24c) = 0;
    field<uint32_t>(in_esi, 0x250) = 1;
    field<uint32_t>(in_esi, 0x254) = 1;
    field<uint32_t>(in_esi, 0x258) = 1;
    field<uint32_t>(in_esi, 0x25c) = 1;
    field<uint32_t>(in_esi, 0x260) = 0;
    field<uint32_t>(in_esi, 0x264) = 1;
    field<uint32_t>(in_esi, 0x268) = 1;
    field<uint32_t>(in_esi, 0x26c) = 1;
    field<uint32_t>(in_esi, 0x270) = 1;
    field<uint32_t>(in_esi, 0x274) = 0;
    field<uint32_t>(in_esi, 0x278) = 1;
    field<uint32_t>(in_esi, 0x27c) = 1;
    field<uint32_t>(in_esi, 0x280) = 1;
    field<uint32_t>(in_esi, 0x284) = 1;
    field<uint32_t>(in_esi, 0x288) = 0;
    field<uint32_t>(in_esi, 0x28c) = 1;
    field<uint32_t>(in_esi, 0x290) = 1;
    field<uint32_t>(in_esi, 0x294) = 1;
    field<uint32_t>(in_esi, 0x298) = 1;
    field<uint32_t>(in_esi, 0x29c) = 0;
    field<uint32_t>(in_esi, 0x2a0) = 1;
    field<uint32_t>(in_esi, 0x2a4) = 1;
    field<uint32_t>(in_esi, 0x2a8) = 1;
    field<uint32_t>(in_esi, 0x2ac) = 1;
    field<uint32_t>(in_esi, 0x2b0) = 0;
    field<uint32_t>(in_esi, 0x2c4) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x2c8) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x2b4) = 0;
    _fp1 = 1.0;
    field<uint32_t>(in_esi, 0x2b8) = 0;
    field<uint32_t>(in_esi, 0x2bc) = 0;
    field<uint32_t>(in_esi, 0x2c0) = 0;
    field<uint32_t>(in_esi, 0x2cc) = f2u(_fp1);
    field<uint32_t>(in_esi, 0x2e0) = f2u(_fp1);
    field<uint32_t>(in_esi, 0x2f4) = f2u(_fp1);
    field<uint32_t>(in_esi, 0x308) = f2u(_fp1);
    field<uint32_t>(in_esi, 0x2d0) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x2d4) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x2d8) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x2dc) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x2e4) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x2e8) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x2ec) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x2f0) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x2f8) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x2fc) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x300) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x304) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x30c) = f2u(_fp1);
    field<uint32_t>(in_esi, 0x320) = f2u(_fp1);
    field<uint32_t>(in_esi, 0x334) = f2u(_fp1);
    field<uint32_t>(in_esi, 0x348) = f2u(_fp1);
    field<uint32_t>(in_esi, 0x310) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x314) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x318) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x31c) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x324) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x328) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x32c) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x330) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x338) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x33c) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x340) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x344) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x34c) = f2u(_fp1);
    field<uint32_t>(in_esi, 0x360) = f2u(_fp1);
    field<uint32_t>(in_esi, 0x374) = f2u(_fp1);
    field<uint32_t>(in_esi, 0x388) = f2u(_fp1);
    field<uint32_t>(in_esi, 0x350) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x354) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x358) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x35c) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x364) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x368) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x36c) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x370) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x378) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x37c) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x380) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x384) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x38c) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x390) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x394) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x398) = f2u(_fp0);
    field<uint32_t>(in_esi, 0x3a0) = 0;
    field<uint32_t>(in_esi, 0x39c) = f2u(_fp1);
    return in_esi;
}
    }
}
