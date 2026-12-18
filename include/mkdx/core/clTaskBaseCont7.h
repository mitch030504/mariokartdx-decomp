// ---------------------------------------------------------------------------
// clTaskBaseCont7.h - continuation views of the clTaskBase slice (B09-core).
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// Layouts reached through pointers other than the clTaskBase `this` (device
// context, sub-objects, table elements) live here so the clTaskBase mirror in
// clTaskBase.h stays the task-node's own shape. Every member carries its guest
// byte offset as `// +0xNN`.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/clTaskBase.h"

namespace mkdx {

// ---------------------------------------------------------------------------
// DeviceContext - the display/device object at [0x00EC2A08], as touched by
// 0x006A6880: a sub-object pair at +0x54/+0x58 and two pending flags the
// effect gate arms at +0x165/+0x16C. Roles inferred from that function only.
// ---------------------------------------------------------------------------
struct DeviceContext {
    u8 pad0[0x54];
    u32 field54;          // +0x54
    u32 field58;          // +0x58
    u8 pad5C[0x165 - 0x5C];
    u8 deviceFlag165;     // +0x165
    u8 pad166[0x16C - 0x166];
    u32 deviceWord16C;    // +0x16C
};

// 0x00625AB0 - builds the asset-slot table from the descriptor table at
// 0x9BC7F0 (free function: the lift shows no `this` register).
void BuildAssetSlotTable();

// 0x008D9050 - identifies the audio container/codec of a buffer: returns 0
// and writes the four-CC to *outFormat, or a negative HRESULT-style code.
s32 IdentifyFormat(u32 length, const u8 *data, u32 *outFormat);

// ---------------------------------------------------------------------------
// MenuSlot - one 0x14-byte record of the array at clTaskBase::+0x7C: a vtable
// or buffer pointer, a flags word, two parameters and a tail word.
// ---------------------------------------------------------------------------
struct MenuSlot {
    u32 slotVtable;       // +0x00
    u32 slotFlags;        // +0x04
    u32 slotParam;        // +0x08
    u32 slotSize;         // +0x0C
    u32 slotNext;         // +0x10
};

// ---------------------------------------------------------------------------
// Configuration mirror pair of 0x006F53A0. Only the members the function
// touches are listed; the offsets are the guest's and the structs are never
// laid out in memory.
// ---------------------------------------------------------------------------
struct ConfigSource {          // [0x00EAEE5C]
    u32 field9C;          // +0x9C
    u32 fieldBC;          // +0xBC
    u32 fieldC0;          // +0xC0
    u32 fieldC4;          // +0xC4
    u32 fieldD4;          // +0xD4
    u32 fieldE4;          // +0xE4
    u32 fieldE8;          // +0xE8
    u32 field2270;        // +0x2270
    u32 field22C8;        // +0x22C8
    u32 field2278[0x14];  // +0x2278
    u32 field22CC[0x14];  // +0x22CC
    u32 field231C[0x86];  // +0x231C
    u32 field2534[0x1E];  // +0x2534
    u32 field25AC[0x50];  // +0x25AC
    u8 field672[5][0xC];  // +0x672  six even-offset bytes per record
    u8 field760[0x86 * 8];// +0x760  8-byte stride entries
};

struct ConfigTarget {          // [0x00EAEEB8]
    u32 field4B8;         // +0x4B8
    u32 field4BC;         // +0x4BC
    u32 field4C0;         // +0x4C0
    u32 field4C4;         // +0x4C4
    u32 field4C8;         // +0x4C8
    u32 field4CC[0x14];   // +0x4CC
    u32 field51C[0x14];   // +0x51C
    u32 field56C[0x86];   // +0x56C
    u32 field784[0x1E];   // +0x784
    u32 field7FC[0x50];   // +0x7FC
    u32 field93C;         // +0x93C
    u32 field940;         // +0x940
    u32 field944;         // +0x944
    u32 field948;         // +0x948
    u32 field94C;         // +0x94C
    u32 field950;         // +0x950
    u8 field954[0xA * 5]; // +0x954  five gate bytes per record
    u8 field986[0xA];     // +0x986  one pass byte per index list
};

// ---------------------------------------------------------------------------
// MenuBindEntry - one 0x10-byte slot of the binding table at
// [0x00EAEE5C]+0x2F0 walked by 0x006CF1B0: two keys, a use count and an
// auxiliary count.
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// LobbyEntry - one 0x638-byte record at [0x00EC6700 + index*0x638] filled by
// 0x008ACF50 from the packed configuration stream. Only the option bytes the
// decoder writes are listed (neutral names: their meaning is not established).
// ---------------------------------------------------------------------------
struct LobbyEntry {
    u8 field75;           // +0x75
    u8 field76;           // +0x76
    u8 field77;           // +0x77
    u8 field78;           // +0x78
    u8 field79;           // +0x79
    u8 field7A;           // +0x7A
    u8 field7B;           // +0x7B
    u8 field7C;           // +0x7C
    u8 field7D;           // +0x7D
    u8 field7E;           // +0x7E
    u8 field7F;           // +0x7F
    u16 field80w;         // +0x80
    u8 field82;           // +0x82
    u8 field83;           // +0x83
    u8 field84;           // +0x84
    u8 field85;           // +0x85
    u8 field86;           // +0x86
    u8 field87;           // +0x87
    u8 field88;           // +0x88
    u8 fieldE7;           // +0xE7
    u8 field103;          // +0x103
    u8 field11F;          // +0x11F
};

// ---------------------------------------------------------------------------
// OffsetTable - the offset/pointer block adjusted by 0x0089B220 and 0x0089B7B0.
// Each dword is shifted by one of two deltas, and -1 stays -1 (mapped to 0).
// Superset of both functions; the offsets are the guest's.
// ---------------------------------------------------------------------------
struct OffsetTable {
    u32 f04;              // +0x04
    u32 f14;              // +0x14
    u32 f18;              // +0x18
    u32 f6C;              // +0x6C
    u32 fAC;              // +0xAC
    u32 fB8;              // +0xB8
    u32 fBC;              // +0xBC
    u32 f12C;             // +0x12C
    u32 f154;             // +0x154
    u32 f1A0;             // +0x1A0
    u32 f1C8;             // +0x1C8
    u32 f218;             // +0x218
    u32 f240;             // +0x240
    u32 f290;             // +0x290
    u32 f2A8;             // +0x2A8
    u32 f2C8;             // +0x2C8
    u32 f2CC;             // +0x2CC
    u32 f2D0;             // +0x2D0
    u32 f2D4;             // +0x2D4
    u32 f2DC;             // +0x2DC
    u32 f2E0;             // +0x2E0
    u32 f2E8;             // +0x2E8
    u32 f2EC;             // +0x2EC
    u32 f2F4;             // +0x2F4
    u32 f2F8;             // +0x2F8
    u32 f31C;             // +0x31C
    u32 f320;             // +0x320
    u32 f324;             // +0x324
    u32 f354;             // +0x354
    u32 f364;             // +0x364
    u32 f368;             // +0x368
};

struct MenuBindEntry {
    u32 key0;             // +0x00
    u32 key1;             // +0x04
    u32 count;            // +0x08
    u32 extra;            // +0x0C
};

} // namespace mkdx
