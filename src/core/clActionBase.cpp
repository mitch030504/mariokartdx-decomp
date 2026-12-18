// clActionBase.cpp - see include/mkdx/core/clActionBase.h.
#include "mkdx/core/clActionBase.h"
namespace mkdx {
// 0x00628160 - constructor (this in ECX).
// @lift 00628160
// @this ecx
// @class clActionBase
// @branches 0
// @indirect 0
// @extra 0x00 (the vtable store is `[ecx] = ...`, with no explicit +0 offset)
clActionBase::clActionBase()
{
    vtable = (void *)0x009BCB94;
}
clActionBase::~clActionBase() = default;
// 0x00628130 - MSVC scalar deleting destructor (vtable slot 0).
// @lift 00628130
// @this esi   (esi = ecx at entry)
// @class clActionBase
// @branches 1
// @indirect 1
void *clActionBase::Release(bool deleteThis)
{
    this->~clActionBase();
    if (deleteThis & 1) {
        --g_liveBlockCount;                 // 0x00EAF02C
        g_free(this);                       // [0x00943480]
    }
    return this;
}
// 0x00628BC0 - second vtable install (this in EAX), same vtable.
// @lift 00628BC0
// @this eax
// @class clActionBase
// @branches 0
// @indirect 0
// @extra 0x00 (the vtable store is `[eax] = ...`, with no explicit +0 offset)
void clActionBase::SetVtable(clActionBase *self)
{
    self->vtable = (void *)0x009BCB94;
}
}
