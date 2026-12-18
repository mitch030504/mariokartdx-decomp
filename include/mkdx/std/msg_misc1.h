#pragma once
// ---------------------------------------------------------------------------
// msg_misc1.h - small message/CRT helpers of the B04-std msg slice
// (MK_AGP3_FINAL.exe v1.18.16).  Offsets are guest byte offsets; names are
// CONFIRMED only where the lift proves them.
// ---------------------------------------------------------------------------
#include <cstddef>
#include <cstdint>
namespace mkdx {
    namespace stdx {
// Object whose byte +0x13B4 is cleared by msg_false.
class MsgObject {
public:
    unsigned char _Flag;           // +0x13B4
};
// Object whose byte +0x04 is set by the initialiser helper.
class Object4 {
public:
    unsigned char _Flag;           // +0x04
};
// Tree object whose head node pointer sits at +0x08.
class TreeHead8 {
public:
    void *_Unk0;                   // +0x00
    void *_Unk4;                   // +0x04
    void *_Head;                   // +0x08
};
// Node type of the second tree walker (nil flag at +0x19).
class MapNode2 {
public:
    void *_Next;                   // +0x00
    void *_Parent;                 // +0x04
    MapNode2 *_Left;               // +0x08
    unsigned char _Isnil;          // +0x19
};
// Object whose pointer at +0x64 is the dispatch table.
class Object64 {
public:
    void *_Table;                  // +0x64
};
// Globals referenced by this slice (roles LIKELY / not established).
extern void *g_errorTable_9EE6E0;   // 0x009EE6E0
extern void *g_msgTable_9B0E88;     // 0x009B0E88
extern void *g_msgTable_9B2338;     // 0x009B2338
extern int (*g_vsprintf_s)(char *buffer, std::size_t size,
                          const char *format, void *args);   // 0x00943394
// Helpers.
void error_helper(std::uint32_t count, void *table, std::uint32_t code);  // 0x00830E90
void tail_7B42C8(std::uint32_t index);                          // 0x007B42C8
void tail_7B42CB(std::uint32_t value, std::uint32_t index);     // 0x007B42CB
void init_helper_8AD460(std::uint32_t size, std::uint32_t flag); // 0x008AD460
    }
}
