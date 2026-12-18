#pragma once
// ---------------------------------------------------------------------------
// cont_common.h - shared facsimiles for the cont-facets continuation groups
// (messages, numpunct, time_put, collate, DefaultValueAllocator, money_put,
// codecvt, _com_error, money_get, time_get, bad_alloc).
//
// Everything is reconstructed from the lifted bodies under
// decomp-batches/B04-std/lift/ (target MK_AGP3_FINAL.exe
// v1.18.16).  Offsets are guest byte offsets.
// ---------------------------------------------------------------------------
#include "std_common.h"
namespace mkdx {
    namespace stdx {
// MSVC (Dinkumware) basic_string<char> prefix as the lifts use it:
// _Bx at +0x00 (small buffer / first byte written when clear), _Mysize at
// +0x10, _Myres at +0x14.  Only those members are ever touched.
struct msvc_string {
    char first;                // +0x00  _Bx: first byte of the buffer union
    std::uint8_t pad01[0x0F];   // +0x01..+0x0F
    std::uint32_t size;        // +0x10  _Mysize
    std::uint32_t res;         // +0x14  _Myres
};
// Out-of-batch helpers shared by the facet groups (same roles as in the
// _Mpunct group; see state/externals.tsv).
extern void lockit_init(int kind);                    // 0x008C6E5C
extern void lockit_done(int kind);                    // 0x008C6EFB
extern void locale_tmp_ctor(void *out, void *facet);  // 0x00429990
extern void locale_tmp_dtor(void *tmp);               // 0x00429A60
extern void std_string_assign(msvc_string *self, const char *src,
                              std::size_t count);    // 0x00404BA0
extern void lockit_done();                          // 0x008C6EFB
// Wide (wchar_t) MSVC basic_string prefix, as the wide money worker uses it:
// _Bx at +0x00 (inline capacity 7 elements), _Mysize at +0x10, _Myres at
// +0x14.  The SSO/heap test in the lift is `_Myres >= 8`.
struct msvc_wstring {
    std::uint16_t bx[8];       // +0x00  _Bx (8 wide elements)
    std::uint32_t size;        // +0x10  _Mysize
    std::uint32_t res;         // +0x14  _Myres
};
// Iterator pair threaded through the money/iterator helpers.
struct iter_pair {
    void *first;               // +0x00
    union { void *second; void *last; }; // +0x04 (both names are used by the .cpp files)
};
// Guest security cookie (checked by the parsers' and initialisers' epilogues).
extern std::uint32_t g_securityCookie;        // 0x00A57ABC
    }
}
