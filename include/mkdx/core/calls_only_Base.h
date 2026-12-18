// ---------------------------------------------------------------------------
// calls_only_Base.h - task-list owner that only forwards calls.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"

namespace mkdx {

class TaskNode;
class NodeList;

class callsOnlyBase {
public:
    void ClearTaskLists();              // 0x005E7030 (this on the stack)

    u8 pad00[4];                        // +0x00
    TaskNode *sentinel;                 // +0x04  list sentinel
    u8 pad08[0x24];
    u8 flag2C;                          // +0x2C
};

// Intrusive doubly linked list head (head->next == head when empty).
class NodeList {
public:
    TaskNode *head;                     // +0x00
    TaskNode *tail;                     // +0x04
};

class TaskNode {
public:
    TaskNode *next;                     // +0x00
    u8 pad04[0x3C];
    NodeList *list40;                   // +0x40
    u32 count44;                        // +0x44
    u8 pad48[4];
    NodeList *list4C;                   // +0x4C
    u32 count50;                        // +0x50
};

void DestroyNodeList(TaskNode *first, NodeList *list, u8 flag); // 0x005E84F0

} // namespace mkdx
