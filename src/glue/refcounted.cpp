// ---------------------------------------------------------------------------
// refcounted.cpp - reconstructed glue sources, group "refcounted" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/refcounted.h"
#include "mkdx/glue/mutex.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x0084A030 - refcounted_resource_release_0084A030
// symbol-map: likely
// Releases a refcounted resource: under the mutex at +0x18 finds the map node keyed by the
//   object (+0x28), decrements its +0x2C count and bumps +0x10 when it hits zero.
// @lift 0084A030
// @this ecx
// @branches 5
// @indirect 3
// @calls 0084AC30
uint32_t refcounted_resource_release_0084A030(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a3)
{
    uint32_t arg0 = guest_undefined();
    uint32_t arg1 = guest_undefined();
    uint32_t t20;
    uint32_t t21;
    uint32_t eax_unk = guest_undefined();
    uint32_t v_m8;
    (void)a3;
    if (in_edi != 0) {
        WaitForSingleObject(self, arg0, arg1);
        t20 = field<uint32_t>(in_esi, 0x4);
        t21 = field<uint32_t>(in_esi, 0x4);
        v_m8 = field<uint32_t>(in_esi, 0x4);
        if (t20 != t21) {
            L_0084A050:;
            if (in_edi != field<uint32_t>(eax_unk, 0x28)) {
                sub_0084AC30(guest_undefined(), guest_undefined());
                if (field<uint32_t>(in_esi, 0x4) != field<uint32_t>(in_esi, 0x4)) goto L_0084A050;
    return ReleaseMutex(field<uint32_t>(in_esi, 0x18), field<uint32_t>(in_esi, 0x18));
            }
            --field<uint32_t>(eax_unk, 0x2c);
            if (field<uint32_t>(eax_unk, 0x2c) - 1 != 0) goto L_0084A07B;
            ++field<uint32_t>(in_esi, 0x10);
        }
        ReleaseMutex(field<uint32_t>(in_esi, 0x18), field<uint32_t>(in_esi, 0x18));
    }
    return guest_undefined();
    L_0084A07B:;
}
    }
}
