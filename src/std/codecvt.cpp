#include "codecvt.h"
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// The char specialization (vtable family 0x009448AC): every byte is already a
// valid char, so the slots only report "no conversion".
// ---------------------------------------------------------------------------
// codecvt<char, char, mbstate_t>::do_in - slot 4.  Advances both next pointers
// and returns 3 (noconv).  This body is rc-independent.
// @lift 00428BD0
// @this ecx
// @branches 0
// @indirect 0
int codecvt_do_in_cc(void *self, const char *from, const char *from_end,
                     const char **from_next, char *to, char *to_end,
                     char **to_next)
{
    (void)self;
    (void)from_end;
    (void)to_end;
    *from_next = from;                                    // [ebp+0x14] = [ebp+0xC]
    *to_next = to;                                        // [ebp+0x20] = [ebp+0x18]
    return 3;                                             // noconv
}
// codecvt<char, char, mbstate_t>::do_unshift - slot 6.  Writes the output
// pointer back and returns 3 (noconv).
// @lift 00428BF0
// @this ecx
// @branches 0
// @indirect 0
int codecvt_do_unshift_cc(void *self, mbstate_words *state, char *to,
                          char *to_end, char **to_next)
{
    (void)self;
    (void)state;
    (void)to_end;
    *to_next = to;                                        // [ebp+0x14] = [ebp+0xC]
    return 3;                                             // noconv
}
// codecvt<char, char, mbstate_t>::do_length - slot 7.  One byte is one char,
// so the result is min(last1 - first1, max) with the unsigned compares of the
// lift.
// @lift 00428C10
// @this ecx
// @branches 1
// @indirect 0
int codecvt_length_cc(void *self, mbstate_words *state, const char *first1,
                      const char *last1, std::size_t max)
{
    (void)self;
    (void)state;
    std::uint32_t n = static_cast<std::uint32_t>(last1 - first1); // [ebp+0x10] - [ebp+0xC]
    std::uint32_t limit = static_cast<std::uint32_t>(max);
    if (limit < n)                                        // jae skips the move
        n = limit;
    return static_cast<int>(n);
}
// ---------------------------------------------------------------------------
// Vtable family 0x00944A78 (do_in/do_out/do_unshift/do_length over the CRT
// multibyte converters).
// ---------------------------------------------------------------------------
// Facet factory for family 0x00944A78.  The SEH frame (handler 0x008F4EAB,
// cookie 0x00A57ABC) is scaffolding: it guards the locale temporary so that a
// throw destroys it.  Returns the constant 2; that value is what the lift
// leaves in eax (its role is not established).
// @lift 0074F640
// @this -
// @branches 5
// @indirect 0
int codecvt_make_A(codecvt_facet **pptr, const void *loc)
{
    codecvt_facet *obj = nullptr;                          // [ebp-0x10]
    bool constructed = false;                             // [ebp-4] unwind flag
    char tmp[0x20];                                       // [ebp-0x34] locale temporary
    if (pptr != nullptr && *pptr == nullptr) {             // [ebp+8]
        obj = static_cast<codecvt_facet *>(operator_new(0x10)); // 0x00830CA0
        if (obj != nullptr) {
            void *locimp = *static_cast<void *const *>(loc);
            void *facet = *reinterpret_cast<void **>(static_cast<char *>(locimp) + 0x18);
            if (facet == nullptr)
                facet = static_cast<char *>(locimp) + 0x1C;
            locale_tmp_ctor(tmp, facet);                   // 0x00429990
            constructed = true;
            obj->refs = 0;                                 // +0x04
            obj->vptr = reinterpret_cast<void *>(0x00944A78); // +0x00
            std::uint64_t handle = crt_getcoll(tmp);        // 0x008B3631
            obj->handle08 = static_cast<std::uint32_t>(handle);        // +0x08
            obj->handle0C = static_cast<std::uint32_t>(handle >> 32);  // +0x0C
        }
        *pptr = obj;                                       // [ebp+8] = esi
        if (constructed)
            locale_tmp_dtor(tmp);                          // 0x00429A60
    }
    return 2;                                             // mov eax, 2
}
// A vtable slot of family 0x00944A78 that only returns 5.  The partition name
// table_dispatch is not supported by the body; 5 could be do_max_length or
// do_encoding (not established).
// @lift 0074F940
// @this ecx
// @branches 0
// @indirect 0
int codecvt_returns_5_A(codecvt_facet *self)
{
    (void)self;
    return 5;
}
// codecvt<wchar_t, char, mbstate_t>::do_in - family 0x00944A78, slot 4.
// Converts `from..from_end` through crt_mbrtowc into the wide buffer; the
// facet handle subobject at self+8 is passed as the CRT locale.  Returns
// 0 = ok, 1 = partial, 2 = error (the STL codecvt result codes, LIKELY).
// @lift 0074F950
// @this ecx
// @branches 9
// @indirect 0
int codecvt_do_in_A(codecvt_facet *self, mbstate_words *state,
                    const char *from, const char *from_end, const char **from_next,
                    wchar_t *to, wchar_t *to_end, wchar_t **to_next)
{
    *from_next = from;                                    // [ebp+0x14] = [ebp+0xC]
    *to_next = to;                                        // [ebp+0x20] = [ebp+0x18]
    int result = (*from_next != from_end);                 // [ebp+0x14] reused: 1 = partial
    while (*from_next != from_end) {
        if (*to_next == to_end)                            // [ebp+0x1C]
            return result;
        std::size_t n = reinterpret_cast<std::size_t>(
            crt_mbrtowc(*to_next, *from_next,
                        static_cast<std::size_t>(from_end - *from_next), // 0x008B3777
                        state,
                        static_cast<char *>(static_cast<void *>(self)) + 8));
        if (n == static_cast<std::size_t>(-2)) {           // incomplete character
            *from_next = from_end;
            return result;
        }
        if (n == static_cast<std::size_t>(-1))             // invalid character
            return 2;
        if (n == 0) {
            // A null wchar was converted: the inlined strlen loop skips the
            // rest of the C string.
            const char *p = *from_next;
            const char *start = p + 1;
            unsigned char ch;
            do {
                ch = static_cast<unsigned char>(*p);
                ++p;
            } while (ch != 0);
            n = static_cast<std::size_t>(p - start + 1);
        }
        if (n == static_cast<std::size_t>(-3))             // LIKELY a "no char" code
            n = 0;
        *from_next += n;
        *to_next += 1;                                    // add dword ptr [ebx], 2
        result = 0;
    }
    return result;
}
// codecvt<wchar_t, char, mbstate_t>::do_out - family 0x00944A78, slot 5.
// Converts wide characters through mb_convert_wc_008B35AA.  When the remaining
// output space is smaller than the current multibyte maximum, it converts into
// a local buffer first and copies only if the result fits, restoring the state
// word otherwise.  The cookie check (__security_check_cookie(...), 0x008C68A1) is
// scaffolding.
// @lift 0074FA10
// @this ecx
// @branches 7
// @indirect 1   (call dword ptr [0x943344])
int codecvt_do_out_A(codecvt_facet *self, mbstate_words *state,
                     const wchar_t *from, const wchar_t *from_end,
                     const wchar_t **from_next,
                     char *to, char *to_end, char **to_next)
{
    char buf[8];                                          // [ebp-0xC]
    *from_next = from;                                    // [esi] = [ebp+0xC]
    *to_next = to;                                        // [edi] = [ebp+0x18]
    int result = (*from_next != from_end);                 // [ebp-0x10]: 1 = partial
    while (*from_next != from_end) {
        if (*to_next == to_end)                            // [ebp+0x1C]
            return result;
        int space = g_mb_cur_max();                        // 0x00943344
        char *out = *to_next;
        std::uint32_t savedState = reinterpret_cast<std::uint32_t *>(state)[0]; // [ebp-0x1C]
        int n;
        if (space > static_cast<int>(to_end - out)) {
            // Worst case does not fit: convert into buf first.
            n = mb_convert_wc_008B35AA(buf, static_cast<std::uint16_t>(**from_next), // 0x008B35AA
                                       state,
                                       reinterpret_cast<std::uint32_t *>(
                                           static_cast<char *>(static_cast<void *>(self)) + 8));
            if (n < 0)
                return 2;
            if (static_cast<int>(to_end - *to_next) < n) { // jl
                reinterpret_cast<std::uint32_t *>(state)[0] = savedState; // restore
                return result;
            }
            memcpy_wide(*to_next, buf, static_cast<std::size_t>(n)); // 0x008C6E50
            *from_next += 1;
            *to_next += n;
        } else {
            n = mb_convert_wc_008B35AA(out, static_cast<std::uint16_t>(**from_next), // 0x008B35AA
                                       state,
                                       reinterpret_cast<std::uint32_t *>(
                                           static_cast<char *>(static_cast<void *>(self)) + 8));
            if (n < 0)
                return 2;
            *from_next += 1;
            *to_next += n;
        }
        result = 0;                                       // [ebp-0x10] = 0
    }
    return result;
    // cookie check __security_check_cookie(...) is scaffolding.
}
// codecvt<wchar_t, char, mbstate_t>::do_unshift - family 0x00944A78, slot 6.
// Converts the terminating null wchar to flush the shift state; the null byte
// itself is not copied (n-1 bytes go out).  On insufficient space the state
// word is restored and 1 (partial) is returned.  The cookie check
// (__security_check_cookie(...), 0x008C68A1) is scaffolding.
// @lift 0074FB20
// @this ecx
// @branches 3
// @indirect 0
int codecvt_do_unshift_A(codecvt_facet *self, mbstate_words *state,
                        char *to, char *to_end, char **to_next)
{
    char buf[8];                                          // [ebp-0xC]
    *to_next = to;                                        // [edi] = [ebp+0xC]
    std::uint32_t savedState = reinterpret_cast<std::uint32_t *>(state)[0]; // [ebp-0x10]
    int n = mb_convert_wc_008B35AA(buf, 0, state,               // 0x008B35AA
                                  reinterpret_cast<std::uint32_t *>(
                                      static_cast<char *>(static_cast<void *>(self)) + 8));
    if (n <= 0)
        return 2;
    std::size_t count = static_cast<std::size_t>(n - 1);
    if (static_cast<std::size_t>(to_end - *to_next) < count) { // jl
        reinterpret_cast<std::uint32_t *>(state)[0] = savedState; // restore
        return 1;
    }
    if (count > 0) {
        memcpy_wide(*to_next, buf, count);                 // 0x008C6E50
        *to_next += count;
    }
    return 0;
    // cookie check __security_check_cookie(...) is scaffolding.
}
// codecvt<wchar_t, char, mbstate_t>::do_length - family 0x00944A78, slot 7.
// Counts how many wide characters at most `max` of the source bytes produce.
// Only the first state word is copied into the local state.
// @lift 0074FBD0
// @this ecx
// @branches 9
// @indirect 0
int codecvt_length_A(codecvt_facet *self, mbstate_words *state,
                     const char *first1, const char *last1, int max)
{
    mbstate_words local;                                  // [ebp-8]
    local.word0 = reinterpret_cast<std::uint32_t *>(state)[0]; // only one word copied
    std::uint32_t count = 0;                               // edi
    std::uint32_t limit = static_cast<std::uint32_t>(max);
    if (limit == 0)                                       // jbe with count == 0
        return 0;
    for (;;) {
        if (first1 == last1)                               // [ebp+0x10]
            return static_cast<int>(count);
        wchar_t wc;                                       // scratch in the [ebp+8] slot
        std::size_t n = reinterpret_cast<std::size_t>(
            crt_mbrtowc(&wc, first1,
                        static_cast<std::size_t>(last1 - first1), // 0x008B3777
                        &local,
                        static_cast<char *>(static_cast<void *>(self)) + 8));
        if (n == static_cast<std::size_t>(-2) || n == static_cast<std::size_t>(-1))
            return static_cast<int>(count);
        if (n == 0) {
            const char *p = first1;
            const char *start = p + 1;
            unsigned char ch;
            do {
                ch = static_cast<unsigned char>(*p);
                ++p;
            } while (ch != 0);
            n = static_cast<std::size_t>(p - start + 1);
        }
        if (n == static_cast<std::size_t>(-3))             // LIKELY a "no char" code
            n = 0;
        ++count;
        first1 += n;
        if (count >= limit)                               // !(count < limit), unsigned
            return static_cast<int>(count);
    }
}
// Three tiny slots that only return a constant.  The partition name
// table_dispatch is not supported by the bodies.
// @lift 007E1BD0
// @this -
// @branches 0
// @indirect 0
bool codecvt_returns_false_007E1BD0()
{
    return false;                                         // xor al, al
}
// @lift 00831130
// @this -
// @branches 0
// @indirect 0
bool codecvt_returns_true_00831130()
{
    return true;                                          // mov al, 1
}
// @lift 0085CE90
// @this -
// @branches 0
// @indirect 0
int codecvt_returns_1_0085CE90()
{
    return 1;                                             // mov eax, 1
}
// ---------------------------------------------------------------------------
// Multibyte conversion helper (the wide-to-multibyte counterpart of
// crt_mbrtowc).  LIKELY wcrtomb-shaped: writes bytes to `dst`, returns their
// count, or -1 with errno = 0x2A (EILSEQ) when the character does not convert.
// `arg3` is a two-word object read as (word0, word1) - an mbstate or a
// locale/multibyte pair, not established - defaulting to the CRT locale when
// null.  `arg2` is pushed by every caller but never read here.
// @lift 008B35AA
// @this -
// @branches 5
// @indirect 1   (call dword ptr [0x9431F0])
int mb_convert_wc_008B35AA(char *dst, std::uint16_t wc, void *arg2,
                           std::uint32_t *arg3)
{
    (void)arg2;
    std::uint32_t word0;
    std::uint32_t word1;
    if (arg3 == nullptr) {                                 // [ebp+0x14]
        void *lc = lc_handle_func();                       // 0x008C6F3C
        word0 = *reinterpret_cast<std::uint32_t *>(static_cast<char *>(lc) + 8);
        word1 = static_cast<std::uint32_t>(lc_codepage_func()); // 0x008C6F36
    } else {
        word0 = arg3[0];                                  // [eax]
        word1 = arg3[1];                                  // [eax+4]
    }
    if (word0 == 0) {                                     // esi == 0
        if (static_cast<unsigned>(wc) <= 0xFFu) {          // cmp ax, 0xFF; ja
            *dst = static_cast<char>(wc);                  // [ecx] = al
            return 1;                                     // inc eax
        }
        // falls through to the error path
    } else {
        std::uint32_t state = 0;                           // the arg slot is cleared
        int n = mb_cur_max_l_func(crt_getlocaleforcp(static_cast<int>(word1)),
                                  0, &state);             // 0x008B3689, 0x008C6F5A
        int converted = g_mbstring_convert(static_cast<int>(word1), 0, &wc, dst, n); // [0x9431F0]
        if (converted != 0 && state == 0)
            return converted;
        // falls through to the error path
    }
    *errno_thunk() = 0x2A;                                 // 0x008C6B58: errno = EILSEQ
    return -1;                                            // or eax, -1
}
// ---------------------------------------------------------------------------
// Vtable family 0x00944A9C - the same four slots as 0x00944A78, rebuilt with
// the CRT strlen thunk and the mb_cur_max function instead of the pointer.
// ---------------------------------------------------------------------------
// codecvt<wchar_t, char, mbstate_t>::do_in - family 0x00944A9C, slot 4.
// Same shape as codecvt_do_in_A, with the CRT strlen thunk in the null-wchar
// path.
// @lift 008B60B2
// @this ecx
// @branches 8
// @indirect 0
int codecvt_do_in_B(codecvt_facet *self, mbstate_words *state,
                    const char *from, const char *from_end, const char **from_next,
                    wchar_t *to, wchar_t *to_end, wchar_t **to_next)
{
    *from_next = from;                                    // [ebp+0x14] = [ebp+0xC]
    *to_next = to;                                        // [ebp+0x20] = [ebp+0x18]
    int result = (*from_next != from_end);                 // [ebp+0x14] reused: 1 = partial
    while (*from_next != from_end) {
        if (*to_next == to_end)                            // [ebp+0x1C]
            return result;
        std::size_t n = reinterpret_cast<std::size_t>(
            crt_mbrtowc(*to_next, *from_next,
                        static_cast<std::size_t>(from_end - *from_next), // 0x008B3777
                        state,
                        static_cast<char *>(static_cast<void *>(self)) + 8));
        if (n == static_cast<std::size_t>(-2)) {           // incomplete character
            *from_next = from_end;
            return result;
        }
        if (n == static_cast<std::size_t>(-1))             // invalid character
            return 2;
        if (n == 0)
            n = thunk_strlen(*from_next) + 1;              // 0x008C6E4A
        if (n == static_cast<std::size_t>(-3))             // LIKELY a "no char" code
            n = 0;
        *from_next += n;
        *to_next += 1;
        result = 0;
    }
    return result;
}
// codecvt<wchar_t, char, mbstate_t>::do_out - family 0x00944A9C, slot 5.
// Same shape as codecvt_do_out_A with mb_cur_max_func.  The cookie check
// (__security_check_cookie(...), 0x008C68A1) is scaffolding.
// @lift 008B6148
// @this ecx
// @branches 7
// @indirect 0
int codecvt_do_out_B(codecvt_facet *self, mbstate_words *state,
                     const wchar_t *from, const wchar_t *from_end,
                     const wchar_t **from_next,
                     char *to, char *to_end, char **to_next)
{
    char buf[8];                                          // [ebp-0xC]
    *from_next = from;                                    // [esi] = [ebp+0xC]
    *to_next = to;                                        // [edi] = [ebp+0x18]
    int result = (*from_next != from_end);                 // [ebp-0x14]: 1 = partial
    while (*from_next != from_end) {
        if (*to_next == to_end)                            // [ebp+0x1C]
            return result;
        int space = mb_cur_max_func();                     // 0x008C6B5E
        char *out = *to_next;
        std::uint32_t savedState = reinterpret_cast<std::uint32_t *>(state)[0]; // [ebp-0x1C]
        int n;
        if (space > static_cast<int>(to_end - out)) {
            n = mb_convert_wc_008B35AA(buf, static_cast<std::uint16_t>(**from_next), // 0x008B35AA
                                       state,
                                       reinterpret_cast<std::uint32_t *>(
                                           static_cast<char *>(static_cast<void *>(self)) + 8));
            if (n < 0)
                return 2;
            if (static_cast<int>(to_end - *to_next) < n) { // jl
                reinterpret_cast<std::uint32_t *>(state)[0] = savedState;
                return result;
            }
            memcpy_wide(*to_next, buf, static_cast<std::size_t>(n)); // 0x008C6E50
            *from_next += 1;
            *to_next += n;
        } else {
            n = mb_convert_wc_008B35AA(out, static_cast<std::uint16_t>(**from_next), // 0x008B35AA
                                       state,
                                       reinterpret_cast<std::uint32_t *>(
                                           static_cast<char *>(static_cast<void *>(self)) + 8));
            if (n < 0)
                return 2;
            *from_next += 1;
            *to_next += n;
        }
        result = 0;                                       // [ebp-0x14] = 0
    }
    return result;
    // cookie check __security_check_cookie(...) is scaffolding.
}
// codecvt<wchar_t, char, mbstate_t>::do_unshift - family 0x00944A9C, slot 6.
// Same shape as codecvt_do_unshift_A; the state word is restored only on the
// "does not fit" path.  The cookie check (__security_check_cookie(...),
// 0x008C68A1) is scaffolding.
// @lift 008B6247
// @this ecx
// @branches 3
// @indirect 0
int codecvt_do_unshift_B(codecvt_facet *self, mbstate_words *state,
                        char *to, char *to_end, char **to_next)
{
    char buf[8];                                          // [ebp-0xC]
    int result = 0;                                       // [ebp-0x10]
    *to_next = to;                                        // [esi] = [ebp+0xC]
    std::uint32_t savedState = reinterpret_cast<std::uint32_t *>(state)[0]; // [ebp-0x14]
    int n = mb_convert_wc_008B35AA(buf, 0, state,               // 0x008B35AA
                                  reinterpret_cast<std::uint32_t *>(
                                      static_cast<char *>(static_cast<void *>(self)) + 8));
    if (n <= 0) {
        result = 2;
    } else {
        std::size_t count = static_cast<std::size_t>(n - 1);
        char *out = *to_next;
        if (static_cast<std::size_t>(to_end - out) < count) { // jl
            reinterpret_cast<std::uint32_t *>(state)[0] = savedState;
            result = 1;
        } else if (count > 0) {
            memcpy_wide(out, buf, count);                  // 0x008C6E50
            *to_next += count;
        }
    }
    return result;
    // cookie check __security_check_cookie(...) is scaffolding.
}
// codecvt<wchar_t, char, mbstate_t>::do_length - family 0x00944A9C, slot 7.
// Same shape as codecvt_length_A with the CRT strlen thunk.
// @lift 008B62D6
// @this ecx
// @branches 8
// @indirect 0
int codecvt_length_B(codecvt_facet *self, mbstate_words *state,
                     const char *first1, const char *last1, int max)
{
    mbstate_words local;                                  // [ebp-8]
    local.word0 = reinterpret_cast<std::uint32_t *>(state)[0]; // only one word copied
    std::uint32_t count = 0;                               // ebx
    std::uint32_t limit = static_cast<std::uint32_t>(max);
    if (limit == 0)
        return 0;
    for (;;) {
        if (first1 == last1)                               // [ebp+0x10]
            return static_cast<int>(count);
        wchar_t wc;                                       // scratch in the [ebp+8] slot
        std::size_t n = reinterpret_cast<std::size_t>(
            crt_mbrtowc(&wc, first1,
                        static_cast<std::size_t>(last1 - first1), // 0x008B3777
                        &local,
                        static_cast<char *>(static_cast<void *>(self)) + 8));
        if (n == static_cast<std::size_t>(-2) || n == static_cast<std::size_t>(-1))
            return static_cast<int>(count);
        if (n == 0)
            n = thunk_strlen(first1) + 1;                  // 0x008C6E4A
        if (n == static_cast<std::size_t>(-3))
            n = 0;
        ++count;
        first1 += n;
        if (count >= limit)
            return static_cast<int>(count);
    }
}
// Family 0x00944A9C slot that only returns false.  The partition name
// dtor_delete is not supported by the body: it frees nothing.
// @lift 008B6347
// @this ecx
// @branches 0
// @indirect 0
bool codecvt_returns_false_B(codecvt_facet *self)
{
    (void)self;
    return false;                                         // xor al, al
}
// Family 0x00944A9C slot 2 that only returns 5 (see codecvt_returns_5_A).
// @lift 008B634A
// @this ecx
// @branches 0
// @indirect 0
int codecvt_returns_5_B(codecvt_facet *self)
{
    (void)self;
    return 5;                                             // push 5; pop eax
}
// Facet factory for family 0x00944A9C - same skeleton as codecvt_make_A, with
// _Lockit and no SEH frame.  The value left in eax by the lock release is not
// modeled, so the return value is not established (the A twin returns 2).
// @lift 008B6F69
// @this -
// @branches 5
// @indirect 0
int codecvt_make_B(codecvt_facet **pptr, const void *loc)
{
    lockit_init(0x28);                                    // 0x008C6E5C
    codecvt_facet *obj = nullptr;                          // [ebp-0x10]
    bool constructed = false;                             // [ebp-0x10] byte flag
    char tmp[0x34];                                       // [ebp-0x34] locale temporary
    if (pptr != nullptr && *pptr == nullptr) {             // [ebp+8]
        obj = static_cast<codecvt_facet *>(operator_new(0x10)); // 0x00830CA0
        if (obj != nullptr) {
            void *locimp = *static_cast<void *const *>(loc);
            void *facet = *reinterpret_cast<void **>(static_cast<char *>(locimp) + 0x18);
            if (facet == nullptr)
                facet = static_cast<char *>(locimp) + 0x1C;
            locale_tmp_ctor(tmp, facet);                   // 0x00429990
            constructed = true;
            obj->refs = 0;                                 // +0x04
            obj->vptr = reinterpret_cast<void *>(0x00944A9C); // +0x00
            std::uint64_t handle = crt_getcoll(tmp);        // 0x008B3631
            obj->handle08 = static_cast<std::uint32_t>(handle);        // +0x08
            obj->handle0C = static_cast<std::uint32_t>(handle >> 32);  // +0x0C
        }
        *pptr = obj;
        if (constructed)
            locale_tmp_dtor(tmp);                          // 0x00429A60
    }
    lockit_done();                                       // 0x008C6EFB
    return 0;                                             // not established
}
    }
}
