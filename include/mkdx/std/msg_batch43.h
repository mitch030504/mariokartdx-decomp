#pragma once
// ---------------------------------------------------------------------------
// msg_batch43.h - msg shapes of the cont-msg15 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// The structures are declared packed so the declared layout matches the
// `// +0xNN` offsets.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#include "mkdx/std/msg_misc15.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// Vtable installed at +0x00 of MsgObject1A0 (0x00A15D30 is its sibling at
// +0x70, already declared in msg_misc15.h).
extern void *const g_vt_A15D38;                 // 0x00A15D38
// ---------------------------------------------------------------------------
// 008E0930 - constructor of a 0x1A0-byte object (`this` arrives in edi and is
// returned in eax).  Two vtable bases (at +0x00 and +0x70) plus a vtable
// member at +0x04.  The range +0x8C..+0xF7 is initialised by 0x8E0CE0 with
// kind 3 and size 0x6C.  Roles are not established; every written field is
// listed.
// ---------------------------------------------------------------------------
class MsgObject1A0 {
public:
    void *_Vtbl0;                             // +0x00
    void *_Vtbl4;                             // +0x04
    std::uint32_t _Word8;                     // +0x08
    std::uint32_t _WordC;                     // +0x0C
    std::uint32_t _Word10;                    // +0x10
    std::uint32_t _Word14;                    // +0x14
    std::uint32_t _Word18;                    // +0x18
    std::uint32_t _Word1C;                    // +0x1C
    std::uint32_t _Word20;                    // +0x20
    std::uint32_t _Word24;                    // +0x24
    std::uint32_t _Word28;                    // +0x28
    std::uint8_t  _Byte2C;                    // +0x2C
    std::uint32_t _Word30;                    // +0x30
    std::uint32_t _Word34;                    // +0x34
    std::uint32_t _Word38;                    // +0x38
    std::uint32_t _Word3C;                    // +0x3C
    std::uint16_t _Half40;                    // +0x40
    std::uint32_t _Word44;                    // +0x44
    std::uint32_t _Word48;                    // +0x48
    std::uint32_t _Word4C;                    // +0x4C
    std::uint8_t  _Byte50;                    // +0x50
    float _Float54;                           // +0x54
    float _Float58;                           // +0x58
    float _Float5C;                           // +0x5C
    float _Float60;                           // +0x60
    float _FloatAt64;                           // +0x64
    std::uint32_t _Word68;                    // +0x68
    std::uint32_t _Word6C;                    // +0x6C
    void *_Vtbl70;                            // +0x70
    char _Reserved74[0x8C - 0x74];
    char _Sub8C[0x6C];                        // +0x8C..+0xF7 (0x8E0CE0 range)
    float _FloatF8[4];                        // +0xF8
    std::uint8_t _Byte108[4];                 // +0x108
    std::uint32_t _Word10C;                   // +0x10C
    std::uint32_t _Word110;                   // +0x110
    std::uint32_t _Word114;                   // +0x114
    std::uint8_t  _Byte118;                   // +0x118
    std::uint32_t _Word11C;                   // +0x11C
    char _Reserved120[0x148 - 0x120];
    std::uint32_t _Word148;                   // +0x148
    std::uint32_t _Word14C;                   // +0x14C
    std::uint32_t _Word150;                   // +0x150
    std::uint32_t _Word154;                   // +0x154
    std::uint32_t _Word158;                   // +0x158
    std::uint32_t _Word15C;                   // +0x15C
    std::uint32_t _Word160;                   // +0x160
    std::uint32_t _Word164;                   // +0x164
    std::uint32_t _Word168;                   // +0x168
    float _Float16C;                          // +0x16C
    float _Float170;                          // +0x170
    float _Float174;                          // +0x174
    std::uint32_t _Word178;                   // +0x178
    std::uint32_t _Word17C;                   // +0x17C
    std::uint32_t _Word180;                   // +0x180
    std::uint32_t _Word184;                   // +0x184
    std::uint8_t  _Byte188;                   // +0x188
    float _Float18C;                          // +0x18C
    float _Float190;                          // +0x190
    std::uint8_t  _Byte194;                   // +0x194
    float _Float198;                          // +0x198
    float _Float19C;                          // +0x19C
};
MsgObject1A0 *msg_object1A0_ctor_008E0930(MsgObject1A0 *self);
    }
}
#pragma pack(pop)
