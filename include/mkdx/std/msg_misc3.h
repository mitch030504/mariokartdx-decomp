#pragma once
// ---------------------------------------------------------------------------
// msg_misc3.h - third batch of small message helpers (B04-std msg slice,
// MK_AGP3_FINAL.exe v1.18.16).
// ---------------------------------------------------------------------------
#include <cstddef>
#include <cstdint>
namespace mkdx {
    namespace stdx {
// Object with a state word at +0x15C.
class Object15C {
public:
    std::uint32_t _State;          // +0x15C
};
// Object with a dispatch table pointer at +0x64 and a state byte at +0xCE.
class ObjectCE {
public:
    void *_Table;                  // +0x64
    unsigned char _State;          // +0xCE
};
// Object with a table pointer at +0x94 and two flag bytes.
class ObjectCE2 {
public:
    void *_Table;                  // +0x94
    unsigned char _FlagB0;         // +0xB0
    unsigned char _FlagB4;         // +0xB4
};
// Object with two words at +0xFC/+0x100.
class Object100 {
public:
    std::uint32_t _FieldFC;        // +0xFC
    std::uint32_t _Field100;       // +0x100
};
// Statically initialised object (vtable plus zeroed words).
class StaticInit {
public:
    void *_Vptr;                   // +0x00
    void *_Field04;                // +0x04
    std::uint32_t _Field08;        // +0x08
    std::uint32_t _Field0C;        // +0x0C
    std::uint32_t _Field10;        // +0x10
    std::uint32_t _Field14;        // +0x14
    std::uint32_t _Field18;        // +0x18
    std::uint32_t _Field1C;        // +0x1C
    std::uint32_t _Field20;        // +0x20
    std::uint32_t _Field24;        // +0x24
    std::uint32_t _Field28;        // +0x28
    unsigned char _Field2C;        // +0x2C
    std::uint32_t _Field30;        // +0x30
    unsigned char _Field34;        // +0x34
    std::uint32_t _Field38;        // +0x38
};
// Globals.
extern void *g_msgOwner;               // 0x00EAEE60
extern void *g_msgState;               // 0x00EC29F4
extern void *g_facetList;              // 0x00AAA59C
extern void *g_someObject;             // 0x00EAF498
extern void *(*g_lookup_943368)(void *, void *);                  // 0x00943368
extern void (*g_convert_943398)(void *, void *, std::uint32_t,
                               void *, std::int32_t);             // 0x00943398
extern std::uint32_t (*g_comCall)(std::uint32_t, void *, void *); // 0x0094373C
// Helpers.
void msg_don_hero_impl(void *self, void *text, std::uint32_t mode,
                       std::uint32_t flag);                      // 0x00678BD0
void helper_8DB310(void *field);                                  // 0x008DB310
void *operator_new(std::size_t size);                             // 0x00830CA0
    }
}
