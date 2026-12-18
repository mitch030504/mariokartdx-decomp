// ---------------------------------------------------------------------------
// asset_cont8.h - continuation of the `asset` group (cont-asset8).
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// Same rules as the earlier continuations: every class carries only the
// fields its functions reach, with the guest byte offset in `// +0xNN`
// comments, and every helper is declared with its VA.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"
#include "mkdx/core/asset.h"
#include "mkdx/core/asset_cont4.h"
#include "mkdx/core/asset_cont5.h"
#include "mkdx/core/asset_cont6.h"
#include "mkdx/core/asset_cont7.h"

namespace mkdx {

// ---------------------------------------------------------------------------
// 0x007A3990 - grand-prix order bonus parameter owner (this in EDI, no stack
// arguments, no return value). The function fills +0x9C..+0xB8 from tables
// selected by the global selector [0x00EB8F88] (switch over 0..8) and by the
// index globals [0x00EB8FA4] / [0x00EB8FA8] / [0x00EB8FAC]; the table base is
// [0x00EB8FB0]. Records are read at (row * stride + 0x18-relative name base +
// column * 8 or 0x10) - the strides per case are in the source.
// ---------------------------------------------------------------------------
class GrandPrixOrderBonusOwner {
public:
    u8 pad00[0x9C];
    u32 field9C;              // +0x9C
    u32 fieldA0;              // +0xA0
    u32 fieldA4;              // +0xA4
    u32 fieldA8;              // +0xA8
    u32 fieldAC;              // +0xAC
    u32 fieldB0;              // +0xB0
    u32 fieldB4;              // +0xB4
    u32 fieldB8;              // +0xB8
};

// 0x007A3990 - see above (object in EDI).
void GrandPrixOrderBonusParamB(GrandPrixOrderBonusOwner *self);

// ---------------------------------------------------------------------------
// 0x005ED560 - PSH asset submit owner (this in EDX/ESI, ret 8). +0x10 is the
// amount added to the two running counters, +0x28 the object holding the
// +0x14C flag and the +0x124..+0x148 float block, +0x30 an object whose +0x0C
// dword is submitted, +0x34 the block id and +0x50 the object released at the
// end. +0xC8 (read through x87, `@extra`) is a float multiplier. The entry ECX
// pointer is read at +0xC (third implicit argument).
// ---------------------------------------------------------------------------
class PshSubmitOwner {
public:
    u8 pad00[0x10];
    u32 field10;              // +0x10
    u8 pad14[0x14];
    u32 field28;              // +0x28
    u8 pad2C[4];
    u32 field30;              // +0x30
    u32 field34;              // +0x34
    u8 pad38[0x18];
    u32 field50;              // +0x50
    u8 pad54[0x74];
    float fieldC8;            // +0xC8
};

// 0x005ED560 - the 0x14-byte record in EDI: four dwords and a flag byte; the
// dwords are hashed in place when the flag is set.
class PshSubmitRecord {
public:
    u32 field00;              // +0x00
    u32 field04;              // +0x04
    u32 field08;              // +0x08
    u32 field0C;              // +0x0C
    u8 field10;               // +0x10
};

// 0x005ED560 - see above (this in EDX, id and record as stack arguments,
// pointer argument in ECX).
void PshAssetSubmit(PshSubmitOwner *self, u32 id, PshSubmitRecord *record,
                    void *ecxArg);

// ---------------------------------------------------------------------------
// 0x0060FBB0 - kart entry array owner (this in EBX, owner at [ebp+8], ret 4).
// +0x2C is the object whose +0x38 field is the entry count; +0x9C begins an
// array of 0x1C-byte name records (a GuestString at +0); +0xE9C an array of
// two-word entry flags (4 bytes each); +0x2558 the count and +0x255C/+0x2560/
// +0x2564/+0x2568 four parallel arrays allocated here; +0x2578 and +0x258C are
// cursor arrays written by the handle branches.
// ---------------------------------------------------------------------------
struct EntryFlags {
    u16 kind;                 // +0x00
    u16 sub;                  // +0x02
};

class KartEntryOwner {
public:
    u8 pad00[0x2C];
    u32 field2C;              // +0x2C
    u8 pad30[0x6C];
    GuestString field9C;      // +0x9C (0x1C-byte records)
    u8 padB4[0xDE8];
    EntryFlags fieldE9C[0x5AF]; // +0xE9C
    u32 field2558;            // +0x2558
    u32 field255C;            // +0x255C
    u32 field2560;            // +0x2560
    u32 field2564;            // +0x2564
    u32 field2568;            // +0x2568
    u8 pad256C[0x0C];
    u32 field2578;            // +0x2578
    u8 pad257C[0x10];
    u32 field258C;            // +0x258C
};

// 0x0060FBB0 - see above (owner at [ebp+8] in EBX, ret 4).
void KartEntryArrayBuild(KartEntryOwner *self);

// ---------------------------------------------------------------------------
// 0x006851B0 - normal kart owner (owner at [ebp+8] in EBX, ret 4). +0x21C /
// +0x21D / +0x234 are flags, +0x220/+0x224/+0x228/+0x22C/+0x230 selectors,
// +0x818 an object whose vtable drives the transform calls, +0x83C..+0x848 the
// computed transform, +0x8A4 the current kart slot. The +0x894 slot array,
// the +0xAA8 vector array and the +0xB2C output records are reached by
// indexed/lea accesses.
// ---------------------------------------------------------------------------
class NormalKartUpdateOwner {
public:
    u8 pad00[0x21C];
    u8 field21C;              // +0x21C
    u8 field21D;              // +0x21D
    u8 pad21E[2];
    u32 field220;             // +0x220
    u32 field224;             // +0x224
    u32 field228;             // +0x228
    u32 field22C;             // +0x22C
    u32 field230;             // +0x230
    u8 field234;              // +0x234
    u8 pad235[0x5E3];
    u32 field818;             // +0x818
    u8 pad81C[0x20];
    u32 field83C;             // +0x83C
    u32 field840;             // +0x840
    u32 field844;             // +0x844
    u32 field848;             // +0x848
    u8 pad84C[0x58];
    u32 field8A4;             // +0x8A4
};

// 0x006851B0 - see above (owner at [ebp+8] in EBX, ret 4).
void NormalKartUpdate(NormalKartUpdateOwner *self);

// ---------------------------------------------------------------------------
// 0x0073B6A0 - bridge-back entry owner (owner at [ebp+8] in EBX, ret 4).
// +0x20 is the string object, +0x30/+0x34 gate the +0x258C build, +0x90 begins
// the 0x1C-byte name records, +0xE90 the two-word entry flags (4 bytes each),
// +0x2590 the count, +0x2594/+0x2598/+0x259C/+0x261C the four parallel arrays,
// +0x2644/+0x2648 and +0x2650/+0x2654 the selector bitmaps, +0x265D the
// one-shot guard and +0x18CB90 the matched index. +0x2558/+0x256C are cursor
// arrays; +0x2490/+0x24AC two embedded strings.
// ---------------------------------------------------------------------------
struct EntryFlags8 {
    u16 kind;                 // +0x00
    u16 sub;                  // +0x02
};

class BridgeBackOwner {
public:
    u8 pad00[0x20];
    u32 field20;              // +0x20
    u8 pad24[0xC];
    u32 field30;              // +0x30
    u32 field34;              // +0x34
    u8 pad38[0x58];
    GuestString field90;      // +0x90 (0x1C-byte records)
    u8 padA8[0xDE8];
    EntryFlags8 fieldE90[0x585]; // +0xE90
    u32 field24A4;            // +0x24A4
    u8 pad24A8[4];
    u32 field24AC;            // +0x24AC
    u8 pad24B0[0x10];
    u32 field24C0;            // +0x24C0
    u8 pad24C4[0xC8];
    u32 field258C;            // +0x258C
    u32 field2590;            // +0x2590
    u32 field2594;            // +0x2594
    u32 field2598;            // +0x2598
    u32 field259C;            // +0x259C
    u8 pad25A0[0x7C];
    u32 field261C;            // +0x261C
    u8 pad2620[0x24];
    u32 field2644;            // +0x2644
    u32 field2648;            // +0x2648
    u32 field2650;            // +0x2650
    u32 field2654;            // +0x2654
    u8 pad2658[5];
    u8 field265D;             // +0x265D
    u8 pad265E[0x18A532];
    u32 field18CB90;          // +0x18CB90
};

// 0x0073B6A0 - see above (owner at [ebp+8] in EBX, ret 4).
void BridgeBackLoad(BridgeBackOwner *self);

} // namespace mkdx
