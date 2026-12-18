// ---------------------------------------------------------------------------
// clVSAnimation2D.cpp - 2D VS animation object from the lift.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clVSAnimation2D.h"
#include "mkdx/ui/ui_externs.h"
#include <initializer_list>
namespace mkdx {
extern float kVSFloatTable[];        // 0x00990FA4
void ReleaseSubObject004B86A0(void *object);          // 0x004B86A0
void ReleaseSubObject004B9DF0(void *object);          // 0x004B9DF0
void DestroySlot00606C50(void *object);               // 0x00606C50
void InitSub0060D900(void *object);                   // 0x0060D900
void Call004B8C30(void *object);                      // 0x004B8C30
void Call004B75D0(void *object, int32_t a, int32_t b); // 0x004B75D0
void base_object_dtor(void *object);                  // 0x00402CD0
// 0x00729250 - deleting destructor (slot 0).
// @lift 00729250
// @this esi   (esi = ecx at entry)
// @class clVSAnimation2D
// @branches 1
// @indirect 1
clVSAnimation2D *clVSAnimation2D::Release(bool deleteThis)
{
    this->~clVSAnimation2D();                      // 0x00729280
    if (deleteThis & 1) {
        --g_liveBlockCount;                        // 0x00EAF02C
        ::operator delete(this);                   // [0x00943480]
    }
    return this;
}
// 0x00729280 - destructor body: releases the five owned pointers +0xE0..+0x100,
// destroys the 12 sub-objects at +0x90..+0xD8, then the +0x84 and +0x0C
// sub-objects.
// @lift 00729280
// @this esi   (esi = [ebp+8])
// @class clVSAnimation2D
// @branches 5
// @indirect 5
// @extra 0x90 (array base; the lift reaches the elements by lea)
// @delegated 0x84,0x98,0xA0,0xA8,0xB0,0xB8,0xC0,0xC8,0xD0,0xD8,0xE0,0xE8,0xF0,0xFC,0x100 (sub-object addresses; the array member maps to 0x90 only)
clVSAnimation2D::~clVSAnimation2D()
{
    if (objects[14] != nullptr) {                  // +0x100
        ReleaseSubObject004B86A0(objects[14]);     // 0x004B86A0
        --g_liveBlockCount;                        // 0x00EAF02C
        ::operator delete(objects[14]);            // [0x00943480]
        objects[14] = nullptr;
    }
    if (objects[13] != nullptr) {                  // +0xFC
        ReleaseSubObject004B86A0(objects[13]);
        --g_liveBlockCount;
        ::operator delete(objects[13]);
        objects[13] = nullptr;
    }
    if (objects[12] != nullptr) {                  // +0xF0
        ReleaseSubObject004B9DF0(objects[12]);     // 0x004B9DF0
        --g_liveBlockCount;
        ::operator delete(objects[12]);
        objects[12] = nullptr;
    }
    if (objects[11] != nullptr) {                  // +0xE8
        ReleaseSubObject004B9DF0(objects[11]);
        --g_liveBlockCount;
        ::operator delete(objects[11]);
        objects[11] = nullptr;
    }
    if (objects[10] != nullptr) {                  // +0xE0
        ReleaseSubObject004B9DF0(objects[10]);
        --g_liveBlockCount;
        ::operator delete(objects[10]);
        objects[10] = nullptr;
    }
    for (int offset = 0xD8; offset >= 0x90; offset -= 8)
        DestroySlot00606C50(reinterpret_cast<uint8_t *>(this) + offset); // 0x00606C50
    InitSub0060D900(reinterpret_cast<uint8_t *>(this) + 0x84); // 0x0060D900
    base_object_dtor(reinterpret_cast<uint8_t *>(this) + 0x0C); // 0x00402CD0
}
// 0x00729610 - slot 2: true only when the object is enabled, both 0xFC/0x100
// sub-objects are ready (+0x40), the 0xE0/0xE8/0xF0 sub-objects are ready
// (+0x38) and every sub-object at +0x90..+0xD8 reports ready (vtable +0x04).
// @lift 00729610
// @this edi   (edi = ecx at entry)
// @class clVSAnimation2D
// @branches 15
// @indirect 10
// @delegated 0x98,0xA0,0xA8,0xB0,0xB8,0xC0,0xC8,0xD0,0xD8,0xE0,0xE8,0xF0,0xFC,0x100 (array elements; the array member maps to 0x90 only)
bool clVSAnimation2D::Slot2()
{
    if (field80 == 0)                              // +0x80
        return false;
    Call004B8C30(objects[13]);                      // +0xFC
    Call004B8C30(objects[14]);                      // +0x100
    if (*reinterpret_cast<uint8_t *>(static_cast<uint8_t *>(objects[13]) + 0x40) == 0)
        return false;
    if (*reinterpret_cast<uint8_t *>(static_cast<uint8_t *>(objects[14]) + 0x40) == 0)
        return false;
    for (int index : { 10, 11, 12 }) {              // +0xE0, +0xE8, +0xF0
        if (*reinterpret_cast<uint8_t *>(
                static_cast<uint8_t *>(objects[index]) + 0x38) == 0)
            return false;
    }
    for (int index = 0; index < 10; ++index) {      // +0x90..+0xD8
        void *object = objects[index];
        void **vt = *reinterpret_cast<void ***>(object);
        if (!reinterpret_cast<bool (*)(void *)>(vt[1])(object))
            return false;
    }
    return true;
}
// 0x0072D7F0 - update: when enabled and the 0x08/0x161/0x162 gates are clear
// and the +0x04 value is not below the table value at +0x8C, requests the race
// sound and sets +0x161; +0x108 is always set at the end.
// @lift 0072D7F0
// @this esi   (esi = ecx at entry)
// @class clVSAnimation2D
// @branches 8
// @indirect 0
// @extra 0x90 (array base)
// @delegated 0x108 (array element reached through objects)
void clVSAnimation2D::Update()
{
    if (field80 == 0)                              // +0x80
        return;
    if (field08 != 0 && field161 == 0 && field162 == 0) { // +0x08, +0x161, +0x162
        float tableValue = kVSFloatTable[field8C];  // +0x8C
        if (tableValue == tableValue) {             // unordered (NaN) skips
            if (tableValue <= field04) {           // +0x04
                if (g_raceSettings != nullptr) {   // 0x00EC2A34
                    if (field8C == 5)              // +0x8C
                        Call004B75D0(g_raceSettings, 0x19, field8C - 1);
                    else
                        Call004B75D0(g_raceSettings, 0x6EA, 0);
                }
                field161 = 1;                      // +0x161
            }
        }
    }
    *reinterpret_cast<uint8_t *>(static_cast<uint8_t *>(objects[15])) = 1; // +0x108
}
}
