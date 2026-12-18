// ---------------------------------------------------------------------------
// clDrawTask.cpp - destructor body and deleting destructor of clDrawTask.
// ---------------------------------------------------------------------------
#include "mkdx/render/clDrawTask.h"
namespace xelib {
using mkdx::g_liveBlockCount;
using mkdx::g_free;
// 0x005E5CB0 - unlink-and-free for the registry nodes owned at +0x38..+0x40
// (docs/plans/re/symbols-structures.md lists it as registry_node_unlink_free).
void FreeRegistryNode(void *node);            // 0x005E5CB0
// 0x006C1BE0 - destructor body. Releases the three owned nodes, the
// refcounted block at +0x2C, then runs the inlined clTaskBase destructor
// (unlink from g_taskManager->listsA[type]).
// Original ABI: this in EDI.
// @lift 006C1BE0
// @this edi
// @class clDrawTask
// @branches 10
// @indirect 1   (free through the [0x943480] slot)
// @delegatedGlobals 0x943480,0xEC3740
clDrawTask::~clDrawTask()
{
    if (object38 != nullptr) {
        FreeRegistryNode(object38);           // 0x005E5CB0
        object38 = nullptr;                   // +0x38
    }
    if (object3C != nullptr) {
        FreeRegistryNode(object3C);
        object3C = nullptr;                   // +0x3C
    }
    if (object40 != nullptr) {
        FreeRegistryNode(object40);
        object40 = nullptr;                   // +0x40
    }
    if (refObject2C != nullptr) {              // +0x2C
        --refObject2C[1];
        if (refObject2C[0] == 0 && refObject2C[1] == 0) {
            --g_liveBlockCount;
            g_free(refObject2C);
        }
        refObject2C = nullptr;
    }

    // Inlined xelib::clTaskBase::~clTaskBase: unlink the node.
    clTaskManagerEntry &entry = g_taskManager->listsA[taskType];
    if (entry.head == this)
        entry.head = taskNext;                // +0x10
    if (entry.tail == this)
        entry.tail = taskPrev;                // +0x0C
    if (taskPrev != nullptr)
        taskPrev->taskNext = taskNext;
    if (taskNext != nullptr)
        taskNext->taskPrev = taskPrev;
}
// 0x006C1F30 - MSVC scalar deleting destructor (vtable slot 0).
// Original ABI: this in ECX, delete flag on the stack; returns this.
// @lift 006C1F30
// @this edi   (edi = ecx at entry)
// @class clDrawTask
// @branches 1
// @indirect 1
void *clDrawTask::Release(bool deleteThis)
{
    this->~clDrawTask();                     // 0x006C1BE0
    if (deleteThis & 1) {
        g_liveBlockCount -= 1;
        g_free(this);                        // [0x00943480]
    }
    return this;
}
}
