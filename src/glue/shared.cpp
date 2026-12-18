// ---------------------------------------------------------------------------
// shared.cpp - reconstructed glue sources, group "shared" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/shared.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x00772970 - shared_ptr_and_string_dtor_00772970
// symbol-map: likely
// releases the shared control block at +0x20 (strong/weak counts) and destroys the std::string
//   at [esi]
// @lift 00772970
// @branches 4
// @indirect 2
uint32_t shared_ptr_and_string_dtor_00772970(uint32_t in_esi, uint32_t in_edi)
{
    (void)in_edi;
    if (field<uint32_t>(in_esi, 0x20) != 0) {
        --field<uint32_t>(field<uint32_t>(in_esi, 0x20), 0x4);
        if (field<uint32_t>(in_esi, 0x20) == 0) {
            if (field<uint32_t>(field<uint32_t>(in_esi, 0x20), 0x4) != 0) goto L_0077299B;
            --g_00EAF02C;
            free();
        }
        field<uint32_t>(in_esi, 0x20) = 0;
    }
    if (field<uint32_t>(in_esi, 0x14) >= 0x10) {
        --g_00EAF02C;
        free();
    }
    field<uint32_t>(in_esi, 0x14) = 15;
    field<uint32_t>(in_esi, 0x10) = 0;
    gmem<uint8_t>(in_esi) = 0;
    return guest_undefined();
    L_0077299B:;
}
    }
}
