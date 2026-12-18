// ---------------------------------------------------------------------------
// clDrawKartObj.h - kart draw object and its draw context (group clDrawKartObj).
//
// RTTI  : no corpus entry for clDrawKartObj. The common prefix +0x000..+0x137
//         matches clDrawObj exactly (drawContext +0x108, child slots +0x110/
//         +0x114, child indices +0x124/+0x128, blend mode +0x12C), so the
//         class is modelled as deriving from clDrawObj; the kart-specific
//         fields beyond +0x138 come from the lifts.
// Layout: from the lifts of this group; every member is `LIKELY` unless it is
//         a field already confirmed in clDrawObj.
// ---------------------------------------------------------------------------
#pragma once

#include "clDrawObj.h"

namespace xelib {

// The 0x14-byte parameter block initialised by 0x00681190 (this in EAX).
struct DrawParamBlock {
    s32 field00;                              // +0x00  ctor writes 0xC
    s32 field04;                              // +0x04  ctor writes 8
    u16 field08;                              // +0x08
    u16 pad0A;                                // +0x0A
    f32 field0C;                              // +0x0C
    f32 field10;                              // +0x10  ctor reads [0x992668]
};

// The 0x228-byte draw context released by 0x00847CA0 (this in ESI).
struct DrawContext228 {
    void *object0;                            // +0x00  released through vtable slot 0x30
    void *object4;                            // +0x04  released through vtable slot 0x30
    void *object8;                            // +0x08  released through vtable slot 0
    u8 pad0C[0xD];                             // +0x0C..+0x19
    u8 flag19;                                // +0x19  gates the +0x08 release
    u8 pad1A[0x2];                             // +0x1A
    void *block1C;                            // +0x1C  heap block, freed
};

// The object at clDrawKartObj+0x138 (registry with three interface pointers).
struct KartRegistry {
    void *object0;                            // +0x00
    void *object4;                            // +0x04
    void *object8;                            // +0x08
};

class clDrawKartObj : public clDrawObj {
public:
    void *Release(bool deleteThis);           // 0x00684750
    bool CanDrawChild();                      // 0x00684AC0
    void SetChildState(u32 index, const u32 *source); // 0x0068A1E0
    void UpdateSlot();                        // 0x00687510
    void UpdateSlots3BC(void *arg);            // 0x00682490
    void UpdateSlots3FC(void *arg);            // 0x006824D0
    void ReleaseRegistry(GuestPtr callerValue); // 0x0068B720
    void UpdateFlameDecay(f32 delta);         // 0x00687E84 (tail-jumps to 0x00687D84)
    void UpdateFlameAnchor();                 // 0x00689DB0

    void DispatchContextHandles(GuestPtr arg); // 0x00682420
    void UpdateRegistryEntry(GuestPtr arg);   // 0x00689650
    void UpdateEntryMatrix();                 // 0x006867C0

