// ---------------------------------------------------------------------------
// Null.cpp - reconstructed glue sources, group "Null" (7 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/Null.h"
namespace mkdx {
    namespace glue {
// 0x0089E050 - Null__vtable_init_0089E050
// symbol-map: class Null, confirmed, stdcall, 8 args
// installs the Null vtable 0xa165b4 (constructor/destructor)
// @lift 0089E050
// @branches 35
// @indirect 2
// @calls 0089FEA0, 0089FF60, 008A0660, 008A0730, 008A0980, 008A0BD0, 008A0E20, 008A0EF0, 008A25A0, 008A2180, 008A00A0, 0089FBA0, 0089FE70, 008A04F0
uint32_t sub_0089E050(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0, uint32_t a5)
{
    uint32_t r106;
    uint32_t eax_unk = guest_undefined();
    uint32_t t107;
    uint32_t ebp_unk = guest_undefined();
    uint32_t t109;
    uint32_t edi_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t _jt;
    uint32_t ecx_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t t128;
    uint32_t t134;
    uint32_t t135;
    uint32_t t136;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a1;
    (void)a5;
    if ((int32_t)field<uint32_t>(a0, 0x10) <= 0) {
        r106 = invoke(gmem<uint32_t>(gmem<uint32_t>(g_00EC2B50) + 4), field<uint32_t>(a0, 0x10) + 0x10, 0);
        if (r106 == 0) goto L_0089E08B;
        t107 = field<uint32_t>(a0, 0x10);
        gmem<uint32_t>(eax_unk) = field<uint32_t>(a0, 0x10);
        field<uint32_t>(eax_unk, 0x4) = 0;
        g_00EC2B28 += t107;
    }
    field<uint32_t>(a0, 0xcc) = eax_unk;
    if (eax_unk != 0) {
        t109 = field<uint32_t>(field<uint32_t>(ebp_unk, 0xc), 0x10) - 0x40;
        field<uint32_t>(ebp_unk, 0xfffffff8) = 0x40;
        if (t109 < 0) {
            field<uint32_t>(ebp_unk, 0xfffffff8) = eax_unk;
        }
        if (field<uint32_t>(ebp_unk, 0xfffffff8) != 0) {
            field<uint32_t>(ebp_unk, 0xfffffffc) = field<uint32_t>(ebp_unk, 0x8) + 0x18;
            goto L_0089E0CA;
            do {
                L_0089E0CA:;
                _jt = gmem<uint32_t>(gmem<uint8_t>(gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(edi_unk, 0x14) + ebx_unk * 4)) + 0x89E2F7) * 4 + 0x89E2B8);
                if (_jt == 0x89E0EF) goto L_0089E0EF;
                if (_jt == 0x89E113) {
                    if (_jt == 0x89E12D) goto L_0089E12D;
                    if (_jt == 0x89E147) goto L_0089E147;
                    if (_jt == 0x89E161) goto L_0089E161;
                    if (_jt == 0x89E179) goto L_0089E179;
                    if (_jt == 0x89E193) goto L_0089E193;
                    if (_jt == 0x89E1AD) goto L_0089E1AD;
                    if (_jt == 0x89E1E2) goto L_0089E1E2;
                    if (_jt == 0x89E206) goto L_0089E206;
                    if (_jt == 0x89E22A) goto L_0089E22A;
                    if (_jt == 0x89E24A) goto L_0089E24A;
                    if (_jt == 0x89E264) goto L_0089E264;
                    if (_jt == 0x89E27D) goto L_0089E27D;
                    if (_jt == 0x89E294) goto L_0089E294;
    return invoke(_jt, a0);
                    L_0089E0EF:;
                    if (field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0x8), 0xcc) != ecx_unk) {
                        sub_0089FEA0();
                        gmem<uint32_t>(field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0x8), 0xcc)) = 0xA165B4;
                    }
                    sub_0089FF60(esi_unk, guest_undefined(), guest_undefined(), guest_undefined(), gmem<uint32_t>(field<uint32_t>(edi_unk, 0x14) + ebx_unk * 4));
                } else {
                    if (field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0x8), 0xcc) == ecx_unk) goto L_0089E294;
                    sub_008A0660();
                    gmem<uint32_t>(field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0x8), 0xcc)) = 0xA165D4;
                    goto L_0089E294;
                    L_0089E12D:;
                    if (field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0x8), 0xcc) == ecx_unk) goto L_0089E294;
                    sub_008A0730();
                    gmem<uint32_t>(field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0x8), 0xcc)) = 0xA16644;
                    goto L_0089E294;
                    L_0089E147:;
                    if (field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0x8), 0xcc) == ecx_unk) goto L_0089E294;
                    sub_008A0980();
                    gmem<uint32_t>(field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0x8), 0xcc)) = 0xA166B4;
                    goto L_0089E294;
                    L_0089E161:;
                    if (field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0x8), 0xcc) == ecx_unk) goto L_0089E294;
                    sub_008A0BD0();
                    gmem<uint32_t>(field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0x8), 0xcc)) = 0xA16724;
                    goto L_0089E294;
                    L_0089E179:;
                    if (field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0x8), 0xcc) == ecx_unk) goto L_0089E294;
                    sub_008A0E20();
                    gmem<uint32_t>(field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0x8), 0xcc)) = 0xA16794;
                    goto L_0089E294;
                    L_0089E193:;
                    if (field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0x8), 0xcc) == ecx_unk) goto L_0089E294;
                    sub_008A0EF0();
                    gmem<uint32_t>(field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0x8), 0xcc)) = 0xA16804;
                    goto L_0089E294;
                    L_0089E1AD:;
                    if (field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0x8), 0xcc) != ecx_unk) {
                        t128 = field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0x8), 0xcc);
                        gmem<uint32_t>(field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0x8), 0xcc)) = ecx_unk;
                        field<uint32_t>(t128, 0x4) = ecx_unk;
                        field<uint32_t>(t128, 0x8) = ecx_unk;
                        field<uint32_t>(t128, 0x90) = ecx_unk;
                        field<uint32_t>(t128, 0x94) = ecx_unk;
                        field<uint32_t>(t128, 0x98) = ecx_unk;
                    }
                    sub_008A25A0(guest_undefined(), guest_undefined(), guest_undefined());
                    sub_008A2180(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
                    goto L_0089E291;
                    L_0089E1E2:;
                    if (field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0x8), 0xcc) != ecx_unk) {
                        sub_008A00A0();
                        gmem<uint32_t>(field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0x8), 0xcc)) = 0xA16874;
                    }
                    sub_0089FF60(esi_unk, guest_undefined(), guest_undefined(), guest_undefined(), gmem<uint32_t>(field<uint32_t>(edi_unk, 0x14) + ebx_unk * 4));
                    goto L_0089E294;
                    L_0089E206:;
                    if (field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0x8), 0xcc) == ecx_unk) goto L_0089E294;
                    t134 = field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0x8), 0xcc);
                    gmem<uint32_t>(field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0x8), 0xcc)) = 0xA1658C;
                    field<uint32_t>(t134, 0x1c) = ecx_unk;
                    field<uint32_t>(t134, 0x4) = 0;
                    field<uint32_t>(t134, 0x8) = 0;
                    field<uint32_t>(t134, 0xc) = 0;
                    field<uint32_t>(t134, 0x10) = 0;
                    field<uint32_t>(t134, 0x14) = 0;
                    goto L_0089E294;
                    L_0089E22A:;
                    if (field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0x8), 0xcc) == ecx_unk) goto L_0089E294;
                    t135 = field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0x8), 0xcc);
                    gmem<uint32_t>(field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0x8), 0xcc)) = 0xA16594;
                    field<uint32_t>(t135, 0x1c) = ecx_unk;
                    field<uint32_t>(t135, 0x4) = 0;
                    field<uint32_t>(t135, 0x8) = 0;
                    field<uint32_t>(t135, 0xc) = 0;
                    field<uint32_t>(t135, 0x10) = 0;
                    field<uint32_t>(t135, 0x14) = 0;
                    goto L_0089E294;
                    L_0089E24A:;
                    if (field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0x8), 0xcc) == ecx_unk) goto L_0089E294;
                    t136 = field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0x8), 0xcc);
                    gmem<uint32_t>(field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0x8), 0xcc)) = 0xA1659C;
                    field<uint32_t>(t136, 0x14) = ecx_unk;
                    field<uint32_t>(t136, 0x4) = 0;
                    field<uint32_t>(t136, 0x8) = 0;
                    field<uint32_t>(t136, 0xc) = 0;
                    goto L_0089E294;
                    L_0089E264:;
                    if (field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0x8), 0xcc) != ecx_unk) {
                        sub_0089FBA0();
                    }
                    sub_0089FF60(field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0x8), 0xcc), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
                    goto L_0089E294;
                    L_0089E27D:;
                    if (field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0x8), 0xcc) != ecx_unk) {
                        sub_0089FE70();
                    }
                    sub_008A04F0(guest_undefined(), guest_undefined());
                    L_0089E291:;
                }
                field<uint32_t>(ebp_unk, 0xfffffffc) += 2;
            } while (ebx_unk + 1 != field<uint32_t>(ebp_unk, 0xfffffff8));
        }
        return eax_unk & 0xFFFFFF00 | 1;
    }
    return eax_unk & 0xFFFFFF00;
    L_0089E08B:;
    L_0089E294:;
}
// 0x0089FF60 - Null__helper_0089FF60
// symbol-map: likely, thiscall, 4 args
// helper used only by Null methods (3/3 named callers)
// @lift 0089FF60
// @this ecx
// @branches 1
// @indirect 3
// @calls 008A1390, 0089E050
uint32_t sub_0089FF60(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    uint32_t r17;
    uint32_t r18;
    sub_008A1390(guest_undefined(), self, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), a0, in_edi, in_esi, a2);
    r17 = invoke(gmem<uint32_t>(gmem<uint32_t>(self) + 4));
    if ((uint8_t)r17 != 0) {
        r18 = invoke(gmem<uint32_t>(gmem<uint32_t>(self) + 8));
        invoke(gmem<uint32_t>(gmem<uint32_t>(r18) + 4), a0);
    }
    return sub_0089E050(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), self, a0);
}
// 0x008A04F0 - Null__helper_008A04F0
// symbol-map: likely, cdecl
// helper used only by Null methods (2/2 named callers)
// @lift 008A04F0
// @branches 1
// @indirect 3
// @calls 008A1390, 008A2960
uint32_t sub_008A04F0(uint32_t in_esi, uint32_t in_edi)
{
    uint32_t r17;
    uint32_t r18;
    sub_008A1390(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), in_edi, guest_undefined(), guest_undefined(), guest_undefined());
    r17 = invoke(gmem<uint32_t>(gmem<uint32_t>(in_esi) + 4));
    if ((uint8_t)r17 != 0) {
        r18 = invoke(gmem<uint32_t>(gmem<uint32_t>(in_esi) + 8));
        invoke(gmem<uint32_t>(gmem<uint32_t>(r18) + 4), in_edi);
    }
    return sub_008A2960(in_esi, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), in_edi);
}
// 0x008A1390 - Null__helper_008A1390
// symbol-map: likely
// helper used only by Null methods (2/3 named direct callers)
// @lift 008A1390
// @this ecx
// @branches 23
// @indirect 1
uint32_t sub_008A1390(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a9)
{
    uint32_t t50;
    uint32_t ecx_unk = guest_undefined();
    uint32_t v_m8_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t _jt;
    uint32_t edx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t v_m8;
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    (void)a1;
    (void)a2;
    (void)a9;
    field<uint32_t>(in_eax, 0x10) = 0;
    field<uint32_t>(in_eax, 0x14) = 0;
    t50 = field<uint32_t>(a0, 0x10) - 0x40;
    v_m8 = 0x40;
    if (t50 < 0) {
        v_m8 = ecx_unk;
    }
    if (v_m8_unk != 0) {
        do {
            _jt = gmem<uint32_t>(gmem<uint8_t>(gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(a0, 0x14) + esi_unk * 4)) + 0x8A1553) * 4 + 0x8A1500);
            if (_jt == 0x8A13E9) goto L_008A13E9;
            if (_jt == 0x8A13FC) {
                if (_jt == 0x8A140B) goto L_008A140B;
                if (_jt == 0x8A141E) goto L_008A141E;
                if (_jt == 0x8A1431) goto L_008A1431;
                if (_jt == 0x8A1444) goto L_008A1444;
                if (_jt == 0x8A1457) goto L_008A1457;
                if (_jt == 0x8A1460) goto L_008A1460;
                if (_jt == 0x8A1469) goto L_008A1469;
                if (_jt == 0x8A146F) goto L_008A146F;
                if (_jt == 0x8A1475) goto L_008A1475;
                if (_jt == 0x8A147B) goto L_008A147B;
                if (_jt == 0x8A1481) goto L_008A1481;
                if (_jt == 0x8A1486) goto L_008A1486;
                if (_jt == 0x8A1496) goto L_008A1496;
                if (_jt == 0x8A14A3) goto L_008A14A3;
                if (_jt == 0x8A14B0) goto L_008A14B0;
                if (_jt == 0x8A14BC) goto L_008A14BC;
                if (_jt == 0x8A14C9) goto L_008A14C9;
                if (_jt == 0x8A14D9) goto L_008A14D9;
    return invoke(_jt, a0);
                L_008A13E9:;
                gmem<uint16_t>(ecx_unk) = (uint16_t)(edx_unk & 0xFFFF0000 | field<uint16_t>(eax_unk, 0x10) & 0xFFFF);
                field<uint32_t>(eax_unk, 0x10) += 0xF8;
            } else {
                gmem<uint16_t>(ecx_unk) = (uint16_t)(edx_unk & 0xFFFF0000 | field<uint16_t>(eax_unk, 0x10) & 0xFFFF);
                field<uint32_t>(eax_unk, 0x10) += 0x88;
                goto L_008A14E7;
                L_008A140B:;
                gmem<uint16_t>(ecx_unk) = (uint16_t)(edx_unk & 0xFFFF0000 | field<uint16_t>(eax_unk, 0x10) & 0xFFFF);
                field<uint32_t>(eax_unk, 0x10) += 0x84;
                goto L_008A14E7;
                L_008A141E:;
                gmem<uint16_t>(ecx_unk) = (uint16_t)(edx_unk & 0xFFFF0000 | field<uint16_t>(eax_unk, 0x10) & 0xFFFF);
                field<uint32_t>(eax_unk, 0x10) += 0x11C;
                goto L_008A14E7;
                L_008A1431:;
                gmem<uint16_t>(ecx_unk) = (uint16_t)(edx_unk & 0xFFFF0000 | field<uint16_t>(eax_unk, 0x10) & 0xFFFF);
                field<uint32_t>(eax_unk, 0x10) += 0x8C;
                goto L_008A14E7;
                L_008A1444:;
                gmem<uint16_t>(ecx_unk) = (uint16_t)(edx_unk & 0xFFFF0000 | field<uint16_t>(eax_unk, 0x10) & 0xFFFF);
                field<uint32_t>(eax_unk, 0x10) += 0x94;
                goto L_008A14E7;
                L_008A1457:;
                field<uint32_t>(eax_unk, 0x14) += 0x18;
                goto L_008A14E7;
                L_008A1460:;
                field<uint32_t>(eax_unk, 0x14) += 0x58;
                goto L_008A14E7;
                L_008A1469:;
                field<uint32_t>(eax_unk, 0x14) += 0x4C;
                goto L_008A14E7;
                L_008A146F:;
                field<uint32_t>(eax_unk, 0x14) += 0x38;
                goto L_008A14E7;
                L_008A1475:;
                field<uint32_t>(eax_unk, 0x14) += 0x14;
                goto L_008A14E7;
                L_008A147B:;
                field<uint32_t>(eax_unk, 0x14) += 0x78;
                goto L_008A14E7;
                L_008A1481:;
                field<uint32_t>(eax_unk, 0x14) += 0x20;
                goto L_008A14E7;
                L_008A1486:;
                gmem<uint16_t>(ecx_unk) = (uint16_t)(edx_unk & 0xFFFF0000 | field<uint16_t>(eax_unk, 0x10) & 0xFFFF);
                field<uint32_t>(eax_unk, 0x10) += 0x9C;
                goto L_008A14E7;
                L_008A1496:;
                gmem<uint16_t>(ecx_unk) = (uint16_t)(edx_unk & 0xFFFF0000 | field<uint16_t>(eax_unk, 0x10) & 0xFFFF);
                field<uint32_t>(eax_unk, 0x10) += 0x1C;
                goto L_008A14E7;
                L_008A14A3:;
                gmem<uint16_t>(ecx_unk) = (uint16_t)(edx_unk & 0xFFFF0000 | field<uint16_t>(eax_unk, 0x10) & 0xFFFF);
                field<uint32_t>(eax_unk, 0x10) += 4;
                goto L_008A14E7;
                L_008A14B0:;
                gmem<uint16_t>(ecx_unk) = (uint16_t)(edx_unk & 0xFFFF0000 | field<uint16_t>(eax_unk, 0x10) & 0xFFFF);
                field<uint32_t>(eax_unk, 0x10) += 0x20;
                goto L_008A14E7;
                L_008A14BC:;
                gmem<uint16_t>(ecx_unk) = (uint16_t)(edx_unk & 0xFFFF0000 | field<uint16_t>(eax_unk, 0x10) & 0xFFFF);
                field<uint32_t>(eax_unk, 0x10) += 0x18;
                goto L_008A14E7;
                L_008A14C9:;
                gmem<uint16_t>(ecx_unk) = (uint16_t)(edx_unk & 0xFFFF0000 | field<uint16_t>(eax_unk, 0x10) & 0xFFFF);
                field<uint32_t>(eax_unk, 0x10) += 0xFC;
                goto L_008A14E7;
                L_008A14D9:;
                gmem<uint16_t>(ecx_unk) = (uint16_t)(edx_unk & 0xFFFF0000 | field<uint16_t>(eax_unk, 0x10) & 0xFFFF);
                field<uint32_t>(eax_unk, 0x10) += 0x138;
            }
        } while (esi_unk + 1 != v_m8_unk);
    }
    return guest_undefined();
    L_008A14E7:;
}
// 0x008A2180 - Null__vtable_init_008A2180
// symbol-map: class Null, confirmed, cdecl
// installs the Null vtable 0xa165b4 (constructor/destructor)
// @lift 008A2180
// @this ecx
// @branches 20
// @indirect 2
// @calls 0089FEA0, 0089FF60, 008A0660, 008A0730, 008A0980, 008A0BD0, 008A0E20, 008A0EF0
uint32_t sub_008A2180(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2)
{
    uint32_t r41;
    uint32_t eax_unk = guest_undefined();
    uint32_t t42;
    uint32_t ebx_unk = guest_undefined();
    uint32_t _jt;
    uint32_t esi_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t v_m8;
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)a2;
    if ((int32_t)field<uint32_t>(in_edi, 0x8) <= 0) {
        r41 = invoke(gmem<uint32_t>(gmem<uint32_t>(g_00EC2B50) + 4), field<uint32_t>(in_edi, 0x8) + 0x10, 0);
        if (r41 == 0) goto L_008A21B5;
        t42 = field<uint32_t>(in_edi, 0x8);
        gmem<uint32_t>(eax_unk) = field<uint32_t>(in_edi, 0x8);
        field<uint32_t>(eax_unk, 0x4) = 0;
        g_00EC2B28 += t42;
    }
    field<uint32_t>(in_edi, 0x8c) = eax_unk;
    if (eax_unk != 0) {
        if (field<uint32_t>(in_edi, 0x98) != 0) {
            v_m8 = in_edi + 12;
            goto L_008A21E0;
            do {
                _jt = gmem<uint32_t>(gmem<uint8_t>(gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(field<uint32_t>(in_edi, 0x94), 0x4) + ebx_unk * 4)) + 0x8A22E1) * 4 + 0x8A22C0);
                if (_jt == 0x8A2208) goto L_008A2208;
                if (_jt == 0x8A222F) {
                    if (_jt == 0x8A2242) goto L_008A2242;
                    if (_jt == 0x8A2255) goto L_008A2255;
                    if (_jt == 0x8A2268) goto L_008A2268;
                    if (_jt == 0x8A2279) goto L_008A2279;
                    if (_jt == 0x8A228C) goto L_008A228C;
                    if (_jt == 0x8A229D) goto L_008A229D;
    return invoke(_jt);
                    L_008A2208:;
                    if (esi_unk != 0) {
                        sub_0089FEA0();
                        gmem<uint32_t>(esi_unk) = 0xA165B4;
                    }
                    sub_0089FF60(esi_unk, guest_undefined(), guest_undefined(), guest_undefined(), gmem<uint32_t>(field<uint32_t>(field<uint32_t>(in_edi, 0x94), 0x4) + ebx_unk * 4));
                } else {
                    if (esi_unk == 0) goto L_008A229D;
                    sub_008A0660();
                    gmem<uint32_t>(esi_unk) = 0xA165D4;
                    goto L_008A229D;
                    L_008A2242:;
                    if (esi_unk == 0) goto L_008A229D;
                    sub_008A0730();
                    gmem<uint32_t>(esi_unk) = 0xA16644;
                    goto L_008A229D;
                    L_008A2255:;
                    if (esi_unk == 0) goto L_008A229D;
                    sub_008A0980();
                    gmem<uint32_t>(esi_unk) = 0xA166B4;
                    goto L_008A229D;
                    L_008A2268:;
                    if (esi_unk == 0) goto L_008A229D;
                    sub_008A0BD0();
                    gmem<uint32_t>(esi_unk) = 0xA16724;
                    goto L_008A229D;
                    L_008A2279:;
                    if (esi_unk == 0) goto L_008A229D;
                    sub_008A0E20();
                    gmem<uint32_t>(esi_unk) = 0xA16794;
                    goto L_008A229D;
                    L_008A228C:;
                    if (esi_unk == 0) goto L_008A229D;
                    sub_008A0EF0();
                    gmem<uint32_t>(esi_unk) = 0xA16804;
                }
                field<uint32_t>(ebp_unk, 0xfffffffc) += 2;
            } while (ebx_unk + 1 != field<uint32_t>(in_edi, 0x98));
        }
        return eax_unk & 0xFFFFFF00 | 1;
    }
    return eax_unk & 0xFFFFFF00;
    L_008A21B5:;
    L_008A21E0:;
    L_008A229D:;
}
// 0x008A25A0 - Null__helper_008A25A0
// symbol-map: likely, cdecl
// helper used only by Null methods (2/2 named callers)
// @lift 008A25A0
// @branches 12
// @indirect 3
uint32_t sub_008A25A0(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t r29;
    uint32_t r30;
    uint32_t eax_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t _jt;
    uint32_t ecx_unk = guest_undefined();
    (void)in_edi;
    if (field<uint32_t>(in_esi, 0x90) == 0) {
        r29 = invoke(gmem<uint32_t>(gmem<uint32_t>(g_00EC2B40) + 0x14), field<uint32_t>(in_eax, 0x40), 0);
        field<uint32_t>(in_esi, 0x90) = r29;
    }
    if (field<uint32_t>(in_esi, 0x90) != 0) {
        r30 = invoke(field<uint32_t>(field<uint32_t>(in_esi, 0x90), 0x4));
        field<uint32_t>(in_esi, 0x94) = r30 + 0xB0;
        if (field<uint32_t>(r30, 0xb0) - 0x40 < 0) goto L_008A25F0;
        L_008A25F0:;
        field<uint32_t>(in_esi, 0x98) = eax_unk;
        field<uint32_t>(in_esi, 0x8) = 0;
        if (eax_unk == 0) goto L_008A2697;
        do {
            _jt = gmem<uint32_t>(gmem<uint8_t>(gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(field<uint32_t>(in_esi, 0x94), 0x4) + edx_unk * 4)) + 0x8A26B5) * 4 + 0x8A2698);
            if (_jt == 0x8A262C) goto L_008A262C;
            if (_jt == 0x8A263C) {
                if (_jt == 0x8A2648) goto L_008A2648;
                if (_jt == 0x8A2658) goto L_008A2658;
                if (_jt == 0x8A2668) goto L_008A2668;
                if (_jt == 0x8A2678) goto L_008A2678;
                if (_jt == 0x8A2686) goto L_008A2686;
    return invoke(_jt);
                L_008A262C:;
                gmem<uint16_t>(eax_unk) = (uint16_t)(ecx_unk & 0xFFFF0000 | field<uint16_t>(in_esi, 0x8) & 0xFFFF);
                field<uint32_t>(in_esi, 0x8) += 0xF8;
            } else {
                gmem<uint16_t>(eax_unk) = (uint16_t)(ecx_unk & 0xFFFF0000 | field<uint16_t>(in_esi, 0x8) & 0xFFFF);
                field<uint32_t>(in_esi, 0x8) += 0x88;
                goto L_008A2686;
                L_008A2648:;
                gmem<uint16_t>(eax_unk) = (uint16_t)(ecx_unk & 0xFFFF0000 | field<uint16_t>(in_esi, 0x8) & 0xFFFF);
                field<uint32_t>(in_esi, 0x8) += 0x84;
                goto L_008A2686;
                L_008A2658:;
                gmem<uint16_t>(eax_unk) = (uint16_t)(ecx_unk & 0xFFFF0000 | field<uint16_t>(in_esi, 0x8) & 0xFFFF);
                field<uint32_t>(in_esi, 0x8) += 0x11C;
                goto L_008A2686;
                L_008A2668:;
                gmem<uint16_t>(eax_unk) = (uint16_t)(ecx_unk & 0xFFFF0000 | field<uint16_t>(in_esi, 0x8) & 0xFFFF);
                field<uint32_t>(in_esi, 0x8) += 0x8C;
                goto L_008A2686;
                L_008A2678:;
                gmem<uint16_t>(eax_unk) = (uint16_t)(ecx_unk & 0xFFFF0000 | field<uint16_t>(in_esi, 0x8) & 0xFFFF);
                field<uint32_t>(in_esi, 0x8) += 0x94;
            }
        } while (edx_unk + 1 != field<uint32_t>(in_esi, 0x98));
    }
    return guest_undefined();
    L_008A2686:;
    L_008A2697:;
}
// 0x008A2960 - Null__vtable_init_008A2960
// symbol-map: class Null, confirmed, thiscall, 4 args
// installs the Null vtable 0xa165b4 (constructor/destructor)
// @lift 008A2960
// @this ecx
// @branches 35
// @indirect 2
// @calls 0089FEA0, 0089FF60, 008A0660, 008A0730, 008A0980, 008A0BD0, 008A0E20, 008A0EF0, 008A25A0, 008A2180, 008A00A0, 0089FBA0, 0089FE70, 008A04F0
uint32_t sub_008A2960(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0)
{
    uint32_t t106;
    uint32_t esi_unk = guest_undefined();
    uint32_t r107;
    uint32_t eax_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t t109;
    uint32_t edi_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t _jt;
    uint32_t ecx_unk = guest_undefined();
    uint32_t t128;
    uint32_t t134;
    uint32_t t135;
    uint32_t t136;
    uint32_t v_m10;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a1;
    (void)a0;
    t106 = field<uint32_t>(self, 0x10);
    v_m10 = self;
    if ((int32_t)t106 <= 0) {
        r107 = invoke(gmem<uint32_t>(gmem<uint32_t>(g_00EC2B50) + 4), esi_unk + 0x10, 0);
        if (r107 == 0) goto L_008A299D;
        gmem<uint32_t>(eax_unk) = esi_unk;
        field<uint32_t>(eax_unk, 0x4) = 0;
        g_00EC2B28 += esi_unk;
    }
    field<uint32_t>(self, 0xcc) = eax_unk;
    if (eax_unk != 0) {
        t109 = field<uint32_t>(field<uint32_t>(ebp_unk, 0x8), 0x10) - 0x40;
        field<uint32_t>(ebp_unk, 0xfffffff8) = 0x40;
        if (t109 < 0) {
            field<uint32_t>(ebp_unk, 0xfffffff8) = eax_unk;
        }
        if (field<uint32_t>(ebp_unk, 0xfffffff8) != 0) {
            field<uint32_t>(ebp_unk, 0xfffffffc) = field<uint32_t>(ebp_unk, 0xfffffff4) + 0x18;
            goto L_008A29E2;
            do {
                L_008A29E2:;
                _jt = gmem<uint32_t>(gmem<uint8_t>(gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(edi_unk, 0x14) + ebx_unk * 4)) + 0x8A2C0F) * 4 + 0x8A2BD0);
                if (_jt == 0x8A2A07) goto L_008A2A07;
                if (_jt == 0x8A2A2B) {
                    if (_jt == 0x8A2A45) goto L_008A2A45;
                    if (_jt == 0x8A2A5F) goto L_008A2A5F;
                    if (_jt == 0x8A2A79) goto L_008A2A79;
                    if (_jt == 0x8A2A91) goto L_008A2A91;
                    if (_jt == 0x8A2AAB) goto L_008A2AAB;
                    if (_jt == 0x8A2AC5) goto L_008A2AC5;
                    if (_jt == 0x8A2AFA) goto L_008A2AFA;
                    if (_jt == 0x8A2B1E) goto L_008A2B1E;
                    if (_jt == 0x8A2B42) goto L_008A2B42;
                    if (_jt == 0x8A2B62) goto L_008A2B62;
                    if (_jt == 0x8A2B7C) goto L_008A2B7C;
                    if (_jt == 0x8A2B95) goto L_008A2B95;
                    if (_jt == 0x8A2BAC) goto L_008A2BAC;
    return invoke(_jt);
                    L_008A2A07:;
                    if (field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffff4), 0xcc) != ecx_unk) {
                        sub_0089FEA0();
                        gmem<uint32_t>(field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffff4), 0xcc)) = 0xA165B4;
                    }
                    sub_0089FF60(esi_unk, guest_undefined(), guest_undefined(), guest_undefined(), gmem<uint32_t>(field<uint32_t>(edi_unk, 0x14) + ebx_unk * 4));
                } else {
                    if (field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffff4), 0xcc) == ecx_unk) goto L_008A2BAC;
                    sub_008A0660();
                    gmem<uint32_t>(field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffff4), 0xcc)) = 0xA165D4;
                    goto L_008A2BAC;
                    L_008A2A45:;
                    if (field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffff4), 0xcc) == ecx_unk) goto L_008A2BAC;
                    sub_008A0730();
                    gmem<uint32_t>(field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffff4), 0xcc)) = 0xA16644;
                    goto L_008A2BAC;
                    L_008A2A5F:;
                    if (field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffff4), 0xcc) == ecx_unk) goto L_008A2BAC;
                    sub_008A0980();
                    gmem<uint32_t>(field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffff4), 0xcc)) = 0xA166B4;
                    goto L_008A2BAC;
                    L_008A2A79:;
                    if (field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffff4), 0xcc) == ecx_unk) goto L_008A2BAC;
                    sub_008A0BD0();
                    gmem<uint32_t>(field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffff4), 0xcc)) = 0xA16724;
                    goto L_008A2BAC;
                    L_008A2A91:;
                    if (field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffff4), 0xcc) == ecx_unk) goto L_008A2BAC;
                    sub_008A0E20();
                    gmem<uint32_t>(field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffff4), 0xcc)) = 0xA16794;
                    goto L_008A2BAC;
                    L_008A2AAB:;
                    if (field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffff4), 0xcc) == ecx_unk) goto L_008A2BAC;
                    sub_008A0EF0();
                    gmem<uint32_t>(field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffff4), 0xcc)) = 0xA16804;
                    goto L_008A2BAC;
                    L_008A2AC5:;
                    if (field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffff4), 0xcc) != ecx_unk) {
                        t128 = field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffff4), 0xcc);
                        gmem<uint32_t>(field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffff4), 0xcc)) = ecx_unk;
                        field<uint32_t>(t128, 0x4) = ecx_unk;
                        field<uint32_t>(t128, 0x8) = ecx_unk;
                        field<uint32_t>(t128, 0x90) = ecx_unk;
                        field<uint32_t>(t128, 0x94) = ecx_unk;
                        field<uint32_t>(t128, 0x98) = ecx_unk;
                    }
                    sub_008A25A0(guest_undefined(), guest_undefined(), guest_undefined());
                    sub_008A2180(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
                    goto L_008A2BA9;
                    L_008A2AFA:;
                    if (field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffff4), 0xcc) != ecx_unk) {
                        sub_008A00A0();
                        gmem<uint32_t>(field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffff4), 0xcc)) = 0xA16874;
                    }
                    sub_0089FF60(esi_unk, guest_undefined(), guest_undefined(), guest_undefined(), gmem<uint32_t>(field<uint32_t>(edi_unk, 0x14) + ebx_unk * 4));
                    goto L_008A2BAC;
                    L_008A2B1E:;
                    if (field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffff4), 0xcc) == ecx_unk) goto L_008A2BAC;
                    t134 = field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffff4), 0xcc);
                    gmem<uint32_t>(field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffff4), 0xcc)) = 0xA1658C;
                    field<uint32_t>(t134, 0x1c) = ecx_unk;
                    field<uint32_t>(t134, 0x4) = 0;
                    field<uint32_t>(t134, 0x8) = 0;
                    field<uint32_t>(t134, 0xc) = 0;
                    field<uint32_t>(t134, 0x10) = 0;
                    field<uint32_t>(t134, 0x14) = 0;
                    goto L_008A2BAC;
                    L_008A2B42:;
                    if (field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffff4), 0xcc) == ecx_unk) goto L_008A2BAC;
                    t135 = field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffff4), 0xcc);
                    gmem<uint32_t>(field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffff4), 0xcc)) = 0xA16594;
                    field<uint32_t>(t135, 0x1c) = ecx_unk;
                    field<uint32_t>(t135, 0x4) = 0;
                    field<uint32_t>(t135, 0x8) = 0;
                    field<uint32_t>(t135, 0xc) = 0;
                    field<uint32_t>(t135, 0x10) = 0;
                    field<uint32_t>(t135, 0x14) = 0;
                    goto L_008A2BAC;
                    L_008A2B62:;
                    if (field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffff4), 0xcc) == ecx_unk) goto L_008A2BAC;
                    t136 = field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffff4), 0xcc);
                    gmem<uint32_t>(field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffff4), 0xcc)) = 0xA1659C;
                    field<uint32_t>(t136, 0x14) = ecx_unk;
                    field<uint32_t>(t136, 0x4) = 0;
                    field<uint32_t>(t136, 0x8) = 0;
                    field<uint32_t>(t136, 0xc) = 0;
                    goto L_008A2BAC;
                    L_008A2B7C:;
                    if (field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffff4), 0xcc) != ecx_unk) {
                        sub_0089FBA0();
                    }
                    sub_0089FF60(field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffff4), 0xcc), guest_undefined(), guest_undefined(), guest_undefined(), gmem<uint32_t>(field<uint32_t>(edi_unk, 0x14) + ebx_unk * 4));
                    goto L_008A2BAC;
                    L_008A2B95:;
                    if (field<uint16_t>(ebp_unk, 0xfffffffc) + field<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffff4), 0xcc) != ecx_unk) {
                        sub_0089FE70();
                    }
                    sub_008A04F0(guest_undefined(), guest_undefined());
                    L_008A2BA9:;
                }
                field<uint32_t>(ebp_unk, 0xfffffffc) += 2;
            } while (ebx_unk + 1 != field<uint32_t>(ebp_unk, 0xfffffff8));
        }
        return eax_unk & 0xFFFFFF00 | 1;
    }
    return eax_unk & 0xFFFFFF00;
    L_008A299D:;
    L_008A2BAC:;
}
    }
}
