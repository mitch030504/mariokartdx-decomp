// ---------------------------------------------------------------------------
// update_info_cont2.h - continuation of the `UpdateInfo` group.
//
// update_info.h (batch) declares the draw-node list object and its first two
// methods. The remaining 20 functions are the slot allocator of the object's
// record pool, the element dispatch loops, the render-parameter constructor
// and two numeric helpers. This header adds the full layout views.
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/update_info.h"

namespace mkdx {

// Full field view of the draw-node list object (vtable 0x009B41E8). Only the
// integer members are named individually; +0x18..+0xE4 is a flat float
// parameter block written by the constructor (see Construct). This is a
// standalone layout view of the same object the batch header declares as
// UpdateInfoObject (whose +0x04 is named nodes04).
class UpdateInfoObjectFull {
public:
    void ConstructParams();                  // 0x004BF2E0 (object in EAX, no args)

    // Slot-pool producers: same body, different +0xE4 binder.
    void PushSlotA(u32 value);                // 0x004DCAB0 (this in EDI)
    void PushSlotB(u32 value);                // 0x004DCFC0 (this in EDI)
    void PushSlotC(u32 value);                // 0x004DD200 (this in EDI)
    void PushSlotD(u32 value);                // 0x004DD2B0 (this in EDI)
    void PushSlot2(u32 value);    // 0x004DCC40 (this in ECX)

    // Element dispatch loops.
    void DispatchA(void *arg);               // 0x004DCEC0 (this in ESI, one stack arg)
    void DispatchB(u32 first, u32 last);      // 0x004DD070 (object in EDX, indices in EAX/[ebp+0xC])
    void DispatchC(u32 first, u32 last);      // 0x004C6AA0 (object in EDX, indices in EAX/[ebp+0xC])
    void DispatchD(void *arg);               // 0x005E8300 (this in ESI, one stack arg)
    void DispatchE();                        // 0x005E8D30 (this in ESI)
    void DispatchF();                        // 0x005E8FB0 (this in ESI)
    void BuildRenderParams(void *arg);        // 0x005E7C30 (this in EDI)
    void BuildNodeTree(u32 count);           // 0x005E9E10 (this in EDI)
    void WalkE4(u32 index1, u32 index2);      // 0x004C4210 (object at [ebp+8])

