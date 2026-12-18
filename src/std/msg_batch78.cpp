// ---------------------------------------------------------------------------
// msg_batch78.cpp - continuation B04-std (cont-msg17), msg group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/msg_batch78.h"
namespace mkdx {
    namespace stdx {
// @lift 004BDA20
// @this none   (the owner arrives as the stack argument [ebp+8])
// @branches 10
// @indirect 1
MsgFacet77 *facet_lookup_004BDA20(MsgFacetOwner77 *owner)
{
    Lockit lock1;                                          // [ebp-0x18]
    lockit(&lock1, 0);                                     // 004BDA4D: call 0x8B2F71
    if (g_idEC5BA0 == 0) {                                  // 004BDA59
        Lockit lock2;                                      // [ebp-0x14]
        lockit(&lock2, 0);                                 // 004BDA70
        if (g_idEC5BA0 == 0) {                              // 004BDA75
            ++g_counterAAA5A8;                             // 004BDA83
            g_idEC5BA0 = g_counterAAA5A8;                   // 004BDA89
        }
        unlockit(&lock2);                                  // 004BDA91
    }

    std::uint32_t id = g_idEC5BA0;                          // 004BDA99: esi
    MsgFacet77 *cached = g_ptrEC2A48;                       // 004BDA60: ebx
    MsgFacetTable77 *table = owner->_Table0;                // 004BDA9F: eax = [edi]
    MsgFacet77 *facet =
        id < table->_CountC ? table->_Vec8[id] : 0;        // 004BDAA1..004BDAAC
    if (facet == 0 && table->_Byte14 != 0) {                // 004BDAB0 / 004BDAB4
        table = reinterpret_cast<MsgFacetTable77 *>(get_global_locale()); // 004BDAB6
        facet = id < table->_CountC ? table->_Vec8[id] : 0; // 004BDABB..004BDAC3
    }
    if (facet == 0) {                                      // 004BDACE
        if (cached != 0) {                                 // 004BDAD2
            facet = cached;                               // 004BDAD6
        } else {
            MsgFacet77 *local = cached;                    // [ebp-0x10]
            int result = numpunct__vtable_init_004BDC40(&local, owner); // 004BDADF
            if (result == -1) {                            // 004BDAE7
                char exception[0x10];                     // [ebp-0x24]
                g_fn943484(exception, g_text99F6D8);       // 004BDAF4: call [0x943484]
                throw_exception(exception, g_typeA326D4); // 004BDB03: call 0x8C6E44
            }
            facet = local;                                // 004BDB08
            g_ptrEC2A48 = facet;                          // 004BDB10
            lockit(reinterpret_cast<Lockit *>(&owner), 0); // 004BDB16: ecx = &[ebp+8]
            if (facet->_Refs4 != 0xFFFFFFFFu)              // 004BDB1E
                ++facet->_Refs4;                          // 004BDB23
            unlockit(reinterpret_cast<Lockit *>(&owner)); // 004BDB2A
            facet_register(facet);                        // 004BDB30
        }
    }
    unlockit(&lock1);                                     // 004BDB42
    return facet;                                        // 004BDB47: eax = esi
}
    }
}
