// ---------------------------------------------------------------------------
// std_makloc.cpp - _Maklocstr-style char-run conversion helpers (B04-std).
//
// Both bodies build a two-word cursor pair in the incoming argument area and
// copy it to the caller's out pair.  The narrow variant converts each char
// through the locale first; the wide variant copies 16-bit units directly.
// ---------------------------------------------------------------------------
#include "std_makloc.h"
namespace mkdx {
    namespace stdx {
// Narrow char run: each byte is converted through maklocchr(ch, 0, locinfo)
// and appended, then the pair is written out.
// @lift 008B6B31
// @this n/a   (free function; all objects are stack arguments)
// @branches 2
// @indirect 0
void maklocstr_narrow(void *arg1, CursorPair *out, const char *src, unsigned count)
{
    CursorPair cursor;                     // lives in the incoming argument area (LIKELY)
    if (count != 0) {
        char *locinfo = static_cast<char *>(arg1) + 8;      // [ebp+8] + 8
        do {
            int wc = maklocchr(*src, 0, locinfo);            // 0x008B5F15
            append_char(&cursor, wc);                        // 0x008B6ADB
            --count;
            ++src;
        } while (count != 0);
    }
    out->first = cursor.first;
    out->second = cursor.second;
}
// Wide char run: each 16-bit unit is appended directly.
// @lift 008B7850
// @this n/a   (free function; all objects are stack arguments)
// @branches 2
// @indirect 0
void maklocstr_wide(void *, CursorPair *out, const uint16_t *src, unsigned count)
{
    CursorPair cursor;                     // lives in the incoming argument area (LIKELY)
    if (count != 0) {
        do {
            append_char(&cursor, *src);                      // 0x008B6ADB
            --count;
            src += 1;
        } while (count != 0);
    }
    out->first = cursor.first;
    out->second = cursor.second;
}
// Twin of 008B6B31 (same body, different address).
// @lift 008B6BDC
// @this n/a   (free function; all objects are stack arguments)
// @branches 2
// @indirect 0
void maklocstr_narrow_b(void *arg1, CursorPair *out, const char *src, unsigned count)
{
    CursorPair cursor;                     // lives in the incoming argument area (LIKELY)
    if (count != 0) {
        char *locinfo = static_cast<char *>(arg1) + 8;      // [ebp+8] + 8
        do {
            int wc = maklocchr(*src, 0, locinfo);            // 0x008B5F15
            append_char_b(&cursor, wc);                      // 0x008B6B06
            --count;
            ++src;
        } while (count != 0);
    }
    out->first = cursor.first;
    out->second = cursor.second;
}
// Twin of 008B7850 (same body, different address).
// @lift 008B792A
// @this n/a   (free function; all objects are stack arguments)
// @branches 2
// @indirect 0
void maklocstr_wide_b(void *, CursorPair *out, const uint16_t *src, unsigned count)
{
    CursorPair cursor;                     // lives in the incoming argument area (LIKELY)
    if (count != 0) {
        do {
            append_char_b(&cursor, *src);                    // 0x008B6B06
            --count;
            src += 1;
        } while (count != 0);
    }
    out->first = cursor.first;
    out->second = cursor.second;
}
// Converts a multibyte run into the accumulating cursor, inserting the pad
// word wherever the run has a NUL (the NUL is then skipped).
// @lift 008B7997
// @this n/a   (free function; all objects are stack arguments)
// @branches 3
// @indirect 0
void maklocstr_pad(void *locinfo, CursorPair *out, CursorPair cursor,
                   const char *src, unsigned count, uint16_t pad)
{
    while (count != 0) {
        char *found = static_cast<char *>(thunk_memchr(src, 0, count)); // 0x008C6B2E
        unsigned len = found ? static_cast<unsigned>(found - src) : count;
        CursorPair built;
        maklocstr_narrow_ext(locinfo, &built, cursor, src, len);        // 0x008B6B31
        cursor = built;
        src += len;
        count -= len;
        if (count == 0)
            break;
        if (pad != 0)
            append_char(&cursor, pad);                                  // 0x008B6ADB
        ++src;
        --count;
    }
    *out = cursor;
}
// Twin of 008B7997: same body through the 008B6BDC/008B6B06 helpers.
// @lift 008B7A29
// @this n/a   (free function; all objects are stack arguments)
// @branches 3
// @indirect 0
void maklocstr_pad_b(void *locinfo, CursorPair *out, CursorPair cursor,
                     const char *src, unsigned count, uint16_t pad)
{
    while (count != 0) {
        char *found = static_cast<char *>(thunk_memchr(src, 0, count)); // 0x008C6B2E
        unsigned len = found ? static_cast<unsigned>(found - src) : count;
        CursorPair built;
        maklocstr_narrow_ext_b(locinfo, &built, cursor, src, len);      // 0x008B6BDC
        cursor = built;
        src += len;
        count -= len;
        if (count == 0)
            break;
        if (pad != 0)
            append_char_b(&cursor, pad);                                // 0x008B6B06
        ++src;
        --count;
    }
    *out = cursor;
}
// Alternate entry at the loop head of 008B7997 (the shared tail lifted as its
// own function): same loop, no prologue.
// @lift 008B79A8
// @this n/a   (free function; all objects are stack arguments)
// @branches 3
// @indirect 0
void maklocstr_pad_tail(void *locinfo, CursorPair *out, CursorPair cursor,
                        const char *src, unsigned count, uint16_t pad)
{
    while (count != 0) {
        char *found = static_cast<char *>(thunk_memchr(src, 0, count)); // 0x008C6B2E
        unsigned len = found ? static_cast<unsigned>(found - src) : count;
        CursorPair built;
        maklocstr_narrow_ext(locinfo, &built, cursor, src, len);        // 0x008B6B31
        cursor = built;
        src += len;
        count -= len;
        if (count == 0)
            break;
        if (pad != 0)
            append_char(&cursor, pad);                                  // 0x008B6ADB
        ++src;
        --count;
    }
    *out = cursor;
}
// Alternate entry twin (loop head of 008B7A29).
// @lift 008B7A3A
// @this n/a   (free function; all objects are stack arguments)
// @branches 3
// @indirect 0
void maklocstr_pad_tail_b(void *locinfo, CursorPair *out, CursorPair cursor,
                          const char *src, unsigned count, uint16_t pad)
{
    while (count != 0) {
        char *found = static_cast<char *>(thunk_memchr(src, 0, count)); // 0x008C6B2E
        unsigned len = found ? static_cast<unsigned>(found - src) : count;
        CursorPair built;
        maklocstr_narrow_ext_b(locinfo, &built, cursor, src, len);      // 0x008B6BDC
        cursor = built;
        src += len;
        count -= len;
        if (count == 0)
            break;
        if (pad != 0)
            append_char_b(&cursor, pad);                                // 0x008B6B06
        ++src;
        --count;
    }
    *out = cursor;
}
    }
}
