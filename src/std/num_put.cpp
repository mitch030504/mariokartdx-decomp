#include "num_put.h"
namespace mkdx {
    namespace stdx {
// Wrapper in the num_put do_put family (vtable {0x00944B70} for
// num_put<wchar_t>, 0x00944C40 for num_put<unsigned short>): formats the
// value into a 0x40-byte buffer and writes it through the output helper.
// Type tag 0x009B3DD0.  The argument roles beyond their positions are not
// established.  ret 0x18.
// @lift 008BB438
// @this ecx   (copied to ebx; no field is accessed directly through ecx)
// @class num_put_wchar
// @branches 0
// @indirect 0
void *num_put_wchar_put_a(void *self, int p08, int p0C, int p10, int p14, int p18, int p1C)
{
    char buf[0x40];
    std::uint32_t tmp = 0;                       // [ebp-0xC]
    void *facet = reinterpret_cast<void *>(p14); // [ebp+0x14]
    std::uint32_t fld = *reinterpret_cast<std::uint32_t *>(static_cast<char *>(facet) + 0x14);
    int spec = helper_num_put_008B66B0(self, &tmp, g_vt_9B3DD0, fld, p1C); // 0x008B66B0
    int len = thunk_sprintf_s_008C6A46(buf, 0x40, spec); // 0x008C6A46
    helper_num_put_008B9A72(self, p08, p0C, p10, facet, p18, buf, len); // 0x008B9A72
    // stack-cookie check (compiler scaffolding, value not modelled)
    std::uint32_t gs = 0;
    __security_check_cookie(gs ^ reinterpret_cast<std::uint32_t>(&gs)); // 0x008C68A1
    return reinterpret_cast<void *>(p08);
}
// Wrapper in the num_put do_put family (vtable {0x00944B70} for
// num_put<wchar_t>, 0x00944C40 for num_put<unsigned short>): formats the
// value into a 0x40-byte buffer and writes it through the output helper.
// Type tag 0x009B3DD4.  The argument roles beyond their positions are not
// established.  ret 0x18.
// @lift 008BB4A6
// @this ecx   (copied to ebx; no field is accessed directly through ecx)
// @class num_put_wchar
// @branches 0
// @indirect 0
void *num_put_wchar_put_b(void *self, int p08, int p0C, int p10, int p14, int p18, int p1C)
{
    char buf[0x40];
    std::uint32_t tmp = 0;                       // [ebp-0xC]
    void *facet = reinterpret_cast<void *>(p14); // [ebp+0x14]
    std::uint32_t fld = *reinterpret_cast<std::uint32_t *>(static_cast<char *>(facet) + 0x14);
    int spec = helper_num_put_008B66B0(self, &tmp, g_vt_9B3DD4, fld, p1C); // 0x008B66B0
    int len = thunk_sprintf_s_008C6A46(buf, 0x40, spec); // 0x008C6A46
    helper_num_put_008B9A72(self, p08, p0C, p10, facet, p18, buf, len); // 0x008B9A72
    // stack-cookie check (compiler scaffolding, value not modelled)
    std::uint32_t gs = 0;
    __security_check_cookie(gs ^ reinterpret_cast<std::uint32_t>(&gs)); // 0x008C68A1
    return reinterpret_cast<void *>(p08);
}
// Wrapper in the num_put do_put family (vtable {0x00944B70} for
// num_put<wchar_t>, 0x00944C40 for num_put<unsigned short>): formats the
// value into a 0x40-byte buffer and writes it through the output helper.
// Type tag 0x009B3DD8.  The argument roles beyond their positions are not
// established.  ret 0x1C.
// @lift 008BB514
// @this ecx   (copied to ebx; no field is accessed directly through ecx)
// @class num_put_wchar
// @branches 0
// @indirect 0
void *num_put_wchar_put_c(void *self, int p08, int p0C, int p10, int p14, int p18, int p1C, int p20)
{
    char buf[0x40];
    std::uint32_t tmp = 0;                       // [ebp-0xC]
    void *facet = reinterpret_cast<void *>(p14); // [ebp+0x14]
    std::uint32_t fld = *reinterpret_cast<std::uint32_t *>(static_cast<char *>(facet) + 0x14);
    int spec = helper_num_put_008B66B0(self, &tmp, g_vt_9B3DD8, fld, p1C, p20); // 0x008B66B0
    int len = thunk_sprintf_s_008C6A46(buf, 0x40, spec); // 0x008C6A46
    helper_num_put_008B9A72(self, p08, p0C, p10, facet, p18, buf, len); // 0x008B9A72
    // stack-cookie check (compiler scaffolding, value not modelled)
    std::uint32_t gs = 0;
    __security_check_cookie(gs ^ reinterpret_cast<std::uint32_t>(&gs)); // 0x008C68A1
    return reinterpret_cast<void *>(p08);
}
// Wrapper in the num_put do_put family (vtable {0x00944B70} for
// num_put<wchar_t>, 0x00944C40 for num_put<unsigned short>): formats the
// value into a 0x40-byte buffer and writes it through the output helper.
// Type tag 0x009B3DDC.  The argument roles beyond their positions are not
// established.  ret 0x1C.
// @lift 008BB585
// @this ecx   (copied to ebx; no field is accessed directly through ecx)
// @class num_put_wchar
// @branches 0
// @indirect 0
void *num_put_wchar_put_d(void *self, int p08, int p0C, int p10, int p14, int p18, int p1C, int p20)
{
    char buf[0x40];
    std::uint32_t tmp = 0;                       // [ebp-0xC]
    void *facet = reinterpret_cast<void *>(p14); // [ebp+0x14]
    std::uint32_t fld = *reinterpret_cast<std::uint32_t *>(static_cast<char *>(facet) + 0x14);
    int spec = helper_num_put_008B66B0(self, &tmp, g_vt_9B3DDC, fld, p1C, p20); // 0x008B66B0
    int len = thunk_sprintf_s_008C6A46(buf, 0x40, spec); // 0x008C6A46
    helper_num_put_008B9A72(self, p08, p0C, p10, facet, p18, buf, len); // 0x008B9A72
    // stack-cookie check (compiler scaffolding, value not modelled)
    std::uint32_t gs = 0;
    __security_check_cookie(gs ^ reinterpret_cast<std::uint32_t>(&gs)); // 0x008C68A1
    return reinterpret_cast<void *>(p08);
}
// Wrapper in the num_put do_put family (vtable {0x00944B70} for
// num_put<wchar_t>, 0x00944C40 for num_put<unsigned short>): formats the
// value into a 0x40-byte buffer and writes it through the output helper.
// Type tag 0x009B3DE0.  The argument roles beyond their positions are not
// established.  ret 0x18.
// @lift 008BB5F6
// @this ecx   (copied to ebx; no field is accessed directly through ecx)
// @class num_put_wchar
// @branches 0
// @indirect 0
void *num_put_wchar_put_e(void *self, int p08, int p0C, int p10, int p14, int p18, int p1C)
{
    char buf[0x40];
    void *facet = reinterpret_cast<void *>(p14); // [ebp+0x14]
    int len = thunk_sprintf_s_008C6A46(buf, 0x40, g_vt_9B3DE0, p1C); // 0x008C6A46
    helper_num_put_008B9A72(self, p08, p0C, p10, facet, p18, buf, len); // 0x008B9A72
    // stack-cookie check (compiler scaffolding, value not modelled)
    std::uint32_t gs = 0;
    __security_check_cookie(gs ^ reinterpret_cast<std::uint32_t>(&gs)); // 0x008C68A1
    return reinterpret_cast<void *>(p08);
}
// Wrapper in the num_put do_put family (vtable {0x00944B70} for
// num_put<wchar_t>, 0x00944C40 for num_put<unsigned short>): formats the
// value into a 0x40-byte buffer and writes it through the output helper.
// Type tag 0x009B3DD0.  The argument roles beyond their positions are not
// established.  ret 0x18.
// @lift 008BB9D4
// @this ecx   (copied to ebx; no field is accessed directly through ecx)
// @class num_put_wchar
// @branches 0
// @indirect 0
void *num_put_ushort_put_a(void *self, int p08, int p0C, int p10, int p14, int p18, int p1C)
{
    char buf[0x40];
    std::uint32_t tmp = 0;                       // [ebp-0xC]
    void *facet = reinterpret_cast<void *>(p14); // [ebp+0x14]
    std::uint32_t fld = *reinterpret_cast<std::uint32_t *>(static_cast<char *>(facet) + 0x14);
    int spec = helper_num_put_008B66B0(self, &tmp, g_vt_9B3DD0, fld, p1C); // 0x008B66B0
    int len = thunk_sprintf_s_008C6A46(buf, 0x40, spec); // 0x008C6A46
    helper_num_put_008B9C7D(self, p08, p0C, p10, facet, p18, buf, len); // 0x008B9C7D
    // stack-cookie check (compiler scaffolding, value not modelled)
    std::uint32_t gs = 0;
    __security_check_cookie(gs ^ reinterpret_cast<std::uint32_t>(&gs)); // 0x008C68A1
    return reinterpret_cast<void *>(p08);
}
// Wrapper in the num_put do_put family (vtable {0x00944B70} for
// num_put<wchar_t>, 0x00944C40 for num_put<unsigned short>): formats the
// value into a 0x40-byte buffer and writes it through the output helper.
// Type tag 0x009B3DD4.  The argument roles beyond their positions are not
// established.  ret 0x18.
// @lift 008BBA42
// @this ecx   (copied to ebx; no field is accessed directly through ecx)
// @class num_put_wchar
// @branches 0
// @indirect 0
void *num_put_ushort_put_b(void *self, int p08, int p0C, int p10, int p14, int p18, int p1C)
{
    char buf[0x40];
    std::uint32_t tmp = 0;                       // [ebp-0xC]
    void *facet = reinterpret_cast<void *>(p14); // [ebp+0x14]
    std::uint32_t fld = *reinterpret_cast<std::uint32_t *>(static_cast<char *>(facet) + 0x14);
    int spec = helper_num_put_008B66B0(self, &tmp, g_vt_9B3DD4, fld, p1C); // 0x008B66B0
    int len = thunk_sprintf_s_008C6A46(buf, 0x40, spec); // 0x008C6A46
    helper_num_put_008B9C7D(self, p08, p0C, p10, facet, p18, buf, len); // 0x008B9C7D
    // stack-cookie check (compiler scaffolding, value not modelled)
    std::uint32_t gs = 0;
    __security_check_cookie(gs ^ reinterpret_cast<std::uint32_t>(&gs)); // 0x008C68A1
    return reinterpret_cast<void *>(p08);
}
// Wrapper in the num_put do_put family (vtable {0x00944B70} for
// num_put<wchar_t>, 0x00944C40 for num_put<unsigned short>): formats the
// value into a 0x40-byte buffer and writes it through the output helper.
// Type tag 0x009B3DD8.  The argument roles beyond their positions are not
// established.  ret 0x1C.
// @lift 008BBAB0
// @this ecx   (copied to ebx; no field is accessed directly through ecx)
// @class num_put_wchar
// @branches 0
// @indirect 0
void *num_put_ushort_put_c(void *self, int p08, int p0C, int p10, int p14, int p18, int p1C, int p20)
{
    char buf[0x40];
    std::uint32_t tmp = 0;                       // [ebp-0xC]
    void *facet = reinterpret_cast<void *>(p14); // [ebp+0x14]
    std::uint32_t fld = *reinterpret_cast<std::uint32_t *>(static_cast<char *>(facet) + 0x14);
    int spec = helper_num_put_008B66B0(self, &tmp, g_vt_9B3DD8, fld, p1C, p20); // 0x008B66B0
    int len = thunk_sprintf_s_008C6A46(buf, 0x40, spec); // 0x008C6A46
    helper_num_put_008B9C7D(self, p08, p0C, p10, facet, p18, buf, len); // 0x008B9C7D
    // stack-cookie check (compiler scaffolding, value not modelled)
    std::uint32_t gs = 0;
    __security_check_cookie(gs ^ reinterpret_cast<std::uint32_t>(&gs)); // 0x008C68A1
    return reinterpret_cast<void *>(p08);
}
// Wrapper in the num_put do_put family (vtable {0x00944B70} for
// num_put<wchar_t>, 0x00944C40 for num_put<unsigned short>): formats the
// value into a 0x40-byte buffer and writes it through the output helper.
// Type tag 0x009B3DDC.  The argument roles beyond their positions are not
// established.  ret 0x1C.
// @lift 008BBB21
// @this ecx   (copied to ebx; no field is accessed directly through ecx)
// @class num_put_wchar
// @branches 0
// @indirect 0
void *num_put_ushort_put_d(void *self, int p08, int p0C, int p10, int p14, int p18, int p1C, int p20)
{
    char buf[0x40];
    std::uint32_t tmp = 0;                       // [ebp-0xC]
    void *facet = reinterpret_cast<void *>(p14); // [ebp+0x14]
    std::uint32_t fld = *reinterpret_cast<std::uint32_t *>(static_cast<char *>(facet) + 0x14);
    int spec = helper_num_put_008B66B0(self, &tmp, g_vt_9B3DDC, fld, p1C, p20); // 0x008B66B0
    int len = thunk_sprintf_s_008C6A46(buf, 0x40, spec); // 0x008C6A46
    helper_num_put_008B9C7D(self, p08, p0C, p10, facet, p18, buf, len); // 0x008B9C7D
    // stack-cookie check (compiler scaffolding, value not modelled)
    std::uint32_t gs = 0;
    __security_check_cookie(gs ^ reinterpret_cast<std::uint32_t>(&gs)); // 0x008C68A1
    return reinterpret_cast<void *>(p08);
}
// Wrapper in the num_put do_put family (vtable {0x00944B70} for
// num_put<wchar_t>, 0x00944C40 for num_put<unsigned short>): formats the
// value into a 0x40-byte buffer and writes it through the output helper.
// Type tag 0x009B3DE0.  The argument roles beyond their positions are not
// established.  ret 0x18.
// @lift 008BBB92
// @this ecx   (copied to ebx; no field is accessed directly through ecx)
// @class num_put_wchar
// @branches 0
// @indirect 0
void *num_put_ushort_put_e(void *self, int p08, int p0C, int p10, int p14, int p18, int p1C)
{
    char buf[0x40];
    void *facet = reinterpret_cast<void *>(p14); // [ebp+0x14]
    int len = thunk_sprintf_s_008C6A46(buf, 0x40, g_vt_9B3DE0, p1C); // 0x008C6A46
    helper_num_put_008B9C7D(self, p08, p0C, p10, facet, p18, buf, len); // 0x008B9C7D
    // stack-cookie check (compiler scaffolding, value not modelled)
    std::uint32_t gs = 0;
    __security_check_cookie(gs ^ reinterpret_cast<std::uint32_t>(&gs)); // 0x008C68A1
    return reinterpret_cast<void *>(p08);
}
// Builds the printf-style format string for an integer conversion: '%',
// optional '+' (flags bit 0x20) and '#' (bit 0x10), ".*", the conversion
// character, then the length/type letter from the flags' 0x3000 field
// ('f', 'a', 'e' or 'g').  The first argument is unused.  ret 0.
// @lift 008B6649
// @branches 5
// @indirect 0
void num_put_format_spec_008B6649(int, char *out, char conv, int flags)
{
    *out = '%';
    char *p = out + 1;
    if ((flags & 0x20) != 0)
        *p++ = '+';
    if ((flags & 0x10) != 0)
        *p++ = '#';
    *reinterpret_cast<unsigned short *>(p) = 0x2A2E;  // ".*"
    p += 2;
    if (conv != 0)
        *p++ = conv;
    int kind = flags & 0x3000;
    char c;
    if (kind == 0x2000)
        c = 'f';
    else if (kind == 0x3000)
        c = 'a';
    else
        c = (kind == 0x1000) ? 'e' : 'g';
    *p = c;
    p[1] = 0;
}
// Same idea as 0x008B6649 with the conversion driven by a type string: '%',
// optional '+' and '#' (flags bit 8), the type letter (a leading 'L' expands
// to "I64"), then the base letter from the flags' 0xE00 field ('o', a
// float-letter, or the type's second character).  First argument unused.  ret 0.
// @lift 008B66B0
// @branches 5
// @indirect 0
void num_put_format_type_008B66B0(int, char *out, const char *type, int flags)
{
    *out = '%';
    char *p = out + 1;
    if ((flags & 0x20) != 0)
        *p++ = '+';
    if ((flags & 8) != 0)
        *p++ = '#';
    char t = type[0];
    if (t != 'L') {
        *p++ = t;
    } else {
        *reinterpret_cast<unsigned short *>(p) = 0x3649;  // "I6"
        p[2] = '4';
        p += 3;
    }
    int kind = flags & 0xE00;
    char c;
    if (kind == 0x400) {
        c = 'o';
    } else if (kind == 0x800) {
        c = static_cast<char>(flags);
        c = static_cast<char>(c << 3);
        c = static_cast<char>(~c);
        c = static_cast<char>(c & 0x20);
        c = static_cast<char>(c | 0x58);
    } else {
        c = type[1];
    }
    *p = c;
    p[1] = 0;
}
// Facet factory (LIKELY locale::_Getcat for num_put<wchar_t>): under a _Lockit,
// allocate the 0x10-byte facet, build a temporary _Locinfo from loc,
// initialise it and store it; returns the category index 4.
// @lift 008B718C
// @this esi   (facet pointer; also the object under construction)
// @class num_put_wchar
// @branches 5
// @indirect 0
// @extra 0x00 (the vptr store uses the bare this register)
int num_put_wchar_getcat(void **pcat, const void *loc)
{
    lockit_init(0x28);                                        // 0x008C6E5C
    num_put_wchar *facet = nullptr;
    bool constructed = false;
    std::uint32_t locTemp[0x34 / 4];
    if (pcat != nullptr && *pcat == nullptr) {
        facet = static_cast<num_put_wchar *>(operator_new(0x10)); // 0x00830CA0
        if (facet != nullptr) {
            void *src = *static_cast<void *const *>(loc);
            void *id = *reinterpret_cast<void **>(static_cast<char *>(src) + 0x18);
            if (id == nullptr)
                id = static_cast<char *>(src) + 0x1C;
            runtime_error__vtable_init_00429990(locTemp, id); // 0x00429990
            facet->field04 = 0;                               // +0x04
            facet->vptr = g_vt_944B70;                         // +0x00 num_put<wchar_t>
            constructed = true;
            std::uint64_t coll = crt_getcoll_008B3631();      // 0x008B3631
            facet->field08 = static_cast<std::uint32_t>(coll); // +0x08
            facet->field0C = static_cast<std::uint32_t>(coll >> 32); // +0x0C
        }
        *pcat = facet;
        if (constructed)
            crt_stl_deallocation_00429A60(locTemp);           // 0x00429A60
    }
    lockit_done(4);                                           // 0x008C6EFB
    return 4;
}
// Facet factory for num_put<unsigned short> (same shape as 0x008B718C).
// @lift 008B74F4
// @this esi   (facet pointer; also the object under construction)
// @class num_put_ushort
// @branches 5
// @indirect 0
// @extra 0x00 (the vptr store uses the bare this register)
int num_put_ushort_getcat(void **pcat, const void *loc)
{
    lockit_init(0x28);                                        // 0x008C6E5C
    num_put_ushort *facet = nullptr;
    bool constructed = false;
    std::uint32_t locTemp[0x34 / 4];
    if (pcat != nullptr && *pcat == nullptr) {
        facet = static_cast<num_put_ushort *>(operator_new(0x10)); // 0x00830CA0
        if (facet != nullptr) {
            void *src = *static_cast<void *const *>(loc);
            void *id = *reinterpret_cast<void **>(static_cast<char *>(src) + 0x18);
            if (id == nullptr)
                id = static_cast<char *>(src) + 0x1C;
            runtime_error__vtable_init_00429990(locTemp, id); // 0x00429990
            facet->field04 = 0;                               // +0x04
            facet->vptr = g_vt_944C40;                         // +0x00 num_put<unsigned short>
            constructed = true;
            std::uint64_t coll = crt_getcoll_008B3631();      // 0x008B3631
            facet->field08 = static_cast<std::uint32_t>(coll); // +0x08
            facet->field0C = static_cast<std::uint32_t>(coll >> 32); // +0x0C
        }
        *pcat = facet;
        if (constructed)
            crt_stl_deallocation_00429A60(locTemp);           // 0x00429A60
    }
    lockit_done(4);                                           // 0x008C6EFB
    return 4;
}
// Fills `count` elements by calling 0x008B6ADB with the iterator pair at
// [ebp+0x10]/[ebp+0x14] and the fill value, then writes the final iterator
// pair to out.  First argument unused.  ret 0.
// @lift 008B7888
// @branches 2
// @indirect 0
void num_put_fill_pad_a_008B7888(int, void **out, int it_a, int it_b, int fill, unsigned int count)
{
    for (; count != 0; --count)
        get_field_0x4_008B6ADB(&it_a, fill);      // 0x008B6ADB
    out[0] = reinterpret_cast<void *>(it_a);
    out[1] = reinterpret_cast<void *>(it_b);
}
// Same as 0x008B7888 through 0x008B6B06.  ret 0.
// @lift 008B7962
// @branches 2
// @indirect 0
void num_put_fill_pad_b_008B7962(int, void **out, int it_a, int it_b, int fill, unsigned int count)
{
    for (; count != 0; --count)
        alias_of_std_sputc_008B696F_008B6B06(&it_a, fill); // 0x008B6B06
    out[0] = reinterpret_cast<void *>(it_a);
    out[1] = reinterpret_cast<void *>(it_b);
}
    }
}
