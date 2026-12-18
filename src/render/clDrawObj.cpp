// ---------------------------------------------------------------------------
// clDrawObj.cpp - ctor, dtor body and deleting dtor of clDrawObj.
// ---------------------------------------------------------------------------
#include "mkdx/render/clDrawObj.h"
namespace mkdx {
void *g_skinManager = nullptr;                 // 0x00EC29D4 (identity inferred)
}
namespace xelib {
using mkdx::g_liveBlockCount;
using mkdx::g_free;
// 0x00847CA0 - releases the 0x228-byte draw context created by 0x0068CE10.
void ReleaseDrawContext(void *context);       // 0x00847CA0
// 0x0084A030 - skin mesh helper called with the manager in ESI and the child
// object in EDI before the child array is freed.
void ReleaseSkinMesh(void *manager, void *object); // 0x0084A030
namespace {
void InitIdentity(mkdx::Mat4 &matrix)
{
    for (int r = 0; r < 4; ++r)
        for (int col = 0; col < 4; ++col)
            matrix.m[r * 4 + col] = (r == col) ? 1.0f : 0.0f;
}
}
// 0x0068C940 - constructor: four identity matrices, then every own scalar at
// its documented default. Original ABI: this in EAX.
// @lift 0068C940
// @this eax
// @class clDrawObj
// @branches 0
// @indirect 0
// @delegated 0x08..0x40, 0x48..0x80, 0x88..0xC0, 0xC8..0x100 (matrix interiors)
clDrawObj::clDrawObj()
{
    InitIdentity(matrixWorld);               // +0x0004
    InitIdentity(matrixLocal);               // +0x0044
    InitIdentity(matrixParent);              // +0x0084
    InitIdentity(matrixFinal);               // +0x00C4
    flags104 = 0;                             // +0x0104
    drawContext = nullptr;                    // +0x0108
    defaultFlag = 1;                          // +0x010C
    childArray = nullptr;                     // +0x0110
    childSlotArray = nullptr;                 // +0x0114
    blendWeight = 0.0f;                       // +0x0118
    blendStep = 0.0f;                         // +0x011C
    childCount = 0;                           // +0x0120
    childIndexA = -1;                         // +0x0124
    childIndexB = -1;                         // +0x0128
    blendMode = 0;                            // +0x012C
    workBuffer = nullptr;                     // +0x0130
    state = 0;                                // +0x0134
}
// 0x0068CB00 - destructor body. Original ABI: this in ECX.
// @lift 0068CB00
// @this ebx   (ebx = ecx at entry)
// @class clDrawObj
// @branches 13
// @indirect 5   (four free sites plus the child-slot virtual dtor)
// @extra 0x0 (vtable store is [ebx] without a displacement)
// @delegatedGlobals 0x943480,0xEC29D4
clDrawObj::~clDrawObj()
{
    if (workBuffer != nullptr) {              // +0x0130
        --g_liveBlockCount;
        g_free(workBuffer);
        workBuffer = nullptr;
    }
    if (drawContext != nullptr) {             // +0x0108
        ReleaseDrawContext(drawContext);      // 0x00847CA0
        --g_liveBlockCount;
        g_free(drawContext);
        drawContext = nullptr;
    }
    if (childSlotArray != nullptr) {          // +0x0114
        for (int i = 0; i < childCount; ++i) {
            void *slot = childSlotArray[i];
            if (slot != nullptr) {
                void **vtable = *reinterpret_cast<void ***>(slot);
                reinterpret_cast<void (*)(void *, int)>(vtable[0])(slot, 1);
                childSlotArray[i] = nullptr;
            }
        }
        --g_liveBlockCount;
        g_free(childSlotArray);
        childSlotArray = nullptr;
    }
    if (childArray != nullptr) {              // +0x0110
        for (int i = 0; i < childCount; ++i) {
            void *child = childArray[i];
            if (child != nullptr)
                ReleaseSkinMesh(mkdx::g_skinManager, child); // 0x0084A030
        }
        --g_liveBlockCount;
        g_free(childArray);
        childArray = nullptr;
    }
}
// 0x0068CAD0 - MSVC scalar deleting destructor (vtable slot 0). ABI: this in
// ECX, delete flag on the stack; returns this.
// @lift 0068CAD0
// @this esi   (esi = ecx at entry)
// @class clDrawObj
// @branches 1
// @indirect 1
void *clDrawObj::Release(bool deleteThis)
{
    this->~clDrawObj();                      // 0x0068CB00
    if (deleteThis & 1) {
        g_liveBlockCount -= 1;
        g_free(this);
    }
    return this;
}
}
