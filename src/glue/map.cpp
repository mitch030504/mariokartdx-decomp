// ---------------------------------------------------------------------------
// map.cpp - reconstructed glue sources, group "map" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/map.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x00744F00 - map_loader_buffer_free
// symbol-map: likely
// releases the map-loader's draw objects and buffers: destroys each child in the +0x10 array,
//   frees the +0x414..0x418 block and the +0x410 resource block
// @lift 00744F00
// @this ecx
// @branches 10
// @indirect 6
// @calls 00847CA0, 008A8E50, 00746EA0, 007395D0
uint32_t map_loader_buffer_free(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t ebx_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t t55;
    uint32_t eax_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t r60;
    uint32_t g_exceptionList;
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    g_exceptionList = frame - 12;
    if (a0 + 0x10 != a0 + 0x10 + field<uint32_t>(a0, 0xc) * 4) {
        do {
            invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(ebx_unk)) + 0x14));
            if (gmem<uint32_t>(gmem<uint32_t>(ebx_unk) + 0x78) != 0) {
                invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk)), 1);
                field<uint32_t>(edi_unk, 0x78) = 0;
            }
            t55 = field<uint32_t>(edi_unk, 0x8);
            field<uint32_t>(ebp_unk, 0xfffffff0) = field<uint32_t>(edi_unk, 0x8);
            if (t55 != 0) {
                sub_00847CA0();
                --g_00EAF02C;
                free(eax_unk, eax_unk);
                field<uint32_t>(edi_unk, 0x8) = 0;
            }
            field<uint32_t>(edi_unk, 0xc) = 0;
            if (gmem<uint32_t>(ebx_unk) != 0) {
                invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk)), 1);
                gmem<uint32_t>(ebx_unk) = 0;
            }
        } while (ebx_unk + 4 != esi_unk + 0x10 + field<uint32_t>(esi_unk, 0xc) * 4);
    }
    if (eax_unk != eax_unk + field<uint32_t>(esi_unk, 0xc) * 4) {
        do {
        } while (eax_unk + 4 != ecx_unk);
    }
    field<uint32_t>(esi_unk, 0xc) = 0;
    if (field<uint32_t>(esi_unk, 0x414) != field<uint32_t>(esi_unk, 0x418)) {
        r60 = sub_008A8E50(ecx_unk, field<uint32_t>(ebp_unk, 0x8));
        sub_00746EA0(field<uint32_t>(ebp_unk, 0x8), field<uint32_t>(esi_unk, 0x418), field<uint32_t>(ebp_unk, 0x8));
        field<uint32_t>(esi_unk, 0x418) = r60;
    }
    if (field<uint32_t>(esi_unk, 0x410) != 0) {
        field<uint32_t>(ebp_unk, 0x8) = edi_unk;
        field<uint32_t>(ebp_unk, 0xfffffffc) = 0;
        sub_007395D0();
        if (field<uint32_t>(edi_unk, 0x1c) != 0) {
            --g_00EAF02C;
            free(eax_unk);
            field<uint32_t>(edi_unk, 0x1c) = 0;
        }
        --g_00EAF02C;
        field<uint32_t>(edi_unk, 0x24) = 0;
        free(edi_unk);
        field<uint32_t>(esi_unk, 0x410) = 0;
    }
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return guest_undefined();
}
    }
}
