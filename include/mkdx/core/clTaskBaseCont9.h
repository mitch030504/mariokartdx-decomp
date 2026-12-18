// ---------------------------------------------------------------------------
// clTaskBaseCont9.h - the cont-task9 slice of the B09-core clTaskBase group.
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// Continuation header: layouts and helper declarations used only by the
// functions reconstructed in cont-task9. The shared clTaskBase mirror stays in
// clTaskBase.h; the structs here are derived from it (or stand alone) and each
// member carries its guest byte offset as `// +0xNN` for the self-check.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"
#include "mkdx/core/clTaskBase.h"

namespace mkdx {

// ---------------------------------------------------------------------------
// clTipsAnimationTask - RTTI clTipsAnimationTask, vtable 0x009EE9AC, 0x1C8
// bytes (type corpus: base xelib::clTaskBase, 41 own fields). Constructed by
// 00721A40, destroyed by 00722180, updated by 007226C0.
//
// The base mirror already names the shared clTaskBase band; this layout adds
// the animation-task-specific views used by the constructor.
// ---------------------------------------------------------------------------
struct clTipsAnimationTask : clTaskBase {
    // MSVC std::string (SSO) holding the task name.
    u8 nameBuf[0x10];      // +0x1C
    u32 nameLength;       // +0x2C
    u32 nameCapacity;     // +0x30
    u32 p_sprite0;        // +0x38
    u32 p_sprite1;        // +0x3C
    u32 state40;          // +0x40
    u16 flags44;          // +0x44
    u8 flag46;            // +0x46
    float timer48;        // +0x48
    u32 field4C9;         // +0x4C
    u32 frameIndex;       // +0x50
    u16 flags54;          // +0x54
    u8 flag55;            // +0x55
    u32 frameCount;       // +0x58
    u32 mode5C;           // +0x5C
    u16 flags60;          // +0x60
    u32 timeLo;           // +0x68
    u32 timeHi;           // +0x6C
    u32 p_tex0;           // +0x70
    u32 p_tex0Ref;        // +0x74
    u32 p_tex1;           // +0x78
    u32 p_tex1Ref;        // +0x7C
    u32 p_tex2;           // +0x80
    u32 p_tex2Ref;        // +0x84
    u8 anime0[0x78];      // +0x88  SpriteAnimeParameterMapLocal subobject
    u8 anime1[0x78];      // +0x100 SpriteAnimeParameterMapLocal subobject
    u32 field178;         // +0x178
    u32 field17C;         // +0x17C
    u32 field180;         // +0x180
    u32 field184;         // +0x184
    u32 vec0Begin;        // +0x188  0x1C-byte elements
    u32 vec0End;          // +0x18C
    u32 vec0Cap;          // +0x190
    u32 vec1Begin;        // +0x198  8-byte elements
    u32 vec1End;          // +0x19C
    u32 vec1Cap;          // +0x1A0
    u32 vec2Begin;        // +0x1A8  0x20-byte elements
    u32 vec2End;          // +0x1AC
    u32 vec2Cap;          // +0x1B0
    u32 p_buf;            // +0x1B8
    u32 bufCount;         // +0x1BC
    u32 bufCap;           // +0x1C0

