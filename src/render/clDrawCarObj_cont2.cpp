// ---------------------------------------------------------------------------
// clDrawCarObj_cont2.cpp - car draw object bodies, continuation.
//
// 0x0060C4B0 (17-entry resource table) and 0x00676A80 (weight application
// with the +0x44 matrix). Structure-first: the loop bounds, the descriptor
// reads and the vtable slots are the lift's.
// ---------------------------------------------------------------------------
#include "mkdx/render/clDrawCarObj.h"
namespace render {
extern s32 g_allocatedObjectCount;            // 0x00EAF02C
}
namespace xelib {
using mkdx::g_free;
void Memset(void *dst, s32 value, u32 size);                   // 0x008C6F7E
void *ConstructCarItem(void *source);                          // 0x00676940
bool IsVisible(void *object);                                 // 0x00678060
bool CanDrawChild(void *child);                               // 0x00684AC0
void MatrixBuild(f32 *out, f32 x, f32 y, f32 z);              // 0x00837920
void MatrixCompose(f32 *out, const f32 *in);                  // 0x008379F0
void MatrixNanCheckMessageBox(const f32 *matrix, s32 line, const char *module); // 0x008386E0
// The object initialised by 0x0060C4B0 ([ebp+8]).
struct CarResourceTable {
    u8 pad000[4];                             // +0x00
    s32 state;                               // +0x04  (1 -> rebuilt, then 2)
    u8 pad008[4];                            // +0x08
    u8 byte0C;                               // +0x0C
    u8 pad00D[3];                            // +0x0D
    void *entries[17];                       // +0x10  (17 resource entries)
};
// One 0x2C-byte construction block.
struct CarItemBlock {
    u32 field00;                             // +0x00
    u32 field04;                             // +0x04
    u8 pad08[0x26];                          // +0x08
    u8 field2E;                              // +0x2E
    u8 field2F;                              // +0x2F
    u32 field30;                             // +0x30
    u8 pad34[8];                             // +0x34
};
// The item object created per table entry.
struct CarItemHeader {
    void **vtable;                           // +0x00
    void *child;                             // +0x04
};
// ---------------------------------------------------------------------------
// 0x0060C4B0 - rebuild the 17-entry resource table at +0x10. Each entry is a
// 0x2C-byte descriptor read from the 0x009973C1 table (stride 0xC), zeroed,
// filled, then used to allocate an 8-byte header and a 0x1C-byte item through
// 0x00676940. Returns true when the table was rebuilt.
// @lift 0060C4B0
// @this stack
// @branches 6
// @indirect 8
// @delegatedGlobals 0x909606 0x943374 0x9434CC 0x943658 0x94365C 0x9973C1 0x99748D 0x9BEF88 0xA10178 0xA57ABC 0xEAB8A0
// ---------------------------------------------------------------------------
bool InitCarResourceTable(CarResourceTable *self)
{
    if (self->state != 1)                    // cmp dword ptr [eax+4], 1
        return false;                        // xor al,al
    self->byte0C = 0;                        // [eax+0xC]
    void **slot = self->entries;              // [ebp-0x10] = eax+0x10
    u8 *descriptor = reinterpret_cast<u8 *>(0x009973C1); // ebx
    do {
        CarItemBlock block;
        Memset(&block, 0, 0x2C);              // 0x008C6F7E
        block.field00 = *reinterpret_cast<u32 *>(descriptor - 9);
        block.field04 = *reinterpret_cast<u32 *>(descriptor - 5);
        block.field2E = descriptor[0];
        block.field2F = descriptor[1];
        block.field30 = 0;
        // Allocate the 8-byte header through the 0x00943374 slot.
        CarItemHeader *header = static_cast<CarItemHeader *>(
            reinterpret_cast<void *(*)(u32)>(
                *reinterpret_cast<void **>(0x00943374))(8));
        if (header == nullptr) {
            // assert path (0x94365C message, 0x9434CC format, 0x943658 fail)
            reinterpret_cast<void (*)(s32, s32)>(
                *reinterpret_cast<void **>(0x0094365C))(0, 0);
        }
        if (header != nullptr) {
            ++render::g_allocatedObjectCount;        // inc [0xEAF02C]
            header->vtable = reinterpret_cast<void **>(0x009BEF88);
            void *item = reinterpret_cast<void *(*)(u32)>(
                *reinterpret_cast<void **>(0x00943374))(0x1C);
            if (item == nullptr) {
                reinterpret_cast<void (*)(s32, s32)>(
                    *reinterpret_cast<void **>(0x0094365C))(0, 0);
            }
            if (item != nullptr) {
                header->child = ConstructCarItem(&block); // 0x00676940
            } else {
                header->child = nullptr;
            }
            *slot = header;                  // [eax] = edi
        } else {
            *slot = nullptr;                 // [eax] = 0
        }
        ++slot;                              // eax += 4
        descriptor += 0xC;                   // ebx += 0xC
    } while (descriptor < reinterpret_cast<u8 *>(0x0099748D)); // cmp ebx,0x99748D / jl
    self->state = 2;                         // mov dword ptr [ecx+4], 2
    return true;                             // mov al,1
}
// The clDrawCarObj fields used by 0x00676A80.
struct CarDrawView {
    u8 pad000[8];                             // +0x00
    void *item08;                            // +0x08
    void *child0C;                           // +0x0C
    u8 byte14;                               // +0x14
    u8 pad15[3];                             // +0x15
    s32 counter18;                           // +0x18
};
// ---------------------------------------------------------------------------
// 0x00676A80 - apply a weight to the car item: forward the float to the child
// vtable slot 1, rebuild the item's +0x44 matrix from the selected child
// context, forward the float to the item vtable slot 1, and age the +0x18
// counter (reset at 0x28).
// @lift 00676A80
// @this stack
// @branches 9
// @indirect 3
// @delegatedGlobals 0x9BEF5C 0xA57ABC 0xA90960
// ---------------------------------------------------------------------------
void ApplyWeightToCar(clDrawCarObj *self, f32 weight)
{
    CarDrawView *view = reinterpret_cast<CarDrawView *>(self);
    void *item = view->item08;                // [ebx+8]
    if (!IsVisible(item))                    // 0x00678060
        return;
    if (!CanDrawChild(view->child0C))         // 0x00684AC0
        return;

    void *child = view->child0C;             // [ebx+0xC]
    void **slotTable = *reinterpret_cast<void ***>(child);
    reinterpret_cast<void (*)(void *, f32)>(
        slotTable[4 / 4])(child, weight);     // call [eax+4]

    void *contextOwner = *reinterpret_cast<void **>(
        static_cast<u8 *>(view->child0C) + 0x8A4); // [eax+0x8A4]
    void *slot = reinterpret_cast<void **>(view->child0C)[0x894 / 4 +
        reinterpret_cast<uintptr_t>(contextOwner) / 4]; // [eax+ecx*4+0x894]
    if (slot != nullptr) {
        s32 handle = *reinterpret_cast<s32 *>(static_cast<u8 *>(slot) + 0x3B4);
        if (handle >= 0) {
            void *context = *reinterpret_cast<void **>(
                static_cast<u8 *>(slot) + 0x108);
            if (context != nullptr && *reinterpret_cast<void **>(context) != nullptr) {
                void *target = *reinterpret_cast<void **>(context);
                void **contextSlots = *reinterpret_cast<void ***>(target);
                void *matrix = reinterpret_cast<void *(*)(s32)>(
                    contextSlots[0x6C / 4])(handle); // call eax
                f32 local[16];
                for (s32 i = 0; i < 16; ++i)    // rep movsd
                    local[i] = static_cast<f32 *>(matrix)[i];
                f32 scaled[16];
                f32 factor = 1.0f / *reinterpret_cast<f32 *>(
                    reinterpret_cast<u8 *>(self) + 0); // fdivrp by [ecx*4+0xA90960] (see note)
                scaled[0] = factor; scaled[1] = factor; scaled[2] = factor;
                MatrixBuild(scaled, factor, factor, factor); // 0x00837920
                MatrixCompose(local, scaled);              // 0x008379F0
                MatrixNanCheckMessageBox(local, 0x123,
                    reinterpret_cast<const char *>(0x009BEF5C)); // 0x008386E0
                for (s32 i = 0; i < 16; ++i)    // rep movsd to item+0x44
                    reinterpret_cast<f32 *>(static_cast<u8 *>(view->item08) + 0x44)[i] = local[i];
                void **itemSlots = *reinterpret_cast<void ***>(view->item08);
                reinterpret_cast<void (*)(void *, f32)>(
                    itemSlots[4 / 4])(view->item08, weight); // call eax
            }
        }
    }

    if (view->byte14 != 0) {                  // cmp byte ptr [ebx+0x14],0
        ++view->counter18;                   // inc [ebx+0x18]
        if (view->counter18 > 0x28) {         // cmp [ebx+0x18],0x28 / jle
            view->byte14 = 0;
            view->counter18 = 0;
        }
    }
}
}
