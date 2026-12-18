// ---------------------------------------------------------------------------
// render2d.cpp - reconstructed glue sources, group "render2d" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/render2d.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x00849910 - screen_label_append
// symbol-map: class render2d, confirmed, thiscall, 24 args
// appends a label record (x, y, 0x100-byte text, 4 params) to the bounded 0x100-entry label
//   array
// @lift 00849910
// @this ecx
// @branches 5
// @indirect 1
uint32_t screen_label_append(uint32_t self, uint32_t d0, uint32_t in_esi, uint32_t in_edi, uint32_t a9, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5)
{
    int64_t _p;
    (void)in_edi;
    (void)a9;
    if ((int32_t)field<uint32_t>(in_esi, 0x11c04) < 0x100) {
        if ((int32_t)d0 < 0xFFFFFFCE) goto L_008499D5;
        if ((int32_t)d0 <= (int32_t)field<uint32_t>(g_00EC29C0, 0x4)) {
            if ((int32_t)self < 0xFFFFFFCE) goto L_008499D4;
            if ((int32_t)self > (int32_t)field<uint32_t>(g_00EC29C0, 0x8)) goto L_008499D4;
            _p = field<uint32_t>(in_esi, 0x11c04) * 0x11C;
            gmem<uint32_t>(_p + in_esi * 1 + 4) = d0;
            _p = field<uint32_t>(in_esi, 0x11c04) * 0x11C;
            gmem<uint32_t>(_p + in_esi * 1 + 8) = self;
            _p = field<uint32_t>(in_esi, 0x11c04) * 0x11C;
            strcpy_s(a0);
            _p = field<uint32_t>(in_esi, 0x11c04) * 0x11C;
            gmem<uint32_t>(_p + in_esi * 1 + 0x10C) = a2;
            gmem<uint32_t>(_p + in_esi * 1 + 0x10C + 4) = a3;
            gmem<uint32_t>(_p + in_esi * 1 + 0x10C + 8) = a4;
            gmem<uint32_t>(_p + in_esi * 1 + 0x10C + 12) = a5;
            _p = (field<uint32_t>(in_esi, 0x11c04) + 1) * 0x11C;
            gmem<uint32_t>(_p + in_esi * 1) = a1;
            ++field<uint32_t>(in_esi, 0x11c04);
        }
    }
    return guest_undefined();
    L_008499D4:;
    L_008499D5:;
}
    }
}
