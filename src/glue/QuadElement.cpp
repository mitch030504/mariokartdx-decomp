// ---------------------------------------------------------------------------
// QuadElement.cpp - reconstructed glue sources, group "QuadElement" (3 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/QuadElement.h"
namespace mkdx {
    namespace glue {
// 0x0089C5D0 - get_chain_0089C5D0
// symbol-map: class QuadElement, likely, thiscall
// body shape: get chain at rd32+0x00000028/rd32+0x00000030 (no string, import, vtable or doc
//   signal)
// @lift 0089C5D0
// @this ecx
// @branches 0
// @indirect 0
uint32_t get_chain_0089C5D0(uint32_t self)
{
    return field<uint32_t>(field<uint32_t>(self, 0x28), 0x30);
}
// 0x0089C5E0 - table_dispatch_0089C5E0
// symbol-map: class QuadElement, likely, thiscall
// address appears in a run of function pointers (indirect dispatch table)
// @lift 0089C5E0
// @this ecx
// @branches 0
// @indirect 0
uint32_t table_dispatch_0089C5E0(uint32_t self)
{
    uint32_t fpu_top = guest_undefined();
    uint32_t _ft0;
    double _fp0;
    _ft0 = fpu_top;
    _fp0 = field<uint32_t>(field<uint32_t>(self, 0x28), 0x50);
    return field<uint32_t>(self, 0x28);
}
// 0x0089E840 - QuadElement__vtable_init_0089E840
// symbol-map: class QuadElement, confirmed, stdcall, 4 args
// installs the QuadElement vtable 0xa1651c (constructor/destructor)
// @lift 0089E840
// @this ecx
// @branches 12
// @indirect 1
uint32_t sub_0089E840(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1)
{
    int64_t _p;
    uint32_t r23;
    uint32_t eax_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t fpu_top = guest_undefined();
    uint32_t c = guest_undefined();
    uint32_t _ft0;
    uint32_t cpu_st = guest_undefined();
    uint32_t t25;
    uint32_t t24;
    uint32_t t26;
    uint32_t ebx_unk = guest_undefined();
    uint32_t t27;
    uint32_t t28;
    uint32_t ecx_unk = guest_undefined();
    uint32_t t29;
    uint32_t v_m8;
    double _fp0;
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)a2;
    (void)a0;
    (void)a1;
    field<uint32_t>(in_edi, 0x74) = _p;
    v_m8 = _p;
    if (_p <= 0) {
        r23 = invoke(gmem<uint32_t>(gmem<uint32_t>(g_00EC2B50) + 4), _p + 0x10, 0);
        if (r23 == 0) goto L_0089E88C;
        gmem<uint32_t>(eax_unk) = _p;
        field<uint32_t>(eax_unk, 0x4) = 0;
        g_00EC2B28 += _p;
    }
    field<uint32_t>(ebp_unk, 0xfffffffc) = eax_unk;
    if (eax_unk == 0) {
        return eax_unk & 0xFFFFFF00;
    }
    _ft0 = fpu_top;
    _p = g_00EC2AF4 * field<uint32_t>(ebp_unk, 0x8);
    _fp0 = 0.0;
    field<uint32_t>(ebp_unk, 0xfffffff8) = _p;
    field<uint32_t>(in_edi, 0x70) = eax_unk;
    if ((int32_t)_p >= 4) {
        field<uint32_t>(ebp_unk, 0x8) = (c >> _p - 4) + 1;
        field<uint32_t>(ebp_unk, 0xfffffff4) = (c >> _p - 4) + 1 + ((c >> _p - 4) + 1) + ((c >> _p - 4) + 1 + ((c >> _p - 4) + 1));
        do {
            if (field<uint32_t>(ebp_unk, 0xfffffffc) != 0) {
                _ft0 = _ft0 + 7 & 7;
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                t24 = field<uint32_t>(in_edi, 0x8);
                t25 = field<uint32_t>(ebp_unk, 0xfffffffc);
                field<uint32_t>(eax_unk, 0xffffffd0) = 0;
                field<uint32_t>(eax_unk, 0xffffffd4) = 0;
                field<uint32_t>(eax_unk, 0xffffffd8) = 0;
                field<uint32_t>(eax_unk, 0xffffffdc) = 0;
                field<uint32_t>(eax_unk, 0xffffffe0) = 0;
                field<uint32_t>(eax_unk, 0xffffffe4) = 3;
                field<uint32_t>(eax_unk, 0xffffffe8) = 0;
                field<uint32_t>(eax_unk, 0xffffffec) = 0;
                field<uint32_t>(eax_unk, 0xfffffff0) = f2u(_fp0);
                gmem<uint32_t>(t25) = 0xA1651C;
                field<uint32_t>(eax_unk, 0xfffffff4) = t24;
            }
            if (eax_unk - 8 != 0) {
                _ft0 = _ft0 + 7 & 7;
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                t26 = field<uint32_t>(in_edi, 0x8);
                field<uint32_t>(eax_unk, 0xfffffffc) = 0;
                gmem<uint32_t>(eax_unk) = 0;
                field<uint32_t>(eax_unk, 0x4) = 0;
                field<uint32_t>(eax_unk, 0x8) = 0;
                field<uint32_t>(eax_unk, 0xc) = 0;
                field<uint32_t>(eax_unk, 0x10) = 3;
                field<uint32_t>(eax_unk, 0x14) = 0;
                field<uint32_t>(eax_unk, 0x18) = 0;
                field<uint32_t>(eax_unk, 0x1c) = f2u(_fp0);
                field<uint32_t>(eax_unk, 0xfffffff8) = 0xA1651C;
                field<uint32_t>(eax_unk, 0x20) = t26;
            }
            if (eax_unk + 0x24 != 0) {
                _ft0 = _ft0 + 7 & 7;
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                t27 = field<uint32_t>(in_edi, 0x8);
                field<uint32_t>(eax_unk, 0x28) = 0;
                field<uint32_t>(eax_unk, 0x2c) = 0;
                field<uint32_t>(eax_unk, 0x30) = 0;
                field<uint32_t>(eax_unk, 0x34) = 0;
                field<uint32_t>(eax_unk, 0x38) = 0;
                field<uint32_t>(eax_unk, 0x3c) = 3;
                field<uint32_t>(eax_unk, 0x40) = 0;
                field<uint32_t>(eax_unk, 0x44) = 0;
                field<uint32_t>(eax_unk, 0x48) = f2u(_fp0);
                gmem<uint32_t>(ebx_unk) = 0xA1651C;
                field<uint32_t>(eax_unk, 0x4c) = t27;
            }
            if (eax_unk + 0x50 != 0) {
                _ft0 = _ft0 + 7 & 7;
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                t28 = field<uint32_t>(in_edi, 0x8);
                field<uint32_t>(eax_unk, 0x54) = 0;
                field<uint32_t>(eax_unk, 0x58) = 0;
                field<uint32_t>(eax_unk, 0x5c) = 0;
                field<uint32_t>(eax_unk, 0x60) = 0;
                field<uint32_t>(eax_unk, 0x64) = 0;
                field<uint32_t>(eax_unk, 0x68) = 3;
                field<uint32_t>(eax_unk, 0x6c) = 0;
                field<uint32_t>(eax_unk, 0x70) = 0;
                field<uint32_t>(eax_unk, 0x74) = f2u(_fp0);
                gmem<uint32_t>(ebx_unk) = 0xA1651C;
                field<uint32_t>(eax_unk, 0x78) = t28;
            }
            field<uint32_t>(ebp_unk, 0xfffffffc) += 0xB0;
            --field<uint32_t>(ebp_unk, 0x8);
        } while (field<uint32_t>(ebp_unk, 0x8) != 1);
    }
    if ((int32_t)ecx_unk < (int32_t)ebx_unk) {
        do {
            if (eax_unk - 8 != 0) {
                _ft0 = _ft0 + 7 & 7;
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                t29 = field<uint32_t>(in_edi, 0x8);
                field<uint32_t>(eax_unk, 0x1c) = f2u(_fp0);
                field<uint32_t>(eax_unk, 0xfffffffc) = 0;
                gmem<uint32_t>(eax_unk) = 0;
                field<uint32_t>(eax_unk, 0x4) = 0;
                field<uint32_t>(eax_unk, 0x8) = 0;
                field<uint32_t>(eax_unk, 0xc) = 0;
                field<uint32_t>(eax_unk, 0x10) = 3;
                field<uint32_t>(eax_unk, 0x14) = 0;
                field<uint32_t>(eax_unk, 0x18) = 0;
                field<uint32_t>(eax_unk, 0xfffffff8) = 0xA1651C;
                field<uint32_t>(eax_unk, 0x20) = t29;
            }
        } while (ebx_unk - 1 != 0);
    }
    _ft0 = _ft0 + 7 & 7;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    return eax_unk & 0xFFFFFF00 | 1;
    L_0089E88C:;
}
    }
}
