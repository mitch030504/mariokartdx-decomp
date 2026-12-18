// ---------------------------------------------------------------------------
// clAbnmlHandleVirus.h - abnormal-condition virus handler (vtable
// 0x009BDF7C) and its entry-building helpers.
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// ---------------------------------------------------------------------------
#pragma once
#include "mkdx/core/Common.h"
namespace mkdx {
// Shared state object at [0x00EC2A08] written by the entry builders.
class AbnormalState {
public:
    u8 pad000[0x136];
    u16 field136;              // +0x136
    u32 field138;              // +0x138
    u8 field13C;               // +0x13C
};
// Virus handler object (vtable 0x009BDF7C). Only the members reached by the
// reconstructed functions are listed.
class clAbnmlHandleVirus {
public:
    void BuildEntryB_variant2(void *out);   // second reconstruction of 0x006A... in the merged .cpp
public:
    void VSlot2(void *arg);        // 0x00643960 (vtable slot 2)
    void BuildEntryA(void *out);   // 0x0076AD70
    void BuildEntryB(void *out);   // 0x0076AEB0
    void *vtable;                  // +0x00
    u32 code04;                    // +0x04
    void VSlot16(void*); // recovered from clAbnmlHandleVirus.cpp
    void VSlot3(void*); // recovered from clAbnmlHandleVirus.cpp
    u8 pad08[0x0C];                // +0x08..0x14
    float field14;                 // +0x14
    u8 pad18[0x5C];                // +0x18..0x74
    u8 flag74;                     // +0x74
    u8 flag75;                     // +0x75
    u8 pad76[0x2A];                // +0x76..0xA0
    float fieldA0;                 // +0xA0
    u8 padA4[0x0C];                // +0xA4..0xB0
    u32 fieldB0;                   // +0xB0
};
// Shape table base [0x00EAEF50] and its record stride; the record fields are
// read as floats.
extern void *g_shapeTable;        // 0x00EAEF50
// Abnormal state singleton [0x00EC2A08].
extern AbnormalState *g_abnormalState;  // 0x00EC2A08
// Argument block read by 0x00643960.
extern void *g_virusHelperArg;    // 0x00EAEEA8
// 0x00668D00 - car-action effect helper (repo symbol map).
void CarActEffectHelper(void *object, u32 code, u32 value);
// 0x00641850 - clAbnmlCndRubs effect update (repo symbol map).
void AbnmlCndRubsEffectUpdate(void *object);
// 0x0076B5C0 - helper in the clAbnmlHandleVirus cluster (repo symbol map).
void AbnormalHandleVirusHelper(void *block, u32 code, float value);
// 0x00646CD0 - forwards a fixed code pair to the car-action effect helper.
void SetAbnormalFlag(void *object);
// Argument block written by the abnormal-flag path of 0x006439A0.
class VirusHelperArg {
public:
    u8 pad00[4];
    u32 state04;                   // +0x04
    u32 fields08[9];               // +0x08..+0x28
    u8 pad2C[0x7C];
    u32 fieldA8;                   // +0xA8
};
// Output block filled by 0x0076AE40.
class VirusEntry {
public:
    u8 pad00[1];
    u8 byte01;                     // +0x01
    u8 pad02[2];
    float field04;                 // +0x04
    s32 field08;                   // +0x08
    float field0C;                 // +0x0C
    float field10;                 // +0x10
    u8 pad14[0xC];
    s32 field20;                   // +0x20
};
// Dispatch table indexed by the shape kind (byte +0x74).
extern void (*g_virusDispatch[])(void *);   // 0x00A79B28
// Double scale applied to the helper's x87 result (60.0).
extern double g_virusScale60;              // 0x00A17738
// 0x00641D90 - virus handler sub-helper.
void Sub641D90(void *object, void *arg);
// 0x0076B8B0 - virus handler sub-helper.
void Sub76B8B0();
// 0x0076AA20 - shape-kind setup helper; its result arrives in st(0).
double Sub76AA20(u32 arg);          // 0x0076AA20 (aligned with core/Common.h)
}
