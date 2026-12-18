// ---------------------------------------------------------------------------
// thunk.cpp - reconstructed runtime sources, group "thunk" (14 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/runtime/thunk.h"
namespace mkdx {
    namespace runtime {
// 0x004BFE10 - menu__helper_004BFE10
// @lift 004BFE10
// @this ecx
// @branches 5
// @indirect 0
// @calls 008F1C06, 008F1BD6
uint32_t sub_004BFE10(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a4)
{
    double _fp0 = guest_undefined();
    double _fp1 = guest_undefined();
    double _fp2 = guest_undefined();
    double _fp3 = guest_undefined();
    double _fp4 = guest_undefined();
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t fpu_sw = guest_undefined();
    uint32_t esp_after_call10 = guest_undefined();
    uint32_t r10;
    uint32_t esp_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t esp_after_call11 = guest_undefined();
    uint32_t r11;
    uint32_t esp_after_call12 = guest_undefined();
    uint32_t r12;
    (void)in_esi;
    (void)in_edi;
    (void)a4;
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 0x20 + 0x10) = _fp0;
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 0x20 + 8) = _fp1;
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 0x20 + 0x18) = _fp2;
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 0x20 + 0x14) = _fp3;
    if (((uint8_t)((in_eax & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
        r10 = sub_008F1C06(self);
        gmem<uint32_t>(esp_after_call10 + 0x14) = _fp0;
        gmem<uint32_t>(esp_after_call10 + 0x14) = _fp1;
        if (((uint8_t)((r10 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
            field<uint32_t>(esp_unk, 0x10) = _fp0;
            field<uint32_t>(esp_unk, 0x8) = _fp2;
            field<uint32_t>(esp_unk, 0x18) = _fp1;
            goto L_004BFEC6;
        }
    }
    field<uint32_t>(esp_unk, 0x10) = _fp0;
    field<uint32_t>(esp_unk, 0x8) = _fp0;
    field<uint32_t>(esp_unk, 0x18) = _fp0;
    L_004BFEC6:;
    field<uint32_t>(esp_unk, 0xc) = _fp0;
    field<uint32_t>(esp_unk, 0x4) = _fp1;
    field<uint32_t>(esp_unk, 0x14) = _fp2;
    field<uint32_t>(esp_unk, 0x1c) = _fp3;
    if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
        r11 = sub_008F1C06();
        gmem<uint32_t>(esp_after_call11 + 0x1C) = _fp0;
        gmem<uint32_t>(esp_after_call11 + 0x1C) = _fp1;
        if (((uint8_t)((r11 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
            field<uint32_t>(esp_unk, 0xc) = _fp0;
            field<uint32_t>(esp_unk, 0x4) = _fp2;
            field<uint32_t>(esp_unk, 0x14) = _fp1;
            goto L_004BFF6B;
        }
    }
    field<uint32_t>(esp_unk, 0xc) = _fp0;
    field<uint32_t>(esp_unk, 0x4) = _fp0;
    field<uint32_t>(esp_unk, 0x14) = _fp0;
    L_004BFF6B:;
    field<uint32_t>(esp_unk, 0x1c) = _fp0;
    field<uint32_t>(esp_unk, 0x1c) = _fp4;
    if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
        r12 = sub_008F1BD6();
        gmem<uint32_t>(esp_after_call12 + 0x1C) = _fp0;
        gmem<uint32_t>(esp_after_call12 + 0x18) = _fp1;
        return r12;
    }
    field<uint32_t>(esp_unk, 0x18) = _fp1;
    return eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF;
}
// 0x00641570 - cos_table_refresh_00641570
// @lift 00641570
// @this ecx
// @branches 12
// @indirect 0
// @calls 008F1C00
uint32_t cos_table_refresh_00641570(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0)
{
    double _fp0 = guest_undefined();
    double _fp1 = guest_undefined();
    uint32_t esp_after_call6 = guest_undefined();
    uint32_t fpu_sw = guest_undefined();
    uint32_t esp_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t __pf__ = guest_undefined();
    uint32_t esp_after_call7 = guest_undefined();
    uint32_t r19;
    uint32_t esp_after_call8 = guest_undefined();
    uint32_t r20;
    uint32_t t16 = guest_undefined();
    uint32_t t17 = guest_undefined();
    uint32_t t18 = guest_undefined();
    (void)self;
    (void)in_esi;
    (void)in_edi;
    (void)a4;
    (void)a0;
    gmem<uint32_t>(esp_after_call6 + -8 + 4) = _fp0;
    if (!parity8((uint8_t)((in_eax & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 5)) {
        if (((uint8_t)(((in_eax & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
            goto L_006415BE;
        }
    }
    field<uint32_t>(esp_unk, 0x4) = _fp0;
    if (!parity8((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 5)) {
        if (((uint8_t)(((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
            goto L_006415EF;
        }
    }
    if (ecx_unk == eax_unk) {
    }
    field<uint32_t>(edi_unk, 0xc) = _fp0;
    if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
        if (!__pf__) {
            goto L_0064162A;
        }
    }
    field<uint32_t>(esp_unk, 0x4) = _fp0;
    r19 = sub_008F1C00();
    gmem<uint32_t>(esp_after_call7 + 4) = _fp0;
    field<uint32_t>(edi_unk, 0x8) = _fp1;
    if (((uint8_t)((r19 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
    }
    if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
    }
    if (ecx_unk == eax_unk) {
    }
    field<uint32_t>(edi_unk, 0x14) = _fp0;
    if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
        L_006416A4:;
        L_006416A6:;
        field<uint32_t>(esp_unk, 0x4) = _fp0;
        r20 = sub_008F1C00();
        gmem<uint32_t>(esp_after_call8 + 4) = _fp0;
        field<uint32_t>(edi_unk, 0x10) = _fp1;
        return r20;
    }
    if (((uint8_t)(((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) goto L_006416A4;
    goto L_006416A6;
    L_006415BE:;
    L_006415EF:;
    L_0064162A:;
}
// 0x00942F80 - thunk_variantclear_00942F80
// @lift 00942F80
// @branches 0
// @indirect 0
uint32_t thunk_variantclear_00942F80()
{
    uint32_t r2 = guest_undefined();
    return invoke(g_00943534, 0xA57A90);
}
    }
}
