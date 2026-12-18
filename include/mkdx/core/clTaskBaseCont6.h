// ---------------------------------------------------------------------------
// clTaskBaseCont6.h - continuation layouts of the clTaskBase slice
// (cont-task6-cltask, B09-core).
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// Same rule as the earlier mirrors: every member carries its guest byte offset
// as `// +0xNN`; the mirrors are never laid out in memory.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/clTaskBaseCont.h"

namespace mkdx {

// ---------------------------------------------------------------------------
// StreamDescriptor - the small format header validated by 0x008EE890: three
// bytes at +0x01..+0x03 and a dword at +0x04. The {2, 1, 0, 0} combination
// selects one of the two creation paths; what the fields mean is not
// established (the object created is a vtable-bearing stream handle).
// ---------------------------------------------------------------------------
struct StreamDescriptor {
    u8 pad00;
    u8 field01;           // +0x01
    u8 field02;           // +0x02
    u8 field03;           // +0x03
    u32 field04;          // +0x04
};

// ---------------------------------------------------------------------------
// GuestString - the 0x1C-byte SSO string the constructor 0x006C19A0 builds on
// the stack before the registry lookup 0x00460400: inline buffer at +0x00,
// size at +0x10 and capacity at +0x14.
// ---------------------------------------------------------------------------
struct GuestString {
    u8 buffer00[0x10];    // +0x00  inline buffer (first byte is the empty NUL)
    u32 size10;          // +0x10
    u32 capacity14;      // +0x14
    u32 pad18;           // +0x18
};

// ---------------------------------------------------------------------------
// PointerGraph - the relocation header processed by 0x0085A970: four
// (count, base) pairs at +0x00/+0x04, +0x08/+0x0C, +0x10/+0x14, +0x1C/+0x20,
// +0x24/+0x28 and a walkable list at +0x18 (elements are 4-byte slots, walked
// until a null slot; each relocated pointer is handed to the callback).
// ---------------------------------------------------------------------------
struct PointerGraph {
    u32 count00;          // +0x00
    u32 base04;           // +0x04
    u32 count08;          // +0x08
    u32 base0C;           // +0x0C
    u32 count10;          // +0x10
    u32 base14;           // +0x14
    u32 base18;           // +0x18  callback list base
    u32 count1C;          // +0x1C
    u32 base20;           // +0x20
    u32 count24;          // +0x24
    u32 base28;           // +0x28
};

// ---------------------------------------------------------------------------
// PackedSource / PackedState - the two objects of 0x00721300: the source keeps
// a packed word at +0x00, three floats at +0x04/+0x08/+0x0C and nine flag
// bytes from +0x10; the destination receives a packed word at +0x00 and four
// derived bytes at +0x04..+0x07.
// ---------------------------------------------------------------------------
struct PackedSource {
    u32 bits00;           // +0x00
    float value04;        // +0x04
    float value08;        // +0x08
    float value0C;        // +0x0C
    u8 b10;               // +0x10
    u8 b11;               // +0x11
    u8 b12;               // +0x12
    u8 b13;               // +0x13
    u8 b14;               // +0x14
    u8 b15;               // +0x15
    u8 b16;               // +0x16
    u8 b17;               // +0x17
    u8 b18;               // +0x18
};

struct PackedState {
    u32 packed00;         // +0x00
    u8 byte04;            // +0x04
    u8 byte05;            // +0x05
    u8 byte06;            // +0x06
    u8 byte07;            // +0x07
};

} // namespace mkdx
