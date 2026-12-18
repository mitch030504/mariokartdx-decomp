// clGameEffectAllDrawTask.cpp - see include/mkdx/core/clGameEffectAllDrawTask.h.
#include "mkdx/core/clGameEffectAllDrawTask.h"
#include "mkdx/core/clTaskManager.h"
namespace mkdx {
void *g_effectOwner68 = nullptr;
void *g_drawGlobalC0 = nullptr;
// 0x006901C0 - destructor: releases the ref host at +0x68, unlinks the task
// node from the task manager list and restores the clTaskBase vtable.
// @lift 006901C0
// @this edi
// @class clGameEffectAllDrawTask
// @branches 4
// @indirect 0
// @extra 0x00 (vtable stores `[edi] = ...`),0x68 (the ref host is reached with lea)
clGameEffectAllDrawTask::~clGameEffectAllDrawTask()
{
    vtable = (void *)0x009D8940;            // +0x00
    sub68.ReleaseRef();                    // 0x00690CB0 (host at +0x68)
    u32 type = taskType;                   // +0x04
    vtable = (void *)0x00A101D0;            // +0x00
    clTaskManager *manager = (clTaskManager *)(uintptr_t)g_taskManager; // 0x00EC3740 (declared as u32 in this TU)
    void **entry = (void **)((u8 *)manager->listsA + type * 3 * 4);
    if (entry[0] == this)
        entry[0] = taskNext;                // +0x10
    if (entry[1] == this)
        entry[1] = taskPrev;                // +0x0C
    if (taskPrev != nullptr)
        ((clGameEffectAllDrawTask *)taskPrev)->taskNext = taskNext;
    if (taskNext != nullptr)
        ((clGameEffectAllDrawTask *)taskNext)->taskPrev = taskPrev;
}
// 0x00690220 - vtable slot 2: three-state update (wait for the boot owner,
// start entries one by one, then finish).
// @lift 00690220
// @this esi
// @class clGameEffectAllDrawTask
// @branches 7
// @indirect 0
void clGameEffectAllDrawTask::Update(int)
{
    switch (state1C) {                     // +0x1C
    case 0:
        if (g_effectOwner68 == nullptr) {   // 0x00EAEE68
            state1C = 2;
            return;
        }
        if (*(u32 *)(*(u8 **)g_effectOwner68 + 0xC2C) != 2)
            return;
        state1C = 1;
        *(u8 *)(*(u32 *)((u8 *)g_drawGlobalC0 + 0x38) + 0x3CC) = 0; // 0x00EAD0C0
        return;
    case 1:
        StartEntry(this, (int)index20);     // 0x006902B0
        ++index20;                         // +0x20
        if (index20 >= 0x185)
            state1C = 2;
        return;
    case 2:
    default:
        if (flag64 == 0) {                 // +0x64
            flag18 = 1;                   // +0x18
            return;
        }
        return;
    }
}
// 0x006902B0 - initialises one effect entry: default colours, scale vector
// and the bit set in the owning pool.
// @lift 006902B0
// @this ecx
// @class clGameEffectAllDrawTask
// @branches 1
// @indirect 0
void StartEntry(clGameEffectAllDrawTask *self, int index)
{
    void *entry = (void *)Sub690940((u8 *)self + 0x24); // 0x00690940
    if (entry == nullptr)
        return;
    u32 *owner = *(u32 **)entry;
    *(float *)((u8 *)entry + 0x60) = 0.0f;
    *(float *)((u8 *)entry + 0x64) = 0.0f;
    float white[3] = {1.0f, 1.0f, 1.0f};
    float k = *(float *)0x00992374;
    *(float *)(owner + 0xC4) = k;
    *(float *)(*(u32 **)entry + 0xC8) = k;
    *(float *)(*(u32 **)entry + 0xCC) = 0.0f;
    *(u32 *)(*(u32 **)entry + 0xD0) = ((u32 *)white)[0];
    *(u32 *)(*(u32 **)entry + 0xD4) = ((u32 *)white)[1];
    *(u32 *)(*(u32 **)entry + 0xD8) = ((u32 *)white)[2];
    u32 *pool = *(u32 **)entry;
    u32 quotient = 6 / pool[0x4C / 4];
    u32 remainder = 6 % pool[0x4C / 4];
    pool[0x48 / 4 + quotient] |= 1u << remainder;
    *(u8 *)((u8 *)entry + 9) = 0;
    *(u8 *)((u8 *)entry + 0x23C) = 1;
    (void)index;
}
// 0x00690350 - vtable slot 6: static task name.
// @lift 00690350
// @this none
// @branches 0
// @indirect 0
const char *clGameEffectAllDrawTask::Name()
{
    return (const char *)0x009D8904;
}
// 0x00690360 - MSVC scalar deleting destructor.
// @lift 00690360
// @this edi   (edi = ecx at entry)
// @class clGameEffectAllDrawTask
// @branches 1
// @indirect 1
void *clGameEffectAllDrawTask::Release(bool deleteThis)
{
    this->~clGameEffectAllDrawTask();       // 0x006901C0
    if (deleteThis & 1) {
        --g_liveBlockCount;                // 0x00EAF02C
        g_free(this);                      // [0x00943480]
    }
    return this;
}
// 0x00690CB0 - releases the ref host: strong count zero destroys the object,
// the block is freed when both counts are zero.
// @lift 00690CB0
// @this esi
// @class EffectRefHost
// @branches 4
// @indirect 2
// @extra 0x00 (the object is stored as `[esi]`, with no explicit +0 offset)
void EffectRefHost::ReleaseRef()
{
    if (block == nullptr)                  // +0x04
        return;
    --block->strong;                       // +0x00
    if (block->strong != 0)
        return;
    --g_liveBlockCount;                    // 0x00EAF02C
    g_free(object);                        // [0x00943480], +0x00
    object = nullptr;
    if (block->strong == 0 && block->weak == 0) {
        --g_liveBlockCount;
        g_free(block);                     // [0x00943480]
    }
    block = nullptr;
}
}
