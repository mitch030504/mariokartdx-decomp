#pragma once
// asset_cont9.h - B09-core continuation 9: item-category parameter builders
// and the remaining asset records (see the .cpp files for the VAs).
//
// Only the fields each reconstructed function reaches are declared, with the
// byte offset in a comment. Names marked LIKELY are descriptive, not proven.
#include "mkdx/core/asset.h"
namespace mkdx {
// ---------------------------------------------------------------------------
// The 5-dword row written by the item-category parameter builders: one guest
// pointer and four floats (the lift stores them as fst/fstp dwords).
// ---------------------------------------------------------------------------
struct ParamRow5 {
    u32 field00;              // +0x00
    float f04;                // +0x04
    float f08;                // +0x08
    float f0C;                // +0x0C
    float f10;                // +0x10
};
// A list object reached through a vtable +0x1C: the slot call returns an index
// and the row is written at list + index * 0x14.
class ParamRowList {
public:
    u8 pad00[0x1C];
    ParamRow5 *rows;          // +0x1C
};
// A table object: +0x40 is an array of 0x14-byte rows.
class ParamRowTable {
public:
    u8 pad00[0x40];
    ParamRow5 *rows;          // +0x40
};
// ---------------------------------------------------------------------------
// 0x0077D5C0 - one 0x64-byte parameter record of the +0xC8 array. Only
// +0x00..+0x2C are read.
// ---------------------------------------------------------------------------
class ItemCategoryParamRecord {
public:
    u32 field00;              // +0x00
    u32 field04;              // +0x04
    u32 field08;              // +0x08
    u32 field0C;              // +0x0C
    u32 field10;              // +0x10
    u32 field14;              // +0x14
    u32 field18[3];           // +0x18
    u32 field24;              // +0x24
    u32 field28;              // +0x28
    s32 field2C;              // +0x2C
};
// The sub-object at owner +0x14.
class ItemCategoryParamSub {
public:
    u8 pad00[0x70];
    ParamRowList *list70;     // +0x70
    u8 pad74[0x60];
    void *mapD4;              // +0xD4
};
// ---------------------------------------------------------------------------
// 0x0077D5C0 - the owner at [ebp+8]. The 0xC8 record array and the +0x1C4..
// table pointers are addressed through explicit offsets: the guest reads the
// table pointers from inside the nominal third record's tail (record[2] is
// only used up to +0x2C), so a plain member layout would not be faithful.
// ---------------------------------------------------------------------------
class ItemCategoryParamOwner {
public:
    u8 pad00[0x14];
    ItemCategoryParamSub *sub14; // +0x14
    u8 pad18[0x4C];
    void *submit64;           // +0x64
    u8 pad68[0x30];
    u8 block98[0x12C];         // +0x98 (copied from the EDX source)
    u8 recordsC8[0xFC];        // +0xC8 (3 records, stride 0x64; only the
                              // first 0x2C bytes of each are read, so the
                              // third record's tail coincides with +0x1C4)
    ParamRowTable *table1C4;   // +0x1C4
    ParamRowTable *table1CC;   // +0x1CC
    ParamRowTable *table1D4;   // +0x1D4
    ParamRowTable *table1DC;   // +0x1DC
    ParamRowTable *table1E4;   // +0x1E4
    u32 field1F8;             // +0x1F8
    u8 pad1FC[4];
    u32 field200;             // +0x200

