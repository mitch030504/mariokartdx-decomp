#pragma once
#include "std_common.h"
namespace mkdx {
    namespace stdx {
// std::basic_streambuf<char> as reconstructed from the lifts in this group.
// The three field pairs at +0x08/+0x18/+0x28 each have a partner pointer field
// 8 bytes later that points back at them; only the get/put roles of the
// +0x18/+0x28 pairs are evidenced (xsgetn/xsputn), the rest is not established.
struct basic_streambuf {
    void **vptr;              // +0x00
    void *localeRep;         // +0x04  refcounted locale representation (0x8B2F71/0x8B2F99)
    void *field08;           // +0x08
    void *field0C;           // +0x0C
    void *field08Ptr;        // +0x10  points at field08
    void *field0CPtr;        // +0x14  points at field0C
    void *getCur;            // +0x18  get-area read pointer (xsgetn source)
    void *putCur;            // +0x1C  put-area write pointer (xsputn target)
    void *getCurPtr;         // +0x20  points at getCur
    void *putCurPtr;         // +0x24  points at putCur
    void *getCount;          // +0x28  get-area remaining count
    void *putCount;          // +0x2C  put-area remaining count
    void *getCountPtr;       // +0x30  points at getCount
    void *putCountPtr;       // +0x34  points at putCount
    void *bufferOwner;       // +0x38  heap block released by the destructor
};
extern void *const g_vt_9B2354;   // 0x009B2354  basic_streambuf<char> vtable
// Out-of-batch helpers (see state/externals.tsv).
extern void locale_init(void *self);            // 0x008B2FB0
extern void *sub_8B31C5();                      // 0x008B31C5
extern void sub_8B307F();                       // 0x008B307F
extern void sub_8B2F71(void *out, int arg);     // 0x008B2F71
extern void sub_8B2F99(void *loc);              // 0x008B2F99
extern void sub_8B2FCA(void *loc);              // 0x008B2FCA
// In-batch functions.
std::int64_t basic_streambuf_zero_pair();                     // 0x00429E20
std::int64_t basic_streambuf_available(basic_streambuf *self); // 0x00429E30
int basic_streambuf_neg_one();                                // 0x00429E50
int basic_streambuf_slot6_get(basic_streambuf *self);         // 0x00429E60
std::int64_t basic_streambuf_xsgetn(basic_streambuf *self, char *dst, std::int64_t count); // 0x00429E90
std::int64_t basic_streambuf_put_available(basic_streambuf *self); // 0x00429F70
std::int64_t basic_streambuf_xsputn(basic_streambuf *self, const char *src, std::int64_t count); // 0x00429F90
basic_streambuf *basic_streambuf_return_this(basic_streambuf *self, int, int, int); // 0x0042A070
basic_streambuf *basic_streambuf_ctor(basic_streambuf *self); // 0x0046AF10
void basic_streambuf_init_ptrs(basic_streambuf *self);        // 0x0046B040
void *basic_streambuf_deleting_dtor(basic_streambuf *self, unsigned int flags); // 0x0046BC10
int basic_streambuf_ffff();                                   // 0x0046BC60
int basic_streambuf_ffff_ret4(int);                           // 0x0046BDA0
void basic_streambuf_init_words5(void *out);                  // 0x0046BEA0
void basic_streambuf_init_words8(void *out);                  // 0x0046BED0
void basic_streambuf_dtor(basic_streambuf *self);             // 0x0046BF00
int basic_streambuf_neg_one_ret4(int);                        // 0x0085D450
    }
}
