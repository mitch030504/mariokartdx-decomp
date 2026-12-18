// ---------------------------------------------------------------------------
// cabinet.cpp - reconstructed glue sources, group "cabinet" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/cabinet.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x008B1400 - uses_cabinet_008B1400
// symbol-map: class cabinet, likely, cdecl
// cabinet-facing helper: 4/4 imports from cabinet (CM_Get_DevNode_Registry_PropertyW,
//   CM_Get_Parent, CM_Get_Sibling)
// @lift 008B1400
// @branches 2
// @indirect 1
// @calls 008C68A1, 008B1480
uint32_t uses_cabinet_008B1400(uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t eax_unk = guest_undefined();
    uint32_t t12;
    uint32_t arg0 = guest_undefined();
    uint32_t arg1 = guest_undefined();
    uint32_t arg2 = guest_undefined();
    uint32_t r13;
    uint32_t v_m8;
    uint32_t v_m1AC;
    uint32_t v_m1A8;
    (void)a5;
    v_m8 = g_00A57ABC ^ frame;
    v_m1AC = a0;
    v_m1A8 = d0;
    do {
        t12 = gmem<uint16_t>(eax_unk);
        gmem<uint16_t>(d0 - 0x9B0EB4 + eax_unk * 1) = (uint16_t)gmem<uint16_t>(eax_unk);
    } while ((uint16_t)t12 != 0);
    r13 = CM_Locate_DevNodeW(frame - 0x198, arg0, arg1, arg2);
    if (r13 != 0) {
    return sub_008C68A1(g_00A57ABC);
    }
    return sub_008B1480(in_edi, in_esi, in_ebx);
}
    }
}
