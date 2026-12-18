// ---------------------------------------------------------------------------
// StripeElement.cpp - reconstructed runtime sources, group "StripeElement" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/runtime/StripeElement.h"
namespace mkdx {
    namespace runtime {
// 0x0089F2D0 - StripeElement__vtable_init_0089F2D0
// @lift 0089F2D0
// @this ecx
// @branches 12
// @indirect 0
uint32_t sub_0089F2D0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0)
{
    uint32_t _p = guest_undefined();
    uint32_t _ct;
    uint32_t r26;
    uint32_t eax_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t c = guest_undefined();
    uint32_t t27;
    uint32_t ebx_unk = guest_undefined();
    uint32_t t28;
    uint32_t t29;
    uint32_t t30;
    uint32_t t31;
    uint32_t ecx_unk = guest_undefined();
    uint32_t t33;
    uint32_t v_mC;
    uint32_t t32 = guest_undefined();
    double _fp0 = guest_undefined();
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)a1;
    (void)a0;
    v_mC = g_00EC2AF4;
    field<uint32_t>(in_edi, 0x80) = 0x2C;
    if ((int32_t)_p <= 0) {
        _ct = gmem<uint32_t>(gmem<uint32_t>(g_00EC2B50) + 4);
        r26 = invoke(_ct, _p + 0x10, 0);
        if (r26 == 0) goto L_0089F31A;
        eax_unk = _p;
        field<uint32_t>(eax_unk, 0x4) = 0;
        g_00EC2B28 += _p;
    }
    field<uint32_t>(ebp_unk, 0xfffffffc) = eax_unk;
    if (eax_unk == 0) {
        return eax_unk & 0xFFFFFF00;
    }
    field<uint32_t>(in_edi, 0x7c) = eax_unk;
    if ((int32_t)field<uint32_t>(ebp_unk, 0xfffffff8) >= 4) {
        t27 = (c >> field<uint32_t>(ebp_unk, 0xfffffff8) - 4) + 1;
        field<uint32_t>(ebp_unk, 0xfffffff4) = (c >> field<uint32_t>(ebp_unk, 0xfffffff8) - 4) + 1;
        field<uint32_t>(ebp_unk, 0xfffffff0) = t27 + t27 + (t27 + t27);
        do {
            if (ebx_unk != 0) {
                t28 = field<uint32_t>(in_edi, 0x8);
                field<uint32_t>(eax_unk, 0xffffffd0) = 0;
                field<uint32_t>(eax_unk, 0xffffffd4) = 0;
                field<uint32_t>(eax_unk, 0xffffffd8) = 0;
                field<uint32_t>(eax_unk, 0xffffffdc) = 0;
                field<uint32_t>(eax_unk, 0xffffffe0) = 0;
                field<uint32_t>(eax_unk, 0xffffffe4) = 3;
                field<uint32_t>(eax_unk, 0xffffffe8) = 0;
                field<uint32_t>(eax_unk, 0xffffffec) = 0;
                field<uint32_t>(eax_unk, 0xfffffff0) = _fp0;
                ebx_unk = 0xA1653C;
                field<uint32_t>(eax_unk, 0xfffffff4) = t28;
            }
            if ((eax_unk - 8 & eax_unk - 8) != 0) {
                t29 = field<uint32_t>(in_edi, 0x8);
                field<uint32_t>(eax_unk, 0xfffffffc) = 0;
                eax_unk = 0;
                field<uint32_t>(eax_unk, 0x4) = 0;
                field<uint32_t>(eax_unk, 0x8) = 0;
                field<uint32_t>(eax_unk, 0xc) = 0;
                field<uint32_t>(eax_unk, 0x10) = 3;
                field<uint32_t>(eax_unk, 0x14) = 0;
                field<uint32_t>(eax_unk, 0x18) = 0;
                field<uint32_t>(eax_unk, 0x1c) = _fp0;
                field<uint32_t>(eax_unk, 0xfffffff8) = 0xA1653C;
                field<uint32_t>(eax_unk, 0x20) = t29;
            }
            if (eax_unk + 0x24 != 0) {
                t30 = field<uint32_t>(in_edi, 0x8);
                field<uint32_t>(eax_unk, 0x28) = 0;
                field<uint32_t>(eax_unk, 0x2c) = 0;
                field<uint32_t>(eax_unk, 0x30) = 0;
                field<uint32_t>(eax_unk, 0x34) = 0;
                field<uint32_t>(eax_unk, 0x38) = 0;
                field<uint32_t>(eax_unk, 0x3c) = 3;
                field<uint32_t>(eax_unk, 0x40) = 0;
                field<uint32_t>(eax_unk, 0x44) = 0;
                field<uint32_t>(eax_unk, 0x48) = _fp0;
                ebx_unk = 0xA1653C;
                field<uint32_t>(eax_unk, 0x4c) = t30;
            }
            if (eax_unk + 0x50 != 0) {
                t31 = field<uint32_t>(in_edi, 0x8);
                field<uint32_t>(eax_unk, 0x54) = 0;
                field<uint32_t>(eax_unk, 0x58) = 0;
                field<uint32_t>(eax_unk, 0x5c) = 0;
                field<uint32_t>(eax_unk, 0x60) = 0;
                field<uint32_t>(eax_unk, 0x64) = 0;
                field<uint32_t>(eax_unk, 0x68) = 3;
                field<uint32_t>(eax_unk, 0x6c) = 0;
                field<uint32_t>(eax_unk, 0x70) = 0;
                field<uint32_t>(eax_unk, 0x74) = _fp0;
                ebx_unk = 0xA1653C;
                field<uint32_t>(eax_unk, 0x78) = t31;
            }
            field<uint32_t>(ebp_unk, 0xfffffffc) += 0xB0;
            --field<uint32_t>(ebp_unk, 0xfffffff4);
        } while (field<uint32_t>(ebp_unk, 0xfffffff4) != 1);
    }
    if ((int32_t)ecx_unk < (int32_t)field<uint32_t>(ebp_unk, 0xfffffff8)) {
        do {
            if ((eax_unk - 8 & eax_unk - 8) != 0) {
                t33 = field<uint32_t>(in_edi, 0x8);
                field<uint32_t>(eax_unk, 0x1c) = _fp0;
                field<uint32_t>(eax_unk, 0xfffffffc) = 0;
                eax_unk = 0;
                field<uint32_t>(eax_unk, 0x4) = 0;
                field<uint32_t>(eax_unk, 0x8) = 0;
                field<uint32_t>(eax_unk, 0xc) = 0;
                field<uint32_t>(eax_unk, 0x10) = 3;
                field<uint32_t>(eax_unk, 0x14) = 0;
                field<uint32_t>(eax_unk, 0x18) = 0;
                field<uint32_t>(eax_unk, 0xfffffff8) = 0xA1653C;
                field<uint32_t>(eax_unk, 0x20) = t33;
            }
        } while (ebx_unk - 1 != 0);
    }
    return eax_unk & 0xFFFFFF00 | 1;
    L_0089F31A:;
}
    }
}
