// ---------------------------------------------------------------------------
// record7.cpp - reconstructed glue sources, group "record7" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/record7.h"
namespace mkdx {
    namespace glue {
// 0x007C1B80 - record7_index_offset_007C1B80
// symbol-map: likely
// maps (id, field) to a byte offset id*7+field
// @lift 007C1B80
// @this ecx
// @branches 10
// @indirect 1
uint32_t record7_index_offset_007C1B80(uint32_t in_eax, uint32_t self)
{
    uint32_t _jt;
    uint32_t edx_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    if (in_eax != 5) goto L_007C1B8A;
    L_007C1B8A:;
    if (self <= 11) {
        _jt = gmem<uint32_t>(self * 4 + 0x7C1C0C);
        if (_jt != 0x7C1B96) {
            if (_jt == 0x7C1BA4) goto L_007C1BA4;
            if (_jt == 0x7C1BB5) goto L_007C1BB5;
            if (_jt == 0x7C1BC6) goto L_007C1BC6;
            if (_jt == 0x7C1BD7) goto L_007C1BD7;
            if (_jt == 0x7C1BE8) goto L_007C1BE8;
            if (_jt == 0x7C1BF9) goto L_007C1BF9;
            if (_jt == 0x7C1BFE) goto L_007C1BFE;
    return invoke(_jt);
        }
        return edx_unk * 8 - edx_unk;
        L_007C1BA4:;
        return edx_unk * 8 - edx_unk + 1;
        L_007C1BB5:;
        return edx_unk * 8 - edx_unk + 2;
        L_007C1BC6:;
        return edx_unk * 8 - edx_unk + 3;
        L_007C1BD7:;
        return edx_unk * 8 - edx_unk + 4;
        L_007C1BE8:;
        return edx_unk * 8 - edx_unk + 5;
        L_007C1BF9:;
    }
    return edx_unk * 8 - edx_unk + ecx_unk;
    L_007C1BFE:;
}
    }
}
