#pragma once
// ---------------------------------------------------------------------------
// std_batch20.h - std shapes of the cont-msg14 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// Only members the lifts reach are declared; // +0xNN is the guest byte offset
// the self-check resolves the reconstruction against.
// ---------------------------------------------------------------------------
#include <cstddef>
#include <cstdint>
#include "std_common.h"
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 005E7450 - list insert path with a length check and a scratch string.
// ecx carries an object the extent only forwards as an argument, the list
// header arrives in edi, and the helpers are named by VA because their roles
// are not established.
// ---------------------------------------------------------------------------
class ListInsertSelf {
public:
    char _Unestablished[4];        // +0x00  never touched in the extent
};
class ListHeader {
public:
    void *_Unk0;                   // +0x00
    void *_End4;                   // +0x04  end/sentinel node
    std::uint32_t _Size8;          // +0x08  element count
};
// One list node: the forward link at +4 is read and rewritten; the word at
// +4 of the node it points to is used as a back link.  +8 is passed on.
class ListNode20 {
public:
    void *_Back0;                  // +0x00
    void *_Next4;                  // +0x04
    char _Payload8[0x1C];          // +0x08  not established
};
// Dinkum string-shaped local at [ebp-0x60]: buffer/pointer at +0, size +0x10,
// capacity +0x14.  The teardown compares the capacity with 8, so the
// short-string buffer is 8 bytes.
struct LocalString20 {
    union {
        char *_Ptr;                // +0x00
        char _Buf[8];              // +0x00
        std::uint16_t _Word0;      // +0x00
    } _Bx;
    std::uint32_t _Unk08;          // +0x08
    std::uint32_t _Unk0C;          // +0x0C
    std::uint32_t _Mysize;         // +0x10
    std::uint32_t _Myres;          // +0x14
};
// Opaque [ebp-0x9C] block constructed by 0x005E6B70 and torn down by
// 0x005E7590.  The guest frame places [ebp-0x68], [ebp-0x64] and the scratch
// string [ebp-0x60] inside it (+0x34/+0x38/+0x3C); the reconstruction keeps
// them as separate locals because the lift never aliases them by name and the
// block's real layout is not established.
struct LocalBlock9C {
    char _Data[0x58];              // +0x00
};
// [ebp-0x44] object handed to 0x005E7870 and 0x005E7590.
struct LocalIter44 {
    void *_Unk0;                   // +0x00
};
// ---------------------------------------------------------------------------
// Callees (roles not established unless the name says otherwise).
// ---------------------------------------------------------------------------
extern const char g_str99C778[];                          // 0x0099C778
void helper_5E7690(void *list, std::uint32_t *out);       // 0x005E7690
void *bad_alloc__vtable_init_005E6B70(void *self);        // 0x005E6B70 (partition name)
void wstring_assign_range(void *self, const void *source,
                          std::uint32_t offset, std::int32_t count); // 0x0040FBB0
void helper_5E7870(void *self, void *out);                // 0x005E7870
void helper_5E9590(void *node, void *next, void *text);   // 0x005E9590
void helper_5E7E00(ListHeader *list, void *out, void *payload8,
                   void *node);                          // 0x005E7E00
void helper_5E7590(void *self, void *alias);              // 0x005E7590
void length_error_throw(const void *what);                // 0x008B2BC6
void security_check_cookie();                            // 0x008C68A1
// Returns [ebp-0x68] + 0x24 (a pointer into the inserted node, LIKELY).
void *std_list_length_error_005E7450(ListInsertSelf *self, ListHeader *list);
    }
}
