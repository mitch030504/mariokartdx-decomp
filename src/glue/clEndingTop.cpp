// ---------------------------------------------------------------------------
// clEndingTop.cpp - reconstructed glue sources, group "clEndingTop" (7 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/clEndingTop.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x007C4780 - clEndingTop__dtor_delete_00A03D38
// symbol-map: class clEndingTop, confirmed, thiscall, 4 args
// vtable slot 1 of clEndingTop (RTTI vftable 0xa03d38)
// @lift 007C4780
// @this ecx
// @branches 1
// @indirect 1
// @calls 007C47B0
uint32_t clEndingTop__dtor_delete_00A03D38(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_007C47B0(self, guest_undefined(), guest_undefined(), self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x007C47B0 - clEndingTop__vtable_init_007C47B0
// symbol-map: class clEndingTop, confirmed, stdcall, 4 args
// installs the clEndingTop vtable 0xa03d38 (constructor/destructor)
// @lift 007C47B0
// @this ecx
// @branches 0
// @indirect 0
// @calls 008C69E3, 0060D900, 00402CD0
uint32_t sub_007C47B0(uint32_t self, uint32_t in_esi, uint32_t a1, uint32_t a0, uint32_t a4, uint32_t a2)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t v_m10 = guest_undefined();
    uint32_t r6;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    (void)self;
    (void)a4;
    (void)a2;
    g_exceptionList = frame - 12;
    gmem<uint32_t>(a0) = 0xA03D38;
    v_m8 = 0;
    sub_008C69E3(a0 + 0x8C, 8, 5, 0x606C50, g_00A57ABC ^ frame, in_esi, g_exceptionList, 0x912745, 0xFFFFFFFF, a1);
    gmem<uint32_t>(a0) = 0x9DAB14;
    v_m8 = 1;
    sub_0060D900(a0 + 0x84);
    v_m8 = 0xFFFFFFFF;
    r6 = sub_00402CD0(a0 + 12);
    g_exceptionList = v_m10;
    return r6;
}
// 0x007C4930 - clEndingTop__dtor_00A03D38
// symbol-map: class clEndingTop, confirmed, thiscall
// vtable slot 0 of clEndingTop (RTTI vftable 0xa03d38)
// @lift 007C4930
// @this ecx
// @branches 8
// @indirect 3
// @calls 007C4BF0, 004032E0
uint32_t clEndingTop__dtor_00A03D38(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t ebx_unk = guest_undefined();
    uint32_t r22;
    uint32_t edi_unk = guest_undefined();
    uint32_t r23;
    uint32_t ecx_unk = guest_undefined();
    uint32_t r24;
    uint32_t edx_unk = guest_undefined();
    uint32_t r26;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    if (field<uint8_t>(self, 0xb4) == 0) {
        if (field<uint8_t>(self, 0x80) == 0) goto L_007C4A03;
        do {
            r22 = invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(ebx_unk)) + 4));
            if ((uint8_t)r22 == 0) goto L_007C4A03;
        } while ((int32_t)(edi_unk + 1) < 5);
        field<uint8_t>(self, 0xb4) = 1;
    }
    if (field<uint8_t>(self, 0xb5) != 0) {
        r23 = invoke(field<uint32_t>(field<uint32_t>(self, 0x64), 0x30), 0x8757CB60);
        if (r23 != 0x2CF) goto L_007C4A03;
        ++field<uint32_t>(self, 0xb8);
        if ((int32_t)(field<uint32_t>(self, 0xb8) & 0x8000001F) >= 0) goto L_007C49B2;
        L_007C49B2:;
        r24 = sub_007C4BF0(self, ecx_unk);
        sub_004032E0(0xA03D0C, r24);
        if ((int32_t)(field<uint32_t>(self, 0xb8) + 1 & 0x8000001F) >= 0) goto L_007C49DB;
        L_007C49DB:;
        r26 = sub_007C4BF0(self, edx_unk);
        sub_004032E0(0xA03D20, r26);
        invoke(field<uint32_t>(field<uint32_t>(self, 0x64), 0x14), 0x8757CB60, 1);
    }
    return guest_undefined();
    L_007C4A03:;
}
// 0x007C4A10 - clEndingTop__vslot3_00A03D38
// symbol-map: class clEndingTop, confirmed, thiscall, 4 args
// vtable slot 3 of clEndingTop (RTTI vftable 0xa03d38)
// @lift 007C4A10
// @this ecx
// @branches 3
// @indirect 2
// @calls 00402DE0, 00884F90
uint32_t clEndingTop__vslot3_00A03D38(uint32_t self, uint32_t in_esi)
{
    double _fp0;
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t t18;
    uint32_t ecx_clobber = guest_undefined();
    invoke(gmem<uint32_t>(gmem<uint32_t>(self)), in_esi);
    gmem<uint8_t>(self + 12 + 0x75) = 1;
    if (gmem<uint32_t>(self + 12 + 8) != 0) {
        if (gmem<uint8_t>(self + 12 + 0x74) == 0) {
            sub_00402DE0(self + 12);
        }
        if (gmem<uint32_t>(self + 12 + 8) == 0) goto L_007C4A50;
        _fp0 = 1.0;
        t18 = gmem<uint32_t>(self + 12 + 8);
        gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp0);
        sub_00884F90(t18, ecx_clobber);
        invoke(gmem<uint32_t>(gmem<uint32_t>(self + 12 + 0x58) + 8));
    }
    return guest_undefined();
    L_007C4A50:;
}
// 0x007C4A60 - clEndingTop__vslot2_00A03D38
// symbol-map: class clEndingTop, confirmed, thiscall
// vtable slot 2 of clEndingTop (RTTI vftable 0xa03d38)
// @lift 007C4A60
// @this ecx
// @branches 0
// @indirect 0
uint32_t clEndingTop__vslot2_00A03D38(uint32_t in_eax, uint32_t self)
{
    return in_eax & 0xFFFFFF00 | field<uint8_t>(self, 0xb4) & 0xFF;
}
// 0x007C4A70 - msg_loop_image01_tex_007C4A70
// symbol-map: likely, cdecl
// uses literal 'LOOP_IMAGE01_TEX'
// @lift 007C4A70
// @branches 4
// @indirect 4
// @calls 007C4BF0
uint32_t msg_loop_image01_tex_007C4A70(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2)
{
    uint32_t eax_unk = guest_undefined();
    uint32_t fpu_top = guest_undefined();
    uint32_t t32;
    uint32_t _ft0;
    uint32_t cpu_st = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t r33;
    uint32_t ebx_unk = guest_undefined();
    uint32_t t34;
    uint32_t t36;
    uint32_t r37;
    uint32_t t38;
    uint32_t v_m14;
    uint32_t v_m10;
    uint32_t v_mC;
    uint32_t v_m8;
    double _fp0;
    double _fp1;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    if ((int32_t)(field<uint32_t>(in_eax, 0xb8) & 0x8000001F) >= 0) goto L_007C4A90;
    L_007C4A90:;
    sub_007C4BF0(in_eax, eax_unk);
    _ft0 = fpu_top;
    _fp0 = 0.0;
    t32 = field<uint32_t>(field<uint32_t>(in_eax, 0x14), 0x70);
    v_m14 = _fp0;
    v_m10 = _fp0;
    _fp1 = 1.0;
    v_mC = _fp1;
    v_m8 = _fp1;
    if (t32 != 0) {
        _ft0 = _ft0 + 6 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _fp1 = _fp0;
        r33 = invoke(gmem<uint32_t>(gmem<uint32_t>(edi_unk) + 0x24), 0xA03D0C);
        _ft0 = _ft0 + 2 & 7;
        _fp0 = 0.0;
        _fp1 = 1.0;
        t34 = field<uint32_t>(edi_unk, 0x1c) + (r33 + r33 * 4) * 4;
        gmem<uint32_t>(field<uint32_t>(edi_unk, 0x1c) + (r33 + r33 * 4) * 4) = ebx_unk;
        field<uint32_t>(t34, 0x4) = _fp0;
        field<uint32_t>(t34, 0x8) = _fp0;
        field<uint32_t>(t34, 0xc) = _fp1;
        field<uint32_t>(t34, 0x10) = _fp1;
    }
    if ((int32_t)(field<uint32_t>(in_eax, 0xb8) + 1 & 0x8000001F) >= 0) goto L_007C4AFF;
    L_007C4AFF:;
    sub_007C4BF0(in_eax, eax_unk);
    _ft0 = _ft0 + 6 & 7;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
    t36 = field<uint32_t>(field<uint32_t>(in_eax, 0x14), 0x70);
    v_m14 = _fp1;
    v_m10 = _fp1;
    v_mC = _fp0;
    v_m8 = _fp0;
    if (t36 != 0) {
        r37 = invoke(gmem<uint32_t>(gmem<uint32_t>(edi_unk) + 0x24), 0xA03D20);
        t38 = field<uint32_t>(edi_unk, 0x1c) + (r37 + r37 * 4) * 4;
        gmem<uint32_t>(field<uint32_t>(edi_unk, 0x1c) + (r37 + r37 * 4) * 4) = ebx_unk;
        field<uint32_t>(t38, 0x4) = _fp1;
        field<uint32_t>(t38, 0x8) = _fp1;
        field<uint32_t>(t38, 0xc) = _fp0;
        field<uint32_t>(t38, 0x10) = _fp0;
    }
    invoke(field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14), 0xE4C10579, 1);
    return invoke(field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14), 0xA95C6965, 1);
}
// 0x007C4BF0 - helper_clEndingTop_007C4BF0
// symbol-map: class clEndingTop, likely, thiscall, 8 args
// helper in the clEndingTop call-graph cluster
// @lift 007C4BF0
// @branches 3
// @indirect 0
uint32_t helper_clEndingTop_007C4BF0(uint32_t a0, uint32_t a1)
{
    uint32_t edx_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    L_007C4C06:;
    if (gmem<uint8_t>(gmem<uint32_t>(edx_unk) + 0x28) != 0) {
    }
    if (a1 >= esi_unk + eax_unk) {
        if ((int32_t)(ecx_unk + 1) < 5) goto L_007C4C06;
        return 0;
    }
    return gmem<uint32_t>(gmem<uint32_t>(a0 + ecx_unk * 8 + 0x8C) + 0x40) + (a1 - edi_unk + (a1 - edi_unk) * 4) * 4;
}
    }
}
