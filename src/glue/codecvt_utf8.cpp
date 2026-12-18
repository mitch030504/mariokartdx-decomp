// ---------------------------------------------------------------------------
// codecvt_utf8.cpp - reconstructed glue sources, group "codecvt_utf8" (5 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/codecvt_utf8.h"
namespace mkdx {
    namespace glue {
// 0x0074CC10 - codecvt_utf8__vslot4_009F4280
// symbol-map: class codecvt_utf8, confirmed, stdcall, 28 args
// vtable slot 4 of codecvt_utf8 (RTTI vftable 0x9f4280)
// @lift 0074CC10
// @branches 15
// @indirect 0
uint32_t codecvt_utf8__vslot4_009F4280(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6)
{
    uint32_t ecx_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    gmem<uint32_t>(a3) = a1;
    gmem<uint32_t>(a6) = a4;
    if (gmem<uint32_t>(a3) != a2) {
        do {
            if (gmem<uint32_t>(a6) == a5) goto L_0074CCCC;
            if ((uint8_t)(ecx_unk & 0xFFFFFF00 | gmem<uint8_t>(gmem<uint32_t>(a3)) & 0xFF) >= 0x80) {
                ++gmem<uint32_t>(a3);
            } else {
                if ((uint8_t)ecx_unk < 0xC0) goto L_0074CD17;
                if ((uint8_t)ecx_unk >= 0xE0) goto L_0074CCDD;
                L_0074CC66:;
                if (a2 - gmem<uint32_t>(a3) < ecx_unk + 1) goto L_0074CCCC;
                ++gmem<uint32_t>(a3);
                if (ecx_unk > 0) {
                    goto L_0074CC80;
                    do {
                        if ((uint8_t)((edx_unk & 0xFFFFFF00 | gmem<uint8_t>(esi_unk) & 0xFF) + 0x80) > 0x3F) goto L_0074CD19;
                        gmem<uint32_t>(a3) = esi_unk + 1;
                    } while (ecx_unk - 1 > 0);
                }
            }
            if (gmem<uint8_t>(a0) == 0) {
                gmem<uint8_t>(a0) = 1;
            }
            if (eax_unk > 0x10FFFF) goto L_0074CD19;
            gmem<uint16_t>(gmem<uint32_t>(a6)) = (uint16_t)eax_unk;
            gmem<uint32_t>(a6) += 2;
        } while (gmem<uint32_t>(a3) != a2);
    }
    return a1 == gmem<uint32_t>(a3) & 0xFF;
    L_0074CCDD:;
    if ((uint8_t)ecx_unk < 0xF0) {
        goto L_0074CC66;
    }
    if ((uint8_t)ecx_unk < 0xF8) {
        goto L_0074CC66;
    }
    if (ecx_unk - ecx_unk + 5 != 0) goto L_0074CC66;
    ++gmem<uint32_t>(a3);
    goto L_0074CCA7;
    L_0074CD17:;
    ++gmem<uint32_t>(a3);
    L_0074CD19:;
    return 2;
    L_0074CC80:;
    L_0074CCA7:;
    L_0074CCCC:;
}
// 0x0074CD30 - codecvt_utf8__vslot5_009F4280
// symbol-map: class codecvt_utf8, confirmed, stdcall, 28 args
// vtable slot 5 of codecvt_utf8 (RTTI vftable 0x9f4280)
// @lift 0074CD30
// @branches 13
// @indirect 0
uint32_t codecvt_utf8__vslot5_009F4280(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6)
{
    uint32_t eax_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t c = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t t16;
    gmem<uint32_t>(a3) = a1;
    gmem<uint32_t>(a6) = a4;
    if (gmem<uint32_t>(a3) != a2) {
        do {
            if (gmem<uint32_t>(a6) == a5) goto L_0074CE3C;
            if (gmem<uint16_t>(gmem<uint32_t>(a3)) > 0x10FFFF) goto L_0074CE4D;
            if (gmem<uint16_t>(gmem<uint32_t>(a3)) < 0x80) {
                if (gmem<uint16_t>(gmem<uint32_t>(a3)) < 0x800) {
                    goto L_0074CDDC;
                }
                if (gmem<uint16_t>(gmem<uint32_t>(a3)) < 0x10000) {
                    goto L_0074CDDC;
                }
                if (gmem<uint16_t>(gmem<uint32_t>(a3)) < 0x200000) {
                    goto L_0074CDDC;
                }
                if (gmem<uint16_t>(gmem<uint32_t>(a3)) < 0x4000000) {
                    goto L_0074CDDC;
                }
            }
            if (gmem<uint8_t>(a0) == 0) {
                gmem<uint8_t>(a0) = 1;
            }
            if ((int32_t)(a5 - gmem<uint32_t>(a6)) < (int32_t)(eax_unk + 1)) goto L_0074CE3C;
            gmem<uint32_t>(a3) += 2;
            gmem<uint8_t>(gmem<uint32_t>(a6)) = (uint8_t)ecx_unk;
            ++gmem<uint32_t>(a6);
            if (eax_unk > 0) {
                goto L_0074CE13;
                do {
                    L_0074CE13:;
                    t16 = gmem<uint32_t>(a6);
                    a6 = ecx_unk - 6;
                    gmem<uint8_t>(t16) = (uint8_t)((c >> edx_unk & 0xFFFFFF00 | (uint8_t)(c >> edx_unk) & 0x3F & 0xFF) & 0xFFFFFF00 | ((uint8_t)(c >> edx_unk & 0xFFFFFF00 | (uint8_t)(c >> edx_unk) & 0x3F & 0xFF) | 0x80) & 0xFF);
                    ++gmem<uint32_t>(a6);
                } while (eax_unk - 1 > 0);
            }
        } while (gmem<uint32_t>(a3) != a2);
    }
    return a1 == gmem<uint32_t>(a3) & 0xFF;
    L_0074CE4D:;
    return 2;
    L_0074CDDC:;
    L_0074CE3C:;
}
// 0x0074CE60 - codecvt_utf8__vslot6_009F4280
// symbol-map: class codecvt_utf8, confirmed, stdcall, 16 args
// vtable slot 6 of codecvt_utf8 (RTTI vftable 0x9f4280)
// @lift 0074CE60
// @branches 0
// @indirect 0
uint32_t codecvt_utf8__vslot6_009F4280(uint32_t a1, uint32_t a3)
{
    gmem<uint32_t>(a3) = a1;
    return 0;
}
// 0x0074CE80 - codecvt_utf8__vslot7_009F4280
// symbol-map: class codecvt_utf8, confirmed, thiscall, 16 args
// vtable slot 7 of codecvt_utf8 (RTTI vftable 0x9f4280)
// @lift 0074CE80
// @this ecx
// @branches 6
// @indirect 1
uint32_t codecvt_utf8__vslot7_009F4280(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t t7;
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t r8;
    uint32_t v_m8_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t v_m8;
    uint32_t v_mC;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a5;
    t7 = gmem<uint32_t>(a0);
    v_m8 = 0;
    v_mC = t7;
    if (a3 > 0) {
        do {
            if (a1 == a2) goto L_0074CEE3;
            r8 = invoke(gmem<uint32_t>(gmem<uint32_t>(self) + 0x10), frame - 8, a1, a2, frame + 12, frame + 8, frame + 10, frame + 0x10);
            if (r8 != 0) goto L_0074CEEF;
            if (a2 == frame + 10) {
                v_m8 = v_m8_unk + 1;
            }
        } while (v_m8_unk < a3);
    }
    do {
    return guest_undefined();
        L_0074CEEF:;
    } while (eax_unk != 3);
    return eax_unk - a1 + a2;
    L_0074CEE3:;
}
// 0x0074CF10 - codecvt_utf8__vslot2_009F4280
// symbol-map: class codecvt_utf8, confirmed, cdecl
// vtable slot 2 of codecvt_utf8 (RTTI vftable 0x9f4280)
// @lift 0074CF10
// @branches 0
// @indirect 0
uint32_t codecvt_utf8__vslot2_009F4280()
{
    return 6;
}
    }
}
