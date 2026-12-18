// ---------------------------------------------------------------------------
// bnfa.cpp - reconstructed glue sources, group "bnfa" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/bnfa.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x008D9C30 - bnfa_thread_init_008D9C30
// symbol-map: confirmed
// initialises the global BNG thread block: magic 'bnfa', a mutex and an event, starts thread
//   008D6020 with _beginthreadex, sets priority and resumes it
// @lift 008D9C30
// @branches 2
// @indirect 5
// @calls 008C6F7E, 008D6040
uint32_t bnfa_thread_init_008D9C30(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t r23;
    uint32_t r24;
    uint32_t r25;
    uint32_t eax_unk = guest_undefined();
    sub_008C6F7E(g_00EAFA6C, 0, 0x2B4, in_edi, in_esi, in_ebx);
    g_00EAFB20 = g_00EAFA6C;
    gmem<uint32_t>(g_00EAFA6C + 0x18 - 0x18) = 0x61666E62;
    gmem<uint32_t>(g_00EAFA6C + 0x18 - 0x14) = 0x10;
    gmem<uint32_t>(g_00EAFA6C + 0x18 - 4) = g_00EAFA6C + 0x34;
    if (g_00EAFA6C + 0x18 != 0) {
        r23 = CreateMutexA(0, 0, 0);
        field<uint32_t>(g_00EAFA6C, 0x18) = r23;
    }
    r24 = CreateEventA(0, 0, 0, 0);
    field<uint32_t>(g_00EAFA6C, 0x1c) = r24;
    gmem<uint32_t>(g_00EAFA6C + 0x20 + 8) = 0x8D9980;
    gmem<uint32_t>(g_00EAFA6C + 0x20 + 12) = 0;
    r25 = _beginthreadex(g_00EAFA6C + 0x20 + 4, 0, 0, 0x8D6020, g_00EAFA6C + 0x20, 4, g_00EAFA6C + 0x20 + 4);
    field<uint32_t>(g_00EAFA6C, 0x20) = r25;
    if (r25 != 0) {
        SetThreadPriority(eax_unk, g_00A58AC8);
    }
    sub_008D6040(field<uint32_t>(g_00EAFA6C, 0x24));
    ResumeThread(field<uint32_t>(g_00EAFA6C, 0x20));
    return 0;
}
    }
}
