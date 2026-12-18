// ---------------------------------------------------------------------------
// clTestModeMenuICRW.cpp - TestMode RW card-state gate.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clTestModeMenuICCheck.h"
namespace mkdx {
// 0x006019E0 - when the card-state +0xFC count is below 2, sets +0xF0 to 10.
// @lift 006019E0
// @this eax   (custom ABI: state object arrives in eax)
// @class CardStateFields
// @branches 1
// @indirect 0
void UpdateCardStateGateRW(CardStateFields *state)
{
    if (state->fieldFC < 2)            // +0xFC (signed)
        state->fieldF0 = 10;          // +0xF0
}
}
