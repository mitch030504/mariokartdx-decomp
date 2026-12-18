// ---------------------------------------------------------------------------
// logic_error.cpp - group logic_error (2 functions: 008B2BA9, 008B2CC0)
// ---------------------------------------------------------------------------
#include "logic_error.h"
namespace mkdx {
    namespace stlx {
void exceptionCtor(exception *self, const char *message); // 0x008C68B0
void exceptionDtor(exception *self);                      // 0x008C6908
void guestOperatorDelete(void *p);                         // 0x00830D00
// 0x008B2BA9 - logic_error constructor. ABI: this in ECX, message on the
// stack (ret 4); runs the exception base ctor and installs vtable 0x00944630.
// @lift 008B2BA9
// @this ecx
// @class logic_error
// @branches 0
// @indirect 0
logic_error::logic_error(const char *text)
{
    exceptionCtor(this, text);          // 0x008C68B0
    *(void **)this = (void *)0x00944630;    // vtable
}
// 0x008B2CC0 - scalar deleting destructor. ABI: this in ECX, flag on the
// stack (ret 4).
// @lift 008B2CC0
// @this ecx
// @class logic_error
// @branches 1
// @indirect 0
void *LogicErrorScalarDelete(logic_error *self, int flags)
{
    exceptionDtor(self);                   // 0x008C6908
    if ((flags & 1) != 0)
        guestOperatorDelete(self);         // 0x00830D00
    return self;
}
    }
}
