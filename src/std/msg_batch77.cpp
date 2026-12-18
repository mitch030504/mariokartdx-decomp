// ---------------------------------------------------------------------------
// msg_batch77.cpp - continuation B04-std (cont-msg17), msg group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/msg_batch77.h"
namespace mkdx {
    namespace stdx {
// @lift 004BD8E0
// @this none   (the owner arrives as the stack argument [ebp+8])
// @branches 10
// @indirect 1
MsgFacet77 *facet_lookup_004BD8E0(MsgFacetOwner77 *owner)
{
    Lockit lock1;                                          // [ebp-0x18]
    lockit(&lock1, 0);                                     // 004BD90D: call 0x8B2F71
    if (g_idEC5BA4 == 0) {                                  // 004BD919
        Lockit lock2;                                      // [ebp-0x14]
        lockit(&lock2, 0);                                 // 004BD930
        if (g_idEC5BA4 == 0) {                              // 004BD935
            ++g_counterAAA5A8;                             // 004BD943
            g_idEC5BA4 = g_counterAAA5A8;                   // 004BD949
        }
        unlockit(&lock2);                                  // 004BD951
    }

    std::uint32_t id = g_idEC5BA4;                          // 004BD959: esi
    MsgFacet77 *cached = g_ptrEC2A44;                       // 004BD920: ebx
    MsgFacetTable77 *table = owner->_Table0;                // 004BD95F: eax = [edi]
    MsgFacet77 *facet =
        id < table->_CountC ? table->_Vec8[id] : 0;        // 004BD961..004BD96C
    if (facet == 0 && table->_Byte14 != 0) {                // 004BD970 / 004BD974
        table = reinterpret_cast<MsgFacetTable77 *>(get_global_locale()); // 004BD976
        facet = id < table->_CountC ? table->_Vec8[id] : 0; // 004BD97B..004BD983
    }
    if (facet == 0) {                                      // 004BD98E
        if (cached != 0) {                                 // 004BD992
            facet = cached;                               // 004BD996
        } else {
            MsgFacet77 *local = cached;                    // [ebp-0x10]
            int result = num_put__vtable_init_004BDB80(&local, owner); // 004BD99F
            if (result == -1) {                            // 004BD9A7
                char exception[0x10];                     // [ebp-0x24]
                g_fn943484(exception, g_text99F6D8);       // 004BD9B4: call [0x943484]
                throw_exception(exception, g_typeA326D4); // 004BD9C3: call 0x8C6E44
            }
            facet = local;                                // 004BD9C8
            g_ptrEC2A44 = facet;                          // 004BD9D0
            lockit(reinterpret_cast<Lockit *>(&owner), 0); // 004BD9D6: ecx = &[ebp+8]
            if (facet->_Refs4 != 0xFFFFFFFFu)              // 004BD9DE
                ++facet->_Refs4;                          // 004BD9E3
            unlockit(reinterpret_cast<Lockit *>(&owner)); // 004BD9EA
            facet_register(facet);                        // 004BD9F0
        }
    }
    unlockit(&lock1);                                     // 004BDA02
    return facet;                                        // 004BDA07: eax = esi
}
    }
}
