// ---------------------------------------------------------------------------
// Ref_count_base.h - std::_Ref_count_base style control block.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"

namespace mkdx {

class RefCountBase {
public:
    virtual void *Release(bool deleteThis);   // 0x007F1730 (vtable slot 0)
    virtual ~RefCountBase();

    void *vtable;                       // +0x00
};

} // namespace mkdx
