#include "ctype.h"
namespace mkdx {
    namespace stdx {
// In-place per-character conversion over [first,last) using the table at
// self+8 through 0x008B3254; returns last.  Which conversion (upper/lower) is
// decided by 0x008B3254 and is not established here.  ret 8.
// @lift 00429820
// @this ecx
// @class ctype_char
// @branches 2
// @indirect 0
// @extra 0x08 (table address taken with lea and passed on)
unsigned char *ctype_char_loop_a(ctype_char *self, unsigned char *first, unsigned char *last)
{
    if (first == last)
        return first;
    void *table = reinterpret_cast<char *>(self) + 8;
    do {
        *first = static_cast<unsigned char>(helper_ctype_008B3254(*first, table)); // 0x008B3254
        ++first;
    } while (first != last);
    return first;
}
// Single-character conversion through 0x008B3254 with the table at self+8.  ret 4.
// @lift 00429850
// @this ecx
// @class ctype_char
// @branches 0
// @indirect 0
// @extra 0x08 (table address taken with lea and passed on)
int ctype_char_single_a(ctype_char *self, unsigned char c)
{
    return helper_ctype_008B3254(c, reinterpret_cast<char *>(self) + 8); // 0x008B3254
}
// Same shape as 0x00429820 but through 0x008B33C1 (the other conversion).
// ret 8.
// @lift 00429870
// @this ecx
// @class ctype_char
// @branches 2
// @indirect 0
// @extra 0x08 (table address taken with lea and passed on)
unsigned char *ctype_char_loop_b(ctype_char *self, unsigned char *first, unsigned char *last)
{
    if (first == last)
        return first;
    void *table = reinterpret_cast<char *>(self) + 8;
    do {
        *first = static_cast<unsigned char>(helper_ctype_008B33C1(*first, table)); // 0x008B33C1
        ++first;
    } while (first != last);
    return first;
}
// Single-character conversion through 0x008B33C1 with the table at self+8.  ret 4.
// @lift 004298A0
// @this ecx
// @class ctype_char
// @branches 0
// @indirect 0
// @extra 0x08 (table address taken with lea and passed on)
int ctype_char_single_b(ctype_char *self, unsigned char c)
{
    return helper_ctype_008B33C1(c, reinterpret_cast<char *>(self) + 8); // 0x008B33C1
}
// Range copy: dest[0 .. last-first) = first[0 .. last-first), byte-wise.
// `this` is not read (ecx is scratch).  ret 0xC.
// @lift 004298C0
// @this ecx   (unused: ecx is overwritten with last-first)
// @class ctype_char
// @branches 0
// @indirect 0
unsigned char *ctype_char_copy_range(ctype_char *, unsigned char *first,
                                     unsigned char *last, unsigned char *dest)
{
    std::size_t count = static_cast<std::size_t>(last - first);
    memcpy_wide(dest, first, count);   // 0x008C6E50
    return last;
}
// Returns its character argument unchanged (identity conversion).  ret 4.
// @lift 004298F0
// @class ctype_char
// @branches 0
// @indirect 0
unsigned char ctype_char_identity_a(ctype_char *, unsigned char c)
{
    return c;
}
// Range copy with an ignored default character: dest[0 .. last-first) =
// first[0 .. last-first).  ret 0x10.
// @lift 00429900
// @this ecx   (unused: ecx is overwritten with last-first)
// @class ctype_char
// @branches 0
// @indirect 0
unsigned char *ctype_char_copy_range_b(ctype_char *, unsigned char *first,
                                       unsigned char *last, char, unsigned char *dest)
{
    std::size_t count = static_cast<std::size_t>(last - first);
    memcpy_wide(dest, first, count);   // 0x008C6E50
    return last;
}
// Returns its character argument unchanged (identity conversion); the default
// character is ignored.  ret 8.
// @lift 00429930
// @class ctype_char
// @branches 0
// @indirect 0
unsigned char ctype_char_identity_b(ctype_char *, unsigned char c, char)
{
    return c;
}
// ctype<char> constructor: stores the argument at +4, installs the vtable,
// fills a local four-word vector through 0x008B3361 and copies it to
// +8/+0xC/+0x10/+0x14.  ret 8.
// @lift 00429940
// @this esi   (esi = ecx at entry)
// @class ctype_char
// @branches 0
// @indirect 0
// @extra 0x00 (the vptr store uses the bare this register)
ctype_char *ctype_char_ctor(ctype_char *self, void *arg04)
{
    self->field04 = reinterpret_cast<std::uint32_t>(arg04);   // +0x04
    self->vptr = g_vt_9447EC;                                  // +0x00 ctype<char>
    std::uint32_t local[4];
    std::uint32_t *vec = crt_getctype_008B3361(local);          // 0x008B3361
    self->field08 = vec[0];                                    // +0x08
    self->field0C = vec[1];                                    // +0x0C
    self->field10 = vec[2];                                    // +0x10
    self->field14 = vec[3];                                    // +0x14
    return self;
}
// Scalar deleting destructor of ctype<wchar_t>: releases the +0x10 array when
// the +0x14 flag is set, walks the vptr back to locale::facet, then frees the
// object when flag bit 0 is set.  ret 4.
// @lift 0046B670
// @this esi   (esi = ecx at entry)
// @class ctype_wchar
// @branches 2
// @indirect 2
// @extra 0x00 (the vptr stores use the bare this register)
void *ctype_wchar_deleting_dtor(ctype_wchar *self, unsigned int flags)
{
    void (*del)(void *) = g_opDelete;                          // 0x00943480
    bool owned = self->field14 != 0;                           // +0x14
    self->vptr = g_vt_944AC0;                                 // +0x00 ctype<wchar_t>
    if (owned)
        del(reinterpret_cast<void *>(self->field10));          // +0x10
    self->vptr = g_vt_944734;                                 // +0x00 locale::facet
    if (flags & 1u) {
        --g_liveBlockCount;                                   // 0x00EAF02C
        del(self);
    }
    return self;
}
// Passes the three arguments and self+8 to 0x008B39DC.  ret 0xC.
// @lift 0046B6C0
// @this ecx
// @class ctype_wchar
// @branches 0
// @indirect 0
// @extra 0x08 (address of the member block taken with lea and passed on)
int ctype_wchar_helper_0046B6C0(void *self, int a, int b, int c)
{
    return helper_ctype_008B39DC(a, b, c, reinterpret_cast<char *>(self) + 8); // 0x008B39DC
}
// ctype<wchar_t>::do_is(mask, char) (LIKELY): the mask of the character from the
// table at self+8, masked with the requested mask.  ret 8.
// @lift 0046B720
// @this ecx
// @class ctype_wchar
// @branches 0
// @indirect 0
bool ctype_wchar_is_single(ctype_wchar *self, unsigned short mask, unsigned short c)
{
    int m = helper_ctype_008B39B8(c, reinterpret_cast<char *>(self) + 8); // 0x008B39B8
    return (mask & static_cast<unsigned short>(m)) != 0;
}
// ctype<wchar_t>::do_scan_is(mask, first, last) (LIKELY): first element that is
// in the mask, else last.  The per-character test is the virtual at slot 2.
// ret 0xC.
// @lift 0046B6E0
// @this ecx
// @class ctype_wchar
// @branches 3
// @indirect 1
// @extra 0x00 (the vptr is read through edi, which holds this)
unsigned short *ctype_wchar_scan_is(ctype_wchar *self, unsigned short mask,
                                    unsigned short *first, unsigned short *last)
{
    while (first != last) {
        int r = reinterpret_cast<int (*)(ctype_wchar *, unsigned short, unsigned short)>(
            reinterpret_cast<void **>(self->vptr)[2])(self, mask, *first);
        if (r != 0)
            break;
        ++first;
    }
    return first;
}
// ctype<wchar_t>::do_scan_not(mask, first, last) (LIKELY): first element that is
// not in the mask, else last.  ret 0xC.
// @lift 0046B750
// @this ecx
// @class ctype_wchar
// @branches 3
// @indirect 1
// @extra 0x00 (the vptr is read through edi, which holds this)
unsigned short *ctype_wchar_scan_not(ctype_wchar *self, unsigned short mask,
                                     unsigned short *first, unsigned short *last)
{
    while (first != last) {
        int r = reinterpret_cast<int (*)(ctype_wchar *, unsigned short, unsigned short)>(
            reinterpret_cast<void **>(self->vptr)[2])(self, mask, *first);
        if (r == 0)
            break;
        ++first;
    }
    return first;
}
// In-place wide conversion over [first,last) through 0x008B3952 with the table
// at self+8; returns last.  ret 8.
// @lift 0046B790
// @this ecx
// @class ctype_wchar
// @branches 2
// @indirect 0
unsigned short *ctype_wchar_loop_a(ctype_wchar *self, unsigned short *first, unsigned short *last)
{
    if (first == last)
        return first;
    void *table = reinterpret_cast<char *>(self) + 8;
    do {
        *first = static_cast<unsigned short>(helper_ctype_008B3952(*first, table)); // 0x008B3952
        ++first;
    } while (first != last);
    return first;
}
// Single wide conversion through 0x008B3952.  ret 4.
// @lift 0046B7D0
// @this ecx
// @class ctype_wchar
// @branches 0
// @indirect 0
int ctype_wchar_single_a(ctype_wchar *self, unsigned short c)
{
    return helper_ctype_008B3952(c, reinterpret_cast<char *>(self) + 8); // 0x008B3952
}
// Same shape as 0x0046B790 through 0x008B38EA (the other conversion).  ret 8.
// @lift 0046B7F0
// @this ecx
// @class ctype_wchar
// @branches 2
// @indirect 0
unsigned short *ctype_wchar_loop_b(ctype_wchar *self, unsigned short *first, unsigned short *last)
{
    if (first == last)
        return first;
    void *table = reinterpret_cast<char *>(self) + 8;
    do {
        *first = static_cast<unsigned short>(helper_ctype_008B38EA(*first, table)); // 0x008B38EA
        ++first;
    } while (first != last);
    return first;
}
// Single wide conversion through 0x008B38EA.  ret 4.
// @lift 0046B830
// @this ecx
// @class ctype_wchar
// @branches 0
// @indirect 0
int ctype_wchar_single_b(ctype_wchar *self, unsigned short c)
{
    return helper_ctype_008B38EA(c, reinterpret_cast<char *>(self) + 8); // 0x008B38EA
}
// Wide-character conversion of a narrow range, one byte at a time through the
// CRT multibyte state (0x008B3777 with the conversion vector at self+0x18).
// A negative result yields 0xFFFF.  The lift reuses its own argument slots as
// scratch (character, wide result, mbstate); the reconstruction uses locals.
// Returns first after the loop (= last).  ret 0xC.
// @lift 0046B850
// @this ecx
// @class ctype_wchar
// @branches 3
// @indirect 0
const char *ctype_wchar_widen_range(ctype_wchar *self, const char *first,
                                   const char *last, unsigned short *dest)
{
    void *cvt = reinterpret_cast<char *>(self) + 0x18;
    std::uint32_t state = 0;
    while (first != last) {
        unsigned short wc = 0;
        int r = crt_mbrtowc_008B3777(&wc, first, 1, &state, cvt); // 0x008B3777
        *dest = (r < 0) ? static_cast<unsigned short>(0xFFFF) : wc;
        ++first;
        ++dest;
    }
    return first;
}
// Single narrow-byte to wide-character conversion through 0x008B3777.  A
// negative result yields 0xFFFF.  ret 4.
// @lift 0046B8C0
// @this ecx
// @class ctype_wchar
// @branches 1
// @indirect 0
int ctype_wchar_widen_single(ctype_wchar *self, char c)
{
    char ch = c;
    std::uint32_t state = 0;
    unsigned short wc = 0;
    int r = crt_mbrtowc_008B3777(&wc, &ch, 1, &state,
                                reinterpret_cast<char *>(self) + 0x18); // 0x008B3777
    return (r < 0) ? 0xFFFF : wc;
}
// Narrowing of a wide range through 0x008B35AA (one element per call); the
// default character is stored when the conversion does not produce exactly one
// byte.  Returns first after the loop.  ret 0x10.
// @lift 0046B900
// @this ecx
// @class ctype_wchar
// @branches 3
// @indirect 0
unsigned short *ctype_wchar_narrow_range(ctype_wchar *self, unsigned short *first,
                                         unsigned short *last, char dfault, char *dest)
{
    void *cvt = reinterpret_cast<char *>(self) + 0x18;
    std::uint32_t state = 0;
    while (first != last) {
        char out = 0;
        int r = helper_codecvt_008B35AA(&out, *first, &state, cvt); // 0x008B35AA
        *dest = (r == 1) ? out : dfault;
        ++first;
        ++dest;
    }
    __security_check_cookie(state ^ reinterpret_cast<std::uint32_t>(&state)); // 0x008C68A1
    return first;
}
// Single wide to narrow conversion through 0x008B35AA; returns the default
// character when the conversion does not produce exactly one byte.  ret 8.
// @lift 0046B970
// @this ecx
// @class ctype_wchar
// @branches 1
// @indirect 0
int ctype_wchar_narrow_single(ctype_wchar *self, unsigned short wc, char dfault)
{
    char out = 0;
    std::uint32_t state = 0;
    int r = helper_codecvt_008B35AA(&out, wc, &state,
                                   reinterpret_cast<char *>(self) + 0x18); // 0x008B35AA
    __security_check_cookie(state ^ reinterpret_cast<std::uint32_t>(&state)); // 0x008C68A1
    return (r == 1) ? out : dfault;
}
// ctype<wchar_t> initialisation fragment: fills +8..+0x14 from 0x008B3361 and
// +0x18/+0x1C from the 64-bit result of 0x008B3631.  ret 4.
// @lift 0046B9C0
// @this esi   (esi = ecx at entry)
// @class ctype_wchar
// @branches 0
// @indirect 0
void ctype_wchar_init_0046B9C0(ctype_wchar *self, void *)
{
    std::uint32_t local[4];
    std::uint32_t *vec = crt_getctype_008B3361(local);  // 0x008B3361
    self->field08 = vec[0];                             // +0x08
    self->field0C = vec[1];                             // +0x0C
    self->field10 = vec[2];                             // +0x10
    self->field14 = vec[3];                             // +0x14
    std::uint64_t coll = crt_getcoll_008B3631();        // 0x008B3631
    self->field18 = static_cast<std::uint32_t>(coll);   // +0x18
    self->field1C = static_cast<std::uint32_t>(coll >> 32); // +0x1C
}
// Facet factory (LIKELY locale::_Getcat for ctype<wchar_t>): when *pcat is empty,
// allocate the 0x20-byte facet, build a temporary _Locinfo from loc, construct
// the ctype and store it; returns the category index 2.
// @lift 0046BA10
// @this esi   (facet pointer; also the object under construction)
// @class ctype_wchar
// @branches 5
// @indirect 0
// @extra 0x00 (the vptr store uses the bare this register)
int ctype_wchar_getcat(void **pcat, const void *loc)
{
    ctype_wchar *facet = nullptr;
    bool constructed = false;
    std::uint32_t locTemp[0x34 / 4];
    if (pcat != nullptr && *pcat == nullptr) {
        facet = static_cast<ctype_wchar *>(operator_new(0x20)); // 0x00830CA0
        if (facet != nullptr) {
            void *src = *static_cast<void *const *>(loc);
            void *id = *reinterpret_cast<void **>(static_cast<char *>(src) + 0x18);
            if (id == nullptr)
                id = static_cast<char *>(src) + 0x1C;
            runtime_error__vtable_init_00429990(locTemp, id);   // 0x00429990
            facet->field04 = 0;                                 // +0x04
            facet->vptr = g_vt_944AC0;                           // +0x00 ctype<wchar_t>
            constructed = true;
            ctype_wchar_init_0046B9C0(facet, locTemp);          // 0x0046B9C0
        }
        *pcat = facet;
        if (constructed)
            crt_stl_deallocation_00429A60(locTemp);             // 0x00429A60
    }
    return 2;
}
// Case-conversion helper for ctype<char> (LIKELY _Tolower): when the locale
// table is absent it folds 'A'-'Z' directly; otherwise it consults the table's
// upper-case bit and falls back to a multibyte round-trip through the CRT
// LCMapStringA thunk.  Free function: no this register.  ret 0.
// @lift 008B3254
// @branches 11
// @indirect 0
int helper_ctype_008B3254(int ch, void *vec)
{
    void *plocimp;
    void *pcvt;
    if (vec == nullptr) {
        plocimp = *reinterpret_cast<void **>(static_cast<char *>(thunk_lc_handle_func_008C6F3C()) + 8); // 0x008C6F3C
        pcvt = thunk_lc_codepage_func_008C6F36();  // 0x008C6F36
    } else {
        plocimp = *reinterpret_cast<void **>(vec);
        pcvt = *reinterpret_cast<void **>(static_cast<char *>(vec) + 4);
    }
    if (plocimp == nullptr) {
        if (static_cast<unsigned int>(ch - 0x41) > 0x19u)
            return ch;
        return ch + 0x20;
    }
    int c = ch;
    if (c < 0x100) {
        if (vec != nullptr) {
            unsigned short *tab = *reinterpret_cast<unsigned short **>(static_cast<char *>(vec) + 8);
            if ((tab[c] & 1u) == 0)
                return c;
        } else if (thunk_isupper_008C6F30(c) == 0) { // 0x008C6F30
            return c;
        }
    }
    int hi = c >> 8;
    int wide;
    if (vec != nullptr) {
        unsigned short *tab = *reinterpret_cast<unsigned short **>(static_cast<char *>(vec) + 8);
        wide = (static_cast<int>(tab[hi & 0xFF]) >> 15) & 1;
    } else {
        unsigned short *tab = static_cast<unsigned short *>(thunk_pctype_func_008C6F2A()); // 0x008C6F2A
        wide = tab[static_cast<unsigned char>(hi)] & 0x8000;
    }
    char mb[3];
    int n;
    if (wide != 0) {
        mb[0] = static_cast<char>(hi);
        mb[1] = static_cast<char>(c);
        mb[2] = 0;
        n = 2;
    } else {
        mb[0] = static_cast<char>(c);
        mb[1] = 0;
        n = 1;
    }
    char out[4];
    int r = thunk_crtlcmapstringa_008C6F24(0, plocimp, 0x100, mb, n, out, 3, pcvt, 1); // 0x008C6F24
    if (r == 0)
        return c;
    if (r == 1)
        return static_cast<unsigned char>(out[0]);
    return (static_cast<unsigned char>(out[0]) << 8) | static_cast<unsigned char>(out[1]);
}
// Twin of 0x008B3254 (LIKELY _Toupper): lower-case bit and 'a'-'z' fast path.
// Free function: no this register.  ret 0.
// @lift 008B33C1
// @branches 11
// @indirect 0
int helper_ctype_008B33C1(int ch, void *vec)
{
    void *plocimp;
    void *pcvt;
    if (vec == nullptr) {
        plocimp = *reinterpret_cast<void **>(static_cast<char *>(thunk_lc_handle_func_008C6F3C()) + 8); // 0x008C6F3C
        pcvt = thunk_lc_codepage_func_008C6F36();  // 0x008C6F36
    } else {
        plocimp = *reinterpret_cast<void **>(vec);
        pcvt = *reinterpret_cast<void **>(static_cast<char *>(vec) + 4);
    }
    if (plocimp == nullptr) {
        if (static_cast<unsigned int>(ch - 0x61) > 0x19u)
            return ch;
        return ch - 0x20;
    }
    int c = ch;
    if (c < 0x100) {
        if (vec != nullptr) {
            unsigned short *tab = *reinterpret_cast<unsigned short **>(static_cast<char *>(vec) + 8);
            if ((tab[c] & 2u) == 0)
                return c;
        } else if (thunk_islower_008C6F48(c) == 0) { // 0x008C6F48
            return c;
        }
    }
    int hi = c >> 8;
    int wide;
    if (vec != nullptr) {
        unsigned short *tab = *reinterpret_cast<unsigned short **>(static_cast<char *>(vec) + 8);
        wide = (static_cast<int>(tab[hi & 0xFF]) >> 15) & 1;
    } else {
        unsigned short *tab = static_cast<unsigned short *>(thunk_pctype_func_008C6F2A()); // 0x008C6F2A
        wide = tab[static_cast<unsigned char>(hi)] & 0x8000;
    }
    char mb[3];
    int n;
    if (wide != 0) {
        mb[0] = static_cast<char>(hi);
        mb[1] = static_cast<char>(c);
        mb[2] = 0;
        n = 2;
    } else {
        mb[0] = static_cast<char>(c);
        mb[1] = 0;
        n = 1;
    }
    char out[4];
    int r = thunk_crtlcmapstringa_008C6F24(0, plocimp, 0x200, mb, n, out, 3, pcvt, 1); // 0x008C6F24
    if (r == 0)
        return c;
    if (r == 1)
        return static_cast<unsigned char>(out[0]);
    return (static_cast<unsigned char>(out[0]) << 8) | static_cast<unsigned char>(out[1]);
}
// Wide case conversion (LIKELY _Toupper for wchar_t): ASCII fast path when the
// table is absent, else LCMapStringW through 0x008C6F78.  ret 0.
// @lift 008B38EA
// @branches 5
// @indirect 0
int helper_ctype_008B38EA(int wc, void *vec)
{
    unsigned short ch = static_cast<unsigned short>(wc);
    int result = ch;
    if (ch == 0xFFFF)
        return ch;
    void *table = *reinterpret_cast<void **>(vec);
    if (table == nullptr && ch < 0x100) {
        if (static_cast<unsigned short>(ch - 0x61) > 0x19)
            return ch;
        return static_cast<unsigned short>(ch - 0x20);
    }
    int r = thunk_crtlcmapstringw_008C6F78(1, &result, 1, &ch, 0x200, table); // 0x008C6F78
    return (r == 0) ? static_cast<unsigned short>(ch) : result;
}
// Wide case conversion (LIKELY _Tolower for wchar_t): ASCII fast path when the
// table is absent, else LCMapStringW through 0x008C6F78.  ret 0.
// @lift 008B3952
// @branches 5
// @indirect 0
int helper_ctype_008B3952(int wc, void *vec)
{
    unsigned short ch = static_cast<unsigned short>(wc);
    int result = ch;
    if (ch == 0xFFFF)
        return ch;
    void *table = *reinterpret_cast<void **>(vec);
    if (table == nullptr && ch < 0x100) {
        if (static_cast<unsigned short>(ch - 0x41) > 0x19)
            return ch;
        return static_cast<unsigned short>(ch + 0x20);
    }
    int r = thunk_crtlcmapstringw_008C6F78(1, &result, 1, &ch, 0x100, table); // 0x008C6F78
    return (r == 0) ? static_cast<unsigned short>(ch) : result;
}
// Multibyte-to-wide probe used by the ctype tables: one element through the CRT
// conversion pointer at 0x009430A0, returning the sign-extended result or 0 on
// failure.  The second argument is unused.  ret 0.
// @lift 008B39B8
// @branches 0
// @indirect 1
int helper_ctype_008B39B8(int ch, void *)
{
    unsigned short out = 0;
    int r = g_fn_9430A0(1, ch, 1, reinterpret_cast<int>(&out)); // [0x009430A0]
    return (r != 0) ? static_cast<int>(static_cast<short>(out)) : 0;
}
// Range conversion through the CRT conversion pointer at 0x009430A0: widens
// [a,b) (element size 2) into the caller buffer c.  Returns b.  ret 0.
// @lift 008B39DC
// @branches 0
// @indirect 1
int helper_ctype_008B39DC(int a, int b, int c, void *)
{
    int n = (b - a) >> 1;
    g_fn_9430A0(1, a, n, c);   // [0x009430A0]
    return b;
}
// ctype<unsigned short> destructor body: releases +0x10 when +0x14 is set, then
// walks the vptr back to locale::facet.  ret 0.
// @lift 008B634E
// @this esi   (esi = ecx at entry)
// @class ctype_ushort
// @branches 1
// @indirect 0
// @extra 0x00 (the vptr stores use the bare this register)
void ctype_ushort_dtor(ctype_ushort *self)
{
    bool owned = self->field14 != 0;      // +0x14
    self->vptr = g_vt_944AF8;             // +0x00 ctype<unsigned short>
    if (owned)
        thunk_free_008C6B1C(reinterpret_cast<void *>(self->field10)); // +0x10, 0x008C6B1C
    self->vptr = g_vt_944734;             // +0x00 locale::facet
}
// ctype<unsigned short>::do_is(mask, char) (LIKELY).  ret 8.
// @lift 008B6370
// @this ecx
// @class ctype_ushort
// @branches 0
// @indirect 0
bool ctype_ushort_is_single(ctype_ushort *self, unsigned short mask, unsigned short c)
{
    int m = helper_ctype_008B39B8(c, reinterpret_cast<char *>(self) + 8); // 0x008B39B8
    return (mask & static_cast<unsigned short>(m)) != 0;
}
// ctype<unsigned short> range query: 0x008B39DC over [a,b) into c.  ret 0xC.
// @lift 008B6391
// @this ecx
// @class ctype_ushort
// @branches 0
// @indirect 0
void ctype_ushort_is_range(ctype_ushort *self, int a, int b, int c)
{
    helper_ctype_008B39DC(a, b, c, reinterpret_cast<char *>(self) + 8); // 0x008B39DC
}
// ctype<unsigned short>::do_scan_is(mask, first, last) (LIKELY).  ret 0xC.
// @lift 008B63AF
// @this ecx
// @class ctype_ushort
// @branches 2
// @indirect 1
// @extra 0x00 (the vptr is read through edi, which holds this)
unsigned short *ctype_ushort_scan_is(ctype_ushort *self, unsigned short mask,
                                     unsigned short *first, unsigned short *last)
{
    while (first != last) {
        int r = reinterpret_cast<int (*)(ctype_ushort *, unsigned short, unsigned short)>(
            reinterpret_cast<void **>(self->vptr)[2])(self, mask, *first);
        if (r != 0)
            break;
        ++first;
    }
    return first;
}
// ctype<unsigned short>::do_scan_not(mask, first, last) (LIKELY).  ret 0xC.
// @lift 008B63DF
// @this ecx
// @class ctype_ushort
// @branches 2
// @indirect 1
// @extra 0x00 (the vptr is read through edi, which holds this)
unsigned short *ctype_ushort_scan_not(ctype_ushort *self, unsigned short mask,
                                      unsigned short *first, unsigned short *last)
{
    while (first != last) {
        int r = reinterpret_cast<int (*)(ctype_ushort *, unsigned short, unsigned short)>(
            reinterpret_cast<void **>(self->vptr)[2])(self, mask, *first);
        if (r == 0)
            break;
        ++first;
    }
    return first;
}
// Single conversion through 0x008B3952 with the table at self+8.  ret 4.
// @lift 008B640F
// @this ecx
// @class ctype_ushort
// @branches 0
// @indirect 0
int ctype_ushort_single(ctype_ushort *self, unsigned short c)
{
    return helper_ctype_008B3952(c, reinterpret_cast<char *>(self) + 8); // 0x008B3952
}
// In-place range conversion through 0x008B3952; returns last.  ret 8.
// @lift 008B6426
// @this ecx
// @class ctype_ushort
// @branches 2
// @indirect 0
unsigned short *ctype_ushort_loop(ctype_ushort *self, unsigned short *first, unsigned short *last)
{
    if (first == last)
        return first;
    void *table = reinterpret_cast<char *>(self) + 8;
    do {
        *first = static_cast<unsigned short>(helper_ctype_008B3952(*first, table)); // 0x008B3952
        ++first;
    } while (first != last);
    return first;
}
// Single conversion through 0x008B38EA with the table at self+8.  ret 4.
// @lift 008B6457
// @this ecx
// @class ctype_ushort
// @branches 0
// @indirect 0
int ctype_ushort_single_b(ctype_ushort *self, unsigned short c)
{
    return helper_ctype_008B38EA(c, reinterpret_cast<char *>(self) + 8); // 0x008B38EA
}
// In-place wide range conversion through 0x008B38EA; returns last.  ret 8.
// @lift 008B646E
// @this ecx
// @class ctype_ushort
// @branches 2
// @indirect 0
unsigned short *ctype_ushort_loop_b(ctype_ushort *self, unsigned short *first, unsigned short *last)
{
    if (first == last)
        return first;
    void *table = reinterpret_cast<char *>(self) + 8;
    do {
        *first = static_cast<unsigned short>(helper_ctype_008B38EA(*first, table)); // 0x008B38EA
        ++first;
    } while (first != last);
    return first;
}
// Single-byte to wide conversion through 0x008B3777 with the mbstate and the
// conversion vector at self+0x18; a negative result yields 0xFFFF.  ret 4.
// @lift 008B649F
// @this ecx
// @class ctype_ushort
// @branches 1
// @indirect 0
int helper_ctype_008B649F(ctype_ushort *self, char c)
{
    char ch = c;
    std::uint32_t state = 0;
    unsigned short wc = 0;
    int r = crt_mbrtowc_008B3777(&wc, &ch, 1, &state,
                                reinterpret_cast<char *>(self) + 0x18); // 0x008B3777
    return (r < 0) ? 0xFFFF : wc;
}
// Tail thunk to 0x008B649F (same arguments).  ret 4.
// @lift 008B64D5
// @this ecx
// @class ctype_ushort
// @branches 0
// @indirect 0
int ctype_ushort_widen_single(ctype_ushort *self, char c)
{
    return helper_ctype_008B649F(self, c);  // 0x008B649F
}
// Widens [first,last) into dest (element size 2) through 0x008B649F; returns
// first after the loop.  ret 0xC.
// @lift 008B64E0
// @this ecx
// @class ctype_ushort
// @branches 2
// @indirect 0
unsigned short *ctype_ushort_widen_range(ctype_ushort *self, const char *first,
                                         const char *last, unsigned short *dest)
{
    while (first != last) {
        *dest = static_cast<unsigned short>(helper_ctype_008B649F(self, *first)); // 0x008B649F
        ++first;
        ++dest;
    }
    return reinterpret_cast<unsigned short *>(const_cast<char *>(first));
}
// Narrows one wide character through 0x008B35AA; the default character is
// returned unless the conversion produced exactly one byte.  ret 8.
// @lift 008B6515
// @this ecx
// @class ctype_ushort
// @branches 1
// @indirect 0
int ctype_ushort_narrow_single(ctype_ushort *self, unsigned short wc, char dfault)
{
    std::uint32_t state = 0;
    char out = 0;
    int r = helper_codecvt_008B35AA(&out, wc, &state,
                                   reinterpret_cast<char *>(self) + 0x18); // 0x008B35AA
    __security_check_cookie(state ^ reinterpret_cast<std::uint32_t>(&state)); // 0x008C68A1
    return (r == 1) ? out : dfault;
}
// Tail thunk to 0x008B6515 (same arguments).  ret 8.
// @lift 008B655B
// @this ecx
// @class ctype_ushort
// @branches 0
// @indirect 0
int ctype_ushort_narrow_single_b(ctype_ushort *self, unsigned short wc, char dfault)
{
    return ctype_ushort_narrow_single(self, wc, dfault); // 0x008B6515
}
// Narrows [first,last) into dest through 0x008B6515; returns first after the
// loop.  ret 0x10.
// @lift 008B6566
// @this ecx
// @class ctype_ushort
// @branches 2
// @indirect 0
unsigned short *ctype_ushort_narrow_range(ctype_ushort *self, unsigned short *first,
                                          unsigned short *last, char dfault, char *dest)
{
    while (first != last) {
        *dest = static_cast<char>(ctype_ushort_narrow_single(self, *first, dfault)); // 0x008B6515
        ++first;
        ++dest;
    }
    return first;
}
// Scalar deleting destructor of ctype<unsigned short>: destructor body, then
// operator delete when flag bit 0 is set (no heap counter here).  ret 4.
// @lift 008B659D
// @this esi   (esi = ecx at entry)
// @class ctype_ushort
// @branches 1
// @indirect 0
void *ctype_ushort_deleting_dtor(ctype_ushort *self, unsigned int flags)
{
    ctype_ushort_dtor(self);       // 0x008B634E
    if (flags & 1u)
        operator_delete(self);    // 0x00830D00
    return self;
}
// Facet factory (LIKELY locale::_Getcat for ctype<unsigned short>): under a
// _Lockit, allocate the 0x20-byte facet, build a temporary _Locinfo from loc,
// initialise the ctype and store it; returns the category index 2.
// @lift 008B6FF3
// @this esi   (facet pointer; also the object under construction)
// @class ctype_ushort
// @branches 5
// @indirect 0
// @extra 0x00 (the vptr store uses the bare this register)
int ctype_ushort_getcat(void **pcat, const void *loc)
{
    lockit_init(0x28);                                          // 0x008C6E5C
    ctype_ushort *facet = nullptr;
    bool constructed = false;
    std::uint32_t locTemp[0x34 / 4];
    if (pcat != nullptr && *pcat == nullptr) {
        facet = static_cast<ctype_ushort *>(operator_new(0x20)); // 0x00830CA0
        if (facet != nullptr) {
            void *src = *static_cast<void *const *>(loc);
            void *id = *reinterpret_cast<void **>(static_cast<char *>(src) + 0x18);
            if (id == nullptr)
                id = static_cast<char *>(src) + 0x1C;
            runtime_error__vtable_init_00429990(locTemp, id);   // 0x00429990
            facet->field04 = 0;                                 // +0x04
            facet->vptr = g_vt_944AF8;                           // +0x00 ctype<unsigned short>
            constructed = true;
            std_init_008B5FDF(facet, locTemp);                   // 0x008B5FDF
        }
        *pcat = facet;
        if (constructed)
            crt_stl_deallocation_00429A60(locTemp);             // 0x00429A60
    }
    lockit_done(2);                                            // 0x008C6EFB
    return 2;
}
    }
}
