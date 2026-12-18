// ---------------------------------------------------------------------------
// clAbnmlGunya.cpp - reconstructed glue sources, group "clAbnmlGunya" (4 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/clAbnmlGunya.h"
#include "mkdx/glue/clAbnmlCndRubs.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x00643790 - clAbnmlGunya__dtor_009BDF3C
// symbol-map: class clAbnmlGunya, confirmed, thiscall, 4 args
// vtable slot 0 of clAbnmlGunya (RTTI vftable 0x9bdf3c)
// @lift 00643790
// @this ecx
// @branches 1
// @indirect 1
// @calls 006416E0
uint32_t clAbnmlGunya__dtor_009BDF3C(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    gmem<uint32_t>(self) = 0x9BDF3C;
    sub_006416E0(self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x006437D0 - clAbnmlGunya__vslot2_009BDF3C
// symbol-map: class clAbnmlGunya, confirmed, stdcall, 4 args
// vtable slot 2 of clAbnmlGunya (RTTI vftable 0x9bdf3c)
// @lift 006437D0
// @branches 0
// @indirect 0
// @calls 00641850
uint32_t clAbnmlGunya__vslot2_009BDF3C(uint32_t in_esi, uint32_t a1, uint32_t a0)
{
    uint32_t r2;
    r2 = sub_00641850(a0, in_esi, a1);
    field<uint32_t>(a0, 0x844) |= 4;
    return r2;
}
// 0x006437F0 - clAbnmlGunya__vslot12_009BDF3C
// symbol-map: class clAbnmlGunya, confirmed, thiscall, 8 args
// vtable slot 12 of clAbnmlGunya (RTTI vftable 0x9bdf3c)
// @lift 006437F0
// @this ecx
// @branches 5
// @indirect 0
// @calls 00641FD0, 008F1BFA
uint32_t clAbnmlGunya__vslot12_009BDF3C(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1)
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
    uint32_t esp_after_call6 = guest_undefined();
    uint32_t fpu_top = guest_undefined();
    uint32_t esp_after_call7 = guest_undefined();
    uint32_t _ft0;
    uint32_t cpu_st = guest_undefined();
    uint32_t esp_after_call8 = guest_undefined();
    uint32_t r8;
    uint32_t fpu_sw;
    uint32_t eax_unk = guest_undefined();
    uint32_t esp_unk = guest_undefined();
    uint32_t __pf__ = guest_undefined();
    _fp0 = a0;
    gmem<uint32_t>(esp_after_call6 + -16) = f2u(_fp0);
    sub_00641FD0(self, self, a1, in_edi, in_esi, a3);
    _ft0 = fpu_top;
    _fp0 = field<uint32_t>(self, 0xc);
    _fp0 = _fp0 / g_00A17738;
    _fp0 = _fp0 * g_00A17890;
    gmem<uint32_t>(esp_after_call7 + 8) = f2u(_fp0);
    _fp1 = gmem<uint32_t>(esp_after_call7 + 8);
    r8 = sub_008F1BFA();
    _ft0 = _ft0 + 7 & 7;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    gmem<uint32_t>(esp_after_call8 + 8) = f2u(_fp0);
    _fp1 = gmem<uint32_t>(esp_after_call8 + 8);
    gmem<uint32_t>(esp_after_call8 + 8) = f2u(_fp1);
    _fp2 = gmem<uint32_t>(esp_after_call8 + 8);
    _fp3 = _fp2;
    _fp4 = g_00A18328;
    _fp3 = _fp3 * _fp4;
    _fp5 = _fp3;
    _fp6 = 1.0;
    _fp5 = _fp5 + _fp6;
    gmem<uint32_t>(esp_after_call8 + 12) = f2u(_fp5);
    _fp7 = _fp6;
    _fp3 = _fp7 - _fp3;
    gmem<uint32_t>(esp_after_call8 + 0x10) = f2u(_fp3);
    _fp8 = field<uint32_t>(self, 0x14);
    _fp9 = g_00A17A68;
    _fp8 = _fp8 - _fp9;
    _fp10 = field<uint32_t>(self, 0xc);
    fpu_sw = fcompare(_fp10, _fp8);
    if (((uint8_t)((r8 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 1) != 0) {
        _ft0 = _ft0 + 4 & 7;
        _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
        _fp2 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _fp0 = field<uint32_t>(self, 0xc);
        _fp1 = _fp0 - _fp1;
        _fp1 = _fp1 / _fp2;
        _fp3 = 0.0;
        fpu_sw = fcompare(_fp3, _fp1);
        if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
            _ft0 = _ft0 + 4 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp1 = _fp0;
        } else {
            _ft0 = _ft0 + 4 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
            _fp2 = gmem<uint32_t>(cpu_st + (_ft0 + 3 & 7) * 4);
            fpu_sw = fcompare(_fp1, _fp2);
            if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) goto L_00643895;
            _ft0 = _ft0 + 1 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 2 & 7) * 4);
            _fp2 = _fp1;
        }
        _ft0 = _ft0 + 1 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _fp2 = gmem<uint32_t>(cpu_st + (_ft0 + 2 & 7) * 4);
        _fp3 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
        field<uint32_t>(esp_unk, 0x8) = f2u(_fp0);
        _fp1 = field<uint32_t>(esp_unk, 0x8);
        _fp1 = _fp2 - _fp1;
        _fp3 = _fp3 * _fp1;
        _fp2 = _fp2 + _fp3;
        field<uint32_t>(esp_unk, 0x10) = f2u(_fp2);
    } else {
        _ft0 = _ft0 + 4 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _fp3 = gmem<uint32_t>(cpu_st + (_ft0 + 2 & 7) * 4);
        _fp1 = _fp0;
        _fp2 = _fp1;
        _fp2 = _fp3;
    }
    _fp3 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    _fp0 = field<uint32_t>(esp_unk, 0xc);
    field<uint32_t>(a1, 0x498) = f2u(_fp0);
    _fp1 = field<uint32_t>(esp_unk, 0x10);
    field<uint32_t>(a1, 0x4ac) = f2u(_fp1);
    _fp2 = 1.0;
    field<uint32_t>(a1, 0x4c0) = f2u(_fp2);
    _fp3 = -_fp3;
    field<uint32_t>(esp_unk, 0x8) = f2u(_fp3);
    _fp4 = 0.0;
    _fp5 = field<uint32_t>(esp_unk, 0x8);
    fpu_sw = fcompare(_fp5, _fp4);
    if (!__pf__) {
        _ft0 = _ft0 + 6 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _fp1 = _fp0;
        L_006438E6:;
        _ft0 = _ft0 + 1 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _fp1 = _fp0;
        L_006438E8:;
        _ft0 = _ft0 + 1 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        field<uint32_t>(esp_unk, 0x8) = f2u(_fp0);
        _fp1 = field<uint32_t>(esp_unk, 0x8);
        _fp1 = _fp1 * g_00A177D8;
        field<uint32_t>(a1, 0x4cc) = f2u(_fp1);
    return guest_undefined();
    }
    _ft0 = _ft0 + 6 & 7;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    _fp2 = gmem<uint32_t>(cpu_st + (_ft0 + 2 & 7) * 4);
    _fp1 = _fp0;
    fpu_sw = fcompare(_fp1, _fp2);
    if (((uint8_t)(((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) goto L_006438E6;
    _ft0 = _ft0 + 1 & 7;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    goto L_006438E8;
    L_00643895:;
}
// 0x00647460 - table_dispatch_00647460
// symbol-map: class clAbnmlGunya, likely, stdcall, 4 args
// address appears in a run of function pointers (indirect dispatch table)
// @lift 00647460
// @branches 0
// @indirect 0
// @calls 00641D90
uint32_t table_dispatch_00647460(uint32_t in_esi, uint32_t a1, uint32_t a0)
{
    double _fp0;
    double _fp1;
    uint32_t r2;
    r2 = sub_00641D90(a0, in_esi, a1);
    _fp0 = 0.0;
    field<uint32_t>(a0, 0x4d0) = f2u(_fp0);
    field<uint32_t>(a0, 0x4cc) = f2u(_fp0);
    field<uint32_t>(a0, 0x4c8) = f2u(_fp0);
    field<uint32_t>(a0, 0x4c4) = f2u(_fp0);
    field<uint32_t>(a0, 0x4bc) = f2u(_fp0);
    field<uint32_t>(a0, 0x4b8) = f2u(_fp0);
    field<uint32_t>(a0, 0x4b4) = f2u(_fp0);
    field<uint32_t>(a0, 0x4b0) = f2u(_fp0);
    field<uint32_t>(a0, 0x4a8) = f2u(_fp0);
    field<uint32_t>(a0, 0x4a4) = f2u(_fp0);
    field<uint32_t>(a0, 0x4a0) = f2u(_fp0);
    field<uint32_t>(a0, 0x49c) = f2u(_fp0);
    _fp1 = 1.0;
    field<uint32_t>(a0, 0x4d4) = f2u(_fp1);
    field<uint32_t>(a0, 0x4c0) = f2u(_fp1);
    field<uint32_t>(a0, 0x4ac) = f2u(_fp1);
    field<uint32_t>(a0, 0x498) = f2u(_fp1);
    field<uint32_t>(a0, 0x844) &= 0xFFFFFFFB;
    return r2;
}
    }
}
