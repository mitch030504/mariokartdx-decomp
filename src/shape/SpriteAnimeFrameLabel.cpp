// ---------------------------------------------------------------------------
// SpriteAnimeFrameLabel.cpp - frame-label sequence controller.
//
// Target : MK_AGP3_FINAL.exe v1.18.16
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// Slot11 is a six-state machine over the frame record selected by next_index.
// Every x87 comparison and arithmetic form was checked against the PE opcode
// bytes (tools/x87trace.py): the only multi-operand arithmetic is D8 E1
// fsub st(0),st(1) in the wrap loop, reproduced with its Intel meaning.
// ---------------------------------------------------------------------------
#include "mkdx/shape/SpriteAnimeFrameLabel.h"
#include "mkdx/shape/shape_common.h"
namespace mkdx::shape {
// ===========================================================================
// Destruction
// ===========================================================================
// @lift 0088E440
// @this esi   (this arrives in ECX; delete flag at [ebp+8]; ret 4)
// @class SpriteAnimeFrameControllerFrameLabel
// @branches 2
// @indirect 2
SpriteAnimeFrameControllerFrameLabel *SpriteAnimeFrameControllerFrameLabel::Delete(bool deleteThis)
{
    if (frames_begin != nullptr) {
        --g_liveBlockCount;
        g_freeFunction(frames_begin);
    }
    frames_begin = nullptr;
    frames_end = nullptr;
    frames_capacity = nullptr;
    parameter_accessor_vtable = reinterpret_cast<void *>(0x00A1440C);
    if (deleteThis & 1) {
        --g_liveBlockCount;
        g_freeFunction(this);
    }
    return this;
}
// ===========================================================================
// Primary vtable
// ===========================================================================
// @lift 0088E4B0
// @this ecx   (float argument at [ebp+8]; ret 4)
// @class SpriteAnimeFrameControllerFrameLabel
// @branches 0
// @indirect 0
void SpriteAnimeFrameControllerFrameLabel::Slot3(float delta)
{
    current_frame = frames_begin[next_index].value + delta;
}
// @lift 0088E4E0
// @this ecx   (no stack argument)
// @class SpriteAnimeFrameControllerFrameLabel
// @branches 0
// @indirect 0
void *SpriteAnimeFrameControllerFrameLabel::Slot4()
{
    void **vtable = *reinterpret_cast<void ***>(frame_data);
    return vtable[0];
}
// @lift 0088E4F0
// @this esi   (this arrives in ECX and is copied to ESI)
// @class SpriteAnimeFrameControllerFrameLabel
// @branches 1
// @indirect 1
uint32_t SpriteAnimeFrameControllerFrameLabel::Slot7()
{
    float value = Slot1();                   // call [vtable+0x04]
    // test ah,5 / jp: greater or unordered returns the state byte.
    if (!(value <= g_loopFrameThreshold))
        return state;
    return 0;
}
// @lift 0088E510
// @this esi   (this arrives in ECX and is copied to ESI)
// @class SpriteAnimeFrameControllerFrameLabel
// @branches 3
// @indirect 1
uint32_t SpriteAnimeFrameControllerFrameLabel::Slot8()
{
    uint8_t s = state;
    if (s == 1 || s == 2)
        return 0;
    if (repeat_count < 0) {
        state = 2;
        return 1;
    }
    FrameLabelAccessor *accessor =
        reinterpret_cast<FrameLabelAccessor *>(&parameter_accessor_vtable);
    accessor->Slot3(repeat_count);           // accessor vtable slot 3
    state = 1;
    return 1;
}
// @lift 0088E550
// @this esi   (this arrives in ECX and is copied to ESI)
// @class SpriteAnimeFrameControllerFrameLabel
// @branches 3
// @indirect 1
uint32_t SpriteAnimeFrameControllerFrameLabel::Slot9()
{
    uint8_t s = state;
    if (s == 3 || s == 4)
        return 0;
    if (end_index < 0) {
        state = 4;
        return 1;
    }
    FrameLabelAccessor *accessor =
        reinterpret_cast<FrameLabelAccessor *>(&parameter_accessor_vtable);
    accessor->Slot3(end_index);              // accessor vtable slot 3
    state = 3;
    return 1;
}
// @lift 0088E590
// @this ecx   (no stack argument)
// @class SpriteAnimeFrameControllerFrameLabel
// @branches 0
// @indirect 0
uint32_t SpriteAnimeFrameControllerFrameLabel::Slot10()
{
    uint32_t index = current_index + 1;
    next_index = index;
    current_frame = frames_begin[index].value;
    state = 4;
    return 1;
}
// @lift 0088E5B0
// @this ecx   (float delta at [ebp+8]; ret 4)
// @class SpriteAnimeFrameControllerFrameLabel
// @branches 23
// @indirect 0 (the switch is an indirect jump-table jump, not a dispatch call)
// @delegated 0x34 (end_index is read by the shared finishTransition)
void SpriteAnimeFrameControllerFrameLabel::Slot11(float delta)
{
    FrameRecord *record = frames_begin + next_index;
    delta = frame_step * delta;

    switch (record->type) {
    case 0:
        if (state == 0)
            return;
        if (freeze == 0)
            current_frame += delta;
        // Fall through only when current > record[1].value - 1.0.
        if (current_frame <= record[1].value - static_cast<float>(g_unitBias))
            return;
        current_frame = record[1].value - static_cast<float>(g_unitBias);
        finishTransition();
        return;

    case 1: {
        if (freeze == 0)
            current_frame += delta;
        if (current_frame <= record[1].value - static_cast<float>(g_unitBias)) {
            finishTransition();
            return;
        }
        float x = current_frame - record->length;
        current_frame = x;
        float span = record[1].value - record->length;
        do {
            span = span - x;                // fsub st(1): st0 = st0 - st1
        } while (span >= x);                // fcom st(2)
        current_frame = record->length + span;
        finishTransition();
        return;
    }

    case 2:
        if (freeze == 0) {
            if (!(record->value <= current_frame))
                return;
            current_frame += delta;
        }
        if (!(record[1].value - static_cast<float>(g_unitBias) <= current_frame))
            return;
        current_frame = record->value;
        finishTransition();
        return;

    case 3:
        if (freeze == 0)
            current_frame += delta;
        if (record[1].value - static_cast<float>(g_unitBias) <= current_frame)
            current_frame = 0.0f;
        finishTransition();
        return;

    case 4: {
        bool equal = (current_frame == record->value);   // fucompp
        if (equal)
            current_frame = record->value - 1.0f;
        if (freeze == 0)
            current_frame -= delta;
        float limit = record[-1].value - 1.0f;
        if (current_frame <= limit) {
            current_frame = limit;
            finishTransition();
        }
        return;
    }

    case 5:
        state = 4;
        freeze = 0;
        return;

    default:
        return;
    }
}
// Shared tail of the state machine (guest labels 0x0088E69A and 0x0088E60E):
// the next state depends on whether the walk reached the end index.
void SpriteAnimeFrameControllerFrameLabel::finishTransition()
{
    bool atEnd = (next_index == static_cast<uint32_t>(end_index));
    freeze = 0;
    state = atEnd ? 4 : 2;
}
// ===========================================================================
// ParameterAccessor subobject (vtable 0x00A14B08)
// ===========================================================================
// @lift 0088E7B0
// @this ecx   (this is the accessor subobject; index at [ebp+8]; ret 4)
// @class FrameLabelAccessor
// @branches 1
// @indirect 0
uint32_t FrameLabelAccessor::Slot3(int32_t index)
{
    uint32_t bound = current_index + 1;
    if (index > static_cast<int32_t>(bound))
        index = static_cast<int32_t>(bound);
    next_index = static_cast<uint32_t>(index);
    current_frame = frames_begin[index].value;
    state_word = 0x0105;                    // state 5, freeze 1
    return 1;
}
// @lift 0088E7E0
// @this ecx   (adjustor thunk: this is the accessor at owner+0x04)
// @class FrameLabelAccessor
// @branches 0
// @indirect 0
// @delegatedCalls 0x0088E440 (tail jump to the owner's deleting destructor)
SpriteAnimeFrameControllerFrameLabel *FrameLabelAccessor::Delete(bool deleteThis)
{
    SpriteAnimeFrameControllerFrameLabel *owner =
        reinterpret_cast<SpriteAnimeFrameControllerFrameLabel *>(
            reinterpret_cast<uint8_t *>(this) - 0x4);
    return owner->Delete(deleteThis);
}
}
