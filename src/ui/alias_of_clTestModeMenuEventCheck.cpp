// ---------------------------------------------------------------------------
// alias_of_clTestModeMenuEventCheck.cpp - reconstructed runtime sources, group "alias_of_clTestModeMenuEventCheck" (2 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/alias_of_clTestModeMenuEventCheck.h"
namespace mkdx {
    namespace ui {
// 0x008144E3 - alias_of_clTestModeMenuEventCheck__vslot2_00A0FEE4_008144E3
// @lift 008144E3
// @branches 27
// @indirect 0
// @calls 004B9240, 008144B6, 006FDDE0, 008C68A1
uint32_t alias_of_clTestModeMenuEventCheck__vslot2_00A0FEE4_008144E3(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3)
{
    uint32_t t78;
    uint32_t t81;
    uint32_t ebx_unk = guest_undefined();
    uint32_t esp_unk = guest_undefined();
    uint32_t t86;
    uint32_t t84;
    uint32_t fpu_sw = guest_undefined();
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0 = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t t87;
    uint32_t _n;
    uint32_t _d;
    uint32_t ecx_unk = guest_undefined();
    uint32_t __sf__ = guest_undefined();
    uint32_t esp_after_call27 = guest_undefined();
    uint32_t t94;
    uint32_t esp_after_call28 = guest_undefined();
    uint32_t t100;
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t g_exceptionList;
    double _fp0;
    double _fp1;
    double _fp2;
    (void)a3;
    if (field<uint8_t>(field<uint32_t>(in_esi, 0xa0), 0x40) != 0) {
        t78 = field<uint32_t>(in_esi, 0x94);
        field<uint32_t>(in_esi, 0x4) = 0x20;
        sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t78) + 0x530) + (gmem<uint32_t>(gmem<uint32_t>(t78) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t78) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t78) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t78), in_esi, gmem<uint32_t>(gmem<uint32_t>(t78) + 0x530) + (gmem<uint32_t>(gmem<uint32_t>(t78) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t78) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t78) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t78), 0x50 - in_edi + (0x50 - in_edi) * 4, 0x2A4, gmem<uint32_t>(gmem<uint32_t>(t78) + 0x518), gmem<uint32_t>(gmem<uint32_t>(t78) + 0x510), in_ebx, 0, 0);
    }
    if (field<uint8_t>(field<uint32_t>(in_esi, 0xa0), 0x40) != 0) {
        t81 = field<uint32_t>(in_esi, 0x94);
        field<uint32_t>(in_esi, 0x4) = 0x21;
    return sub_008144B6(gmem<uint32_t>(t81), gmem<uint32_t>(gmem<uint32_t>(t81) + 0x538), ebx_unk, 0, 0);
    }
    _fp0 = field<uint32_t>(field<uint32_t>(esp_unk, 0x24), 0x1c);
    _fp0 = _fp0 + field<uint32_t>(field<uint32_t>(esp_unk, 0x24), 0x14);
    t84 = field<uint32_t>(in_esi, 0xa0);
    t86 = field<uint32_t>(esp_unk, 0x24);
    field<uint32_t>(esp_unk, 0x28) = _fp0;
    _fp1 = field<uint32_t>(esp_unk, 0x28);
    field<uint32_t>(t86, 0x14) = _fp1;
    if (((uint8_t)((t84 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        field<uint32_t>(esi_unk, 0x14) = _fp1;
        _fp2 = field<uint32_t>(esi_unk, 0x18);
    } else {
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        if (parity8((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 5)) goto L_0081467B;
        field<uint32_t>(esi_unk, 0x14) = _fp0;
        _fp1 = field<uint32_t>(esi_unk, 0x18);
    }
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    field<uint32_t>(esi_unk, 0x1c) = _fp0;
    L_0081467B:;
    if (field<uint32_t>(esi_unk, 0x20) == 1) goto L_0081482D;
    if (eax_unk == 2) goto L_0081482D;
    t87 = field<uint32_t>(esi_unk, 0x8);
    field<uint8_t>(esp_unk, 0x1b) = (uint8_t)(((edx_unk & 0xFFFFFF00 | (uint8_t)field<uint32_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) & 0xFF) & 0xFFFFFF00 | (uint8_t)(edx_unk & 0xFFFFFF00 | (uint8_t)field<uint32_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) & 0xFF) >> 5 & 0xFF) & 0xFFFFFF00 | (uint8_t)((edx_unk & 0xFFFFFF00 | (uint8_t)field<uint32_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) & 0xFF) & 0xFFFFFF00 | (uint8_t)(edx_unk & 0xFFFFFF00 | (uint8_t)field<uint32_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) & 0xFF) >> 5 & 0xFF) & 1 & 0xFF);
    if ((int32_t)t87 > 0x14) {
        if (_n % _d == 0) goto L_008146C6;
    }
    if ((uint8_t)edx_unk == 0) goto L_008146FD;
    L_008146C6:;
    L_008146D0:;
    field<uint32_t>(ecx_unk, 0x10) += ebx_unk;
    if (__sf__) {
        field<uint32_t>(ecx_unk, 0x10) = 0x17;
    }
    if (gmem<uint8_t>(esp_unk + (field<uint32_t>(ecx_unk, 0x10) + field<uint32_t>(ecx_unk, 0x10) * 2) * 4 + 0x314) != 1) {
        if ((int32_t)(edx_unk + 1) < 0x18) goto L_008146D0;
        goto L_00814763;
    }
    field<uint32_t>(ecx_unk, 0x14) = _fp0;
    _fp1 = field<uint32_t>(ecx_unk, 0x18);
    field<uint32_t>(ecx_unk, 0x1c) = _fp1;
    goto L_00814763;
    L_008146FD:;
    if ((int32_t)field<uint32_t>(field<uint32_t>(esp_unk, 0x24), 0xc) > 0x14) {
        _n = (field<uint32_t>(field<uint32_t>(esp_unk, 0x24), 0xc) & 0x80000000 ? 0xFFFFFFFF : 0) << 0x20 | field<uint32_t>(field<uint32_t>(esp_unk, 0x24), 0xc);
        if (_n % _d == 0) goto L_0081471F;
    }
    if ((uint8_t)ecx_unk == 0) goto L_00814763;
    L_0081471F:;
    L_00814730:;
    ++field<uint32_t>(eax_unk, 0x10);
    if (field<uint32_t>(eax_unk, 0x10) > 0x17) {
        field<uint32_t>(eax_unk, 0x10) = 0;
    }
    if (gmem<uint8_t>(esp_unk + (field<uint32_t>(eax_unk, 0x10) + field<uint32_t>(eax_unk, 0x10) * 2) * 4 + 0x314) != 1) {
        if ((int32_t)(edx_unk + 1) < 0x18) goto L_00814730;
        goto L_00814763;
    }
    field<uint32_t>(eax_unk, 0x14) = _fp0;
    _fp1 = field<uint32_t>(eax_unk, 0x18);
    field<uint32_t>(eax_unk, 0x1c) = _fp1;
    L_00814763:;
    if ((field<uint8_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) & 0x10) == 0) goto L_0081482D;
    if (field<uint32_t>(field<uint32_t>(esp_unk, 0x24), 0x10) != 0x16) {
        if (field<uint32_t>(field<uint32_t>(esp_unk, 0x24), 0x10) != 0x16) goto L_0081482D;
        if (g_00EAD0C8 == 0) goto L_0081482D;
        if (field<uint32_t>(g_00EAD0C8, 0x38) == 0) goto L_0081482D;
        L_008147A6:;
        if (field<uint32_t>(esp_unk, 0x24) != field<uint32_t>(eax_unk, 0x4)) {
            if (field<uint32_t>(eax_unk, 0x10) != 0) goto L_008147A6;
            goto L_0081482D;
        }
        eax_unk = 3;
        goto L_0081482D;
    }
    WaitForSingleObject(field<uint32_t>(g_00EC2A28, 0xc), field<uint32_t>(field<uint32_t>(field<uint32_t>(g_00EC2A28, 0xc), 0x54), 0xc4), ebx_unk);
    t94 = field<uint32_t>(field<uint32_t>(field<uint32_t>(g_00EC2A28, 0xc), 0x54), 0xc4);
    gmem<uint32_t>(esp_after_call27 + -4 + 0x2C) = field<uint32_t>(field<uint32_t>(field<uint32_t>(g_00EC2A28, 0xc), 0x54), 0x1c);
    ReleaseMutex(t94, field<uint32_t>(field<uint32_t>(field<uint32_t>(g_00EC2A28, 0xc), 0x54), 0xc4));
    if ((int32_t)gmem<uint32_t>(esp_after_call28 + 0x28) > 0) {
        WaitForSingleObject(field<uint32_t>(esi_unk, 0xc4), ebx_unk);
        ReleaseMutex(field<uint32_t>(esi_unk, 0xc4));
        if ((int32_t)field<uint32_t>(esi_unk, 0x1c) < 6) goto L_0081481B;
    }
    sub_006FDDE0();
    L_0081481B:;
    t100 = field<uint32_t>(esp_unk, 0x24);
    field<uint32_t>(field<uint32_t>(esp_unk, 0x24), 0x20) = 1;
    field<uint32_t>(t100, 0x24) = 0;
    L_0081482D:;
    g_exceptionList = field<uint32_t>(esp_unk, 0x3240);
    return sub_008C68A1(gmem<uint32_t>(esp_after_call0 + 16 + 0x3228) ^ esp_after_call0 + 16);
}
// 0x0081457D - alias_of_clTestModeMenuEventCheck__vslot2_00A0FEE4_0081457D
// @lift 0081457D
// @branches 27
// @indirect 0
// @calls 004B9240, 006FDDE0, 008C68A1
uint32_t alias_of_clTestModeMenuEventCheck__vslot2_00A0FEE4_0081457D(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2)
{
    uint32_t t72;
    uint32_t t75;
    uint32_t ebx_unk = guest_undefined();
    uint32_t esp_unk = guest_undefined();
    uint32_t t78;
    uint32_t eax_unk = guest_undefined();
    uint32_t fpu_sw = guest_undefined();
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0 = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t t79;
    uint32_t _n;
    uint32_t _d;
    uint32_t ecx_unk = guest_undefined();
    uint32_t __sf__ = guest_undefined();
    uint32_t esp_after_call27 = guest_undefined();
    uint32_t t86;
    uint32_t esp_after_call28 = guest_undefined();
    uint32_t t92;
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t g_exceptionList;
    double _fp0;
    double _fp1;
    double _fp2;
    (void)in_edi;
    (void)a2;
    if (field<uint8_t>(field<uint32_t>(in_esi, 0xa0), 0x40) != 0) {
        t72 = field<uint32_t>(in_esi, 0x94);
        field<uint32_t>(in_esi, 0x4) = 0x20;
        sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t72) + 0x530), in_esi, gmem<uint32_t>(gmem<uint32_t>(t72) + 0x530) + (gmem<uint32_t>(gmem<uint32_t>(t72) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t72) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t72) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t72), 0x190, 0x2A4, gmem<uint32_t>(gmem<uint32_t>(t72) + 0x518), gmem<uint32_t>(gmem<uint32_t>(t72) + 0x510), in_ebx, 0, 0);
    }
    if (field<uint8_t>(field<uint32_t>(in_esi, 0xa0), 0x40) != 0) {
        t75 = field<uint32_t>(in_esi, 0x94);
        field<uint32_t>(in_esi, 0x4) = 0x21;
        sub_004B9240(gmem<uint32_t>(gmem<uint32_t>(t75) + 0x558), in_esi, gmem<uint32_t>(gmem<uint32_t>(t75) + 0x558) + (gmem<uint32_t>(gmem<uint32_t>(t75) + 0x8) + (gmem<uint32_t>(gmem<uint32_t>(t75) + 0x4) + gmem<uint32_t>(gmem<uint32_t>(t75) + 0x4) * 4) * 2) * 4 + 12 + gmem<uint32_t>(t75), 0x2A8, 0x2A4, gmem<uint32_t>(gmem<uint32_t>(t75) + 0x540), gmem<uint32_t>(gmem<uint32_t>(t75) + 0x538), ebx_unk, 0, 0);
    }
    _fp0 = field<uint32_t>(field<uint32_t>(esp_unk, 0x24), 0x1c);
    _fp0 = _fp0 + field<uint32_t>(field<uint32_t>(esp_unk, 0x24), 0x14);
    t78 = field<uint32_t>(esp_unk, 0x24);
    field<uint32_t>(esp_unk, 0x28) = _fp0;
    _fp1 = field<uint32_t>(esp_unk, 0x28);
    field<uint32_t>(t78, 0x14) = _fp1;
    if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        field<uint32_t>(esi_unk, 0x14) = _fp1;
        _fp2 = field<uint32_t>(esi_unk, 0x18);
    } else {
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        if (parity8((uint8_t)(((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 5)) goto L_0081467B;
        field<uint32_t>(esi_unk, 0x14) = _fp0;
        _fp1 = field<uint32_t>(esi_unk, 0x18);
    }
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    field<uint32_t>(esi_unk, 0x1c) = _fp0;
    L_0081467B:;
    if (field<uint32_t>(esi_unk, 0x20) == 1) goto L_0081482D;
    if (eax_unk == 2) goto L_0081482D;
    t79 = field<uint32_t>(esi_unk, 0x8);
    field<uint8_t>(esp_unk, 0x1b) = (uint8_t)(((edx_unk & 0xFFFFFF00 | (uint8_t)field<uint32_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) & 0xFF) & 0xFFFFFF00 | (uint8_t)(edx_unk & 0xFFFFFF00 | (uint8_t)field<uint32_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) & 0xFF) >> 5 & 0xFF) & 0xFFFFFF00 | (uint8_t)((edx_unk & 0xFFFFFF00 | (uint8_t)field<uint32_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) & 0xFF) & 0xFFFFFF00 | (uint8_t)(edx_unk & 0xFFFFFF00 | (uint8_t)field<uint32_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) & 0xFF) >> 5 & 0xFF) & 1 & 0xFF);
    if ((int32_t)t79 > 0x14) {
        if (_n % _d == 0) goto L_008146C6;
    }
    if ((uint8_t)edx_unk == 0) goto L_008146FD;
    L_008146C6:;
    L_008146D0:;
    field<uint32_t>(ecx_unk, 0x10) += ebx_unk;
    if (__sf__) {
        field<uint32_t>(ecx_unk, 0x10) = 0x17;
    }
    if (gmem<uint8_t>(esp_unk + (field<uint32_t>(ecx_unk, 0x10) + field<uint32_t>(ecx_unk, 0x10) * 2) * 4 + 0x314) != 1) {
        if ((int32_t)(edx_unk + 1) < 0x18) goto L_008146D0;
        goto L_00814763;
    }
    field<uint32_t>(ecx_unk, 0x14) = _fp0;
    _fp1 = field<uint32_t>(ecx_unk, 0x18);
    field<uint32_t>(ecx_unk, 0x1c) = _fp1;
    goto L_00814763;
    L_008146FD:;
    if ((int32_t)field<uint32_t>(field<uint32_t>(esp_unk, 0x24), 0xc) > 0x14) {
        _n = (field<uint32_t>(field<uint32_t>(esp_unk, 0x24), 0xc) & 0x80000000 ? 0xFFFFFFFF : 0) << 0x20 | field<uint32_t>(field<uint32_t>(esp_unk, 0x24), 0xc);
        if (_n % _d == 0) goto L_0081471F;
    }
    if ((uint8_t)ecx_unk == 0) goto L_00814763;
    L_0081471F:;
    L_00814730:;
    ++field<uint32_t>(eax_unk, 0x10);
    if (field<uint32_t>(eax_unk, 0x10) > 0x17) {
        field<uint32_t>(eax_unk, 0x10) = 0;
    }
    if (gmem<uint8_t>(esp_unk + (field<uint32_t>(eax_unk, 0x10) + field<uint32_t>(eax_unk, 0x10) * 2) * 4 + 0x314) != 1) {
        if ((int32_t)(edx_unk + 1) < 0x18) goto L_00814730;
        goto L_00814763;
    }
    field<uint32_t>(eax_unk, 0x14) = _fp0;
    _fp1 = field<uint32_t>(eax_unk, 0x18);
    field<uint32_t>(eax_unk, 0x1c) = _fp1;
    L_00814763:;
    if ((field<uint8_t>(field<uint32_t>(g_00EC29F4, 0x10), 0x80) & 0x10) == 0) goto L_0081482D;
    if (field<uint32_t>(field<uint32_t>(esp_unk, 0x24), 0x10) != 0x16) {
        if (field<uint32_t>(field<uint32_t>(esp_unk, 0x24), 0x10) != 0x16) goto L_0081482D;
        if (g_00EAD0C8 == 0) goto L_0081482D;
        if (field<uint32_t>(g_00EAD0C8, 0x38) == 0) goto L_0081482D;
        L_008147A6:;
        if (field<uint32_t>(esp_unk, 0x24) != field<uint32_t>(eax_unk, 0x4)) {
            if (field<uint32_t>(eax_unk, 0x10) != 0) goto L_008147A6;
            goto L_0081482D;
        }
        eax_unk = 3;
        goto L_0081482D;
    }
    WaitForSingleObject(field<uint32_t>(g_00EC2A28, 0xc), field<uint32_t>(field<uint32_t>(field<uint32_t>(g_00EC2A28, 0xc), 0x54), 0xc4), ebx_unk);
    t86 = field<uint32_t>(field<uint32_t>(field<uint32_t>(g_00EC2A28, 0xc), 0x54), 0xc4);
    gmem<uint32_t>(esp_after_call27 + -4 + 0x2C) = field<uint32_t>(field<uint32_t>(field<uint32_t>(g_00EC2A28, 0xc), 0x54), 0x1c);
    ReleaseMutex(t86, field<uint32_t>(field<uint32_t>(field<uint32_t>(g_00EC2A28, 0xc), 0x54), 0xc4));
    if ((int32_t)gmem<uint32_t>(esp_after_call28 + 0x28) > 0) {
        WaitForSingleObject(field<uint32_t>(esi_unk, 0xc4), ebx_unk);
        ReleaseMutex(field<uint32_t>(esi_unk, 0xc4));
        if ((int32_t)field<uint32_t>(esi_unk, 0x1c) < 6) goto L_0081481B;
    }
    sub_006FDDE0();
    L_0081481B:;
    t92 = field<uint32_t>(esp_unk, 0x24);
    field<uint32_t>(field<uint32_t>(esp_unk, 0x24), 0x20) = 1;
    field<uint32_t>(t92, 0x24) = 0;
    L_0081482D:;
    g_exceptionList = field<uint32_t>(esp_unk, 0x3240);
    return sub_008C68A1(gmem<uint32_t>(esp_after_call0 + 16 + 0x3228) ^ esp_after_call0 + 16);
}
    }
}
