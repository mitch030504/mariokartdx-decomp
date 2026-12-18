#pragma once
#include "std_common.h"
namespace mkdx {
    namespace stdx {
// Shared pieces of the num_get<char> vtable family (vtable 0x009448FC).
// The do_get overloads read a number from an istreambuf_iterator pair with
// _Getifld and convert it with __Stoulx / strtol-like helpers, then set the
// ios_base state word and store the value.
void __EH_prolog3_GS(std::uint32_t frame, void *handler); // 0x008C6EC5
void __security_check_cookie_report(void *);              // 0x008C6F0F
void *helper_num_get_00429700(void *self, void **out);    // 0x00429700
void helper_num_get_0042A0D0(void *obj);                  // 0x0042A0D0
int _Getifld(void *self, char *ac, void *first, void *last, int localeField, void *out1, void *out2); // 0x008B434B
unsigned long __Stoulx(const char *start, char **end, int base, const void *grouping); // 0x008B5D5F
int num_get__helper_00835760(void *first, void *last);    // 0x00835760
int helper_num_get_008B3AA6(const char *s, char **end, int base, const char *grouping = nullptr); // 0x008B3AA6
long long crt_stollx_008C614F(const char *s, char **end, int base); // 0x008C614F
unsigned long long __Stoullx(const char *s, char **end, int base); // 0x008C6212
// This continuation.
void num_get_char_ushort_get(void *self, int *outIter,
                             int &firstA, int &firstB, int &lastA, int &lastB,
                             void *localeWord, int *err,
                             unsigned short *valOut); // 0x008B4D9F
void num_get_char_ulong_get(void *self, int *outIter,
                            int &firstA, int &firstB, int &lastA, int &lastB,
                            void *localeWord, int *err,
                            unsigned long *valOut);   // 0x008B4E6E
void num_get_char_long_get(void *self, int *outIter,
                           int &firstA, int &firstB, int &lastA, int &lastB,
                           void *localeWord, int *err,
                           long *valOut);             // 0x008B4F39
void num_get_char_ulong_get_b(void *self, int *outIter,
                              int &firstA, int &firstB, int &lastA, int &lastB,
                              void *localeWord, int *err,
                              unsigned long *valOut); // 0x008B4FE7
void num_get_char_llong_get(void *self, int *outIter,
                            int &firstA, int &firstB, int &lastA, int &lastB,
                            void *localeWord, int *err,
                            long long *valOut);       // 0x008B5095
void num_get_char_ullong_get(void *self, int *outIter,
                             int &firstA, int &firstB, int &lastA, int &lastB,
                             void *localeWord, int *err,
                             unsigned long long *valOut); // 0x008B514C
void num_get_char_ptr_get(void *self, int *outIter,
                          int &firstA, int &firstB, int &lastA, int &lastB,
                          void *localeWord, int *err, void **valOut); // 0x008B5203
    }
}
