// ---------------------------------------------------------------------------
// std_batch19.cpp - continuation B04-std (cont-msg14), std group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/std_batch19.h"
namespace mkdx {
    namespace stdx {
// @lift 005F4BA0
// @this none
// @branches 4
// @indirect 2
void std_string_pair_array_dtor_005F4BA0(StringPairEntry *first,
                                         StringPairEntry *last)
{
    if (first == last)                                        // 005F4BA6 cmp esi,[ebp+8]
        return;

    int32_t live = g_liveBlockCount;                           // 0x00EAF02C
    for (StringPairEntry *p = first; p != last; ++p) {         // stride 0x144
        // Second string (+0x1C) is released first.
        if (p->_Second1C._Myres >= 0x10) {                     // 005F4BB8 cmp [esi],0x10
            char *block = p->_Second1C._Bx._Ptr;
            --live;
            g_opDelete(block);                                // 0x00943480
        }
        p->_Second1C._Myres = 0xF;                             // 005F4BCB
        p->_Second1C._Mysize = 0;
        p->_Second1C._Bx._Buf[0] = 0;

        // Then the first string (+0x00).
        if (p->_First0._Myres >= 0x10) {                       // 005F4BD7 cmp [esi-0x1C],0x10
            char *block = p->_First0._Bx._Ptr;
            --live;
            g_opDelete(block);                                // 0x00943480
        }
        p->_First0._Myres = 0xF;                               // 005F4BEB
        p->_First0._Mysize = 0;
        p->_First0._Bx._Buf[0] = 0;
    }
    g_liveBlockCount = live;                                   // 005F4C06
}
    }
}
