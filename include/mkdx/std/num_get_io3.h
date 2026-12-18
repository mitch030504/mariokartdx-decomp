#pragma once
// ---------------------------------------------------------------------------
// num_get_io3.h - continuation of the num_get<char> / num_get<wchar_t>
// reconstruction (B04-std).  Offsets are guest byte offsets; roles are
// CONFIRMED only where the lift shows them, otherwise LIKELY / not established.
// ---------------------------------------------------------------------------
#include "std_common.h"
namespace mkdx {
    namespace stdx {
// std::string facsimile (MSVC 8, 28 bytes): 16-byte SSO area, size at +0x10,
// capacity at +0x14.  Repeated from the cont-io2 header so this directory is
// self-contained.
struct string_sso {
    char buf[16];              // +0x00  inline buffer, or heap pointer
    std::uint32_t size;        // +0x10
    std::uint32_t capacity;    // +0x14
};
// 0x10-byte locale-facet representation allocated by the num_get/num_put
// constructors (vptr + three words).
struct locale_facet16 {
    void *vptr;               // +0x00
    std::uint32_t field_04;   // +0x04
    std::uint32_t field_08;   // +0x08
    std::uint32_t field_0C;   // +0x0C
};
// istreambuf_iterator facsimile: streambuf, loaded flag, current char.
struct istreambuf_iterator_facsimile {
    void *sb;                 // +0 (zero offset: not in the checker's table)
    char loaded;              // +0x04
    char ch;                  // +0x05
};
// String-shaped object the helpers 0x008B9EEC / 0x008BAF1A operate on.  The
// layout matches basic_string<unsigned short> (LIKELY): +0x10 size, +0x14
// capacity with an 8-element inline buffer (16 bytes at +0).
struct num_get_char_buffer {
    std::uint32_t field_00;    // +0x00  heap data pointer when field_14 >= 8
    std::uint32_t field_04;    // +0x04
    std::uint32_t field_08;    // +0x08
    std::uint32_t field_0C;    // +0x0C
    std::int32_t field_10;     // +0x10  index written by the helper
    std::int32_t field_14;     // +0x14  capacity (< 8 means inline buffer)
};
// --- out-of-batch callees ----------------------------------------------------
double thunk_ldexp_008C6FA8(double value, int exponent); // 0x008C6FA8
void sub_8B2F71(void *self, int arg);                     // 0x008B2F71
void sub_8B2F99(void *self, void *arg);                   // 0x008B2F99
void length_error__vtable_init_008B2BC6(void *msg);       // 0x008B2BC6
int stl_string_runtime_0040FF00(int index, int pad);      // 0x0040FF00
void mem_fill_0074DDA0(void *self, int first, int index, int value); // 0x0074DDA0
int wstring_grow(int index, int fill);                    // 0x008B8FB4
void alias_of_mem_fill_006001B0_008B6C87(void *self, int first, int index, int value); // 0x008B6C87
void std_string_assign_n(string_sso *s, std::uint32_t n, char c); // 0x00404A90
// --- this continuation ------------------------------------------------------
float helper_num_get_008B3D49(float value, int exponent); // 0x008B3D49
void helper_num_get_0042A0D0(void *localeRef);            // 0x0042A0D0
num_get_char_buffer *helper_num_get_008B9EEC(num_get_char_buffer *self,
                                            std::int32_t index, std::int32_t value); // 0x008B9EEC
num_get_char_buffer *helper_num_get_008BAF1A(num_get_char_buffer *self,
                                            std::int32_t index, std::int32_t value); // 0x008BAF1A
// Split grouping-parser fragments: mid-function entries of the char _Getifld
// parser.  They are reconstructed as helpers over the caller's values (frame
// locals passed by reference), not as standalone functions with their own ABI.
void helper_num_get_008B5507(string_sso &grouping, char &foundFlag, char &guard,
                             int count, const char *groupingSpec, int cleanupCount); // 0x008B5507
void helper_num_get_008BC6C3(string_sso &grouping, char &foundFlag, char &guard,
                             int count, const char *groupingSpec); // 0x008BC6C3
void helper_num_get_008BD59E(string_sso &grouping, char &foundFlag, char &guard,
                             int count, const char *groupingSpec); // 0x008BD59E
void helper_num_get_008B55EB();  // 0x008B55EB  (tail target, reconstructed below)
void helper_num_get_008BC7BF();  // 0x008BC7BF  (tail target, reconstructed below)
void helper_num_get_008BD69A();  // 0x008BD69A  (tail target, reconstructed below)
// --- do_get family shared callees -------------------------------------------
void *helper_num_get_00429700(void *self, void **out);   // 0x00429700
void __EH_prolog3_GS(std::uint32_t frame, void *handler); // 0x008C6EC5
void __security_check_cookie_report();                   // 0x008C6F0F (cookie in ecx)
void __security_check_cookie();                          // 0x008C68A1 (cookie in ecx)
// 0x008BC06E - _Getifld-shaped integer field reader (its symbol-map name is a
// placeholder string).  Returns the base; writes the digit text to `ac`.
int msg_0123456789abcdefabcdef_008BC06E(void *self, char *ac, void *first,
                                       void *last, void *facet, void *locale,
                                       void *out);
unsigned long __Stoulx(const char *start, char **end, int base, int *status = nullptr); // 0x008B5D5F
long helper_num_get_008B3AA6(const char *s, char **end, int base, int *overflow = nullptr); // 0x008B3AA6
int thunk_isspace_008C6F90(int ch);                       // 0x008C6F90
long long crt_stollx_008C614F(const char *s, char **end, int base);       // 0x008C614F
unsigned long long __Stoullx(const char *s, char **end, int base);        // 0x008C6212
int num_get__helper_00835760(void *first, void *last);                    // 0x00835760
float helper_num_get_008B3A84(void *buf, void **end, int base);          // 0x008B3A84
double helper_num_get_008B5CF6(void *buf, void **end, int base);         // 0x008B5CF6
double tail_helper_num_get_008b5cf6_008C6416(void *buf, void **end, int base); // 0x008C6416
int msg_0123456789abcdefabcdef_008BCF49(void *self, char *ac, void *first, void *last,
                           void *facet, void *locale, void *out);  // 0x008BCF49
int helper_num_get_008B52B9(void *self, char *buf, void *first, void *last,
                           void *localeWord, int *exponent, int *overflow); // 0x008B52B9
int helper_num_get_008BC40D(void *self, char *buf, void *first, void *last,
                           void *localeWord, int *exponent, int *overflow); // 0x008BC40D
int helper_num_get_008BD2E8(void *self, char *buf, void *first, void *last,
                           void *localeWord, int *exponent, int *overflow); // 0x008BD2E8
int _Getffldx(void *self, char *buf, void *it, void *stream, void *str, int *outA); // 0x008B466D
void *msg_bad_cast_004BDA20(void *locale);               // 0x004BDA20
void facet_vcall_slot3_004BD310(void *facet, void *out);  // 0x004BD310
void stl_string_runtime_00428C30(void *s, int n, int c);  // 0x00428C30
void stl_string_runtime_00428320(void *s, int n, int c);  // 0x00428320
void helper_time_get_00835500(void *it);                 // 0x00835500
void helper_time_get_00835550(void *it);                 // 0x00835550
void *thunk_localeconv_008C6B34();                       // 0x008C6B34
void lockit_init(int slot, void *handler);               // 0x008C6E5C
void lockit_done(int slot);                              // 0x008C6EFB
int *errno_thunk();                                     // 0x008C6B58
void locale_tmp_ctor(void *out, void *loc);              // 0x00429990
void locale_tmp_dtor(void *self);                        // 0x00429A60
long long crt_getcoll_008B3631();                        // 0x008B3631
double thunk_strtod_008C6B46(const char *s, char **end); // 0x008C6B46
void *thunk_memchr_008C6B2E(const void *s, int ch, std::size_t n); // 0x008C6B2E
std::size_t thunk_strcspn_008C6B3A(const char *s, const char *reject); // 0x008C6B3A
int std_maklocchr_008B5F15(int ch, int arg2, void *out);  // 0x008B5F15
void locale_facet_cache_init(void *it);                  // 0x008B6E6D
void helper_time_get_008B6E9D(void *it);                 // 0x008B6E9D
int std_istreambuf_iterator_equal(void *first, void *last); // 0x008B6EC6 (already above)
void msg_0123456789abcdef_008BA011(void *bufObj, char *digits, void *it, void *stream, void *str, void *outWord); // 0x008BA011
void msg_0123456789abcdef_008BA707(void *bufObj, char *digits, void *it, void *stream, void *str, void *outWord); // 0x008BA707
void *msg_bad_cast_008B82E8(void *locale);               // 0x008B82E8
void *msg_bad_cast_008B7E00(void *locale);               // 0x008B7E00
void std_grouping_008B8F69(void *locinfo, void *out);    // 0x008B8F69
void num_get_char_ctor(void **out, void *locale);        // 0x008B3E79
void num_get_wchar_ctor(void **out, void *locale);       // 0x008B7102
void num_get_ushort_ctor(void **out, void *locale);      // 0x008B746A
double helper_num_get_008B5CF6(const char *s, char **end, int p10, int *status); // 0x008B5CF6
char *helper_num_get_00835370(char *dest, istreambuf_iterator_facsimile first,
                              istreambuf_iterator_facsimile last); // 0x00835370
void num_get_bool_get(void *self, int *outIter, int &firstA, int &firstB,
                      int &lastA, int &lastB, void *str, int *err,
                      char *boolOut);                            // 0x008B5866
void *get_field_0x10_004BD070(void *facet, void *out);   // 0x004BD070
void *get_field_0x14_004BD090(void *facet, void *out);   // 0x004BD090
void msg_invalid_string_position_00403AB0(void *str, void *data, int n, int pos); // 0x00403AB0
int helper_time_get_008B4C3A(int firstA, int lastA, int n, const char *data); // 0x008B4C3A
int _Getifld(void *self, char *ac, void *first, void *last, void *localeField,
             void *out1, void *out2);                        // 0x008B434B
int helper_num_get_008BC40D(void *bufObj, char *digits, void *it, void *stream,
                           void *str, void *outWord, void *p20); // 0x008BC40D
int helper_num_get_008BD2E8(void *self, char *digits, void *first, void *last,
                           void *str, int *outA, int *outB); // 0x008BD2E8
// do_get instantiations of the num_get<char>/<wchar_t> vtables.
// Stack slots: outIter, firstA, firstB, lastA, lastB, localeWord, err, valOut
// (the iterator slot names are positional, LIKELY first/last; ret 0x20).
void num_get_char_short_get(void *self, int *outIter, int &firstA, int &firstB,
                            int &lastA, int &lastB, void *localeWord, int *err,
                            short *valOut);                       // 0x008BE058
void num_get_char_int_get(void *self, int *outIter, int &firstA, int &firstB,
                          int &lastA, int &lastB, void *localeWord, int *err,
                          int *valOut);                           // 0x008BE127
void num_get_wchar_short_get(void *self, int *outIter, int &firstA, int &firstB,
                             int &lastA, int &lastB, void *localeWord, int *err,
                             short *valOut);                      // 0x008BED3D
void num_get_wchar_int_get(void *self, int *outIter, int &firstA, int &firstB,
                           int &lastA, int &lastB, void *localeWord, int *err,
                           int *valOut);                          // 0x008BEE0C
void num_get_char_long_get(void *self, int *outIter, int &firstA, int &firstB,
                           int &lastA, int &lastB, void *localeWord, int *err,
                           long *valOut);                          // 0x008BE1F2
void num_get_char_ulong_get(void *self, int *outIter, int &firstA, int &firstB,
                            int &lastA, int &lastB, void *localeWord, int *err,
                            unsigned long *valOut);                // 0x008BE2A0
void num_get_char_ptr_get(void *self, int *outIter, int &firstA, int &firstB,
                          int &lastA, int &lastB, void *localeWord, int *err,
                          int *valOut);                            // 0x008BE700
void num_get_wchar_long_get(void *self, int *outIter, int &firstA, int &firstB,
                            int &lastA, int &lastB, void *localeWord, int *err,
                            long *valOut);                         // 0x008BEED7
void num_get_wchar_ulong_get(void *self, int *outIter, int &firstA, int &firstB,
                             int &lastA, int &lastB, void *localeWord, int *err,
                             unsigned long *valOut);               // 0x008BEF85
void num_get_wchar_ptr_get(void *self, int *outIter, int &firstA, int &firstB,
                           int &lastA, int &lastB, void *localeWord, int *err,
                           int *valOut);                           // 0x008BF3E5
void num_get_char_llong_get(void *self, int *outIter, int &firstA, int &firstB,
                             int &lastA, int &lastB, void *localeWord, int *err,
                             long long *valOut);                     // 0x008BE34E
void num_get_char_ullong_get(void *self, int *outIter, int &firstA, int &firstB,
                             int &lastA, int &lastB, void *localeWord, int *err,
                             unsigned long long *valOut);            // 0x008BE405
void num_get_wchar_llong_get(void *self, int *outIter, int &firstA, int &firstB,
                             int &lastA, int &lastB, void *localeWord, int *err,
                             long long *valOut);                     // 0x008BF033
void num_get_wchar_ullong_get(void *self, int *outIter, int &firstA, int &firstB,
                              int &lastA, int &lastB, void *localeWord, int *err,
                              unsigned long long *valOut);           // 0x008BF0EA
void num_get_char_double_get(void *self, int *outIter, int &firstA, int &firstB,
                             int &lastA, int &lastB, void *localeWord, int *err,
                             double *valOut);                     // 0x008B5AD5
void num_get_char_ldouble_get_b(void *self, int *outIter, int &firstA, int &firstB,
                                int &lastA, int &lastB, void *localeWord, int *err,
                                double *valOut);                  // 0x008B5B97
void num_get_wchar_double_get(void *self, int *outIter, int &firstA, int &firstB,
                              int &lastA, int &lastB, void *localeWord, int *err,
                              double *valOut);                    // 0x008BE57C
void num_get_wchar_ldouble_get_b(void *self, int *outIter, int &firstA, int &firstB,
                                 int &lastA, int &lastB, void *localeWord, int *err,
                                 double *valOut);                 // 0x008BE63E
void num_get_ushort_double_get(void *self, int *outIter, int &firstA, int &firstB,
                               int &lastA, int &lastB, void *localeWord, int *err,
                               double *valOut);                   // 0x008BF261
void num_get_ushort_ldouble_get_b(void *self, int *outIter, int &firstA, int &firstB,
                                  int &lastA, int &lastB, void *localeWord, int *err,
                                  double *valOut);                // 0x008BF323
void num_get_char_float_get(void *self, int *outIter, int &firstA, int &firstB,
                            int &lastA, int &lastB, void *localeWord, int *err,
                            float *valOut);                       // 0x008B5A15
void num_get_wchar_float_get(void *self, int *outIter, int &firstA, int &firstB,
                             int &lastA, int &lastB, void *localeWord, int *err,
                             float *valOut);                      // 0x008BE4BC
void num_get_ushort_float_get(void *self, int *outIter, int &firstA, int &firstB,
                              int &lastA, int &lastB, void *localeWord, int *err,
                              float *valOut);                     // 0x008BF1A1
    }
}
