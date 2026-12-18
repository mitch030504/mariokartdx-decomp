// ---------------------------------------------------------------------------
// bng.cpp - reconstructed glue sources, group "bng" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/bng.h"
namespace mkdx {
    namespace glue {
// 0x008D84E0 - bng_response_check_008D84E0
// symbol-map: likely
// checks a BNG response header and returns an HRESULT
// @lift 008D84E0
// @branches 7
// @indirect 0
uint32_t bng_response_check_008D84E0(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t edx_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    if (field<uint32_t>(in_eax, 0xc) == field<uint32_t>(in_eax, 0x10)) {
        if (in_esi != 0) {
            gmem<uint32_t>(in_esi) = 0;
        }
        if (in_edi != 0) {
            gmem<uint32_t>(in_edi) = 0;
        }
        return 0x80000006;
    }
    if (gmem<uint32_t>(field<uint32_t>(in_eax, 0x10) + field<uint32_t>(in_eax, 0x4)) == 0x64716E62) {
        field<uint32_t>(in_eax, 0x10) = 0;
    }
    if (gmem<uint32_t>(edx_unk) != 0x70716E62) {
        return 0x80000005;
    }
    if (in_esi != 0) {
        gmem<uint32_t>(in_esi) = field<uint32_t>(in_eax, 0x10) + ecx_unk * 1 + 8;
    }
    if (in_edi != 0) {
        gmem<uint32_t>(in_edi) = field<uint32_t>(edx_unk, 0x4);
    }
    return 0;
}
    }
}
