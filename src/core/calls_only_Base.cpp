// calls_only_Base.cpp - see include/mkdx/core/calls_only_Base.h.
#include "mkdx/core/calls_only_Base.h"
namespace mkdx {
// 0x005E7030 - walks the sentinel list at +0x04 and tears down, for each node,
// the two node sub-lists at +0x40 and +0x4C (the first through the helper
// 0x005E84F0, the second inline with the tracked free).
// @lift 005E7030
// @this ecx   (ecx = [ebp+8]: the owner is passed on the stack)
// @class callsOnlyBase
// @branches 6
// @indirect 2
void callsOnlyBase::ClearTaskLists()
{
    TaskNode *end = sentinel;                        // +0x04
    for (TaskNode *node = end->next; node != end; node = node->next) {
        NodeList *listA = node->list4C;              // +0x4C
        DestroyNodeList(listA->head, listA, flag2C); // 0x005E84F0

        NodeList *listB = node->list40;              // +0x40
        TaskNode *it = listB->head;
        int32_t live = g_liveBlockCount;             // 0x00EAF02C (hoisted)
        listB->head = (TaskNode *)listB;             // [ecx] = ecx
        listB->tail = (TaskNode *)listB;             // [ecx + 4] = ecx
        node->count44 = 0;                          // +0x44
        if (it != listB->head) {
            do {
                TaskNode *next = it->next;
                --live;
                g_free(it);                         // [0x00943480]
                it = next;
            } while (it != listB->head);
            g_liveBlockCount = live;
        }

        NodeList *listC = node->list4C;              // +0x4C
        it = listC->head;
        listC->head = (TaskNode *)listC;
        listC->tail = (TaskNode *)listC;
        node->count50 = 0;                          // +0x50
        if (it != listC->head) {
            do {
                TaskNode *next = it->next;
                --live;
                g_free(it);
                it = next;
            } while (it != listC->head);
            g_liveBlockCount = live;
        }
    }
}
}
