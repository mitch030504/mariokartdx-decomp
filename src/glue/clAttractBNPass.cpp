// ---------------------------------------------------------------------------
// clAttractBNPass.cpp - reconstructed glue sources, group "clAttractBNPass" (12 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/clAttractBNPass.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x007739B0 - clAttractBNPass__helper_007739B0
// symbol-map: class clAttractBNPass, likely, cdecl
// helper with a clAttractBNPass plurality among named callers (1/2)
// @lift 007739B0
// @branches 4
// @indirect 1
uint32_t sub_007739B0(uint32_t in_eax)
{
    uint32_t t11;
    if (field<uint32_t>(in_eax, 0x8) != 6) {
        if (field<uint32_t>(in_eax, 0x8) == 5) goto L_007739EF;
        if (field<uint32_t>(in_eax, 0x8) == 1) goto L_007739EF;
        field<uint32_t>(in_eax, 0x14) = 14;
        field<uint32_t>(in_eax, 0x8) = 5;
        if (field<uint8_t>(in_eax, 0x21) == 0) goto L_007739EF;
        t11 = field<uint32_t>(in_eax, 0x24) + 0x58;
        field<uint8_t>(in_eax, 0x21) = 0;
        invoke(gmem<uint32_t>(gmem<uint32_t>(t11) + 0x14), 0x5C76F347, 2);
    }
    return guest_undefined();
    L_007739EF:;
}
// 0x007739F0 - clAttractBNPass__helper_007739F0
// symbol-map: likely
// helper used only by clAttractBNPass methods (1/1 named direct callers)
// @lift 007739F0
// @branches 2
// @indirect 1
uint32_t sub_007739F0(uint32_t in_eax)
{
    uint32_t r4;
    uint32_t eax_unk = guest_undefined();
    r4 = invoke(field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x24), 0x58), 0x20), gmem<uint32_t>(field<uint32_t>(in_eax, 0x10) * 4 + 0xA9BF64));
    if ((uint8_t)r4 != 2) {
        if ((uint8_t)eax_unk == 4) goto L_00773A17;
        return 1;
    }
    return 0;
    L_00773A17:;
}
// 0x00773A20 - clAttractBNPass__helper_00773A20
// symbol-map: likely
// helper used only by clAttractBNPass methods (1/1 named direct callers)
// @lift 00773A20
// @branches 2
// @indirect 3
uint32_t sub_00773A20(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1)
{
    double _fp0;
    double _fp1;
    uint32_t esi_unk = guest_undefined();
    uint32_t t35;
    uint32_t t37;
    uint32_t t36;
    uint32_t t33;
    uint32_t t38;
    uint32_t edx_unk = guest_undefined();
    uint32_t r39;
    uint32_t v_m18_unk = guest_undefined();
    uint32_t t40;
    uint32_t ebx_unk = guest_undefined();
    uint32_t r43;
    uint32_t v_m14;
    uint32_t v_m10;
    uint32_t v_mC;
    uint32_t v_m8;
    uint32_t v_m18;
    (void)in_ebx;
    (void)in_esi;
    (void)a1;
    if (gmem<uint32_t>(field<uint32_t>(in_edi, 0x10) + field<uint32_t>(in_edi, 0x10) + (field<uint32_t>(in_edi, 0x10) + field<uint32_t>(in_edi, 0x10)) + 0x990904) == 0) {
    }
    _fp0 = 0.0;
    t33 = gmem<uint32_t>(field<uint32_t>(in_edi, 0x10) + field<uint32_t>(in_edi, 0x10) + (field<uint32_t>(in_edi, 0x10) + field<uint32_t>(in_edi, 0x10)) + 0x9908D0);
    t35 = field<uint32_t>(in_edi, 0x24);
    v_m14 = _fp0;
    t36 = field<uint32_t>(esi_unk, 0x40);
    v_m10 = _fp0;
    _fp1 = 1.0;
    t37 = field<uint32_t>(t35, 0x8);
    v_mC = _fp1;
    v_m8 = _fp1;
    t38 = field<uint32_t>(t37, 0x70);
    v_m18 = t36 + (t33 + t33 * 4) * 4;
    if (t38 != 0) {
        r39 = invoke(gmem<uint32_t>(gmem<uint32_t>(esi_unk) + 0x24), edx_unk);
        t40 = field<uint32_t>(esi_unk, 0x1c) + (r39 + r39 * 4) * 4;
        gmem<uint32_t>(field<uint32_t>(esi_unk, 0x1c) + (r39 + r39 * 4) * 4) = v_m18_unk;
        field<uint32_t>(t40, 0x4) = _fp0;
        field<uint32_t>(t40, 0x8) = _fp0;
        field<uint32_t>(t40, 0xc) = _fp1;
        field<uint32_t>(t40, 0x10) = _fp1;
    }
    invoke(field<uint32_t>(field<uint32_t>(ebx_unk, 0x58), 0x14), gmem<uint32_t>(field<uint32_t>(in_edi, 0x10) + field<uint32_t>(in_edi, 0x10) + (field<uint32_t>(in_edi, 0x10) + field<uint32_t>(in_edi, 0x10)) * 1 + 0xA9BF98), gmem<uint32_t>(field<uint32_t>(in_edi, 0x10) + field<uint32_t>(in_edi, 0x10) + (field<uint32_t>(in_edi, 0x10) + field<uint32_t>(in_edi, 0x10)) + 0x990938));
    r43 = invoke(field<uint32_t>(field<uint32_t>(ebx_unk, 0x58), 0x14), gmem<uint32_t>(field<uint32_t>(in_edi, 0x10) * 4 + 0xA9BF64), 1);
    field<uint32_t>(in_edi, 0x18) = 0;
    return r43;
}
// 0x007747F0 - clAttractBNPass__helper_007747F0
// symbol-map: class clAttractBNPass, likely, stdcall, 4 args
// helper used only by clAttractBNPass methods (1/1 named callers)
// @lift 007747F0
// @this ecx
// @branches 15
// @indirect 6
// @calls 00773A20, 007739F0
uint32_t sub_007747F0(uint32_t in_eax, uint32_t self, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1, uint32_t a6, uint32_t a3, uint32_t a4)
{
    uint32_t _jt;
    uint32_t t41;
    uint32_t r44;
    uint32_t t47;
    uint32_t r50;
    double _fp0;
    (void)self;
    (void)in_edi;
    (void)a2;
    (void)a1;
    (void)a6;
    (void)a3;
    (void)a4;
    if (field<uint32_t>(in_eax, 0x8) <= 6) {
        _jt = gmem<uint32_t>(field<uint32_t>(in_eax, 0x8) * 4 + 0x7748F4);
        if (_jt == 0x774809) goto L_00774809;
        if (_jt == 0x77482C) {
            if (_jt == 0x77484B) goto L_0077484B;
            if (_jt == 0x774871) goto L_00774871;
            if (_jt == 0x774881) goto L_00774881;
            if (_jt == 0x7748B2) goto L_007748B2;
            if (_jt == 0x7748E2) goto L_007748E2;
    return invoke(_jt, a0);
            L_00774809:;
            if (field<uint32_t>(in_eax, 0x24) == 0) goto L_007748E2;
            if (field<uint32_t>(in_eax, 0x2c) == 0) goto L_007748E2;
            if (field<uint32_t>(in_eax, 0x34) == 0) goto L_007748E2;
        } else {
            t41 = field<uint32_t>(in_eax, 0x10);
            field<uint32_t>(in_eax, 0x8) = 3;
            invoke(gmem<uint32_t>(t41 * 4 + 0xA799F0));
            sub_00773A20(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
            goto L_007748E2;
            L_0077484B:;
            r44 = sub_007739F0(guest_undefined());
            if ((uint8_t)r44 != 0) goto L_007748E2;
            invoke(gmem<uint32_t>(field<uint32_t>(in_eax, 0x10) * 4 + 0xA79A24));
            field<uint32_t>(in_eax, 0x8) = 4;
            goto L_007748E2;
            L_00774871:;
            invoke(gmem<uint32_t>(field<uint32_t>(in_eax, 0x10) * 4 + 0xA7981C));
            goto L_007748E2;
            L_00774881:;
            t47 = field<uint32_t>(in_eax, 0x10);
            field<uint32_t>(in_eax, 0x8) = 6;
            invoke(gmem<uint32_t>(t47 * 4 + 0xA79A58));
            invoke(field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x24), 0x58), 0x14), gmem<uint32_t>(field<uint32_t>(in_eax, 0x10) * 4 + 0xA9BF64), 2);
            goto L_007748E2;
            L_007748B2:;
            r50 = sub_007739F0(guest_undefined());
            if ((uint8_t)r50 != 0) goto L_007748E2;
            if (field<uint32_t>(in_eax, 0x14) != 14) {
                field<uint32_t>(in_eax, 0x10) = field<uint32_t>(in_eax, 0x14);
                field<uint32_t>(in_eax, 0x14) = 14;
                field<uint32_t>(in_eax, 0x8) = 2;
                goto L_007748E2;
            }
            field<uint32_t>(in_eax, 0x10) = 14;
        }
        field<uint32_t>(in_eax, 0x8) = 1;
    }
    if (field<uint8_t>(in_eax, 0x4) != 0) {
        _fp0 = gmem<uint32_t>(in_eax);
        _fp0 = _fp0 + a0;
        gmem<uint32_t>(in_eax) = f2u(_fp0);
    }
    return guest_undefined();
    L_007748E2:;
}
// 0x007B6630 - clAttractBNPass__vslot6_009FC60C
// symbol-map: class clAttractBNPass, confirmed, thiscall
// vtable slot 6 of clAttractBNPass (RTTI vftable 0x9fc60c)
// @lift 007B6630
// @this ecx
// @branches 2
// @indirect 0
// @calls 00833670
uint32_t clAttractBNPass__vslot6_009FC60C(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    (void)in_edi;
    if (field<uint32_t>(self, 0x2c) == 0) {
        sub_00833670(self, 0x9FC300, in_esi);
    }
    if (field<uint32_t>(self, 0x30) < 0x10) goto L_007B6657;
    L_007B6657:;
    return guest_undefined();
}
// 0x007B6810 - clAttractBNPass__dtor_009FC60C
// symbol-map: class clAttractBNPass, confirmed, thiscall, 4 args
// vtable slot 0 of clAttractBNPass (RTTI vftable 0x9fc60c)
// @lift 007B6810
// @this ecx
// @branches 1
// @indirect 1
// @calls 007B6840
uint32_t clAttractBNPass__dtor_009FC60C(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_007B6840(self, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x007B6840 - clAttractBNPass__vtable_init_007B6840
// symbol-map: class clAttractBNPass, confirmed, stdcall, 4 args
// installs the clAttractBNPass vtable 0x9fc60c (constructor/destructor)
// @lift 007B6840
// @this ecx
// @branches 10
// @indirect 3
// @calls 005E5CB0, 008C6F7E, 0060D900, 00402CD0, 007737A0
uint32_t sub_007B6840(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1, uint32_t a7)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t66;
    uint32_t t67;
    uint32_t ebp_unk = guest_undefined();
    uint32_t t72;
    uint32_t t74;
    uint32_t eax_unk = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m8;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    (void)a1;
    (void)a7;
    g_exceptionList = frame - 12;
    gmem<uint32_t>(a0) = 0x9FC60C;
    v_m8 = 4;
    if (field<uint32_t>(a0, 0x128) != 0) {
        sub_005E5CB0(self);
        field<uint32_t>(a0, 0x128) = 0;
    }
    sub_008C6F7E(g_00EC3738 + 0x10C, 0, 0x64);
    field<uint32_t>(g_00EC3738, 0x10) = 0;
    field<uint32_t>(g_00EC3738, 0x14) = 0;
    if (field<uint32_t>(g_00EC3738, 0xfc) < 2) {
        field<uint32_t>(g_00EC3738, 0xf0) = 10;
    }
    if (field<uint32_t>(g_00EAEE6C, 0x14) != 0) {
        if (field<uint8_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x482) == 0) goto L_007B68FB;
        invoke(field<uint32_t>(field<uint32_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x450), 0x14), 0x7EAE8651, 2);
        t66 = field<uint32_t>(g_00EAEE6C, 0x14);
        field<uint16_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x480) = 0;
        field<uint8_t>(t66, 0x482) = 0;
    }
    if (field<uint32_t>(a0, 0x170) >= 0x10) {
        t67 = field<uint32_t>(a0, 0x15c);
        --g_00EAF02C;
        free(t67);
    }
    field<uint32_t>(a0, 0x170) = 15;
    field<uint32_t>(a0, 0x16c) = 0;
    field<uint8_t>(a0, 0x15c) = 0;
    field<uint32_t>(ebp_unk, 0xfffffff0) = a0 + 0x98;
    field<uint32_t>(a0, 0x98) = 0x9DAB14;
    field<uint8_t>(ebp_unk, 0xfffffffc) = 5;
    sub_0060D900(a0 + 0x98 + 0x84);
    field<uint8_t>(ebp_unk, 0xfffffffc) = 2;
    sub_00402CD0(a0 + 0x98 + 12);
    field<uint8_t>(ebp_unk, 0xfffffffc) = 1;
    sub_007737A0(a0 + 0x38, a0 + 0x38);
    if (field<uint32_t>(a0, 0x30) >= 0x10) {
        t72 = field<uint32_t>(a0, 0x1c);
        --g_00EAF02C;
        free(t72);
    }
    field<uint32_t>(a0, 0x30) = 15;
    field<uint32_t>(a0, 0x2c) = 0;
    field<uint8_t>(a0, 0x1c) = 0;
    t74 = field<uint32_t>(a0, 0x4);
    gmem<uint32_t>(a0) = 0xA101D0;
    if (gmem<uint32_t>(field<uint32_t>(g_00EC3740, 0x8) + (t74 + t74 * 2) * 4) == a0) {
        gmem<uint32_t>(eax_unk) = field<uint32_t>(a0, 0x10);
    }
    if (field<uint32_t>(eax_unk, 0x4) == a0) {
        field<uint32_t>(eax_unk, 0x4) = field<uint32_t>(a0, 0xc);
    }
    if (field<uint32_t>(a0, 0xc) != 0) {
        field<uint32_t>(field<uint32_t>(a0, 0xc), 0x10) = field<uint32_t>(a0, 0x10);
    }
    if (field<uint32_t>(a0, 0x10) != 0) {
        field<uint32_t>(field<uint32_t>(a0, 0x10), 0xc) = field<uint32_t>(a0, 0xc);
    }
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return guest_undefined();
    L_007B68FB:;
}
// 0x007B71A0 - clAttractBNPass__member_007B71A0
// symbol-map: class clAttractBNPass, likely, thiscall
// member of clAttractBNPass inferred from its field signature (no role recovered)
// @lift 007B71A0
// @this ecx
// @branches 15
// @indirect 2
// @calls 008C6F7E, 00830D10, 00773940, 007739B0, 007B8620, 007FB820, 008C6AED, 00868D60
uint32_t clAttractBNPass__member_007B71A0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t t58;
    uint32_t esi_unk = guest_undefined();
    uint32_t r67;
    uint32_t t72;
    uint32_t t76;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    if (field<uint8_t>(self, 0x58) == 0) goto L_007B729B;
    t58 = field<uint32_t>(self, 0x50);
    field<uint32_t>(self, 0x178) = 0;
    sub_008C6F7E(self, g_00EC3738 + 0x20, 0, 0xD0);
    if (t58 != 0) {
        sub_00830D10(3);
        field<uint32_t>(g_00EC3738, 0xfc) = esi_unk;
        field<uint32_t>(g_00EC3738, 0xf0) = 2;
        field<uint32_t>(g_00EC3738, 0x108) = 0x1008080;
        field<uint32_t>(self, 0x130) = 8;
        field<uint8_t>(self, 0x17c) = 1;
        sub_00773940(esi_unk + 4);
    } else {
        if (esi_unk != 1) {
            if (esi_unk != 2) goto L_007B729B;
        }
        sub_00830D10(3);
        sub_007739B0(guest_undefined());
        sub_008C6F7E(g_00EC3738 + 0x20, g_00EC3738 + 0x20, 0, 0xD0);
        sub_008C6F7E(g_00EC3738 + 0x10C, 0, 0x64);
        field<uint32_t>(g_00EC3738, 0x10) = 0;
        field<uint32_t>(g_00EC3738, 0x14) = 0;
        if ((int32_t)field<uint32_t>(g_00EC3738, 0xfc) < 2) {
            field<uint32_t>(g_00EC3738, 0xf0) = 10;
        }
        sub_007B8620(guest_undefined());
        field<uint32_t>(self, 0x130) = 0;
        field<uint8_t>(self, 0x17e) = 0;
    }
    if (field<uint32_t>(g_00EAEE6C, 0x14) != 0) {
        r67 = sub_007FB820();
        if (r67 <= 0) goto L_007B72BD;
    }
    if (field<uint8_t>(self, 0x17e) != 0) {
        L_007B72BD:;
        if ((g_00EC3858 & 1) == 0) {
            g_00EC3858 |= 1;
            g_00EC3860 = 0;
            sub_008C6AED(0x942600);
        }
        sub_00868D60(3, 0x9FC500, 0x1B);
        if (field<uint32_t>(self, 0x40) != 6) {
            if (field<uint32_t>(self, 0x40) == 5) goto L_007B7337;
            if (field<uint32_t>(self, 0x40) == 1) goto L_007B7337;
            field<uint32_t>(self, 0x4c) = 14;
            field<uint32_t>(self, 0x40) = 5;
            if (field<uint8_t>(self, 0x59) == 0) goto L_007B7337;
            t72 = field<uint32_t>(self, 0x5c) + 0x58;
            field<uint8_t>(self, 0x59) = 0;
            invoke(gmem<uint32_t>(gmem<uint32_t>(t72) + 0x14), 0x5C76F347, 2);
        }
        sub_008C6F7E(g_00EC3738 + 0x20, 0, 0xD0);
        if (field<uint32_t>(g_00EAEE6C, 0x14) != 0) {
            if (field<uint8_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x482) == 0) goto L_007B7388;
            invoke(field<uint32_t>(field<uint32_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x450), 0x14), 0x7EAE8651, 2);
            t76 = field<uint32_t>(g_00EAEE6C, 0x14);
            field<uint16_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x480) = 0;
            field<uint8_t>(t76, 0x482) = 0;
        }
        field<uint32_t>(self, 0x130) = 0;
        field<uint8_t>(self, 0x17e) = 0;
    }
    return guest_undefined();
    L_007B729B:;
    L_007B7337:;
    L_007B7388:;
}
// 0x007B80D0 - clAttractBNPass__member_007B80D0
// symbol-map: class clAttractBNPass, likely, thiscall
// member of clAttractBNPass inferred from its field signature (no role recovered)
// @lift 007B80D0
// @this ecx
// @branches 10
// @indirect 2
// @calls 007FB820, 006CAF80
uint32_t clAttractBNPass__member_007B80D0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t r25;
    uint32_t edi_unk = guest_undefined();
    uint32_t r26;
    uint32_t eax_unk = guest_undefined();
    uint32_t t29;
    uint32_t t32;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    if (field<uint32_t>(g_00EAEE6C, 0x14) != 0) {
        r25 = sub_007FB820(self);
        if ((int32_t)r25 <= 0) goto L_007B8106;
    }
    r26 = sub_006CAF80(edi_unk);
    if ((uint8_t)r26 == 0) {
        if (field<uint8_t>(self, 0x17e) == (uint8_t)eax_unk) goto L_007B8194;
    }
    if (field<uint32_t>(self, 0x40) != 6) {
        if (field<uint32_t>(self, 0x40) == 5) goto L_007B8145;
        if (field<uint32_t>(self, 0x40) == 1) goto L_007B8145;
        field<uint32_t>(self, 0x4c) = 14;
        field<uint32_t>(self, 0x40) = 5;
        if (field<uint8_t>(self, 0x59) == 0) goto L_007B8145;
        t29 = field<uint32_t>(self, 0x5c) + 0x58;
        field<uint8_t>(self, 0x59) = 0;
        invoke(gmem<uint32_t>(gmem<uint32_t>(t29) + 0x14), 0x5C76F347, 2);
    }
    if (field<uint32_t>(g_00EAEE6C, 0x14) != 0) {
        if (field<uint8_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x482) == 0) goto L_007B8183;
        invoke(field<uint32_t>(field<uint32_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x450), 0x14), 0x7EAE8651, 2);
        t32 = field<uint32_t>(g_00EAEE6C, 0x14);
        field<uint16_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x480) = 0;
        field<uint8_t>(t32, 0x482) = 0;
    }
    field<uint32_t>(self, 0x130) = 0;
    field<uint8_t>(self, 0x17e) = 0;
    L_007B8194:;
    return guest_undefined();
    L_007B8106:;
    L_007B8145:;
    L_007B8183:;
}
// 0x007B8100 - clAttractBNPass__member_007B8100
// symbol-map: class clAttractBNPass, likely, cdecl
// member of clAttractBNPass inferred from its field signature (no role recovered)
// @lift 007B8100
// @branches 7
// @indirect 2
uint32_t clAttractBNPass__member_007B8100(uint32_t in_ebx, uint32_t in_esi)
{
    uint32_t __zf__ = guest_undefined();
    uint32_t t17;
    uint32_t t20;
    (void)in_esi;
    if (!__zf__) {
        if (field<uint32_t>(in_ebx, 0x40) != 6) {
            if (field<uint32_t>(in_ebx, 0x40) == 5) goto L_007B8145;
            if (field<uint32_t>(in_ebx, 0x40) == 1) goto L_007B8145;
            field<uint32_t>(in_ebx, 0x4c) = 14;
            field<uint32_t>(in_ebx, 0x40) = 5;
            if (field<uint8_t>(in_ebx, 0x59) == 0) goto L_007B8145;
            t17 = field<uint32_t>(in_ebx, 0x5c) + 0x58;
            field<uint8_t>(in_ebx, 0x59) = 0;
            invoke(gmem<uint32_t>(gmem<uint32_t>(t17) + 0x14), 0x5C76F347, 2);
        }
        if (field<uint32_t>(g_00EAEE6C, 0x14) != 0) {
            if (field<uint8_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x482) == 0) goto L_007B8183;
            invoke(field<uint32_t>(field<uint32_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x450), 0x14), 0x7EAE8651, 2);
            t20 = field<uint32_t>(g_00EAEE6C, 0x14);
            field<uint16_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x480) = 0;
            field<uint8_t>(t20, 0x482) = 0;
        }
        field<uint32_t>(in_ebx, 0x130) = 0;
        field<uint8_t>(in_ebx, 0x17e) = 0;
    }
    return guest_undefined();
    L_007B8145:;
    L_007B8183:;
}
// 0x007B81A0 - clAttractBNPass__vslot2_009FC60C
// symbol-map: class clAttractBNPass, confirmed, thiscall, 4 args
// vtable slot 2 of clAttractBNPass (RTTI vftable 0x9fc60c)
// @lift 007B81A0
// @this ecx
// @branches 6
// @indirect 3
// @calls 007747F0, 007FB6C0
uint32_t clAttractBNPass__vslot2_009FC60C(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0)
{
    double _fp0;
    uint32_t esp_after_call16 = guest_undefined();
    uint32_t t30 = guest_undefined();
    uint32_t ecx_clobber = guest_undefined();
    uint32_t r32;
    uint32_t r33;
    uint32_t v_m14;
    _fp0 = a0;
    v_m14 = _fp0;
    sub_007747F0(guest_undefined(), self, guest_undefined(), guest_undefined(), self, in_edi, in_esi, in_ebx, a4);
    _fp0 = a0;
    gmem<uint32_t>(esp_after_call16 + -4) = f2u(_fp0);
    invoke(t30, ecx_clobber);
    if (field<uint32_t>(g_00EAEE6C, 0x14) != 0) {
        r32 = sub_007FB6C0();
        if ((uint8_t)r32 == 0) goto L_007B8235;
        if (field<uint32_t>(self, 0x40) == 0) goto L_007B8235;
        r33 = invoke(field<uint32_t>(field<uint32_t>(self, 0x98), 0x8));
        if ((uint8_t)r33 == 0) goto L_007B8235;
        invoke(gmem<uint32_t>(field<uint32_t>(self, 0x130) * 4 + 0xA77E38));
        ++field<uint32_t>(self, 0x178);
        if (field<uint8_t>(self, 0x17c) != 1) goto L_007B8235;
        if ((int32_t)field<uint32_t>(self, 0x178) <= 0x3C) goto L_007B8235;
        field<uint8_t>(self, 0x17c) = 0;
    }
    return guest_undefined();
    L_007B8235:;
}
// 0x007B8620 - clAttractBNPass__helper_007B8620
// symbol-map: class clAttractBNPass, likely, cdecl
// helper with a clAttractBNPass plurality among named callers (1/2)
// @lift 007B8620
// @branches 2
// @indirect 1
uint32_t sub_007B8620(uint32_t in_esi)
{
    uint32_t t6;
    (void)in_esi;
    if (field<uint32_t>(g_00EAEE6C, 0x14) != 0) {
        if (field<uint8_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x482) == 0) goto L_007B865F;
        invoke(field<uint32_t>(field<uint32_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x450), 0x14), 0x7EAE8651, 2);
        t6 = field<uint32_t>(g_00EAEE6C, 0x14);
        field<uint16_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x480) = 0;
        field<uint8_t>(t6, 0x482) = 0;
    }
    return guest_undefined();
    L_007B865F:;
}
    }
}
