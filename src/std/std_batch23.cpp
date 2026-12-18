// ---------------------------------------------------------------------------
// std_batch23.cpp - continuation B04-std (cont-msg15), std group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/std_batch23.h"
namespace mkdx {
    namespace stdx {
// @lift 0071FD90
// @this edi   (the vector arrives in eax and is copied to edi; ret 4)
// @class Vector3
// @branches 7
// @indirect 1
// @extra 0x00
// The element size is 0x58; counts are derived with the signed /0x58 magic
// (0x2E8BA2E9, sar 4, then + (q >> 31)).
Vector3 *vector58_assign_0071FD90(Vector3 *self, Vector3 *source)
{
    if (self == source)                                    // 0071FD9C
        return self;

    std::uint32_t count = static_cast<std::uint32_t>(
        (static_cast<char *>(source->_End) - static_cast<char *>(source->_Begin)) / 0x58);

    if (count == 0) {                                      // 0071FDBE: jne L_0071FDF5
        if (self->_Begin == self->_End)                     // 0071FDC5
            return self;
        // dst in ecx, begin in eax, end and count on the stack.
        void *copied = std_vector_string_record_copy_00720110(
            self->_Begin, self->_End, self->_End, 0);      // 0x00720110
        clHttpReq_EventInfo__element_dtor_00712600(
            copied, self->_End, 0);                        // 0x00712600
        self->_End = copied;                               // 0071FDE9
        return self;                                       // 0071FDED
    }

    std::uint32_t size = static_cast<std::uint32_t>(
        (static_cast<char *>(self->_End) - static_cast<char *>(self->_Begin)) / 0x58);

    if (count <= size) {                                   // 0071FE0E: ja L_0071FE56
        void *copied = std_vector_string_record_copy_00720110(
            self->_Begin, source->_Begin, source->_End, count); // 0x00720110
        clHttpReq_EventInfo__element_dtor_00712600(
            copied, self->_End, count);                    // 0x00712600
        self->_End = static_cast<char *>(self->_Begin) + count * 0x58; // 0071FE4B
        return self;                                       // 0071FE4E
    }

    std::uint32_t capacity = static_cast<std::uint32_t>(
        (static_cast<char *>(self->_Cap) - static_cast<char *>(self->_Begin)) / 0x58);
    if (count <= capacity) {                               // 0071FE6F: ja L_0071FEA4
        void *middle = static_cast<char *>(source->_Begin) + size * 0x58; // 0071FE77
        std_vector_string_record_copy_00720110(
            self->_Begin, source->_Begin, middle, count);  // 0x00720110
        self->_End = vector_element_move_00712730(
            middle, source->_End, self->_End, count);       // 0x00712730 (dst in ecx)
        return self;                                       // 0071FE9C
    }

    // Reallocation path.
    if (self->_Begin != nullptr) {                          // 0071FEA6
        clHttpReq_EventInfo__element_dtor_00712600(
            self->_Begin, self->_End, count);              // 0x00712600
        --g_liveBlockCount;                                // 0071FEB9
        g_opDelete(self->_Begin);                          // 0071FEC0: call [0x00943480]
    }

    std::uint32_t otherCount = static_cast<std::uint32_t>(
        (static_cast<char *>(source->_End) - static_cast<char *>(source->_Begin)) / 0x58);
    if (std_vector_base_ctor_00720090(otherCount) == 0)    // 0x00720090 (this in edi)
        return self;                                       // 0071FF00

    self->_End = vector_element_move_00712730(
        source->_Begin, source->_End, self->_End,
        otherCount);                                       // 0x00712730 (dst in ecx)
    return self;                                           // 0071FE9C
}
    }
}
