#pragma once
// ---------------------------------------------------------------------------
// msg_batch20.h - msg shapes of the cont-msg11 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// The structures are declared packed so the declared layout matches the
// `// +0xNN` offsets.
// ---------------------------------------------------------------------------
#include <cstddef>
#include <cstdint>
#include "std_common.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 00676170 - rebuild a string from 0x32 formatted dwords.  The string object
// keeps the Dinkum layout: an SSO/heap union at +0 (small capacity means the
// buffer is the object itself), size at +0x10, capacity at +0x14.  The size is
// cleared, the buffer resized to 0x32 when the capacity is smaller, and for
// each dword from argument+0xCC a text is formatted (0x009434CC with format
// 0x009BEE84) and appended (0x00403860).  `this` arrives in ecx and stays in
// esi; ret 4.
// ---------------------------------------------------------------------------
class MsgStringState {
public:
    char *_Ptr0;                                 // +0x00 (SSO buffer when the capacity is below 0x10)
    char _Reserved4[0x10 - 0x04];
    std::uint32_t _Size10;                        // +0x10
    std::uint32_t _Capacity14;                    // +0x14
};
extern const char g_format9BEE84[];              // 0x009BEE84
// 0x009434CC - formatted-output entry (call [0x009434CC]), used as
// sprintf(buffer, format, value).
extern int (*g_sprintf)(char *, const char *, ...); // 0x009434CC
// 0x00404910 - resize the string (ecx = string, stack: new capacity, size).
void resize_404910(void *self, std::uint32_t capacity, std::uint32_t size);
// 0x00403860 - append a byte range (ecx = string, stack: text, length).
void append_403860(void *self, const char *text, std::size_t length);
void build_entry_list(MsgStringState *self, const std::uint32_t *entries);
    }
}
#pragma pack(pop)
