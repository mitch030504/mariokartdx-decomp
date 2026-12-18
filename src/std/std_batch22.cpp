// ---------------------------------------------------------------------------
// std_batch22.cpp - continuation B04-std (cont-msg14), std group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/std_batch22.h"
namespace mkdx {
    namespace stdx {
// @lift 0071FF10
// @this esi   (this arrives in eax)
// @class Vector50
// @branches 7
// @indirect 1   (the operator-delete call through 0x00943480)
// @extra 0x00   (begin accesses with no displacement)
Vector50 *vector_insert_range_71FF10(Vector50 *self, Vector50 *source)
{
    if (self == source)                                     // 0071FF1A
        return self;

    std::uint32_t n = (std::uint32_t)
        ((char *)source->_End4 - (char *)source->_Begin0) / 0x50; // 0071FF25

    if (n == 0) {                                           // 0071FF39
        if (self->_Begin0 == self->_End4)                    // 0071FF40
            return self;
        // ecx = V.begin, eax = V.end, stack = (V.end, S).
        void *moved = helper_713230(self->_Begin0, self->_End4,
                                   source);                 // 0x00713230
        // ecx = V.end, eax = moved, stack = (V.end, S).
        helper_7132A0(self->_End4, self->_End4, source);     // 0x007132A0
        self->_End4 = moved;                                // 0071FF66
        return self;
    }

    std::uint32_t size = (std::uint32_t)
        ((char *)self->_End4 - (char *)self->_Begin0) / 0x50;    // 0071FF75
    if (n <= size) {                                        // 0071FF8A
        // ecx = V.begin, eax = S.begin, stack = (S.end, S).
        helper_713230(self->_Begin0, source->_End4, source); // 0x00713230
        // ecx = S, eax = previous return, stack = (V.end, S).
        helper_7132A0(source, self->_End4, source);          // 0x007132A0
        self->_End4 = (char *)self->_Begin0 + n * 0x50;      // 0071FFCC
        return self;
    }

    std::uint32_t capacity = (std::uint32_t)
        ((char *)self->_Capacity8 - (char *)self->_Begin0) / 0x50; // 0071FFDA
    if (n <= capacity) {                                    // 0071FFEF
        char *sourceEnd = (char *)source->_Begin0 + n * 0x50; // edi
        // ecx = V.begin, eax = sourceEnd, stack = (sourceEnd, S).
        helper_713230(self->_Begin0, sourceEnd, source);     // 0x00713230
        // ecx = sourceEnd, stack = (sourceEnd, V.end, S).
        self->_End4 = helper_7133C0(sourceEnd, sourceEnd,
                                   self->_End4, source);     // 0x007133C0
        return self;
    }

    // n > capacity: release the old buffer, reserve, then copy.
    if (self->_Begin0 != 0) {                               // 0072002D
        // ecx = V.end, eax = V.begin, stack = (V.end, S).
        helper_7132A0(self->_End4, self->_End4, source);     // 0x007132A0
        g_liveBlockCount -= 1;                              // 0x00EAF02C
        g_opDelete(self->_Begin0);                          // 0x00943480
    }
    if (helper_7200D0(n) == 0)                               // 0x007200D0 (capacity in edi)
        return self;
    // ecx = S.begin, stack = (S.end, V.begin, S).
    self->_End4 = helper_7133C0(source->_Begin0, source->_End4,
                               self->_Begin0, source);       // 0x007133C0
    return self;
}
    }
}
