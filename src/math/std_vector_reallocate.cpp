// ---------------------------------------------------------------------------
// std_vector_reallocate.cpp - 0x006A0980
// ---------------------------------------------------------------------------
#include "std_vector_reallocate.h"
namespace mkdx {
// 0x006A0980 - the tail of a std::vector-style reallocation: copy the old
// range [src, end) in 0x10-byte records to dst. Arguments: dst in EAX,
// end in EDX, src on the stack ([ebp+8] into ECX).
// @lift 006A0980
// @this none
// @branches 3
// @indirect 0
void CopyRecords16(uint32_t *dst, const uint32_t *src, const uint32_t *end)
{
    if (src == end)
        return;
    do {
        if (dst != nullptr) {              // test eax, eax
            dst[0] = src[0];
            dst[1] = src[1];
            dst[2] = src[2];
            dst[3] = src[3];
        }
        src += 4;
        dst += 4;
    } while (src != end);
}
}
