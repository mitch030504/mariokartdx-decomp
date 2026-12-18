#pragma once
#include "std_common.h"
namespace mkdx {
    namespace stdx {
struct locale;   // MSVC std::locale (opaque)
// std::_Mpunct<char> - the moneypunct<char> facet, as far as the lifts show.
// The class is identified by its vtable family (0x00944BE0/0x00944CB0/
// 0x00944FC0) and the accessor behaviour (char and string members, an int
// field); individual member roles are LIKELY, marked per field.
struct _Mpunct {
    std::uint8_t pad00[0x08];   // +0x00..+0x07  locale::facet base
    void *field08;             // +0x08  released by the destructor helper
    std::uint16_t pair0C;      // +0x0C  two char fields (returned as a word)
    std::uint16_t pair0E;      // +0x0E  two char fields (returned as a word)
    void *str10Data;           // +0x10  first word of a string member
    void *str14Data;           // +0x14  first word of a string member
    void *str18Data;           // +0x18  first word of a string member
    std::int32_t field1C;      // +0x1C  int field returned by an accessor
    std::int32_t field20;      // +0x20  int field written by a setter
};
// std::basic_string<wchar_t> prefix used by the 0x008BAE9A/0x008BDE78 pair.
struct wstring {
    std::uint8_t pad00[0x10];   // +0x00..+0x0F  small buffer and size word
    std::uint32_t length;      // +0x10
    std::uint32_t capacity;    // +0x14
};
// Out-of-batch helpers (see state/externals.tsv).
extern void *const g_vt_944734;                         // 0x00944734
extern void *const g_vt_944BE0;                         // 0x00944BE0
extern void *const g_vt_944CB0;                         // 0x00944CB0
extern void *const g_vt_944E04;                         // 0x00944E04
extern void *const g_vt_944E30;                         // 0x00944E30
extern void *const g_vt_944E80;                         // 0x00944E80
extern void *const g_vt_944EAC;                         // 0x00944EAC
extern void *const g_vt_944FC0;                         // 0x00944FC0
extern void *const g_vt_944FF8;                         // 0x00944FF8
extern void *const g_vt_945024;                         // 0x00945024
extern void lockit_init(int kind);                      // 0x008C6E5C
extern void lockit_done(int kind);                      // 0x008C6EFB
extern void locale_tmp_ctor(void *out, void *facet);    // 0x00429990
extern void locale_tmp_dtor(void *tmp);                 // 0x00429A60
extern void _Mpunct_ctor(_Mpunct *self, void *tmp, int count); // 0x008B6D13
extern void string_copy_ctor(void *dst, const void *src); // 0x004100B0
extern int wstring_range_check(const wchar_t *src);     // 0x008B68C3
extern std::size_t wcslen_probe(const wchar_t *src);    // 0x008C6FC6
extern void wstring_assign_range(wstring *self, std::size_t off, std::size_t n); // 0x008BADFD
extern int wstring_grow(wstring *self, std::size_t n, int pad); // 0x008B8FB4
extern void string_copy_ctor_b(void *dst, const void *src); // 0x00404CA0
extern void mpunct_ctor_arg(void *self);                // 0x008C32D8
// In-batch functions, in VA order.
void _Mpunct_release_members(_Mpunct *self);            // 0x008B603A
std::int32_t _Mpunct_get_1C(_Mpunct *self);              // 0x008B6769
void _Mpunct_set_20(_Mpunct *self, std::int32_t v);      // 0x008B676D
std::uint16_t _Mpunct_get_0C(_Mpunct *self);             // 0x008B7216
std::uint16_t _Mpunct_get_0E(_Mpunct *self);             // 0x008B721B
void *_Mpunct_deleting_dtor_A(_Mpunct *self, unsigned int flags); // 0x008B8696
void _Mpunct_make_A(_Mpunct **ptr, const locale *loc);   // 0x008B86C3
void _Mpunct_make_B(_Mpunct **ptr, const locale *loc);   // 0x008B8758
void _Mpunct_make_C(_Mpunct **ptr, const locale *loc);   // 0x008B88D5
void *_Mpunct_deleting_dtor_B(_Mpunct *self, unsigned int flags); // 0x008B896A
void _Mpunct_make_D(_Mpunct **ptr, const locale *loc);   // 0x008B8997
wstring *wstring_assign(wstring *self, const wchar_t *src, std::size_t count); // 0x008BAE9A
wstring *wstring_ctor(wstring *self, const wchar_t *src); // 0x008BDE78
void *_Mpunct_getStr10(_Mpunct *self, void *result);     // 0x008BEB20
void *_Mpunct_getStr14(_Mpunct *self, void *result);     // 0x008BEB3C
void *_Mpunct_getStr18(_Mpunct *self, void *result);     // 0x008BEB58
void *_Mpunct_getStr18b(_Mpunct *self, void *result);    // 0x008BEB74
void *_Mpunct_getStr10B(_Mpunct *self, void *result);    // 0x008BF821
void *_Mpunct_getStr14B(_Mpunct *self, void *result);    // 0x008BF83D
void *_Mpunct_getStr18B(_Mpunct *self, void *result);    // 0x008BF859
void *_Mpunct_deleting_dtor_C(_Mpunct *self, unsigned int flags); // 0x008C324E
void _Mpunct_make_E(_Mpunct **ptr, const locale *loc);   // 0x008C391F
void _Mpunct_make_F(_Mpunct **ptr, const locale *loc);   // 0x008C39B4
    }
}
