#pragma once
// ---------------------------------------------------------------------------
// num_get_io4.h - continuation of the num_get reconstruction (B04-std).
// The functions here are mid-function entries of the _Getifld/_Getffldx
// engines: they take the caller's frame values as explicit parameters instead
// of inventing a standalone ABI (batch convention).
// ---------------------------------------------------------------------------
#include "std_common.h"
namespace mkdx {
    namespace stdx {
// std::string facsimile (MSVC 8): 16-byte SSO area, size at +0x10,
// capacity at +0x14.  Same layout as the cont-io3 header.
struct string_sso {
    char buf[16];              // +0x00  inline buffer, or heap pointer
    uint32_t size;             // +0x10
    uint32_t capacity;         // +0x14
};
inline const char *sso_data(const string_sso &s)
{
    return s.capacity < 0x10 ? s.buf : *reinterpret_cast<const char *const *>(s.buf);
}
// istreambuf_iterator facsimile: streambuf at +0, loaded flag +4, char +5.
struct stream_iter {
    void *sb;                  // +0x00
    char loaded;               // +0x04
    char ch;                   // +0x05
};
// The caller's frame of the _Getifld engine, shared by the fragments that
// continue one another.  Every reference is a guest frame slot; the names are
// positional (v<offset>) where the role is not established.
struct num_get_parse_frame {
    stream_iter &it;           // esi        iterator object
    string_sso &grouping;      // [ebp-0x2c] grouping spec string
    string_sso &out;           // [ebp-0x48] text string released at exit
    char &guard49;             // [ebp-0x49]
    char &guard51;             // [ebp-0x51]
    uint32_t &cursor50;        // [ebp-0x50] output cursor
    uint32_t &arg58;           // [ebp-0x58]
    int32_t &count60;          // [ebp-0x60]
    uint32_t &val64;           // [ebp-0x64]
    uint32_t &ptr68;           // [ebp-0x68]
    uint32_t &ptr6C;           // [ebp-0x6C] locale/facet pointer
    uint32_t &cur74;           // [ebp-0x74] saved cursor
    uint32_t &ptr98;           // [ebp-0x98]
    uint32_t &val9C;           // [ebp-0x9C]
    uint32_t &argA8;           // [ebp-0xA8]
};
// --- out-of-batch callees ----------------------------------------------------
void std_string_assign_n(string_sso *s, uint32_t n, char c);   // 0x00404A90
void __security_check_cookie_report(uint32_t cookie = 0);       // 0x008C6F0F
int helper_time_get_00835500(void *it);                          // 0x00835500
int helper_time_get_00835550(void *it);                          // 0x00835550
int num_get__helper_00835760(void *first, void *last);           // 0x00835760
void msg_0123456789abcdef_008B4A82(num_get_parse_frame &f);    // 0x008B4A82
// --- this continuation ------------------------------------------------------
// 0x008B45F3 / 0x008BC393 / 0x008BD26E: grouping-spec scan over the buffer
// string, writing the decimal point into the caller's text cursor.
void num_get__member_008B45F3(int count, const char *groupingSpec,
                              string_sso &grouping, char &guardFlag,
                              int32_t &cursor, int32_t resetValue,
                              string_sso &outString, uint32_t cookie); // 0x008B45F3
void num_get__member_008BC393(int count, const char *groupingSpec,
                              string_sso &grouping, char &guardFlag,
                              int32_t &cursor, int32_t resetValue,
                              string_sso &outString, uint32_t cookie); // 0x008BC393
void num_get__member_008BD26E(int count, const char *groupingSpec,
                              string_sso &grouping, char &guardFlag,
                              int32_t &cursor, int32_t resetValue,
                              string_sso &outString, uint32_t cookie); // 0x008BD26E
// 0x008B4AC6: digit/exponent tail of the integer field parser.  The entry at
// 0x008B4AD4 is a label inside this body (no separate body exists in the
// image), so it is covered by this reconstruction.
void num_get__member_008B4AC6(num_get_parse_frame &f);         // 0x008B4AC6
    }
}
