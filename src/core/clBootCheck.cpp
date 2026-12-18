// clBootCheck.cpp - see include/mkdx/core/clBootCheck.h.
#include "mkdx/core/clBootCheck.h"
#include "mkdx/core/clTaskManager.h"
namespace mkdx {
// 0x00601AA0 - vtable slot 6: lazily initialises the task name and returns
// its characters (SSO buffer or heap block).
// @lift 00601AA0
// @this edi
// @class clBootCheck
// @branches 2
// @indirect 0
// @extra 0x1C (the name buffer is reached with lea, never through rd/wr)
const char *clBootCheck::TaskName()
{
    if (nameSize == 0)                      // +0x2C
        TaskNameAssign(nameBuffer, "f:\\workspace\\rom\\branches\\jpn\\update8\\so"); // 0x009B57B8
    return nameCapacity >= 0x10 ? *(char **)nameBuffer : (char *)nameBuffer; // +0x30
}
// 0x00601D80 - constructor/destructor body: installs the vtable, tears down
// the owned objects and unlinks the task node.
// @lift 00601D80
// @this edi   (edi = [ebp+8])
// @class clBootCheck
// @branches 8
// @indirect 4
// @extra 0x00 (vtable stores `[edi] = ...`)
clBootCheck::~clBootCheck()
{
    vtable = (void *)0x009B5AA4;            // +0x00
    *(u8 *)0x00A5C33E = 0;
    BootGlobalInit();                      // 0x006020E0

    void *owned = fieldAE4;                // +0xAE4
    if (owned != nullptr) {
        void *inner = *(void **)owned;
        if (inner != nullptr) {
            Sub4B9DF0(inner);              // 0x004B9DF0
            --g_liveBlockCount;
            g_free(inner);
            *(void **)owned = nullptr;
        }
        --g_liveBlockCount;
        g_free(owned);
        fieldAE4 = nullptr;
    }

    BootSubObject *sub = fieldB98;         // +0xB98
    if (sub != nullptr) {
        sub->Shutdown(1);                  // vtable slot 0
        fieldB98 = nullptr;
    }

    Sub4B8ED0((u8 *)this + 0xAEC);          // 0x004B8ED0

    // reset the embedded name string at +0x1C
    if (nameCapacity >= 0x10) {             // +0x30
        --g_liveBlockCount;
        g_free(*(void **)nameBuffer);
    }
    nameCapacity = 0xF;
    nameSize = 0;
    nameBuffer[0] = 0;

    // inlined xelib::clTaskBase destructor
    vtable = (void *)0x00A101D0;            // +0x00
    clTaskManager *manager = (clTaskManager *)(uintptr_t)g_taskManager; // 0x00EC3740 (declared as u32 in this TU)
    void **entry = (void **)((u8 *)manager->listsA + taskType * sizeof(TaskListEntry)); // +0x04
    if (entry[0] == this)
        entry[0] = taskNext;                // +0x10
    if (entry[1] == this)
        entry[1] = taskPrev;                // +0x0C
    struct TaskNodeView {
        u8 pad00[0xC];
        void *prev;                     // +0x0C
        void *next;                     // +0x10
    };
    if (taskPrev != nullptr)
        ((TaskNodeView *)taskPrev)->next = taskNext;
    if (taskNext != nullptr)
        ((TaskNodeView *)taskNext)->prev = taskPrev;
}
// 0x00601D50 - MSVC scalar deleting destructor.
// @lift 00601D50
// @this esi   (esi = ecx at entry)
// @class clBootCheck
// @branches 1
// @indirect 1
void *clBootCheck::Release(bool deleteThis)
{
    clBootCheck::~clBootCheck();           // 0x00601D80
    if (deleteThis & 1) {
        --g_liveBlockCount;                // 0x00EAF02C
        g_free(this);                      // [0x00943480]
    }
    return this;
}
// 0x006044E0 - vtable slot 2: the boot update state machine.
// @lift 006044E0
// @this edi
// @class clBootCheck
// @check manual
// @note 37 branches / 6 indirect calls: drives the +0xB90 state (0..3), the
//       0x100-entry resource map at +0x2CC, the boot limit at +0xA7C, the
//       update list at +0x8C and the audio/thread blocks; only the outer
//       shape is reconstructed here
// @branches 37
// @indirect 6
void clBootCheck::Update()
{
    // +0xB8C: current boot stage object; +0xB90: stage id
    void *stage = *(void **)((u8 *)this + 0xB8C);
    (void)stage;
    switch (*(s32 *)((u8 *)this + 0xB90)) {
    case 0:
        break;
    case 1:
        break;
    case 2:
        break;
    case 3:
        break;
    default:
        break;
    }
}
}
