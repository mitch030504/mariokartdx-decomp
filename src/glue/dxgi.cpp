// ---------------------------------------------------------------------------
// dxgi.cpp - reconstructed glue sources, group "dxgi" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/dxgi.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x0086DE90 - dxgi_factory_create_0086DE90
// symbol-map: likely
// Creates the DXGI factory and device through the D3D10 loader.
// @lift 0086DE90
// @branches 13
// @indirect 7
// @calls 0083ECF0, 0083AFA0, 008705A0, 0086F8A0
uint32_t dxgi_factory_create_0086DE90(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a1)
{
    uint32_t esi_unk = guest_undefined();
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t r57;
    uint32_t ebp_unk = guest_undefined();
    uint32_t r58;
    uint32_t r59;
    uint32_t r60;
    uint32_t r63;
    uint32_t v_m8;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    v_m8 = 0;
    a1 = 0;
    if (field<uint32_t>(a1, 0x4) == 0) {
        sub_0083ECF0();
        sub_0083AFA0();
        if (g_00A5C33F != 0) {
            EnterCriticalSection(0xEABAAC);
        }
        if (g_00A5C33F != 0) {
            LeaveCriticalSection(0xEABAAC);
        }
        invoke(gmem<uint32_t>(gmem<uint32_t>(esi_unk) + 0x1C), esi_unk, field<uint32_t>(a1, 0x2c), frame + 12);
    }
    r57 = sub_008705A0();
    if ((uint8_t)r57 != 0) {
        if (g_00EAF9C4 == 0) goto L_0086DFB5;
        r58 = invoke(g_00EAF9C4, field<uint32_t>(ebp_unk, 0xc), field<uint32_t>(a1, 0x4), 0, 0, 0x1D, ebp_unk - 4);
        if ((int32_t)r58 < 0) goto L_0086DFB5;
        do {
            r59 = invoke(field<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffffc), 0x16c), field<uint32_t>(ebp_unk, 0xfffffffc), field<uint32_t>(ebp_unk, 0x8), esi_unk, ebp_unk - 8);
            if (r59 >= 0) {
                if (field<uint32_t>(ebp_unk, 0xfffffff8) <= 0) goto L_0086DF8A;
                r60 = sub_0086F8A0();
                if ((int32_t)r60 >= 0) {
                    gmem<uint32_t>(field<uint32_t>(a1, 0x14) + gmem<uint32_t>(a1 + 0x14 + 4) * 4) = esi_unk;
                    ++gmem<uint32_t>(a1 + 0x14 + 4);
                }
                r63 = sub_0086F8A0();
                if (r63 < 0) goto L_0086DF8A;
                gmem<uint32_t>(field<uint32_t>(a1, 0x20) + gmem<uint32_t>(a1 + 0x20 + 4) * 4) = field<uint32_t>(ebp_unk, 0xfffffff8);
                ++gmem<uint32_t>(a1 + 0x20 + 4);
            }
        } while ((int32_t)(esi_unk + 1) <= 0x20);
        if (field<uint32_t>(ebp_unk, 0xc) != 0) {
            invoke(field<uint32_t>(field<uint32_t>(ebp_unk, 0xc), 0x8), field<uint32_t>(ebp_unk, 0xc));
            field<uint32_t>(ebp_unk, 0xc) = 0;
        }
        if (field<uint32_t>(ebp_unk, 0xfffffffc) == 0) goto L_0086DFB5;
        invoke(field<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffffc), 0x8), field<uint32_t>(ebp_unk, 0xfffffffc));
    }
    return guest_undefined();
    L_0086DF8A:;
    L_0086DFB5:;
}
    }
}
