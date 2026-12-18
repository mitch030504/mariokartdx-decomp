// ---------------------------------------------------------------------------
// clSequenceBootScene.cpp - the boot-scene state setters of the clSequenceBoot
// group (0x005F6220..0x005F8DB0).
//
// The receiver is the scene-sized object in EAX described in clSequenceBoot.h;
// the seven bodies are straight field stores (two of them conditional on a
// byte argument). Two of them return the byte 1 in AL.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clSequenceBoot.h"
namespace mkdx {
float g_bootFloatA;                    // 0x0099A710
float g_bootFloatB;                    // 0x0099A714
// 0x005F6220 - stores the float constant A and a 0x2D/0x19 layout pair,
// enables +0x163 and clears the trailing fields.
// @lift 005F6220
// @this eax   (custom ABI: object arrives in eax)
// @class BootSceneState
// @branches 0
// @indirect 0
void BootSceneApplyStateA(BootSceneState *state)
{
    state->field158 = g_bootFloatA;    // +0x158, 0x0099A710
    state->field163 = 1;               // +0x163
    state->field138 = 0x2D;            // +0x138
    state->field13A = 0x19;            // +0x13A
    state->field136 = 0;               // +0x136
    state->field13C = 0;               // +0x13C
    state->field140 = 0;               // +0x140
    state->field144 = 0;               // +0x144
    state->field148 = 0;               // +0x148
    state->field14C = 0;               // +0x14C
}
// 0x005F6270 - stores the float constant B and the 0x2D/0x19 layout pair;
// +0x163 is left untouched.
// @lift 005F6270
// @this eax   (custom ABI: object arrives in eax)
// @class BootSceneState
// @branches 0
// @indirect 0
void BootSceneApplyStateB(BootSceneState *state)
{
    state->field158 = g_bootFloatB;    // +0x158, 0x0099A714
    state->field138 = 0x2D;            // +0x138
    state->field13A = 0x19;            // +0x13A
    state->field136 = 0;               // +0x136
    state->field13C = 0;               // +0x13C
    state->field140 = 0;               // +0x140
    state->field144 = 0;               // +0x144
    state->field148 = 0;               // +0x148
    state->field14C = 0;               // +0x14C
}
// 0x005F62C0 - stores the 0x2D/0x19 layout pair; when the byte argument is 1
// also stores 0.0 at +0x154 and the float constant A at +0x158; then clears
// +0x13D/+0x140/+0x144/+0x148/+0x14C.
// @lift 005F62C0
// @this eax   (custom ABI: object arrives in eax)
// @class BootSceneState
// @branches 1
// @indirect 0
void BootSceneApplyStateC(BootSceneState *state, uint8_t flag)
{
    state->field138 = 0x2D;            // +0x138
    state->field13A = 0x19;            // +0x13A
    state->field136 = 0;               // +0x136
    state->field13C = 0;               // +0x13C
    state->field140 = 0;               // +0x140
    state->field144 = 0;               // +0x144
    state->field148 = 0;               // +0x148
    state->field14C = 0;               // +0x14C
    if (flag == 1) {
        state->field154 = 0.0f;        // +0x154
        state->field158 = g_bootFloatA; // +0x158, 0x0099A710
    }
    state->field13D = 0;               // +0x13D
    state->field140 = 0;               // +0x140
    state->field144 = 0;               // +0x144
    state->field148 = 0;               // +0x148
    state->field14C = 0;               // +0x14C
}
// 0x005F6340 - clears the layout pair; when the byte argument is 1 stores 1.0
// at +0x154 and the float constant B at +0x158; then clears the trailing
// fields.
// @lift 005F6340
// @this eax   (custom ABI: object arrives in eax)
// @class BootSceneState
// @branches 1
// @indirect 0
void BootSceneApplyStateD(BootSceneState *state, uint8_t flag)
{
    state->field138 = 0;               // +0x138
    state->field13A = 0;               // +0x13A
    state->field136 = 0;               // +0x136
    state->field13C = 0;               // +0x13C
    state->field140 = 0;               // +0x140
    state->field144 = 0;               // +0x144
    state->field148 = 0;               // +0x148
    state->field14C = 0;               // +0x14C
    if (flag == 1) {
        state->field154 = 1.0f;        // +0x154
        state->field158 = g_bootFloatB; // +0x158, 0x0099A714
    }
    state->field13D = 0;               // +0x13D
    state->field140 = 0;               // +0x140
    state->field144 = 0;               // +0x144
    state->field148 = 0;               // +0x148
    state->field14C = 0;               // +0x14C
}
// 0x005F6F10 - stores 0.0 at +0x154, enables +0x163, stores the float
// constant A and the 0x2D/0x19 layout pair, clears the trailing fields and
// returns 1 in AL.
// @lift 005F6F10
// @this eax   (custom ABI: object arrives in eax)
// @class BootSceneState
// @branches 0
// @indirect 0
uint8_t BootSceneApplyStateE(BootSceneState *state)
{
    state->field154 = 0.0f;            // +0x154
    state->field163 = 1;               // +0x163
    state->field158 = g_bootFloatA;    // +0x158, 0x0099A710
    state->field138 = 0x2D;            // +0x138
    state->field13A = 0x19;            // +0x13A
    state->field136 = 0;               // +0x136
    state->field13C = 0;               // +0x13C
    state->field140 = 0;               // +0x140
    state->field144 = 0;               // +0x144
    state->field148 = 0;               // +0x148
    state->field14C = 0;               // +0x14C
    return 1;
}
// 0x005F6F90 - stores 1.0 at +0x154, clears +0x163, stores the float
// constant B and clears the layout pair and trailing fields; returns 1 in AL.
// @lift 005F6F90
// @this eax   (custom ABI: object arrives in eax)
// @class BootSceneState
// @branches 0
// @indirect 0
uint8_t BootSceneApplyStateF(BootSceneState *state)
{
    state->field154 = 1.0f;            // +0x154
    state->field163 = 0;               // +0x163
    state->field158 = g_bootFloatB;    // +0x158, 0x0099A714
    state->field138 = 0;               // +0x138
    state->field13A = 0;               // +0x13A
    state->field136 = 0;               // +0x136
    state->field13C = 0;               // +0x13C
    state->field140 = 0;               // +0x140
    state->field144 = 0;               // +0x144
    state->field148 = 0;               // +0x148
    state->field14C = 0;               // +0x14C
    return 1;
}
// 0x005F8DB0 - stores 4 at +0x150 and clears the layout pair and the
// trailing fields.
// @lift 005F8DB0
// @this eax   (custom ABI: object arrives in eax)
// @class BootSceneState
// @branches 0
// @indirect 0
void BootSceneApplyStateG(BootSceneState *state)
{
    state->field150 = 4;               // +0x150
    state->field138 = 0;               // +0x138
    state->field13A = 0;               // +0x13A
    state->field136 = 0;               // +0x136
    state->field13C = 0;               // +0x13C
    state->field140 = 0;               // +0x140
    state->field144 = 0;               // +0x144
    state->field148 = 0;               // +0x148
    state->field14C = 0;               // +0x14C
}
}
