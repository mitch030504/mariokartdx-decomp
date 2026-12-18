// ---------------------------------------------------------------------------
// ole.cpp - reconstructed runtime sources, group "ole" (3 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/runtime/ole.h"
#include "mkdx/runtime/crt.h"
namespace mkdx {
    namespace runtime {
// 0x00401000 - uses_ole_00401000
// @lift 00401000
// @branches 3
// @indirect 0
// @calls 00830CA0, 008C6F7E, 006095C0
uint32_t uses_ole_00401000(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t r33;
    uint32_t edi_unk = guest_undefined();
    uint32_t r35;
    uint32_t r38;
    uint32_t v_m10 = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m8;
    double _fp0 = guest_undefined();
    g_exceptionList = frame - 12;
    field<uint32_t>(a0, 0xc) = _fp0;
    field<uint32_t>(a0, 0x10) = _fp0;
    a0 = 0;
    field<uint32_t>(a0, 0x4) = 0;
    field<uint8_t>(a0, 0x8) = 0;
    field<uint32_t>(a0, 0x14) = 0;
    field<uint32_t>(a0, 0x18) = 0;
    field<uint32_t>(a0, 0x1c) = 0;
    field<uint32_t>(a0, 0x20) = 0;
    field<uint8_t>(a0, 0x24) = 0;
    r33 = sub_00830CA0(0x8A2, g_00A57ABC ^ frame, in_edi, in_esi, in_ebx, g_exceptionList, 0x90D306, 0xFFFFFFFF, a2);
    if (r33 == 0) {
        sub_008C6F7E(guest_undefined(), edi_unk, 0, 0x8A2, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
    }
    field<uint32_t>(a0, 0x28) = edi_unk;
    v_m8 = 0;
    r35 = sub_00830CA0(0xA8);
    if (r35 == 0) {
        sub_008C6F7E(guest_undefined(), edi_unk, 0, 0xA8, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
    }
    field<uint32_t>(a0, 0x2c) = edi_unk;
    v_m8 = 1;
    CoInitialize(0);
    r38 = CoCreateInstance(0x99C980, 0, 4, 0x99C024, a0 + 4);
    if ((int32_t)r38 >= 0) {
        sub_006095C0(0x1A);
        CoUninitialize();
        a0 = 0;
    } else {
        a0 = 1;
    }
    g_exceptionList = v_m10;
    return a0;
}
// 0x0084C070 - ole__helper_0084C070
// @lift 0084C070
// @branches 4
// @indirect 0
// @calls 00871DF0, 0084C0D0
uint32_t sub_0084C070(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t r23;
    (void)in_ebx;
    (void)in_esi;
    (void)a3;
    if (in_eax != 0) {
        a0 = 0;
        r23 = sub_00871DF0(frame + 8, in_eax, frame + 8, in_edi);
        if (r23 >= 0) {
            if (1) goto L_0084C0BE;
        }
        if (gmem<uint32_t>(a0) != 0) {
            EnterCriticalSection(gmem<uint32_t>(a0) + 4);
            gmem<uint16_t>(gmem<uint32_t>(a0) + 0x2D) = 0;
            LeaveCriticalSection(gmem<uint32_t>(a0) + 4);
        }
        sub_0084C0D0(a0);
        L_0084C0BE:;
    }
    return 0;
}
// 0x0084C0D0 - ole_taskmem_release_0084C0D0
// @lift 0084C0D0
// @branches 1
// @indirect 0
uint32_t ole_taskmem_release_0084C0D0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    uint32_t _ct;
    uint32_t esi_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t r28;
    EnterCriticalSection(gmem<uint32_t>(a0) + 4, in_edi, in_esi, in_ebx, a2);
    if (gmem<uint32_t>(gmem<uint32_t>(a0) + 0x1C) != 0) {
        _ct = gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(a0) + 0x1C)) + 8);
        invoke(_ct, gmem<uint32_t>(gmem<uint32_t>(a0) + 0x1C));
        gmem<uint32_t>(gmem<uint32_t>(a0) + 0x1C) = 0;
    }
    field<uint8_t>(esi_unk, 0x2f) = 0;
    CoTaskMemFree(field<uint32_t>(esi_unk, 0x20));
    field<uint32_t>(esi_unk, 0x20) = 0;
    field<uint32_t>(esi_unk, 0x24) = 0;
    r28 = LeaveCriticalSection(edi_unk);
    field<uint8_t>(a0, 0x4) = 0;
    return r28;
}
    }
}
