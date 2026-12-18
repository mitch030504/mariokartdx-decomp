// ---------------------------------------------------------------------------
// clTankLocalStep2.cpp - reconstructed glue sources, group "clTankLocalStep2" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/clTankLocalStep2.h"
namespace mkdx {
    namespace glue {
// 0x0063B070 - clTankLocalStep2__helper_0063B070
// symbol-map: likely
// Tank-step helper: draws the kart flame anchor.
// @lift 0063B070
// @branches 7
// @indirect 0
// @calls 00689DB0, 00669500
uint32_t sub_0063B070(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0)
{
    uint32_t eax_unk = guest_undefined();
    uint32_t t19;
    uint32_t r20;
    uint32_t t23;
    uint32_t r24;
    double _fp0;
    (void)in_ebx;
    (void)a3;
    if (a0 != 0) {
        field<uint32_t>(field<uint32_t>(field<uint32_t>(in_esi, 0xd0), 0x4), 0x10) |= 2;
        if (field<uint32_t>(field<uint32_t>(in_esi, 0xd0), 0x4) != 0) {
        }
        field<uint8_t>(eax_unk, 0x21a) = 0;
        if (field<uint32_t>(field<uint32_t>(in_esi, 0xd0), 0x4) != 0) {
        }
        field<uint32_t>(eax_unk, 0x8a4) = 1;
        if (field<uint32_t>(field<uint32_t>(in_esi, 0xd0), 0x4) != 0) {
        }
        sub_00689DB0();
        _fp0 = 0.0;
        field<uint32_t>(in_esi, 0xbd0) = f2u(_fp0);
        field<uint32_t>(in_esi, 0xbd4) = f2u(_fp0);
        field<uint32_t>(in_esi, 0xbd8) = f2u(_fp0);
        t19 = field<uint32_t>(in_esi, 0xf8);
        field<uint32_t>(in_esi, 0xbdc) = f2u(_fp0);
        r20 = sub_00669500(gmem<uint32_t>(t19), gmem<uint32_t>(t19));
        field<uint8_t>(in_edi, 0xdc) = 1;
        return r20;
    }
    field<uint32_t>(field<uint32_t>(field<uint32_t>(in_esi, 0xd0), 0x4), 0x10) &= 0xFFFFFFFD;
    if (field<uint32_t>(field<uint32_t>(in_esi, 0xd0), 0x4) != 0) {
    }
    field<uint8_t>(eax_unk, 0x21a) = 0;
    if (field<uint32_t>(field<uint32_t>(in_esi, 0xd0), 0x4) != 0) {
    }
    field<uint32_t>(eax_unk, 0x8a4) = 0;
    if (field<uint32_t>(field<uint32_t>(in_esi, 0xd0), 0x4) != 0) {
    }
    sub_00689DB0();
    _fp0 = 0.0;
    field<uint32_t>(in_esi, 0xbd0) = f2u(_fp0);
    field<uint32_t>(in_esi, 0xbd4) = f2u(_fp0);
    field<uint32_t>(in_esi, 0xbd8) = f2u(_fp0);
    t23 = field<uint32_t>(in_esi, 0xf8);
    field<uint32_t>(in_esi, 0xbdc) = f2u(_fp0);
    r24 = sub_00669500(gmem<uint32_t>(t23));
    field<uint8_t>(in_edi, 0xdc) = 0;
    return r24;
}
    }
}
