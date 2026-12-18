// ---------------------------------------------------------------------------
// DisplayList.cpp - reconstructed glue sources, group "DisplayList" (2 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/DisplayList.h"
#include "mkdx/glue/render_target.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x008A3E70 - DisplayList__vtable_init_008A3E70
// symbol-map: class DisplayList, confirmed, thiscall, 4 args
// installs the DisplayList vtable 0xa168fc (constructor/destructor)
// @lift 008A3E70
// @this ecx
// @branches 3
// @indirect 3
uint32_t sub_008A3E70(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    uint32_t t13;
    uint32_t eax_unk = guest_undefined();
    (void)in_esi;
    (void)a2;
    t13 = field<uint32_t>(self, 0x14);
    gmem<uint32_t>(self) = 0xA168FC;
    if (t13 != 0) {
        invoke(gmem<uint32_t>(gmem<uint32_t>(g_00EC2B68) + 8), eax_unk);
    }
    if (field<uint32_t>(self, 0x18) != 0) {
        invoke(gmem<uint32_t>(gmem<uint32_t>(g_00EC2B68) + 0x38), field<uint32_t>(self, 0x18));
    }
    gmem<uint32_t>(self) = 0xA16904;
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x008A4050 - DisplayList__vtable_init_008A4050
// symbol-map: class DisplayList, confirmed, cdecl
// installs the DisplayList vtable 0xa168fc (constructor/destructor)
// @lift 008A4050
// @this ecx
// @branches 8
// @indirect 1
// @calls 008A4180, 008A4110
uint32_t sub_008A4050(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a2)
{
    uint32_t c = guest_undefined();
    uint32_t r16;
    uint32_t eax_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t r18;
    uint32_t t19;
    uint32_t edi_unk = guest_undefined();
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    if ((int32_t)(c << a2) <= 0) {
        r16 = invoke(gmem<uint32_t>(gmem<uint32_t>(g_00EC2B50) + 4), (c << a2) + 0x10, 0);
        if (r16 == 0) goto L_008A408B;
        gmem<uint32_t>(eax_unk) = c << a2;
        field<uint32_t>(eax_unk, 0x4) = 0;
        g_00EC2B28 += c << a2;
    }
    if (eax_unk != 0) {
        field<uint32_t>(ebp_unk, 0x8) = eax_unk;
        field<uint32_t>(ebp_unk, 0xfffffffc) = 0;
        if ((int32_t)a2 > 0) {
            do {
                if (esi_unk - 8 != 0) {
                    field<uint32_t>(esi_unk, 0xfffffffc) = 0;
                    gmem<uint32_t>(esi_unk) = 0;
                    field<uint32_t>(esi_unk, 0xfffffff8) = 0xA168FC;
                    field<uint32_t>(esi_unk, 0x4) = 0;
                    field<uint32_t>(esi_unk, 0x8) = 0;
                    field<uint32_t>(esi_unk, 0x14) = 0;
                    field<uint32_t>(esi_unk, 0xc) = 0;
                    field<uint32_t>(esi_unk, 0x10) = 0;
                }
                if ((int32_t)field<uint32_t>(ebp_unk, 0xc) > 0) {
                    r18 = sub_008A4180();
                    if ((uint8_t)r18 == 0) goto L_008A40F1;
                }
                t19 = field<uint32_t>(ebp_unk, 0xfffffffc) + 1;
                ++field<uint32_t>(ebp_unk, 0xfffffffc);
            } while ((int32_t)t19 < (int32_t)edi_unk);
        }
        return eax_unk & 0xFFFFFF00 | 1;
        L_008A40F1:;
        sub_008A4110(field<uint32_t>(ebp_unk, 0x8), field<uint32_t>(ebp_unk, 0x8));
    }
    return eax_unk & 0xFFFFFF00;
    L_008A408B:;
}
    }
}
