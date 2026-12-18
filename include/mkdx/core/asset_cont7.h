// ---------------------------------------------------------------------------
// asset_cont7.h - continuation of the `asset` group (cont-asset7).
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
#include "mkdx/core/HandleBase.h"
#include "mkdx/core/asset.h"
#include "mkdx/core/asset_cont4.h"
#include "mkdx/core/asset_cont5.h"
#include "mkdx/core/asset_cont6.h"

namespace mkdx {

// ---------------------------------------------------------------------------
// 0x00468990 - asset record loader (symbol map asset_bin_00468990).
//
// The name arrives in ECX (moved to ESI), the output record in EDI, and EDI is
// returned. The name is cut at the last '_' before the extension dot and the
// base gets ".bin" appended (the five bytes at 0x0099CBB4). The path is opened
// through a file-save context; when the stream reports a 0x54-byte element the
// record is submitted in one read, when it reports 0x48 the element is read
// into a local and copied into +0x3C..+0x4C, followed by fixed reads of
// 0xC/0x10/8/8/8 bytes. +0x00..+0x38 are the stream payload, +0x50 a two-dword
// sub-object initialised from the literal 0x0099C724.
// ---------------------------------------------------------------------------
class AssetRecord {
public:
    u32 field00;              // +0x00
    u32 field04;              // +0x04
    u32 field08;              // +0x08
    u32 field0C;              // +0x0C
    u32 field10;              // +0x10
    u32 field14;              // +0x14
    u32 field18;              // +0x18
    u32 field1C;              // +0x1C
    u32 field20;              // +0x20
    u32 field24;              // +0x24
    u32 field28;              // +0x28
    u32 field2C;              // +0x2C
    u32 field30;              // +0x30
    u32 field34;              // +0x34
    u32 field38;              // +0x38
    u32 field3C;              // +0x3C
    u32 field40;              // +0x40
    u32 field44;              // +0x44
    u32 field48;              // +0x48
    u32 field4C;              // +0x4C
    u32 field50;              // +0x50
};

// 0x00468990 - see above (name in ECX, record in EDI, returns EDI).
AssetRecord *AssetRecordLoad(AssetRecord *out, const char *name);

// 0x00943464 - IAT slot called with (stream, size, buffer); likely a
// stream/file read (role not established).
extern int (*g_iat943464)(void *stream, int size, void *buffer);  // 0x00943464


// ---------------------------------------------------------------------------
// 0x005FD500 - bookkeeping record owner ([esp+0x20] = entry ECX). +0x04 is a
// record pointer: the terminal record is copied there and both the owner and
// that record are submitted to the dongle-state path.
// ---------------------------------------------------------------------------
class BookkeepingOwner {
public:
    u8 pad00[4];
    u32 field04;              // +0x04
};

// 0x005FD500 - see above (returns the AL result of the terminal-record test).
u8 BookkeepingLoad(BookkeepingOwner *self);

// ---------------------------------------------------------------------------
// 0x007383C0 - one 0x228-byte minekart model node (symbol map
// asset_minekart_model_bin_007383C0). The node is a refcounted render object:
// +0x00 is the object the flags are set on (+0x14C, +0x366), +0x08 a
// sub-object receiving the x87 float arguments through its vtable.
// ---------------------------------------------------------------------------
class MinekartNode {
public:
    u32 field00;              // +0x00
    u32 field04;              // +0x04
    u32 field08;              // +0x08
    u32 field0C;              // +0x0C
    u8 pad10[8];
    u16 field18;              // +0x18
    u16 pad1A;
    u32 field1C;              // +0x1C
};

// 0x007383C0 - see above (owner at [ebp+8]).
void MinekartModelLoad(void *owner);

// ---------------------------------------------------------------------------
// 0x005F2E20 - PSH state owner (this in ESI). The words +0x100..+0x108 are the
// stream handles, +0x1B8..+0x1DC the float state written by the x87 chain
// (fst stores, so the values repeat), and +0x28C..+0x2D0 the committed setup
// words of the geometry pass.
// ---------------------------------------------------------------------------
class PshStateOwner {
public:
    u8 pad00[0x100];
    u32 field100;             // +0x100
    u32 field104;             // +0x104
    u32 field108;             // +0x108
    u8 pad10C[0xAC];
    float field1B8;           // +0x1B8
    float field1BC;           // +0x1BC
    float field1C0;           // +0x1C0
    float field1C4;           // +0x1C4
    float field1C8;           // +0x1C8
    float field1CC;           // +0x1CC
    float field1D0;           // +0x1D0
    float field1D4;           // +0x1D4
    float field1D8;           // +0x1D8
    float field1DC;           // +0x1DC
    u8 pad1E0[0xAC];
    u32 field28C;             // +0x28C
    u32 field290;             // +0x290
    u32 field294;             // +0x294
    u32 field298;             // +0x298
    u32 field29C;             // +0x29C
    u32 field2A0;             // +0x2A0
    u32 field2A4;             // +0x2A4
    u8 pad2A8[0x14];
    u32 field2BC;             // +0x2BC
    u32 field2C0;             // +0x2C0
    u32 field2C4;             // +0x2C4
    u32 field2C8;             // +0x2C8
    u32 field2CC;             // +0x2CC
    u32 field2D0;             // +0x2D0
};

// 0x005F2E20 - the descriptor at [ebp+0x10]; +0x28 is the PSH table object.
class PshDescriptor {
public:
    u32 field00;              // +0x00
    u32 field04;              // +0x04
    u8 pad08[4];
    u32 field0C;              // +0x0C
    u32 field10;              // +0x10
    u8 pad14[0x14];
    u32 field28;              // +0x28
    u8 pad2C[0x10];
    u32 field3C;              // +0x3C
};

// 0x005F2E20 - see above (this in ECX, three stack args, ret 0xC).
void PshStateSetup(PshStateOwner *self, void *arg8, void *argC,
                   PshDescriptor *desc);

// ---------------------------------------------------------------------------
// 0x00785DF0 - costume parameter owner (this in ESI, no stack arguments).
// +0x04 is a float written by `fst`; +0x84 the manager whose +0x58 vtable
// receives the submissions; +0x8C an embedded resource name; +0xE8/+0xF0 the
// parameter table; +0xF4 the selected entry; +0xFC and +0x11C are the two
// index arrays (indexed writes, four visible slots each); +0x10C the compacted
// count; +0x110 a u16; +0x112..+0x119 the eight per-entry flags; +0x12C a
// sub-object pointer.
// ---------------------------------------------------------------------------
class CostumeParamOwner {
public:
    u32 pad00;
    float field04;            // +0x04
    u8 field08;               // +0x08
    u8 pad09[0x7B];
    u32 field84;              // +0x84
    u8 pad88[4];
    u32 field8C;              // +0x8C
    u8 pad90[0x58];
    u32 fieldE8;              // +0xE8
    u32 padEC;
    u32 fieldF0;              // +0xF0
    u32 fieldF4;              // +0xF4
    u32 fieldF8;              // +0xF8
    u32 fieldFC[4];           // +0xFC
    u32 field10C;             // +0x10C
    u16 field110;             // +0x110
    u8 field112;              // +0x112
    u8 field113;              // +0x113
    u8 field114;              // +0x114
    u8 field115;              // +0x115
    u8 field116;              // +0x116
    u8 field117;              // +0x117
    u8 field118;              // +0x118
    u8 field119;              // +0x119
    u8 pad11A[2];
    u32 field11C[4];          // +0x11C
    u32 field12C;             // +0x12C
};

// 0x00785DF0 - see above (object in ESI).
void CostumeParamLoad(CostumeParamOwner *self);

// ---------------------------------------------------------------------------
// 0x00791EF0 - item-category owner (this in EBX). +0x3C is the render object
// whose +0x58 list receives the submissions; +0x44/+0x4C/+0x54 are the
// sub-objects whose +0x40 arrays back the 0x14-byte records; +0xA8 is the
// parameter base.
// ---------------------------------------------------------------------------
class ItemParamTableOwner {
public:
    u8 pad00[0x3C];
    u32 field3C;              // +0x3C
    u8 pad40[4];
    u32 field44;              // +0x44
    u8 pad48[4];
    u32 field4C;              // +0x4C
    u8 pad50[4];
    u32 field54;              // +0x54
    u8 pad58[0x50];
    u32 fieldA8;              // +0xA8
};

// 0x00791EF0 - see above (owner at [ebp+8] in EBX, index at [ebp+0xC]).
void ItemCategoryTableBuild(ItemParamTableOwner *owner, u32 index);

// ---------------------------------------------------------------------------
// 0x00685DF0 - jugemu kart owner (this in ECX/EDI). +0x8A4 selects an entry of
// the +0x894 array; the entry's +0x108 object resolves four ids into
// +0x1130..+0x113C. +0x1128/+0x112C are the two rebuilt objects, +0x220 the
// kart-scale index and +0x228 a resource selector; +0x21D/+0x234 are guards.
// The +0x04 member is reached through EDI after EDI was reloaded with the new
// object (the checker attributes it to this class).
// ---------------------------------------------------------------------------
class JugemuKartOwner {
public:
    u32 field04;              // +0x04
    u8 pad08[0x215];
    u8 field21D;              // +0x21D
    u8 pad21E[2];
    u32 field220;             // +0x220
    u32 pad224;
    u32 field228;             // +0x228
    u8 pad22C[8];
    u32 field234;             // +0x234
    u8 pad238[0x65C];
    u32 field894[4];          // +0x894
    u32 field8A4;             // +0x8A4
    u8 pad8A8[0x880];
    u32 field1128;            // +0x1128
    u32 field112C;            // +0x112C
    u32 field1130;            // +0x1130
    u32 field1134;            // +0x1134
    u32 field1138;            // +0x1138
    u32 field113C;            // +0x113C
};

// 0x00685DF0 - see above (object in ECX).
void JugemuKartUpdate(JugemuKartOwner *self);

// ---------------------------------------------------------------------------
// 0x00611CF0 - attract kart set owner (owner at [ebp+8] in EBX). +0x38 is the
// state (1 teardown, 2 ready), +0x3C the cached mode, +0x40 the next mode,
// +0x44 a ready byte, +0x48/+0x4C/+0x50 the three rebuilt sub-objects and
// +0x19 a flag cleared by the final submit.
// ---------------------------------------------------------------------------
class AttractKartSetOwner {
public:
    u8 pad00[0x19];
    u8 field19;               // +0x19
    u8 pad1A[0x1E];
    u32 field38;              // +0x38
    u32 field3C;              // +0x3C
    u32 field40;              // +0x40
    u8 field44;               // +0x44
    u8 pad45[3];
    u32 field48;              // +0x48
    u32 field4C;              // +0x4C
    u32 field50;              // +0x50
};

// 0x00611CF0 - see above (two stack arguments, ret 8).
void AttractKartSetLoad(AttractKartSetOwner *self, u32 mode);

// ---------------------------------------------------------------------------
// 0x0079BB90 - item-category draw owner (owner at [ebp+8] in EBX, ret 4).
// +0x84 is the render/list object whose +0x58 vtable receives the records,
// +0x94 and +0x100 are table bases and +0x1A0 the index sub-object.
// ---------------------------------------------------------------------------
class ItemCategoryDrawOwner {
public:
    u8 pad00[0x84];
    u32 field84;              // +0x84
    u8 pad88[0x0C];
    u32 field94;              // +0x94
    u8 pad98[0x68];
    u32 field100;             // +0x100
    u8 pad104[0x9C];
    u32 field1A0;             // +0x1A0
};

// 0x0079BB90 - see above (owner at [ebp+8], ret 4).
void ItemCategoryDraw(ItemCategoryDrawOwner *self);

// 0x007B0CE0 - the same table build as 00791EF0 (only stack slots and the SEH
// cookie literal differ); kept as a separate function because the guest has two.
void ItemCategoryTableBuildB(ItemParamTableOwner *owner, u32 index);

} // namespace mkdx
