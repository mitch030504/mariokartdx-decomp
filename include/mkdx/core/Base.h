// ---------------------------------------------------------------------------
// Base.h - the "Base" family: guest task-node objects, their buffer owners and
// the render-object layout mirrors (group Base of the B09-core partition).
//
// Method: docs/validation/decomp/2026-12-17/pilot/METHOD.md.
// Layouts are guest byte layouts; every offset is a `// +0xNN` comment and the
// self-check resolves member names through them. Class identities are not
// established by the evidence: the symbol map files these functions under
// "Base", so the classes below are layout mirrors named after what the code
// does, not RTTI names.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"

namespace mkdx {

// ---------------------------------------------------------------------------
// Guest heap (the allocator singleton and its accounting globals).
// ---------------------------------------------------------------------------
extern u32 g_heapBytes;             // 0x00EC2B28 outstanding heap bytes
extern void *g_heapAllocator;        // 0x00EC2B50 allocator singleton
extern void *g_heapTable;            // 0x00EC2B68 second allocator singleton
extern s32 g_renderPending;          // 0x00EC2AF4 pending render work counter

// The heap release protocol inlined in every destructor of this group:
//   header = block - 0x10;  g_heapBytes -= header->size;
//   g_heapAllocator->vtable->free(header, 0);
void HeapRelease(void *block);

// ---------------------------------------------------------------------------
// GuestObject - one layout mirror for the whole Base family.
//
// The same byte offsets are reused with different types by different classes
// (a float matrix at 0x54 in one render object, a pointer in another), so the
// overlapping offsets are anonymous unions: each spelling keeps its own name
// and both resolve to the same offset. Only the names a function actually uses
// appear in its body.
// ---------------------------------------------------------------------------
struct GuestObject {
    union {
        void *vtable;                  // +0x00
        u32 field00;                   // +0x00
    };
    u32 field04;                       // +0x04
    u32 field08;                       // +0x08
    union {
        u32 field0C;                   // +0x0C
        float field0Cf;                // +0x0C
        u8 field0Cb;                   // +0x0C
    };
    u32 field10;                       // +0x10
    u32 field14;                       // +0x14
    union {
        u32 field18;                   // +0x18
        u16 field18w;                  // +0x18
    };
    union {
        u32 field1C;                   // +0x1C
        u8 field1Cb;                   // +0x1C
    };
    u32 field20;                       // +0x20
    u32 field24;                       // +0x24
    u32 field28;                       // +0x28
    u32 field2C;                       // +0x2C
    u32 field30;                       // +0x30
    u32 field34;                       // +0x34
    u32 field38;                       // +0x38
    u32 field3C;                       // +0x3C
    u32 field40;                       // +0x40
    u32 field44;                       // +0x44
    u32 field48;                       // +0x48
    u32 field4C;                       // +0x4C
    union {
        u32 field50;                   // +0x50
        float field50f;                // +0x50
    };
    union {
        u32 field54;                   // +0x54
        float field54f;                // +0x54
    };
    u32 field58;                       // +0x58
    u32 field5C;                       // +0x5C
    union {
        u32 field60;                   // +0x60
        float field60f;                // +0x60
    };
    u32 field64;                       // +0x64
    u32 field68;                       // +0x68
    u32 field6C;                       // +0x6C
    u32 field70;                       // +0x70
    u32 field74;                       // +0x74
    union {
        u32 field78;                   // +0x78
        float field78f;                // +0x78
    };
    union {
        u32 field7C;                   // +0x7C
        float field7Cf;                // +0x7C
    };
    union {
        u32 field80;                   // +0x80
        float field80f;                // +0x80
    };
    union {
        u32 field84;                   // +0x84
        float field84f;                // +0x84
    };
    union {
        u32 field88;                   // +0x88
        float field88f;                // +0x88
    };
    union {
        u32 field8C;                   // +0x8C
        float field8Cf;                // +0x8C
    };
    union {
        u32 field90;                   // +0x90
        float field90f;                // +0x90
    };
    union {
        u32 field94;                   // +0x94
        float field94f;                // +0x94
    };
    union {
        u32 field98;                   // +0x98
        float field98f;                // +0x98
    };
    u32 field9C;                       // +0x9C
    u32 fieldA0;                       // +0xA0
    u32 fieldA4;                       // +0xA4
    u32 fieldA8;                       // +0xA8
    u32 fieldAC;                       // +0xAC
    u32 fieldB0;                       // +0xB0
    u32 fieldB4;                       // +0xB4
    u32 fieldB8;                       // +0xB8
    u32 fieldBC;                       // +0xBC
    u32 fieldC0;                       // +0xC0
    u32 fieldC4;                       // +0xC4
    u32 fieldC8;                       // +0xC8
    u32 fieldCC;                       // +0xCC
    u32 fieldD0;                       // +0xD0
    union {
        u32 fieldD4;                   // +0xD4
        float fieldD4f;                // +0xD4
    };
    union {
        u32 fieldD8;                   // +0xD8
        u16 fieldD8w;                  // +0xD8
    };
    union {
        u32 fieldDC;                   // +0xDC
        float fieldDCf;                // +0xDC
    };
    u32 fieldE0;                       // +0xE0
    u32 fieldE4;                       // +0xE4
    union {
        u32 fieldE8;                   // +0xE8
        float fieldE8f;                // +0xE8
    };
    u32 fieldEC;                       // +0xEC
    u32 fieldF0;                       // +0xF0
    u32 fieldF4;                       // +0xF4
    u32 fieldF8;                       // +0xF8
    u32 fieldFC;                       // +0xFC
    u32 field100;                      // +0x100
    u32 field104;                      // +0x104
    u32 field108;                      // +0x108
    u32 field10C;                      // +0x10C
    union {
        u32 field110;                  // +0x110
        float field110f;               // +0x110
    };
    u32 field114;                      // +0x114
    union {
        u32 field118;                  // +0x118
        float field118f;               // +0x118
    };
    u32 field13C;                      // +0x13C
    u32 field150;                      // +0x150

