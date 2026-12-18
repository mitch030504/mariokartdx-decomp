#pragma once
// ---------------------------------------------------------------------------
// msg_batch63.h - msg slice of the cont-msg16 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// Only members the lifts reach are declared; // +0xNN is the guest byte offset.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 007F3430 - step of a window/popup host driven by a state word at +0x2B0
// (switch over state + 1: 5 table entries).  The state walks -1 -> 0 -> 1 -> 2
// -> 3 -> -1: initialise, wait for a timer, reset, wait for the scene, then
// record whether the scene is done.  g_msgGlobal (ecx) carries a flag at
// +0x165 that is set while the popup is up.
// ---------------------------------------------------------------------------
class SlotTarget63 {
public:
    char _Reserved00[0x14];   // +0x00
    void (*_Slot14)(void *self, std::uint32_t magic,
                    std::uint32_t value);                // +0x14
};
class ObjAt3C {
public:
    char _Reserved00[0x6B];   // +0x00
    unsigned char _Byte6B;    // +0x6B
};
class ObjAt1EC {
public:
    char _Reserved00[0x40];   // +0x00
    void *_Data40;            // +0x40
};
class MsgGlobalObject63 {
public:
    char _Reserved00[0x165];  // +0x00
    unsigned char _Byte165;   // +0x165
};
class HostB0 {
public:
    char _Reserved00[0x38];   // +0x00
    void *_Field38;           // +0x38
    void *_Field3C;           // +0x3C
    char _Reserved40[0x114];  // +0x40
    char _Field154;           // +0x154  subobject (lea only)
    char _Reserved155[0xB];   // +0x155
    char _Text160;            // +0x160  print context (lea only)
    char _Reserved161[0x57];  // +0x161
    SlotTarget63 *_Field1B8;  // +0x1B8
    char _Reserved1BC[0x24];  // +0x1BC
    std::uint32_t _Field1E0;  // +0x1E0
    char _Reserved1E4[8];    // +0x1E4
    void *_Field1EC;          // +0x1EC
    char _Reserved1F0[0x94];  // +0x1F0
    float _Float284;          // +0x284
    char _Reserved288;        // +0x288
    unsigned char _Byte289;   // +0x289
    char _Reserved28A[0xA];   // +0x28A
    std::uint32_t _Field294;  // +0x294
    char _Reserved298[0x18];  // +0x298
    std::uint32_t _State2B0;  // +0x2B0
    char _Reserved2B4[0x10];  // +0x2B4
    std::uint32_t _Field2C4;  // +0x2C4
};
// Callees (symbol map names; roles are LIKELY unless the lift shows them).
void msg_popup_atrco_window_swtex01_007AC570(void *self,
                                             std::uint32_t value); // 0x007AC570
void print_4032E0(void *context, const void *format,
                  const void *record);                      // 0x004032E0
void CHandle__vtable_init_004B75D0(std::uint32_t ecxArg,
                                   std::uint32_t edxArg,
                                   void *stackArg,
                                   std::uint32_t stackArg2); // 0x004B75D0
void clQRReadScene__helper_007AC620(void *self);             // 0x007AC620
int clScene__elapsed_frames(void *self);                     // 0x007FB820
// Globals (existing names reused where another header already had one).
extern void *g_msgGlobal;                                   // 0x00EC2A08
extern const char g_popupFormat[];                           // 0x009FA928
extern void *g_ptrEC2A34;                                    // 0x00EC2A34
extern float g_f996E80;                                      // 0x00996E80
void host_step_007F3430(HostB0 *self);
    }
}
#pragma pack(pop)
