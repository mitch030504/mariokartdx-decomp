// ---------------------------------------------------------------------------
// SpriteAnimeFrameControllerNumeric.cpp - numeric frame controller.
//
// Target : MK_AGP3_FINAL.exe v1.18.16
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// The frame array is an array of 8-byte entries; each entry's first dword is a
// frame controller. Most slots forward to every entry (or to entry 0), the
// accessor at +0x04 spreads an integer over the entries one decimal digit at a
// time. All x87 uses here are single-operand loads/stores.
// ---------------------------------------------------------------------------
#include "mkdx/shape/SpriteAnimeFrameControllerNumeric.h"
#include "mkdx/shape/shape_common.h"
namespace mkdx::shape {
// ===========================================================================
// Destruction
// ===========================================================================
// @lift 0088B850
// @this esi   (this arrives in ECX; delete flag at [ebp+8]; ret 4)
// @class SpriteAnimeFrameControllerNumeric
// @branches 2
// @indirect 2
SpriteAnimeFrameControllerNumeric *SpriteAnimeFrameControllerNumeric::Delete(bool deleteThis)
{
    if (frame_array != nullptr) {
        void *block = reinterpret_cast<uint8_t *>(frame_array) - 4;
        uint32_t allocated = *reinterpret_cast<uint32_t *>(block);
        __ArrayUnwind(frame_array, 8, allocated,
                      reinterpret_cast<void (*)(void *)>(0x00606C50));
        --g_liveBlockCount;
        g_freeFunction(block);
        frame_array = nullptr;
    }
    parameter_accessor_vtable = reinterpret_cast<void *>(0x00A1440C);
    if (deleteThis & 1) {
        --g_liveBlockCount;
        g_freeFunction(this);
    }
    return this;
}
// @lift 0088BC60
// @this ecx   (adjustor thunk: this is the accessor at owner+0x04)
// @class NumericParameterAccessor
// @branches 0
// @indirect 0
// @delegatedCalls 0x0088B850 (tail jump to the owner's deleting destructor)
SpriteAnimeFrameControllerNumeric *NumericParameterAccessor::Delete(bool deleteThis)
{
    SpriteAnimeFrameControllerNumeric *owner =
        reinterpret_cast<SpriteAnimeFrameControllerNumeric *>(
            reinterpret_cast<uint8_t *>(this) - 0x4);
    return owner->Delete(deleteThis);
}
// ===========================================================================
// Accessor subobject (vtable 0x00A14888)
// ===========================================================================
// @lift 0088BAA0
// @this ecx   (this is the accessor subobject; no stack argument)
// @class NumericParameterAccessor
// @branches 0
// @indirect 0
// @extra 0x10 (the lift reads c->ecx directly, which the checker does not match)
uint32_t NumericParameterAccessor::getParameter()
{
    return static_cast<uint32_t>(parameter_value);
}
// @lift 0088BAB0
// @this esi   (this is the accessor subobject; value at [ebp+8]; ret 4)
// @class NumericParameterAccessor
// @branches 6
// @indirect 3
// @extra 0xD (the final `enabled` write at 0x0088BB34 is on EDI, which holds
//             the same subobject as ESI)
// Spreads `value` over the frame entries as decimal digits: the least
// significant digit goes to entry 0, then entry 1, ... The number of digits is
// stored in the owner's enabled byte; the remaining entries receive 0.
uint32_t NumericParameterAccessor::setParameter(int32_t value)
{
    uint32_t count = frame_count;
    parameter_value = value;

    if (notify_last_frame != 0) {
        SpriteAnimeFrameController *last = frame_array[count - 1].controller;
        --count;
        last->Slot2(value < 0 ? 1u : 0u);
    }

    uint32_t magnitude = value < 0 ? 0u - static_cast<uint32_t>(value)
                                  : static_cast<uint32_t>(value);
    uint32_t index = 0;
    do {
        SpriteAnimeFrameController *entry = frame_array[index].controller;
        uint32_t quotient = magnitude / 10;
        uint32_t digit = magnitude - quotient * 10;
        entry->Slot2(digit);
        magnitude = quotient;
        ++index;
    } while (index < count && magnitude != 0);

    enabled = static_cast<uint8_t>(index);
    while (index < count) {
        frame_array[index].controller->Slot2(0);
        ++index;
    }
    return 1;
}
// ===========================================================================
// Primary vtable (0x00A14854)
// ===========================================================================
// @lift 0088B900
// @this edi   (this arrives in ECX; float argument at [ebp+8]; ret 4)
// @class SpriteAnimeFrameControllerNumeric
// @branches 2
// @indirect 1
void SpriteAnimeFrameControllerNumeric::Slot3(float value)
{
    for (uint32_t i = 0; i < frame_count; ++i)
        frame_array[i].controller->Slot3(value);
}
// @lift 0088B940
// @this ecx   (no stack argument)
// @class SpriteAnimeFrameControllerNumeric
// @branches 0
// @indirect 0
// @extra 0xC (the lift reads c->ecx directly; the tail jump is not a dispatch call)
void *SpriteAnimeFrameControllerNumeric::Slot4()
{
    return frame_array[0].controller->Slot4();
}
// @lift 0088B950
// @this edi   (this arrives in ECX; float argument at [ebp+8]; ret 4)
// @class SpriteAnimeFrameControllerNumeric
// @branches 2
// @indirect 1
void SpriteAnimeFrameControllerNumeric::Slot5(float value)
{
    for (uint32_t i = 0; i < frame_count; ++i)
        frame_array[i].controller->Slot5(value);
}
// @lift 0088B990
// @this ecx   (no stack argument; returns a float in ST(0))
// @class SpriteAnimeFrameControllerNumeric
// @branches 0
// @indirect 0
float SpriteAnimeFrameControllerNumeric::currentIndex()
{
    int32_t index = static_cast<int32_t>(enabled) - 1;
    return static_cast<float>(index);        // fild
}
// @lift 0088B9B0
// @this ecx   (no stack argument; tail jump to entry 0)
// @class SpriteAnimeFrameControllerNumeric
// @branches 0
// @indirect 0
// @extra 0xC (the lift reads c->ecx directly)
float SpriteAnimeFrameControllerNumeric::Slot6()
{
    return frame_array[0].controller->Slot6();
}
// @lift 0088B9C0
// @this ecx   (no stack argument; tail jump to entry 0)
// @class SpriteAnimeFrameControllerNumeric
// @branches 0
// @indirect 0
// @extra 0xC (the lift reads c->ecx directly)
uint32_t SpriteAnimeFrameControllerNumeric::Slot7()
{
    return frame_array[0].controller->Slot7();
}
// @lift 0088B9D0
// @this edi   (this arrives in ECX)
// @class SpriteAnimeFrameControllerNumeric
// @branches 2
// @indirect 1
uint32_t SpriteAnimeFrameControllerNumeric::Slot8()
{
    uint8_t result = 1;
    for (uint32_t i = 0; i < frame_count; ++i)
        result &= static_cast<uint8_t>(frame_array[i].controller->Slot8());
    return result;
}
// @lift 0088BA00
// @this edi   (this arrives in ECX)
// @class SpriteAnimeFrameControllerNumeric
// @branches 2
// @indirect 1
uint32_t SpriteAnimeFrameControllerNumeric::Slot9()
{
    uint8_t result = 1;
    for (uint32_t i = 0; i < frame_count; ++i)
        result &= static_cast<uint8_t>(frame_array[i].controller->Slot9());
    return result;
}
// @lift 0088BA30
// @this edi   (this arrives in ECX)
// @class SpriteAnimeFrameControllerNumeric
// @branches 2
// @indirect 1
uint32_t SpriteAnimeFrameControllerNumeric::Slot10()
{
    uint8_t result = 1;
    for (uint32_t i = 0; i < frame_count; ++i)
        result &= static_cast<uint8_t>(frame_array[i].controller->Slot10());
    return result;
}
// @lift 0088BA60
// @this edi   (this arrives in ECX; float argument at [ebp+8]; ret 4)
// @class SpriteAnimeFrameControllerNumeric
// @branches 2
// @indirect 1
void SpriteAnimeFrameControllerNumeric::Slot11(float value)
{
    for (uint32_t i = 0; i < frame_count; ++i)
        frame_array[i].controller->Slot11(value);
}
}