    // 0x00 - one heap-owned block (the inlined allocator protocol).
    static void ReleaseBlock(u32 &block);

    // Task-node family (vtable 0x009B41F8).
    void CleanupTaskNode();                    // 0x004C20B0
    void DestroyTaskNode(bool deleting);        // 0x004C2250
    void DestroyTaskNodeChain();               // 0x004C2720
    void ReleaseTaskNodeBuffers();             // 0x004C28E0
    void CleanupTaskNodeAlt();                 // 0x004C2B10
    void FlushRenderNode();                    // 0x00724840

    // Render core.
    void InitRenderCoreA();                    // 0x0089C840
    void ReleaseRenderHandles();               // 0x0089CAD0
    void Init_TaskNode();                      // 0x0089D0F0
    void InitState_A165A4();                 // 0x0089D040 (group Root)
    void DestroyState(bool deleting);        // 0x0089D0C0 (group Root)
    u32 GetFieldCC();                          // 0x0089DAB0

    // One initialiser per guest vtable: the vtable value is the identity.
    void Init_A165C4();                        // 0x0089FEA0
    void Init_A16884();                        // 0x008A00A0
    void Init_A168B8();                        // 0x008A0290
    void Init_A168EC();                        // 0x008A0430
    void Init_A1660C();                        // 0x008A0660
    void Init_A1667C();                        // 0x008A0730
    void Init_A166EC();                        // 0x008A0980
    void Init_A1675C();                        // 0x008A0BD0
    void Init_A167CC();                        // 0x008A0E20
    void Init_A1683C();                        // 0x008A0EF0

    // One release helper per guest vtable.
    void Destroy_A165C4(bool deleting);                     // 0x0089DFC0
    void Destroy_A1660C();                     // 0x0089E770
    void Destroy_A1667C();                     // 0x0089E9F0
    void Destroy_A166EC();                     // 0x0089EC20
    void Destroy_A1675C();                     // 0x0089EE50
    void Destroy_A167CC();                     // 0x0089F000
    void Destroy_A1683C();                     // 0x0089F240
    void Destroy_A168B8(bool deleting);                     // 0x0089FC90
    void Destroy_A168EC(bool deleting);                     // 0x0089FCF0
    void Destroy_A16884(bool deleting);                     // 0x0089FDB0
    void Release_A1660C();                     // 0x008A08C0
    void Release_A166EC();                     // 0x008A0B10
    void Release_A1675C();                     // 0x008A0D40
    void Release_A1683C();                     // 0x008A1090
    void ReleaseTaskFields();                  // 0x008A2900
};

// List walk over TaskNodes (0x005E84F0).
bool DestroyTaskNodeList(GuestObject *begin, GuestObject *end, bool flag);
// Array helpers (0x0089CF20, 0x008A4110, 0x008A53E0).
void ReleaseBlockArray(GuestObject *array, int count);
void ReleaseArrayEx(GuestObject *array, int count);
void ReleaseArray2(GuestObject *array, int count);
// Ring-buffer element offset (0x0089DBF0).
u32 BufferOffsetFor(GuestObject *self, u32 *index, u32 stride);
// Pool release with a per-class vtable (0x008A3140).
void ReleasePool(GuestObject *self);
// Releases one object's render resources (0x008A5310).
void ReleaseRenderObject(GuestObject *self);

// Cross-group helpers referenced by this group (guest VAs in the comments).
void Sub885CC0(GuestObject *self, int arg);  // 0x00885CC0
void Sub4D0BF0();                            // 0x004D0BF0 (object passed in a register, not established which)

} // namespace mkdx
