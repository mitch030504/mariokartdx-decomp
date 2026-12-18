// ---------------------------------------------------------------------------
// refptr.cpp - reconstructed glue sources, group "refptr" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/refptr.h"
namespace mkdx {
    namespace glue {
// 0x0079A8F0 - refptr_array_copy_0079A8F0
// symbol-map: confirmed
// Copies 8-byte refcounted pointer pairs and increments each refcount.
// @lift 0079A8F0
// @branches 4
// @indirect 0
uint32_t refptr_array_copy_0079A8F0(uint32_t in_eax, uint32_t d0, uint32_t in_esi)
{
    uint32_t eax_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t t8;
    uint32_t ecx_unk = guest_undefined();
    (void)in_eax;
    if (d0 != in_esi) {
        do {
            if (eax_unk != 0) {
                gmem<uint32_t>(eax_unk) = gmem<uint32_t>(edx_unk);
                t8 = field<uint32_t>(edx_unk, 0x4);
                field<uint32_t>(eax_unk, 0x4) = field<uint32_t>(edx_unk, 0x4);
                if (t8 == 0) goto L_0079A909;
                ++field<uint32_t>(ecx_unk, 0x4);
            }
        } while (edx_unk + 8 != in_esi);
    }
    return guest_undefined();
    L_0079A909:;
}
    }
}
