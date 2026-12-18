// ---------------------------------------------------------------------------
// scene_graph_manager.h - manager-side bodies of the scene-graph group.
//
// Bodies: 0x00405B40 (line geometry update), 0x004302C0 (registry rebuild),
// 0x00430370 (centreline work refresh). The globals are the three manager
// pointers the group uses: 0x00EAEE80 (geometry owner), 0x00EAEE90 (line
// manager list) and 0x00EAEE84 (scene-graph enable flag). Every class is a
// LIKELY view: the corpus has no entry for this subsystem.
// ---------------------------------------------------------------------------
#pragma once

#include "Common.h"

namespace render {

// --- 0x00EAEE80: geometry owner ------------------------------------------
struct LineGeometryItem {
    u32 handle;                               // +0x00
    u32 field04;                              // +0x04
    u8 pad08[8];                              // +0x08
    u8 field10;                               // +0x10
};

struct LineGeometrySource {
    u8 pad000[0x5C];                          // +0x00
    LineGeometryItem *item;                   // +0x5C
};

struct LineGeometryManager {
    u8 pad000[0x4C];                          // +0x00
    LineGeometrySource *source;               // +0x4C
};

extern LineGeometryManager *g_lineGeometryOwner; // 0x00EAEE80

// The per-frame update object of 0x00405B40.
struct LineGeometryUpdate {
    u8 pad000[0x14];                          // +0x00
    u32 field14;                              // +0x14
    u8 field18;                               // +0x18
};

// --- 0x00EAEE90: line manager list ---------------------------------------
// Object with a vtable at +0x00; slot 6 (+0x18) returns a child by index.
struct LineManagerList {
    void *vtable;                             // +0x00
};

extern LineManagerList *g_lineManagerList;    // 0x00EAEE90
extern s32 g_sceneGraphEnabled;                // 0x00EAEE84

// The child returned by the list; its draw context sits at +0xCC.
struct LineManagerChild {
    u8 pad000[0xCC];                          // +0x00
    void *context;                            // +0xCC
    u8 pad0D0[0x258];                         // +0xD0
    u32 field328;                             // +0x328
};

// The work object of 0x00430370 ([ebp+8]).
struct CenterlineWork {
    void *field00;                            // +0x00
    u8 pad004[8];                             // +0x04
    s32 field0C;                              // +0x0C
    f32 field10;                              // +0x10
    u8 field14;                               // +0x14
};

// --- 0x004302C0: registry --------------------------------------------------
struct MaskedList;
struct RegistrySource;
struct MaskedListVtable {
    void (*release)(MaskedList *self, s32 flag);       // +0x00
    bool (*accept)(MaskedList *self, RegistrySource *source); // +0x04
};
struct MaskedList {
    MaskedListVtable *vtable;                 // +0x00
    void *descriptor;                        // +0x04
};

struct Registry {
    MaskedList *maskedList;                  // +0x00
    u8 *array;                               // +0x04
    f32 field08;                             // +0x08
};

// Source object of the registry rebuild ([ebp+8]): a vtable-like pair.
struct RegistrySource {
    void *object;                             // +0x00
    void *descriptor;                         // +0x04
    f32 field08;                              // +0x08
};

// Element counter of the shared allocator band (decremented on release).
extern s32 g_allocatedObjectCount;            // 0x00EAF02C

// One 0x14-byte element of the rebuilt array (all slots are dword copies in
// the lift; the float/dword split is LIKELY).
struct RegistryElement {
    f32 field00;                              // +0x00
    f32 field04;                              // +0x04
    f32 field08;                              // +0x08
    f32 field0C;                              // +0x0C
    f32 field10;                              // +0x10
    f32 field14;                              // +0x14
    f32 field18;                              // +0x18
    f32 field1C;                              // +0x1C
    f32 field20;                              // +0x20
};

// 0x00405B40 - refresh the +0x14/+0x18 line-geometry state.
void UpdateLineGeometry(LineGeometryUpdate *self, void *context);

// 0x004302C0 - rebuild the registry array from a source object.
bool RebuildRegistry(Registry *self, RegistrySource *source);

// 0x00430370 - refresh the centreline work object over the 8 list children.
void RefreshCenterlineWork(CenterlineWork *work);

} // namespace render
