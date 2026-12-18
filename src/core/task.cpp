// task.cpp - see include/mkdx/core/task.h.
#include "mkdx/core/task.h"
namespace mkdx {
// 0x00749280 - the current state id: the live state object's id, or 0xC when
// the pending state equals the current one, else 0.
// @lift 00749280
// @this ecx
// @class Task
// @branches 3
// @indirect 0
s32 Task::StateId()
{
    if (state38 != nullptr)
        return state38->field0C;            // +0x38 -> +0x0C
    if (state44 != 0 && state44 == (u32)state3C)  // +0x44, +0x3C
        return 0xC;
    return 0;
}
// 0x0078BEC0 - starts the sub-object at +0x94 exactly once: the first call
// flips the guard byte and, unless the Start() returns 1, issues Stop(id, 1).
// @lift 0078BEC0
// @this eax
// @class Task
// @branches 3
// @indirect 2
// @extra 0x94 (the sub-object is addressed with lea, never through rd/wr)
void Task::StartSubObjectOnce()
{
    if (!flagB0 || flagE4)                 // +0xB0, +0xE4
        return;
    flagE4 = 1;
    if (start18(&subobject94, kTaskSubObjectId) != 1)
        subobject94.Stop(kTaskSubObjectId, 1);
}
}
