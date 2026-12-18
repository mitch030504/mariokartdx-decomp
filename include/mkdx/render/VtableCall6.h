// ---------------------------------------------------------------------------
// VtableCall6.h - generic guest vtable call helpers (continuation pass
// cont-backend6-res).
//
// Every call site in this pass shows the same shape: the callee is looked up
// in the vtable of a guest object and the object itself is pushed back as the
// first argument. The slot is always given as a byte offset.
// ---------------------------------------------------------------------------
#pragma once

#include "Common.h"

template <typename... Args>
static void VCall(GuestPtr object, u32 slot, Args... args)
{
    void **vtable = *reinterpret_cast<void ***>(AsPointer(object));
    typedef void (*Fn)(GuestPtr, Args...);
    reinterpret_cast<Fn>(vtable[slot / 4])(object, args...);
}

template <typename... Args>
static GuestPtr VCallRet(GuestPtr object, u32 slot, Args... args)
{
    void **vtable = *reinterpret_cast<void ***>(AsPointer(object));
    typedef GuestPtr (*Fn)(GuestPtr, Args...);
    return reinterpret_cast<Fn>(vtable[slot / 4])(object, args...);
}
