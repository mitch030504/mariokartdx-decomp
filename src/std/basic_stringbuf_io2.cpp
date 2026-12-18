#include "basic_stringbuf_io2.h"
namespace mkdx {
    namespace stdx {
// basic_stringbuf<char> deleting destructor (vtable 0x009B3DFC): installs the
// vtable, runs the stringbuf and streambuf destructors, then - when the low
// bit of flags is set - returns the block through the operator delete slot and
// decrements the STL live-block counter.  Returns this.
// @lift 004BBA10
// @this ecx
// @branches 1
// @indirect 1
void *basic_stringbuf_char_deleting_dtor(void *self, unsigned int flags)
{
    *reinterpret_cast<void **>(self) = g_vt_9B3DFC;   // 0x009B3DFC
    basic_stringbuf_init(self);                        // 0x004BBB80
    basic_streambuf_vtable_init(self);                  // 0x0042A120
    if (flags & 1u) {
        --g_liveBlockCount;                            // 0x00EAF02C
        g_opDelete(self);                              // [0x00943480]
    }
    return self;
}
// basic_stringbuf<char>::pbackfail-like putback (LIKELY, from the get-area
// bookkeeping): refuses when the current pointer is null or at the area begin,
// or when meta is neither eof nor the previous character and the mode byte has
// bit 2 set.  On success it backs the current pointer up one and, for a real
// character, overwrites the byte and returns it; eof returns 0.
// ret 4.
// @lift 004BB4D0
// @this ecx
// @class basic_stringbuf
// @branches 6
// @indirect 0
int basic_stringbuf_char_pbackfail_004BB4D0(basic_stringbuf *self, int meta)
{
    if (*self->getCur == 0)
        return -1;
    if (*self->getCur <= *self->field10)
        return -1;
    if (meta != -1
        && static_cast<unsigned char>(meta) != reinterpret_cast<char *>(*self->getCur)[-1]
        && (self->mode40 & 2u) != 0)
        return -1;
    ++*self->field30;
    --*self->getCur;
    if (meta == -1)
        return 0;
    *reinterpret_cast<char *>(*self->getCur) = static_cast<char>(meta);
    return meta;
}
// basic_stringbuf<char>::sgetc-like character fetch (LIKELY): returns the
// current character, first extending the stored length from the area pointer
// and clamping it by the second area pointer when the mode allows it.
// @lift 004BB520
// @this ecx
// @class basic_stringbuf
// @branches 7
// @indirect 0
int basic_stringbuf_char_sgetc_004BB520(basic_stringbuf *self)
{
    std::uint32_t *cur = self->getCur;
    const std::uint32_t pos = *cur;
    if (pos == 0)
        return -1;
    std::uint32_t *count = self->field30;
    const std::uint32_t end = *count + pos;
    if (pos < end)
        return *reinterpret_cast<unsigned char *>(pos);
    if ((self->mode40 & 4u) == 0) {
        const std::uint32_t area = *self->field24;
        if (area != 0) {
            if (area > pos || self->length3C > pos) {
                if (self->length3C < area)
                    self->length3C = area;
                const std::uint32_t len = self->length3C - *cur;
                *count = len;
                return *reinterpret_cast<unsigned char *>(*self->getCur);
            }
        }
    }
    return -1;
}
    }
}
