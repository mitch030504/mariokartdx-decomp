#include "num_get.h"
namespace mkdx {
    namespace stdx {
// Floating-point conversion stub: forwards the four arguments to 0x008B5CF6
// and returns its x87 result.  The lift then stores st(0) to [ebp-4] and
// reloads it (fstp/fld), a no-op round trip that is not reproducible in C++;
// the returned value is the same.
// @lift 008B3A84
// @branches 0
// @indirect 0
float helper_num_get_008B3A84(int a, int b, int c, int d)
{
    return helper_num_get_008B5CF6(a, b, c, d);  // 0x008B5CF6
}
// Copies the pointer held through self+0x30 to *out and bumps its reference
// count (the word at +4), bracketed by the locale-style helpers
// 0x008B2F71/0x008B2F99.  Returns out.  ret 4.
// @lift 00429700
// @this ecx
// @class basic_streambuf
// @branches 1
// @indirect 0
void *helper_num_get_00429700(basic_streambuf *self, void **out)
{
    void *p = *reinterpret_cast<void **>(self->getCountPtr);  // +0x30 -> +0x28
    *out = p;
    sub_8B2F71(out, 0);                                        // 0x008B2F71
    std::uint32_t *refs = reinterpret_cast<std::uint32_t *>(static_cast<char *>(p) + 4);
    if (*refs < 0xFFFFFFFFu)
        ++*refs;
    sub_8B2F99(out);                                          // 0x008B2F99
    return out;
}
    }
}
