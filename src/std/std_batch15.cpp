// ---------------------------------------------------------------------------
// std_batch15.cpp - continuation B04-std (cont-msg11), std group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include "mkdx/std/std_batch15.h"
namespace mkdx {
    namespace stdx {
// @lift 00886E70
// @this none   (count in eax; vector at [ebp+8], position at [ebp+0xC], value at [ebp+0x10])
// @branches 11
// @indirect 6
void vector4_insert_n(Vector4 *self, std::uint32_t *position,
                      const std::uint32_t *value, std::size_t count)
{
    if (count == 0)
        return;
    std::size_t size = static_cast<std::size_t>(self->_End4 - self->_Begin0);
    if (0x3FFFFFFF - size < count)
        throw_length_error(g_vectorTooLongMessage);         // 0x008B2BC6, 0x0099C72C
    std::size_t newSize = size + count;
    std::size_t capacity =
        static_cast<std::size_t>(self->_Cap8 - self->_Begin0);
    if (capacity >= newSize) {
        // enough room: shift and fill in place
        std::size_t tail = static_cast<std::size_t>(self->_End4 - position);
        std::uint32_t valueWord = *value;
        if (tail < count) {
            std::uint32_t *oldEnd = self->_End4;
            g_opMemmove(position + count, position, tail * 4);   // 0x009434BC
            copy_words(oldEnd, &valueWord, count - tail);         // 0x008870F0
            self->_End4 += count;
            for (std::uint32_t *p = position; p != oldEnd; ++p)
                *p = valueWord;
        } else {
            std::uint32_t *dst = self->_End4 - count;
            g_opMemmove(self->_End4, dst, count * 4);             // 0x009434BC
            self->_End4 += count;
            std::size_t middle = static_cast<std::size_t>(dst - position);
            g_opMemmove(position + count, position, middle * 4);  // 0x009434BC
            for (std::uint32_t *p = position; p != position + count; ++p)
                *p = valueWord;
        }
        return;
    }
    // grow to max(capacity * 1.5, newSize)
    std::size_t newCapacity = 0;
    std::size_t half = capacity >> 1;
    if (0x3FFFFFFF - half >= capacity)
        newCapacity = capacity + half;
    if (newCapacity < newSize)
        newCapacity = newSize;
    std::uint32_t *newBuf = static_cast<std::uint32_t *>(
        allocate_n_4_or_throw(newCapacity));                 // 0x00856F60
    std::size_t posIndex = static_cast<std::size_t>(position - self->_Begin0);
    std::uint32_t *newPos = newBuf + posIndex;
    copy_words(newPos, value, count);                        // 0x008870F0
    g_opMemmove(newPos, self->_Begin0, posIndex * 4);        // 0x009434BC
    g_opMemmove(newPos + count, position,
                static_cast<std::size_t>(self->_End4 - position) * 4); // 0x009434BC
    std::size_t newElements =
        count + static_cast<std::size_t>(self->_End4 - self->_Begin0);
    if (self->_Begin0 != 0) {
        --g_liveBlockCount;                                 // 0x00EAF02C
        g_opDelete(self->_Begin0);                          // 0x00943480
    }
    self->_Begin0 = newBuf;
    self->_Cap8 = newBuf + newCapacity;
    self->_End4 = newBuf + newElements;
}
    }
}
