// ---------------------------------------------------------------------------
// safeseh.cpp - reconstructed runtime sources, group "safeseh" (6 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/runtime/safeseh.h"
namespace mkdx {
    namespace runtime {
// 0x004F7538 - safeseh_handler_004F7538
// @lift 004F7538
// @branches 0
// @indirect 0
// @calls 004BE650, 004F7577
uint32_t safeseh_handler_004F7538(uint32_t in_ebx, uint32_t in_esi, uint32_t a2)
{
    double _fp0 = guest_undefined();
    double _fp1 = guest_undefined();
    double _fp2 = guest_undefined();
    uint32_t r4 = guest_undefined();
    sub_004BE650(a2 + 0x10, in_ebx + 0x88, in_esi + 0x108, in_esi + 0x118);
    field<uint32_t>(in_ebx, 0x88) = _fp0;
    gmem<uint32_t>(in_ebx + 0x88 + 4) = _fp1;
    gmem<uint32_t>(in_ebx + 0x88 + 8) = _fp2;
    return sub_004F7577(guest_undefined(), guest_undefined(), guest_undefined());
}
// 0x004F7577 - safeseh__helper_004F7577
// @lift 004F7577
// @branches 33
// @indirect 0
// @calls 004DCA30, 004C3FD0, 004C1FC0, 004F605C
uint32_t sub_004F7577(uint32_t in_ebx, uint32_t in_esi, uint32_t a0)
{
    uint32_t _jt;
    uint32_t r175 = guest_undefined();
    uint32_t c = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t t178;
    uint32_t t180;
    uint32_t t179;
    uint32_t t181;
    uint32_t t182;
    uint32_t ecx_unk = guest_undefined();
    uint32_t t190;
    uint32_t eax_unk = guest_undefined();
    uint32_t t191;
    uint32_t t192;
    uint32_t t193;
    uint32_t esp_unk = guest_undefined();
    uint32_t t198;
    uint32_t t196;
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t t201;
    uint32_t t203;
    uint32_t t204;
    uint32_t t205;
    uint32_t t207;
    uint32_t t209;
    uint32_t t210;
    uint32_t t208;
    uint32_t t211;
    uint32_t t212;
    uint32_t t213;
    uint32_t t214;
    uint32_t t215;
    uint32_t t219;
    uint32_t esi_unk = guest_undefined();
    uint32_t t221;
    uint32_t t229;
    uint32_t t227;
    uint32_t ebx_unk = guest_undefined();
    uint32_t r232 = guest_undefined();
    uint32_t t176 = guest_undefined();
    uint32_t t177 = guest_undefined();
    uint32_t t183 = guest_undefined();
    uint32_t t184 = guest_undefined();
    uint32_t t185 = guest_undefined();
    uint32_t t186 = guest_undefined();
    uint32_t t187 = guest_undefined();
    uint32_t t188 = guest_undefined();
    uint32_t t189 = guest_undefined();
    uint32_t t195 = guest_undefined();
    uint32_t t197 = guest_undefined();
    uint32_t t199 = guest_undefined();
    uint32_t t202 = guest_undefined();
    uint32_t t216 = guest_undefined();
    uint32_t t217 = guest_undefined();
    uint32_t t218 = guest_undefined();
    uint32_t t220 = guest_undefined();
    uint32_t t222 = guest_undefined();
    uint32_t t224 = guest_undefined();
    uint32_t t226 = guest_undefined();
    uint32_t t228 = guest_undefined();
    double _fp0 = guest_undefined();
    double _fp1 = guest_undefined();
    double _fp3 = guest_undefined();
    double _fp4 = guest_undefined();
    double _fp5 = guest_undefined();
    double _fp6 = guest_undefined();
    double _fp2 = guest_undefined();
    if (field<uint32_t>(a0, 0xfffffef0) <= 5) {
        _jt = gmem<uint32_t>(field<uint32_t>(a0, 0xfffffef0) * 4 + 0x4F7DA4);
        if (_jt == 0x4F7592) goto L_004F7592;
        if (_jt == 0x4F789A) {
            if (_jt == 0x4F792F) goto L_004F792F;
            if (_jt == 0x4F7C68) goto L_004F7C68;
            if (_jt == 0x4F7D26) goto L_004F7D26;
    return invoke(_jt);
            L_004F7592:;
            field<uint32_t>(a0, 0xfffffff0) = _fp0;
            field<uint32_t>(a0, 0xfffffff8) = _fp1;
            field<uint32_t>(a0, 0xfffffff0) = _fp3;
            if (field<uint8_t>(a0, 0x20) == 0) {
                t178 = field<uint32_t>(a0, 0x18);
                field<uint32_t>(a0, 0xfffffff4) = c << field<uint32_t>(a0, 0x10) ^ field<uint32_t>(a0, 0x10);
                t179 = field<uint32_t>(a0, 0x14);
                t180 = c >> edi_unk ^ field<uint32_t>(a0, 0xfffffff4);
                field<uint32_t>(a0, 0x14) = t178;
                t181 = edi_unk ^ c >> t180 ^ field<uint32_t>(a0, 0xfffffff4);
                field<uint32_t>(a0, 0x10) = t179;
                field<uint32_t>(a0, 0x18) = edi_unk;
                field<uint32_t>(a0, 0x1c) = t181;
            }
            field<uint32_t>(a0, 0xfffffff8) = _fp0;
            field<uint32_t>(a0, 0xfffffff8) = edi_unk;
            if ((edi_unk & edi_unk) >= 0) goto L_004F7615;
            L_004F7615:;
            field<uint32_t>(a0, 0xfffffff8) = _fp3;
            field<uint32_t>(in_ebx, 0xb8) = _fp4;
            t182 = field<uint32_t>(in_esi, 0x278);
            field<uint32_t>(a0, 0xfffffff4) = _fp4;
            field<uint32_t>(a0, 0xffffff5c) = t182;
            field<uint32_t>(a0, 0xffffff60) = field<uint32_t>(in_esi, 0x27c);
            field<uint32_t>(a0, 0xffffff64) = field<uint32_t>(in_esi, 0x280);
            field<uint32_t>(a0, 0xffffff68) = field<uint32_t>(in_esi, 0x284);
            field<uint32_t>(a0, 0xffffff7c) = field<uint32_t>(in_esi, 0x268);
            field<uint32_t>(a0, 0xffffff80) = field<uint32_t>(in_esi, 0x26c);
            field<uint32_t>(a0, 0xffffff84) = field<uint32_t>(in_esi, 0x270);
            field<uint32_t>(a0, 0xffffff88) = field<uint32_t>(in_esi, 0x274);
            if (field<uint8_t>(in_esi, 0x288) == 0) {
                field<uint32_t>(a0, 0xffffffe8) = _fp1;
                if (field<uint8_t>(a0, 0x20) != 0) {
                    t190 = field<uint32_t>(a0, 0x14);
                    field<uint32_t>(a0, 0x14) = ecx_unk;
                    field<uint32_t>(a0, 0x18) = edi_unk;
                    field<uint32_t>(a0, 0x10) = t190;
                    field<uint32_t>(a0, 0x1c) = edi_unk ^ c >> (c >> edi_unk ^ (c << eax_unk ^ eax_unk)) ^ (c << eax_unk ^ eax_unk);
                }
                field<uint32_t>(a0, 0xfffffff8) = _fp0;
                field<uint32_t>(a0, 0xfffffff8) = edi_unk;
                if ((edi_unk & edi_unk) >= 0) goto L_004F76EE;
                L_004F76EE:;
                field<uint32_t>(a0, 0xfffffff8) = _fp0;
                field<uint32_t>(in_ebx, 0xbc) = _fp5;
                gmem<uint32_t>(in_ebx + 0xBC + 4) = _fp6;
            } else {
                field<uint32_t>(a0, 0xfffffff0) = _fp1;
                if (field<uint8_t>(a0, 0x20) != 0) {
                    t191 = field<uint32_t>(a0, 0x14);
                    field<uint32_t>(a0, 0x14) = ecx_unk;
                    field<uint32_t>(a0, 0x10) = t191;
                    field<uint32_t>(a0, 0x18) = edi_unk;
                    field<uint32_t>(a0, 0x1c) = edi_unk ^ c >> (c >> edi_unk ^ (c << eax_unk ^ eax_unk)) ^ (c << eax_unk ^ eax_unk);
                }
                field<uint32_t>(a0, 0xfffffff8) = _fp0;
                field<uint32_t>(a0, 0xfffffff8) = edi_unk;
                if ((edi_unk & edi_unk) >= 0) goto L_004F7792;
                L_004F7792:;
                field<uint32_t>(in_ebx, 0xbc) = _fp2;
                field<uint32_t>(a0, 0xfffffff0) = _fp5;
                if (field<uint8_t>(a0, 0x20) != 0) {
                    t192 = field<uint32_t>(a0, 0x14);
                    field<uint32_t>(a0, 0x14) = ecx_unk;
                    field<uint32_t>(a0, 0x10) = t192;
                    field<uint32_t>(a0, 0x18) = edi_unk;
                    field<uint32_t>(a0, 0x1c) = edi_unk ^ c >> (c >> edi_unk ^ (c << eax_unk ^ eax_unk)) ^ (c << eax_unk ^ eax_unk);
                }
                field<uint32_t>(a0, 0xfffffff8) = _fp0;
                field<uint32_t>(a0, 0xfffffff8) = edi_unk;
                if ((edi_unk & edi_unk) >= 0) goto L_004F77FF;
                L_004F77FF:;
                field<uint32_t>(in_ebx, 0xc0) = _fp2;
                field<uint32_t>(a0, 0xfffffff0) = _fp5;
                if (field<uint8_t>(a0, 0x20) != 0) {
                    t193 = field<uint32_t>(a0, 0x14);
                    field<uint32_t>(a0, 0x14) = ecx_unk;
                    field<uint32_t>(a0, 0x18) = edi_unk;
                    field<uint32_t>(a0, 0x10) = t193;
                    field<uint32_t>(a0, 0x1c) = edi_unk ^ c >> (c >> edi_unk ^ (c << eax_unk ^ eax_unk)) ^ (c << eax_unk ^ eax_unk);
                }
                field<uint32_t>(a0, 0xfffffff8) = _fp0;
                field<uint32_t>(a0, 0xfffffff8) = edi_unk;
                if ((edi_unk & edi_unk) >= 0) goto L_004F786A;
                L_004F786A:;
            }
            gmem<uint32_t>(in_ebx + 0xBC + 8) = _fp0;
            gmem<uint32_t>(in_ebx + 0xBC + 12) = _fp1;
            gmem<uint32_t>(esp_unk - 8 + 4) = _fp2;
            gmem<uint32_t>(esp_unk - 8) = _fp3;
            sub_004DCA30();
        } else {
            field<uint32_t>(a0, 0xfffffff0) = _fp0;
            field<uint32_t>(a0, 0xfffffff8) = _fp1;
            field<uint32_t>(a0, 0xfffffff0) = _fp3;
            if (field<uint8_t>(a0, 0x20) != 0) {
                t196 = c << field<uint32_t>(a0, 0x10) ^ field<uint32_t>(a0, 0x10);
                t198 = field<uint32_t>(a0, 0x18);
                field<uint32_t>(a0, 0x10) = field<uint32_t>(a0, 0x14);
                field<uint32_t>(a0, 0x18) = edi_unk;
                field<uint32_t>(a0, 0x14) = t198;
                field<uint32_t>(a0, 0x1c) = edi_unk ^ c >> (c >> edi_unk ^ t196) ^ t196;
            }
            field<uint32_t>(a0, 0xfffffff8) = _fp0;
            field<uint32_t>(a0, 0xfffffff8) = edi_unk;
            if ((edi_unk & edi_unk) >= 0) goto L_004F790E;
            L_004F790E:;
            field<uint32_t>(a0, 0xfffffff8) = _fp1;
            field<uint32_t>(in_ebx, 0xb8) = _fp3;
            field<uint32_t>(in_ebx, 0xc8) = _fp3;
            goto L_004F7D26;
            L_004F792F:;
            field<uint32_t>(a0, 0xfffffff0) = _fp0;
            gmem<uint32_t>(esp_after_call0 + -4) = _fp1;
            sub_004C3FD0(ecx_unk);
            field<uint32_t>(a0, 0xfffffff8) = _fp0;
            field<uint32_t>(a0, 0xfffffff0) = _fp2;
            if (field<uint8_t>(a0, 0x20) == 0) {
                t201 = c << field<uint32_t>(a0, 0x10) ^ field<uint32_t>(a0, 0x10);
                t203 = field<uint32_t>(a0, 0x18);
                field<uint32_t>(a0, 0x10) = field<uint32_t>(a0, 0x14);
                t204 = field<uint32_t>(a0, 0x1c);
                t205 = c >> (c >> field<uint32_t>(a0, 0x1c) ^ t201) ^ field<uint32_t>(a0, 0x1c) ^ t201;
                field<uint32_t>(a0, 0x14) = t203;
                field<uint32_t>(a0, 0x18) = t204;
                field<uint32_t>(a0, 0x1c) = t205;
            }
            gmem<uint32_t>(esp_unk - 12 + 8) = _fp0;
            gmem<uint32_t>(esp_unk - 12 + 4) = _fp1;
            field<uint32_t>(a0, 0xfffffff8) = _fp2;
            field<uint32_t>(a0, 0xfffffff8) = edi_unk;
            if ((int32_t)(edi_unk & edi_unk) >= 0) goto L_004F79C3;
            L_004F79C3:;
            field<uint32_t>(a0, 0xfffffff8) = _fp1;
            esp_unk = _fp3;
            sub_004C1FC0();
            field<uint32_t>(a0, 0xfffffff8) = _fp0;
            field<uint32_t>(in_ebx, 0xb8) = _fp1;
            t207 = field<uint32_t>(in_esi, 0x27c);
            field<uint32_t>(a0, 0xfffffff4) = _fp1;
            t208 = field<uint32_t>(in_esi, 0x280);
            t209 = field<uint32_t>(in_esi, 0x278);
            field<uint32_t>(a0, 0xffffff90) = t207;
            t210 = field<uint32_t>(in_esi, 0x268);
            field<uint32_t>(a0, 0xffffff8c) = t209;
            t211 = field<uint32_t>(in_esi, 0x284);
            field<uint32_t>(a0, 0xffffff6c) = t210;
            t212 = field<uint32_t>(in_esi, 0x274);
            field<uint32_t>(a0, 0xffffff94) = t208;
            t213 = field<uint32_t>(in_esi, 0x26c);
            field<uint32_t>(a0, 0xffffff98) = t211;
            t214 = field<uint32_t>(in_esi, 0x270);
            field<uint32_t>(a0, 0xffffff78) = t212;
            field<uint32_t>(a0, 0xffffff70) = t213;
            field<uint32_t>(a0, 0xffffff74) = t214;
            if (field<uint8_t>(in_esi, 0x288) == 0) {
                field<uint32_t>(a0, 0xffffffe8) = _fp1;
                if (field<uint8_t>(a0, 0x20) != 0) {
                    t215 = c << field<uint32_t>(a0, 0x10) ^ field<uint32_t>(a0, 0x10);
                    field<uint32_t>(a0, 0x10) = field<uint32_t>(a0, 0x14);
                    field<uint32_t>(a0, 0x14) = field<uint32_t>(a0, 0x18);
                    field<uint32_t>(a0, 0x18) = edi_unk;
                    field<uint32_t>(a0, 0x1c) = edi_unk ^ c >> (c >> edi_unk ^ t215) ^ t215;
                }
                field<uint32_t>(a0, 0xfffffff8) = _fp0;
                field<uint32_t>(a0, 0xfffffff8) = edi_unk;
                if ((edi_unk & edi_unk) >= 0) goto L_004F7AB2;
                L_004F7AB2:;
                field<uint32_t>(a0, 0xfffffff8) = _fp1;
                field<uint32_t>(in_ebx, 0xbc) = _fp4;
                gmem<uint32_t>(in_ebx + 0xBC + 4) = _fp5;
            } else {
                field<uint32_t>(a0, 0xfffffff0) = _fp1;
                if (field<uint8_t>(a0, 0x20) == 0) {
                    t219 = field<uint32_t>(a0, 0x14);
                    field<uint32_t>(a0, 0x14) = field<uint32_t>(a0, 0x18);
                    field<uint32_t>(a0, 0x10) = t219;
                    field<uint32_t>(a0, 0x18) = edi_unk;
                    field<uint32_t>(a0, 0x1c) = edi_unk ^ c >> (c >> edi_unk ^ (c << eax_unk ^ eax_unk)) ^ (c << eax_unk ^ eax_unk);
                }
                field<uint32_t>(a0, 0xfffffff8) = _fp0;
                field<uint32_t>(a0, 0xfffffff8) = edi_unk;
                if ((edi_unk & edi_unk) >= 0) goto L_004F7B57;
                L_004F7B57:;
                field<uint32_t>(in_ebx, 0xbc) = _fp3;
                field<uint32_t>(a0, 0xfffffff0) = _fp5;
                if (field<uint8_t>(a0, 0x20) != 0) {
                    t221 = field<uint32_t>(a0, 0x14);
                    field<uint32_t>(a0, 0x14) = esi_unk;
                    field<uint32_t>(a0, 0x10) = t221;
                    field<uint32_t>(a0, 0x18) = edi_unk;
                    field<uint32_t>(a0, 0x1c) = edi_unk ^ c >> (c >> edi_unk ^ (c << eax_unk ^ eax_unk)) ^ (c << eax_unk ^ eax_unk);
                }
                field<uint32_t>(a0, 0xfffffff8) = _fp0;
                field<uint32_t>(a0, 0xfffffff8) = edi_unk;
                if ((edi_unk & edi_unk) >= 0) goto L_004F7BCC;
                L_004F7BCC:;
                gmem<uint32_t>(in_ebx + 0xBC + 4) = _fp2;
                field<uint32_t>(a0, 0xfffffff0) = _fp5;
                if (field<uint8_t>(a0, 0x20) != 0) {
                    field<uint32_t>(a0, 0x10) = field<uint32_t>(a0, 0x14);
                    field<uint32_t>(a0, 0x18) = edi_unk;
                    field<uint32_t>(a0, 0x14) = esi_unk;
                    field<uint32_t>(a0, 0x1c) = edi_unk ^ c >> (c >> edi_unk ^ (c << eax_unk ^ eax_unk)) ^ (c << eax_unk ^ eax_unk);
                }
                field<uint32_t>(a0, 0xfffffff8) = _fp0;
                field<uint32_t>(a0, 0xfffffff8) = edi_unk;
                if ((edi_unk & edi_unk) >= 0) goto L_004F7C3A;
                L_004F7C3A:;
            }
            gmem<uint32_t>(in_ebx + 0xBC + 8) = _fp0;
            gmem<uint32_t>(in_ebx + 0xBC + 12) = _fp1;
            gmem<uint32_t>(esp_unk - 8 + 4) = _fp2;
            gmem<uint32_t>(esp_unk - 8) = _fp3;
            sub_004DCA30();
            goto L_004F7D24;
            L_004F7C68:;
            field<uint32_t>(a0, 0xfffffff0) = _fp0;
            gmem<uint32_t>(esp_after_call0 + -4) = _fp1;
            sub_004C3FD0(ecx_unk);
            field<uint32_t>(a0, 0xfffffff8) = _fp0;
            field<uint32_t>(a0, 0xfffffff0) = _fp2;
            if (field<uint8_t>(a0, 0x20) != 0) {
                t227 = field<uint32_t>(a0, 0x10);
                field<uint32_t>(a0, 0x10) = field<uint32_t>(a0, 0x14);
                t229 = field<uint32_t>(a0, 0x18);
                field<uint32_t>(a0, 0x18) = edi_unk;
                field<uint32_t>(a0, 0x14) = t229;
                field<uint32_t>(a0, 0x1c) = edi_unk ^ (c >> (c >> edi_unk ^ (c << t227 ^ t227)) ^ (c << t227 ^ t227));
            }
            gmem<uint32_t>(esp_unk - 12 + 8) = _fp0;
            gmem<uint32_t>(esp_unk - 12 + 4) = _fp1;
            field<uint32_t>(a0, 0xfffffff8) = _fp2;
            field<uint32_t>(a0, 0xfffffff8) = edi_unk;
            if ((int32_t)(edi_unk & edi_unk) >= 0) goto L_004F7CF7;
            L_004F7CF7:;
            field<uint32_t>(a0, 0xfffffff8) = _fp1;
            esp_unk = _fp3;
            sub_004C1FC0();
            field<uint32_t>(a0, 0xfffffff8) = _fp0;
            field<uint32_t>(in_ebx, 0xb8) = _fp1;
            field<uint32_t>(in_ebx, 0xc8) = _fp1;
        }
    }
    field<uint32_t>(ebx_unk, 0xcc) = _fp0;
    gmem<uint32_t>(ebx_unk + 0x134 - 0x64) = _fp0;
    gmem<uint32_t>(ebx_unk + 0x134 - 0x60) = _fp0;
    gmem<uint32_t>(ebx_unk + 0x134 - 0x5C) = _fp0;
    gmem<uint32_t>(ebx_unk + 0x134 - 0x18) = _fp0;
    gmem<uint32_t>(ebx_unk + 0x134 - 0x14) = _fp0;
    gmem<uint32_t>(ebx_unk + 0x134 - 0x10) = _fp0;
    gmem<uint32_t>(ebx_unk + 0x134 - 12) = _fp1;
    if (ebx_unk + 0x134 != field<uint32_t>(a0, 0xc)) {
    return sub_004F605C();
    }
    return r232;
    L_004F7D24:;
    L_004F7D26:;
}
// 0x004F75F4 - safeseh_handler_004F75F4
// @lift 004F75F4
// @this ecx
// @branches 10
// @indirect 0
// @calls 004F7878
uint32_t safeseh_handler_004F75F4(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1)
{
    double _fp0 = guest_undefined();
    double _fp3 = guest_undefined();
    double _fp4 = guest_undefined();
    double _fp1 = guest_undefined();
    double _fp5 = guest_undefined();
    double _fp6 = guest_undefined();
    double _fp2 = guest_undefined();
    uint32_t t43;
    uint32_t t51;
    uint32_t c = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t r52 = guest_undefined();
    uint32_t t53;
    uint32_t ecx_unk = guest_undefined();
    uint32_t t54;
    uint32_t eax_unk = guest_undefined();
    uint32_t t55;
    uint32_t r56 = guest_undefined();
    uint32_t t44 = guest_undefined();
    uint32_t t45 = guest_undefined();
    uint32_t t46 = guest_undefined();
    uint32_t t47 = guest_undefined();
    uint32_t t48 = guest_undefined();
    uint32_t t49 = guest_undefined();
    uint32_t t50 = guest_undefined();
    field<uint32_t>(a1, 0xfffffff8) = _fp0;
    field<uint32_t>(a1, 0xfffffff8) = in_edi;
    if ((in_edi & in_edi) >= 0) goto L_004F7615;
    L_004F7615:;
    field<uint32_t>(a1, 0xfffffff8) = _fp3;
    field<uint32_t>(in_ebx, 0xb8) = _fp4;
    t43 = field<uint32_t>(in_esi, 0x278);
    field<uint32_t>(a1, 0xfffffff4) = _fp4;
    field<uint32_t>(a1, 0xffffff5c) = t43;
    field<uint32_t>(a1, 0xffffff60) = field<uint32_t>(in_esi, 0x27c);
    field<uint32_t>(a1, 0xffffff64) = field<uint32_t>(in_esi, 0x280);
    field<uint32_t>(a1, 0xffffff68) = field<uint32_t>(in_esi, 0x284);
    field<uint32_t>(a1, 0xffffff7c) = field<uint32_t>(in_esi, 0x268);
    field<uint32_t>(a1, 0xffffff80) = field<uint32_t>(in_esi, 0x26c);
    field<uint32_t>(a1, 0xffffff84) = field<uint32_t>(in_esi, 0x270);
    field<uint32_t>(a1, 0xffffff88) = field<uint32_t>(in_esi, 0x274);
    if (field<uint8_t>(in_esi, 0x288) != 0) {
        field<uint32_t>(a1, 0xffffffe8) = _fp1;
        if (field<uint8_t>(a1, 0x20) != 0) {
            t51 = field<uint32_t>(a1, 0x14);
            field<uint32_t>(a1, 0x14) = self;
            field<uint32_t>(a1, 0x18) = in_edi;
            field<uint32_t>(a1, 0x10) = t51;
            field<uint32_t>(a1, 0x1c) = in_edi ^ c >> (c >> in_edi ^ (c << in_eax ^ in_eax)) ^ (c << in_eax ^ in_eax);
        }
        field<uint32_t>(a1, 0xfffffff8) = _fp0;
        field<uint32_t>(a1, 0xfffffff8) = edi_unk;
        if ((int32_t)(edi_unk & edi_unk) >= 0) goto L_004F76EE;
        L_004F76EE:;
        field<uint32_t>(a1, 0xfffffff8) = _fp0;
        field<uint32_t>(in_ebx, 0xbc) = _fp5;
        gmem<uint32_t>(in_ebx + 0xBC + 4) = _fp6;
    return sub_004F7878();
    }
    field<uint32_t>(a1, 0xfffffff0) = _fp1;
    if (field<uint8_t>(a1, 0x20) != 0) {
        t53 = field<uint32_t>(a1, 0x14);
        field<uint32_t>(a1, 0x14) = self;
        field<uint32_t>(a1, 0x10) = t53;
        field<uint32_t>(a1, 0x18) = in_edi;
        field<uint32_t>(a1, 0x1c) = in_edi ^ c >> (c >> in_edi ^ (c << in_eax ^ in_eax)) ^ (c << in_eax ^ in_eax);
    }
    field<uint32_t>(a1, 0xfffffff8) = _fp0;
    field<uint32_t>(a1, 0xfffffff8) = edi_unk;
    if ((edi_unk & edi_unk) >= 0) goto L_004F7792;
    L_004F7792:;
    field<uint32_t>(in_ebx, 0xbc) = _fp2;
    field<uint32_t>(a1, 0xfffffff0) = _fp5;
    if (field<uint8_t>(a1, 0x20) != 0) {
        t54 = field<uint32_t>(a1, 0x14);
        field<uint32_t>(a1, 0x14) = ecx_unk;
        field<uint32_t>(a1, 0x10) = t54;
        field<uint32_t>(a1, 0x18) = edi_unk;
        field<uint32_t>(a1, 0x1c) = edi_unk ^ c >> (c >> edi_unk ^ (c << eax_unk ^ eax_unk)) ^ (c << eax_unk ^ eax_unk);
    }
    field<uint32_t>(a1, 0xfffffff8) = _fp0;
    field<uint32_t>(a1, 0xfffffff8) = edi_unk;
    if ((edi_unk & edi_unk) >= 0) goto L_004F77FF;
    L_004F77FF:;
    field<uint32_t>(in_ebx, 0xc0) = _fp2;
    field<uint32_t>(a1, 0xfffffff0) = _fp5;
    if (field<uint8_t>(a1, 0x20) != 0) {
        t55 = field<uint32_t>(a1, 0x14);
        field<uint32_t>(a1, 0x14) = ecx_unk;
        field<uint32_t>(a1, 0x18) = edi_unk;
        field<uint32_t>(a1, 0x10) = t55;
        field<uint32_t>(a1, 0x1c) = edi_unk ^ c >> (c >> edi_unk ^ (c << eax_unk ^ eax_unk)) ^ (c << eax_unk ^ eax_unk);
    }
    field<uint32_t>(a1, 0xfffffff8) = _fp0;
    field<uint32_t>(a1, 0xfffffff8) = edi_unk;
    if ((int32_t)(edi_unk & edi_unk) >= 0) goto L_004F786A;
    L_004F786A:;
    return sub_004F7878();
}
// 0x004F80D3 - safeseh_handler_004F80D3
// @lift 004F80D3
// @branches 9
// @indirect 0
// @calls 004BE560, 004C1FC0, 005D4AB0, 005D4520, 005D4060, 004F7E2C
uint32_t safeseh_handler_004F80D3(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1)
{
    double _fp0 = guest_undefined();
    double _fp1 = guest_undefined();
    double _fp2 = guest_undefined();
    double _fp3 = guest_undefined();
    double _fp4 = guest_undefined();
    double _fp5 = guest_undefined();
    uint32_t _jt;
    uint32_t r116 = guest_undefined();
    uint32_t esp_unk = guest_undefined();
    uint32_t t120;
    uint32_t t119;
    uint32_t t121;
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t t124;
    uint32_t t125;
    uint32_t t126;
    uint32_t t127;
    uint32_t esp_after_call69 = guest_undefined();
    uint32_t esp_after_call70 = guest_undefined();
    uint32_t esp_after_call71 = guest_undefined();
    uint32_t esp_after_call72 = guest_undefined();
    uint32_t esp_after_call73 = guest_undefined();
    uint32_t ecx_clobber = guest_undefined();
    uint32_t esp_after_call74 = guest_undefined();
    uint32_t esp_after_call75 = guest_undefined();
    uint32_t t136;
    uint32_t t137;
    uint32_t t143;
    uint32_t t142;
    uint32_t t145;
    uint32_t t144;
    uint32_t esp_after_call79 = guest_undefined();
    uint32_t esp_after_call80 = guest_undefined();
    uint32_t esp_after_call81 = guest_undefined();
    uint32_t r151 = guest_undefined();
    uint32_t _ct;
    uint32_t t118 = guest_undefined();
    uint32_t t138 = guest_undefined();
    uint32_t t139 = guest_undefined();
    (void)in_edi;
    sub_004BE560(in_ebx + 0x28);
    goto L_004FC14C;
    L_004FC14C:;
    field<uint32_t>(in_ebx, 0xcc) = _fp0;
    field<uint32_t>(in_ebx, 0xd0) = _fp1;
    field<uint32_t>(in_ebx, 0xd4) = _fp2;
    field<uint32_t>(in_ebx, 0xd8) = _fp3;
    if (field<uint32_t>(a1, 0xfffffff4) > 5) {
        _jt = gmem<uint32_t>(field<uint32_t>(a1, 0xfffffff4) * 4 + 0x4FC5F4);
        if (_jt != 0x4FC1B1) {
            if (_jt == 0x4FC1DC) goto L_004FC1DC;
            if (_jt == 0x4FC2F1) goto L_004FC2F1;
            if (_jt == 0x4FC34E) goto L_004FC34E;
            if (_jt == 0x4FC4A9) goto L_004FC4A9;
    return invoke(_jt);
        }
        gmem<uint32_t>(esp_unk - 12 + 8) = _fp2;
        gmem<uint32_t>(esp_unk - 12 + 4) = _fp1;
        L_004FC1C6:;
        esp_unk = _fp0;
        sub_004C1FC0();
        field<uint32_t>(in_ebx, 0xc8) = _fp0;
        goto L_004FC4AF;
        L_004FC1DC:;
        t119 = field<uint32_t>(in_esi, 0x27c);
        t120 = field<uint32_t>(in_esi, 0x280);
        field<uint32_t>(a1, 0xffffffc4) = field<uint32_t>(in_esi, 0x278);
        t121 = field<uint32_t>(in_esi, 0x284);
        field<uint32_t>(a1, 0x8) = _fp2;
        field<uint32_t>(a1, 0xffffffcc) = t120;
        field<uint32_t>(a1, 0xfffffffc) = _fp3;
        field<uint32_t>(a1, 0xffffffc8) = t119;
        field<uint32_t>(a1, 0xffffffd0) = t121;
        if (field<uint8_t>(in_esi, 0x288) == 0) {
            gmem<uint32_t>(esp_after_call0 + -8) = _fp0;
            sub_005D4AB0(a1 - 0xD3C, in_esi + 0x28C, a1 - 0xD3C, ecx_unk, in_ebx);
        } else {
            gmem<uint32_t>(esp_after_call0 + -12) = _fp0;
            sub_005D4520(ecx_unk, in_ebx, a1 - 0x3C);
        }
        t124 = gmem<uint32_t>(eax_unk);
        t125 = field<uint32_t>(eax_unk, 0x4);
        gmem<uint32_t>(esp_unk - 12 + 8) = _fp0;
        field<uint32_t>(a1, 0xffffffe4) = t124;
        t126 = field<uint32_t>(eax_unk, 0x8);
        gmem<uint32_t>(esp_unk - 12 + 4) = _fp1;
        field<uint32_t>(a1, 0xffffffe8) = t125;
        t127 = field<uint32_t>(eax_unk, 0xc);
        gmem<uint32_t>(esp_unk - 12) = _fp2;
        field<uint32_t>(a1, 0xffffffec) = t126;
        field<uint32_t>(a1, 0xfffffff0) = t127;
        sub_004C1FC0(t126);
        field<uint32_t>(in_ebx, 0xbc) = _fp0;
        gmem<uint32_t>(esp_after_call69 + 8) = _fp1;
        gmem<uint32_t>(esp_after_call69 + 4) = _fp2;
        gmem<uint32_t>(esp_after_call69) = _fp3;
        sub_004C1FC0();
        field<uint32_t>(in_ebx, 0xc0) = _fp0;
        gmem<uint32_t>(esp_after_call70 + 8) = _fp1;
        gmem<uint32_t>(esp_after_call70 + 4) = _fp2;
        gmem<uint32_t>(esp_after_call70) = _fp3;
        sub_004C1FC0();
        field<uint32_t>(in_ebx, 0xc4) = _fp0;
        gmem<uint32_t>(esp_after_call71 + 8) = _fp1;
        gmem<uint32_t>(esp_after_call71 + 4) = _fp2;
        gmem<uint32_t>(esp_after_call71) = _fp3;
        sub_004C1FC0();
        field<uint32_t>(in_ebx, 0xc8) = _fp0;
        goto L_004FC4AF;
        L_004FC2F1:;
        field<uint32_t>(a1, 0xfffffffc) = _fp1;
        field<uint32_t>(a1, 0x8) = _fp3;
        gmem<uint32_t>(esp_unk - 8 + 4) = _fp4;
        gmem<uint32_t>(esp_unk - 8) = _fp2;
        gmem<uint32_t>(esp_after_call72 + -8) = _fp5;
        sub_005D4060(in_esi + 0x2A4, ecx_unk, a1 + 8);
        gmem<uint32_t>(esp_after_call73 + -4) = _fp0;
        sub_004C1FC0(ecx_clobber);
        field<uint32_t>(a1, 0x8) = _fp0;
        field<uint32_t>(in_ebx, 0xb8) = _fp1;
        gmem<uint32_t>(esp_after_call74 + 8) = _fp2;
        gmem<uint32_t>(esp_after_call74 + 4) = _fp3;
        goto L_004FC1C6;
        L_004FC34E:;
        field<uint32_t>(a1, 0xfffffffc) = _fp1;
        field<uint32_t>(a1, 0x8) = _fp3;
        gmem<uint32_t>(esp_unk - 8 + 4) = _fp4;
        gmem<uint32_t>(esp_unk - 8) = _fp2;
        gmem<uint32_t>(esp_after_call74 + -8) = _fp5;
        sub_005D4060(in_esi + 0x2A4, a1 + 8, a1 + 8);
        gmem<uint32_t>(esp_after_call75 + -4) = _fp0;
        sub_004C1FC0(ecx_clobber);
        field<uint32_t>(a1, 0x8) = _fp0;
        field<uint32_t>(in_ebx, 0xb8) = _fp1;
        t136 = field<uint32_t>(in_esi, 0x27c);
        t137 = field<uint32_t>(in_esi, 0x280);
        field<uint32_t>(a1, 0xffffffb4) = field<uint32_t>(in_esi, 0x278);
        field<uint32_t>(a1, 0xffffffc0) = field<uint32_t>(in_esi, 0x284);
        field<uint32_t>(a1, 0x8) = _fp2;
        field<uint32_t>(a1, 0xffffffb8) = t136;
        field<uint32_t>(a1, 0xffffffbc) = t137;
        field<uint32_t>(a1, 0xfffffffc) = _fp1;
        if (field<uint8_t>(in_esi, 0x288) == 0) {
            gmem<uint32_t>(esp_after_call0 + -8) = _fp0;
            sub_005D4AB0(in_esi + 0x28C, a1 - 0xD7C, ecx_unk, in_ebx);
        } else {
            gmem<uint32_t>(esp_after_call0 + -12) = _fp0;
            sub_005D4520(a1 - 0x4C, a1 - 0x4C, in_ebx, a1 - 0x4C);
        }
        t142 = field<uint32_t>(eax_unk, 0x4);
        t143 = gmem<uint32_t>(eax_unk);
        gmem<uint32_t>(esp_unk - 12 + 8) = _fp0;
        field<uint32_t>(a1, 0xffffffd4) = t143;
        t144 = field<uint32_t>(eax_unk, 0xc);
        t145 = field<uint32_t>(eax_unk, 0x8);
        gmem<uint32_t>(esp_unk - 12 + 4) = _fp1;
        field<uint32_t>(a1, 0xffffffd8) = t142;
        gmem<uint32_t>(esp_unk - 12) = _fp2;
        field<uint32_t>(a1, 0xffffffdc) = t145;
        field<uint32_t>(a1, 0xffffffe0) = t144;
        sub_004C1FC0(t142);
        field<uint32_t>(in_ebx, 0xbc) = _fp0;
        gmem<uint32_t>(esp_after_call79 + 8) = _fp1;
        gmem<uint32_t>(esp_after_call79 + 4) = _fp2;
        gmem<uint32_t>(esp_after_call79) = _fp3;
        sub_004C1FC0();
        field<uint32_t>(in_ebx, 0xc0) = _fp0;
        gmem<uint32_t>(esp_after_call80 + 8) = _fp1;
        gmem<uint32_t>(esp_after_call80 + 4) = _fp2;
        gmem<uint32_t>(esp_after_call80) = _fp3;
        sub_004C1FC0();
        field<uint32_t>(in_ebx, 0xc4) = _fp0;
        gmem<uint32_t>(esp_after_call81 + 8) = _fp1;
        gmem<uint32_t>(esp_after_call81 + 4) = _fp2;
        gmem<uint32_t>(esp_after_call81) = _fp3;
        sub_004C1FC0();
        field<uint32_t>(in_ebx, 0xc8) = _fp0;
    }
    field<uint32_t>(a1, 0x14) += 4;
    ++field<uint32_t>(a1, 0xfffffff8);
    ++field<uint32_t>(a1, 0x10);
    if (in_ebx + 0x134 != field<uint32_t>(a1, 0xc)) {
    return sub_004F7E2C();
    }
    _ct = field<uint32_t>(field<uint32_t>(a1, 0x18), 0x8);
    invoke(_ct, a1 - 0x5C);
    return field<uint32_t>(a1, 0xfffffff8);
    L_004FC4A9:;
    L_004FC4AF:;
}
// 0x004F9384 - safeseh_handler_004F9384
// @lift 004F9384
// @this ecx
// @branches 0
// @indirect 0
// @calls 004BE460, 004FC14C
uint32_t safeseh_handler_004F9384(uint32_t self, uint32_t in_ebx, uint32_t a0)
{
    double _fp0 = guest_undefined();
    uint32_t esp_after_call4 = guest_undefined();
    uint32_t ecx_clobber = guest_undefined();
    uint32_t r8 = guest_undefined();
    uint32_t t5 = guest_undefined();
    uint32_t v_m4;
    (void)a0;
    v_m4 = _fp0;
    sub_004BE460(self, self);
    gmem<uint32_t>(esp_after_call4 + -4) = _fp0;
    sub_004BE460(in_ebx + 0x68, ecx_clobber);
    return sub_004FC14C();
}
// 0x004FC258 - safeseh_handler_004FC258
// @lift 004FC258
// @branches 0
// @indirect 0
// @calls 004C1FC0, 004FC4AF
uint32_t safeseh_handler_004FC258(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t a1)
{
    double _fp0 = guest_undefined();
    double _fp1 = guest_undefined();
    double _fp2 = guest_undefined();
    double _fp3 = guest_undefined();
    uint32_t t10;
    uint32_t t11;
    uint32_t t12;
    uint32_t t13;
    uint32_t esp_after_call6 = guest_undefined();
    uint32_t esp_after_call7 = guest_undefined();
    uint32_t esp_after_call8 = guest_undefined();
    uint32_t r18 = guest_undefined();
    uint32_t v_m4;
    uint32_t v_m8;
    uint32_t v_mC;
    (void)in_esi;
    t10 = gmem<uint32_t>(in_eax);
    t11 = field<uint32_t>(in_eax, 0x4);
    v_m4 = _fp0;
    field<uint32_t>(a1, 0xffffffe4) = t10;
    t12 = field<uint32_t>(in_eax, 0x8);
    v_m8 = _fp1;
    field<uint32_t>(a1, 0xffffffe8) = t11;
    t13 = field<uint32_t>(in_eax, 0xc);
    v_mC = _fp2;
    field<uint32_t>(a1, 0xffffffec) = t12;
    field<uint32_t>(a1, 0xfffffff0) = t13;
    sub_004C1FC0(t12);
    field<uint32_t>(in_ebx, 0xbc) = _fp0;
    gmem<uint32_t>(esp_after_call6 + 8) = _fp1;
    gmem<uint32_t>(esp_after_call6 + 4) = _fp2;
    gmem<uint32_t>(esp_after_call6) = _fp3;
    sub_004C1FC0();
    field<uint32_t>(in_ebx, 0xc0) = _fp0;
    gmem<uint32_t>(esp_after_call7 + 8) = _fp1;
    gmem<uint32_t>(esp_after_call7 + 4) = _fp2;
    gmem<uint32_t>(esp_after_call7) = _fp3;
    sub_004C1FC0();
    field<uint32_t>(in_ebx, 0xc4) = _fp0;
    gmem<uint32_t>(esp_after_call8 + 8) = _fp1;
    gmem<uint32_t>(esp_after_call8 + 4) = _fp2;
    gmem<uint32_t>(esp_after_call8) = _fp3;
    sub_004C1FC0();
    field<uint32_t>(in_ebx, 0xc8) = _fp0;
    return sub_004FC4AF();
}
    }
}
