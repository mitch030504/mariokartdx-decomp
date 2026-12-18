// ---------------------------------------------------------------------------
// stl_vector.cpp - MSVC vector<Element20> growth operations (resize, reserve,
// reallocate), reconstructed from the stl group of the B04-std batch
// (MK_AGP3_FINAL.exe v1.18.16).
//
// Element20 is a 0xD4-byte element; the size arithmetic divides by 0xD4 with
// the compiler's magic multiply (0x4D4873ED >> 6) - written here as pointer
// subtraction.  The capacity limit of this instantiation is 0x13521CF.
// ---------------------------------------------------------------------------
#include "stl_containers.h"
namespace mkdx {
    namespace stdx {
// vector::resize(newSize): shrink destroys the tail, grow reserves and
// value-constructs the new elements.
// @lift 00865B30
// @this edi   (the vector; newSize arrives in eax)
// @class Vector20
// @branches 3
// @indirect 0
// @extra 0x00 (begin: the lift addresses it as [reg] with no displacement)
void vector_resize_20(Vector20 *vector, unsigned newSize)
{
    std::uint32_t size = static_cast<std::uint32_t>(vector->end - vector->begin);
    if (size > newSize) {
        Element20 *newEnd = vector->begin + newSize;
        if (newEnd != vector->end) {
            vector_destroy_range(vector, newEnd, vector->end);   // 0x00866840
            vector->end = newEnd;
        }
        return;
    }
    if (size == newSize)
        return;
    vector_reserve_20(vector, newSize - size);                   // 0x00865E20
    construct_elements(newSize - size, vector->end);             // 0x00866680
    vector->end += newSize - size;
}
// vector::reserve(additional): throws when size + count exceeds the maximum,
// otherwise reallocates to at least 1.5x the needed size.
// @lift 00865E20
// @this ecx   (the vector; the element count is a stack argument)
// @class Vector20
// @branches 4
// @indirect 0
// @extra 0x00 (begin: the lift addresses it as [reg] with no displacement)
void vector_reserve_20(Vector20 *vector, unsigned count)
{
    std::uint32_t size = static_cast<std::uint32_t>(vector->end - vector->begin);
    if (0x13521CFu - count < size)
        throw_length_error(g_vectorTooLong);                     // 0x008B2BC6
    std::uint32_t capacity = static_cast<std::uint32_t>(
        vector->endOfStorage - vector->begin);
    std::uint32_t needed = size + count;
    if (capacity < needed) {
        std::uint32_t half = needed >> 1;
        std::uint32_t candidate = (0x13521CFu - half >= needed)
                                      ? needed + half : 0u;
        if (candidate < needed)
            candidate = needed;
        vector_reallocate_20(vector, candidate);                 // 0x00866050
    }
}
// vector::_Reallocate(newCapacity): allocate a new block, copy-construct the
// live elements into it, destroy and free the old block, install the new
// pointers.  The SEH frame is scaffolding.
// @lift 00866050
// @this esi   (the vector, moved from ecx; capacity on the stack)
// @class Vector20
// @branches 5
// @indirect 1
// @extra 0x00 (begin: the lift addresses it as [reg] with no displacement)
void vector_reallocate_20(Vector20 *vector, unsigned newCapacity)
{
    if (newCapacity > 0x13521CF)
        throw_length_error(g_vectorTooLong);                     // 0x008B2BC6
    std::uint32_t capacity = static_cast<std::uint32_t>(
        vector->endOfStorage - vector->begin);
    if (capacity < newCapacity) {
        Element20 *newBegin = vector_allocate(newCapacity);      // 0x00866560
        std::uint32_t size = static_cast<std::uint32_t>(
            vector->end - vector->begin);
        vector_copy_construct(vector->begin, vector->end,
                              newBegin, newCapacity);            // 0x00866B00
        Element20 *oldBegin = vector->begin;
        if (oldBegin != nullptr) {
            // run the (trivial) element destructors
            for (Element20 *p = oldBegin; p != vector->end; ++p) {
            }
            --g_liveBlockCount;                                  // 0x00EAF02C
            g_opDelete(oldBegin);                                // [0x00943480]
        }
        vector->endOfStorage = newBegin + newCapacity;
        vector->end = newBegin + size;
        vector->begin = newBegin;
    }
}
    }
}
