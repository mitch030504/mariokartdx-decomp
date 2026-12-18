// ---------------------------------------------------------------------------
// clTestModeMenuRWVender.cpp - render-state reset of the TestMode RW view.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clTestModeMenuICCheck.h"
namespace mkdx {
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
