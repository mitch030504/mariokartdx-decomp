#include "basic_stringbuf.h"
namespace mkdx {
    namespace stdx {
// basic_stringbuf<wchar_t> putback (LIKELY pbackfail, vtable 0x009B22EC):
// succeeds when the get pointer has room and either c is eof, matches the
// previous wide character, or the stream is not in the strict state; backs the
// get pointer up one element and grows the remaining count.  ret 4.
// @lift 0046A890
// @this ecx
// @class basic_stringbuf_w
// @branches 6
// @indirect 0
int basic_stringbuf_wchar_pbackfail(basic_stringbuf_w *self, int c)
{
    unsigned short ch = static_cast<unsigned short>(c);
    void *gptr = *reinterpret_cast<void **>(self->getCurPtr);          // +0x20 -> +0x18
    if (gptr == nullptr)
        return -1;
    void *gbase = *reinterpret_cast<void **>(self->field08Ptr);        // +0x10 -> +0x08
    if (reinterpret_cast<std::uintptr_t>(gptr) <= reinterpret_cast<std::uintptr_t>(gbase))
        return -1;
    if (ch != 0xFFFF &&
        ch != *reinterpret_cast<unsigned short *>(static_cast<char *>(gptr) - 2) &&
        (self->state & 2) != 0)                                        // +0x40
        return -1;
    ++*static_cast<std::int32_t *>(self->getCountPtr);                 // +0x30 -> +0x28
    *reinterpret_cast<void **>(self->getCurPtr) = static_cast<char *>(gptr) - 2; // +0x20
    if (ch == 0xFFFF)
        return 0;
    *static_cast<unsigned short *>(gptr) = ch;
    return ch;
}
// basic_stringbuf<wchar_t> get-one (LIKELY sgetc, vtable 0x009B22EC): returns
// the current wide character, first clamping the put high mark to the put
// pointer and recomputing the remaining get count; eof when no character is
// available.  ret 0.
// @lift 0046A900
// @this ecx
// @class basic_stringbuf_w
// @branches 7
// @indirect 0
int basic_stringbuf_wchar_sgetc(basic_stringbuf_w *self)
{
    void *gptr = *reinterpret_cast<void **>(self->getCurPtr);          // +0x20 -> +0x18
    if (gptr == nullptr)
        return 0xFFFF;
    std::int32_t count = *reinterpret_cast<std::int32_t *>(self->getCountPtr); // +0x30 -> +0x28
    if (reinterpret_cast<std::uintptr_t>(gptr) <
        reinterpret_cast<std::uintptr_t>(gptr) + static_cast<std::uint32_t>(count) * 2)
        return *static_cast<unsigned short *>(gptr);
    if ((self->state & 4) != 0)                                        // +0x40
        return 0xFFFF;
    void *pptr = *reinterpret_cast<void **>(self->putCurPtr);          // +0x24 -> +0x1C
    if (pptr == nullptr)
        return 0xFFFF;
    if (reinterpret_cast<std::uintptr_t>(pptr) <= reinterpret_cast<std::uintptr_t>(gptr) &&
        static_cast<std::uint32_t>(self->pHigh) <=
            static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(gptr))) // +0x3C
        return 0xFFFF;
    if (static_cast<std::uint32_t>(self->pHigh) <
        static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pptr)))
        self->pHigh = static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(pptr));
    *reinterpret_cast<std::int32_t *>(self->getCountPtr) =
        (self->pHigh - static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(gptr))) >> 1;
    return *static_cast<unsigned short *>(*reinterpret_cast<void **>(self->getCurPtr));
}
// Scalar deleting destructor of basic_stringbuf<wchar_t>: reinstalls the vptr,
// tears down the stringbuf and streambuf subobjects, then frees the block when
// flag bit 0 is set.  ret 4.
// @lift 0046ACC0
// @this esi   (esi = ecx at entry)
// @class basic_stringbuf_w
// @branches 1
// @indirect 1
// @extra 0x00 (the vptr store uses the bare this register)
void *basic_stringbuf_wchar_deleting_dtor(basic_stringbuf_w *self, unsigned int flags)
{
    self->vptr = reinterpret_cast<void **>(g_vt_9B22EC); // +0x00 basic_stringbuf<wchar_t>
    basic_stringbuf_init(self);       // 0x004BBB80
    basic_streambuf_vtable_init_b(self); // 0x0046BF00
    if (flags & 1u) {
        --g_liveBlockCount;           // 0x00EAF02C
        g_opDelete(self);             // [0x00943480]
    }
    return self;
}
// basic_streambuf<wchar_t> uflow (LIKELY; the batch files it under
// basic_stringbuf): refills through virtual slot 6, then consumes one wide
// element.  Returns 0xFFFF when the refill reports eof.  ret 0.
// @lift 0046BC70
// @this esi   (esi = ecx at entry)
// @class basic_streambuf
// @branches 1
// @indirect 1
// @extra 0x00 (the vptr is read through eax)
int basic_streambuf_wchar_uflow(void *self_)
{
    basic_streambuf *self = static_cast<basic_streambuf *>(self_);
    int ch = reinterpret_cast<int (*)(basic_streambuf *)>(self->vptr[6])(self);
    if (static_cast<unsigned short>(ch) == 0xFFFF)
        return 0xFFFF;
    --*static_cast<std::int32_t *>(self->getCountPtr);                 // +0x30 -> +0x28
    unsigned short *p = *reinterpret_cast<unsigned short **>(self->getCurPtr); // +0x20 -> +0x18
    *reinterpret_cast<unsigned short **>(self->getCurPtr) = p + 1;
    return *p;
}
// basic_streambuf<wchar_t>::xsgetn(wchar_t *dst, streamsize count) (LIKELY):
// copy from the get area while it has data, else refill one character through
// virtual slot 7; a 0xFFFF result ends the loop.  Returns the 64-bit total.
// ret 0xC.
// @lift 0046BCA0
// @this ecx
// @class basic_streambuf
// @branches 13
// @indirect 1
// @extra 0x00,0x20,0x30 (vptr and fields reached through the copy of this at [esp+0xC])
std::int64_t basic_streambuf_wchar_xsgetn(void *self_, wchar_t *dst, std::int64_t count)
{
    basic_streambuf *self = static_cast<basic_streambuf *>(self_);
    std::int64_t got = 0;
    if (count <= 0)
        return got;
    for (;;) {
        std::int64_t avail = basic_streambuf_available(self);          // 0x00429E30
        if (avail <= 0) {
            int ch = reinterpret_cast<int (*)(basic_streambuf *)>(self->vptr[7])(self);
            if (static_cast<unsigned short>(ch) == 0xFFFF)
                return got;
            *dst++ = static_cast<wchar_t>(ch);
            ++got;
            --count;
        } else {
            if (count < avail)
                avail = count;
            memcpy_wide(dst, *reinterpret_cast<void **>(self->getCurPtr),
                        static_cast<std::size_t>(avail) * 2);          // 0x008C6E50
            dst += avail;
            got += avail;
            count -= avail;
            *static_cast<std::int32_t *>(self->getCountPtr) -= static_cast<std::int32_t>(avail);
            *reinterpret_cast<char **>(self->getCurPtr) += avail * 2;
        }
        if (count <= 0)
            return got;
    }
}
// basic_streambuf<wchar_t>::xsputn(const wchar_t *src, streamsize count)
// (LIKELY): copy into the put area while it has room, else flush one character
// through virtual slot 3; a 0xFFFF result ends the loop.  ret 0xC.
// @lift 0046BDB0
// @this ecx
// @class basic_streambuf
// @branches 13
// @indirect 1
// @extra 0x00,0x24,0x34 (vptr and fields reached through the copy of this at [esp+0xC])
std::int64_t basic_streambuf_wchar_xsputn(void *self_, const wchar_t *src, std::int64_t count)
{
    basic_streambuf *self = static_cast<basic_streambuf *>(self_);
    std::int64_t put = 0;
    if (count <= 0)
        return put;
    for (;;) {
        std::int64_t space = basic_streambuf_put_available(self);      // 0x00429F70
        if (space <= 0) {
            int ch = static_cast<unsigned short>(*src);
            int res = reinterpret_cast<int (*)(basic_streambuf *, int)>(self->vptr[3])(self, ch);
            if (static_cast<unsigned short>(res) == 0xFFFF)
                return put;
            ++src;
            ++put;
            --count;
        } else {
            if (count < space)
                space = count;
            memcpy_wide(*reinterpret_cast<void **>(self->putCurPtr), src,
                        static_cast<std::size_t>(space) * 2);          // 0x008C6E50
            src += space;
            put += space;
            count -= space;
            *static_cast<std::int32_t *>(self->putCountPtr) -= static_cast<std::int32_t>(space);
            *reinterpret_cast<char **>(self->putCurPtr) += space * 2;
        }
        if (count <= 0)
            return put;
    }
}
// Flushes the put area through two CRT dispatch slots and reports whether the
// put high mark at +0x3C is non-zero (LIKELY an internal stringbuf sync helper;
// the callees at 0x009431C0/0x00943180 are not established).  ret 0.
// @lift 00604AF0
// @this esi   (esi = ecx at entry)
// @class basic_stringbuf_w
// @branches 1
// @indirect 2
int stringbuf_flush_00604AF0(basic_stringbuf_w *self)
{
    g_fn_9431C0(self->putCountPtr, -1);   // +0x34 -> +0x2C, 0x009431C0
    int res = (self->pHigh != 0) ? 1 : 0; // +0x3C
    g_fn_943180(self->putCountPtr);       // +0x34, 0x00943180
    return res;
}
    }
}
