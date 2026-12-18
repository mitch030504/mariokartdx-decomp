// ---------------------------------------------------------------------------
// std_batch10.cpp - std slice of the cont-msg9 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include "mkdx/std/std_batch10.h"
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// Global locale setter.
//  - seh_prolog(8, 0x008F1D34) opens the SEH frame (scaffolding; the handler
//    and the state words [ebp-4]/[ebp-0x10] are not reproduced).
//  - the result locale is constructed from the global one by 0x4294D0.
//  - under the locale lock (lockit type 0 at [ebp-0x14]):
//      old = get_global_locale();
//      if (old != requested->_Ptr) {
//          if (old->_Decref() != 0) old->vslot0(1);   // last reference: destroy
//          set_global_locale(requested->_Ptr);
//          requested->_Ptr->_Incref();
//          mask = requested->_Ptr->_Catmask10 & 0x3F;
//          name = requested->_Ptr->_NamePtr18 ?: (char*)impl + 0x1C;
//          if (mask == 0x3F) setlocale(0, name);
//          else for (i = 0; i <= 5; ++i) if (mask & ((1 << i) >> 1))
//                   setlocale(i, name);
//      }
//  - unlock, cookie check, return the result buffer address (eax = [ebp+8]).
// The category loop counter reuses the second argument slot in the lift; it is
// written as a local loop variable here.
// @lift 008B3B8E
// @this none   (free function: result and requested locale on the stack)
// @branches 7
// @indirect 1
Locale *locale_global(Locale *result, Locale *requested)
{
    seh_prolog(8, reinterpret_cast<void *>(0x008F1D34));   // 0x008C6E5C
    locale_init_global(result);                            // 0x004294D0

    Lockit lock14;
    lockit(&lock14, 0);                                    // 0x008B2F71
    LocaleImpl *old = get_global_locale();                  // 0x008B307F
    if (old != requested->_Ptr) {
        if (facet_decref(old) != nullptr)                    // 0x0042A080
            old->_Vtbl0->_Slot0(old, 1);                     // call [vtable]
        LocaleImpl *next = requested->_Ptr;
        set_global_locale(next);                            // 0x008B3085
        facet_incref(next);                                 // 0x00429BC0
        std::uint32_t mask = next->_Catmask10 & 0x3F;        // +0x10
        const char *name = next->_NamePtr18
            ? next->_NamePtr18
            : reinterpret_cast<char *>(next) + 0x1C;        // +0x18 / +0x1C
        if (mask == 0x3F) {
            thunk_setlocale(0, name);                        // 0x008C6B52
        } else {
            for (int i = 0; i <= 5; ++i) {
                std::uint32_t bit = static_cast<std::uint32_t>(1) << i;
                bit >>= 1;                                  // sar 1
                if (mask & bit)
                    thunk_setlocale(i, name);                // 0x008C6B52
            }
        }
    }
    unlockit(&lock14);                                     // 0x008B2F99
    security_check_cookie_8C6EFB();                     // 0x008C6EFB (scaffolding)
    return result;
}
    }
}
