#include "num_get_io2.h"
namespace mkdx {
    namespace stdx {
// num_get<char>::do_get for unsigned short (vtable 0x009448FC): reads the
// field with _Getifld, converts it with __Stoulx, then checks the range
// (0..0xFFFF) and the '-' sign before storing the 16-bit result.  The state
// word gets bit 0 when the iterator reached the end and bit 1 on a conversion
// failure.  The returned iterator pair is written through outIter.
// The SEH frame is scaffolding; only the prolog / cookie calls remain.
// @lift 008B4D9F
// @branches 6
// @indirect 0
void num_get_char_ushort_get(void *self, int *outIter,
                             int &firstA, int &firstB, int &lastA, int &lastB,
                             void *localeWord, int *err,
                             unsigned short *valOut)
{
    __EH_prolog3_GS(0x38, reinterpret_cast<void *>(0x008F22A1)); // SEH prolog
    (void)lastB;                        // never read by the lift

    char digits[8] = {};               // [ebp-0x30]  sign + digit buffer
    char *end = nullptr;               // [ebp-0x38]
    char *parseEnd = nullptr;          // [ebp-0x44]
    int *iterOut = outIter;             // [ebp-0x40]
    void *localeTmp = nullptr;          // [ebp-0x3C]
    int facet = 0;                     // [ebp-0x34]  this, then the digits start

    helper_num_get_00429700(localeWord, &localeTmp); // 0x00429700
    int localeField = *reinterpret_cast<int *>(static_cast<char *>(localeWord) + 0x14);
    facet = _Getifld(self, digits, &firstA, &lastA, localeField,
                     &localeTmp, &localeTmp);         // 0x008B434B
    helper_num_get_0042A0D0(&localeTmp);              // 0x0042A0D0

    const int length = facet;
    char *p = (digits[0] == '-') ? digits + 1 : digits;
    const unsigned long value =
        __Stoulx(p, &parseEnd, length, &end);         // 0x008B5D5F

    if (num_get__helper_00835760(&firstA, &lastA))    // 0x00835760
        *err |= 1;
    if (parseEnd == p || end != nullptr || value > 0xFFFFu) {
        *err |= 2;
    } else {
        int v = static_cast<int>(value);
        if (digits[0] == '-')
            v = -v;
        *valOut = static_cast<unsigned short>(v);
    }
    iterOut[0] = firstA;
    iterOut[1] = firstB;
    __security_check_cookie_report(nullptr);          // 0x008C6F0F
}
// num_get<char>::do_get for unsigned long: same shape as 0x008B4D9F with a
// 32-bit range check (not -1) and a 32-bit store.
// @lift 008B4E6E
// @branches 6
// @indirect 0
void num_get_char_ulong_get(void *self, int *outIter,
                            int &firstA, int &firstB, int &lastA, int &lastB,
                            void *localeWord, int *err,
                            unsigned long *valOut)
{
    __EH_prolog3_GS(0x38, reinterpret_cast<void *>(0x008F22A1)); // SEH prolog
    (void)lastB;                        // never read by the lift

    char digits[8] = {};               // [ebp-0x30]
    char *end = nullptr;               // [ebp-0x38]
    char *parseEnd = nullptr;          // [ebp-0x44]
    int *iterOut = outIter;             // [ebp-0x40]
    void *localeTmp = nullptr;          // [ebp-0x3C]

    helper_num_get_00429700(localeWord, &localeTmp); // 0x00429700
    int localeField = *reinterpret_cast<int *>(static_cast<char *>(localeWord) + 0x14);
    int facet = _Getifld(self, digits, &firstA, &lastA, localeField,
                         &localeTmp, &localeTmp);     // 0x008B434B
    helper_num_get_0042A0D0(&localeTmp);              // 0x0042A0D0

    char *p = (digits[0] == '-') ? digits + 1 : digits;
    const unsigned long value =
        __Stoulx(p, &parseEnd, facet, &end);          // 0x008B5D5F

    if (num_get__helper_00835760(&firstA, &lastA))    // 0x00835760
        *err |= 1;
    if (parseEnd == p || end != nullptr || value > 0xFFFFFFFFu) {
        *err |= 2;
    } else {
        if (digits[0] == '-')
            *valOut = static_cast<unsigned long>(-static_cast<long>(value));
        else
            *valOut = value;
    }
    iterOut[0] = firstA;
    iterOut[1] = firstB;
    __security_check_cookie_report(nullptr);          // 0x008C6F0F
}
// num_get<char>::do_get for long: converts with 0x008B3AA6 (the strtol-shaped
// helper) after _Getifld.  Unlike the unsigned overloads there is no range
// test, only "no conversion" (parseEnd == digits) and "overflow" flags.
// The lift pushes three arguments to 0x008B3AA6; that function also reads a
// fourth dword (grouping) from the caller's stack, which is not established
// here - nullptr stands for it.
// @lift 008B4F39
// @branches 3
// @indirect 0
void num_get_char_long_get(void *self, int *outIter,
                           int &firstA, int &firstB, int &lastA, int &lastB,
                           void *localeWord, int *err,
                           long *valOut)
{
    __EH_prolog3_GS(0x38, reinterpret_cast<void *>(0x008F22CE)); // SEH prolog
    (void)lastB;

    char digits[8] = {};               // [ebp-0x30]
    int overflow = 0;                  // [ebp-0x34]
    char *parseEnd = nullptr;          // [ebp-0x40]
    int *iterOut = outIter;             // [ebp-0x3C]
    void *localeTmp = nullptr;          // [ebp-0x38]

    helper_num_get_00429700(localeWord, &localeTmp); // 0x00429700
    int localeField = *reinterpret_cast<int *>(static_cast<char *>(localeWord) + 0x14);
    int base = _Getifld(self, digits, &firstA, &lastA, localeField,
                        &localeTmp, &overflow);       // 0x008B434B
    const long value = helper_num_get_008B3AA6(digits, &parseEnd, base); // 0x008B3AA6
    helper_num_get_0042A0D0(&localeTmp);              // 0x0042A0D0

    if (num_get__helper_00835760(&firstA, &lastA))    // 0x00835760
        *err |= 1;
    if (parseEnd == digits || overflow != 0) {
        *err |= 2;
    } else {
        *valOut = value;
    }
    iterOut[0] = firstA;
    iterOut[1] = firstB;
    __security_check_cookie_report(nullptr);          // 0x008C6F0F
}
// Same do_get template as 0x008B4D9F but converting with __Stoulx and storing
// a 32-bit value; failure is "no conversion" or the overflow word at [ebp-0x34].
// @lift 008B4FE7
// @branches 3
// @indirect 0
void num_get_char_ulong_get_b(void *self, int *outIter,
                              int &firstA, int &firstB, int &lastA, int &lastB,
                              void *localeWord, int *err,
                              unsigned long *valOut)
{
    __EH_prolog3_GS(0x38, reinterpret_cast<void *>(0x008F22CE)); // SEH prolog
    (void)lastB;

    char digits[8] = {};               // [ebp-0x30]
    int overflow = 0;                  // [ebp-0x34]
    char *parseEnd = nullptr;          // [ebp-0x40]
    int *iterOut = outIter;             // [ebp-0x3C]
    void *localeTmp = nullptr;          // [ebp-0x38]

    helper_num_get_00429700(localeWord, &localeTmp); // 0x00429700
    int localeField = *reinterpret_cast<int *>(static_cast<char *>(localeWord) + 0x14);
    int base = _Getifld(self, digits, &firstA, &lastA, localeField,
                        &localeTmp, &overflow);       // 0x008B434B
    const unsigned long value =
        __Stoulx(digits, &parseEnd, base, &overflow); // 0x008B5D5F
    helper_num_get_0042A0D0(&localeTmp);              // 0x0042A0D0

    if (num_get__helper_00835760(&firstA, &lastA))    // 0x00835760
        *err |= 1;
    if (parseEnd == digits || overflow != 0) {
        *err |= 2;
    } else {
        *valOut = value;
    }
    iterOut[0] = firstA;
    iterOut[1] = firstB;
    __security_check_cookie_report(nullptr);          // 0x008C6F0F
}
// num_get<char>::do_get for long long: converts with 0x008C614F (the
// strtoll-shaped CRT helper) and stores the 64-bit result through the output
// pair.  Same template as the other overloads.
// @lift 008B5095
// @branches 3
// @indirect 0
void num_get_char_llong_get(void *self, int *outIter,
                            int &firstA, int &firstB, int &lastA, int &lastB,
                            void *localeWord, int *err,
                            long long *valOut)
{
    __EH_prolog3_GS(0x3C, reinterpret_cast<void *>(0x008F21FA)); // SEH prolog
    (void)lastB;

    char digits[8] = {};               // [ebp-0x30]
    int overflow = 0;                  // [ebp-0x34]
    char *parseEnd = nullptr;          // [ebp-0x40]
    int *iterOut = outIter;             // [ebp-0x3C]
    void *localeTmp = nullptr;          // [ebp-0x38]

    helper_num_get_00429700(localeWord, &localeTmp); // 0x00429700
    int localeField = *reinterpret_cast<int *>(static_cast<char *>(localeWord) + 0x14);
    int base = _Getifld(self, digits, &firstA, &lastA, localeField,
                        &localeTmp, &overflow);       // 0x008B434B
    const long long value =
        crt_stollx_008C614F(digits, &parseEnd, base);  // 0x008C614F
    helper_num_get_0042A0D0(&localeTmp);              // 0x0042A0D0

    if (num_get__helper_00835760(&firstA, &lastA))    // 0x00835760
        *err |= 1;
    if (parseEnd == digits || overflow != 0) {
        *err |= 2;
    } else {
        *valOut = value;
    }
    iterOut[0] = firstA;
    iterOut[1] = firstB;
    __security_check_cookie_report(nullptr);          // 0x008C6F0F
}
// num_get<char>::do_get for unsigned long long: same as 0x008B5095 with
// 0x008C6212 (__Stoullx).
// @lift 008B514C
// @branches 3
// @indirect 0
void num_get_char_ullong_get(void *self, int *outIter,
                             int &firstA, int &firstB, int &lastA, int &lastB,
                             void *localeWord, int *err,
                             unsigned long long *valOut)
{
    __EH_prolog3_GS(0x3C, reinterpret_cast<void *>(0x008F21FA)); // SEH prolog
    (void)lastB;

    char digits[8] = {};               // [ebp-0x30]
    int overflow = 0;                  // [ebp-0x34]
    char *parseEnd = nullptr;          // [ebp-0x40]
    int *iterOut = outIter;             // [ebp-0x3C]
    void *localeTmp = nullptr;          // [ebp-0x38]

    helper_num_get_00429700(localeWord, &localeTmp); // 0x00429700
    int localeField = *reinterpret_cast<int *>(static_cast<char *>(localeWord) + 0x14);
    int base = _Getifld(self, digits, &firstA, &lastA, localeField,
                        &localeTmp, &overflow);       // 0x008B434B
    const unsigned long long value =
        __Stoullx(digits, &parseEnd, base);            // 0x008C6212
    helper_num_get_0042A0D0(&localeTmp);              // 0x0042A0D0

    if (num_get__helper_00835760(&firstA, &lastA))    // 0x00835760
        *err |= 1;
    if (parseEnd == digits || overflow != 0) {
        *err |= 2;
    } else {
        *valOut = value;
    }
    iterOut[0] = firstA;
    iterOut[1] = firstB;
    __security_check_cookie_report(nullptr);          // 0x008C6F0F
}
// num_get<char>::do_get for void*: reads the field with basefield forced to
// 0x800 (hex) and stores the single converted dword through the output slot.
// @lift 008B5203
// @branches 3
// @indirect 0
void num_get_char_ptr_get(void *self, int *outIter,
                          int &firstA, int &firstB, int &lastA, int &lastB,
                          void *localeWord, int *err, void **valOut)
{
    __EH_prolog3_GS(0x38, reinterpret_cast<void *>(0x008F2227)); // SEH prolog
    (void)lastB;

    char digits[8] = {};               // [ebp-0x30]
    int overflow = 0;                  // [ebp-0x3C]
    char *parseEnd = nullptr;          // [ebp-0x44]
    int *iterOut = outIter;             // [ebp-0x34]
    void *localeTmp = nullptr;          // [ebp-0x40]

    helper_num_get_00429700(localeWord, &localeTmp); // 0x00429700
    int base = _Getifld(self, digits, &firstA, &lastA,
                        reinterpret_cast<std::intptr_t>(localeTmp),
                        &localeTmp, &overflow);       // 0x008B434B
    const unsigned long value =
        __Stoulx(digits, &parseEnd, base, reinterpret_cast<char **>(&overflow)); // 0x008B5D5F
    helper_num_get_0042A0D0(&localeTmp);              // 0x0042A0D0

    if (num_get__helper_00835760(&firstA, &lastA))    // 0x00835760
        *err |= 1;
    if (parseEnd == digits || overflow != 0) {
        *err |= 2;
    } else {
        *valOut = reinterpret_cast<void *>(value);
    }
    iterOut[0] = firstA;
    iterOut[1] = firstB;
    __security_check_cookie_report(nullptr);          // 0x008C6F0F
}
    }
}
