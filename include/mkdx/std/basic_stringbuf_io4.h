#pragma once
// ---------------------------------------------------------------------------
// basic_stringbuf_io4.h - continuation of the basic_stringbuf facsimile
// (B04-std).  Offsets are guest byte offsets.  The class layout below is the
// one the six lifted slots agree on; the member roles are LIKELY where the
// lift only shows a pointer being dereferenced and a word being updated.
// ---------------------------------------------------------------------------
#include "std_common.h"
#include "basic_streambuf.h"
namespace mkdx {
    namespace stdx {
// Facsimile of the guest basic_stringbuf<char> / <wchar_t>.
//
// It extends basic_streambuf (include/mkdx/std/basic_streambuf.h, whose field
// names come from the earlier streambuf group) with the three words the six
// lifted slots agree on:
//   +0x3C  dword high-water mark (never below *(putCurPtr))
//   +0x40  dword mode word; bits 1,2,4,8 select the branches
//   +0x44  embedded string object (its address is passed to 004048C0 /
//          0040FCB0)
struct basic_stringbuf : basic_streambuf
{
    int32_t seekHigh;              // +0x3C
    int32_t mode;                  // +0x40
    uint8_t mystr;                 // +0x44  first byte of the embedded string
};
// ---------------------------------------------------------------------------
// Out-of-batch callees (declared here because the stringbuf slots call them).
// ---------------------------------------------------------------------------
// 0x004048C0 - string grow/reserve helper (char stringbuf); ecx = &string,
// arg = needed chars.  The symbol map has only a placeholder name; the body
// call shape (returns the new buffer) is what identifies the role.
void *bad_alloc__vtable_init_004048C0(void *string, int needed); // 0x004048C0
// 0x0040FCB0 - the same grow/reserve helper for the wide stringbuf.
void *bad_alloc__vtable_init_0040FCB0(void *string, int needed); // 0x0040FCB0
// 0x008C6E50 - block move helper (declared in std_common.h as memcpy_wide).
// 0x00830CA0 / 0x00830D00 - STL heap new/delete (std_common.h).
// ---------------------------------------------------------------------------
// The six lifted slots.
// ---------------------------------------------------------------------------
// basic_stringbuf<wchar_t> vtable 0x009B22EC.
int basic_stringbuf__vslot3_009B22EC(basic_stringbuf *self, uint32_t ch);   // 0x0046A690
int basic_stringbuf__vslot10_009B22EC(basic_stringbuf *self, uint32_t *out,
                                     uint32_t offLo, uint32_t offHi,
                                     int32_t way, uint32_t which);     // 0x0046A970
void basic_stringbuf__vslot11_009B22EC(basic_stringbuf *self, uint32_t *out,
                                      uint32_t p08, uint32_t p0C, uint32_t p10,
                                      uint32_t p14, uint32_t p18, uint32_t p1C,
                                      uint32_t p20, uint32_t p24);     // 0x0046AB50
// basic_stringbuf<char> vtable 0x009B3DFC.
int basic_stringbuf__vslot3_009B3DFC(basic_stringbuf *self, uint32_t ch);    // 0x004BB320
int basic_stringbuf__vslot10_009B3DFC(basic_stringbuf *self, uint32_t *out,
                                      uint32_t offLo, uint32_t offHi,
                                      int32_t way, uint32_t which);    // 0x004BB590
void basic_stringbuf__vslot11_009B3DFC(basic_stringbuf *self, uint32_t *out,
                                       uint32_t p08, uint32_t p0C, uint32_t p10,
                                       uint32_t p14, uint32_t p18, uint32_t p1C,
                                       uint32_t p20, uint32_t p24);    // 0x004BB750
    }
}
