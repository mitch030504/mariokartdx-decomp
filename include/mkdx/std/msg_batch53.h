#pragma once
// ---------------------------------------------------------------------------
// msg_batch53.h - msg shapes of the cont-msg15 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// The structures are declared packed so the declared layout matches the
// `// +0xNN` offsets.
// ---------------------------------------------------------------------------
#include <cstddef>
#include <cstdint>
#include "std_common.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 00870740 - GetMonitorInfoW-flavoured wrapper (symbol-map name
// msg_getmonitorinfow).  One stack argument (info, [ebp+8]) and one register
// argument (desc, in esi, never saved or set); ret 4; returns eax.
//   if ([0xEC3889] == 0) {
//     [0xEC3889] = 1; handle = [0x943150](textA1397C);
//     if (handle) {
//       size = 0x94; memset(buffer, 0, 0x90); [0x9430F0](&size);
//       if (*(buffer+0xC) == 2) [0xEC388C] = [0x943158](handle, textA1398C);
//       else                   [0xEC388C] = [0x943158](handle, textA1399C);
//     }
//   }
//   fn = [0xEC388C];
//   if (fn) { fn(info); cookie; return eax; }
//   if (info == (void*)0x12340042 && desc != 0 && desc->+0 >= 0x28) {
//     if ([0x943678](0x30, 0, &rect, 0) != 0) {
//       fn2 = [0x94364C];
//       desc->+4 = desc->+8 = 0;
//       desc->+0xC  = fn2(0);
//       desc->+0x10 = fn2(1);
//       desc->+0x14 = rect[0]; desc->+0x18 = rect[1];
//       desc->+0x1C = rect[2]; desc->+0x20 = rect[3];
//       desc->+0x24 = 1; cookie; return 1;
//     }
//   }
//   cookie; return 0;
// The 0x12340042 tag and the function-pointer roles are not established.
// ---------------------------------------------------------------------------
class MonitorDesc {
public:
    std::uint32_t _Size0;                    // +0x00 (checked >= 0x28)
    std::uint32_t _Word4;                    // +0x04
    std::uint32_t _Word8;                    // +0x08
    std::uint32_t _WordC;                    // +0x0C
    std::uint32_t _Word10;                   // +0x10
    std::uint32_t _Word14;                   // +0x14
    std::uint32_t _Word18;                   // +0x18
    std::uint32_t _Word1C;                   // +0x1C
    std::uint32_t _Word20;                   // +0x20
    std::uint32_t _Word24;                   // +0x24
};
extern std::uint8_t g_byteEC3889;            // 0x00EC3889 (one-time init flag)
extern void *g_ptrEC388C;                    // 0x00EC388C
extern const char g_textA1397C[];            // 0x00A1397C
extern const char g_textA1398C[];            // 0x00A1398C
extern const char g_textA1399C[];            // 0x00A1399C
// Win32 entries resolved through pointers; roles are not established.
extern void *(*g_fn943150)(const char *text); // 0x00943150
extern void (*g_fn9430F0)(void *monitorInfo); // 0x009430F0
extern void *(*g_fn943158)(void *handle, const char *text); // 0x00943158
extern void *g_fn94364C;                     // 0x0094364C
extern std::uint32_t (*g_fn943678)(std::uint32_t a, std::uint32_t b,
                                   void *out, std::uint32_t d); // 0x00943678
void *crt_memset(void *dst, int value, std::size_t size);       // 0x008C6F7E
void __security_check_cookie();              // 0x008C68A1 (scaffolding)
std::uint32_t get_monitor_info_00870740(void *info, MonitorDesc *desc);
    }
}
#pragma pack(pop)
