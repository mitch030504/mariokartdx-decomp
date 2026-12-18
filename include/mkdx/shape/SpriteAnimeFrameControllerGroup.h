// ---------------------------------------------------------------------------
// SpriteAnimeFrameControllerGroup.h - composite frame controller.
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// Layout from the type corpus (SpriteAnimeFrameControllerGroup, vtable
// 0x00A14B20, 12 slots, 0x18 bytes, base SpriteAnimeFrameController): an
// owned controller plus a refcount control block, an intrusive list of child
// entries (sentinel at +0x0C) and a count at +0x10.
//
// The group forwards most vtable slots to the owned controller and to every
// child payload; the slot index is the catalog's, kept as the method name.
// ---------------------------------------------------------------------------
#pragma once

#include <cstdint>

#include "mkdx/shape/SpriteAnimeFrameController.h"

namespace mkdx::shape {

// Two-word refcounted handle pair passed to the constructor.
struct RefPair {
    void *object;        // +0x00
    void *control;       // +0x04
};

// One entry of the intrusive child list.
struct GroupListNode {
    GroupListNode *next;                    // +0x00
    GroupListNode *prev;                    // +0x04
    SpriteAnimeFrameController *payload;    // +0x08
    uint32_t field_0C;                      // +0x0C
    int32_t frame_offset;                   // +0x10 int frame offset
};

struct SpriteAnimeFrameControllerGroup : SpriteAnimeFrameController {
    using SpriteAnimeFrameController::Slot2;   // the overload below hides it otherwise
    SpriteAnimeFrameController *controller; // +0x04 owned controller
    void *controller_ref;                   // +0x08 its refcount block
    GroupListNode *frame_list;              // +0x0C sentinel of the child list
    uint32_t count;                         // +0x10 zero-initialised; no reader observed

    // 0x0088E820: constructor (this on the stack, [ebp+8]).
    SpriteAnimeFrameControllerGroup(RefPair *source);
    // 0x0088E8D0: vector deleting destructor (delete flag at [ebp+8]).
    SpriteAnimeFrameControllerGroup *Delete(bool deleteThis);

    // Slot overrides, each forwarding to the owned controller and children.
    void *Slot4() override;                 // 0x0088E7F0 -> controller slot 4
    float Slot1() override;                 // 0x0088E800 -> controller slot 1
    float Slot6() override;                 // 0x0088E810 -> controller slot 6
    void Slot3(float value) override;       // 0x0088E970 -> controller slot 3
    void Slot2(float value, uint8_t recurse); // 0x0088E990 (overload, not an override)
    void Slot5(float value) override;       // 0x0088E9E0
    uint32_t Slot7() override;              // 0x0088EA30
    uint32_t Slot8() override;              // 0x0088EA90
    uint32_t Slot9() override;              // 0x0088EAD0
    uint32_t Slot10() override;             // 0x0088EB10
    void Slot11(float value) override;      // 0x0088EB50
};

// Allocation-failure path of the constructor.
extern void (*g_allocThrowHook)();          // 0x009434B8
void throw_exception_thunk();               // 0x008C6E44

} // namespace mkdx::shape
