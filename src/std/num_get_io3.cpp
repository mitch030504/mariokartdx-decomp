#include "num_get_io3.h"
namespace mkdx {
    namespace stdx {
namespace {

inline char *sso_data(string_sso &s)
{
    return (s.capacity < 0x10) ? s.buf : *reinterpret_cast<char **>(s.buf);
}

// istreambuf_iterator facsimile: +4 is the "buffer available" byte, +5 the
// current character (0x00835550 loads the next buffer, 0x00835500 advances).
inline char it_avail(void *it)
{
    return *reinterpret_cast<char *>(static_cast<char *>(it) + 4);
}

inline char it_char(void *it)
{
    return *reinterpret_cast<char *>(static_cast<char *>(it) + 5);
}

// Wide istreambuf_iterator: 16-bit character at +6 (the wchar/ushort engines).
inline std::uint16_t *it_avail16(void *it)
{
    return reinterpret_cast<std::uint16_t *>(static_cast<char *>(it) + 4);
}

inline std::uint16_t *it_char16(void *it)
{
    return reinterpret_cast<std::uint16_t *>(static_cast<char *>(it) + 6);
}

} // namespace
// x87 float wrapper: converts the float argument to double, calls the CRT
// ldexp thunk with the int exponent, then rounds the result back to float
// (float->double->float round trip exactly as in the lift).
// @lift 008B3D49
// @branches 0
// @indirect 0
float helper_num_get_008B3D49(float value, int exponent)
{
    value = static_cast<float>(
        thunk_ldexp_008C6FA8(static_cast<double>(value), exponent)); // 0x008C6FA8
    return value;
}
// Releases the ref-counted locale representation stored at [localeRef]:
// decrements the use count at +4 and, when it reaches zero, runs the virtual
// deleting destructor (slot 0) of the representation.  0x008B2F71 /
// 0x008B2F99 are LIKELY the locale use-count enter/leave pairs.
// @lift 0042A0D0
// @branches 4
// @indirect 1
void helper_num_get_0042A0D0(void *localeRef)
{
    void *impl = *reinterpret_cast<void **>(localeRef);
    if (!impl)
        return;

    void *local = nullptr;                          // [ebp-4]
    sub_8B2F71(&local, 0);                           // 0x008B2F71
    std::uint32_t &refs =
        *reinterpret_cast<std::uint32_t *>(static_cast<char *>(impl) + 4);
    if (refs != 0 && refs < 0xFFFFFFFFu)
        --refs;
    void *last = (refs == 0) ? impl : nullptr;
    sub_8B2F99(&local, last);                        // 0x008B2F99
    if (last) {
        void **vptr = *reinterpret_cast<void ***>(last);
        typedef void (*destroy_fn)(void *, int);
        reinterpret_cast<destroy_fn>(vptr[0])(last, 1); // deleting dtor
    }
}
// Validates `index` and writes a 0 wide character at [index] of the
// string-shaped buffer, recording the index at +0x10.  -1 is rejected through
// 0x008B2BC6 (LIKELY a throwing length_error; the lift falls through, kept).
// @lift 008B9EEC
// @this esi
// @class num_get_char_buffer
// @branches 3
// @indirect 0
num_get_char_buffer *helper_num_get_008B9EEC(num_get_char_buffer *self,
                                            std::int32_t index, std::int32_t value)
{
    if (index == -1)
        length_error__vtable_init_008B2BC6(reinterpret_cast<void *>(0x0099C880)); // 0x008B2BC6

    if (stl_string_runtime_0040FF00(index, 0) != 0) {  // 0x0040FF00
        mem_fill_0074DDA0(self, 0, index, value);      // 0x0074DDA0
        const bool inlineBuffer = self->field_14 < 8;
        self->field_10 = index;
        std::uint16_t *data = inlineBuffer
            ? reinterpret_cast<std::uint16_t *>(self)
            : *reinterpret_cast<std::uint16_t **>(self);
        data[index] = 0;
    }
    return self;
}
// Same shape as 0x008B9EEC for the wide-string instantiation: the range test
// is 0x008B8FB4 and the fill 0x008B6C87.
// @lift 008BAF1A
// @this esi
// @class num_get_char_buffer
// @branches 3
// @indirect 0
num_get_char_buffer *helper_num_get_008BAF1A(num_get_char_buffer *self,
                                            std::int32_t index, std::int32_t value)
{
    if (index == -1)
        length_error__vtable_init_008B2BC6(reinterpret_cast<void *>(0x0099C880)); // 0x008B2BC6

    if (wstring_grow(index, 0) != 0) {                 // 0x008B8FB4
        alias_of_mem_fill_006001B0_008B6C87(self, 0, index, value); // 0x008B6C87
        const bool inlineBuffer = self->field_14 < 8;
        self->field_10 = index;
        std::uint16_t *data = inlineBuffer
            ? reinterpret_cast<std::uint16_t *>(self)
            : *reinterpret_cast<std::uint16_t **>(self);
        data[index] = 0;
    }
    return self;
}
// Mid-function entry of the char _Getifld grouping parser (no prologue/ret in
// the lift).  Walks the grouping spec against the digit buffer; a mismatch or
// an out-of-range digit marks `foundFlag`.  `grouping` is the caller's SSO
// string at [ebp-0x2C], `guard` the destructor guard at [ebp-4]; `count` is
// ebx, `groupingSpec` the edx cursor and `cleanupCount` edi.  Tail-jumps into
// 0x008B55EB after clearing the string.
// @lift 008B5507
// @branches 9
// @indirect 0
void helper_num_get_008B5507(string_sso &grouping, char &foundFlag, char &guard,
                             int count, const char *groupingSpec, int cleanupCount)
{
    for (;;) {
        if (count == 0)
            break;
        const signed char cur = *groupingSpec;
        if (cur == 0x7F)                            // CHAR_MAX ends the spec
            break;
        --count;
        if (count != 0) {
            if (cur != sso_data(grouping)[count]) {
                foundFlag = 1;
                break;
            }
        } else if (cur < sso_data(grouping)[0]) {
            foundFlag = 1;
            break;
        }
        if (static_cast<signed char>(groupingSpec[1]) > 0)
            ++groupingSpec;
    }
    guard = 1;
    std_string_assign_n(&grouping, static_cast<std::uint32_t>(cleanupCount), 0); // 0x00404A90
    helper_num_get_008B55EB();                      // tail jmp 0x008B55EB
}
// Same fragment as 0x008B5507 in the num_get<wchar_t> family: the tail target
// is 0x008BC7BF and the string is cleared with length 1.
// @lift 008BC6C3
// @branches 9
// @indirect 0
void helper_num_get_008BC6C3(string_sso &grouping, char &foundFlag, char &guard,
                             int count, const char *groupingSpec)
{
    for (;;) {
        if (count == 0)
            break;
        const signed char cur = *groupingSpec;
        if (cur == 0x7F)
            break;
        --count;
        if (count != 0) {
            if (cur != sso_data(grouping)[count]) {
                foundFlag = 1;
                break;
            }
        } else if (cur < sso_data(grouping)[0]) {
            foundFlag = 1;
            break;
        }
        if (static_cast<signed char>(groupingSpec[1]) > 0)
            ++groupingSpec;
    }
    guard = 1;
    std_string_assign_n(&grouping, 1, 0);           // 0x00404A90
    helper_num_get_008BC7BF();                      // tail jmp 0x008BC7BF
}
// Third copy of the fragment, in the second num_get<wchar_t> instantiation:
// tail target 0x008BD69A.
// @lift 008BD59E
// @branches 9
// @indirect 0
void helper_num_get_008BD59E(string_sso &grouping, char &foundFlag, char &guard,
                             int count, const char *groupingSpec)
{
    for (;;) {
        if (count == 0)
            break;
        const signed char cur = *groupingSpec;
        if (cur == 0x7F)
            break;
        --count;
        if (count != 0) {
            if (cur != sso_data(grouping)[count]) {
                foundFlag = 1;
                break;
            }
        } else if (cur < sso_data(grouping)[0]) {
            foundFlag = 1;
            break;
        }
        if (static_cast<signed char>(groupingSpec[1]) > 0)
            ++groupingSpec;
    }
    guard = 1;
    std_string_assign_n(&grouping, 1, 0);           // 0x00404A90
    helper_num_get_008BD69A();                      // tail jmp 0x008BD69A
}
// @lift 008BEED7
// @branches 3
// @indirect 0
void num_get_wchar_long_get(void *self, int *outIter, int &firstA, int &firstB,
                            int &lastA, [[maybe_unused]] int &lastB,
                            void *localeWord, int *err, long *valOut)
{
    __EH_prolog3_GS(0x38, reinterpret_cast<void *>(0x008F22CE)); // SEH prolog

    void *localeCopy = nullptr;                        // [ebp-0x38]
    int word34 = 0;                                    // [ebp-0x34]
    int start = reinterpret_cast<int>(self);             // [ebp-0x44]
    int *savedOut = outIter;                            // [ebp-0x3C]
    char *end = nullptr;                               // [ebp-0x40]
    char digits[0x30] = {};                             // [ebp-0x30]

    helper_num_get_00429700(localeWord, &localeCopy);   // 0x00429700
    void *facet = *reinterpret_cast<void **>(static_cast<char *>(localeWord) + 0x14);

    int base = msg_0123456789abcdefabcdef_008BCF49(
        reinterpret_cast<void *>(start), digits, &firstA, &lastA, facet,
        localeCopy, &word34);                          // 0x008BCF49
    long value = helper_num_get_008B3AA6(digits, &end, base); // 0x008B3AA6
    helper_num_get_0042A0D0(&localeCopy);               // 0x0042A0D0

    if (std_istreambuf_iterator_equal(&firstA, &lastA)) // 0x008B6EC6
        *err |= 1;
    if (end == digits || word34 != 0) {
        *err |= 2;
    } else {
        *valOut = value;
    }
    savedOut[0] = firstA;
    savedOut[1] = firstB;
    __security_check_cookie_report(); // 0x008C6F0F
}
// @lift 008BEF85
// @branches 3
// @indirect 0
void num_get_wchar_ulong_get(void *self, int *outIter, int &firstA, int &firstB,
                             int &lastA, [[maybe_unused]] int &lastB,
                             void *localeWord, int *err, unsigned long *valOut)
{
    __EH_prolog3_GS(0x38, reinterpret_cast<void *>(0x008F22CE)); // SEH prolog

    void *localeCopy = nullptr;                        // [ebp-0x38]
    int word34 = 0;                                    // [ebp-0x34]
    int start = reinterpret_cast<int>(self);             // [ebp-0x44]
    int *savedOut = outIter;                            // [ebp-0x3C]
    char *end = nullptr;                               // [ebp-0x40]
    char digits[0x30] = {};                             // [ebp-0x30]

    helper_num_get_00429700(localeWord, &localeCopy);   // 0x00429700
    void *facet = *reinterpret_cast<void **>(static_cast<char *>(localeWord) + 0x14);

    int base = msg_0123456789abcdefabcdef_008BCF49(
        reinterpret_cast<void *>(start), digits, &firstA, &lastA, facet,
        localeCopy, &word34);                          // 0x008BCF49
    unsigned long value = __Stoulx(digits, &end, base); // 0x008B5D5F
    helper_num_get_0042A0D0(&localeCopy);               // 0x0042A0D0

    if (std_istreambuf_iterator_equal(&firstA, &lastA)) // 0x008B6EC6
        *err |= 1;
    if (end == digits || word34 != 0) {
        *err |= 2;
    } else {
        *valOut = value;
    }
    savedOut[0] = firstA;
    savedOut[1] = firstB;
    __security_check_cookie_report(); // 0x008C6F0F
}
// @lift 008BF3E5
// @branches 3
// @indirect 0
void num_get_wchar_ptr_get(void *self, int *outIter, int &firstA, int &firstB,
                           int &lastA, [[maybe_unused]] int &lastB,
                           void *localeWord, int *err, int *valOut)
{
    __EH_prolog3_GS(0x38, reinterpret_cast<void *>(0x008F2227)); // SEH prolog

    int *savedOut = outIter;                            // [ebp+8]
    void *localeCopy = nullptr;                        // [ebp-0x40]
    int base = reinterpret_cast<int>(self);             // [ebp-0x34]
    int word3C = 0;                                    // [ebp-0x3C]
    char *end = nullptr;                               // [ebp-0x44]
    int value = 0;                                     // [ebp-0x38]
    char digits[0x30] = {};                             // [ebp-0x30]

    helper_num_get_00429700(localeWord, &localeCopy);   // 0x00429700
    base = msg_0123456789abcdefabcdef_008BCF49(
        reinterpret_cast<void *>(base), digits, &firstA, &lastA,
        reinterpret_cast<void *>(0x800), localeCopy, &base); // 0x008BCF49
    helper_num_get_0042A0D0(&localeCopy);               // 0x0042A0D0
    value = static_cast<int>(__Stoulx(digits, &end, base, &word3C)); // 0x008B5D5F
    base = 0;                                          // [ebp-0x34] cleared after use
    if (std_istreambuf_iterator_equal(&firstA, &lastA)) // 0x008B6EC6
        *err |= 1;
    if (end == digits || word3C != 0) {
        *err |= 2;
    } else {
        *valOut = value;
    }
    savedOut[0] = firstA;
    savedOut[1] = firstB;
    __security_check_cookie_report(); // 0x008C6F0F
}
// ---------------------------------------------------------------------------
// num_get do_get family, 32-bit signed/unsigned integer instantiations
// (vtable 0x00944B3C for char, 0x00944C0C for the wide one).  Same shape as
// the block above; the converter differs per row and 0x008BC06E /
// 0x008BCF49 are the char / wide field readers.
// ---------------------------------------------------------------------------
// @lift 008BE1F2
// @branches 3
// @indirect 0
void num_get_char_long_get(void *self, int *outIter, int &firstA, int &firstB,
                           int &lastA, [[maybe_unused]] int &lastB,
                           void *localeWord, int *err, long *valOut)
{
    __EH_prolog3_GS(0x38, reinterpret_cast<void *>(0x008F22CE)); // SEH prolog

    void *localeCopy = nullptr;                        // [ebp-0x38]
    int word34 = 0;                                    // [ebp-0x34]
    int start = reinterpret_cast<int>(self);             // [ebp-0x44]
    int *savedOut = outIter;                            // [ebp-0x3C]
    char *end = nullptr;                               // [ebp-0x40]
    char digits[0x30] = {};                             // [ebp-0x30]

    helper_num_get_00429700(localeWord, &localeCopy);   // 0x00429700
    void *facet = *reinterpret_cast<void **>(static_cast<char *>(localeWord) + 0x14);

    int base = msg_0123456789abcdefabcdef_008BC06E(
        reinterpret_cast<void *>(start), digits, &firstA, &lastA, facet,
        localeCopy, &word34);                          // 0x008BC06E
    long value = helper_num_get_008B3AA6(digits, &end, base); // 0x008B3AA6
    helper_num_get_0042A0D0(&localeCopy);               // 0x0042A0D0

    if (std_istreambuf_iterator_equal(&firstA, &lastA)) // 0x008B6EC6
        *err |= 1;
    if (end == digits || word34 != 0) {
        *err |= 2;
    } else {
        *valOut = value;
    }
    savedOut[0] = firstA;
    savedOut[1] = firstB;
    __security_check_cookie_report(); // 0x008C6F0F
}
// @lift 008BE2A0
// @branches 3
// @indirect 0
void num_get_char_ulong_get(void *self, int *outIter, int &firstA, int &firstB,
                            int &lastA, [[maybe_unused]] int &lastB,
                            void *localeWord, int *err, unsigned long *valOut)
{
    __EH_prolog3_GS(0x38, reinterpret_cast<void *>(0x008F22CE)); // SEH prolog

    void *localeCopy = nullptr;                        // [ebp-0x38]
    int word34 = 0;                                    // [ebp-0x34]
    int start = reinterpret_cast<int>(self);             // [ebp-0x44]
    int *savedOut = outIter;                            // [ebp-0x3C]
    char *end = nullptr;                               // [ebp-0x40]
    char digits[0x30] = {};                             // [ebp-0x30]

    helper_num_get_00429700(localeWord, &localeCopy);   // 0x00429700
    void *facet = *reinterpret_cast<void **>(static_cast<char *>(localeWord) + 0x14);

    int base = msg_0123456789abcdefabcdef_008BC06E(
        reinterpret_cast<void *>(start), digits, &firstA, &lastA, facet,
        localeCopy, &word34);                          // 0x008BC06E
    unsigned long value = __Stoulx(digits, &end, base); // 0x008B5D5F
    helper_num_get_0042A0D0(&localeCopy);               // 0x0042A0D0

    if (std_istreambuf_iterator_equal(&firstA, &lastA)) // 0x008B6EC6
        *err |= 1;
    if (end == digits || word34 != 0) {
        *err |= 2;
    } else {
        *valOut = value;
    }
    savedOut[0] = firstA;
    savedOut[1] = firstB;
    __security_check_cookie_report(); // 0x008C6F0F
}
// @lift 008BE700
// @branches 3
// @indirect 0
void num_get_char_ptr_get(void *self, int *outIter, int &firstA, int &firstB,
                          int &lastA, [[maybe_unused]] int &lastB,
                          void *localeWord, int *err, int *valOut)
{
    __EH_prolog3_GS(0x38, reinterpret_cast<void *>(0x008F2227)); // SEH prolog

    int *savedOut = outIter;                            // [ebp+8]
    void *localeCopy = nullptr;                        // [ebp-0x40]
    int base = reinterpret_cast<int>(self);             // [ebp-0x34]
    int word3C = 0;                                    // [ebp-0x3C]
    char *end = nullptr;                               // [ebp-0x44]
    int value = 0;                                     // [ebp-0x38]
    char digits[0x30] = {};                             // [ebp-0x30]

    helper_num_get_00429700(localeWord, &localeCopy);   // 0x00429700
    base = msg_0123456789abcdefabcdef_008BC06E(
        reinterpret_cast<void *>(base), digits, &firstA, &lastA,
        reinterpret_cast<void *>(0x800), localeCopy, &base); // 0x008BC06E, base 0x800 forced
    helper_num_get_0042A0D0(&localeCopy);               // 0x0042A0D0
    value = static_cast<int>(__Stoulx(digits, &end, base, &word3C)); // 0x008B5D5F
    base = 0;                                          // [ebp-0x34] cleared after use
    if (std_istreambuf_iterator_equal(&firstA, &lastA)) // 0x008B6EC6
        *err |= 1;
    if (end == digits || word3C != 0) {
        *err |= 2;
    } else {
        *valOut = value;
    }
    savedOut[0] = firstA;
    savedOut[1] = firstB;
    __security_check_cookie_report(); // 0x008C6F0F
}
// for the wide instantiations).  One Dinkumware do_get shape: a field reader
// fills the digit text, a converter turns it into the value, 0x008B6EC6
// reports whether the iterator reached the end (iostate bit 1), and bit 2 is
// set when nothing was converted, the converter flagged overflow, or the value
// does not fit the target.  The iterator pair is written back through outIter.
// Stack slots: outIter, firstA, firstB, lastA, lastB, localeWord, err, valOut
// (positional names; first/last roles are LIKELY).  ret 0x20.
// ---------------------------------------------------------------------------
// @lift 008BE058
// @branches 6
// @indirect 0
void num_get_char_short_get(void *self, int *outIter, int &firstA, int &firstB,
                            int &lastA, [[maybe_unused]] int &lastB, void *localeWord, int *err,
                            short *valOut)
{
    __EH_prolog3_GS(0x38, reinterpret_cast<void *>(0x008F22A1)); // SEH prolog

    void *localeCopy = nullptr;                        // [ebp-0x3C]
    helper_num_get_00429700(localeWord, &localeCopy);   // 0x00429700
    void *facet = *reinterpret_cast<void **>(static_cast<char *>(localeWord) + 0x14);

    char digits[0x30] = {};                            // [ebp-0x30] digit text
    int word38 = 0;                                    // [ebp-0x38] tested after the conversion
    int start = reinterpret_cast<int>(self);            // [ebp-0x34] first digit pointer
    int *savedOut = outIter;                            // [ebp-0x40]
    char *end = nullptr;                               // [ebp-0x44]

    int base = msg_0123456789abcdefabcdef_008BC06E(
        reinterpret_cast<void *>(start), digits, &firstA, &lastA, facet,
        localeCopy, &start);                           // 0x008BC06E
    helper_num_get_0042A0D0(&localeCopy);               // 0x0042A0D0

    const char *sign = (digits[0] == '-') ? &digits[1] : &digits[0];
    int value = static_cast<int>(
        __Stoulx(sign, &end, base, &word38));           // 0x008B5D5F

    if (std_istreambuf_iterator_equal(&firstA, &lastA)) // 0x008B6EC6
        *err |= 1;
    if (end == reinterpret_cast<char *>(start)) {
        *err |= 2;
    } else if (word38 != 0) {
        *err |= 2;
    } else if (static_cast<unsigned>(value) > 0xFFFFu) {
        *err |= 2;
    } else {
        if (digits[0] == '-')
            value = -value;
        *valOut = static_cast<short>(value);
    }

    savedOut[0] = firstA;
    savedOut[1] = firstB;
    __security_check_cookie_report(); // 0x008C6F0F, cookie in ecx (scaffolding)
}
// @lift 008BE127
// @branches 6
// @indirect 0
void num_get_char_int_get(void *self, int *outIter, int &firstA, int &firstB,
                          int &lastA, [[maybe_unused]] int &lastB, void *localeWord, int *err,
                          int *valOut)
{
    __EH_prolog3_GS(0x38, reinterpret_cast<void *>(0x008F22A1)); // SEH prolog

    void *localeCopy = nullptr;                        // [ebp-0x3C]
    helper_num_get_00429700(localeWord, &localeCopy);   // 0x00429700
    void *facet = *reinterpret_cast<void **>(static_cast<char *>(localeWord) + 0x14);

    char digits[0x30] = {};                            // [ebp-0x30]
    int word38 = 0;                                    // [ebp-0x38]
    int start = reinterpret_cast<int>(self);            // [ebp-0x34]
    int *savedOut = outIter;                            // [ebp-0x40]
    char *end = nullptr;                               // [ebp-0x44]

    int base = msg_0123456789abcdefabcdef_008BC06E(
        reinterpret_cast<void *>(start), digits, &firstA, &lastA, facet,
        localeCopy, &start);                           // 0x008BC06E
    helper_num_get_0042A0D0(&localeCopy);               // 0x0042A0D0

    const char *sign = (digits[0] == '-') ? &digits[1] : &digits[0];
    int value = static_cast<int>(
        __Stoulx(sign, &end, base, &word38));           // 0x008B5D5F

    if (std_istreambuf_iterator_equal(&firstA, &lastA)) // 0x008B6EC6
        *err |= 1;
    if (end == reinterpret_cast<char *>(start)) {
        *err |= 2;
    } else if (word38 != 0) {
        *err |= 2;
    } else if (static_cast<unsigned>(value) > 0xFFFFFFFFu) {
        *err |= 2;
    } else {
        if (digits[0] == '-')
            value = -value;
        *valOut = value;
    }

    savedOut[0] = firstA;
    savedOut[1] = firstB;
    __security_check_cookie_report(); // 0x008C6F0F
}
// @lift 008BED3D
// @branches 6
// @indirect 0
void num_get_wchar_short_get(void *self, int *outIter, int &firstA, int &firstB,
                             int &lastA, [[maybe_unused]] int &lastB, void *localeWord, int *err,
                             short *valOut)
{
    __EH_prolog3_GS(0x38, reinterpret_cast<void *>(0x008F22A1)); // SEH prolog

    void *localeCopy = nullptr;                        // [ebp-0x3C]
    helper_num_get_00429700(localeWord, &localeCopy);   // 0x00429700
    void *facet = *reinterpret_cast<void **>(static_cast<char *>(localeWord) + 0x14);

    char digits[0x30] = {};                            // [ebp-0x30]
    int word38 = 0;                                    // [ebp-0x38]
    int start = reinterpret_cast<int>(self);            // [ebp-0x34]
    int *savedOut = outIter;                            // [ebp-0x40]
    char *end = nullptr;                               // [ebp-0x44]

    int base = msg_0123456789abcdefabcdef_008BCF49(
        reinterpret_cast<void *>(start), digits, &firstA, &lastA, facet,
        localeCopy, &start);                           // 0x008BCF49
    helper_num_get_0042A0D0(&localeCopy);               // 0x0042A0D0

    const char *sign = (digits[0] == '-') ? &digits[1] : &digits[0];
    int value = static_cast<int>(
        __Stoulx(sign, &end, base, &word38));           // 0x008B5D5F

    if (std_istreambuf_iterator_equal(&firstA, &lastA)) // 0x008B6EC6
        *err |= 1;
    if (end == reinterpret_cast<char *>(start)) {
        *err |= 2;
    } else if (word38 != 0) {
        *err |= 2;
    } else if (static_cast<unsigned>(value) > 0xFFFFu) {
        *err |= 2;
    } else {
        if (digits[0] == '-')
            value = -value;
        *valOut = static_cast<short>(value);
    }

    savedOut[0] = firstA;
    savedOut[1] = firstB;
    __security_check_cookie_report(); // 0x008C6F0F
}
// @lift 008BEE0C
// @branches 6
// @indirect 0
void num_get_wchar_int_get(void *self, int *outIter, int &firstA, int &firstB,
                           int &lastA, [[maybe_unused]] int &lastB, void *localeWord, int *err,
                           int *valOut)
{
    __EH_prolog3_GS(0x38, reinterpret_cast<void *>(0x008F22A1)); // SEH prolog

    void *localeCopy = nullptr;                        // [ebp-0x3C]
    helper_num_get_00429700(localeWord, &localeCopy);   // 0x00429700
    void *facet = *reinterpret_cast<void **>(static_cast<char *>(localeWord) + 0x14);

    char digits[0x30] = {};                            // [ebp-0x30]
    int word38 = 0;                                    // [ebp-0x38]
    int start = reinterpret_cast<int>(self);            // [ebp-0x34]
    int *savedOut = outIter;                            // [ebp-0x40]
    char *end = nullptr;                               // [ebp-0x44]

    int base = msg_0123456789abcdefabcdef_008BCF49(
        reinterpret_cast<void *>(start), digits, &firstA, &lastA, facet,
        localeCopy, &start);                           // 0x008BCF49
    helper_num_get_0042A0D0(&localeCopy);               // 0x0042A0D0

    const char *sign = (digits[0] == '-') ? &digits[1] : &digits[0];
    int value = static_cast<int>(
        __Stoulx(sign, &end, base, &word38));           // 0x008B5D5F

    if (std_istreambuf_iterator_equal(&firstA, &lastA)) // 0x008B6EC6
        *err |= 1;
    if (end == reinterpret_cast<char *>(start)) {
        *err |= 2;
    } else if (word38 != 0) {
        *err |= 2;
    } else if (static_cast<unsigned>(value) > 0xFFFFFFFFu) {
        *err |= 2;
    } else {
        if (digits[0] == '-')
            value = -value;
        *valOut = value;
    }

    savedOut[0] = firstA;
    savedOut[1] = firstB;
    __security_check_cookie_report(); // 0x008C6F0F
}
// ---------------------------------------------------------------------------
// num_get do_get family, 64-bit instantiations (long long / unsigned long
// long): the converter returns the value in eax:edx and both halves are
// stored through valOut.  Same state-bit logic as the 32-bit rows above.
// ---------------------------------------------------------------------------
// @lift 008BE34E
// @branches 3
// @indirect 0
void num_get_char_llong_get(void *self, int *outIter, int &firstA, int &firstB,
                            int &lastA, [[maybe_unused]] int &lastB,
                            void *localeWord, int *err, long long *valOut)
{
    __EH_prolog3_GS(0x3C, reinterpret_cast<void *>(0x008F21FA)); // SEH prolog

    void *localeCopy = nullptr;                        // [ebp-0x38]
    int word34 = 0;                                    // [ebp-0x34] overflow flag
    int start = reinterpret_cast<int>(self);             // [ebp-0x44]
    int *savedOut = outIter;                            // [ebp-0x3C]
    char *end = nullptr;                               // [ebp-0x40]
    char digits[0x30] = {};                             // [ebp-0x30]

    helper_num_get_00429700(localeWord, &localeCopy);   // 0x00429700
    void *facet = *reinterpret_cast<void **>(static_cast<char *>(localeWord) + 0x14);

    int base = msg_0123456789abcdefabcdef_008BC06E(
        reinterpret_cast<void *>(start), digits, &firstA, &lastA, facet,
        localeCopy, &word34);                          // 0x008BC06E
    long long value = crt_stollx_008C614F(digits, &end, base); // 0x008C614F
    const int valueLo = static_cast<int>(value);
    const int valueHi = static_cast<int>(value >> 32);  // edx, [ebp-0x44]
    helper_num_get_0042A0D0(&localeCopy);               // 0x0042A0D0

    if (std_istreambuf_iterator_equal(&firstA, &lastA)) // 0x008B6EC6
        *err |= 1;
    if (end == digits || word34 != 0) {
        *err |= 2;
    } else {
        int *out = reinterpret_cast<int *>(valOut);
        out[0] = valueLo;
        out[1] = valueHi;
    }
    savedOut[0] = firstA;
    savedOut[1] = firstB;
    __security_check_cookie_report(); // 0x008C6F0F
}
// @lift 008BE405
// @branches 3
// @indirect 0
void num_get_char_ullong_get(void *self, int *outIter, int &firstA, int &firstB,
                             int &lastA, [[maybe_unused]] int &lastB,
                             void *localeWord, int *err, unsigned long long *valOut)
{
    __EH_prolog3_GS(0x3C, reinterpret_cast<void *>(0x008F21FA)); // SEH prolog

    void *localeCopy = nullptr;                        // [ebp-0x38]
    int word34 = 0;                                    // [ebp-0x34]
    int start = reinterpret_cast<int>(self);             // [ebp-0x44]
    int *savedOut = outIter;                            // [ebp-0x3C]
    char *end = nullptr;                               // [ebp-0x40]
    char digits[0x30] = {};                             // [ebp-0x30]

    helper_num_get_00429700(localeWord, &localeCopy);   // 0x00429700
    void *facet = *reinterpret_cast<void **>(static_cast<char *>(localeWord) + 0x14);

    int base = msg_0123456789abcdefabcdef_008BC06E(
        reinterpret_cast<void *>(start), digits, &firstA, &lastA, facet,
        localeCopy, &word34);                          // 0x008BC06E
    unsigned long long value = __Stoullx(digits, &end, base); // 0x008C6212
    const int valueLo = static_cast<int>(value);
    const int valueHi = static_cast<int>(value >> 32);  // edx, [ebp-0x44]
    helper_num_get_0042A0D0(&localeCopy);               // 0x0042A0D0

    if (std_istreambuf_iterator_equal(&firstA, &lastA)) // 0x008B6EC6
        *err |= 1;
    if (end == digits || word34 != 0) {
        *err |= 2;
    } else {
        int *out = reinterpret_cast<int *>(valOut);
        out[0] = valueLo;
        out[1] = valueHi;
    }
    savedOut[0] = firstA;
    savedOut[1] = firstB;
    __security_check_cookie_report(); // 0x008C6F0F
}
// @lift 008BF033
// @branches 3
// @indirect 0
void num_get_wchar_llong_get(void *self, int *outIter, int &firstA, int &firstB,
                             int &lastA, [[maybe_unused]] int &lastB,
                             void *localeWord, int *err, long long *valOut)
{
    __EH_prolog3_GS(0x3C, reinterpret_cast<void *>(0x008F21FA)); // SEH prolog

    void *localeCopy = nullptr;                        // [ebp-0x38]
    int word34 = 0;                                    // [ebp-0x34]
    int start = reinterpret_cast<int>(self);             // [ebp-0x44]
    int *savedOut = outIter;                            // [ebp-0x3C]
    char *end = nullptr;                               // [ebp-0x40]
    char digits[0x30] = {};                             // [ebp-0x30]

    helper_num_get_00429700(localeWord, &localeCopy);   // 0x00429700
    void *facet = *reinterpret_cast<void **>(static_cast<char *>(localeWord) + 0x14);

    int base = msg_0123456789abcdefabcdef_008BCF49(
        reinterpret_cast<void *>(start), digits, &firstA, &lastA, facet,
        localeCopy, &word34);                          // 0x008BCF49
    long long value = crt_stollx_008C614F(digits, &end, base); // 0x008C614F
    const int valueLo = static_cast<int>(value);
    const int valueHi = static_cast<int>(value >> 32);
    helper_num_get_0042A0D0(&localeCopy);               // 0x0042A0D0

    if (std_istreambuf_iterator_equal(&firstA, &lastA)) // 0x008B6EC6
        *err |= 1;
    if (end == digits || word34 != 0) {
        *err |= 2;
    } else {
        int *out = reinterpret_cast<int *>(valOut);
        out[0] = valueLo;
        out[1] = valueHi;
    }
    savedOut[0] = firstA;
    savedOut[1] = firstB;
    __security_check_cookie_report(); // 0x008C6F0F
}
// @lift 008BF0EA
// @branches 3
// @indirect 0
void num_get_wchar_ullong_get(void *self, int *outIter, int &firstA, int &firstB,
                              int &lastA, [[maybe_unused]] int &lastB,
                              void *localeWord, int *err, unsigned long long *valOut)
{
    __EH_prolog3_GS(0x3C, reinterpret_cast<void *>(0x008F21FA)); // SEH prolog

    void *localeCopy = nullptr;                        // [ebp-0x38]
    int word34 = 0;                                    // [ebp-0x34]
    int start = reinterpret_cast<int>(self);             // [ebp-0x44]
    int *savedOut = outIter;                            // [ebp-0x3C]
    char *end = nullptr;                               // [ebp-0x40]
    char digits[0x30] = {};                             // [ebp-0x30]

    helper_num_get_00429700(localeWord, &localeCopy);   // 0x00429700
    void *facet = *reinterpret_cast<void **>(static_cast<char *>(localeWord) + 0x14);

    int base = msg_0123456789abcdefabcdef_008BCF49(
        reinterpret_cast<void *>(start), digits, &firstA, &lastA, facet,
        localeCopy, &word34);                          // 0x008BCF49
    unsigned long long value = __Stoullx(digits, &end, base); // 0x008C6212
    const int valueLo = static_cast<int>(value);
    const int valueHi = static_cast<int>(value >> 32);
    helper_num_get_0042A0D0(&localeCopy);               // 0x0042A0D0

    if (std_istreambuf_iterator_equal(&firstA, &lastA)) // 0x008B6EC6
        *err |= 1;
    if (end == digits || word34 != 0) {
        *err |= 2;
    } else {
        int *out = reinterpret_cast<int *>(valOut);
        out[0] = valueLo;
        out[1] = valueHi;
    }
    savedOut[0] = firstA;
    savedOut[1] = firstB;
    __security_check_cookie_report(); // 0x008C6F0F
}
// @lift 008B5AD5
// @branches 4
// @indirect 0
void num_get_char_double_get(void *self, int *outIter, int &firstA, int &firstB,
                             int &lastA, [[maybe_unused]] int &lastB, void *localeWord, int *err,
                             double *valOut)
{
    char digits[0x10] = {};                            // [ebp-0x40] field buffer
    int overflow = 0;                                 // [ebp-0x44]
    int exponent = 0;                                 // [ebp-0x48]
    char *end = nullptr;                              // [ebp-0x4C]
    double value = 0.0;                               // [ebp-0x54]
    int base = helper_num_get_008B52B9(
        self, digits, &firstA, &lastA, localeWord, &exponent, &overflow); // 0x008B52B9
    value = helper_num_get_008B5CF6(digits, reinterpret_cast<void **>(&end), base); // 0x008B5CF6
    if (exponent != 0)
        value = thunk_ldexp_008C6FA8(value, exponent << 2); // 0x008C6FA8
    if (num_get__helper_00835760(&firstA, &lastA))      // 0x00835760
        *err |= 1;
    if (end == digits || overflow != 0) {
        *err |= 2;
    } else {
        *valOut = value;
    }
    outIter[0] = firstA;
    outIter[1] = firstB;
    __security_check_cookie(); // 0x008C68A1, cookie in ecx
}
// @lift 008B5B97
// @branches 4
// @indirect 0
void num_get_char_ldouble_get_b(void *self, int *outIter, int &firstA, int &firstB,
                                int &lastA, [[maybe_unused]] int &lastB, void *localeWord, int *err,
                                double *valOut)
{
    char digits[0x10] = {};                            // [ebp-0x40]
    int overflow = 0;                                 // [ebp-0x44]
    int exponent = 0;                                 // [ebp-0x48]
    char *end = nullptr;                              // [ebp-0x4C]
    double value = 0.0;                               // [ebp-0x54]
    int base = helper_num_get_008B52B9(
        self, digits, &firstA, &lastA, localeWord, &exponent, &overflow); // 0x008B52B9
    value = tail_helper_num_get_008b5cf6_008C6416(digits, reinterpret_cast<void **>(&end), base); // 0x008C6416
    if (exponent != 0)
        value = thunk_ldexp_008C6FA8(value, exponent << 2); // 0x008C6FA8
    if (num_get__helper_00835760(&firstA, &lastA))      // 0x00835760
        *err |= 1;
    if (end == digits || overflow != 0) {
        *err |= 2;
    } else {
        *valOut = value;
    }
    outIter[0] = firstA;
    outIter[1] = firstB;
    __security_check_cookie(); // 0x008C68A1
}
// @lift 008BE57C
// @branches 4
// @indirect 0
void num_get_wchar_double_get(void *self, int *outIter, int &firstA, int &firstB,
                              int &lastA, [[maybe_unused]] int &lastB, void *localeWord, int *err,
                              double *valOut)
{
    char digits[0x10] = {};                            // [ebp-0x40]
    int overflow = 0;                                 // [ebp-0x44]
    int exponent = 0;                                 // [ebp-0x48]
    char *end = nullptr;                              // [ebp-0x4C]
    double value = 0.0;                               // [ebp-0x54]
    int base = helper_num_get_008BC40D(
        self, digits, &firstA, &lastA, localeWord, &exponent, &overflow); // 0x008BC40D
    value = helper_num_get_008B5CF6(digits, reinterpret_cast<void **>(&end), base); // 0x008B5CF6
    if (exponent != 0)
        value = thunk_ldexp_008C6FA8(value, exponent << 2); // 0x008C6FA8
    if (std_istreambuf_iterator_equal(&firstA, &lastA)) // 0x008B6EC6
        *err |= 1;
    if (end == digits || overflow != 0) {
        *err |= 2;
    } else {
        *valOut = value;
    }
    outIter[0] = firstA;
    outIter[1] = firstB;
    __security_check_cookie(); // 0x008C68A1
}
// @lift 008BE63E
// @branches 4
// @indirect 0
void num_get_wchar_ldouble_get_b(void *self, int *outIter, int &firstA, int &firstB,
                                 int &lastA, [[maybe_unused]] int &lastB, void *localeWord, int *err,
                                 double *valOut)
{
    char digits[0x10] = {};                            // [ebp-0x40]
    int overflow = 0;                                 // [ebp-0x44]
    int exponent = 0;                                 // [ebp-0x48]
    char *end = nullptr;                              // [ebp-0x4C]
    double value = 0.0;                               // [ebp-0x54]
    int base = helper_num_get_008BC40D(
        self, digits, &firstA, &lastA, localeWord, &exponent, &overflow); // 0x008BC40D
    value = tail_helper_num_get_008b5cf6_008C6416(digits, reinterpret_cast<void **>(&end), base); // 0x008C6416
    if (exponent != 0)
        value = thunk_ldexp_008C6FA8(value, exponent << 2); // 0x008C6FA8
    if (std_istreambuf_iterator_equal(&firstA, &lastA)) // 0x008B6EC6
        *err |= 1;
    if (end == digits || overflow != 0) {
        *err |= 2;
    } else {
        *valOut = value;
    }
    outIter[0] = firstA;
    outIter[1] = firstB;
    __security_check_cookie(); // 0x008C68A1
}
// @lift 008BF261
// @branches 4
// @indirect 0
void num_get_ushort_double_get(void *self, int *outIter, int &firstA, int &firstB,
                               int &lastA, [[maybe_unused]] int &lastB, void *localeWord, int *err,
                               double *valOut)
{
    char digits[0x10] = {};                            // [ebp-0x40]
    int overflow = 0;                                 // [ebp-0x44]
    int exponent = 0;                                 // [ebp-0x48]
    char *end = nullptr;                              // [ebp-0x4C]
    double value = 0.0;                               // [ebp-0x54]
    int base = helper_num_get_008BD2E8(
        self, digits, &firstA, &lastA, localeWord, &exponent, &overflow); // 0x008BD2E8
    value = helper_num_get_008B5CF6(digits, reinterpret_cast<void **>(&end), base); // 0x008B5CF6
    if (exponent != 0)
        value = thunk_ldexp_008C6FA8(value, exponent << 2); // 0x008C6FA8
    if (std_istreambuf_iterator_equal(&firstA, &lastA)) // 0x008B6EC6
        *err |= 1;
    if (end == digits || overflow != 0) {
        *err |= 2;
    } else {
        *valOut = value;
    }
    outIter[0] = firstA;
    outIter[1] = firstB;
    __security_check_cookie(); // 0x008C68A1
}
// @lift 008BF323
// @branches 4
// @indirect 0
void num_get_ushort_ldouble_get_b(void *self, int *outIter, int &firstA, int &firstB,
                                  int &lastA, [[maybe_unused]] int &lastB, void *localeWord, int *err,
                                  double *valOut)
{
    char digits[0x10] = {};                            // [ebp-0x40]
    int overflow = 0;                                 // [ebp-0x44]
    int exponent = 0;                                 // [ebp-0x48]
    char *end = nullptr;                              // [ebp-0x4C]
    double value = 0.0;                               // [ebp-0x54]
    int base = helper_num_get_008BD2E8(
        self, digits, &firstA, &lastA, localeWord, &exponent, &overflow); // 0x008BD2E8
    value = tail_helper_num_get_008b5cf6_008C6416(digits, reinterpret_cast<void **>(&end), base); // 0x008C6416
    if (exponent != 0)
        value = thunk_ldexp_008C6FA8(value, exponent << 2); // 0x008C6FA8
    if (std_istreambuf_iterator_equal(&firstA, &lastA)) // 0x008B6EC6
        *err |= 1;
    if (end == digits || overflow != 0) {
        *err |= 2;
    } else {
        *valOut = value;
    }
    outIter[0] = firstA;
    outIter[1] = firstB;
    __security_check_cookie(); // 0x008C68A1
}
// @lift 008B5A15
// @branches 4
// @indirect 0
void num_get_char_float_get(void *self, int *outIter, int &firstA, int &firstB,
                            int &lastA, [[maybe_unused]] int &lastB, void *localeWord, int *err,
                            float *valOut)
{
    char digits[0x10] = {};                            // [ebp-0x40]
    float value = 0.0f;                               // [ebp-0x44]
    int overflow = 0;                                 // [ebp-0x48]
    int exponent = 0;                                 // [ebp-0x4C]
    char *end = nullptr;                              // [ebp-0x50]
    int base = helper_num_get_008B52B9(
        self, digits, &firstA, &lastA, localeWord, &exponent, &overflow); // 0x008B52B9
    value = helper_num_get_008B3A84(digits, reinterpret_cast<void **>(&end), base); // 0x008B3A84
    if (exponent != 0)
        value = helper_num_get_008B3D49(value, exponent << 2); // 0x008B3D49
    if (num_get__helper_00835760(&firstA, &lastA))      // 0x00835760
        *err |= 1;
    if (end == digits || overflow != 0) {
        *err |= 2;
    } else {
        *valOut = value;
    }
    outIter[0] = firstA;
    outIter[1] = firstB;
    __security_check_cookie(); // 0x008C68A1
}
// @lift 008BE4BC
// @branches 4
// @indirect 0
void num_get_wchar_float_get(void *self, int *outIter, int &firstA, int &firstB,
                             int &lastA, [[maybe_unused]] int &lastB, void *localeWord, int *err,
                             float *valOut)
{
    char digits[0x10] = {};                            // [ebp-0x40]
    float value = 0.0f;                               // [ebp-0x44]
    int overflow = 0;                                 // [ebp-0x48]
    int exponent = 0;                                 // [ebp-0x4C]
    char *end = nullptr;                              // [ebp-0x50]
    int base = helper_num_get_008BC40D(
        self, digits, &firstA, &lastA, localeWord, &exponent, &overflow); // 0x008BC40D
    value = helper_num_get_008B3A84(digits, reinterpret_cast<void **>(&end), base); // 0x008B3A84
    if (exponent != 0)
        value = helper_num_get_008B3D49(value, exponent << 2); // 0x008B3D49
    if (std_istreambuf_iterator_equal(&firstA, &lastA)) // 0x008B6EC6
        *err |= 1;
    if (end == digits || overflow != 0) {
        *err |= 2;
    } else {
        *valOut = value;
    }
    outIter[0] = firstA;
    outIter[1] = firstB;
    __security_check_cookie(); // 0x008C68A1
}
// @lift 008BF1A1
// @branches 4
// @indirect 0
void num_get_ushort_float_get(void *self, int *outIter, int &firstA, int &firstB,
                              int &lastA, [[maybe_unused]] int &lastB, void *localeWord, int *err,
                              float *valOut)
{
    char digits[0x10] = {};                            // [ebp-0x40]
    float value = 0.0f;                               // [ebp-0x44]
    int overflow = 0;                                 // [ebp-0x48]
    int exponent = 0;                                 // [ebp-0x4C]
    char *end = nullptr;                              // [ebp-0x50]
    int base = helper_num_get_008BD2E8(
        self, digits, &firstA, &lastA, localeWord, &exponent, &overflow); // 0x008BD2E8
    value = helper_num_get_008B3A84(digits, reinterpret_cast<void **>(&end), base); // 0x008B3A84
    if (exponent != 0)
        value = helper_num_get_008B3D49(value, exponent << 2); // 0x008B3D49
    if (std_istreambuf_iterator_equal(&firstA, &lastA)) // 0x008B6EC6
        *err |= 1;
    if (end == digits || overflow != 0) {
        *err |= 2;
    } else {
        *valOut = value;
    }
    outIter[0] = firstA;
    outIter[1] = firstB;
    __security_check_cookie(); // 0x008C68A1
}
// ---------------------------------------------------------------------------
// The wide _Getffld floating-point field reader (wchar/ushort num_get).
// Same job as 0x008B52B9 but the iterator yields 16-bit characters, so digits,
// sign, separator and exponent letter are compared against widened constants
// produced by _Maklocchr (0x008B5F15).  Positional stack slots: bufObj (+8,
// its +8 is a char buffer), digits (+0xC), it (+0x10), stream (+0x14), str
// (+0x18), outWord (+0x1C).  Labels kept from the lift.
// @lift 008BC40D
// @branches 97
// @indirect 2
int helper_num_get_008BC40D(void *bufObj, char *digits, void *it, void *stream,
                           void *str, void *outWord, void *p20)
{
    __EH_prolog3_GS(0x6C, reinterpret_cast<void *>(0x008F210B)); // SEH prolog

    (void)p20;
    const std::uint32_t flags =
        *reinterpret_cast<std::uint32_t *>(static_cast<char *>(str) + 0x14);
    char *out = digits;                            // [ebp-0x50]
    if ((flags & 0x3000) == 0x3000) {               // hexfloat
        msg_0123456789abcdef_008BA011(bufObj, digits, it, stream, str, outWord); // 0x008BA011
        __security_check_cookie_report();          // 0x008C6F0F
        return 0;
    }

    void *localeCopy = nullptr;                    // [ebp-0x78]
    helper_num_get_00429700(str, &localeCopy);     // 0x00429700
    void *facet = msg_bad_cast_008B7E00(localeCopy); // 0x008B7E00
    helper_num_get_0042A0D0(&localeCopy);           // 0x0042A0D0

    string_sso grouping2 = {};                     // [ebp-0x48]
    std_grouping_008B8F69(facet, &grouping2);       // 0x008B8F69

    char *const buf8 = static_cast<char *>(bufObj) + 8; // ebx
    const std::uint16_t zero =
        static_cast<std::uint16_t>(std_maklocchr_008B5F15('0', 0, buf8)); // 0x008B5F15
    out = digits;
    char foundFlag = 0;                            // [ebp-0x51]
    char flag49 = 0;                               // [ebp-0x49]
    int count = 0;                                 // [ebp-0x60]
    int expCount = 0;                              // [ebp-0x5C]
    std::uint16_t sep = 0;                          // [ebp-0x74]
    string_sso grouping = {};                      // [ebp-0x2C]
    int gindex = 0;                                // edi
    if (std_istreambuf_iterator_equal(it, stream) != 0) // 0x008B6EC6
        goto L51B;
    if (*it_avail16(it) == 0)
        locale_facet_cache_init(it);               // 0x008B6E6D
    if (*it_char16(it) !=
        static_cast<std::uint16_t>(std_maklocchr_008B5F15('+', 0, buf8))) { // 0x008B5F15
        if (*it_avail16(it) == 0)
            locale_facet_cache_init(it);           // 0x008B6E6D
        if (*it_char16(it) !=
            static_cast<std::uint16_t>(std_maklocchr_008B5F15('-', 0, buf8))) // 0x008B5F15
            goto L51B;
        *digits = '-';
    } else {
        *digits = '+';
    }
    ++out;
    helper_time_get_008B6E9D(it);                   // 0x008B6E9D

L51B:
    {
        const char *s = sso_data(grouping2);
        if (s[0] == 0x7F)
            goto L718;
        if (s[0] <= 0)
            goto L718;
    }
    if (grouping2.size == 0) {                      // [ebp-0x38]
        sep = 0;
    } else {
        void **vptr = *reinterpret_cast<void ***>(facet);
        typedef std::uint16_t (*thousands_sep_fn)(void *);
        sep = reinterpret_cast<thousands_sep_fn>(vptr[2])(facet); // [vptr+8], LIKELY thousands_sep
    }

    grouping.capacity = 0xF;
    grouping.size = 0;
    grouping.buf[0] = 0;
    stl_string_runtime_00428C30(&grouping, 1, 0);   // 0x00428C30
    if (std_istreambuf_iterator_equal(it, stream) != 0) // 0x008B6EC6
        goto L6B1;

    // L598
    for (;;) {
        if (*it_avail16(it) == 0)
            locale_facet_cache_init(it);           // 0x008B6E6D
        if (zero > *it_char16(it))
            goto L63E;
        if (*it_avail16(it) == 0)
            locale_facet_cache_init(it);           // 0x008B6E6D
        if (static_cast<int>(*it_char16(it)) >
            static_cast<int>(zero + 9))
            goto L63E;
        flag49 = 1;
        if (count < 0x24) {
            if (*it_avail16(it) == 0)
                locale_facet_cache_init(it);       // 0x008B6E6D
            if (!(*it_char16(it) == zero && count == 0)) {
                if (*it_avail16(it) == 0)
                    locale_facet_cache_init(it);   // 0x008B6E6D
                *out++ = static_cast<char>(*it_char16(it) - zero) + '0';
                ++count;
            }
        } else {
            ++expCount;
        }
        {
            char *s = sso_data(grouping);
            if (s[gindex] != 0x7F)
                ++s[gindex];
        }
    L67B:
        helper_time_get_008B6E9D(it);              // 0x008B6E9D
        if (std_istreambuf_iterator_equal(it, stream) == 0) // 0x008B6EC6
            continue;
        break;

    L63E:
        if (sso_data(grouping)[gindex] == 0)
            goto L694;
        if (sep == 0)
            goto L694;
        if (*it_avail16(it) == 0)
            locale_facet_cache_init(it);           // 0x008B6E6D
        if (*it_char16(it) != sep)
            goto L694;
        stl_string_runtime_00428320(&grouping, 1, 0); // 0x00428320
        ++gindex;
        goto L67B;
    }

L694:
    if (gindex == 0)
        goto L6B1;
    if (sso_data(grouping)[gindex] > 0) {
        ++gindex;
        goto L6B1;
    }
    foundFlag = 1;

L6B1:
    {
        const char *spec = sso_data(grouping2);
        if (foundFlag != 0)
            goto L703;
    L6C3:
        if (gindex == 0)
            goto L703;
        {
            const signed char cur = *spec;
            if (cur == 0x7F)
                goto L703;
            --gindex;
            if (gindex != 0) {
                if (cur != sso_data(grouping)[gindex])
                    goto L6FF;
            } else if (cur < sso_data(grouping)[0]) {
                goto L6FF;
            }
            if (static_cast<signed char>(spec[1]) > 0)
                ++spec;
            goto L6C3;
        }
    L6FF:
        foundFlag = 1;
    }
L703:
    std_string_assign_n(&grouping, 1, 0);           // 0x00404A90
    goto L7BF;

L718:
    if (std_istreambuf_iterator_equal(it, stream) != 0) // 0x008B6EC6
        goto L7D4;
    // L72A
    for (;;) {
        if (*it_avail16(it) == 0)
            locale_facet_cache_init(it);           // 0x008B6E6D
        {
            const std::uint16_t ch = *it_char16(it);
            if (static_cast<std::uint16_t>(zero) > ch)
                goto L7BF;
        }
        if (*it_avail16(it) == 0)
            locale_facet_cache_init(it);           // 0x008B6E6D
        {
            const std::uint16_t ch = *it_char16(it);
            if (static_cast<int>(ch) > static_cast<int>(zero + 9))
                goto L7BF;
        }
        if (count < 0x24) {
            if (*it_avail16(it) == 0)
                locale_facet_cache_init(it);       // 0x008B6E6D
            if (!(*it_char16(it) == zero && count == 0)) {
                if (*it_avail16(it) == 0)
                    locale_facet_cache_init(it);   // 0x008B6E6D
                *out++ = static_cast<char>(*it_char16(it) - zero) + '0';
                ++count;
            }
        } else {
            ++expCount;
        }
    // L7A2
        flag49 = 1;
        helper_time_get_008B6E9D(it);              // 0x008B6E9D
        if (std_istreambuf_iterator_equal(it, stream) != 0) // 0x008B6EC6
            break;
    }

L7BF:
    if (flag49 != 0 && count == 0)
        *out++ = '0';

L7D4:
    if (std_istreambuf_iterator_equal(it, stream) != 0) // 0x008B6EC6
        goto L818;
    {
        if (*it_avail16(it) == 0)
            locale_facet_cache_init(it);           // 0x008B6E6D
        void **vptr = *reinterpret_cast<void ***>(facet);
        typedef std::uint16_t (*narrow_fn)(void *);
        const std::uint16_t cur = *it_char16(it);
        const std::uint16_t narrowed =
            reinterpret_cast<narrow_fn>(vptr[1])(facet); // [vptr+4], LIKELY ctype::narrow
        if (cur != narrowed)
            goto L818;
    }
    {
        char *p = *reinterpret_cast<char **>(thunk_localeconv_008C6B34()); // 0x008C6B34
        *out++ = *p;
    }
    helper_time_get_008B6E9D(it);                   // 0x008B6E9D

L818:
    {
        if (static_cast<std::uint32_t>(count) != 0)
            goto L8CB;
        // L825
        for (;;) {
            if (*it_avail16(it) == 0)
                locale_facet_cache_init(it);       // 0x008B6E6D
            if (*it_char16(it) != zero)
                break;
            --expCount;
            flag49 = 1;
            helper_time_get_008B6E9D(it);          // 0x008B6E9D
            // L84A
            if (std_istreambuf_iterator_equal(it, stream) == 0) // 0x008B6EC6
                continue;
            break;
        }
    }
    if (expCount < 0) {
        *out++ = '0';
        ++expCount;
    }

L8CB:
    if (std_istreambuf_iterator_equal(it, stream) != 0) // 0x008B6EC6
        goto L8D7;
    // L86A
    for (;;) {
        if (*it_avail16(it) == 0)
            locale_facet_cache_init(it);           // 0x008B6E6D
        if (zero > *it_char16(it))
            break;
        if (*it_avail16(it) == 0)
            locale_facet_cache_init(it);           // 0x008B6E6D
        {
            const std::uint16_t ch = *it_char16(it);
            if (static_cast<int>(ch) > static_cast<int>(zero + 9))
                break;
        }
        if (count < 0x24) {
            if (*it_avail16(it) == 0)
                locale_facet_cache_init(it);       // 0x008B6E6D
            *out++ = static_cast<char>(*it_char16(it) - zero) + '0';
            ++count;
        }
        flag49 = 1;
        helper_time_get_008B6E9D(it);              // 0x008B6E9D
        if (std_istreambuf_iterator_equal(it, stream) != 0) // 0x008B6EC6
            break;
    }

L8D7:
    if (flag49 == 0)
        goto LA7F;
    if (std_istreambuf_iterator_equal(it, stream) != 0) // 0x008B6EC6
        goto LA7F;
    if (*it_avail16(it) == 0)
        locale_facet_cache_init(it);               // 0x008B6E6D
    if (*it_char16(it) !=
            static_cast<std::uint16_t>(std_maklocchr_008B5F15('e', 0, buf8))) // 0x008B5F15
        if (*it_char16(it) !=
            static_cast<std::uint16_t>(std_maklocchr_008B5F15('E', 0, buf8))) // 0x008B5F15
            goto LA7F;

    *out++ = 'e';
    helper_time_get_008B6E9D(it);                  // 0x008B6E9D
    flag49 = 0;
    {
        int temp = 0;                             // ebx
        if (std_istreambuf_iterator_equal(it, stream) == 0) { // 0x008B6EC6
            if (*it_avail16(it) == 0)
                locale_facet_cache_init(it);       // 0x008B6E6D
            if (*it_char16(it) ==
                static_cast<std::uint16_t>(std_maklocchr_008B5F15('+', 0, buf8))) { // 0x008B5F15
                *out = '+';
                goto L9B8;
            }
            if (*it_avail16(it) == 0)
                locale_facet_cache_init(it);       // 0x008B6E6D
            if (*it_char16(it) ==
                static_cast<std::uint16_t>(std_maklocchr_008B5F15('-', 0, buf8))) // 0x008B5F15
                *out = '-';
        L9B8:
            ++out;
            helper_time_get_008B6E9D(it);          // 0x008B6E9D
        }

        if (std_istreambuf_iterator_equal(it, stream) != 0) // 0x008B6EC6
            goto LA73;
        for (;;) {
            if (*it_avail16(it) == 0)
                locale_facet_cache_init(it);       // 0x008B6E6D
            if (*it_char16(it) != zero)
                break;
            flag49 = 1;
            helper_time_get_008B6E9D(it);          // 0x008B6E9D
            if (std_istreambuf_iterator_equal(it, stream) != 0) // 0x008B6EC6
                break;
        }
        if (flag49 != static_cast<char>(temp))
            *out++ = '0';

    LA73:
        for (;;) {
            if (*it_avail16(it) == 0)
                locale_facet_cache_init(it);       // 0x008B6E6D
            {
                const std::uint16_t ch = *it_char16(it);
                if (static_cast<std::uint16_t>(zero) > ch)
                    break;
            }
            if (*it_avail16(it) == 0)
                locale_facet_cache_init(it);       // 0x008B6E6D
            {
                const std::uint16_t ch = *it_char16(it);
                if (static_cast<int>(ch) > static_cast<int>(zero + 9))
                    break;
            }
            if (temp < 8) {
                if (*it_avail16(it) == 0)
                    locale_facet_cache_init(it);   // 0x008B6E6D
                *out++ = static_cast<char>(*it_char16(it) - zero) + '0';
                ++temp;
            }
            flag49 = 1;
            helper_time_get_008B6E9D(it);          // 0x008B6E9D
            if (std_istreambuf_iterator_equal(it, stream) != 0) // 0x008B6EC6
                break;
        }
    }

LA7F:
    {
        char *end = (foundFlag != 0 || flag49 != 0) ? out
                                                   : static_cast<char *>(digits);
        *end = 0;
    }
    std_string_assign_n(&grouping2, 1, 0);          // 0x00404A90
    const int result = expCount;
    __security_check_cookie_report();              // 0x008C6F0F
    return result;
}
// num_get::do_get for bool.  With boolalpha (fmtflag 0x4000) the input is
// compared against the locale's true/false name strings (numpunct slots at
// +0x10/+0x14); otherwise an integer is read with _Getifld and __Stoulx.  The
// result is stored as one byte (value != 0) and the iostate bits are set as in
// the other do_get rows.  Stack slots: outIter, firstA, firstB, lastA, lastB,
// str, err, boolOut; ret 0x20.
// @lift 008B5866
// @branches 7
// @indirect 0
void num_get_bool_get([[maybe_unused]] void *self, int *outIter, int &firstA,
                      int &firstB, int &lastA, [[maybe_unused]] int &lastB,
                      void *str, int *err, char *boolOut)
{
    __EH_prolog3_GS(0x60, reinterpret_cast<void *>(0x008F1ECE)); // SEH prolog

    int result = -1;                               // [ebp-0x50]
    int *const savedOut = outIter;                  // [ebp-0x60]
    int *const errPtr = err;                        // [ebp-0x54]
    char *const outPtr = boolOut;                   // [ebp-0x68]
    void *const strSaved = str;                     // [ebp-0x64]
    if ((*reinterpret_cast<std::uint32_t *>(static_cast<char *>(str) + 0x14)
         & 0x4000) == 0)
        goto L596F;                                // not boolalpha

    {
        void *localeCopy = nullptr;                // [ebp-0x50]
        helper_num_get_00429700(str, &localeCopy); // 0x00429700
        void *facet = msg_bad_cast_004BDA20(localeCopy); // 0x004BDA20
        helper_num_get_0042A0D0(&localeCopy);       // 0x0042A0D0

        string_sso names = {};                     // [ebp-0x4C]
        string_sso tmp = {};                       // [ebp-0x2C]
        names.capacity = 0xF;
        names.size = 0;
        names.buf[0] = 0;
        stl_string_runtime_00428C30(&names, 1, 0);  // 0x00428C30
        void *nameData = get_field_0x10_004BD070(facet, &tmp); // truename, 0x004BD070
        msg_invalid_string_position_00403AB0(&names, nameData, 0, -1); // 0x00403AB0
        std_string_assign_n(&tmp, 1, 0);            // 0x00404A90
        stl_string_runtime_00428320(&names, 1, 0);  // 0x00428320
        nameData = get_field_0x14_004BD090(facet, &tmp); // falsename, 0x004BD090
        msg_invalid_string_position_00403AB0(&names, nameData, 0, -1); // 0x00403AB0
        std_string_assign_n(&tmp, 1, 0);            // 0x00404A90

        const char *data = sso_data(names);
        result = helper_time_get_008B4C3A(firstA, lastA, 2, data); // 0x008B4C3A
        std_string_assign_n(&names, 1, 0);          // 0x00404A90
    }
    goto L59D7;

L596F:
    {
        void *localeCopy = nullptr;                // [ebp-0x5C]
        int word58 = 0;                            // [ebp-0x58]
        helper_num_get_00429700(str, &localeCopy); // 0x00429700
        void *facet = *reinterpret_cast<void **>(static_cast<char *>(str) + 0x14);
        char digits[0x30] = {};                    // [ebp-0x30]
        char *end = nullptr;                       // [ebp-0x6C]
        int base = _Getifld(reinterpret_cast<void *>(strSaved), digits, &firstA,
                            &lastA, facet, localeCopy, &word58); // 0x008B434B
        const unsigned long value = __Stoulx(digits, &end, base); // 0x008B5D5F
        helper_num_get_0042A0D0(&localeCopy);       // 0x0042A0D0
        if (end == digits)
            goto L59D7;
        if (word58 != 0)
            goto L59D7;
        if (value > 1)
            goto L59D7;
        result = static_cast<int>(value);
    }

L59D7:
    if (num_get__helper_00835760(&firstA, &lastA))  // 0x00835760
        *errPtr |= 1;
    if (result >= 0)
        *outPtr = static_cast<char>(result != 0);
    else
        *errPtr |= 2;
    savedOut[0] = firstA;
    savedOut[1] = firstB;
    __security_check_cookie_report(); // 0x008C6F0F
}
// (ushort; twin of 0x008BC40D, only the bad_cast helper and the hexfloat
// entry differ).
// Same job as 0x008B52B9 but the iterator yields 16-bit characters, so digits,
// sign, separator and exponent letter are compared against widened constants
// produced by _Maklocchr (0x008B5F15).  Positional stack slots: bufObj (+8,
// its +8 is a char buffer), digits (+0xC), it (+0x10), stream (+0x14), str
// (+0x18), outWord (+0x1C).  Labels kept from the lift.
// @lift 008BD2E8
// @branches 97
// @indirect 2
int helper_num_get_008BD2E8(void *bufObj, char *digits, void *it, void *stream,
                           void *str, void *outWord, void *p20)
{
    __EH_prolog3_GS(0x6C, reinterpret_cast<void *>(0x008F210B)); // SEH prolog

    (void)p20;
    const std::uint32_t flags =
        *reinterpret_cast<std::uint32_t *>(static_cast<char *>(str) + 0x14);
    char *out = digits;                            // [ebp-0x50]
    if ((flags & 0x3000) == 0x3000) {               // hexfloat
        msg_0123456789abcdef_008BA707(bufObj, digits, it, stream, str, outWord); // 0x008BA011
        __security_check_cookie_report();          // 0x008C6F0F
        return 0;
    }

    void *localeCopy = nullptr;                    // [ebp-0x78]
    helper_num_get_00429700(str, &localeCopy);     // 0x00429700
    void *facet = msg_bad_cast_008B82E8(localeCopy); // 0x008B7E00
    helper_num_get_0042A0D0(&localeCopy);           // 0x0042A0D0

    string_sso grouping2 = {};                     // [ebp-0x48]
    std_grouping_008B8F69(facet, &grouping2);       // 0x008B8F69

    char *const buf8 = static_cast<char *>(bufObj) + 8; // ebx
    const std::uint16_t zero =
        static_cast<std::uint16_t>(std_maklocchr_008B5F15('0', 0, buf8)); // 0x008B5F15
    out = digits;
    char foundFlag = 0;                            // [ebp-0x51]
    char flag49 = 0;                               // [ebp-0x49]
    int count = 0;                                 // [ebp-0x60]
    int expCount = 0;                              // [ebp-0x5C]
    std::uint16_t sep = 0;                          // [ebp-0x74]
    string_sso grouping = {};                      // [ebp-0x2C]
    int gindex = 0;                                // edi
    if (std_istreambuf_iterator_equal(it, stream) != 0) // 0x008B6EC6
        goto L51B;
    if (*it_avail16(it) == 0)
        locale_facet_cache_init(it);               // 0x008B6E6D
    if (*it_char16(it) !=
        static_cast<std::uint16_t>(std_maklocchr_008B5F15('+', 0, buf8))) { // 0x008B5F15
        if (*it_avail16(it) == 0)
            locale_facet_cache_init(it);           // 0x008B6E6D
        if (*it_char16(it) !=
            static_cast<std::uint16_t>(std_maklocchr_008B5F15('-', 0, buf8))) // 0x008B5F15
            goto L51B;
        *digits = '-';
    } else {
        *digits = '+';
    }
    ++out;
    helper_time_get_008B6E9D(it);                   // 0x008B6E9D

L51B:
    {
        const char *s = sso_data(grouping2);
        if (s[0] == 0x7F)
            goto L718;
        if (s[0] <= 0)
            goto L718;
    }
    if (grouping2.size == 0) {                      // [ebp-0x38]
        sep = 0;
    } else {
        void **vptr = *reinterpret_cast<void ***>(facet);
        typedef std::uint16_t (*thousands_sep_fn)(void *);
        sep = reinterpret_cast<thousands_sep_fn>(vptr[2])(facet); // [vptr+8], LIKELY thousands_sep
    }

    grouping.capacity = 0xF;
    grouping.size = 0;
    grouping.buf[0] = 0;
    stl_string_runtime_00428C30(&grouping, 1, 0);   // 0x00428C30
    if (std_istreambuf_iterator_equal(it, stream) != 0) // 0x008B6EC6
        goto L6B1;

    // L598
    for (;;) {
        if (*it_avail16(it) == 0)
            locale_facet_cache_init(it);           // 0x008B6E6D
        if (zero > *it_char16(it))
            goto L63E;
        if (*it_avail16(it) == 0)
            locale_facet_cache_init(it);           // 0x008B6E6D
        if (static_cast<int>(*it_char16(it)) >
            static_cast<int>(zero + 9))
            goto L63E;
        flag49 = 1;
        if (count < 0x24) {
            if (*it_avail16(it) == 0)
                locale_facet_cache_init(it);       // 0x008B6E6D
            if (!(*it_char16(it) == zero && count == 0)) {
                if (*it_avail16(it) == 0)
                    locale_facet_cache_init(it);   // 0x008B6E6D
                *out++ = static_cast<char>(*it_char16(it) - zero) + '0';
                ++count;
            }
        } else {
            ++expCount;
        }
        {
            char *s = sso_data(grouping);
            if (s[gindex] != 0x7F)
                ++s[gindex];
        }
    L67B:
        helper_time_get_008B6E9D(it);              // 0x008B6E9D
        if (std_istreambuf_iterator_equal(it, stream) == 0) // 0x008B6EC6
            continue;
        break;

    L63E:
        if (sso_data(grouping)[gindex] == 0)
            goto L694;
        if (sep == 0)
            goto L694;
        if (*it_avail16(it) == 0)
            locale_facet_cache_init(it);           // 0x008B6E6D
        if (*it_char16(it) != sep)
            goto L694;
        stl_string_runtime_00428320(&grouping, 1, 0); // 0x00428320
        ++gindex;
        goto L67B;
    }

L694:
    if (gindex == 0)
        goto L6B1;
    if (sso_data(grouping)[gindex] > 0) {
        ++gindex;
        goto L6B1;
    }
    foundFlag = 1;

L6B1:
    {
        const char *spec = sso_data(grouping2);
        if (foundFlag != 0)
            goto L703;
    L6C3:
        if (gindex == 0)
            goto L703;
        {
            const signed char cur = *spec;
            if (cur == 0x7F)
                goto L703;
            --gindex;
            if (gindex != 0) {
                if (cur != sso_data(grouping)[gindex])
                    goto L6FF;
            } else if (cur < sso_data(grouping)[0]) {
                goto L6FF;
            }
            if (static_cast<signed char>(spec[1]) > 0)
                ++spec;
            goto L6C3;
        }
    L6FF:
        foundFlag = 1;
    }
L703:
    std_string_assign_n(&grouping, 1, 0);           // 0x00404A90
    goto L7BF;

L718:
    if (std_istreambuf_iterator_equal(it, stream) != 0) // 0x008B6EC6
        goto L7D4;
    // L72A
    for (;;) {
        if (*it_avail16(it) == 0)
            locale_facet_cache_init(it);           // 0x008B6E6D
        {
            const std::uint16_t ch = *it_char16(it);
            if (static_cast<std::uint16_t>(zero) > ch)
                goto L7BF;
        }
        if (*it_avail16(it) == 0)
            locale_facet_cache_init(it);           // 0x008B6E6D
        {
            const std::uint16_t ch = *it_char16(it);
            if (static_cast<int>(ch) > static_cast<int>(zero + 9))
                goto L7BF;
        }
        if (count < 0x24) {
            if (*it_avail16(it) == 0)
                locale_facet_cache_init(it);       // 0x008B6E6D
            if (!(*it_char16(it) == zero && count == 0)) {
                if (*it_avail16(it) == 0)
                    locale_facet_cache_init(it);   // 0x008B6E6D
                *out++ = static_cast<char>(*it_char16(it) - zero) + '0';
                ++count;
            }
        } else {
            ++expCount;
        }
    // L7A2
        flag49 = 1;
        helper_time_get_008B6E9D(it);              // 0x008B6E9D
        if (std_istreambuf_iterator_equal(it, stream) != 0) // 0x008B6EC6
            break;
    }

L7BF:
    if (flag49 != 0 && count == 0)
        *out++ = '0';

L7D4:
    if (std_istreambuf_iterator_equal(it, stream) != 0) // 0x008B6EC6
        goto L818;
    {
        if (*it_avail16(it) == 0)
            locale_facet_cache_init(it);           // 0x008B6E6D
        void **vptr = *reinterpret_cast<void ***>(facet);
        typedef std::uint16_t (*narrow_fn)(void *);
        const std::uint16_t cur = *it_char16(it);
        const std::uint16_t narrowed =
            reinterpret_cast<narrow_fn>(vptr[1])(facet); // [vptr+4], LIKELY ctype::narrow
        if (cur != narrowed)
            goto L818;
    }
    {
        char *p = *reinterpret_cast<char **>(thunk_localeconv_008C6B34()); // 0x008C6B34
        *out++ = *p;
    }
    helper_time_get_008B6E9D(it);                   // 0x008B6E9D

L818:
    {
        if (static_cast<std::uint32_t>(count) != 0)
            goto L8CB;
        // L825
        for (;;) {
            if (*it_avail16(it) == 0)
                locale_facet_cache_init(it);       // 0x008B6E6D
            if (*it_char16(it) != zero)
                break;
            --expCount;
            flag49 = 1;
            helper_time_get_008B6E9D(it);          // 0x008B6E9D
            // L84A
            if (std_istreambuf_iterator_equal(it, stream) == 0) // 0x008B6EC6
                continue;
            break;
        }
    }
    if (expCount < 0) {
        *out++ = '0';
        ++expCount;
    }

L8CB:
    if (std_istreambuf_iterator_equal(it, stream) != 0) // 0x008B6EC6
        goto L8D7;
    // L86A
    for (;;) {
        if (*it_avail16(it) == 0)
            locale_facet_cache_init(it);           // 0x008B6E6D
        if (zero > *it_char16(it))
            break;
        if (*it_avail16(it) == 0)
            locale_facet_cache_init(it);           // 0x008B6E6D
        {
            const std::uint16_t ch = *it_char16(it);
            if (static_cast<int>(ch) > static_cast<int>(zero + 9))
                break;
        }
        if (count < 0x24) {
            if (*it_avail16(it) == 0)
                locale_facet_cache_init(it);       // 0x008B6E6D
            *out++ = static_cast<char>(*it_char16(it) - zero) + '0';
            ++count;
        }
        flag49 = 1;
        helper_time_get_008B6E9D(it);              // 0x008B6E9D
        if (std_istreambuf_iterator_equal(it, stream) != 0) // 0x008B6EC6
            break;
    }

L8D7:
    if (flag49 == 0)
        goto LA7F;
    if (std_istreambuf_iterator_equal(it, stream) != 0) // 0x008B6EC6
        goto LA7F;
    if (*it_avail16(it) == 0)
        locale_facet_cache_init(it);               // 0x008B6E6D
    if (*it_char16(it) !=
            static_cast<std::uint16_t>(std_maklocchr_008B5F15('e', 0, buf8))) // 0x008B5F15
        if (*it_char16(it) !=
            static_cast<std::uint16_t>(std_maklocchr_008B5F15('E', 0, buf8))) // 0x008B5F15
            goto LA7F;

    *out++ = 'e';
    helper_time_get_008B6E9D(it);                  // 0x008B6E9D
    flag49 = 0;
    {
        int temp = 0;                             // ebx
        if (std_istreambuf_iterator_equal(it, stream) == 0) { // 0x008B6EC6
            if (*it_avail16(it) == 0)
                locale_facet_cache_init(it);       // 0x008B6E6D
            if (*it_char16(it) ==
                static_cast<std::uint16_t>(std_maklocchr_008B5F15('+', 0, buf8))) { // 0x008B5F15
                *out = '+';
                goto L9B8;
            }
            if (*it_avail16(it) == 0)
                locale_facet_cache_init(it);       // 0x008B6E6D
            if (*it_char16(it) ==
                static_cast<std::uint16_t>(std_maklocchr_008B5F15('-', 0, buf8))) // 0x008B5F15
                *out = '-';
        L9B8:
            ++out;
            helper_time_get_008B6E9D(it);          // 0x008B6E9D
        }

        if (std_istreambuf_iterator_equal(it, stream) != 0) // 0x008B6EC6
            goto LA73;
        for (;;) {
            if (*it_avail16(it) == 0)
                locale_facet_cache_init(it);       // 0x008B6E6D
            if (*it_char16(it) != zero)
                break;
            flag49 = 1;
            helper_time_get_008B6E9D(it);          // 0x008B6E9D
            if (std_istreambuf_iterator_equal(it, stream) != 0) // 0x008B6EC6
                break;
        }
        if (flag49 != static_cast<char>(temp))
            *out++ = '0';

    LA73:
        for (;;) {
            if (*it_avail16(it) == 0)
                locale_facet_cache_init(it);       // 0x008B6E6D
            {
                const std::uint16_t ch = *it_char16(it);
                if (static_cast<std::uint16_t>(zero) > ch)
                    break;
            }
            if (*it_avail16(it) == 0)
                locale_facet_cache_init(it);       // 0x008B6E6D
            {
                const std::uint16_t ch = *it_char16(it);
                if (static_cast<int>(ch) > static_cast<int>(zero + 9))
                    break;
            }
            if (temp < 8) {
                if (*it_avail16(it) == 0)
                    locale_facet_cache_init(it);   // 0x008B6E6D
                *out++ = static_cast<char>(*it_char16(it) - zero) + '0';
                ++temp;
            }
            flag49 = 1;
            helper_time_get_008B6E9D(it);          // 0x008B6E9D
            if (std_istreambuf_iterator_equal(it, stream) != 0) // 0x008B6EC6
                break;
        }
    }

LA7F:
    {
        char *end = (foundFlag != 0 || flag49 != 0) ? out
                                                   : static_cast<char *>(digits);
        *end = 0;
    }
    std_string_assign_n(&grouping2, 1, 0);          // 0x00404A90
    const int result = expCount;
    __security_check_cookie_report();              // 0x008C6F0F
    return result;
}
// Reads a floating-point field from the istreambuf_iterator `it` into
// `digits`: sign, integer digits (with grouping), decimal point, fraction
// digits and exponent.  `str` is the ios_base (fmtflags at +0x14, locale at
// +0x30); outA/outB are the two caller words the wrappers read back as the
// ldexp exponent and the overflow flag.  Returns the number of characters
// written (or the _Getffldx result in the 0x3000 hexfloat case).  Labels are
// kept from the lift so every branch stays traceable.
// @lift 008B52B9
// @branches 98
// @indirect 2
int helper_num_get_008B52B9(void *self, char *digits, void *first, void *last,
                           void *str, int *outA, [[maybe_unused]] int *outB)
{
    __EH_prolog3_GS(0x60, reinterpret_cast<void *>(0x008F1E81)); // SEH prolog

    void *const stream = last;                     // [ebp-0x60] (arg +0x14)
    const std::uint32_t flags =
        *reinterpret_cast<std::uint32_t *>(static_cast<char *>(str) + 0x14);
    char *out = digits;                            // ebx / [ebp-0x50]
    void *it = first;                              // esi
    char *const savedDigits = digits;               // [ebp-0x68]
    if ((flags & 0x3000) == 0x3000) {               // hexfloat
        const int rc = _Getffldx(self, out, it, stream, str,
                                 reinterpret_cast<int *>(outA)); // 0x008B466D
        __security_check_cookie_report();          // 0x008C6F0F
        return rc;
    }

    void *localeCopy = nullptr;                    // [ebp-0x6C]
    helper_num_get_00429700(str, &localeCopy);     // 0x00429700
    void *facet = msg_bad_cast_004BDA20(localeCopy); // 0x004BDA20
    helper_num_get_0042A0D0(&localeCopy);           // 0x0042A0D0

    string_sso grouping2 = {};                     // [ebp-0x48]
    facet_vcall_slot3_004BD310(facet, &grouping2);  // 0x004BD310

    int count = 0;                                 // [ebp-0x58]
    char foundFlag = 0;                            // [ebp-0x51]
    string_sso grouping = {};                      // [ebp-0x2C]
    int gindex = 0;                                // ebx
    if (num_get__helper_00835760(it, stream) == 0) { // 0x00835760
        if (it_avail(it) == 0)
            helper_time_get_00835550(it);           // 0x00835550
        if (it_char(it) == '+') {
            *out = '+';
            goto L5376;
        }
        if (it_avail(it) == 0)
            helper_time_get_00835550(it);           // 0x00835550
        if (it_char(it) != '-')
            goto L5381;
        *out = '-';
    L5376:
        ++out;
        helper_time_get_00835500(it);               // 0x00835500
    }

L5381:
    char sep = 0;                                  // [ebp-0x52]
    char flag49 = 0;                               // [ebp-0x49]
    count = 0;
    int expCount = 0;                              // [ebp-0x5C]
    {
        const char *s = sso_data(grouping2);
        if (s[0] == 0x7F || s[0] <= 0)
            goto L555B;
    }
    if (grouping2.size == 0) {                      // [ebp-0x38]
        sep = 0;
    } else {
        void **vptr = *reinterpret_cast<void ***>(facet);
        typedef int (*thousands_sep_fn)(void *);
        sep = static_cast<char>(
            reinterpret_cast<thousands_sep_fn>(vptr[2])(facet)); // [vptr+8], LIKELY thousands_sep
    }

    // L53CB
    grouping.capacity = 0xF;
    grouping.size = 0;
    grouping.buf[0] = 0;
    stl_string_runtime_00428C30(&grouping, 1, 0);   // 0x00428C30
    gindex = 0;
    if (num_get__helper_00835760(it, stream) != 0)  // 0x00835760
        goto L54F5;

L53FA:
    if (it_avail(it) == 0)
        helper_time_get_00835550(it);               // 0x00835550
    if (static_cast<signed char>(it_char(it)) < '0')
        goto L5486;
    if (it_avail(it) == 0)
        helper_time_get_00835550(it);               // 0x00835550
    if (static_cast<signed char>(it_char(it)) > '9')
        goto L5486;
    flag49 = 1;
    if (count < 0x24)
        goto L542F;
    ++expCount;
    goto L5463;
L542F:
    if (it_avail(it) == 0)
        helper_time_get_00835550(it);               // 0x00835550
    if (it_char(it) != '0' || count != 0) {
        if (it_avail(it) == 0)
            helper_time_get_00835550(it);           // 0x00835550
        *out++ = it_char(it);
        ++count;
    }
L5463:
    {
        char *s = sso_data(grouping);
        if (s[gindex] != 0x7F)
            ++s[gindex];
    }
    goto L54BF;

L5486:
    if (sso_data(grouping)[gindex] == 0)
        goto L54D8;
    if (sep == 0)
        goto L54D8;
    if (it_avail(it) == 0)
        helper_time_get_00835550(it);               // 0x00835550
    if (it_char(it) != sep)
        goto L54D8;
    stl_string_runtime_00428320(&grouping, gindex, 0); // 0x00428320
    ++gindex;

L54BF:
    helper_time_get_00835500(it);                   // 0x00835500
    if (num_get__helper_00835760(it, stream) == 0)  // 0x00835760
        goto L53FA;

L54D8:
    if (gindex != 0) {
        if (sso_data(grouping)[gindex] > 0) {
            ++gindex;
            goto L54F5;
        }
    }
    foundFlag = 1;

L54F5:
    {
        const char *spec = sso_data(grouping2);
        if (foundFlag != 0)
            goto L5547;
    L5507:
        if (gindex == 0)
            goto L5547;
        {
            const signed char cur = *spec;
            if (cur == 0x7F)
                goto L5547;
            --gindex;
            if (gindex != 0) {
                if (cur != sso_data(grouping)[gindex])
                    goto L5543;
            } else if (cur < sso_data(grouping)[0]) {
                goto L5543;
            }
            if (static_cast<signed char>(spec[1]) > 0)
                ++spec;
            goto L5507;
        }
    L5543:
        foundFlag = 1;
    }
L5547:
    std_string_assign_n(&grouping, 1, 0);           // 0x00404A90
    goto L55EB;

L555B:
    if (num_get__helper_00835760(it, stream) != 0)  // 0x00835760
        goto L5600;
L556D:
    if (it_avail(it) == 0)
        helper_time_get_00835550(it);               // 0x00835550
    if (static_cast<signed char>(it_char(it)) < '0')
        goto L55EB;
    if (it_avail(it) == 0)
        helper_time_get_00835550(it);               // 0x00835550
    if (static_cast<signed char>(it_char(it)) > '9')
        goto L55EB;
    if (count < 0x24)
        goto L559E;
    ++expCount;
    goto L55D2;
L559E:
    if (it_avail(it) == 0)
        helper_time_get_00835550(it);               // 0x00835550
    if (it_char(it) != '0' || count != 0) {
        if (it_avail(it) == 0)
            helper_time_get_00835550(it);           // 0x00835550
        *out++ = it_char(it);
        ++count;
    }
L55D2:
    flag49 = 1;
    helper_time_get_00835500(it);                   // 0x00835500
    if (num_get__helper_00835760(it, stream) == 0)  // 0x00835760
        goto L556D;

L55EB:
    if (flag49 != 0 && count == 0)
        *out++ = '0';

L5600:
    if (num_get__helper_00835760(it, stream) != 0)  // 0x00835760
        goto L5641;
    if (it_avail(it) == 0)
        helper_time_get_00835550(it);               // 0x00835550
    {
        void **vptr = *reinterpret_cast<void ***>(facet);
        typedef char (*narrow_fn)(void *);
        const char cur = it_char(it);
        const char narrowed =
            reinterpret_cast<narrow_fn>(vptr[1])(facet); // [vptr+4], LIKELY ctype::narrow
        if (cur != narrowed)
            goto L5641;
    }
    {
        char *p = *reinterpret_cast<char **>(thunk_localeconv_008C6B34()); // 0x008C6B34
        *out++ = *p;
    }
    helper_time_get_00835500(it);                   // 0x00835500

L5641:
    if (count != 0)
        goto L568B;
L566D:
    if (num_get__helper_00835760(it, stream) == 0) { // 0x00835760
        if (it_avail(it) == 0)
            helper_time_get_00835550(it);           // 0x00835550
        if (it_char(it) != '0')
            goto L5679;
        --expCount;
        flag49 = 1;
        helper_time_get_00835500(it);               // 0x00835500
        goto L566D;
    }
L5679:
    if (expCount >= 0)
        goto L568B;
    *out++ = '0';
    ++expCount;

L568B:
    if (num_get__helper_00835760(it, stream) != 0) { // 0x00835760
        goto L56F5;
    }
    {
        int temp = count;                          // ebx
        for (;;) {
            if (it_avail(it) == 0)
                helper_time_get_00835550(it);       // 0x00835550
            if (static_cast<signed char>(it_char(it)) < '0')
                break;
            if (it_avail(it) == 0)
                helper_time_get_00835550(it);       // 0x00835550
            if (static_cast<signed char>(it_char(it)) > '9')
                break;
            if (temp < 0x24) {
                if (it_avail(it) == 0)
                    helper_time_get_00835550(it);   // 0x00835550
                *out++ = it_char(it);
                ++temp;
            }
            flag49 = 1;
            helper_time_get_00835500(it);           // 0x00835500
            if (num_get__helper_00835760(it, stream) != 0) // 0x00835760
                break;
        }
    }

L56F5:
    if (flag49 == 0)
        goto L583A;
    if (num_get__helper_00835760(it, stream) != 0)  // 0x00835760
        goto L583A;
    if (it_avail(it) == 0)
        helper_time_get_00835550(it);               // 0x00835550
    if (it_char(it) != 'e' && it_char(it) != 'E')
        goto L583A;

    *out++ = 'e';
    helper_time_get_00835500(it);                   // 0x00835500
    flag49 = 0;
    {
        int temp = 0;                              // ebx
        if (num_get__helper_00835760(it, stream) == 0) { // 0x00835760
            if (it_avail(it) == 0)
                helper_time_get_00835550(it);       // 0x00835550
            if (it_char(it) == '+') {
                *out = '+';
                goto L578C;
            }
            if (it_avail(it) == 0)
                helper_time_get_00835550(it);       // 0x00835550
            if (it_char(it) == '-')
                *out = '-';
        L578C:
            ++out;
            helper_time_get_00835500(it);           // 0x00835500
        }

        if (num_get__helper_00835760(it, stream) != 0) // 0x00835760
            goto L582E;
        for (;;) {
            if (it_avail(it) == 0)
                helper_time_get_00835550(it);       // 0x00835550
            if (it_char(it) != '0')
                break;
            flag49 = 1;
            helper_time_get_00835500(it);           // 0x00835500
            if (num_get__helper_00835760(it, stream) != 0) // 0x00835760
                goto L57CF;
        }
    L57CF:
        if (flag49 != static_cast<char>(temp))
            *out++ = '0';
    L582E:
        if (num_get__helper_00835760(it, stream) == 0) { // 0x00835760
            for (;;) {
                if (it_avail(it) == 0)
                    helper_time_get_00835550(it);   // 0x00835550
                if (static_cast<signed char>(it_char(it)) < '0')
                    break;
                if (it_avail(it) == 0)
                    helper_time_get_00835550(it);   // 0x00835550
                if (static_cast<signed char>(it_char(it)) > '9')
                    break;
                if (temp < 8) {
                    if (it_avail(it) == 0)
                        helper_time_get_00835550(it); // 0x00835550
                    *out++ = it_char(it);
                    ++temp;
                }
                flag49 = 1;
                helper_time_get_00835500(it);       // 0x00835500
                if (num_get__helper_00835760(it, stream) != 0) // 0x00835760
                    break;
            }
        }
    }

L583A:
    {
        char *end = (foundFlag != 0 || flag49 != 0) ? out : savedDigits;
        *end = 0;
    }
    std_string_assign_n(&grouping2, 1, 0);          // 0x00404A90
    const int result = expCount;
    __security_check_cookie_report();              // 0x008C6F0F
    return result;
}
// ---------------------------------------------------------------------------
// num_get<char/wchar_t/unsigned short> facet constructors.
// ---------------------------------------------------------------------------
// num_get facet constructor: when *out is empty, allocate a 0x10-byte facet,
// build its locale representation (00429990), install the num_get vtable and
// cache two words at +8/+0xC from 0x008B3631.  The lift brackets the body with
// 0x008C6E5C / 0x008C6EFB (lockit init/done).  ret 0.
// @lift 008B3E79
// @this esi
// @class locale_facet16
// @branches 5
// @indirect 0
void num_get_char_ctor(void **out, void *locale)
{
    lockit_init(0x28, reinterpret_cast<void *>(0x008F1F33)); // 0x008C6E5C
    locale_facet16 *facet = nullptr;                // [ebp-0x10]
    bool constructed = false;                      // [ebp-0x10] & 1
    void *tmp = nullptr;                           // [ebp-0x34]
    if (out != nullptr && *out == nullptr) {
        facet = static_cast<locale_facet16 *>(operator_new(0x10)); // 0x00830CA0
        if (facet != nullptr) {
            int *impl = *reinterpret_cast<int **>(locale);
            int *loc = (impl[6] != 0) ? reinterpret_cast<int *>(impl[6])
                                      : impl + 7;  // +0x18 else +0x1C
            locale_tmp_ctor(&tmp, loc);             // 0x00429990
            constructed = true;
            facet->field_04 = 0;
            *reinterpret_cast<void **>(facet) =
                reinterpret_cast<void *>(0x009448FC); // num_get<char> vtable
            const long long v = crt_getcoll_008B3631(); // 0x008B3631 (eax:edx)
            facet->field_08 = static_cast<std::uint32_t>(v);
            facet->field_0C = static_cast<std::uint32_t>(v >> 32);
        }
        *out = facet;
        if (constructed)
            locale_tmp_dtor(&tmp);                 // 0x00429A60
    }
    lockit_done(4);                                // 0x008C6EFB
}
// @lift 008B7102
// @this esi
// @class locale_facet16
// @branches 5
// @indirect 0
void num_get_wchar_ctor(void **out, void *locale)
{
    lockit_init(0x28, reinterpret_cast<void *>(0x008F1F33)); // 0x008C6E5C
    locale_facet16 *facet = nullptr;
    bool constructed = false;
    void *tmp = nullptr;
    if (out != nullptr && *out == nullptr) {
        facet = static_cast<locale_facet16 *>(operator_new(0x10)); // 0x00830CA0
        if (facet != nullptr) {
            int *impl = *reinterpret_cast<int **>(locale);
            int *loc = (impl[6] != 0) ? reinterpret_cast<int *>(impl[6])
                                      : impl + 7;
            locale_tmp_ctor(&tmp, loc);             // 0x00429990
            constructed = true;
            facet->field_04 = 0;
            *reinterpret_cast<void **>(facet) =
                reinterpret_cast<void *>(0x00944B3C); // num_get<wchar_t> vtable
            const long long v = crt_getcoll_008B3631(); // 0x008B3631
            facet->field_08 = static_cast<std::uint32_t>(v);
            facet->field_0C = static_cast<std::uint32_t>(v >> 32);
        }
        *out = facet;
        if (constructed)
            locale_tmp_dtor(&tmp);                 // 0x00429A60
    }
    lockit_done(4);                                // 0x008C6EFB
}
// @lift 008B746A
// @this esi
// @class locale_facet16
// @branches 5
// @indirect 0
void num_get_ushort_ctor(void **out, void *locale)
{
    lockit_init(0x28, reinterpret_cast<void *>(0x008F1F33)); // 0x008C6E5C
    locale_facet16 *facet = nullptr;
    bool constructed = false;
    void *tmp = nullptr;
    if (out != nullptr && *out == nullptr) {
        facet = static_cast<locale_facet16 *>(operator_new(0x10)); // 0x00830CA0
        if (facet != nullptr) {
            int *impl = *reinterpret_cast<int **>(locale);
            int *loc = (impl[6] != 0) ? reinterpret_cast<int *>(impl[6])
                                      : impl + 7;
            locale_tmp_ctor(&tmp, loc);             // 0x00429990
            constructed = true;
            facet->field_04 = 0;
            *reinterpret_cast<void **>(facet) =
                reinterpret_cast<void *>(0x00944C0C); // num_get<unsigned short> vtable
            const long long v = crt_getcoll_008B3631(); // 0x008B3631
            facet->field_08 = static_cast<std::uint32_t>(v);
            facet->field_0C = static_cast<std::uint32_t>(v >> 32);
        }
        *out = facet;
        if (constructed)
            locale_tmp_dtor(&tmp);                 // 0x00429A60
    }
    lockit_done(4);                                // 0x008C6EFB
}
// Floating-point text converter behind the do_get float rows: parses the text
// with the CRT strtod core (0x008C6B46), then scales by the decimal exponent in
// p10 with a power-of-ten loop (LIKELY 10.0 at 0x00A177E0; the x87 stack
// choreography is folded into the multiply/divide form).  p14 receives a CRT
// status word.  Returns the value in st(0) (double).
// @lift 008B5CF6
// @branches 3
// @indirect 0
double helper_num_get_008B5CF6(const char *s, char **end, int p10, int *status)
{
    const int savedErrno = *errno_thunk();             // 0x008C6B58
    *errno_thunk() = 0;                                // 0x008C6B58
    double value = thunk_strtod_008C6B46(s, end);      // 0x008C6B46
    *status = *errno_thunk();                          // 0x008C6B58
    *errno_thunk() = savedErrno;                       // 0x008C6B58
    if (p10 > 0) {
        while (p10-- > 0)
            value *= 10.0;                         // LIKELY
    } else {
        while (p10++ < 0)
            value /= 10.0;                         // LIKELY
    }
    return value;
}
// ---------------------------------------------------------------------------
// istreambuf_iterator helpers and the shared integer converter.
// ---------------------------------------------------------------------------
// istreambuf_iterator equality.  Each iterator is (streambuf at +0, loaded
// flag at +4, current char at +5); an unloaded iterator is filled first (fast
// path from the get area, otherwise the virtual uflow at [vptr+0x18]), then the
// result is 1 when both are null or both non-null (the lift's exact test, not
// the textbook "both at end").
// @lift 00835760
// @this edi
// @class istreambuf_iterator_facsimile
// @branches 13
// @indirect 2
int num_get__helper_00835760(void *a, void *b)
{
    istreambuf_iterator_facsimile *lhs =
        static_cast<istreambuf_iterator_facsimile *>(a);
    istreambuf_iterator_facsimile *rhs =
        static_cast<istreambuf_iterator_facsimile *>(b);

    for (int side = 0; side < 2; ++side) {
        istreambuf_iterator_facsimile *it = (side == 0) ? lhs : rhs;
        if (it->loaded != 0)
            continue;
        void *sb = *reinterpret_cast<void **>(it);
        if (sb != nullptr) {
            char **cur = *reinterpret_cast<char ***>(static_cast<char *>(sb) + 0x20);
            int *lim = *reinterpret_cast<int **>(static_cast<char *>(sb) + 0x30);
            int ch;
            if (cur != nullptr && lim != nullptr && *lim > 0) {
                ch = *reinterpret_cast<unsigned char *>(*cur); // LIKELY get area
            } else {
                void **vptr = *reinterpret_cast<void ***>(sb);
                typedef int (*uflow_fn)(void *);
                ch = reinterpret_cast<uflow_fn>(vptr[6])(sb); // [vptr+0x18]
            }
            if (ch != -1) {
                it->ch = static_cast<char>(ch);
            } else {
                *reinterpret_cast<void **>(it) = nullptr;
            }
        }
        it->loaded = 1;
    }

    const bool aEnd = *reinterpret_cast<void **>(lhs) == nullptr;
    const bool bEnd = *reinterpret_cast<void **>(rhs) == nullptr;
    return (aEnd == bEnd) ? 1 : 0;
}
// The shared signed integer converter (_Stolx-shaped): skips leading space,
// takes one sign into the byte slot at [ebp+0xF] (an argument-area byte, kept
// as `sign` here), converts with __Stoulx, resets the end pointer when nothing
// was consumed, range-checks against INT_MAX/INT_MIN and reports ERANGE
// (errno 0x22) through `overflow` when out of range.
// @lift 008B3AA6
// @branches 12
// @indirect 0
long helper_num_get_008B3AA6(const char *s, char **end, int base, int *overflow)
{
    char **endPtr = (end != nullptr) ? end : const_cast<char **>(&s); // edi
    const char *p = s;                             // ebx
    const char *scan = s;                          // esi
    int ch = static_cast<unsigned char>(*scan);
    while (thunk_isspace_008C6F90(ch) != 0) {       // 0x008C6F90
        ++scan;
        ch = static_cast<unsigned char>(*scan);
    }
    char sign = '+';
    if (ch == '-')
        sign = '-';
    else if (ch != '+')
        sign = '+';
    if (ch == '-' || ch == '+')
        ++scan;

    const unsigned long value = __Stoulx(scan, endPtr, base, overflow); // 0x008B5D5F
    if (scan == *endPtr)
        *endPtr = const_cast<char *>(p);
    const long v = static_cast<long>(value);
    if (p == *endPtr && v != 0) {
        // fall through to the range error
    } else {
        if (sign == '+' && static_cast<unsigned long>(v) > 0x7FFFFFFFu)
            goto range_error;
        if (sign != '-')
            return v;
        if (static_cast<unsigned long>(v) <= 0x80000000u)
            return -v;
    }
range_error:
    *errno_thunk() = 0x22;                         // ERANGE, 0x008C6B58
    if (overflow != nullptr)
        *overflow = 1;
    return static_cast<long>(0x7FFFFFFF) + ((sign == '-') ? 1 : 0);
}
// Copies characters from an istreambuf_iterator passed by value (streambuf at
// [ebp+8], loaded flag at [ebp+0xC], char at [ebp+0xD]) to `dest` until it
// equals the end iterator at [ebp+0x10]; returns the advanced destination.
// The fast path uses the get area ([sb+0x20] current slot, [sb+0x30] limit);
// otherwise the virtual underflow / overflow at vptr slots 6 / 7 run.
// @lift 00835370
// @branches 11
// @indirect 2
char *helper_num_get_00835370(char *dest, istreambuf_iterator_facsimile first,
                              istreambuf_iterator_facsimile last)
{
    char *out = dest;                              // esi
    if (num_get__helper_00835760(&first, &last) != 0) // 0x00835760
        return out;
    for (;;) {
        if (first.loaded == 0) {
            void *sb = *reinterpret_cast<void **>(&first);
            if (sb != nullptr) {
                char **cur = *reinterpret_cast<char ***>(static_cast<char *>(sb) + 0x20);
                int *lim = *reinterpret_cast<int **>(static_cast<char *>(sb) + 0x30);
                int ch;
                if (cur != nullptr && lim != nullptr && *lim > 0) {
                    ch = *reinterpret_cast<unsigned char *>(*cur);
                } else {
                    void **vptr = *reinterpret_cast<void ***>(sb);
                    typedef int (*uflow_fn)(void *);
                    ch = reinterpret_cast<uflow_fn>(vptr[6])(sb); // [vptr+0x18]
                }
                if (ch != -1)
                    first.ch = static_cast<char>(ch);
                else
                    *reinterpret_cast<void **>(&first) = nullptr;
            }
            first.loaded = 1;
        }
        *out++ = first.ch;

        {
            void *sb = *reinterpret_cast<void **>(&first);
            if (sb != nullptr) {
                char **cur = *reinterpret_cast<char ***>(static_cast<char *>(sb) + 0x20);
                int *lim = *reinterpret_cast<int **>(static_cast<char *>(sb) + 0x30);
                int ch;
                if (cur != nullptr && lim != nullptr && *lim > 0) {
                    --*lim;
                    ch = *reinterpret_cast<unsigned char *>((*cur)++);
                } else {
                    void **vptr = *reinterpret_cast<void ***>(sb);
                    typedef int (*overflow_fn)(void *);
                    ch = reinterpret_cast<overflow_fn>(vptr[7])(sb); // [vptr+0x1C]
                }
                if (ch == -1) {
                    *reinterpret_cast<void **>(&first) = nullptr;
                    first.loaded = 1;
                } else {
                    first.loaded = 0;
                }
            } else {
                *reinterpret_cast<void **>(&first) = nullptr;
                first.loaded = 1;
            }
        }
        if (num_get__helper_00835760(&first, &last) != 0) // 0x00835760
            return out;
    }
}
    }
}
