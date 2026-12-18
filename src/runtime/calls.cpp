// ---------------------------------------------------------------------------
// calls.cpp - reconstructed runtime sources, group "calls" (7 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/runtime/calls.h"
namespace mkdx {
    namespace runtime {
// 0x00411D60 - calls_only_std_vector_reserve_00411D60
// @lift 00411D60
// @branches 6
// @indirect 0
// @calls 00411ED0
uint32_t calls_only_std_vector_reserve_00411D60(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t c = guest_undefined();
    uint32_t _p;
    uint32_t t39;
    uint32_t t38;
    uint32_t t48;
    uint32_t t52;
    uint32_t t40 = guest_undefined();
    uint32_t t41 = guest_undefined();
    uint32_t t42 = guest_undefined();
    uint32_t t43 = guest_undefined();
    uint32_t t44 = guest_undefined();
    uint32_t t45 = guest_undefined();
    uint32_t t46 = guest_undefined();
    uint32_t t49 = guest_undefined();
    uint32_t t50 = guest_undefined();
    uint32_t t51 = guest_undefined();
    uint32_t t53 = guest_undefined();
    uint32_t t54 = guest_undefined();
    double _fp0 = guest_undefined();
    (void)in_esi;
    if (in_eax < field<uint32_t>(in_edi, 0x4)) {
        if (gmem<uint32_t>(in_edi) > in_eax) goto L_00411DD4;
        _p = 0x92492493 * (in_eax - gmem<uint32_t>(in_edi));
        if (field<uint32_t>(in_edi, 0x4) == field<uint32_t>(in_edi, 0x8)) {
            sub_00411ED0(in_edi);
        }
        if ((field<uint32_t>(in_edi, 0x4) & field<uint32_t>(in_edi, 0x4)) == 0) goto L_00411E0F;
        t38 = field<uint32_t>(in_edi, 0x4);
        t39 = gmem<uint32_t>(in_edi) + (((c >> ((int32_t)c >> (_p >> 0x20) + (in_eax - gmem<uint32_t>(in_edi)))) + ((int32_t)c >> (_p >> 0x20) + (in_eax - gmem<uint32_t>(in_edi)))) * 8 - ((c >> ((int32_t)c >> (_p >> 0x20) + (in_eax - gmem<uint32_t>(in_edi)))) + ((int32_t)c >> (_p >> 0x20) + (in_eax - gmem<uint32_t>(in_edi))))) * 4;
        field<uint32_t>(in_edi, 0x4) = gmem<uint32_t>(gmem<uint32_t>(in_edi) + (((c >> ((int32_t)c >> (_p >> 0x20) + (in_eax - gmem<uint32_t>(in_edi)))) + ((int32_t)c >> (_p >> 0x20) + (in_eax - gmem<uint32_t>(in_edi)))) * 8 - ((c >> ((int32_t)c >> (_p >> 0x20) + (in_eax - gmem<uint32_t>(in_edi)))) + ((int32_t)c >> (_p >> 0x20) + (in_eax - gmem<uint32_t>(in_edi))))) * 4);
        field<uint32_t>(t38, 0x4) = field<uint32_t>(t39, 0x4);
        field<uint32_t>(t38, 0x8) = field<uint32_t>(t39, 0x8);
        field<uint32_t>(t38, 0xc) = field<uint32_t>(t39, 0xc);
        field<uint32_t>(t38, 0x10) = _fp0;
        field<uint32_t>(t38, 0x14) = field<uint32_t>(t39, 0x14);
        field<uint8_t>(t38, 0x18) = (uint8_t)(t39 & 0xFFFFFF00 | field<uint8_t>(t39, 0x18) & 0xFF);
        field<uint32_t>(in_edi, 0x4) += 0x1C;
        return t38;
    }
    if (field<uint32_t>(in_edi, 0x4) == field<uint32_t>(in_edi, 0x8)) {
        sub_00411ED0(in_edi);
    }
    if ((field<uint32_t>(in_edi, 0x4) & field<uint32_t>(in_edi, 0x4)) != 0) {
        t48 = field<uint32_t>(in_edi, 0x4);
        field<uint32_t>(in_edi, 0x4) = gmem<uint32_t>(in_eax);
        field<uint32_t>(t48, 0x4) = field<uint32_t>(in_eax, 0x4);
        field<uint32_t>(t48, 0x8) = field<uint32_t>(in_eax, 0x8);
        t52 = field<uint32_t>(in_eax, 0xc);
        field<uint32_t>(t48, 0xc) = field<uint32_t>(in_eax, 0xc);
        field<uint32_t>(t48, 0x10) = _fp0;
        field<uint32_t>(t48, 0x14) = field<uint32_t>(in_eax, 0x14);
        field<uint8_t>(t48, 0x18) = (uint8_t)(t52 & 0xFFFFFF00 | field<uint8_t>(in_eax, 0x18) & 0xFF);
    }
    field<uint32_t>(in_edi, 0x4) += 0x1C;
    return 0;
    L_00411DD4:;
    L_00411E0F:;
}
// 0x00460BD0 - calls_only_stl_runtime_00460BD0
// @lift 00460BD0
// @this ecx
// @branches 9
// @indirect 0
// @calls 00429D30
uint32_t calls_only_stl_runtime_00460BD0(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1, uint32_t a8, uint32_t a3, uint32_t a4)
{
    uint32_t ebp_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t r26;
    uint32_t __sf__ = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t t22 = guest_undefined();
    uint32_t t23 = guest_undefined();
    uint32_t v_m8;
    uint32_t t24 = guest_undefined();
    uint32_t t25 = guest_undefined();
    uint32_t v_mC;
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    (void)a1;
    (void)a8;
    (void)a3;
    (void)a4;
    v_m8 = field<uint32_t>(in_eax, 0x4);
    if (field<uint8_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x4), 0x4), 0x2d) == 0) {
        v_mC = field<uint32_t>(a0, 0x14);
        goto L_00460BF9;
        do {
            L_00460BF9:;
            if (field<uint32_t>(ebp_unk, 0xfffffff8) < 0x10) goto L_00460C04;
            L_00460C04:;
            if (field<uint32_t>(eax_unk, 0x10) >= field<uint32_t>(eax_unk, 0x10)) goto L_00460C0D;
            L_00460C0D:;
            if (esi_unk < ebx_unk) goto L_00460C15;
            L_00460C15:;
            if (field<uint32_t>(eax_unk, 0x14) < 0x10) goto L_00460C1D;
            L_00460C1D:;
            r26 = sub_00429D30(edx_unk);
            if ((r26 & r26) == 0) {
                if (esi_unk < ebx_unk) goto L_00460C39;
            }
            if (!__sf__) {
                L_00460C39:;
            } else {
                field<uint32_t>(ebp_unk, 0xfffffffc) = edi_unk;
            }
        } while (field<uint8_t>(edi_unk, 0x2d) == 0);
    }
    return 0;
}
// 0x0047C5C0 - calls_only_stl_runtime_0047C5C0
// @lift 0047C5C0
// @this ecx
// @branches 5
// @indirect 0
// @calls 00429D30
uint32_t calls_only_stl_runtime_0047C5C0(uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t edx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t r4;
    uint32_t ebx_unk = guest_undefined();
    (void)d0;
    (void)in_ebx;
    (void)in_esi;
    do {
    } while (((uint8_t)(edx_unk & 0xFFFFFF00 | gmem<uint8_t>(eax_unk) & 0xFF) & (uint8_t)(edx_unk & 0xFFFFFF00 | gmem<uint8_t>(eax_unk) & 0xFF)) != 0);
    if (field<uint32_t>(in_edi, 0x10) < eax_unk - (self + 1)) goto L_0047C5DD;
    L_0047C5DD:;
    if (field<uint32_t>(in_edi, 0x14) >= 0x10) {
    }
    r4 = sub_00429D30(self, eax_unk);
    if ((r4 & r4) == 0) {
        if (field<uint32_t>(in_edi, 0x10) < ebx_unk) {
            return (eax_unk | 0xFFFFFFFF) & 0xFFFFFF00 | ((eax_unk | 0xFFFFFFFF) & (eax_unk | 0xFFFFFFFF)) == 0 & 0xFF;
        }
    }
    return eax_unk & 0xFFFFFF00 | (eax_unk & eax_unk) == 0 & 0xFF;
}
// 0x004BA580 - calls_only_3_component_vector_arithmetic_004BA580
// @lift 004BA580
// @this ecx
// @branches 3
// @indirect 0
// @calls 00410120
uint32_t calls_only_3_component_vector_arithmetic_004BA580(uint32_t in_eax, uint32_t self, uint32_t a3, uint32_t a0)
{
    uint32_t fpu_sw = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t v_m8;
    uint32_t v_mC;
    double _fp0 = guest_undefined();
    double _fp2 = guest_undefined();
    double _fp5 = guest_undefined();
    (void)a3;
    if (!parity8((uint8_t)((in_eax & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41)) goto L_004BA594;
    L_004BA594:;
    a0 = _fp0;
    if (((uint8_t)(((in_eax & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 1) != 0) {
        v_m8 = _fp2;
        v_mC = _fp5;
        sub_00410120(self, self);
    }
    field<uint32_t>(ebp_unk, 0xfffffffc) = _fp0;
    if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
        return 1;
    }
    return 0;
}
// 0x004D0000 - calls_only_thunk_memcpy_008C6E50_004BFDB0
// @lift 004D0000
// @this ecx
// @branches 11
// @indirect 0
// @calls 004DB0C0, 004BFDB0, 005D2AC0
uint32_t calls_only_thunk_memcpy_008C6E50_004BFDB0(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0)
{
    uint32_t t144;
    uint32_t t155;
    uint32_t t159;
    uint32_t t157;
    uint32_t t160;
    uint32_t t161;
    uint32_t t162;
    uint32_t t164;
    uint32_t c = guest_undefined();
    uint32_t t166;
    uint32_t t165;
    uint32_t ecx_unk = guest_undefined();
    uint32_t t167;
    uint32_t eax_unk = guest_undefined();
    uint32_t t168;
    uint32_t _ct;
    uint32_t edx_unk = guest_undefined();
    uint32_t a0_unk = guest_undefined();
    uint32_t r169;
    uint32_t v_m8_unk = guest_undefined();
    uint32_t v_mC_unk = guest_undefined();
    uint32_t t170;
    uint32_t t172;
    uint32_t t175;
    uint32_t t177;
    uint32_t t178;
    uint32_t t180;
    uint32_t t181;
    uint32_t r182;
    uint32_t r183;
    uint32_t t186;
    uint32_t t185;
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t142 = guest_undefined();
    uint32_t t143 = guest_undefined();
    uint32_t v_m14;
    uint32_t v_m68;
    uint32_t t145 = guest_undefined();
    uint32_t v_m64;
    uint32_t t146 = guest_undefined();
    uint32_t v_m60;
    uint32_t t147 = guest_undefined();
    uint32_t v_m5C;
    uint32_t t148 = guest_undefined();
    uint32_t v_m58;
    uint32_t t149 = guest_undefined();
    uint32_t v_m54;
    uint32_t t150 = guest_undefined();
    uint32_t v_m50;
    uint32_t t151 = guest_undefined();
    uint32_t v_m4C;
    uint32_t t152 = guest_undefined();
    uint32_t v_m48;
    uint32_t t153 = guest_undefined();
    uint32_t v_m44;
    uint32_t t154 = guest_undefined();
    uint32_t v_m40;
    uint32_t t156 = guest_undefined();
    uint32_t v_m3C;
    uint32_t v_m38;
    uint32_t t158 = guest_undefined();
    uint32_t t163 = guest_undefined();
    uint32_t v_m10;
    uint32_t v_mC;
    uint32_t v_m8;
    uint32_t t171 = guest_undefined();
    uint32_t v_m34;
    uint32_t t173 = guest_undefined();
    uint32_t v_m6C;
    uint32_t t179 = guest_undefined();
    uint32_t v_m30;
    uint32_t v_m2C;
    uint32_t v_m28;
    uint32_t v_m24;
    uint32_t v_m20;
    uint32_t t184 = guest_undefined();
    uint32_t v_m1C;
    uint32_t t187 = guest_undefined();
    uint32_t v_m18;
    uint32_t _p;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    if ((int32_t)field<uint32_t>(a0, 0x34) > 0) {
        if (field<uint8_t>(field<uint32_t>(a0, 0x8), 0x2c) == 0) goto L_004D0269;
        v_m14 = field<uint32_t>(in_eax, 0x114);
        a0 = 0;
        v_m68 = 0;
        t144 = field<uint32_t>(a0, 0x4);
        v_m64 = field<uint32_t>(field<uint32_t>(a0, 0x4), 0x110);
        v_m60 = field<uint32_t>(t144, 0x114);
        v_m5C = field<uint32_t>(t144, 0x118);
        v_m58 = field<uint32_t>(t144, 0x11c);
        v_m54 = field<uint32_t>(t144, 0x120);
        v_m50 = field<uint32_t>(t144, 0x124);
        v_m4C = field<uint32_t>(t144, 0x128);
        v_m48 = field<uint32_t>(t144, 0x12c);
        v_m44 = field<uint32_t>(t144, 0xc0);
        v_m40 = field<uint32_t>(t144, 0xc4);
        t155 = field<uint32_t>(t144, 0xcc);
        v_m3C = field<uint32_t>(t144, 0xc8);
        v_m38 = t155;
        if (field<uint32_t>(field<uint32_t>(a0, 0x8), 0x388) != 2) goto L_004D00F8;
        if (field<uint32_t>(field<uint32_t>(a0, 0x8), 0x388) == 2) {
            if (field<uint32_t>(field<uint32_t>(a0, 0x8), 0x388) != 2) goto L_004D00F8;
            t157 = field<uint32_t>(in_eax, 0xd4);
            t159 = field<uint32_t>(in_eax, 0xd0);
            v_m44 = field<uint32_t>(in_eax, 0xcc);
            t160 = field<uint32_t>(in_eax, 0xd8);
            v_m40 = t159;
            v_m3C = t157;
            v_m38 = t160;
        } else {
            t161 = field<uint32_t>(in_eax, 0x3c);
            t162 = field<uint32_t>(in_eax, 0x40);
            v_m44 = field<uint32_t>(in_eax, 0x38);
            t164 = field<uint32_t>(in_eax, 0x44);
            v_m40 = t161;
            v_m3C = t162;
            v_m38 = t164;
        }
        t165 = (c << field<uint32_t>(a0, 0x4c) + field<uint32_t>(a0, 0x4c) * 2) + field<uint32_t>(a0, 0x38);
        t166 = field<uint32_t>(a0, 0x38);
        v_m10 = (c << field<uint32_t>(a0, 0x4c) + field<uint32_t>(a0, 0x4c) * 2) + field<uint32_t>(a0, 0x38);
        if (t166 != t165) {
            v_mC = ecx_unk + 0x34;
            do {
                t167 = field<uint32_t>(ecx_unk, 0x14);
                v_m8 = field<uint32_t>(ecx_unk, 0x14);
                if ((t167 & t167) > 0) {
                    if (field<uint32_t>(in_eax, 0x114) + field<uint32_t>(self, 0xc) <= field<uint32_t>(in_eax, 0x110)) {
                    }
                    t168 = field<uint32_t>(self, 0xc);
                    ++field<uint32_t>(self, 0x4);
                    field<uint32_t>(self, 0x8) = eax_unk;
                    field<uint32_t>(in_eax, 0x114) += t168;
                    _ct = gmem<uint32_t>(gmem<uint32_t>(a0) + 0x30);
                    r169 = invoke(_ct, in_eax, self, edx_unk, a0_unk);
                    if ((r169 & r169) == 0) goto L_004D0269;
                    t170 = v_m8_unk;
                    v_m34 = gmem<uint32_t>(v_mC_unk) + 0xE8;
                    t172 = field<uint32_t>(a0, 0x2c);
                    v_m6C = t170;
                    sub_004DB0C0(self, t172, t170, field<uint32_t>(a0, 0x30) + a0_unk * 4, field<uint32_t>(a0, 0x8), eax_unk, field<uint8_t>(field<uint32_t>(a0, 0x4), 0x100));
                    t175 = v_m8_unk;
                    a0 = a0_unk + v_m8_unk;
                    sub_004BFDB0(t175, in_eax);
                }
                v_mC = ecx_unk + 0x60;
            } while (ecx_unk + 0x60 - 0x34 != eax_unk);
        }
        t177 = field<uint32_t>(in_eax, 0x114);
        t178 = field<uint32_t>(self, 0xc) + field<uint32_t>(self, 0xc);
        v_m30 = (uint8_t)(edx_unk & 0xFFFFFF00 | gmem<uint8_t>(field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x4), 0xf8), 0x9c) + field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x4), 0xf8), 0x8c) + field<uint32_t>(field<uint32_t>(a0, 0x4), 0xf8) * 1) & 0xFF);
        t180 = field<uint32_t>(a0, 0x20);
        v_m2C = t177;
        t181 = gmem<uint32_t>(a0);
        v_m28 = t178 + t178;
        v_m24 = t180;
        _ct = field<uint32_t>(t181, 0x2c);
        r182 = invoke(_ct);
        if (((uint8_t)r182 & (uint8_t)r182) == 0) {
            _ct = gmem<uint32_t>(gmem<uint32_t>(a0) + 0x30);
            r183 = invoke(_ct, in_eax, self, 0, 0);
            v_m20 = r183;
        } else {
            v_m20 = 0;
        }
        t185 = field<uint32_t>(a0, 0x4);
        t186 = field<uint32_t>(a0, 0x38);
        v_m1C = (uint8_t)(eax_unk & 0xFFFFFF00 | field<uint8_t>(field<uint32_t>(a0, 0x4), 0x100) & 0xFF);
        v_m18 = field<uint32_t>(t186, 0x34) + 0xE8;
        _p = field<uint32_t>(in_eax, 0x118) * field<uint32_t>(a0, 0x80);
        sub_005D2AC0(self, field<uint32_t>(a0, 0x34), field<uint32_t>(a0, 0x50), t185, frame - 0x2C);
    }
    return 0;
    L_004D00F8:;
    L_004D0269:;
}
// 0x005E1FD0 - calls_only_worker_stream_read_block_005E1FD0
// @lift 005E1FD0
// @branches 2
// @indirect 0
// @calls 005E2420
uint32_t calls_only_worker_stream_read_block_005E1FD0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t17;
    uint32_t t19;
    uint32_t v_m10 = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m8;
    g_exceptionList = frame - 12;
    v_m8 = 1;
    sub_005E2420(g_00A57ABC ^ frame, in_edi, in_esi, in_ebx, g_exceptionList, 0x8F57C6, 0xFFFFFFFF, a3);
    if (field<uint32_t>(a0, 0x14) != 0) {
        t17 = field<uint32_t>(a0, 0x14);
        --g_00EAF02C;
        invoke(g_00943480, t17);
    }
    field<uint32_t>(a0, 0x14) = 0;
    field<uint32_t>(a0, 0x18) = 0;
    field<uint32_t>(a0, 0x1c) = 0;
    if (field<uint32_t>(a0, 0x4) != 0) {
        t19 = field<uint32_t>(a0, 0x4);
        --g_00EAF02C;
        invoke(g_00943480, t19);
    }
    field<uint32_t>(a0, 0x4) = 0;
    field<uint32_t>(a0, 0x8) = 0;
    field<uint32_t>(a0, 0xc) = 0;
    g_exceptionList = v_m10;
    return 0;
}
// 0x005E8020 - calls_only_get_field_0x4_005E7590_005E8020
// @lift 005E8020
// @branches 2
// @indirect 0
// @calls 005E7590
uint32_t calls_only_get_field_0x4_005E7590_005E8020(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1)
{
    uint32_t t37;
    uint32_t t40;
    uint32_t eax_unk = guest_undefined();
    uint32_t t31 = guest_undefined();
    uint32_t t32 = guest_undefined();
    uint32_t t33 = guest_undefined();
    uint32_t t34 = guest_undefined();
    uint32_t t35 = guest_undefined();
    (void)in_ebx;
    (void)in_esi;
    (void)a3;
    a1 = gmem<uint32_t>(a1);
    if (a1 != gmem<uint32_t>(in_edi)) {
        field<uint32_t>(a1, 0x4) = gmem<uint32_t>(a1);
        gmem<uint32_t>(gmem<uint32_t>(a1) + 4) = field<uint32_t>(a1, 0x4);
        sub_005E7590(a1 + 0x24, a1 + 0x24);
        if (field<uint32_t>(a1, 0x1c) >= 8) {
            t37 = field<uint32_t>(a1, 0x8);
            --g_00EAF02C;
            invoke(g_00943480, t37);
        }
        --g_00EAF02C;
        field<uint32_t>(a1, 0x1c) = 7;
        field<uint32_t>(a1, 0x18) = 0;
        field<uint16_t>(a1, 0x8) = 0;
        invoke(g_00943480, a1);
        t40 = gmem<uint32_t>(a1);
        --field<uint32_t>(in_edi, 0x4);
        a0 = t40;
        return a0;
    }
    a0 = eax_unk;
    return a0;
}
    }
}
