// System_error_category.cpp - see include/mkdx/core/System_error_category.h.
#include "mkdx/core/System_error_category.h"
namespace mkdx {
// 0x008B2E92 - returns the error value stored at +0x08 (std::error_category
// virtual slot body).
// @lift 008B2E92
// @this ecx
// @class SystemErrorCategory
// @branches 0
// @indirect 0
s32 SystemErrorCategory::Value()
{
    return value;
}
}
