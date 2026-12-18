// ---------------------------------------------------------------------------
// json.cpp - reconstructed glue sources, group "json" (5 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/json.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x00893740 - json_value_nonempty_00893740
// symbol-map: likely
// Returns whether a tagged value is non-empty: non-zero int, non-zero double, non-zero byte,
//   non-empty string or non-null pointer.
// @lift 00893740
// @branches 10
// @indirect 1
uint32_t json_value_nonempty_00893740(uint32_t in_eax)
{
    uint32_t _jt;
    uint32_t eax_unk = guest_undefined();
    uint32_t __pf__ = guest_undefined();
    uint32_t fpu_sw;
    double _fp1;
    double _fp0;
    if (field<uint8_t>(in_eax, 0x8) <= 7) {
        _jt = gmem<uint32_t>(field<uint8_t>(in_eax, 0x8) * 4 + 0x89378C);
        if (_jt != 0x893750) {
            if (_jt == 0x893758) goto L_00893758;
            if (_jt == 0x893768) goto L_00893768;
            if (_jt == 0x89376B) goto L_0089376B;
            if (_jt == 0x89377C) goto L_0089377C;
            if (_jt == 0x893787) goto L_00893787;
    return invoke(_jt);
        }
        return eax_unk & 0xFFFFFF00 | gmem<uint32_t>(eax_unk) != 0 & 0xFF;
        L_00893758:;
        _fp0 = gmem<uint64_t>(eax_unk);
        _fp1 = 0.0;
        fpu_sw = fcompare(_fp1, _fp0);
        if (!__pf__) {
            do {
                return 0;
                L_00893768:;
                return eax_unk & 0xFFFFFF00 | gmem<uint8_t>(eax_unk) & 0xFF;
                L_0089376B:;
                if (gmem<uint32_t>(eax_unk) == 0) goto L_00893765;
            } while (gmem<uint8_t>(eax_unk) == 0);
        }
        return 1;
        L_0089377C:;
        return gmem<uint32_t>(gmem<uint32_t>(eax_unk) + 8) != 0 & 0xFF;
    }
    return eax_unk & 0xFFFFFF00;
    L_00893765:;
    L_00893787:;
}
// 0x008965F0 - json_helper_008965F0
// symbol-map: likely
// json helper called by 3 caller(s), e.g. msg_alse_00896100
// @lift 008965F0
// @this ecx
// @branches 9
// @indirect 0
// @calls 00896790, 008967E0, 00895A60, 00896680
uint32_t json_helper_008965F0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4)
{
    uint32_t t25;
    uint32_t ebx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t t27;
    uint32_t r30;
    uint32_t r31;
    uint32_t edi_unk = guest_undefined();
    uint32_t v_m8;
    (void)self;
    (void)in_ebx;
    (void)in_edi;
    (void)a4;
    t25 = field<uint32_t>(in_esi, 0x54);
    v_m8 = field<uint32_t>(in_esi, 0x54) - 1;
    if (t25 != field<uint32_t>(in_esi, 0x50)) {
        t27 = ebx_unk & 0xFFFFFF00 | gmem<uint8_t>(eax_unk) & 0xFF;
        field<uint32_t>(in_esi, 0x54) = eax_unk + 1;
        if ((uint8_t)t27 != 0x2A) {
            sub_00896790(in_esi);
        } else {
            if ((uint8_t)ebx_unk != 0x2F) goto L_00896627;
            sub_008967E0();
        }
        if ((uint8_t)eax_unk != 0) goto L_0089662E;
    }
    return eax_unk & 0xFFFFFF00;
    L_0089662E:;
    if (field<uint8_t>(in_esi, 0x7e) != 0) {
        if (field<uint32_t>(in_esi, 0x58) != 0) {
            r30 = sub_00895A60();
            if ((uint8_t)r30 != 0) goto L_00896663;
            if ((uint8_t)ebx_unk == 0x2A) {
                r31 = sub_00895A60();
                if ((uint8_t)r31 != 0) goto L_00896663;
            }
        }
        sub_00896680(field<uint32_t>(in_esi, 0x54) - 1, in_esi, edi_unk);
    }
    return eax_unk & 0xFFFFFF00 | 1;
    L_00896627:;
    L_00896663:;
}
// 0x00896790 - json_helper_00896790
// symbol-map: likely
// json helper called by 1 caller(s), e.g. L_008965F0
// @lift 00896790
// @this ecx
// @branches 6
// @indirect 0
uint32_t json_helper_00896790(uint32_t self, uint32_t d0)
{
    uint32_t esi_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t t15;
    uint32_t eax_unk = guest_undefined();
    uint32_t t17;
    (void)d0;
    if (field<uint32_t>(self, 0x54) != field<uint32_t>(self, 0x50)) {
        do {
            if (field<uint32_t>(self, 0x54) != esi_unk) {
                t15 = edx_unk & 0xFFFFFF00 | field<uint8_t>(self, 0x54) & 0xFF;
                ++field<uint32_t>(self, 0x54);
                if ((uint8_t)t15 != 0x2A) goto L_008967B7;
                if (gmem<uint8_t>(eax_unk) == 0x2F) goto L_008967BC;
            }
        } while (field<uint32_t>(self, 0x54) != esi_unk);
    }
    if (field<uint32_t>(self, 0x54) == esi_unk) {
        return (uint8_t)(edx_unk & 0xFFFFFF00) == 0x2F & 0xFF;
    }
    t17 = edx_unk & 0xFFFFFF00 | field<uint8_t>(self, 0x54) & 0xFF;
    ++field<uint32_t>(self, 0x54);
    return (uint8_t)t17 == 0x2F & 0xFF;
    L_008967B7:;
    L_008967BC:;
}
// 0x008967E0 - json_helper_008967E0
// symbol-map: likely
// json helper called by 1 caller(s), e.g. L_008965F0
// @lift 008967E0
// @this ecx
// @branches 5
// @indirect 0
uint32_t json_helper_008967E0(uint32_t self, uint32_t d0)
{
    uint32_t esi_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t t9;
    uint32_t eax_unk = guest_undefined();
    (void)self;
    if (field<uint32_t>(d0, 0x54) != field<uint32_t>(d0, 0x50)) {
        do {
            if (field<uint32_t>(d0, 0x54) != esi_unk) {
                t9 = ecx_unk & 0xFFFFFF00 | field<uint8_t>(d0, 0x54) & 0xFF;
                ++field<uint32_t>(d0, 0x54);
                if ((uint8_t)t9 == 13) goto L_0089680C;
                if ((uint8_t)ecx_unk == 10) goto L_0089680C;
            }
        } while (field<uint32_t>(d0, 0x54) != esi_unk);
    }
    return eax_unk & 0xFFFFFF00 | 1;
    L_0089680C:;
}
// 0x00897870 - json_object_member_lookup_00897870
// symbol-map: likely
// Looks up a JSON object member by name and records each match in the playdata bookkeeping.
// @lift 00897870
// @this ecx
// @branches 5
// @indirect 2
// @calls 00897980, 008930B0, 008987D0, 00887070, 00893320, 00893280, 008C68A1
uint32_t json_object_member_lookup_00897870(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t r31;
    uint32_t r35;
    uint32_t edx_unk = guest_undefined();
    uint32_t c = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t v_m18;
    uint32_t g_exceptionList;
    uint32_t v_m20;
    uint32_t v_m24;
    uint32_t v_m34;
    uint32_t v_m8;
    (void)a3;
    v_m18 = g_00A57ABC ^ frame;
    g_exceptionList = frame - 12;
    v_m20 = 15;
    v_m24 = 0;
    v_m34 = 0;
    v_m8 = 0;
    r31 = sub_00897980(frame - 0x30, self, a0, g_00A57ABC ^ frame, in_edi, in_esi, in_ebx);
    if ((uint8_t)r31 != 0) {
        if (0) {
            --g_00EAF02C;
            free(0);
        }
    } else {
        sub_008930B0();
        v_m8 = 1;
        sub_008987D0();
        r35 = sub_00887070();
        if (gmem<uint32_t>(r35) == 0) {
        }
        if (field<uint32_t>(edx_unk, 0x8) > c >> field<uint32_t>(eax_unk, 0x8)) goto L_0089791E;
        L_0089791E:;
        sub_00893320();
        v_m8 = 0;
        sub_00893280();
        if (0) {
            --g_00EAF02C;
            free(0, 0);
        }
    }
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return sub_008C68A1(field<uint32_t>(ebp_unk, 0xffffffec) ^ ebp_unk);
}
    }
}