    ItemCategoryParamRecord *Record(int index)
    {
        return (ItemCategoryParamRecord *)(recordsC8 + index * 0x64);
    }
};
// 0x0077D5C0 - owner at [ebp+8], source block in EDX, ret 4.
void ItemCategoryParamBuild(ItemCategoryParamOwner *self, const void *source);
// ---------------------------------------------------------------------------
// 0x0077EA20 - the second item-category parameter owner (this in EBX, source
// block in EDX, ret 4). The 0x64-byte block copied to +0x8C overlaps the
// +0xE0..+0xEC fields; only the latter are declared.
// ---------------------------------------------------------------------------
class ItemCategoryParamOwnerB {
public:
    u8 pad00[0x14];
    ItemCategoryParamSub *sub14; // +0x14
    u8 pad18[0x4C];
    void *submit64;          // +0x64
    u8 pad68[0x54];
    u32 fieldBC;             // +0xBC
    u32 fieldC0;             // +0xC0
    u32 fieldC4;             // +0xC4
    u32 fieldC8;             // +0xC8
    u32 fieldCC;             // +0xCC
    u32 fieldD0;             // +0xD0
    u8 padD4[0xC];
    u32 fieldE0;             // +0xE0
    u32 fieldE4;             // +0xE4
    u32 fieldE8;             // +0xE8
    u32 fieldEC;             // +0xEC
    u8 padF0[4];
    u32 fieldF4;             // +0xF4
    u8 padF8[4];
    u32 fieldFC;             // +0xFC
    u8 pad100[4];
    u32 field104;            // +0x104
    u8 pad108[4];
    u32 field10C;            // +0x10C
    u8 pad110[4];
    u32 field114;            // +0x114
    u8 pad118[0x58];
    u32 field170;            // +0x170
    u8 pad174[4];
    u32 field178;            // +0x178
};
// 0x0077EA20 - see above.
void ItemCategoryParamBuildB(ItemCategoryParamOwnerB *self,
                             const void *source);
// ---------------------------------------------------------------------------
// 0x00784B90 - item-category menu owner (this in EBX, float dt at [ebp+0xC],
// ret 8). +0x38 is the menu state (0..8) driving the 9-entry jump table at
// 0x00785278; +0x44 an index also used as the base of a dword array at +0x3C;
// +0x34 the current value, +0x30 a pending flag, +0x31 a latch, +0x40 a float
// timer, +0x48/+0xE8 selected dwords, +0x13C an embedded object, +0x15C the
// accumulated float.
// ---------------------------------------------------------------------------
class ItemCategoryMenuOwner {
public:
    u8 pad00[0x2C];
    u32 field2C;              // +0x2C
    u8 field30;               // +0x30
    u8 field31;               // +0x31
    u8 pad32[2];
    u32 field34;              // +0x34
    u32 field38;              // +0x38
    u8 field3C;               // +0x3C (also the base of a dword array)
    u8 pad3D[3];
    float field40;            // +0x40
    u32 field44;              // +0x44
    u32 field48;              // +0x48
    u8 pad4C[0x10];
    u32 field5C;              // +0x5C
    u8 pad60[0x88];
    u32 fieldE8;              // +0xE8
    u8 padEC[0x50];
    u32 field13C;             // +0x13C
    u8 pad140[0x1C];
    float field15C;           // +0x15C
};
// 0x00784B90 - see above.
void ItemCategoryMenuUpdate(ItemCategoryMenuOwner *self, float dt);
// ---------------------------------------------------------------------------
// 0x006C7270 - rank dummy data owner (this in EBX, ret 4). +0x64 is the submit
// object, +0x228 the selected entry, +0x23D..+0x256 the display/time bytes,
// +0x620/+0x621 one-shot flags. The 0x30-byte record arrays at +0x25C and
// +0x26E are reached through indexed accesses.
// ---------------------------------------------------------------------------
class RankDummyOwner {
public:
    u8 pad00[0x64];
    void *submit64;          // +0x64
    u8 pad68[0x1C0];
    u32 field228;            // +0x228
    u8 pad22C[0x11];
    u8 field23D;             // +0x23D
    u8 field23E;             // +0x23E
    u8 field23F;             // +0x23F
    u8 field240;             // +0x240
    u8 field241;             // +0x241
    u16 field242;            // +0x242
    u8 field244;             // +0x244
    u8 field245;             // +0x245
    u8 field246;             // +0x246
    u8 field247;             // +0x247
    u8 field248;             // +0x248
    u8 pad249;
    u16 field24A;            // +0x24A
    u32 field24C;            // +0x24C
    u16 field250;            // +0x250
    u8 field252;             // +0x252
    u8 field253;             // +0x253
    u8 field254;             // +0x254
    u8 field255;             // +0x255
    u8 field256;             // +0x256
    u8 pad257[0x3C9];
    u8 field620;             // +0x620
    u8 field621;             // +0x621
};
// 0x006C7270 - see above.
void RankDummyUpdate(RankDummyOwner *self);
}
