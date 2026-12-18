// ---------------------------------------------------------------------------
// clWaterRipple.cpp - reconstructed glue sources, group "clWaterRipple" (4 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/clWaterRipple.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x0076DFC0 - clWaterRipple__vtable_init_0076DFC0
// symbol-map: class clWaterRipple, confirmed, thiscall
// installs the clWaterRipple vtable 0x9f601c (constructor/destructor)
// @lift 0076DFC0
// @branches 0
// @indirect 0
uint32_t sub_0076DFC0(uint32_t in_eax)
{
    double _fp0;
    double _fp1;
    _fp0 = 0.0;
    gmem<uint32_t>(in_eax) = 0x9F601C;
    field<uint32_t>(in_eax, 0x44) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x40) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x3c) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x38) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x34) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x30) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x2c) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x28) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x24) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x20) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x1c) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x18) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x14) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x10) = f2u(_fp0);
    field<uint32_t>(in_eax, 0xc) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x8) = f2u(_fp0);
    field<uint8_t>(in_eax, 0x4) = 0;
    field<uint32_t>(in_eax, 0x40) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x3c) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x38) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x34) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x2c) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x28) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x24) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x20) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x18) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x14) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x10) = f2u(_fp0);
    field<uint32_t>(in_eax, 0xc) = f2u(_fp0);
    _fp1 = 1.0;
    field<uint32_t>(in_eax, 0x44) = f2u(_fp1);
    field<uint32_t>(in_eax, 0x30) = f2u(_fp1);
    field<uint32_t>(in_eax, 0x1c) = f2u(_fp1);
    field<uint32_t>(in_eax, 0x8) = f2u(_fp1);
    field<uint32_t>(in_eax, 0x48) = 0;
    field<uint32_t>(in_eax, 0x4c) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x50) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x54) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x58) = f2u(_fp0);
    return in_eax;
}
// 0x0076E040 - clWaterRipple__vtable_init_0076E040
// symbol-map: class clWaterRipple, confirmed, thiscall, 4 args
// installs the clWaterRipple vtable 0x9f601c (constructor/destructor)
// @lift 0076E040
// @this ecx
// @branches 3
// @indirect 2
// @calls 00847CA0
uint32_t sub_0076E040(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0)
{
    uint32_t t19;
    uint32_t t22;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    t19 = field<uint32_t>(self, 0x48);
    gmem<uint32_t>(self) = 0x9F601C;
    field<uint8_t>(self, 0x4) = 0;
    if (t19 != 0) {
        sub_00847CA0(self);
    }
    if (field<uint32_t>(self, 0x48) != 0) {
        sub_00847CA0();
        t22 = field<uint32_t>(self, 0x48);
        --g_00EAF02C;
        free(t22);
        field<uint32_t>(self, 0x48) = 0;
    }
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x0076E4F0 - clWaterRipple__vector_grow_0076E4F0
// symbol-map: likely
// Grows the clWaterRipple entry vector, reporting a malloc failure with the size and count.
// @lift 0076E4F0
// @branches 5
// @indirect 8
// @calls 00847AC0, 0076DFC0
uint32_t clWaterRipple__vector_grow_0076E4F0(uint32_t in_ebx, uint32_t in_edi, uint32_t a1)
{
    uint32_t r41;
    uint32_t ebx_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t r46;
    uint32_t eax_unk = guest_undefined();
    uint32_t t50;
    (void)in_ebx;
    (void)in_edi;
    (void)a1;
    L_0076E4F0:;
    ++g_00EAF02C;
    r41 = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(malloc(0x5C)));
    if (r41 == ebx_unk) {
        ChangeDisplaySettingsW(ebx_unk, ebx_unk);
        sprintf(g_00EAF02C, 0xEAB8A0, 0xA10178, 0x5C, g_00EAF02C);
        MessageBoxA(ebx_unk, 0xEAB8A0, 0xA10168, 0x51000);
        L_0076E547:;
        field<uint32_t>(ebp_unk, 0xfffffffc) = edi_unk;
        if (edi_unk != ebx_unk) {
            ++g_00EAF02C;
            r46 = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(malloc(0x228)));
            if (r46 != ebx_unk) goto L_0076E5F9;
            ChangeDisplaySettingsW(ebx_unk, ebx_unk);
            sprintf(0xEAB8A0, 0xA10178, 0x228, g_00EAF02C);
            MessageBoxA(ebx_unk, 0xEAB8A0, 0xA10168, 0x51000);
            L_0076E5A6:;
            t50 = field<uint32_t>(ebp_unk, 0xc);
            field<uint32_t>(edi_unk, 0x48) = eax_unk;
            sub_00847AC0(t50, field<uint32_t>(ebp_unk, 0xc), ebx_unk, 4, ebx_unk, 1, ebx_unk);
            if (field<uint32_t>(edi_unk, 0x48) == ebx_unk) goto L_0076E5CE;
            field<uint32_t>(eax_unk, 0x134) = 2;
        }
        field<uint32_t>(ebp_unk, 0xfffffffc) += 4;
        --field<uint32_t>(ebp_unk, 0xfffffff8);
        if (field<uint32_t>(ebp_unk, 0xfffffff8) - 1 != 0) goto L_0076E4F0;
        field<uint8_t>(field<uint32_t>(ebp_unk, 0x8), 0x244) = (uint8_t)ebx_unk;
    return guest_undefined();
    }
    sub_0076DFC0(guest_undefined());
    goto L_0076E547;
    L_0076E5F9:;
    gmem<uint32_t>(eax_unk) = ebx_unk;
    field<uint32_t>(eax_unk, 0x4) = ebx_unk;
    field<uint32_t>(eax_unk, 0x8) = ebx_unk;
    field<uint32_t>(eax_unk, 0xc) = ebx_unk;
    field<uint16_t>(eax_unk, 0x18) = 1;
    field<uint32_t>(eax_unk, 0x1c) = ebx_unk;
    goto L_0076E5A6;
    L_0076E5CE:;
}
// 0x0076E547 - clWaterRipple__vector_grow_tail_0076E547
// symbol-map: likely
// Tail body of the clWaterRipple vector growth, sharing the malloc-failure report.
// @lift 0076E547
// @branches 4
// @indirect 4
// @calls 00847AC0, 0076E4F0
uint32_t clWaterRipple__vector_grow_tail_0076E547(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a0)
{
    uint32_t r38;
    uint32_t eax_unk = guest_undefined();
    uint32_t t42;
    uint32_t r47 = guest_undefined();
    field<uint32_t>(a0, 0xfffffffc) = in_edi;
    if (in_edi != in_ebx) {
        ++g_00EAF02C;
        r38 = invoke(in_esi, 0x228);
        if (r38 != in_ebx) goto L_0076E5F9;
        ChangeDisplaySettingsW(in_ebx, in_ebx);
        sprintf(0xEAB8A0, 0xA10178, 0x228, g_00EAF02C);
        MessageBoxA(in_ebx, 0xEAB8A0, 0xA10168, 0x51000);
        L_0076E5A6:;
        t42 = field<uint32_t>(a0, 0xc);
        field<uint32_t>(in_edi, 0x48) = eax_unk;
        sub_00847AC0(t42, field<uint32_t>(a0, 0xc), in_ebx, 4, in_ebx, 1, in_ebx);
        if (field<uint32_t>(in_edi, 0x48) == in_ebx) goto L_0076E5CE;
        field<uint32_t>(field<uint32_t>(in_edi, 0x48), 0x134) = 2;
    }
    field<uint32_t>(a0, 0xfffffffc) += 4;
    --field<uint32_t>(a0, 0xfffffff8);
    if (field<uint32_t>(a0, 0xfffffff8) - 1 != 0) {
    return sub_0076E4F0();
    }
    field<uint8_t>(field<uint32_t>(a0, 0x8), 0x244) = (uint8_t)in_ebx;
    return r47;
    L_0076E5F9:;
    gmem<uint32_t>(eax_unk) = in_ebx;
    field<uint32_t>(eax_unk, 0x4) = in_ebx;
    field<uint32_t>(eax_unk, 0x8) = in_ebx;
    field<uint32_t>(eax_unk, 0xc) = in_ebx;
    field<uint16_t>(eax_unk, 0x18) = 1;
    field<uint32_t>(eax_unk, 0x1c) = in_ebx;
    goto L_0076E5A6;
    L_0076E5CE:;
}
    }
}
