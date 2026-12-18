// ---------------------------------------------------------------------------
// FilterMotionBlurElement.cpp - reconstructed from the lift.
// Target: MK_AGP3_FINAL.exe v1.18.16. Method: pilot/METHOD.md.
// ---------------------------------------------------------------------------
#include "mkdx/shape/Common.h"
#include "mkdx/shape/FilterMotionBlurElement.h"
namespace mkdx {
// Minimal view of the render context at [0x00EC2B68]: only the vtable slots
// this group calls. Slot numbers are the vtable byte offsets / 4 read from the
// lift; the method names are descriptive (LIKELY).
struct RenderContext {
    void **vtable;                       // +0x00

    void BuildMatrix(int32_t *desc, void *receiver)                 // slot 1  (+0x04)
    {
        reinterpret_cast<void (*)(int32_t *, void *)>(vtable[1])(desc, receiver);
    }
    void *GetMatrix(void *handle)                                   // slot 3  (+0x0C)
    {
        return reinterpret_cast<void *(*)(void *)>(vtable[3])(handle);
    }
    void ReleaseMatrix(void *handle)                                // slot 4  (+0x10)
    {
        reinterpret_cast<void (*)(void *)>(vtable[4])(handle);
    }
    void ApplySetup(const void *desc, void *target)                 // slot 13 (+0x34)
    {
        reinterpret_cast<void (*)(const void *, void *)>(vtable[13])(desc, target);
    }
};
// Minimal view of the render pool at [0x00EC2B50]; slot 1 allocates.
struct RenderPool {
    void **vtable;                       // +0x00

    void *Allocate(uint32_t size, uint32_t align)                   // slot 1  (+0x04)
    {
        return reinterpret_cast<void *(*)(uint32_t, uint32_t)>(vtable[1])(size, align);
    }
};
// 0x005E5D50 - vtable slot 2: toggle bit 0 of the flag word at +0x0C.
// @lift 005E5D50
// @this ecx
// @class FilterMotionBlurElement
// @branches 0
// @indirect 0
void FilterMotionBlurElement::ToggleFlag()
{
    flags ^= 1u;                              // 0x005E5D50: xor dword ptr [ecx+0xc], 1
}
// 0x005E69E0 - build the motion-blur node: save the handle, allocate a 0x10-byte
// payload from the render pool (0x20 bytes requested, the first 0x10 are the
// pool header), install the node vtable and hand it to InitMotionBlurElement.
// @lift 005E69E0
// @this esi
// @class FilterMotionBlurElement
// @branches 2
// @indirect 1
// @extra 0x04 (element+4 is formed with lea for the back reference)
void FilterMotionBlurElement::Setup(uint32_t handleArg)
{
    handle = handleArg;                                   // +0x10
    RenderPool *pool = static_cast<RenderPool *>(g_renderPool);
    void *block = pool->Allocate(0x20, 0);                 // 0x005E69F9
    if (block != nullptr) {
        *static_cast<uint32_t *>(block) = 0x10;            // pool header: size
        *reinterpret_cast<uint32_t *>(static_cast<uint8_t *>(block) + 4) = 0;
        g_renderPoolUsed += 0x10;                          // 0x00EC2B28
        block = static_cast<uint8_t *>(block) + 0x10;      // payload
    }
    node = static_cast<MotionBlurListNode *>(block);      // +0x14
    if (node != nullptr) {
        node->nodeVptr = &g_vtable_MotionBlurListNode;     // 0x009B4338
        node->handle = handleArg;
        node->backRef = nullptr;
        node->field0C = 0;
        InitMotionBlurElement(this);                      // 0x005E6A50
        node->backRef = &subobject;                       // 0x005E6A44: [node+8] = this+4
    }
}
// 0x005E6A50 - initialise the render-side motion-blur state of `element`.
// The render context is driven through four vtable slots; the 0x50-byte float
// block it fills is written exactly as the lift does (values below), including
// the missing null check on the block pointer (the lift has none).
// @lift 005E6A50
// @this esi   (esi = element + 4 after the prologue)
// @class FilterMotionBlurElement
// @branches 2
// @indirect 5
// @extra 0x04,0x0C (element+4 and element+0xC are formed with lea; esi is element+4)
void InitMotionBlurElement(FilterMotionBlurElement *element)
{
    RenderContext *ctx = static_cast<RenderContext *>(g_renderContext);

    int32_t desc[3] = {4, 20, 17};                         // [ebp-0x10..-0x08]
    ctx->BuildMatrix(desc, &element->subobject);           // 0x005E6A84

    MotionBlurMatrix *matrix = nullptr;
    if (element->subobject != nullptr)
        matrix = static_cast<MotionBlurMatrix *>(ctx->GetMatrix(element->subobject));

    // Exact float writes of 0x005E6A9E..0x005E6AE8, in the lift's order.
    // No null check exists in the original between the call and these writes.
    matrix->value[0x00 / 4] = 0.0f;
    matrix->value[0x04 / 4] = 0.0f;
    matrix->value[0x08 / 4] = 0.0f;
    matrix->value[0x0C / 4] = 0.0f;
    matrix->value[0x10 / 4] = 0.0f;
    matrix->value[0x14 / 4] = 1.0f;      // fld1
    matrix->value[0x18 / 4] = 0.0f;
    matrix->value[0x1C / 4] = 0.0f;
    matrix->value[0x20 / 4] = 1.0f;
    matrix->value[0x24 / 4] = 0.0f;
    matrix->value[0x28 / 4] = 0.0f;
    matrix->value[0x30 / 4] = 0.0f;      // written before 0x2C in the lift
    matrix->value[0x2C / 4] = 1.0f;
    matrix->value[0x34 / 4] = 0.0f;
    matrix->value[0x38 / 4] = 1.0f;
    matrix->value[0x3C / 4] = 1.0f;
    matrix->value[0x40 / 4] = 1.0f;
    matrix->value[0x44 / 4] = 0.0f;      // fstp
    matrix->value[0x48 / 4] = 1.0f;
    matrix->value[0x4C / 4] = 1.0f;      // fstp

    if (element->subobject != nullptr)
        ctx->ReleaseMatrix(element->subobject);            // 0x005E6AFD

    struct SetupDesc {
        int32_t a;      // 1
        int32_t b;      // 2
        int32_t c;      // -1
        int32_t d;      // -1
        int32_t e;      // 1
        uint8_t f;      // 1
    } setup = {1, 2, -1, -1, 1, 1};

    ctx->ApplySetup(&setup, &element->subobject);          // 0x005E6B30
    ctx->ApplySetup(&setup, &element->flags);              // 0x005E6B5E (element+0xC)
}
}
