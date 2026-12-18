// ---------------------------------------------------------------------------
// scoped.cpp - reconstructed glue sources, group "scoped" (4 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/scoped.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x006F9D30 - scoped_mutex_006F9D30
// symbol-map: likely
// acquires the object mutex at +0x10 and releases it before returning
// @lift 006F9D30
// @branches 3
// @indirect 2
uint32_t scoped_mutex_006F9D30(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0)
{
    uint32_t arg0 = guest_undefined();
    uint32_t arg1 = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t r8;
    uint32_t esi_unk = guest_undefined();
    (void)in_esi;
    (void)a3;
    WaitForSingleObject(arg0, arg1);
    if (in_eax <= 3) {
        do {
            if ((gmem<uint8_t>(ecx_unk) & 1) != 0) goto L_006F9D76;
        } while ((int32_t)(eax_unk + 1) < 4);
    }
    L_006F9D61:;
    r8 = ReleaseMutex(field<uint32_t>(in_edi, 0x10), arg0);
    return r8 & 0xFFFFFF00 | esi_unk == a0 & 0xFF;
    L_006F9D76:;
    goto L_006F9D61;
}
// 0x006FD870 - scoped_mutex_006FD870
// symbol-map: likely
// takes the object mutex at [esi+0x1C] around two vtable callbacks
// @lift 006FD870
// @branches 2
// @indirect 4
uint32_t scoped_mutex_006FD870(uint32_t in_eax, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t arg0 = guest_undefined();
    uint32_t arg1 = guest_undefined();
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    WaitForSingleObject(field<uint32_t>(in_eax, 0xc), arg0, arg1);
    ReleaseMutex(gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(in_eax, 0xc) + d0 * 4) + 0xC4), arg0);
    if ((int32_t)gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(in_eax, 0xc) + d0 * 4) + 0x1C) > 0) {
        WaitForSingleObject(arg0, arg1);
        ReleaseMutex(arg0);
        if ((int32_t)gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(in_eax, 0xc) + d0 * 4) + 0x1C) >= 6) goto L_006FD8C7;
        return 1;
    }
    return 0;
    L_006FD8C7:;
}
// 0x006FD910 - scoped_mutex_006FD910
// symbol-map: likely
// takes the object mutex at [esi+0x1C] around a vtable callback
// @lift 006FD910
// @branches 0
// @indirect 2
uint32_t scoped_mutex_006FD910(uint32_t in_eax, uint32_t d0, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t arg0 = guest_undefined();
    uint32_t arg1 = guest_undefined();
    (void)in_esi;
    (void)in_edi;
    WaitForSingleObject(field<uint32_t>(in_eax, 0xc), arg0, arg1);
    ReleaseMutex(gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(in_eax, 0xc) + d0 * 4) + 0xC4), arg0);
    return gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(in_eax, 0xc) + d0 * 4) + 0x1C) == 8 & 0xFF;
}
// 0x007721F0 - scoped_mutex_call_007721F0
// symbol-map: likely
// locks the mutex at [esi+4], runs 005F54B0, unlocks it, then releases and frees the guard
//   object
// @lift 007721F0
// @branches 2
// @indirect 4
// @calls 005F54B0
uint32_t scoped_mutex_call_007721F0(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t arg0 = guest_undefined();
    uint32_t arg1 = guest_undefined();
    uint32_t t20;
    (void)in_esi;
    (void)in_edi;
    if (gmem<uint32_t>(in_eax) != 0) {
        WaitForSingleObject(arg0, arg1);
        t20 = gmem<uint32_t>(gmem<uint32_t>(in_eax) + 4);
        gmem<uint8_t>(gmem<uint32_t>(gmem<uint32_t>(in_eax) + 4) + 0x12) = 1;
        ReleaseMutex(field<uint32_t>(t20, 0x4), arg0);
    }
    sub_005F54B0();
    if (gmem<uint32_t>(in_eax) != 0) {
        invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(in_eax))), 1);
    }
    --g_00EAF02C;
    free(in_eax);
    return in_eax;
}
    }
}
