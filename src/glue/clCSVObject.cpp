// ---------------------------------------------------------------------------
// clCSVObject.cpp - reconstructed glue sources, group "clCSVObject" (7 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/clCSVObject.h"
#include "mkdx/glue/csv.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x008058F0 - clCSVObject__vtable_init_008058F0
// symbol-map: class clCSVObject, confirmed, thiscall
// installs the clCSVObject vtable 0xa10210 (constructor/destructor)
// @lift 008058F0
// @this ecx
// @branches 8
// @indirect 7
// @calls 00404BA0, 00806010, 00833870, 008342B0, 008359A0, 008C6F7E, 00834E00, 008C68A1
uint32_t sub_008058F0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3)
{
    uint32_t esp_after_call63 = guest_undefined();
    uint32_t esp_after_call64 = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t esp_after_call65 = guest_undefined();
    uint32_t esp_after_call66 = guest_undefined();
    uint32_t r81;
    uint32_t eax_unk = guest_undefined();
    uint32_t esp_after_call67 = guest_undefined();
    uint32_t esp_unk = guest_undefined();
    uint32_t t83;
    uint32_t t85;
    uint32_t t87;
    uint32_t esp_after_call70 = guest_undefined();
    uint32_t esp_after_call71 = guest_undefined();
    uint32_t t90;
    uint32_t ebx_unk = guest_undefined();
    uint32_t esp_after_call79 = guest_undefined();
    uint32_t esp_after_call80 = guest_undefined();
    uint32_t t100;
    uint32_t edi_unk = guest_undefined();
    uint32_t esp_after_call83 = guest_undefined();
    uint32_t g_exceptionList;
    gmem<uint32_t>(esp_after_call63 + -12 - 0x70 + 0x68) = g_00A57ABC ^ esp_after_call63 + -12 - 0x70;
    g_exceptionList = esp_after_call63 + -16 + 0x80;
    gmem<uint32_t>(esp_after_call63 + -20 + 0x20) = self + 0x404C;
    EnterCriticalSection(self, self + 0x404C, g_00A57ABC ^ esp_after_call63 + -12, in_edi, in_esi, in_ebx, g_exceptionList, 0x90FC80, 0xFFFFFFFF, a3);
    gmem<uint32_t>(esp_after_call64 + 0x20) = self + 12;
    if (field<uint32_t>(self, 0xc) == 0) {
        gmem<uint32_t>(esp_after_call0 + -8 + 0x40) = 15;
        gmem<uint32_t>(esp_after_call0 + -8 + 0x3C) = 0;
        gmem<uint8_t>(esp_after_call0 + -8 + 0x2C) = 0;
        sub_00404BA0(esp_after_call0 + -8 + 0x2C, 0xA0E000, 0x1A);
        gmem<uint32_t>(esp_after_call65 + 0x88) = 0;
        r81 = sub_00806010(esp_after_call65 + 0x5C);
        gmem<uint8_t>(esp_after_call66 + 0x88) = 1;
        if (field<uint32_t>(r81, 0x14) < 0x10) goto L_00805998;
        L_00805998:;
        sub_00833870(guest_undefined(), guest_undefined(), guest_undefined(), esp_after_call0 + -4 + 0x18, eax_unk);
        if (gmem<uint32_t>(esp_after_call67 + 0x70) >= 0x10) {
            t83 = field<uint32_t>(esp_unk, 0x5c);
            --g_00EAF02C;
            free(t83, t83);
        }
        field<uint32_t>(esp_unk, 0x70) = 15;
        field<uint32_t>(esp_unk, 0x6c) = 0;
        field<uint8_t>(esp_unk, 0x5c) = 0;
        field<uint8_t>(esp_unk, 0x88) = 4;
        if (field<uint32_t>(esp_unk, 0x38) >= 0x10) {
            t85 = field<uint32_t>(esp_unk, 0x24);
            --g_00EAF02C;
            free(t85);
        }
        t87 = field<uint32_t>(esp_unk, 0x18);
        field<uint32_t>(esp_unk, 0x38) = 15;
        field<uint32_t>(esp_unk, 0x34) = 0;
        field<uint8_t>(esp_unk, 0x24) = 0;
        if (gmem<uint8_t>(t87) != 0) {
            gmem<uint32_t>(esp_after_call0 + -8 + 0x5C) = 15;
            gmem<uint32_t>(esp_after_call0 + -8 + 0x58) = 0;
            gmem<uint8_t>(esp_after_call0 + -8 + 0x48) = 0;
            sub_00404BA0(esp_after_call0 + -8 + 0x48, 0x99C96C, 5);
            gmem<uint8_t>(esp_after_call70 + -8 + 0x90) = 5;
            sub_008342B0(esp_after_call70 + -4 + 0x18, esp_after_call70 + 0x40);
            gmem<uint8_t>(esp_after_call71 + 0x88) = 4;
            if (gmem<uint32_t>(esp_after_call71 + 0x54) >= 0x10) {
                t90 = field<uint32_t>(esp_unk, 0x40);
                --g_00EAF02C;
                free(t90, t90);
            }
            if ((int32_t)ebx_unk < 0) goto L_00805AC2;
            sub_008359A0(0xA0E01C, self + 0x4010, ebx_unk);
            sub_008359A0(0xA0E028, self + 0x4014, ebx_unk);
            sub_008359A0(0xA0E038, self + 0x4018, ebx_unk);
            sub_008359A0(0xA0E048, self + 0x401C, ebx_unk);
            sub_008359A0(0xA0E054, self + 0x4020, ebx_unk);
        }
        sub_008C6F7E(self + 0x10, self + 0x10, 0, 0x2000);
        sub_008C6F7E(self + 0x2010, 0, 0x2000);
        imp_nbamQrInitialize_YA_AW4nbamQr_retval_t_PAPAX_Z_a968(gmem<uint32_t>(esp_after_call79 + 0x2C));
        t100 = gmem<uint32_t>(esp_after_call80 + 0x1C);
        gmem<uint32_t>(esp_after_call80 + 4 + 0x14) = 0xA10210;
        if (t100 == 0) goto L_00805B20;
        sub_00834E00();
        --g_00EAF02C;
        free(edi_unk);
    }
    LeaveCriticalSection(field<uint32_t>(esp_unk, 0x1c));
    g_exceptionList = gmem<uint32_t>(esp_after_call83 + 0x80);
    return sub_008C68A1(gmem<uint32_t>(esp_after_call83 + 16 + 0x68) ^ esp_after_call83 + 16);
    L_00805AC2:;
    L_00805B20:;
}
// 0x00833800 - clCSVObject__vslot3_00A10210
// symbol-map: class clCSVObject, confirmed, stdcall, 4 args
// vtable slot 3 of clCSVObject (RTTI vftable 0xa10210)
// @lift 00833800
// @branches 0
// @indirect 0
// @calls 00833920
uint32_t clCSVObject__vslot3_00A10210(uint32_t a1, uint32_t a0)
{
    uint32_t r2;
    (void)a0;
    r2 = sub_00833920(a1);
    return r2 & 0xFFFFFF00 | 1;
}
// 0x00833820 - clCSVObject__dtor_00A10210
// symbol-map: class clCSVObject, confirmed, thiscall, 4 args
// vtable slot 0 of clCSVObject (RTTI vftable 0xa10210)
// @lift 00833820
// @this ecx
// @branches 2
// @indirect 2
// @calls 00834E00
uint32_t clCSVObject__dtor_00A10210(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    uint32_t t13;
    uint32_t esi_unk = guest_undefined();
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    t13 = field<uint32_t>(self, 0x4);
    gmem<uint32_t>(self) = 0xA10210;
    if (t13 != 0) {
        sub_00834E00(self);
        --g_00EAF02C;
        free(esi_unk);
    }
    gmem<uint32_t>(self) = 0x99CFBC;
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x00833870 - clCSVObject__vtable_init_00833870
// symbol-map: class clCSVObject, confirmed, stdcall, 8 args
// installs the clCSVObject vtable 0xa10210 (constructor/destructor)
// @lift 00833870
// @branches 1
// @indirect 0
// @calls 00830CA0, 00833920
uint32_t sub_00833870(uint32_t in_ebx, uint32_t in_esi, uint32_t a2, uint32_t a0, uint32_t a1)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t r7;
    uint32_t eax_unk = guest_undefined();
    uint32_t v_m10 = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m8;
    (void)a1;
    g_exceptionList = frame - 12;
    v_m8 = 0;
    gmem<uint32_t>(a0) = 0xA10210;
    r7 = sub_00830CA0(0x48, g_00A57ABC ^ frame, in_esi, in_ebx, g_exceptionList, 0x90FC43, 0xFFFFFFFF, a2);
    if (r7 == 0) {
        field<uint32_t>(eax_unk, 0x18) = 15;
        field<uint32_t>(eax_unk, 0x14) = 0;
        field<uint8_t>(eax_unk, 0x4) = 0;
        field<uint32_t>(eax_unk, 0x20) = 0;
        field<uint32_t>(eax_unk, 0x24) = 0;
        field<uint32_t>(eax_unk, 0x28) = 0;
    }
    field<uint32_t>(a0, 0x4) = eax_unk;
    v_m8 = 1;
    sub_00833920(a0);
    g_exceptionList = v_m10;
    return a0;
}
// 0x008338F0 - clCSVObject__vtable_init_008338F0
// symbol-map: class clCSVObject, confirmed, cdecl
// installs the clCSVObject vtable 0xa10210 (constructor/destructor)
// @lift 008338F0
// @branches 1
// @indirect 1
// @calls 00834E00
uint32_t sub_008338F0(uint32_t in_esi, uint32_t in_edi)
{
    uint32_t t10;
    uint32_t esi_unk = guest_undefined();
    (void)in_esi;
    t10 = field<uint32_t>(in_edi, 0x4);
    gmem<uint32_t>(in_edi) = 0xA10210;
    if (t10 != 0) {
        sub_00834E00();
        --g_00EAF02C;
        free(esi_unk);
    }
    gmem<uint32_t>(in_edi) = 0x99CFBC;
    return guest_undefined();
}
// 0x008342B0 - clCSVObject__column_index
// symbol-map: class clCSVObject, likely
// returns the column index of a header string in the CSV object's header rows, caching the last
//   match in +0x3C/+0x40/+0x44
// @lift 008342B0
// @branches 15
// @indirect 0
// @calls 00607600, 00429D30
uint32_t clCSVObject__column_index(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1)
{
    uint32_t c = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t r83;
    uint32_t t84;
    uint32_t ebp_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t t94;
    uint32_t t95;
    uint32_t r97;
    uint32_t t98;
    uint32_t t99;
    uint32_t t101;
    uint32_t t100;
    uint32_t v_m8;
    int64_t _p;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    (void)a1;
    v_m8 = (int32_t)c >> field<uint32_t>(field<uint32_t>(a0, 0x4), 0x24) - field<uint32_t>(field<uint32_t>(a0, 0x4), 0x20);
    if (field<uint32_t>(field<uint32_t>(a0, 0x4), 0x44) != 0) goto L_00834334;
    if (eax_unk <= field<uint32_t>(esi_unk, 0x40)) goto L_00834334;
    _p = 0x92492493 * (gmem<uint32_t>((c << field<uint32_t>(esi_unk, 0x40)) + field<uint32_t>(esi_unk, 0x20) + 4) - gmem<uint32_t>((c << field<uint32_t>(esi_unk, 0x40)) + field<uint32_t>(esi_unk, 0x20)));
    if ((c >> ((int32_t)c >> (_p >> 0x20) + (gmem<uint32_t>((c << field<uint32_t>(esi_unk, 0x40)) + field<uint32_t>(esi_unk, 0x20) + 4) - gmem<uint32_t>((c << field<uint32_t>(esi_unk, 0x40)) + field<uint32_t>(esi_unk, 0x20))))) + ((int32_t)c >> (_p >> 0x20) + (gmem<uint32_t>((c << field<uint32_t>(esi_unk, 0x40)) + field<uint32_t>(esi_unk, 0x20) + 4) - gmem<uint32_t>((c << field<uint32_t>(esi_unk, 0x40)) + field<uint32_t>(esi_unk, 0x20)))) <= field<uint32_t>(esi_unk, 0x3c)) {
        r83 = sub_00607600();
        if ((uint8_t)r83 == 0) goto L_00834339;
        t84 = field<uint32_t>(field<uint32_t>(a0, 0x4), 0x3c);
        ++field<uint32_t>(field<uint32_t>(a0, 0x4), 0x3c);
        return t84;
        L_00834334:;
    }
    field<uint32_t>(ebp_unk, 0xfffffff4) = 0;
    if (eax_unk != 0) {
        field<uint32_t>(ebp_unk, 0xfffffff0) = field<uint32_t>(field<uint32_t>(field<uint32_t>(ebp_unk, 0x8), 0x4), 0x20);
        do {
            _p = 0x92492493 * (field<uint32_t>(edi_unk, 0x4) - gmem<uint32_t>(edi_unk));
            field<uint32_t>(ebp_unk, 0xffffffe0) = (c >> ((int32_t)c >> (_p >> 0x20) + (field<uint32_t>(edi_unk, 0x4) - gmem<uint32_t>(edi_unk)))) + ((int32_t)c >> (_p >> 0x20) + (field<uint32_t>(edi_unk, 0x4) - gmem<uint32_t>(edi_unk)));
            field<uint32_t>(ebp_unk, 0xfffffff8) = 0;
            if ((c >> ((int32_t)c >> (_p >> 0x20) + (field<uint32_t>(edi_unk, 0x4) - gmem<uint32_t>(edi_unk)))) + ((int32_t)c >> (_p >> 0x20) + (field<uint32_t>(edi_unk, 0x4) - gmem<uint32_t>(edi_unk))) != 0) {
                t94 = field<uint32_t>(ebx_unk, 0x10);
                t95 = field<uint32_t>(ebx_unk, 0x14);
                field<uint32_t>(ebp_unk, 0xffffffe8) = field<uint32_t>(ebx_unk, 0x10);
                field<uint32_t>(ebp_unk, 0xffffffec) = t94;
                field<uint32_t>(ebp_unk, 0xffffffe4) = t95;
                goto L_00834393;
                do {
                    L_00834393:;
                    if (field<uint32_t>(esi_unk, 0x14) >= 0x10) {
                    }
                    if (eax_unk >= field<uint32_t>(ebp_unk, 0xffffffe8)) goto L_008343AB;
                    L_008343AB:;
                    if (edi_unk < ebx_unk) goto L_008343B3;
                    L_008343B3:;
                    if (field<uint32_t>(ebp_unk, 0xffffffe4) < 0x10) goto L_008343BE;
                    L_008343BE:;
                    r97 = sub_00429D30(eax_unk);
                    if (r97 == 0) {
                        if (edi_unk < ebx_unk) goto L_008343D8;
                        if ((eax_unk & 0xFFFFFF00 | edi_unk != ebx_unk & 0xFF) == 0) goto L_0083440F;
                    }
                    t98 = field<uint32_t>(ebp_unk, 0xfffffff8) + 1;
                    ++field<uint32_t>(ebp_unk, 0xfffffff8);
                } while (t98 < field<uint32_t>(ebp_unk, 0xffffffe0));
            }
            t99 = field<uint32_t>(ebp_unk, 0xfffffff4) + 1;
            ++field<uint32_t>(ebp_unk, 0xfffffff4);
            field<uint32_t>(ebp_unk, 0xfffffff0) = edi_unk + 0x10;
        } while (t99 < field<uint32_t>(ebp_unk, 0xfffffffc));
    }
    return eax_unk | 0xFFFFFFFF;
    L_0083440F:;
    t100 = field<uint32_t>(ebp_unk, 0xfffffff8);
    t101 = field<uint32_t>(ebp_unk, 0x8);
    field<uint32_t>(field<uint32_t>(field<uint32_t>(ebp_unk, 0x8), 0x4), 0x3c) = field<uint32_t>(ebp_unk, 0xfffffff8) + 1;
    field<uint32_t>(field<uint32_t>(t101, 0x4), 0x40) = field<uint32_t>(ebp_unk, 0xfffffff4);
    field<uint32_t>(field<uint32_t>(t101, 0x4), 0x44) = 0;
    return t100;
    L_00834339:;
    L_008343D8:;
}
// 0x008359A0 - clCSVObject__get_int_cell
// symbol-map: class clCSVObject, likely
// looks up a CSV cell by key and parses it into the int output argument, returning false when
//   absent
// @lift 008359A0
// @this ecx
// @branches 5
// @indirect 1
// @calls 00404BA0, 00834440, 00834FB0, 008C68A1
uint32_t clCSVObject__get_int_cell(uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t edx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t v_m14;
    uint32_t g_exceptionList;
    uint32_t v_m38;
    uint32_t v_m1C;
    uint32_t v_m20;
    uint32_t v_m30;
    uint32_t v_m8;
    (void)d0;
    (void)in_ebx;
    (void)in_esi;
    (void)a4;
    (void)a1;
    v_m14 = g_00A57ABC ^ frame;
    g_exceptionList = frame - 12;
    v_m38 = a0;
    if (a0 != 0) {
        L_008359D6:;
    } else {
        v_m1C = 15;
        v_m20 = 0;
        v_m30 = 0;
        do {
        } while ((uint8_t)(edx_unk & 0xFFFFFF00 | gmem<uint8_t>(eax_unk) & 0xFF) != 0);
        sub_00404BA0(frame - 0x2C, self, eax_unk - (self + 1));
        v_m8 = 0;
        sub_00834440(in_edi, frame - 0x2C, 0);
        if (0) {
            --g_00EAF02C;
            free(0, 0);
        }
        field<uint32_t>(ebp_unk, 0xffffffe8) = 15;
        field<uint32_t>(ebp_unk, 0xffffffe4) = 0;
        field<uint8_t>(ebp_unk, 0xffffffd4) = 0;
        if ((int32_t)esi_unk < 0) goto L_008359D6;
        if (gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(field<uint32_t>(in_edi, 0x4), 0x20) + (esi_unk + esi_unk) * 8) + (field<uint32_t>(ebp_unk, 0xc) * 8 - field<uint32_t>(ebp_unk, 0xc)) * 4 + 0x14) < 0x10) goto L_00835A63;
        L_00835A63:;
        field<uint32_t>(ebp_unk, 0xffffffd0) = 0;
        sub_00834FB0(ebp_unk - 0x30, ebp_unk - 0x30, ecx_unk);
        field<uint32_t>(ebp_unk, 0xffffffcc) = field<uint32_t>(ebp_unk, 0xffffffd0);
    }
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return sub_008C68A1(field<uint32_t>(ebp_unk, 0xfffffff0) ^ ebp_unk);
}
    }
}
