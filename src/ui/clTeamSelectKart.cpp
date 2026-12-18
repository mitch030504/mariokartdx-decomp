// ---------------------------------------------------------------------------
// clTeamSelectKart.cpp - reconstructed runtime sources, group "clTeamSelectKart" (5 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clTeamSelectKart.h"
namespace mkdx {
    namespace ui {
// 0x007D52D0 - clTeamSelectKart__vslot6_00A04E38
// @lift 007D52D0
// @this ecx
// @branches 2
// @indirect 0
// @calls 00833670
uint32_t clTeamSelectKart__vslot6_00A04E38(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    (void)in_edi;
    if (field<uint32_t>(self, 0x3e8) == 0) {
        sub_00833670(self, 0xA04DE8, in_esi);
    }
    if (field<uint32_t>(self, 0x3ec) < 0x10) goto L_007D5303;
    L_007D5303:;
    return 0;
}
// 0x007D5310 - clTeamSelectKart__vtable_init_007D5310
// @lift 007D5310
// @this ecx
// @branches 1
// @indirect 0
// @calls 007C4E00, 008C6F7E
uint32_t sub_007D5310(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4)
{
    uint32_t esi_unk = guest_undefined();
    uint32_t v_m8_unk = guest_undefined();
    uint32_t v_m8;
    sub_007C4E00(self, in_edi, in_esi, in_ebx, self, a4);
    in_edi = 0xA04E38;
    field<uint32_t>(in_edi, 0x3ec) = 15;
    field<uint32_t>(in_edi, 0x3e8) = 0;
    field<uint8_t>(in_edi, 0x3d8) = 0;
    field<uint32_t>(in_edi, 0x404) = 0xFFFFFFFF;
    v_m8 = 3;
    do {
        sub_008C6F7E(esi_unk, 0, 0x2C);
        esi_unk = 0;
        field<uint32_t>(esi_unk, 0x4) = 0;
        field<uint32_t>(esi_unk, 0x8) = 0;
        field<uint32_t>(esi_unk, 0x14) = 0;
        field<uint32_t>(esi_unk, 0x18) = 0;
        field<uint16_t>(esi_unk, 0x1c) = 0;
        field<uint32_t>(esi_unk, 0x20) = 0;
        v_m8 = v_m8_unk - 1;
    } while (1);
    field<uint32_t>(in_edi, 0x3f4) = 0;
    field<uint32_t>(in_edi, 0x3f8) = 0;
    field<uint32_t>(in_edi, 0x3fc) = 0;
    field<uint32_t>(in_edi, 0x400) = 0;
    field<uint32_t>(in_edi, 0x38) = 0;
    return in_edi;
}
// 0x007D53A0 - clTeamSelectKart__dtor_00A04E38
// @lift 007D53A0
// @this ecx
// @branches 1
// @indirect 0
// @calls 007D53D0
uint32_t clTeamSelectKart__dtor_00A04E38(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_007D53D0(self, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x007D53D0 - clTeamSelectKart__vtable_init_007D53D0
// @lift 007D53D0
// @this ecx
// @branches 3
// @indirect 0
// @calls 007C5AB0
uint32_t sub_007D53D0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0, uint32_t a6)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t esi_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t _ct;
    uint32_t ebx_unk = guest_undefined();
    uint32_t t18;
    uint32_t ebp_unk = guest_undefined();
    uint32_t r20;
    uint32_t g_exceptionList;
    uint32_t v_m14;
    uint32_t v_m8;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a1;
    (void)a0;
    (void)a6;
    g_exceptionList = frame - 12;
    v_m14 = self;
    self = 0xA04E38;
    v_m8 = 1;
    do {
        if (gmem<uint32_t>(esi_unk) != 0) {
            _ct = gmem<uint32_t>(gmem<uint32_t>(ecx_unk));
            invoke(_ct, 1);
            esi_unk = 0;
        }
    } while (ebx_unk - 1 != 0);
    field<uint32_t>(self, 0x38) = ebx_unk;
    if (field<uint32_t>(self, 0x3ec) >= 0x10) {
        t18 = field<uint32_t>(self, 0x3d8);
        --g_00EAF02C;
        free(t18);
    }
    field<uint32_t>(self, 0x3ec) = 15;
    field<uint32_t>(self, 0x3e8) = 0;
    field<uint8_t>(self, 0x3d8) = 0;
    field<uint32_t>(ebp_unk, 0xfffffffc) = 0xFFFFFFFF;
    r20 = sub_007C5AB0(self);
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return r20;
}
// 0x007D5670 - clTeamSelectKart__vslot2_00A04E38
// @lift 007D5670
// @this ecx
// @branches 4
// @indirect 0
// @calls 007C5E10
uint32_t clTeamSelectKart__vslot2_00A04E38(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0)
{
    uint32_t _p;
    uint32_t ecx_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t t43;
    uint32_t _ct = guest_undefined();
    uint32_t v_m14;
    double _fp0 = guest_undefined();
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    (void)a0;
    if (field<uint32_t>(self, 0x404) == 0xFFFFFFFF) {
        field<uint32_t>(self, 0x38) = 0;
        goto L_007D56AD;
    }
    if (field<uint32_t>(self, 0x38) != gmem<uint32_t>(self + field<uint32_t>(self, 0x404) * 4 + 0x3F4)) {
        _p = field<uint32_t>(self, 0x404) * 0x2C;
        field<uint32_t>(self, 0x38) = gmem<uint32_t>(self + field<uint32_t>(self, 0x404) * 4 + 0x3F4);
        field<uint32_t>(self, 0x48) = gmem<uint32_t>(_p + self * 1 + 0x40C);
    }
    v_m14 = _fp0;
    sub_007C5E10(self, ecx_unk);
    do {
        if (edi_unk != field<uint32_t>(self, 0x404)) {
            t43 = gmem<uint32_t>(ebx_unk);
            gmem<uint32_t>(esp_after_call0 + -4) = _fp0;
            invoke(_ct, gmem<uint32_t>(ebx_unk));
        }
    } while ((int32_t)(edi_unk + 1) < 4);
    return 0;
    L_007D56AD:;
}
    }
}
