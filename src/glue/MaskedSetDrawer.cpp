// ---------------------------------------------------------------------------
// MaskedSetDrawer.cpp - reconstructed glue sources, group "MaskedSetDrawer" (2 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/MaskedSetDrawer.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x00887DE0 - MaskedSetDrawer__helper_00887DE0
// symbol-map: likely, cdecl
// helper with a MaskedSetDrawer plurality among named callers (1/2)
// @lift 00887DE0
// @branches 3
// @indirect 4
// @calls 0083AFA0
uint32_t sub_00887DE0(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1)
{
    uint32_t t29;
    uint32_t esi_unk = guest_undefined();
    uint32_t t30;
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t r31;
    uint32_t t32;
    uint32_t r33;
    uint32_t v_m20;
    uint32_t v_m1C;
    uint32_t v_m18;
    uint32_t v_m14;
    uint32_t v_m10;
    uint32_t v_mC;
    uint32_t v_m8;
    uint32_t v_m24;
    (void)in_edi;
    (void)a2;
    (void)a0;
    (void)a1;
    if (field<uint32_t>(in_eax, 0x1a0) == 0) {
        sub_0083AFA0(in_esi);
        if (g_00A5C33F != 0) {
            EnterCriticalSection(0xEABAAC);
        }
        if (g_00A5C33F != 0) {
            LeaveCriticalSection(0xEABAAC);
        }
        t29 = gmem<uint32_t>(g_00EABAA8);
        v_m20 = 0;
        v_m1C = 0;
        v_m18 = 0;
        v_m14 = 0;
        v_m10 = 0;
        v_mC = 0;
        v_m8 = 0;
        t30 = field<uint32_t>(t29, 0x60);
        v_m24 = esi_unk;
        r31 = invoke(t30, g_00EABAA8, 8, frame - 0x20, 0);
        field<uint32_t>(g_00EAF49C, 0xb4) = 1;
        return r31;
    }
    t32 = field<uint32_t>(in_eax, 0x1a0);
    v_m20 = 0;
    v_m1C = 0;
    v_m18 = 0;
    v_m14 = 0;
    v_m10 = 0;
    v_mC = 0;
    v_m8 = 0;
    v_m24 = t32;
    r33 = invoke(gmem<uint32_t>(gmem<uint32_t>(g_00EABAA8) + 0x60), g_00EABAA8, 8, frame - 0x20, 0);
    field<uint32_t>(g_00EAF49C, 0xb4) = 1;
    return r33;
}
// 0x00889D20 - MaskedSetDrawer__dtor_delete_00A147A4
// symbol-map: class MaskedSetDrawer, confirmed, stdcall, 4 args
// vtable slot 1 of MaskedSetDrawer (RTTI vftable 0xa147a4)
// @lift 00889D20
// @branches 0
// @indirect 0
// @calls 00887DE0, 00887EB0
uint32_t MaskedSetDrawer__dtor_delete_00A147A4(uint32_t in_esi, uint32_t a1, uint32_t a0)
{
    (void)a0;
    sub_00887DE0(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), in_esi, a1);
    return sub_00887EB0();
}
    }
}
