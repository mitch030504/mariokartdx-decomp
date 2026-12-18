#pragma once
// clItemWanwan - the "Wanwan" item object (RTTI vtable 0x009EC634, 7
// functions in this group, all vtable slots). Field offsets come from the
// lifted accesses; only the fields touched by these slots are declared.
#include "mkdx/net/net_globals.h"
namespace mkdx {
    namespace net {
class clItemWanwan {
public:
    void Vslot17();                  // 0x006F3080
    void Vslot43();                  // 0x006F30C0
    void Vslot44(float value);       // 0x006F30F0
    void Vslot108();                 // 0x006F3130
    void Vslot61(int a0, int a1, uint32_t ediIn);  // 0x006F3150
    void Vslot91(int arg0, uint32_t arg1);         // 0x006F31C0
    void Vslot92(void *a0, void *a1);              // 0x006F3230

    uint32_t field_060;     // +0x60
    uint32_t field_068;     // +0x68
    uint32_t field_070;     // +0x70
    void *field_07C;       // +0x7C handle object (inner pointer at +0x4)
    uint32_t field_0A0;     // +0xA0
    uint32_t field_0A4;     // +0xA4
    uint32_t field_0A8;     // +0xA8
    uint8_t field_0DF;      // +0xDF
    uint8_t field_0E0;      // +0xE0
    uint8_t sub_148[1];     // +0x148 embedded handle object
    uint32_t field_208;     // +0x208 countdown
};
    }
}
