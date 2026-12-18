#include "numpunct.h"
#include <cstring>
namespace mkdx {
    namespace stdx {
// @lift 004BD0B0
// @this ecx
// @class numpunct_facet
// @branches 0
// @indirect 0
char numpunct_get_0C(numpunct_facet *self)
{
    return static_cast<char>(self->byte0C);   // +0x0C
}
// @lift 004BD0C0
// @this ecx
// @class numpunct_facet
// @branches 0
// @indirect 0
char numpunct_get_0D(numpunct_facet *self)
{
    return static_cast<char>(self->byte0D);   // +0x0D
}
// Copies the C string at +0x08 into a fresh string `dst` (the lift sets
// _Myres=0xF, _Mysize=0, buffer[0]=0, measures the source with a byte scan and
// calls the string assign helper).  ret 4: thiscall with one argument.
// @lift 004BD0D0
// @this ecx   (the member string is read directly from ecx)
// @class numpunct_facet
// @branches 1
// @indirect 0
msvc_string *numpunct_copy_str08(numpunct_facet *self, msvc_string *dst)
{
    const char *src = self->str08;          // +0x08
    dst->res = 0xF;                        // +0x14
    dst->size = 0;                         // +0x10
    dst->first = '\0';                     // +0x00
    std::size_t n = std::strlen(src);       // the lift's scan-until-NUL loop
    std_string_assign(dst, src, n);         // 0x00404BA0
    return dst;
}
// Same shape as numpunct_copy_str08, source at +0x10.
// @lift 004BD120
// @this ecx
// @class numpunct_facet
// @branches 1
// @indirect 0
msvc_string *numpunct_copy_str10(numpunct_facet *self, msvc_string *dst)
{
    const char *src = self->str10;          // +0x10
    dst->res = 0xF;                        // +0x14
    dst->size = 0;                         // +0x10
    dst->first = '\0';                     // +0x00
    std::size_t n = std::strlen(src);
    std_string_assign(dst, src, n);         // 0x00404BA0
    return dst;
}
// Same shape as numpunct_copy_str08, source at +0x14.
// @lift 004BD170
// @this ecx
// @class numpunct_facet
// @branches 1
// @indirect 0
msvc_string *numpunct_copy_str14(numpunct_facet *self, msvc_string *dst)
{
    const char *src = self->str14;          // +0x14
    dst->res = 0xF;                        // +0x14
    dst->size = 0;                         // +0x10
    dst->first = '\0';                     // +0x00
    std::size_t n = std::strlen(src);
    std_string_assign(dst, src, n);         // 0x00404BA0
    return dst;
}
// Deleting destructor, vtable family A (0x00944958).  Frees the three pointer
// members through the operator-delete entry [0x00943480], accounts for them
// in the live-block counter, then runs the usual flag-bit-0 delete of `this`.
// ret 4.
// @lift 004BD1C0
// @this ecx   (copied to esi; the checker cannot track that, hence @extra)
// @class numpunct_facet
// @branches 1
// @indirect 4
// @extra 0x08,0x10,0x14 (accessed through esi = ecx after the prologue)
void *numpunct_deleting_dtor_A(numpunct_facet *self, unsigned int flags)
{
    *reinterpret_cast<void **>(self) = reinterpret_cast<void *>(0x00944958);
    g_opDelete(self->str08);               // +0x08, call [0x00943480]
    g_opDelete(self->str10);               // +0x10
    char *p14 = self->str14;                // +0x14
    g_liveBlockCount -= 3;                  // 0x00EAF02C
    g_opDelete(p14);
    *reinterpret_cast<void **>(self) = reinterpret_cast<void *>(0x00944734);
    if (flags & 1u) {
        --g_liveBlockCount;                // 0x00EAF02C
        g_opDelete(self);                  // call [0x00943480]
    }
    return self;
}
// Facet factory, vtable family A (0x00944958).  Same skeleton as the
// _Mpunct/messages factories, but without a _Lockit, and the facet
// constructor 0x004BDD10 is called with the locale temporary and count 1.
// The pushed `eax` is the return of locale_tmp_ctor (LIKELY the temporary,
// as in the _Mpunct group).  The SEH frame (cookie 0x00A57ABC) is scaffolding.
// @lift 004BDC40
// @this -   (cdecl: [ebp+8] = numpunct_facet**, [ebp+0xC] = const locale*)
// @branches 5
// @indirect 0
void numpunct_make_A(numpunct_facet **pptr, const void *loc)
{
    if (pptr != nullptr && *pptr == nullptr) {
        numpunct_facet *obj = static_cast<numpunct_facet *>(operator_new(0x18)); // 0x00830CA0
        if (obj != nullptr) {
            void *locimp = *static_cast<void *const *>(loc);
            void *facet = *reinterpret_cast<void **>(static_cast<char *>(locimp) + 0x18);
            if (facet == nullptr)
                facet = static_cast<char *>(locimp) + 0x1C;
            char tmp[0x20];
            locale_tmp_ctor(tmp, facet);            // 0x00429990
            obj->refs = 0;                          // +0x04
            obj->vptr = reinterpret_cast<void *>(0x00944958);
            numpunct_ctor_004BDD10(obj, tmp, 1);     // 0x004BDD10
            *pptr = obj;
            locale_tmp_dtor(tmp);                   // 0x00429A60
        } else {
            *pptr = nullptr;
        }
    }
}
// Releases the three pointer members.  thiscall, no flags.
// @lift 008B6018
// @this ecx   (copied to esi; the checker cannot track that, hence @extra)
// @class numpunct_facet
// @branches 0
// @indirect 0
// @extra 0x08,0x10,0x14 (accessed through esi = ecx after the prologue)
void numpunct_release_members(numpunct_facet *self)
{
    operator_delete(self->str08);          // +0x08, 0x00830D00
    operator_delete(self->str10);          // +0x10
    operator_delete(self->str14);          // +0x14
}
// Deleting destructor, vtable family B (0x00944DCC).  ret 4.
// @lift 008B7220
// @this ecx   (copied to esi)
// @class numpunct_facet
// @branches 1
// @indirect 0
void *numpunct_deleting_dtor_B(numpunct_facet *self, unsigned int flags)
{
    *reinterpret_cast<void **>(self) = reinterpret_cast<void *>(0x00944DCC);
    numpunct_release_members(self);        // 0x008B6018
    *reinterpret_cast<void **>(self) = reinterpret_cast<void *>(0x00944734);
    if (flags & 1u)
        operator_delete(self);             // 0x00830D00
    return self;
}
// Facet factory, vtable family B (0x00944DCC).  _Lockit kind 4; the facet
// constructor 0x008B69AF is called with the locale temporary and count 1.
// @lift 008B724D
// @this -   (cdecl: [ebp+8] = numpunct_facet**, [ebp+0xC] = const locale*)
// @branches 5
// @indirect 0
void numpunct_make_B(numpunct_facet **pptr, const void *loc)
{
    lockit_init(0x28);                                    // 0x008C6E5C
    if (pptr != nullptr && *pptr == nullptr) {
        numpunct_facet *obj = static_cast<numpunct_facet *>(operator_new(0x18)); // 0x00830CA0
        if (obj != nullptr) {
            void *locimp = *static_cast<void *const *>(loc);
            void *facet = *reinterpret_cast<void **>(static_cast<char *>(locimp) + 0x18);
            if (facet == nullptr)
                facet = static_cast<char *>(locimp) + 0x1C;
            char tmp[0x20];
            locale_tmp_ctor(tmp, facet);            // 0x00429990
            obj->refs = 0;                          // +0x04
            obj->vptr = reinterpret_cast<void *>(0x00944DCC);
            numpunct_ctor_008B69AF(obj, tmp, 1);     // 0x008B69AF
            *pptr = obj;
            locale_tmp_dtor(tmp);                   // 0x00429A60
        } else {
            *pptr = nullptr;
        }
    }
    lockit_done(4);                                       // 0x008C6EFB (kind in eax)
}
// Deleting destructor, vtable family C (0x00944DE8).  ret 4.
// @lift 008B757E
// @this ecx   (copied to esi)
// @class numpunct_facet
// @branches 1
// @indirect 0
void *numpunct_deleting_dtor_C(numpunct_facet *self, unsigned int flags)
{
    *reinterpret_cast<void **>(self) = reinterpret_cast<void *>(0x00944DE8);
    numpunct_release_members(self);        // 0x008B6018
    *reinterpret_cast<void **>(self) = reinterpret_cast<void *>(0x00944734);
    if (flags & 1u)
        operator_delete(self);             // 0x00830D00
    return self;
}
// Facet factory, vtable family C (0x00944DE8); identical skeleton to B.
// @lift 008B75AB
// @this -   (cdecl: [ebp+8] = numpunct_facet**, [ebp+0xC] = const locale*)
// @branches 5
// @indirect 0
void numpunct_make_C(numpunct_facet **pptr, const void *loc)
{
    lockit_init(0x28);                                    // 0x008C6E5C
    if (pptr != nullptr && *pptr == nullptr) {
        numpunct_facet *obj = static_cast<numpunct_facet *>(operator_new(0x18)); // 0x00830CA0
        if (obj != nullptr) {
            void *locimp = *static_cast<void *const *>(loc);
            void *facet = *reinterpret_cast<void **>(static_cast<char *>(locimp) + 0x18);
            if (facet == nullptr)
                facet = static_cast<char *>(locimp) + 0x1C;
            char tmp[0x20];
            locale_tmp_ctor(tmp, facet);            // 0x00429990
            obj->refs = 0;                          // +0x04
            obj->vptr = reinterpret_cast<void *>(0x00944DE8);
            numpunct_ctor_008B69AF(obj, tmp, 1);     // 0x008B69AF
            *pptr = obj;
            locale_tmp_dtor(tmp);                   // 0x00429A60
        } else {
            *pptr = nullptr;
        }
    }
    lockit_done(4);                                       // 0x008C6EFB
}
    }
}
