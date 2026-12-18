// ---------------------------------------------------------------------------
// msg_locale_facets.cpp - one template, 26 instantiations: the locale facet
// accessor of the B04-std msg slice (MK_AGP3_FINAL.exe v1.18.16).
//
// Shape (verified identical across all 26 by normalized lift diff):
//   lock; cached = <per-facet cache>;
//   id = locale::id::operator unsigned int(<per-facet id>);
//   facet = locale::_Getfacet(loc, id);
//   if (!facet) facet = cached ? cached : <create through _Getcat>;
//   cache = facet; facet->_Incref(); _Facet_Register(facet);
//   unlock; return facet;
// 
// The SEH prolog/epilog calls are the compiler frame, kept as calls so the
// call edges stay complete (the batch convention is not to reproduce the
// frame itself).
// ---------------------------------------------------------------------------
#include "msg_locale_facets.h"
namespace mkdx {
    namespace stdx {
// use_facet<num_get> (a): the _Getcat callee is 0x008B3E79.
// @lift 008B3F03
// @this ecx   (the stack _Lockit guard; no member offsets are reached through it)
// @class Lockit
// @branches 3
// @indirect 0
void *use_facet_num_get_a(const Locale *loc)
{
    alignas(4) char exception[0x20];
    Lockit lock;
    seh_prolog(0x14, &g_sehScopeTable_8F2900);          // 0x008C6E5C (frame scaffolding)
    lockit(&lock, 0);                                  // 0x008B2F71
    void *cached = g_facetCache_AAA780;                // 0x00AAA780
    unsigned id = locale_id_value(&g_facetId_AAA794);    // 0x00429740 (id at 0x00AAA794)
    void *facet = locale_getfacet(loc, id);            // 0x00429780
    if (!facet) {
        if (cached)
            facet = cached;
        else {
            int category = getcat_num_get_a(&cached, loc);      // 0x008B3E79
            if (category == -1) {
                bad_cast_ctor(exception, &g_badCastRtti_99F6D8);        // 0x008C6B16
                throw_exception(exception, &g_badCastThrowInfo_A326D4); // 0x008C6E44
            }
            facet = cached;
        }
    }
    g_facetCache_AAA780 = facet;                       // 0x00AAA780
    facet_incref(facet);                              // 0x00429BC0
    facet_register(facet);                            // 0x008B3008
    unlockit(&lock);                                  // 0x008B2F99
    security_check_cookie();                          // 0x008C6EFB
    return facet;
}
// use_facet<ctype> (a): the _Getcat callee is 0x008B6FF3.
// @lift 008B7C29
// @this ecx   (the stack _Lockit guard; no member offsets are reached through it)
// @class Lockit
// @branches 3
// @indirect 0
void *use_facet_ctype_a(const Locale *loc)
{
    alignas(4) char exception[0x20];
    Lockit lock;
    seh_prolog(0x14, &g_sehScopeTable_8F2900);          // 0x008C6E5C (frame scaffolding)
    lockit(&lock, 0);                                  // 0x008B2F71
    void *cached = g_facetCache_AAA7E4;                // 0x00AAA7E4
    unsigned id = locale_id_value(&g_facetId_AAA5C0);    // 0x00429740 (id at 0x00AAA5C0)
    void *facet = locale_getfacet(loc, id);            // 0x00429780
    if (!facet) {
        if (cached)
            facet = cached;
        else {
            int category = getcat_ctype_a(&cached, loc);      // 0x008B6FF3
            if (category == -1) {
                bad_cast_ctor(exception, &g_badCastRtti_99F6D8);        // 0x008C6B16
                throw_exception(exception, &g_badCastThrowInfo_A326D4); // 0x008C6E44
            }
            facet = cached;
        }
    }
    g_facetCache_AAA7E4 = facet;                       // 0x00AAA7E4
    facet_incref(facet);                              // 0x00429BC0
    facet_register(facet);                            // 0x008B3008
    unlockit(&lock);                                  // 0x008B2F99
    security_check_cookie();                          // 0x008C6EFB
    return facet;
}
// use_facet<num_get> (b): the _Getcat callee is 0x008B7102.
// @lift 008B7CC6
// @this ecx   (the stack _Lockit guard; no member offsets are reached through it)
// @class Lockit
// @branches 3
// @indirect 0
void *use_facet_num_get_b(const Locale *loc)
{
    alignas(4) char exception[0x20];
    Lockit lock;
    seh_prolog(0x14, &g_sehScopeTable_8F2900);          // 0x008C6E5C (frame scaffolding)
    lockit(&lock, 0);                                  // 0x008B2F71
    void *cached = g_facetCache_AAA7E8;                // 0x00AAA7E8
    unsigned id = locale_id_value(&g_facetId_AAA868);    // 0x00429740 (id at 0x00AAA868)
    void *facet = locale_getfacet(loc, id);            // 0x00429780
    if (!facet) {
        if (cached)
            facet = cached;
        else {
            int category = getcat_num_get_b(&cached, loc);      // 0x008B7102
            if (category == -1) {
                bad_cast_ctor(exception, &g_badCastRtti_99F6D8);        // 0x008C6B16
                throw_exception(exception, &g_badCastThrowInfo_A326D4); // 0x008C6E44
            }
            facet = cached;
        }
    }
    g_facetCache_AAA7E8 = facet;                       // 0x00AAA7E8
    facet_incref(facet);                              // 0x00429BC0
    facet_register(facet);                            // 0x008B3008
    unlockit(&lock);                                  // 0x008B2F99
    security_check_cookie();                          // 0x008C6EFB
    return facet;
}
// use_facet<num_put> (a): the _Getcat callee is 0x008B718C.
// @lift 008B7D63
// @this ecx   (the stack _Lockit guard; no member offsets are reached through it)
// @class Lockit
// @branches 3
// @indirect 0
void *use_facet_num_put_a(const Locale *loc)
{
    alignas(4) char exception[0x20];
    Lockit lock;
    seh_prolog(0x14, &g_sehScopeTable_8F2900);          // 0x008C6E5C (frame scaffolding)
    lockit(&lock, 0);                                  // 0x008B2F71
    void *cached = g_facetCache_AAA7EC;                // 0x00AAA7EC
    unsigned id = locale_id_value(&g_facetId_AAA898);    // 0x00429740 (id at 0x00AAA898)
    void *facet = locale_getfacet(loc, id);            // 0x00429780
    if (!facet) {
        if (cached)
            facet = cached;
        else {
            int category = getcat_num_put_a(&cached, loc);      // 0x008B718C
            if (category == -1) {
                bad_cast_ctor(exception, &g_badCastRtti_99F6D8);        // 0x008C6B16
                throw_exception(exception, &g_badCastThrowInfo_A326D4); // 0x008C6E44
            }
            facet = cached;
        }
    }
    g_facetCache_AAA7EC = facet;                       // 0x00AAA7EC
    facet_incref(facet);                              // 0x00429BC0
    facet_register(facet);                            // 0x008B3008
    unlockit(&lock);                                  // 0x008B2F99
    security_check_cookie();                          // 0x008C6EFB
    return facet;
}
// use_facet<numpunct> (a): the _Getcat callee is 0x008B724D.
// @lift 008B7E00
// @this ecx   (the stack _Lockit guard; no member offsets are reached through it)
// @class Lockit
// @branches 3
// @indirect 0
void *use_facet_numpunct_a(const Locale *loc)
{
    alignas(4) char exception[0x20];
    Lockit lock;
    seh_prolog(0x14, &g_sehScopeTable_8F2900);          // 0x008C6E5C (frame scaffolding)
    lockit(&lock, 0);                                  // 0x008B2F71
    void *cached = g_facetCache_AAA7F0;                // 0x00AAA7F0
    unsigned id = locale_id_value(&g_facetId_AAA87C);    // 0x00429740 (id at 0x00AAA87C)
    void *facet = locale_getfacet(loc, id);            // 0x00429780
    if (!facet) {
        if (cached)
            facet = cached;
        else {
            int category = getcat_numpunct_a(&cached, loc);      // 0x008B724D
            if (category == -1) {
                bad_cast_ctor(exception, &g_badCastRtti_99F6D8);        // 0x008C6B16
                throw_exception(exception, &g_badCastThrowInfo_A326D4); // 0x008C6E44
            }
            facet = cached;
        }
    }
    g_facetCache_AAA7F0 = facet;                       // 0x00AAA7F0
    facet_incref(facet);                              // 0x00429BC0
    facet_register(facet);                            // 0x008B3008
    unlockit(&lock);                                  // 0x008B2F99
    security_check_cookie();                          // 0x008C6EFB
    return facet;
}
// use_facet<messages> (a): the _Getcat callee is 0x008B72D7.
// @lift 008B7E9D
// @this ecx   (the stack _Lockit guard; no member offsets are reached through it)
// @class Lockit
// @branches 3
// @indirect 0
void *use_facet_messages_a(const Locale *loc)
{
    alignas(4) char exception[0x20];
    Lockit lock;
    seh_prolog(0x14, &g_sehScopeTable_8F2900);          // 0x008C6E5C (frame scaffolding)
    lockit(&lock, 0);                                  // 0x008B2F71
    void *cached = g_facetCache_AAA7F4;                // 0x00AAA7F4
    unsigned id = locale_id_value(&g_facetId_AAA864);    // 0x00429740 (id at 0x00AAA864)
    void *facet = locale_getfacet(loc, id);            // 0x00429780
    if (!facet) {
        if (cached)
            facet = cached;
        else {
            int category = getcat_messages_a(&cached, loc);      // 0x008B72D7
            if (category == -1) {
                bad_cast_ctor(exception, &g_badCastRtti_99F6D8);        // 0x008C6B16
                throw_exception(exception, &g_badCastThrowInfo_A326D4); // 0x008C6E44
            }
            facet = cached;
        }
    }
    g_facetCache_AAA7F4 = facet;                       // 0x00AAA7F4
    facet_incref(facet);                              // 0x00429BC0
    facet_register(facet);                            // 0x008B3008
    unlockit(&lock);                                  // 0x008B2F99
    security_check_cookie();                          // 0x008C6EFB
    return facet;
}
// use_facet<money_get> (a): the _Getcat callee is 0x008B7356.
// @lift 008B7F3A
// @this ecx   (the stack _Lockit guard; no member offsets are reached through it)
// @class Lockit
// @branches 3
// @indirect 0
void *use_facet_money_get_a(const Locale *loc)
{
    alignas(4) char exception[0x20];
    Lockit lock;
    seh_prolog(0x14, &g_sehScopeTable_8F2900);          // 0x008C6E5C (frame scaffolding)
    lockit(&lock, 0);                                  // 0x008B2F71
    void *cached = g_facetCache_AAA7F8;                // 0x00AAA7F8
    unsigned id = locale_id_value(&g_facetId_AAA88C);    // 0x00429740 (id at 0x00AAA88C)
    void *facet = locale_getfacet(loc, id);            // 0x00429780
    if (!facet) {
        if (cached)
            facet = cached;
        else {
            int category = getcat_money_get_a(&cached, loc);      // 0x008B7356
            if (category == -1) {
                bad_cast_ctor(exception, &g_badCastRtti_99F6D8);        // 0x008C6B16
                throw_exception(exception, &g_badCastThrowInfo_A326D4); // 0x008C6E44
            }
            facet = cached;
        }
    }
    g_facetCache_AAA7F8 = facet;                       // 0x00AAA7F8
    facet_incref(facet);                              // 0x00429BC0
    facet_register(facet);                            // 0x008B3008
    unlockit(&lock);                                  // 0x008B2F99
    security_check_cookie();                          // 0x008C6EFB
    return facet;
}
// use_facet<money_put> (a): the _Getcat callee is 0x008B73E0.
// @lift 008B7FD7
// @this ecx   (the stack _Lockit guard; no member offsets are reached through it)
// @class Lockit
// @branches 3
// @indirect 0
void *use_facet_money_put_a(const Locale *loc)
{
    alignas(4) char exception[0x20];
    Lockit lock;
    seh_prolog(0x14, &g_sehScopeTable_8F2900);          // 0x008C6E5C (frame scaffolding)
    lockit(&lock, 0);                                  // 0x008B2F71
    void *cached = g_facetCache_AAA7FC;                // 0x00AAA7FC
    unsigned id = locale_id_value(&g_facetId_AAA890);    // 0x00429740 (id at 0x00AAA890)
    void *facet = locale_getfacet(loc, id);            // 0x00429780
    if (!facet) {
        if (cached)
            facet = cached;
        else {
            int category = getcat_money_put_a(&cached, loc);      // 0x008B73E0
            if (category == -1) {
                bad_cast_ctor(exception, &g_badCastRtti_99F6D8);        // 0x008C6B16
                throw_exception(exception, &g_badCastThrowInfo_A326D4); // 0x008C6E44
            }
            facet = cached;
        }
    }
    g_facetCache_AAA7FC = facet;                       // 0x00AAA7FC
    facet_incref(facet);                              // 0x00429BC0
    facet_register(facet);                            // 0x008B3008
    unlockit(&lock);                                  // 0x008B2F99
    security_check_cookie();                          // 0x008C6EFB
    return facet;
}
// use_facet<time_put> (a): the _Getcat callee is 0x008B707A.
// @lift 008B8074
// @this ecx   (the stack _Lockit guard; no member offsets are reached through it)
// @class Lockit
// @branches 3
// @indirect 0
void *use_facet_time_put_a(const Locale *loc)
{
    alignas(4) char exception[0x20];
    Lockit lock;
    seh_prolog(0x14, &g_sehScopeTable_8F2900);          // 0x008C6E5C (frame scaffolding)
    lockit(&lock, 0);                                  // 0x008B2F71
    void *cached = g_facetCache_AAA800;                // 0x00AAA800
    unsigned id = locale_id_value(&g_facetId_AAA874);    // 0x00429740 (id at 0x00AAA874)
    void *facet = locale_getfacet(loc, id);            // 0x00429780
    if (!facet) {
        if (cached)
            facet = cached;
        else {
            int category = getcat_time_put_a(&cached, loc);      // 0x008B707A
            if (category == -1) {
                bad_cast_ctor(exception, &g_badCastRtti_99F6D8);        // 0x008C6B16
                throw_exception(exception, &g_badCastThrowInfo_A326D4); // 0x008C6E44
            }
            facet = cached;
        }
    }
    g_facetCache_AAA800 = facet;                       // 0x00AAA800
    facet_incref(facet);                              // 0x00429BC0
    facet_register(facet);                            // 0x008B3008
    unlockit(&lock);                                  // 0x008B2F99
    security_check_cookie();                          // 0x008C6EFB
    return facet;
}
// use_facet<codecvt> (a): the _Getcat callee is 0x0074F640.
// @lift 008B8111
// @this ecx   (the stack _Lockit guard; no member offsets are reached through it)
// @class Lockit
// @branches 3
// @indirect 0
void *use_facet_codecvt_a(const Locale *loc)
{
    alignas(4) char exception[0x20];
    Lockit lock;
    seh_prolog(0x14, &g_sehScopeTable_8F2900);          // 0x008C6E5C (frame scaffolding)
    lockit(&lock, 0);                                  // 0x008B2F71
    void *cached = g_facetCache_AAA804;                // 0x00AAA804
    unsigned id = locale_id_value(&g_facetId_AAA5B8);    // 0x00429740 (id at 0x00AAA5B8)
    void *facet = locale_getfacet(loc, id);            // 0x00429780
    if (!facet) {
        if (cached)
            facet = cached;
        else {
            int category = getcat_codecvt_a(&cached, loc);      // 0x0074F640
            if (category == -1) {
                bad_cast_ctor(exception, &g_badCastRtti_99F6D8);        // 0x008C6B16
                throw_exception(exception, &g_badCastThrowInfo_A326D4); // 0x008C6E44
            }
            facet = cached;
        }
    }
    g_facetCache_AAA804 = facet;                       // 0x00AAA804
    facet_incref(facet);                              // 0x00429BC0
    facet_register(facet);                            // 0x008B3008
    unlockit(&lock);                                  // 0x008B2F99
    security_check_cookie();                          // 0x008C6EFB
    return facet;
}
// use_facet<num_get> (c): the _Getcat callee is 0x008B746A.
// @lift 008B81AE
// @this ecx   (the stack _Lockit guard; no member offsets are reached through it)
// @class Lockit
// @branches 3
// @indirect 0
void *use_facet_num_get_c(const Locale *loc)
{
    alignas(4) char exception[0x20];
    Lockit lock;
    seh_prolog(0x14, &g_sehScopeTable_8F2900);          // 0x008C6E5C (frame scaffolding)
    lockit(&lock, 0);                                  // 0x008B2F71
    void *cached = g_facetCache_AAA808;                // 0x00AAA808
    unsigned id = locale_id_value(&g_facetId_AAA888);    // 0x00429740 (id at 0x00AAA888)
    void *facet = locale_getfacet(loc, id);            // 0x00429780
    if (!facet) {
        if (cached)
            facet = cached;
        else {
            int category = getcat_num_get_c(&cached, loc);      // 0x008B746A
            if (category == -1) {
                bad_cast_ctor(exception, &g_badCastRtti_99F6D8);        // 0x008C6B16
                throw_exception(exception, &g_badCastThrowInfo_A326D4); // 0x008C6E44
            }
            facet = cached;
        }
    }
    g_facetCache_AAA808 = facet;                       // 0x00AAA808
    facet_incref(facet);                              // 0x00429BC0
    facet_register(facet);                            // 0x008B3008
    unlockit(&lock);                                  // 0x008B2F99
    security_check_cookie();                          // 0x008C6EFB
    return facet;
}
// use_facet<num_put> (b): the _Getcat callee is 0x008B74F4.
// @lift 008B824B
// @this ecx   (the stack _Lockit guard; no member offsets are reached through it)
// @class Lockit
// @branches 3
// @indirect 0
void *use_facet_num_put_b(const Locale *loc)
{
    alignas(4) char exception[0x20];
    Lockit lock;
    seh_prolog(0x14, &g_sehScopeTable_8F2900);          // 0x008C6E5C (frame scaffolding)
    lockit(&lock, 0);                                  // 0x008B2F71
    void *cached = g_facetCache_AAA80C;                // 0x00AAA80C
    unsigned id = locale_id_value(&g_facetId_AAA880);    // 0x00429740 (id at 0x00AAA880)
    void *facet = locale_getfacet(loc, id);            // 0x00429780
    if (!facet) {
        if (cached)
            facet = cached;
        else {
            int category = getcat_num_put_b(&cached, loc);      // 0x008B74F4
            if (category == -1) {
                bad_cast_ctor(exception, &g_badCastRtti_99F6D8);        // 0x008C6B16
                throw_exception(exception, &g_badCastThrowInfo_A326D4); // 0x008C6E44
            }
            facet = cached;
        }
    }
    g_facetCache_AAA80C = facet;                       // 0x00AAA80C
    facet_incref(facet);                              // 0x00429BC0
    facet_register(facet);                            // 0x008B3008
    unlockit(&lock);                                  // 0x008B2F99
    security_check_cookie();                          // 0x008C6EFB
    return facet;
}
// use_facet<numpunct> (b): the _Getcat callee is 0x008B75AB.
// @lift 008B82E8
// @this ecx   (the stack _Lockit guard; no member offsets are reached through it)
// @class Lockit
// @branches 3
// @indirect 0
void *use_facet_numpunct_b(const Locale *loc)
{
    alignas(4) char exception[0x20];
    Lockit lock;
    seh_prolog(0x14, &g_sehScopeTable_8F2900);          // 0x008C6E5C (frame scaffolding)
    lockit(&lock, 0);                                  // 0x008B2F71
    void *cached = g_facetCache_AAA810;                // 0x00AAA810
    unsigned id = locale_id_value(&g_facetId_AAA870);    // 0x00429740 (id at 0x00AAA870)
    void *facet = locale_getfacet(loc, id);            // 0x00429780
    if (!facet) {
        if (cached)
            facet = cached;
        else {
            int category = getcat_numpunct_b(&cached, loc);      // 0x008B75AB
            if (category == -1) {
                bad_cast_ctor(exception, &g_badCastRtti_99F6D8);        // 0x008C6B16
                throw_exception(exception, &g_badCastThrowInfo_A326D4); // 0x008C6E44
            }
            facet = cached;
        }
    }
    g_facetCache_AAA810 = facet;                       // 0x00AAA810
    facet_incref(facet);                              // 0x00429BC0
    facet_register(facet);                            // 0x008B3008
    unlockit(&lock);                                  // 0x008B2F99
    security_check_cookie();                          // 0x008C6EFB
    return facet;
}
// use_facet<messages> (b): the _Getcat callee is 0x008B7635.
// @lift 008B8385
// @this ecx   (the stack _Lockit guard; no member offsets are reached through it)
// @class Lockit
// @branches 3
// @indirect 0
void *use_facet_messages_b(const Locale *loc)
{
    alignas(4) char exception[0x20];
    Lockit lock;
    seh_prolog(0x14, &g_sehScopeTable_8F2900);          // 0x008C6E5C (frame scaffolding)
    lockit(&lock, 0);                                  // 0x008B2F71
    void *cached = g_facetCache_AAA814;                // 0x00AAA814
    unsigned id = locale_id_value(&g_facetId_AAA860);    // 0x00429740 (id at 0x00AAA860)
    void *facet = locale_getfacet(loc, id);            // 0x00429780
    if (!facet) {
        if (cached)
            facet = cached;
        else {
            int category = getcat_messages_b(&cached, loc);      // 0x008B7635
            if (category == -1) {
                bad_cast_ctor(exception, &g_badCastRtti_99F6D8);        // 0x008C6B16
                throw_exception(exception, &g_badCastThrowInfo_A326D4); // 0x008C6E44
            }
            facet = cached;
        }
    }
    g_facetCache_AAA814 = facet;                       // 0x00AAA814
    facet_incref(facet);                              // 0x00429BC0
    facet_register(facet);                            // 0x008B3008
    unlockit(&lock);                                  // 0x008B2F99
    security_check_cookie();                          // 0x008C6EFB
    return facet;
}
// use_facet<money_get> (b): the _Getcat callee is 0x008B76B4.
// @lift 008B8422
// @this ecx   (the stack _Lockit guard; no member offsets are reached through it)
// @class Lockit
// @branches 3
// @indirect 0
void *use_facet_money_get_b(const Locale *loc)
{
    alignas(4) char exception[0x20];
    Lockit lock;
    seh_prolog(0x14, &g_sehScopeTable_8F2900);          // 0x008C6E5C (frame scaffolding)
    lockit(&lock, 0);                                  // 0x008B2F71
    void *cached = g_facetCache_AAA818;                // 0x00AAA818
    unsigned id = locale_id_value(&g_facetId_AAA848);    // 0x00429740 (id at 0x00AAA848)
    void *facet = locale_getfacet(loc, id);            // 0x00429780
    if (!facet) {
        if (cached)
            facet = cached;
        else {
            int category = getcat_money_get_b(&cached, loc);      // 0x008B76B4
            if (category == -1) {
                bad_cast_ctor(exception, &g_badCastRtti_99F6D8);        // 0x008C6B16
                throw_exception(exception, &g_badCastThrowInfo_A326D4); // 0x008C6E44
            }
            facet = cached;
        }
    }
    g_facetCache_AAA818 = facet;                       // 0x00AAA818
    facet_incref(facet);                              // 0x00429BC0
    facet_register(facet);                            // 0x008B3008
    unlockit(&lock);                                  // 0x008B2F99
    security_check_cookie();                          // 0x008C6EFB
    return facet;
}
// use_facet<money_put> (b): the _Getcat callee is 0x008B773E.
// @lift 008B84BF
// @this ecx   (the stack _Lockit guard; no member offsets are reached through it)
// @class Lockit
// @branches 3
// @indirect 0
void *use_facet_money_put_b(const Locale *loc)
{
    alignas(4) char exception[0x20];
    Lockit lock;
    seh_prolog(0x14, &g_sehScopeTable_8F2900);          // 0x008C6E5C (frame scaffolding)
    lockit(&lock, 0);                                  // 0x008B2F71
    void *cached = g_facetCache_AAA81C;                // 0x00AAA81C
    unsigned id = locale_id_value(&g_facetId_AAA894);    // 0x00429740 (id at 0x00AAA894)
    void *facet = locale_getfacet(loc, id);            // 0x00429780
    if (!facet) {
        if (cached)
            facet = cached;
        else {
            int category = getcat_money_put_b(&cached, loc);      // 0x008B773E
            if (category == -1) {
                bad_cast_ctor(exception, &g_badCastRtti_99F6D8);        // 0x008C6B16
                throw_exception(exception, &g_badCastThrowInfo_A326D4); // 0x008C6E44
            }
            facet = cached;
        }
    }
    g_facetCache_AAA81C = facet;                       // 0x00AAA81C
    facet_incref(facet);                              // 0x00429BC0
    facet_register(facet);                            // 0x008B3008
    unlockit(&lock);                                  // 0x008B2F99
    security_check_cookie();                          // 0x008C6EFB
    return facet;
}
// use_facet<time_put> (b): the _Getcat callee is 0x008B77C8.
// @lift 008B855C
// @this ecx   (the stack _Lockit guard; no member offsets are reached through it)
// @class Lockit
// @branches 3
// @indirect 0
void *use_facet_time_put_b(const Locale *loc)
{
    alignas(4) char exception[0x20];
    Lockit lock;
    seh_prolog(0x14, &g_sehScopeTable_8F2900);          // 0x008C6E5C (frame scaffolding)
    lockit(&lock, 0);                                  // 0x008B2F71
    void *cached = g_facetCache_AAA820;                // 0x00AAA820
    unsigned id = locale_id_value(&g_facetId_AAA858);    // 0x00429740 (id at 0x00AAA858)
    void *facet = locale_getfacet(loc, id);            // 0x00429780
    if (!facet) {
        if (cached)
            facet = cached;
        else {
            int category = getcat_time_put_b(&cached, loc);      // 0x008B77C8
            if (category == -1) {
                bad_cast_ctor(exception, &g_badCastRtti_99F6D8);        // 0x008C6B16
                throw_exception(exception, &g_badCastThrowInfo_A326D4); // 0x008C6E44
            }
            facet = cached;
        }
    }
    g_facetCache_AAA820 = facet;                       // 0x00AAA820
    facet_incref(facet);                              // 0x00429BC0
    facet_register(facet);                            // 0x008B3008
    unlockit(&lock);                                  // 0x008B2F99
    security_check_cookie();                          // 0x008C6EFB
    return facet;
}
// use_facet<codecvt> (b): the _Getcat callee is 0x008B6F69.
// @lift 008B85F9
// @this ecx   (the stack _Lockit guard; no member offsets are reached through it)
// @class Lockit
// @branches 3
// @indirect 0
void *use_facet_codecvt_b(const Locale *loc)
{
    alignas(4) char exception[0x20];
    Lockit lock;
    seh_prolog(0x14, &g_sehScopeTable_8F2900);          // 0x008C6E5C (frame scaffolding)
    lockit(&lock, 0);                                  // 0x008B2F71
    void *cached = g_facetCache_AAA824;                // 0x00AAA824
    unsigned id = locale_id_value(&g_facetId_AAA5B0);    // 0x00429740 (id at 0x00AAA5B0)
    void *facet = locale_getfacet(loc, id);            // 0x00429780
    if (!facet) {
        if (cached)
            facet = cached;
        else {
            int category = getcat_codecvt_b(&cached, loc);      // 0x008B6F69
            if (category == -1) {
                bad_cast_ctor(exception, &g_badCastRtti_99F6D8);        // 0x008C6B16
                throw_exception(exception, &g_badCastThrowInfo_A326D4); // 0x008C6E44
            }
            facet = cached;
        }
    }
    g_facetCache_AAA824 = facet;                       // 0x00AAA824
    facet_incref(facet);                              // 0x00429BC0
    facet_register(facet);                            // 0x008B3008
    unlockit(&lock);                                  // 0x008B2F99
    security_check_cookie();                          // 0x008C6EFB
    return facet;
}
// use_facet<_Mpunct> (a): the _Getcat callee is 0x008B86C3.
// @lift 008B90C4
// @this ecx   (the stack _Lockit guard; no member offsets are reached through it)
// @class Lockit
// @branches 3
// @indirect 0
void *use_facet__Mpunct_a(const Locale *loc)
{
    alignas(4) char exception[0x20];
    Lockit lock;
    seh_prolog(0x14, &g_sehScopeTable_8F2900);          // 0x008C6E5C (frame scaffolding)
    lockit(&lock, 0);                                  // 0x008B2F71
    void *cached = g_facetCache_AAA828;                // 0x00AAA828
    unsigned id = locale_id_value(&g_facetId_AAA86C);    // 0x00429740 (id at 0x00AAA86C)
    void *facet = locale_getfacet(loc, id);            // 0x00429780
    if (!facet) {
        if (cached)
            facet = cached;
        else {
            int category = getcat__Mpunct_a(&cached, loc);      // 0x008B86C3
            if (category == -1) {
                bad_cast_ctor(exception, &g_badCastRtti_99F6D8);        // 0x008C6B16
                throw_exception(exception, &g_badCastThrowInfo_A326D4); // 0x008C6E44
            }
            facet = cached;
        }
    }
    g_facetCache_AAA828 = facet;                       // 0x00AAA828
    facet_incref(facet);                              // 0x00429BC0
    facet_register(facet);                            // 0x008B3008
    unlockit(&lock);                                  // 0x008B2F99
    security_check_cookie();                          // 0x008C6EFB
    return facet;
}
// use_facet<_Mpunct> (b): the _Getcat callee is 0x008B8758.
// @lift 008B9161
// @this ecx   (the stack _Lockit guard; no member offsets are reached through it)
// @class Lockit
// @branches 3
// @indirect 0
void *use_facet__Mpunct_b(const Locale *loc)
{
    alignas(4) char exception[0x20];
    Lockit lock;
    seh_prolog(0x14, &g_sehScopeTable_8F2900);          // 0x008C6E5C (frame scaffolding)
    lockit(&lock, 0);                                  // 0x008B2F71
    void *cached = g_facetCache_AAA82C;                // 0x00AAA82C
    unsigned id = locale_id_value(&g_facetId_AAA850);    // 0x00429740 (id at 0x00AAA850)
    void *facet = locale_getfacet(loc, id);            // 0x00429780
    if (!facet) {
        if (cached)
            facet = cached;
        else {
            int category = getcat__Mpunct_b(&cached, loc);      // 0x008B8758
            if (category == -1) {
                bad_cast_ctor(exception, &g_badCastRtti_99F6D8);        // 0x008C6B16
                throw_exception(exception, &g_badCastThrowInfo_A326D4); // 0x008C6E44
            }
            facet = cached;
        }
    }
    g_facetCache_AAA82C = facet;                       // 0x00AAA82C
    facet_incref(facet);                              // 0x00429BC0
    facet_register(facet);                            // 0x008B3008
    unlockit(&lock);                                  // 0x008B2F99
    security_check_cookie();                          // 0x008C6EFB
    return facet;
}
// use_facet<std_getcat> (a): the _Getcat callee is 0x008B8853.
// @lift 008B91FE
// @this ecx   (the stack _Lockit guard; no member offsets are reached through it)
// @class Lockit
// @branches 3
// @indirect 0
void *use_facet_std_getcat_a(const Locale *loc)
{
    alignas(4) char exception[0x20];
    Lockit lock;
    seh_prolog(0x14, &g_sehScopeTable_8F2900);          // 0x008C6E5C (frame scaffolding)
    lockit(&lock, 0);                                  // 0x008B2F71
    void *cached = g_facetCache_AAA830;                // 0x00AAA830
    unsigned id = locale_id_value(&g_facetId_AAA854);    // 0x00429740 (id at 0x00AAA854)
    void *facet = locale_getfacet(loc, id);            // 0x00429780
    if (!facet) {
        if (cached)
            facet = cached;
        else {
            int category = getcat_std_getcat_a(&cached, loc);      // 0x008B8853
            if (category == -1) {
                bad_cast_ctor(exception, &g_badCastRtti_99F6D8);        // 0x008C6B16
                throw_exception(exception, &g_badCastThrowInfo_A326D4); // 0x008C6E44
            }
            facet = cached;
        }
    }
    g_facetCache_AAA830 = facet;                       // 0x00AAA830
    facet_incref(facet);                              // 0x00429BC0
    facet_register(facet);                            // 0x008B3008
    unlockit(&lock);                                  // 0x008B2F99
    security_check_cookie();                          // 0x008C6EFB
    return facet;
}
// use_facet<_Mpunct> (c): the _Getcat callee is 0x008B88D5.
// @lift 008B929B
// @this ecx   (the stack _Lockit guard; no member offsets are reached through it)
// @class Lockit
// @branches 3
// @indirect 0
void *use_facet__Mpunct_c(const Locale *loc)
{
    alignas(4) char exception[0x20];
    Lockit lock;
    seh_prolog(0x14, &g_sehScopeTable_8F2900);          // 0x008C6E5C (frame scaffolding)
    lockit(&lock, 0);                                  // 0x008B2F71
    void *cached = g_facetCache_AAA834;                // 0x00AAA834
    unsigned id = locale_id_value(&g_facetId_AAA884);    // 0x00429740 (id at 0x00AAA884)
    void *facet = locale_getfacet(loc, id);            // 0x00429780
    if (!facet) {
        if (cached)
            facet = cached;
        else {
            int category = getcat__Mpunct_c(&cached, loc);      // 0x008B88D5
            if (category == -1) {
                bad_cast_ctor(exception, &g_badCastRtti_99F6D8);        // 0x008C6B16
                throw_exception(exception, &g_badCastThrowInfo_A326D4); // 0x008C6E44
            }
            facet = cached;
        }
    }
    g_facetCache_AAA834 = facet;                       // 0x00AAA834
    facet_incref(facet);                              // 0x00429BC0
    facet_register(facet);                            // 0x008B3008
    unlockit(&lock);                                  // 0x008B2F99
    security_check_cookie();                          // 0x008C6EFB
    return facet;
}
// use_facet<_Mpunct> (d): the _Getcat callee is 0x008B8997.
// @lift 008B9338
// @this ecx   (the stack _Lockit guard; no member offsets are reached through it)
// @class Lockit
// @branches 3
// @indirect 0
void *use_facet__Mpunct_d(const Locale *loc)
{
    alignas(4) char exception[0x20];
    Lockit lock;
    seh_prolog(0x14, &g_sehScopeTable_8F2900);          // 0x008C6E5C (frame scaffolding)
    lockit(&lock, 0);                                  // 0x008B2F71
    void *cached = g_facetCache_AAA838;                // 0x00AAA838
    unsigned id = locale_id_value(&g_facetId_AAA89C);    // 0x00429740 (id at 0x00AAA89C)
    void *facet = locale_getfacet(loc, id);            // 0x00429780
    if (!facet) {
        if (cached)
            facet = cached;
        else {
            int category = getcat__Mpunct_d(&cached, loc);      // 0x008B8997
            if (category == -1) {
                bad_cast_ctor(exception, &g_badCastRtti_99F6D8);        // 0x008C6B16
                throw_exception(exception, &g_badCastThrowInfo_A326D4); // 0x008C6E44
            }
            facet = cached;
        }
    }
    g_facetCache_AAA838 = facet;                       // 0x00AAA838
    facet_incref(facet);                              // 0x00429BC0
    facet_register(facet);                            // 0x008B3008
    unlockit(&lock);                                  // 0x008B2F99
    security_check_cookie();                          // 0x008C6EFB
    return facet;
}
// use_facet<std_getcat> (b): the _Getcat callee is 0x008B8A8E.
// @lift 008B93D5
// @this ecx   (the stack _Lockit guard; no member offsets are reached through it)
// @class Lockit
// @branches 3
// @indirect 0
void *use_facet_std_getcat_b(const Locale *loc)
{
    alignas(4) char exception[0x20];
    Lockit lock;
    seh_prolog(0x14, &g_sehScopeTable_8F2900);          // 0x008C6E5C (frame scaffolding)
    lockit(&lock, 0);                                  // 0x008B2F71
    void *cached = g_facetCache_AAA83C;                // 0x00AAA83C
    unsigned id = locale_id_value(&g_facetId_AAA84C);    // 0x00429740 (id at 0x00AAA84C)
    void *facet = locale_getfacet(loc, id);            // 0x00429780
    if (!facet) {
        if (cached)
            facet = cached;
        else {
            int category = getcat_std_getcat_b(&cached, loc);      // 0x008B8A8E
            if (category == -1) {
                bad_cast_ctor(exception, &g_badCastRtti_99F6D8);        // 0x008C6B16
                throw_exception(exception, &g_badCastThrowInfo_A326D4); // 0x008C6E44
            }
            facet = cached;
        }
    }
    g_facetCache_AAA83C = facet;                       // 0x00AAA83C
    facet_incref(facet);                              // 0x00429BC0
    facet_register(facet);                            // 0x008B3008
    unlockit(&lock);                                  // 0x008B2F99
    security_check_cookie();                          // 0x008C6EFB
    return facet;
}
// use_facet<collate> (a): the _Getcat callee is 0x008BF9F8.
// @lift 008C0AE8
// @this ecx   (the stack _Lockit guard; no member offsets are reached through it)
// @class Lockit
// @branches 3
// @indirect 0
void *use_facet_collate_a(const Locale *loc)
{
    alignas(4) char exception[0x20];
    Lockit lock;
    seh_prolog(0x14, &g_sehScopeTable_8F2900);          // 0x008C6E5C (frame scaffolding)
    lockit(&lock, 0);                                  // 0x008B2F71
    void *cached = g_facetCache_AAA840;                // 0x00AAA840
    unsigned id = locale_id_value(&g_facetId_AAA878);    // 0x00429740 (id at 0x00AAA878)
    void *facet = locale_getfacet(loc, id);            // 0x00429780
    if (!facet) {
        if (cached)
            facet = cached;
        else {
            int category = getcat_collate_a(&cached, loc);      // 0x008BF9F8
            if (category == -1) {
                bad_cast_ctor(exception, &g_badCastRtti_99F6D8);        // 0x008C6B16
                throw_exception(exception, &g_badCastThrowInfo_A326D4); // 0x008C6E44
            }
            facet = cached;
        }
    }
    g_facetCache_AAA840 = facet;                       // 0x00AAA840
    facet_incref(facet);                              // 0x00429BC0
    facet_register(facet);                            // 0x008B3008
    unlockit(&lock);                                  // 0x008B2F99
    security_check_cookie();                          // 0x008C6EFB
    return facet;
}
// use_facet<collate> (b): the _Getcat callee is 0x008BFAAF.
// @lift 008C0B85
// @this ecx   (the stack _Lockit guard; no member offsets are reached through it)
// @class Lockit
// @branches 3
// @indirect 0
void *use_facet_collate_b(const Locale *loc)
{
    alignas(4) char exception[0x20];
    Lockit lock;
    seh_prolog(0x14, &g_sehScopeTable_8F2900);          // 0x008C6E5C (frame scaffolding)
    lockit(&lock, 0);                                  // 0x008B2F71
    void *cached = g_facetCache_AAA844;                // 0x00AAA844
    unsigned id = locale_id_value(&g_facetId_AAA85C);    // 0x00429740 (id at 0x00AAA85C)
    void *facet = locale_getfacet(loc, id);            // 0x00429780
    if (!facet) {
        if (cached)
            facet = cached;
        else {
            int category = getcat_collate_b(&cached, loc);      // 0x008BFAAF
            if (category == -1) {
                bad_cast_ctor(exception, &g_badCastRtti_99F6D8);        // 0x008C6B16
                throw_exception(exception, &g_badCastThrowInfo_A326D4); // 0x008C6E44
            }
            facet = cached;
        }
    }
    g_facetCache_AAA844 = facet;                       // 0x00AAA844
    facet_incref(facet);                              // 0x00429BC0
    facet_register(facet);                            // 0x008B3008
    unlockit(&lock);                                  // 0x008B2F99
    security_check_cookie();                          // 0x008C6EFB
    return facet;
}
    }
}
