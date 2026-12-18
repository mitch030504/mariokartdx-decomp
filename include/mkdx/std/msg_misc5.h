#pragma once
// ---------------------------------------------------------------------------
// msg_misc5.h - fifth batch of small message helpers (B04-std msg slice,
// MK_AGP3_FINAL.exe v1.18.16).
// ---------------------------------------------------------------------------
#include <cstddef>
#include <cstdint>
namespace mkdx {
    namespace stdx {
// Camera parameter block zeroed by camera_param_init.
class CamParam {
public:
    std::uint32_t _W00;            // +0x00
    std::uint32_t _W04;            // +0x04
    std::uint32_t _W08;            // +0x08
    std::uint32_t _W0C;            // +0x0C
    float _F10;                    // +0x10
    float _F14;                    // +0x14
    float _F18;                    // +0x18
    float _F1C;                    // +0x1C
    float _F20;                    // +0x20
    float _F24;                    // +0x24
    float _F28;                    // +0x28
};
// Object whose +0x04 word is a bus slot.
class BusObject {
public:
    void *_Field4;                 // +0x04
};
// Large plain object initialised field by field.
class NullObject {
public:
    void *_Vptr;                   // +0x00
    void *_Field04;                // +0x04
    std::uint32_t _Field08;       // +0x08
    std::uint32_t _Field0C;       // +0x0C
    std::uint32_t _Field10;       // +0x10
    std::uint32_t _Field14;       // +0x14
    std::uint32_t _Field18;       // +0x18
    std::uint32_t _Field1C;       // +0x1C
    std::uint32_t _Field20;       // +0x20
    std::uint32_t _Field24;       // +0x24
    std::uint32_t _Field28;       // +0x28
    unsigned char _Field2C;       // +0x2C
    std::uint32_t _Field30;       // +0x30
    unsigned char _Field34;       // +0x34
    std::uint32_t _Field38;       // +0x38
    std::uint32_t _Field3C;       // +0x3C
    std::uint32_t _Field40;       // +0x40
    std::uint32_t _Field44;       // +0x44
    std::uint32_t _Field48;       // +0x48
    std::uint32_t _Field4C;       // +0x4C
    std::uint32_t _Field50;       // +0x50
    std::uint32_t _Field54;       // +0x54
    std::uint32_t _Field58;       // +0x58
};
// Globals.
extern std::uint32_t g_camParam0;      // 0x00A04B80
extern std::uint32_t g_camParam1;      // 0x00A04B84
extern std::uint32_t g_camParam2;      // 0x00A04B88
extern std::uint32_t g_camParam3;      // 0x00A04B8C
extern void *(*g_call_943358)(std::uint32_t, void *, void *);     // 0x00943358
extern void *g_masterBus;             // 0x00EAFB50
// Helpers.
void test_mode_menu_game(void *self, void *a, void *b, void *c,
                         std::uint32_t s0, std::uint32_t s1,
                         std::uint32_t s2, std::uint32_t s3);       // 0x008499E0
void masterbus_update(void *slot);                                // 0x008D7640
    }
}
