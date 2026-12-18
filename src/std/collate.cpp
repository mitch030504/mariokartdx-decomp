#include "collate.h"
#include "mkdx/std/time_get.h"
namespace mkdx {
    namespace stdx {
// Forwards to the CRT wide collation compare with the facet's handle
// subobject (this + 8) as first argument.  ret 0x10.
// @lift 008B6728
// @this ecx
// @class collate_facet
// @branches 0
// @indirect 0
int collate_compare_w_A(collate_facet *self, void *a1, void *a2, void *a3, void *a4)
{
    return crt_wcscoll_008C651A(reinterpret_cast<char *>(self) + 8,
                               a1, a2, a3, a4);            // 0x008C651A
}
// Hash over a range of 16-bit elements: h = rol(h, 8) + element.
// ret 8 (two arguments).
// @lift 008B6749
// @this -
// @branches 1
// @indirect 0
std::uint32_t collate_hash_w(const std::uint16_t *first, const std::uint16_t *last)
{
    std::uint32_t h = 0;
    for (const std::uint16_t *p = first; p != last; p += 2)
        h = ((h << 8) | (h >> 24)) + *p;   // rol eax, 8; add eax, edx
    return h;
}
// Same as collate_compare_w_A with the locale lstrcoll entry point.
// @lift 008B689C
// @this ecx
// @class collate_facet
// @branches 0
// @indirect 0
int collate_compare_w_B(collate_facet *self, void *a1, void *a2, void *a3, void *a4)
{
    return std_lstrcoll_unsigned_short_008B6823(reinterpret_cast<char *>(self) + 8,
                                                a1, a2, a3, a4); // 0x008B6823
}
// String index helper: `self` is an MSVC basic_string (`size` at +0x10).
// index above size reports an invalid position; otherwise forwards
// (index - size, arg2) to a string helper.  ret 8.
// @lift 008B9FE9
// @this ecx
// @class msvc_string
// @branches 1
// @indirect 0
std::int32_t string_at_helper(msvc_string *self, std::uint32_t index, std::uint32_t arg2)
{
    std::uint32_t size = self->size;                     // +0x10
    if (index > size)
        return msg_invalid_string_position_0040FB20(index, -1); // 0x0040FB20
    return helper_money_put_0074D710(static_cast<std::int32_t>(index - size), arg2); // 0x0074D710
}
// Same as string_at_helper with different callees.
// @lift 008BB017
// @this ecx
// @class msvc_string
// @branches 1
// @indirect 0
std::int32_t string_at_helper_B(msvc_string *self, std::uint32_t index, std::uint32_t arg2)
{
    std::uint32_t size = self->size;                     // +0x10
    if (index > size)
        return msg_invalid_string_position_008B7ABB(index, -1); // 0x008B7ABB
    return helper_money_put_008B9E88(static_cast<std::int32_t>(index - size), arg2); // 0x008B9E88
}
// Copies the locale facet string at [*(void**)self + 0x18] (or +0x1C when
// that pointer is null) into `dst`.  ret 4.
// @lift 008BF875
// @this ecx
// @class collate_facet
// @branches 1
// @indirect 0
void *facet_string_assign(collate_facet *self, msvc_string *dst)
{
    void *locimp = *reinterpret_cast<void **>(self);     // +0x00
    void *facet = *reinterpret_cast<void **>(static_cast<char *>(locimp) + 0x18);
    if (facet == nullptr)
        facet = static_cast<char *>(locimp) + 0x1C;
    std_string_assignment_clear_00404CA0(dst, facet);    // 0x00404CA0
    return dst;
}
// Facet factory (vtable 0x00944B98): copy the locale facet string into a
// temporary, build a locale temporary from it, allocate 0x10 bytes, install
// the vptr, take the collation handle pair and store the facet.  SEH frame
// (cookie 0x00A57ABC) is scaffolding.
// @lift 008BF9F8
// @this -   (cdecl: [ebp+8] = collate_facet**, [ebp+0xC] = source object*)
// @branches 6
// @indirect 0
void collate_make_A(collate_facet **pptr, const void *src)
{
    // SEH prolog __EH_prolog3_GS(0x008C6EC5) is scaffolding.
    collate_facet *srcobj = const_cast<collate_facet *>(static_cast<const collate_facet *>(src));
    if (pptr != nullptr && *pptr == nullptr) {
        collate_facet *obj = static_cast<collate_facet *>(operator_new(0x10)); // 0x00830CA0
        if (obj != nullptr) {
            msvc_string tmpstr;
            facet_string_assign(srcobj, &tmpstr);       // 0x008BF875
            char *data = tmpstr.res < 0x10
                ? &tmpstr.first
                : *reinterpret_cast<char **>(&tmpstr.first);
            char tmploc[0x20];
            locale_tmp_ctor(tmploc, data);              // 0x00429990
            obj->refs = 0;                             // +0x04
            *reinterpret_cast<void **>(obj) = reinterpret_cast<void *>(0x00944B98);
            void *h1, *h2;
            crt_getcoll_008C64B5(&h1, &h2);         // 0x008C64B5
            obj->handle08 = h1;                        // +0x08
            obj->handle0C = reinterpret_cast<std::intptr_t>(h2); // +0x0C
            *pptr = obj;
            locale_tmp_dtor(tmploc);                   // 0x00429A60
            std_string_assign_n(&tmpstr, 1, 0);         // 0x00404A90
        } else {
            *pptr = nullptr;
        }
    }
    // cookie check (__security_check_cookie_report(0x008C6F0F)) is scaffolding.
}
// Facet factory, vtable 0x00944C68; identical skeleton to collate_make_A.
// @lift 008BFAAF
// @this -   (cdecl: [ebp+8] = collate_facet**, [ebp+0xC] = source object*)
// @branches 6
// @indirect 0
void collate_make_B(collate_facet **pptr, const void *src)
{
    // SEH prolog __EH_prolog3_GS(0x008C6EC5) is scaffolding.
    collate_facet *srcobj = const_cast<collate_facet *>(static_cast<const collate_facet *>(src));
    if (pptr != nullptr && *pptr == nullptr) {
        collate_facet *obj = static_cast<collate_facet *>(operator_new(0x10)); // 0x00830CA0
        if (obj != nullptr) {
            msvc_string tmpstr;
            facet_string_assign(srcobj, &tmpstr);       // 0x008BF875
            char *data = tmpstr.res < 0x10
                ? &tmpstr.first
                : *reinterpret_cast<char **>(&tmpstr.first);
            char tmploc[0x20];
            locale_tmp_ctor(tmploc, data);              // 0x00429990
            obj->refs = 0;                             // +0x04
            *reinterpret_cast<void **>(obj) = reinterpret_cast<void *>(0x00944C68);
            void *h1, *h2;
            crt_getcoll_008C64B5(&h1, &h2);         // 0x008C64B5
            obj->handle08 = h1;                        // +0x08
            obj->handle0C = reinterpret_cast<std::intptr_t>(h2); // +0x0C
            *pptr = obj;
            locale_tmp_dtor(tmploc);                   // 0x00429A60
            std_string_assign_n(&tmpstr, 1, 0);         // 0x00404A90
        } else {
            *pptr = nullptr;
        }
    }
    // cookie check (__security_check_cookie_report(0x008C6F0F)) is scaffolding.
}
// Transform helper for 16-bit strings: grows `out` until the CRT wide
// transform fits, then trims it.  The 8-element SSO threshold marks a
// basic_string<wchar_t> (2-byte elements, see the `size * 2` pointer).
// ret 0xC.
// @lift 008C17DC
// @this ecx
// @class collate_facet
// @branches 5
// @indirect 0
msvc_string *collate_transform_w_A(collate_facet *self, msvc_string *out,
                                   const std::uint16_t *first, const std::uint16_t *last)
{
    lockit_init(4);                                     // 0x008C6E5C
    out->res = 7;                                       // +0x14
    out->size = 0;                                      // +0x10
    *reinterpret_cast<std::uint16_t *>(&out->first) = 0; // +0x00
    std::int32_t count = static_cast<std::int32_t>(
        (reinterpret_cast<const char *>(last) - reinterpret_cast<const char *>(first)) >> 1);
    if (count != 0) {
        void *handle = reinterpret_cast<char *>(self) + 8;
        do {
            string_at_helper(out, static_cast<std::uint32_t>(count), 0); // 0x008B9FE9
            char *src = out->res < 8 ? &out->first : *reinterpret_cast<char **>(&out->first);
            std::uint32_t size = out->size;
            char *dst = out->res < 8 ? &out->first : *reinterpret_cast<char **>(&out->first);
            count = crt_wcsxfrm_008C65C3(src, dst + size * 2, first, last, handle); // 0x008C65C3
            if (static_cast<std::uint32_t>(count) <= out->size)
                break;
        } while (static_cast<std::uint32_t>(count) > 0);
    }
    string_at_helper(out, static_cast<std::uint32_t>(count), 0); // 0x008B9FE9
    lockit_done(4);                                     // 0x008C6EFB
    return out;
}
// Same as collate_transform_w_A with the locale lstrxfrm entry point.
// @lift 008C233B
// @this ecx
// @class collate_facet
// @branches 5
// @indirect 0
msvc_string *collate_transform_w_B(collate_facet *self, msvc_string *out,
                                   const std::uint16_t *first, const std::uint16_t *last)
{
    lockit_init(4);                                     // 0x008C6E5C
    out->res = 7;                                       // +0x14
    out->size = 0;                                      // +0x10
    *reinterpret_cast<std::uint16_t *>(&out->first) = 0; // +0x00
    std::int32_t count = static_cast<std::int32_t>(
        (reinterpret_cast<const char *>(last) - reinterpret_cast<const char *>(first)) >> 1);
    if (count != 0) {
        void *handle = reinterpret_cast<char *>(self) + 8;
        do {
            string_at_helper_B(out, static_cast<std::uint32_t>(count), 0); // 0x008BB017
            char *src = out->res < 8 ? &out->first : *reinterpret_cast<char **>(&out->first);
            std::uint32_t size = out->size;
            char *dst = out->res < 8 ? &out->first : *reinterpret_cast<char **>(&out->first);
            count = std_lstrxfrm_unsigned_short_008B6868(src, dst + size * 2, first, last, handle); // 0x008B6868
            if (static_cast<std::uint32_t>(count) <= out->size)
                break;
        } while (static_cast<std::uint32_t>(count) > 0);
    }
    string_at_helper_B(out, static_cast<std::uint32_t>(count), 0); // 0x008BB017
    lockit_done(4);                                     // 0x008C6EFB
    return out;
}
// Forwards to the CRT narrow collation compare with the facet handle
// subobject.  ret 0x10.
// @lift 008C3194
// @this ecx
// @class collate_facet
// @branches 0
// @indirect 0
int collate_compare_c(collate_facet *self, void *a1, void *a2, void *a3, void *a4)
{
    return crt_strcoll_008C6421(reinterpret_cast<char *>(self) + 8,
                                a1, a2, a3, a4);            // 0x008C6421
}
// Hash over a range of signed bytes: h = rol(h, 8) + (int)element.
// ret 8.
// @lift 008C31B5
// @this -
// @branches 1
// @indirect 0
std::uint32_t collate_hash_c(const std::int8_t *first, const std::int8_t *last)
{
    std::uint32_t h = 0;
    for (const std::int8_t *p = first; p != last; ++p)
        h = ((h << 8) | (h >> 24)) + static_cast<std::uint32_t>(static_cast<std::int32_t>(*p));
    return h;
}
// Facet factory, vtable 0x00944F78; identical skeleton to collate_make_A.
// @lift 008C49A5
// @this -   (cdecl: [ebp+8] = collate_facet**, [ebp+0xC] = source object*)
// @branches 6
// @indirect 0
void collate_make_C(collate_facet **pptr, const void *src)
{
    // SEH prolog __EH_prolog3_GS(0x008C6EC5) is scaffolding.
    collate_facet *srcobj = const_cast<collate_facet *>(static_cast<const collate_facet *>(src));
    if (pptr != nullptr && *pptr == nullptr) {
        collate_facet *obj = static_cast<collate_facet *>(operator_new(0x10)); // 0x00830CA0
        if (obj != nullptr) {
            msvc_string tmpstr;
            facet_string_assign(srcobj, &tmpstr);       // 0x008BF875
            char *data = tmpstr.res < 0x10
                ? &tmpstr.first
                : *reinterpret_cast<char **>(&tmpstr.first);
            char tmploc[0x20];
            locale_tmp_ctor(tmploc, data);              // 0x00429990
            obj->refs = 0;                             // +0x04
            *reinterpret_cast<void **>(obj) = reinterpret_cast<void *>(0x00944F78);
            void *h1, *h2;
            crt_getcoll_008C64B5(&h1, &h2);         // 0x008C64B5
            obj->handle08 = h1;                        // +0x08
            obj->handle0C = reinterpret_cast<std::intptr_t>(h2); // +0x0C
            *pptr = obj;
            locale_tmp_dtor(tmploc);                   // 0x00429A60
            std_string_assign_n(&tmpstr, 1, 0);         // 0x00404A90
        } else {
            *pptr = nullptr;
        }
    }
    // cookie check (__security_check_cookie_report(0x008C6F0F)) is scaffolding.
}
// Transform helper for narrow strings (SSO threshold 0x10).  ret 0xC.
// @lift 008C4EA6
// @this ecx
// @class collate_facet
// @branches 5
// @indirect 0
msvc_string *collate_transform_c(collate_facet *self, msvc_string *out,
                                 const char *first, const char *last)
{
    lockit_init(4);                                     // 0x008C6E5C
    out->res = 0xF;                                     // +0x14
    out->size = 0;                                      // +0x10
    out->first = 0;                                     // +0x00
    std::int32_t count = static_cast<std::int32_t>(last - first);
    if (count != 0) {
        void *handle = reinterpret_cast<char *>(self) + 8;
        do {
            helper_collate_004283D0(out, static_cast<std::uint32_t>(count), 0); // 0x004283D0
            char *src = out->res < 0x10 ? &out->first : *reinterpret_cast<char **>(&out->first);
            std::uint32_t size = out->size;
            char *dst = out->res < 0x10 ? &out->first : *reinterpret_cast<char **>(&out->first);
            count = crt_strxfrm_008C6683(src, dst + size, first, last, handle); // 0x008C6683
            if (static_cast<std::uint32_t>(count) <= out->size)
                break;
        } while (static_cast<std::uint32_t>(count) > 0);
    }
    helper_collate_004283D0(out, static_cast<std::uint32_t>(count), 0); // 0x004283D0
    lockit_done(4);                                     // 0x008C6EFB
    return out;
}
// Locale facet-registry builder: for each flag bit it either constructs a
// default facet (allocate, install the vtable, take the CRT handle pair) or
// clones one from the source locale, then registers it through 008B3C4F
// against one of the registry guard objects at 0x00AAA8C0..0x00AAA8DC.  The
// facet factories of the other groups are generated from this shape.
// `self` arrives in ecx (non-standard for a cdecl body); arg8..source are
// [ebp+8]..[ebp+0x14].  The SEH frame (handler 0x008F2A04 area, cookie
// 0x00A57ABC) and the exception tables are scaffolding.
// @lift 008C4AF9
// @this -
// @branches 24
// @indirect 0
void collate_registry_init_008C4AF9(void *self, std::uint32_t arg8,
                                    std::uint32_t flags, void *out,
                                    void *source)
{
    lockit_init(8);                                       // 0x008C6E5C (lock object 0x008F2A04)
    std::uint32_t saved4 = 0;                              // [ebp-0x10]
    std::uint32_t n = static_cast<std::uint32_t>(
        reinterpret_cast<std::uintptr_t>(collate_make_C(self, 0, 0))); // 0x008C49A5
    std::uint32_t bit = (1u << (n & 31)) >> 1;             // shl edx, cl; sar edx, 1
    if ((flags & bit) != 0) {                              // test [ebp+0xC], edx
        void *facet;
        if (source == nullptr) {                           // cmp edi, ebx
            facet = operator_new(0x10);                   // 0x00830CA0
            if (facet != nullptr) {
                *reinterpret_cast<std::uint32_t *>(
                    static_cast<char *>(facet) + 4) = 0;    // +0x04
                *reinterpret_cast<void **>(facet) = reinterpret_cast<void *>(0x00944F78); // +0x00
                std::uint64_t handle = crt_getcoll_008C64B5(); // 0x008C64B5 (no argument pushed)
                *reinterpret_cast<std::uint32_t *>(
                    static_cast<char *>(facet) + 8) = static_cast<std::uint32_t>(handle); // +0x08
                *reinterpret_cast<std::uint32_t *>(
                    static_cast<char *>(facet) + 0xC) = static_cast<std::uint32_t>(handle >> 32); // +0x0C
            }
            void *guard = registry_guard_00429740(reinterpret_cast<void *>(0x00AAA8C4)); // 0x00429740
            register_facet_008B3C4F(out, facet, guard);    // 0x008B3C4F
        } else {
            void *guard = registry_guard_00429740(reinterpret_cast<void *>(0x00AAA8C4)); // 0x00429740
            void *cloned = clone_facet_008C4A5C(guard, source); // 0x008C4A5C
            register_facet_008B3C4F(out, cloned, guard);   // 0x008B3C4F
        }
    }
    if ((flags & 0x20) != 0) {                             // test byte [ebp+0xC], 0x20
        void *facet;
        if (source == nullptr) {
            facet = operator_new(0x8);                    // 0x00830CA0
            if (facet != nullptr) {
                *reinterpret_cast<std::uint32_t *>(
                    static_cast<char *>(facet) + 4) = 0;    // +0x04
                *reinterpret_cast<void **>(facet) = reinterpret_cast<void *>(0x00944F8C); // +0x00
            }
            void *guard = registry_guard_00429740(reinterpret_cast<void *>(0x00AAA8DC)); // 0x00429740
            register_facet_008B3C4F(out, facet, guard);    // 0x008B3C4F
        } else {
            void *guard = registry_guard_00429740(reinterpret_cast<void *>(0x00AAA8DC)); // 0x00429740
            void *cloned = clone_facet_008C36AB(guard, source); // 0x008C36AB
            register_facet_008B3C4F(out, cloned, guard);   // 0x008B3C4F
        }
    }
    saved4 = flags & 4;                                   // and eax, 4; [ebp-0x10]
    if (saved4 != 0) {
        void *facet;
        if (source == nullptr) {
            facet = operator_new(0x10);                   // 0x00830CA0
            if (facet != nullptr) {
                *reinterpret_cast<std::uint32_t *>(
                    static_cast<char *>(facet) + 4) = 0;    // +0x04
                *reinterpret_cast<void **>(facet) = reinterpret_cast<void *>(0x00944FA0); // +0x00
                std::uint64_t handle = crt_getcoll_008B3631(); // 0x008B3631
                *reinterpret_cast<std::uint32_t *>(
                    static_cast<char *>(facet) + 8) = static_cast<std::uint32_t>(handle);
                *reinterpret_cast<std::uint32_t *>(
                    static_cast<char *>(facet) + 0xC) = static_cast<std::uint32_t>(handle >> 32);
            }
            void *guard = registry_guard_00429740(reinterpret_cast<void *>(0x00AAA8CC)); // 0x00429740
            register_facet_008B3C4F(out, facet, guard);    // 0x008B3C4F
        } else {
            void *guard = registry_guard_00429740(reinterpret_cast<void *>(0x00AAA8CC)); // 0x00429740
            void *cloned = clone_facet_008C3748(guard, source); // 0x008C3748
            register_facet_008B3C4F(out, cloned, guard);   // 0x008B3C4F
        }
    }
    if (saved4 != 0) {                                     // cmp [ebp-0x10], ebx
        void *facet;
        if (source == nullptr) {
            facet = operator_new(0x10);                   // 0x00830CA0
            if (facet != nullptr) {
                *reinterpret_cast<std::uint32_t *>(
                    static_cast<char *>(facet) + 4) = 0;    // +0x04
                *reinterpret_cast<void **>(facet) = reinterpret_cast<void *>(0x00944FB0); // +0x00
                std::uint64_t handle = crt_getcoll_008B3631(); // 0x008B3631
                *reinterpret_cast<std::uint32_t *>(
                    static_cast<char *>(facet) + 8) = static_cast<std::uint32_t>(handle);
                *reinterpret_cast<std::uint32_t *>(
                    static_cast<char *>(facet) + 0xC) = static_cast<std::uint32_t>(handle >> 32);
            }
            void *guard = registry_guard_00429740(reinterpret_cast<void *>(0x00AAA8C8)); // 0x00429740
            register_facet_008B3C4F(out, facet, guard);    // 0x008B3C4F
        } else {
            void *guard = registry_guard_00429740(reinterpret_cast<void *>(0x00AAA8C8)); // 0x00429740
            void *cloned = clone_facet_008C37E5(guard, source); // 0x008C37E5
            register_facet_008B3C4F(out, cloned, guard);   // 0x008B3C4F
        }
    }
    if (saved4 != 0) {                                     // cmp [ebp-0x10], ebx
        void *facet;
        if (source == nullptr) { // cmp [ebp+0x14], ebx
            facet = operator_new(0x34);                   // 0x00830CA0
            if (facet != nullptr) {
                *reinterpret_cast<std::uint32_t *>(
                    static_cast<char *>(facet) + 4) = 0;    // +0x04
                *reinterpret_cast<void **>(facet) = reinterpret_cast<void *>(0x00944FC0); // +0x00
                *reinterpret_cast<std::uint8_t *>(
                    static_cast<char *>(facet) + 0x28) = 0; // +0x28
                add_time_facet_008C32D8(facet, arg8, 0);   // 0x008C32D8
                *reinterpret_cast<void **>(facet) = reinterpret_cast<void *>(0x00944FF8); // +0x00
            }
            void *guard = registry_guard_00429740(reinterpret_cast<void *>(0x00AAA8D8)); // 0x00429740
            register_facet_008B3C4F(out, facet, guard);    // 0x008B3C4F
        } else {
            void *guard = registry_guard_00429740(reinterpret_cast<void *>(0x00AAA8D8)); // 0x00429740
            void *cloned = clone_facet_008C3D9D(guard, source); // 0x008C3D9D
            register_facet_008B3C4F(out, cloned, guard);   // 0x008B3C4F
        }
    }
    std::uint32_t saved10 = flags & 0x10;                  // and edi, 0x10
    if (saved10 != 0) {
        void *facet;
        if (source == nullptr) { // cmp [ebp+0x14], ebx
            facet = operator_new(0x34);                   // 0x00830CA0
            if (facet != nullptr) {
                *reinterpret_cast<std::uint32_t *>(
                    static_cast<char *>(facet) + 4) = 0;    // +0x04
                *reinterpret_cast<void **>(facet) = reinterpret_cast<void *>(0x00944FC0); // +0x00
                *reinterpret_cast<std::uint8_t *>(
                    static_cast<char *>(facet) + 0x28) = 1; // +0x28
                add_time_facet_008C32D8(facet, arg8, 1);   // 0x008C32D8
                *reinterpret_cast<void **>(facet) = reinterpret_cast<void *>(0x00945024); // +0x00
            }
            void *guard = registry_guard_00429740(reinterpret_cast<void *>(0x00AAA8D4)); // 0x00429740
            register_facet_008B3C4F(out, facet, guard);    // 0x008B3C4F
        } else {
            void *guard = registry_guard_00429740(reinterpret_cast<void *>(0x00AAA8D4)); // 0x00429740
            void *cloned = clone_facet_008C3E3A(guard, source); // 0x008C3E3A
            register_facet_008B3C4F(out, cloned, guard);   // 0x008B3C4F
        }
    }
    if (saved10 != 0) {                                    // cmp edi, ebx
        void *facet;
        if (source == nullptr) { // cmp [ebp+0x14], ebx
            facet = operator_new(0x1C);                   // 0x00830CA0
            if (facet != nullptr) {
                *reinterpret_cast<std::uint32_t *>(
                    static_cast<char *>(facet) + 4) = 0;    // +0x04
                time_get_ctor_C(static_cast<time_get_facet *>(facet),
                                reinterpret_cast<void *>(arg8), 0); // 0x008C3A4B
            }
            void *guard = registry_guard_00429740(reinterpret_cast<void *>(0x00AAA8C0)); // 0x00429740
            register_facet_008B3C4F(out, facet, guard);    // 0x008B3C4F
        } else {
            void *guard = registry_guard_00429740(reinterpret_cast<void *>(0x00AAA8C0)); // 0x00429740
            void *cloned = clone_facet_008C3ED7(guard, source); // 0x008C3ED7
            register_facet_008B3C4F(out, cloned, guard);   // 0x008B3C4F
        }
    }
    if (saved10 != 0) {                                    // cmp edi, ebx
        void *facet;
        if (source == nullptr) { // cmp [ebp+0x14], ebx
            facet = operator_new(0x14);                   // 0x00830CA0
            if (facet != nullptr) {
                *reinterpret_cast<std::uint32_t *>(
                    static_cast<char *>(facet) + 4) = 0;    // +0x04
                *reinterpret_cast<void **>(facet) = reinterpret_cast<void *>(0x00944FEC); // +0x00
                *reinterpret_cast<std::uint32_t *>(
                    static_cast<char *>(facet) + 8) = 0;    // +0x08
                time_put_ctor_008B607D(facet);             // 0x008B607D
            }
            void *guard = registry_guard_00429740(reinterpret_cast<void *>(0x00AAA8D0)); // 0x00429740
            register_facet_008B3C4F(out, facet, guard);    // 0x008B3C4F
        } else {
            void *guard = registry_guard_00429740(reinterpret_cast<void *>(0x00AAA8D0)); // 0x00429740
            void *cloned = clone_facet_008C3882(guard, source); // 0x008C3882
            register_facet_008B3C4F(out, cloned, guard);   // 0x008B3C4F
        }
    }
    lockit_done();                                        // 0x008C6EFB
}
    }
}
#include "time_get.h"
