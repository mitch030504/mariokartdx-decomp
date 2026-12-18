// ---------------------------------------------------------------------------
// clUniqueChipRudder.cpp - reconstructed glue sources, group "clUniqueChipRudder" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/clUniqueChipRudder.h"
namespace mkdx {
    namespace glue {
// 0x0064A820 - clUniqueChipRudder__dtor_delete_009BE358
// symbol-map: class clUniqueChipRudder, confirmed, stdcall, 12 args
// vtable slot 1 of clUniqueChipRudder (RTTI vftable 0x9be358)
// @lift 0064A820
// @branches 9
// @indirect 2
// @calls 00838050, 005E3EB0, 006770B0, 008C68A1
uint32_t clUniqueChipRudder__dtor_delete_009BE358(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a1, uint32_t a2)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t esp_after_call18 = guest_undefined();
    uint32_t t29;
    uint32_t t30;
    uint32_t t28;
    uint32_t r31;
    uint32_t ecx_unk = guest_undefined();
    uint32_t _jt;
    uint32_t edx_unk = guest_undefined();
    uint32_t r34;
    uint32_t edx_clobber = guest_undefined();
    uint32_t esp_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    double _fp0;
    double _fp1;
    double _fp2;
    double _fp3;
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 0x9C + 0x98) = g_00A57ABC ^ (frame - 4 & 0xFFFFFFF8) - 0x9C;
    _fp0 = 0.0;
    t28 = field<uint32_t>(a2, 0xcc);
    t29 = field<uint32_t>(a2, 0xcc);
    gmem<uint32_t>(esp_after_call18 + -12 + 0x14) = a1;
    t30 = field<uint32_t>(t29, 0x7c);
    gmem<uint32_t>(esp_after_call18 + -12 + 0x98) = f2u(_fp0);
    gmem<uint32_t>(esp_after_call18 + -12 + 0x94) = f2u(_fp0);
    gmem<uint32_t>(esp_after_call18 + -16 + 0x94) = f2u(_fp0);
    gmem<uint32_t>(esp_after_call18 + -16 + 0x90) = f2u(_fp0);
    gmem<uint32_t>(esp_after_call18 + -16 + 0x1C) = 11;
    gmem<uint32_t>(esp_after_call18 + -16 + 0x88) = f2u(_fp0);
    gmem<uint32_t>(esp_after_call18 + -16 + 0x20) = 12;
    gmem<uint32_t>(esp_after_call18 + -16 + 0x84) = f2u(_fp0);
    gmem<uint32_t>(esp_after_call18 + -16 + 0x80) = f2u(_fp0);
    gmem<uint32_t>(esp_after_call18 + -16 + 0x7C) = f2u(_fp0);
    gmem<uint32_t>(esp_after_call18 + -16 + 0x74) = f2u(_fp0);
    gmem<uint32_t>(esp_after_call18 + -16 + 0x70) = f2u(_fp0);
    gmem<uint32_t>(esp_after_call18 + -16 + 0x6C) = f2u(_fp0);
    gmem<uint32_t>(esp_after_call18 + -16 + 0x68) = f2u(_fp0);
    _fp1 = 1.0;
    gmem<uint32_t>(esp_after_call18 + -16 + 0xA0) = f2u(_fp1);
    gmem<uint32_t>(esp_after_call18 + -16 + 0x8C) = f2u(_fp1);
    gmem<uint32_t>(esp_after_call18 + -16 + 0x78) = f2u(_fp1);
    gmem<uint32_t>(esp_after_call18 + -16 + 0x64) = f2u(_fp1);
    _fp2 = field<uint32_t>(t30, 0x24);
    _fp2 = _fp2 * g_00A17F78;
    gmem<uint32_t>(esp_after_call18 + -16 + 0x14) = f2u(_fp2);
    _fp3 = gmem<uint32_t>(esp_after_call18 + -16 + 0x14);
    gmem<uint32_t>(esp_after_call18 + -16) = f2u(_fp3);
    r31 = sub_00838050(t28, t28, in_edi, in_esi, in_ebx, a3);
    sub_005E3EB0(r31);
    L_0064A8EF:;
    if (field<uint32_t>(field<uint32_t>(a2, 0xd0), 0x4) != 0) {
    }
    if (field<uint32_t>(ecx_unk, 0x8a4) <= 3) {
        _jt = gmem<uint32_t>(field<uint32_t>(ecx_unk, 0x8a4) * 4 + 0x64A994);
        if (_jt != 0x64A919) {
            if (_jt == 0x64A973) goto L_0064A973;
            if (_jt == 0x64A97C) goto L_0064A97C;
            if (_jt == 0x64A985) goto L_0064A985;
    return invoke(_jt, a1, a2);
        }
        L_0064A920:;
        if ((int32_t)edx_unk >= 0) {
            L_0064A924:;
            r34 = sub_006770B0();
            if (gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(r34 + field<uint32_t>(r34, 0x8a4) * 4 + 0x894) + 0x108)) == 0) goto L_0064A956;
            invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0x80), edx_clobber, esp_unk + 0x60);
        }
        if (esi_unk + 1 < 2) goto L_0064A8EF;
    return sub_008C68A1(field<uint32_t>(esp_unk, 0xa4) ^ esp_after_call0 + 12);
        L_0064A973:;
        goto L_0064A920;
        L_0064A97C:;
        goto L_0064A920;
        L_0064A985:;
        goto L_0064A920;
    }
    goto L_0064A924;
    L_0064A956:;
}
    }
}
