// Ref_count_base.cpp - see include/mkdx/core/Ref_count_base.h.
#include "mkdx/core/Ref_count_base.h"
namespace mkdx {
RefCountBase::~RefCountBase() = default;
// 0x007F1730 - MSVC scalar deleting destructor (vtable slot 0).
// @lift 007F1730
// @this esi   (esi = ecx at entry)
// @class RefCountBase
// @branches 1
// @indirect 1
void *RefCountBase::Release(bool deleteThis)
{
    this->~RefCountBase();
    if (deleteThis & 1) {
        --g_liveBlockCount;             // 0x00EAF02C
        g_free(this);                   // [0x00943480]
    }
    return this;
}
}