    void *registry138;                        // +0x0138  KartRegistry
    u8 pad13C[0xEC];                           // +0x013C..+0x228
    s32 field228;                             // +0x0228
    u8 pad22C[0x14];                           // +0x022C..+0x240
    u32 field240;                             // +0x0240
    u32 field244;                             // +0x0244
    u32 field248;                             // +0x0248
    u8 field249;                              // +0x0249  (second byte of field248; overlapping view)
    f32 field24C;                             // +0x024C
    f32 field250;                             // +0x0250
    u8 field254;                              // +0x0254
    u8 pad255[3];                             // +0x0255..+0x257
    void *childSlots258[1];                   // +0x0258  indexed child slots (variable length)
    u8 pad25C[0x10];                          // +0x025C..+0x26B
    void *field26C;                           // +0x026C
    void *field270;                           // +0x0270
    u8 pad274[8];                             // +0x0274..+0x27B
    f32 field27C;                             // +0x027C
    s32 field280;                             // +0x0280
    u8 pad284[0xD0];                          // +0x0284..+0x354
    s32 field354;                             // +0x0354
    s32 field358;                             // +0x0358
    s32 field35C;                             // +0x035C
    u8 pad360[0x5C];                          // +0x0360..+0x3BC
    void *slots3BC[0x10];                     // +0x03BC
    void *slots3FC[0x10];                     // +0x03FC
    u8 pad43C[0x454];                          // +0x043C..+0x890
    void *field890;                           // +0x0890
    void **childArray894;                     // +0x0894  indexed by +0x8A4
    u32 childIndex8A4;                        // +0x08A4
    u8 pad8A8[0x8B8];                          // +0x08A8..+0x1160
    void *field1160;                          // +0x1160  registry with a two-entry array at +0x52C
    void ConstructGiant(void*, void*); // recovered from clDrawKartObj.cpp
    void DrawKart(); // recovered from clDrawKartObj.cpp
    void DrawVariantA(); // recovered from clDrawKartObj.cpp
    void DrawVariantA2(); // recovered from clDrawKartObj.cpp
    void DrawVariantB(); // recovered from clDrawKartObj.cpp
    void DrawVariantB2(); // recovered from clDrawKartObj.cpp
    void DrawVariantC(); // recovered from clDrawKartObj.cpp
};

void DrawParamBlockInit(DrawParamBlock *block);   // 0x00681190

// Node of the tree walked by 0x0074DBF0 / 0x0074E660 (fields from those lifts:
// key at +0x0C..+0x1C, left at +0x08, right at +0x00, back link at +0x04,
// active flag at +0x219).
struct TreeNode {
    TreeNode *next;                           // +0x00  right / next
    TreeNode *field04;                        // +0x04  back link
    TreeNode *left;                           // +0x08
    u32 key0;                                 // +0x0C
    u32 key1;                                 // +0x10
    u32 key2;                                 // +0x14
    u32 key3;                                 // +0x18
    u32 key4;                                 // +0x1C
    u8 pad20[0x1F9];                          // +0x20..+0x219
    u8 flag219;                               // +0x219
};
TreeNode *FindTreeNode(void *root, const u32 *key); // 0x0074DBF0

// Draw context initialised by 0x00847AC0 (this in ESI).
struct DrawContextInit {
    void *object0;                            // +0x00
    void *object8;                            // +0x08
    u32 field0C;                             // +0x0C
    u32 field10;                             // +0x10
    u8 field14;                              // +0x14
    u8 pad15[4];                             // +0x15
    u8 field19;                              // +0x19
    u8 pad1A[2];                             // +0x1A
    void *field1C;                           // +0x1C
    u8 name20[0x104];                         // +0x20
    u8 name124[0x104];                        // +0x124
};
void InitDrawContext(DrawContextInit *self, const char *name, const char *secondName,
                     u32 flags, u32 argument, void *extra, u8 tailFlag); // 0x00847AC0

// Query object of 0x0074DAD0 (this in EAX): root pointer at +0x04.
struct KartTreeQuery {
    u8 pad000[4];                             // +0x00
    void *root;                               // +0x04
};
void SearchTreePair(KartTreeQuery *query, const u32 *key, TreeNode **out); // 0x0074DAD0
void AdjustTreeNodeLink(TreeNode **link);          // 0x0074E660

// 8-byte holder of two heap arrays (0x006872F0).
struct PointerPair {
    void **array0;                            // +0x00
    void **array4;                            // +0x04
};
// Object released by 0x00769860 (four interface pointers at +0x44..+0x54
// and a 4 x 0xC array at +0x10).
struct KartEntryBlock {
    u8 pad00[0x4];                            // +0x00
    void *field04;                            // +0x04
    void *field08;                            // +0x08
    u8 pad0C[0x4];                            // +0x0C
    u8 field10[4 * 0xC];                      // +0x10  destroyed with 0x00625D90
    u8 pad40[0x4];                            // +0x40
    void *field44;                            // +0x44
    void *field48;                            // +0x48
    void *field4C;                            // +0x4C
    void *field50;                            // +0x50
    void *field54;                            // +0x54
};
void ResetSlot(void *object, s32 index, void *arg);  // 0x00688F30
void ReleasePointerPair(PointerPair *pair, s32 *count); // 0x006872F0
void ReleaseEntryBlock(KartEntryBlock *block);       // 0x00769860

extern const double g_flameThreshold;         // 0x00A176A0
extern const f32 g_slotDefault;               // 0x00A177D0
extern const double g_entryDivisor;           // 0x00A17F90
extern const double g_flameDecay;             // 0x00A18440
extern const u8 g_kartChildFlag0[];           // 0x00995620
extern const u8 g_kartChildFlag[];            // 0x009932AC
void ReleaseDrawContext(DrawContext228 *context); // 0x00847CA0

extern const char g_kartModule[];              // 0x009D37A8
extern f32 g_kartScale;                        // 0x00992668

} // namespace xelib
