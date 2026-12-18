#pragma once
// ---------------------------------------------------------------------------
// std_batch10.h - std shapes of the cont-msg9 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// Locale shapes (Dinkumware-style; class names LIKELY, the MSVC runtime is
// statically linked and no RTTI name was read for them).
// ---------------------------------------------------------------------------
struct LocaleImpl;
struct LocaleImplVtbl {
    void (*_Slot0)(LocaleImpl *self, int deleteFlag);     // +0x00 dtor-ish
};
struct LocaleImpl {
    LocaleImplVtbl *_Vtbl0;                              // +0x00
    std::uint32_t _Refs4;                                // +0x04
    char _Pad8[0x10 - 8];
    std::uint32_t _Catmask10;                            // +0x10 (& 0x3F)
    char _Pad14[4];
    char *_NamePtr18;                                    // +0x18 (SSO buffer at +0x1C)
};
struct Locale {
    LocaleImpl *_Ptr;                                    // +0x00
};
struct Lockit {
    int _Locktype;                                       // +0x00
};
// ---------------------------------------------------------------------------
// Functions.
// ---------------------------------------------------------------------------
// 0x004294D0 - constructs a locale from the global one (stores the global
// impl pointer and increments its refcount under the locale lock).
void locale_init_global(Locale *self);
// 0x008B307F - returns the global locale impl pointer (0x00AAA5A0).
LocaleImpl *get_global_locale();
// Helpers used above (roles from the Dinkumware locale implementation; the
// names are LIKELY where the symbol map had none).
void seh_prolog(int scopeSize, void *scopeTable);          // 0x008C6E5C
void lockit(Lockit *self, int type);                        // 0x008B2F71
void unlockit(Lockit *self);                                // 0x008B2F99
LocaleImpl *facet_decref(LocaleImpl *self);                 // 0x0042A080
void set_global_locale(LocaleImpl *impl);                   // 0x008B3085
void facet_incref(LocaleImpl *self);                        // 0x00429BC0
void thunk_setlocale(int category, const char *name);       // 0x008C6B52
void security_check_cookie_8C6EFB();                        // 0x008C6EFB
// 0x008B3B8E - global locale setter: result = old global locale; if the
// requested impl differs from the global one, release the global, install the
// requested impl (incref), then re-apply the locale name for the categories
// selected by its mask (all categories when the mask is 0x3F).
Locale *locale_global(Locale *result, Locale *requested);
    }
}
#pragma pack(pop)
