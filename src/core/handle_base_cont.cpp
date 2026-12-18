// handle_base_cont.cpp - continuation of the `HandleBase` group: the two
// vtable initialisers.
#include "mkdx/core/HandleBase.h"
namespace mkdx {
// 0x008A5520 - installs the HandleBase vtable 0x00A16914.
// @lift 008A5520
// @this ecx
// @class HandleBase
// @branches 0
// @indirect 0
// @extra 0x00 (the vtable store is `[ecx] = ...`, with no explicit +0 offset)
void HandleBase::InitVtableA()
{
    vtable = (void *)0x00A16914;
}
// 0x008A7130 - installs the HandleBase variant vtable 0x00A169A0.
// @lift 008A7130
// @this ecx
// @class HandleBase
// @branches 0
// @indirect 0
// @extra 0x00 (the vtable store is `[ecx] = ...`, with no explicit +0 offset)
void HandleBase::InitVtableB()
{
    vtable = (void *)0x00A169A0;
}
}
