// ---------------------------------------------------------------------------
// std_batch21.cpp - continuation B04-std (cont-msg14), std group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/std_batch21.h"
namespace mkdx {
    namespace stdx {
// @lift 008B7ABB
// @this esi   (this arrives in ecx)
// @class WStringVal21
// @branches 6
// @indirect 0
// @extra 0x00   (buffer accesses with no displacement)
WStringVal21 *wstring_erase_8B7ABB(WStringVal21 *self, std::uint32_t offset,
                                  std::uint32_t count)
{
    if (self->_Mysize < offset)                              // 008B7ACA
        throw_out_of_range(g_str99C868);                     // 0x008B2C13

    std::uint32_t remaining = self->_Mysize - offset;        // 008B7ADB
    if (remaining < count)                                  // 008B7ADD
        count = remaining;                                  // 008B7AE1

    if (count != 0) {                                       // 008B7AE3
        bool heap = self->_Myres >= 8;                       // 008B7AEE
        wchar_t *buffer = heap ? self->_Bx._Ptr : self->_Bx._Buf;
        std::uint32_t bytes = (remaining - count) * 2;       // 008B7B03
        memmove_w_008C6914(buffer + offset,                  // source (push order)
                           buffer + offset + count,          // destination
                           bytes);                          // 0x008C6914
        self->_Mysize -= count;                              // 008B7B22
        wchar_t *term = self->_Myres >= 8 ? self->_Bx._Ptr : self->_Bx._Buf;
        term[self->_Mysize] = 0;                             // 008B7B30
    }

    return self;                                            // 008B7B35
}
    }
}
