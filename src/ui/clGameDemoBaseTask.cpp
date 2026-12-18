// ---------------------------------------------------------------------------
// clGameDemoBaseTask.cpp - base class of the demo tasks.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clGameDemoBaseTask.h"
namespace mkdx {
struct ReleasableDestroy {
    virtual void destroy(int freeFlag) = 0;
};
// 0x00833670: xelib string assignment; the string is passed in ESI.
void assign(void *string, const char *text);
// 0x005E5CB0: generic registered-object release.
void ReleaseRegisteredObject(void *object);
// 0x00613590 / 0x00613600 / 0x00613640: demo handler hooks.
void ReleaseHandlerA(void *handler);
void RunC16HandlerA();
void RunC16HandlerB();
// Task-list unlink shared with the other xelib task destructors.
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
// @lift 00613680
// @this edi
// @class clGameDemoBaseTask
// @branches 2
// @indirect 0
// @extra 0x1C
const char *clGameDemoBaseTask::Name()
{
    if (size_2C == 0)
        assign(nameBuffer_1C, reinterpret_cast<const char *>(0x009BB568));
    return capacity_30 < 0x10
               ? nameBuffer_1C
               : *reinterpret_cast<const char **>(nameBuffer_1C);
}
// @lift 006138F0
// @this esi
// @branches 1
// @indirect 1
void clGameDemoBaseTask::Release(int freeFlag)
{
    // Scalar deleting destructor (slot 0); own vtable 0x009BB5CC.
    this->~clGameDemoBaseTask();
    if (freeFlag & 1) {
        --g_crtBlockCount;
        FreeGuestBlock(this);
    }
}
// @lift 00613920
// @this edi
// @class clGameDemoBaseTask
// @branches 14
// @indirect 4
clGameDemoBaseTask::~clGameDemoBaseTask()
{
    // Own vtable 0x009BB5CC, then xelib::clTaskBase 0x00A101D0 (implicit).
    if (field_44) {
        static_cast<ReleasableDestroy *>(field_44)->destroy(1);
        field_44 = nullptr;
    }
    if (field_48) {
        static_cast<ReleasableDestroy *>(field_48)->destroy(1);
        field_48 = nullptr;
    }
    if (field_4C) {
        static_cast<ReleasableDestroy *>(field_4C)->destroy(1);
        field_4C = nullptr;
    }
    if (field_58) {
        ReleaseRegisteredObject(field_58);
        field_58 = nullptr;
    }
    if (field_5C) {
        ReleaseRegisteredObject(field_5C);
        field_5C = nullptr;
    }
    if (field_60) {
        ReleaseRegisteredObject(field_60);
        field_60 = nullptr;
    }
    if (field_64) {
        ReleaseRegisteredObject(field_64);
        field_64 = nullptr;
    }
    if (field_68) {
        ReleaseRegisteredObject(field_68);
        field_68 = nullptr;
    }
    if (field_6C) {
        ReleaseRegisteredObject(field_6C);
        field_6C = nullptr;
    }
    if (capacity_30 >= 0x10) {
        void *heap = *reinterpret_cast<void **>(nameBuffer_1C);
        --g_crtBlockCount;
        FreeGuestBlock(heap);
    }
    capacity_30 = 0xF;
    size_2C = 0;
    nameBuffer_1C[0] = 0;
    UnlinkTask(g_pTaskManager, this, taskType_04, next_0C, prev_10);
}
// @lift 00613A70
// @this edi
// @class clGameDemoBaseTask
// @branches 2
// @indirect 0
void clGameDemoBaseTask::Slot7(uint32_t a, uint32_t b)
{
    field_50 = reinterpret_cast<void *>(a);
    if (a)
        UpdateA();
    field_54 = reinterpret_cast<void *>(b);
    if (b)
        UpdateB();
    field_38 = 0;
}
// @lift 00613DA0
// @this edi
// @class clGameDemoBaseTask
// @branches 4
// @indirect 0
void clGameDemoBaseTask::UpdateA()
{
    uint8_t *node = static_cast<uint8_t *>(AllocGuestBlock(0x1C));
    if (!node) {
        field_68 = nullptr;
        return;
    }
    uint8_t *owner = *reinterpret_cast<uint8_t **>(0x00EAF4B4);
    *reinterpret_cast<int32_t *>(node) = 0x1E;
    *reinterpret_cast<int32_t *>(node + 4) = 0;
    *reinterpret_cast<int32_t *>(node + 8) = 0;
    *reinterpret_cast<int32_t *>(node + 0xC) = 0;
    *reinterpret_cast<void **>(node + 0x10) = this;
    *reinterpret_cast<void **>(node + 0x14) =
        reinterpret_cast<void *>(0x00613EB0);
    *reinterpret_cast<int32_t *>(node + 0x18) = 0;
    if (owner) {
        owner = *reinterpret_cast<uint8_t **>(owner + 4);
        if (*reinterpret_cast<void **>(owner + 0xF00) == nullptr)
            *reinterpret_cast<void **>(owner + 0xF00) = node;
        uint8_t *tail = *reinterpret_cast<uint8_t **>(owner + 0xF04);
        if (tail) {
            *reinterpret_cast<void **>(tail + 0x0C) = node;
            *reinterpret_cast<void **>(node + 8) =
                *reinterpret_cast<void **>(owner + 0xF04);
        }
        *reinterpret_cast<void **>(owner + 0xF04) = node;
    }
    field_68 = node;
}
// @lift 00613E10
// @this edi
// @class clGameDemoBaseTask
// @branches 4
// @indirect 0
void clGameDemoBaseTask::UpdateB()
{
    uint8_t *node = static_cast<uint8_t *>(AllocGuestBlock(0x1C));
    if (!node) {
        field_6C = nullptr;
        return;
    }
    uint8_t *owner = *reinterpret_cast<uint8_t **>(0x00EAF4B4);
    *reinterpret_cast<int32_t *>(node) = 2;
    *reinterpret_cast<int32_t *>(node + 4) = 0;
    *reinterpret_cast<int32_t *>(node + 8) = 0;
    *reinterpret_cast<int32_t *>(node + 0xC) = 0;
    *reinterpret_cast<void **>(node + 0x10) = this;
    *reinterpret_cast<void **>(node + 0x14) =
        reinterpret_cast<void *>(0x00613ED0);
    *reinterpret_cast<int32_t *>(node + 0x18) = 0;
    if (owner) {
        owner = *reinterpret_cast<uint8_t **>(owner + 4);
        if (*reinterpret_cast<void **>(owner + 0x100) == nullptr)
            *reinterpret_cast<void **>(owner + 0x100) = node;
        uint8_t *tail = *reinterpret_cast<uint8_t **>(owner + 0x104);
        if (tail) {
            *reinterpret_cast<void **>(tail + 0x0C) = node;
            *reinterpret_cast<void **>(node + 8) =
                *reinterpret_cast<void **>(owner + 0x104);
        }
        *reinterpret_cast<void **>(owner + 0x104) = node;
    }
    field_6C = node;
}
// @lift 00613E80
// @this ecx
// @class clGameDemoBaseTask
// @branches 1
// @indirect 0
void clGameDemoBaseTask::ReleaseHandler()
{
    if (field_48)
        ReleaseHandlerA(field_48);
}
// @lift 00613E90
// @this ecx
// @class clGameDemoBaseTask
// @branches 1
// @indirect 0
void clGameDemoBaseTask::RunHandlerA()
{
    if (field_48) {
        RunC16HandlerA();     // tail call in the guest
        return;
    }
}
// @lift 00613EA0
// @this ecx
// @class clGameDemoBaseTask
// @branches 1
// @indirect 0
void clGameDemoBaseTask::RunHandlerB()
{
    if (field_48) {
        RunC16HandlerB();     // tail call in the guest
        return;
    }
}
// @lift 00613FF0
// @this ecx
// @class clGameDemoBaseTask
// @branches 0
// @indirect 0
void clGameDemoBaseTask::SetFlag18()
{
    field_18 = 1;
}
}
