// ---------------------------------------------------------------------------
// Root.h - root task-node family (group Root of the B09-core partition):
// chained boolean gates that allocate a block and dispatch one virtual slot.
//
// Method: docs/validation/decomp/2026-12-17/pilot/METHOD.md. Names are LIKELY
// role names (the symbol map only says "Root"); offsets are the lift's.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"

namespace mkdx {

// Pool used by 0x008A1580: [0x00EC2B50] points at an object whose first word
// is a vtable; slot 1 is the allocator. 0x00EC2B28 accumulates the bytes.
extern void *g_blockPool;             // 0x00EC2B50
extern u32 g_blockBytes;              // 0x00EC2B28

struct RootNode;
struct GuestObject;
struct UpdateInfoBase;
struct UpdateNode;

// Helpers of the Root family (reconstructed in this group or outside it).
bool Sub8A2840(RootNode *self, u32 value);   // 0x008A2840 (EAX = value)
bool Sub8A2FF0(u32 value);                    // 0x008A2FF0
bool Sub8A26D0(RootNode *self, u32 arg);      // 0x008A26D0
bool Sub8A2E80(RootNode *self, u32 arg);      // 0x008A2E80 (ECX = self)
bool Sub8A15E0(u32 a, u32 b);                 // 0x008A15E0
bool Sub8A17D0(u32 a, u32 b);                 // 0x008A17D0
bool Sub8A1A20(u32 a, u32 b);                 // 0x008A1A20
bool Sub8A1C20(u32 a, u32 b);                 // 0x008A1C20
bool Sub8A1C80(u32 a, u32 b);                 // 0x008A1C80
bool Sub8A1DE0(u32 a, u32 b);                 // 0x008A1DE0
bool Sub8A2030(u32 a, u32 b);                 // 0x008A2030
void Sub4BEAE0();                            // 0x004BEAE0
void Sub8A5270();                            // 0x008A5270
bool GuestInit(GuestObject *node, u32 a, u32 b, float f);  // 0x0089D1B0
bool Sub89E050(void *self, u32 config);          // 0x0089E050
void Sub89D410(u32 config, u32 *one, float value); // 0x0089D410
bool Sub89E560(void *self, u8 key);              // 0x0089E560
bool Sub8A4050(u32 entry, u32 count, u32 frame); // 0x008A4050
void Sub89D580(void *self, u32 index);           // 0x0089D580
void Sub8A5450(u32 dst, u32 count, u32 frame);   // 0x008A5450
void Sub5E8120(u32 config, u32 entry, u8 *flag); // 0x005E8120
void Sub5E7D60(void *node);                      // 0x005E7D60
void Sub4C4210(void *self, u32 a, u32 b);        // 0x004C4210
void Sub4C4410(void *self, u32 a, u32 b, u32 c); // 0x004C4410
void Sub4C1F70(void *node);                      // 0x004C1F70
void Sub4C2680(void *self, void *info);          // 0x004C2680
void Sub8A1390(u32 config);                      // 0x008A1390
void UpdateInfoInit(UpdateInfoBase *info);       // 0x004BF2E0
void UpdateInfoClear(UpdateInfoBase *info);      // 0x004BF2D0
void UpdateNodeConstruct(UpdateNode *node, u32 owner, float value); // 0x005E5DB0
void StringAssignNpos(void *dst, const void *src, u32 pos, u32 n); // 0x004047D0

// Entry list container reached through RootNode::field04: a count at +0x10
// and a pointer array at +0x14 (LIKELY vector-like).
struct EntryList {
    u8 pad00[0x10];
    u32 count10;                     // +0x10
    void **items14;                  // +0x14
};

// One type-tagged entry of the list: field00 is the type id used by the
// byte -> jump-table dispatch of the walkers below.
struct Entry {
    u32 type00;                      // +0x00
};

// Pool object at [0x00EC2B68]: vtable slots 1 (alloc), 3 (free) and 4 are
// used by the Root family (0x0089C750).
extern void *g_poolEC2B68;            // 0x00EC2B68

// Copy target of 0x00702100: ten 0x1C-byte string sub-objects at +0x04,
// scalars at +0x11C/+0x120/+0x140/+0x144 and two more string sub-objects.
struct CopyTarget {
    u32 CopyFrom(CopyTarget *src);   // 0x00702100 (dst in ESI, src in EAX)

    u32 field00;                     // +0x00
    u8 strings04[0x118];             // +0x04 (10 x 0x1C)
    u32 field11C;                    // +0x11C
    u32 field120;                    // +0x120
    u8 tail124[0x1C];               // +0x124
    u32 field140;                    // +0x140
    u32 field144;                    // +0x144
    u8 tail148[0x1C];               // +0x148
};

// Owner object of 0x008A1580: only its +0x2C link word is written.
struct SlotOwner {
    u8 pad00[0x2C];
    u32 link2C;                      // +0x2C
};

// Block pool object ([0x00EC2B50] points at one): its vtable at +0x00 has the
// allocator in slot 1. No members are named (the lift only reads [this]).
struct BlockPool {
    u32 *Allocate(u32 size);          // 0x004BEAB0 (this in EAX, size in ESI)
};

// ---------------------------------------------------------------------------
// UpdateNode - the small node built by 0x005E5DB0: a float payload at +0x18,
// a self-referential anchor pair (+0x0C -> +0x04, +0x08 -> +0x0C), a parent at
// +0x14 and a count at +0x10.
// ---------------------------------------------------------------------------
struct UpdateNode {
    void Construct(u32 owner, float value);  // 0x005E5DB0 (this in EAX, ret 8)

