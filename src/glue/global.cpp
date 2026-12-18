// ---------------------------------------------------------------------------
// global.cpp - reconstructed glue sources, group "global" (4 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/global.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x00749600 - global_task_state_is_9_00749600
// symbol-map: likely
// reads the global task at 0xEAEE80 and returns whether its current sub-state id
//   ([[0xEAEE80]+0x38]+0xC) is 9
// @lift 00749600
// @branches 3
// @indirect 0
uint32_t global_task_state_is_9_00749600()
{
    if (field<uint32_t>(g_00EAEE80, 0x38) != 0) {
        return field<uint32_t>(field<uint32_t>(g_00EAEE80, 0x38), 0xc) == 9 & 0xFF;
    }
    if (field<uint32_t>(g_00EAEE80, 0x44) != 0) {
        if ((uint8_t)(g_00EAEE80 & 0xFFFFFF00 | field<uint32_t>(g_00EAEE80, 0x44) == field<uint32_t>(g_00EAEE80, 0x3c) & 0xFF) == 0) goto L_00749637;
        return 0;
    }
    return 0;
    L_00749637:;
}
// 0x00772240 - global_object_release_00772240
// symbol-map: likely
// releases the vtable object at [edi] and the global object at 0xEAEEC0, freeing both
// @lift 00772240
// @branches 2
// @indirect 3
// @calls 00608F50
uint32_t global_object_release_00772240(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t esi_unk = guest_undefined();
    (void)in_ebx;
    (void)in_esi;
    if (gmem<uint32_t>(in_edi) != 0) {
        invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(in_edi))), 1);
        gmem<uint32_t>(in_edi) = 0;
    }
    if (g_00EAEEC0 != 0) {
        sub_00608F50(g_00EAEEC0, esi_unk);
        --g_00EAF02C;
        free(g_00EAEEC0);
        g_00EAEEC0 = 0;
    }
    --g_00EAF02C;
    free(in_edi);
    return in_edi;
}
// 0x008736B0 - global_pool_clear_008736B0
// symbol-map: likely
// Clears the two pointer arrays of every descriptor in the global table at 0x948D70..0x949214
//   and the dword range +0x318..+0x4A4 of the owner object.
// @lift 008736B0
// @branches 7
// @indirect 0
uint32_t global_pool_clear_008736B0(uint32_t in_ebx, uint32_t in_esi)
{
    uint32_t ecx_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    (void)in_ebx;
    do {
        if (gmem<uint32_t>(ecx_unk) != 0) {
            if (field<uint32_t>(ecx_unk, 0x18c) == 0) goto L_008736EB;
            if (gmem<uint32_t>(edx_unk) <= 0) goto L_008736EB;
            do {
                gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + eax_unk * 4) = 0;
                gmem<uint32_t>(field<uint32_t>(ecx_unk, 0x18c) + eax_unk * 4) = 0;
            } while (eax_unk + 1 < gmem<uint32_t>(edx_unk));
        }
    } while (edx_unk + 12 < 0x949214);
    if (in_esi + 0x318 != in_esi + 0x4A4) {
        do {
            gmem<uint32_t>(eax_unk) = 0;
        } while (eax_unk + 4 != in_esi + 0x4A4);
    }
    return guest_undefined();
    L_008736EB:;
}
// 0x008B307F - global_get_AAA5A0_008B307F
// symbol-map: likely
// returns the global pointer stored at 0xAAA5A0
// @lift 008B307F
// @branches 0
// @indirect 0
uint32_t global_get_AAA5A0_008B307F()
{
    return g_00AAA5A0;
}
    }
}
