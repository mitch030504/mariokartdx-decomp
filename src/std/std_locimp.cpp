// ---------------------------------------------------------------------------
// std_locimp.cpp - _Locimp teardown shapes and small locale helpers (B04-std).
// ---------------------------------------------------------------------------
#include "std_locimp.h"
namespace mkdx {
    namespace stdx {
// Two-word handle equality: both words must match.
// @lift 008B2E19
// @this ecx   (the handle)
// @class LocaleHandle
// @extra 0x00 (the lift addresses it as [reg] with no displacement)
// @branches 2
// @indirect 0
bool locale_handle_equal(LocaleHandle *self, const LocaleHandle *other)
{
    if (self->refs != other->refs)          // +0x04
        return false;
    if (self->impl != other->impl)          // +0x00
        return false;
    return true;
}
// Walk the facet list and invoke each node's callback with (arg, self, data).
// @lift 008B2D1B
// @this edi   (the locimp, moved from ecx)
// @class Locimp
// @branches 1
// @indirect 1
void locimp_for_each_facet(Locimp *self, void *arg)
{
    FacetNode *node = self->facetList;               // +0x2C
    while (node) {
        node->callback(arg, self, node->data);       // call [node+0x08]
        node = node->next;
    }
}
// _Locimp destructor: notify facets with a null argument, then free both
// facet lists and clear their heads.
// @lift 008B2D42
// @this esi   (the locimp, moved from ecx)
// @class Locimp
// @branches 4
// @indirect 0
void locimp_dtor(Locimp *self)
{
    locimp_for_each_facet(self, 0);                  // 0x008B2D1B
    FacetNode *node = static_cast<FacetNode *>(self->list28);   // +0x28
    while (node) {
        FacetNode *next = node->next;
        operator_delete(node);                      // 0x00830D00
        node = next;
    }
    self->list28 = 0;
    node = self->facetList;                          // +0x2C
    while (node) {
        FacetNode *next = node->next;
        operator_delete(node);                      // 0x00830D00
        node = next;
    }
    self->facetList = 0;
}
// Release every facet of the table (decref, then deleting destructor through
// vtable slot 0), free the table array, all under the locale lock.
// @lift 008B30AF
// @this edi   (the facet table argument)
// @class FacetTable
// @branches 3
// @indirect 1
void facet_table_clear(FacetTable *self)
{
    seh_prolog(4, &g_ehHandler_8F1CF8);              // 0x008C6E5C (frame scaffolding)
    Lockit lock;
    lockit(&lock, 0);                               // 0x008B2F71
    unsigned i = self->count;                        // +0x0C
    while (i) {
        --i;
        void *facet = self->items[i];               // +0x08
        if (!facet)
            continue;
        void *object = locimp_decref(facet);         // 0x0042A080
        if (!object)
            continue;
        void **vtable = *static_cast<void ***>(object);
        reinterpret_cast<void (*)(void *, int)>(vtable[0])(object, 1);
    }
    crt_free(self->items);                          // 0x008C6B1C
    unlockit(&lock);                                // 0x008B2F99
    security_check_cookie();                        // 0x008C6EFB
}
// _Locinfo constructor: take the current locale name, build the lock at +0x14
// and initialise the rest through 0x008B3DBC.
// @lift 008B4313
// @this esi   (the _Locinfo object; first stack argument)
// @class Locinfo
// @extra 0x14 (reached through lea, not a load/store)
// @branches 1
// @indirect 0
void locinfo_ctor(Locinfo *self, const char *name, int category)
{
    const char *current = thunk_setlocale(0, 0);     // 0x008C6B52
    if (!current)
        current = g_defaultLocaleName_99CEA0;       // 0x0099CEA0
    uses_crt(&self->lock, current);                  // 0x0074F790 (this = self+0x14)
    runtime_error_vtable_init(self, category, reinterpret_cast<int>(name)); // 0x008B3DBC
}
// Fetch the locale's name table and store it through out; returns out.
// @lift 008B5EFB
// @this ecx   (the locale)
// @class LocaleRef
// @branches 0
// @indirect 0
void *gettnames(LocaleRef *self, void **out)
{
    void *names = thunk_gettnames(self);             // 0x008C6FC0
    *out = names;
    return out;
}
    }
}
