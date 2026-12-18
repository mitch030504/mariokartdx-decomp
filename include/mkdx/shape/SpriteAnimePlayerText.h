// ---------------------------------------------------------------------------
// SpriteAnimePlayerText.h - text-flavoured sprite-animation player.
//
// Target : MK_AGP3_FINAL.exe v1.18.16
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// Layout from the type corpus (SpriteAnimePlayerText): base SpriteAnimePlayer
// (0x44), ParameterAccessor vtable at +0x44, then the aux value, the accessor
// value and the 16-byte entry array.
// ---------------------------------------------------------------------------
#pragma once

#include <cstdint>

#include "mkdx/shape/SpriteAnimePlayer.h"

namespace mkdx::shape {

// One 16-byte record of the entry array at +0x50.
struct TextEntry {
    uint32_t field_00;  // +0x00
    uint32_t field_04;  // +0x04
    uint32_t field_08;  // +0x08
    uint32_t field_0C;  // +0x0C
};

// Iterator-like key passed to the entry lookups ([ebp+8]): only its first
// dword is read, then shifted right by two to get an element index.
struct EntryKey {
    void *node;         // +0x00
};

// The frame-source descriptor reached through player+0x1C.
struct FrameSourceTable {
    uint8_t reserved_00[0xC]; // +0x00..0x0C
    void *element_array;     // +0x0C array of 8-byte { base; value } elements
    void *entry_table;       // +0x10 array of 0x38-byte entries
};

struct FrameSourceElement {
    uint32_t base;           // +0x00
    uint32_t value;          // +0x04
};

struct FrameEntry {
    uint8_t reserved_00[0x4]; // +0x00
    uint32_t id;             // +0x04
};

// ---------------------------------------------------------------------------
// SpriteAnimePlayerText - vtable 0x00A149EC (34 slots), base SpriteAnimePlayer,
// 0x54-byte object.
// ---------------------------------------------------------------------------
struct SpriteAnimePlayerText : SpriteAnimePlayer {
    void *vtable_parameter_accessor; // +0x44 ParameterAccessor subobject vtable
    uint32_t entry_aux_value;        // +0x48 copied into entry+0x0C
    uint32_t parameter_value;        // +0x4C ParameterAccessor value
    TextEntry *p_entry_array;        // +0x50 array of 16-byte entries

    // 0x0088DE20: vector deleting destructor (delete flag at [ebp+8], ret 4).
    SpriteAnimePlayerText *Delete(bool deleteThis);

    // 0x0088E010: resolves the entry id for (key, offset) and stores the
    // accessor values into that entry.
    void updateEntry(EntryKey *key, uint32_t offset);

    // 0x0088E070: resolves the entry id for (key, offset) and returns the
    // entry (or the slot before the array when the lookup fails: index -1).
    TextEntry *entryFor(EntryKey *key, uint32_t offset);
};

} // namespace mkdx::shape
