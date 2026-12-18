// ---------------------------------------------------------------------------
// pack6.h - the packaged-entry decoder 0x008B0EE0 (continuation pass
// cont-backend6-res).
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// The body walks a bounded index range, formats a device name, decodes an
// allocated 0x16D-byte entry, and feeds the surviving entries into the
// caller's tables. The global function pointers at 0x943xxx are the guest's
// imported helpers; their roles are named only where the symbol map names
// them.
// ---------------------------------------------------------------------------
#pragma once

#include "Common.h"

namespace serial {

// --- guest globals ---------------------------------------------------------
extern GuestPtr g_fn943080;          // 0x00943080  called to format/build strings
extern GuestPtr g_fn943374;          // 0x00943374  allocator (size argument)
extern GuestPtr g_fn943480;          // 0x00943480  free
extern GuestPtr g_fn9434CC;          // 0x009434CC
extern GuestPtr g_fn943658;          // 0x00943658
extern GuestPtr g_fn94365C;          // 0x0094365C
extern GuestPtr g_pGlobalEAB8A0;     // 0x00EAB8A0
extern GuestPtr g_strA10168;         // 0x00A10168
extern GuestPtr g_strA10178;         // 0x00A10178
extern GuestPtr g_u16Table9B0EB4;    // 0x009B0EB4  zero-terminated u16 table
extern GuestPtr g_heapCountEAF02C;   // 0x00EAF02C  live heap block counter

// --- the 0x16D-byte entry built by the decoder ----------------------------
struct PackedEntry {
    u32 field00;                        // +0x00
    u32 field04;                        // +0x04
    u32 field08;                        // +0x08
    u32 field0C;                        // +0x0C  (later read as two u16 halves)
    u32 field10;                        // +0x10
    u16 field14;                        // +0x14
    u8 field16;                         // +0x16
    u8 field17;                         // +0x17
    u8 field18;                         // +0x18
    u16 field19;                        // +0x19
    u32 field1B;                        // +0x1B
    u32 field1F;                        // +0x1F
    u8 tail23[0x14A];                    // +0x23..0x16C
};

// --- the caller's entry sink [ebp+0x1C] ------------------------------------
struct EntrySink {
    u32 pad00[8];                       // +0x00..0x1F
    u16 field20;                        // +0x20
    u16 field22;                        // +0x22
};

// --- the caller's counter [ebp+0x20] --------------------------------------
struct EntryCounter {
    u32 count;                          // +0x00
};

// --- out-of-batch functions ----------------------------------------------
void network__member_008B0AD0(u32 a, u32 b, u32 c, u32 d);  // 0x008B0AD0
bool uses_crt_008B0CC0(const u16 *name, u32 index);          // 0x008B0CC0
bool uses_crt_008B0DD0(u16 *out, u32 index);                 // 0x008B0DD0
void d3d10_resource_helper_008B12A0(u32 a1, u32 a2, u32 a3, u32 a4, u32 a5,
                                   u32 a6, u32 a7, u32 a8, u32 a9); // 0x008B12A0
void uses_cabinet_008B1400(u16 *out574, const u16 *in374);   // 0x008B1400
void *memset(void *dst, int value, u32 size);                // 0x008C6F7E

} // namespace serial
