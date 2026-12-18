#pragma once
#include "cont_common.h"
namespace mkdx {
    namespace stdx {
// std::numpunct<char>-family facet, as far as the lifts show.  Vtable families
// 0x00944958, 0x00944DCC and 0x00944DE8; the identity comes from those
// families only.  0x18 bytes: facet base (vptr, refcount) plus three
// pointer-sized members and two bytes.
struct numpunct_facet {
    void *vptr;               // +0x00  vtable
    std::int32_t refs;        // +0x04  reference count
    char *str08;              // +0x08  C string (strlen'd by the copy accessors)
    std::uint8_t byte0C;      // +0x0C  char member
    std::uint8_t byte0D;      // +0x0D  char member
    char *str10;              // +0x10  C string
    char *str14;              // +0x14  C string
};
// Callees in other groups (facet constructors; role LIKELY from the
// locale-temporary + vptr-install + size arguments).
extern void numpunct_ctor_004BDD10(void *self, void *tmp, int count); // 0x004BDD10
extern void numpunct_ctor_008B69AF(void *self, void *tmp, int count); // 0x008B69AF
// In-batch functions, in VA order.
char numpunct_get_0C(numpunct_facet *self);                  // 0x004BD0B0
char numpunct_get_0D(numpunct_facet *self);                  // 0x004BD0C0
msvc_string *numpunct_copy_str08(numpunct_facet *self, msvc_string *dst); // 0x004BD0D0
msvc_string *numpunct_copy_str10(numpunct_facet *self, msvc_string *dst); // 0x004BD120
msvc_string *numpunct_copy_str14(numpunct_facet *self, msvc_string *dst); // 0x004BD170
void *numpunct_deleting_dtor_A(numpunct_facet *self, unsigned int flags); // 0x004BD1C0
void numpunct_make_A(numpunct_facet **pptr, const void *loc); // 0x004BDC40
void numpunct_release_members(numpunct_facet *self);          // 0x008B6018
void *numpunct_deleting_dtor_B(numpunct_facet *self, unsigned int flags); // 0x008B7220
void numpunct_make_B(numpunct_facet **pptr, const void *loc); // 0x008B724D
void *numpunct_deleting_dtor_C(numpunct_facet *self, unsigned int flags); // 0x008B757E
void numpunct_make_C(numpunct_facet **pptr, const void *loc); // 0x008B75AB
    }
}
