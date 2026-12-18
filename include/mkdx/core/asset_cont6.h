// ---------------------------------------------------------------------------
// asset_cont6.h - continuation of the `asset` group (cont-asset6).
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"
#include "mkdx/core/HandleBase.h"
#include "mkdx/core/asset.h"
#include "mkdx/core/asset_cont4.h"
#include "mkdx/core/asset_cont5.h"

namespace mkdx {

// ---------------------------------------------------------------------------
// 0x007A5EF0 - popup background asset constructor (symbol map
// asset_popup_bg_pac_007A5EF0). One stack argument: the object ([ebp+8]).
//
// The object is cleared (+0x00/+0x04/+0x08/+0x0C), a refcounted temporary from
// [0x00EC3758] is initialised and released again, and one of two pac names is
// loaded into a 0x44-byte FileResource: "common_tex/tex/popup_bg.pac"
// (0x009F71C4) when the mode byte at [0x00EAD0D0] is 1, "common_tex/tex/
// popup_vs.pac" (0x009FA90C) otherwise. +0x14 is set to 1, +0x10/+0x18 are
// cleared at the end; +0x11 and the word at +0x1C are cleared up front.
// ---------------------------------------------------------------------------
class PopupBgObject {
public:
    u32 field00;              // +0x00
    u32 field04;              // +0x04
    u32 field08;              // +0x08
    u32 field0C;              // +0x0C
    u8 field10;               // +0x10
    u8 field11;               // +0x11
    u8 pad12[2];
    u32 field14;              // +0x14
    u32 field18;              // +0x18
    u16 field1C;              // +0x1C
};

// 0x00796BE0 - initialises the local pair at [ebp-0x38] against the owner in
// ECX (role not established).
void Sub796BE0(void *owner, void *pair);
// 0x0060D960 - called with the constructed object in ESI (role not
// established: it follows the pair init and precedes the pair release).
void Sub60D960(void *object);

// 0x007A5EF0 - see above.
void PopupBgPacLoad(PopupBgObject *self);

// 0x005FDA90 - "Bookkeeping/ErrLogCleared_1505.bin" probe and error-log reset.

// 0x007C01D0 - one-time "KingTeresaOpened.bin" probe.
void KingTeresaOpenedLoad();

// 0x0071B300 - network configuration boot step.
bool NetConfigLoad();

// 0x007BF400 - one table value remapped through a per-selector switch.
u32 ItemCategoryRemap(u32 index, u32 selector);

// ---------------------------------------------------------------------------
// 0x006F71A3 / 0x006F71FA - jugemu model/parts texture setup (symbol map
// asset_jugemu_model_bin_006F71A3 / _006F71FA; the two addresses are one
// region: 006F71FA is its loop label). Object in EDI; EBX is a fallback
// callback called with two zero arguments when a CRT allocation fails.
//
// +0x38/+0x3C/+0x40/+0x44 are four texture objects handed to 0x0068CD70 with
// the descriptors 0x009ECC90 / 0x009ECCBC / 0x009ECCE4 / 0x009ECD14;
// +0x5C is a bit array with +0x60 slots; +0x70..+0x7C are float fields;
// +0x80/+0x84 are two parallel 3-entry arrays; +0x88 the entry count.
// ---------------------------------------------------------------------------
class JugemuTextureOwner {
public:
    u8 pad00[0x38];
    u32 field38;              // +0x38
    u32 field3C;              // +0x3C
    u32 field40;              // +0x40
    u32 field44;              // +0x44
    u8 pad48[0x14];
    u32 field5C;              // +0x5C
    u32 field60;              // +0x60
    u8 pad64[0x0C];
    float field70;            // +0x70
    float field74;            // +0x74
    float field78;            // +0x78
    float field7C;            // +0x7C
    u32 field80;              // +0x80
    u32 field84;              // +0x84
    u32 field88;              // +0x88
};

// Fallback callback supplied in EBX by the caller (two stack arguments).
typedef void (*JugemuFallback)(u32, u32);

// 0x0068CD70 - creates one texture entry from a descriptor.
void Sub68CD70(void *object, u32 descriptor, void *out, u32 count, u32 a,
               u32 b);   // 0x0068CD70

// 0x006F71A3 - head of the region; cursor (ESI) and count ([esp+8]) arrive
// from the caller.
bool JugemuModelInit(JugemuTextureOwner *self, JugemuFallback fallback,
                     u32 *cursor, s32 count);
// 0x006F71FA - the shared loop label; not a separate function (see REPORT).
void JugemuModelTail();

// ---------------------------------------------------------------------------
// 0x00780790 - clone-battle course parameter loader (symbol map
// asset_clonebattlecourseparam_bin_00780790). Object in EDI; it reads the
// record opened at 0x009A42E8, walks its 0x28-byte entries to select the last
// entry whose +0x00 is <= the limit from [0x00EAEE5C]+0xD4, copies two of its
// fields, allocates field98*8 bytes and duplicates the first field98 entries
// after the copy, then doubles field98.
// ---------------------------------------------------------------------------
class CloneBattleParamOwner {
public:
    u8 pad000[0x90];
    u32 field90;              // +0x90
    u32 field94;              // +0x94
    u32 field98;              // +0x98
};

// 0x00780790 - see above.
void CloneBattleParamLoad(CloneBattleParamOwner *self);

// ---------------------------------------------------------------------------
// 0x005FDA90 - "Bookkeeping/ErrLogCleared_1505.bin" probe and error-log
// reset (symbol map asset_errlogcleared_1505_bin_005FDA90). One stack
// argument: the owner ([ebp+8], ret 4) whose +0x04 is used.
//
// The body only runs when the string at 0x009B2264 ("1812") is not less than
// the one at 0x009B5344 ("1505") in the guest's inlined 2-byte strcmp. It
// initialises a file-save context, probes the file on "F:/" in "rb" mode and,
// when the probe fails, resets the owner's log through 0x005FFB20 and submits
// the bookkeeping record through clFileSaveSystemUpdate; the context is
// stepped and finalised on every path.
// ---------------------------------------------------------------------------
class ErrLogOwner {
public:
    u8 pad00[4];
    u32 field04;              // +0x04
};

// 0x005FFB20 - resets the error log of the owner (role LIKELY).
void Sub5FFB20(void *owner, u32 value);

// 0x005FDA90 - see above.
void ErrLogClearedLoad(ErrLogOwner *owner);   // ret 4

// 0x0074BC90 - ranking record load/submit (symbol map
// asset_recordranking_02d_01d_02d__0074BC90). Six stack arguments: the
// 0x1E0-byte source record and the five numbers of the
// "RecordRanking_%02d%01d%02d%01d%02d.bin" name. Returns true unless the
// ranking lookup's extra-record path reports a hit.
bool RecordRankingLoad(void *source, s32 v0, s32 v1, s32 v2, s32 v3,
                       s32 v4);

// ---------------------------------------------------------------------------
// 0x00601050 - "TestMode/testmode.bin" loader (symbol map
// asset_testmode_bin_00601050). Object in EDI; +0x04 points at the state
// object whose +0x00/+0x08/+0x0C/+0x10 dwords and +0xA0 byte are touched.
// Returns the AL result of the load / submission chain.
// ---------------------------------------------------------------------------
class TestModeOwner {
public:
    u8 pad00[4];
    u32 field04;              // +0x04
};

// 0x00601050 - see above.
bool TestModeLoad(TestModeOwner *self);

// ---------------------------------------------------------------------------
// 0x00785390 - roll-item slot writer (symbol map
// msg_popup_yn06_swtex_roll_item_00785390). The object arrives in EAX and is
// held in ESI; one stack argument (ret 4) is subtracted from +0x44 to select
// two table indices. Three 0x14-byte records {owner, four floats} are written
// through vtable slot 9 of the +0x70 object reachable from the render
// manager; the floats are the lift's literal _fp0/_fp1 stores.
// ---------------------------------------------------------------------------
class RollItemOwner {
public:
    u8 pad00[0x18];
    u32 field18;              // +0x18
    u32 field1C;              // +0x1C
    u32 field20;              // +0x20
    u8 pad24[0x20];
    u32 field44;              // +0x44
    u32 field48[1];           // +0x48 (indexed table)
    u8 pad4C[0xEC];
    u32 field138;             // +0x138
};

// 0x00785390 - see above.
void RollItemUpdate(RollItemOwner *self, s32 arg);   // ret 4

// ---------------------------------------------------------------------------
// 0x006AE480 - item-category parameter owner. The +0x08 field points at the
// parameter manager (its +0xC40 sub-object supplies the current pair), +0x0C
// at the object with the +0x58 sub-object, +0x10 is a signed 0x34-byte entry
// index, +0x20 another table owner, +0x6C/+0x70 cache the applied pair.
// ---------------------------------------------------------------------------
class ItemCategoryOwner {
public:
    u8 pad00[8];
    u32 field08;              // +0x08
    u32 field0C;              // +0x0C
    u32 field10;              // +0x10
    u8 pad14[0x0C];
    u32 field20;              // +0x20
    u8 pad24[0x48];
    u32 field6C;              // +0x6C
    u32 field70;              // +0x70
};

// 0x006AE480 - see above.
void ItemCategoryParamApply(ItemCategoryOwner *self);   // ret 4

// 0x0076A800 - shape-table owner (+0x948 is the "loaded" byte).
class ShapeTableOwner {
public:
    u8 pad000[0x948];
    u8 field948;              // +0x948
};

// 0x0076A800 - see above.
void ShapeTableLoad(ShapeTableOwner *self);

// ---------------------------------------------------------------------------
// 0x007BD5E0 - analog-operate parameter constructor (symbol map
// asset_analogoperateparameter_bin_007BD5E0). Object in EDI; returns it in
// EAX. It seeds the fields, fills two {begin, end} pairs from the [0x943190]
// callable, allocates three sub-objects (0xEC / 0xC4 / 0x148 bytes) and four
// 0x14-byte records, then copies four dwords of the record opened at
// 0x009A3F78 into the leading fields.
// ---------------------------------------------------------------------------
class AnalogParamObject {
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
    u32 field54;              // +0x54
    u32 field58;              // +0x58
    u16 field5C;              // +0x5C
    u16 field5E;              // +0x5E
    u8 field60;               // +0x60
    u8 pad61[3];
    u32 field64;              // +0x64
    u8 field68;               // +0x68
    u8 field69[4];            // +0x69 (dword store)
    u8 field6D;               // +0x6D
    u8 pad6E[2];
    u32 field70;              // +0x70
    u32 field74;              // +0x74
    u32 field78;              // +0x78
    u16 field7C;              // +0x7C
    u8 pad7E[2];
    u32 field80;              // +0x80
    u32 field84;              // +0x84
    u16 field88;              // +0x88
    u8 pad8A[2];
    u32 field8C;              // +0x8C
    u32 field90;              // +0x90
    u32 field94[4];           // +0x94 (four allocated 0x14-byte records)
    u8 padA4[0x0C];
    u32 fieldB0;              // +0xB0
    u32 fieldB4;              // +0xB4
    u32 fieldB8;              // +0xB8
    u32 fieldBC;              // +0xBC
    u32 fieldC0;              // +0xC0
    u16 fieldC4;              // +0xC4
    u8 fieldC6;               // +0xC6
    u8 padC7[1];
    float fieldC8;            // +0xC8
    float fieldCC;            // +0xCC
    u8 padD0[8];
    u16 fieldD8;              // +0xD8
    u8 padDA[2];
    u32 fieldDC;              // +0xDC
    u32 fieldE0;              // +0xE0
};

// 0x007BD5E0 - see above.
AnalogParamObject *AnalogParamInit(AnalogParamObject *self);

// 0x0078BA10 / 0x0078C6C0 / 0x007AD940 - sub-object constructors (one
// argument in EAX, result in EAX).
void *Sub78BA10(void *object);     // 0x0078BA10
void *Sub78C6C0(void *object);     // 0x0078C6C0
void *Sub7AD940(void *object);     // 0x007AD940

// 0x0071F850 - event data-list load.
void EventDataListLoad(void *container, u32 index);   // ret 8

// 0x0071F590 - event data-list load, second container shape.
void EventDataListLoadBin(void *container, u32 index);   // ret 8

// 0x006F7100 - jugemu parts texture init.
bool JugemuPartsInit(JugemuTextureOwner *self, JugemuFallback fallback);

// 0x006F34F0 - common character pac loader (+0x20 is the "loaded" byte; the
// four 8-byte handle slots at +0x00/+0x08/+0x10/+0x18 are written through
// New8ByteBlock's EDI destination).
class CharaPacOwner {
public:
    u8 pad00[0x20];
    u8 field20;               // +0x20
};
void CharaPacLoad(CharaPacOwner *self);   // this in ECX

// ---------------------------------------------------------------------------
// 0x005EDA20 - PSH shader dispatcher (symbol map asset_setupsphere_psh).
// The object arrives in EAX; the selector is [[+0x28]+0x1AC] - 1 (0..3) and
// picks one of four setup paths, each running a ShaderVtableInit (0x008A9050)
// followed by PshVertexStreamSetup (0x005EC960). Path 3 additionally derives a
// matrix from the +0x60/+0x64/+0x68 fields and runs 0x005ED320.
// ---------------------------------------------------------------------------
class PshSetupOwner {
public:
    u8 pad00[0x28];
    u32 field28;              // +0x28
    u8 pad2C[4];
    u32 field30;              // +0x30
    u8 pad34[0x2C];
    u32 field60;              // +0x60
    u32 field64;              // +0x64
    u32 field68;              // +0x68
    u32 field6C;              // +0x6C
    u8 pad70[0x14];
    u32 field84;              // +0x84
};

void AssetSetupSpherePsh(PshSetupOwner *self, void *arg8);   // ret 4


// 0x005ECDA0 - velocity/shader bind (four stack arguments, ret 0x10).
void AssetSetupVelocityShader(void *arg8, void *argC, void *arg10,
                              void *arg14, u8 *state, PshSetupOwner *self);

// 0x007836E0 - item-help pac owner: four 8-byte refcounted slots at +0x08,
// +0x10, +0x18, +0x20 and the state dword at +0x34.
class ItemHelpOwner {
public:
    u8 pad00[8];
    u32 field08;              // +0x08
    u32 field0C;              // +0x0C
    u32 field10;              // +0x10
    u32 field14;              // +0x14
    u32 field18;              // +0x18
    u32 field1C;              // +0x1C
    u32 field20;              // +0x20
    u32 field24;              // +0x24
    u8 pad28[0x0C];
    u32 field34;              // +0x34
};

void ItemHelpPacUpdate(ItemHelpOwner *self);   // ret 4

} // namespace mkdx
