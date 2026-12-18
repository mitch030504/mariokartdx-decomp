// ---------------------------------------------------------------------------
// System_error_category.h - std::_System_error_category accessor.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"

namespace mkdx {

class SystemErrorCategory {
public:
    s32 Value();                        // 0x008B2E92

    u8 pad00[8];                        // +0x00
    s32 value;                          // +0x08
};

} // namespace mkdx
