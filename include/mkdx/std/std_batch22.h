#pragma once
// ---------------------------------------------------------------------------
// std_batch22.h - std shapes of the cont-msg14 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// Only members the lifts reach are declared; // +0xNN is the guest byte offset
// the self-check resolves the reconstruction against.
// ---------------------------------------------------------------------------
#include <cstddef>
#include <cstdint>
#include "std_common.h"
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 0071FF10 - vector-of-0x50-byte-elements range insert (ret 4).
//   this arrives in eax, the source vector is the stack argument.
//   n = source size; several size/capacity paths call the four helpers below.
//   The helpers are unnamed in the symbol tables, so they keep their VA names:
//     0x00713230 - called with ecx = destination begin and two stack words;
//     0x007132A0 - called with ecx = one of the vectors and two stack words;
//     0x007133C0 - called with ecx = one end and three stack words, returns the
//                  new end pointer in eax;
//     0x007200D0 - reallocation helper, argument in edi, returns a byte in al.
//   Register-only arguments are documented at each call in the source.
// ---------------------------------------------------------------------------
class Vector50 {
public:
    void *_Begin0;                 // +0x00
    void *_End4;                   // +0x04
    void *_Capacity8;              // +0x08
};
void *helper_713230(void *dst, void *arg1, void *arg2);            // 0x00713230
void helper_7132A0(void *self, void *arg1, void *arg2);            // 0x007132A0
void *helper_7133C0(void *self, void *arg1, void *arg2,
                    void *arg3);                                  // 0x007133C0
unsigned char helper_7200D0(std::uint32_t capacity);               // 0x007200D0
Vector50 *vector_insert_range_71FF10(Vector50 *self, Vector50 *source);
    }
}
