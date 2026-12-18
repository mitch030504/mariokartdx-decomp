#pragma once
#include "std_common.h"
#include "basic_streambuf.h"
namespace mkdx {
    namespace stdx {
// std::basic_stringbuf<wchar_t, char_traits<wchar_t>, allocator<wchar_t>>
//   RTTI: .?AV?$basic_stringbuf@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@
//   vtable 0x009B22EC; derives from basic_streambuf<wchar_t>.
// std::basic_stringbuf<char, ...> (vtable 0x009B3DFC) has the same shape with
// 1-byte elements.
// Only the members the lifts touch are declared; the get/put field pairs come
// from the basic_streambuf base.
struct basic_stringbuf_w : basic_streambuf {
    std::int32_t pHigh;      // +0x3C  put-area high mark
    std::int32_t state;      // +0x40  openmode-derived state bits
    void *str;               // +0x44  the internal basic_string<wchar_t> (only its address is used here)
};
// CRT dispatch slots used by 0x00604AF0 (callees not established).
extern int (*g_fn_9431C0)(void *, int);    // 0x009431C0
extern void (*g_fn_943180)(void *);        // 0x00943180
// 0x004BBB80 - basic_stringbuf subobject teardown (parent batch helper).
extern void basic_stringbuf_init(void *self);          // 0x004BBB80
extern void basic_streambuf_vtable_init_b(void *self); // 0x0046BF00
extern std::int64_t basic_streambuf_available(basic_streambuf *self); // 0x00429E30
extern std::int64_t basic_streambuf_put_available(basic_streambuf *self); // 0x00429F70
// This group.
int basic_stringbuf_wchar_pbackfail(basic_stringbuf_w *self, int c); // 0x0046A890
int basic_stringbuf_wchar_sgetc(basic_stringbuf_w *self);            // 0x0046A900
void *basic_stringbuf_wchar_deleting_dtor(basic_stringbuf_w *self, unsigned int flags); // 0x0046ACC0
int basic_streambuf_wchar_uflow(void *self);                         // 0x0046BC70
std::int64_t basic_streambuf_wchar_xsgetn(void *self, wchar_t *dst, std::int64_t count); // 0x0046BCA0
std::int64_t basic_streambuf_wchar_xsputn(void *self, const wchar_t *src, std::int64_t count); // 0x0046BDB0
int stringbuf_flush_00604AF0(basic_stringbuf_w *self);              // 0x00604AF0
    }
}
