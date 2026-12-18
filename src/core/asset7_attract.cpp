// asset7_attract.cpp - cont-asset7 attract kart set loader (see
// include/mkdx/core/asset_cont7.h).
//
// The SEH frame, the /GS cookie and the frame layout are compiler scaffolding
// and are not rebuilt; every guest branch, call target and stored field is
// kept. The x87 values are the lift's literal stores (fldz/fld1/fstp).
#include <cstring>
#include "mkdx/core/asset_cont7.h"
namespace mkdx {
void Sub61FA10(void *object);            // 0x0061FA10
void Sub613250(void *object);           // 0x00613250
void Sub613370(void *object, void *record);   // 0x00613370
void Sub613530(void *object);           // 0x00613530
void Sub68CE10(void *a, void *b, u32 c, u32 d);   // 0x0068CE10
void Sub68D2A0(void *a, u32 b, u32 c, u32 d);     // 0x0068D2A0
void Sub68D510(void *object);           // 0x0068D510
void Sub60CC10(u32 value);              // 0x0060CC10
void Sub8324F0(void *object);           // 0x008324F0
void Sub84D1B0(void *a, u32 b, void *out);        // 0x0084D1B0
void Sub405100();                       // 0x00405100
void Sub8B2BC6(void *message);           // 0x008B2BC6
void Sub68C940(void);                   // 0x0068C940
// 0x00EAF4B0 - the race/stream manager whose +0xEE8..+0xF00 block is set up.
extern u8 *g_raceManager;      // 0x00EAF4B0
// 0x00EAD0B4 - kart-list owner (+0x38 current node, +0x48 list, +0x4C count).
extern u8 *g_kartListOwner;     // 0x00EAD0B4
// 0x00EC29CC - sound/resource owner used by the constructor calls.
extern u8 *g_auxOwner;          // 0x00EC29CC
// ---------------------------------------------------------------------------
// 0x00611CF0 - attract kart set loader (symbol map
// asset_attract_kart_set_bin_00611CF0). Owner at [ebp+8] (EBX), mode at
// [ebp+0xC] (EAX); ret 8.
//
// The mode is cached at +0x3C. Mode -1 only tears the three sub-objects down.
// Otherwise the 0xC-byte descriptor at 0x009972F0 + mode*12 drives the build:
// a 0x208-byte object (+0x48), a 0x138-byte one (+0x50), a 0xA8-byte one
// (+0x4C), the six-entry table at 0x00997350 submitted one record at a time,
// and a list insert through the owner at 0x00EAD0B4. +0x40 is the next mode
// (0 when +0x3C is already >= 6), +0x38 is the state (1 teardown, 2 ready).
// ---------------------------------------------------------------------------
// @lift 00611CF0
// @this ebx
// @class AttractKartSetOwner
// @branches 23
// @indirect 12
void AttractKartSetLoad(AttractKartSetOwner *self, u32 mode)
{
    if (self->field3C == mode)
        return;

    u32 old = self->field48;
    self->field3C = mode;
    if (mode == 0xFFFFFFFF) {
        // 00611D38: teardown only.
        self->field38 = 1;
        self->field44 = 0;
        if (old != 0) {
            ((void (*)(u32, u32)) * (u32 *)(*(u32 *)(uintptr_t)old))(old, 1);
            self->field48 = 0;
        }
        if (self->field4C != 0) {
            ((void (*)(u32, u32)) * (u32 *)(*(u32 *)(uintptr_t)self->field4C))(
                self->field4C, 1);
            self->field4C = 0;
        }
        if (self->field50 != 0) {
            ((void (*)(u32, u32)) * (u32 *)(*(u32 *)(uintptr_t)self->field50))(
                self->field50, 1);
            self->field50 = 0;
        }
        return;
    }

    // 00611D9D: descriptor for this mode.
    u8 *entry = (u8 *)(0x009972F0 + mode * 12);              // [esp+0x14]
    if (old != 0) {
        ((void (*)(u32, u32)) * (u32 *)(*(u32 *)(uintptr_t)old))(old, 1);
        self->field48 = 0;
    }

    // 00611DBA: build the 0x208-byte object.
    u32 object = (u32)(uintptr_t)OperatorNew(0x208);          // 0x00830CA0
    if (object != 0) {
        Sub61FA10((void *)(uintptr_t)object);                 // 0x0061FA10
    } else {
        object = 0;
    }
    self->field48 = object;
    ((void (*)(u32, u32)) * (u32 *)(*(u32 *)(uintptr_t)object + 0x10))(
        object, *(u32 *)entry);
    ((void (*)(u32)) * (u32 *)(*(u32 *)(uintptr_t)object + 8))(object);

    // 00611DFF: initialise the manager block once.
    u8 *mgr = g_raceManager;                                 // 0x00EAF4B0
    if (*(u32 *)(mgr + 0xEEC) != 1) {
        u32 *slot = (u32 *)(mgr + 0xEE8);
        *slot = (u32)(uintptr_t)(mgr + 0x1A8);
        *(u32 *)(mgr + 0xEEC) = 1;
        if (*(u32 *)(mgr + 0xEFC) == 1) {
            // 00611E2D: fldz / fcomp [mgr+0xEF0]; the result is unordered-aware.
            float value = *(float *)(mgr + 0xEF0);
            if (!(0.0f > value) && !(0.0f != value))      // jp skip
                *slot = (u32)(uintptr_t)(mgr + 0xD40);
        }
        if (*(u8 *)(mgr + 0xF00) != 0 && *(u32 *)(mgr + 0xEEC) == 1)
            *slot = (u32)(uintptr_t)(mgr + 0x9F0);
        Sub8324F0(mgr);                                      // 0x008324F0
    }

    // 00611E6C: entry +0x08 selects the sound owner.
    (void)entry;   // entry +0x08 selects the sound owner (not consumed here)
    Sub60CC10(1);                                            // 0x0060CC10

    // 00611E90: the 0x138-byte object.
    if (self->field50 != 0) {
        ((void (*)(u32, u32)) * (u32 *)(*(u32 *)(uintptr_t)self->field50))(
            self->field50, 1);
        self->field50 = 0;
    }
    u32 obj138 = (u32)(uintptr_t)OperatorNew(0x138);          // 0x00830CA0
    if (obj138 != 0) {
        Sub68C940();                                         // 0x0068C940
    } else {
        obj138 = 0;
    }
    self->field50 = obj138;

    u32 localArg = *(u32 *)(entry + 4);
    Sub68CE10((void *)0x009BB4A4, &localArg, 1,
              *(u32 *)(entry + 4));                           // 0x0068CE10
    Sub68D2A0((void *)(uintptr_t)self->field50, 0, 0, 0);     // 0x0068D2A0

    // 00611EEF: the 0xA8-byte object linked after it.
    if (self->field4C != 0) {
        ((void (*)(u32, u32)) * (u32 *)(*(u32 *)(uintptr_t)self->field4C))(
            self->field4C, 1);
        self->field4C = 0;
    }
    u32 objA8 = (u32)(uintptr_t)OperatorNew(0xA8);            // 0x00830CA0
    if (objA8 != 0) {
        Sub613250((void *)(uintptr_t)objA8);                  // 0x00613250
    } else {
        objA8 = 0;
    }
    self->field4C = objA8;
    *(u32 *)(objA8 + 4) = self->field50;

    // 00611F20: submit the six-entry table at 0x00997350.
    for (u8 *table = (u8 *)0x00997350; table < (u8 *)0x00997398;
         table += 0xC) {
        u8 *owner = g_auxOwner;                               // 0x00EC29CC
        u32 list = *(u32 *)(owner + 0x0C);
        u32 local20 = *(u32 *)(list + *(u32 *)(table - 8) * 4 + 0x10);
        u32 local24 = *(u32 *)(table - 4);
        u32 local28 = *(u32 *)(table);
        u8 local2C = 0;
        u32 record[4] = {local20, local24, local28, local2C};
        Sub613370((void *)(uintptr_t)self->field4C, record);  // 0x00613370
    }

    // 00611F5E: next mode.
    if ((s32)self->field3C >= 6)
        self->field40 = 0;
    else
        self->field40 = self->field3C + 1;

    // 00611F6F: insert the new node into the list at 0x00EAD0B4.
    u32 node = self->field48;
    u8 *listOwner = g_kartListOwner;                          // 0x00EAD0B4
    if (node != *(u32 *)(listOwner + 0x38))
        Sub405100();                                         // 0x00405100
    if (*(u8 *)(node + 0x1AC) == 0) {
        *(u8 *)(node + 0x1AC) = 1;
        u32 list = *(u32 *)(listOwner + 0x48);
        Sub84D1B0((void *)(uintptr_t)list, *(u32 *)(list + 4),
                  &node);                                    // 0x0084D1B0
        u32 count = *(u32 *)(listOwner + 0x4C);
        u32 room = 0x3FFFFFFE - count;
        if (room < 1)
            Sub8B2BC6((void *)0x0099C778);                    // 0x008B2BC6
        count++;
        *(u32 *)(listOwner + 0x4C) = count;
        *(u32 *)(list + 4) = (u32)(uintptr_t)&node;
        u32 back = *(u32 *)((u32)(uintptr_t)&node + 4);
        *(u32 *)(uintptr_t)back = (u32)(uintptr_t)&node;
        *(u32 *)(listOwner + 0x38) = node;
    }

    // 00611FD8: final submits on the +0x48 object.
    u32 obj48 = self->field48;
    ((void (*)(u32, float)) * (u32 *)(*(u32 *)(uintptr_t)obj48 + 0x40))(
        obj48, 0.0f);                     // fldz / fstp [esp]
    ((void (*)(u32)) * (u32 *)(*(u32 *)(uintptr_t)obj48 + 0x14))(
        obj48);
    u32 obj4C = self->field4C;
    self->field44 = 1;
    self->field19 = 0;
    if (obj4C != 0) {
        Sub613530((void *)(uintptr_t)obj4C);                  // 0x00613530 (1.0f)
        Sub68D510((void *)(uintptr_t)self->field50);          // 0x0068D510 (1.0f)
        u32 obj50 = self->field50;
        ((void (*)(u32, float)) * (u32 *)(*(u32 *)(uintptr_t)obj50 + 4))(
            obj50, 1.0f);                 // fld1 / fstp [esp]
    }
    self->field38 = 2;
}
}
