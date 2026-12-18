#pragma once
// ---------------------------------------------------------------------------
// msg_batch81.h - msg shapes of the cont-msg17 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 004B9C80 - constructor of a 0x54-byte object (this in edi, no stack
// arguments, returns this).  It zeroes its members, allocates a 0x18-byte
// sub-object at +0x2C, then builds a text through three temporary strings
// (0x00428F40 then 0x00429020 twice, the second source being
// [0x99A794][[0xEAEC58]]) and assigns it into the string member at +0x3C
// (0x00404690).  The three temporaries are destroyed with the shared
// delete pointer [0x943480] when their capacity is >= 0x10.
// The meaning of the object and of the text is not established.
// ---------------------------------------------------------------------------
class MsgAlloc81 {
public:
    std::uint32_t _Field0;                                    // +0x00
    std::uint32_t _Field4;                                    // +0x04
    std::uint8_t _Byte8;                                      // +0x08
    char _Reserved9[3];
    std::uint32_t _FieldC;                                    // +0x0C
    std::uint32_t _Field10;                                   // +0x10
    std::uint32_t _Field14;                                   // +0x14
};
class MsgObject81 {
public:
    std::uint32_t _Field00;                                   // +0x00
    std::uint32_t _Field04;                                   // +0x04
    std::uint32_t _Field08;                                   // +0x08
    char _Reserved0C[4];
    std::uint8_t _Byte10;                                     // +0x10
    char _Reserved11[3];
    std::uint32_t _Field14;                                   // +0x14
    std::uint32_t _Field18;                                   // +0x18
    std::uint32_t _Field1C;                                   // +0x1C
    std::uint32_t _Field20;                                   // +0x20
    char _Reserved24[4];
    std::uint32_t _Field28;                                   // +0x28
    MsgAlloc81 *_Ptr2C;                                       // +0x2C
    std::uint32_t _Field30;                                   // +0x30
    std::uint32_t _Field34;                                   // +0x34
    std::uint8_t _Byte38;                                     // +0x38
    char _StrBuf3C[0x10];                                     // +0x3C
    std::uint32_t _StrSize4C;                                 // +0x4C
    std::uint32_t _StrCap50;                                  // +0x50
};
extern const char g_text99C75C[];                             // 0x0099C75C
extern void *g_ptrA953D8;                                     // 0x00A953D8
extern const char g_text9B3D3C[];                             // 0x009B3D3C
extern std::uint32_t g_indexEAEC58;                           // 0x00EAEC58
extern void *g_table99A794[];                                 // 0x0099A794
// 0x00830CA0 - the runtime allocator.
void *operator_new(std::uint32_t size);
// 0x00428F40 - three stack arguments (dest, source, text).
void *helper_428F40(void *dest, const void *source, const char *text);
// 0x00429020 - one stack argument, a source pointer in edx.
void *helper_429020(void *arg, const void *source);
// 0x00404690 - string assignment (this = destination, source on the stack).
void string_assign_404690(void *self, const void *source);
// 0x008C68A1 - /GS cookie check (scaffolding).
void __security_check_cookie();
MsgObject81 *construct_004B9C80(MsgObject81 *self);
    }
}
#pragma pack(pop)
