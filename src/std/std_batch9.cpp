// ---------------------------------------------------------------------------
// std_batch9.cpp - std slice of the cont-msg8 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include "mkdx/std/std_batch9.h"
namespace mkdx {
    namespace stdx {
// Swaps the first 0xC of two 0x10-byte elements, as the lift does (three
// dword swaps at +0, +4, +8; the fourth dword is left alone).
static void swap_element_0C(char *a, char *b)
{
    std::uint32_t w0 = *reinterpret_cast<std::uint32_t *>(a);
    std::uint32_t w1 = *reinterpret_cast<std::uint32_t *>(b);
    *reinterpret_cast<std::uint32_t *>(a) = w1;
    *reinterpret_cast<std::uint32_t *>(b) = w0;
    w0 = *reinterpret_cast<std::uint32_t *>(a + 4);
    w1 = *reinterpret_cast<std::uint32_t *>(b + 4);
    *reinterpret_cast<std::uint32_t *>(a + 4) = w1;
    *reinterpret_cast<std::uint32_t *>(b + 4) = w0;
    w0 = *reinterpret_cast<std::uint32_t *>(a + 8);
    w1 = *reinterpret_cast<std::uint32_t *>(b + 8);
    *reinterpret_cast<std::uint32_t *>(b + 8) = w0;
    *reinterpret_cast<std::uint32_t *>(a + 8) = w1;
}
// ---------------------------------------------------------------------------
// Rotate [first, last) so that middle becomes the first element.
//  - m = (middle - first) / 0x10 and n = (last - first) / 0x10, both by the
//    lift's arithmetic shift (sar 4).
//  - g = n, d = m; while d != 0 { rem = g % d; g = d; d = rem; } -> g = gcd.
//  - nothing to do when g >= n or g <= 0.
//  - off = m * 0x10 (bytes first -> middle).  For p = first + g * 0x10, walking
//    p down by one element while g > 0, the cycle starting at p is rotated by
//    repeatedly swapping the 0xC-byte element at cur with the one at q = cur
//    + off (wrapped to first when it hits last) until q comes back to p.
// The SEH frame and cookie are scaffolding and are not reproduced.
// @lift 008358B0
// @this none   (free function: first/middle/last from the stack)
// @branches 9
// @indirect 0
void rotate_16(char *first, char *middle, char *last)
{
    std::int32_t m = static_cast<std::int32_t>(middle - first) >> 4; // edi
    std::int32_t n = static_cast<std::int32_t>(last - first) >> 4;   // ecx
    std::int32_t g = n;                                             // ebx
    std::int32_t d = m;                                             // esi
    if (m != 0) {
        do {
            std::int32_t rem = g % d;                               // idiv esi
            g = d;
            d = rem;
        } while (d != 0);
    }
    if (g >= n || g <= 0)
        return;
    std::int32_t off = m * 0x10;                                    // [ebp-0x10]
    char *p = first + g * 0x10;                                     // eax
    do {
        char *q = p + off;                                         // ecx
        char *cur = p;                                             // edx
        for (;;) {
            if (q == last)
                q = first;
            if (cur != q)
                swap_element_0C(cur, q);
            std::int32_t rem =
                static_cast<std::int32_t>(last - q) >> 4;           // esi
            cur = q;                                               // edx = ecx
            q = (m >= rem) ? first + (m - rem) * 0x10 : q + off;
            if (q == p)
                break;
        }
        p -= 0x10;                                                 // eax -= 0x10
    } while (--g > 0);
}
    }
}
