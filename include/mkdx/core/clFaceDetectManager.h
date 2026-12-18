// ---------------------------------------------------------------------------
// clFaceDetectManager.h - face-detection parameter block (0x50-byte header
// plus two 0x640-byte sub-arrays).
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"

namespace mkdx {

// Parameter block touched by 0x0042D220 and 0x0042D360. The object is passed
// in EAX; field roles are LIKELY (only initialisation is reconstructed).
class FaceDetectParams {
public:
    void Init();               // 0x0042D220 (object in EAX)
    void Clear();              // 0x0042D360 (object in EAX)
    void ReleaseOwned();       // 0x0042FAF0 (object in ESI)
    u32 field00;               // +0x00
    u32 field04;               // +0x04
    u32 field08;               // +0x08
    u32 field0C;               // +0x0C
    u32 field10;               // +0x10
    u32 field14;               // +0x14
    u32 field18;               // +0x18
    u32 field1C;               // +0x1C
    u32 field20;               // +0x20
    u32 field24;               // +0x24
    u32 field28;               // +0x28
    u32 field2C;               // +0x2C
    u32 field30;               // +0x30
    u32 field34;               // +0x34
    u32 field38;               // +0x38
    u32 field3C;               // +0x3C
    u32 field40;               // +0x40
    u32 field44;               // +0x44
    u32 field48;               // +0x48
    u32 field4C;               // +0x4C
    u8 pad50[0x604];
    u32 field654;              // +0x654
};

// 0x0042FAB0 - clears the sub-object at +0x40 (pointer passed in EDI).
void Sub42FAB0(void *object);
// 0x0042D220 alias so the call name is unique in the mapping.
void FaceDetectParamsInit(void *object);
// 0x0042D290 - initialises one 0x108-byte slot (pointer passed in ECX).
void Sub42D290(void *slot);
// 0x0042D5B0 - constructs the work object allocated by the manager init.
void *Sub42D5B0(void *block);
// Default distance value stored at +0x54 of the work object (128.0).
extern float g_faceDefault128;      // 0x00A17D88

// The face-detect manager itself (vtable 0x009A0100): the parameter blocks
// live at +0x04 and +0xC9C, the slot table at +0xD3C and the work object at
// +0xD38. Only the members the initialiser touches are listed.
class clFaceDetectManager {
public:
    void Init();                   // 0x0042D3B0 (object in [ebp+8])
    u8 pad00[0xCF4];
    void *fieldCF4;                // +0xCF4
    u8 padCF8[8];
    u32 fieldD00;                  // +0xD00
    u32 fieldD04;                  // +0xD04
    u32 fieldD08;                  // +0xD08
    u32 fieldD0C;                  // +0xD0C
    u32 fieldD10;                  // +0xD10
    u16 fieldD14;                  // +0xD14
    u8 fieldD16;                   // +0xD16
    u8 padD17[0x21];
    void *fieldD38;                // +0xD38
};

} // namespace mkdx
