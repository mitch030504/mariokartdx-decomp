// ---------------------------------------------------------------------------
// msg_kp_water.cpp - reconstructed glue sources, group "msg_kp_water" (2 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/msg_kp_water.h"
namespace mkdx {
    namespace glue {
// 0x0085AC70 - msg_kp_water__helper_0085AC70
// symbol-map: likely
// Water effect helper: recursive walk of +0x8..+0x3C; called from msg_kp_water 0085E550.
// @lift 0085AC70
// @this ecx
// @branches 12
// @indirect 0
// @calls 0085AC70
uint32_t sub_0085AC70(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a6, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)
{
    uint32_t eax_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t v_m8;
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a6;
    if (field<uint32_t>(a0, 0x38) != 0) {
        if (field<uint32_t>(a0, 0x38) == 0) goto L_0085AC8E;
        do {
        } while (gmem<uint32_t>(field<uint32_t>(a0, 0x38) + (eax_unk + 1) * 4) != 0);
    }
    v_m8 = eax_unk;
    if (eax_unk <= 0) {
        do {
            if (gmem<uint32_t>(a3) < gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(a0, 0x38) + ecx_unk * 4) + 0x1C)) goto L_0085ACAB;
            L_0085ACAB:;
            gmem<uint32_t>(a3) = gmem<uint32_t>(eax_unk);
            if (gmem<uint32_t>(a4) < gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(a0, 0x38) + ecx_unk * 4) + 4)) goto L_0085ACC3;
            L_0085ACC3:;
            gmem<uint32_t>(a4) = gmem<uint32_t>(eax_unk);
        } while (ecx_unk + 1 < eax_unk);
    }
    gmem<uint32_t>(a2) += eax_unk;
    if (field<uint32_t>(a0, 0x3c) != 0) {
        if (field<uint32_t>(a0, 0x3c) == 0) goto L_0085ACED;
        do {
        } while (gmem<uint32_t>(field<uint32_t>(a0, 0x3c) + (edi_unk + 1) * 4) != 0);
    }
    if ((int32_t)edi_unk > 0) {
        goto L_0085AD06;
        do {
            L_0085AD06:;
            sub_0085AC70(a0, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), gmem<uint32_t>(field<uint32_t>(a0, 0x3c) + esi_unk * 4), a1, a2, a3, a4);
        } while ((int32_t)(esi_unk + 1) < (int32_t)edi_unk);
        gmem<uint32_t>(a1) += edi_unk;
    return guest_undefined();
    }
    gmem<uint32_t>(a1) += edi_unk;
    return a1;
    L_0085AC8E:;
    L_0085ACED:;
}
// 0x0085AD40 - msg_kp_water__helper_0085AD40
// symbol-map: likely
// Water effect setup (0x470 bytes): calls 0085A660 and fills +0x2..+0x44; only caller
//   msg_kp_water.
// @lift 0085AD40
// @this ecx
// @branches 43
// @indirect 0
// @calls 0085A660
uint32_t sub_0085AD40(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4)
{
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
    double _fp10;
    double _fp11;
    double _fp12;
    double _fp13;
    double _fp14;
    double _fp15;
    double _fp16;
    uint32_t eax_unk = guest_undefined();
    uint32_t fpu_sw;
    uint32_t ecx_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t t188;
    uint32_t t189;
    uint32_t c = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t v_m8;
    sub_0085A660(self, in_ebx, self, a4);
    if (field<uint8_t>(in_edi, 0x4) != 0) {
        field<uint32_t>(in_esi, 0x4) = 1;
    } else {
        if (field<uint32_t>(in_edi, 0x8) == 0x405) {
            field<uint32_t>(in_esi, 0x4) = 3;
            goto L_0085AD8A;
        }
        if (field<uint32_t>(in_edi, 0x8) == 0x404) {
            field<uint32_t>(in_esi, 0x4) = 2;
            goto L_0085AD8A;
        }
        if (field<uint32_t>(in_edi, 0x8) != 0x408) goto L_0085AD8A;
        gmem<uint8_t>(in_esi) = 0;
    }
    if (field<uint8_t>(in_edi, 0xc) != 1) {
        field<uint8_t>(in_esi, 0x8) = 1;
    } else {
        field<uint8_t>(in_esi, 0x8) = 0;
    }
    if (field<uint32_t>(in_edi, 0x10) != 0x200) {
        field<uint32_t>(in_esi, 0xc) = 1;
    } else {
        if (field<uint32_t>(in_edi, 0x10) == 0x201) {
            field<uint32_t>(in_esi, 0xc) = 2;
            goto L_0085AE1B;
        }
        if (field<uint32_t>(in_edi, 0x10) == 0x202) {
            field<uint32_t>(in_esi, 0xc) = 3;
            goto L_0085AE1B;
        }
        if (field<uint32_t>(in_edi, 0x10) == 0x203) {
            field<uint32_t>(in_esi, 0xc) = 4;
            goto L_0085AE1B;
        }
        if (field<uint32_t>(in_edi, 0x10) == 0x204) {
            field<uint32_t>(in_esi, 0xc) = 5;
            goto L_0085AE1B;
        }
        if (field<uint32_t>(in_edi, 0x10) == 0x205) {
            field<uint32_t>(in_esi, 0xc) = 6;
            goto L_0085AE1B;
        }
        if (field<uint32_t>(in_edi, 0x10) == 0x206) {
            field<uint32_t>(in_esi, 0xc) = 7;
            goto L_0085AE1B;
        }
        if (field<uint32_t>(in_edi, 0x10) != 0x207) goto L_0085AE1B;
        field<uint32_t>(in_esi, 0xc) = 8;
    }
    _fp0 = field<uint32_t>(in_edi, 0x14);
    field<uint32_t>(in_esi, 0x10) = f2u(_fp0);
    if (field<uint8_t>(in_edi, 0x18) != 1) {
        field<uint8_t>(in_esi, 0x14) = 1;
    } else {
        field<uint8_t>(in_esi, 0x14) = 0;
    }
    if (field<uint32_t>(in_edi, 0x1c) != 0) {
        field<uint32_t>(in_esi, 0x18) = 1;
    } else {
        if (field<uint32_t>(in_edi, 0x1c) == 1) {
            field<uint32_t>(in_esi, 0x18) = 2;
            goto L_0085AEE3;
        }
        if (field<uint32_t>(in_edi, 0x1c) == 0x300) {
            field<uint32_t>(in_esi, 0x18) = 3;
            goto L_0085AEE3;
        }
        if (field<uint32_t>(in_edi, 0x1c) == 0x301) {
            field<uint32_t>(in_esi, 0x18) = 4;
            goto L_0085AEE3;
        }
        if (field<uint32_t>(in_edi, 0x1c) == 0x302) {
            field<uint32_t>(in_esi, 0x18) = 5;
            goto L_0085AEE3;
        }
        if (field<uint32_t>(in_edi, 0x1c) == 0x303) {
            field<uint32_t>(in_esi, 0x18) = 6;
            goto L_0085AEE3;
        }
        if (field<uint32_t>(in_edi, 0x1c) == 0x304) {
            field<uint32_t>(in_esi, 0x18) = 7;
            goto L_0085AEE3;
        }
        if (field<uint32_t>(in_edi, 0x1c) == 0x305) {
            field<uint32_t>(in_esi, 0x18) = 8;
            goto L_0085AEE3;
        }
        if (field<uint32_t>(in_edi, 0x1c) == 0x306) {
            field<uint32_t>(in_esi, 0x18) = 9;
            goto L_0085AEE3;
        }
        if (field<uint32_t>(in_edi, 0x1c) == 0x307) {
            field<uint32_t>(in_esi, 0x18) = 10;
            goto L_0085AEE3;
        }
        if (field<uint32_t>(in_edi, 0x1c) != 0x308) goto L_0085AEE3;
        field<uint32_t>(in_esi, 0x18) = 11;
    }
    if (field<uint32_t>(in_edi, 0x20) != 0) {
        field<uint32_t>(in_esi, 0x1c) = 1;
    } else {
        if (field<uint32_t>(in_edi, 0x20) == 1) {
            field<uint32_t>(in_esi, 0x1c) = 2;
            goto L_0085AF8D;
        }
        if (field<uint32_t>(in_edi, 0x20) == 0x300) {
            field<uint32_t>(in_esi, 0x1c) = 3;
            goto L_0085AF8D;
        }
        if (field<uint32_t>(in_edi, 0x20) == 0x301) {
            field<uint32_t>(in_esi, 0x1c) = 4;
            goto L_0085AF8D;
        }
        if (field<uint32_t>(in_edi, 0x20) == 0x302) {
            field<uint32_t>(in_esi, 0x1c) = 5;
            goto L_0085AF8D;
        }
        if (field<uint32_t>(in_edi, 0x20) == 0x303) {
            field<uint32_t>(in_esi, 0x1c) = 6;
            goto L_0085AF8D;
        }
        if (field<uint32_t>(in_edi, 0x20) == 0x304) {
            field<uint32_t>(in_esi, 0x1c) = 7;
            goto L_0085AF8D;
        }
        if (field<uint32_t>(in_edi, 0x20) == 0x305) {
            field<uint32_t>(in_esi, 0x1c) = 8;
            goto L_0085AF8D;
        }
        if (field<uint32_t>(in_edi, 0x20) == 0x306) {
            field<uint32_t>(in_esi, 0x1c) = 9;
            goto L_0085AF8D;
        }
        if (field<uint32_t>(in_edi, 0x20) == 0x307) {
            field<uint32_t>(in_esi, 0x1c) = 8;
            goto L_0085AF8D;
        }
        if (field<uint32_t>(in_edi, 0x20) != 0x308) goto L_0085AF8D;
        field<uint32_t>(in_esi, 0x1c) = 11;
    }
    field<uint32_t>(in_esi, 0x20) = field<uint8_t>(in_edi, 0x24) == 1 & 0xFF;
    if (field<uint8_t>(in_edi, 0x25) != 1) {
        field<uint8_t>(in_esi, 0x24) = 1;
    } else {
        field<uint8_t>(in_esi, 0x24) = 0;
    }
    field<uint8_t>(in_esi, 0x25) = (uint8_t)(field<uint8_t>(in_edi, 0x26) == 1 & 0xFF);
    _fp0 = field<uint32_t>(in_edi, 0x28);
    field<uint32_t>(in_esi, 0x38) = f2u(_fp0);
    _fp1 = field<uint32_t>(in_edi, 0x2c);
    field<uint32_t>(in_esi, 0x3c) = f2u(_fp1);
    _fp2 = field<uint32_t>(in_edi, 0x30);
    field<uint32_t>(in_esi, 0x40) = f2u(_fp2);
    _fp3 = field<uint32_t>(in_edi, 0x34);
    field<uint32_t>(in_esi, 0x44) = f2u(_fp3);
    _fp4 = field<uint32_t>(in_edi, 0x38);
    field<uint32_t>(in_esi, 0x28) = f2u(_fp4);
    _fp5 = field<uint32_t>(in_edi, 0x3c);
    field<uint32_t>(in_esi, 0x2c) = f2u(_fp5);
    _fp6 = field<uint32_t>(in_edi, 0x40);
    field<uint32_t>(in_esi, 0x30) = f2u(_fp6);
    _fp7 = field<uint32_t>(in_edi, 0x44);
    field<uint32_t>(in_esi, 0x34) = f2u(_fp7);
    _fp8 = field<uint32_t>(in_edi, 0x48);
    field<uint32_t>(in_esi, 0x48) = f2u(_fp8);
    _fp9 = field<uint32_t>(in_edi, 0x4c);
    field<uint32_t>(in_esi, 0x4c) = f2u(_fp9);
    _fp10 = field<uint32_t>(in_edi, 0x50);
    field<uint32_t>(in_esi, 0x50) = f2u(_fp10);
    _fp11 = field<uint32_t>(in_edi, 0x54);
    field<uint32_t>(in_esi, 0x54) = f2u(_fp11);
    _fp12 = field<uint32_t>(in_edi, 0x58);
    _fp12 = _fp12 * field<uint32_t>(in_edi, 0x64);
    field<uint32_t>(in_esi, 0x58) = f2u(_fp12);
    _fp13 = field<uint32_t>(in_edi, 0x5c);
    _fp13 = _fp13 * field<uint32_t>(in_edi, 0x64);
    field<uint32_t>(in_esi, 0x5c) = f2u(_fp13);
    _fp14 = field<uint32_t>(in_edi, 0x60);
    _fp14 = _fp14 * field<uint32_t>(in_edi, 0x64);
    field<uint32_t>(in_esi, 0x60) = f2u(_fp14);
    _fp15 = 1.0;
    field<uint32_t>(in_esi, 0x64) = f2u(_fp15);
    v_m8 = _fp15;
    _fp16 = field<uint32_t>(in_edi, 0x68);
    fpu_sw = fcompare(_fp16, g_00A176D0);
    if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_0085B033;
    L_0085B033:;
    _fp0 = gmem<uint32_t>(ecx_unk);
    field<uint32_t>(in_esi, 0x68) = f2u(_fp0);
    if (((uint8_t)ebx_unk & 2) == 0) {
        t188 = field<uint32_t>(in_edi, 0x9c);
        field<uint8_t>(in_esi, 0x6c) = 1;
        _fp0 = gmem<uint32_t>(t188);
        field<uint32_t>(in_esi, 0x70) = f2u(_fp0);
        _fp1 = field<uint32_t>(t188, 0x4);
        field<uint32_t>(in_esi, 0x74) = f2u(_fp1);
    } else {
        field<uint8_t>(in_esi, 0x6c) = 0;
    }
    if (((uint8_t)ebx_unk & 4) == 0) {
        t189 = field<uint32_t>(in_edi, 0x9c);
        field<uint8_t>(in_esi, 0x78) = 1;
        _fp0 = gmem<uint32_t>(t189);
        field<uint32_t>(in_esi, 0x7c) = f2u(_fp0);
        _fp1 = field<uint32_t>(t189, 0x4);
        field<uint32_t>(in_esi, 0x80) = f2u(_fp1);
        field<uint32_t>(in_esi, 0x84) = field<uint32_t>(t189, 0x8);
        _fp2 = field<uint32_t>(t189, 0xc);
        field<uint32_t>(in_esi, 0x88) = f2u(_fp2);
    } else {
        field<uint8_t>(in_esi, 0x78) = 0;
    }
    field<uint16_t>(in_esi, 0x8c) = (uint16_t)field<uint16_t>(in_edi, 0xa8);
    field<uint16_t>(in_esi, 0x8e) = (uint16_t)field<uint16_t>(in_edi, 0xaa);
    field<uint16_t>(in_esi, 0x90) = (uint16_t)field<uint16_t>(in_edi, 0xac);
    field<uint16_t>(in_esi, 0x92) = (uint16_t)field<uint16_t>(in_edi, 0xae);
    field<uint16_t>(in_esi, 0x94) = (uint16_t)field<uint16_t>(in_edi, 0xb0);
    field<uint16_t>(in_esi, 0x96) = (uint16_t)field<uint16_t>(in_edi, 0xb2);
    if ((ebx_unk & 1) != 0) {
        field<uint8_t>(in_esi, 0x14) = 1;
        field<uint32_t>(in_esi, 0x18) = 5;
        field<uint32_t>(in_esi, 0x1c) = 2;
        field<uint8_t>(in_esi, 0x8) = 0;
        field<uint8_t>(in_esi, 0x24) = 0;
        field<uint8_t>(in_esi, 0xa5) = 0;
    }
    field<uint8_t>(in_esi, 0xa4) = (uint8_t)(((ecx_unk & 0xFFFFFF00 | (uint8_t)ebx_unk & 0xFF) & 0xFFFFFF00 | c >> (uint8_t)(ecx_unk & 0xFFFFFF00 | (uint8_t)ebx_unk & 0xFF) & 0xFF) & 0xFFFFFF00 | (uint8_t)((ecx_unk & 0xFFFFFF00 | (uint8_t)ebx_unk & 0xFF) & 0xFFFFFF00 | c >> (uint8_t)(ecx_unk & 0xFFFFFF00 | (uint8_t)ebx_unk & 0xFF) & 0xFF) & 1 & 0xFF);
    field<uint8_t>(in_esi, 0xa6) = (uint8_t)(((edx_unk & 0xFFFFFF00 | (uint8_t)ebx_unk & 0xFF) & 0xFFFFFF00 | c >> (uint8_t)(edx_unk & 0xFFFFFF00 | (uint8_t)ebx_unk & 0xFF) & 0xFF) & 0xFFFFFF00 | (uint8_t)((edx_unk & 0xFFFFFF00 | (uint8_t)ebx_unk & 0xFF) & 0xFFFFFF00 | c >> (uint8_t)(edx_unk & 0xFFFFFF00 | (uint8_t)ebx_unk & 0xFF) & 0xFF) & 1 & 0xFF);
    field<uint8_t>(in_esi, 0xa7) = (uint8_t)(((((ecx_unk & 0xFFFFFF00 | (uint8_t)ebx_unk & 0xFF) & 0xFFFFFF00 | c >> (uint8_t)(ecx_unk & 0xFFFFFF00 | (uint8_t)ebx_unk & 0xFF) & 0xFF) & 0xFFFFFF00 | (uint8_t)((ecx_unk & 0xFFFFFF00 | (uint8_t)ebx_unk & 0xFF) & 0xFFFFFF00 | c >> (uint8_t)(ecx_unk & 0xFFFFFF00 | (uint8_t)ebx_unk & 0xFF) & 0xFF) & 1 & 0xFF) & 0xFFFFFF00 | (uint8_t)ebx_unk & 0xFF) & 0xFFFFFF00 | c >> (uint8_t)((((ecx_unk & 0xFFFFFF00 | (uint8_t)ebx_unk & 0xFF) & 0xFFFFFF00 | c >> (uint8_t)(ecx_unk & 0xFFFFFF00 | (uint8_t)ebx_unk & 0xFF) & 0xFF) & 0xFFFFFF00 | (uint8_t)((ecx_unk & 0xFFFFFF00 | (uint8_t)ebx_unk & 0xFF) & 0xFFFFFF00 | c >> (uint8_t)(ecx_unk & 0xFFFFFF00 | (uint8_t)ebx_unk & 0xFF) & 0xFF) & 1 & 0xFF) & 0xFFFFFF00 | (uint8_t)ebx_unk & 0xFF) & 0xFF);
    if ((ebx_unk & 0x100) == 0) {
        field<uint8_t>(in_esi, 0xa8) = 1;
    } else {
        field<uint8_t>(in_esi, 0xa8) = 0;
    }
    if ((ebx_unk & 1) != 0) {
        field<uint8_t>(in_esi, 0xa8) = 1;
    }
    field<uint8_t>(in_esi, 0xa9) = (uint8_t)(c >> ebx_unk & 0xFFFFFF00 | (uint8_t)(c >> ebx_unk) & 1 & 0xFF);
    field<uint8_t>(in_esi, 0xaa) = (uint8_t)(c >> ebx_unk & 0xFFFFFF00 | (uint8_t)(c >> ebx_unk) & 1 & 0xFF);
    field<uint8_t>(in_esi, 0xad) = (uint8_t)(c >> ebx_unk & 0xFFFFFF00 | (uint8_t)(c >> ebx_unk) & 1 & 0xFF);
    field<uint8_t>(in_esi, 0xab) = (uint8_t)(c >> ebx_unk & 0xFFFFFF00 | (uint8_t)(c >> ebx_unk) & 1 & 0xFF);
    field<uint8_t>(in_esi, 0xac) = (uint8_t)(c >> ebx_unk & 0xFFFFFF00 | (uint8_t)(c >> ebx_unk) & 1 & 0xFF);
    _fp0 = field<uint32_t>(in_edi, 0xa4);
    field<uint32_t>(in_esi, 0xd0) = f2u(_fp0);
    return in_esi;
    L_0085AD8A:;
    L_0085AE1B:;
    L_0085AEE3:;
    L_0085AF8D:;
}
    }
}
