// ---------------------------------------------------------------------------
// clRollText.cpp - reconstructed glue sources, group "clRollText" (7 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/clRollText.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x007C3960 - clRollText__dtor_00A03CAC
// symbol-map: class clRollText, confirmed, thiscall, 4 args
// vtable slot 0 of clRollText (RTTI vftable 0xa03cac)
// @lift 007C3960
// @this ecx
// @branches 1
// @indirect 1
// @calls 0060D900, 00402CD0
uint32_t clRollText__dtor_00A03CAC(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t ebp_unk = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m14;
    uint32_t v_m8;
    uint32_t v_m18;
    (void)a2;
    g_exceptionList = frame - 12;
    v_m14 = self;
    gmem<uint32_t>(self) = 0xA03CAC;
    v_m8 = 0;
    v_m18 = self + 0x10;
    field<uint32_t>(self, 0x10) = 0x9DAB14;
    v_m8 = 1;
    sub_0060D900(self + 0x10 + 0x84, g_00A57ABC ^ frame, in_edi, in_esi);
    v_m8 = 0;
    sub_00402CD0(self + 0x10 + 12);
    gmem<uint32_t>(self) = 0xA03CC8;
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return self;
}
// 0x007C3A00 - clRollText__dtor_delete_00A03CAC
// symbol-map: class clRollText, confirmed, thiscall, 4 args
// vtable slot 1 of clRollText (RTTI vftable 0xa03cac)
// @lift 007C3A00
// @this ecx
// @branches 1
// @indirect 1
// @calls 007C3A80
uint32_t clRollText__dtor_delete_00A03CAC(uint32_t self, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    double _fp0;
    uint32_t t20 = guest_undefined();
    uint32_t t23;
    uint32_t v_mC;
    _fp0 = a0;
    v_mC = _fp0;
    invoke(t20, self + 0x10, in_edi, a2);
    if (field<uint8_t>(self, 0x2bc) == 0) {
    return sub_007C3A80(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
    }
    t23 = field<uint32_t>(self, 0x4);
    field<uint32_t>(self, 0x2ac) = field<uint32_t>(self, 0x4);
    field<uint32_t>(self, 0x2b0) = field<uint32_t>(self, 0x8);
    return t23;
}
// 0x007C3A50 - clRollText__vslot2_00A03CAC
// symbol-map: class clRollText, confirmed, cdecl
// vtable slot 2 of clRollText (RTTI vftable 0xa03cac)
// @lift 007C3A50
// @branches 2
// @indirect 1
uint32_t clRollText__vslot2_00A03CAC()
{
    uint32_t ecx_unk = guest_undefined();
    uint32_t c = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t fpu_sw;
    if (field<uint8_t>(ecx_unk, 0x2bc) != 0) {
        fpush(c, field<uint32_t>(ecx_unk, 0x8));
        fpu_sw = fcompare(*fst(c, 0), g_00A17808);
        fpop(c);
        if (((uint8_t)(eax_unk >> 8) & 0x41) == 0) goto L_007C3A74;
    return invoke(field<uint32_t>(field<uint32_t>(ecx_unk, 0x10), 0x10));
    }
    return guest_undefined();
    L_007C3A74:;
}
// 0x007C3A80 - clRollText__helper_007C3A80
// symbol-map: class clRollText, likely, cdecl
// helper used only by clRollText methods (1/1 named callers)
// @lift 007C3A80
// @this ecx
// @branches 2
// @indirect 2
// @calls 00891070
uint32_t sub_007C3A80(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4)
{
    uint32_t r16;
    uint32_t r20;
    uint32_t v_m8;
    r16 = invoke(field<uint32_t>(field<uint32_t>(in_edi, 0x10), 0x8), in_esi, self, a4);
    if ((uint8_t)r16 != 0) {
        invoke(field<uint32_t>(field<uint32_t>(in_edi, 0x74), 0x14), 0xAADCA3CB, field<uint32_t>(in_edi, 0x2b8), in_ebx);
        if (field<uint32_t>(field<uint32_t>(in_edi, 0x24), 0xd4) != 0) {
            v_m8 = 0xAADCA3CB;
            r20 = sub_00891070();
            gmem<uint32_t>(r20) = in_edi + 0x2CC;
        }
        field<uint8_t>(in_edi, 0x2bc) = 1;
    }
    return guest_undefined();
}
// 0x007C3AF0 - clRollText__vslot3_00A03CAC
// symbol-map: class clRollText, confirmed, thiscall
// vtable slot 3 of clRollText (RTTI vftable 0xa03cac)
// @lift 007C3AF0
// @this ecx
// @branches 0
// @indirect 0
uint32_t clRollText__vslot3_00A03CAC(uint32_t self)
{
    return gmem<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x2b4), 0x2c) + (field<uint32_t>(self, 0x2b8) + field<uint32_t>(self, 0x2b8) * 4) * 8 + 12);
}
// 0x007C3B10 - clRollText__vslot4_00A03CAC
// symbol-map: class clRollText, confirmed, thiscall
// vtable slot 4 of clRollText (RTTI vftable 0xa03cac)
// @lift 007C3B10
// @this ecx
// @branches 0
// @indirect 0
uint32_t clRollText__vslot4_00A03CAC(uint32_t in_eax, uint32_t self)
{
    return in_eax & 0xFFFFFF00 | field<uint8_t>(self, 0x2bc) & 0xFF;
}
// 0x007C3B60 - table_dispatch_007C3B60
// symbol-map: class clRollText, likely, thiscall
// address appears in a run of function pointers (indirect dispatch table)
// @lift 007C3B60
// @this ecx
// @branches 1
// @indirect 1
uint32_t table_dispatch_007C3B60(uint32_t self, uint32_t a1)
{
    double _fp0;
    uint32_t t11 = guest_undefined();
    uint32_t r12;
    uint32_t fpu_sw;
    uint32_t v_m10;
    uint32_t v_m8;
    (void)a1;
    _fp0 = field<uint32_t>(self, 0x8);
    v_m10 = _fp0;
    r12 = invoke(t11);
    v_m8 = 0 - r12;
    _fp0 = 0 - r12;
    fpu_sw = fcompare(_fp0, _fp0);
    if (((uint8_t)((0 - r12 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
        return 1;
    }
    return 0;
}
    }
}