    u8 pad00[4];               // +0x00  vtable
    u32 field04;               // +0x04  entry pointer (batch view: nodes04)
    u32 field08;               // +0x08
    u32 field0C;               // +0x0C
    u32 field10;               // +0x10
    u32 field14;               // +0x14
    u32 field1C;               // +0x1C
    u8 field20;                // +0x20
    u8 pad21[0x6B];            // +0x21..+0x8B
    u32 field8C;               // +0x8C
    u8 pad90[4];               // +0x90
    u32 field94;               // +0x94
    u8 field98;                // +0x98
    u32 field9C;               // +0x9C
    u32 fieldA0;               // +0xA0
    u32 fieldA4;               // +0xA4
    u32 fieldA8;               // +0xA8
    u32 fieldAC;               // +0xAC
    u8 fieldB0;                // +0xB0
    u8 padB1[0x0F];            // +0xB1..+0xBF
    u32 fieldC0;               // +0xC0
    u32 fieldC4;               // +0xC4
    u32 fieldC8;               // +0xC8
    u32 fieldCC;               // +0xCC
    u32 fieldD0;               // +0xD0
    u32 fieldD4;               // +0xD4
    u8 padD8[0x0C];            // +0xD8..+0xE3
    u32 fieldE4;               // +0xE4  binder object
    u8 padE8[0x48];            // +0xE8..+0x12F
    u32 field130;              // +0x130
    u8 pad134[0x60];           // +0x134..+0x193
    u32 field194;              // +0x194
    u32 field198;              // +0x198
    u32 field19C;              // +0x19C
    u32 field1A0;              // +0x1A0
    u32 field1A4;              // +0x1A4
    u32 field1A8;              // +0x1A8
};

// The per-object entry the slot pool points at ([manager + 0x04] in the
// PushSlot family, reached as `esi` by the 0x005D52E0 binder family).
class UpdateInfoEntry {
public:
    u8 pad00[0x0C];
    u8 flag0C;                 // +0x0C
    u8 pad0D[0x2F];
    u32 field3C;               // +0x3C
    u32 field40;               // +0x40
    u32 field44;               // +0x44
    u32 field48;               // +0x48
    u32 field4C;               // +0x4C
    u32 field50;               // +0x50
    u8 pad54[0x2C];
    u32 field80;               // +0x80
    u8 pad84[0x14];
    u32 field98;               // +0x98
    u8 pad9C[0x0C];
    u32 fieldA8;               // +0xA8
    u8 padAC[0x14];
    u32 fieldC0;               // +0xC0
    u8 padC4[0x24];
    u32 fieldE8;               // +0xE8
    u8 padEC[0x24];
    u32 field110;              // +0x110
};

// One 0x34-byte slot record of the pool at [manager + 0xA8].
class UpdateSlotRecord {
public:
    u32 f00;                   // +0x00 (float)
    u32 f04;                   // +0x04
    u32 f08;                   // +0x08
    u32 f0C;                   // +0x0C
    u32 f10;                   // +0x10
    u32 f14;                   // +0x14
    u32 f18;                   // +0x18
    u32 f1C;                   // +0x1C
    u32 f20;                   // +0x20
    u32 f24;                   // +0x24 (float)
    u32 f28;                   // +0x28 (float)
    u16 f2C;                   // +0x2C
    u8 f2E;                    // +0x2E
    u8 pad2F[1];
    u32 f30;                   // +0x30
};

// Binder state object at [manager + 0xE4] (first argument of the binders).
class UpdateSlotBinder {
public:
    u32 state[4];              // +0x00..+0x0C  rotating hash state
    u8 flag10;                 // +0x10
};

// 0x005D52E0 / 0x005D5430 / 0x005D5580 - bind one entry into a slot; the
// entry arrives in ESI, the slot in [ebp+8], the binder in ECX. They differ
// only in the entry offsets they read (see the @lift bodies).
void UpdateSlotBindA(UpdateSlotBinder *binder, UpdateInfoEntry *entry,
                     UpdateSlotRecord *slot);              // 0x005D52E0
void UpdateSlotBindB(UpdateSlotBinder *binder, UpdateInfoEntry *entry,
                     UpdateSlotRecord *slot);              // 0x005D5430
void UpdateSlotBindC(UpdateSlotBinder *binder, UpdateInfoEntry *entry,
                     UpdateSlotRecord *slot);              // 0x005D5580

// The slot-dispatch cases of 0x004DCEC0 / 0x004DD070 / 0x004C6AA0 /
// 0x005E8300 / 0x005E8FB0 (offset computed by the dispatcher in ECX, the
// forwarded stack value as the second argument).
void PimplSlot1(u32 offset, u32 value);       // 0x004DCB60
void PimplSlot2(u32 offset, u32 value);       // 0x004DCD00
void PimplSlot3(u32 offset, u32 value);       // 0x004DCDE0

// 0x005D5190 - the first binder (same family as the three above).
void UpdateSlotBind0(void *binder, UpdateInfoEntry *entry,
                     UpdateSlotRecord *slot);
// 0x005DA760 / 0x005DA7E0 / 0x005DA860 - per-entry finish called by the
// binders (entry in EDX, slot in EAX).
void UpdateSlotFinishA(UpdateInfoEntry *entry, UpdateSlotRecord *slot);
void UpdateSlotFinishB(UpdateInfoEntry *entry, UpdateSlotRecord *slot);
void UpdateSlotFinishC(UpdateInfoEntry *entry, UpdateSlotRecord *slot);

// Full view of the abnormal-state singleton [0x00EC2A08]: the normaliser
// stores the 8.8 fixed point angle at +0x130.
class AbnormalStateFull {
public:
    u8 pad000[0x130];
    u16 angle130;          // +0x130
};

// Table object reached from [manager + 0xC0] (0x005E7C30): the +0xF8
// sub-table holds the element base/limit used by the render-parameter build.
class UpdateInfoTable {
public:
    u8 pad00[0x84];
    u32 t84;               // +0x84
    u8 pad88[0x0C];
    u32 t94;               // +0x94
    u8 pad98[4];
    u32 t9C;               // +0x9C
    u8 padA0[0x58];
    u32 tF8;               // +0xF8
    u32 tFC;               // +0xFC
    u8 pad100[0x30];
    u32 t130;              // +0x130
    u32 t134;              // +0x134
    u32 t138;              // +0x138
};

// Local list object built on the stack by 0x005E7C30 (self-linked head,
// size, and a back pointer at +0x14).
class NodeList {
public:
    u32 n00;               // +0x00
    u32 n04;               // +0x04
    u32 n08;               // +0x08
    u32 n0C;               // +0x0C
    u32 n10;               // +0x10
    u32 n14;               // +0x14
};

// 0x005E8120 - fills the node list for the table (this in EAX, entry pointer,
// list and 0 on the stack).
void BuildNodeList(void *self, u32 entry, NodeList *list, u32 zero);
// 0x004C2680 - populates the local draw-node list from one table node.
void WalkNode(void *local, void *self);

// Element object read by the 0xE4-stride walk (0x004C4210).
class UpdateElementItem {
public:
    u8 pad00[0x3C];
    u32 field3C;               // +0x3C  variant selector
    u32 f40;                   // +0x40  copied when the selector is 0
};

// Walk helpers of 0x004C4210 (no symbol-map entry; names are from the case
// index, roles not established).
void UpdateRecordWalk(void *entry, void *binder, u32 record, u32 *cursor);  // 0x004C6C30
void UpdateProc0(u32 base);                                  // 0x005DBAE0
void UpdateProc1(void *item, u32 base);                       // 0x005DAEE0
void UpdateProc2(u32 base, void *binder);                     // 0x004C83A0
void UpdateProc3(u32 base);                                  // 0x005DA940
float UpdateProc4(void *item, void *field44, float value);    // 0x004C3FD0
void UpdateProc5(u32 base);                                  // 0x005DAA70
void UpdateProc6(void *binder, u32 base);                     // 0x005DB140

// 0x0076A6F0 - normalises an angle and stores the 8.8 fixed point form at
// [0x00EC2A08 + 0x130]. Angle at [ebp+8]; ECX is overwritten with the global.
void NormalizeAngle8_8(float angle);

// x87 control-word access used by 0x0076A6F0 (fnstcw / fldcw).
u16 GetFpuControlWord();
void SetFpuControlWord(u16 cw);

} // namespace mkdx
