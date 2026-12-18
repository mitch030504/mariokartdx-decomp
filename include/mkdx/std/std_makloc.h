#pragma once
// ---------------------------------------------------------------------------
// std_makloc.h - _Maklocstr-style char-run conversion helpers (B04-std).
// ---------------------------------------------------------------------------
#include <cstdint>
namespace mkdx {
    namespace stdx {
// Two-word string cursor (begin/end) used by the conversion helpers.
struct CursorPair {
    void *first;                                   // +0x00
    void *second;                                  // +0x04
};
// 0x008B5F15 - converts one narrow char to the locale's wide char using the
// locinfo object (symbol map: std_maklocchr).  Third argument is the locinfo.
int maklocchr(char ch, char fill, void *locinfo);
// 0x008B6ADB - appends one char to the cursor pair.  The symbol map name
// (get_field_0x4) does not describe the call site; role is LIKELY.
void append_char(CursorPair *cursor, int ch);
// 0x008B6B06 - the append used by the twin bodies.  Symbol map: alias of
// std_sputc (0x008B696F); the call site passes the same cursor object, so the
// role is LIKELY an append.
void append_char_b(CursorPair *cursor, int ch);
// 0x008B6B31 - converts `count` narrow chars from src through maklocchr and
// writes the resulting cursor pair to out.
void maklocstr_narrow(void *arg1, CursorPair *out, const char *src, unsigned count);
// 0x008B7850 - copies `count` wide chars from src and writes the cursor pair.
void maklocstr_wide(void *, CursorPair *out, const uint16_t *src, unsigned count);
// 0x008B6BDC / 0x008B792A - the same two bodies again (twin instantiations).
void maklocstr_narrow_b(void *arg1, CursorPair *out, const char *src, unsigned count);
void maklocstr_wide_b(void *, CursorPair *out, const uint16_t *src, unsigned count);
// 0x008C6B2E - CRT memchr thunk.
void *thunk_memchr(const void *block, int value, unsigned count);
// Five-argument views of the two narrow converters: the cursor pair is an
// in/out value parameter (the lifts keep it in the incoming argument area).
void maklocstr_narrow_ext(void *locinfo, CursorPair *out, CursorPair cursor,
                          const char *src, unsigned count);
void maklocstr_narrow_ext_b(void *locinfo, CursorPair *out, CursorPair cursor,
                            const char *src, unsigned count);
// 0x008B7997 - converts a multibyte run into the cursor, inserting the pad
// word wherever the run has a NUL.
void maklocstr_pad(void *locinfo, CursorPair *out, CursorPair cursor,
                   const char *src, unsigned count, uint16_t pad);
void maklocstr_pad_b(void *locinfo, CursorPair *out, CursorPair cursor,
                     const char *src, unsigned count, uint16_t pad);
void maklocstr_pad_tail(void *locinfo, CursorPair *out, CursorPair cursor,
                        const char *src, unsigned count, uint16_t pad);
void maklocstr_pad_tail_b(void *locinfo, CursorPair *out, CursorPair cursor,
                          const char *src, unsigned count, uint16_t pad);
    }
}
