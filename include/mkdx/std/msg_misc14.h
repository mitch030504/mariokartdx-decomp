#pragma once
// ---------------------------------------------------------------------------
// msg_misc14.h - msg shapes of the cont-msg9 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 0x00EC3758 - object handed to 0x00797900 (role not established).
extern std::uint32_t g_uiOwnerEC3758;    // 0x00EC3758
// 0x009434D0 - function pointer whose result is reduced modulo 4 (role not
// established).
extern std::uint32_t (*g_indexSource9434D0)(); // 0x009434D0
// The owner reached at [edi+0xA4]; the interface subobject is at +0x58 and
// its vtable slot +0x14 takes (magic, value).
struct MsgIfaceVtbl {
    char _Pad0[0x14];
    void (*_Slot14)(void *self, std::uint32_t magic,
                    std::uint32_t value);                    // +0x14
};
struct MsgIface58 {
    MsgIfaceVtbl *_Vtbl0;                                     // +0x00
};
// The object owning the message state.
struct MsgSwtexObj {
    char _Pad0[0xA4];
    void *_OwnerA4;                                          // +0xA4
    char _PadA8[4];
    std::uint32_t _ModeAC;                                   // +0xAC
};
// Node used by 007A60A0: [node] -> +8 -> +0x70 is the interface; +8 is a
// subobject released by 0x00606C50.
struct MsgNode {
    void *_Ptr0;                                             // +0x00
    char _Pad4[4];
    char _Sub8[8];                                           // +0x08
};
// Interface whose vtable slot +0x24 takes the popup format and returns a
// record index; the record array is at +0x1C (stride 0x14).
struct MsgIfaceVtbl24 {
    char _Pad0[0x24];
    std::uint32_t (*_Slot24)(void *self, const char *format); // +0x24
};
struct MsgIface {
    MsgIfaceVtbl24 *_Vtbl0;                                  // +0x00
    char _Pad4[0x18];
    void *_Array1C;                                          // +0x1C
};
struct Record14 {
    std::uint32_t _Word0;                                    // +0x00
    std::uint32_t _Word4;                                    // +0x04
    std::uint32_t _Word8;                                    // +0x08
    std::uint32_t _WordC;                                    // +0x0C
    std::uint32_t _Word10;                                   // +0x10
};
// 0x009FA928 - popup format string (declared in msg_misc6.h as well).
extern const char g_popupFormat[];       // 0x009FA928
// ---------------------------------------------------------------------------
// Functions.
// ---------------------------------------------------------------------------
// 0x00797900 - manager lookup; receives (global, stack buffer) and returns a
// pointer whose first word is used.
void *sub_797900(std::uint32_t owner, void *buffer);
// 0x00606C50 - operates on the stack buffer (this in ecx).
void sub_606C50(void *buffer);
// 0x0060727A - shared tail of the function that starts at 0x00607220 (a
// 00607237 branch jumps here); it has no prologue of its own and pops the
// registers / frame of the head part, so it is reconstructed as one block
// with the head's frame assumed (see the note in the source).
void msg_swtex_setup_tail(MsgSwtexObj *self);
// 0x0060D900 - releases the pair owned by the node.
void refpair_release_60D900(void *self);
// 0x007A60A0 - clears one 0x14-byte record of the interface reached from the
// node: the record is all zeros (four x87 zeros stored to the stack first),
// then the +8 subobject and the node pair are released.
void msg_popup_clear_record(MsgNode *self);
    }
}
#pragma pack(pop)
