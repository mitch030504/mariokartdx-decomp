#pragma once
// ---------------------------------------------------------------------------
// msg_batch65.h - msg slice of the cont-msg16 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 0071C770 - fills the 0x3C-byte adapter descriptor twice (memset of the
// +0x04.. tail, size 0x3C and 0x40, one global pointer at +0x08, three static
// string pointers at +0x0C/+0x10/+0x14) and calls the entry at [0x94357C] with
// the descriptor.  A non-zero result with a +0x20 field above 0x20 releases the
// handle the callee left at +0x38 through [0x9431C0]; otherwise it logs
// through 0x00830E90.  The second pass swaps only the +0x14 string pointer.
// ---------------------------------------------------------------------------
class AdapterDesc {
public:
    std::uint32_t _Size0;      // +0x00  set to 0x3C
    std::uint32_t _Field4;     // +0x04  set to 0x40
    void *_Field8;            // +0x08  [0x00EAF488]
    void *_FieldC;            // +0x0C  0x009EE658
    void *_Field10;           // +0x10  0x009EE664
    void *_Field14;           // +0x14  0x009EE674 / 0x009EE6B8
    void *_Field18;           // +0x18  never written (memset only)
    std::uint32_t _Field1C;    // +0x1C  set to 0
    std::uint32_t _Field20;    // +0x20  written by the callee; compared with 0x20
    char _Reserved24[0x14];    // +0x24
    void *_Field38;           // +0x38  written by the callee; released
};
// Callees (symbol map names; roles are LIKELY unless the lift shows them).
void memset(void *dst, int value, std::uint32_t size); // 0x008C6F7E
void log_printf_va(const char *format, std::uint32_t value);  // 0x00830E90
// Globals.
extern void *g_ptrEAF488;                                  // 0x00EAF488
extern int (*g_fn94357C)(void *desc);                       // 0x0094357C
extern char g_str9EE658[];                                 // 0x009EE658
extern char g_str9EE664[];                                 // 0x009EE664
extern char g_str9EE674[];                                 // 0x009EE674
extern char g_str9EE6B8[];                                 // 0x009EE6B8
extern char g_str9EE6A0[];                                 // 0x009EE6A0
extern void (*g_fn9431C0)(void *handle, std::uint32_t flag); // 0x009431C0
void adapter_enum_0071C770();
    }
}
#pragma pack(pop)
