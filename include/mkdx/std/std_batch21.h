#pragma once
// ---------------------------------------------------------------------------
// std_batch21.h - std shapes of the cont-msg14 continuation (B04-std).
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
// 008B7ABB - wide-string erase(offset, count) (ret 8, this in ecx):
//   offset > size -> throw out_of_range (0x008B2C13, 0x0099C868);
//   count = min(count, size - offset); count == 0 -> no-op;
//   memmove_w(heap-or-SSO buffer + offset, buffer + offset + count,
//             (size - offset - count) * 2); size -= count; buff[size] = 0.
// Returns this.  The elements are 2 bytes (Windows wchar_t); the SSO buffer is
// 8 bytes (the heap test is capacity >= 8).
// ---------------------------------------------------------------------------
class WStringVal21 {
public:
    union {
        wchar_t *_Ptr;                // +0x00
        wchar_t _Buf[4];              // +0x00
    } _Bx;
    std::uint32_t _Mysize;             // +0x10
    std::uint32_t _Myres;             // +0x14
};
extern const char g_str99C868[];                    // 0x0099C868
void throw_out_of_range(const void *what);          // 0x008B2C13
// 0x008C6914 - partition name memmove_w_008C6914.  The lift pushes the source
// pointer first and the destination second, so the observed parameter order is
// (source, destination, bytes); the callee's real contract is not established.
void memmove_w_008C6914(const void *source, void *destination,
                        std::uint32_t bytes);
WStringVal21 *wstring_erase_8B7ABB(WStringVal21 *self, std::uint32_t offset,
                                  std::uint32_t count);
    }
}
