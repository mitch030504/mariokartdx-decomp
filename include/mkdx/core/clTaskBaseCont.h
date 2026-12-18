// ---------------------------------------------------------------------------
// clTaskBaseCont.h - helper layouts of the clTaskBase continuation
// (cont-task5-cltask, B09-core).
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// Same rule as clTaskBase.h: every member carries its guest byte offset as
// `// +0xNN`; the mirrors are never laid out in memory.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/clTaskBase.h"

namespace mkdx {

// ---------------------------------------------------------------------------
// DeferredEntry - one node of the tree walked by 0x0084A090 (the element
// layout of an MSVC std::map-style container: left/right/parent at +0..+8, a
// colour byte at +0x35). The payload holds a vtable object at +0x28 and a
// signed counter at +0x2C.
// ---------------------------------------------------------------------------
struct DeferredEntry {
    u32 left00;           // +0x00
    u32 right04;          // +0x04
    u32 parent08;         // +0x08
    u8 pad0C[0x28 - 0x0C];
    u32 object28;         // +0x28  vtable-bearing payload object
    s32 count2C;          // +0x2C  signed release counter
    u8 pad30[0x35 - 0x30];
    u8 color35;           // +0x35  tree colour/nil byte
};

// ---------------------------------------------------------------------------
// DeferredQueue - the container purged by 0x0084A090: a map header at +0x04,
// an element count at +0x10 and a second refcounted pair at +0x14/+0x18 (the
// two words released through [0x9431C0] at entry and [0x943180] at exit).
// ---------------------------------------------------------------------------
struct DeferredQueue {
    u32 header04;         // +0x04  tree header (sentinel) node
    u8 pad08[0x10 - 0x08];
    u32 count10;          // +0x10  live element count
    u32 field14;          // +0x14  pair first word (address taken)
    u32 field18;          // +0x18  pair second word (released)

    void Purge();         // 0x0084A090
};

// ---------------------------------------------------------------------------
// TaskPoolOwner - the object built by 0x007444D0: four 0x1C-byte resource
// blocks at the front (data +0, size +0x10, capacity +0x14), five 0x700-byte
// arrays of 0x40 such blocks from +0x70 (constructed with element ctor
// 0x00405720 and argument 0x00404710), five more blocks from +0x2470 and a
// single-node list pointer at +0x2524.
// ---------------------------------------------------------------------------
struct TaskPoolOwner {
    u32 block0Data;       // +0x00
    u32 block0Size;       // +0x10
    u32 block0Capacity;   // +0x14
    u32 block1Data;       // +0x1C
    u32 block1Size;       // +0x2C
    u32 block1Capacity;   // +0x30
    u32 block2Data;       // +0x38
    u32 block2Size;       // +0x48
    u32 block2Capacity;   // +0x4C
    u32 block3Data;       // +0x54
    u32 block3Size;       // +0x64
    u32 block3Capacity;   // +0x68

    u32 tail0Data;        // +0x2470
    u32 tail0Size;        // +0x2480
    u32 tail0Capacity;    // +0x2484
    u32 tail1Data;        // +0x248C
    u32 tail1Size;        // +0x249C
    u32 tail1Capacity;    // +0x24A0
    u32 tail2Data;        // +0x24A8
    u32 tail2Size;        // +0x24B8
    u32 tail2Capacity;    // +0x24BC
    u32 tail3Data;        // +0x24C4
    u32 tail3Size;        // +0x24D4
    u32 tail3Capacity;    // +0x24D8
    u32 tail4Data;        // +0x24E0
    u32 tail4Size;        // +0x24F0
    u32 tail4Capacity;    // +0x24F4
    u32 tail5Data;        // +0x24FC
    u32 tail5Size;        // +0x250C
    u32 tail5Capacity;    // +0x2510
    u32 listNode;         // +0x2524

