// ---------------------------------------------------------------------------
// continue.cpp - reconstructed glue sources, group "continue" (2 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/continue.h"
namespace mkdx {
    namespace glue {
// 0x007BE960 - continue_scene_enable_007BE960
// symbol-map: likely
// sets the continue scene +0xD4 enable flag from auth id, mode and continue availability
// @lift 007BE960
// @this ecx
// @branches 8
// @indirect 0
// @calls 007BEAB0
uint32_t continue_scene_enable_007BE960(uint32_t self, uint32_t in_ebx, uint32_t in_esi)
{
    uint32_t ecx_unk = guest_undefined();
    uint32_t r4;
    uint32_t ebx_unk = guest_undefined();
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    field<uint16_t>(g_00EAEE6C, 0xd8) = 0;
    field<uint32_t>(g_00EAEE6C, 0xdc) = 0;
    field<uint32_t>(g_00EAEE6C, 0xe0) = 0;
    if (field<uint32_t>(g_00EAEE5C, 0x108) == 0xFFFFFFFF) {
    }
    if (g_00EB8F88 == 4) {
        if (g_00EB8F88 == 3) goto L_007BE9BB;
        if (g_00EB8F88 == 8) goto L_007BE9BB;
        if (g_00EB8F88 == 6) goto L_007BE9BB;
    }
    if ((uint8_t)ecx_unk == 0) {
        r4 = sub_007BEAB0();
        if ((uint8_t)r4 != 0) {
            if ((uint8_t)ebx_unk == 0) goto L_007BE9DB;
        }
        field<uint32_t>(g_00EAEE6C, 0xd4) = 0;
    return guest_undefined();
    }
    field<uint32_t>(g_00EAEE6C, 0xd4) = 1;
    return guest_undefined();
    L_007BE9BB:;
    L_007BE9DB:;
}
// 0x007BEAB0 - continue_available_007BEAB0
// symbol-map: likely
// returns whether a continue is available from the auth id and the saved continue counter
// @lift 007BEAB0
// @branches 5
// @indirect 0
uint32_t continue_available_007BEAB0()
{
    uint32_t ecx_unk = guest_undefined();
    if (field<uint32_t>(g_00EAEE5C, 0x108) >= 0) {
        if (field<uint32_t>(g_00EAEE5C, 0x108) == 0xFFFFFFFF) goto L_007BEAD5;
    }
    if (field<uint8_t>(g_00EC2A08, 0x1a8) == 0) {
        if (field<uint8_t>(field<uint32_t>(field<uint32_t>(g_00EC2A08, 0x190), 0x34), 0x1a) == 0) goto L_007BEAF3;
        if ((uint8_t)ecx_unk == 0) goto L_007BEAF3;
        return 1;
    }
    return 0;
    L_007BEAD5:;
    L_007BEAF3:;
}
    }
}
