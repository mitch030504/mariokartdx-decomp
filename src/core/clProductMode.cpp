// clProductMode.cpp - see include/mkdx/core/clProductMode.h.
#include "mkdx/core/clProductMode.h"
namespace mkdx {
void *g_productModeField = nullptr;
void *g_sequenceManager = nullptr;
void *g_productModeObject = nullptr;
void *g_productModeSub = nullptr;
void *g_productModeSub2 = nullptr;
void *g_productModeSub3 = nullptr;
void *g_productModeSub4 = nullptr;
void *g_productDisplayMode = nullptr;
void *g_productNetworkGlobal = nullptr;
// 0x00802180 - creates the three owned singletons (0x20, 0x54 and 0xAF4
// bytes) and publishes them.
// @lift 00802180
// @this none
// @branches 3
// @indirect 0
void CreateProductSingletons()
{
    void *p = OperatorNew(0x20);        // 0x00830CA0
    if (p != nullptr)
        Sub6CA210(p);                  // 0x006CA210
    else
        p = nullptr;
    g_productModeField = p;            // 0x00EAEE60

    void *q = OperatorNew(0x54);
    if (q != nullptr)
        q = Sub754F50(q);              // 0x00754F50 clSequenceManager ctor
    else
        q = nullptr;
    g_sequenceManager = q;             // 0x00EAEE58

    void *r = OperatorNew(0xAF4);
    if (r != nullptr)
        Sub620320(r);                  // 0x00620320
    else
        r = nullptr;
    g_productModeObject = r;           // 0x00EAEEB0
}
// 0x00802110 - destructor body (vtable slot 0): vtable 0xA0DF10, run the
// deinit, install the base vtable, free when the delete flag is set.
// @lift 00802110
// @this esi   (esi = ecx at entry)
// @class clProductMode
// @branches 1
// @indirect 1
// @extra 0x00 (vtable stores `[esi] = ...`)
void *clProductMode::Release(bool deleteThis)
{
    vtable = (void *)0x00A0DF10;
    Deinit();                          // 0x00802240
    vtable = (void *)0x00A09F48;
    if (deleteThis & 1) {
        --g_liveBlockCount;            // 0x00EAF02C
        g_free(this);                  // [0x00943480]
    }
    return this;
}
// 0x00802240 - releases the singleton objects through their vtable slot 0.
// @lift 00802240
// @this none
// @branches 6
// @indirect 5
void clProductMode::Deinit()
{
    if (g_sequenceManager != nullptr) {          // 0x00EAEE58
        ((Releasable *)g_sequenceManager)->Release(true);
        g_sequenceManager = nullptr;
    }
    if (g_productModeSub4 != nullptr) {          // 0x00EC3748
        ((Releasable *)g_productModeSub4)->Release(true);
    }
    g_productModeSub4 = nullptr;
    if (g_productModeField != nullptr) {         // 0x00EAEE60
        ((Releasable *)g_productModeField)->Release(true);
        g_productModeField = nullptr;
    }
    if (g_productModeObject != nullptr) {        // 0x00EAEEB0
        ((Releasable *)g_productModeObject)->Release(true);
        g_productModeObject = nullptr;
    }
    if (g_productModeSub2 != nullptr) {          // 0x00EAEE9C
        ((Releasable *)g_productModeSub2)->Release(true);
    }
    if (g_productModeSub3 != nullptr) {          // 0x00EAEE68
        Sub690C30(g_productModeSub3);           // 0x00690C30 (tail)
    }
}
// 0x00802220 - vtable slot 7: when the display mode object is in state 4,
// refresh the network global.
// @lift 00802220
// @this none
// @branches 1
// @indirect 0
void clProductMode::CheckSubState()
{
    if (*((u32 *)g_productDisplayMode + 2) == 4)  // 0x00EC372C, +0x08
        Sub608DA0(g_productNetworkGlobal);       // 0x00608DA0, 0x00AAAC3C
}
// 0x00802470 - per-frame update: forwards the delta time to the two active
// sub-systems.
// @lift 00802470
// @this none
// @branches 1
// @indirect 2
void clProductMode::Update(float deltaTime)
{
    ((void (*)(void *, float))(*((void ***)g_productModeField))[0x1C / 4])(g_productModeField, deltaTime); // 0x00EAEE60, vtable +0x1C
    if (g_productModeSub != nullptr)              // 0x00EAEE64
        ((void (*)(void *, float))(*((void ***)g_productModeSub))[0x1C / 4])(g_productModeSub, deltaTime);
}
}
