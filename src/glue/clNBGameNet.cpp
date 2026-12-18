// ---------------------------------------------------------------------------
// clNBGameNet.cpp - reconstructed glue sources, group "clNBGameNet" (8 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/clNBGameNet.h"
#include "mkdx/glue/mutex.h"
#include "mkdx/glue/scoped.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x00718570 - clNBGameNet__vtable_init_00718570
// symbol-map: class clNBGameNet, confirmed, stdcall, 4 args
// installs the clNBGameNet vtable 0x9ede7c (constructor/destructor)
// @lift 00718570
// @this ecx
// @branches 4
// @indirect 4
// @calls 007189C0
uint32_t sub_00718570(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0, uint32_t a6, uint32_t a2)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t arg0 = guest_undefined();
    uint32_t arg1 = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t v_m10 = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m8;
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a1;
    (void)a6;
    (void)a2;
    g_exceptionList = frame - 12;
    gmem<uint32_t>(a0) = 0x9EDE7C;
    v_m8 = 1;
    WaitForSingleObject(arg0, arg1);
    gmem<uint8_t>(a0 + 4 + 0x28) = 1;
    ReleaseMutex(gmem<uint32_t>(a0 + 4 + 0x24), arg0);
    if (gmem<uint8_t>(a0 + 4 + 0x18) == 0) {
        if (gmem<uint8_t>(a0 + 4 + 0x19) == 0) goto L_007185DC;
        WaitForSingleObject(arg0, arg1);
        gmem<uint8_t>(a0 + 4 + 0x18) = 1;
    }
    do {
        if (gmem<uint32_t>(edi_unk) != 0) {
            invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk)), 1);
        }
    } while (ebx_unk - 1 != 0);
    v_m8 = (uint8_t)ebx_unk;
    sub_007189C0(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), a0 + 4);
    gmem<uint32_t>(a0) = 0x9EDDE8;
    g_exceptionList = v_m10;
    return a0;
    L_007185DC:;
}
// 0x00718740 - clNBGameNet__vslot4_009EDE7C
// symbol-map: class clNBGameNet, confirmed, thiscall, 12 args
// vtable slot 4 of clNBGameNet (RTTI vftable 0x9ede7c)
// @lift 00718740
// @this ecx
// @branches 0
// @indirect 1
uint32_t clNBGameNet__vslot4_009EDE7C(uint32_t self, uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t r2;
    r2 = invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(self + a0 * 4 + 0x12174)) + 0x18), a1, a2, a4);
    return r2 & 0xFFFFFF00 | 1;
}
// 0x00718770 - clNBGameNet__dtor_delete_009EDE7C
// symbol-map: class clNBGameNet, confirmed, thiscall, 4 args
// vtable slot 1 of clNBGameNet (RTTI vftable 0x9ede7c)
// @lift 00718770
// @this ecx
// @branches 2
// @indirect 1
uint32_t clNBGameNet__dtor_delete_009EDE7C(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(self + a0 * 4 + 0x12174)) + 12), in_edi, in_esi, a2);
    if ((int32_t)field<uint32_t>(self, 0x12170) >= 0) {
        if ((int32_t)field<uint32_t>(self, 0x12170) <= (int32_t)a0) goto L_0071879C;
    }
    field<uint32_t>(self, 0x12170) = a0;
    L_0071879C:;
    return guest_undefined();
}
// 0x007187B0 - clNBGameNet__vslot2_009EDE7C
// symbol-map: class clNBGameNet, confirmed, thiscall, 4 args
// vtable slot 2 of clNBGameNet (RTTI vftable 0x9ede7c)
// @lift 007187B0
// @this ecx
// @branches 0
// @indirect 1
uint32_t clNBGameNet__vslot2_009EDE7C(uint32_t self, uint32_t a2, uint32_t a0)
{
    return invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(self + a0 * 4 + 0x12174)) + 0x10), a2);
}
// 0x007187D0 - clNBGameNet__vslot3_009EDE7C
// symbol-map: class clNBGameNet, confirmed, thiscall, 4 args
// vtable slot 3 of clNBGameNet (RTTI vftable 0x9ede7c)
// @lift 007187D0
// @this ecx
// @branches 7
// @indirect 3
uint32_t clNBGameNet__vslot3_009EDE7C(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0)
{
    uint32_t r13;
    uint32_t esi_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t r14;
    uint32_t ebp_unk = guest_undefined();
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    if (a0 <= 3) {
        r13 = invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(self + a0 * 4 + 0x12174)) + 4));
        if ((uint8_t)r13 == 0) goto L_0071882E;
        if (field<uint32_t>(self, 0x12170) != a0) goto L_0071882E;
        L_00718802:;
        if (esi_unk > 3) goto L_00718819;
        r14 = invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(edi_unk)) + 4));
        if ((uint8_t)r14 == 0) goto L_00718819;
        if (esi_unk != field<uint32_t>(ebp_unk, 0x8)) {
            L_00718819:;
            if (esi_unk + 1 < 4) goto L_00718802;
        } else {
            field<uint32_t>(self, 0x12170) = esi_unk;
        }
    }
    return invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(self + esi_unk * 4 + 0x12174)) + 0x14));
    L_0071882E:;
}
// 0x00718850 - clNBGameNet__dtor_009EDE7C
// symbol-map: class clNBGameNet, confirmed, thiscall, 4 args
// vtable slot 0 of clNBGameNet (RTTI vftable 0x9ede7c)
// @lift 00718850
// @this ecx
// @branches 1
// @indirect 1
// @calls 00718570
uint32_t clNBGameNet__dtor_009EDE7C(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_00718570(self, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x00718880 - clNBGameNet__vtable_init_00718880
// symbol-map: class clNBGameNet, confirmed, stdcall, 20 args
// installs the clNBGameNet vtable 0x9ede7c (constructor/destructor)
// @lift 00718880
// @this ecx
// @branches 3
// @indirect 4
// @calls 00718C40, 0084BCC0, 008C6F7E
uint32_t sub_00718880(uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a8, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t r28;
    uint32_t esi_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t t35;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    (void)a2;
    (void)a3;
    g_exceptionList = frame - 12;
    v_m8 = 0;
    gmem<uint32_t>(a0) = 0x9EDE7C;
    sub_00718C40(a0 + 4, a0 + 4, a0, a1, d0, self, a4, g_00A57ABC ^ frame, in_edi, in_esi, in_ebx, g_exceptionList, 0x8F5218, 0xFFFFFFFF, a8);
    field<uint32_t>(a0, 0x12170) = 0xFFFFFFFF;
    a4 = a0 + 0x12174;
    do {
        ++g_00EAF02C;
        r28 = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(malloc(0x2824)));
        if (r28 == 0) {
            ChangeDisplaySettingsW(0, 0);
            sprintf(0xEAB8A0, 0xA10178, 0x2824, g_00EAF02C);
            MessageBoxA(0, 0xEAB8A0, 0xA10168, 0x51000);
        }
        field<uint32_t>(ebp_unk, 0xc) = esi_unk;
        if (esi_unk == 0) {
            field<uint8_t>(ebp_unk, 0xfffffffc) = 3;
            gmem<uint32_t>(esi_unk) = 0x9EDE5C;
            sub_0084BCC0(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
            field<uint32_t>(esi_unk, 0xc) = field<uint32_t>(ebp_unk, 0x10);
            field<uint32_t>(esi_unk, 0x10) = edi_unk;
            field<uint16_t>(esi_unk, 0x14) = 0;
            field<uint32_t>(esi_unk, 0x18) = 0xFFFFFFFF;
            field<uint32_t>(esi_unk, 0x281c) = 0;
            field<uint32_t>(esi_unk, 0x2820) = 0;
            sub_008C6F7E(esi_unk + 0x1C, esi_unk + 0x1C, 0, 0x2800);
        }
        t35 = field<uint32_t>(ebp_unk, 0x18);
        field<uint8_t>(ebp_unk, 0xfffffffc) = 1;
        gmem<uint32_t>(t35) = esi_unk;
        field<uint32_t>(ebp_unk, 0x18) = t35 + 4;
    } while (edi_unk + 1 < 4);
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return field<uint32_t>(ebp_unk, 0x8);
}
// 0x0071D760 - clNBGameNet__mutex_transaction
// symbol-map: class clNBGameNet, likely
// runs the per-slot network mutex transaction: for each active slot it takes the Win32 mutex,
//   runs the callback and releases it, returning the slot index or -1
// @lift 0071D760
// @branches 12
// @indirect 3
// @calls 007180D0, 006F9D30
uint32_t clNBGameNet__mutex_transaction(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2)
{
    uint32_t esi_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t r25;
    uint32_t ebp_unk = guest_undefined();
    uint32_t t30;
    uint32_t v_m8;
    uint32_t v_mC;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    v_m8 = 0;
    v_mC = 0x12174;
    goto L_0071D780;
    do {
        if (g_00A7AF18 == esi_unk) goto L_0071D824;
        if (esi_unk <= 3) {
            if (g_00EAEED4 == 0) goto L_0071D840;
            if (g_00EC3750 == 0) goto L_0071D840;
            if ((int32_t)esi_unk >= 4) goto L_0071D840;
            r25 = invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(eax_unk + g_00EC373C * 1)) + 4));
            if ((uint8_t)r25 == 0) goto L_0071D840;
            if (g_00EAEED6 == 0) {
                if (field<uint8_t>(esi_unk, 0xeaeee0) != 0) goto L_0071D824;
                sub_007180D0(g_00EC3750, g_00EC3750, esi_unk);
            } else {
                WaitForSingleObject(field<uint32_t>(field<uint32_t>(g_00EC3750, 0x4), 0x10), 0xFFFFFFFF);
                ReleaseMutex(field<uint32_t>(field<uint32_t>(g_00EC3750, 0x4), 0x10));
                if (field<uint32_t>(field<uint32_t>(g_00EC3750, 0x4), 0x28) == 0xFFFFFFFF) {
                    if (field<uint32_t>(field<uint32_t>(g_00EC3750, 0x4), 0x150) != field<uint32_t>(ebp_unk, 0xfffffffc)) goto L_0071D840;
                    L_0071D824:;
                    return esi_unk;
                }
                sub_006F9D30(field<uint32_t>(field<uint32_t>(g_00EC3750, 0x4), 0x28));
            }
            if ((uint8_t)eax_unk != 0) goto L_0071D824;
        }
        t30 = field<uint32_t>(ebp_unk, 0xfffffff8) + 4;
        field<uint32_t>(ebp_unk, 0xfffffffc) = esi_unk + 1;
        field<uint32_t>(ebp_unk, 0xfffffff8) = t30;
    } while ((int32_t)t30 < 0x12184);
    return eax_unk | 0xFFFFFFFF;
    L_0071D780:;
    L_0071D840:;
}
    }
}
