// ---------------------------------------------------------------------------
// pac.cpp - reconstructed glue sources, group "pac" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/pac.h"
#include "mkdx/glue/ParameterAccessor.h"
#include "mkdx/glue/ParameterAccessorConditional.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x00884A60 - pac_node_descriptor_get_00884A60
// symbol-map: likely
// reads the 0x44-byte PAC node descriptor at index*17 dwords
// @lift 00884A60
// @branches 26
// @indirect 5
// @calls 00884670, 00855380, 00830CA0, 0088BE60, 0088DDE0, 00886520, 0088FE50, 00886910, 00887110, 008838D0, 008869C0, 0088BC70, 008834F0
uint32_t pac_node_descriptor_get_00884A60(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t arg_7, uint32_t a1, uint32_t a2)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t c = guest_undefined();
    uint32_t t145;
    uint32_t r147;
    uint32_t esi_unk = guest_undefined();
    uint32_t t149;
    uint32_t eax_unk = guest_undefined();
    uint32_t _jt;
    uint32_t r151;
    uint32_t v_m1C_unk = guest_undefined();
    uint32_t r153;
    uint32_t r154;
    uint32_t ecx_unk = guest_undefined();
    uint32_t r158;
    uint32_t edi_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t t163;
    uint32_t r169;
    uint32_t r176;
    uint32_t esp_unk = guest_undefined();
    uint32_t t187;
    uint32_t g_exceptionList;
    uint32_t v_m38;
    uint32_t v_m30;
    uint32_t v_m44;
    uint32_t v_m40;
    uint32_t v_m8;
    uint32_t v_m24;
    uint32_t v_m20;
    uint32_t v_m2C;
    uint32_t v_m28;
    uint32_t v_m1C;
    uint32_t v_m18;
    int64_t _p;
    (void)a4;
    g_exceptionList = frame - 12;
    t145 = field<uint32_t>(field<uint32_t>(a0, 0x10), 0x38) + ((c << a1) + a1) * 4;
    v_m38 = gmem<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x10), 0x38) + ((c << a1) + a1) * 4);
    v_m30 = t145;
    v_m44 = 0;
    v_m40 = 0;
    v_m8 = 0;
    v_m24 = 0;
    v_m20 = 0;
    v_m2C = 0xFFFFFFFF;
    v_m28 = 0xFFFFFFFF;
    sub_00884670(frame - 0x20, a0, a1, frame - 0x40, frame - 0x20, frame - 0x1C, frame - 0x28, frame - 0x24, g_00A57ABC ^ frame, in_edi, in_esi, in_ebx);
    r147 = sub_00855380(a0 + 0x1C, gmem<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x10), 0x34) + gmem<uint32_t>(t145) * 4));
    if ((uint8_t)r147 == 0) {
        v_m1C = (c << a0) + field<uint32_t>(a0, 0x5c);
    } else {
        v_m1C = 0;
    }
    t149 = field<uint32_t>(esi_unk, 0x1c);
    v_m18 = 0;
    arg_7 = 1;
    if (t149 <= 3) {
        _jt = gmem<uint32_t>(eax_unk * 4 + 0x884DEC);
        if (_jt == 0x884B2A) goto L_00884B2A;
        if (_jt == 0x884B75) {
            if (_jt == 0x884BDD) goto L_00884BDD;
    return invoke(_jt, a0, a1, arg_7, a2);
            L_00884B2A:;
            r151 = sub_00830CA0(0x58);
            a0 = r151;
            v_m8 = 1;
            if (r151 != 0) {
                sub_0088BE60(esi_unk, eax_unk, v_m1C_unk, frame - 0x40, field<uint32_t>(a0, 0x70));
                v_m8 = 0;
                arg_7 = field<uint32_t>(esi_unk, 0x1c) == 0;
                goto L_00884C25;
            }
            v_m8 = 0;
            arg_7 = field<uint32_t>(esi_unk, 0x1c) == 0;
        } else {
            r153 = sub_00830CA0(0x54);
            v_m18 = r153;
            v_m8 = 2;
            if (r153 == 0) {
                r154 = sub_0088DDE0(guest_undefined(), esi_unk, guest_undefined(), guest_undefined());
                v_m1C = r154;
            } else {
                v_m1C = 0;
            }
            v_m8 = 0;
            if (eax_unk != 0) {
            }
            sub_00886520(a1, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), a0, ecx_unk, field<uint32_t>(esi_unk, 0x28), a2, 0);
            v_m18 = v_m1C_unk;
            goto L_00884C28;
            L_00884BDD:;
            _p = field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x10), 0x2c), 0x1c) * field<uint32_t>(esi_unk, 0x24);
            r158 = sub_00830CA0(0x7C);
            a0 = r158;
            v_m8 = 3;
            if (r158 == 0) {
                sub_0088FE50(esi_unk, eax_unk, frame - 0x40, field<uint32_t>(a0, 0x70), edi_unk);
            }
            field<uint8_t>(ebp_unk, 0xfffffffc) = 0;
            field<uint8_t>(ebp_unk, 0xb) = 1;
        }
        field<uint32_t>(ebp_unk, 0xffffffec) = eax_unk;
    }
    _p = field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x10), 0x2c), 0x14) * field<uint32_t>(ebp_unk, 0xffffffcc);
    t163 = field<uint32_t>(ebp_unk, 0xffffffec);
    field<uint32_t>(field<uint32_t>(ebp_unk, 0xffffffec), 0x38) = _p + field<uint32_t>(field<uint32_t>(a0, 0x10), 0x30);
    field<uint32_t>(ebp_unk, 0xffffffe8) = edi_unk * 8 - edi_unk + (edi_unk * 8 - edi_unk) + (edi_unk * 8 - edi_unk + (edi_unk * 8 - edi_unk)) + (edi_unk * 8 - edi_unk + (edi_unk * 8 - edi_unk) + (edi_unk * 8 - edi_unk + (edi_unk * 8 - edi_unk)));
    sub_00886910(t163);
    if (field<uint32_t>(ebp_unk, 0xffffffe4) != 0) {
        sub_00886520(field<uint32_t>(ebp_unk, 0xc), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), a0, field<uint32_t>(ebp_unk, 0xffffffd8), field<uint32_t>(ebp_unk, 0xffffffdc), field<uint32_t>(ebp_unk, 0x10), field<uint32_t>(ebp_unk, 0xffffffe0));
    }
    if (field<uint8_t>(ebp_unk, 0xb) != 0) {
        sub_00887110(field<uint32_t>(ebp_unk, 0xffffffe8));
    }
    field<uint32_t>(ebp_unk, 0xffffffc8) = 0;
    field<uint32_t>(ebp_unk, 0xffffffcc) = 0;
    field<uint8_t>(ebp_unk, 0xfffffffc) = 4;
    if ((int32_t)field<uint32_t>(esi_unk, 0x4) < 0) {
        r169 = sub_008838D0(field<uint32_t>(esi_unk, 0x8), gmem<uint32_t>(gmem<uint32_t>(a0) + (field<uint32_t>(esi_unk, 0x4) * 8 - field<uint32_t>(esi_unk, 0x4) + (field<uint32_t>(esi_unk, 0x4) * 8 - field<uint32_t>(esi_unk, 0x4)) + (field<uint32_t>(esi_unk, 0x4) * 8 - field<uint32_t>(esi_unk, 0x4) + (field<uint32_t>(esi_unk, 0x4) * 8 - field<uint32_t>(esi_unk, 0x4))) + (field<uint32_t>(esi_unk, 0x4) * 8 - field<uint32_t>(esi_unk, 0x4) + (field<uint32_t>(esi_unk, 0x4) * 8 - field<uint32_t>(esi_unk, 0x4)) + (field<uint32_t>(esi_unk, 0x4) * 8 - field<uint32_t>(esi_unk, 0x4) + (field<uint32_t>(esi_unk, 0x4) * 8 - field<uint32_t>(esi_unk, 0x4))))) * 1 + 8), field<uint32_t>(esi_unk, 0x8));
        if (field<uint32_t>(r169, 0x4) != 0) {
            ++gmem<uint32_t>(eax_unk);
        }
        field<uint32_t>(ebp_unk, 0xffffffc8) = ecx_unk;
        field<uint32_t>(ebp_unk, 0xffffffcc) = eax_unk;
        field<uint8_t>(ebp_unk, 0xfffffffc) = 4;
        sub_008869C0();
        field<uint32_t>(field<uint32_t>(ebp_unk, 0xffffffec), 0x24) = gmem<uint32_t>(edi_unk + gmem<uint32_t>(a0) * 1 + 8);
    } else {
        r176 = sub_00830CA0(0x44);
        if (r176 == 0) {
            sub_0088BC70();
        }
        sub_00886910();
        if (gmem<uint32_t>(field<uint32_t>(a0, 0x7c) + (field<uint32_t>(ebp_unk, 0x10) + field<uint32_t>(ebp_unk, 0x10) + (field<uint32_t>(ebp_unk, 0x10) + field<uint32_t>(ebp_unk, 0x10)) + (field<uint32_t>(ebp_unk, 0x10) + field<uint32_t>(ebp_unk, 0x10) + (field<uint32_t>(ebp_unk, 0x10) + field<uint32_t>(ebp_unk, 0x10)))) * 1 + 4) != 0) {
            ++gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(a0, 0x7c) + (field<uint32_t>(ebp_unk, 0x10) + field<uint32_t>(ebp_unk, 0x10) + (field<uint32_t>(ebp_unk, 0x10) + field<uint32_t>(ebp_unk, 0x10)) + (field<uint32_t>(ebp_unk, 0x10) + field<uint32_t>(ebp_unk, 0x10) + (field<uint32_t>(ebp_unk, 0x10) + field<uint32_t>(ebp_unk, 0x10)))) * 1 + 4));
        }
        field<uint32_t>(ebp_unk, 0xffffffc8) = ecx_unk;
        field<uint32_t>(ebp_unk, 0xffffffcc) = eax_unk;
    }
    field<uint32_t>(ebp_unk, 0xc) = esp_unk - 8;
    gmem<uint32_t>(esp_unk - 8) = edi_unk;
    gmem<uint32_t>(esp_unk - 8 + 4) = esi_unk;
    if (esi_unk != 0) {
        ++gmem<uint32_t>(esi_unk);
    }
    sub_008834F0(gmem<uint32_t>(gmem<uint32_t>(a0) + field<uint32_t>(ebp_unk, 0xffffffe8) + 8));
    field<uint8_t>(ebp_unk, 0xfffffffc) = 0;
    if (esi_unk != 0) {
        --gmem<uint32_t>(esi_unk);
        if (esi_unk != 0) goto L_00884D9D;
        if (edi_unk != 0) {
            invoke(gmem<uint32_t>(gmem<uint32_t>(edi_unk)), 1);
        }
        if (gmem<uint32_t>(esi_unk) != 0) goto L_00884D9D;
        if (field<uint32_t>(esi_unk, 0x4) != 0) goto L_00884D9D;
        --g_00EAF02C;
        free(esi_unk);
    }
    field<uint32_t>(ebp_unk, 0xfffffffc) = 0xFFFFFFFF;
    if (field<uint32_t>(ebp_unk, 0xffffffc4) != 0) {
        t187 = field<uint32_t>(ebp_unk, 0xffffffc4);
        --field<uint32_t>(ebp_unk, 0xffffffc4);
        if (gmem<uint32_t>(t187) != 0) goto L_00884DD8;
        if (field<uint32_t>(ebp_unk, 0xffffffc0) != 0) {
            invoke(field<uint32_t>(ebp_unk, 0xffffffc0), 1);
        }
        if (gmem<uint32_t>(esi_unk) != 0) goto L_00884DD8;
        if (field<uint32_t>(esi_unk, 0x4) != 0) goto L_00884DD8;
        --g_00EAF02C;
        free(esi_unk);
    }
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return guest_undefined();
    L_00884C25:;
    L_00884C28:;
    L_00884D9D:;
    L_00884DD8:;
}
    }
}
