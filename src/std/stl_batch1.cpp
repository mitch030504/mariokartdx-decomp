// ---------------------------------------------------------------------------
// stl_batch1.cpp - first stl slice of the B04-std continuation
// (MK_AGP3_FINAL.exe v1.18.16).  Vector reserve/resize instantiations; the
// element sizes (0x10, 0x18, 0x3C) are read off the lift's stride arithmetic.
// ---------------------------------------------------------------------------
#include "std_containers.h"
#include "std_common.h"
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// Reserve `extra` more elements of 0x10 bytes.
// @lift 00865F20
// @this ecx
// @class Vector3
// @extra 0x0   (begin pointer at offset 0 has no displacement in the lift)
// @branches 4
// @indirect 0
void vector_reserve_16(Vector3 *self, std::uint32_t extra)
{
    std::uint32_t size =
        static_cast<std::uint32_t>(reinterpret_cast<char *>(self->_End) -
                                   reinterpret_cast<char *>(self->_Begin)) >> 4;   // +0x04, +0x00
    if (0xFFFFFFFu - extra < size)
        throw_length_error(reinterpret_cast<const char *>(0x0099C72C));   // 0x008B2BC6
    std::uint32_t wanted = size + extra;
    std::uint32_t capacity =
        static_cast<std::uint32_t>(reinterpret_cast<char *>(self->_Cap) -
                                   reinterpret_cast<char *>(self->_Begin)) >> 4;   // +0x08
    if (wanted > capacity) {
        std::uint32_t grow = capacity >> 1;
        if (0xFFFFFFFu - grow < capacity)
            capacity = 0;
        else
            capacity += grow;
        if (capacity < wanted)
            capacity = wanted;
        vector_realloc_16(self, capacity);   // 0x00866270
    }
}
// ---------------------------------------------------------------------------
// Reserve `extra` more elements of 0x3C bytes.
// @lift 00865FD0
// @this ecx
// @class Vector3
// @extra 0x0   (begin pointer at offset 0 has no displacement in the lift)
// @branches 4
// @indirect 0
void vector_reserve_3C(Vector3 *self, std::uint32_t extra)
{
    std::uint32_t size = static_cast<std::uint32_t>(
        (reinterpret_cast<char *>(self->_End) - reinterpret_cast<char *>(self->_Begin)) / 0x3C);   // +0x04, +0x00
    if (0x4444444u - extra < size)
        throw_length_error(reinterpret_cast<const char *>(0x0099C72C));   // 0x008B2BC6
    std::uint32_t wanted = size + extra;
    std::uint32_t capacity = static_cast<std::uint32_t>(
        (reinterpret_cast<char *>(self->_Cap) - reinterpret_cast<char *>(self->_Begin)) / 0x3C);   // +0x08
    if (wanted > capacity) {
        std::uint32_t grow = capacity >> 1;
        if (0x4444444u - grow < capacity)
            capacity = 0;
        else
            capacity += grow;
        if (capacity < wanted)
            capacity = wanted;
        vector_realloc_3C(self, capacity);   // 0x00866350
    }
}
// ---------------------------------------------------------------------------
// Reserve `extra` more elements of 0x18 bytes.
// @lift 00865EA0
// @this ecx
// @class Vector3
// @extra 0x0   (begin pointer at offset 0 has no displacement in the lift)
// @branches 4
// @indirect 0
void vector_reserve_18(Vector3 *self, std::uint32_t extra)
{
    std::uint32_t size = static_cast<std::uint32_t>(
        (reinterpret_cast<char *>(self->_End) - reinterpret_cast<char *>(self->_Begin)) / 0x18);   // +0x04, +0x00
    if (0xAAAAAAAu - extra < size)
        throw_length_error(reinterpret_cast<const char *>(0x0099C72C));   // 0x008B2BC6
    std::uint32_t wanted = size + extra;
    std::uint32_t capacity = static_cast<std::uint32_t>(
        (reinterpret_cast<char *>(self->_Cap) - reinterpret_cast<char *>(self->_Begin)) / 0x18);   // +0x08
    if (wanted > capacity) {
        std::uint32_t grow = capacity >> 1;
        if (0xAAAAAAAu - grow < capacity)
            capacity = 0;
        else
            capacity += grow;
        if (capacity < wanted)
            capacity = wanted;
        vector_realloc_18(self, capacity);   // 0x00866160
    }
}
// ---------------------------------------------------------------------------
// Resize the vector of 0x10-byte elements: grow by constructing the new tail,
// shrink by moving the kept elements and destroying the rest.
// @lift 00865CE0
// @this edi
// @class Vector3
// @extra 0x0   (begin pointer at offset 0 has no displacement in the lift)
// @branches 3
// @indirect 0
void vector_resize_16(Vector3 *self, std::uint32_t newSize)
{
    unsigned char *begin = static_cast<unsigned char *>(self->_Begin);   // +0x00
    unsigned char *end = static_cast<unsigned char *>(self->_End);       // +0x04
    std::uint32_t count = static_cast<std::uint32_t>(end - begin) >> 4;
    if (count > newSize) {
        unsigned char *newEnd = begin + newSize * 16;
        if (newEnd != end) {
            void *unused;                        // [ebp-4] is passed uninitialised
            void *moved = construct_range(newEnd, end, unused);   // 0x00866A50 (eax, ecx, stack)
            destroy_range(moved, end, unused);                    // 0x00866AB0 (eax, ecx, stack)
            self->_End = moved;                                  // +0x04
        }
        return;
    }
    if (count < newSize) {
        vector_reserve_16(self, newSize - count);   // 0x00865F20
        fill_zero16(self->_End, newSize - count);   // 0x00866780
        std::uint32_t current = static_cast<std::uint32_t>(
            static_cast<char *>(self->_End) - static_cast<char *>(self->_Begin)) >> 4;
        self->_End = static_cast<char *>(self->_End) + (newSize - current) * 16;   // +0x04
    }
}
    }
}
