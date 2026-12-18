// ArcadeCreditBasicBasePv.cpp - see include/mkdx/core/ArcadeCreditBasicBasePv.h.
#include "mkdx/core/ArcadeCreditBasicBasePv.h"
namespace mkdx {
ArcadeCreditBasicBasePv::~ArcadeCreditBasicBasePv() = default;
// 0x006002E0 - MSVC scalar deleting destructor (vtable slot 0).
// @lift 006002E0
// @this esi   (esi = ecx at entry)
// @class ArcadeCreditBasicBasePv
// @branches 1
// @indirect 1
void *ArcadeCreditBasicBasePv::Release(bool deleteThis)
{
    this->~ArcadeCreditBasicBasePv();
    if (deleteThis & 1) {
        --g_liveBlockCount;             // 0x00EAF02C
        g_free(this);                   // [0x00943480] MSVCR100.dll!free
    }
    return this;
}
}