    clTipsAnimationTask *Init_9EE9AC(void *mem);   // 0x00721A40
};

// ---------------------------------------------------------------------------
// TipsSetting - the local container filled by 0x00433F80 from
// MenuParam/data/TipsSetting.bin. Only the fields the constructor reads back
// are named; the rest is padding. Records start at (+0x5C ? +0x30 : none) and
// are 0x18 bytes each, followed by 8-byte pairs.
// ---------------------------------------------------------------------------
struct TipsSetting {
    u32 ts00;          // +0x00
    u32 ts04;          // +0x04
    u32 ts08;          // +0x08
    u8 pad0C[0x4];        // +0x0C
    u8 tsFlag10;            // +0x10
    u8 pad11[0x3];        // +0x11
    u32 ts14;          // +0x14
    u32 ts18;          // +0x18
    u32 ts1C;          // +0x1C
    u32 ts20;          // +0x20
    u8 pad24[0x4];        // +0x24
    u32 ts28;          // +0x28
    u8 pad2C[0x10];       // +0x2C
    u32 tsRecordCount;      // +0x3C  count of 0x18-byte records
    u32 tsPairCount;        // +0x40  count of 8-byte pairs
    u8 pad44[0x18];       // +0x44
    u32 tsRecordBase;       // +0x5C  records start at +0x30 past this word
    u32 ts60;          // +0x60
};

// ---------------------------------------------------------------------------
// TipsRecord - one reconstructed 0x1C-byte vector element; the two tail bytes
// are written separately by the constructor and the last two bytes are left
// uninitialised by the guest.
// ---------------------------------------------------------------------------
struct TipsRecord {
    u32 w0;               // +0x00
    u32 w1;               // +0x04
    u32 w2;               // +0x08
    u32 w3;               // +0x0C
    u32 w4;               // +0x10
    u32 w5;               // +0x14
    u16 tail;             // +0x18
    u16 uninit;           // +0x1A  never written by the guest
};

// Helpers reconstructed in this file.
void Sub402890(void *out, const void *source);        // 0x00402890 string ctor
void Sub433F80(void *self, const void *path);         // 0x00433F80 settings load
void Sub830FD0(void *self, const void *name);         // 0x00830FD0 FileResource init
void Sub886910(void *object, void *target);           // 0x00886910 shared-pointer store
void Sub798320(void *owner, void *out);               // 0x00798320 lookup
u32 Sub722A90(void *self);                            // 0x00722A90
void Sub7A27E0(void *vector, u32 capacity);           // 0x007A27E0 vector allocate
void UiAssetLoader(void *target, const char *name);   // 0x00402F90 (name in ecx)

// ---------------------------------------------------------------------------
// clItemBase - RTTI clItemBase, vtable 0x009DE6F4 (97 slots), base
// xelib::clTaskBase. Constructed by 006D2B30 (`ret 0x14`: this + 4 args).
// Secondary vtables: iHasCollision subobject at +0x1C (0x009DE87C) and a
// second subobject at +0x20 (0x009DE894). Field roles are the type-corpus
// names; anything not proven by the lift keeps a neutral name.
// ---------------------------------------------------------------------------
struct clItemBase : clTaskBase {
    u32 collisionGate;    // +0x1C  iHasCollision vtable, later 0x009DE87C
    u32 sub20;            // +0x20  subobject vtable 0x009DE894
    u32 itemId;           // +0x44
    u32 itemIdResolved;   // +0x48
    u32 itemParamIndex;   // +0x4C
    u32 instanceId;       // +0x50
    u32 gateState;        // +0x54
    u32 itemState58;      // +0x58
    u32 itemState5C;      // +0x5C
    u32 itemState60;      // +0x60
    u32 activeState;      // +0x64
    u32 owner68;          // +0x68
    u32 flags6C;          // +0x6C
    u32 flags70;          // +0x70
    u32 flags74;          // +0x74
    u32 flags78;          // +0x78
    u32 effectInstance;   // +0x7C
    u32 handler1;         // +0x80  update-queue node
    u32 handler2;         // +0x84
    u32 handler3;         // +0x88
    u32 handler4;         // +0x8C
    u32 resourcePtr;      // +0x90
    float f94;            // +0x94
    float f98;            // +0x98
    float f9C;            // +0x9C
    float fA0;            // +0xA0
    float fA4;            // +0xA4
    float fA8;            // +0xA8
    float fAC;            // +0xAC
    float fB0;            // +0xB0
    float fB4;            // +0xB4
    float fB8;            // +0xB8
    float fBC;            // +0xBC
    float fC0;            // +0xC0
    float fC4;            // +0xC4
    float fC8;            // +0xC8
    float fCC;            // +0xCC
    float fD0;            // +0xD0
    float fD4;            // +0xD4
    float fD8;            // +0xD8
    u8 flagDC;            // +0xDC
    u8 flagDD;            // +0xDD
    u8 flagDE;            // +0xDE
    u32 flagsDF;          // +0xDF
    u8 flagE3;            // +0xE3
    u32 effectHandle;     // +0xE4
    u32 stateE8;          // +0xE8
    u32 stateEC;          // +0xEC
    u32 paramPtr;         // +0xF0
    u32 paramTablePtr;    // +0xF4
    u32 speedPtr;         // +0xF8
    u32 effectPtr;        // +0xFC
    u32 resource100;      // +0x100
    u32 resource104;      // +0x104
    u32 array108Type;     // +0x108
    u32 array108Data;     // +0x10C
    u32 array108Size;     // +0x11C
    u32 array108Cap;      // +0x120
    u32 array128Type;     // +0x128
    u32 array128Data;     // +0x12C
    u32 array128Size;     // +0x13C
    u32 array128Cap;      // +0x140
    u32 sub148Vtable;     // +0x148
    u32 sub148f4;         // +0x14C
    u32 sub148f8;         // +0x150
    u32 sub148fC;         // +0x154
    u32 sub148f10;        // +0x158
    u32 sub148f14;        // +0x15C
    u32 sub148f18;        // +0x160
    u32 sub148f1C;        // +0x164
    u32 sub148f20;        // +0x168
    u32 sub148f24;        // +0x16C
    u32 sub148f28;        // +0x170
    u32 sub148f2C;        // +0x174
    u32 sub148f30;        // +0x178
    u32 field17C;         // +0x17C
    float f180;           // +0x180
    float f184;           // +0x184
    float f188;           // +0x188
    float f18C;           // +0x18C
    float f190;           // +0x190
    float f194;           // +0x194
    float f198;           // +0x198
    float f19C;           // +0x19C
    float f1A0;           // +0x1A0
    u16 field1A4;         // +0x1A4
    float f1A8;           // +0x1A8
    float f1AC;           // +0x1AC
    u16 field1B0;         // +0x1B0
    u8 field1B2;          // +0x1B2
    float f1B4;           // +0x1B4
    float f1B8;           // +0x1B8
    u8 field1BC;          // +0x1BC

