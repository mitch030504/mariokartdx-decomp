#pragma once
// ---------------------------------------------------------------------------
// std_batch23.h - shapes of the cont-msg15 std slice (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// Only members the lifts reach are declared; // +0xNN is the guest byte offset
// the self-check resolves the reconstruction against.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#include "std_containers.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 0071FD90 - assignment of a vector of 0x58-byte records from another vector.
// `this` arrives in eax (kept in edi), the source vector is the stack argument,
// ret 4, and this is returned in eax.  Element size 0x58 (count = bytes/0x58):
//   if (this == source) return this;
//   n = source size;
//   if (n == 0) { if (begin != end) { copy(begin, end, end, 0);
//                                    dtor(copied, end, 0); end = copied; }
//                 return this; }
//   if (n <= this size) { copied = copy(begin, source.begin, source.end, n);
//                         dtor(copied, end, n); end = begin + n*0x58;
//                         return this; }
//   if (n <= capacity) { copy(begin, source.begin, source.begin + size*0x58, n);
//                        end = move(source.begin + size*0x58, end, n);
//                        return this; }
//   if (begin) { dtor(begin, end, n); --live blocks; delete(begin); }
//   if (0x00720090(n)) { move(source.begin, source.end, begin, n);
//                        end = result; }
//   return this;
// ---------------------------------------------------------------------------
void *std_vector_string_record_copy_00720110(void *dst, void *begin,
                                             void *end, std::uint32_t count); // 0x00720110
void clHttpReq_EventInfo__element_dtor_00712600(void *first, void *last,
                                                std::uint32_t count); // 0x00712600
void *vector_element_move_00712730(void *dst, void *src, void *last,
                                   std::uint32_t count);          // 0x00712730
std::uint8_t std_vector_base_ctor_00720090(std::uint32_t count);   // 0x00720090
Vector3 *vector58_assign_0071FD90(Vector3 *self, Vector3 *source);
    }
}
#pragma pack(pop)
