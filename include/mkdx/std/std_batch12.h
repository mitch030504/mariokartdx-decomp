#pragma once
// ---------------------------------------------------------------------------
// std_batch12.h - std shapes of the cont-msg11 continuation (B04-std).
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
// 0047B910 - copy assignment of a vector whose element is 0x14 bytes (the
// partition name says assign_14).  `this` arrives in eax and is moved to esi;
// the source vector is the single stack argument.  The three words are
// begin/end/capacity and the size arithmetic is done with the magic division
// by 0x14 (0x66666667, sar 3).  The element contents are not established:
// only whole-element copies are visible.
// ---------------------------------------------------------------------------
class Vector20 {
public:
    unsigned char *_Begin0;                       // +0x00
    unsigned char *_End4;                         // +0x04
    unsigned char *_Cap8;                         // +0x08

    Vector20 *assign(const Vector20 &source);
    // 0x0047BFB0 - _Vector_base construction for `count` elements (this in
    // esi): zeroes the three words, throws length_error (0x99C72C) past
    // 0xCCCCCCC elements and allocates count*0x14 bytes.  Returns true when
    // the allocation happened.
    bool _Base_allocate(std::size_t count);
};
// 0x0047C710 - overwrite-copy 0x14-byte elements from first to last into dst
// (eax = dst, ecx = first, edx = last, no stack argument); returns the
// advanced destination.  No null check on dst.
void *copy_elements20_raw(void *dst, const void *first, const void *last);
// 0x0047CB20 - the same copy but skipping the store while dst is null.
void *copy_elements20(void *dst, const void *first, const void *last);
    }
}
#pragma pack(pop)
