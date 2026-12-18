#pragma once
// ---------------------------------------------------------------------------
// msg_misc15.h - msg shapes of the cont-msg9 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// Vtables and float constants installed by 008E9690.
// ---------------------------------------------------------------------------
extern void *const g_vt_948D50;          // 0x00948D50
extern void *const g_vt_A154C8;          // 0x00A154C8
extern void *const g_vt_A15D30;          // 0x00A15D30
extern const float g_float99B624;        // 0x0099B624
extern const float g_float94679C;        // 0x0094679C
// ---------------------------------------------------------------------------
// Object shaped by 008E9690 (0x138 bytes; every field written by the
// constructor is listed, roles are not established).
// ---------------------------------------------------------------------------
struct MsgFloatObject {
    void *_Vtbl0;                        // +0x00
    void *_Vtbl4;                        // +0x04
    std::uint32_t _Word8;                // +0x08
    std::uint32_t _WordC;                // +0x0C
    std::uint32_t _Word10;               // +0x10
    std::uint32_t _Word14;               // +0x14
    std::uint32_t _Word18;               // +0x18
    std::uint32_t _Word1C;               // +0x1C
    std::uint32_t _Word20;               // +0x20
    std::uint32_t _Word24;               // +0x24
    std::uint32_t _Word28;               // +0x28
    std::uint8_t  _Byte2C;               // +0x2C
    std::uint32_t _Word30;               // +0x30
    std::uint8_t  _Byte34;               // +0x34
    void *_Vtbl38;                       // +0x38
    char _Pad3C[0xAC - 0x3C];
    std::uint32_t _WordAC;               // +0xAC
    std::uint32_t _WordB0;               // +0xB0
    char _PadB4[0xC8 - 0xB4];
    std::uint32_t _WordC8;               // +0xC8
    std::uint32_t _WordCC;               // +0xCC
    std::uint32_t _WordD0;               // +0xD0
    std::uint32_t _WordD4;               // +0xD4
    std::uint32_t _WordD8;               // +0xD8
    std::uint32_t _WordDC;               // +0xDC
    float _FloatE0;                      // +0xE0
    float _FloatE4;                      // +0xE4
    float _FloatE8;                      // +0xE8
    float _FloatEC;                      // +0xEC
    float _FloatF0;                      // +0xF0
    std::uint32_t _WordF4;               // +0xF4
    std::uint32_t _WordF8;               // +0xF8
    std::uint32_t _WordFC;               // +0xFC
    std::uint32_t _Word100;              // +0x100
    std::uint32_t _Word104;              // +0x104
    std::uint32_t _Word108;              // +0x108
    std::uint32_t _Word10C;              // +0x10C
    std::uint32_t _Word110;              // +0x110
    std::uint32_t _Word114;              // +0x114
    std::uint32_t _Word118;              // +0x118
    std::uint32_t _Word11C;              // +0x11C
    std::uint8_t  _Byte120;              // +0x120
    char _Pad121[1];
    std::uint8_t  _Byte122;              // +0x122
    char _Pad123[1];
    float _Float124;                     // +0x124
    float _FloatAt128;                     // +0x128
    float _Float12C;                     // +0x12C
    std::uint8_t  _Byte130;              // +0x130
    char _Pad131[3];
    std::uint32_t _Word134;              // +0x134
};
// ---------------------------------------------------------------------------
// Functions.
// ---------------------------------------------------------------------------
// 0x008E0CE0 - sub-object initializer; kind in ecx, object pointer in eax,
// size pushed on the stack.
void sub_8E0CE0(std::uint32_t kind, void *object, std::uint32_t size);
// 0x008E9690 - constructor: installs the two vtables at +0 and +4, zeroes the
// listed fields, initialises the sub-object at +0x54 through 0x8E0CE0 and the
// sub-vtable at +0x38, and stores two float constants.  Returns this.
MsgFloatObject *msg_float_object_ctor(MsgFloatObject *self);
    }
}
#pragma pack(pop)
