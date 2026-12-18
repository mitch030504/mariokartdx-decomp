// clCamActionBase.cpp - see include/mkdx/core/clCamActionBase.h.
#include "mkdx/core/clCamActionBase.h"
namespace mkdx {
// 0x0061C780 - always accepts; the two arguments are popped by `ret 8`.
// @lift 0061C780
// @this none
// @branches 0
// @indirect 0
bool clCamActionBase::Accept(int, int)
{
    return true;
}
clCamActionBase::~clCamActionBase() = default;
// 0x0061C970 - MSVC scalar deleting destructor (vtable slot 0).
// @lift 0061C970
// @this esi   (esi = ecx at entry)
// @class clCamActionBase
// @branches 1
// @indirect 1
void *clCamActionBase::Release(bool deleteThis)
{
    this->~clCamActionBase();
    if (deleteThis & 1) {
        --g_liveBlockCount;                 // 0x00EAF02C
        g_free(this);                       // [0x00943480]
    }
    return this;
}
}
