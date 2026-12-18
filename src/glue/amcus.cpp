// ---------------------------------------------------------------------------
// amcus.cpp - reconstructed glue sources, group "amcus" (2 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/amcus.h"
namespace mkdx {
    namespace glue {
// 0x00802B80 - amcus_update_gate_00802B80
// symbol-map: likely
// Runs the AMCUS version/update gate against the installed server data.
// @lift 00802B80
// @this ecx
// @branches 5
// @indirect 0
// @calls 00401460, 004013E0
uint32_t amcus_update_gate_00802B80(uint32_t self, uint32_t in_esi, uint32_t a1)
{
    uint32_t r7;
    uint32_t r8;
    uint32_t fpu_top = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t fpu_sw;
    uint32_t _ft0;
    uint32_t cpu_st = guest_undefined();
    uint32_t v_m8;
    double _fp0;
    double _fp1;
    r7 = sub_00401460(self, g_00EC29FC, in_esi, self, a1);
    if ((uint8_t)r7 != 0) {
        if (gmem<uint8_t>(g_00EC29FC) != 0) {
            r8 = sub_004013E0(g_00EC29FC);
            if ((uint8_t)r8 != 0) goto L_00802BCF;
            _ft0 = fpu_top;
            _fp0 = 0.0;
            fpu_sw = fcompare(_fp0, field<uint32_t>(g_00EC29FC, 0x10));
            if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
                _ft0 = _ft0 + 7 & 7;
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                _fp1 = field<uint32_t>(g_00EC29FC, 0x10);
            }
            _ft0 = _ft0 + 7 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            v_m8 = _fp0;
            _fp1 = _fp0;
            fpu_sw = fcompare(_fp1, g_00A178D0);
            if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 1) != 0) goto L_00802BCF;
        }
        return eax_unk & 0xFFFFFF00 | 1;
    }
    return eax_unk & 0xFFFFFF00;
    L_00802BCF:;
}
// 0x00802BE0 - amcus_update_apply_00802BE0
// symbol-map: likely
// Applies a pending AMCUS update after the update-apply gate and the version gate.
// @lift 00802BE0
// @branches 5
// @indirect 1
// @calls 00802C60, 00802B80, 008C68A1
uint32_t amcus_update_apply_00802BE0(uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t r16;
    uint32_t v_mBC = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t r17;
    uint32_t r18;
    uint32_t ebp_unk = guest_undefined();
    uint32_t v_m8;
    (void)a0;
    v_m8 = g_00A57ABC ^ frame;
    if (gmem<uint8_t>(g_00EC29FC) != 0) {
        r16 = invoke(field<uint32_t>(field<uint32_t>(g_00EC29FC, 0x4), 0x24), field<uint32_t>(g_00EC29FC, 0x4), frame - 0xD0);
        if ((uint8_t)(r16 & 0xFFFFFF00 | v_mBC != 0 & 0xFF) == 0) goto L_00802C43;
        if ((uint8_t)eax_unk == 1) {
            r17 = sub_00802C60();
            if ((uint8_t)r17 != 0) goto L_00802C33;
            r18 = sub_00802B80();
            if ((uint8_t)r18 != 0) goto L_00802C43;
        }
    return sub_008C68A1(field<uint32_t>(ebp_unk, 0xfffffffc) ^ ebp_unk);
    }
    return sub_008C68A1(field<uint32_t>(ebp_unk, 0xfffffffc) ^ ebp_unk);
    L_00802C33:;
    L_00802C43:;
}
    }
}
