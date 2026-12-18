// ---------------------------------------------------------------------------
// clCourseMirrorSelectScene.cpp - reconstructed runtime sources, group "clCourseMirrorSelectScene" (21 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clCourseMirrorSelectScene.h"
namespace mkdx {
    namespace ui {
// 0x00787C30 - clCourseMirrorSelectScene__helper_00787C30
// @lift 00787C30
// @this ecx
// @branches 8
// @indirect 0
uint32_t sub_00787C30(uint32_t self, uint32_t in_esi, uint32_t a0)
{
    uint32_t _jt;
    uint32_t _ct;
    uint32_t r8;
    uint32_t eax_unk = guest_undefined();
    uint32_t phi1;
    (void)self;
    (void)a0;
    if (field<uint32_t>(g_00EAEE6C, 0x10) - 2 <= 3) {
        _jt = gmem<uint32_t>((field<uint32_t>(g_00EAEE6C, 0x10) - 2) * 4 + 0x787C9C);
        if (_jt != 0x787C47) {
            if (_jt == 0x787C7A) goto L_00787C7A;
            if (_jt == 0x787C7D) goto L_00787C7D;
            if (_jt == 0x787C8A) goto L_00787C8A;
    return invoke(_jt);
        }
        _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x20);
        r8 = invoke(_ct, 0xDB16D6D1);
        if ((uint8_t)r8 == 2) goto L_00787C67;
        if ((uint8_t)eax_unk != 4) {
            phi1 = 1;
            goto L_00787C69;
        }
        phi1 = 0;
        L_00787C69:;
        if ((uint8_t)(phi1 & 0xFFFFFF00 | (uint8_t)phi1 == 0 & 0xFF) == 0) goto L_00787C99;
        field<uint8_t>(in_esi, 0x94) = 1;
        return eax_unk & 0xFFFFFF00 | (uint8_t)eax_unk == 0 & 0xFF;
        L_00787C7A:;
        return eax_unk & 0xFFFFFF00 | 1;
        L_00787C7D:;
        return field<uint32_t>(in_esi, 0x8c) == 4 & 0xFF;
        L_00787C8A:;
        return field<uint32_t>(in_esi, 0x8c) == 6 & 0xFF;
    }
    L_00787C99:;
    return 0;
    L_00787C67:;
}
// 0x00787CB0 - clCourseMirrorSelectScene__helper_00787CB0
// @lift 00787CB0
// @this ecx
// @branches 2
// @indirect 0
uint32_t sub_00787CB0(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a0, uint32_t a1)
{
    uint32_t _ct;
    uint32_t phi1;
    uint32_t r11;
    uint32_t r12;
    (void)self;
    (void)in_esi;
    (void)a0;
    (void)a1;
    if (field<uint32_t>(in_edi, 0x90) != 1) {
        phi1 = 0x7921E924;
    } else {
        phi1 = 0x27CD6B7;
    }
    _ct = field<uint32_t>(field<uint32_t>(in_edi, 0x64), 0x14);
    invoke(_ct, phi1);
    if (field<uint32_t>(in_edi, 0x90) == 0) {
        _ct = field<uint32_t>(field<uint32_t>(in_edi, 0x64), 0x14);
        r11 = invoke(_ct, 0xE0C38F25, 5);
        field<uint32_t>(in_edi, 0x8c) = 5;
        return r11;
    }
    _ct = field<uint32_t>(field<uint32_t>(in_edi, 0x64), 0x14);
    r12 = invoke(_ct, 0x75E20447, 3);
    field<uint32_t>(in_edi, 0x8c) = 5;
    return r12;
}
// 0x00787D20 - clCourseMirrorSelectScene__helper_00787D20
// @lift 00787D20
// @branches 7
// @indirect 0
// @calls 00787AF0, 004B75D0
uint32_t sub_00787D20(uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _ct;
    uint32_t phi1;
    uint32_t phi2;
    if (field<uint32_t>(in_esi, 0x90) == 0) goto L_00787DDC;
    if (field<uint32_t>(in_esi, 0x90) == 1) {
        _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14);
        invoke(_ct, 0x27CD6B7, 2, in_edi);
        _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14);
        invoke(_ct, 0x7921E924, 0);
    }
    if (field<uint32_t>(in_esi, 0x90) != 1) {
        phi1 = 0xA9FB7647;
    } else {
        if (field<uint32_t>(in_esi, 0x90) != 0) goto L_00787D84;
        phi1 = 0xD6E40E6;
    }
    _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14);
    invoke(_ct, phi1, 0);
    L_00787D84:;
    --field<uint32_t>(in_esi, 0x90);
    sub_00787AF0(guest_undefined(), 0, guest_undefined());
    if (field<uint32_t>(in_esi, 0x90) != 1) {
        phi2 = 0xA9FB7647;
    } else {
        if (field<uint32_t>(in_esi, 0x90) != 0) goto L_00787DBC;
        phi2 = 0xD6E40E6;
    }
    _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14);
    invoke(_ct, phi2, 1);
    L_00787DBC:;
    if (g_00EC2A34 != 0) {
        sub_004B75D0(0, g_00EC2A34, field<uint32_t>(g_00EAEE70, 0x8c));
    }
    return 0;
    L_00787DDC:;
}
// 0x00787DE0 - clCourseMirrorSelectScene__helper_00787DE0
// @lift 00787DE0
// @branches 7
// @indirect 0
// @calls 00787AF0, 004B75D0
uint32_t sub_00787DE0(uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _ct;
    uint32_t phi1;
    uint32_t phi2;
    if (field<uint32_t>(in_esi, 0x90) == 1) goto L_00787E9C;
    if (field<uint32_t>(in_esi, 0x90) == 0) {
        _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14);
        invoke(_ct, 0x75E20447, 2, in_edi);
        _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14);
        invoke(_ct, 0xE0C38F25, 0);
    }
    if (field<uint32_t>(in_esi, 0x90) != 1) {
        phi1 = 0xA9FB7647;
    } else {
        if (field<uint32_t>(in_esi, 0x90) != 0) goto L_00787E44;
        phi1 = 0xD6E40E6;
    }
    _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14);
    invoke(_ct, phi1, 0);
    L_00787E44:;
    ++field<uint32_t>(in_esi, 0x90);
    sub_00787AF0(guest_undefined(), 0, guest_undefined());
    if (field<uint32_t>(in_esi, 0x90) != 1) {
        phi2 = 0xA9FB7647;
    } else {
        if (field<uint32_t>(in_esi, 0x90) != 0) goto L_00787E7C;
        phi2 = 0xD6E40E6;
    }
    _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14);
    invoke(_ct, phi2, 1);
    L_00787E7C:;
    if (g_00EC2A34 != 0) {
        sub_004B75D0(0, g_00EC2A34, field<uint32_t>(g_00EAEE70, 0x8c));
    }
    return 0;
    L_00787E9C:;
}
// 0x00787EA0 - clCourseMirrorSelectScene__helper_00787EA0
// @lift 00787EA0
// @this ecx
// @branches 7
// @indirect 0
// @calls 004B75D0
uint32_t sub_00787EA0(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t _ct;
    uint32_t phi1;
    (void)self;
    (void)in_edi;
    (void)a0;
    (void)a1;
    (void)a2;
    if (field<uint32_t>(in_esi, 0x90) != 1) {
        _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14);
        invoke(_ct, 0x7921E924, 3);
        phi1 = 0x137A8400;
    } else {
        if (field<uint32_t>(in_esi, 0x90) != 0) goto L_00787EF0;
        _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14);
        invoke(_ct, 0xE0C38F25, 3);
        phi1 = 0x8A98E201;
    }
    _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14);
    invoke(_ct, phi1, 1);
    L_00787EF0:;
    if (field<uint32_t>(in_esi, 0x90) == 1) {
        _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14);
        invoke(_ct, 0xBCB85F6B, 3);
    }
    if (field<uint32_t>(in_esi, 0x90) == 0) {
        _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14);
        invoke(_ct, 0x563E8209, 1);
    }
    if (field<uint32_t>(in_esi, 0x90) != 1) {
        _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14);
        invoke(_ct, 0x1891B666, 3);
    }
    if (field<uint32_t>(in_esi, 0x90) != 0) {
        _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14);
        invoke(_ct, 0x6E748F5B, 1);
    }
    if (g_00EC2A34 != 0) {
        sub_004B75D0(0, g_00EC2A34, field<uint32_t>(g_00EAEE70, 0x90));
    }
    return 0;
}
// 0x00787F90 - helper_clCourseMirrorSelectScene_00787F90
// @lift 00787F90
// @branches 4
// @indirect 0
// @calls 0071D700
uint32_t helper_clCourseMirrorSelectScene_00787F90(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0)
{
    uint32_t _ct;
    uint32_t esi_unk = guest_undefined();
    uint32_t r37;
    uint32_t ebx_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t v_mC;
    uint32_t v_m8;
    (void)a3;
    field<uint32_t>(a0, 0x8c) = 1;
    _ct = field<uint32_t>(field<uint32_t>(a0, 0x64), 0x14);
    invoke(_ct, 0xBCB85F6B, 2, in_edi, in_esi, in_ebx);
    _ct = field<uint32_t>(field<uint32_t>(a0, 0x64), 0x14);
    invoke(_ct, 0x563E8209, 0);
    _ct = field<uint32_t>(field<uint32_t>(a0, 0x64), 0x14);
    invoke(_ct, 0x1891B666, 2);
    _ct = field<uint32_t>(field<uint32_t>(a0, 0x64), 0x14);
    invoke(_ct, 0x6E748F5B, 0);
    v_mC = 0;
    v_m8 = 0;
    do {
        if (g_00A7AF18 == esi_unk) goto L_00788041;
        r37 = sub_0071D700();
        if ((uint8_t)r37 != 0) {
            do {
                _ct = field<uint32_t>(field<uint32_t>(a0, 0x64), 0x14);
                invoke(_ct, field<uint32_t>(esi_unk, 0xa9c260), 0);
                _ct = field<uint32_t>(field<uint32_t>(a0, 0x64), 0x14);
                invoke(_ct, field<uint32_t>(esi_unk, 0xa9c248), 0);
            } while (ebx_unk - 1 != 0);
            field<uint32_t>(ebp_unk, 0xfffffffc) += 4;
        }
        field<uint32_t>(ebp_unk, 0xfffffff8) = esi_unk + 1;
    } while ((int32_t)(esi_unk + 1) < 4);
    field<uint8_t>(field<uint32_t>(ebp_unk, 0x8), 0x97) = 1;
    return 0;
    L_00788041:;
}
// 0x00788060 - clCourseMirrorSelectScene__helper_00788060
// @lift 00788060
// @branches 9
// @indirect 0
uint32_t sub_00788060(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0)
{
    uint32_t _ct;
    uint32_t phi1;
    uint32_t phi3;
    uint32_t phi4;
    (void)in_ebx;
    (void)in_edi;
    (void)a3;
    if (field<uint32_t>(in_esi, 0x90) != 1) {
        _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14);
        invoke(_ct, 0x27CD6B7, 2);
        phi1 = 0x7921E924;
    } else {
        if (field<uint32_t>(in_esi, 0x90) != 0) goto L_007880B7;
        _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14);
        invoke(_ct, 0x75E20447, 2);
        phi1 = 0xE0C38F25;
    }
    _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14);
    invoke(_ct, phi1, 0);
    L_007880B7:;
    if (field<uint32_t>(in_esi, 0x90) != 1) {
        phi3 = 0xA9FB7647;
    } else {
        if (field<uint32_t>(in_esi, 0x90) != 0) goto L_007880E0;
        phi3 = 0xD6E40E6;
    }
    _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14);
    invoke(_ct, phi3, 0);
    L_007880E0:;
    field<uint32_t>(in_esi, 0x90) = a0;
    if (a0 >= 2) {
        field<uint32_t>(in_esi, 0x90) = a0 - 2;
    }
    if (field<uint32_t>(in_esi, 0x90) != 1) {
        _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14);
        invoke(_ct, 0x27CD6B7, 0);
        phi4 = 0x7921E924;
    } else {
        if (field<uint32_t>(in_esi, 0x90) != 0) goto L_00788143;
        _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14);
        invoke(_ct, 0x75E20447, 0);
        phi4 = 0xE0C38F25;
    }
    _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14);
    invoke(_ct, phi4, 1);
    L_00788143:;
    if (field<uint32_t>(in_esi, 0x90) == 1) {
        _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14);
    return invoke(_ct, 0xA9FB7647, 1);
    }
    if (field<uint32_t>(in_esi, 0x90) == 0) {
        _ct = field<uint32_t>(field<uint32_t>(in_esi, 0x64), 0x14);
        invoke(_ct, 0xD6E40E6, 1);
    }
    return 0;
}
// 0x00788760 - clCourseMirrorSelectScene__member_00788760
// @lift 00788760
// @this ecx
// @branches 11
// @indirect 0
// @calls 0071D700
uint32_t clCourseMirrorSelectScene__member_00788760(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1)
{
    uint32_t esi_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t r29;
    uint32_t edi_unk = guest_undefined();
    uint32_t _ct;
    uint32_t ebx_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t v_m10;
    uint32_t v_mC;
    uint32_t v_m8;
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    (void)a1;
    if (field<uint8_t>(a0, 0x80) == 0) goto L_00788887;
    if (field<uint8_t>(a0, 0x97) == 0) {
        v_m10 = g_00A7AF18;
        if ((int32_t)g_00A7AF18 >= 0) {
            v_mC = 0;
            v_m8 = 0;
            do {
                if (esi_unk != field<uint32_t>(ebp_unk, 0xfffffff4)) {
                    r29 = sub_0071D700();
                    if ((uint8_t)r29 == 0) {
                        do {
                            _ct = gmem<uint32_t>(gmem<uint32_t>(edi_unk) + 0x14);
                            invoke(_ct, field<uint32_t>(esi_unk, 0xa9c248), 0);
                            if (gmem<uint32_t>(field<uint32_t>(ebp_unk, 0xc) + field<uint32_t>(ebp_unk, 0xfffffff8) * 4) == ebx_unk) {
                            }
                            _ct = gmem<uint32_t>(gmem<uint32_t>(edi_unk) + 0x14);
                            invoke(_ct, field<uint32_t>(esi_unk, 0xa9c260), ecx_unk);
                            if (ebx_unk != gmem<uint32_t>(field<uint32_t>(ebp_unk, 0xc) + field<uint32_t>(ebp_unk, 0xfffffff4) * 4)) {
                                if (gmem<uint32_t>(eax_unk + field<uint32_t>(ebp_unk, 0xfffffff8) * 4) == ebx_unk) {
                                }
                                _ct = gmem<uint32_t>(gmem<uint32_t>(edi_unk) + 0x14);
                                invoke(_ct, field<uint32_t>(esi_unk, 0xa9c248), ecx_unk);
                                _ct = gmem<uint32_t>(gmem<uint32_t>(edi_unk) + 0x14);
                                invoke(_ct, field<uint32_t>(esi_unk, 0xa9c260), 0);
                            }
                        } while ((int32_t)(ebx_unk + 1) < 2);
                    } else {
                        do {
                            _ct = field<uint32_t>(field<uint32_t>(edi_unk, 0x64), 0x14);
                            invoke(_ct, field<uint32_t>(esi_unk, 0xa9c260), 0);
                            _ct = field<uint32_t>(field<uint32_t>(edi_unk, 0x64), 0x14);
                            invoke(_ct, field<uint32_t>(esi_unk, 0xa9c248), 0);
                        } while (ebx_unk - 1 != 0);
                    }
                    field<uint32_t>(ebp_unk, 0xfffffffc) += 4;
                }
                field<uint32_t>(ebp_unk, 0xfffffff8) = esi_unk + 1;
            } while ((int32_t)(esi_unk + 1) < 4);
        }
    }
    return 0;
    L_00788887:;
}
// 0x007DEF20 - clCourseMirrorSelectScene__vslot6_00A0671C
// @lift 007DEF20
// @this ecx
// @branches 2
// @indirect 0
// @calls 00833670
uint32_t clCourseMirrorSelectScene__vslot6_00A0671C(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    (void)in_edi;
    if (field<uint32_t>(self, 0xb4) == 0) {
        sub_00833670(self, 0xA065B0, in_esi);
    }
    if (field<uint32_t>(self, 0xb8) < 0x10) goto L_007DEF53;
    L_007DEF53:;
    return 0;
}
// 0x007DEF60 - clCourseMirrorSelectScene__vtable_init_007DEF60
// @lift 007DEF60
// @branches 0
// @indirect 0
// @calls 007E89D0, 00787190
uint32_t sub_007DEF60(uint32_t d0, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t v_m10 = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m8;
    (void)d0;
    g_exceptionList = frame - 12;
    sub_007E89D0(a0, g_00A57ABC ^ frame, in_esi, g_exceptionList, 0x9160C6, 0xFFFFFFFF, a2);
    v_m8 = 0;
    a0 = 0xA0671C;
    field<uint32_t>(a0, 0xb8) = 15;
    field<uint32_t>(a0, 0xb4) = 0;
    field<uint8_t>(a0, 0xa4) = 0;
    v_m8 = 1;
    sub_00787190(a0 + 0xC0);
    field<uint32_t>(a0, 0x34) = 0xFFFFFFFF;
    field<uint8_t>(a0, 0x180) = 1;
    g_exceptionList = v_m10;
    return a0;
}
// 0x007DEFF0 - clCourseMirrorSelectScene__dtor_00A0671C
// @lift 007DEFF0
// @this ecx
// @branches 1
// @indirect 0
// @calls 007DF020
uint32_t clCourseMirrorSelectScene__dtor_00A0671C(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_007DF020(self, guest_undefined(), guest_undefined(), self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x007DF020 - clCourseMirrorSelectScene__vtable_init_007DF020
// @lift 007DF020
// @this ecx
// @branches 1
// @indirect 0
// @calls 00787650, 007E8F40
uint32_t sub_007DF020(uint32_t self, uint32_t in_esi, uint32_t a1, uint32_t a0, uint32_t a4, uint32_t a2)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t14;
    uint32_t v_m10 = guest_undefined();
    uint32_t r16;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    (void)self;
    (void)a4;
    (void)a2;
    g_exceptionList = frame - 12;
    a0 = 0xA0671C;
    v_m8 = 1;
    sub_00787650(guest_undefined(), guest_undefined(), guest_undefined(), a0 + 0xC0, g_00A57ABC ^ frame, in_esi, g_exceptionList, 0x9160C6, 0xFFFFFFFF, a1);
    if (field<uint32_t>(a0, 0xb8) >= 0x10) {
        t14 = field<uint32_t>(a0, 0xa4);
        --g_00EAF02C;
        free(t14, t14);
    }
    field<uint32_t>(a0, 0xb8) = 15;
    field<uint32_t>(a0, 0xb4) = 0;
    field<uint8_t>(a0, 0xa4) = 0;
    r16 = sub_007E8F40(a0);
    g_exceptionList = v_m10;
    return r16;
}
// 0x007DF0B0 - clCourseMirrorSelectScene__vslot7_00A0671C
// @lift 007DF0B0
// @this ecx
// @branches 6
// @indirect 0
// @calls 00787710, 006F9C80
uint32_t clCourseMirrorSelectScene__vslot7_00A0671C(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t r14;
    uint32_t t15;
    uint32_t _ct;
    sub_00787710(self, self + 0xC0, in_esi, in_ebx);
    if (g_00EAD0D0 != 1) goto L_007DF14E;
    if (g_00EAEED4 == 0) goto L_007DF0F3;
    if (g_00EC3750 != 0) {
        r14 = sub_006F9C80(in_edi);
        if ((uint8_t)r14 != 0) goto L_007DF14E;
    }
    field<uint8_t>(self, 0x180) = 0;
    if (field<uint8_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0xe14) == 0) goto L_007DF13F;
    if (field<uint8_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0xe20) == 0) {
        t15 = field<uint32_t>(g_00EAEE6C, 0x14);
        field<uint32_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0xe24) = 7;
        _ct = field<uint32_t>(field<uint32_t>(t15, 0xdf8), 0x14);
        invoke(_ct, g_00A9C6E4, 1);
        field<uint8_t>(t15, 0xe20) = 1;
    }
    field<uint8_t>(g_00EC2A08, 0x165) = 0;
    return g_00EC2A08;
    L_007DF14E:;
    field<uint8_t>(self, 0x180) = 1;
    return 0;
    L_007DF0F3:;
    L_007DF13F:;
}
// 0x007DF160 - clCourseMirrorSelectScene__vslot8_00A0671C
// @lift 007DF160
// @this ecx
// @branches 0
// @indirect 0
// @calls 007FB330, 007B5690
uint32_t clCourseMirrorSelectScene__vslot8_00A0671C(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _ct;
    uint32_t t8;
    _ct = field<uint32_t>(field<uint32_t>(self, 0x124), 0x14);
    invoke(_ct, 0xDB16D6D1, 3, in_edi, in_esi);
    t8 = field<uint32_t>(self, 0x38);
    field<uint32_t>(field<uint32_t>(self, 0x38), 0x514) = 0x17;
    sub_007FB330(t8, 1);
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x38), 0x580), 0x14);
    invoke(_ct, 0x16EF4ED9, 1);
    sub_007B5690();
    field<uint32_t>(g_00EC2A08, 0x16c) = 1;
    field<uint32_t>(g_00EC2A08, 0x168) = 1;
    return g_00EC2A08;
}
// 0x007DF1E0 - clCourseMirrorSelectScene__vslot9_00A0671C
// @lift 007DF1E0
// @this ecx
// @branches 0
// @indirect 0
// @calls 00787CB0, 007B56C0
uint32_t clCourseMirrorSelectScene__vslot9_00A0671C(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    (void)self;
    field<uint8_t>(g_00EC2A08, 0x165) = 0;
    field<uint32_t>(g_00EC2A08, 0x16c) = 0;
    field<uint32_t>(g_00EC2A08, 0x168) = 0;
    sub_00787CB0(0, guest_undefined(), guest_undefined(), in_edi, in_esi);
    return sub_007B56C0();
}
// 0x007DF220 - clCourseMirrorSelectScene__vslot12_00A0671C
// @lift 007DF220
// @this ecx
// @branches 0
// @indirect 0
// @calls 00787C30
uint32_t clCourseMirrorSelectScene__vslot12_00A0671C(uint32_t self, uint32_t in_esi)
{
    return sub_00787C30(self, guest_undefined(), in_esi);
}
// 0x007DF230 - clCourseMirrorSelectScene__vslot14_00A0671C
// @lift 007DF230
// @this ecx
// @branches 0
// @indirect 0
uint32_t clCourseMirrorSelectScene__vslot14_00A0671C(uint32_t self)
{
    return field<uint32_t>(self, 0x150);
}
// 0x007DF240 - clCourseMirrorSelectScene__vslot15_00A0671C
// @lift 007DF240
// @this ecx
// @branches 5
// @indirect 0
// @calls 006F9C80, 00787D20
uint32_t clCourseMirrorSelectScene__vslot15_00A0671C(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t r7;
    (void)in_ebx;
    (void)in_esi;
    if (g_00EAD0D0 == 1) {
        if (g_00EAEED4 == 0) goto L_007DF284;
        if (g_00EC3750 == 0) goto L_007DF284;
        r7 = sub_006F9C80(self, in_edi);
        if ((uint8_t)r7 == 0) goto L_007DF284;
    }
    if (field<uint8_t>(self, 0x40) == 0) {
        sub_00787D20(guest_undefined(), guest_undefined());
    }
    return 0;
    L_007DF284:;
}
// 0x007DF290 - clCourseMirrorSelectScene__vslot16_00A0671C
// @lift 007DF290
// @this ecx
// @branches 5
// @indirect 0
// @calls 006F9C80, 00787DE0
uint32_t clCourseMirrorSelectScene__vslot16_00A0671C(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t r7;
    (void)in_ebx;
    (void)in_esi;
    if (g_00EAD0D0 == 1) {
        if (g_00EAEED4 == 0) goto L_007DF2D4;
        if (g_00EC3750 == 0) goto L_007DF2D4;
        r7 = sub_006F9C80(self, in_edi);
        if ((uint8_t)r7 == 0) goto L_007DF2D4;
    }
    if (field<uint8_t>(self, 0x40) == 0) {
        sub_00787DE0(guest_undefined(), guest_undefined());
    }
    return 0;
    L_007DF2D4:;
}
// 0x007DF2E0 - clCourseMirrorSelectScene__vslot17_00A0671C
// @lift 007DF2E0
// @this ecx
// @branches 1
// @indirect 0
// @calls 00787EA0, 00830E90
uint32_t clCourseMirrorSelectScene__vslot17_00A0671C(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a1)
{
    uint32_t ecx_clobber = guest_undefined();
    uint32_t t22;
    uint32_t esp_unk = guest_undefined();
    uint32_t t24;
    uint32_t esp_after_call8 = guest_undefined();
    uint32_t r26;
    double _fp0;
    double _fp1;
    double _fp2;
    double _fp4;
    sub_00787EA0(self, guest_undefined(), guest_undefined(), in_edi, in_esi, a1);
    if (field<uint8_t>(field<uint32_t>(field<uint32_t>(self, 0x3c), 0x14), 0xebd) == (uint8_t)(ecx_clobber & 0xFFFFFF00)) {
        t22 = field<uint32_t>(field<uint32_t>(self, 0x3c), 0x14);
        field<uint8_t>(field<uint32_t>(field<uint32_t>(self, 0x3c), 0x14), 0x480) = (uint8_t)(ecx_clobber & 0xFFFFFF00);
        field<uint8_t>(t22, 0x481) = (uint8_t)(ecx_clobber & 0xFFFFFF00);
    } else {
        field<uint8_t>(field<uint32_t>(field<uint32_t>(self, 0x3c), 0x14), 0xebc) = (uint8_t)(ecx_clobber & 0xFFFFFF00);
    }
    _fp0 = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x3c), 0x14), 0x47c);
    t24 = field<uint32_t>(self, 0x3c);
    gmem<uint32_t>(esp_unk - 0x18 + 0x54) = _fp0;
    _fp1 = field<uint32_t>(g_00EAEE5C, 0x3d4);
    _fp2 = gmem<uint32_t>(esp_unk - 0x18 + 0x54);
    gmem<uint64_t>(esp_unk - 0x18 + 0x10) = _fp1;
    gmem<uint64_t>(esp_unk - 0x18 + 0x8) = _fp2;
    _fp4 = field<uint32_t>(g_00EAEE5C, 0x3d4);
    gmem<uint64_t>(esp_unk - 0xFFFFFFE8) = _fp4;
    r26 = sub_00830E90(t24, 0x9FCB54, g_00A77C30);
    _fp0 = field<uint32_t>(g_00EAEE5C, 0x3d4);
    _fp0 = _fp0 + gmem<uint32_t>(esp_after_call8 + 0x5C);
    field<uint32_t>(g_00EAEE5C, 0x3d4) = _fp0;
    return r26;
}
// 0x007DF390 - clCourseMirrorSelectScene__vslot18_00A0671C
// @lift 007DF390
// @this ecx
// @branches 59
// @indirect 0
// @calls 0071D420, 007E9040, 00787F90, 007BDAA0, 00788760, 007E94F0, 0071D760, 0071D700, 00830E90, 007E9490, 006F9C80, 00718120, 007E9440, 007A3590, 00788060, 00607A30, 008C68A1
uint32_t clCourseMirrorSelectScene__vslot18_00A0671C(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t phi2;
    uint32_t _ct;
    uint32_t r232;
    uint32_t r233;
    uint32_t eax_unk = guest_undefined();
    uint32_t r236;
    uint32_t esi_unk = guest_undefined();
    uint32_t t241;
    uint32_t ebp_unk = guest_undefined();
    uint32_t r253;
    uint32_t r254;
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t r257;
    uint32_t r258;
    uint32_t ecx_unk = guest_undefined();
    uint32_t t259;
    uint32_t edx_unk = guest_undefined();
    uint32_t r264;
    uint32_t t267;
    uint32_t r270;
    uint32_t r271;
    uint32_t t272;
    uint32_t t273;
    uint32_t edi_unk = guest_undefined();
    uint32_t r278;
    uint32_t t293;
    uint32_t _p;
    uint32_t t296;
    uint32_t t297;
    uint32_t t298;
    uint32_t v_m8;
    uint32_t v_m130;
    double _fp0;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a1;
    v_m8 = g_00A57ABC ^ frame;
    if ((int32_t)field<uint32_t>(self, 0x2c) >= 0) {
        phi2 = self + 0x48;
    } else {
        phi2 = self + (field<uint32_t>(self, 0x2c) + field<uint32_t>(self, 0x2c) * 4) * 4 + 0x48;
    }
    v_m130 = phi2;
    r232 = invoke(_ct);
    if ((uint8_t)r232 == 0) goto L_007DF501;
    if (field<uint8_t>(self, 0x40) != 0) goto L_007DF501;
    if (field<uint32_t>(field<uint32_t>(self, 0x3c), 0x10) != 3) goto L_007DF501;
    if (g_00EAD0D0 != 1) goto L_007DF407;
    r233 = sub_0071D420(field<uint32_t>(self, 0x3c));
    if ((uint8_t)r233 == 0) {
        field<uint8_t>(g_00EC2A08, 0x165) = (uint8_t)eax_unk;
        goto L_007DF40E;
    }
    field<uint8_t>(g_00EC2A08, 0x165) = 1;
    L_007DF40E:;
    if (field<uint8_t>(field<uint32_t>(self, 0x3c), 0x69) != 0) {
        _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x3C);
        invoke(_ct);
        goto L_007DF501;
    }
    if (field<uint8_t>(field<uint32_t>(self, 0x3c), 0x6a) != 0) {
        _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x40);
        invoke(_ct);
        goto L_007DF501;
    }
    if (field<uint8_t>(field<uint32_t>(self, 0x3c), 0x6b) != 0) goto L_007DF455;
    if (g_00EAEE6C != 0) {
        r236 = sub_007E9040();
        if ((uint8_t)r236 == 0) goto L_007DF501;
    }
    if (field<uint8_t>(self, 0x180) != 1) goto L_007DF501;
    field<uint8_t>(g_00EC2A08, 0x165) = 0;
    if (field<uint8_t>(self, 0x42) != 0) {
        esi_unk = 1;
        field<uint32_t>(esi_unk, 0x4) = field<uint32_t>(self, 0x150);
        field<uint8_t>(self, 0x40) = 1;
        invoke(_ct);
        if (field<uint8_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0xe14) == 0) goto L_007DF501;
        if (field<uint8_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0xe20) != 0) goto L_007DF501;
        t241 = field<uint32_t>(g_00EAEE6C, 0x14);
        field<uint32_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0xe24) = 0;
        _ct = field<uint32_t>(field<uint32_t>(t241, 0xdf8), 0x14);
        invoke(_ct, g_00A9C6C8, 1);
        field<uint8_t>(t241, 0xe20) = 1;
        goto L_007DF501;
    }
    _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x44);
    invoke(_ct);
    sub_00787F90(self + 0xC0);
    _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x38);
    invoke(_ct);
    g_00EB8F8C = 0;
    sub_007BDAA0(field<uint32_t>(self, 0x3c));
    L_007DF501:;
    if (field<uint8_t>(self, 0x42) == 0) goto L_007DF915;
    if (field<uint8_t>(self, 0x40) == 0) {
        field<uint32_t>(esi_unk, 0x4) = field<uint32_t>(self, 0x150);
    }
    if (field<uint8_t>(self, 0x48) == 0) {
        field<uint32_t>(ebp_unk, 0xfffffeec) = field<uint32_t>(self, 0x4c);
    } else {
        field<uint32_t>(ebp_unk, 0xfffffeec) = esi_unk | 0xFFFFFFFF;
    }
    if (field<uint8_t>(self, 0x5c) == 0) {
        field<uint32_t>(ebp_unk, 0xfffffef0) = field<uint32_t>(self, 0x60);
    } else {
        field<uint32_t>(ebp_unk, 0xfffffef0) = esi_unk | 0xFFFFFFFF;
    }
    if (field<uint8_t>(self, 0x70) == 0) {
        field<uint32_t>(ebp_unk, 0xfffffef4) = field<uint32_t>(self, 0x74);
    } else {
        field<uint32_t>(ebp_unk, 0xfffffef4) = esi_unk | 0xFFFFFFFF;
    }
    if (field<uint8_t>(self, 0x84) == 0) {
        field<uint32_t>(ebp_unk, 0xfffffef8) = field<uint32_t>(self, 0x88);
    } else {
        field<uint32_t>(ebp_unk, 0xfffffef8) = esi_unk | 0xFFFFFFFF;
    }
    sub_00788760(ebp_unk - 0x114, self + 0xC0, ebp_unk - 0x114);
    field<uint8_t>(ebp_unk, 0xfffffedb) = 0;
    if (g_00EAD0D0 != 1) {
        r253 = sub_007E94F0(self);
        if ((uint8_t)r253 == 0) goto L_007DF5B9;
    }
    field<uint8_t>(ebp_unk, 0xfffffedb) = 1;
    L_007DF5B9:;
    if (field<uint32_t>(self, 0x34) != (esi_unk | 0xFFFFFFFF)) goto L_007DF7CE;
    if (field<uint8_t>(self, 0x40) == 0) goto L_007DF7CE;
    if (field<uint8_t>(ebp_unk, 0xfffffedb) != 0) {
        if (g_00EAD0D0 != 1) goto L_007DF606;
        r254 = sub_0071D420();
        if ((uint8_t)r254 != 0) {
            field<uint8_t>(field<uint32_t>(ebp_unk, 0xfffffed4), 0xc) = 1;
            goto L_007DF788;
        }
        r257 = sub_0071D760();
        if (r257 != field<uint32_t>(self, 0x2c)) goto L_007DF763;
        if (g_00EAD0D0 != 0) goto L_007DF763;
        field<uint32_t>(ebp_unk, 0xfffffed0) = 0;
        field<uint32_t>(ebp_unk, 0xfffffeec) = eax_unk | 0xFFFFFFFF;
        field<uint32_t>(ebp_unk, 0xfffffedc) = 0;
        field<uint32_t>(ebp_unk, 0xfffffef0) = eax_unk | 0xFFFFFFFF;
        field<uint32_t>(ebp_unk, 0xfffffee0) = 0;
        field<uint32_t>(ebp_unk, 0xfffffef4) = eax_unk | 0xFFFFFFFF;
        field<uint32_t>(ebp_unk, 0xfffffee4) = 0;
        field<uint32_t>(ebp_unk, 0xfffffef8) = eax_unk | 0xFFFFFFFF;
        field<uint32_t>(ebp_unk, 0xfffffee8) = 0;
        L_007DF661:;
        r258 = sub_0071D700();
        if ((uint8_t)r258 == 0) goto L_007DF69E;
        L_007DF670:;
        if (gmem<uint32_t>(ebp_unk + eax_unk * 4 + 0xFFFFFEEC) == ecx_unk) {
            if (eax_unk + 1 < 4) goto L_007DF670;
            t259 = field<uint32_t>(ebp_unk, 0xfffffed0);
            ++gmem<uint32_t>(ebp_unk + field<uint32_t>(ebp_unk, 0xfffffed0) * 4 + 0xFFFFFEDC);
            gmem<uint32_t>(ebp_unk + t259 * 4 + 0xFFFFFEEC) = ecx_unk;
            field<uint32_t>(ebp_unk, 0xfffffed0) = t259 + 1;
            L_007DF69E:;
            if ((int32_t)(esi_unk + 1) < 4) goto L_007DF661;
            sub_00830E90(field<uint32_t>(ebp_unk, 0xfffffeec), 0xA0661C, field<uint32_t>(ebp_unk, 0xfffffeec), field<uint32_t>(ebp_unk, 0xfffffedc), field<uint32_t>(ebp_unk, 0xfffffef0), field<uint32_t>(ebp_unk, 0xfffffee0), field<uint32_t>(ebp_unk, 0xfffffef4), field<uint32_t>(ebp_unk, 0xfffffee4), field<uint32_t>(ebp_unk, 0xfffffef8), field<uint32_t>(ebp_unk, 0xfffffee8));
            L_007DF701:;
            if (edx_unk != 0) {
                if (field<uint32_t>(ebp_unk, 0xfffffed0) > 0) {
                    goto L_007DF710;
                    L_007DF710:;
                    if (gmem<uint32_t>(ebp_unk + eax_unk * 4 + 0xFFFFFEDC) != edx_unk) goto L_007DF726;
                    if (esi_unk <= gmem<uint32_t>(ebp_unk + eax_unk * 4 + 0xFFFFFEEC)) goto L_007DF726;
                    L_007DF726:;
                    if (eax_unk + 1 < field<uint32_t>(ebp_unk, 0xfffffed0)) goto L_007DF710;
                }
                if (esi_unk == 0x270F) goto L_007DF701;
            }
            sub_00830E90(0xA06644, esi_unk);
            field<uint8_t>(field<uint32_t>(ebp_unk, 0xfffffed4), 0xc) = 1;
        } else {
            ++gmem<uint32_t>(ebp_unk + eax_unk * 4 + 0xFFFFFEDC);
            goto L_007DF69E;
            L_007DF763:;
            r264 = sub_0071D760();
            if (gmem<uint8_t>(self + (r264 + r264 * 4) * 4 + 0x54) == 0) goto L_007DF87C;
            sub_0071D760();
            L_007DF788:;
            sub_00830E90();
        }
        if (esi_unk == 0xFFFFFFFF) goto L_007DF87C;
        t267 = field<uint32_t>(ebp_unk, 0xfffffed4);
        field<uint32_t>(self, 0x34) = esi_unk;
        field<uint32_t>(t267, 0x10) = esi_unk;
        if (g_00EAEE74 != 0) {
            sub_007E9490(1);
        }
        sub_00830E90(0xA06668);
        goto L_007DF879;
    }
    if (g_00EAD0D0 != 1) goto L_007DF87C;
    if (g_00EAEED4 != 0) {
        if (g_00EC3750 == 0) goto L_007DF808;
        r270 = sub_006F9C80();
        if ((uint8_t)r270 != 0) goto L_007DF87C;
    }
    L_007DF808:;
    if (field<uint32_t>(self, 0x34) != 0xFFFFFFFF) goto L_007DF87C;
    r271 = sub_00718120(g_00EC3750);
    if (gmem<uint8_t>(self + (r271 + r271 * 4) * 4 + 0x54) != 1) goto L_007DF87C;
    if (gmem<uint32_t>(self + (eax_unk + eax_unk * 4 + 0x14) * 4) != 0x1A) goto L_007DF87C;
    t272 = field<uint32_t>(ecx_unk, 0x58);
    t273 = field<uint32_t>(ebp_unk, 0xfffffed4);
    field<uint32_t>(self, 0x34) = field<uint32_t>(ecx_unk, 0x58);
    field<uint32_t>(t273, 0x10) = t272;
    field<uint32_t>(t273, 0x4) = field<uint32_t>(self, 0x34);
    sub_00830E90(field<uint32_t>(self, 0x34), 0xA06674, field<uint32_t>(self, 0x34));
    if (g_00EAEE74 != 0) {
        sub_007E9490(1);
    }
    sub_00830E90(0xA06694);
    field<uint8_t>(self, 0x40) = 1;
    L_007DF879:;
    L_007DF87C:;
    if (field<uint8_t>(self, 0x41) != 0) goto L_007DF915;
    if (field<uint32_t>(self, 0x34) == (edi_unk | 0xFFFFFFFF)) goto L_007DF915;
    if (g_00EAEE74 != 0) {
        r278 = sub_007E9440();
        if ((uint8_t)r278 == 0) goto L_007DF915;
    }
    sub_00830E90(0xA066AC);
    sub_007A3590();
    sub_00788060(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), field<uint32_t>(self, 0x34));
    _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x44);
    invoke(_ct);
    sub_00787F90(self + 0xC0);
    _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x38);
    invoke(_ct);
    g_00EB8F8C = 0;
    if (field<uint32_t>(field<uint32_t>(self, 0x3c), 0x10) != 6) {
        field<uint32_t>(field<uint32_t>(self, 0x3c), 0x10) = edi_unk | 0xFFFFFFFF;
    } else {
        ++field<uint32_t>(field<uint32_t>(self, 0x3c), 0x10);
    }
    field<uint8_t>(self, 0x41) = 1;
    L_007DF915:;
    _fp0 = field<uint32_t>(ebp_unk, 0x8);
    gmem<uint32_t>(esp_after_call0 + -4) = _fp0;
    invoke(_ct, self + 0xC0);
    sub_00607A30(g_00EB8FF4, 0xA066C0, g_00EB8FF4, g_00EB9007, g_00EB8FF8, g_00EB9006, g_00EB9020, g_00EB9033, g_00EB9024, g_00EB9032, g_00EB904C, g_00EB905F, g_00EB9050, g_00EB905E, g_00EB9078, g_00EB908B, g_00EB907C, g_00EB908A);
    t293 = field<uint32_t>(g_00EAF4A4, 0x11c04);
    field<uint32_t>(ebp_unk, 0xfffffeec) = _fp0;
    field<uint32_t>(ebp_unk, 0xfffffef0) = _fp0;
    field<uint32_t>(ebp_unk, 0xfffffef4) = _fp0;
    field<uint32_t>(ebp_unk, 0xfffffef8) = _fp0;
    if ((int32_t)t293 >= 0x100) goto L_007DFA99;
    if ((int32_t)field<uint32_t>(g_00EC29C0, 0x4) < 0xC8) goto L_007DFA99;
    if ((int32_t)field<uint32_t>(g_00EC29C0, 0x8) >= 0x64) {
        gmem<uint32_t>(_p + g_00EAF4A4 * 1 + 0x4) = 0xC8;
        _p = field<uint32_t>(g_00EAF4A4, 0x11c04) * 0x11C;
        gmem<uint32_t>(_p + g_00EAF4A4 * 1 + 0x8) = 0x64;
        _p = field<uint32_t>(g_00EAF4A4, 0x11c04) * 0x11C;
        strcpy_s(_p, _p + g_00EAF4A4 * 1 + 12, 0x100, ebp_unk - 0x104);
        _p = field<uint32_t>(g_00EAF4A4, 0x11c04) * 0x11C;
        t296 = field<uint32_t>(ebp_unk, 0xfffffef0);
        gmem<uint32_t>(_p + g_00EAF4A4 * 1 + 0x10C) = field<uint32_t>(ebp_unk, 0xfffffeec);
        t297 = field<uint32_t>(ebp_unk, 0xfffffef4);
        gmem<uint32_t>(_p + g_00EAF4A4 * 1 + 0x10C + 0x4) = t296;
        t298 = field<uint32_t>(ebp_unk, 0xfffffef8);
        gmem<uint32_t>(_p + g_00EAF4A4 * 1 + 0x10C + 0x8) = t297;
        gmem<uint32_t>(_p + g_00EAF4A4 * 1 + 0x10C + 0xC) = t298;
        _p = (field<uint32_t>(g_00EAF4A4, 0x11c04) + 1) * 0x11C;
        gmem<uint32_t>(_p + g_00EAF4A4 * 1) = 0;
        ++field<uint32_t>(g_00EAF4A4, 0x11c04);
    }
    return sub_008C68A1(field<uint32_t>(ebp_unk, 0xfffffffc) ^ ebp_unk);
    L_007DF407:;
    L_007DF455:;
    L_007DF606:;
    L_007DF7CE:;
    L_007DFA99:;
}
    }
}
#include "mkdx/ui/clCourseMirrorSelectAnimation.h"
