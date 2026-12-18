// ---------------------------------------------------------------------------
// clEggSlot.cpp - reconstructed glue sources, group "clEggSlot" (7 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/clEggSlot.h"
#include "mkdx/glue/result.h"
#include "mkdx/glue/slotkinopio.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x007C6D80 - clEggSlot__vslot6_00A048D0
// symbol-map: class clEggSlot, confirmed, thiscall
// vtable slot 6 of clEggSlot (RTTI vftable 0xa048d0)
// @lift 007C6D80
// @this ecx
// @branches 2
// @indirect 0
// @calls 00833670
uint32_t clEggSlot__vslot6_00A048D0(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    (void)in_edi;
    if (field<uint32_t>(self, 0x2c) == 0) {
        sub_00833670(self, 0xA04718, in_esi);
    }
    if (field<uint32_t>(self, 0x30) < 0x10) goto L_007C6DA7;
    L_007C6DA7:;
    return guest_undefined();
}
// 0x007C7B10 - clEggSlot__destroy
// symbol-map: class clEggSlot, likely, stdcall, 4 args
// egg-slot teardown: frees the slot buffers, unlinks the registry node and unwinds the
//   animation objects
// @lift 007C7B10
// @this ecx
// @branches 50
// @indirect 24
// @calls 005E5CB0, 00847CA0, 007D4B90, 007D2BC0, 008F0EE0, 007BCA40, 008C69E3, 00792B00, 00791D00, 00791480
uint32_t clEggSlot__destroy(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t232;
    uint32_t t237;
    uint32_t t240;
    uint32_t t244;
    uint32_t ebp_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t r256;
    uint32_t eax_unk = guest_undefined();
    uint32_t r257;
    uint32_t r258;
    uint32_t r260;
    uint32_t r261;
    uint32_t r262;
    uint32_t t265;
    uint32_t t268;
    uint32_t t271;
    uint32_t t274;
    uint32_t t276;
    uint32_t ecx_unk = guest_undefined();
    uint32_t t281;
    uint32_t t284;
    uint32_t t286;
    uint32_t r287;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    double _fp0;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    g_exceptionList = frame - 12;
    v_m8 = 5;
    if (field<uint32_t>(a0, 0xb7c) != 0) {
        sub_005E5CB0(self);
        field<uint32_t>(a0, 0xb7c) = 0;
    }
    if (field<uint32_t>(a0, 0xb70) != 0) {
        sub_005E5CB0();
        field<uint32_t>(a0, 0xb70) = 0;
    }
    if (field<uint32_t>(a0, 0xb74) != 0) {
        sub_005E5CB0();
        field<uint32_t>(a0, 0xb74) = 0;
    }
    if (field<uint32_t>(a0, 0xb78) != 0) {
        sub_005E5CB0();
        field<uint32_t>(a0, 0xb78) = 0;
    }
    if (field<uint32_t>(a0, 0xb6c) != 0) {
        sub_005E5CB0();
        field<uint32_t>(a0, 0xb6c) = 0;
    }
    if (field<uint32_t>(a0, 0xb80) != 0) {
        sub_005E5CB0();
        field<uint32_t>(a0, 0xb80) = 0;
    }
    if (field<uint32_t>(a0, 0xb84) != 0) {
        sub_005E5CB0();
        field<uint32_t>(a0, 0xb84) = 0;
    }
    if (field<uint32_t>(a0, 0x560) != 0) {
        sub_00847CA0();
        t232 = field<uint32_t>(a0, 0x560);
        --g_00EAF02C;
        free(t232);
        field<uint32_t>(a0, 0x560) = 0;
    }
    if (field<uint32_t>(a0, 0x4c0) != 0) {
        invoke(field<uint32_t>(a0, 0x4c0), 1);
        field<uint32_t>(a0, 0x4c0) = 0;
    }
    if (field<uint32_t>(a0, 0x554) != 0) {
        invoke(field<uint32_t>(a0, 0x554), 1);
        field<uint32_t>(a0, 0x554) = 0;
    }
    if (field<uint32_t>(a0, 0x568) != 0) {
        sub_00847CA0();
        t237 = field<uint32_t>(a0, 0x568);
        --g_00EAF02C;
        free(t237);
        field<uint32_t>(a0, 0x568) = 0;
    }
    if (field<uint32_t>(a0, 0x5bc) != 0) {
        sub_00847CA0();
        t240 = field<uint32_t>(a0, 0x5bc);
        --g_00EAF02C;
        free(t240);
        field<uint32_t>(a0, 0x5bc) = 0;
    }
    if (field<uint32_t>(a0, 0x5d0) != 0) {
        invoke(field<uint32_t>(a0, 0x5d0), 1);
        field<uint32_t>(a0, 0x5d0) = 0;
    }
    if (field<uint32_t>(a0, 0x5d8) != 0) {
        sub_007D4B90(guest_undefined(), guest_undefined());
        t244 = field<uint32_t>(a0, 0x5d8);
        --g_00EAF02C;
        free(t244);
        field<uint32_t>(a0, 0x5d8) = 0;
    }
    if (field<uint32_t>(a0, 0x5c4) != field<uint32_t>(a0, 0x5c4)) {
        do {
            if (field<uint32_t>(field<uint32_t>(a0, 0x5c4), 0x8) != 0) {
                invoke(field<uint32_t>(field<uint32_t>(a0, 0x5c4), 0x8), 1);
            }
        } while (field<uint32_t>(a0, 0x5c4) != field<uint32_t>(a0, 0x5c4));
    }
    field<uint32_t>(ebp_unk, 0xfffffff0) = 10;
    goto L_007C7CF0;
    do {
        if (field<uint32_t>(edi_unk, 0xffffffd8) != 0) {
            sub_00847CA0();
            --g_00EAF02C;
            free(esi_unk);
            field<uint32_t>(edi_unk, 0xffffffd8) = 0;
        }
        if (gmem<uint32_t>(edi_unk) != 0) {
            sub_00847CA0();
            --g_00EAF02C;
            free(esi_unk);
            gmem<uint32_t>(edi_unk) = 0;
        }
        --field<uint32_t>(ebp_unk, 0xfffffff0);
    } while (field<uint32_t>(ebp_unk, 0xfffffff0) - 1 != 0);
    if (field<uint32_t>(a0, 0x5d4) != 0) {
        invoke(field<uint32_t>(a0, 0x5d4), 1);
        field<uint32_t>(a0, 0x5d4) = 0;
    }
    field<uint32_t>(ebp_unk, 0xfffffff0) = 10;
    do {
        if (gmem<uint32_t>(edi_unk) != 0) {
            sub_007D2BC0(esi_unk);
            --g_00EAF02C;
            free(esi_unk);
            gmem<uint32_t>(edi_unk) = 0;
        }
        --field<uint32_t>(ebp_unk, 0xfffffff0);
    } while (field<uint32_t>(ebp_unk, 0xfffffff0) - 1 != 0);
    if (g_00EC2A34 != 0) {
        if (gmem<uint32_t>(g_00EC2A34 + (field<uint32_t>(a0, 0x858) + field<uint32_t>(a0, 0x858) * 4) * 4 + 0x6E0) == 0) goto L_007C7E2A;
        r256 = invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(g_00EC2A34 + (field<uint32_t>(a0, 0x858) + field<uint32_t>(a0, 0x858) * 4) * 4 + 0x6E0)) + 8));
        if ((uint8_t)r256 == 0) {
            if (gmem<uint32_t>(g_00EC2A34 + (field<uint32_t>(a0, 0x858) + field<uint32_t>(a0, 0x858) * 4) * 4 + 0x6E8) != 0x876500) goto L_007C7E25;
            if (g_00EAF507 == (uint8_t)eax_unk) goto L_007C7E25;
            if (gmem<uint32_t>(g_00EC2A34 + (field<uint32_t>(a0, 0x858) + field<uint32_t>(a0, 0x858) * 4) * 4 + 0x6E4) != g_00EAFA0C) goto L_007C7E25;
            if (gmem<uint8_t>(g_00EC2A34 + (field<uint32_t>(a0, 0x858) + field<uint32_t>(a0, 0x858) * 4) * 4 + 0x6EC) != (uint8_t)eax_unk) goto L_007C7E25;
            if (gmem<uint32_t>(g_00EC2A34 + (field<uint32_t>(a0, 0x858) + field<uint32_t>(a0, 0x858) * 4) * 4 + 0x6E0) == 0) goto L_007C7E25;
            r257 = invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(g_00EC2A34 + (field<uint32_t>(a0, 0x858) + field<uint32_t>(a0, 0x858) * 4) * 4 + 0x6E0)) + 8));
            if ((uint8_t)r257 != 0) goto L_007C7E25;
            r258 = invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(g_00EC2A34 + (field<uint32_t>(a0, 0x858) + field<uint32_t>(a0, 0x858) * 4) * 4 + 0x6E0)) + 0x2C));
            if ((uint8_t)r258 == 0) goto L_007C7E25;
            sub_008F0EE0(0);
        }
    }
    if (g_00EC2A34 != 0) {
        if (gmem<uint32_t>(g_00EC2A34 + (field<uint32_t>(a0, 0x85c) + field<uint32_t>(a0, 0x85c) * 4) * 4 + 0x6E0) == 0) goto L_007C7EBB;
        r260 = invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(g_00EC2A34 + (field<uint32_t>(a0, 0x85c) + field<uint32_t>(a0, 0x85c) * 4) * 4 + 0x6E0)) + 8));
        if ((uint8_t)r260 != 0) goto L_007C7EBB;
        if (gmem<uint32_t>(g_00EC2A34 + (field<uint32_t>(a0, 0x85c) + field<uint32_t>(a0, 0x85c) * 4) * 4 + 0x6E8) != 0x876500) goto L_007C7EBB;
        if (g_00EAF507 == (uint8_t)eax_unk) goto L_007C7EBB;
        if (gmem<uint32_t>(g_00EC2A34 + (field<uint32_t>(a0, 0x85c) + field<uint32_t>(a0, 0x85c) * 4) * 4 + 0x6E4) != g_00EAFA0C) goto L_007C7EBB;
        if (gmem<uint8_t>(g_00EC2A34 + (field<uint32_t>(a0, 0x85c) + field<uint32_t>(a0, 0x85c) * 4) * 4 + 0x6EC) != (uint8_t)eax_unk) goto L_007C7EBB;
        if (gmem<uint32_t>(g_00EC2A34 + (field<uint32_t>(a0, 0x85c) + field<uint32_t>(a0, 0x85c) * 4) * 4 + 0x6E0) == 0) goto L_007C7EBB;
        r261 = invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(g_00EC2A34 + (field<uint32_t>(a0, 0x85c) + field<uint32_t>(a0, 0x85c) * 4) * 4 + 0x6E0)) + 8));
        if ((uint8_t)r261 != 0) goto L_007C7EBB;
        r262 = invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(g_00EC2A34 + (field<uint32_t>(a0, 0x85c) + field<uint32_t>(a0, 0x85c) * 4) * 4 + 0x6E0)) + 0x2C));
        if ((uint8_t)r262 == 0) goto L_007C7EBB;
        sub_008F0EE0(0);
    }
    if (field<uint32_t>(a0, 0xb88) == 0) {
        sub_007BCA40(field<uint32_t>(a0, 0xb88));
        t265 = field<uint32_t>(a0, 0xb88);
        --g_00EAF02C;
        free(t265);
        field<uint32_t>(a0, 0xb88) = 0;
    }
    if (field<uint32_t>(a0, 0xb8c) != 0) {
        sub_007BCA40(field<uint32_t>(a0, 0xb8c));
        t268 = field<uint32_t>(a0, 0xb8c);
        --g_00EAF02C;
        free(t268);
        field<uint32_t>(a0, 0xb8c) = 0;
    }
    if (field<uint32_t>(a0, 0xb90) != 0) {
        sub_007BCA40(field<uint32_t>(a0, 0xb90));
        t271 = field<uint32_t>(a0, 0xb90);
        --g_00EAF02C;
        free(t271);
        field<uint32_t>(a0, 0xb90) = 0;
    }
    if (field<uint32_t>(a0, 0xb94) != 0) {
        sub_007BCA40(field<uint32_t>(a0, 0xb94));
        t274 = field<uint32_t>(a0, 0xb94);
        --g_00EAF02C;
        free(t274);
        field<uint32_t>(a0, 0xb94) = 0;
    }
    field<uint8_t>(ebp_unk, 0xfffffffc) = 4;
    if (field<uint32_t>(g_00EAD0B0, 0x4498) != 0) {
        _fp0 = 0.0;
        t276 = field<uint32_t>(g_00EAD0B0, 0x4498);
        field<uint32_t>(field<uint32_t>(g_00EAD0B0, 0x4498), 0x38c) = f2u(_fp0);
        field<uint32_t>(t276, 0x390) = f2u(_fp0);
        field<uint32_t>(t276, 0x394) = f2u(_fp0);
        field<uint32_t>(t276, 0x398) = f2u(_fp0);
    }
    field<uint8_t>(ebp_unk, 0xfffffffc) = (uint8_t)(ecx_unk & 0xFFFFFF00 | 3);
    field<uint32_t>(ebp_unk, 0xfffffff0) = a0 + 0x8C0;
    field<uint8_t>(ebp_unk, 0xfffffffc) = (uint8_t)(ecx_unk & 0xFFFFFF00 | 3);
    sub_008C69E3(ecx_unk & 0xFFFFFF00 | 3, a0 + 0x8C0 + 12, 0x38, 10, 0x625D90);
    field<uint8_t>(ebp_unk, 0xfffffffc) = 2;
    sub_00792B00(a0 + 0x780, a0 + 0x780);
    field<uint8_t>(ebp_unk, 0xfffffffc) = 1;
    sub_00791D00(a0 + 0x6CC);
    field<uint8_t>(ebp_unk, 0xfffffffc) = 0;
    sub_00791480(a0 + 0x604);
    field<uint32_t>(ebp_unk, 0xfffffffc) = 0xFFFFFFFF;
    t281 = field<uint32_t>(a0, 0x5c4);
    field<uint32_t>(a0, 0x5c4) = field<uint32_t>(a0, 0x5c4);
    field<uint32_t>(field<uint32_t>(a0, 0x5c4), 0x4) = field<uint32_t>(a0, 0x5c4);
    field<uint32_t>(a0, 0x5c8) = 0;
    if (t281 != field<uint32_t>(a0, 0x5c4)) {
        do {
            t284 = gmem<uint32_t>(eax_unk);
            --g_00EAF02C;
            free(eax_unk);
        } while (t284 != field<uint32_t>(a0, 0x5c4));
    }
    t286 = field<uint32_t>(a0, 0x5c4);
    --g_00EAF02C;
    r287 = free(t286, t286);
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return r287;
    L_007C7CF0:;
    L_007C7E25:;
    L_007C7E2A:;
    L_007C7EBB:;
}
// 0x007CB700 - clEggSlot__helper_007CB700
// symbol-map: class clEggSlot, likely, stdcall, 8 args
// helper used only by clEggSlot methods (1/1 named callers)
// @lift 007CB700
// @this ecx
// @branches 139
// @indirect 40
// @calls 007BD0A0, 007C8B10, 007C9360, 0068D410, 0068D510, 008F1BFA, 008F1C00, 005E3EB0, 007D3300, 0040F9C0, 007D4D00, 007921B0, 007CCE60, 00410280, 00418CD0, 0066ED70, 008C68A1
uint32_t sub_007CB700(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t687;
    uint32_t eax_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t __df__ = guest_undefined();
    uint32_t _n = guest_undefined();
    uint32_t esp_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t _cb = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t t697;
    uint32_t r700;
    uint32_t fpu_top = guest_undefined();
    uint32_t _ft0;
    uint32_t cpu_st = guest_undefined();
    uint32_t fpu_sw;
    uint32_t t703;
    uint32_t c = guest_undefined();
    uint32_t t705;
    uint32_t t711;
    uint32_t t710 = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t t714;
    uint32_t ecx_clobber = guest_undefined();
    uint32_t esp_after_call226 = guest_undefined();
    uint32_t t717;
    uint32_t t716 = guest_undefined();
    uint32_t t724;
    uint32_t ebp_unk = guest_undefined();
    uint32_t __pf__ = guest_undefined();
    uint32_t esp_after_call229 = guest_undefined();
    uint32_t esp_after_call230 = guest_undefined();
    uint32_t r732;
    uint32_t t735;
    uint32_t esp_after_call235 = guest_undefined();
    uint32_t t738;
    uint32_t t737 = guest_undefined();
    uint32_t t751;
    uint32_t t752 = guest_undefined();
    uint32_t t756;
    uint32_t t757 = guest_undefined();
    uint32_t t760;
    uint32_t t761 = guest_undefined();
    uint32_t t765;
    uint32_t t766 = guest_undefined();
    uint32_t t769 = guest_undefined();
    uint32_t t772;
    uint32_t t773 = guest_undefined();
    uint32_t t785;
    uint32_t t784 = guest_undefined();
    uint32_t t790;
    uint32_t t789 = guest_undefined();
    uint32_t t794;
    uint32_t t793 = guest_undefined();
    uint32_t t798;
    uint32_t t797 = guest_undefined();
    uint32_t t802;
    uint32_t t801 = guest_undefined();
    uint32_t t806;
    uint32_t t805 = guest_undefined();
    uint32_t t810;
    uint32_t t809 = guest_undefined();
    uint32_t t814;
    uint32_t t813 = guest_undefined();
    uint32_t t818;
    uint32_t t817 = guest_undefined();
    uint32_t t821;
    uint32_t _jt;
    uint32_t esp_after_call263 = guest_undefined();
    uint32_t t827;
    uint32_t t826;
    uint32_t t828;
    uint32_t t829;
    uint32_t t830;
    uint32_t t831;
    uint32_t t832;
    uint32_t esp_after_call265 = guest_undefined();
    uint32_t t837;
    uint32_t t835;
    uint32_t t838;
    uint32_t t839;
    uint32_t esp_after_call267 = guest_undefined();
    uint32_t t845;
    uint32_t t843;
    uint32_t t846;
    uint32_t t847;
    uint32_t edx_unk = guest_undefined();
    uint32_t t849;
    uint32_t t850;
    uint32_t t855;
    uint32_t t859;
    uint32_t t861 = guest_undefined();
    uint32_t esp_after_call269 = guest_undefined();
    uint32_t esp_after_call270 = guest_undefined();
    uint32_t t864 = guest_undefined();
    uint32_t t872;
    uint32_t t893;
    uint32_t esp_after_call278 = guest_undefined();
    uint32_t r894;
    uint32_t t903;
    double _fp0;
    double _fp1;
    double _fp2;
    double _fp3;
    double _fp4;
    double _fp5;
    double _fp6;
    double _fp7;
    double _fp8;
    double _fp9;
    int64_t _p;
    int32_t _d = guest_undefined();
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    (void)a1;
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 0xE4 + 0xE0) = g_00A57ABC ^ (frame - 4 & 0xFFFFFFF8) - 0xE4;
    if (field<uint32_t>(a0, 0xb88) != 0) {
        sub_007BD0A0();
    }
    if (field<uint32_t>(a0, 0xb8c) != 0) {
        sub_007BD0A0();
    }
    if (field<uint32_t>(a0, 0xb90) != 0) {
        sub_007BD0A0();
    }
    if (field<uint32_t>(a0, 0xb94) != 0) {
        sub_007BD0A0();
    }
    if (field<uint8_t>(a0, 0x8a5) == 0) {
        sub_007C8B10(a0);
    }
    sub_007C9360(a0);
    t687 = field<uint32_t>(a0, 0x4c0);
    field<uint8_t>(a0, 0x8be) = 0;
    if (t687 != 0) {
        if (field<uint8_t>(a0, 0x8a7) != 0) {
            if (field<uint32_t>(eax_unk, 0x108) == 0) {
                if (gmem<uint32_t>(eax_unk) == 0) {
                    invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0x6C), 0);
                }
            }
            _fp0 = field<uint32_t>(a0, 0x188);
            if (!__df__) {
                if (_n) {
                    if (esp_unk + 0x68 - esi_unk >= _cb && esi_unk - (esp_unk + 0x68) >= _cb) {
                        guest_memcpy(esp_unk + 0x68, esi_unk, _cb);
                    }
                    __l_loop692:;
                    if (_n) {
                        gmem<uint32_t>(esp_unk + 0x68 + _cb) = gmem<uint32_t>(esi_unk + _cb);
                        goto __l_loop692;
                    }
                }
            }
            __l_loop693:;
            if (0) {
                gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esi_unk);
                goto __l_loop693;
            }
            field<uint32_t>(esp_unk, 0x68) = f2u(_fp0);
            _fp1 = field<uint32_t>(a0, 0x188);
            field<uint32_t>(esp_unk, 0x7c) = f2u(_fp1);
            _fp2 = field<uint32_t>(a0, 0x188);
            field<uint32_t>(esp_unk, 0x90) = f2u(_fp2);
            _fp3 = field<uint32_t>(a0, 0x10);
            field<uint32_t>(esp_unk, 0x98) = f2u(_fp3);
            _fp4 = field<uint32_t>(a0, 0x14);
            field<uint32_t>(esp_unk, 0x9c) = f2u(_fp4);
            _fp5 = field<uint32_t>(a0, 0x18);
            field<uint32_t>(esp_unk, 0xa0) = f2u(_fp5);
            if (!__df__) {
                if (_n) {
                    if (field<uint32_t>(a0, 0x4c0) + 0x44 - (esp_unk + 0x68) >= _cb && esp_unk + 0x68 - (field<uint32_t>(a0, 0x4c0) + 0x44) >= _cb) {
                        t697 = field<uint32_t>(a0, 0x4c0) + 0x44;
                        guest_memcpy(field<uint32_t>(a0, 0x4c0) + 0x44, esp_unk + 0x68, _cb);
                    }
                    __l_loop698:;
                    if (_n) {
                        gmem<uint32_t>(t697 + _cb) = gmem<uint32_t>(esp_unk + 0x68 + _cb);
                        goto __l_loop698;
                    }
                }
            }
            __l_loop699:;
            if (0) {
                gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esi_unk);
                goto __l_loop699;
            }
            if (field<uint32_t>(field<uint32_t>(a0, 0x4c0), 0x12c) == 0) {
            }
            r700 = invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x4c0), 0x114) + ecx_unk * 4)) + 0x1C));
            if ((uint8_t)r700 != 0) goto L_007CB8BF;
            if (field<uint32_t>(field<uint32_t>(a0, 0x4c0), 0x12c) != 0) {
                _ft0 = fpu_top;
                _fp0 = gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x4c0), 0x114) + field<uint32_t>(field<uint32_t>(a0, 0x4c0), 0x124) * 4) + 0x1C);
                if (gmem<uint8_t>(gmem<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x4c0), 0x114) + field<uint32_t>(field<uint32_t>(a0, 0x4c0), 0x124) * 4) + 4) == 0) goto L_007CB966;
                _ft0 = _ft0 + 7 & 7;
                _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                _fp0 = gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x4c0), 0x114) + field<uint32_t>(field<uint32_t>(a0, 0x4c0), 0x124) * 4) + 0x20);
                fpu_sw = fcompare(_fp0, _fp1);
                if (((uint8_t)((gmem<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x4c0), 0x114) + field<uint32_t>(field<uint32_t>(a0, 0x4c0), 0x124) * 4) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 1) == 0) goto L_007CB976;
                L_007CB884:;
                L_007CB886:;
                if ((uint8_t)eax_unk != 0) {
                    if (field<uint8_t>(a0, 0x8b1) == 0) goto L_007CB8BF;
                    if (field<uint8_t>(a0, 0x8b0) != 0) goto L_007CB8BF;
                    _fp0 = g_00992668;
                    gmem<uint32_t>(esp_unk - 8 + 4) = f2u(_fp0);
                    _fp1 = g_00A177A0;
                    gmem<uint32_t>(esp_unk - 8) = f2u(_fp1);
                    sub_0068D410(8, 1, 0);
                }
                field<uint32_t>(esp_unk, 0x10) = 0x3E7;
                if ((int32_t)field<uint32_t>(a0, 0xb20) <= 0x3E7) goto L_007CB8DD;
                L_007CB8DD:;
                _p = 0x66666667 * gmem<uint32_t>(eax_unk);
                t703 = gmem<uint32_t>(eax_unk);
                field<uint32_t>(esp_unk, 0x1c) = gmem<uint32_t>(eax_unk);
                field<uint32_t>(esp_unk, 0x14) = t703 - ((c >> ((int32_t)c >> (_p >> 0x20))) + ((int32_t)c >> (_p >> 0x20)) + ((c >> ((int32_t)c >> (_p >> 0x20))) + ((int32_t)c >> (_p >> 0x20))) * 4 + ((c >> ((int32_t)c >> (_p >> 0x20))) + ((int32_t)c >> (_p >> 0x20)) + ((c >> ((int32_t)c >> (_p >> 0x20))) + ((int32_t)c >> (_p >> 0x20))) * 4));
                field<uint32_t>(esp_unk, 0x10) = 0;
                L_007CB910:;
                if ((int32_t)field<uint32_t>(esp_unk, 0x1c) < 0) goto L_007CB97D;
                if (field<uint32_t>(esp_unk, 0x14) != field<uint32_t>(esp_unk, 0x10)) goto L_007CB97D;
                if (field<uint32_t>(field<uint32_t>(a0, 0x4c0), 0x108) == 0) goto L_007CB99B;
            } else {
                _ft0 = fpu_top;
                _fp0 = gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x4c0), 0x114) + field<uint32_t>(field<uint32_t>(a0, 0x4c0), 0x128) * 4) + 0x1C);
                if (gmem<uint8_t>(gmem<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x4c0), 0x114) + field<uint32_t>(field<uint32_t>(a0, 0x4c0), 0x128) * 4) + 4) != 0) {
                    _ft0 = _ft0 + 7 & 7;
                    _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                    _fp0 = gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x4c0), 0x114) + field<uint32_t>(field<uint32_t>(a0, 0x4c0), 0x128) * 4) + 0x20);
                    fpu_sw = fcompare(_fp0, _fp1);
                    if (((uint8_t)((gmem<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x4c0), 0x114) + field<uint32_t>(field<uint32_t>(a0, 0x4c0), 0x128) * 4) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 1) != 0) goto L_007CB884;
                    goto L_007CB886;
                }
                _ft0 = _ft0 + 7 & 7;
                _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                _fp0 = field<uint32_t>(eax_unk, 0x24);
                fpu_sw = fcompare(_fp0, _fp1);
                if (parity8((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41)) goto L_007CB884;
                L_007CB976:;
                goto L_007CB886;
                L_007CB97D:;
                if (field<uint32_t>(field<uint32_t>(a0, 0x4c0), 0x108) == 0) goto L_007CB99B;
            }
            invoke(field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x4c0), 0x108), 0x7c), gmem<uint32_t>(edi_unk));
            L_007CB99B:;
            t705 = field<uint32_t>(esp_unk, 0x10) + 1;
            ++field<uint32_t>(esp_unk, 0x10);
            if ((int32_t)t705 < 10) goto L_007CB910;
            field<uint32_t>(esp_unk, 0x14) = _n % _d;
            do {
                if ((int32_t)field<uint32_t>(esp_unk, 0x1c) < 10) {
                    if (field<uint32_t>(esp_unk, 0x14) != edi_unk) goto L_007CB9F3;
                    if (field<uint32_t>(field<uint32_t>(a0, 0x4c0), 0x108) == 0) goto L_007CBA11;
                    invoke(field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x4c0), 0x108), 0x7c), gmem<uint32_t>(esi_unk), 1);
                } else {
                    if (field<uint32_t>(field<uint32_t>(a0, 0x4c0), 0x108) == 0) goto L_007CBA11;
                    invoke(field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x4c0), 0x108), 0x7c), gmem<uint32_t>(esi_unk), 0);
                }
            } while ((int32_t)(edi_unk + 1) < 10);
            _p = 0x51EB851F * field<uint32_t>(esp_unk, 0x1c);
            field<uint32_t>(esp_unk, 0x14) = _n % _d;
            do {
                if ((int32_t)field<uint32_t>(esp_unk, 0x1c) < 0x64) {
                    if (field<uint32_t>(esp_unk, 0x14) != edi_unk) goto L_007CBA6E;
                    if (field<uint32_t>(field<uint32_t>(a0, 0x4c0), 0x108) == 0) goto L_007CBA8C;
                    invoke(field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x4c0), 0x108), 0x7c), gmem<uint32_t>(esi_unk), 1);
                } else {
                    if (field<uint32_t>(field<uint32_t>(a0, 0x4c0), 0x108) == 0) goto L_007CBA8C;
                    invoke(field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x4c0), 0x108), 0x7c), gmem<uint32_t>(esi_unk), 0);
                }
            } while (edi_unk + 1 < 10);
            _fp0 = field<uint32_t>(a0, 0xb24);
            t711 = field<uint32_t>(field<uint32_t>(a0, 0x4c0), 0x108);
            gmem<uint32_t>(esp_unk - 8 + 4) = f2u(_fp0);
            _fp1 = 0.0;
            gmem<uint32_t>(esp_unk - 8) = f2u(_fp1);
            invoke(t710, 3);
        }
        _fp0 = 1.0;
        t714 = field<uint32_t>(a0, 0x4c0);
        gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp0);
        sub_0068D510(t714, t714, ecx_clobber);
        _fp0 = 1.0;
        t717 = field<uint32_t>(a0, 0x4c0);
        gmem<uint32_t>(esp_after_call226 + -4) = f2u(_fp0);
        invoke(t716, field<uint32_t>(a0, 0x4c0));
    }
    if (field<uint32_t>(a0, 0x554) == 0) goto L_007CBD9C;
    if (field<uint8_t>(a0, 0x8a8) == 0) goto L_007CBD77;
    if (field<uint32_t>(a0, 0x4c4) >= 0) {
        if (field<uint32_t>(field<uint32_t>(a0, 0x4c0), 0x108) == 0) {
            if (field<uint32_t>(field<uint32_t>(a0, 0x4c0), 0x108) == 0) {
                invoke(field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x4c0), 0x108), 0x6c), field<uint32_t>(a0, 0x4c4));
            }
        }
        if (!__df__) {
            if (_n) {
                if (field<uint32_t>(a0, 0x554) + 0x44 - esi_unk >= _cb && esi_unk - (field<uint32_t>(a0, 0x554) + 0x44) >= _cb) {
                    t724 = field<uint32_t>(a0, 0x554) + 0x44;
                    guest_memcpy(field<uint32_t>(a0, 0x554) + 0x44, esi_unk, _cb);
                }
                __l_loop725:;
                if (_n) {
                    gmem<uint32_t>(t724 + _cb) = gmem<uint32_t>(esi_unk + _cb);
                    goto __l_loop725;
                }
            }
        }
        __l_loop726:;
        if (0) {
            gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esi_unk);
            goto __l_loop726;
        }
    }
    if (field<uint32_t>(a0, 0x55c) >= 0) {
        _fp0 = field<uint32_t>(ebp_unk, 0xc);
        _fp0 = _fp0 + _fp0;
        _fp0 = _fp0 + field<uint32_t>(a0, 0xb40);
        field<uint32_t>(esp_unk, 0x14) = f2u(_fp0);
        _fp1 = field<uint32_t>(esp_unk, 0x14);
        field<uint32_t>(a0, 0xb40) = f2u(_fp1);
        _fp2 = g_00A178F0;
        fpu_sw = fcompare(_fp2, _fp1);
        if (__pf__) {
            _ft0 = _ft0 + 6 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
            _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp0 = _fp0 - _fp1;
            field<uint32_t>(a0, 0xb40) = f2u(_fp0);
        } else {
            _ft0 = _ft0 + 6 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp1 = _fp0;
        }
        _ft0 = _ft0 + 2 & 7;
        _fp0 = 0.0;
        field<uint32_t>(esp_unk, 0xe0) = f2u(_fp0);
        field<uint32_t>(esp_unk, 0xdc) = f2u(_fp0);
        field<uint32_t>(esp_unk, 0xd8) = f2u(_fp0);
        field<uint32_t>(esp_unk, 0xd4) = f2u(_fp0);
        field<uint32_t>(esp_unk, 0xcc) = f2u(_fp0);
        field<uint32_t>(esp_unk, 0xc8) = f2u(_fp0);
        field<uint32_t>(esp_unk, 0xc4) = f2u(_fp0);
        field<uint32_t>(esp_unk, 0xc0) = f2u(_fp0);
        field<uint32_t>(esp_unk, 0xb8) = f2u(_fp0);
        field<uint32_t>(esp_unk, 0xb4) = f2u(_fp0);
        field<uint32_t>(esp_unk, 0xb0) = f2u(_fp0);
        field<uint32_t>(esp_unk, 0xac) = f2u(_fp0);
        _fp1 = 1.0;
        field<uint32_t>(esp_unk, 0xe4) = f2u(_fp1);
        field<uint32_t>(esp_unk, 0xd0) = f2u(_fp1);
        field<uint32_t>(esp_unk, 0xbc) = f2u(_fp1);
        field<uint32_t>(esp_unk, 0xa8) = f2u(_fp1);
        _fp2 = field<uint32_t>(a0, 0xb40);
        _fp2 = _fp2 * g_00A17908;
        field<uint32_t>(esp_unk, 0x10) = f2u(_fp2);
        _fp3 = field<uint32_t>(esp_unk, 0x10);
        sub_008F1BFA();
        _ft0 = _ft0 + 7 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        gmem<uint32_t>(esp_after_call229 + 0x14) = f2u(_fp0);
        _fp1 = gmem<uint32_t>(esp_after_call229 + 0x14);
        gmem<uint32_t>(esp_after_call229 + 0x1C) = f2u(_fp1);
        _fp2 = gmem<uint32_t>(esp_after_call229 + 0x10);
        sub_008F1C00();
        _ft0 = _ft0 + 7 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        gmem<uint32_t>(esp_after_call230 + 0x14) = f2u(_fp0);
        _fp1 = gmem<uint32_t>(esp_after_call230 + 0x14);
        gmem<uint32_t>(esp_after_call230 + 0x14) = f2u(_fp1);
        _fp2 = 0.0;
        gmem<uint32_t>(esp_after_call230 + 0xA0) = f2u(_fp2);
        gmem<uint32_t>(esp_after_call230 + 0x9C) = f2u(_fp2);
        gmem<uint32_t>(esp_after_call230 + 0x98) = f2u(_fp2);
        gmem<uint32_t>(esp_after_call230 + 0x94) = f2u(_fp2);
        gmem<uint32_t>(esp_after_call230 + 0x8C) = f2u(_fp2);
        gmem<uint32_t>(esp_after_call230 + 0x88) = f2u(_fp2);
        gmem<uint32_t>(esp_after_call230 + 0x84) = f2u(_fp2);
        gmem<uint32_t>(esp_after_call230 + 0x80) = f2u(_fp2);
        gmem<uint32_t>(esp_after_call230 + 0x74) = f2u(_fp2);
        gmem<uint32_t>(esp_after_call230 + 0x70) = f2u(_fp2);
        _fp3 = 1.0;
        gmem<uint32_t>(esp_after_call230 + 0xA4) = f2u(_fp3);
        gmem<uint32_t>(esp_after_call230 + 0x90) = f2u(_fp3);
        _fp4 = gmem<uint32_t>(esp_after_call230 + 0x14);
        gmem<uint32_t>(esp_after_call230 + 0x68) = f2u(_fp4);
        _fp5 = gmem<uint32_t>(esp_after_call230 + 0x1C);
        gmem<uint32_t>(esp_after_call230 + 0x6C) = f2u(_fp5);
        _fp5 = -_fp5;
        gmem<uint32_t>(esp_after_call230 + 0x78) = f2u(_fp5);
        gmem<uint32_t>(esp_after_call230 + 0x7C) = f2u(_fp4);
        sub_005E3EB0(esp_after_call230 + 0x68);
        if (field<uint32_t>(field<uint32_t>(a0, 0x554), 0x108) == 0) goto L_007CBCD5;
        invoke(field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x554), 0x108), 0x80), esi_unk, esp_unk + 0xA8);
    }
    if (field<uint32_t>(field<uint32_t>(a0, 0x554), 0x12c) == 0) {
    }
    r732 = invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x554), 0x114) + ecx_unk * 4)) + 0x1C));
    if ((uint8_t)r732 != 0) goto L_007CBD77;
    if (field<uint32_t>(field<uint32_t>(a0, 0x554), 0x12c) != 0) {
        _fp0 = gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x554), 0x114) + field<uint32_t>(field<uint32_t>(a0, 0x554), 0x124) * 4) + 0x1C);
        if (gmem<uint8_t>(gmem<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x554), 0x114) + field<uint32_t>(field<uint32_t>(a0, 0x554), 0x124) * 4) + 4) == 0) goto L_007CBDF7;
        _ft0 = _ft0 + 7 & 7;
        _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _fp0 = gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x554), 0x114) + field<uint32_t>(field<uint32_t>(a0, 0x554), 0x124) * 4) + 0x20);
        fpu_sw = fcompare(_fp0, _fp1);
        if (((uint8_t)((gmem<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x554), 0x114) + field<uint32_t>(field<uint32_t>(a0, 0x554), 0x124) * 4) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 1) == 0) goto L_007CBE07;
        L_007CBD45:;
        L_007CBD47:;
        if ((uint8_t)eax_unk != 0) {
            if (field<uint8_t>(a0, 0x8b2) == 0) goto L_007CBD77;
            _fp0 = g_00992668;
            gmem<uint32_t>(esp_unk - 8 + 4) = f2u(_fp0);
            _fp1 = g_00A177A0;
            gmem<uint32_t>(esp_unk - 8) = f2u(_fp1);
            sub_0068D410(8, 1, 0);
        }
        _fp0 = 1.0;
        t735 = field<uint32_t>(a0, 0x554);
        gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp0);
        sub_0068D510(t735, t735, ecx_unk);
        _fp0 = 1.0;
        t738 = field<uint32_t>(a0, 0x554);
        gmem<uint32_t>(esp_after_call235 + -4) = f2u(_fp0);
        invoke(t737, field<uint32_t>(a0, 0x554));
        L_007CBD9C:;
        if (field<uint32_t>(a0, 0x560) == 0) goto L_007CBEF1;
        if (field<uint8_t>(a0, 0x8a9) == 0) goto L_007CBEA4;
        if (field<uint32_t>(a0, 0x560) == 0) goto L_007CBE0E;
        invoke(field<uint32_t>(field<uint32_t>(a0, 0x560), 0x6c), 0);
    } else {
        _fp0 = gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x554), 0x114) + field<uint32_t>(field<uint32_t>(a0, 0x554), 0x128) * 4) + 0x1C);
        if (gmem<uint8_t>(gmem<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x554), 0x114) + field<uint32_t>(field<uint32_t>(a0, 0x554), 0x128) * 4) + 4) != 0) {
            _ft0 = _ft0 + 7 & 7;
            _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp0 = gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x554), 0x114) + field<uint32_t>(field<uint32_t>(a0, 0x554), 0x128) * 4) + 0x20);
            fpu_sw = fcompare(_fp0, _fp1);
            if (((uint8_t)((gmem<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x554), 0x114) + field<uint32_t>(field<uint32_t>(a0, 0x554), 0x128) * 4) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 1) != 0) goto L_007CBD45;
            goto L_007CBD47;
        }
        _ft0 = _ft0 + 7 & 7;
        _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _fp0 = field<uint32_t>(eax_unk, 0x24);
        fpu_sw = fcompare(_fp0, _fp1);
        if (parity8((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41)) goto L_007CBD45;
        L_007CBE07:;
        goto L_007CBD47;
        L_007CBE0E:;
    }
    _fp0 = field<uint32_t>(a0, 0x18c);
    if (!__df__) {
        if (_n) {
            if (esp_unk + 0x68 - eax_unk >= _cb && eax_unk - (esp_unk + 0x68) >= _cb) {
                guest_memcpy(esp_unk + 0x68, eax_unk, _cb);
            }
            __l_loop745:;
            if (_n) {
                gmem<uint32_t>(esp_unk + 0x68 + _cb) = gmem<uint32_t>(eax_unk + _cb);
                goto __l_loop745;
            }
        }
    }
    __l_loop746:;
    if (0) {
        gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esi_unk);
        goto __l_loop746;
    }
    field<uint32_t>(esp_unk, 0x68) = f2u(_fp0);
    _fp1 = field<uint32_t>(a0, 0x18c);
    field<uint32_t>(esp_unk, 0x7c) = f2u(_fp1);
    _fp2 = field<uint32_t>(a0, 0x18c);
    field<uint32_t>(esp_unk, 0x90) = f2u(_fp2);
    _fp3 = field<uint32_t>(a0, 0x1c);
    field<uint32_t>(esp_unk, 0x98) = f2u(_fp3);
    _fp4 = field<uint32_t>(a0, 0x20);
    field<uint32_t>(esp_unk, 0x9c) = f2u(_fp4);
    _fp5 = field<uint32_t>(a0, 0x24);
    field<uint32_t>(esp_unk, 0xa0) = f2u(_fp5);
    if (field<uint32_t>(a0, 0x560) != 0) {
        invoke(field<uint32_t>(field<uint32_t>(a0, 0x560), 0xe8), esp_unk + 0x68);
    }
    if (field<uint32_t>(field<uint32_t>(a0, 0x560), 0x4) != 0) {
        invoke(field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x560), 0x4), 0xe8), esp_unk + 0x68);
    }
    if (field<uint32_t>(field<uint32_t>(a0, 0x560), 0x8) != 0) {
        invoke(field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x560), 0x8), 0x5c), esp_unk + 0x68);
    }
    if (field<uint8_t>(field<uint32_t>(a0, 0x560), 0x19) != 0) {
        if (field<uint32_t>(field<uint32_t>(a0, 0x560), 0x8) == 0) goto L_007CBEC8;
        _fp0 = 1.0;
        t751 = field<uint32_t>(field<uint32_t>(a0, 0x560), 0x8);
        gmem<uint32_t>(esp_after_call0 + -8) = f2u(_fp0);
        invoke(t752, field<uint32_t>(field<uint32_t>(a0, 0x560), 0x8), 0);
    }
    if (gmem<uint32_t>(esi_unk) != 0) {
        _fp0 = 1.0;
        t756 = gmem<uint32_t>(esi_unk);
        gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp0);
        invoke(t757, gmem<uint32_t>(esi_unk));
    }
    if (field<uint32_t>(esi_unk, 0x4) != 0) {
        _fp0 = 1.0;
        t760 = field<uint32_t>(esi_unk, 0x4);
        gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp0);
        invoke(t761, field<uint32_t>(esi_unk, 0x4));
    }
    if (field<uint32_t>(a0, 0x568) != 0) {
        _fp0 = field<uint32_t>(a0, 0x140);
        g_00A7537C = f2u(_fp0);
        _fp1 = field<uint32_t>(a0, 0x17c);
        g_00EAF004 = f2u(_fp1);
        _fp2 = field<uint32_t>(a0, 0x1d4);
        g_00EAF008 = f2u(_fp2);
        _fp3 = field<uint32_t>(a0, 0x180);
        g_00EAF00C = f2u(_fp3);
        _fp4 = field<uint32_t>(a0, 0x184);
        g_00EAF010 = f2u(_fp4);
        if (field<uint8_t>(field<uint32_t>(a0, 0x568), 0x19) != 0) {
            if (field<uint32_t>(esi_unk, 0x8) == 0) goto L_007CBF59;
            _fp0 = 0.0;
            t765 = field<uint32_t>(esi_unk, 0x8);
            gmem<uint32_t>(esp_after_call0 + -8) = f2u(_fp0);
            invoke(t766, field<uint32_t>(esi_unk, 0x8), 0);
        }
        if (gmem<uint32_t>(esi_unk) != 0) {
            _fp0 = 0.0;
            gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp0);
            invoke(t769, ecx_unk);
        }
        if (field<uint32_t>(esi_unk, 0x4) == 0) goto L_007CBF82;
        _fp0 = 0.0;
        t772 = field<uint32_t>(esi_unk, 0x4);
        gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp0);
        invoke(t773, field<uint32_t>(esi_unk, 0x4));
    }
    if (field<uint32_t>(a0, 0x5bc) != 0) {
        if (field<uint8_t>(a0, 0x8ab) != 0) {
            if ((int32_t)field<uint32_t>(a0, 0x564) < 0) goto L_007CC051;
            if (field<uint32_t>(a0, 0x5bc) == 0) {
                invoke(field<uint32_t>(field<uint32_t>(a0, 0x5bc), 0x6c), 0);
            }
            _fp0 = field<uint32_t>(a0, 0x194);
            if (!__df__) {
                if (_n) {
                    if (esp_unk + 0x68 - eax_unk >= _cb && eax_unk - (esp_unk + 0x68) >= _cb) {
                        guest_memcpy(esp_unk + 0x68, eax_unk, _cb);
                    }
                    __l_loop779:;
                    if (_n) {
                        gmem<uint32_t>(esp_unk + 0x68 + _cb) = gmem<uint32_t>(eax_unk + _cb);
                        goto __l_loop779;
                    }
                }
            }
            __l_loop780:;
            if (0) {
                gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esi_unk);
                goto __l_loop780;
            }
            field<uint32_t>(esp_unk, 0x68) = f2u(_fp0);
            _fp1 = field<uint32_t>(a0, 0x194);
            field<uint32_t>(esp_unk, 0x7c) = f2u(_fp1);
            _fp2 = field<uint32_t>(a0, 0x194);
            field<uint32_t>(esp_unk, 0x90) = f2u(_fp2);
            _fp3 = field<uint32_t>(a0, 0x34);
            field<uint32_t>(esp_unk, 0x98) = f2u(_fp3);
            _fp4 = field<uint32_t>(a0, 0x38);
            field<uint32_t>(esp_unk, 0x9c) = f2u(_fp4);
            _fp5 = field<uint32_t>(a0, 0x3c);
            field<uint32_t>(esp_unk, 0xa0) = f2u(_fp5);
            if (field<uint32_t>(a0, 0x5bc) != 0) {
                invoke(field<uint32_t>(field<uint32_t>(a0, 0x5bc), 0xe8), esp_unk + 0x68);
            }
            if (field<uint32_t>(field<uint32_t>(a0, 0x5bc), 0x4) != 0) {
                invoke(field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x5bc), 0x4), 0xe8), esp_unk + 0x68);
            }
            if (field<uint32_t>(field<uint32_t>(a0, 0x5bc), 0x8) == 0) goto L_007CC051;
            invoke(field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x5bc), 0x8), 0x5c), esp_unk + 0x68);
        }
        if (field<uint8_t>(field<uint32_t>(a0, 0x5bc), 0x19) != 0) {
            if (field<uint32_t>(field<uint32_t>(a0, 0x5bc), 0x8) == 0) goto L_007CC075;
            _fp0 = 0.0;
            t785 = field<uint32_t>(field<uint32_t>(a0, 0x5bc), 0x8);
            gmem<uint32_t>(esp_after_call0 + -8) = f2u(_fp0);
            invoke(t784, field<uint32_t>(field<uint32_t>(a0, 0x5bc), 0x8), 0);
        }
        if (gmem<uint32_t>(esi_unk) != 0) {
            _fp0 = 0.0;
            t790 = gmem<uint32_t>(esi_unk);
            gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp0);
            invoke(t789, gmem<uint32_t>(esi_unk));
        }
        if (field<uint32_t>(esi_unk, 0x4) == 0) goto L_007CC09E;
        _fp0 = 0.0;
        t794 = field<uint32_t>(esi_unk, 0x4);
        gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp0);
        invoke(t793, field<uint32_t>(esi_unk, 0x4));
    }
    field<uint32_t>(esp_unk, 0x10) = 0;
    if ((int32_t)field<uint32_t>(a0, 0xb34) > 0) {
        do {
            if (field<uint32_t>(edi_unk, 0xffffffd8) != 0) {
                if (field<uint8_t>(esi_unk, 0x19) != 0) {
                    if (field<uint32_t>(esi_unk, 0x8) == 0) goto L_007CC0DF;
                    _fp0 = field<uint32_t>(ebp_unk, 0xc);
                    t798 = field<uint32_t>(esi_unk, 0x8);
                    gmem<uint32_t>(esp_after_call0 + -8) = f2u(_fp0);
                    invoke(t797, field<uint32_t>(esi_unk, 0x8), 0);
                }
                if (gmem<uint32_t>(esi_unk) != 0) {
                    _fp0 = field<uint32_t>(ebp_unk, 0xc);
                    t802 = gmem<uint32_t>(esi_unk);
                    gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp0);
                    invoke(t801, gmem<uint32_t>(esi_unk));
                }
                if (field<uint32_t>(esi_unk, 0x4) == 0) goto L_007CC10A;
                _fp0 = field<uint32_t>(ebp_unk, 0xc);
                t806 = field<uint32_t>(esi_unk, 0x4);
                gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp0);
                invoke(t805, field<uint32_t>(esi_unk, 0x4));
            }
            if (gmem<uint32_t>(edi_unk) != 0) {
                if (field<uint8_t>(esi_unk, 0x19) != 0) {
                    if (field<uint32_t>(esi_unk, 0x8) == 0) goto L_007CC12F;
                    _fp0 = field<uint32_t>(ebp_unk, 0xc);
                    t810 = field<uint32_t>(esi_unk, 0x8);
                    gmem<uint32_t>(esp_after_call0 + -8) = f2u(_fp0);
                    invoke(t809, field<uint32_t>(esi_unk, 0x8), 0);
                }
                if (gmem<uint32_t>(esi_unk) != 0) {
                    _fp0 = field<uint32_t>(ebp_unk, 0xc);
                    t814 = gmem<uint32_t>(esi_unk);
                    gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp0);
                    invoke(t813, gmem<uint32_t>(esi_unk));
                }
                if (field<uint32_t>(esi_unk, 0x4) == 0) goto L_007CC15A;
                _fp0 = field<uint32_t>(ebp_unk, 0xc);
                t818 = field<uint32_t>(esi_unk, 0x4);
                gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp0);
                invoke(t817, field<uint32_t>(esi_unk, 0x4));
            }
            t821 = field<uint32_t>(esp_unk, 0x10) + 1;
            ++field<uint32_t>(esp_unk, 0x10);
        } while (t821 < field<uint32_t>(a0, 0xb34));
    }
    field<uint32_t>(esp_unk, 0x10) = 0;
    if ((int32_t)field<uint32_t>(a0, 0xb34) > 0) {
        do {
            if (gmem<uint32_t>(edi_unk) != 0) {
                _fp0 = field<uint32_t>(ebp_unk, 0xc);
                gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp0);
                sub_007D3300(eax_unk, ecx_unk);
                if (field<uint32_t>(esi_unk, 0xfffffff0) > 5) goto L_007CC348;
                _jt = gmem<uint32_t>(eax_unk * 4 + 0x7CC768);
                if (_jt == 0x7CC1BD) goto L_007CC1BD;
                if (_jt == 0x7CC25E) {
                    if (_jt == 0x7CC2C0) goto L_007CC2C0;
    return invoke(_jt, a0);
                    L_007CC1BD:;
                    sub_0040F9C0(esi_unk, a0 + 0x198);
                    sub_0040F9C0(esi_unk + 12, a0 + 0x1E0);
                    _fp0 = field<uint32_t>(esi_unk, 0x18);
                    _fp0 = _fp0 * field<uint32_t>(a0, 0x1a8);
                    t826 = gmem<uint32_t>(edi_unk);
                    t827 = gmem<uint32_t>(esp_after_call263 + 0x38);
                    t828 = gmem<uint32_t>(esp_after_call263 + 0x3C);
                    gmem<uint32_t>(esp_after_call263 + 0x14) = f2u(_fp0);
                    _fp1 = field<uint32_t>(a0, 0x1d8);
                    gmem<uint32_t>(esp_after_call263 + 0x1C) = f2u(_fp1);
                    _fp2 = field<uint32_t>(a0, 0x1dc);
                    field<uint32_t>(t826, 0x374) = t827;
                    t829 = gmem<uint32_t>(esp_after_call263 + 0x40);
                    gmem<uint32_t>(esp_after_call263 + 0x18) = f2u(_fp2);
                    _fp3 = gmem<uint32_t>(esp_after_call263 + 0x14);
                    field<uint32_t>(t826, 0x378) = t828;
                    t830 = gmem<uint32_t>(esp_after_call263 + 0x20);
                    field<uint32_t>(t826, 0x37c) = t829;
                    t831 = gmem<uint32_t>(esp_after_call263 + 0x24);
                    field<uint32_t>(t826, 0x380) = t830;
                    t832 = gmem<uint32_t>(esp_after_call263 + 0x28);
                    field<uint32_t>(t826, 0x384) = t831;
                    field<uint32_t>(t826, 0x388) = t832;
                    field<uint32_t>(t826, 0x38c) = f2u(_fp3);
                    _fp4 = gmem<uint32_t>(esp_after_call263 + 0x1C);
                    field<uint32_t>(t826, 0x390) = f2u(_fp4);
                    _fp5 = gmem<uint32_t>(esp_after_call263 + 0x18);
                } else {
                    sub_0040F9C0(esi_unk, a0 + 0x1AC);
                    sub_0040F9C0(esi_unk + 12, a0 + 0x1EC);
                    _fp0 = field<uint32_t>(esi_unk, 0x18);
                    _fp0 = _fp0 * field<uint32_t>(a0, 0x1bc);
                    t835 = gmem<uint32_t>(edi_unk);
                    t837 = gmem<uint32_t>(esp_after_call265 + 0x60);
                    gmem<uint32_t>(gmem<uint32_t>(edi_unk) + 0x374) = gmem<uint32_t>(esp_after_call265 + 0x5C);
                    t838 = gmem<uint32_t>(esp_after_call265 + 0x64);
                    field<uint32_t>(t835, 0x378) = t837;
                    t839 = gmem<uint32_t>(esp_after_call265 + 0x50);
                    field<uint32_t>(t835, 0x37c) = t838;
                    field<uint32_t>(t835, 0x380) = t839;
                    goto L_007CC320;
                    L_007CC2C0:;
                    sub_0040F9C0(esi_unk, a0 + 0x1C0);
                    sub_0040F9C0(esi_unk + 12, a0 + 0x1F8);
                    _fp0 = field<uint32_t>(esi_unk, 0x18);
                    _fp0 = _fp0 * field<uint32_t>(a0, 0x1d0);
                    t843 = gmem<uint32_t>(edi_unk);
                    t845 = gmem<uint32_t>(esp_after_call267 + 0x30);
                    gmem<uint32_t>(gmem<uint32_t>(edi_unk) + 0x374) = gmem<uint32_t>(esp_after_call267 + 0x2C);
                    t846 = gmem<uint32_t>(esp_after_call267 + 0x34);
                    field<uint32_t>(t843, 0x378) = t845;
                    t847 = gmem<uint32_t>(esp_after_call267 + 0x44);
                    field<uint32_t>(t843, 0x37c) = t846;
                    field<uint32_t>(t843, 0x380) = t847;
                    L_007CC320:;
                    _ft0 = _ft0 + 7 & 7;
                    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                    field<uint32_t>(esp_unk, 0x18) = f2u(_fp0);
                    field<uint32_t>(eax_unk, 0x384) = ecx_unk;
                    _fp1 = field<uint32_t>(esp_unk, 0x18);
                    field<uint32_t>(eax_unk, 0x388) = edx_unk;
                    field<uint32_t>(eax_unk, 0x38c) = f2u(_fp1);
                    _fp2 = 1.0;
                    field<uint32_t>(eax_unk, 0x390) = f2u(_fp2);
                }
                _ft0 = _ft0 + 7 & 7;
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                field<uint32_t>(eax_unk, 0x394) = f2u(_fp0);
            }
            t849 = field<uint32_t>(esp_unk, 0x10) + 1;
            ++field<uint32_t>(esp_unk, 0x10);
        } while ((int32_t)t849 < (int32_t)field<uint32_t>(a0, 0xb34));
    }
    if (field<uint32_t>(a0, 0x5d8) != 0) {
        _fp0 = field<uint32_t>(a0, 0x148);
        t850 = field<uint32_t>(a0, 0x5d8);
        field<uint32_t>(esp_unk, 0x18) = f2u(_fp0);
        _fp1 = field<uint32_t>(a0, 0x14c);
        field<uint32_t>(esp_unk, 0x14) = f2u(_fp1);
        _fp2 = field<uint32_t>(a0, 0x150);
        field<uint32_t>(esp_unk, 0x10) = f2u(_fp2);
        _fp3 = field<uint32_t>(a0, 0x154);
        field<uint32_t>(esp_unk, 0x1c) = f2u(_fp3);
        _fp4 = field<uint32_t>(a0, 0x144);
        field<uint32_t>(t850, 0xe4) = f2u(_fp4);
        _fp5 = field<uint32_t>(esp_unk, 0x18);
        field<uint32_t>(t850, 0xe8) = f2u(_fp5);
        _fp6 = field<uint32_t>(esp_unk, 0x14);
        field<uint32_t>(t850, 0xec) = f2u(_fp6);
        _fp7 = field<uint32_t>(esp_unk, 0x10);
        field<uint32_t>(t850, 0xf0) = f2u(_fp7);
        _fp8 = field<uint32_t>(esp_unk, 0x1c);
        field<uint32_t>(t850, 0xf4) = f2u(_fp8);
        _fp9 = field<uint32_t>(ebp_unk, 0xc);
        field<uint32_t>(t850, 0xf8) = field<uint32_t>(a0, 0x158);
        field<uint32_t>(t850, 0xfc) = field<uint32_t>(a0, 0x15c);
        field<uint32_t>(t850, 0x100) = field<uint32_t>(a0, 0x160);
        field<uint32_t>(t850, 0x104) = field<uint32_t>(a0, 0x164);
        t855 = field<uint32_t>(a0, 0x168);
        field<uint32_t>(t850, 0x108) = field<uint32_t>(a0, 0x168);
        field<uint32_t>(t850, 0x10c) = field<uint32_t>(a0, 0x16c);
        gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp9);
        sub_007D4D00(t855, field<uint32_t>(a0, 0x5d8), t855);
    }
    if (field<uint8_t>(a0, 0xb68) != 1) {
        field<uint8_t>(a0, 0x850) = (uint8_t)(ecx_unk & 0xFFFFFF00 | field<uint8_t>(a0, 0x6d8) & 0xFF);
    } else {
        field<uint8_t>(a0, 0x850) = 1;
    }
    _fp0 = field<uint32_t>(ebp_unk, 0xc);
    t859 = eax_unk & 0xFFFFFF00 | field<uint8_t>(a0, 0x8ba) & 0xFF;
    field<uint8_t>(a0, 0x84f) = (uint8_t)(eax_unk & 0xFFFFFF00 | field<uint8_t>(a0, 0x8ba) & 0xFF);
    field<uint8_t>(a0, 0x77c) = (uint8_t)t859;
    gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp0);
    invoke(t861, a0 + 0x604);
    _fp0 = field<uint32_t>(ebp_unk, 0xc);
    gmem<uint32_t>(esp_after_call269 + -4) = f2u(_fp0);
    sub_007921B0(ecx_clobber);
    _fp0 = field<uint32_t>(ebp_unk, 0xc);
    gmem<uint32_t>(esp_after_call270 + -4) = f2u(_fp0);
    invoke(t864, a0 + 0x780);
    sub_007CCE60();
    if (field<uint32_t>(a0, 0x854) == 0x13) {
        if (field<uint32_t>(a0, 0x854) == 0x14) goto L_007CC51F;
        field<uint8_t>(field<uint32_t>(a0, 0xb88), 0x3d4) = 1;
        field<uint8_t>(field<uint32_t>(a0, 0xb8c), 0x3d4) = 0;
        L_007CC4CB:;
        field<uint8_t>(field<uint32_t>(a0, 0xb90), 0x3d4) = 0;
        t872 = field<uint32_t>(a0, 0xb94);
        field<uint8_t>(field<uint32_t>(a0, 0xb94), 0x3d4) = 0;
        sub_00410280(t872, 0);
        sub_00410280(1);
        sub_00410280(2);
    } else {
        if (gmem<uint32_t>(a0 + (field<uint32_t>(a0, 0xb64) * 8 - field<uint32_t>(a0, 0xb64)) * 8 + 0x8CC) == 3) goto L_007CC59F;
        if (gmem<uint32_t>(a0 + (field<uint32_t>(a0, 0xb64) * 8 - field<uint32_t>(a0, 0xb64)) * 8 + 0x8CC) == 4) goto L_007CC59F;
        if (gmem<uint32_t>(a0 + (field<uint32_t>(a0, 0xb64) * 8 - field<uint32_t>(a0, 0xb64)) * 8 + 0x8CC) != 5) {
            field<uint8_t>(field<uint32_t>(a0, 0xb88), 0x3d4) = 0;
            field<uint8_t>(field<uint32_t>(a0, 0xb8c), 0x3d4) = 0;
            field<uint8_t>(field<uint32_t>(a0, 0xb90), 0x3d4) = 1;
            field<uint8_t>(field<uint32_t>(a0, 0xb94), 0x3d4) = 0;
        } else {
            field<uint8_t>(field<uint32_t>(a0, 0xb88), 0x3d4) = 0;
            field<uint8_t>(field<uint32_t>(a0, 0xb8c), 0x3d4) = 1;
            goto L_007CC4CB;
            L_007CC59F:;
            field<uint8_t>(field<uint32_t>(a0, 0xb88), 0x3d4) = 0;
            field<uint8_t>(field<uint32_t>(a0, 0xb8c), 0x3d4) = 0;
            field<uint8_t>(field<uint32_t>(a0, 0xb90), 0x3d4) = 0;
            field<uint8_t>(field<uint32_t>(a0, 0xb94), 0x3d4) = 1;
        }
    }
    sub_00410280();
    if (field<uint32_t>(a0, 0x854) != 0x13) {
        if (field<uint32_t>(a0, 0x854) != 0x14) goto L_007CC5FA;
    }
    L_007CC5FA:;
    invoke(field<uint32_t>(field<uint32_t>(g_00EAD0B0, 0x447c), 0x30));
    field<uint32_t>(field<uint32_t>(g_00EAD0B0, 0x447c), 0x1061c) = 0;
    t893 = field<uint32_t>(g_00EAD0B0, 0x4478);
    field<uint8_t>(g_00EAD0B0, 0x5e61) = 1;
    r894 = sub_00418CD0(t893);
    _fp0 = field<uint32_t>(g_00EAD0B0, 0x5efc);
    gmem<uint32_t>(esp_after_call278 + 0x18) = f2u(_fp0);
    _fp1 = g_0094677C;
    _fp2 = gmem<uint32_t>(esp_after_call278 + 0x18);
    fpu_sw = fcompare(_fp2, _fp1);
    if (((uint8_t)((r894 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
        _ft0 = _ft0 + 6 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
        field<uint32_t>(esp_unk, 0x10) = f2u(_fp1);
        _fp2 = 0.0;
    } else {
        _ft0 = _ft0 + 6 & 7;
        _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _fp0 = 0.0;
        fpu_sw = fcompare(_fp0, _fp1);
        if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
            _ft0 = _ft0 + 7 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp1 = _fp0;
            field<uint32_t>(esp_unk, 0x10) = f2u(_fp1);
            goto L_007CC685;
        }
        _ft0 = _ft0 + 7 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
        field<uint32_t>(esp_unk, 0x10) = f2u(_fp1);
    }
    _fp3 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
    _fp0 = field<uint32_t>(esp_unk, 0x10);
    field<uint32_t>(ecx_unk, 0x111d0) = f2u(_fp0);
    _fp1 = field<uint32_t>(g_00EAD0B0, 0x5efc);
    field<uint32_t>(esp_unk, 0x18) = f2u(_fp1);
    _fp2 = field<uint32_t>(esp_unk, 0x18);
    fpu_sw = fcompare(_fp2, _fp3);
    if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
        _ft0 = _ft0 + 7 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        L_007CC6B2:;
        _ft0 = _ft0 + 1 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
        field<uint32_t>(esp_unk, 0x10) = f2u(_fp1);
        L_007CC6B8:;
        _ft0 = _ft0 + 1 & 7;
        _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _fp0 = field<uint32_t>(esp_unk, 0x10);
        field<uint32_t>(ecx_unk, 0x107dc) = f2u(_fp0);
        field<uint32_t>(field<uint32_t>(g_00EAD0B0, 0x4468), 0x111d4) = f2u(_fp1);
        field<uint32_t>(field<uint32_t>(g_00EAD0B0, 0x447c), 0x107e0) = f2u(_fp1);
        if ((c << eax_unk + eax_unk * 8) + g_00EAF4B8 * 1 + 0x44 != 0) {
            field<uint32_t>(g_00EAD0B0, 0x5e64) = gmem<uint32_t>((c << eax_unk + eax_unk * 8) + g_00EAF4B8 * 1 + 0x44);
            field<uint32_t>(g_00EAD0B0, 0x5e68) = gmem<uint32_t>((c << eax_unk + eax_unk * 8) + g_00EAF4B8 * 1 + 0x44 + 4);
            field<uint32_t>(g_00EAD0B0, 0x5e6c) = gmem<uint32_t>((c << eax_unk + eax_unk * 8) + g_00EAF4B8 * 1 + 0x44 + 8);
        }
        _fp0 = field<uint32_t>(ebp_unk, 0xc);
        gmem<uint32_t>(esp_after_call0 + -8) = f2u(_fp0);
        sub_0066ED70(a0 + 0xB44, ecx_unk, 0);
        if ((int32_t)field<uint32_t>(a0, 0x854) >= 13) {
            field<uint8_t>(a0, 0x8ba) = 0;
            field<uint8_t>(a0, 0x8bf) = 0;
        }
        _fp0 = field<uint32_t>(a0, 0xb10);
        _fp0 = _fp0 + g_00A176D0;
        t903 = field<uint32_t>(esp_unk, 0xec);
        field<uint32_t>(a0, 0xb10) = f2u(_fp0);
    return sub_008C68A1(t903 ^ esp_after_call0 + 12);
    }
    _ft0 = _ft0 + 7 & 7;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    _fp2 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
    _fp1 = _fp0;
    fpu_sw = fcompare(_fp2, _fp1);
    if (((uint8_t)(((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) goto L_007CC6B2;
    _ft0 = _ft0 + 1 & 7;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    _fp1 = _fp0;
    field<uint32_t>(esp_unk, 0x10) = f2u(_fp1);
    goto L_007CC6B8;
    L_007CB8BF:;
    L_007CB966:;
    L_007CB9F3:;
    L_007CBA11:;
    L_007CBA6E:;
    L_007CBA8C:;
    L_007CBCD5:;
    L_007CBD77:;
    L_007CBDF7:;
    L_007CBEA4:;
    L_007CBEC8:;
    L_007CBEF1:;
    L_007CBF59:;
    L_007CBF82:;
    L_007CC051:;
    L_007CC075:;
    L_007CC09E:;
    L_007CC0DF:;
    L_007CC10A:;
    L_007CC12F:;
    L_007CC15A:;
    L_007CC348:;
    L_007CC51F:;
    L_007CC685:;
}
// 0x007CDF80 - clEggSlot__dtor_00A048D0
// symbol-map: class clEggSlot, confirmed, thiscall, 4 args
// vtable slot 0 of clEggSlot (RTTI vftable 0xa048d0)
// @lift 007CDF80
// @this ecx
// @branches 1
// @indirect 1
// @calls 007CDFB0
uint32_t clEggSlot__dtor_00A048D0(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_007CDFB0(self, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x007CDFB0 - clEggSlot__vtable_init_007CDFB0
// symbol-map: class clEggSlot, confirmed, stdcall, 4 args
// installs the clEggSlot vtable 0xa048d0 (constructor/destructor)
// @lift 007CDFB0
// @this ecx
// @branches 6
// @indirect 2
// @calls 007C7B10
uint32_t sub_007CDFB0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0, uint32_t a6, uint32_t a2)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t39;
    uint32_t t41;
    uint32_t t43;
    uint32_t eax_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m8;
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a1;
    (void)a6;
    (void)a2;
    g_exceptionList = frame - 12;
    gmem<uint32_t>(a0) = 0xA048D0;
    v_m8 = 1;
    if (field<uint32_t>(a0, 0x38) != 0) {
        sub_007C7B10(field<uint32_t>(a0, 0x38));
        t39 = field<uint32_t>(a0, 0x38);
        --g_00EAF02C;
        free(t39);
        field<uint32_t>(a0, 0x38) = 0;
    }
    if (field<uint32_t>(a0, 0x30) >= 0x10) {
        t41 = field<uint32_t>(a0, 0x1c);
        --g_00EAF02C;
        free(t41);
    }
    field<uint32_t>(a0, 0x30) = 15;
    field<uint32_t>(a0, 0x2c) = 0;
    field<uint8_t>(a0, 0x1c) = 0;
    t43 = field<uint32_t>(a0, 0x4);
    gmem<uint32_t>(a0) = 0xA101D0;
    if (gmem<uint32_t>(field<uint32_t>(g_00EC3740, 0x8) + (t43 + t43 * 2) * 4) == a0) {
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
}
// 0x007CE090 - clEggSlot__vslot2_00A048D0
// symbol-map: class clEggSlot, confirmed, thiscall, 4 args
// vtable slot 2 of clEggSlot (RTTI vftable 0xa048d0)
// @lift 007CE090
// @this ecx
// @branches 1
// @indirect 0
// @calls 007CB700
uint32_t clEggSlot__vslot2_00A048D0(uint32_t self, uint32_t a2, uint32_t a0)
{
    double _fp0;
    uint32_t t5;
    uint32_t v_m8;
    (void)a2;
    if (field<uint32_t>(self, 0x38) != 0) {
        _fp0 = a0;
        t5 = field<uint32_t>(self, 0x38);
        v_m8 = _fp0;
        sub_007CB700(self, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), t5, self);
    }
    return guest_undefined();
}
// 0x007D4B90 - clEggSlot__helper_007D4B90
// symbol-map: class clEggSlot, likely, cdecl
// helper used only by clEggSlot methods (1/1 named callers)
// @lift 007D4B90
// @branches 3
// @indirect 2
// @calls 00847CA0, 004C1AE0
uint32_t sub_007D4B90(uint32_t in_esi, uint32_t in_edi)
{
    uint32_t t13;
    (void)in_esi;
    if (gmem<uint32_t>(in_edi) != 0) {
        invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(in_edi))), 1);
        gmem<uint32_t>(in_edi) = 0;
    }
    if (field<uint32_t>(in_edi, 0x4) != 0) {
        sub_00847CA0();
        t13 = field<uint32_t>(in_edi, 0x4);
        --g_00EAF02C;
        free(t13);
        field<uint32_t>(in_edi, 0x4) = 0;
    }
    if (field<uint32_t>(in_edi, 0x110) != 0) {
        sub_004C1AE0(field<uint32_t>(in_edi, 0x110));
        field<uint32_t>(in_edi, 0x110) = 0;
    }
    return guest_undefined();
}
    }
}
