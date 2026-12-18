// ---------------------------------------------------------------------------
// SpriteAnimeSupport.h - container helpers and static frame-controller
// registration shared by the sprite-animation classes.
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// The catalog filed the three functions of this unit under
// SpriteAnimeDrawObjectProcessorMaskSet, but none of them is a MaskSet
// method: two are generic pointer-array operations and one is the
// registration of three lazily constructed static frame controllers.
// The VAs are authoritative; names are descriptive (LIKELY).
// ---------------------------------------------------------------------------
#pragma once

#include <cstdint>

namespace mkdx::shape {

// ---------------------------------------------------------------------------
// PointerArray - an array of 4-byte elements with a separate header.
//
// The header is [owner] and holds begin at +0x00 and end at +0x08 (capacity
// at +0x04 is not read by these two functions). `eraseAt` is exactly
// std::vector<void *>::erase(begin + index, begin + index + count).
// ---------------------------------------------------------------------------
struct ArrayHeader {
    void **begin;        // +0x00
    uint32_t capacity;   // +0x04
    void **end;          // +0x08
};

struct PointerArray {
    ArrayHeader *header; // +0x00

    // 0x008878F0. Removes `count` elements starting at `index`; a range that
    // runs past the end is clamped. Returns nothing (the caller's registers
    // eax/edx/edi are the arguments: __fastcall owner in EDI).
    void eraseAt(uint32_t index, uint32_t count);
};

// ---------------------------------------------------------------------------
// ChunkList - the growable block list reached through PointerArray::header.
//
// A ChunkRecord describes one block: the block pointer, how much of it is
// used and how much is left. `pushBack` appends one 4-byte value, sealing the
// current block into the record array when it is full.
//
// Field roles are read from the memory operations; the semantic names are
// LIKELY (see SELFCHECK.md).
// ---------------------------------------------------------------------------
struct ChunkRecord {
    uint32_t reserved00; // +0x00
    void *block;         // +0x04
    uint32_t used;       // +0x08
    uint32_t free;       // +0x0C
};

struct ChunkList {
    ArrayHeader *header;   // +0x00
    void *currentBlock;    // +0x04
    uint32_t usedCount;    // +0x08
    uint32_t recordCount;  // +0x0C
    uint32_t reserved10;   // +0x10
    ChunkRecord *records;  // +0x14

    // 0x0088EEB0. Appends `value` ([ebp+8]); the owner arrives in EAX.
    void pushBack(void *value);
};

// ---------------------------------------------------------------------------
// Lazily constructed static frame controllers
//
// 0x00889DA0 initialises three function-local statics (guarded by
// g_frameControllerGuard) and then registers one of them into a player slot
// array according to [source+0x08] - 5 (cases 5, 6, 7).
// ---------------------------------------------------------------------------
struct StaticFrameController {
    void *vtable;        // +0x00 (only field written by the initialiser)
};

extern uint32_t g_frameControllerGuard;              // 0x00EC5220
extern StaticFrameController g_frameController5;     // 0x00EC51D4 vtable 0x00A14798
extern StaticFrameController g_frameController6;     // 0x00EC51D0 vtable 0x00A147A4
extern StaticFrameController g_frameController7;     // 0x00EC51D8 vtable 0x00A147B0

// 0x00889DA0. `player` is [ebp+8], `source` is [ebp+0xC].
void registerStaticFrameController(void *player, void *source);

} // namespace mkdx::shape
