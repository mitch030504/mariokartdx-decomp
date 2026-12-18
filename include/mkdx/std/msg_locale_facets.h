#pragma once
// ---------------------------------------------------------------------------
// msg_locale_facets.h - the locale facet accessor family of the B04-std
// msg slice (MK_AGP3_FINAL.exe v1.18.16).
//
// 26 instantiations of one template: look the facet up in the locale, else
// in a per-facet static cache, else create it through the facet's _Getcat
// and register it.  Offsets are guest offsets; names are CONFIRMED only
// where the lift or the symbol map shows them.
// ---------------------------------------------------------------------------
#include <cstdint>
namespace mkdx {
    namespace stdx {
// One-word locale handle (the _Locimp pointer).
class Locale {
public:
    void *impl;                                  // +0x00
};
// Stack guard passed to lockit/unlockit (the _Lockit object).
struct Lockit {
    void *prev;                                  // +0x00
};
// ---------------------------------------------------------------------------
// Shared helpers.  The name after the comment is the symbol-map name;
// where the body contradicts it the comment says so.
// ---------------------------------------------------------------------------
void seh_prolog(int scopeSize, void *scopeTable);            // 0x008C6E5C __SEH_prolog_var
void security_check_cookie();                               // 0x008C6EFB __security_failure_stub (epilog call)
void lockit(Lockit *self, int mode);                          // 0x008B2F71 table_AAA538_set
void unlockit(Lockit *self);                                 // 0x008B2F99 table_AAA538_lookup
unsigned locale_id_value(void *id);                          // 0x00429740 locale::id::operator unsigned int
void *locale_getfacet(const Locale *loc, unsigned id);       // 0x00429780 locale::_Getfacet
// The body increments the refcount at [ecx+4] under the lock; the symbol
// map name (std_locale_dtor) contradicts that, so the role name is used.
void facet_incref(void *facet);                              // 0x00429BC0
void facet_register(void *facet);                            // 0x008B3008 std_facet_register
void bad_cast_ctor(void *exception, void *rtti);             // 0x008C6B16 thunk_bad_cast_ctor
void throw_exception(void *exception, void *throwInfo);      // 0x008C6E44 throw_exception_thunk
// ---------------------------------------------------------------------------
// Per-facet _Getcat entry points.  The symbol map calls each of them
// <facet>__vtable_init; the call site (int result compared with -1, then a
// bad_cast throw) reads as _Facet::_Getcat, so that is the declared role.
// ---------------------------------------------------------------------------
int getcat_num_get_a(void **facet, const Locale *loc);        // 0x008B3E79 num_get__vtable_init
int getcat_ctype_a(void **facet, const Locale *loc);        // 0x008B6FF3 ctype__vtable_init
int getcat_num_get_b(void **facet, const Locale *loc);        // 0x008B7102 num_get__vtable_init
int getcat_num_put_a(void **facet, const Locale *loc);        // 0x008B718C num_put__vtable_init
int getcat_numpunct_a(void **facet, const Locale *loc);        // 0x008B724D numpunct__vtable_init
int getcat_messages_a(void **facet, const Locale *loc);        // 0x008B72D7 messages__vtable_init
int getcat_money_get_a(void **facet, const Locale *loc);        // 0x008B7356 money_get__vtable_init
int getcat_money_put_a(void **facet, const Locale *loc);        // 0x008B73E0 money_put__vtable_init
int getcat_time_put_a(void **facet, const Locale *loc);        // 0x008B707A time_put__vtable_init
int getcat_codecvt_a(void **facet, const Locale *loc);        // 0x0074F640 codecvt__vtable_init
int getcat_num_get_c(void **facet, const Locale *loc);        // 0x008B746A num_get__vtable_init
int getcat_num_put_b(void **facet, const Locale *loc);        // 0x008B74F4 num_put__vtable_init
int getcat_numpunct_b(void **facet, const Locale *loc);        // 0x008B75AB numpunct__vtable_init
int getcat_messages_b(void **facet, const Locale *loc);        // 0x008B7635 messages__vtable_init
int getcat_money_get_b(void **facet, const Locale *loc);        // 0x008B76B4 money_get__vtable_init
int getcat_money_put_b(void **facet, const Locale *loc);        // 0x008B773E money_put__vtable_init
int getcat_time_put_b(void **facet, const Locale *loc);        // 0x008B77C8 time_put__vtable_init
int getcat_codecvt_b(void **facet, const Locale *loc);        // 0x008B6F69 codecvt__vtable_init
int getcat__Mpunct_a(void **facet, const Locale *loc);        // 0x008B86C3 _Mpunct__vtable_init
int getcat__Mpunct_b(void **facet, const Locale *loc);        // 0x008B8758 _Mpunct__vtable_init
int getcat_std_getcat_a(void **facet, const Locale *loc);        // 0x008B8853 std_getcat__vtable_init
int getcat__Mpunct_c(void **facet, const Locale *loc);        // 0x008B88D5 _Mpunct__vtable_init
int getcat__Mpunct_d(void **facet, const Locale *loc);        // 0x008B8997 _Mpunct__vtable_init
int getcat_std_getcat_b(void **facet, const Locale *loc);        // 0x008B8A8E std_getcat__vtable_init
int getcat_collate_a(void **facet, const Locale *loc);        // 0x008BF9F8 collate__vtable_init
int getcat_collate_b(void **facet, const Locale *loc);        // 0x008BFAAF collate__vtable_init
// ---------------------------------------------------------------------------
// Globals.  One cache pointer and one locale::id per instantiation, plus
// the SEH scope table and the bad_cast data words the template uses.
// ---------------------------------------------------------------------------
extern void *g_sehScopeTable_8F2900;          // 0x008F2900
extern void *g_badCastRtti_99F6D8;             // 0x0099F6D8
extern void *g_badCastThrowInfo_A326D4;        // 0x00A326D4
extern void *g_facetCache_AAA780;              // 0x00AAA780
extern void *g_facetId_AAA794;                 // 0x00AAA794
extern void *g_facetCache_AAA7E4;              // 0x00AAA7E4
extern void *g_facetId_AAA5C0;                 // 0x00AAA5C0
extern void *g_facetCache_AAA7E8;              // 0x00AAA7E8
extern void *g_facetId_AAA868;                 // 0x00AAA868
extern void *g_facetCache_AAA7EC;              // 0x00AAA7EC
extern void *g_facetId_AAA898;                 // 0x00AAA898
extern void *g_facetCache_AAA7F0;              // 0x00AAA7F0
extern void *g_facetId_AAA87C;                 // 0x00AAA87C
extern void *g_facetCache_AAA7F4;              // 0x00AAA7F4
extern void *g_facetId_AAA864;                 // 0x00AAA864
extern void *g_facetCache_AAA7F8;              // 0x00AAA7F8
extern void *g_facetId_AAA88C;                 // 0x00AAA88C
extern void *g_facetCache_AAA7FC;              // 0x00AAA7FC
extern void *g_facetId_AAA890;                 // 0x00AAA890
extern void *g_facetCache_AAA800;              // 0x00AAA800
extern void *g_facetId_AAA874;                 // 0x00AAA874
extern void *g_facetCache_AAA804;              // 0x00AAA804
extern void *g_facetId_AAA5B8;                 // 0x00AAA5B8
extern void *g_facetCache_AAA808;              // 0x00AAA808
extern void *g_facetId_AAA888;                 // 0x00AAA888
extern void *g_facetCache_AAA80C;              // 0x00AAA80C
extern void *g_facetId_AAA880;                 // 0x00AAA880
extern void *g_facetCache_AAA810;              // 0x00AAA810
extern void *g_facetId_AAA870;                 // 0x00AAA870
extern void *g_facetCache_AAA814;              // 0x00AAA814
extern void *g_facetId_AAA860;                 // 0x00AAA860
extern void *g_facetCache_AAA818;              // 0x00AAA818
extern void *g_facetId_AAA848;                 // 0x00AAA848
extern void *g_facetCache_AAA81C;              // 0x00AAA81C
extern void *g_facetId_AAA894;                 // 0x00AAA894
extern void *g_facetCache_AAA820;              // 0x00AAA820
extern void *g_facetId_AAA858;                 // 0x00AAA858
extern void *g_facetCache_AAA824;              // 0x00AAA824
extern void *g_facetId_AAA5B0;                 // 0x00AAA5B0
extern void *g_facetCache_AAA828;              // 0x00AAA828
extern void *g_facetId_AAA86C;                 // 0x00AAA86C
extern void *g_facetCache_AAA82C;              // 0x00AAA82C
extern void *g_facetId_AAA850;                 // 0x00AAA850
extern void *g_facetCache_AAA830;              // 0x00AAA830
extern void *g_facetId_AAA854;                 // 0x00AAA854
extern void *g_facetCache_AAA834;              // 0x00AAA834
extern void *g_facetId_AAA884;                 // 0x00AAA884
extern void *g_facetCache_AAA838;              // 0x00AAA838
extern void *g_facetId_AAA89C;                 // 0x00AAA89C
extern void *g_facetCache_AAA83C;              // 0x00AAA83C
extern void *g_facetId_AAA84C;                 // 0x00AAA84C
extern void *g_facetCache_AAA840;              // 0x00AAA840
extern void *g_facetId_AAA878;                 // 0x00AAA878
extern void *g_facetCache_AAA844;              // 0x00AAA844
extern void *g_facetId_AAA85C;                 // 0x00AAA85C
    }
}
