// ---------------------------------------------------------------------------
// std_locale_globals.cpp - the process-wide locale pointer (B04-std).
// ---------------------------------------------------------------------------
#include "std_locale_globals.h"
#include "std_locimp.h"
namespace mkdx {
    namespace stdx {
// Store the global locale pointer, registering the atexit hook once.
// @lift 008B3085
// @this n/a   (free function; the value is a stack argument)
// @branches 1
// @indirect 0
void set_global_locale(void *value)
{
    if (!g_globalLocaleInit_AAA5C5) {           // 0x00AAA5C5
        g_globalLocaleInit_AAA5C5 = 1;
        crt_atexit(reinterpret_cast<void *>(&locale_atexit));  // 0x008B5C99, callback 0x008B3053
    }
    g_globalLocale_AAA5A0 = value;              // 0x00AAA5A0
}
// Drop one reference to the global locale object and run its deleting
// destructor when it was the last one.
// @lift 008B3032
// @this n/a   (free function; the slot is a stack argument)
// @branches 2
// @indirect 1
void delete_global_locale(void **slot)
{
    void *object = *slot;
    if (!object)
        return;
    void *released = locimp_decref(object);      // 0x0042A080
    if (!released)
        return;
    void **vtable = *static_cast<void ***>(released);
    reinterpret_cast<void (*)(void *, int)>(vtable[0])(released, 1);
}
    }
}
