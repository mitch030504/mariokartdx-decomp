// ---------------------------------------------------------------------------
// subinterface.cpp - reconstructed glue sources, group "subinterface" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/subinterface.h"
namespace mkdx {
    namespace glue {
// 0x00794000 - subinterface_param_apply_00794000
// symbol-map: likely
// Routes an enable to one of three sub-interfaces by state id: states 0-4 set 0x2EBF051B=2 on
//   +0x64, state 5 sets 0x5DF9FD12=2 on +0xF0, states 6-7 set 0x13BEE139=2 on +0x180.
// @lift 00794000
// @branches 4
// @indirect 4
uint32_t subinterface_param_apply_00794000(uint32_t in_eax)
{
    uint32_t _jt;
    uint32_t eax_unk = guest_undefined();
    if (field<uint32_t>(in_eax, 0x8c) <= 7) {
        _jt = gmem<uint32_t>(field<uint32_t>(in_eax, 0x8c) * 4 + 0x794054);
        if (_jt != 0x794012) {
            if (_jt == 0x794025) goto L_00794025;
            if (_jt == 0x79403B) goto L_0079403B;
    return invoke(_jt);
        }
    return invoke(field<uint32_t>(field<uint32_t>(eax_unk, 0x64), 0x14), 0x2EBF051B, 2);
        L_00794025:;
    return invoke(field<uint32_t>(field<uint32_t>(eax_unk, 0xf0), 0x14), 0x5DF9FD12, 2);
        L_0079403B:;
        invoke(field<uint32_t>(field<uint32_t>(eax_unk, 0x180), 0x14), 0x13BEE139, 2);
    }
    return guest_undefined();
}
    }
}
