// ---------------------------------------------------------------------------
// SpriteAnimeFrameControllerLoop.cpp - looping frame controller.
//
// Target : MK_AGP3_FINAL.exe v1.18.16
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// Every x87 operand order was checked against the PE opcode bytes
// (tools/x87trace.py).  In this unit the only multi-operand forms are
// D8 E1 fsub st(0),st(1) (twice per wrap path) and D8 D2 fcom st(2); both are
// reproduced with their Intel meaning, not the lift's flat model.
// ---------------------------------------------------------------------------
#include "mkdx/shape/SpriteAnimeFrameControllerLoop.h"
#include "mkdx/shape/shape_common.h"
namespace mkdx::shape {
float g_loopFrameThreshold = 0.0f;   // value is data, not recovered here
// ===========================================================================
// State setters
// ===========================================================================
// @lift 0088FB50
// @this ecx   (vslot5; argument is a float at [ebp+8]; ret 4)
// @class SpriteAnimeFrameControllerLoop
// @branches 2
// @indirect 0
void SpriteAnimeFrameControllerLoop::setCurrentFrame(float frame)
{
    current_frame = frame;
    // fcompp(start, frame): continue only when start >= frame (C0 and C3
    // clear means greater; the unordered case also skips).
    if (loop_start_frame >= frame) {
        if (state != 0)
            state = 1;
    }
}
// @lift 0088FB80
// @this ecx   (vslot8)
// @class SpriteAnimeFrameControllerLoop
// @branches 2
// @indirect 0
uint32_t SpriteAnimeFrameControllerLoop::beginPlayback()
{
    uint8_t s = state;
    if (s == 1 || s == 2)
        return 0;                    // xor al, al
    state = 1;
    return 1;
}
// @lift 0088FBA0
// @this ecx   (vslot9)
// @class SpriteAnimeFrameControllerLoop
// @branches 3
// @indirect 0
uint32_t SpriteAnimeFrameControllerLoop::endPlayback()
{
    uint8_t s = state;
    if (s == 2 || s == 1 || s == 6) {
        state = 3;
        return 1;
    }
    return 0;
}
// @lift 0088FBC0
// @this ecx   (vslot10)
// @class SpriteAnimeFrameControllerLoop
// @branches 0
// @indirect 0
uint32_t SpriteAnimeFrameControllerLoop::resetPlayback()
{
    state = 4;
    current_frame = 0.0f;
    return 1;
}
// @lift 0088FBD0
// @this esi   (vslot7; this arrives in ECX and is copied to ESI)
// @class SpriteAnimeFrameControllerLoop
// @branches 4
// @indirect 1
uint32_t SpriteAnimeFrameControllerLoop::pollState()
{
    float current = Slot1();                 // call [vtable+0x04]
    if (!(current <= g_loopFrameThreshold)) { // jp: greater or unordered
        if (loop_enabled == 0)
            return state;
        if (state == 1)
            return 2;
        if (state == 3)
            return 4;
    }
    return state;
}
// ===========================================================================
// Per-frame integration
// ===========================================================================
// @lift 0088FC10
// @this esi   (vslot11; this arrives in ECX; the delta argument is a float at [ebp+8] and its slot is reused for the scaled delta)
// @class SpriteAnimeFrameControllerLoop
// @branches 11
// @indirect 0
// @delegatedCalls 0x008F1A20 (the truncation lives in the shared wrapFrame)
// @delegatedGlobals 0xA176D0 (g_unitBias is used by wrapFrame)
void SpriteAnimeFrameControllerLoop::advanceFrame(float delta)
{
    delta = frame_speed * delta;

    switch (state - 1) {
    case 0: {                       // state 1
        current_frame += delta;
        float cur = current_frame;
        if (!(loop_start_frame <= cur))
            return;
        state = 2;
        if (!(loop_end_frame <= cur))
            return;
        wrapFrame(cur);
        return;
    }
    case 1: {                       // state 2
        current_frame += delta;
        float cur = current_frame;
        if (!(loop_end_frame <= cur))
            return;
        wrapFrame(cur);
        return;
    }
    case 2:                         // state 3
        current_frame += delta;
        if (static_cast<double>(frame_count) <=
            static_cast<double>(current_frame)) {
            state = 4;
            current_frame = 0.0f;
        }
        return;
    default:
        return;
    }
}
// Shared wrap path of the state-1 and state-2 branches (duplicated in the
// guest at 0x0088FCBE and 0x0088FD5D). The span is truncated to an integer
// after adding 1.0; the frame is then folded back into [start, end) by the
// subtraction loop.
void SpriteAnimeFrameControllerLoop::wrapFrame(float cur)
{
    int32_t count = __ftol2(static_cast<double>(loop_end_frame) -
                           static_cast<double>(loop_start_frame) +
                           static_cast<double>(g_unitBias));
    float x = cur - loop_end_frame;
    float origin = x;
    do {
        x = x - static_cast<float>(count);   // fsub st(1): st0 = st0 - st1
    } while (x >= origin);                   // fcom st(2): loop while not below
    current_frame = x + loop_start_frame;
}
}
