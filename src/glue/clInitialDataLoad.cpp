// ---------------------------------------------------------------------------
// clInitialDataLoad.cpp - reconstructed glue sources, group "clInitialDataLoad" (11 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/clInitialDataLoad.h"
#include "mkdx/glue/pending.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x0067E0A0 - clInitialDataLoad__helper_0067E0A0
// symbol-map: likely
// Initial-data-load helper (stride 0x54).
// @lift 0067E0A0
// @this ecx
// @branches 8
// @indirect 0
uint32_t sub_0067E0A0(uint32_t in_eax, uint32_t self)
{
    int64_t _p = guest_undefined();
    if (in_eax == 10) {
        if ((uint8_t)self == 0) goto L_0067E0DC;
        return 0x996650;
    }
    if (in_eax == 15) {
        if ((uint8_t)self == 0) goto L_0067E0DC;
        return 0x9966A4;
    }
    if (in_eax == 0x10) {
        if ((uint8_t)self == 0) goto L_0067E0DC;
        return 0x9966F8;
    }
    if (in_eax == 0x13) {
        if ((uint8_t)self == 0) goto L_0067E0DC;
        return 0x99674C;
    }
    return _p + 0x995FC0;
    L_0067E0DC:;
}
// 0x0067E0F0 - clInitialDataLoad__get_field_0x4_0067E0F0
// symbol-map: class clInitialDataLoad, likely, thiscall
// field getter: returns the dword at [eax+0x4]
// @lift 0067E0F0
// @this ecx
// @branches 4
// @indirect 1
// @calls 0067E0A0
uint32_t clInitialDataLoad__get_field_0x4_0067E0F0(uint32_t self, uint32_t d0, uint32_t in_esi, uint32_t a5, uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t r5;
    uint32_t edx_clobber = guest_undefined();
    uint32_t r6;
    (void)in_esi;
    (void)a5;
    if (a1 <= 0x13) {
        if (d0 > 3) goto L_0067E148;
        if (self > 0x3C) goto L_0067E148;
        if (gmem<uint32_t>((self + self * 2) * 4 + 0x995C78) == 0) {
            return a1 & 0xFFFFFF00;
        }
        r5 = sub_0067E0A0(guest_undefined(), self + self * 2 & 0xFFFFFF00 | a2 & 0xFF);
        r6 = sprintf_s(gmem<uint32_t>(r5 + (edx_clobber + edx_clobber * 4) * 4 + 8), a0, 0x104, gmem<uint32_t>((self + self * 2) * 4 + 0x995C78), gmem<uint32_t>(r5 + (edx_clobber + edx_clobber * 4) * 4 + 4), gmem<uint32_t>(r5 + (edx_clobber + edx_clobber * 4) * 4 + 8));
        return r6 & 0xFFFFFF00 | 1;
    }
    return a1 & 0xFFFFFF00;
    L_0067E148:;
}
// 0x00771DF0 - clInitialDataLoad__helper_00771DF0
// symbol-map: likely
// helper used only by clInitialDataLoad methods (1/1 named direct callers)
// @lift 00771DF0
// @this ecx
// @branches 2
// @indirect 0
// @calls 00830CA0, 007B8700
uint32_t sub_00771DF0(uint32_t self, uint32_t a1)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t r7;
    uint32_t eax_unk = guest_undefined();
    uint32_t r8;
    uint32_t v_m10 = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m14;
    uint32_t v_m8;
    (void)a1;
    g_exceptionList = frame - 12;
    if (g_00EC3840 == 0) {
        r7 = sub_00830CA0(self, 4);
        v_m14 = r7;
        v_m8 = 0;
        if (r7 != 0) {
            r8 = sub_007B8700(eax_unk);
            g_00EC3840 = r8;
            g_exceptionList = v_m10;
            return r8;
        }
        g_00EC3840 = 0;
    }
    g_exceptionList = v_m10;
    return guest_undefined();
}
// 0x007966D0 - clInitialDataLoad__helper_007966D0
// symbol-map: likely
// helper used only by clInitialDataLoad methods (1/1 named direct callers)
// @lift 007966D0
// @this ecx
// @branches 81
// @indirect 27
uint32_t sub_007966D0(uint32_t self, uint32_t in_esi)
{
    uint32_t ecx_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t c = guest_undefined();
    uint32_t r82;
    uint32_t r83;
    uint32_t r84;
    uint32_t r85;
    uint32_t r86;
    uint32_t r87;
    uint32_t r88;
    uint32_t r89;
    uint32_t r90;
    uint32_t r91;
    uint32_t r92;
    uint32_t r93;
    uint32_t r94;
    uint32_t r95;
    uint32_t r96;
    uint32_t r97;
    uint32_t r98;
    uint32_t r99;
    uint32_t r100;
    uint32_t r101;
    uint32_t r102;
    uint32_t r103;
    uint32_t r104;
    uint32_t r105;
    uint32_t r106;
    uint32_t r107;
    uint32_t r108;
    (void)in_esi;
    do {
        if (gmem<uint32_t>(ecx_unk) != 0) {
            if (field<uint8_t>(edx_unk, 0x74) == 0) goto L_00796A56;
        }
    } while ((int32_t)(eax_unk + 1) < 5);
    if (gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4) != 0) {
        r82 = invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4)) + 4));
        if ((uint8_t)r82 == 0) goto L_00796A5A;
    }
    if (gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 8) != 0) {
        if (gmem<uint8_t>(gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 8) + 0x74) == 0) goto L_00796A5A;
    }
    if (gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0x10) != 0) {
        r83 = invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0x10)) + 4));
        if ((uint8_t)r83 == 0) goto L_00796A5A;
    }
    if (gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0x18) != 0) {
        if (gmem<uint8_t>(gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0x18) + 0x74) == 0) goto L_00796A5A;
    }
    if (gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0x20) != 0) {
        r84 = invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0x20)) + 4));
        if ((uint8_t)r84 == 0) goto L_00796A5A;
    }
    if (gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0x28) != 0) {
        r85 = invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0x28)) + 4));
        if ((uint8_t)r85 == 0) goto L_00796A5A;
    }
    if (gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0x30) != 0) {
        r86 = invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0x30)) + 4));
        if ((uint8_t)r86 == 0) goto L_00796A5A;
    }
    if (gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0x38) != 0) {
        r87 = invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0x38)) + 4));
        if ((uint8_t)r87 == 0) goto L_00796A5A;
    }
    if (gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0x40) != 0) {
        r88 = invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0x40)) + 4));
        if ((uint8_t)r88 == 0) goto L_00796A5A;
    }
    if (gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0x48) != 0) {
        r89 = invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0x48)) + 4));
        if ((uint8_t)r89 == 0) goto L_00796A5A;
    }
    if (gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0x50) != 0) {
        r90 = invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0x50)) + 4));
        if ((uint8_t)r90 == 0) goto L_00796A5A;
    }
    if (gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0x58) != 0) {
        r91 = invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0x58)) + 4));
        if ((uint8_t)r91 == 0) goto L_00796A5A;
    }
    if (gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0xC8) != 0) {
        if (gmem<uint8_t>(gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0xC8) + 0x74) == 0) goto L_00796A5A;
    }
    if (gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0xD0) != 0) {
        if (gmem<uint8_t>(gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0xD0) + 0x74) == 0) goto L_00796A5A;
    }
    if (gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0xD8) != 0) {
        if (gmem<uint8_t>(gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0xD8) + 0x74) == 0) goto L_00796A5A;
    }
    if (gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0x98) != 0) {
        if (gmem<uint8_t>(gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0x98) + 0x74) == 0) goto L_00796A5A;
    }
    if (gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0x60) != 0) {
        r92 = invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0x60)) + 4));
        if ((uint8_t)r92 == 0) goto L_00796A5A;
    }
    if (gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0xA0) != 0) {
        r93 = invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0xA0)) + 4));
        if ((uint8_t)r93 == 0) goto L_00796A5A;
    }
    if (gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0x118) != 0) {
        r94 = invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0x118)) + 4));
        if ((uint8_t)r94 == 0) goto L_00796A5A;
    }
    if (gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0xA8) != 0) {
        r95 = invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0xA8)) + 4));
        if ((uint8_t)r95 == 0) goto L_00796A5A;
    }
    if (gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0xB0) != 0) {
        r96 = invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0xB0)) + 4));
        if ((uint8_t)r96 == 0) goto L_00796A5A;
    }
    if (gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0xB8) != 0) {
        r97 = invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0xB8)) + 4));
        if ((uint8_t)r97 == 0) goto L_00796A5A;
    }
    if (gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0xC0) != 0) {
        r98 = invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0xC0)) + 4));
        if ((uint8_t)r98 == 0) goto L_00796A5A;
    }
    if (gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0xE8) != 0) {
        if (gmem<uint8_t>(gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0xE8) + 0x74) == 0) goto L_00796A5A;
    }
    if (gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0xF0) != 0) {
        if (gmem<uint8_t>(gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0xF0) + 0x74) == 0) goto L_00796A5A;
    }
    if (gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0xF8) != 0) {
        if (gmem<uint8_t>(gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0xF8) + 0x74) == 0) goto L_00796A5A;
    }
    if (gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0x100) != 0) {
        if (gmem<uint8_t>(gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0x100) + 0x74) == 0) goto L_00796A5A;
    }
    if (gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0x108) != 0) {
        if (gmem<uint8_t>(gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0x108) + 0x74) == 0) goto L_00796A5A;
    }
    if (gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0xE0) != 0) {
        r99 = invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0xE0)) + 4));
        if ((uint8_t)r99 == 0) goto L_00796A5A;
    }
    if (gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0x110) != 0) {
        r100 = invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0x110)) + 4));
        if ((uint8_t)r100 == 0) goto L_00796A5A;
    }
    if (gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0x68) != 0) {
        if (gmem<uint8_t>(gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0x68) + 0x74) == 0) goto L_00796A5A;
    }
    if (gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0x128) != 0) {
        r101 = invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0x128)) + 4));
        if ((uint8_t)r101 == 0) goto L_00796A5A;
    }
    if (gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0x130) != 0) {
        r102 = invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0x130)) + 4));
        if ((uint8_t)r102 == 0) goto L_00796A5A;
    }
    if (gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0x138) != 0) {
        r103 = invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0x138)) + 4));
        if ((uint8_t)r103 == 0) goto L_00796A5A;
    }
    if (gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0x140) != 0) {
        r104 = invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0x140)) + 4));
        if ((uint8_t)r104 == 0) goto L_00796A5A;
    }
    if (gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0x148) != 0) {
        r105 = invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0x148)) + 4));
        if ((uint8_t)r105 == 0) goto L_00796A5A;
    }
    if (gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0x150) != 0) {
        r106 = invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0x150)) + 4));
        if ((uint8_t)r106 == 0) goto L_00796A5A;
    }
    if (gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0x158) != 0) {
        r107 = invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0x158)) + 4));
        if ((uint8_t)r107 == 0) goto L_00796A5A;
    }
    if (gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0x160) != 0) {
        r108 = invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>((c << field<uint32_t>(self, 0x304) + field<uint32_t>(self, 0x304) * 2) + self * 1 + 4 + 0x160)) + 4));
        if ((uint8_t)r108 == 0) goto L_00796A5A;
    }
    return 1;
    L_00796A56:;
    return eax_unk & 0xFFFFFF00;
    L_00796A5A:;
    return 0;
}
// 0x0079A5B0 - clInitialDataLoad__helper_0079A5B0
// symbol-map: likely
// helper used only by clInitialDataLoad methods (1/1 named direct callers)
// @lift 0079A5B0
// @this ecx
// @branches 3
// @indirect 1
uint32_t sub_0079A5B0(uint32_t in_eax, uint32_t self, uint32_t in_esi)
{
    uint32_t t5;
    (void)self;
    (void)in_esi;
    if (field<uint32_t>(in_eax, 0x4) != 0) {
        if (field<uint8_t>(field<uint32_t>(in_eax, 0x4), 0x80) == 0) goto L_0079A5EE;
        if (field<uint8_t>(field<uint32_t>(in_eax, 0x4), 0x8c) != 0) goto L_0079A5EE;
        t5 = field<uint32_t>(in_eax, 0x4);
        field<uint32_t>(field<uint32_t>(in_eax, 0x4), 0x90) = 2;
        invoke(field<uint32_t>(field<uint32_t>(t5, 0x64), 0x14), g_00A9C6D0, 1);
        field<uint8_t>(t5, 0x8c) = 1;
    }
    return guest_undefined();
    L_0079A5EE:;
}
// 0x00801680 - clInitialDataLoad__helper_00801680
// symbol-map: class clInitialDataLoad, likely, stdcall, 4 args
// helper used only by clInitialDataLoad methods (1/1 named callers)
// @lift 00801680
// @this ecx
// @branches 89
// @indirect 10
// @calls 00796380, 0079A5B0, 00771E70, 00771DF0, 00795690, 007966D0, 00626E80, 00627090, 00434440, 00460100, 00404CA0, 00806010, 0084A730, 00404710, 0084A700, 0067E0F0, 0084B3A0, 0084B160, 0084A6D0, 00830CA0, 00690910, 00690620, 00690760, 0079A5F0, 008C68A1
uint32_t sub_00801680(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t243;
    uint32_t t242;
    uint32_t _jt;
    uint32_t r247;
    uint32_t r254;
    uint32_t r260;
    uint32_t eax_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t r262;
    uint32_t t266;
    uint32_t r268;
    uint32_t r270;
    uint32_t ebx_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t t274;
    uint32_t r277;
    uint32_t r279;
    uint32_t edx_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t t285;
    uint32_t t286;
    uint32_t c = guest_undefined();
    uint32_t t291;
    uint32_t t296;
    uint32_t t297;
    uint32_t t299;
    uint32_t t304;
    uint32_t t305;
    uint32_t r307;
    uint32_t r311;
    uint32_t r315;
    uint32_t v_m14;
    uint32_t g_exceptionList;
    uint32_t v_m2CC;
    uint32_t v_m2F8;
    double _fp0;
    int64_t _p = guest_undefined();
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    v_m14 = g_00A57ABC ^ frame;
    g_exceptionList = frame - 12;
    v_m2CC = a0;
    if (field<uint32_t>(g_00EC3834, 0x4) != 0) {
        _fp0 = 1.0;
        t242 = field<uint32_t>(g_00EC3834, 0x4);
        t243 = field<uint32_t>(g_00EC3834, 0x4);
        v_m2F8 = _fp0;
        invoke(field<uint32_t>(t243, 0xc), self);
    }
    sub_00796380(g_00EC3758);
    if (field<uint32_t>(a0, 0x1c) <= 0x12) {
        _jt = gmem<uint32_t>(field<uint32_t>(a0, 0x1c) * 4 + 0x801FF4);
        if (_jt == 0x8016F8) goto L_008016F8;
        if (_jt == 0x801730) goto L_00801730;
        if (_jt == 0x801775) goto L_00801775;
        if (_jt == 0x8017D7) goto L_008017D7;
        if (_jt == 0x8017F1) {
            if (_jt == 0x801881) goto L_00801881;
            if (_jt == 0x8018A5) goto L_008018A5;
            if (_jt == 0x80192B) goto L_0080192B;
            if (_jt == 0x801B9B) goto L_00801B9B;
            if (_jt == 0x801BB5) goto L_00801BB5;
            if (_jt == 0x801D7A) goto L_00801D7A;
            if (_jt == 0x801EC8) goto L_00801EC8;
            if (_jt == 0x801F4C) goto L_00801F4C;
            if (_jt == 0x801F87) goto L_00801F87;
            if (_jt == 0x801FA3) goto L_00801FA3;
    return invoke(_jt, a0);
            L_008016F8:;
            if (field<uint32_t>(g_00EC3834, 0x4) != 0) {
                r247 = invoke(field<uint32_t>(field<uint32_t>(g_00EC3834, 0x4), 0x8));
                if ((uint8_t)r247 == 0) goto L_00801FD4;
            }
            field<uint8_t>(field<uint32_t>(a0, 0x1c), 0xeaf018) = 1;
            if (g_00EC3834 != 0) {
                sub_0079A5B0(guest_undefined(), guest_undefined(), guest_undefined());
            }
            ++field<uint32_t>(a0, 0x1c);
            L_00801730:;
            --field<uint32_t>(a0, 0x20);
            if ((int32_t)field<uint32_t>(a0, 0x20) > 0) goto L_00801FD4;
            if (field<uint8_t>(field<uint32_t>(a0, 0x1c), 0xeaf018) != 0) {
                if (g_00EC3840 != 0) {
                    sub_00771E70();
                }
                sub_00771DF0(guest_undefined(), guest_undefined());
            }
            field<uint8_t>(field<uint32_t>(a0, 0x1c), 0xeaf018) = 1;
            sub_00795690(g_00EC3758, g_00EC3758);
            ++field<uint32_t>(a0, 0x1c);
            L_00801775:;
            r254 = sub_007966D0(g_00EC3758, guest_undefined());
            if ((uint8_t)r254 == 0) goto L_00801FD4;
            if (gmem<uint8_t>(gmem<uint32_t>(g_00EC3840) + 0x38) == 0) goto L_00801FD4;
            if (field<uint8_t>(field<uint32_t>(a0, 0x1c), 0xeaf018) != 0) {
                field<uint32_t>(a0, 0x1c) = 0x12;
                goto L_00801FD4;
            }
            field<uint8_t>(field<uint32_t>(a0, 0x1c), 0xeaf018) = 1;
            sub_00626E80();
            sub_00627090();
            if (field<uint8_t>(g_00EC29C8, 0x37) != 0) {
                sub_00434440(g_00EC29C8);
            }
            ++field<uint32_t>(a0, 0x1c);
            L_008017D7:;
            r260 = sub_00460100();
            if (field<uint32_t>(g_00EC29D0, 0x18) + field<uint32_t>(g_00EC29D0, 0x8) != r260) goto L_00801FD4;
        } else {
            if ((uint8_t)(eax_unk & 0xFFFFFF00 | field<uint8_t>(g_00EC29C8, 0x37) & 0xFF) != 0) {
                do {
                    sub_00404CA0(ebp_unk - 0x234, gmem<uint32_t>(esi_unk));
                    field<uint32_t>(ebp_unk, 0xfffffffc) = 0;
                    r262 = sub_00806010(ebp_unk - 0x2A4);
                    field<uint8_t>(ebp_unk, 0xfffffffc) = 1;
                    if (field<uint32_t>(r262, 0x14) < 0x10) goto L_00801838;
                    L_00801838:;
                    sub_0084A730(g_00EC29D4, g_00EC29D4, 1);
                    sub_00404710(ebp_unk - 0x2A4);
                    field<uint32_t>(ebp_unk, 0xfffffffc) = a0 | 0xFFFFFFFF;
                    sub_00404710(ebp_unk - 0x234);
                } while ((int32_t)(esi_unk + 4) < 0xA61F0C);
            }
            t266 = field<uint32_t>(ebp_unk, 0xfffffd38);
            field<uint8_t>(field<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffd38), 0x1c), 0xeaf018) = 1;
            ++field<uint32_t>(t266, 0x1c);
            L_00801881:;
            L_00801888:;
            if (gmem<uint32_t>(g_00EC374C) == 0) goto L_00801FC7;
            r268 = invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(g_00EC374C)) + 0x10), gmem<uint32_t>(g_00EC374C));
            if (r268 != 0) goto L_00801FD4;
            goto L_00801FC7;
            L_008018A5:;
            if ((uint8_t)(eax_unk & 0xFFFFFF00 | field<uint8_t>(g_00EC29C8, 0x37) & 0xFF) == 0) goto L_0080186C;
            do {
                sub_00404CA0(ebp_unk - 0x26C, gmem<uint32_t>(esi_unk));
                field<uint32_t>(ebp_unk, 0xfffffffc) = 2;
                r270 = sub_00806010(ebp_unk - 0x2C0);
                field<uint8_t>(ebp_unk, 0xfffffffc) = 3;
                if (field<uint32_t>(r270, 0x14) < 0x10) goto L_008018F2;
                L_008018F2:;
                sub_0084A700(g_00EC29D4, guest_undefined(), guest_undefined(), g_00EC29D4, 1);
                sub_00404710(ebp_unk - 0x2C0);
                field<uint32_t>(ebp_unk, 0xfffffffc) = a0 | 0xFFFFFFFF;
                sub_00404710(ebp_unk - 0x26C);
            } while ((int32_t)(esi_unk + 4) < 0xA61F90);
            goto L_0080186C;
            L_0080192B:;
            if (field<uint8_t>(g_00EC29C8, 0x37) != 0) {
                do {
                    if (ebx_unk != 14) {
                        field<uint32_t>(ebp_unk, 0xfffffd3c) = 0;
                        goto L_00801960;
                        do {
                            if (ebx_unk <= 0x13) {
                                if (field<uint32_t>(ebp_unk, 0xfffffd3c) > 3) goto L_00801B6A;
                                if (gmem<uint32_t>((field<uint32_t>(ebp_unk, 0xfffffd3c) + ebx_unk * 4) * 4 + 0x991330) == 0) goto L_00801B6A;
                                t274 = gmem<uint32_t>(edi_unk + _p * 1 + 0x995FD0);
                                field<uint32_t>(ebp_unk, 0xfffffd34) = _p + 0x995FC0;
                                if (t274 != 0) {
                                    sub_0084A700(_p, guest_undefined(), guest_undefined(), g_00EC29D4, 1);
                                }
                                if (ebx_unk == 10) {
                                    if (ebx_unk == 15) {
                                        goto L_008019E6;
                                    }
                                    if (ebx_unk == 0x10) {
                                        goto L_008019E6;
                                    }
                                    if (ebx_unk == 0x13) goto L_008019E6;
                                }
                                if (gmem<uint32_t>(edi_unk + eax_unk * 1 + 0x10) != 0) {
                                    sub_0084A700(g_00EC29D4, guest_undefined(), guest_undefined(), g_00EC29D4, 1);
                                }
                                do {
                                    r277 = sub_0067E0F0(esi_unk, ebp_unk - 0x114, ebx_unk, 0);
                                    if ((uint8_t)r277 != 0) {
                                        sub_0084B3A0(gmem<uint32_t>(g_00EC29D4), ebp_unk - 0x2E0, 1);
                                    }
                                    r279 = sub_0067E0F0(esi_unk, ebp_unk - 0x114, ebx_unk, 1);
                                    if ((uint8_t)r279 != 0) {
                                        sub_0084B3A0(gmem<uint32_t>(g_00EC29D4), ebp_unk - 0x2DC, 1);
                                    }
                                } while ((int32_t)(esi_unk + 1) < 0x3D);
                                field<uint32_t>(ebp_unk, 0xfffffd30) = 0;
                                do {
                                    if (eax_unk <= 1) {
                                        if (gmem<uint32_t>(esi_unk) != 0) {
                                            sprintf_s(gmem<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffd34) + edi_unk * 1), ebp_unk - 0x114, 0x104, eax_unk, gmem<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffd34) + edi_unk * 1), gmem<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffd34) + edi_unk * 1 + 4));
                                            sub_0084B3A0(gmem<uint32_t>(g_00EC29D4), ebp_unk - 0x2D8, 1);
                                        }
                                        if (gmem<uint32_t>(esi_unk) == 0) goto L_00801B51;
                                        if (ebx_unk == 10) {
                                            if (ebx_unk == 15) {
                                                goto L_00801B17;
                                            }
                                            if (ebx_unk == 0x10) {
                                                goto L_00801B17;
                                            }
                                            if (ebx_unk != 0x13) goto L_00801BA8;
                                        }
                                        sprintf_s(ebp_unk - 0x114, ebp_unk - 0x114, 0x104, edx_unk, gmem<uint32_t>(eax_unk + edi_unk * 1), gmem<uint32_t>(ecx_unk + edi_unk * 1 + 4));
                                        sub_0084B3A0(gmem<uint32_t>(g_00EC29D4), ebp_unk - 0x2D4, 1);
                                    }
                                    t285 = field<uint32_t>(ebp_unk, 0xfffffd30) + 1;
                                    ++field<uint32_t>(ebp_unk, 0xfffffd30);
                                } while (t285 < 2);
                            }
                            ++field<uint32_t>(ebp_unk, 0xfffffd3c);
                        } while (edi_unk + 0x14 < 0x54);
                    }
                } while (ebx_unk + 1 < 0x14);
            }
            t286 = field<uint32_t>(ebp_unk, 0xfffffd38);
            field<uint8_t>(field<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffd38), 0x1c), 0xeaf018) = 1;
            ++field<uint32_t>(t286, 0x1c);
            L_00801B9B:;
            goto L_00801888;
            L_00801BA8:;
            goto L_00801B17;
            L_00801BB5:;
            if (field<uint8_t>(g_00EC29C8, 0x37) == 0) goto L_0080186C;
            do {
                do {
                    if (gmem<uint32_t>(gmem<uint32_t>(edi_unk) + esi_unk * 1 + 4) != 0) {
                        sub_0084B3A0(gmem<uint32_t>(g_00EC29D4), ebp_unk - 0x2D4, 1);
                    }
                } while ((int32_t)(esi_unk + 8) < 0x58);
            } while ((int32_t)(edi_unk + 4) < 0xA90A28);
            do {
                if (edi_unk != 14) {
                    if (gmem<uint32_t>(gmem<uint32_t>(esi_unk) + 4) == 0) goto L_00801C34;
                    sub_0084B160(gmem<uint32_t>(g_00EC29D4), ebp_unk - 0x2D4, 1);
                }
            } while ((int32_t)(esi_unk + 0x10) < 0xA90960);
            field<uint32_t>(ebp_unk, 0xfffffd3c) = 0;
            do {
                t291 = op_rol(c, 1, (uint8_t)field<uint32_t>(ebp_unk, 0xfffffd3c), 4);
                field<uint32_t>(ebp_unk, 0xfffffd34) = 2;
                field<uint32_t>(ebp_unk, 0xfffffd30) = t291;
                do {
                    do {
                        if ((gmem<uint32_t>(((edi_unk != 0 & 0xFF) + field<uint32_t>(ebp_unk, 0xfffffd34) + ((edi_unk != 0 & 0xFF) + field<uint32_t>(ebp_unk, 0xfffffd34)) * 2) * 4 + 0x995A88) & edx_unk) != 0) {
                        }
                        if (gmem<uint32_t>(esi_unk * 4 + 0x995A80) != 0) {
                            sprintf_s(ebp_unk - 0x114, ebp_unk - 0x114, 0x104, ecx_unk, eax_unk, eax_unk);
                            sub_0084B160(gmem<uint32_t>(g_00EC29D4), ebp_unk - 0x2D4, 1);
                        }
                        if ((gmem<uint32_t>(esi_unk * 4 + 0x995A88) & edx_unk) != 0) {
                        }
                        if (gmem<uint32_t>(esi_unk * 4 + 0x995A84) != 0) {
                            sprintf_s(ebp_unk - 0x114, 0x104, esi_unk, eax_unk, eax_unk);
                            sub_0084B3A0(gmem<uint32_t>(g_00EC29D4), ebp_unk - 0x2D8, 1);
                        }
                    } while (edi_unk + 1 < 2);
                    t296 = field<uint32_t>(ebp_unk, 0xfffffd34) + 2;
                    field<uint32_t>(ebp_unk, 0xfffffd34) += 2;
                } while (t296 < 10);
                t297 = field<uint32_t>(ebp_unk, 0xfffffd3c) + 1;
                ++field<uint32_t>(ebp_unk, 0xfffffd3c);
            } while ((int32_t)t297 < 0x1E);
            goto L_0080186C;
            L_00801D7A:;
            if (field<uint8_t>(g_00EC29C8, 0x37) == 0) goto L_0080186C;
            field<uint32_t>(ebp_unk, 0xfffffd3c) = 0;
            do {
                t299 = op_rol(c, 1, (uint8_t)field<uint32_t>(ebp_unk, 0xfffffd3c), 4);
                field<uint32_t>(ebp_unk, 0xfffffd34) = 2;
                field<uint32_t>(ebp_unk, 0xfffffd30) = t299;
                do {
                    do {
                        if ((gmem<uint32_t>(((edi_unk != 0 & 0xFF) + field<uint32_t>(ebp_unk, 0xfffffd34) + ((edi_unk != 0 & 0xFF) + field<uint32_t>(ebp_unk, 0xfffffd34)) * 2) * 4 + 0x995A88) & edx_unk) != 0) {
                        }
                        if (gmem<uint32_t>(esi_unk * 4 + 0x995A80) != 0) {
                            sprintf_s(ebp_unk - 0x218, ebp_unk - 0x218, 0x104, ecx_unk, eax_unk, eax_unk);
                            sub_0084B160(gmem<uint32_t>(g_00EC29D4), ebp_unk - 0x2D4, 1);
                        }
                        if ((gmem<uint32_t>(esi_unk * 4 + 0x995A88) & edx_unk) != 0) {
                        }
                        if (gmem<uint32_t>(esi_unk * 4 + 0x995A84) != 0) {
                            sprintf_s(ebp_unk - 0x218, 0x104, esi_unk, eax_unk, eax_unk);
                            sub_0084B3A0(gmem<uint32_t>(g_00EC29D4), ebp_unk - 0x2D8, 1);
                        }
                    } while (edi_unk + 1 < 2);
                    t304 = field<uint32_t>(ebp_unk, 0xfffffd34) + 2;
                    field<uint32_t>(ebp_unk, 0xfffffd34) += 2;
                } while (t304 < 10);
                t305 = field<uint32_t>(ebp_unk, 0xfffffd3c) + 1;
                ++field<uint32_t>(ebp_unk, 0xfffffd3c);
            } while ((int32_t)t305 < 0x1E);
            goto L_0080186C;
            L_00801EC8:;
            if (field<uint8_t>(g_00EC29C8, 0x37) == 0) goto L_0080186C;
            do {
                sub_00404CA0(ebp_unk - 0x250, gmem<uint32_t>(esi_unk));
                field<uint32_t>(ebp_unk, 0xfffffffc) = 4;
                r307 = sub_00806010(ebp_unk - 0x288);
                field<uint8_t>(ebp_unk, 0xfffffffc) = (uint8_t)(a0 & 0xFFFFFF00 | 5);
                if (field<uint32_t>(r307, 0x14) < 0x10) goto L_00801F11;
                L_00801F11:;
                sub_0084A6D0(g_00EC29D4 & 0xFFFFFF00 | 1, g_00EC29D4);
                sub_00404710(ebp_unk - 0x288);
                field<uint32_t>(ebp_unk, 0xfffffffc) = 0xFFFFFFFF;
                sub_00404710(ebp_unk - 0x250);
            } while ((int32_t)(esi_unk + 4) < 0xA61FD8);
            goto L_0080186C;
            L_00801F4C:;
            if (g_00EAEE68 == 0) {
                r311 = sub_00830CA0(4);
                if (r311 == 0) {
                    sub_00690910();
                }
                g_00EAEE68 = eax_unk;
                sub_00690620(gmem<uint32_t>(eax_unk), gmem<uint32_t>(eax_unk));
            }
            field<uint8_t>(field<uint32_t>(a0, 0x1c), 0xeaf018) = 1;
            goto L_00801FD1;
            L_00801F87:;
            r315 = sub_00690760();
            if ((uint8_t)r315 != 0) goto L_00801FD4;
            field<uint8_t>(field<uint32_t>(a0, 0x1c), 0xeaf018) = 1;
            goto L_00801FD1;
            L_00801FA3:;
            field<uint32_t>(g_00EC372C, 0xc) = 2;
            if (g_00EC3834 == 0) goto L_00801FC7;
            sub_0079A5F0();
        }
        field<uint8_t>(field<uint32_t>(ebx_unk, 0x1c), 0xeaf018) = 1;
        L_00801FD1:;
        ++field<uint32_t>(ebx_unk, 0x1c);
    }
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return sub_008C68A1(field<uint32_t>(ebp_unk, 0xfffffff0) ^ ebp_unk);
    L_0080186C:;
    L_00801960:;
    L_008019E6:;
    L_00801B17:;
    L_00801B51:;
    L_00801B6A:;
    L_00801C34:;
    L_00801FC7:;
    L_00801FD4:;
}
// 0x00802060 - clInitialDataLoad__dtor_00A0DEE4
// symbol-map: class clInitialDataLoad, confirmed, thiscall, 4 args
// vtable slot 0 of clInitialDataLoad (RTTI vftable 0xa0dee4)
// @lift 00802060
// @this ecx
// @branches 2
// @indirect 2
uint32_t clInitialDataLoad__dtor_00A0DEE4(uint32_t self, uint32_t in_esi, uint32_t a1)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t ebp_unk = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m14;
    uint32_t v_m8;
    (void)in_esi;
    (void)a1;
    g_exceptionList = frame - 12;
    v_m14 = self;
    gmem<uint32_t>(self) = 0xA0DEE4;
    v_m8 = 0;
    if (field<uint32_t>(self, 0x4) != 0) {
        invoke(field<uint32_t>(self, 0x4), 1);
        field<uint32_t>(self, 0x4) = 0;
    }
    gmem<uint32_t>(self) = 0xA09F48;
    if ((field<uint8_t>(ebp_unk, 0x8) & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return self;
}
// 0x008020E0 - clInitialDataLoad__vslot3_00A0DEE4
// symbol-map: class clInitialDataLoad, confirmed, thiscall, 4 args
// vtable slot 3 of clInitialDataLoad (RTTI vftable 0xa0dee4)
// @lift 008020E0
// @this ecx
// @branches 1
// @indirect 0
// @calls 00801680
uint32_t clInitialDataLoad__vslot3_00A0DEE4(uint32_t self)
{
    if (field<uint32_t>(self, 0x4) != 0) {
        sub_00801680(self, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), field<uint32_t>(self, 0x4));
    }
    return guest_undefined();
}
// 0x008020F0 - clInitialDataLoad__vslot2_00A0DEE4
// symbol-map: class clInitialDataLoad, confirmed, thiscall
// vtable slot 2 of clInitialDataLoad (RTTI vftable 0xa0dee4)
// @lift 008020F0
// @this ecx
// @branches 1
// @indirect 1
uint32_t clInitialDataLoad__vslot2_00A0DEE4(uint32_t self, uint32_t in_esi)
{
    (void)in_esi;
    if (field<uint32_t>(self, 0x4) != 0) {
        invoke(field<uint32_t>(self, 0x4), 1);
        field<uint32_t>(self, 0x4) = 0;
    }
    return guest_undefined();
}
// 0x008024F0 - clInitialDataLoad__vtable_init_008024F0
// symbol-map: class clInitialDataLoad, confirmed, cdecl
// installs the clInitialDataLoad vtable 0xa0dee4 (constructor/destructor)
// @lift 008024F0
// @branches 11
// @indirect 0
// @calls 00830CA0, 008014D0, 008024F0, 00801130
uint32_t sub_008024F0(uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t r25;
    uint32_t esi_unk = guest_undefined();
    uint32_t r26;
    uint32_t eax_unk = guest_undefined();
    uint32_t r27;
    uint32_t v_m10 = guest_undefined();
    uint32_t r28;
    uint32_t r29;
    uint32_t r30;
    uint32_t r31;
    uint32_t r32;
    uint32_t ebp_unk = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m8;
    uint32_t v_m14;
    (void)in_esi;
    (void)a2;
    g_exceptionList = frame - 12;
    if (a0 == 8) {
        r25 = sub_00830CA0(a0);
        a0 = r25;
        v_m8 = 0;
        if (r25 == 0) goto L_00802634;
        gmem<uint32_t>(esi_unk) = 0xA0DEE4;
        r26 = sub_00830CA0(0x28);
        v_m14 = r26;
        v_m8 = 2;
        if (r26 != 0) {
            r27 = sub_008014D0(eax_unk);
            field<uint32_t>(esi_unk, 0x4) = r27;
            g_exceptionList = v_m10;
            return esi_unk;
        }
        field<uint32_t>(esi_unk, 0x4) = 0;
        g_exceptionList = v_m10;
        return esi_unk;
    }
    if (a0 != 3) {
        if (a0 == 6) goto L_00802606;
        if (a0 != 2) {
            if (a0 == 5) goto L_008025E2;
            if (a0 == 4) {
                r28 = sub_00830CA0(a0);
                if (r28 == 0) goto L_00802634;
                gmem<uint32_t>(eax_unk) = 0xA0DF3C;
                g_exceptionList = v_m10;
    return guest_undefined();
            }
            r29 = sub_008024F0(guest_undefined(), guest_undefined(), 2);
            g_exceptionList = v_m10;
            return r29;
        }
        r30 = sub_00830CA0(4);
        if (r30 == 0) goto L_00802634;
        gmem<uint32_t>(eax_unk) = 0xA0DF10;
        g_exceptionList = v_m10;
    return guest_undefined();
    }
    r31 = sub_00830CA0(8);
    a0 = r31;
    v_m8 = 3;
    if (r31 != 0) {
        r32 = sub_00801130(eax_unk);
        g_exceptionList = v_m10;
        return r32;
    }
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return 0;
    L_008025E2:;
    L_00802606:;
    L_00802634:;
}
// 0x0084A700 - alias_of_clOriginalModelData__vtable_init_0084B160_0084A700
// symbol-map: confirmed, stdcall, 8 args
// single-call wrapper around clOriginalModelData__vtable_init_0084B160
// @lift 0084A700
// @this ecx
// @branches 1
// @indirect 0
// @calls 0084B160
uint32_t sub_0084A700(uint32_t self, uint32_t d0, uint32_t a3, uint32_t a0, uint32_t a1)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t r3;
    (void)self;
    (void)a3;
    if (d0 == 0) {
        return 0;
    }
    r3 = sub_0084B160(gmem<uint32_t>(a0), frame + 12, a1);
    return 0 - (uint8_t)r3 - (0 - (uint8_t)r3) & a1;
}
    }
}