    union {
        void *vtable;                  // +0x00
        u32 field00;                   // +0x00
    };
    u32 field04;                       // +0x04
    u32 field08;                       // +0x08
    u32 field0C;                       // +0x0C
    u32 field10;                       // +0x10
    u32 field14;                       // +0x14
    float field18f;                    // +0x18
};

// ---------------------------------------------------------------------------
// RootNode - one broad mirror for the Root functions below.
// ---------------------------------------------------------------------------
struct RootNode {
    bool CanDispatch(u32 arg);       // 0x008A0240 (this in ECX)
    bool CanDispatchAlt(u32 arg);    // 0x008A0610 (this in EAX)
    bool CanUpdate(u32 arg);         // 0x008A06E0 (this in EAX)
    bool AllocateBlock(u32 count, SlotOwner *owner);  // 0x008A1580 (this = EAX count)

    // Per-entry-type gates used by the CheckAll/CheckAllAlt dispatchers.
    bool CheckEntryA(u32 arg);       // 0x008A0870
    bool CheckEntryB(u32 arg);       // 0x008A0AC0
    bool CheckEntryC(u32 arg);       // 0x008A0CF0
    bool CheckEntryD(u32 arg);       // 0x008A0EA0
    bool CheckEntryE(u32 arg);       // 0x008A1040

    // Entry-list allocators (same pool protocol as AllocateBlock).
    bool AllocateChildren0x60A(u32 count, RootNode *owner);  // 0x008A19C0
    bool AllocateChildren0x60B(u32 count, RootNode *owner);  // 0x008A1FD0
    bool AllocateChildren0x0C(u32 count, RootNode *owner);   // 0x008A5370
    bool AllocateChildrenA8(u32 count, RootNode *owner);     // 0x008A2840
    bool AllocateTablesC0(u32 count);                        // 0x008A2FF0
    bool AllocateTablesE0(u32 count);                        // 0x0089E620
    void ResetRenderBlock(u32 arg);                         // 0x0089C750

    // List walkers: run every entry through its type-selected gate.
    bool CheckAll(u32 arg);          // 0x008A26D0 (this on the stack, ret 8)
    bool CheckAllAlt(u32 arg);       // 0x008A2E80 (this in ECX)
    bool CheckAllDirect(u32 arg);    // 0x008A24A0 (this in EDI)

    // Recursive count walkers over the second list (+0x8C/+0x94/+0x98).
    u32 SumChildrenA();              // 0x0089F480 (this in ESI)
    u32 SumChildrenB();              // 0x0089F600 (this in ESI)
    u32 SumChildrenC();              // 0x0089F6A0 (this in ESI)

    // Recursive count walkers over the first list (+0x04/+0xCC/+0x18): the
// per-type sum used by the SumChildren/SumTree families above.
u32 SumChildrenD();              // 0x0089F8A0 (this in ECX)
u32 SumChildrenE();              // 0x0089F9A0 (this in ECX)
u32 SumChildrenF();              // 0x0089FAA0 (this in ECX)

// Dispatch walkers over the first list (+0x04/+0xCC/+0x18).
    u32 SumTreeA(RootNode *self);    // 0x0089D480 (this = [ebp+8])
    u32 SumTreeB(RootNode *self);    // 0x0089D6D0 (this = [ebp+8])
    u32 SumTreeC(RootNode *self);    // 0x0089D7D0 (this = [ebp+8])

    union {
        void *vtable;                // +0x00
        u32 field00;                 // +0x00
    };
    EntryList *field04;              // +0x04
    u32 field08;                     // +0x08
    union {
        u8 flag0C;                   // +0x0C
        u16 field0C;                 // +0x0C (int16 offset array of the +0x8C list)
    };
    u32 field14;                     // +0x14
    u16 field18;                     // +0x18 (base of the int16 offset array)
    u32 field1C;                     // +0x1C
    u32 field28;                     // +0x28
    u32 field2C;                     // +0x2C
    u32 field30;                     // +0x30
    u32 field34;                     // +0x34
    u32 field38;                     // +0x38
    u32 field3C;                     // +0x3C
    u32 field44;                     // +0x44
    u32 field8C;                     // +0x8C (base pointer the entry offsets add to)
    u32 field94;                     // +0x94 (second list container)
    u32 field98;                     // +0x98 (second list count)
    u32 field9C;                     // +0x9C
    u32 fieldA8;                     // +0xA8
    u32 fieldAC;                     // +0xAC
    u32 fieldB0;                     // +0xB0
    u32 fieldC0;                     // +0xC0
    u32 fieldC4;                     // +0xC4
    u32 fieldC8;                     // +0xC8
    u32 fieldCC;                     // +0xCC (base pointer the entry offsets add to)
    u32 fieldD0;                     // +0xD0
    u8 fieldD8;                      // +0xD8
    u32 field108;                    // +0x108
};

} // namespace mkdx
