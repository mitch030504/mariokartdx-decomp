// ---------------------------------------------------------------------------
// clTestModeMenuIC.cpp - TestMode menu object (vtable 0x00A0FE6C) and the
// shared TestMode helpers reconstructed in chunk 3.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clTestModeMenuICCheck.h"
namespace mkdx {
float g_testModeMenuFloat;             // 0x00A17800  float constant; role not established
void *g_testModeMenuOwner;             // 0x00EAD0C8  owner notified after construction
void InitTestModeMenuBase(void *object);  // 0x008071F0
void AttachTestModeMenu(void *object);    // 0x00806B50
// 0x00608D80 - scans the five dwords at [*object + 0x3C] for `value`; returns
// true on the first equal entry.
// @lift 00608D80
// @this eax   (custom ABI: object arrives in eax)
// @class clTestModeMenuIC
// @branches 2
// @indirect 0
bool ScanMenuEntries(void *object, int32_t value)
{
    uint8_t *inner = *reinterpret_cast<uint8_t **>(object); // [object]
    int32_t *entries = reinterpret_cast<int32_t *>(inner + 0x3C); // +0x3C of the inner object
    for (int i = 0; i < 5; ++i) {
        if (entries[i] == value)
            return true;
    }
    return false;
}
// 0x0082DA20 - allocates the 0x68-byte TestMode menu, runs its base
// constructor, installs vtable 0x00A0FE6C (implicit in the model), seeds the
// three floats (0 at +0x58, the constant at +0x5C/+0x60) and notifies the
// owner at [0xEAD0C8] when present.
// @lift 0082DA20
// @this none
// @class clTestModeMenuIC
// @branches 2
// @indirect 0
clTestModeMenuIC *ConstructTestModeMenuIC()
{
    clTestModeMenuIC *object =
        static_cast<clTestModeMenuIC *>(AllocGuestBlock(0x68)); // 0x00830CA0
    if (object == nullptr)
        return nullptr;
    InitTestModeMenuBase(object);     // 0x008071F0 (object in EAX)
    object->field58 = 0.0f;            // +0x58
    float constant = g_testModeMenuFloat; // 0x00A17800
    object->field5C = constant;        // +0x5C
    object->field60 = constant;       // +0x60
    if (g_testModeMenuOwner != nullptr) // 0x00EAD0C8
        AttachTestModeMenu(object);   // 0x00806B50
    return object;
}
// 0x00604C50 - resets the render-state fields of the object in EAX.
// @lift 00604C50
// @this eax   (custom ABI: object arrives in eax)
// @class TestModeRenderState
// @branches 0
// @indirect 0
void ResetTestModeRenderState(TestModeRenderState *state)
{
    state->field04 = 6;               // +0x04
    state->field108 = 0;              // +0x108
    state->field110 = 0;              // +0x110
    state->field115 = 0;              // +0x115
    state->field117 = 0;              // +0x117
    state->field11B = 0;              // +0x11B
    state->field120 = 0;              // +0x120
}
}
