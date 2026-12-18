// ---------------------------------------------------------------------------
// window.cpp - reconstructed runtime sources, group "window" (14 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/window.h"
namespace mkdx {
    namespace ui {
// 0x00839100 - set_field_0x238_00839100
// @lift 00839100
// @branches 2
// @indirect 0
uint32_t set_field_0x238_00839100(uint32_t a2, uint32_t a0, uint32_t a1)
{
    (void)a2;
    if (g_00A5C33F != 0) {
        EnterCriticalSection(0xEABAAC);
    }
    field<uint32_t>(a0, 0x238) = a1;
    if (g_00A5C33F != 0) {
        LeaveCriticalSection(a1, 0xEABAAC);
    }
    return 0;
}
// 0x00839140 - set_field_0x23C
// @lift 00839140
// @branches 2
// @indirect 0
uint32_t set_field_0x23C(uint32_t a2, uint32_t a0, uint32_t a1)
{
    (void)a2;
    if (g_00A5C33F != 0) {
        EnterCriticalSection(0xEABAAC);
    }
    field<uint32_t>(a0, 0x23c) = a1;
    if (g_00A5C33F != 0) {
        LeaveCriticalSection(a1, 0xEABAAC);
    }
    return 0;
}
// 0x00839180 - set_field_0x240_00839180
// @lift 00839180
// @branches 2
// @indirect 0
uint32_t set_field_0x240_00839180(uint32_t a2, uint32_t a0, uint32_t a1)
{
    (void)a2;
    if (g_00A5C33F != 0) {
        EnterCriticalSection(0xEABAAC);
    }
    field<uint32_t>(a0, 0x240) = a1;
    if (g_00A5C33F != 0) {
        LeaveCriticalSection(a1, 0xEABAAC);
    }
    return 0;
}
// 0x008396C0 - set_field_0x2AC
// @lift 008396C0
// @branches 2
// @indirect 0
uint32_t set_field_0x2AC(uint32_t a2, uint32_t a0, uint32_t a1)
{
    (void)a2;
    if (g_00A5C33F != 0) {
        EnterCriticalSection(0xEABAAC);
    }
    field<uint32_t>(a0, 0x2ac) = a1;
    if (g_00A5C33F != 0) {
        LeaveCriticalSection(a1, 0xEABAAC);
    }
    return 0;
}
// 0x00839BD0 - set_field_0x306_00839BD0
// @lift 00839BD0
// @branches 2
// @indirect 0
uint32_t set_field_0x306_00839BD0(uint32_t a2, uint32_t a0, uint32_t a1)
{
    uint32_t ecx_unk = guest_undefined();
    (void)a2;
    if (g_00A5C33F != 0) {
        EnterCriticalSection(0xEABAAC);
    }
    field<uint8_t>(a0, 0x306) = (uint8_t)(ecx_unk & 0xFFFFFF00 | a1 & 0xFF);
    if (g_00A5C33F != 0) {
        LeaveCriticalSection(ecx_unk & 0xFFFFFF00 | a1 & 0xFF, 0xEABAAC);
    }
    return 0;
}
// 0x00839CD0 - set_field_0x30D
// @lift 00839CD0
// @branches 2
// @indirect 0
uint32_t set_field_0x30D(uint32_t a1, uint32_t a0)
{
    (void)a1;
    if (g_00A5C33F != 0) {
        EnterCriticalSection(0xEABAAC);
    }
    field<uint8_t>(a0, 0x30d) = 1;
    if (g_00A5C33F != 0) {
        LeaveCriticalSection(0xEABAAC);
    }
    return 0;
}
// 0x00839DD0 - get_field_0x30F
// @lift 00839DD0
// @branches 2
// @indirect 0
uint32_t get_field_0x30F(uint32_t in_ebx, uint32_t a2, uint32_t a0)
{
    uint32_t eax_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    (void)in_ebx;
    (void)a2;
    if (g_00A5C33F != 0) {
        EnterCriticalSection(0xEABAAC);
    }
    if (g_00A5C33F != 0) {
        LeaveCriticalSection(0xEABAAC);
    }
    return eax_unk & 0xFFFFFF00 | (uint8_t)(ebx_unk & 0xFFFFFF00 | field<uint8_t>(a0, 0x30f) & 0xFF) & 0xFF;
}
// 0x0083A290 - get_field_0x340_0083A290
// @lift 0083A290
// @branches 2
// @indirect 0
uint32_t get_field_0x340_0083A290(uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    (void)in_esi;
    (void)a2;
    if (g_00A5C33F != 0) {
        EnterCriticalSection(0xEABAAC);
    }
    if (g_00A5C33F != 0) {
        LeaveCriticalSection(0xEABAAC);
    }
    return field<uint32_t>(a0, 0x340);
}
// 0x0083A310 - get_field_0x344_0083A310
// @lift 0083A310
// @branches 2
// @indirect 0
uint32_t get_field_0x344_0083A310(uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    (void)in_esi;
    (void)a2;
    if (g_00A5C33F != 0) {
        EnterCriticalSection(0xEABAAC);
    }
    if (g_00A5C33F != 0) {
        LeaveCriticalSection(0xEABAAC);
    }
    return field<uint32_t>(a0, 0x344);
}
// 0x0083AED0 - get_addr_0x1C84
// @lift 0083AED0
// @branches 2
// @indirect 0
uint32_t get_addr_0x1C84(uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    (void)in_esi;
    (void)a2;
    if (g_00A5C33F != 0) {
        EnterCriticalSection(0xEABAAC);
    }
    if (g_00A5C33F != 0) {
        LeaveCriticalSection(0xEABAAC);
    }
    return a0 + 0x1C84;
}
// 0x0083C4E0 - window_create
// @lift 0083C4E0
// @branches 21
// @indirect 0
// @calls 0083AFA0, 008C68A1, 00839DD0, 0083BAC0, 0083B210, 008396C0, 0083A290, 0083A310, 00839BD0, 0083A390, 0083A410, 0083AED0, 00839CD0, 00839100, 00839140, 00839180
uint32_t window_create(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t ebx_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t r196;
    uint32_t r197;
    uint32_t r198;
    uint32_t r200;
    uint32_t r201;
    uint32_t r202;
    uint32_t r205;
    uint32_t r206;
    uint32_t r207;
    uint32_t r208;
    uint32_t r209;
    uint32_t __zf__ = guest_undefined();
    uint32_t __sf__ = guest_undefined();
    uint32_t __of__ = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t r211;
    uint32_t r212;
    uint32_t r213;
    uint32_t r214;
    uint32_t r215;
    uint32_t r216;
    uint32_t r217;
    uint32_t r218;
    uint32_t r219;
    uint32_t r221;
    uint32_t r223;
    uint32_t r224;
    uint32_t r225;
    uint32_t r227;
    uint32_t r228;
    uint32_t r229;
    uint32_t edi_unk = guest_undefined();
    uint32_t r233;
    uint32_t r234;
    uint32_t r236;
    uint32_t r238;
    uint32_t r240;
    uint32_t r242;
    uint32_t r244;
    uint32_t v_m8;
    uint32_t v_m22C;
    uint32_t v_m228;
    uint32_t v_m254;
    uint32_t v_m250;
    uint32_t v_m24C;
    uint32_t v_m248;
    uint32_t v_m244;
    uint32_t v_m240;
    uint32_t v_m23C;
    uint32_t v_m238;
    uint32_t v_m234;
    uint32_t v_m230;
    (void)a3;
    v_m8 = g_00A57ABC ^ frame;
    v_m22C = 0x80000000;
    v_m228 = 0x80000000;
    sub_0083AFA0(in_edi, in_esi, in_ebx);
    if (g_00A5C33F != 0) {
        EnterCriticalSection(0xEABAAC);
    }
    if (g_00A5C33F != 0) {
        LeaveCriticalSection(0xEABAAC);
    }
    if ((uint8_t)ebx_unk == 0) goto L_0083C558;
    L_0083C542:;
    return sub_008C68A1(g_00A57ABC);
    L_0083C558:;
    sub_0083AFA0();
    if (g_00A5C33F != 0) {
        EnterCriticalSection(0xEABAAC);
    }
    field<uint8_t>(esi_unk, 0x310) = 1;
    if (g_00A5C33F != 0) {
        LeaveCriticalSection(0xEABAAC);
    }
    sub_0083AFA0();
    if (g_00A5C33F != 0) {
        EnterCriticalSection(0xEABAAC);
    }
    if (g_00A5C33F != 0) {
        LeaveCriticalSection(0xEABAAC);
    }
    if ((uint8_t)ebx_unk == 0) {
        r196 = sub_0083AFA0();
        r197 = sub_00839DD0(r196);
        if ((uint8_t)r197 != 0) goto L_0083C542;
        r198 = sub_0083BAC0(0);
        if ((int32_t)r198 >= 0) goto L_0083C5F1;
    return sub_008C68A1(g_00A57ABC);
    }
    L_0083C5F1:;
    r200 = sub_0083B210();
    if (r200 == 0) {
        r201 = GetModuleHandleW(0);
        r202 = sub_0083AFA0(r201);
        sub_008396C0(r202);
        GetModuleFileNameW(0, frame - 0x210, 0x104);
        r205 = ExtractIconW(frame - 0x210, r201, frame - 0x210, 0);
        v_m254 = 8;
        v_m250 = 0x83C9D0;
        v_m24C = 0;
        v_m248 = 0;
        v_m244 = r201;
        v_m240 = r205;
        r206 = LoadCursorW(0, 0x7F00);
        v_m23C = r206;
        r207 = GetStockObject(4);
        v_m238 = r207;
        v_m234 = 0;
        v_m230 = 0xA105C0;
        r208 = RegisterClassW(frame - 0x250);
        if ((uint16_t)r208 != 0) goto L_0083C6D3;
        r209 = GetLastError();
        if (r209 == 0x582) goto L_0083C6D3;
        L_0083C6B2:;
        if (__zf__ || __sf__ != __of__) goto L_0083C855;
    return sub_008C68A1(field<uint32_t>(ebp_unk, 0xfffffffc) ^ ebp_unk);
        L_0083C6D3:;
        r211 = sub_0083AFA0();
        r212 = sub_0083A290(r211);
        if (r212 != 0xFFFFFFFF) {
            r213 = sub_0083AFA0();
            r214 = sub_0083A290(r213);
            v_m228 = r214;
        }
        r215 = sub_0083AFA0();
        r216 = sub_0083A310(r215);
        if (r216 != 0xFFFFFFFF) {
            r217 = sub_0083AFA0();
            r218 = sub_0083A310(r217);
            field<uint32_t>(ebp_unk, 0xfffffdd8) = r218;
        }
        r219 = sub_0083AFA0(0);
        sub_00839BD0(r219);
        if (field<uint32_t>(ebp_unk, 0xfffffddc) != 0x80000000) goto L_0083C743;
        if (field<uint32_t>(ebp_unk, 0xfffffdd8) == 0x80000000) {
            r221 = sub_0083AFA0(1);
            sub_00839BD0(r221);
        }
        r223 = sub_0083AFA0();
        r224 = sub_0083A390(r223);
        if (r224 != 0) {
            r225 = sub_0083AFA0();
            sub_0083A390(r225);
        }
        r227 = sub_0083AFA0();
        r228 = sub_0083A410(r227);
        if (r228 != 0) {
            r229 = sub_0083AFA0();
            sub_0083A410(r229);
        }
        SetRect(ebp_unk - 0x220, 0, 0, ebx_unk, edi_unk);
        AdjustWindowRect(ebp_unk - 0x220, ebp_unk - 0x220, 0xCF0000, 0);
        r233 = sub_0083AFA0();
        r234 = sub_0083AED0(r233);
        wcscpy_s(r234, 0x100, 0xA105E8);
        r236 = CreateWindowExW(field<uint32_t>(ebp_unk, 0xfffffdd8), 0, 0xA105C0, 0xA105E8, 0xCF0000, field<uint32_t>(ebp_unk, 0xfffffddc), field<uint32_t>(ebp_unk, 0xfffffdd8), field<uint32_t>(ebp_unk, 0xfffffde8) - field<uint32_t>(ebp_unk, 0xfffffde0), field<uint32_t>(ebp_unk, 0xfffffdec) - field<uint32_t>(ebp_unk, 0xfffffde4), 0, 0, esi_unk, 0);
        if (r236 == 0) {
            GetLastError();
            goto L_0083C6B2;
        }
        r238 = sub_0083AFA0();
        sub_00839CD0(r238);
        r240 = sub_0083AFA0(esi_unk);
        sub_00839100(r240);
        r242 = sub_0083AFA0(esi_unk);
        sub_00839140(r242);
        r244 = sub_0083AFA0(esi_unk);
        sub_00839180(r244);
    }
    L_0083C855:;
    return sub_008C68A1(field<uint32_t>(ebp_unk, 0xfffffffc) ^ ebp_unk);
    L_0083C743:;
}
// 0x0083C870 - window_get_info
// @lift 0083C870
// @branches 11
// @indirect 0
// @calls 0083AFA0, 00839C90, 00839DD0, 0083BAC0, 0083AED0, 008396C0, 00839BD0, 00839CD0, 00839100, 00839140, 00839180
uint32_t window_get_info(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0, uint32_t a1)
{
    uint32_t ebx_unk = guest_undefined();
    uint32_t r88;
    uint32_t r89;
    uint32_t r90;
    uint32_t r91;
    uint32_t r92;
    uint32_t r93;
    uint32_t r94;
    uint32_t r96;
    uint32_t r97;
    uint32_t r99;
    uint32_t r101;
    uint32_t r103;
    uint32_t r105;
    uint32_t r107;
    sub_0083AFA0(in_esi, in_ebx, a5);
    if (g_00A5C33F != 0) {
        EnterCriticalSection(0xEABAAC);
    }
    if (g_00A5C33F != 0) {
        LeaveCriticalSection(0xEABAAC);
    }
    if ((uint8_t)ebx_unk == 0) goto L_0083C8BB;
    L_0083C8B0:;
    return 0x80004005;
    L_0083C8BB:;
    sub_0083AFA0();
    if (g_00A5C33F != 0) {
        EnterCriticalSection(0xEABAAC);
    }
    field<uint8_t>(ebx_unk, 0x310) = 1;
    if (g_00A5C33F != 0) {
        LeaveCriticalSection(0xEABAAC);
    }
    if (in_edi == 0) goto L_0083C9B6;
    if (a0 == 0) goto L_0083C9B6;
    if (a1 != 0) {
        r88 = sub_0083AFA0();
        r89 = sub_00839C90(r88);
        if ((uint8_t)r89 == 0) {
            r90 = sub_0083AFA0();
            r91 = sub_00839DD0(r90);
            if ((uint8_t)r91 != 0) goto L_0083C8B0;
            r92 = sub_0083BAC0(0);
            if ((int32_t)r92 < 0) goto L_0083C9BB;
        }
        r93 = sub_0083AFA0();
        r94 = sub_0083AED0(r93);
        GetWindowTextW(in_edi, r94, 0xFF);
        field<uint16_t>(r94, 0x1fe) = 0;
        r96 = GetWindowLongW(in_edi, 0xFFFFFFFA);
        r97 = sub_0083AFA0(r96);
        sub_008396C0(r97);
        r99 = sub_0083AFA0(0);
        sub_00839BD0(r99);
        r101 = sub_0083AFA0();
        sub_00839CD0(r101);
        r103 = sub_0083AFA0(in_edi);
        sub_00839100(r103);
        r105 = sub_0083AFA0(a0, a0);
        sub_00839140(r105);
        r107 = sub_0083AFA0(a1);
        sub_00839180(r107);
        return 0;
    }
    L_0083C9BB:;
    return 0;
    L_0083C9B6:;
}
// 0x00844280 - window_callback_list_update_00844280
// @lift 00844280
// @branches 11
// @indirect 0
// @calls 0083AFA0
uint32_t window_callback_list_update_00844280(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3)
{
    uint32_t _ct = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t t84;
    uint32_t t89;
    uint32_t eax_unk = guest_undefined();
    uint32_t fpu_sw = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t t92;
    uint32_t edx_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t t99;
    uint32_t t98;
    uint32_t t100;
    uint32_t t101;
    uint32_t v_m10;
    double _fp0;
    (void)a3;
    sub_0083AFA0(in_edi, in_esi, in_ebx);
    if (g_00A5C33F != 0) {
        EnterCriticalSection(0xEABAAC);
    }
    _fp0 = field<uint32_t>(esi_unk, 0x2a8);
    v_m10 = _fp0;
    if (g_00A5C33F != 0) {
        LeaveCriticalSection(0xEABAAC);
    }
    sub_0083AFA0();
    if (g_00A5C33F != 0) {
        EnterCriticalSection(0xEABAAC);
    }
    if (g_00A5C33F != 0) {
        LeaveCriticalSection(0xEABAAC);
    }
    if (ebx_unk == 0) goto L_008443AD;
    field<uint32_t>(ebp_unk, 0xfffffffc) = 0;
    if ((int32_t)field<uint32_t>(ebx_unk, 0x4) > 0) {
        field<uint32_t>(ebp_unk, 0xfffffff8) = 0;
        goto L_00844310;
        L_00844310:;
        t84 = field<uint32_t>(ebp_unk, 0xfffffff8) + gmem<uint32_t>(ebx_unk);
        field<uint32_t>(ebp_unk, 0xffffffe4) = gmem<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffff8) + gmem<uint32_t>(ebx_unk) + 0x8);
        field<uint32_t>(ebp_unk, 0xffffffe8) = field<uint32_t>(t84, 0xc);
        t89 = field<uint32_t>(t84, 0x10);
        field<uint32_t>(ebp_unk, 0xffffffec) = field<uint32_t>(t84, 0x10);
        if ((uint8_t)t89 == 0) goto L_00844399;
        _fp0 = field<uint32_t>(ebp_unk, 0xffffffe8);
        _fp0 = _fp0 - field<uint32_t>(ebp_unk, 0xfffffff4);
        field<uint32_t>(ebp_unk, 0xffffffe8) = _fp0;
        if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
            invoke(_ct, edi_unk, esi_unk);
            t92 = gmem<uint32_t>(ebx_unk) + field<uint32_t>(ebp_unk, 0xfffffff8);
            field<uint32_t>(ebp_unk, 0xffffffe4) = gmem<uint32_t>(gmem<uint32_t>(ebx_unk) + field<uint32_t>(ebp_unk, 0xfffffff8) + 0x8);
            _fp0 = field<uint32_t>(ebp_unk, 0xffffffe4);
            field<uint32_t>(ebp_unk, 0xffffffe8) = field<uint32_t>(t92, 0xc);
            field<uint32_t>(ebp_unk, 0xffffffe8) = _fp0;
            field<uint32_t>(ebp_unk, 0xffffffec) = field<uint32_t>(t92, 0x10);
        }
        if (field<uint32_t>(ebp_unk, 0xfffffffc) < 0) goto L_00844399;
        if (field<uint32_t>(ebp_unk, 0xfffffffc) < field<uint32_t>(ebx_unk, 0x4)) {
            t98 = field<uint32_t>(ebp_unk, 0xffffffe8);
            ecx_unk = edx_unk;
            t99 = field<uint32_t>(ebp_unk, 0xffffffe4);
            field<uint32_t>(ecx_unk, 0x4) = esi_unk;
            field<uint32_t>(ecx_unk, 0x8) = t99;
            t100 = field<uint32_t>(ebp_unk, 0xffffffec);
            field<uint32_t>(ecx_unk, 0xc) = t98;
            field<uint32_t>(ecx_unk, 0x10) = t100;
            field<uint32_t>(ecx_unk, 0x14) = edi_unk;
        }
        t101 = field<uint32_t>(ebp_unk, 0xfffffffc);
        field<uint32_t>(ebp_unk, 0xfffffff8) += 0x18;
        field<uint32_t>(ebp_unk, 0xfffffffc) = t101 + 1;
        if ((int32_t)(t101 + 1) < (int32_t)field<uint32_t>(ebx_unk, 0x4)) goto L_00844310;
    }
    return 0;
    L_00844399:;
    L_008443AD:;
}
// 0x00844E30 - window_show
// @lift 00844E30
// @this ecx
// @branches 6
// @indirect 0
// @calls 0083AFA0, 0083B120, 00844880, 0083B1A0
uint32_t window_show(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4)
{
    uint32_t _ct;
    uint32_t esi_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t r40;
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t v_m8 = guest_undefined();
    uint32_t r43;
    sub_0083AFA0(self, in_edi, in_esi, in_ebx, self, a4);
    if (g_00A5C33F != 0) {
        EnterCriticalSection(0xEABAAC);
    }
    if (g_00A5C33F != 0) {
        LeaveCriticalSection(0xEABAAC);
    }
    if (esi_unk == 0) goto L_00844ED2;
    sub_0083AFA0();
    if (g_00A5C33F != 0) {
        EnterCriticalSection(0xEABAAC);
    }
    if (g_00A5C33F != 0) {
        LeaveCriticalSection(0xEABAAC);
    }
    if ((uint8_t)ebx_unk == 0) {
        r40 = sub_0083B120();
        _ct = gmem<uint32_t>(gmem<uint32_t>(r40) + 0x2C);
        invoke(_ct, r40, frame - 4, 0);
        sub_00844880(v_m8, v_m8);
        r43 = sub_0083B1A0(5);
        ShowWindow(r43);
    }
    return 0;
    L_00844ED2:;
}
    }
}
