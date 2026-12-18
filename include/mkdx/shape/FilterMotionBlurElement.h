// ---------------------------------------------------------------------------
// FilterMotionBlurElement.h
// Target: MK_AGP3_FINAL.exe v1.18.16. Method: pilot/METHOD.md.
//
// RTTI class FilterMotionBlurElement (type corpus: mkdx_bm3_filter_motion_blur_element,
// mkdx_bm3_obj_filter_motion_blur). The layout below is what the lifts actually
// touch; other offsets are not established.
// ---------------------------------------------------------------------------
#pragma once

#include <cstdint>

namespace mkdx {

// 0x10-byte node allocated from the render pool by FilterMotionBlurElement::Setup.
struct MotionBlurListNode {
    void *nodeVptr;                           // +0x00  vtable 0x009B4338
    uint32_t handle;                          // +0x04
    void *backRef;                            // +0x08  set to &element->subobject
    uint32_t field0C;                         // +0x0C
};

// 0x50-byte float block filled by InitMotionBlurElement (0x005E6A50).
struct MotionBlurMatrix {
    float value[20];                          // +0x00..0x4F, exact values in the .cpp
};

// Vtable 0x009B4338.
class FilterMotionBlurElement {
public:
    virtual ~FilterMotionBlurElement();       // vtable 0x009B4338
    virtual void Slot1();                     // vtable +0x04
    virtual void ToggleFlag();                // vtable +0x08 (0x005E5D50)

    void Setup(uint32_t handle);              // 0x005E69E0

    void *vptr;                               // +0x00
    void *subobject;                          // +0x04  receiver passed to the render context
    uint8_t pad08[4];                         // +0x08
    uint32_t flags;                           // +0x0C  bit 0 toggled by ToggleFlag
    uint32_t handle;                          // +0x10  saved constructor argument
    MotionBlurListNode *node;                 // +0x14  allocated from the render pool
};

// Render-pool bookkeeping at 0x00EC2B50 / 0x00EC2B28 (roles inferred from use:
// a pool object whose slot 1 allocates, and a byte counter).
extern void *g_renderPool;                     // 0x00EC2B50
extern uint32_t g_renderPoolUsed;              // 0x00EC2B28
extern void *g_renderContext;                  // 0x00EC2B68

extern void *g_vtable_MotionBlurListNode;      // 0x009B4338

void InitMotionBlurElement(FilterMotionBlurElement *element);  // 0x005E6A50

} // namespace mkdx