    void InitPool();      // 0x007444D0
};

// ---------------------------------------------------------------------------
// BootStateNode - the object at [0x00EC3738] read by 0x007B7850: a command id
// at +0x10, a gate byte at +0x14 and a state word/index pair at +0xF0/+0xFC.
// ---------------------------------------------------------------------------
struct BootStateNode {
    u32 command10;        // +0x10
    u8 gate14b;           // +0x14
    u8 pad15[0xF0 - 0x15];
    u32 stateF0;          // +0xF0
    u32 indexFC;          // +0xFC
};


// ---------------------------------------------------------------------------
// TaskRecordOwner - the large record initialised by 0x0069E7D0: eight
// vector-like triples at the front (size +0x10, capacity +0x14), four more
// from +0x428, state blocks from +0x568, and a tail of counters/handles from
// +0x1F58 to +0x2788. One member per guest offset; the mirror is never laid
// out in memory.
// ---------------------------------------------------------------------------
struct TaskRecordOwner {
    u32 field00;      // +0x00
    u32 field10;    // +0x10
    u32 field14;    // +0x14
    u32 field1C;    // +0x1C
    u32 field2C;    // +0x2C
    u32 field30;    // +0x30
    u32 field38;    // +0x38
    u32 field48;    // +0x48
    u32 field4C;    // +0x4C
    u32 field54;    // +0x54
    u32 field64;    // +0x64
    u32 field68;    // +0x68
    u32 field70;    // +0x70
    u32 field80;    // +0x80
    u32 field84;    // +0x84
    u32 field418;    // +0x418
    u32 field428;    // +0x428
    u32 field42C;    // +0x42C
    u32 field434;    // +0x434
    u32 field444;    // +0x444
    u32 field448;    // +0x448
    u32 field4C0;    // +0x4C0
    u32 field4D0;    // +0x4D0
    u32 field4D4;    // +0x4D4
    u32 field4DC;    // +0x4DC
    u32 field4EC;    // +0x4EC
    u32 field4F0;    // +0x4F0
    u32 field568;    // +0x568
    u32 field56C;    // +0x56C
    u32 field570;    // +0x570
    u32 field578;    // +0x578
    u32 field57C;    // +0x57C
    u32 field580;    // +0x580
    u32 field588;    // +0x588
    u32 field58C;    // +0x58C
    u32 field590;    // +0x590
    u32 field598;    // +0x598
    u32 field59C;    // +0x59C
    u32 field5A0;    // +0x5A0
    u32 field5A4;    // +0x5A4
    u32 field1F58;    // +0x1F58
    u32 field1FD2;    // +0x1FD2
    u32 field2270;    // +0x2270
    u32 field2274;    // +0x2274
    u32 field22C8;    // +0x22C8
    u32 field26EC;    // +0x26EC
    u32 field26F0;    // +0x26F0
    u32 field26F4;    // +0x26F4
    u32 field26F8;    // +0x26F8
    u32 field26FC;    // +0x26FC
    u32 field2700;    // +0x2700
    u32 field2702;    // +0x2702
    u32 field2704;    // +0x2704
    u32 field2708;    // +0x2708
    u32 field270C;    // +0x270C
    u32 field2724;    // +0x2724
    u32 field2738;    // +0x2738
    u32 field273C;    // +0x273C
    u32 field2740;    // +0x2740
    u32 field2744;    // +0x2744
    u32 field274C;    // +0x274C
    u32 field2754;    // +0x2754
    u32 field2758;    // +0x2758
    u32 field275C;    // +0x275C
    u32 field2760;    // +0x2760
    u32 field2764;    // +0x2764
    u32 field2768;    // +0x2768
    u32 field276C;    // +0x276C
    u32 field2770;    // +0x2770
    u32 field2774;    // +0x2774
    u32 field2778;    // +0x2778
    u32 field277C;    // +0x277C
    u32 field2780;    // +0x2780
    u32 field2784;    // +0x2784
    u32 field2788;    // +0x2788

    void InitRecord();    // 0x0069E7D0
};


// ---------------------------------------------------------------------------
// Sub9FC60C - the sub-object at +0x98 of the 0x9FC60C task node (0x007B6660):
// a vtable at +0x00, a float at +0x04, a byte at +0x08, words at +0x84/+0x88
// and a byte at +0x8C; +0x0C is handed to the UI asset loader.
// ---------------------------------------------------------------------------
struct Sub9FC60C {
    u32 vtable;          // +0x00
    float field04f;      // +0x04
    u8 field08b;         // +0x08
    u32 sub84;          // +0x84
    u32 sub88;          // +0x88
    u8 sub8Cb;          // +0x8C
};


// ---------------------------------------------------------------------------
// SourceRecord - the record validated and decoded by 0x008D4580: a 32-bit
// value at +0x04 and a check value at +0x08 (both stored big-endian), bytes at
// +0x03/+0x07/+0x0B and four 16-bit words from +0x1C.
// ---------------------------------------------------------------------------
struct SourceRecord {
    u8 pad0[3];
    u8 s03;           // +0x03
    u32 s04;          // +0x04
    u8 pad5[2];
    u8 s07;           // +0x07
    u32 s08;          // +0x08
    u8 pad9[2];
    u8 s0B;           // +0x0B
    u8 padC[0x1C - 0x0C];
    u16 words1C[4];   // +0x1C
};

} // namespace mkdx
