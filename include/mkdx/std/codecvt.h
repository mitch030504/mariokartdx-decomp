#pragma once
#include "cont_common.h"
namespace mkdx {
    namespace stdx {
// codecvt-family facet, as far as the lifts show.  Vtable families
// 0x009448AC (the char pair) and 0x00944A78 / 0x00944A9C (the wide-to-char
// pairs).  0x10 bytes: facet base plus a two-word handle.
struct codecvt_facet {
    void *vptr;               // +0x00  vtable
    std::int32_t refs;        // +0x04  reference count
    std::uint32_t handle08;   // +0x08  first handle word (passed to the CRT)
    std::uint32_t handle0C;   // +0x0C  second handle word
};
// mbstate_t as the CRT helpers read it: two 32-bit words.  Which word is
// which is not established.
struct mbstate_words {
    std::uint32_t word0;      // +0x00
    std::uint32_t word1;      // +0x04
};
// [0x00943344] - function pointer called with no arguments that returns the
// multibyte maximum length; its value is compared with the output space in
// codecvt_do_out_A.  Identity LIKELY.
extern int (*g_mb_cur_max)();                    // 0x00943344
// [0x009431F0] - multibyte conversion function pointer called by
// mb_convert_wc_008B35AA; its exact signature is not established.
extern int (*g_mbstring_convert)(...);           // 0x009431F0
// Out-of-batch helpers (short aliases; see MAPPING-fragment.tsv).
extern wchar_t *crt_mbrtowc(wchar_t *pwc, const char *s, std::size_t n,
    mbstate_words *ps, void *loc);               // 0x008B3777
extern std::size_t thunk_strlen(const char *s);  // 0x008C6E4A
extern int *errno_thunk();                       // 0x008C6B58
extern void *lc_handle_func();                   // 0x008C6F3C
extern int lc_codepage_func();                   // 0x008C6F36
extern std::size_t mb_cur_max_l_func(int n, int zero,
    std::uint32_t *state);                       // 0x008C6F5A
extern int mb_cur_max_func();                    // 0x008C6B5E
extern int crt_getlocaleforcp(int codepage);     // 0x008B3689
extern std::uint64_t crt_getcoll(void *loc);     // 0x008B3631
// In-batch functions, in VA order.
int codecvt_do_in_cc(void *self, const char *from, const char *from_end,
    const char **from_next, char *to, char *to_end, char **to_next); // 0x00428BD0
int codecvt_do_unshift_cc(void *self, mbstate_words *state, char *to,
    char *to_end, char **to_next);                               // 0x00428BF0
int codecvt_length_cc(void *self, mbstate_words *state, const char *first1,
    const char *last1, std::size_t max);                         // 00428C10
int codecvt_make_A(codecvt_facet **pptr, const void *loc);       // 0x0074F640
int codecvt_returns_5_A(codecvt_facet *self);                    // 0x0074F940
int codecvt_do_in_A(codecvt_facet *self, mbstate_words *state,
    const char *from, const char *from_end, const char **from_next,
    wchar_t *to, wchar_t *to_end, wchar_t **to_next);            // 0x0074F950
int codecvt_do_out_A(codecvt_facet *self, mbstate_words *state,
    const wchar_t *from, const wchar_t *from_end, const wchar_t **from_next,
    char *to, char *to_end, char **to_next);                     // 0x0074FA10
int codecvt_do_unshift_A(codecvt_facet *self, mbstate_words *state,
    char *to, char *to_end, char **to_next);                     // 0x0074FB20
int codecvt_length_A(codecvt_facet *self, mbstate_words *state,
    const char *first1, const char *last1, int max);             // 0x0074FBD0
bool codecvt_returns_false_007E1BD0();                           // 0x007E1BD0
bool codecvt_returns_true_00831130();                            // 0x00831130
int codecvt_returns_1_0085CE90();                                // 0x0085CE90
int mb_convert_wc_008B35AA(char *dst, std::uint16_t wc, void *arg2,
    std::uint32_t *arg3);                                        // 0x008B35AA
int codecvt_do_in_B(codecvt_facet *self, mbstate_words *state,
    const char *from, const char *from_end, const char **from_next,
    wchar_t *to, wchar_t *to_end, wchar_t **to_next);            // 0x008B60B2
int codecvt_do_out_B(codecvt_facet *self, mbstate_words *state,
    const wchar_t *from, const wchar_t *from_end, const wchar_t **from_next,
    char *to, char *to_end, char **to_next);                     // 0x008B6148
int codecvt_do_unshift_B(codecvt_facet *self, mbstate_words *state,
    char *to, char *to_end, char **to_next);                     // 0x008B6247
int codecvt_length_B(codecvt_facet *self, mbstate_words *state,
    const char *first1, const char *last1, int max);             // 0x008B62D6
bool codecvt_returns_false_B(codecvt_facet *self);               // 0x008B6347
int codecvt_returns_5_B(codecvt_facet *self);                    // 0x008B634A
int codecvt_make_B(codecvt_facet **pptr, const void *loc);       // 0x008B6F69
    }
}
