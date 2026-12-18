#include "num_put_io3.h"
namespace mkdx {
    namespace stdx {
// num_put<char> do_put wrapper: renders the value with the CRT sprintf slot
// [0x009434C4] using the static format at 0x009B3DE0 into a 0x40-byte stack
// buffer, then emits it with 0x004BCCB0.  The public argument roles beyond
// their positions are not established.  ret 0x18.
// @lift 004BC4C0
// @branches 0
// @indirect 1
void num_put_char_vslot2(void *self, int p08, int p0C, int p10, int p14,
                         int p18, int p1C)
{
    alignas(8) char stack[0x60];
    char *const buf = stack;                       // [esp+0x18] after the pushes
    const int n = g_sprintfFn(buf, 0x40,
                              static_cast<const char *>(g_fmt_9B3DE0),
                              p1C);                    // [0x009434C4]
    helper_num_put_004BCCB0(self, p08, p0C, p10, reinterpret_cast<void *>(p14),
                            p18, buf, n);              // 0x004BCCB0
    __security_check_cookie();                     // 0x008C68A1, cookie in ecx
}
// Writes `count` copies of `ch` through the stream at `stream` (fast put area at
// +0x24/+0x34, virtual overflow at [vptr+0xC]) and stores the resulting
// iterator pair into outPair.  `state` is the caller's stack slot at
// [ebp+0x10]: set to 1 when a put fails.  ret 0.
// @lift 004BD000
// @branches 6
// @indirect 1
void helper_num_put_004BD000(int p08, int *outPair, int &state, void *stream,
                             char ch, int count)
{
    (void)p08;
    int remaining = count;                         // esi
    void *putObj = stream;                         // ecx
    const unsigned char uch = static_cast<unsigned char>(ch);

    while (remaining != 0) {
        int result = 0;
        if (putObj != nullptr) {
            int **const fast =
                reinterpret_cast<int **>(static_cast<char *>(putObj) + 0x24);
            int *const limit =
                *reinterpret_cast<int **>(static_cast<char *>(putObj) + 0x34);
            if (*fast != nullptr && *limit > 0) {
                --*limit;
                char *p = reinterpret_cast<char *>(*fast);
                *fast = reinterpret_cast<int *>(p + 1);
                *p = ch;
                result = uch;
            } else {
                void **vptr = *reinterpret_cast<void ***>(putObj);
                typedef int (*put_fn)(void *, int);
                result = reinterpret_cast<put_fn>(vptr[3])(putObj, uch); // [vptr+0xC]
            }
            if (result != -1)
                goto L50;
        }
        state = 1;
    L50:
        --remaining;
    }
    outPair[0] = state;
    outPair[1] = reinterpret_cast<int>(putObj);
}
// num_put<char>::num_put(const locale&): when the destination facet slot is
// empty, allocates a 0x10-byte facet, constructs its locale representation
// (00429990), installs vtable 0x00944930 and caches two words at +8/+0xC from
// 0x008B3631.  The SEH frame is scaffolding.  ecx (the nominal this) is dead.
// @lift 004BDB80
// @branches 5
// @indirect 0
void num_put_char_ctor(void **out, void *locale)
{
    void *facet = nullptr;                        // [ebp-0x10]
    bool constructed = false;                      // ebx & 1
    void *tmp = nullptr;                          // [ebp-0x34]
    if (out != nullptr && *out == nullptr) {
        facet = operator_new(0x10);               // 0x00830CA0
        if (facet != nullptr) {
            int *impl = *reinterpret_cast<int **>(locale);
            int *loc = (impl[6] != 0) ? reinterpret_cast<int *>(impl[6])
                                      : impl + 7;  // +0x18 else +0x1C
            locale_tmp_ctor(&tmp, loc);            // 0x00429990
            constructed = true;
            *reinterpret_cast<int *>(static_cast<char *>(facet) + 4) = 0;
            *reinterpret_cast<void **>(facet) =
                reinterpret_cast<void *>(0x00944930); // num_put<char> vtable
            const long long v = crt_getcoll_008B3631(); // 0x008B3631 (eax:edx)
            *reinterpret_cast<int *>(static_cast<char *>(facet) + 8) =
                static_cast<int>(v);
            *reinterpret_cast<int *>(static_cast<char *>(facet) + 0xC) =
                static_cast<int>(v >> 32);
        }
        *out = facet;
        if (constructed)
            locale_tmp_dtor(&tmp);                // 0x00429A60
    }
}
    }
}
