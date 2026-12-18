// ---------------------------------------------------------------------------
// clDrawKartObj_cont4.cpp - kart draw object bodies, fourth slice.
//
// 0x00680030 (element release) and 0x00689B70 (child-flag state update).
// ---------------------------------------------------------------------------
#include "mkdx/render/clDrawKartObj.h"
namespace xelib {
using mkdx::g_free;
extern s32 g_allocatedObjectCount;            // 0x00EAF02C
// The 0x44-byte element released by 0x00680030 (fields from the lift).
struct KartElementView {
    u8 pad000[8];                              // +0x00
    void *field08;                             // +0x08
    void *field0C;                             // +0x0C
    void *field10;                             // +0x10
    void *field14;                             // +0x14
    void *field18;                             // +0x18
    u8 pad1C[0x0C];                             // +0x1C
    void *field28;                             // +0x28
    void *field2C;                             // +0x2C
    void *field30;                             // +0x30
    void *field34;                             // +0x34
    void *field38;                             // +0x38
    u8 pad3C[8];                               // +0x3C
    u8 array44[10 * 0x7C];                      // +0x44
};
// 0x00847CA0 - release a 0x228-byte draw context.
void ReleaseDrawContext(void *context);
// 0x008C69E3 - MSVC __ArrayUnwind.
void ArrayUnwind(void *elements, u32 count, u32 size, void *type);
// ---------------------------------------------------------------------------
// 0x00680030 - release the sub-objects of one 0x44-byte element and destroy
// its 10 x 0x7C array. [ebp+8] is the element; the SEH frame (handler
// 0x008F3F96) is documented, not modelled.
// @lift 00680030
// @this stack
// @branches 10
// @indirect 10
// @delegatedGlobals 0x943480 0x625D90 0xA57ABC 0x8F3F96
// ---------------------------------------------------------------------------
void ReleaseKartElement(KartElementView *element)
{
    // SEH prologue: fs:[0] record with handler 0x8F3F96 and /GS cookie.
    if (element->field08 != nullptr) {          // +0x08
        ReleaseDrawContext(element->field08); // 0x00847CA0
        --g_allocatedObjectCount;              // dec [0xEAF02C]
        g_free(element->field08);              // call [0x943480]
        element->field08 = nullptr;
    }
    if (element->field10 != nullptr) {          // +0x10
        void **slotTable = *reinterpret_cast<void ***>(element->field10);
        reinterpret_cast<void (*)(void *, s32)>(slotTable[0])(element->field10, 1);
        element->field10 = nullptr;
    }
    if (element->field0C != nullptr) {          // +0x0C
        void **slotTable = *reinterpret_cast<void ***>(element->field0C);
        reinterpret_cast<void (*)(void *, s32)>(slotTable[0])(element->field0C, 1);
        element->field0C = nullptr;
    }
    if (element->field18 != nullptr) {          // +0x18
        --g_allocatedObjectCount;
        g_free(element->field18);              // call [0x943480]
        element->field18 = nullptr;
    }
    if (element->field14 != nullptr) {          // +0x14
        --g_allocatedObjectCount;
        g_free(element->field14);              // call [0x943480]
        element->field14 = nullptr;
    }
    if (element->field28 != nullptr) {          // +0x28
        ReleaseDrawContext(element->field28);
        --g_allocatedObjectCount;
        g_free(element->field28);              // call [0x943480]
        element->field28 = nullptr;
    }
    if (element->field2C != nullptr) {          // +0x2C
        void **slotTable = *reinterpret_cast<void ***>(element->field2C);
        reinterpret_cast<void (*)(void *, s32)>(slotTable[0])(element->field2C, 1);
        element->field2C = nullptr;
    }
    if (element->field30 != nullptr) {          // +0x30
        void **slotTable = *reinterpret_cast<void ***>(element->field30);
        reinterpret_cast<void (*)(void *, s32)>(slotTable[0])(element->field30, 1);
        element->field30 = nullptr;
    }
    if (element->field38 != nullptr) {          // +0x38
        --g_allocatedObjectCount;
        g_free(element->field38);              // call [0x943480]
        element->field38 = nullptr;
    }
    if (element->field34 != nullptr) {          // +0x34
        --g_allocatedObjectCount;
        g_free(element->field34);              // call [0x943480]
        element->field34 = nullptr;
    }
    // Destroy the trailing array of 10 x 0x7C objects (0x008C69E3).
    ArrayUnwind(element->array44, 10, 0x7C,
                reinterpret_cast<void *>(0x00625D90));
    // SEH epilogue: restore fs:[0] and check the cookie.
}
// Child view used by 0x00689B70: the two child ids at +0x124/+0x128 and the
// selector at +0x12C.
struct KartChildView {
    u8 pad000[0x124];                          // +0x00
    s32 field124;                             // +0x124
    s32 field128;                             // +0x128
    s32 field12C;                             // +0x12C
};
// 0x00681190 - initialise the 0x14-byte parameter block (this in EAX).
void DrawParamBlockInit(DrawParamBlock *block);
// ---------------------------------------------------------------------------
// 0x00689B70 - child-flag state update. The byte at +0x1158 holds four flags;
// each set flag selects a child id (0x124/0x128 by the +0x12C selector),
// builds a DrawParamBlock and pushes it with SetChildState, then clears the
// flag word. This is clDrawKartObj in EAX.
// @lift 00689B70
// @this stack
// @branches 16
// @indirect 0
// ---------------------------------------------------------------------------
void UpdateChildFlags(clDrawKartObj *self)
{
    if (self->childIndex8A4 != 0)              // +0x8A4
        return;
    if (self->childArray894 == nullptr)        // +0x894
        return;

    KartChildView *child = reinterpret_cast<KartChildView *>(self->childArray894);
    u32 flags = *reinterpret_cast<u32 *>(reinterpret_cast<u8 *>(self) + 0x1158);

    // Flag 0x1.
    if ((flags & 1) != 0) {
        s32 id = (child->field12C == 1) ? child->field128 : child->field124;
        if (id != 7) {
            DrawParamBlock block;
            DrawParamBlockInit(&block);        // 0x00681190 (EAX = &block)
            block.field00 = 7;
            block.field04 = 8;
            block.field08 = 0;
            self->SetChildState(0, reinterpret_cast<const u32 *>(&block)); // 0x0068A1E0
        }
        *reinterpret_cast<u32 *>(reinterpret_cast<u8 *>(self) + 0x1158) = 0;
    }

    // Flag 0x2.
    if ((flags & 2) != 0) {
        s32 id = (child->field12C == 1) ? child->field128 : child->field124;
        if (id != 8) {
            DrawParamBlock block;
            block.field00 = 8;
            block.field04 = 8;
            block.field08 = 0;
            block.field0C = g_kartScale;
            self->SetChildState(0, reinterpret_cast<const u32 *>(&block)); // 0x0068A1E0
        }
        *reinterpret_cast<u32 *>(reinterpret_cast<u8 *>(self) + 0x1158) = 0;
    }

    // Flag 0x4.
    if ((flags & 4) != 0) {
        s32 id = (child->field12C == 1) ? child->field128 : child->field124;
        if (id != 4) {
            DrawParamBlock block;
            block.field00 = 4;
            block.field04 = 8;
            block.field08 = 0;
            block.field0C = g_kartScale;
            self->SetChildState(0, reinterpret_cast<const u32 *>(&block)); // 0x0068A1E0
        }
        *reinterpret_cast<u32 *>(reinterpret_cast<u8 *>(self) + 0x1158) = 0;
    }

    // Flag 0x8.
    if ((flags & 8) != 0) {
        s32 id = (child->field12C == 1) ? child->field128 : child->field124;
        if (id != 5) {
            DrawParamBlock block;
            block.field00 = 5;
            block.field04 = 8;
            block.field08 = 0;
            block.field0C = g_kartScale;
            self->SetChildState(0, reinterpret_cast<const u32 *>(&block)); // 0x0068A1E0
        }
        *reinterpret_cast<u32 *>(reinterpret_cast<u8 *>(self) + 0x1158) = 0;
    }
}
}
