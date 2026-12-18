// ---------------------------------------------------------------------------
// clGameInputBase.cpp - base input source
// ---------------------------------------------------------------------------
#include "mkdx/game/input/clGameInputBase.h"
namespace mkdx {
// 0x00855D70 - constant-zero float result (fldz; ret).
// Role: a vtable stub of the base class. Which slot it occupies is not
// established; the body returns 0.0f unconditionally.
// @lift 00855D70
// @this none
// @class clGameInputBase
// @branches 0
// @indirect 0
float clGameInputBase::ZeroValue()
{
    return 0.0f;
}
}
