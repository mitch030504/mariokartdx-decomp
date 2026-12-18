// ---------------------------------------------------------------------------
// SpriteAnimePlayerText.cpp - text sprite-animation player.
//
// Target : MK_AGP3_FINAL.exe v1.18.16
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// The entry lookups resolve a frame-source element through [player+0x1C]
// (element array at +0xC, 0x38-byte entry table at +0x10) and then write the
// accessor values into the 16-byte entry array at +0x50.
// ---------------------------------------------------------------------------
#include "mkdx/shape/SpriteAnimePlayerText.h"
#include "mkdx/shape/shape_common.h"
namespace mkdx::shape {
// @lift 0088DE20
// @this esi   (this arrives in ECX; delete flag at [ebp+8]; ret 4)
// @class SpriteAnimePlayerText
// @branches 2
// @indirect 2
// @delegatedCalls 0x0088A1D0
// The guest body is the vector deleting destructor: it releases the entry
// array, resets the embedded accessor vtable, runs the SpriteAnimePlayer
// destructor and frees `this` when the flag is set. Written as a named member
// because a C++ destructor cannot take the delete flag.
SpriteAnimePlayerText *SpriteAnimePlayerText::Delete(bool deleteThis)
{
    void *entryArray = p_entry_array;
    if (entryArray != nullptr) {
        --g_liveBlockCount;
        g_freeFunction(entryArray);
        p_entry_array = nullptr;
    }
    vtable_parameter_accessor = reinterpret_cast<void *>(0x00A1440C);
    // SpriteAnimePlayer destructor 0x0088A1D0 (implicit in C++).
    if (deleteThis & 1) {
        --g_liveBlockCount;
        g_freeFunction(this);
    }
    return this;
}
// @lift 0088E000
// @this ecx   (ParameterAccessor subobject; argument at [ebp+8]; ret 4)
// @class ParameterAccessor
// @branches 0
// @indirect 0
uint32_t ParameterAccessor::setValue(int32_t v)
{
    value = v;
    return 1;                                   // the lift sets AL = 1
}
// @lift 0088E010
// @this ecx   (key at [ebp+8], offset at [ebp+0xC]; ret 8)
// @class SpriteAnimePlayerText
// @branches 2
// @indirect 0
void SpriteAnimePlayerText::updateEntry(EntryKey *key, uint32_t offset)
{
    FrameSourceTable *source =
        static_cast<FrameSourceTable *>(p_frame_producer_owner);
    int32_t index = static_cast<int32_t>(
        reinterpret_cast<uintptr_t>(key->node)) >> 2;   // sar edx, 2
    if (index < 0) {
        index = -1;
    } else {
        FrameSourceElement *elements =
            static_cast<FrameSourceElement *>(source->element_array);
        uint32_t element = elements[index].base + offset;
        uint32_t scaled = element * 7;
        FrameEntry *entry = reinterpret_cast<FrameEntry *>(
            static_cast<uint8_t *>(source->entry_table) + scaled * 8);
        index = (entry != nullptr) ? static_cast<int32_t>(entry->id) : -1;
    }
    TextEntry *entry = p_entry_array + index;
    entry->field_00 = parameter_value;
    entry->field_0C = entry_aux_value;
}
// @lift 0088E070
// @this ecx   (key at [ebp+8], offset at [ebp+0xC]; ret 8)
// @class SpriteAnimePlayerText
// @branches 2
// @indirect 0
TextEntry *SpriteAnimePlayerText::entryFor(EntryKey *key, uint32_t offset)
{
    FrameSourceTable *source =
        static_cast<FrameSourceTable *>(p_frame_producer_owner);
    int32_t index = static_cast<int32_t>(
        reinterpret_cast<uintptr_t>(key->node)) >> 2;   // sar eax, 2
    if (index < 0) {
        index = -1;
    } else {
        FrameSourceElement *elements =
            static_cast<FrameSourceElement *>(source->element_array);
        uint32_t element = elements[index].base + offset;
        uint32_t scaled = element * 7;
        FrameEntry *entry = reinterpret_cast<FrameEntry *>(
            static_cast<uint8_t *>(source->entry_table) + scaled * 8);
        index = (entry != nullptr) ? static_cast<int32_t>(entry->id) : -1;
    }
    return p_entry_array + index;
}
// @lift 0088E0C0
// @this ecx   (adjustor thunk: this is the ParameterAccessor at player+0x44)
// @class ParameterAccessor
// @branches 0
// @indirect 0
// @delegatedCalls 0x0088DE20 (tail jump; the resolver maps the bare name
//   `Delete` to another class's Delete, so the edge is recorded here)
void *ParameterAccessor::Delete(bool deleteThis)
{
    SpriteAnimePlayerText *owner = reinterpret_cast<SpriteAnimePlayerText *>(
        reinterpret_cast<uint8_t *>(this) - 0x44);
    return owner->Delete(deleteThis);
}
// @lift 0088E0D0
// @this ecx   (adjustor thunk: this is the FrameProducer at player+0x14)
// @class FrameProducer
// @branches 0
// @indirect 0
// @delegatedCalls 0x0088DE20 (tail jump, same naming collision as above)
void *FrameProducer::Delete(bool deleteThis)
{
    SpriteAnimePlayerText *owner = reinterpret_cast<SpriteAnimePlayerText *>(
        reinterpret_cast<uint8_t *>(this) - 0x14);
    return owner->Delete(deleteThis);
}
}
