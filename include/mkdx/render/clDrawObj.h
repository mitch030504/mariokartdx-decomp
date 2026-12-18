// ---------------------------------------------------------------------------
// clDrawObj.h - scene draw object (group clDrawObj).
//
// RTTI  : clDrawObj, vtable 0x009D714C, 3 slots, size 0x138.
// Layout: docs/validation/RE/types/full-1141/mkdx_types.h (CONFIRMED):
//   four 4x4 matrices, then the child arrays and the blend state.
// ---------------------------------------------------------------------------
#pragma once

#include "Common.h"

namespace xelib {

class clDrawObj {
public:
    clDrawObj();                              // 0x0068C940
    ~clDrawObj();                             // 0x0068CB00
    void *Release(bool deleteThis);           // 0x0068CAD0 (slot 0)
    bool IsVisible();                         // 0x00678060 (this in ESI; added by the cont-draw slice)

    void *vtable;                             // +0x0000 (0x009D714C)
    mkdx::Mat4 matrixWorld;                   // +0x0004 identity-init
    mkdx::Mat4 matrixLocal;                   // +0x0044 identity-init
    mkdx::Mat4 matrixParent;                  // +0x0084 identity-init
    mkdx::Mat4 matrixFinal;                   // +0x00C4 identity-init
    s32 flags104;                             // +0x0104
    void *drawContext;                        // +0x0108 pointee clSkinMeshTest
    s32 defaultFlag;                          // +0x010C (ctor writes 1)
    void **childArray;                        // +0x0110
    void **childSlotArray;                    // +0x0114
    f32 blendWeight;                          // +0x0118
    f32 blendStep;                            // +0x011C
    s32 childCount;                           // +0x0120
    s32 childIndexA;                          // +0x0124 (ctor -1)
    s32 childIndexB;                          // +0x0128 (ctor -1)
    s32 blendMode;                            // +0x012C
    void *workBuffer;                         // +0x0130
    s32 state;                                // +0x0134
};

} // namespace xelib

namespace mkdx {
extern void *g_skinManager;                    // 0x00EC29D4 (identity: used before 0x0084A030)
}
