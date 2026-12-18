// ---------------------------------------------------------------------------
// helper.cpp - reconstructed glue sources, group "helper" (4 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/helper.h"
namespace mkdx {
    namespace glue {
// 0x006F7750 - helper_release_members_006F7750
// symbol-map: likely
// releases the two ref-counted members at +0x48/+0x4C through vtable slot 2
// @lift 006F7750
// @this ecx
// @branches 2
// @indirect 2
uint32_t helper_release_members_006F7750(uint32_t self, uint32_t in_esi)
{
    (void)in_esi;
    if (field<uint32_t>(self, 0x48) != 0) {
        invoke(field<uint32_t>(field<uint32_t>(self, 0x48), 0x8), 1);
    }
    if (field<uint32_t>(self, 0x4c) != 0) {
        invoke(field<uint32_t>(field<uint32_t>(self, 0x4c), 0x8), 1);
    }
    return guest_undefined();
}
// 0x006F7780 - helper_release_members_006F7780
// symbol-map: likely
// releases the two ref-counted members at +0x48/+0x4C through vtable slot 2
// @lift 006F7780
// @this ecx
// @branches 2
// @indirect 2
uint32_t helper_release_members_006F7780(uint32_t self, uint32_t in_esi)
{
    (void)in_esi;
    if (field<uint32_t>(self, 0x48) != 0) {
        invoke(field<uint32_t>(field<uint32_t>(self, 0x48), 0x8), 2);
    }
    if (field<uint32_t>(self, 0x4c) != 0) {
        invoke(field<uint32_t>(field<uint32_t>(self, 0x4c), 0x8), 2);
    }
    return guest_undefined();
}
// 0x006F77B0 - helper_release_members_006F77B0
// symbol-map: likely
// releases the two ref-counted members at +0x48/+0x4C through vtable slot 2
// @lift 006F77B0
// @this ecx
// @branches 2
// @indirect 2
uint32_t helper_release_members_006F77B0(uint32_t self, uint32_t in_esi)
{
    (void)in_esi;
    if (field<uint32_t>(self, 0x48) != 0) {
        invoke(field<uint32_t>(field<uint32_t>(self, 0x48), 0x8), 0);
    }
    if (field<uint32_t>(self, 0x4c) != 0) {
        invoke(field<uint32_t>(field<uint32_t>(self, 0x4c), 0x8), 0);
    }
    return guest_undefined();
}
// 0x0088D750 - helper_SpriteAnimeTextureProducer_0088D750
// symbol-map: likely
// Sprite-anime texture-producer helper.
// @lift 0088D750
// @branches 8
// @indirect 0
// @calls 0088D840, 00485F10, 0088D8A0
uint32_t helper_SpriteAnimeTextureProducer_0088D750(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0)
{
    uint32_t r13;
    uint32_t ebx_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t r15;
    uint32_t v_m10;
    uint32_t v_mC;
    (void)a3;
    r13 = sub_0088D840(in_edi, in_esi, in_ebx);
    if (r13 != field<uint32_t>(a0, 0x4)) {
        if (gmem<uint32_t>(in_eax) == 0) goto L_0088D7AE;
        if (field<uint32_t>(ebx_unk, 0xc) == 0) goto L_0088D7DE;
        L_0088D780:;
        if ((uint8_t)(edx_unk & 0xFFFFFF00 | gmem<uint8_t>(eax_unk) & 0xFF) != gmem<uint8_t>(ecx_unk)) {
            if ((uint8_t)edx_unk != 0) {
                if ((uint8_t)(edx_unk & 0xFFFFFF00 | field<uint8_t>(eax_unk, 0x1) & 0xFF) != field<uint8_t>(ecx_unk, 0x1)) goto L_0088D7A0;
                if ((uint8_t)edx_unk != 0) goto L_0088D780;
            }
        }
        if ((uint8_t)(eax_unk & 0xFFFFFF00 | (int32_t)eax_unk < 0 & 0xFF) == 0) goto L_0088D7DE;
    }
    v_m10 = gmem<uint32_t>(in_eax);
    v_mC = 0;
    r15 = sub_00485F10();
    sub_0088D8A0(ebx_unk, r15);
    return a0 + 0x10;
    L_0088D7DE:;
    return ebx_unk + 0x10;
    L_0088D7A0:;
    L_0088D7AE:;
}
    }
}
