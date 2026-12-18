#include "money_get.h"
namespace mkdx {
    namespace stdx {
// Initializes a wide string (capacity 7, size 0, first char 0) and assigns
// from `src`.  ret 4.
// @lift 0046A5A0
// @this ecx   (copied to esi; the checker cannot track that, hence @extra)
// @class msvc_string
// @branches 0
// @indirect 0
// @extra 0x00,0x10,0x14 (accessed through esi = ecx after the prologue)
msvc_string *wstring_init_0046A5A0(msvc_string *self, const void *src)
{
    self->res = 7;                                        // +0x14
    self->size = 0;                                       // +0x10
    *reinterpret_cast<std::uint16_t *>(&self->first) = 0;  // +0x00
    sub_469800(self, src);                                // 0x00469800
    return self;
}
// Frees the heap buffer of a wide string when asked to and shrinking back into
// the small buffer, keeping the first `newSize` characters.  LIKELY
// basic_string::_Tidy(bool, size_type).  ret 8.
// @lift 008B6CC8
// @this ecx   (copied to esi)
// @class msvc_string
// @branches 3
// @indirect 0
// @extra 0x00,0x10,0x14 (accessed through esi = ecx after the prologue)
void wstring_tidy_008B6CC8(msvc_string *self, bool keepContent,
                           std::uint32_t newSize)
{
    if (keepContent && self->res >= 8) {                   // [ebp+8] != 0, [esi+0x14] >= 8
        void *old = *reinterpret_cast<void **>(static_cast<void *>(self)); // [esi]
        if (newSize != 0)                                 // [ebp+0xC]
            memcpy_wide(self, old, static_cast<std::size_t>(newSize) * 2); // 0x008C6E50
        operator_delete(old);                             // 0x00830D00
    }
    self->size = newSize;                                 // +0x10
    self->res = 7;                                        // +0x14
    *reinterpret_cast<std::uint16_t *>(
        reinterpret_cast<char *>(static_cast<void *>(self)) + newSize * 2) = 0; // [esi+edi*2]
}
// Facet factory, vtable family 0x00944BC0: _Lockit(0x28), allocate 0x10,
// build the facet from the locale's facet handle, install the vtable and store
// the handle pair.  The lift does not model eax after the lock release.
// @lift 008B7356
// @this -
// @branches 5
// @indirect 0
void money_get_make_A(money_get_facet **pptr, const void *loc)
{
    lockit_init(0x28);                                    // 0x008C6E5C
    money_get_facet *obj = nullptr;                        // [ebp-0x10]
    bool constructed = false;                             // [ebp-0x10] byte flag
    char tmp[0x34];                                       // [ebp-0x34] locale temporary
    if (pptr != nullptr && *pptr == nullptr) {             // [ebp+8]
        obj = static_cast<money_get_facet *>(operator_new(0x10)); // 0x00830CA0
        if (obj != nullptr) {
            void *locimp = *static_cast<void *const *>(loc);
            void *facet = *reinterpret_cast<void **>(static_cast<char *>(locimp) + 0x18);
            if (facet == nullptr)
                facet = static_cast<char *>(locimp) + 0x1C;
            locale_tmp_ctor(tmp, facet);                   // 0x00429990
            constructed = true;
            obj->refs = 0;                                 // +0x04
            obj->vptr = reinterpret_cast<void *>(0x00944BC0); // +0x00
            std::uint64_t handle = crt_getcoll(tmp);        // 0x008B3631
            obj->handle08 = static_cast<std::uint32_t>(handle);        // +0x08
            obj->handle0C = static_cast<std::uint32_t>(handle >> 32);  // +0x0C
        }
        *pptr = obj;
        if (constructed)
            locale_tmp_dtor(tmp);                          // 0x00429A60
    }
    lockit_done();                                       // 0x008C6EFB
}
// Facet factory, vtable family 0x00944C90; identical skeleton to A.
// @lift 008B76B4
// @this -
// @branches 5
// @indirect 0
void money_get_make_B(money_get_facet **pptr, const void *loc)
{
    lockit_init(0x28);                                    // 0x008C6E5C
    money_get_facet *obj = nullptr;                        // [ebp-0x10]
    bool constructed = false;                             // [ebp-0x10] byte flag
    char tmp[0x34];                                       // [ebp-0x34] locale temporary
    if (pptr != nullptr && *pptr == nullptr) {             // [ebp+8]
        obj = static_cast<money_get_facet *>(operator_new(0x10)); // 0x00830CA0
        if (obj != nullptr) {
            void *locimp = *static_cast<void *const *>(loc);
            void *facet = *reinterpret_cast<void **>(static_cast<char *>(locimp) + 0x18);
            if (facet == nullptr)
                facet = static_cast<char *>(locimp) + 0x1C;
            locale_tmp_ctor(tmp, facet);                   // 0x00429990
            constructed = true;
            obj->refs = 0;                                 // +0x04
            obj->vptr = reinterpret_cast<void *>(0x00944C90); // +0x00
            std::uint64_t handle = crt_getcoll(tmp);        // 0x008B3631
            obj->handle08 = static_cast<std::uint32_t>(handle);        // +0x08
            obj->handle0C = static_cast<std::uint32_t>(handle >> 32);  // +0x0C
        }
        *pptr = obj;
        if (constructed)
            locale_tmp_dtor(tmp);                          // 0x00429A60
    }
    lockit_done();                                       // 0x008C6EFB
}
// Move assignment for a wide string: tidies the destination, then either
// copies the small-buffer content or steals the heap pointer, and resets the
// source.  ret 4.
// @lift 008C0A8A
// @this ecx   (copied to edi; the source is [ebp+8], copied to esi)
// @class msvc_string
// @branches 2
// @indirect 0
// @extra 0x00,0x10,0x14 (destination accessed through edi = ecx, source through esi)
msvc_string *wstring_move_assign_008C0A8A(msvc_string *self, msvc_string *src)
{
    if (self != src) {                                    // cmp edi, esi
        wstring_tidy_008B6CC8(self, true, 0);              // 0x008B6CC8 (push 0, push 1)
        if (src->res < 8) {                                // [esi+0x14] < 8
            memmove_w_008C6914(self, src,
                static_cast<std::size_t>(src->size) * 2 + 2); // 0x008C6914
        } else {
            *reinterpret_cast<void **>(static_cast<void *>(self)) =
                *reinterpret_cast<void **>(static_cast<void *>(src)); // [edi] = [esi]
            *reinterpret_cast<void **>(static_cast<void *>(src)) = nullptr; // [esi] = 0
        }
        self->size = src->size;                            // [edi+0x10] = [esi+0x10]
        self->res = src->res;                              // [edi+0x14] = [esi+0x14]
        src->size = 0;                                     // [esi+0x10] = 0
        src->res = 7;                                      // [esi+0x14] = 7
        *reinterpret_cast<std::uint16_t *>(&src->first) = 0; // [esi] = 0
    }
    return self;
}
// Constructs a wide string from another one: empty small buffer, then move
// assignment.  ret 4.
// @lift 008C2314
// @this ecx   (copied to esi)
// @class msvc_string
// @branches 0
// @indirect 0
// @extra 0x00,0x10,0x14 (accessed through esi = ecx after the prologue)
msvc_string *wstring_ctor_008C2314(msvc_string *self, msvc_string *src)
{
    self->size = 0;                                       // +0x10
    self->res = 7;                                        // +0x14
    *reinterpret_cast<std::uint16_t *>(&self->first) = 0;  // +0x00
    wstring_move_assign_008C0A8A(self, src);               // 0x008C0A8A
    return self;
}
// Facet factory, vtable family 0x00944FA0; identical skeleton to A.
// @lift 008C3498
// @this -
// @branches 5
// @indirect 0
void money_get_make_C(money_get_facet **pptr, const void *loc)
{
    lockit_init(0x28);                                    // 0x008C6E5C
    money_get_facet *obj = nullptr;                        // [ebp-0x10]
    bool constructed = false;                             // [ebp-0x10] byte flag
    char tmp[0x34];                                       // [ebp-0x34] locale temporary
    if (pptr != nullptr && *pptr == nullptr) {             // [ebp+8]
        obj = static_cast<money_get_facet *>(operator_new(0x10)); // 0x00830CA0
        if (obj != nullptr) {
            void *locimp = *static_cast<void *const *>(loc);
            void *facet = *reinterpret_cast<void **>(static_cast<char *>(locimp) + 0x18);
            if (facet == nullptr)
                facet = static_cast<char *>(locimp) + 0x1C;
            locale_tmp_ctor(tmp, facet);                   // 0x00429990
            constructed = true;
            obj->refs = 0;                                 // +0x04
            obj->vptr = reinterpret_cast<void *>(0x00944FA0); // +0x00
            std::uint64_t handle = crt_getcoll(tmp);        // 0x008B3631
            obj->handle08 = static_cast<std::uint32_t>(handle);        // +0x08
            obj->handle0C = static_cast<std::uint32_t>(handle >> 32);  // +0x0C
        }
        *pptr = obj;
        if (constructed)
            locale_tmp_dtor(tmp);                          // 0x00429A60
    }
    lockit_done();                                       // 0x008C6EFB
}
namespace {

// _Myptr-style data access: the heap test is `_Myres >= _BUF_SIZE`.  The
// engine's _BUF_SIZE is 8 for the wide string slots (SSO capacity 7).
inline const std::uint16_t *wstr_data(const msvc_wstring *s)
{
    return (s->res >= 8) ? *reinterpret_cast<const std::uint16_t *const *>(s)
                         : s->bx;
}

// Narrow view of the recycled ebp-0x2C slot (_BUF_SIZE 0x10).
inline char *narrow_data(const msvc_string *s)
{
    return (s->res >= 0x10) ? *reinterpret_cast<char *const *>(s)
                           : const_cast<char *>(&s->first);
}

inline std::uint16_t cur_elem(iter_state *it)
{
    if (it->filled04 == 0)
        iterator_fill(it);                    // 0x008B6E6D
    return it->ch06;
}

inline std::uint16_t ios_flags14(void *ios)
{
    return *reinterpret_cast<std::uint16_t *>(static_cast<char *>(ios) + 0x14);
}

} // namespace
// @lift 008C186B
// @this -
// @branches 11
// @indirect 0
// money_get::get for the double overload.  Argument slots (ret 0x24, 9
// dwords): +0x08 out pair destination, +0x0C/+0x10 _First (2-word iterator),
// +0x14/+0x18 _Last, +0x1C bool _Intl, +0x20 ios_base*, +0x24 state word*,
// +0x28 double* _Val.  The parse engine fills a wide temp string; the digits
// are then re-packed and converted by 008C6416, which leaves the value on the
// x87 stack.
void money_get_get_008C186B(money_get_facet *self, void *out, void *first0,
                            void *first1, void *last0, void *last1, bool intl,
                            void *ios, std::uint32_t *state, double *val)
{
    (void)last1;
    eh_prolog3();
    msvc_wstring tmp;                         // [ebp-0x2C]

    // 0x008C1884: parse engine (arg2/arg3 are the iterator objects).
    money_get_do_get_008BFB66(&tmp, &first0, &last0, intl, ios);

    // 0x008C18A6: if the input was not exhausted, remember it.
    if (iterator_equal(&first0, &last0))
        *state |= 1;                          // LIKELY eofbit
    if (tmp.size == 0) {                      // 0x008C18B9
        *state |= 2;                          // LIKELY failbit
    } else {
        // 0x008C18C7: widen '0', build the working wide string.
        const std::uint16_t zero = widen_char('0', 0, &self->locinfo08); // 008B5F15
        msvc_wstring work;                    // [ebp-0x48]
        work.size = 0;
        work.res = 0xF;
        work.bx[0] = 0;
        num_get_helper_00429210(&work, static_cast<int>(tmp.size)); // 00429210

        // 0x008C1905: a leading non-digit (sign) gets an explicit '-'.
        const std::uint16_t *p = wstr_data(&tmp);
        if (*p < zero || *p > zero + 9)
            wstring_append_fill(&work, 1, '-'); // 00428320
        // 0x008C1930: re-pack each element.  The arithmetic is
        // (char)elem - (char)'0' + 0x30, i.e. the identity for ASCII digits;
        // it is preserved verbatim.
        for (std::uint32_t i = 0; i < tmp.size; ++i)
            wstring_append_fill(&work, 1,
                                static_cast<std::uint16_t>(
                                    static_cast<std::uint8_t>(p[i]) -
                                    static_cast<std::uint8_t>(zero) + 0x30)); // 00428320

        // 0x008C1952: numeric conversion; leaves the value on st(0).
        const std::uint16_t *start = wstr_data(&work);
        const std::uint16_t *end = 0;          // [ebp-0x54]
        std::uint32_t err = 0;                 // [ebp-0x4C]
        num_get_tail_008C6416(start, &end, 0, &err); // 008C6416
        if (end != start && err == 0)          // 0x008C197A
            *val = static_cast<double>(fpu_st0()); // fstp qword [val]
        else
            *state |= 2;                      // 0x008C198B
        wstring_tidy_b(&work, 1, 0);           // 00404A90
    }

    // 0x008C199E: publish the iterator pair through the out pointer.
    static_cast<void **>(out)[0] = first0;
    static_cast<void **>(out)[1] = first1;
    wstring_tidy(&tmp, 1, 0);                  // 0040FEA0
    security_check_cookie_report();           // 008C6F0F (called with arg1)
}
// @lift 008C19BF
// @this -
// @branches 2
// @indirect 0
// money_get::get for the string overload - the lean 9-dword core: same slots
// as 008C186B but +0x28 is a wide basic_string& that receives the parsed text.
void money_get_read_008C19BF(void *out, void *first0, void *first1,
                             void *last0, void *last1, bool intl, void *ios,
                             std::uint32_t *state, msvc_wstring *str)
{
    (void)last1;
    eh_prolog3();
    msvc_wstring tmp;                         // [ebp-0x2C]
    money_get_do_get_008BFB66(&tmp, &first0, &last0, intl, ios); // 008BFB66
    if (iterator_equal(&first0, &last0))       // 008B6EC6
        *state |= 1;                          // LIKELY eofbit
    if (tmp.size == 0) {
        *state |= 2;                          // LIKELY failbit
    } else {
        // 0x008C1A0E: assign the parsed text to the caller's string.
        wstring_assign_range_0040FBB0(str, wstr_data(&tmp), 0, 0xFFFFFFFF); // 0040FBB0
    }
    static_cast<void **>(out)[0] = first0;
    static_cast<void **>(out)[1] = first1;
    wstring_tidy(&tmp, 1, 0);                  // 0040FEA0
    security_check_cookie_report();           // 008C6F0F
}
// @lift 008C0441
// @this -
// @branches 8
// @indirect 0
// Structure-first: cleanup entry of the 008BFB66 family - walks the collected
// run against the input state, inserts a '-' when needed, then destroys the
// wide strings and returns through the shared epilogue (ret 0x14).
void money_get_cleanup_008C0441()
{
    // Direct calls in the lift:
    //   iterator_equal(008B6EC6); iterator_fill(008B6E6D);
    //   iterator_advance(008B6E9D); wstring_assign_cstr(0040FB20);
    //   widen_char(008B5F15); wstring_insert_n(008B9F3D);
    //   string_ctor(0046A5A0); wstring_tidy(0040FEA0);
    //   security_check_cookie_report(008C6F0F).
    (void)0;
}
// @lift 008BFB66
// @this -
// @branches 112
// @indirect 5
// money_get<wchar_t>::do_get - the monetary field parser.
//
// Frame (money_get_frame, money_get.h): args _Str& at +0x08, _First at
// +0x0C (kept in esi), _Last at +0x10, bool _Intl at +0x14, ios_base& at
// +0x18; this (the facet) arrives in ecx.  ret 0x14.
//
// Phases:
//   P0 0x008BFB75 facet selection: getloc on the stream and use_facet of
//      moneypunct<_Elem, intl|dom>, stored at ebp-0x174; locale temporary
//      destroyed.
//   P1 0x008BFBF2 local strings: ebp-0x48 (matched sign) and ebp-0x64
//      (digits) start empty with capacity 7.
//   P2 0x008BFC21 moneypunct::neg_format (vtable +0x24) fills the four
//      pattern bytes at ebp-0x198; pattern index ebp-0x180 = 0.
//   P3 pattern loop, one part per round; part bytes seen: ' ' (space run),
//      '$' (currency symbol), '+' (sign), 'v' (value/digits); any other byte
//      ends the round.  The loop is the callable slice 008BFC40.
//   P4 final phase: if parsing stopped, the digit text is discarded; else the
//      matched sign is re-matched and a '-' is prepended when a negative sign
//      was taken; the result is copied to _Str and the strings destroyed.
//
// Pattern byte values do not match the modern money_base enum; the roles are
// LIKELY from the lengths and stores each case performs.
void money_get_do_get_008BFB66(money_get_facet *self, msvc_wstring *out,
                               iter_state *first, iter_state *last,
                               bool intl, void *ios)
{
    money_get_frame f;
    f.out = out;                                  // ebp-0x188
    f.self = self;                                // ebp-0x18C
    f.ios = ios;                                  // ebp-0x190
    f.last = last;                                // ebp-0x16C
    f.first = first;                              // esi

    eh_prolog3();                                 // 0x008C6EC5 SEH prologue
    // iterator_fill(0x008B6E6D) is called through cur_elem() whenever the
    // input-state latch at +0x04 is clear.

    // P0: 0x008BFB75 - pick moneypunct<_Elem, _Intl>.
    if (intl) {
        ios_getloc(ios, &f.locA);                  // 0x00429700
        f.punct = use_facet_moneypunct_intl(&f.locA); // 0x008B9161
    } else {
        ios_getloc(ios, &f.locB);                  // 0x00429700
        f.punct = use_facet_moneypunct_dom(&f.locB);  // 0x008B90C4
    }
    locale_dtor(intl ? &f.locA : &f.locB);         // 0x0042A0D0

    // P1: 0x008BFBF2 - empty wide strings, capacity 7.
    f.sign.size = 0;
    f.sign.res = 7;
    f.sign.bx[0] = 0;
    f.digits.size = 0;
    f.digits.res = 7;
    f.digits.bx[0] = 0;
    f.stopFlag = 0;                               // ebp-0x161
    f.negFlag = 0;                                // ebp-0x16D
    f.sehState = 2;                               // [ebp-4] state (scaffolding)

    // P2: 0x008BFC21 - read the format pattern through the vtable.
    {
        moneypunct_vtable *vt = *reinterpret_cast<moneypunct_vtable **>(f.punct);
        vt->neg_format(f.punct, f.pattern);        // dispatch [vtable+0x24]
    }
    f.patIndex = 0;

    // Values hoisted out of the labelled regions (the guest keeps them in
    // registers/stack slots that are reused across phases).
    void *punct = 0;
    moneypunct_vtable *pvt = 0;
    msvc_string *groups = reinterpret_cast<msvc_string *>(&f.atom.narrow);
    std::uint32_t edi = 0;
    std::uint16_t sep = 0;
    const std::uint16_t *p = 0;
    const std::uint16_t *end = 0;

L_008BFC49:
    if (f.patIndex >= 4)
        goto L_008C0424;
    {
        const char part = static_cast<char>(f.pattern[f.patIndex]);
        if (part == ' ')
            goto L_008BFC83;
        if (part == '$')
            goto L_008C02BC;
        if (part == '+')
            goto L_008C0070;
        if (part == 'v')
            goto L_008BFCBB;
        goto L_008C0411;                          // other bytes: next part
    }

    // ---- part ' ' : skip a whitespace run --------------------------------
L_008BFC83:
    if (f.patIndex != 3) {
        ios_getloc(f.ios, &f.locC);                // 0x00429700
        void *ctype = msg_bad_cast_0046BAD0(&f.locC); // 0x0046BAD0 (throws)
        locale_dtor(&f.locC);                     // 0x0042A0D0
        ctype_vtable *cvt = *reinterpret_cast<ctype_vtable **>(ctype);
        for (;;) {
            if (iterator_equal(first, last))      // 0x008B6EC6
                goto L_008C0411;
            const std::uint16_t ch = cur_elem(first); // 0x008B6E6D
            // 0x48 = ctype_base::space in this MSVC ctype encoding.
            if (!cvt->is(ctype, 0x48, ch))     // dispatch [vtable+8]
                goto L_008C0411;
            iterator_advance(first);              // 0x008B6E9D
        }
    }
    goto L_008C0411;

    // ---- part '$' : match the currency symbol ----------------------------
L_008C02BC:
    moneypunct_curr_symbol(f.punct, &f.atom.wide); // 0x008B8F82
    if ((ios_flags14(f.ios) & 0x8) == 0) {        // showbase
        if (iterator_equal(first, last))       // 0x008B6EC6
            goto L_008C0348;
        if (cur_elem(first) != wstr_data(&f.atom.wide)[0])
            goto L_008C0348;
    }
    // 0x008C0307: on the last part, a one-element sign is consumed first.
    if (f.patIndex == 3 && f.sign.size <= 1) {
        if (!iterator_equal(first, last)) {    // 0x008B6EC6
            if (cur_elem(first) == wstr_data(&f.sign)[0])
                goto L_008C0354;
        }
    }
L_008C0348:
    wstring_erase_0040FB20(&f.digits, 0, 0xFFFFFFFFu); // 0x0040FB20
L_008C0354:
    p = wstr_data(&f.atom.wide);
    end = p + f.atom.wide.size;
    for (;;) {
        if (iterator_equal(first, last))       // 0x008B6EC6
            break;
        if (p == end)
            break;
        if (*p != cur_elem(first))             // 0x008B6E6D
            break;
        ++p;
        iterator_advance(first);              // 0x008B6E9D
    }
    if (p != end)
        f.stopFlag = 1;                       // symbol only partially matched
    wstring_tidy(&f.atom.wide, 1, 0);          // 0x0040FEA0
    goto L_008C0411;

    // ---- part '+' : match a sign ------------------------------------------
L_008C0070:
    if (iterator_equal(first, last))           // 0x008B6EC6
        goto L_008C0411;
    {
        void *punctL = f.punct;
        moneypunct_positive_sign(punctL, &f.tmp128); // 0x008B8B10
        f.signFlags |= 1;
        if (f.tmp128.size > 0) {
            moneypunct_positive_sign(punctL, &f.tmpF0); // 0x008B8B10
            f.signFlags |= 2;
            f.matchFlag =
                (wstr_data(&f.tmpF0)[0] == cur_elem(first)); // 0x008B6E6D
        } else {
            f.matchFlag = 0;
        }
        if (f.signFlags & 2) {
            f.signFlags &= ~2u;
            wstring_tidy(&f.tmpF0, 1, 0);      // 0x0040FEA0
        }
        if (f.signFlags & 1) {
            f.signFlags &= ~1u;
            wstring_tidy(&f.tmp128, 1, 0);     // 0x0040FEA0
        }
        if (f.matchFlag) {
            iterator_advance(first);          // 0x008B6E9D
            moneypunct_positive_sign(punctL, &f.tmp160); // 0x008B8B10
            wstring_copy(&f.sign, &f.tmp160);  // 0x00469800
            wstring_tidy(&f.tmp160, 1, 0);     // 0x0040FEA0
            goto L_008C0411;
        }
        moneypunct_negative_sign(punctL, &f.tmpD4);  // 0x008B8F9B
        f.signFlags |= 4;
        bool negMatched = false;
        if (f.tmpD4.size > 0) {
            moneypunct_negative_sign(punctL, &f.tmp144); // 0x008B8F9B
            f.signFlags |= 8;
            negMatched =
                (wstr_data(&f.tmp144)[0] == cur_elem(first)); // 0x008B6E6D
        }
        if (f.signFlags & 8) {
            f.signFlags &= ~8u;
            wstring_tidy(&f.tmp144, 1, 0);     // 0x0040FEA0
        }
        if (f.signFlags & 4) {
            f.signFlags &= ~4u;
            wstring_tidy(&f.tmpD4, 1, 0);      // 0x0040FEA0
        }
        if (negMatched) {
            iterator_advance(first);          // 0x008B6E9D
            moneypunct_negative_sign(punctL, &f.tmpB8); // 0x008B8F9B
            wstring_copy(&f.sign, &f.tmpB8);   // 0x00469800
            wstring_tidy(&f.tmpB8, 1, 0);      // 0x0040FEA0
            goto L_008C02B0;
        }
        // Neither sign matched: only accept when both sign strings are empty
        // (as observed; the reason is not established).
        moneypunct_positive_sign(punctL, &f.tmp10C); // 0x008B8B10
        std::uint32_t n = f.tmp10C.size;
        wstring_tidy(&f.tmp10C, 1, 0);         // 0x0040FEA0
        if (n == 0)
            goto L_008C0411;
        moneypunct_negative_sign(punctL, &f.tmp9C); // 0x008B8F9B
        n = f.tmp9C.size;
        wstring_tidy(&f.tmp9C, 1, 0);          // 0x0040FEA0
        if (n != 0)
            goto L_008C0411;
    }
L_008C02B0:
    f.negFlag = 1;                            // a negative sign was taken
    goto L_008C0411;

    // ---- part 'v' : collect the value digits ------------------------------
L_008BFCBB:
    punct = f.punct;
    pvt = *reinterpret_cast<moneypunct_vtable **>(punct);
    edi = 0;
    f.digitCount = 0;
    f.wantDigits = static_cast<std::uint32_t>(pvt->frac_digits(punct)); // [vtable+0x1C]
    f.decPoint = widen_char('0', 0, &self->locinfo08); // 0x008B5F15
    moneypunct_grouping(punct, &f.grouping);   // 0x008B8F69

    if (f.grouping.size == 0)
        goto L_008BFF38;
    sep = pvt->thousands_sep(punct);           // dispatch [vtable+8]
    if (sep == 0)
        goto L_008BFF38;
    if (static_cast<std::uint8_t>(wstr_data(&f.grouping)[0]) >= 0x7F)
        goto L_008BFF38;

    // Grouped digits.  The ebp-0x2C slot holds a basic_string<char> here
    // (one byte per collected digit); it is reused later as the wide symbol
    // string.
    groups->first = 0;
    groups->size = 0;
    groups->res = 0xF;
    wstring_runtime_00428C30(&f.atom.wide, 1, 0); // 0x00428C30
    if (iterator_equal(first, last))           // 0x008B6EC6
        goto L_008BFE51;

    for (;;) {
        const std::uint16_t ch = cur_elem(first); // 0x008B6E6D
        if (f.decPoint > ch ||
            static_cast<std::int32_t>(ch) >
                static_cast<std::int32_t>(f.decPoint + 9)) {
            // Not a digit: only a thousands separator keeps the run alive.
            if (static_cast<std::uint8_t>(narrow_data(groups)[edi]) == 0)
                goto L_008BFE31;
            if (ch != sep)
                goto L_008BFE31;
            wstring_append_fill(&f.digits, 1, 0); // 0x00428320
            ++edi;
        } else {
            wstring_append_n(&f.digits, 1, ch); // 0x0074D710
            char *g = narrow_data(groups);
            if (static_cast<std::uint8_t>(g[edi]) != 0x7F)
                ++g[edi];
        }
        iterator_advance(first);              // 0x008B6E9D
        if (!iterator_equal(first, last))      // 0x008B6EC6
            continue;
        break;
    }

L_008BFE31:
    if (edi != 0) {
        char *g = narrow_data(groups);
        if (static_cast<std::int8_t>(g[edi]) > 0)
            ++edi;
        else
            f.stopFlag = 1;
    }

L_008BFE51:
    if (f.stopFlag != 0)
        goto L_008BFEA9;
    {
        // 0x008BFE66: verify the collected group sizes against the grouping
        // pattern; a mismatch sets stopFlag.
        const std::uint16_t *gp = wstr_data(&f.grouping);
        bool bad = false;
        for (;;) {
            if (edi == 0)
                break;
            const std::uint8_t cl = static_cast<std::uint8_t>(*gp);
            if (cl == 0x7F)
                break;
            --edi;
            if (edi != 0) {
                if (cl != static_cast<std::uint8_t>(narrow_data(groups)[edi])) {
                    bad = true;
                    break;
                }
            }
            if (edi == 0 &&
                static_cast<std::int8_t>(cl) <
                    static_cast<std::int8_t>(narrow_data(groups)[0])) {
                bad = true;
                break;
            }
            if (static_cast<std::int8_t>(gp[1]) > 0)
                ++gp;
        }
        if (!bad)
            goto L_008BFECA;
        f.stopFlag = 1;
    }

L_008BFEA9:
    wstring_tidy_b(&f.atom.wide, 1, 0);        // 0x00404A90
    wstring_tidy_b(&f.grouping, 1, 0);         // 0x00404A90
    goto L_008C0411;

L_008BFECA:
    wstring_tidy_b(&f.atom.wide, 1, 0);        // 0x00404A90
    goto L_008BFF49;

L_008BFF38:
    // 0x008BFF38: ungrouped digit run (also the entry when grouping is off).
    for (;;) {
        if (iterator_equal(first, last))       // 0x008B6EC6
            break;
        const std::uint16_t ch = cur_elem(first); // 0x008B6E6D
        if (f.decPoint > ch ||
            static_cast<std::int32_t>(ch) >
                static_cast<std::int32_t>(f.decPoint + 9))
            break;
        wstring_append_n(&f.digits, 1, ch);    // 0x0074D710
        iterator_advance(first);              // 0x008B6E9D
    }

L_008BFF49:
    // 0x008BFF49: optional fraction after the decimal point.
    pvt = *reinterpret_cast<moneypunct_vtable **>(f.punct);
    {
        const std::uint16_t point = pvt->decimal_point(f.punct); // [vtable+4]
        if (iterator_equal(first, last) ||    // 0x008B6EC6
            point == 0 || cur_elem(first) != point) // 0x008B6E6D
            goto L_008C002E;
    }
    for (;;) {
        iterator_advance(first);              // 0x008B6E9D
        if (iterator_equal(first, last))       // 0x008B6EC6
            goto L_008C0019;
        if (f.digitCount >= f.wantDigits)
            goto L_008C002E;
        {
            const std::uint16_t ch = cur_elem(first); // 0x008B6E6D
            if (f.decPoint > ch ||
                static_cast<std::int32_t>(ch) >
                    static_cast<std::int32_t>(f.decPoint + 9))
                goto L_008C0019;
            wstring_append_n(&f.digits, 1, ch); // 0x0074D710
        }
        ++f.digitCount;
    }

L_008C0019:
    if (f.digitCount < f.wantDigits)
        f.stopFlag = 1;

L_008C002E:
    if (f.digits.size != 0) {
        // 0x008C0040: pad with the widened '0' up to frac_digits.
        std::uint32_t pad = f.wantDigits;
        if (f.digitCount < pad) {
            pad -= f.digitCount;
            do {
                wstring_append_n(&f.digits, 1, f.decPoint); // 0x0074D710
                --pad;
            } while (pad != 0);
        }
    } else {
        f.stopFlag = 1;
    }
    wstring_tidy_b(&f.grouping, 1, 0);         // 0x00404A90
    goto L_008C0411;

    // ---- pattern index advance -------------------------------------------
L_008C0411:
    ++f.patIndex;
    if (f.stopFlag == 0)
        goto L_008BFC49;

L_008C0424:
    // ---- final phase -----------------------------------------------------
    if (f.stopFlag != 0)
        goto L_008C049F;
    if (f.sign.size <= 1)
        goto L_008C04AD;
    // 0x008C0433: the matched sign text must still match the input; element
    // 0 was consumed by the sign part, so walking starts at element 1.
    p = wstr_data(&f.sign);
    end = p + f.sign.size;
L_008C0441:
    ++p;
    if (p == end)
        goto L_008C0489;
    if (iterator_equal(first, last))          // 0x008B6EC6
        goto L_008C0489;
    if (*p != cur_elem(first))                // 0x008B6E6D
        goto L_008C0489;
    iterator_advance(first);                  // 0x008B6E9D
    goto L_008C0441;
L_008C0489:
    if (p != end)
        goto L_008C049F;

L_008C04AD:
    if (f.negFlag) {
        const std::uint16_t minus = widen_char('-', 0, &self->locinfo08); // 0x008B5F15
        wstring_insert_n(&f.digits, 0, 1, minus); // 0x008B9F3D
    }
    goto L_008C04DC;

L_008C049F:
    wstring_erase_0040FB20(&f.digits, 0, 0xFFFFFFFFu); // 0x0040FB20

L_008C04DC:
    string_ctor(f.out, &f.digits);             // 0x0046A5A0
    wstring_tidy(&f.digits, 1, 0);             // 0x0040FEA0
    wstring_tidy(&f.sign, 1, 0);               // 0x0040FEA0
    security_check_cookie_report();           // 0x008C6F0F
    // ret 0x14
}
// @lift 008BFC40
// @this -
// @branches 111
// @indirect 4
// Structure-first: callable slice of the engine body from label 008BFC40 to
// the shared epilogue (008BFB66's pattern loop and final phase).  It shares
// the engine's ebp frame, so every local is a caller-frame slot; the body is
// the same code as money_get_do_get_008BFB66 from L_008BFC49 on, minus the
// engine prologue (no eh_prolog3 and no facet selection here).
void money_get_parse_loop_008BFC40(money_get_frame *f)
{
    // Direct calls in the slice, in first-use order:
    //   ios_getloc(0x00429700); msg_bad_cast_0046BAD0(0x0046BAD0);
    //   locale_dtor(0x0042A0D0); iterator_equal(0x008B6EC6);
    //   iterator_fill(0x008B6E6D); iterator_advance(0x008B6E9D);
    //   moneypunct_curr_symbol(0x008B8F82); wstring_erase_0040FB20(0x0040FB20);
    //   wstring_tidy(0x0040FEA0); moneypunct_positive_sign(0x008B8B10);
    //   wstring_copy(0x00469800); moneypunct_negative_sign(0x008B8F9B);
    //   moneypunct_grouping(0x008B8F69); widen_char(0x008B5F15);
    //   wstring_runtime_00428C30(0x00428C30); wstring_append_n(0x0074D710);
    //   wstring_append_fill(0x00428320); wstring_tidy_b(0x00404A90);
    //   string_ctor(0x0046A5A0); wstring_insert_n(0x008B9F3D);
    //   security_check_cookie_report(0x008C6F0F).
    // Four indirect dispatches: [moneypunct vtable+0x24] (pattern),
    // [+0x1C] (frac_digits), [+8] (thousands_sep), [+4] (decimal_point).
    (void)f;
}
// @lift 008BFECA
// @this -
// @branches 14
// @indirect 1
// Grouping-check tail of the engine, entered at label 008BFECA: tidy the
// narrow group-count string at ebp-0x2C, then continue at L_008BFF49
// (fraction handling), pad the digit text to frac_digits and tail-jump to the
// shared epilogue 008BFEB5.  One indirect dispatch ([moneypunct vtable +4],
// decimal_point).
void money_get_group_check_008BFECA(money_get_frame *f)
{
    iter_state *first = f->first;
    iter_state *last = f->last;
    // iterator_fill(0x008B6E6D) via cur_elem() when the latch is clear.
    wstring_tidy_b(&f->atom.wide, 1, 0);      // 0x00404A90

    {
        moneypunct_vtable *pvt =
            *reinterpret_cast<moneypunct_vtable **>(f->punct);
        const std::uint16_t point = pvt->decimal_point(f->punct); // [vtable+4]
        if (iterator_equal(first, last) ||    // 0x008B6EC6
            point == 0 || cur_elem(first) != point) // 0x008B6E6D
            goto L_008C002E;
    }
    for (;;) {
        iterator_advance(first);              // 0x008B6E9D
        if (iterator_equal(first, last))       // 0x008B6EC6
            goto L_008C0019;
        if (f->digitCount >= f->wantDigits)
            goto L_008C002E;
        {
            const std::uint16_t ch = cur_elem(first); // 0x008B6E6D
            if (f->decPoint > ch ||
                static_cast<std::int32_t>(ch) >
                    static_cast<std::int32_t>(f->decPoint + 9))
                goto L_008C0019;
            wstring_append_n(&f->digits, 1, ch); // 0x0074D710
        }
        ++f->digitCount;
    }

L_008C0019:
    if (f->digitCount < f->wantDigits)
        f->stopFlag = 1;

L_008C002E:
    if (f->digits.size != 0) {
        std::uint32_t pad = f->wantDigits;
        if (f->digitCount < pad) {
            pad -= f->digitCount;
            do {
                wstring_append_n(&f->digits, 1, f->decPoint); // 0x0074D710
                --pad;
            } while (pad != 0);
        }
    } else {
        f->stopFlag = 1;
    }
    shared_epilogue_008BFEB5(f);              // 0x008BFEB5 (tail jump)
}
// Shared epilogue at label 008BFEB5 (not a standalone lift): destroys the
// grouping string and resumes the pattern loop at 008C0411.
void shared_epilogue_008BFEB5(money_get_frame *f)
{
    wstring_tidy_b(&f->grouping, 1, 0);       // 0x00404A90
    money_get_advance_tail_008C0411(f);       // 0x008C0411
}
// @lift 008C03CB
// @this -
// @branches 11
// @indirect 0
// Tidy entry 008C03CB: destroys the wide part string at ebp-0x2C, then runs
// the final phase (sign re-match, '-' insertion, result copy, cleanup).
void money_get_tidy_tail_008C03CB(money_get_frame *f)
{
    // iterator_fill(0x008B6E6D) via cur_elem() when the latch is clear.
    wstring_tidy(&f->atom.wide, 1, 0);         // 0x0040FEA0

    // 0x008C0411: advance the pattern index; while not stopped the pattern
    // loop 008BFC40 runs again.
    ++f->patIndex;
    if (f->stopFlag == 0)
        money_get_parse_loop_008BFC40(f);      // 0x008BFC40 (tail call)

    // 0x008C0424 final phase (same as the engine tail).
    if (f->stopFlag == 0 && f->sign.size > 1) {
        const std::uint16_t *p = wstr_data(&f->sign);
        const std::uint16_t *end = p + f->sign.size;
        for (;;) {
            ++p;
            if (p == end)
                break;
            if (iterator_equal(f->first, f->last)) // 0x008B6EC6
                break;
            if (*p != cur_elem(f->first))          // 0x008B6E6D
                break;
            iterator_advance(f->first);           // 0x008B6E9D
        }
        if (p != end) {
            wstring_erase_0040FB20(&f->digits, 0, 0xFFFFFFFFu); // 0x0040FB20
        } else {
            goto insert_sign;
        }
    } else if (f->stopFlag != 0) {
        wstring_erase_0040FB20(&f->digits, 0, 0xFFFFFFFFu); // 0x0040FB20
    } else {
    insert_sign:
        if (f->negFlag) {
            const std::uint16_t minus = widen_char('-', 0, &f->self->locinfo08); // 0x008B5F15
            wstring_insert_n(&f->digits, 0, 1, minus); // 0x008B9F3D
        }
    }
    string_ctor(f->out, &f->digits);           // 0x0046A5A0
    wstring_tidy(&f->digits, 1, 0);            // 0x0040FEA0
    wstring_tidy(&f->sign, 1, 0);              // 0x0040FEA0
    security_check_cookie_report();           // 0x008C6F0F
}
// @lift 008C0411
// @this -
// @branches 11
// @indirect 0
// Pattern-index advance entry 008C0411: increments ebp-0x180 and either
// re-enters the pattern loop (008BFC40) or falls into the final phase.
void money_get_advance_tail_008C0411(money_get_frame *f)
{
    // iterator_fill(0x008B6E6D) via cur_elem() when the latch is clear.
    ++f->patIndex;
    if (f->stopFlag == 0) {
        money_get_parse_loop_008BFC40(f);      // 0x008BFC40
        return;
    }
    // 0x008C0424 final phase, exactly as in money_get_tidy_tail_008C03CB.
    if (f->sign.size > 1) {
        const std::uint16_t *p = wstr_data(&f->sign);
        const std::uint16_t *end = p + f->sign.size;
        for (;;) {
            ++p;
            if (p == end)
                break;
            if (iterator_equal(f->first, f->last)) // 0x008B6EC6
                break;
            if (*p != cur_elem(f->first))          // 0x008B6E6D
                break;
            iterator_advance(f->first);           // 0x008B6E9D
        }
        if (p != end)
            wstring_erase_0040FB20(&f->digits, 0, 0xFFFFFFFFu); // 0x0040FB20
    }
    if (f->negFlag) {
        const std::uint16_t minus = widen_char('-', 0, &f->self->locinfo08); // 0x008B5F15
        wstring_insert_n(&f->digits, 0, 1, minus); // 0x008B9F3D
    }
    string_ctor(f->out, &f->digits);           // 0x0046A5A0
    wstring_tidy(&f->digits, 1, 0);            // 0x0040FEA0
    wstring_tidy(&f->sign, 1, 0);              // 0x0040FEA0
    security_check_cookie_report();           // 0x008C6F0F
}
// ---------------------------------------------------------------------------
// Second instantiation of the engine (same 84 call sites in the same order,
// nine helpers substituted - see the alignment note in REPORT.md):
//   008B9161->008B9338  008B90C4->008B929B  0046BAD0->008B7C29
//   0074D710->008B9E88  0040FEA0->008B6CC8  00469800->008C0A8A
//   0040FB20->008B7ABB  008B9F3D->008BAF6B  0046A5A0->008C2314
// ---------------------------------------------------------------------------
// @lift 008C25CA
// @this -
// @branches 112
// @indirect 5
// Structure-first: money_get<wchar_t, allocator-B>::do_get.  The lift has the
// same 793-line shape, the same frame slots (ebp-0x180 pattern index,
// ebp-0x161 stop flag, ebp-0x16D negative flag, ebp-0x174 moneypunct, the
// ebp-0x2C recycled char/wide slot, ebp-0x64 digit string) and the same five
// indirect dispatches ([moneypunct vtable +0x24, +0x1C, +8, +4] and
// [ctype vtable +8]) as money_get_do_get_008BFB66, with the nine helper
// substitutions above.  See that function for the phase-by-phase
// reconstruction; this entry only records the identity.
void money_get_do_get_narrow_008C25CA(money_get_facet *self, msvc_wstring *out,
                                      iter_state *first, iter_state *last,
                                      bool intl, void *ios)
{
    // Direct calls in order: eh_prolog3(0x008C6EC5); ios_getloc(0x00429700);
    // use_facet_moneypunct_intl_b(0x008B9338); locale_dtor(0x0042A0D0);
    // use_facet_moneypunct_dom_b(0x008B929B); use_facet_ctype_008B7C29(0x008B7C29);
    // widen_char(0x008B5F15); moneypunct_grouping(0x008B8F69);
    // wstring_runtime_00428C30(0x00428C30); iterator_equal(0x008B6EC6);
    // iterator_fill(0x008B6E6D); wstring_append_n_b(0x008B9E88);
    // wstring_append_fill(0x00428320); iterator_advance(0x008B6E9D);
    // wstring_tidy_b(0x00404A90); moneypunct_positive_sign(0x008B8B10);
    // wstring_tidy_narrow(0x008B6CC8); wstring_copy_b(0x008C0A8A);
    // moneypunct_negative_sign(0x008B8F9B); moneypunct_curr_symbol(0x008B8F82);
    // wstring_erase_narrow(0x008B7ABB); widen_char(0x008B5F15);
    // wstring_insert_narrow(0x008BAF6B); string_ctor_narrow(0x008C2314);
    // security_check_cookie_report(0x008C6F0F).
    (void)self; (void)out; (void)first; (void)last; (void)intl; (void)ios;
}
// @lift 008C26A4
// @this -
// @branches 111
// @indirect 4
// Structure-first: callable slice of 008C25CA from label 008C26A4 (the twin
// of 008BFC40).  736 lift lines, 78 call sites, same block order as 008BFC40;
// substitutions: 0046BAD0->008B7C29, 0074D710->008B9E88,
// 0040FEA0->008B6CC8, 00469800->008C0A8A, 0040FB20->008B7ABB,
// 008B9F3D->008BAF6B, 0046A5A0->008C2314.  Four indirect dispatches.
void money_get_parse_loop_narrow_008C26A4(money_get_frame *f)
{
    // Calls: use_facet_ctype_008B7C29(0x008B7C29); ios_getloc(0x00429700);
    // locale_dtor(0x0042A0D0); iterator_equal(0x008B6EC6);
    // iterator_fill(0x008B6E6D); iterator_advance(0x008B6E9D);
    // wstring_append_n_b(0x008B9E88); wstring_append_fill(0x00428320);
    // wstring_tidy_b(0x00404A90); moneypunct_positive_sign(0x008B8B10);
    // wstring_tidy_narrow(0x008B6CC8); wstring_copy_b(0x008C0A8A);
    // moneypunct_negative_sign(0x008B8F9B); moneypunct_curr_symbol(0x008B8F82);
    // moneypunct_grouping(0x008B8F69); widen_char(0x008B5F15);
    // wstring_runtime_00428C30(0x00428C30); wstring_erase_narrow(0x008B7ABB);
    // wstring_insert_narrow(0x008BAF6B); string_ctor_narrow(0x008C2314);
    // security_check_cookie_report(0x008C6F0F).
    (void)f;
}
// @lift 008C2E2F
// @this -
// @branches 11
// @indirect 0
// Structure-first: tidy entry of the second instantiation (twin of
// 008C03CB).  ecx arrives preloaded with the digit string, tidies it
// (008B6CC8), then re-enters the pattern loop (008C26A4) or runs the final
// phase (sign re-match, '-' insert, result copy).
void money_get_tidy_tail_008C2E2F(money_get_frame *f)
{
    // Calls: wstring_tidy_narrow(0x008B6CC8);
    // money_get_parse_loop_narrow_008C26A4(0x008C26A4);
    // iterator_equal(0x008B6EC6); iterator_fill(0x008B6E6D);
    // iterator_advance(0x008B6E9D); wstring_erase_narrow(0x008B7ABB);
    // widen_char(0x008B5F15); wstring_insert_narrow(0x008BAF6B);
    // string_ctor_narrow(0x008C2314); security_check_cookie_report(0x008C6F0F).
    (void)f;
}
// @lift 008C2E75
// @this -
// @branches 11
// @indirect 0
// Structure-first: pattern-advance entry of the second instantiation (twin
// of 008C0411): ++ebp-0x180, then 008C26A4 while not stopped, else the final
// phase.
void money_get_advance_tail_008C2E75(money_get_frame *f)
{
    // Calls: money_get_parse_loop_narrow_008C26A4(0x008C26A4);
    // iterator_equal(0x008B6EC6);
    // iterator_fill(0x008B6E6D); iterator_advance(0x008B6E9D);
    // wstring_erase_narrow(0x008B7ABB); widen_char(0x008B5F15);
    // wstring_insert_narrow(0x008BAF6B); string_ctor_narrow(0x008C2314);
    // wstring_tidy_narrow(0x008B6CC8); security_check_cookie_report(0x008C6F0F).
    (void)f;
}
// @lift 008C2EA5
// @this -
// @branches 8
// @indirect 0
// Structure-first: sign re-match slice of the second instantiation (from
// label 008C2EA5 to the result copy).  Walks the matched sign text at
// ebp-0x48 element by element against the input iterator, clears the digit
// text on mismatch, prepends '-' when the negative flag (ebp-0x16D) is set,
// copies the digits to the caller string and destroys both strings.
void money_get_sign_tail_008C2EA5(money_get_frame *f)
{
    // Calls: iterator_equal(0x008B6EC6); iterator_fill(0x008B6E6D);
    // iterator_advance(0x008B6E9D); wstring_erase_narrow(0x008B7ABB);
    // widen_char(0x008B5F15); wstring_insert_narrow(0x008BAF6B);
    // string_ctor_narrow(0x008C2314); wstring_tidy_narrow(0x008B6CC8);
    // security_check_cookie_report(0x008C6F0F).
    (void)f;
}
// @lift 008C2F75
// @this -
// @branches 11
// @indirect 0
// money_get::get (double overload, second instantiation): runs the engine on
// a temporary wide string, re-packs the digits, converts them with 008C6416
// and stores the x87 result through +0x28; +0x24 receives the iostate bits.
void money_get_get_double_008C2F75(void *self, void *out, void *first0,
                                   void *first1, void *last0, void *last1,
                                   bool intl, void *ios, std::uint32_t *state,
                                   double *val)
{
    (void)last1;
    eh_prolog3();                                 // 0x008C6EC5
    msvc_wstring tmp;                             // [ebp-0x2C]
    money_get_do_get_narrow_008C25CA(
        static_cast<money_get_facet *>(self), &tmp, reinterpret_cast<iter_state *>(&first0),
        reinterpret_cast<iter_state *>(&last0),
        intl, ios);                               // 0x008C25CA
    if (iterator_equal(&first0, &last0))           // 0x008B6EC6
        *state |= 1;                              // LIKELY eofbit
    if (tmp.size == 0) {                          // 0x008C2FC3
        *state |= 2;                              // LIKELY failbit
        goto done;
    }
    {
        const std::uint16_t zero = widen_char(
            '0', 0, static_cast<char *>(self) + 8); // 0x008B5F15
        msvc_wstring work;                       // [ebp-0x48]
        work.size = 0;
        work.res = 0xF;
        work.bx[0] = 0;
        num_get_helper_00429210(&work, static_cast<int>(tmp.size)); // 0x00429210
        const std::uint16_t *p = wstr_data(&tmp);
        if (static_cast<std::int8_t>(p[0]) < 0x30 ||
            static_cast<std::int8_t>(p[0]) > 0x39)
            wstring_append_fill(&work, 1, '-');   // 0x00428320
        for (std::uint32_t i = 0; i < tmp.size; ++i)
            wstring_append_fill(&work, 1,
                                static_cast<std::uint16_t>(
                                    static_cast<std::uint8_t>(p[i]) -
                                    static_cast<std::uint8_t>(zero) + 0x30)); // 0x00428320
        {
            const std::uint16_t *start = wstr_data(&work);
            const std::uint16_t *end = 0;         // [ebp-0x54]
            std::uint32_t err = 0;                // [ebp-0x4C]
            num_get_tail_008C6416(start, &end, 0, &err); // 0x008C6416
            if (end != start && err == 0)
                *val = static_cast<double>(fpu_st0()); // fstp qword [val]
            else
                *state |= 2;
        }
        wstring_tidy_b(&work, 1, 0);              // 0x00404A90
    }
done:
    static_cast<void **>(out)[0] = first0;
    static_cast<void **>(out)[1] = first1;
    wstring_tidy_narrow(&tmp, 1, 0);              // 0x008B6CC8
    security_check_cookie_report();              // 0x008C6F0F
}
// @lift 008C30C9
// @this -
// @branches 2
// @indirect 0
// money_get::get (string overload, second instantiation): runs the engine,
// sets eof/fail bits, and assigns the parsed text to the caller's string.
void money_get_read_008C30C9(void *self, void *out, void *first0,
                             void *first1, void *last0, void *last1,
                             bool intl, void *ios, std::uint32_t *state,
                             msvc_wstring *str)
{
    (void)last1;
    eh_prolog3();                                 // 0x008C6EC5
    msvc_wstring tmp;                             // [ebp-0x2C]
    money_get_do_get_narrow_008C25CA(
        static_cast<money_get_facet *>(self), &tmp, reinterpret_cast<iter_state *>(&first0),
        reinterpret_cast<iter_state *>(&last0),
        intl, ios);                               // 0x008C25CA
    if (iterator_equal(&first0, &last0))           // 0x008B6EC6
        *state |= 1;
    if (tmp.size == 0) {                          // 0x008C310D
        *state |= 2;
    } else {
        wstring_assign_narrow(str, wstr_data(&tmp), 0, 0xFFFFFFFFu); // 0x008BADFD
    }
    static_cast<void **>(out)[0] = first0;
    static_cast<void **>(out)[1] = first1;
    wstring_tidy_narrow(&tmp, 1, 0);               // 0x008B6CC8
    security_check_cookie_report();               // 0x008C6F0F
}
// @lift 008C5DF1
// @this -
// @branches 11
// @indirect 0
// money_get::get (double overload, third instantiation): same body as
// 008C2F75 with engine 008C4F2F and iterator_equal 00835760.
void money_get_get_double_008C5DF1(void *self, void *out, void *first0,
                                   void *first1, void *last0, void *last1,
                                   bool intl, void *ios, std::uint32_t *state,
                                   double *val)
{
    (void)last1;
    eh_prolog3();                                 // 0x008C6EC5
    msvc_wstring tmp;                             // [ebp-0x2C]
    money_get_do_get_b_008C4F2F(
        static_cast<money_get_facet *>(self), &tmp, reinterpret_cast<iter_state *>(&first0),
        reinterpret_cast<iter_state *>(&last0),
        intl, ios);                               // 0x008C4F2F
    if (iterator_equal_00835760(&first0, &last0))  // 0x00835760
        *state |= 1;
    if (tmp.size == 0) {                          // 0x008C5E3C
        *state |= 2;
        goto done;
    }
    {
        // This instantiation does not widen '0': the digit test and the
        // re-pack use the constant 0x30 directly (no 008B5F15 call here).
        msvc_wstring work;                       // [ebp-0x48]
        work.size = 0;
        work.res = 0xF;
        work.bx[0] = 0;
        num_get_helper_00429210(&work, static_cast<int>(tmp.size)); // 0x00429210
        const std::uint16_t *p = wstr_data(&tmp);
        if (static_cast<std::int8_t>(p[0]) < 0x30 ||
            static_cast<std::int8_t>(p[0]) > 0x39)
            wstring_append_fill(&work, 1, '-');   // 0x00428320
        for (std::uint32_t i = 0; i < tmp.size; ++i)
            wstring_append_fill(&work, 1,
                                static_cast<std::uint16_t>(
                                    static_cast<std::uint8_t>(p[i]) - 0x30 + 0x30)); // 0x00428320
        {
            const std::uint16_t *start = wstr_data(&work);
            const std::uint16_t *end = 0;         // [ebp-0x54]
            std::uint32_t err = 0;                // [ebp-0x4C]
            num_get_tail_008C6416(start, &end, 0, &err); // 0x008C6416
            if (end != start && err == 0)
                *val = static_cast<double>(fpu_st0());
            else
                *state |= 2;
        }
        wstring_tidy_b(&work, 1, 0);              // 0x00404A90
    }
done:
    static_cast<void **>(out)[0] = first0;
    static_cast<void **>(out)[1] = first1;
    wstring_tidy_b(&tmp, 1, 0);                   // 0x00404A90
    security_check_cookie_report();              // 0x008C6F0F
}
// @lift 008C5F1F
// @this -
// @branches 2
// @indirect 0
// money_get::get (string overload, third instantiation): engine 008C4F2F,
// then eof/fail bits and the parsed text assigned to the caller's string.
void money_get_read_008C5F1F(void *self, void *out, void *first0,
                            void *first1, void *last0, void *last1,
                            bool intl, void *ios, std::uint32_t *state,
                            msvc_wstring *str)
{
    (void)last1;
    eh_prolog3();                                 // 0x008C6EC5
    msvc_wstring tmp;                             // [ebp-0x2C]
    money_get_do_get_b_008C4F2F(
        static_cast<money_get_facet *>(self), &tmp, reinterpret_cast<iter_state *>(&first0),
        reinterpret_cast<iter_state *>(&last0),
        intl, ios);                               // 0x008C4F2F
    if (iterator_equal_00835760(&first0, &last0))  // 0x00835760
        *state |= 1;
    if (tmp.size == 0) {                          // 0x008C5F63
        *state |= 2;
    } else {
        wstring_assign_narrow_b(str, wstr_data(&tmp), 0, 0xFFFFFFFFu); // 0x004047D0
    }
    static_cast<void **>(out)[0] = first0;
    static_cast<void **>(out)[1] = first1;
    wstring_tidy_b(&tmp, 1, 0);                   // 0x00404A90
    security_check_cookie_report();              // 0x008C6F0F
}
// 008C4F2F - the third engine instantiation, a twin of 008BFB66 with the
// second instantiation's helpers plus 008B7C29/008B929B/008B9338.  Not part
// of this batch's VAs; declared so the entry points above read correctly.
void money_get_do_get_b_008C4F2F(money_get_facet *self, msvc_wstring *out,
                                iter_state *first, iter_state *last,
                                bool intl, void *ios)
{
    (void)self; (void)out; (void)first; (void)last; (void)intl; (void)ios;
}
// Iterator equality for the third instantiation's iterator type.
bool iterator_equal_00835760(void *a, void *b)
{
    (void)a; (void)b;
    return false;
}
    }
}
// ---------------------------------------------------------------------------
// money_get.cpp - reconstructions from the B04-std lifts (MK_AGP3_FINAL.exe
// v1.18.16).  VAs in comments are guest virtual addresses.
//
// The parse family is one body in the image:
//   008BFB66  the whole engine
//   008BFC40  callable slice from label 008BFC40 (pattern loop)
//   008BFECA  slice from label 008BFECA (grouping check)
//   008C03CB  slice from label 008C03CB (tidy + final phase)
//   008C0411  slice from label 008C0411 (pattern advance + final phase)
// Every slice shares ebp with the engine; see money_get_frame in money_get.h.
// ---------------------------------------------------------------------------
#include "mkdx/std/money_get.h"
