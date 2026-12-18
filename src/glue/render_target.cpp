// ---------------------------------------------------------------------------
// render_target.cpp - reconstructed glue sources, group "render_target" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/render_target.h"
namespace mkdx {
    namespace glue {
// 0x008A4180 - render_target__init
// symbol-map: likely
// shared init for render-target/list objects, called from three vtable inits
// @lift 008A4180
// @this ecx
// @branches 4
// @indirect 2
uint32_t render_target__init(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t r13;
    uint32_t eax_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t t14;
    (void)self;
    (void)in_esi;
    if (in_eax > 0) {
        if ((int32_t)(in_eax * 4) > 0) {
            r13 = invoke(gmem<uint32_t>(gmem<uint32_t>(g_00EC2B50) + 4), in_eax * 4 + 0x10, 0);
            if (r13 == 0) goto L_008A41C5;
            gmem<uint32_t>(eax_unk) = in_eax * 4;
            field<uint32_t>(eax_unk, 0x4) = 0;
            g_00EC2B28 += in_eax * 4;
            field<uint32_t>(in_edi, 0x4) = eax_unk + 0x10;
            return eax_unk + 0x10 & 0xFFFFFF00 | eax_unk + 0x10 != 0 & 0xFF;
        }
        field<uint32_t>(edi_unk, 0x4) = 0;
        return 0;
    }
    if (field<uint32_t>(in_edi, 0x4) != 0) {
        t14 = field<uint32_t>(in_edi, 0x4);
        g_00EC2B28 -= field<uint32_t>(field<uint32_t>(in_edi, 0x4), 0xfffffff0);
        invoke(gmem<uint32_t>(gmem<uint32_t>(g_00EC2B50) + 8), t14 - 0x10, 0);
        field<uint32_t>(in_edi, 0x4) = 0;
    }
    return field<uint32_t>(in_edi, 0x4) & 0xFFFFFF00 | field<uint32_t>(in_edi, 0x4) != 0 & 0xFF;
    L_008A41C5:;
}
    }
}
