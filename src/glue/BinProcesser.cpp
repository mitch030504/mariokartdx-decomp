// ---------------------------------------------------------------------------
// BinProcesser.cpp - reconstructed glue sources, group "BinProcesser" (3 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/BinProcesser.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x00849360 - BinProcesser__vslot2_00A11034
// symbol-map: class BinProcesser, confirmed, stdcall, 4 args
// vtable slot 2 of BinProcesser (RTTI vftable 0xa11034)
// @lift 00849360
// @branches 4
// @indirect 3
uint32_t BinProcesser__vslot2_00A11034(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0)
{
    uint32_t t16;
    uint32_t esi_unk = guest_undefined();
    uint32_t t19;
    uint32_t eax_unk = guest_undefined();
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a1;
    if (field<uint8_t>(a0, 0x8) == 0) {
        if (field<uint32_t>(a0, 0x4) != 0) {
            if (field<uint32_t>(field<uint32_t>(a0, 0x4), 0x4) != 0) {
                t16 = field<uint32_t>(a0, 0x4);
                --g_00EAF02C;
                free();
                field<uint32_t>(t16, 0x4) = 0;
            }
            if (field<uint32_t>(esi_unk, 0x1c) != 0) {
                invoke(field<uint32_t>(esi_unk, 0x1c), field<uint32_t>(esi_unk, 0x4), 0, field<uint32_t>(esi_unk, 0x20));
            }
            t19 = field<uint32_t>(esi_unk, 0x28);
            field<uint32_t>(esi_unk, 0x8) = 0;
            field<uint32_t>(esi_unk, 0xc) = 0;
            field<uint8_t>(esi_unk, 0x10) = 1;
            field<uint32_t>(t19, 0x4) = 0;
            field<uint8_t>(t19, 0x8) = 0;
            field<uint32_t>(esi_unk, 0x28) = 0;
        }
    }
    --g_00EAF02C;
    free(eax_unk);
    return 0;
}
// 0x008493E0 - BinProcesser__dtor_00A11034
// symbol-map: class BinProcesser, confirmed, stdcall, 12 args
// vtable slot 0 of BinProcesser (RTTI vftable 0xa11034)
// @lift 008493E0
// @branches 1
// @indirect 0
// @calls 008495F0
uint32_t BinProcesser__dtor_00A11034(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1, uint32_t a2)
{
    (void)in_ebx;
    (void)in_esi;
    (void)a3;
    (void)a2;
    if (field<uint32_t>(a0, 0x4) != 0) {
        sub_008495F0(a1, in_edi);
    }
    field<uint8_t>(a0, 0x8) = 1;
    return 0;
}
// 0x00849560 - BinProcesser__vtable_init_00849560
// symbol-map: class BinProcesser, confirmed, thiscall, 8 args
// installs the BinProcesser vtable 0xa11034 (constructor/destructor)
// @lift 00849560
// @this ecx
// @branches 2
// @indirect 2
// @calls 00830CA0
uint32_t sub_00849560(uint32_t self, uint32_t in_esi, uint32_t a4, uint32_t a0, uint32_t a1)
{
    uint32_t arg0 = guest_undefined();
    uint32_t arg1 = guest_undefined();
    uint32_t r11;
    uint32_t eax_unk = guest_undefined();
    (void)a4;
    (void)a0;
    if (g_00EC374C == 0) {
        return 0;
    }
    field<uint32_t>(in_esi, 0x1c) = a1;
    field<uint32_t>(in_esi, 0xc) = 0;
    field<uint8_t>(in_esi, 0x10) = 0;
    field<uint32_t>(in_esi, 0x20) = self;
    field<uint32_t>(in_esi, 0x24) = 11;
    D3DX10CreateAsyncFileLoaderA(self, arg0, arg1);
    r11 = sub_00830CA0(12);
    if (r11 == 0) {
        gmem<uint32_t>(eax_unk) = 0xA11034;
    }
    field<uint32_t>(in_esi, 0x28) = eax_unk;
    field<uint32_t>(eax_unk, 0x4) = in_esi;
    field<uint8_t>(eax_unk, 0x8) = 0;
    invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(g_00EC374C)) + 12), gmem<uint32_t>(g_00EC374C), a1, field<uint32_t>(in_esi, 0x28), 0, 0);
    return 1;
}
    }
}
