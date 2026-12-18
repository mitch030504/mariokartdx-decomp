// ---------------------------------------------------------------------------
// line.cpp - reconstructed glue sources, group "line" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/line.h"
namespace mkdx {
    namespace glue {
// 0x008487A0 - line_strip_build_008487A0
// symbol-map: likely
// Line-strip vertex build: transforms the point list (mat4_mul, vec3_transform_affine, cos/sin)
//   and submits it through draw_point_line_list.
// @lift 008487A0
// @branches 8
// @indirect 0
// @calls 00849C90, 0061EE60, 00837A60, 0041F220, 008C6920, 008F1BFA, 008F1C00, 004188E0, 0040F960, 00837CA0, 0040F9C0, 00848400, 008C69E3, 008C68A1
uint32_t line_strip_build_008487A0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a9, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a15, uint32_t a16, uint32_t a17)
{
    uint32_t esp_after_call42 = guest_undefined();
    uint32_t r71;
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t esp_after_call45 = guest_undefined();
    uint32_t ecx_clobber = guest_undefined();
    uint32_t fpu_top = guest_undefined();
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0;
    uint32_t esp_after_call46 = guest_undefined();
    uint32_t esp_after_call47 = guest_undefined();
    uint32_t esp_unk = guest_undefined();
    uint32_t esp_after_call48 = guest_undefined();
    uint32_t esp_after_call49 = guest_undefined();
    uint32_t esp_after_call50 = guest_undefined();
    uint32_t __df__ = guest_undefined();
    uint32_t _n = guest_undefined();
    uint32_t r78;
    uint32_t _cb = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t esp_after_call51 = guest_undefined();
    uint32_t r85;
    uint32_t esp_after_call52 = guest_undefined();
    uint32_t r86;
    uint32_t ebx_unk = guest_undefined();
    uint32_t esp_after_call53 = guest_undefined();
    uint32_t t90;
    uint32_t eax_unk = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t esp_after_call55 = guest_undefined();
    uint32_t g_exceptionList;
    double _fp0;
    double _fp1;
    double _fp2;
    double _fp3;
    double _fp4;
    double _fp5;
    double _fp6;
    gmem<uint32_t>(esp_after_call42 + -12 - 0x2B0 + 0x2A8) = g_00A57ABC ^ esp_after_call42 + -12 - 0x2B0;
    g_exceptionList = esp_after_call42 + -16 + 0x2C0;
    _fp0 = a1;
    gmem<uint32_t>(esp_after_call42 + -16 + 0x20) = f2u(_fp0);
    gmem<uint32_t>(esp_after_call42 + -16 + 0x24) = a0;
    gmem<uint32_t>(esp_after_call42 + -16 + 0x2C) = a15;
    gmem<uint32_t>(esp_after_call42 + -16 + 0x34) = a17;
    gmem<uint32_t>(esp_after_call42 + -16 + 0x30) = a16;
    r71 = sub_00849C90(esp_after_call42 + -16 + 0x5C, g_00A57ABC ^ esp_after_call42 + -12, in_edi, in_esi, in_ebx, g_exceptionList, 0x8F6866, 0xFFFFFFFF, a9);
    sub_0061EE60(r71);
    sub_00837A60(frame + 0x14);
    _fp0 = g_00A17890;
    _fp0 = _fp0 - g_00A176A0;
    gmem<uint32_t>(esp_after_call45 + -4 + 0x18) = f2u(_fp0);
    _fp1 = gmem<uint32_t>(esp_after_call45 + -4 + 0x18);
    gmem<uint32_t>(esp_after_call45 + -4) = f2u(_fp1);
    sub_0041F220(ecx_clobber);
    _ft0 = fpu_top;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    gmem<uint32_t>(esp_after_call46 + 4 + 0x28) = f2u(_fp0);
    sub_008C6920(esp_after_call46 + -16 + 0x144, esp_after_call46 + -16 + 0x144, 12, 0x20, 0x431230, 0x625D90);
    gmem<uint32_t>(esp_after_call47 + 0x2C8) = 0;
    gmem<uint32_t>(esp_after_call47 + 0x18) = 0;
    do {
        _ft0 = _ft0 + 1 & 7;
        _fp0 = field<uint32_t>(esp_unk, 0x18);
        _fp0 = _fp0 / g_00A17E78;
        _fp0 = _fp0 * field<uint32_t>(esp_unk, 0x28);
        _fp0 = _fp0 + g_00A176A0;
        field<uint32_t>(esp_unk, 0x14) = f2u(_fp0);
        _fp1 = field<uint32_t>(esp_unk, 0x14);
        sub_008F1BFA();
        _ft0 = _ft0 + 7 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        gmem<uint32_t>(esp_after_call48 + 0x10) = f2u(_fp0);
        _fp1 = gmem<uint32_t>(esp_after_call48 + 0x10);
        gmem<uint32_t>(esp_after_call48 + 0x1C) = f2u(_fp1);
        _fp2 = gmem<uint32_t>(esp_after_call48 + 0x14);
        sub_008F1C00();
        _ft0 = _ft0 + 7 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        gmem<uint32_t>(esp_after_call49 + 0x10) = f2u(_fp0);
        _fp1 = gmem<uint32_t>(esp_after_call49 + 0x10);
        gmem<uint32_t>(esp_after_call49 + 0x10) = f2u(_fp1);
        _fp2 = 0.0;
        gmem<uint32_t>(esp_after_call49 + -4 + 0xF0) = f2u(_fp2);
        gmem<uint32_t>(esp_after_call49 + -4 + 0xEC) = f2u(_fp2);
        gmem<uint32_t>(esp_after_call49 + -4 + 0xE8) = f2u(_fp2);
        gmem<uint32_t>(esp_after_call49 + -4 + 0xE4) = f2u(_fp2);
        gmem<uint32_t>(esp_after_call49 + -4 + 0xDC) = f2u(_fp2);
        gmem<uint32_t>(esp_after_call49 + -4 + 0xD4) = f2u(_fp2);
        gmem<uint32_t>(esp_after_call49 + -4 + 0xD0) = f2u(_fp2);
        gmem<uint32_t>(esp_after_call49 + -4 + 0xC8) = f2u(_fp2);
        gmem<uint32_t>(esp_after_call49 + -4 + 0xC4) = f2u(_fp2);
        gmem<uint32_t>(esp_after_call49 + -4 + 0xBC) = f2u(_fp2);
        _fp3 = 1.0;
        gmem<uint32_t>(esp_after_call49 + -4 + 0xF4) = f2u(_fp3);
        gmem<uint32_t>(esp_after_call49 + -4 + 0xCC) = f2u(_fp3);
        _fp4 = gmem<uint32_t>(esp_after_call49 + -4 + 0x14);
        gmem<uint32_t>(esp_after_call49 + -4 + 0xB8) = f2u(_fp4);
        _fp5 = gmem<uint32_t>(esp_after_call49 + -4 + 0x20);
        _fp6 = _fp5;
        _fp6 = -_fp6;
        gmem<uint32_t>(esp_after_call49 + -4 + 0xC0) = f2u(_fp6);
        gmem<uint32_t>(esp_after_call49 + -4 + 0xD8) = f2u(_fp5);
        gmem<uint32_t>(esp_after_call49 + -4 + 0xE0) = f2u(_fp4);
        r78 = sub_004188E0(esp_after_call49 + -4 + 0x78, esp_after_call49 + 0xB4);
        _fp0 = gmem<uint32_t>(esp_after_call50 + 0x20);
        if (!__df__) {
            if (_n) {
                if (esp_after_call50 + 0xB4 - r78 >= _cb && r78 - (esp_after_call50 + 0xB4) >= _cb) {
                    guest_memcpy(esp_after_call50 + 0xB4, r78, _cb);
                }
                __l_loop82:;
                if (_n) {
                    gmem<uint32_t>(esp_after_call50 + 0xB4 + _cb) = gmem<uint32_t>(r78 + _cb);
                    goto __l_loop82;
                }
            }
        }
        __l_loop83:;
        if (0) {
            gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esi_unk);
            goto __l_loop83;
        }
        gmem<uint32_t>(esp_after_call50 + -4) = f2u(_fp0);
        sub_0040F960(esp_after_call50 + -4 + 0x3C, ecx_unk);
        r85 = sub_00837CA0(esp_after_call51 + 0xB4, esp_after_call51 + 0xB4);
        r86 = sub_0040F9C0(r85, esp_after_call52 + 0x2C);
        gmem<uint32_t>(ebx_unk) = gmem<uint32_t>(r86);
        field<uint32_t>(ebx_unk, 0x4) = field<uint32_t>(r86, 0x4);
        field<uint32_t>(ebx_unk, 0x8) = field<uint32_t>(r86, 0x8);
        t90 = gmem<uint32_t>(esp_after_call53 + 0x18) + 1;
        ++gmem<uint32_t>(esp_after_call53 + 0x18);
    } while ((int32_t)t90 < 0x20);
    do {
        if ((int32_t)(eax_unk + 1 & 0x8000001F) >= 0) goto L_008489E1;
        L_008489E1:;
        sub_00848400(eax_unk + eax_unk * 2, ebx_unk, esp_after_call0 + -8 + (eax_unk + eax_unk * 2) * 4 + 0x13C, a2, a2);
    } while ((int32_t)esi_unk < 0x20);
    gmem<uint32_t>(esp_after_call0 + -16 + 0x2D8) = 0xFFFFFFFF;
    sub_008C69E3(esp_after_call0 + -12 + 0x140, 12, 0x20, 0x625D90);
    g_exceptionList = gmem<uint32_t>(esp_after_call55 + 0x2C0);
    return sub_008C68A1(gmem<uint32_t>(esp_after_call55 + 16 + 0x2A8) ^ esp_after_call55 + 16);
}
    }
}
