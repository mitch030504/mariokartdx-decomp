#include "_Mpunct.h"
namespace mkdx {
    namespace stdx {
// Releases the four member pointers of the facet.  The lift calls 0x00830D00
// on [esi+8], [esi+0x10], [esi+0x14] and [esi+0x18]; esi is ecx (this).
// @lift 008B603A
// @this ecx   (copied to esi; the checker cannot track that, hence @extra)
// @class _Mpunct
// @branches 0
// @indirect 0
// @extra 0x08,0x10,0x14,0x18 (accessed through esi = ecx after the prologue)
void _Mpunct_release_members(_Mpunct *self)
{
    operator_delete(self->field08);     // 0x00830D00
    operator_delete(self->str10Data);   // 0x00830D00
    operator_delete(self->str14Data);   // 0x00830D00
    operator_delete(self->str18Data);   // 0x00830D00
}
// @lift 008B6769
// @this ecx
// @class _Mpunct
// @branches 0
// @indirect 0
std::int32_t _Mpunct_get_1C(_Mpunct *self)
{
    return self->field1C;               // +0x1C
}
// Setter of the int field at +0x20 (ret 4: one stack argument).
// @lift 008B676D
// @this ecx
// @class _Mpunct
// @branches 0
// @indirect 0
void _Mpunct_set_20(_Mpunct *self, std::int32_t v)
{
    self->field20 = v;                  // +0x20
}
// @lift 008B7216
// @this ecx
// @class _Mpunct
// @branches 0
// @indirect 0
std::uint16_t _Mpunct_get_0C(_Mpunct *self)
{
    return self->pair0C;                // +0x0C (word load: two char fields)
}
// @lift 008B721B
// @this ecx
// @class _Mpunct
// @branches 0
// @indirect 0
std::uint16_t _Mpunct_get_0E(_Mpunct *self)
{
    return self->pair0E;                // +0x0E (word load: two char fields)
}
// Deleting destructor, vtable family A.
// @lift 008B8696
// @this ecx   (copied to esi)
// @class _Mpunct
// @branches 1
// @indirect 0
void *_Mpunct_deleting_dtor_A(_Mpunct *self, unsigned int flags)
{
    *reinterpret_cast<void **>(self) = g_vt_944BE0;   // 0x00944BE0
    _Mpunct_release_members(self);                     // 0x008B603A
    bool del = (flags & 1u) != 0;
    *reinterpret_cast<void **>(self) = g_vt_944734;   // 0x00944734
    if (del)
        operator_delete(self);                        // 0x00830D00
    return self;
}
// Facet factory: _Lockit(3), and if the slot exists and is empty, allocate
// 0x34 bytes, build the facet from the locale's facet pointer and store it.
// The bits after construction are the MSVC string-pattern arguments.
// @lift 008B86C3
// @this -   (cdecl: [ebp+8] = _Mpunct**, [ebp+0xC] = const locale*)
// @branches 5
// @indirect 0
void _Mpunct_make_A(_Mpunct **ptr, const locale *loc)
{
    lockit_init(0x28);                                      // 0x008C6E5C
    if (ptr != nullptr && *ptr == nullptr) {
        _Mpunct *obj = static_cast<_Mpunct *>(operator_new(0x34)); // 0x00830CA0
        try {
            if (obj != nullptr) {
                void *locimp = *reinterpret_cast<void *const *>(loc);
                void *facet = *reinterpret_cast<void **>(static_cast<char *>(locimp) + 0x18);
                if (facet == nullptr)
                    facet = static_cast<char *>(locimp) + 0x1C;
                char tmp[0x20];
                locale_tmp_ctor(tmp, facet);             // 0x00429990
                try {
                    *reinterpret_cast<int *>(reinterpret_cast<char *>(obj) + 0x04) = 0;
                    *reinterpret_cast<void **>(obj) = g_vt_944BE0;   // 0x00944BE0
                    *reinterpret_cast<char *>(reinterpret_cast<char *>(obj) + 0x28) = 0;
                    _Mpunct_ctor(obj, tmp, 1);           // 0x008B6D13
                    *reinterpret_cast<void **>(obj) = g_vt_944E04;   // 0x00944E04
                } catch (...) {
                    locale_tmp_dtor(tmp);               // 0x00429A60
                    throw;
                }
                locale_tmp_dtor(tmp);                   // 0x00429A60
            }
            *ptr = obj;
        } catch (...) {
            // the unwind handler (out of line, 0x008F2946) releases obj
            throw;
        }
    }
    lockit_done(3);                                         // 0x008C6EFB (argument in eax)
}
// Facet factory, variant B (final vtable 0x00944E30).
// @lift 008B8758
// @this -   (cdecl: [ebp+8] = _Mpunct**, [ebp+0xC] = const locale*)
// @branches 5
// @indirect 0
void _Mpunct_make_B(_Mpunct **ptr, const locale *loc)
{
    lockit_init(0x28);                                      // 0x008C6E5C
    if (ptr != nullptr && *ptr == nullptr) {
        _Mpunct *obj = static_cast<_Mpunct *>(operator_new(0x34)); // 0x00830CA0
        try {
            if (obj != nullptr) {
                void *locimp = *reinterpret_cast<void *const *>(loc);
                void *facet = *reinterpret_cast<void **>(static_cast<char *>(locimp) + 0x18);
                if (facet == nullptr)
                    facet = static_cast<char *>(locimp) + 0x1C;
                char tmp[0x20];
                locale_tmp_ctor(tmp, facet);             // 0x00429990
                try {
                    *reinterpret_cast<int *>(reinterpret_cast<char *>(obj) + 0x04) = 0;
                    *reinterpret_cast<void **>(obj) = g_vt_944BE0;   // 0x00944BE0
                    *reinterpret_cast<char *>(reinterpret_cast<char *>(obj) + 0x28) = 0;
                    _Mpunct_ctor(obj, tmp, 1);           // 0x008B6D13
                    *reinterpret_cast<void **>(obj) = g_vt_944E30;   // 0x00944E30
                } catch (...) {
                    locale_tmp_dtor(tmp);               // 0x00429A60
                    throw;
                }
                locale_tmp_dtor(tmp);                   // 0x00429A60
            }
            *ptr = obj;
        } catch (...) {
            // the unwind handler (out of line, 0x008F2946) releases obj
            throw;
        }
    }
    lockit_done(3);                                         // 0x008C6EFB
}
// Facet factory, variant C (vtable family 0x00944CB0, final 0x00944E80).
// @lift 008B88D5
// @this -   (cdecl: [ebp+8] = _Mpunct**, [ebp+0xC] = const locale*)
// @branches 5
// @indirect 0
void _Mpunct_make_C(_Mpunct **ptr, const locale *loc)
{
    lockit_init(0x28);                                      // 0x008C6E5C
    if (ptr != nullptr && *ptr == nullptr) {
        _Mpunct *obj = static_cast<_Mpunct *>(operator_new(0x34)); // 0x00830CA0
        try {
            if (obj != nullptr) {
                void *locimp = *reinterpret_cast<void *const *>(loc);
                void *facet = *reinterpret_cast<void **>(static_cast<char *>(locimp) + 0x18);
                if (facet == nullptr)
                    facet = static_cast<char *>(locimp) + 0x1C;
                char tmp[0x20];
                locale_tmp_ctor(tmp, facet);             // 0x00429990
                try {
                    *reinterpret_cast<int *>(reinterpret_cast<char *>(obj) + 0x04) = 0;
                    *reinterpret_cast<void **>(obj) = g_vt_944CB0;   // 0x00944CB0
                    *reinterpret_cast<char *>(reinterpret_cast<char *>(obj) + 0x28) = 0;
                    _Mpunct_ctor(obj, tmp, 1);           // 0x008B6D13
                    *reinterpret_cast<void **>(obj) = g_vt_944E80;   // 0x00944E80
                } catch (...) {
                    locale_tmp_dtor(tmp);               // 0x00429A60
                    throw;
                }
                locale_tmp_dtor(tmp);                   // 0x00429A60
            }
            *ptr = obj;
        } catch (...) {
            // the unwind handler (out of line, 0x008F2946) releases obj
            throw;
        }
    }
    lockit_done(3);                                         // 0x008C6EFB
}
// Deleting destructor, vtable family B.
// @lift 008B896A
// @this ecx   (copied to esi)
// @class _Mpunct
// @branches 1
// @indirect 0
void *_Mpunct_deleting_dtor_B(_Mpunct *self, unsigned int flags)
{
    *reinterpret_cast<void **>(self) = g_vt_944CB0;   // 0x00944CB0
    _Mpunct_release_members(self);                     // 0x008B603A
    bool del = (flags & 1u) != 0;
    *reinterpret_cast<void **>(self) = g_vt_944734;   // 0x00944734
    if (del)
        operator_delete(self);                        // 0x00830D00
    return self;
}
// Facet factory, variant D (final vtable 0x00944EAC).
// @lift 008B8997
// @this -   (cdecl: [ebp+8] = _Mpunct**, [ebp+0xC] = const locale*)
// @branches 5
// @indirect 0
void _Mpunct_make_D(_Mpunct **ptr, const locale *loc)
{
    lockit_init(0x28);                                      // 0x008C6E5C
    if (ptr != nullptr && *ptr == nullptr) {
        _Mpunct *obj = static_cast<_Mpunct *>(operator_new(0x34)); // 0x00830CA0
        try {
            if (obj != nullptr) {
                void *locimp = *reinterpret_cast<void *const *>(loc);
                void *facet = *reinterpret_cast<void **>(static_cast<char *>(locimp) + 0x18);
                if (facet == nullptr)
                    facet = static_cast<char *>(locimp) + 0x1C;
                char tmp[0x20];
                locale_tmp_ctor(tmp, facet);             // 0x00429990
                try {
                    *reinterpret_cast<int *>(reinterpret_cast<char *>(obj) + 0x04) = 0;
                    *reinterpret_cast<void **>(obj) = g_vt_944CB0;   // 0x00944CB0
                    *reinterpret_cast<char *>(reinterpret_cast<char *>(obj) + 0x28) = 0;
                    _Mpunct_ctor(obj, tmp, 1);           // 0x008B6D13
                    *reinterpret_cast<void **>(obj) = g_vt_944EAC;   // 0x00944EAC
                } catch (...) {
                    locale_tmp_dtor(tmp);               // 0x00429A60
                    throw;
                }
                locale_tmp_dtor(tmp);                   // 0x00429A60
            }
            *ptr = obj;
        } catch (...) {
            // the unwind handler (out of line, 0x008F2946) releases obj
            throw;
        }
    }
    lockit_done(3);                                         // 0x008C6EFB
}
// basic_string<wchar_t>::assign(const wchar_t *src, size_t count).
// Handles the overlapping case (src inside our own buffer) by copying through
// an index computed from the element size (sar 1 => 2-byte elements).
// @lift 008BAE9A
// @this ecx   (copied to esi; the checker cannot track that, hence @extra)
// @class wstring
// @branches 5
// @indirect 0
// @extra 0x10,0x14 (accessed through esi = ecx after the prologue)
wstring *wstring_assign(wstring *self, const wchar_t *src, std::size_t count)
{
    if (wstring_range_check(src) != 0) {                          // 0x008B68C3
        const wchar_t *data = self->capacity >= 8
            ? *reinterpret_cast<const wchar_t **>(self)
            : reinterpret_cast<const wchar_t *>(self);
        std::ptrdiff_t offset = (src - data) >> 1;
        wstring_assign_range(self, static_cast<std::size_t>(offset), count); // 0x008BADFD
    } else if (wstring_grow(self, count, 0) != 0) {               // 0x008B8FB4
        wchar_t *data = self->capacity >= 8
            ? *reinterpret_cast<wchar_t **>(self)
            : reinterpret_cast<wchar_t *>(self);
        std::size_t bytes = count + count;
        memcpy_wide(data, src, bytes);                            // 0x008C6E50
        self->length = static_cast<std::uint32_t>(count);
        data[count] = L'\0';
    }
    return self;
}
// basic_string<wchar_t> constructor from a C string: empty SSO state
// (length 0, capacity 7, first element L'\0') then assign(src, wcslen(src)).
// @lift 008BDE78
// @this ecx   (copied to esi; the checker cannot track that, hence @extra)
// @class wstring
// @branches 0
// @indirect 0
// @extra 0x10,0x14 (accessed through esi = ecx after the prologue)
wstring *wstring_ctor(wstring *self, const wchar_t *src)
{
    self->length = 0;                                            // +0x10
    self->capacity = 7;                                          // +0x14
    *reinterpret_cast<wchar_t *>(self) = L'\0';
    std::size_t n = wcslen_probe(src);                            // 0x008C6FC6
    return wstring_assign(self, src, n);                          // 0x008BAE9A
}
// String accessors: return the member string by value into the caller's
// buffer ([ebp+8], also returned).  The first family copies through
// 0x004100B0 (string copy ctor).
// @lift 008BEB20
// @this ecx
// @class _Mpunct
// @branches 0
// @indirect 0
void *_Mpunct_getStr10(_Mpunct *self, void *result)
{
    string_copy_ctor_b(result, self->field08);                   // 0x00404CA0
    return result;
}
// @lift 008BEB3C
// @this ecx
// @class _Mpunct
// @branches 0
// @indirect 0
void *_Mpunct_getStr14(_Mpunct *self, void *result)
{
    string_copy_ctor(result, self->str10Data);                   // 0x004100B0
    return result;
}
// @lift 008BEB58
// @this ecx
// @class _Mpunct
// @branches 0
// @indirect 0
void *_Mpunct_getStr18(_Mpunct *self, void *result)
{
    string_copy_ctor(result, self->str14Data);                   // 0x004100B0
    return result;
}
// @lift 008BEB74
// @this ecx
// @class _Mpunct
// @branches 0
// @indirect 0
void *_Mpunct_getStr18b(_Mpunct *self, void *result)
{
    string_copy_ctor(result, self->str18Data);                   // 0x004100B0
    return result;
}
// Second accessor family: builds a fresh wstring from the member through
// 0x008BDE78.
// @lift 008BF821
// @this ecx
// @class _Mpunct
// @branches 0
// @indirect 0
void *_Mpunct_getStr10B(_Mpunct *self, void *result)
{
    return wstring_ctor(static_cast<wstring *>(result), static_cast<const wchar_t *>(self->str10Data)); // 0x008BDE78
}
// @lift 008BF83D
// @this ecx
// @class _Mpunct
// @branches 0
// @indirect 0
void *_Mpunct_getStr14B(_Mpunct *self, void *result)
{
    return wstring_ctor(static_cast<wstring *>(result), static_cast<const wchar_t *>(self->str14Data)); // 0x008BDE78
}
// @lift 008BF859
// @this ecx
// @class _Mpunct
// @branches 0
// @indirect 0
void *_Mpunct_getStr18B(_Mpunct *self, void *result)
{
    return wstring_ctor(static_cast<wstring *>(result), static_cast<const wchar_t *>(self->str18Data)); // 0x008BDE78
}
// Deleting destructor, vtable family C.
// @lift 008C324E
// @this ecx   (copied to esi)
// @class _Mpunct
// @branches 1
// @indirect 0
void *_Mpunct_deleting_dtor_C(_Mpunct *self, unsigned int flags)
{
    *reinterpret_cast<void **>(self) = g_vt_944FC0;   // 0x00944FC0
    _Mpunct_release_members(self);                     // 0x008B603A
    bool del = (flags & 1u) != 0;
    *reinterpret_cast<void **>(self) = g_vt_944734;   // 0x00944734
    if (del)
        operator_delete(self);                        // 0x00830D00
    return self;
}
// Facet factory, variant E (vtable family 0x00944FC0, final 0x00944FF8).
// @lift 008C391F
// @this -   (cdecl: [ebp+8] = _Mpunct**, [ebp+0xC] = const locale*)
// @branches 5
// @indirect 0
void _Mpunct_make_E(_Mpunct **ptr, const locale *loc)
{
    lockit_init(0x28);                                      // 0x008C6E5C
    if (ptr != nullptr && *ptr == nullptr) {
        _Mpunct *obj = static_cast<_Mpunct *>(operator_new(0x34)); // 0x00830CA0
        try {
            if (obj != nullptr) {
                void *locimp = *reinterpret_cast<void *const *>(loc);
                void *facet = *reinterpret_cast<void **>(static_cast<char *>(locimp) + 0x18);
                if (facet == nullptr)
                    facet = static_cast<char *>(locimp) + 0x1C;
                char tmp[0x20];
                locale_tmp_ctor(tmp, facet);             // 0x00429990
                try {
                    *reinterpret_cast<int *>(reinterpret_cast<char *>(obj) + 0x04) = 0;
                    *reinterpret_cast<void **>(obj) = g_vt_944FC0;   // 0x00944FC0
                    *reinterpret_cast<char *>(reinterpret_cast<char *>(obj) + 0x28) = 0;
                    mpunct_ctor_arg(obj);               // 0x008C32D8
                    *reinterpret_cast<void **>(obj) = g_vt_944FF8;   // 0x00944FF8
                } catch (...) {
                    locale_tmp_dtor(tmp);               // 0x00429A60
                    throw;
                }
                locale_tmp_dtor(tmp);                   // 0x00429A60
            }
            *ptr = obj;
        } catch (...) {
            // the unwind handler (out of line, 0x008F2946) releases obj
            throw;
        }
    }
    lockit_done(3);                                         // 0x008C6EFB
}
// Facet factory, variant F (final vtable 0x00945024).
// @lift 008C39B4
// @this -   (cdecl: [ebp+8] = _Mpunct**, [ebp+0xC] = const locale*)
// @branches 5
// @indirect 0
void _Mpunct_make_F(_Mpunct **ptr, const locale *loc)
{
    lockit_init(0x28);                                      // 0x008C6E5C
    if (ptr != nullptr && *ptr == nullptr) {
        _Mpunct *obj = static_cast<_Mpunct *>(operator_new(0x34)); // 0x00830CA0
        try {
            if (obj != nullptr) {
                void *locimp = *reinterpret_cast<void *const *>(loc);
                void *facet = *reinterpret_cast<void **>(static_cast<char *>(locimp) + 0x18);
                if (facet == nullptr)
                    facet = static_cast<char *>(locimp) + 0x1C;
                char tmp[0x20];
                locale_tmp_ctor(tmp, facet);             // 0x00429990
                try {
                    *reinterpret_cast<int *>(reinterpret_cast<char *>(obj) + 0x04) = 0;
                    *reinterpret_cast<void **>(obj) = g_vt_944FC0;   // 0x00944FC0
                    *reinterpret_cast<char *>(reinterpret_cast<char *>(obj) + 0x28) = 0;
                    mpunct_ctor_arg(obj);               // 0x008C32D8
                    *reinterpret_cast<void **>(obj) = g_vt_945024;   // 0x00945024
                } catch (...) {
                    locale_tmp_dtor(tmp);               // 0x00429A60
                    throw;
                }
                locale_tmp_dtor(tmp);                   // 0x00429A60
            }
            *ptr = obj;
        } catch (...) {
            // the unwind handler (out of line, 0x008F2946) releases obj
            throw;
        }
    }
    lockit_done(3);                                         // 0x008C6EFB
}
    }
}
