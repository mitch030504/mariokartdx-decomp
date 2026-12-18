// ---------------------------------------------------------------------------
// clDemoTasks.cpp - attract demo loader, demo task manager and car loader.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clDemoTasks.h"
namespace mkdx {
struct ReleasableDestroy {
    virtual void destroy(int freeFlag) = 0;
};
// 0x00833670: xelib string assignment; the string is passed in ESI.
void assign(void *string, const char *text);
// 0x005E5CB0: generic registered-object release (registry unlink + free).
void ReleaseRegisteredObject(void *object);
// 0x0076A380: demo task C02 helper construction; returns a success flag.
bool ConstructDemoTaskC02(void *task);
// 0x004B7D00: sound-object state setter (object, value).
void SoundObjectSetState(void *object, int value);
// 0x005E3940: CRT-style release of one object.
void CrtRelease(void *object);
// 0x00605270: race-mode helper (object).
void InitRaceMode(void *object);
// Common task-list unlink used by the destructors: the object is a node of
// g_pTaskManager->listsA[taskType], pairs of {first, last}.
static void UnlinkTask(void *taskManager, void *self, int32_t taskType,
                       void *next, void *prev)
{
    uint8_t **entry = reinterpret_cast<uint8_t **>(
        static_cast<uint8_t *>(taskManager) + 8) + taskType * 3;
    if (entry[0] == self)
        entry[0] = static_cast<uint8_t *>(prev);
    if (entry[1] == self)
        entry[1] = static_cast<uint8_t *>(next);
    if (next)
        *reinterpret_cast<void **>(static_cast<uint8_t *>(next) + 0x10) = prev;
    if (prev)
        *reinterpret_cast<void **>(static_cast<uint8_t *>(prev) + 0x0C) = next;
}
// --- clAttractDemoLoader ---------------------------------------------------
// @lift 0060AF80
// @branches 0
// @indirect 0
const char *clAttractDemoLoader::Name()
{
    return reinterpret_cast<const char *>(0x009BADB8);
}
// @lift 0060B130
// @this esi
// @branches 1
// @indirect 1
void clAttractDemoLoader::Release(int freeFlag)
{
    // Scalar deleting destructor (slot 0); own vtable 0x009BADE4.
    this->~clAttractDemoLoader();
    if (freeFlag & 1) {
        --g_crtBlockCount;
        FreeGuestBlock(this);
    }
}
// @lift 0060B160
// @this edi
// @class clAttractDemoLoader
// @branches 6
// @indirect 1
clAttractDemoLoader::~clAttractDemoLoader()
{
    if (subObject_28) {
        ReleaseRegisteredObject(subObject_28);
        subObject_28 = nullptr;
    }
    if (field_24) {
        static_cast<ReleasableDestroy *>(field_24)->destroy(1);
        field_24 = nullptr;
    }
    // xelib::clTaskBase vtable 0x00A101D0 (implicit), then the task unlink.
    UnlinkTask(g_pTaskManager, this, taskType_04, next_0C, prev_10);
}
// @lift 0060B400
// @this esi
// @class clAttractDemoLoader
// @branches 4
// @indirect 2
void clAttractDemoLoader::Slot2(float value)
{
    uint8_t *owner = *reinterpret_cast<uint8_t **>(0x00EC3834);
    if (owner && *reinterpret_cast<void **>(owner + 4)) {
        void *object = *reinterpret_cast<void **>(owner + 4);
        void **vtable = *reinterpret_cast<void ***>(object);
        reinterpret_cast<void (*)(void *, float)>(vtable[3])(object, 1.0f);
    }
    int index = field_1C;
    // Table of {function, this-offset} pairs at 0x00EB5B98.
    using Fn = bool (*)(void *, float);
    Fn fn = reinterpret_cast<Fn>(
        *reinterpret_cast<void **>(0x00EB5B98 + index * 8));
    uintptr_t self = reinterpret_cast<uintptr_t>(this) +
                     *reinterpret_cast<uint32_t *>(0x00EB5B9C + index * 8);
    bool changed = fn(reinterpret_cast<void *>(self), value);
    if (changed && field_1C < 7)
        ++field_1C;
}
// --- clGameDemoTaskManager -------------------------------------------------
// @lift 0060B560
// @this edi
// @class clGameDemoTaskManager
// @branches 2
// @indirect 0
// @extra 0x1C
const char *clGameDemoTaskManager::Name()
{
    if (nameSize_2C == 0)
        assign(nameBuffer_1C, reinterpret_cast<const char *>(0x009BAE00));
    return nameCapacity_30 < 0x10
               ? nameBuffer_1C
               : *reinterpret_cast<const char **>(nameBuffer_1C);
}
// @lift 0060B620
// @this esi
// @branches 1
// @indirect 1
void clGameDemoTaskManager::Release(int freeFlag)
{
    // Scalar deleting destructor (slot 0); own vtable 0x009BAE60.
    this->~clGameDemoTaskManager();
    if (freeFlag & 1) {
        --g_crtBlockCount;
        FreeGuestBlock(this);
    }
}
// @lift 0060B650
// @this esi
// @class clGameDemoTaskManager
// @branches 12
// @indirect 3
clGameDemoTaskManager::~clGameDemoTaskManager()
{
    // Own vtable 0x009BAE60 then xelib::clTaskBase 0x00A101D0 (implicit).
    bool constructed = ConstructDemoTaskC02(this);
    if (constructed && *reinterpret_cast<void **>(0x00EC2A34))
        SoundObjectSetState(*reinterpret_cast<void **>(0x00EC2A34), 0);
    if (field_48) {
        static_cast<ReleasableDestroy *>(field_48)->destroy(1);
        field_48 = nullptr;
    }
    if (field_4C) {
        static_cast<ReleasableDestroy *>(field_4C)->destroy(1);
        field_4C = nullptr;
    }
    if (*reinterpret_cast<void **>(0x00EAF49C))
        InitRaceMode(*reinterpret_cast<void **>(0x00EAF49C));
    if (*reinterpret_cast<void **>(0x00EAEE68)) {
        uint8_t *object = *reinterpret_cast<uint8_t **>(0x00EAEE68);
        object = *reinterpret_cast<uint8_t **>(object);
        uint8_t *sub = *reinterpret_cast<uint8_t **>(object + 0xC28);
        void **slot = *reinterpret_cast<void ***>(sub + 0x78);
        CrtRelease(*slot);
        int32_t count = *reinterpret_cast<int32_t *>(sub + 0x7C);
        for (int32_t i = 0; i < 0x58; i += 4)
            *reinterpret_cast<int32_t *>(i + count) = 0;
    }
    if (nameCapacity_30 >= 0x10) {
        void *heap = *reinterpret_cast<void **>(nameBuffer_1C);
        --g_crtBlockCount;
        FreeGuestBlock(heap);
    }
    UnlinkTask(g_pTaskManager, this, taskType_04, next_0C, prev_10);
    nameCapacity_30 = 0xF;
    nameSize_2C = 0;
    nameBuffer_1C[0] = 0;
}
// @lift 0060B790
// @this esi
// @class clGameDemoTaskManager
// @branches 4
// @indirect 1
void clGameDemoTaskManager::Slot2(float value)
{
    uint8_t *owner = *reinterpret_cast<uint8_t **>(0x00EC29CC);
    if (owner && *reinterpret_cast<int32_t *>(owner) == 8) {
        int index = field_38;
        using Fn = bool (*)(void *, float);
        Fn fn = reinterpret_cast<Fn>(
            *reinterpret_cast<void **>(0x00A91B6C + index * 4));
        if (fn(this, value) && field_38 < 3)
            ++field_38;
    }
}
// --- clGameDemoCarLoader ---------------------------------------------------
// @lift 0060C470
// @this esi
// @branches 1
// @indirect 1
void clGameDemoCarLoader::Release(int freeFlag)
{
    // Scalar deleting destructor (slot 0); own vtable 0x009BAE80.
    this->~clGameDemoCarLoader();
    if (freeFlag & 1) {
        --g_crtBlockCount;
        FreeGuestBlock(this);
    }
}
// @lift 0060C660
// @this eax
// @class clGameDemoCarLoader
// @branches 2
// @indirect 1
// @extra 0x10
clGameDemoCarLoader::~clGameDemoCarLoader()
{
    // Releases the 0x11 sub-objects at +0x10; `this` arrives in EAX.
    for (int i = 0; i < 0x11; ++i) {
        void *object = subObjects[i];
        if (object) {
            static_cast<ReleasableDestroy *>(object)->destroy(1);
            subObjects[i] = nullptr;
        }
    }
}
}
