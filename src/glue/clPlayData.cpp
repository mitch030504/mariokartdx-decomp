// ---------------------------------------------------------------------------
// clPlayData.cpp - reconstructed glue sources, group "clPlayData" (2 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/clPlayData.h"
namespace mkdx {
    namespace glue {
// 0x00893B70 - clPlayData__document_parse
// symbol-map: class clPlayData, likely
// parses a play-data document: builds the default JSON value, looks up the key in the map and
//   creates/records the clPlayData_Bookkeep entry
// @lift 00893B70
// @branches 4
// @indirect 0
// @calls 00830CA0, 00893FD0, 00893320, 00893280, 00894650, 00892F00, 00892EB0, 00892E40, 00893120, 008949F0, 00894B20, 00893A30
uint32_t clPlayData__document_parse(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    uint32_t esp_after_call36 = guest_undefined();
    uint32_t esp_unk = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t r59;
    uint32_t esp_after_call37 = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t esp_after_call39 = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t t63;
    uint32_t r64;
    uint32_t r65;
    uint32_t esp_after_call43 = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t esp_after_call44 = guest_undefined();
    uint32_t esp_after_call45 = guest_undefined();
    uint32_t t71;
    uint32_t r72;
    uint32_t esp_after_call47 = guest_undefined();
    uint32_t esp_after_call48 = guest_undefined();
    uint32_t t74;
    uint32_t g_exceptionList;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    g_exceptionList = esp_after_call36 + -16 + 0x40;
    if (field<uint8_t>(a0, 0x8) == 0) {
        gmem<uint32_t>(esp_after_call0 + -4 + 0x20) = field<uint32_t>(esp_unk, 0x1c) & 0xFFFFFE07 | 7;
        gmem<uint32_t>(esp_after_call0 + -4 + 0x24) = 0;
        r59 = sub_00830CA0(0x10);
        gmem<uint32_t>(esp_after_call37 + 4 + 0x10) = r59;
        gmem<uint32_t>(esp_after_call37 + 4 + 0x48) = 0;
        if (r59 == 0) {
            sub_00893FD0();
        }
        field<uint32_t>(esp_unk, 0x14) = eax_unk;
        field<uint32_t>(esp_unk, 0x48) = 1;
        sub_00893320();
        gmem<uint32_t>(esp_after_call39 + 0x48) = 0xFFFFFFFF;
        sub_00893280();
    }
    t63 = field<uint32_t>(ebp_unk, 0xc);
    field<uint32_t>(esp_unk, 0x14) = field<uint32_t>(ebp_unk, 0xc);
    field<uint32_t>(esp_unk, 0x18) = 2;
    field<uint32_t>(esp_unk, 0x48) = 2;
    r64 = sub_00894650(t63);
    if (r64 != gmem<uint32_t>(gmem<uint32_t>(a0) + 4)) {
        r65 = sub_00892F00(esp_unk + 0x14);
        if ((uint8_t)r65 == 0) goto L_00893C65;
        field<uint32_t>(esp_unk, 0x48) = 0xFFFFFFFF;
        sub_00892EB0();
        g_exceptionList = gmem<uint32_t>(esp_after_call43 + 0x40);
        return esi_unk + 0x18;
    }
    sub_00892E40();
    gmem<uint8_t>(esp_after_call44 + -4 + 0x4C) = 3;
    sub_00893120(esp_after_call44 + -4 + 0x30, 0xEC2460);
    t71 = field<uint32_t>(ebp_unk, 0x8);
    gmem<uint8_t>(esp_after_call45 + 0x48) = 4;
    r72 = sub_008949F0(gmem<uint32_t>(t71), esp_after_call45 + 0x24);
    sub_00894B20(esi_unk, r72);
    t74 = gmem<uint32_t>(esp_after_call47 + 0x10);
    gmem<uint8_t>(esp_after_call47 + -4 + 0x4C) = 2;
    sub_00893A30(esp_after_call47 + 0x24, esp_after_call47 + 0x24);
    g_exceptionList = gmem<uint32_t>(esp_after_call48 + 0x40);
    return t74 + 0x18;
    L_00893C65:;
}
// 0x00893CE0 - clPlayData__bookkeep_access
// symbol-map: class clPlayData, likely
// returns the clPlayData_Bookkeep for the given key, substituting the 0xEC2460 default sentinel
//   and creating the record on demand
// @lift 00893CE0
// @this ecx
// @branches 1
// @indirect 0
// @calls 00893AD0, 00893120
uint32_t clPlayData__bookkeep_access(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t a4, uint32_t a0)
{
    uint32_t r7;
    uint32_t eax_unk = guest_undefined();
    uint32_t v_m8;
    (void)a0;
    v_m8 = 0;
    r7 = sub_00893AD0(self, in_eax, self, a4);
    if (r7 != 0xEC2460) goto L_00893CFB;
    L_00893CFB:;
    sub_00893120(in_esi, eax_unk);
    return in_esi;
}
    }
}
