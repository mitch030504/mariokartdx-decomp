// ---------------------------------------------------------------------------
// clTestMenuMode.cpp - reconstructed runtime sources, group "clTestMenuMode" (5 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clTestMenuMode.h"
namespace mkdx {
    namespace ui {
// 0x008022D0 - clTestMenuMode__dtor_00A0DF3C
// @lift 008022D0
// @this ecx
// @branches 1
// @indirect 0
// @calls 00802300
uint32_t clTestMenuMode__dtor_00A0DF3C(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_00802300(self, guest_undefined(), guest_undefined(), self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x00802300 - clTestMenuMode__vtable_init_00802300
// @lift 00802300
// @this ecx
// @branches 2
// @indirect 0
uint32_t sub_00802300(uint32_t self, uint32_t in_esi, uint32_t a1, uint32_t a0, uint32_t a4, uint32_t a2)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t _ct;
    uint32_t ebp_unk = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m8;
    (void)self;
    (void)in_esi;
    (void)a1;
    (void)a4;
    (void)a2;
    g_exceptionList = frame - 12;
    a0 = 0xA0DF3C;
    v_m8 = 0;
    if (g_00EAEE60 != 0) {
        _ct = gmem<uint32_t>(gmem<uint32_t>(g_00EAEE60) + 0x18);
        invoke(_ct, 1);
        g_00EAEE60 = 0;
    }
    if (g_00EAD0C8 != 0) {
        _ct = gmem<uint32_t>(gmem<uint32_t>(g_00EAD0C8));
        invoke(_ct, 1);
        g_00EAD0C8 = 0;
    }
    a0 = 0xA09F48;
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return 0;
}
// 0x00802390 - clTestMenuMode__dtor_delete_00A0DF3C
// @lift 00802390
// @this ecx
// @branches 6
// @indirect 0
// @calls 00830CA0, 00806260, 008071F0, 00806B50, 006CA210
uint32_t clTestMenuMode__dtor_delete_00A0DF3C(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a3)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t r25;
    uint32_t eax_unk = guest_undefined();
    uint32_t r22 = guest_undefined();
    uint32_t phi2;
    uint32_t phi1;
    uint32_t r27;
    uint32_t esi_unk = guest_undefined();
    uint32_t r30;
    uint32_t r24 = guest_undefined();
    uint32_t phi3;
    uint32_t ebp_unk = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m14;
    uint32_t v_m8;
    double _fp0 = guest_undefined();
    double _fp1 = guest_undefined();
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    g_exceptionList = frame - 12;
    if (g_00EAD0C8 != 0) goto L_0080242F;
    r25 = sub_00830CA0(self, 0x214);
    v_m14 = r25;
    v_m8 = 0;
    if (r25 == 0) {
        sub_00806260(eax_unk);
        phi1 = r22;
        phi2 = frame - 4;
    } else {
        phi1 = 0;
        phi2 = frame;
    }
    field<uint32_t>(phi2, 0xfffffffc) = 0xFFFFFFFF;
    g_00EAD0C8 = phi1;
    if (phi1 != 0) {
        r27 = sub_00830CA0(0x24);
        if (r27 == 0) {
            sub_008071F0(guest_undefined(), guest_undefined());
            esi_unk = 0xA0DF68;
            field<uint32_t>(esi_unk, 0x18) = _fp0;
            field<uint32_t>(esi_unk, 0x1c) = _fp1;
            field<uint32_t>(esi_unk, 0x20) = _fp1;
        }
        sub_00806B50(esi_unk);
    }
    if (g_00EAEE60 == 0) {
        r30 = sub_00830CA0(0x20);
        if (r30 == 0) {
            sub_006CA210();
            phi3 = r24;
        } else {
            phi3 = 0;
        }
        g_00EAEE60 = phi3;
    }
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return 0;
    L_0080242F:;
}
// 0x008024B0 - clTestMenuMode__vslot2_00A0DF3C
// @lift 008024B0
// @branches 2
// @indirect 0
uint32_t clTestMenuMode__vslot2_00A0DF3C()
{
    uint32_t _ct;
    if (g_00EAEE60 != 0) {
        _ct = gmem<uint32_t>(gmem<uint32_t>(g_00EAEE60) + 0x18);
        invoke(_ct, 1);
        g_00EAEE60 = 0;
    }
    if (g_00EAD0C8 != 0) {
        _ct = gmem<uint32_t>(gmem<uint32_t>(g_00EAD0C8));
        invoke(_ct, 1);
        g_00EAD0C8 = 0;
    }
    return 0;
}
// 0x00806B50 - clTestMenuMode__destroy
// @lift 00806B50
// @this ecx
// @branches 4
// @indirect 0
// @calls 00830CA0
uint32_t clTestMenuMode__destroy(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    uint32_t r23;
    uint32_t eax_unk = guest_undefined();
    uint32_t t24;
    uint32_t t20 = guest_undefined();
    uint32_t t27;
    uint32_t t22 = guest_undefined();
    uint32_t phi2;
    uint32_t _ct;
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)a2;
    if (a0 == 0) goto L_00806BC9;
    if (field<uint32_t>(field<uint32_t>(in_edi, 0x38), 0x4) != 0) {
        if (field<uint32_t>(field<uint32_t>(in_edi, 0x38), 0x4) != 1) goto L_00806BC9;
    }
    r23 = sub_00830CA0(0x14);
    r23 = 0;
    field<uint32_t>(r23, 0x4) = a0;
    field<uint32_t>(r23, 0x8) = 0;
    field<uint32_t>(r23, 0xc) = 0;
    field<uint32_t>(r23, 0x10) = 0;
    if (field<uint32_t>(field<uint32_t>(in_edi, 0x38), 0x4) == 0) {
        t24 = field<uint32_t>(field<uint32_t>(in_edi, 0x38), 0x4);
        field<uint32_t>(field<uint32_t>(in_edi, 0x38), 0x4) = 2;
        field<uint32_t>(t24, 0x10) = eax_unk;
        eax_unk = 1;
        field<uint32_t>(eax_unk, 0x8) = 0;
        field<uint32_t>(eax_unk, 0xc) = t24;
        field<uint32_t>(eax_unk, 0x10) = 0;
        phi2 = t20;
    } else {
        t27 = field<uint32_t>(in_edi, 0x38);
        eax_unk = 1;
        field<uint32_t>(eax_unk, 0x8) = 0;
        field<uint32_t>(eax_unk, 0xc) = 0;
        field<uint32_t>(eax_unk, 0x10) = 0;
        t27 = eax_unk;
        phi2 = t22;
    }
    field<uint32_t>(phi2, 0x4) = eax_unk;
    _ct = field<uint32_t>(field<uint32_t>(eax_unk, 0x4), 0x4);
    invoke(_ct);
    L_00806BC9:;
    return 0;
}
    }
}
#include "mkdx/ui/clTestModeMenuTask.h"
