// ---------------------------------------------------------------------------
// clTaskBaseCont10.h - clTaskBase continuation, pass 10 (B09-core).
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// Layouts for the last six clTaskBase-slice bodies. The class layouts follow
// the validated 1,141-class corpus (docs/validation/RE/types/full-1141/);
// every member carries its guest byte offset as `// +0xNN` so the self-check
// can resolve names to offsets. Where this pass only needs a member as the
// documentation of a byte range, it is declared but not referenced.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"
#include "mkdx/core/clTaskBase.h"

namespace mkdx {

// MSVC std::string (0x18-byte SSO form): 16-byte inline buffer, size,
// capacity. Used for the task-name strings built on the stack.
struct SsoString18 {
    char buffer[16];
    u32 size;
    u32 capacity;
};

// ---------------------------------------------------------------------------
// clCloneKart - RTTI clCloneKart, vtable 0x00A03DB8, base xelib::clTaskBase.
// Exact size 0x3D8 (allocation push 0x3D8 in 0x007DAD50). The ctor is
// 0x007C4E00; here only the fields the ctor touches are described in the
// body, but the whole documented layout is kept for the reader.
//
// NOTE: the clTaskBase mirror in this batch is a union layout that spans far
// more than the 0x1C bytes the real base occupies; the offsets below are the
// authority, the C++ overlap is a documentation artefact.
// ---------------------------------------------------------------------------
struct clCloneKart : clTaskBase {
    char nameBuffer[0x10];   // +0x1C  MSVC std::string SSO buffer
    u32 nameSize;           // +0x2C
    u32 nameCapacity;       // +0x30
    u8 reserved34[0x4];      // +0x34
    u32 scene;              // +0x38  scene/resource manager (vslot2 uses it)
    u32 reserved3C;         // +0x3C
    u32 kartModel;          // +0x40
    s32 modelHandle;        // +0x44  initialised to -1
    u32 kartId;             // +0x48
    u32 callback4C;         // +0x4C
    u32 callback50;         // +0x50
    u32 callback54;         // +0x54
    u8 syncFromObject;      // +0x58
    u8 matricesInitialized; // +0x59
    u8 reserved5A[0x1];      // +0x5A
    u8 gate5B;              // +0x5B
    u8 suppressSelector0;   // +0x5C
    u8 reserved5D;          // +0x5D
    u8 reserved5E[0x2];      // +0x5E
    float worldMatrix[0x10]; // +0x60
    s32 resourceHandle0;    // +0xA0
    s32 resourceHandle1;    // +0xA4
    s32 resourceHandle2;    // +0xA8
    s32 resourceHandle3;    // +0xAC
    float matrixB0[0x10];    // +0xB0
    float matrixF0[0x10];    // +0xF0
    float matrix130[0x10];   // +0x130
    float matrix170[0x10];   // +0x170
    float matrix1B0[0x10];   // +0x1B0
    float matrix1F0[0x10];   // +0x1F0
    float matrix230[0x10];   // +0x230
    float matrix270[0x10];   // +0x270
    float matrix2B0[0x10];   // +0x2B0
    float matrix2F0[0x10];   // +0x2F0
    float matrix330[0x10];   // +0x330
    float matrix370[0x10];   // +0x370
    u32 resourcePtrs[4];    // +0x3B0  4-entry array, element dtor 0x005E3D20
    float reserved3C0;      // +0x3C0
    float reserved3C4;      // +0x3C4
    float reserved3C8;      // +0x3C8
    u8 reserved3CC[0x8];     // +0x3CC
    s32 entryIndex;         // +0x3D4  initialised to -1

    clCloneKart *Init_A03DB8(void *mem); // 0x007C4E00 (ret 4)
};

// 0x007C4D50 - true when the 14-byte tag is "CLONE_KART_PRM"
// (defined in clTaskBase.cpp).
bool IsCloneKartTag(const char *tag);

// 0x007CE8F0 - one-argument registry/scene hook called with 0x00EC0170.
void Sub7CE8F0(void *param);

// 0x00847830 - builds a 0x1C-byte callback registration object.
// ABI (from the call sites): ecx = registration id, stack = owner object,
// callback function, parameter. Returns the object in eax.
u32 MakeCallbackRegistration(u32 id, void *fn, void *owner, u32 param);

// Globals referenced by name from 007C4E00's body.
extern u32 g_cloneStrPending; // 0x00EAEFE8  holds the selected KartSizeDefine path
extern u32 g_cloneKartState;  // 0x00EBFFE8  CopyStateFrom destination object
extern u32 g_cloneStrDest;    // 0x00A9F008  0x70-byte CloneKartSTR payload copy

} // namespace mkdx
