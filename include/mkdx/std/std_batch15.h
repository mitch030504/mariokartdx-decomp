#pragma once
// ---------------------------------------------------------------------------
// std_batch15.h - std shapes of the cont-msg11 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// The structures are declared packed so the declared layout matches the
// `// +0xNN` offsets.
// ---------------------------------------------------------------------------
#include <cstddef>
#include <cstdint>
#include "std_common.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 00886E70 - insert `count` copies of one 4-byte value at a position of a
// 4-byte-element vector (LIKELY _Vector::_Insert_n).  The count arrives in
// eax, the vector is the first stack argument, then the position and the
// value; ret 0xC.  It either shifts elements in place when the capacity is
// enough or reallocates to max(capacity * 1.5, needed), copies the prefix,
// fills the new elements and moves the suffix, then frees the old block.
// The vector object keeps begin/end/capacity at +0/+4/+8.
// ---------------------------------------------------------------------------
class Vector4 {
public:
    std::uint32_t *_Begin0;                     // +0x00
    std::uint32_t *_End4;                       // +0x04
    std::uint32_t *_Cap8;                       // +0x08
};
extern const char g_vectorTooLongMessage[];      // 0x0099C72C
// Block move used by the vector code (call [0x009434BC]); the exact
// implementation is not established, the call sites use (dst, src, bytes).
extern void (*g_opMemmove)(void *, const void *, std::size_t); // 0x009434BC
void throw_length_error(const void *what);       // 0x008B2BC6
// 0x00856F60 - allocate count*4 bytes (count in ecx), throwing bad_alloc.
void *allocate_n_4_or_throw(std::size_t count);   // 0x00856F60
// 0x008870F0 - copy `count` dwords (esi = count, edi = dst, edx = src);
// returns the advanced destination.
std::uint32_t *copy_words(std::uint32_t *dst, const std::uint32_t *src,
                          std::size_t count);    // 0x008870F0
void vector4_insert_n(Vector4 *self, std::uint32_t *position,
                      const std::uint32_t *value, std::size_t count);
    }
}
#pragma pack(pop)
