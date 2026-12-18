// ---------------------------------------------------------------------------
// waterripple.cpp - reconstructed glue sources, group "waterripple" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/waterripple.h"
namespace mkdx {
    namespace glue {
// 0x0076E820 - waterripple__0076E820
// symbol-map: confirmed, stdcall, 16 args
// member of ..\Game\Water\WaterRipple.cpp (function-local source path)
// @lift 0076E820
// @branches 5
// @indirect 0
// @calls 008386E0
uint32_t waterripple__0076E820(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t ecx_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t t8;
    double _fp0;
    double _fp1;
    double _fp2;
    double _fp3;
    double _fp4;
    double _fp5;
    double _fp6;
    double _fp7;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a5;
    do {
        if ((int32_t)(ecx_unk & 0x8000007F) >= 0) goto L_0076E83F;
        L_0076E83F:;
        if (gmem<uint32_t>(a0 + edi_unk * 4 + 0x44) != 0) {
            if (gmem<uint8_t>(gmem<uint32_t>(a0 + edi_unk * 4 + 0x44) + 4) == 0) goto L_0076E85E;
        }
    } while ((int32_t)(edx_unk + 1) < 0x80);
    return gmem<uint32_t>(a0 + edi_unk * 4 + 0x44);
    L_0076E85E:;
    if (gmem<uint32_t>(gmem<uint32_t>(a0 + edi_unk * 4 + 0x44) + 0x48) != 0) {
        _fp0 = a1;
        t8 = gmem<uint32_t>(a0 + edi_unk * 4 + 0x44);
        gmem<uint8_t>(gmem<uint32_t>(a0 + edi_unk * 4 + 0x44) + 4) = 1;
        field<uint32_t>(t8, 0x4c) = f2u(_fp0);
        _fp1 = a2;
        field<uint32_t>(t8, 0x50) = f2u(_fp1);
        _fp2 = a3;
        field<uint32_t>(t8, 0x54) = f2u(_fp2);
        _fp3 = 0.0;
        gmem<uint32_t>(t8 + 8 + 0x38) = f2u(_fp3);
        gmem<uint32_t>(t8 + 8 + 0x34) = f2u(_fp3);
        gmem<uint32_t>(t8 + 8 + 0x30) = f2u(_fp3);
        gmem<uint32_t>(t8 + 8 + 0x2C) = f2u(_fp3);
        gmem<uint32_t>(t8 + 8 + 0x24) = f2u(_fp3);
        gmem<uint32_t>(t8 + 8 + 0x20) = f2u(_fp3);
        gmem<uint32_t>(t8 + 8 + 0x1C) = f2u(_fp3);
        gmem<uint32_t>(t8 + 8 + 0x18) = f2u(_fp3);
        gmem<uint32_t>(t8 + 8 + 0x10) = f2u(_fp3);
        gmem<uint32_t>(t8 + 8 + 12) = f2u(_fp3);
        gmem<uint32_t>(t8 + 8 + 8) = f2u(_fp3);
        gmem<uint32_t>(t8 + 8 + 4) = f2u(_fp3);
        _fp4 = 1.0;
        gmem<uint32_t>(t8 + 8 + 0x3C) = f2u(_fp4);
        gmem<uint32_t>(t8 + 8 + 0x28) = f2u(_fp4);
        gmem<uint32_t>(t8 + 8 + 0x14) = f2u(_fp4);
        field<uint32_t>(t8, 0x8) = f2u(_fp4);
        _fp5 = gmem<uint32_t>(in_eax);
        gmem<uint32_t>(t8 + 8 + 0x30) = f2u(_fp5);
        _fp6 = field<uint32_t>(in_eax, 0x4);
        gmem<uint32_t>(t8 + 8 + 0x34) = f2u(_fp6);
        _fp7 = field<uint32_t>(in_eax, 0x8);
        gmem<uint32_t>(t8 + 8 + 0x38) = f2u(_fp7);
        sub_008386E0(0x6E);
    }
    field<uint32_t>(a0, 0x40) = edi_unk;
    return guest_undefined();
}
    }
}
