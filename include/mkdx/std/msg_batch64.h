#pragma once
// ---------------------------------------------------------------------------
// msg_batch64.h - msg slice of the cont-msg16 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// Only members the lifts reach are declared; // +0xNN is the guest byte offset.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 008D4140 - interlocked release of the handle: the owner word at [handle] is
// read with lock xadd 0 (an atomic read); a non-zero value runs the teardown
// (two Win32-style releases of the sub-object at +0x08, six SSE/x87 field
// updates guarded by the +0x4D dirty byte, then the owner word is zeroed with
// xchg).  In every case a ring entry is appended through 0x008C9780 with the
// handle field +0x0C in ecx and +0x28 in eax.  Returns 0.
// ---------------------------------------------------------------------------
class ComHandle8D {
public:
    void *_Object0;          // +0x00
    char _Reserved04[4];     // +0x04
    std::uint32_t _Field8;   // +0x08
    std::uint32_t _Field0C;  // +0x0C
    float _Field10;          // +0x10
    float _Field14;          // +0x14
    float _Field18;          // +0x18
    float _Field1C;          // +0x1C
    float _Field20;          // +0x20
    float _Field24;          // +0x24
    std::uint32_t _Field28;  // +0x28
    float _Field2C;          // +0x2C
    float _Field30;          // +0x30
    float _Field34;          // +0x34
    char _Reserved38[8];    // +0x38
    float _Field40;          // +0x40
    float _Field44;          // +0x44
    char _Reserved48[4];    // +0x48
    unsigned char _Byte4C;   // +0x4C
    unsigned char _Byte4D;   // +0x4D
};
// Callees (symbol map names; roles are LIKELY unless the lift shows them).
void worker_ring_append(std::uint32_t self0C, void *self28,
                        std::uint32_t first, std::uint32_t second,
                        std::uint32_t third, std::uint32_t fourth,
                        std::uint32_t fifth);             // 0x008C9780
// Globals: Win32-style release entries and the SSE constant pair.
extern void (*g_fn9431C0)(std::uint32_t object, std::uint32_t flag); // 0x009431C0
extern void (*g_fn943180)(std::uint32_t object);                      // 0x00943180
extern float g_f946788;                                              // 0x00946788
extern float g_f94678C;                                              // 0x0094678C
extern float g_f946784;                                              // 0x00946784
extern float g_f94677C;                                              // 0x0094677C
extern float g_f946780;                                              // 0x00946780
std::uint32_t com_release_008D4140(ComHandle8D *handle,
                                   std::uint32_t a1, std::uint32_t a2,
                                   std::uint32_t a3);
    }
}
#pragma pack(pop)
