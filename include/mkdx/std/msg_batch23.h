#pragma once
// ---------------------------------------------------------------------------
// msg_batch23.h - msg shapes of the cont-msg12 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// The structures are declared packed so the declared layout matches the
// `// +0xNN` offsets.
// ---------------------------------------------------------------------------
#include <cstddef>
#include <cstdint>
#include "std_common.h"
#include "msg_batch22.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 007E88E0 - popup message text update.  `this` arrives in ecx (moved to esi).
// The +0x158 host is notified with (handle +0x20C, 0); a stack string is built
// from the 9-byte text 0x009FA954 plus one of 0x009FA978 / 0x009FA988
// (chosen by whether the handle is non-zero), passed to 0x00855220, and the
// result is dispatched (flag 1) on the host's +0x64 dispatch object.  The
// string is then released through the STL heap.
// ---------------------------------------------------------------------------
// Same Dinkum short-string shape as stl_batch6.h's MsvcString16, repeated
// under a local name because stl_batch6.h and stl_batch4.h both define
// Vector24 and cannot be included in one translation unit.
struct MsgStackString {
    char _Buf[16];                                            // +0x00
    std::uint32_t _Size;                                      // +0x10
    std::uint32_t _Capacity;                                  // +0x14
};
class PopupMsgObj {
public:
    char _Reserved0[0x158];
    PopupHost158 *_Host158;                                    // +0x158
    char _Reserved15C[0x20C - 0x15C];
    std::uint32_t _Handle20C;                                  // +0x20C
};
extern char g_text9FA954[];                                    // 0x009FA954
extern char g_text9FA978[];                                    // 0x009FA978
extern char g_text9FA988[];                                    // 0x009FA988
void msg_sw_panel_007A6FC0(void *self, std::uint32_t arg,
                          std::uint32_t zero);                 // 0x007A6FC0
void string_assign_404BA0(void *self, const char *text,
                          std::size_t length);                 // 0x00404BA0
void append_403860(void *self, const char *text,
                   std::size_t length);                        // 0x00403860
std::uint32_t helper_clMatchingScene_00855220(const char *text); // 0x00855220
void __security_check_cookie();                                // 0x008C68A1
void popup_message_update_7E88E0(PopupMsgObj *self);
    }
}
#pragma pack(pop)
