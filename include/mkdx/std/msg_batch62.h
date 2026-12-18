#pragma once
// ---------------------------------------------------------------------------
// msg_batch62.h - msg slice of the cont-msg16 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// Only members the lifts reach are declared; // +0xNN is the guest byte offset.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 00756D00 - per-frame update of a driver record.  It advances a 0x1E0-tick
// counter, drives the scene object behind [0xEAEE6C]+0x14 through a slot table
// while a mode byte is '1' with bit 8 set, and finally formats the mode into a
// label.  The state object behind [0xEC3734] carries a small state machine.
// ---------------------------------------------------------------------------
class UpdateTarget62 {
public:
    char _Reserved00[0x2C];   // +0x00
    std::uint32_t _Counter2C; // +0x2C
    char _Reserved30[0x10];   // +0x30
    std::uint32_t _Field40;   // +0x40
    std::uint32_t _Field44;   // +0x44
};
class Ec3734Object {
public:
    std::uint32_t _State04;   // +0x04
    char _Reserved08[0x10D];  // +0x08
    unsigned char _Flags115;  // +0x115
    unsigned char _Mode116;   // +0x116
    unsigned char _Flag118;   // +0x118
    unsigned char _Flag11A;   // +0x11A
};
class Ec3738Object62 {
public:
    char _Reserved00[0xF0];   // +0x00
    std::uint32_t _FieldF0;   // +0xF0
    char _ReservedF4[8];     // +0xF4
    std::uint32_t _FieldFC;   // +0xFC
};
class SceneObject62 {
public:
    char _Reserved00[0xEC0];  // +0x00
    unsigned char _ByteEC0;   // +0xEC0
    char _ReservedEC1[0x1C7];  // +0xEC1
    std::uint32_t _Field1088;  // +0x1088
    char _Reserved108C[4];   // +0x108C
    std::uint32_t _Field1090;  // +0x1090
    char _Reserved1094[4];   // +0x1094
    std::uint32_t _Field1098;  // +0x1098
    char _Reserved109C[4];   // +0x109C
    std::uint32_t _Index10A0;  // +0x10A0
};
class Eaee6cObject62 {
public:
    char _Reserved00[0x14];   // +0x00
    void *_Field14;           // +0x14
};
class Aaac3cObject62 {
public:
    void *_Field0;            // +0x00
};
class MsgGlobalObject62 {
public:
    char _Reserved00[0x195];  // +0x00
    unsigned char _Byte195;   // +0x195
};
// Callees (symbol map names; roles are LIKELY unless the lift shows them).
void error_queue_emit(void *self, int code);               // 0x006095C0
void crt_vsprintf_s_256_00607A30(void *dst, const char *format,
                                std::uint32_t value);      // 0x00607A30
void screen_label_append(std::uint32_t x, std::uint32_t y,
                         const char *text, std::uint32_t zero,
                         float a, float b, float c, float d); // 0x00849910
void __security_check_cookie();                           // 0x008C68A1
// Globals (existing names reused where another header already had one).
extern void *g_ptrEAF4A4;                                  // 0x00EAF4A4
extern Ec3738Object62 *g_objectEC3738;                      // 0x00EC3738
extern Ec3734Object *g_ptrEC3734;                           // 0x00EC3734
extern void *g_ptrEAEE6C;                                  // 0x00EAEE6C
extern void (*g_tableA621D8[])(void *);                     // 0x00A621D8
extern void (*g_fnA62188)(void *);                          // 0x00A62188
extern Aaac3cObject62 *g_ptrAAAC3C;                         // 0x00AAAC3C
extern MsgGlobalObject62 *g_msgGlobal;                      // 0x00EC2A08
extern char g_fmt9F49E4[];                                  // 0x009F49E4
void update_00756D00(UpdateTarget62 *self);
    }
}
#pragma pack(pop)
