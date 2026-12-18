// ---------------------------------------------------------------------------
// param.cpp - reconstructed glue sources, group "param" (7 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/param.h"
namespace mkdx {
    namespace glue {
// 0x00776440 - param_block_reset_00776440
// symbol-map: likely
// Resets a block of hashed parameters to 0 on the interface at this+0x84, then exports +0x9C
//   and the table entry it selects.
// @lift 00776440
// @branches 1
// @indirect 5
uint32_t param_block_reset_00776440(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t edi_unk = guest_undefined();
    invoke(field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14), 0x38BB2535, 0, in_edi, in_esi);
    invoke(field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14), 0xD460E2C9, 0);
    goto L_00776480;
    do {
        invoke(field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14), gmem<uint32_t>(edi_unk), 0);
    } while (edi_unk + 4 < 0xA9CB70);
    invoke(field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14), 0x184AED9B, field<uint32_t>(in_eax, 0x9c));
    return invoke(field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14), 0xA02CA52, gmem<uint32_t>(field<uint32_t>(in_eax, 0x9c) * 4 + 0x990890));
    L_00776480:;
}
// 0x007764F0 - param_flags_export_007764F0
// symbol-map: likely
// Sets 50 keyed parameters from the counters at [[0xEAEEC4]], then exports +0x94/+0xA0 from the
//   current +0x9C selection.
// @lift 007764F0
// @branches 9
// @indirect 1
uint32_t param_flags_export_007764F0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0)
{
    uint32_t edi_unk = guest_undefined();
    uint32_t t25;
    uint32_t t26 = guest_undefined();
    uint32_t v_mC_unk = guest_undefined();
    uint32_t t28;
    uint32_t esi_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t v_m5_unk = guest_undefined();
    uint32_t v_m14_unk = guest_undefined();
    uint32_t t30;
    uint32_t v_m10;
    uint32_t v_mC;
    uint32_t v_m5;
    uint32_t v_m14;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a1;
    v_m10 = g_00EAEEC4;
    v_mC = 0;
    v_m5 = 1;
    L_00776510:;
    t25 = field<uint32_t>(a0, 0x84) + 0x58;
    t28 = (int32_t)gmem<uint32_t>(gmem<uint32_t>(g_00EAEEC4) + field<uint32_t>(edi_unk, 0x9907c8) * 4 + 4) >= 0x64 & 0xFF;
    v_m14 = (int32_t)gmem<uint32_t>(gmem<uint32_t>(g_00EAEEC4) + field<uint32_t>(edi_unk, 0x9907c8) * 4 + 4) >= 0x64 & 0xFF;
    invoke(t26, field<uint32_t>(edi_unk, 0xa9ca80), (int32_t)gmem<uint32_t>(gmem<uint32_t>(g_00EAEEC4) + field<uint32_t>(edi_unk, 0x9907c8) * 4 + 4) >= 0x64 & 0xFF);
    v_mC = v_mC_unk + t28;
    goto L_00776550;
    do {
        if (gmem<uint32_t>(gmem<uint32_t>(esi_unk * 4 + 0xA918EC)) != 0xFFFFFFFF) {
            do {
                if (eax_unk == ebx_unk) goto L_0077657D;
            } while (gmem<uint32_t>(edx_unk + ecx_unk * 4 + 4) != 0xFFFFFFFF);
        }
    } while (esi_unk + 1 < 10);
    L_0077657D:;
    if (esi_unk == gmem<uint32_t>(field<uint32_t>(a0, 0x9c) * 4 + 0x99079C)) {
        if (v_m5_unk == 0) goto L_007765B1;
        if (v_m14_unk != 1) {
            if (gmem<uint32_t>(gmem<uint32_t>(g_00EAEEC4) + field<uint32_t>(edi_unk, 0x9907c8) * 4 + 4) == 0) goto L_007765B1;
        }
        v_m5 = 0;
    }
    if ((int32_t)(edi_unk + 4) < 0xC8) goto L_00776510;
    t30 = v_mC_unk;
    field<uint8_t>(a0, 0xa0) = (uint8_t)(edx_unk & 0xFFFFFF00 | v_m5_unk & 0xFF);
    field<uint32_t>(a0, 0x94) = t30;
    return a0;
    L_00776550:;
    L_007765B1:;
}
// 0x007765E0 - param_state_export_007765E0
// symbol-map: likely
// Exports the phase state fields +0x94/+0x98/+0xA0 to the interface at this+0x84 through four
//   keyed setter calls.
// @lift 007765E0
// @branches 0
// @indirect 4
uint32_t param_state_export_007765E0(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi)
{
    invoke(field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14), 0x41181B1C, (field<uint8_t>(in_eax, 0xa0) == 0 & 0xFF) + 1, in_edi, in_esi, in_ebx);
    invoke(field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14), 0xDD07BC9D, field<uint32_t>(in_eax, 0x94));
    invoke(field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14), 0x5E479724, field<uint32_t>(in_eax, 0x98));
    return invoke(field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14), 0x626D7039, 0);
}
// 0x007816B0 - param_query_enable_007816B0
// symbol-map: likely
// When this->vtable+8 predicate is true, queries key 0xC39E6413 and sets it to 1 if the result
//   is 2 or 4.
// @lift 007816B0
// @branches 3
// @indirect 3
uint32_t param_query_enable_007816B0(uint32_t in_eax, uint32_t in_esi)
{
    uint32_t r10;
    uint32_t r11;
    uint32_t eax_unk = guest_undefined();
    r10 = invoke(gmem<uint32_t>(gmem<uint32_t>(in_eax) + 8), in_esi);
    if ((uint8_t)r10 != 0) {
        r11 = invoke(field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x20), 0xC39E6413);
        if ((uint8_t)r11 != 2) {
            if ((uint8_t)eax_unk != 4) goto L_007816EC;
        }
        invoke(field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14), 0xC39E6413, 1);
    }
    return guest_undefined();
    L_007816EC:;
}
// 0x00782B90 - param_query_enable_multi_00782B90
// symbol-map: likely
// Enables three keyed parameters (0x6F01F516, 0x15C2C329, 0xB663B60F) when each query returns
//   1, then stores state 7 at +0x8C.
// @lift 00782B90
// @branches 3
// @indirect 6
uint32_t param_query_enable_multi_00782B90(uint32_t in_esi, uint32_t in_edi)
{
    uint32_t r19;
    uint32_t r21;
    uint32_t r23;
    r19 = invoke(field<uint32_t>(field<uint32_t>(in_edi, 0x64), 0x18), 0x6F01F516, in_esi);
    if (r19 == 1) {
        invoke(field<uint32_t>(field<uint32_t>(in_edi, 0x64), 0x14), 0x6F01F516, 2);
    }
    r21 = invoke(field<uint32_t>(field<uint32_t>(in_edi, 0x64), 0x18), 0x15C2C329);
    if (r21 == 1) {
        invoke(field<uint32_t>(field<uint32_t>(in_edi, 0x64), 0x14), 0x15C2C329, 2);
    }
    r23 = invoke(field<uint32_t>(field<uint32_t>(in_edi, 0x64), 0x18), 0xB663B60F);
    if (r23 == 1) {
        invoke(field<uint32_t>(field<uint32_t>(in_edi, 0x64), 0x14), 0xB663B60F, 2);
    }
    field<uint32_t>(in_edi, 0x8c) = 7;
    return guest_undefined();
}
// 0x007A6BE0 - param_state_all_set_007A6BE0
// symbol-map: likely
// Returns 1 only if the four keyed parameters 0xA9C734/38/714/718 each query as 2 or 4 on the
//   interface at [this]+0x58.
// @lift 007A6BE0
// @branches 8
// @indirect 4
uint32_t param_state_all_set_007A6BE0(uint32_t in_eax, uint32_t in_esi)
{
    uint32_t r13;
    uint32_t eax_unk = guest_undefined();
    uint32_t r14;
    uint32_t r15;
    uint32_t r16;
    r13 = invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(in_eax) + 0x58) + 0x20), g_00A9C734, in_esi);
    if ((uint8_t)r13 != 2) {
        if ((uint8_t)eax_unk != 4) goto L_007A6C4A;
    }
    r14 = invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(in_eax) + 0x58) + 0x20), g_00A9C738);
    if ((uint8_t)r14 != 2) {
        if ((uint8_t)eax_unk != 4) goto L_007A6C4A;
    }
    r15 = invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(in_eax) + 0x58) + 0x20), g_00A9C714);
    if ((uint8_t)r15 != 2) {
        if ((uint8_t)eax_unk != 4) goto L_007A6C4A;
    }
    r16 = invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(in_eax) + 0x58) + 0x20), g_00A9C718);
    if ((uint8_t)r16 != 2) {
        if ((uint8_t)eax_unk != 4) goto L_007A6C4A;
    }
    return eax_unk & 0xFFFFFF00 | 1;
    L_007A6C4A:;
    return eax_unk & 0xFFFFFF00;
}
// 0x007AC7A0 - param_block_reset_007AC7A0
// symbol-map: likely
// Resets nine hashed parameters to 0 on the interface at this+0x64 and clears this+0x90.
// @lift 007AC7A0
// @branches 0
// @indirect 9
uint32_t param_block_reset_007AC7A0(uint32_t in_eax, uint32_t in_esi)
{
    field<uint32_t>(in_eax, 0x90) = 0;
    invoke(field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14), 0xFE231820, 0, in_esi);
    invoke(field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14), 0x6D96501, 0);
    invoke(field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14), 0x596105F, 0);
    invoke(field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14), 0x4907FA7C, 0);
    invoke(field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14), 0x94787504, 0);
    invoke(field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14), 0x6C820825, 0);
    invoke(field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14), 0xB17DB099, 0);
    invoke(field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14), 0xBBCE88E1, 0);
    return invoke(field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14), 0xDC821B61, 0);
}
    }
}
