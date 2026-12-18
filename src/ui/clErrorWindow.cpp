// ---------------------------------------------------------------------------
// clErrorWindow.cpp - error banner task (RTTI clErrorWindow).
// ---------------------------------------------------------------------------
#include "mkdx/ui/clErrorWindow.h"
namespace mkdx {
// 0x00833670: xelib string assignment; the string is passed in ESI.
void assign(void *string, const char *text);
// 0x005E5CB0: releases the sub-object at +0x50.
void ReleaseErrorWindowSubObject(void *subObject);
// @lift 006093A0
// @this edi
// @class clErrorWindow
// @branches 2
// @indirect 0
// @extra 0x1C
const char *clErrorWindow::Name()
{
    // Lazy default: the build-machine source path, not a class name.
    if (nameSize_2C == 0)
        assign(nameBuffer_1C, reinterpret_cast<const char *>(0x009BACE0));
    // std::string c_str(): SSO buffer while capacity < 0x10, else the heap ptr.
    return nameCapacity_30 < 0x10
               ? nameBuffer_1C
               : *reinterpret_cast<const char **>(nameBuffer_1C);
}
// @lift 00609450
// @this edi
// @class clErrorWindow
// @branches 1
// @indirect 1
void clErrorWindow::Release(int freeFlag)
{
    // Scalar deleting destructor (slot 0).
    this->~clErrorWindow();
    if (freeFlag & 1) {
        --g_crtBlockCount;
        FreeGuestBlock(this);
    }
}
// @lift 00609480
// @this edi
// @class clErrorWindow
// @branches 6
// @indirect 1
clErrorWindow::~clErrorWindow()
{
    // The vtable is restored to xelib::clTaskBase 0x00A101D0 (implicit here).
    if (subObject_50) {
        ReleaseErrorWindowSubObject(subObject_50);
        subObject_50 = nullptr;
    }
    if (nameCapacity_30 >= 0x10) {
        void *heap = *reinterpret_cast<void **>(nameBuffer_1C);
        --g_crtBlockCount;
        FreeGuestBlock(heap);
    }
    nameCapacity_30 = 0xF;
    nameSize_2C = 0;
    nameBuffer_1C[0] = 0;
    // Unlink from g_pTaskManager->listsA[taskType] (pairs of {first, last}).
    clErrorWindow **entry = reinterpret_cast<clErrorWindow **>(
        static_cast<uint8_t *>(g_pTaskManager) + 8) + taskType_04 * 3;
    // NOTE: the pair order (first/last) is not established; the lift assigns
    // entry[0] = prev_10 and entry[1] = next_0C.
    if (entry[0] == this)
        entry[0] = prev_10;
    if (entry[1] == this)
        entry[1] = next_0C;
    if (next_0C)
        next_0C->prev_10 = prev_10;
    if (prev_10)
        prev_10->next_0C = next_0C;
}
}
