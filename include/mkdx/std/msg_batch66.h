#pragma once
// ---------------------------------------------------------------------------
// msg_batch66.h - msg slice of the cont-msg16 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// Only members the lifts reach are declared; // +0xNN is the guest byte offset.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 007F9790 - refreshes one popup title record: the category record is taken
// from [0xEAEEB8], a 5-dword record slot is located through +0x148/+0x178 and
// filled with {pointer, 0, 0, 1, 1}, then a virtual slot at +0x58 is called
// with a table value indexed by +0x188/+0x18C.
// ---------------------------------------------------------------------------
class Eaeeb8Object {
public:
    std::uint32_t _Field0;   // +0x00
    void *_Field4;           // +0x04
    std::uint32_t _Field8;   // +0x08
    std::uint32_t _FieldC;   // +0x0C
    std::uint32_t _Field10;  // +0x10
};
class Owner178 {
public:
    char _Reserved00[0x40];  // +0x00
    void *_Data40;           // +0x40
};
class Vtable70 {
public:
    char _Reserved00[0x24];  // +0x00
    std::uint32_t (*_Slot24)(void *self, const void *tag); // +0x24
};
class SlotOwner70 {
public:
    void *_Vtable0;          // +0x00
    char _Reserved04[0x18];  // +0x04
    void *_RecordTable1C;    // +0x1C
};
class State148Object {
public:
    char _Reserved00[8];     // +0x00
    void *_Field8;           // +0x08
    char _Reserved0C[0x4C];  // +0x0C
    void *_Field58;          // +0x58
};
class VtableAt8 {
public:
    char _Reserved00[0x70];  // +0x00
    void *_Owner70;          // +0x70
};
class SlotTarget66 {
public:
    char _Reserved00[0x14];  // +0x00
    void (*_Slot14)(void *self, std::uint32_t magic,
                    std::uint32_t value);                // +0x14
};
class PopupHost7F {
public:
    char _Reserved00[0x148]; // +0x00
    void *_Field148;         // +0x148
    char _Reserved14C[0x2C]; // +0x14C
    void *_Field178;         // +0x178
    char _Reserved17C[0xC];  // +0x17C
    std::uint32_t _Field188; // +0x188
    std::uint32_t _Field18C; // +0x18C
    char _Reserved190[4];    // +0x190
    std::uint32_t _Field194[1]; // +0x194  flexible table (the guest indexes past 1)
};
// Callees (symbol map names; roles are LIKELY unless the lift shows them).
void itemcategory_record_get_006F4410(void *self, void *out,
                                       std::uint32_t arg); // 0x006F4410
// Globals.
extern Eaeeb8Object *g_ptrEAEEB8;                           // 0x00EAEEB8
extern char g_str9F6464[];                                  // 0x009F6464
void popup_title_refresh_007F9790(PopupHost7F *self);
    }
}
#pragma pack(pop)
