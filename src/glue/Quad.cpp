// ---------------------------------------------------------------------------
// Quad.cpp - reconstructed glue sources, group "Quad" (6 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/Quad.h"
#include "mkdx/glue/QuadElement.h"
namespace mkdx {
    namespace glue {
// 0x0089A410 - Quad__helper_0089A410
// symbol-map: likely, thiscall
// helper with a Quad plurality among named callers (1/2)
// @lift 0089A410
// @this ecx
// @branches 8
// @indirect 0
// @calls 004BE280, 00410120
uint32_t sub_0089A410(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t ecx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t fpu_top = guest_undefined();
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0;
    uint32_t esp_after_call22 = guest_undefined();
    uint32_t esp_after_call23 = guest_undefined();
    double _fp0;
    double _fp1;
    double _fp3;
    double _fp4;
    double _fp2;
    double _fp5;
    double _fp6;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a4;
    (void)a1;
    (void)a2;
    if (in_eax != 0) {
        if (a0 != 1) goto L_0089A43A;
    } else {
        if (in_eax != 1) goto L_0089A43A;
        if (a0 != 2) goto L_0089A43A;
    }
    if (self != a0) {
        L_0089A43A:;
        if (ecx_unk == 0) {
            sub_004BE280();
            sub_004BE280();
            sub_004BE280();
        }
        if (a0 != 0) goto L_0089A529;
        if ((uint8_t)eax_unk != 0) {
            _fp0 = 1.0;
            gmem<uint32_t>(edi_unk) = f2u(_fp0);
            _fp1 = 0.0;
            field<uint32_t>(edi_unk, 0x4) = f2u(_fp1);
            field<uint32_t>(edi_unk, 0x8) = f2u(_fp1);
            field<uint32_t>(edi_unk, 0x10) = f2u(_fp1);
            field<uint32_t>(edi_unk, 0x18) = f2u(_fp1);
            field<uint32_t>(edi_unk, 0x20) = f2u(_fp1);
            field<uint32_t>(edi_unk, 0x24) = f2u(_fp1);
            field<uint32_t>(edi_unk, 0x14) = f2u(_fp0);
            field<uint32_t>(edi_unk, 0x28) = f2u(_fp0);
    return guest_undefined();
        }
        _fp0 = field<uint32_t>(edi_unk, 0x14);
        _fp1 = field<uint32_t>(edi_unk, 0x10);
        _fp2 = field<uint32_t>(edi_unk, 0x18);
        _fp3 = _fp1;
        _fp1 = _fp1 * _fp3;
        _fp4 = _fp0;
        _fp0 = _fp0 * _fp4;
        _fp0 = _fp0 + _fp1;
        _fp2 = _fp2 * _fp2;
        _fp0 = _fp0 + _fp2;
        field<uint32_t>(ebp_unk, 0xfffffffc) = f2u(_fp0);
        _fp5 = field<uint32_t>(ebp_unk, 0xfffffffc);
        gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp5);
        sub_00410120(ecx_unk);
        _ft0 = fpu_top;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        field<uint32_t>(ebp_unk, 0xfffffff8) = f2u(_fp0);
        _fp1 = field<uint32_t>(edi_unk, 0x24);
        _fp2 = field<uint32_t>(edi_unk, 0x20);
        _fp3 = field<uint32_t>(edi_unk, 0x28);
        _fp4 = _fp2;
        _fp2 = _fp2 * _fp4;
        _fp5 = _fp1;
        _fp1 = _fp1 * _fp5;
        _fp1 = _fp1 + _fp2;
        _fp3 = _fp3 * _fp3;
        _fp1 = _fp1 + _fp3;
        field<uint32_t>(ebp_unk, 0xfffffffc) = f2u(_fp1);
        _fp6 = field<uint32_t>(ebp_unk, 0xfffffffc);
        gmem<uint32_t>(esp_after_call22) = f2u(_fp6);
        sub_00410120();
        _ft0 = _ft0 + 1 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        field<uint32_t>(ebp_unk, 0xfffffff4) = f2u(_fp0);
        _fp1 = field<uint32_t>(edi_unk, 0x4);
        _fp2 = gmem<uint32_t>(edi_unk);
        _fp3 = field<uint32_t>(edi_unk, 0x8);
        _fp4 = _fp2;
        _fp2 = _fp2 * _fp4;
        _fp5 = _fp1;
        _fp1 = _fp1 * _fp5;
        _fp1 = _fp1 + _fp2;
        _fp3 = _fp3 * _fp3;
        _fp1 = _fp1 + _fp3;
        field<uint32_t>(ebp_unk, 0xfffffffc) = f2u(_fp1);
        _fp6 = field<uint32_t>(ebp_unk, 0xfffffffc);
        gmem<uint32_t>(esp_after_call23) = f2u(_fp6);
        sub_00410120();
        _ft0 = _ft0 + 1 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        gmem<uint32_t>(edi_unk) = f2u(_fp0);
        _fp1 = 0.0;
        field<uint32_t>(edi_unk, 0x4) = f2u(_fp1);
        field<uint32_t>(edi_unk, 0x8) = f2u(_fp1);
        field<uint32_t>(edi_unk, 0x10) = f2u(_fp1);
        _fp2 = field<uint32_t>(ebp_unk, 0xfffffff8);
        field<uint32_t>(edi_unk, 0x14) = f2u(_fp2);
        field<uint32_t>(edi_unk, 0x18) = f2u(_fp1);
        field<uint32_t>(edi_unk, 0x20) = f2u(_fp1);
        field<uint32_t>(edi_unk, 0x24) = f2u(_fp1);
        _fp3 = field<uint32_t>(ebp_unk, 0xfffffff4);
        field<uint32_t>(edi_unk, 0x28) = f2u(_fp3);
    }
    return guest_undefined();
    L_0089A529:;
}
// 0x0089D8D0 - Quad__vslot6_00A165D4
// symbol-map: class Quad, confirmed, thiscall, 4 args
// vtable slot 6 of Quad (RTTI vftable 0xa165d4)
// @lift 0089D8D0
// @this ecx
// @branches 1
// @indirect 0
// @calls 0089E840
uint32_t Quad__vslot6_00A165D4(uint32_t self, uint32_t in_edi, uint32_t a3, uint32_t a0)
{
    (void)a3;
    if (a0 != 0) {
    return sub_0089E840(self, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), field<uint32_t>(self, 0x38), in_edi);
    }
    return sub_0089E840(self, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), 1, in_edi);
}
// 0x0089D900 - table_dispatch_0089D900
// symbol-map: class Quad, likely, stdcall, 16 args
// address appears in a run of function pointers (indirect dispatch table)
// @lift 0089D900
// @branches 1
// @indirect 0
uint32_t table_dispatch_0089D900(uint32_t a0, uint32_t a1, uint32_t a2)
{
    int64_t _p;
    _p = gmem<uint32_t>(a1) * a2;
    if ((int32_t)(field<uint32_t>(a0, 0x114) + (_p + _p * 2) * 2) <= (int32_t)field<uint32_t>(a0, 0x110)) {
        return field<uint32_t>(a0, 0x10c) + field<uint32_t>(a0, 0x114);
    }
    return 0;
}
// 0x0089D970 - table_dispatch_0089D970
// symbol-map: class Quad, likely, stdcall, 4 args
// address appears in a run of function pointers (indirect dispatch table)
// @lift 0089D970
// @branches 3
// @indirect 0
uint32_t table_dispatch_0089D970(uint32_t a0)
{
    if (field<uint32_t>(a0, 0x60) == 1) {
        if (field<uint32_t>(a0, 0x64) != 2) goto L_0089D991;
        if (field<uint32_t>(a0, 0x68) != 2) goto L_0089D991;
        return a0 & 0xFFFFFF00 | 1;
    }
    return a0 & 0xFFFFFF00;
    L_0089D991:;
}
// 0x0089D9A0 - table_dispatch_0089D9A0
// symbol-map: class Quad, likely, stdcall, 8 args
// address appears in a run of function pointers (indirect dispatch table)
// @lift 0089D9A0
// @branches 0
// @indirect 0
// @calls 0089A410
uint32_t table_dispatch_0089D9A0(uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1)
{
    (void)a0;
    return sub_0089A410(guest_undefined(), field<uint32_t>(a1, 0x68), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), field<uint32_t>(a1, 0x64), in_edi, a2);
}
// 0x0089DAF0 - table_dispatch_0089DAF0
// symbol-map: class Quad, likely, stdcall, 4 args
// address appears in a run of function pointers (indirect dispatch table)
// @lift 0089DAF0
// @branches 3
// @indirect 0
uint32_t table_dispatch_0089DAF0(uint32_t a0)
{
    if (field<uint32_t>(a0, 0x60) == 0) {
        if (field<uint32_t>(a0, 0x64) != 1) goto L_0089DB11;
        if (field<uint32_t>(a0, 0x68) != 1) goto L_0089DB11;
        return a0 & 0xFFFFFF00 | 1;
    }
    return a0 & 0xFFFFFF00;
    L_0089DB11:;
}
    }
}
