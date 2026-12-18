// ---------------------------------------------------------------------------
// SerialControlerWindows.cpp - reconstructed runtime sources, group "SerialControlerWindows" (16 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/SerialControlerWindows.h"
namespace mkdx {
    namespace ui {
// 0x00853AF0 - helper_SerialControlerWindows_00853AF0
// @lift 00853AF0
// @this ecx
// @branches 3
// @indirect 0
uint32_t helper_SerialControlerWindows_00853AF0(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t eax_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t r4;
    (void)in_eax;
    (void)self;
    (void)in_edi;
    if (field<uint32_t>(in_esi, 0x14) != 0) goto L_00853AF9;
    do {
        return eax_unk & 0xFFFFFF00 | 1;
        L_00853AF9:;
        do {
            r4 = WaitForSingleObjectEx(field<uint32_t>(in_esi, 0x18), ecx_unk, 1);
        } while (r4 == 0xC0);
    } while (eax_unk == 0);
    return eax_unk & 0xFFFFFF00;
}
// 0x00853BE0 - SerialControlerWindows__dtor_00A11764
// @lift 00853BE0
// @this ecx
// @branches 1
// @indirect 0
// @calls 00853C10
uint32_t SerialControlerWindows__dtor_00A11764(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_00853C10(self, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x00853C10 - SerialControlerWindows__vtable_init_00853C10
// @lift 00853C10
// @this ecx
// @branches 1
// @indirect 0
// @calls 00853F80
uint32_t sub_00853C10(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t19;
    uint32_t v_m10 = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m14;
    uint32_t v_m8;
    (void)a0;
    (void)a1;
    g_exceptionList = frame - 12;
    v_m14 = self;
    self = 0xA11764;
    v_m8 = 0;
    sub_00853F80(self, g_00A57ABC ^ frame, in_edi, in_esi, in_ebx, self, g_exceptionList, 0x8F3618, 0xFFFFFFFF, a3);
    if (field<uint32_t>(self, 0x4) != 0) {
        CloseHandle(field<uint32_t>(field<uint32_t>(self, 0x4), 0x80));
        CloseHandle(field<uint32_t>(field<uint32_t>(self, 0x4), 0x5c), field<uint32_t>(field<uint32_t>(self, 0x4), 0x5c));
        t19 = field<uint32_t>(self, 0x4);
        --g_00EAF02C;
        t19 = 0x9B4EB4;
        free(t19);
    }
    self = 0xA11730;
    g_exceptionList = v_m10;
    return 0;
}
// 0x00853CA0 - SerialControlerWindows__dtor_delete_00A11764
// @lift 00853CA0
// @this ecx
// @branches 0
// @indirect 0
uint32_t SerialControlerWindows__dtor_delete_00A11764(uint32_t self)
{
    uint32_t _ct;
    _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x8);
    invoke(_ct);
    return 1;
}
// 0x00853CB0 - SerialControlerWindows__vslot2_00A11764
// @lift 00853CB0
// @this ecx
// @branches 5
// @indirect 0
uint32_t SerialControlerWindows__vslot2_00A11764(uint32_t self)
{
    if (field<uint32_t>(self, 0x4) != 0) goto L_00853CBD;
    do {
        return 1;
        L_00853CBD:;
        if (field<uint32_t>(field<uint32_t>(self, 0x4), 0x80) == 0) goto L_00853CB7;
    } while (field<uint32_t>(field<uint32_t>(self, 0x4), 0x5c) == 0);
    if (field<uint32_t>(field<uint32_t>(self, 0x4), 0x3c) == 0) {
        if (field<uint32_t>(field<uint32_t>(self, 0x4), 0x84) != field<uint32_t>(field<uint32_t>(self, 0x4), 0x3c)) {
            return 9;
        }
    }
    return 0;
    L_00853CB7:;
}
// 0x00853D70 - SerialControlerWindows__vslot3_00A11764
// @lift 00853D70
// @this ecx
// @branches 1
// @indirect 0
uint32_t SerialControlerWindows__vslot3_00A11764(uint32_t self)
{
    if (field<uint32_t>(self, 0x4) == 0) {
        return field<uint32_t>(self, 0x4) & 0xFFFFFF00;
    }
    return field<uint32_t>(self, 0x4) & 0xFFFFFF00 | field<uint32_t>(field<uint32_t>(self, 0x4), 0x38) != 0xFFFFFFFF & 0xFF;
}
// 0x00853D90 - SerialControlerWindows__vslot4_00A11764
// @lift 00853D90
// @this ecx
// @branches 10
// @indirect 0
// @calls 00854010, 008C68A1, 00853CF0, 008537D0, 008538A0, 00853F30
uint32_t SerialControlerWindows__vslot4_00A11764(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t _ct;
    uint32_t r79;
    uint32_t ebp_unk = guest_undefined();
    uint32_t t84;
    uint32_t r86;
    uint32_t eax_unk = guest_undefined();
    uint32_t r87;
    uint32_t v_m48 = guest_undefined();
    uint32_t v_m5C = guest_undefined();
    uint32_t t89;
    uint32_t t92;
    uint32_t r93;
    uint32_t ebx_unk = guest_undefined();
    uint32_t r96;
    uint32_t t97;
    uint32_t r98;
    uint32_t r100;
    uint32_t r101;
    uint32_t v_m8;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    v_m8 = g_00A57ABC ^ frame;
    if (field<uint32_t>(self, 0x4) != 0) {
        _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0xC);
        r79 = invoke(_ct);
        if ((uint8_t)r79 == 0) goto L_00853DD9;
        field<uint32_t>(field<uint32_t>(self, 0x4), 0x3c) = 2;
        sub_00854010();
    }
    return sub_008C68A1(field<uint32_t>(ebp_unk, 0xfffffffc) ^ ebp_unk);
    L_00853DD9:;
    if (field<uint32_t>(self, 0x4) == 0) {
        sub_00853CF0();
    }
    t84 = field<uint32_t>(self, 0x4);
    field<uint32_t>(field<uint32_t>(self, 0x4), 0x3c) = 0;
    field<uint32_t>(field<uint32_t>(self, 0x4), 0x40) = 0;
    r86 = sub_008537D0(t84);
    if (field<uint32_t>(r86, 0x14) < 0x10) goto L_00853E0A;
    L_00853E0A:;
    r87 = CreateFileA(eax_unk, 0xC0000000, 0, 0, 3, 0x40000080, 0);
    field<uint32_t>(field<uint32_t>(self, 0x4), 0x38) = r87;
    if (v_m48 >= 0x10) {
        t89 = v_m5C;
        --g_00EAF02C;
        free(t89);
    }
    if (field<uint32_t>(field<uint32_t>(self, 0x4), 0x38) == 0xFFFFFFFF) {
        t92 = field<uint32_t>(self, 0x4);
        field<uint32_t>(field<uint32_t>(self, 0x4), 0x3c) = 3;
        r93 = GetLastError(t92);
        field<uint32_t>(field<uint32_t>(self, 0x4), 0x40) = r93;
    return sub_008C68A1(field<uint32_t>(ebp_unk, 0xfffffffc) ^ ebp_unk);
    }
    r96 = SetupComm(field<uint32_t>(ebx_unk, 0x34), field<uint32_t>(field<uint32_t>(self, 0x4), 0x38), field<uint32_t>(ebx_unk, 0x30), field<uint32_t>(ebx_unk, 0x34));
    if (r96 == 0) goto L_00853EFB;
    field<uint32_t>(ebp_unk, 0xffffffc8) = 0;
    field<uint32_t>(ebp_unk, 0xffffffcc) = 0;
    field<uint32_t>(ebp_unk, 0xffffffd0) = 0;
    field<uint32_t>(ebp_unk, 0xffffffd4) = 0;
    field<uint32_t>(ebp_unk, 0xffffffd8) = 0;
    field<uint32_t>(ebp_unk, 0xffffffdc) = 0;
    t97 = field<uint32_t>(self, 0x4);
    field<uint32_t>(ebp_unk, 0xffffffc4) = 0;
    r98 = GetCommState(field<uint32_t>(t97, 0x38), field<uint32_t>(t97, 0x38), ebp_unk - 0x3C);
    if (r98 == 0) goto L_00853EFB;
    field<uint32_t>(ebp_unk, 0xffffffe0) = 0;
    field<uint32_t>(ebp_unk, 0xffffffe4) = 0;
    field<uint32_t>(ebp_unk, 0xffffffe8) = 0;
    field<uint32_t>(ebp_unk, 0xffffffec) = 0;
    field<uint32_t>(ebp_unk, 0xfffffff0) = 0;
    field<uint32_t>(ebp_unk, 0xfffffff4) = 0;
    field<uint32_t>(ebp_unk, 0xfffffff8) = 0;
    sub_008538A0(ebx_unk);
    r100 = SetCommState(field<uint32_t>(field<uint32_t>(self, 0x4), 0x38), field<uint32_t>(field<uint32_t>(self, 0x4), 0x38), ebp_unk - 0x20);
    if (r100 != 0) {
        r101 = PurgeComm(field<uint32_t>(field<uint32_t>(self, 0x4), 0x38), 15);
        if (r101 != 0) goto L_00853F15;
    }
    sub_00853F30(guest_undefined());
    return sub_008C68A1(field<uint32_t>(ebp_unk, 0xfffffffc) ^ ebp_unk);
    L_00853F15:;
    return sub_008C68A1(field<uint32_t>(ebp_unk, 0xfffffffc) ^ ebp_unk);
    L_00853EFB:;
}
// 0x00853F30 - SerialControlerWindows__helper_00853F30
// @lift 00853F30
// @branches 2
// @indirect 0
uint32_t sub_00853F30(uint32_t in_esi)
{
    uint32_t _ct;
    uint32_t r23;
    uint32_t r25;
    field<uint32_t>(field<uint32_t>(in_esi, 0x4), 0x3c) = 3;
    r23 = GetLastError();
    field<uint32_t>(field<uint32_t>(in_esi, 0x4), 0x40) = r23;
    if (field<uint32_t>(in_esi, 0x4) == 0) goto L_00853F7F;
    _ct = gmem<uint32_t>(gmem<uint32_t>(in_esi) + 0xC);
    r25 = invoke(_ct);
    if ((uint8_t)r25 != 0) {
        CancelIoEx(field<uint32_t>(in_esi, 0x4), field<uint32_t>(field<uint32_t>(in_esi, 0x4), 0x38), 0);
        CloseHandle(field<uint32_t>(field<uint32_t>(in_esi, 0x4), 0x38), field<uint32_t>(field<uint32_t>(in_esi, 0x4), 0x38));
        field<uint32_t>(field<uint32_t>(in_esi, 0x4), 0x38) = 0xFFFFFFFF;
    }
    return 0;
    L_00853F7F:;
}
// 0x00853F80 - SerialControlerWindows__vslot5_00A11764
// @lift 00853F80
// @this ecx
// @branches 3
// @indirect 0
uint32_t SerialControlerWindows__vslot5_00A11764(uint32_t self, uint32_t in_esi, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7, uint32_t a8)
{
    uint32_t _ct;
    uint32_t r34;
    uint32_t eax_unk = guest_undefined();
    uint32_t r37;
    uint32_t r39;
    uint32_t t42;
    (void)in_esi;
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    (void)a8;
    if (field<uint32_t>(self, 0x4) != 0) {
        _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0xC);
        r34 = invoke(_ct);
        if ((uint8_t)r34 != 0) goto L_00853FA2;
        field<uint32_t>(field<uint32_t>(self, 0x4), 0x3c) = 10;
    }
    return eax_unk & 0xFFFFFF00;
    L_00853FA2:;
    CancelIoEx(field<uint32_t>(self, 0x4), field<uint32_t>(field<uint32_t>(self, 0x4), 0x38), 0);
    r37 = CloseHandle(field<uint32_t>(field<uint32_t>(self, 0x4), 0x38), field<uint32_t>(field<uint32_t>(self, 0x4), 0x38));
    if (r37 == 0) {
        field<uint32_t>(field<uint32_t>(self, 0x4), 0x3c) = 11;
        r39 = GetLastError();
        field<uint32_t>(field<uint32_t>(self, 0x4), 0x40) = r39;
        field<uint32_t>(field<uint32_t>(self, 0x4), 0x38) = 0xFFFFFFFF;
        return r39 & 0xFFFFFF00;
    }
    t42 = field<uint32_t>(self, 0x4);
    field<uint32_t>(field<uint32_t>(self, 0x4), 0x3c) = 0;
    field<uint32_t>(field<uint32_t>(self, 0x4), 0x40) = 0;
    field<uint32_t>(field<uint32_t>(self, 0x4), 0x38) = 0xFFFFFFFF;
    return t42 & 0xFFFFFF00 | 1;
}
// 0x00854010 - helper_SerialControlerWindows_00854010
// @lift 00854010
// @this ecx
// @branches 2
// @indirect 0
uint32_t helper_SerialControlerWindows_00854010(uint32_t self, uint32_t in_esi)
{
    uint32_t _ct;
    uint32_t r13;
    (void)self;
    if (field<uint32_t>(in_esi, 0x4) == 0) goto L_00854049;
    _ct = gmem<uint32_t>(gmem<uint32_t>(in_esi) + 0xC);
    r13 = invoke(_ct);
    if ((uint8_t)r13 != 0) {
        CancelIoEx(field<uint32_t>(field<uint32_t>(in_esi, 0x4), 0x38), field<uint32_t>(field<uint32_t>(in_esi, 0x4), 0x38), 0);
        CloseHandle(field<uint32_t>(field<uint32_t>(in_esi, 0x4), 0x38));
        field<uint32_t>(field<uint32_t>(in_esi, 0x4), 0x38) = 0xFFFFFFFF;
    }
    return 0;
    L_00854049:;
}
// 0x008540F0 - SerialControlerWindows__vslot6_00A11764
// @lift 008540F0
// @this ecx
// @branches 5
// @indirect 0
// @calls 00854010
uint32_t SerialControlerWindows__vslot6_00A11764(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1)
{
    uint32_t _ct;
    uint32_t r55;
    uint32_t r56;
    uint32_t eax_unk = guest_undefined();
    uint32_t r58;
    uint32_t t59;
    uint32_t r60;
    uint32_t t62;
    uint32_t t63;
    uint32_t r65;
    uint32_t r66;
    uint32_t a1_unk = guest_undefined();
    uint32_t t71;
    uint32_t r72;
    _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x8);
    r55 = invoke(_ct, in_esi, a4);
    if (r55 == 0) {
        _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0xC);
        r56 = invoke(_ct);
        if ((uint8_t)r56 != 0) goto L_0085411F;
        field<uint32_t>(field<uint32_t>(self, 0x4), 0x3c) = 10;
    }
    return eax_unk & 0xFFFFFF00;
    L_0085411F:;
    _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x1C);
    r58 = invoke(_ct);
    if ((uint8_t)r58 != 0) {
        t59 = field<uint32_t>(self, 0x4);
        field<uint32_t>(field<uint32_t>(self, 0x4), 0x3c) = 7;
        r60 = CloseHandle(t59, field<uint32_t>(field<uint32_t>(self, 0x4), 0x38));
        field<uint32_t>(field<uint32_t>(self, 0x4), 0x38) = 0xFFFFFFFF;
        return r60 & 0xFFFFFF00;
    }
    t62 = field<uint32_t>(self, 0x4) + 0x68;
    gmem<uint32_t>(field<uint32_t>(self, 0x4) + 0x68 + 0x4) = 0;
    t63 = field<uint32_t>(t62, 0x18);
    field<uint32_t>(t62, 0x8) = 0;
    field<uint32_t>(t62, 0xc) = 0;
    field<uint32_t>(t62, 0x10) = 0;
    t62 = self;
    field<uint32_t>(t62, 0x14) = t62;
    field<uint32_t>(t62, 0x1c) = 0;
    field<uint32_t>(t62, 0x20) = 0;
    ResetEvent(0, t63);
    r65 = WriteFileEx(a0, field<uint32_t>(field<uint32_t>(self, 0x4), 0x38), a0, a1, field<uint32_t>(self, 0x4) + 0x6C, 0x853B20);
    if (r65 == 0) {
        r66 = GetLastError();
        a1 = r66;
        if (r66 != 0x3E5) goto L_008541C7;
        WaitForSingleObject(field<uint32_t>(field<uint32_t>(self, 0x4), 0x38), field<uint32_t>(field<uint32_t>(self, 0x4), 0x38), 0xFFFFFFFF);
    }
    return eax_unk & 0xFFFFFF00 | 1;
    L_008541C7:;
    SetEvent(field<uint32_t>(field<uint32_t>(self, 0x4), 0x80), in_edi);
    field<uint32_t>(field<uint32_t>(self, 0x4), 0x7c) = 0;
    field<uint32_t>(field<uint32_t>(self, 0x4), 0x3c) = 8;
    t71 = field<uint32_t>(self, 0x4);
    field<uint32_t>(field<uint32_t>(self, 0x4), 0x40) = a1_unk;
    r72 = sub_00854010(t71);
    return r72 & 0xFFFFFF00;
}
// 0x00854200 - SerialControlerWindows__vslot7_00A11764
// @lift 00854200
// @this ecx
// @branches 2
// @indirect 0
// @calls 00853AF0
uint32_t SerialControlerWindows__vslot7_00A11764(uint32_t self, uint32_t in_esi)
{
    uint32_t _ct;
    uint32_t r10;
    uint32_t eax_unk = guest_undefined();
    uint32_t r11;
    uint32_t r12;
    _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x8);
    r10 = invoke(_ct, in_esi);
    if (r10 == 0) goto L_00854219;
    do {
        return eax_unk & 0xFFFFFF00 & 0xFFFFFF00 | (uint8_t)(eax_unk & 0xFFFFFF00) == 0 & 0xFF;
        L_00854219:;
        _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0xC);
        r11 = invoke(_ct);
    } while ((uint8_t)r11 == 0);
    r12 = sub_00853AF0(0);
    return r12 & 0xFFFFFF00 | (uint8_t)r12 == 0 & 0xFF;
}
// 0x00854280 - SerialControlerWindows__vslot8_00A11764
// @lift 00854280
// @this ecx
// @branches 2
// @indirect 0
uint32_t SerialControlerWindows__vslot8_00A11764(uint32_t self, uint32_t in_esi)
{
    uint32_t _ct;
    uint32_t r7;
    uint32_t r8;
    _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0xC);
    r7 = invoke(_ct, in_esi);
    if ((uint8_t)r7 != 0) goto L_00854292;
    do {
        return 0;
        L_00854292:;
        _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x1C);
        r8 = invoke(_ct);
    } while ((uint8_t)r8 != 0);
    return field<uint32_t>(field<uint32_t>(self, 0x4), 0x88);
}
// 0x00854350 - SerialControlerWindows__vslot9_00A11764
// @lift 00854350
// @this ecx
// @branches 5
// @indirect 0
// @calls 00854010
uint32_t SerialControlerWindows__vslot9_00A11764(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1)
{
    uint32_t _ct;
    uint32_t r52;
    uint32_t r53;
    uint32_t eax_unk = guest_undefined();
    uint32_t r55;
    uint32_t t56;
    uint32_t r57;
    uint32_t t58;
    uint32_t t59;
    uint32_t r61;
    uint32_t r62;
    uint32_t a1_unk = guest_undefined();
    uint32_t t67;
    uint32_t r68;
    _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x8);
    r52 = invoke(_ct, in_esi, a4);
    if (r52 == 0) {
        _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0xC);
        r53 = invoke(_ct);
        if ((uint8_t)r53 != 0) goto L_0085437F;
        field<uint32_t>(field<uint32_t>(self, 0x4), 0x3c) = 10;
    }
    return eax_unk & 0xFFFFFF00;
    L_0085437F:;
    _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x28);
    r55 = invoke(_ct);
    if ((uint8_t)r55 != 0) {
        t56 = field<uint32_t>(self, 0x4);
        field<uint32_t>(field<uint32_t>(self, 0x4), 0x3c) = 4;
        r57 = sub_00854010(t56);
        return r57 & 0xFFFFFF00;
    }
    t58 = field<uint32_t>(self, 0x4) + 0x44;
    gmem<uint32_t>(field<uint32_t>(self, 0x4) + 0x44 + 0x4) = 0;
    t59 = field<uint32_t>(t58, 0x18);
    field<uint32_t>(t58, 0x8) = 0;
    field<uint32_t>(t58, 0xc) = 0;
    field<uint32_t>(t58, 0x10) = 0;
    t58 = self;
    field<uint32_t>(t58, 0x14) = t58;
    field<uint32_t>(t58, 0x1c) = 0;
    field<uint32_t>(t58, 0x20) = 0;
    ResetEvent(0, t59);
    r61 = ReadFileEx(a0, field<uint32_t>(field<uint32_t>(self, 0x4), 0x38), a0, a1, field<uint32_t>(self, 0x4) + 0x48, 0x853B20);
    if (r61 == 0) {
        r62 = GetLastError();
        a1 = r62;
        if (r62 != 0x3E5) goto L_00854415;
        WaitForSingleObject(field<uint32_t>(field<uint32_t>(self, 0x4), 0x38), field<uint32_t>(field<uint32_t>(self, 0x4), 0x38), 0xFFFFFFFF);
    }
    return eax_unk & 0xFFFFFF00 | 1;
    L_00854415:;
    SetEvent(field<uint32_t>(field<uint32_t>(self, 0x4), 0x80), in_edi);
    field<uint32_t>(field<uint32_t>(self, 0x4), 0x7c) = 0;
    field<uint32_t>(field<uint32_t>(self, 0x4), 0x3c) = 8;
    t67 = field<uint32_t>(self, 0x4);
    field<uint32_t>(field<uint32_t>(self, 0x4), 0x40) = a1_unk;
    r68 = sub_00854010(t67);
    return r68 & 0xFFFFFF00;
}
// 0x00854450 - SerialControlerWindows__vslot10_00A11764
// @lift 00854450
// @this ecx
// @branches 2
// @indirect 0
// @calls 00853AF0
uint32_t SerialControlerWindows__vslot10_00A11764(uint32_t self, uint32_t in_esi)
{
    uint32_t _ct;
    uint32_t r10;
    uint32_t eax_unk = guest_undefined();
    uint32_t r11;
    uint32_t r12;
    _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x8);
    r10 = invoke(_ct, in_esi);
    if (r10 == 0) goto L_00854469;
    do {
        return eax_unk & 0xFFFFFF00 & 0xFFFFFF00 | (uint8_t)(eax_unk & 0xFFFFFF00) == 0 & 0xFF;
        L_00854469:;
        _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0xC);
        r11 = invoke(_ct);
    } while ((uint8_t)r11 == 0);
    r12 = sub_00853AF0(0);
    return r12 & 0xFFFFFF00 | (uint8_t)r12 == 0 & 0xFF;
}
// 0x00854490 - SerialControlerWindows__vslot11_00A11764
// @lift 00854490
// @this ecx
// @branches 2
// @indirect 0
uint32_t SerialControlerWindows__vslot11_00A11764(uint32_t self, uint32_t in_esi)
{
    uint32_t _ct;
    uint32_t r7;
    uint32_t r8;
    _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0xC);
    r7 = invoke(_ct, in_esi);
    if ((uint8_t)r7 != 0) goto L_008544A2;
    do {
        return 0;
        L_008544A2:;
        _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x28);
        r8 = invoke(_ct);
    } while ((uint8_t)r8 != 0);
    return field<uint32_t>(field<uint32_t>(self, 0x4), 0x64);
}
    }
}
#include "mkdx/ui/SerialSettingWindows.h"