    clItemBase *Init_9DE6F4(void *mem, u32 itemId, u32 owner, u8 modeDD, u8 modeDE); // 0x006D2B30
};

// TaskUpdateContext - the [ebp+8] object of the per-frame update 00770D80:
// flags at +5/+6/+9/+A/+B, a float at +4 and a stamp at +0xC.
struct TaskUpdateContext {
    u8 pad00[4];          // +0x00
    float field04;        // +0x04
    u8 field05;           // +0x05
    u8 field06;           // +0x06
    u8 pad07[2];          // +0x07
    u8 field09;           // +0x09
    u8 field0A;           // +0x0A
    u8 field0B;           // +0x0B
    u32 field0C;          // +0x0C
};

void Sub405A20(void *self);          // 0x00405A20 subobject init
u32 Sub6CE390();                    // 0x006CE390
float Sub6D5820(void *self);        // 0x006D5820 (x87 result)
void Sub8EF8D0();                   // 0x008EF8D0
void Sub771A60();                   // 0x00771A60
void Sub7717D0();                   // 0x007717D0
void Sub4019E0();                   // 0x004019E0
void Sub84BDF0(void *arg);           // 0x0084BDF0
u32 Sub8F1A20();                    // 0x008F1A20
void Sub5F9190(float value);         // 0x005F9190
void Sub608A90(void *arg);           // 0x00608A90
void Sub7238A0();                   // 0x007238A0
void Sub78BEC0(void *self);          // 0x0078BEC0
void Sub806CE0(u32 arg);             // 0x00806CE0 (this in esi)
void Sub802650(float value);        // 0x00802650
u8 Sub609730(void *self);           // 0x00609730
void Sub461890();                   // 0x00461890
void Sub71BB70();                   // 0x0071BB70
void Sub4B8C30();                   // 0x004B8C30
void Sub4B7410();                   // 0x004B7410
void Sub4B7D00(u32 arg);            // 0x004B7D00
void Sub800B20(u32 arg, void *self); // 0x00800B20
void Sub84A260(void *arg);          // 0x0084A260
u8 Sub608E00(void *self);           // 0x00608E00
u32 AccumulateFrameTime();          // 0x00832E20
void ApplyGlobalScale(void *object); // 0x00854B90
void EraseRefCountedNodes(void *container); // 0x00867840

} // namespace mkdx
