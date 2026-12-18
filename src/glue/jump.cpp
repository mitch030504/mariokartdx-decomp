// ---------------------------------------------------------------------------
// jump.cpp - reconstructed glue sources, group "jump" (2 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/jump.h"
namespace mkdx {
    namespace glue {
// 0x0064B000 - jump_table_entry_0064B000
// symbol-map: likely
// Entry 3 of the 5-dword jump table at 0x64AFF4 consumed by clUniqueChipDrill's deleting
//   destructor; it is table data, not an executable function.
// @lift 0064B000
// @branches 0
// @indirect 1
uint32_t jump_table_entry_0064B000()
{
    invoke(0xCC6514B4);
    return guest_undefined();
}
// 0x00870B10 - jump_table_lookup_00870B10
// symbol-map: likely
// dispatches an id (0..0x74) through a byte index table to a small code
// @lift 00870B10
// @branches 16
// @indirect 1
uint32_t jump_table_lookup_00870B10(uint32_t in_eax)
{
    uint32_t _jt;
    if (in_eax <= 0x74) {
        _jt = gmem<uint32_t>(field<uint8_t>(in_eax, 0x870bbc) * 4 + 0x870B7C);
        if (_jt != 0x870B23) {
            if (_jt == 0x870B29) goto L_00870B29;
            if (_jt == 0x870B2F) goto L_00870B2F;
            if (_jt == 0x870B35) goto L_00870B35;
            if (_jt == 0x870B3B) goto L_00870B3B;
            if (_jt == 0x870B41) goto L_00870B41;
            if (_jt == 0x870B47) goto L_00870B47;
            if (_jt == 0x870B4D) goto L_00870B4D;
            if (_jt == 0x870B53) goto L_00870B53;
            if (_jt == 0x870B59) goto L_00870B59;
            if (_jt == 0x870B5F) goto L_00870B5F;
            if (_jt == 0x870B65) goto L_00870B65;
            if (_jt == 0x870B6B) goto L_00870B6B;
            if (_jt == 0x870B71) goto L_00870B71;
            if (_jt == 0x870B77) goto L_00870B77;
    return invoke(_jt);
        }
        return 0x1C;
        L_00870B29:;
        return 0x55;
        L_00870B2F:;
        return 0x56;
        L_00870B35:;
        return 0x41;
        L_00870B3B:;
        return 0x18;
        L_00870B41:;
        return 0x57;
        L_00870B47:;
        return 0x23;
        L_00870B4D:;
        return 11;
        L_00870B53:;
        return 0x36;
        L_00870B59:;
        return 0x22;
        L_00870B5F:;
        return 10;
        L_00870B65:;
        return 0x29;
        L_00870B6B:;
        return 0x10;
        L_00870B71:;
        return 2;
    }
    return 0;
    L_00870B77:;
}
    }
}
