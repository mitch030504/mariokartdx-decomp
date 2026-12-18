// ---------------------------------------------------------------------------
// clAbnmlScreenCumber.h - abnormal-screen-cumber object (group
// clAbnmlScreenCumber).
//
// RTTI  : clAbnmlScreenCumber (type entry mkdx_cl_abnml_screen_cumber),
//         vtable 0x009BE27C. The object owns a handle bitset (+0x40 words,
//         +0x44 bits-per-word) and an index array used with the shared
//         screen-cumber tables 0xA9BB00/0xA9BAF8.
// ---------------------------------------------------------------------------
#pragma once

#include "Common.h"

namespace xelib {

class clAbnmlScreenCumber {
public:
    clAbnmlScreenCumber(void *owner);          // 0x00648190 (this in EAX, owner in ECX)
    void *Release(bool deleteThis);            // 0x006481E0 (slot 0)
    void UpdateSlot(void *scene);              // 0x00648480 (this in ECX, scene on stack)
    void RegisterAt(u32 index);               // 0x00721780 (this in ECX, index in EAX)
    void ReleaseTableBits();                  // 0x00721820

    void *vtable;                             // +0x00 (0x009BE27C)
    void *owner04;                            // +0x04
    u32 field08;                              // +0x08
    f32 field0C;                              // +0x0C
    f32 field10;                              // +0x10
    f32 field14;                              // +0x14
    u32 field18;                              // +0x18
    f32 field1C;                              // +0x1C
    s32 field20;                              // +0x20 (-1)
    s32 field24;                              // +0x24 (-1)
    u32 field28;                              // +0x28
    u32 field2C;                              // +0x2C
    u32 field30;                              // +0x30
    u32 field34;                              // +0x34
    void *field38;                            // +0x38 (0x1C-byte subobject)
    s32 field3C;                              // +0x3C (0x16, compared in UpdateSlot)
    s32 field40;                              // +0x40 (9, compared in UpdateSlot)
};

extern void *g_raceScratch;                    // 0x00EAEE68
extern void *g_managerEAEE80;                  // 0x00EAEE80

} // namespace xelib
