// ---------------------------------------------------------------------------
// clSlotCoin.cpp - see clSlotCoin.h.
// ---------------------------------------------------------------------------
#include "mkdx/card/clSlotCoin.h"
// 0x007D1460 - vtable slot 6: lazily assign the default name and return the
// string data (heap block when the capacity left SSO, buffer otherwise).
// @lift 007D1460
// @this edi
// @class clSlotCoin
// @branches 2
// @indirect 0
// @extra 0x1C (the buffer address is taken with lea, not read as a field)
const char *clSlotCoin::GetString()
{
    if (str_size == 0)
        AssignString(str_buffer, "f:\\workspace\\rom"); // 0x00A04BE0, string in ESI
    if (str_capacity >= 0x10)
        return *reinterpret_cast<const char **>(str_buffer);
    return reinterpret_cast<const char *>(str_buffer);
}
// 0x007D16C0 - MSVC scalar deleting destructor.
// @lift 007D16C0
// @this edi
// @class clSlotCoin
// @branches 1
// @indirect 1
void *clSlotCoin::Release(bool deleteThis)
{
    this->~clSlotCoin();              // 0x007D16F0
    if (deleteThis & 1) {
        --g_liveBlockCount;
        g_free(this);
    }
    return this;
}
// 0x007D16F0 - destructor body: free the two owned pointers and the string
// heap block, then unlink this task from the global task list.
// @lift 007D16F0
// @this edi
// @class clSlotCoin
// @branches 7
// @indirect 1
// @extra 0x00 (the vtable store is `[edi] = ...`, no explicit +0 offset)
clSlotCoin::~clSlotCoin()
{
    vtable = 0x00A04C34;

    if (ptr_3c != 0) {
        FreeTaskNode(reinterpret_cast<void *>(ptr_3c));  // 0x005E5CB0
        ptr_3c = 0;
    }
    if (ptr_38 != 0) {
        FreeTaskNode(reinterpret_cast<void *>(ptr_38));  // 0x005E5CB0
        ptr_38 = 0;
    }
    if (str_capacity >= 0x10) {
        --g_liveBlockCount;
        g_free(str_buffer);
    }
    str_capacity = 0xF;
    str_size = 0;
    str_buffer[0] = 0;

    // Inlined xelib::clTaskBase destructor: unlink from g_taskManager lists.
    vtable = 0x00A101D0;
    TaskListEntry &entry = g_taskManager->lists[task_type];
    if (entry.head == this)
        entry.head = reinterpret_cast<clTaskBase *>(task_next);
    if (entry.tail == this)
        entry.tail = reinterpret_cast<clTaskBase *>(task_prev);
    if (task_prev != 0)
        reinterpret_cast<clTaskBase *>(task_prev)->task_next = task_next;
    if (task_next != 0)
        reinterpret_cast<clTaskBase *>(task_next)->task_prev = task_prev;
}
