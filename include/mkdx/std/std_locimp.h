#pragma once
// ---------------------------------------------------------------------------
// std_locimp.h - locale implementation object (_Locimp) teardown shapes and
// the small locale helpers around them (B04-std).
// ---------------------------------------------------------------------------
#include <cstdint>
namespace mkdx {
    namespace stdx {
// Stack guard passed to lockit/unlockit (the _Lockit object).
struct Lockit {
    void *prev;                                    // +0x00
};
// One node of the locale facet list: intrusive singly linked list.
struct FacetNode {
    FacetNode *next;                               // +0x00
    void *data;                                    // +0x04
    void (*callback)(void *, void *, void *);       // +0x08
};
// The locale implementation object.  Only the members the reconstructed
// bodies touch are named.
class Locimp {
public:
    void *reserved_0[10];
    void *list28;                                  // +0x28
    FacetNode *facetList;                          // +0x2C
};
// A two-word locale handle compared by operator_equal (role LIKELY).
class LocaleHandle {
public:
    void *impl;                                    // +0x00
    void *refs;                                    // +0x04
};
// Facet table cleared by facet_table_clear.
class FacetTable {
public:
    char reserved_0[0x08];
    void **items;                                  // +0x08
    unsigned count;                                // +0x0C
};
// The locale object of gettnames.
class LocaleRef {
public:
    void *impl;                                    // +0x00
};
// _Locinfo-shaped object built by locinfo_ctor.
class Locinfo {
public:
    char reserved_0[0x14];
    void *lock;                                    // +0x14
};
// Shared helpers.
void seh_prolog(int scopeSize, void *scopeTable);            // 0x008C6E5C __SEH_prolog_var
void security_check_cookie();                               // 0x008C6EFB
void lockit(Lockit *self, int mode);                          // 0x008B2F71
void unlockit(Lockit *self);                                 // 0x008B2F99
void *locimp_decref(void *facet);                            // 0x0042A080 std_locimp_decref
void crt_free(void *ptr);                                    // 0x008C6B1C thunk_free
void operator_delete(void *ptr);                             // 0x00830D00
void *thunk_gettnames(void *locale);                         // 0x008C6FC0
const char *thunk_setlocale(int category, const char *name); // 0x008C6B52
void uses_crt(void *self, const char *name);                 // 0x0074F790
void runtime_error_vtable_init(void *self, int a2, int a3);  // 0x008B3DBC
extern void *g_ehHandler_8F1CF8;                // 0x008F1CF8
extern const char *g_defaultLocaleName_99CEA0; // 0x0099CEA0
bool locale_handle_equal(LocaleHandle *self, const LocaleHandle *other);
void locimp_for_each_facet(Locimp *self, void *arg);
void locimp_dtor(Locimp *self);
void facet_table_clear(FacetTable *self);
void locinfo_ctor(Locinfo *self, const char *name, int category);
void *gettnames(LocaleRef *self, void **out);
    }
}
