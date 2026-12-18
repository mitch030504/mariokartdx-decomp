// ---------------------------------------------------------------------------
// clWholeScene.h - the 0x10E0-byte scene container built by 0x007FA2A0.
//
// The type corpus files three RTTI identities against this one allocation
// (clBanaCreditAnimation, clCloneBackgroundAnimation and clWholeScene); the
// detailed entry is clWholeScene, and the ctor installs 0x00A09EFC at +0, so
// this header uses that name. The other two are embedded animation subobjects
// at +0xC08 / +0xE28 and are documented here as byte ranges only.
//
// Offsets below are the guest's; the C++ layout is a documentation mirror
// (clTaskBase is a union mirror that spans more than its real 0x1C bytes).
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"
#include "mkdx/core/clTaskBase.h"

namespace mkdx {

// 0x8C-byte animation base subobject (vtable 0x009DAB14, then a parameter map
// at +0x0C built by 0x00402A20 / 0x00402F90).
struct MenuAnimationBase {
    u32 vtable;      // +0x00
    float time;      // +0x04
    u8 flag08;       // +0x08
    u8 pad09[3];
    u32 params[0x1E]; // +0x0C..0x84
    u32 field84;     // +0x84
    u32 field88;     // +0x88
};

// ---------------------------------------------------------------------------
// clWholeScene - RTTI clWholeScene, vtable 0x00A09EFC, base xelib::clTaskBase.
// The ctor is 0x007FA2A0 (ret 4); the dtor is 0x007FAD70.
// ---------------------------------------------------------------------------
struct clWholeScene : clTaskBase {
    u8 flag1C;              // +0x1C
    u32 arraySize;          // +0x2C
    u32 arrayCapacity;      // +0x30
    u32 task38;             // +0x38  update-queue node (kind 0x02)
    u32 task3C;             // +0x3C  update-queue node (kind 0x1E)
    u32 task40;             // +0x40  update-queue node (kind 0x22)
    u32 task44;             // +0x44  update-queue node (kind 0x22)
    u32 task48;             // +0x48  update-queue node (kind 0x23)
    u32 task4C;             // +0x4C  update-queue node (kind 0x23)
    u32 task50;             // +0x50  update-queue node (kind 0x04)
    u32 task54;             // +0x54  update-queue node (kind 0x1E)
    u32 drawObj;            // +0x5C  0x138-byte clDrawObj (vtable 0x009D714C)
    u32 sceneObj60;         // +0x60
    u32 sceneObj64;         // +0x64
    float vec210;           // +0x210
    float vec214;           // +0x214
    float vec218;           // +0x218
    float vec21C;           // +0x21C
    float vec220;           // +0x220
    float vec224;           // +0x224
    float float228;         // +0x228  set to 1.0
    float float22C;         // +0x22C  set to 1.0
    u32 heapObjC04;         // +0xC04
    s32 intEB4;             // +0xEB4  -1
    float floatEB8;         // +0xEB8  0.0
    u32 uintEBC;            // +0xEBC  0x100
    u32 uintEC0;            // +0xEC0  0x01010001
    u16 uint16EC4;          // +0xEC4  0x0101
    u32 ptr1088;            // +0x1088
    u32 ptr108C;            // +0x108C
    u32 ptr1090;            // +0x1090
    u8 flag1094;            // +0x1094
    u32 ptr1098;            // +0x1098
    s32 int109C;            // +0x109C -1
    s32 int10A0;            // +0x10A0 -1
    s32 int10A4;            // +0x10A4 -1
    s32 int10A8;            // +0x10A8 -1
    u32 sp10acPtr;          // +0x10AC
    u32 sp10acRef;          // +0x10B0
    u32 sp10b4Ptr;          // +0x10B4
    u32 sp10b4Ref;          // +0x10B8
    u32 sp10bcPtr;          // +0x10BC
    u32 sp10bcRef;          // +0x10C0
    u16 uint16_10C4;        // +0x10C4
    u32 ptr10C8;            // +0x10C8
    u32 ptr10CC;            // +0x10CC
    float float10D0;        // +0x10D0
    float float10D4;        // +0x10D4  from 0x00992374
    u32 ptr10D8;            // +0x10D8

    clWholeScene *Init_A09EFC(void *mem); // 0x007FA2A0 (ret 4)
};

// Callees of 0x007FA2A0 reconstructed outside this batch (provisional names).
void Sub402A20(void *paramMap);                 // 0x00402A20
void Sub8314E0(void *cameraParams);              // 0x008314E0
void Sub831650(void *cameraParams);              // 0x00831650
void Sub68CC30(void *singleton);                 // 0x0068CC30
u32 Sub7756D0(void *obj);                        // 0x007756D0
void *Sub68C940(void *obj);                     // 0x0068C940 (clDrawObj ctor)
void Sub797900(void *manager, void *out);        // 0x00797900
void Sub797AE0(u32 a, u32 b, u32 c, void *out, void *manager); // 0x00797AE0
void Sub797C90(u32 a, u32 b, u32 c, void *out, void *manager); // 0x00797C90
void Sub7A9BA0(void *obj);                       // 0x007A9BA0
void Sub7B1CC0(void *obj);                       // 0x007B1CC0
void Sub7B3970(void *obj);                       // 0x007B3970
void Sub8006F0(void *self);                      // 0x008006F0
void Sub847AC0(u32 a, u32 b, u32 c, u32 d, u32 e, void *vtable); // 0x00847AC0

} // namespace mkdx
