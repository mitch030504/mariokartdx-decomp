#pragma once
// ---------------------------------------------------------------------------
// msg_misc13.h - msg shapes of the cont-msg9 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// Globals (addresses from the lift; roles are LIKELY where not proven).
// ---------------------------------------------------------------------------
// Text used when the selector below is "kind 0x13, index 0".  It is pushed as
// an address, so it is a character literal, not a pointer variable.
extern char g_msgDefaultText[];              // 0x009CD494
// Selector-indexed table of text pointers ([index*4 + table]).
extern const char *g_msgTextTable[];         // 0x00A90A28
// Three static words copied into the 0x10-byte stack scratch (role not
// established; the scratch is handed to 0x00607A30 in edx).
extern std::uint32_t g_msgScratchWord0;      // 0x00A90AE8
extern std::uint32_t g_msgScratchWord4;      // 0x00A90AEC
extern std::uint32_t g_msgScratchWord8;      // 0x00A90AF0
// ---------------------------------------------------------------------------
// 0x10-byte stack scratch built at [ebp-0x110] and passed in edx.
// ---------------------------------------------------------------------------
struct MsgScratch16 {
    std::uint32_t _Word0;                    // +0x00
    std::uint32_t _Word4;                    // +0x04
    std::uint32_t _Word8;                    // +0x08
    std::uint8_t  _ByteC;                    // +0x0C
};
// Sub-object reached through [arg+0xD0] -> +0x04 -> +0x0C.  Only the offsets
// this function reads are listed; the owner chain is not established.
struct MsgErrSub {
    char _Pad0[0x108];
    void *_Obj108;                           // +0x108
    char _Pad10C[0x220 - 0x10C];
    std::uint32_t _Kind220;                   // +0x220
    std::uint32_t _Index228;                  // +0x228
    char _Pad22C[0x894 - 0x22C];
    void *_Chain894;                         // +0x894 (its +0x108 is read)
    char _Pad898[0x928 - 0x898];
    std::uint32_t _Slot928;                   // +0x928
    char _Pad92C[0x930 - 0x92C];
    std::uint8_t _Flag930;                    // +0x930
};
// ---------------------------------------------------------------------------
// Functions.
// ---------------------------------------------------------------------------
// 0x00607A30 - formatting helper; receives (value, text) on the stack and the
// scratch address in edx.
void msg_format_pair(std::uint32_t value, const char *text,
                     MsgScratch16 *scratch);
// 0x00677380 - report helper; receives (slot, object, 0) on the stack and the
// scratch address in eax.
void msg_report_slot(MsgScratch16 *scratch, std::uint32_t *slot,
                     void *object, std::uint32_t zero);
// 0x008C68A1 - /GS cookie check (scaffolding).
void __security_check_cookie();
// 0x00642CF0 - error/assert report: pick the text for the sub-object's
// selector, format it into the scratch, then report the +0x894 object once
// and mark +0x930.
void msg_error_report(void *owner);
    }
}
#pragma pack(pop)
