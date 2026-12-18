// ---------------------------------------------------------------------------
// clDrawKartObj_dtor.cpp - 0x00684780, the clDrawKartObj destructor body.
//
// Structure-first: the release order is the lift's; every block release uses
// the same three-step shape (release through vtable slot 0 or the context
// release, decrement the live counter, free through the 0x00943480 slot).
// The SEH frame (handler 0x008F5520) is documented, not modelled.
// ---------------------------------------------------------------------------
#include "mkdx/render/clDrawKartObj.h"
namespace render {
extern s32 g_allocatedObjectCount;            // 0x00EAF02C
}
namespace xelib {
using mkdx::g_free;
void ReleaseDrawContext(void *context);                    // 0x00847CA0
void ReleasePointerPair(void *pair, s32 *count);               // 0x006872F0
void ReleaseEntryBlock(void *block);                           // 0x00769860
void ReleaseKartElement(void *element);                        // 0x00680030
void ReleaseKartDtorBase(clDrawKartObj *self);                 // 0x006866F0
void ArrayUnwind(void *elements, u32 count, u32 size, void *type); // 0x008C69E3
// Local view of the fields this destructor touches (beyond the class model).
struct KartDtorView {
    void **vtable;                            // +0x0000
    u8 pad004[0x254];                         // +0x0004
    void *field258[4];                        // +0x0258
    u8 pad268[4];                             // +0x0268
    void *field26C;                           // +0x026C
    void *field270;                           // +0x0270
    u8 pad274[0x8C];                          // +0x0274
    u8 fields300[4 * 0x78];                    // +0x0300 (4 blocks of 0x78)
    u8 pad4E0[0x18];                           // +0x04E0
    u8 array4F8[4 * 0x24];                     // +0x04F8
    u8 pad588[0x220];                         // +0x0588
    void *fieldAA8[0x20];                     // +0x0AA8
    u8 padB28[0x600];                         // +0x0B28
    void *field1128;                          // +0x1128
    void *field112C;                          // +0x112C
    void *pair1148;                           // +0x1148
    s32 pair114C;                             // +0x114C
};
// ---------------------------------------------------------------------------
// 0x00684780 - destructor body: vtable store, then the release of the
// registry pairs, the +0xAA8 block array, the +0x810/+0x814 contexts, the
// +0x818 array, the +0x26C/+0x270 contexts, the +0x258 interfaces, the
// 4 x 6 table at +0x300 and two array unwinds (+0x8A8 8 x 0x40, +0x4F8 4 x 0x24).
// @lift 00684780
// @this stack
// @branches 27
// @indirect 18
// @delegatedGlobals 0x9CD4C4 0x625D90 0x6772D0 0x943480 0xA57ABC 0x8F5520
// ---------------------------------------------------------------------------
void DestroyKartDrawObject(clDrawKartObj *self)
{
    KartDtorView *view = reinterpret_cast<KartDtorView *>(self);
    auto releaseInterface = [](void *pointer) {
        if (pointer != nullptr) {
            void **slotTable = *reinterpret_cast<void ***>(pointer);
            reinterpret_cast<void (*)(void *, s32)>(slotTable[0])(pointer, 1);
        }
    };
    // SEH prologue (handler 0x008F5520) and /GS cookie.
    view->vtable = reinterpret_cast<void **>(0x009CD4C4); // vtable store
    ReleasePointerPair(&view->pair1148, &view->pair114C); // 0x006872F0
    releaseInterface(view->field112C);
    view->field112C = nullptr;
    if (view->field1128 != nullptr) {
        ReleaseEntryBlock(view->field1128);   // 0x00769860
        --render::g_allocatedObjectCount;
        g_free(view->field1128);
        view->field1128 = nullptr;
    }
    for (s32 i = 0; i < 0x20; ++i) {            // 0x20 dwords at +0xAA8
        if (view->fieldAA8[i] != nullptr) {
            --render::g_allocatedObjectCount;
            g_free(view->fieldAA8[i]);
            view->fieldAA8[i] = nullptr;
        }
    }
    ReleaseKartDtorBase(self);                 // 0x006866F0
    // +0x810 context: release its inner interface then the context itself.
    void *context810 = *reinterpret_cast<void **>(reinterpret_cast<u8 *>(view) + 0x810);
    if (context810 != nullptr) {
        void *inner = *reinterpret_cast<void **>(context810);
        if (inner != nullptr) {
            void **slotTable = *reinterpret_cast<void ***>(inner);
            reinterpret_cast<void (*)(void *, s32, s32)>(slotTable[0xD0 / 4])(inner, 3, 0);
        }
        ReleaseDrawContext(context810);
        --render::g_allocatedObjectCount;
        g_free(context810);
        *reinterpret_cast<void **>(reinterpret_cast<u8 *>(view) + 0x810) = nullptr;
    }
    void *context814 = *reinterpret_cast<void **>(reinterpret_cast<u8 *>(view) + 0x814);
    if (context814 != nullptr) {
        void *inner = *reinterpret_cast<void **>(context814);
        if (inner != nullptr) {
            void **slotTable = *reinterpret_cast<void ***>(inner);
            reinterpret_cast<void (*)(void *, s32, s32)>(slotTable[0xD0 / 4])(inner, 4, 0);
        }
        ReleaseDrawContext(context814);
        --render::g_allocatedObjectCount;
        g_free(context814);
        *reinterpret_cast<void **>(reinterpret_cast<u8 *>(view) + 0x814) = nullptr;
    }
    // +0x818: four draw contexts.
    u8 *contextArray = reinterpret_cast<u8 *>(view) + 0x818;
    for (s32 i = 0; i < 4; ++i, contextArray += 4) {
        void *context = *reinterpret_cast<void **>(contextArray);
        if (context == nullptr)
            continue;
        ReleaseDrawContext(context);
        --render::g_allocatedObjectCount;
        g_free(context);
        *reinterpret_cast<void **>(contextArray) = nullptr;
    }
    // +0x26C / +0x270 contexts.
    if (view->field26C != nullptr) {
        ReleaseDrawContext(view->field26C);
        --render::g_allocatedObjectCount;
        g_free(view->field26C);
        view->field26C = nullptr;
    }
    if (view->field270 != nullptr) {
        ReleaseDrawContext(view->field270);
        --render::g_allocatedObjectCount;
        g_free(view->field270);
        view->field270 = nullptr;
    }
    // +0x258: four interfaces.
    for (s32 i = 0; i < 4; ++i) {
        releaseInterface(view->field258[i]);
        view->field258[i] = nullptr;
    }
    // +0x300: four blocks of six 0x14-byte entries; each entry releases a
    // pointer pair, three interfaces, then frees its own block.
    u8 *block = reinterpret_cast<u8 *>(view) + 0x300;
    for (s32 outer = 0; outer < 4; ++outer, block += 0x78) {
        u8 *entry = block;
        for (s32 inner = 0; inner < 6; ++inner, entry += 0x14) {
            ReleasePointerPair(entry + 4, reinterpret_cast<s32 *>(entry + 8)); // 0x006872F0
            void *object = *reinterpret_cast<void **>(entry);
            if (object == nullptr)
                continue;
            void *field1C = *reinterpret_cast<void **>(static_cast<u8 *>(object) + 0x1C);
            if (field1C != nullptr) {
                --render::g_allocatedObjectCount;
                g_free(field1C);
                *reinterpret_cast<void **>(static_cast<u8 *>(object) + 0x1C) = nullptr;
            }
            releaseInterface(*reinterpret_cast<void **>(object));
            *reinterpret_cast<void **>(object) = nullptr;
            releaseInterface(*reinterpret_cast<void **>(static_cast<u8 *>(object) + 4));
            *reinterpret_cast<void **>(static_cast<u8 *>(object) + 4) = nullptr;
            if (*reinterpret_cast<u8 *>(static_cast<u8 *>(object) + 0x19) != 0 &&
                *reinterpret_cast<void **>(static_cast<u8 *>(object) + 8) != nullptr) {
                void *sub = *reinterpret_cast<void **>(static_cast<u8 *>(object) + 8);
                void **slotTable = *reinterpret_cast<void ***>(sub);
                reinterpret_cast<void (*)(void *, s32)>(slotTable[0])(sub, 1);
                *reinterpret_cast<void **>(static_cast<u8 *>(object) + 8) = nullptr;
            }
            --render::g_allocatedObjectCount;
            g_free(object);
            *reinterpret_cast<void **>(entry) = nullptr;
        }
    }
    // +0x1160 registry block.
    void *field1160 = *reinterpret_cast<void **>(reinterpret_cast<u8 *>(view) + 0x1160);
    if (field1160 != nullptr) {
        ReleaseKartElement(field1160);         // 0x00680030
        --render::g_allocatedObjectCount;
        g_free(field1160);
        *reinterpret_cast<void **>(reinterpret_cast<u8 *>(view) + 0x1160) = nullptr;
    }
    // +0x8A8: 8 x 0x40 objects with dtor 0x006772D0.
    ArrayUnwind(reinterpret_cast<u8 *>(view) + 0x8A8, 8, 0x40,
                reinterpret_cast<void *>(0x006772D0));
    // +0x4F8: 4 x 0x24 objects with dtor 0x00625D90.
    ArrayUnwind(reinterpret_cast<u8 *>(view) + 0x4F8, 4, 0x24,
                reinterpret_cast<void *>(0x00625D90));
    // SEH epilogue.
}
}
