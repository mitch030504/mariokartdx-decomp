// ---------------------------------------------------------------------------
// clProductMode.h - the product/boot mode (vtable 0x00A0DF10) and the
// singletons it owns.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"

namespace mkdx {

class clProductMode {
public:
    void *Release(bool deleteThis);     // 0x00802110
    void Destroy();                     // 0x00802110 (vtable slot 0 body)
    void Deinit();                      // 0x00802240 (vtable slot 2)
    void CheckSubState();               // 0x00802220 (vtable slot 7)
    void Update(float deltaTime);       // 0x00802470

    void *vtable;                       // +0x00
};

extern void *g_productModeField;        // 0x00EAEE60
extern void *g_sequenceManager;         // 0x00EAEE58
extern void *g_productModeObject;       // 0x00EAEEB0
extern void *g_productModeSub;          // 0x00EAEE64
extern void *g_productModeSub2;         // 0x00EAEE9C
extern void *g_productModeSub3;         // 0x00EAEE68
extern void *g_productModeSub4;         // 0x00EC3748
extern void *g_productDisplayMode;      // 0x00EC372C
extern void *g_productNetworkGlobal;    // 0x00AAAC3C

void Sub6CA210(void *object);          // 0x006CA210
void Sub620320(void *object);          // 0x00620320
void Sub608DA0(void *object);          // 0x00608DA0
void Sub690C30(void *object);          // 0x00690C30
void *Sub754F50(void *object);         // 0x00754F50

} // namespace mkdx
