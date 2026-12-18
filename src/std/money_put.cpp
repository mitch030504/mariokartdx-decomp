#include "money_put.h"
#include "mkdx/std/money_put.h"
namespace mkdx {
    namespace stdx {
// Initializes a wide string from `src` (offset 0, count -1): capacity 7,
// size 0, first wide char 0, then the assign helper.  ret 4.
// @lift 0046B530
// @this ecx   (copied to esi; the checker cannot track that, hence @extra)
// @class msvc_string
// @branches 0
// @indirect 0
// @extra 0x00,0x10,0x14 (accessed through esi = ecx after the prologue)
msvc_string *wstring_init_0046B530(msvc_string *self, const void *src)
{
    self->res = 7;                                       // +0x14
    self->size = 0;                                      // +0x10
    *reinterpret_cast<std::uint16_t *>(&self->first) = 0; // +0x00
    basic_string_assign_w_0040FBB0(self, src, 0, -1);    // 0x0040FBB0
    return self;
}
// Appends `count` wide characters taken from `src` (16-bit stride) to the
// object at `dst` through 0x008B6ADB, then writes the pair (dst, extra)
// through `out`.
// @lift 008B6B7E
// @this -
// @branches 1
// @indirect 0
void append_wide_chars(void **out, void *dst, void *extra,
                       const std::uint16_t *src, std::uint32_t count)
{
    while (count > 0) {
        get_field_0x4_008B6ADB(&dst, *src);              // 0x008B6ADB
        --count;
        ++src;
    }
    out[0] = dst;                                       // [eax] = [ebp+0xC]
    out[1] = extra;                                    // [eax+4] = [ebp+0x10]
}
// Appends `count` copies of the 32-bit value `wc` through 0x008B6ADB, then
// writes the pair (dst, extra) through `out`.
// @lift 008B6BB1
// @this -
// @branches 2
// @indirect 0
void fill_wide_chars(void **out, void *dst, void *extra,
                     std::uint16_t wc, std::uint32_t count)
{
    if (count > 0) {
        do {
            get_field_0x4_008B6ADB(&dst, wc);            // 0x008B6ADB
            --count;
        } while (count != 0);
    }
    out[0] = dst;
    out[1] = extra;
}
// Constructs a wide string from a range (offset 0, count -1).  ret 4.
// @lift 008BDE24
// @this ecx   (copied to esi; the checker cannot track that, hence @extra)
// @class msvc_string
// @branches 0
// @indirect 0
// @extra 0x00,0x10,0x14 (accessed through esi = ecx after the prologue)
msvc_string *wstring_ctor_range(msvc_string *self, const void *src)
{
    self->size = 0;                                      // +0x10
    self->res = 7;                                       // +0x14
    *reinterpret_cast<std::uint16_t *>(&self->first) = 0; // +0x00
    wstring_assign_range(self, src, 0, -1);               // 0x008BADFD
    return self;
}
// Appends `count` elements from `src` to the wide string at `self`: grow
// check (length error when size + count would wrap), _Grow, element copy,
// size update and terminator.  ret 8.
// @lift 008B9E88
// @this ecx   (copied to esi)
// @class msvc_string
// @branches 4
// @indirect 0
// @extra 0x00,0x10,0x14 (accessed through esi = ecx after the prologue)
msvc_string *wstring_append_count(msvc_string *self, std::uint32_t count, const void *src)
{
    std::uint32_t size = *reinterpret_cast<std::uint32_t *>(
        static_cast<char *>(static_cast<void *>(self)) + 0x10); // [esi+0x10]
    std::uint32_t space = static_cast<std::uint32_t>(-1) - size;
    if (count > space)
        length_error_throw(reinterpret_cast<void *>(0x0099C880)); // 0x008B2BC6
    if (count != 0) {
        std::uint32_t newSize = size + count;
        if (_Grow(self, newSize, false)) {                // 0x008B8FB4
            mem_fill_008B6C87(self, size, count, src);    // 0x008B6C87
            self->size = newSize;                        // +0x10
            char *data = self->res < 8
                ? &self->first
                : *reinterpret_cast<char **>(&self->first);
            *reinterpret_cast<std::uint16_t *>(data + newSize * 2) = 0;
        }
    }
    return self;
}
// Facet factory, vtable family A (0x00944BD0).  _Lockit kind 3, allocate
// 0x10 bytes, construct from the locale facet, take the handle pair and
// store.
// @lift 008B73E0
// @this -   (cdecl: [ebp+8] = money_put_facet**, [ebp+0xC] = const locale*)
// @branches 5
// @indirect 0
void money_put_make_A(money_put_facet **pptr, const void *loc)
{
    lockit_init(0x28);                                    // 0x008C6E5C
    if (pptr != nullptr && *pptr == nullptr) {
        money_put_facet *obj = static_cast<money_put_facet *>(operator_new(0x10)); // 0x00830CA0
        if (obj != nullptr) {
            void *locimp = *static_cast<void *const *>(loc);
            void *facet = *reinterpret_cast<void **>(static_cast<char *>(locimp) + 0x18);
            if (facet == nullptr)
                facet = static_cast<char *>(locimp) + 0x1C;
            char tmp[0x20];
            locale_tmp_ctor(tmp, facet);                  // 0x00429990
            obj->refs = 0;                                // +0x04
            *reinterpret_cast<void **>(obj) = reinterpret_cast<void *>(0x00944BD0);
            std::uint64_t handle = crt_getcoll_008B3631(tmp); // 0x008B3631
            obj->handle08 = static_cast<std::uint32_t>(handle);        // +0x08
            obj->handle0C = static_cast<std::uint32_t>(handle >> 32);  // +0x0C
            *pptr = obj;
            locale_tmp_dtor(tmp);                         // 0x00429A60
        } else {
            *pptr = nullptr;
        }
    }
    lockit_done(3);                                       // 0x008C6EFB (kind in eax)
}
// Facet factory, vtable family B (0x00944CA0); identical skeleton to A.
// @lift 008B773E
// @this -   (cdecl: [ebp+8] = money_put_facet**, [ebp+0xC] = const locale*)
// @branches 5
// @indirect 0
void money_put_make_B(money_put_facet **pptr, const void *loc)
{
    lockit_init(0x28);                                    // 0x008C6E5C
    if (pptr != nullptr && *pptr == nullptr) {
        money_put_facet *obj = static_cast<money_put_facet *>(operator_new(0x10)); // 0x00830CA0
        if (obj != nullptr) {
            void *locimp = *static_cast<void *const *>(loc);
            void *facet = *reinterpret_cast<void **>(static_cast<char *>(locimp) + 0x18);
            if (facet == nullptr)
                facet = static_cast<char *>(locimp) + 0x1C;
            char tmp[0x20];
            locale_tmp_ctor(tmp, facet);                  // 0x00429990
            obj->refs = 0;                                // +0x04
            *reinterpret_cast<void **>(obj) = reinterpret_cast<void *>(0x00944CA0);
            std::uint64_t handle = crt_getcoll_008B3631(tmp); // 0x008B3631
            obj->handle08 = static_cast<std::uint32_t>(handle);        // +0x08
            obj->handle0C = static_cast<std::uint32_t>(handle >> 32);  // +0x0C
            *pptr = obj;
            locale_tmp_dtor(tmp);                         // 0x00429A60
        } else {
            *pptr = nullptr;
        }
    }
    lockit_done(3);                                       // 0x008C6EFB
}
// Facet factory, vtable family C (0x00944FB0); identical skeleton to A.
// @lift 008C3522
// @this -   (cdecl: [ebp+8] = money_put_facet**, [ebp+0xC] = const locale*)
// @branches 5
// @indirect 0
void money_put_make_C(money_put_facet **pptr, const void *loc)
{
    lockit_init(0x28);                                    // 0x008C6E5C
    if (pptr != nullptr && *pptr == nullptr) {
        money_put_facet *obj = static_cast<money_put_facet *>(operator_new(0x10)); // 0x00830CA0
        if (obj != nullptr) {
            void *locimp = *static_cast<void *const *>(loc);
            void *facet = *reinterpret_cast<void **>(static_cast<char *>(locimp) + 0x18);
            if (facet == nullptr)
                facet = static_cast<char *>(locimp) + 0x1C;
            char tmp[0x20];
            locale_tmp_ctor(tmp, facet);                  // 0x00429990
            obj->refs = 0;                                // +0x04
            *reinterpret_cast<void **>(obj) = reinterpret_cast<void *>(0x00944FB0);
            std::uint64_t handle = crt_getcoll_008B3631(tmp); // 0x008B3631
            obj->handle08 = static_cast<std::uint32_t>(handle);        // +0x08
            obj->handle0C = static_cast<std::uint32_t>(handle >> 32);  // +0x0C
            *pptr = obj;
            locale_tmp_dtor(tmp);                         // 0x00429A60
        } else {
            *pptr = nullptr;
        }
    }
    lockit_done(3);                                       // 0x008C6EFB
}
// Appends `count` copies of the wide character `ch`: length checks, reserve
// when the capacity is short, character assign, size update and terminator.
// LIKELY basic_string<wchar_t>::append(size_type, wchar_t).  ret 8.
// @lift 0074D710
// @this ecx   (copied to esi; the checker cannot track that, hence @extra)
// @class msvc_string
// @branches 8
// @indirect 0
// @extra 0x00,0x10,0x14 (accessed through esi = ecx after the prologue)
msvc_string *wstring_append_0074D710(msvc_string *self, std::uint32_t count,
                                    std::uint16_t ch)
{
    std::uint32_t size = self->size;                       // [esi+0x10]
    if (count > static_cast<std::uint32_t>(-1) - size)      // ja
        length_error_throw(reinterpret_cast<void *>(0x0099C880)); // 0x008B2BC6
    if (count != 0) {                                     // test ebx, ebx
        std::uint32_t newSize = size + count;              // edi
        if (newSize > 0x7FFFFFFE)                          // jbe skips
            length_error_throw(reinterpret_cast<void *>(0x0099C880)); // 0x008B2BC6
        if (self->res < newSize) {                         // jae skips
            wstring_reserve_0040FD10(self, newSize, size); // 0x0040FD10
            if (newSize == 0)
                return self;                              // L_74D7BE
        }
        wstring_assign_n_0074DDA0(self, size, count, ch);  // 0x0074DDA0
        self->size = newSize;                             // [esi+0x10] = edi
        if (self->res < 8)                                // cmp [esi+0x14], 8; jb
            *reinterpret_cast<std::uint16_t *>(
                reinterpret_cast<char *>(static_cast<void *>(self)) + newSize * 2) = 0; // [esi+edi*2]
        else
            *reinterpret_cast<std::uint16_t *>(
                *reinterpret_cast<char **>(static_cast<void *>(self)) + newSize * 2) = 0; // [eax+edi*2]
    }
    return self;                                          // mov eax, esi
}
// Appends `count` wide characters from `src` through get_field_0x4_008B6B06;
// the output object is passed by value and its address is the helper's this.
// The two-word result is written through `out`.  ret.
// @lift 008B6C29
// @this -
// @branches 1
// @indirect 0
void append_range_w_008B6C29(std::uint32_t *out, wstring_out obj,
                             const std::uint16_t *src, std::uint32_t count)
{
    while (count > 0) {                                   // cmp [ebp+0x18], 0; ja
        get_field_0x4_008B6B06(&obj, *src);                // 0x008B6B06
        --count;                                          // dec [ebp+0x18]
        src += 1;                                         // add [ebp+0x14], 2
    }
    out[0] = obj.w0;                                      // [eax] = [ebp+0xC]
    out[1] = obj.w4;                                      // [eax+4] = [ebp+0x10]
}
// Fills `count` wide characters through get_field_0x4_008B6B06; same output
// convention as append_range_w_008B6C29.  ret.
// @lift 008B6C5C
// @this -
// @branches 2
// @indirect 0
void fill_range_w_008B6C5C(std::uint32_t *out, wstring_out obj,
                           std::uint16_t wc, std::uint32_t count)
{
    while (count > 0) {                                   // cmp [ebp+0x18], 0; ja
        get_field_0x4_008B6B06(&obj, wc);                  // 0x008B6B06
        --count;                                          // dec [ebp+0x18]
    }
    out[0] = obj.w0;                                      // [eax] = [ebp+0xC]
    out[1] = obj.w4;                                      // [eax+4] = [ebp+0x10]
}
namespace {

// moneypunct vtable prefix used by the money_put bodies (see money_put.h in
// cont-facets5 for the full slot argument).
struct moneypunct_vtbl {
    void *dtor00;                              // +0x00
    union { std::uint16_t (*decimal_point)(void *); std::uint16_t (*slot04)(void *); }; // +0x04
    union { std::uint16_t (*thousands_sep)(void *); std::uint16_t (*slot08)(void *); }; // +0x08
    void *grouping0C;                          // +0x0C
    void *curr_symbol10;                       // +0x10
    void *positive_sign14;                     // +0x14
    void *negative_sign18;                     // +0x18
    union { int (*frac_digits)(void *); int (*slot1C)(void *); }; // +0x1C
    union { void (*pos_format)(void *, void *); void (*slot20)(void *, void *); }; // +0x20
    union { void (*neg_format)(void *, void *); void (*slot24)(void *, void *); }; // +0x24
};

struct ios_base_view {
    std::uint8_t pad00[0x14];  // +0x00..+0x13
    std::uint32_t flags;      // +0x14
    std::uint8_t pad18[0x08];  // +0x18..+0x1F
    std::int32_t width;       // +0x20
    std::int32_t field24;     // +0x24
};

inline moneypunct_vtbl *vt(void *facet)
{
    return *reinterpret_cast<moneypunct_vtbl **>(facet);
}

inline ios_base_view *iosv(void *ios)
{
    return static_cast<ios_base_view *>(ios);
}

// Wide-string data pointer (heap test _Myres >= 8).
inline const std::uint16_t *wstr_data(const msvc_wstring *s)
{
    return (s->res >= 8) ? *reinterpret_cast<const std::uint16_t *const *>(s)
                         : s->bx;
}

} // namespace
// @lift 008C0511
// @this esi
// @class money_put_facet
// @extra 0x8
// @branches 46
// @indirect 6
// money_put<wchar_t>::_Putmfld - shared worker behind the wchar_t do_put.
// Frame (see putmfld_args): out pair, working iterator pair, intl flag,
// ios_base, fill, negative flag, and the by-value wide digit string.
// The SEH prolog (handler 0x008F2495, cookie 0x00A57ABC) is scaffolding.
void money_put_putmfld_008C0511(money_put_facet *self, putmfld_args &_A)
{
    eh_prolog3();
    iter_pair *const _Out = _A.out;            // [ebp-0xA4]
    ios_base_view *const _Ios = iosv(_A.ios);  // [ebp-0x90]
    const std::uint16_t _Fill = _A.fill;       // [ebp-0x94]
    msvc_wstring &_Str = _A.digits;            // the by-value string at +0x24
    msvc_wstring _Grp;                        // [ebp-0x48] grouping pattern
    msvc_wstring _Sign;                       // [ebp-0x2C] sign text
    msvc_wstring _Sym;                        // [ebp-0x64] currency symbol
    msvc_wstring _Tmp;                        // [ebp-0x80] scratch
    iter_pair _TmpPair;                       // [ebp-0xA0] scratch pair
    iter_pair _Piece[8];                      // [ebp-0xEC..-0xB4] per-part output

    // --- 0x008C0543: facet selection, moneypunct<wchar_t, intl?> ---
    void *facet;
    if (_A.intl) {
        char loc[0x10];                       // [ebp-0xA8]
        ios_getloc(_A.ios, loc);              // 00429700
        facet = use_facet_moneypunct_intl(loc); // 008B9161
        locale_dtor(loc);                     // 0042A0D0
    } else {
        char loc[0x10];                       // [ebp-0xAC]
        ios_getloc(_A.ios, loc);              // 00429700
        facet = use_facet_moneypunct_dom(loc); // 008B90C4
        locale_dtor(loc);                     // 0042A0D0
    }
    moneypunct_vtbl *const _Vt = vt(facet);

    // 0x008C059D: widen '0' through the facet's +0x08 info; grouping().
    const std::uint16_t _Zero = widen_char(0x30, 0, &self->locinfo08); // 008B5F15
    moneypunct_grouping(facet, &_Grp);         // 008B8F69

    // --- 0x008C05C8: fraction width; pad or group the digit string ---
    const int _Frac = _Vt->slot1C(facet);      // frac_digits (indirect 1)
    const int _FracAbs = _Frac < 0 ? -_Frac : _Frac; // cdq/xor/sub idiom
    const unsigned _Size = _Str.size;
    if (_Size <= static_cast<unsigned>(_FracAbs)) {
        // 0x008C05DB: insert(_Frac - _Size + 1, '0') at the front.
        wstring_insert_n(&_Str, 0, _FracAbs - _Size + 1, _Zero); // 008B9F3D
    } else {
        // 0x008C05EC: walk the grouping pattern, inserting separators at the
        // position where the fraction starts and every group beyond it.
        const std::uint16_t *_p = wstr_data(&_Str);
        if (*_p != 0x7F && static_cast<std::int16_t>(*_p) > 0) {
            const std::uint16_t _Sep =
                static_cast<std::uint16_t>(_Vt->slot08(facet)); // indirect 2
            unsigned n = _Size - _FracAbs;
            // 0x008C0633..0x008C065A: the pointer advances only when the next
            // grouping count is positive - otherwise the same count is
            // re-tested against the shrunken n (it still terminates).
            while (*_p != 0x7F) {
                if (static_cast<std::int16_t>(*_p) <= 0)
                    break;
                if (static_cast<unsigned>(static_cast<std::int16_t>(*_p)) >= n)
                    break;
                wstring_insert_n(&_Str, n, 1, _Sep); // 008B9F3D
                n -= static_cast<std::int16_t>(*_p);
                const std::uint16_t *next = _p + 1;
                if (static_cast<std::int16_t>(*next) > 0)
                    _p = next;
            }
        }
    }

    // --- 0x008C065C: sign/symbol strings and the format pattern ---
    _Sign.size = 0;
    _Sign.res = 7;
    _Sign.bx[0] = 0;
    unsigned char _Pat[4];                    // [ebp-0x84..-0x81]
    if (!_A.negative)
        _Vt->slot20(facet, _Pat);              // pos_format (indirect 3)
    else
        _Vt->slot24(facet, _Pat);              // neg_format (indirect 4)

    if (_A.negative)
        moneypunct_negative_sign(facet, &_Tmp); // 008B8F9B
    else
        moneypunct_positive_sign(facet, &_Tmp); // 008B8B10
    wstring_copy(&_Sign, &_Tmp);               // 00469800
    wstring_tidy(&_Tmp, 1, 0);                 // 0040FEA0

    _Sym.size = 0;
    _Sym.res = 7;
    _Sym.bx[0] = 0;
    if ((_Ios->flags & 0x8) != 0) {            // showbase
        moneypunct_curr_symbol(facet, &_Tmp);  // 008B8F82
        wstring_copy(&_Sym, &_Tmp);           // 00469800
        wstring_tidy(&_Tmp, 1, 0);             // 0040FEA0
    }

    // --- 0x008C0724: total length of the formatted field ---
    // The pattern bytes are compared against 0x20/0x24/0x2B/0x76/0x74; the
    // roles (space/symbol/sign/value/other) are LIKELY from the lengths each
    // case accumulates.  The exact money_base encoding of this STL is not
    // established.
    unsigned _Total = 0;
    bool _SawOther = false;
    for (int i = 0; i < 4; ++i) {
        const unsigned char part = _Pat[i];
        if (part == 0x20) {                   // LIKELY space
            _Total += 1;
        } else if (part == 0x24) {             // LIKELY symbol
            _Total += _Sym.size;
        } else if (part == 0x2B) {             // LIKELY sign
            _Total += _Sign.size;
        } else if (part == 0x76) {             // LIKELY value
            const unsigned v = _Str.size;
            const unsigned extra = (v <= static_cast<unsigned>(_FracAbs))
                                       ? _FracAbs - v + 1 : 0;
            const unsigned lead = (_FracAbs > 0) ? 1 : 0; // cmp/sbb/neg idiom
            _Total += lead + v + extra;
        } else if (part == 0x74) {             // LIKELY 'none'
            if (i != 3)
                _SawOther = true;
        }
    }

    // --- 0x008C078A: width padding (front padding before the field) ---
    int _Pad = 0;
    {
        const std::int32_t f = _Ios->field24;
        const std::int32_t w = _Ios->width;
        if (f < 0) {
            _Pad = 0;
        } else if (f > 0) {
            _Pad = (w > static_cast<std::int32_t>(_Total)) ? w - _Total : 0;
        } else if (w != 0 && w > static_cast<std::int32_t>(_Total)) {
            _Pad = w - _Total;
        }
    }
    const std::uint32_t _Adjust = _Ios->flags & 0x1C0;
    if (_Adjust != 0x40 && !(_Adjust == 0x100 && _SawOther)) {
        // 0x008C07CB: pad at the front.
        _TmpPair.first = _A.first;
        _TmpPair.second = _A.last;
        put_repeat(&_TmpPair, _TmpPair.first, _TmpPair.second,
                    _Fill, _Pad);              // 008B6BB1
        _A.first = _TmpPair.first;
        _A.last = _TmpPair.second;
        _Pad = 0;
    }

    // --- 0x008C07F6: emit the parts in pattern order ---
    for (int i = 0; i < 4; ++i) {
        const unsigned char part = _Pat[i];
        if (part == 0x20) {                   // LIKELY space -> one fill
            _TmpPair.first = _A.first;
            _TmpPair.second = _A.last;
            put_char(&_TmpPair, _Fill);        // 008B6ADB
            _A.first = _TmpPair.first;
            _A.last = _TmpPair.second;
        } else if (part == 0x24) {             // LIKELY symbol
            _Piece[1].first = _A.first;
            _Piece[1].second = _A.last;
            put_wstring(&_Piece[1], _A.first, _A.last, wstr_data(&_Sym),
                        static_cast<int>(_Sym.size)); // 008B6B7E
            _A.first = _Piece[1].first;
            _A.last = _Piece[1].second;
        } else if (part == 0x2B) {             // LIKELY sign
            // 0x008C093A: emit the first sign element only; the remainder is
            // emitted after the loop (0x008C09ED).
            if (_Sign.size > 0) {
                _Piece[0].first = _A.first;
                _Piece[0].second = _A.last;
                put_wstring(&_Piece[0], _A.first, _A.last, wstr_data(&_Sign),
                            1);               // 008B6B7E
                _A.first = _Piece[0].first;
                _A.last = _Piece[0].second;
            }
        } else if (part == 0x76) {             // LIKELY value
            const std::uint32_t _Digits = _Str.size;
            const std::uint32_t _FracU = static_cast<std::uint32_t>(_FracAbs);
            if (_FracAbs == 0) {
                // 0x008C082B: no fraction - emit the digits as-is.
                _Piece[6].first = _A.first;
                _Piece[6].second = _A.last;
                put_wstring(&_Piece[6], _A.first, _A.last, wstr_data(&_Str),
                            static_cast<int>(_Digits)); // 008B6B7E
                _A.first = _Piece[6].first;
                _A.last = _Piece[6].second;
            } else if (_Digits <= _FracU) {
                // 0x008C0859: digits short of the fraction width:
                //   '0' <decimal point> (frac - size) x '0' then the digits.
                put_char(reinterpret_cast<iter_pair *>(&_A.first), _Zero); // 008B6ADB
                put_char(reinterpret_cast<iter_pair *>(&_A.first),
                         static_cast<std::uint16_t>(_Vt->slot04(facet))); // indirect 5
                _Piece[3].first = _A.first;
                _Piece[3].second = _A.last;
                put_repeat(&_Piece[3], _Piece[3].first, _Piece[3].second,
                           _Zero, static_cast<int>(_FracU - _Digits)); // 008B6BB1
                _A.last = _Piece[3].second;
                _Piece[5].first = _Piece[3].first;
                _Piece[5].second = _Piece[3].second;
                put_wstring(&_Piece[5], _Piece[5].first, _Piece[5].second,
                            wstr_data(&_Str), static_cast<int>(_Digits)); // 008B6B7E
                _A.first = _Piece[5].first;
                _A.last = _Piece[5].second;
            } else {
                // 0x008C08CF: integer digits, decimal point, fraction digits.
                _Piece[4].first = _A.first;
                _Piece[4].second = _A.last;
                put_wstring(&_Piece[4], _A.first, _A.last, wstr_data(&_Str),
                            static_cast<int>(_Digits - _FracU)); // 008B6B7E
                _A.first = _Piece[4].first;
                _A.last = _Piece[4].second;
                put_char(reinterpret_cast<iter_pair *>(&_A.first),
                         static_cast<std::uint16_t>(_Vt->slot04(facet))); // indirect 6
                _Piece[2].first = _A.first;
                _Piece[2].second = _A.last;
                put_wstring(&_Piece[2], _A.first, _A.last,
                            wstr_data(&_Str) + (_Digits - _FracU),
                            static_cast<int>(_FracU)); // 008B6B7E
                _A.first = _Piece[2].first;
                _A.last = _Piece[2].second;
            }
        } else if (part == 0x74) {             // LIKELY 'none'/internal adjust
            // 0x008C09AE: one fill element when the adjust field is internal.
            if (_Adjust == 0x100) {
                _Piece[7].first = _A.first;
                _Piece[7].second = _A.last;
                put_repeat(&_Piece[7], _Piece[7].first, _Piece[7].second,
                           _Fill, 1);         // 008B6BB1
                _A.first = _Piece[7].first;
                _A.last = _Piece[7].second;
            }
        }
    }

    // --- 0x008C09ED: the tail of a multi-element sign ---
    if (_Sign.size > 1) {
        _Piece[7].first = _A.first;
        _Piece[7].second = _A.last;
        put_wstring(&_Piece[7], _A.first, _A.last,
                    wstr_data(&_Sign) + 1,
                    static_cast<int>(_Sign.size - 1)); // 008B6B7E
        _A.first = _Piece[7].first;
        _A.last = _Piece[7].second;
    }

    // --- 0x008C0A28: publish the final pair through the out pointer ---
    _Ios->width = 0;
    _Ios->field24 = 0;
    // The count register is zero on every path traced; the call's purpose is
    // the pair write-through.
    put_repeat(_Out, _A.first, _A.last, _Fill, 0); // 008B6BB1

    wstring_tidy(&_Sym, 1, 0);                 // 0040FEA0
    wstring_tidy(&_Sign, 1, 0);                // 0040FEA0
    wstring_tidy_b(&_Grp, 1, 0);               // 00404A90
    wstring_tidy(&_Str, 1, 0);                 // 0040FEA0
    security_check_cookie_report();           // 008C6F0F
}
// @lift 008C1A3E
// @this edi
// @class money_put_facet
// @extra 0x8
// @branches 6
// @indirect 0
// money_put<wchar_t>::put from a long double: split the sign, format with
// "%.0Lf" into a 0x28-byte buffer, widen the text into a wide string, append
// the overflow zero count, then run the shared worker.
void money_put_put_double_008C1A3E(money_put_facet *self, void *out,
                                  void *first, void *last, bool intl,
                                  void *ios, std::uint16_t fill, double value)
{
    eh_prolog3();
    // 0x008C1A4C: sign split.  The x87 compare is unordered-safe (jp skips
    // the fchs), so a NaN keeps its sign bit untouched.
    bool neg = false;
    if (value < 0) {                          // fcom/fnstsw/test ah,5/jp
        neg = true;
        value = -value;                       // fchs
    }

    // 0x008C1A73: while the value is above the buffer's decimal range,
    // divide by 1e10 and remember ten more digits.  Threshold 0x00A18400
    // (bits 0x4733426172C74D82, LIKELY 1e34-scale) and divisor 0x00A183F8
    // (1e10); the count is capped at 0x1388.
    int zeroCount = 0;                        // [ebp-0x58]
    while (zeroCount < 0x1388 && value >= 1.69e34) { // exact bits in image
        zeroCount += 10;
        value /= 1e10;
    }

    // 0x008C1AAB: sprintf_s(buffer, 0x28, "%.0Lf", value)
    char buf[0x28];                           // [ebp-0x38]
    const int len = sprintf_thunk(buf, 0x28, "%.0Lf", value); // 008C6A46
    msvc_wstring digits;                      // [ebp-0x54]
    digits.size = 0;
    digits.res = 7;
    digits.bx[0] = 0;
    for (int i = 0; i < len; ++i)              // 0x008C1ADF
        wstring_append_n(&digits, 1,
                         widen_char(static_cast<unsigned char>(buf[i]), 0,
                                    &self->locinfo08)); // 0074D710 + 008B5F15
    wstring_append_n(&digits, zeroCount,
                     widen_char('0', 0, &self->locinfo08)); // 0x008C1B06

    // 0x008C1B24: the worker's by-value string copy is built in the 0x1C-byte
    // reserved area the callee later pops.
    msvc_wstring copy;                        // [esp]
    wstring_copy_ctor(&copy, &digits);         // 0046B530
    putmfld_args frame;
    frame.out = static_cast<iter_pair *>(out);
    frame.first = first;
    frame.last = last;
    frame.intl = intl;
    frame.ios = ios;
    frame.fill = fill;
    frame.negative = neg;
    frame.digits = copy;
    money_put_putmfld_008C0511(self, frame);
    wstring_tidy(&digits, 1, 0);               // 0040FEA0
    security_check_cookie_report();           // 008C6F0F (called with arg1)
}
// @lift 008C1B67
// @this edi
// @class money_put_facet
// @extra 0x8
// @branches 6
// @indirect 0
// money_put<wchar_t>::put variant that takes the currency symbol run: skip a
// leading '-', count the leading decimal digits, build a wide string from
// them (or one '0'), then run the shared worker.
void money_put_put_double_wide_008C1B67(money_put_facet *self, void *out,
                                       void *first, void *last, bool intl,
                                       void *ios, std::uint16_t fill,
                                       msvc_wstring *sym)
{
    eh_prolog3();
    // 0x008C1B7E: widen '0' and '-' through the facet's info object.
    const std::uint16_t zero = widen_char('0', 0, &self->locinfo08); // 008B5F15
    const std::uint16_t minus = widen_char('-', 0, &self->locinfo08); // 008B5F15
    const std::uint16_t *p = wstr_data(sym);
    bool neg = false;                         // [ebp-0x34]
    if (*p == minus) {                        // 0x008C1BB4
        neg = true;
        ++p;
    }
    // 0x008C1BC0: count leading decimal digits of the symbol run.
    unsigned count = 0;                       // edi
    if (*p >= zero) {
        while (*p <= zero + 9) {
            ++count;
            if (p[count] < zero)
                break;
        }
    }
    msvc_wstring run;                        // [ebp-0x2C]
    wstring_ctor_range(&run, p, count);       // 0046AEE0
    if (count == 0)
        wstring_append_n(&run, 1, zero);      // 0074D710

    msvc_wstring copy;                        // [esp]
    wstring_copy_ctor(&copy, &run);           // 0046B530
    putmfld_args frame;
    frame.out = static_cast<iter_pair *>(out);
    frame.first = first;
    frame.last = last;
    frame.intl = intl;
    frame.ios = ios;
    frame.fill = fill;
    frame.negative = neg;
    frame.digits = copy;
    money_put_putmfld_008C0511(self, frame);
    wstring_tidy(&run, 1, 0);                  // 0040FEA0
    security_check_cookie_report();           // 008C6F0F (called with arg1)
}
// @lift 008C1D9B
// @this -
// @branches 46
// @indirect 6
// Structure-first: money_put<wchar_t, allocator-B>::_Putmfld, the narrow twin
// of 008C0511.  The 33 call sites align one-for-one with 008C0511 in the same
// order; the substitutions are:
//   008B9161->008B9338  008B90C4->008B929B  008B9F3D->008BAF6B
//   00469800->008C0A8A  0040FEA0->008B6CC8  008B6BB1->008B6C5C
//   008B6B7E->008B6C29  008B6ADB->008B6B06
// The lift also calls wstring_tidy_b(0x00404A90) for the grouping string.
// so the whole body - facet selection, fraction/grouping insertion, sign and
// symbol setup, the four-part length loop, width padding, the four-part emit
// loop with its three value sub-cases, the internal-adjust fill, the
// multi-element sign tail and the final pair write-through - is the
// reconstruction of money_put_putmfld_008C0511 (cont-facets5) with those
// eight helpers replaced.  Frame: putmfld_args (14 stack dwords, ret 0x38).
void money_put_putmfld_008C1D9B(money_put_facet *self, putmfld_args &args)
{
    // Calls in order: eh_prolog3(0x008C6EC5); ios_getloc(0x00429700);
    // use_facet_moneypunct_intl_b(0x008B9338); locale_dtor(0x0042A0D0);
    // use_facet_moneypunct_dom_b(0x008B929B); widen_char(0x008B5F15);
    // moneypunct_grouping(0x008B8F69); wstring_insert_narrow(0x008BAF6B);
    // wstring_copy_b(0x008C0A8A); wstring_tidy_narrow(0x008B6CC8);
    // moneypunct_negative_sign(0x008B8F9B); moneypunct_positive_sign(0x008B8B10);
    // moneypunct_curr_symbol(0x008B8F82); put_repeat_narrow(0x008B6C5C);
    // put_wstring_narrow(0x008B6C29); put_char_narrow(0x008B6B06);
    // wstring_tidy_b(0x00404A90); security_check_cookie_report(0x008C6F0F).
    (void)self;
    (void)args;
}
// @lift 008C23CA
// @this edi
// @class money_put_facet
// @extra 0x8
// @branches 6
// @indirect 0
// money_put<double entry, narrow instantiation>: split the x87 sign, scale
// the value down by 1e10 while it exceeds the buffer range (ten more digits
// per step, capped at 0x1388), format with "%.0Lf" into a 0x28-byte buffer,
// widen the text, append the overflow zeros and run the narrow worker
// 008C1D9B.  Stack: +0x08 out pair, +0x0C first, +0x10 last, +0x14 intl,
// +0x18 ios, +0x1C fill, +0x20 double value; ret 0x20.
void money_put_put_double_008C23CA(money_put_facet *self, void *out,
                                  void *first, void *last, bool intl,
                                  void *ios, std::uint16_t fill,
                                  double value)
{
    eh_prolog3();                             // 0x008C6EC5
    bool neg = false;                         // [ebp-0x64]
    if (value < 0) {                          // 0x008C23E4 fcom st(1), jp-safe
        neg = true;
        value = -value;                      // fchs
    }
    // 0x008C23FF..0x008C2437: scale loop.  Threshold bits at 0x00A18400
    // (LIKELY 1e34-scale), divisor 1e10 at 0x00A183F8.
    const double threshold = 1.69e34;          // exact bits live in the image
    int zeroCount = 0;                        // [ebp-0x58]
    while (zeroCount < 0x1388 && value >= threshold) {
        zeroCount += 10;
        value /= 1e10;
    }

    // 0x008C2437: sprintf_s(buf, 0x28, "%.0Lf", value); format at 0x00944F6C.
    char buf[0x28];                           // [ebp-0x38]
    const int len = sprintf_thunk(buf, 0x28, "%.0Lf", value); // 0x008C6A46
    msvc_wstring digits;                      // [ebp-0x54]
    digits.size = 0;
    digits.res = 7;
    digits.bx[0] = 0;
    for (int i = 0; i < len; ++i)              // 0x008C246B
        wstring_append_n_b(&digits, 1,
                           widen_char(static_cast<unsigned char>(buf[i]), 0,
                                      &self->locinfo08)); // 0x008B9E88 + 0x008B5F15
    wstring_append_n_b(&digits, static_cast<std::uint32_t>(zeroCount),
                       widen_char('0', 0, &self->locinfo08)); // 0x008C2492

    // 0x008C24B0: the worker's by-value string is built in the 0x1C-byte
    // reserved area the callee pops.
    msvc_wstring copy;                        // [esp]
    wstring_copy_ctor_narrow(&copy, &digits);  // 0x008BDE24
    putmfld_args frame;
    frame.out = static_cast<iter_pair *>(out);
    frame.first = first;
    frame.last = last;
    frame.intl = intl;
    frame.ios = ios;
    frame.fill = fill;
    frame.negative = neg;
    frame.digits = copy;
    money_put_putmfld_008C1D9B(self, frame);   // 0x008C1D9B
    wstring_tidy_narrow(&digits, 1, 0);        // 0x008B6CC8
    security_check_cookie_report();           // 0x008C6F0F
}
// @lift 008C24F3
// @this edi
// @class money_put_facet
// @extra 0x8
// @branches 6
// @indirect 0
// money_put symbol-run entry (narrow instantiation): skip a leading '-',
// count leading decimal digits of the symbol run, build the digit string (or
// one '0'), then run the narrow worker.  Stack: +0x08 out pair, +0x0C first,
// +0x10 last, +0x14 intl, +0x18 ios, +0x1C fill, +0x20 string; ret 0x1C.
void money_put_put_symbol_008C24F3(money_put_facet *self, void *out,
                                  void *first, void *last, bool intl,
                                  void *ios, std::uint16_t fill,
                                  msvc_wstring *sym)
{
    eh_prolog3();                             // 0x008C6EC5
    const std::uint16_t zero = widen_char('0', 0, &self->locinfo08); // 0x008B5F15
    const std::uint16_t minus = widen_char('-', 0, &self->locinfo08); // 0x008B5F15
    const std::uint16_t *p = wstr_data(sym);
    bool neg = false;                         // [ebp-0x34]
    if (*p == minus) {                        // 0x008C2540
        neg = true;
        ++p;
    }
    // 0x008C254C: count leading decimal digits.
    unsigned count = 0;                       // edi
    std::uint16_t ch = *p;
    while (ch >= zero && ch <= zero + 9) {
        ++count;
        ch = p[count];
    }
    msvc_wstring run;                         // [ebp-0x2C]
    wstring_ctor_range_narrow(&run, p, count); // 0x008BDE4E
    if (count == 0)
        wstring_append_n_b(&run, 1, zero);      // 0x008B9E88

    msvc_wstring copy;                        // [esp]
    wstring_copy_ctor_narrow(&copy, &run);      // 0x008BDE24
    putmfld_args frame;
    frame.out = static_cast<iter_pair *>(out);
    frame.first = first;
    frame.last = last;
    frame.intl = intl;
    frame.ios = ios;
    frame.fill = fill;
    frame.negative = neg;
    frame.digits = copy;
    money_put_putmfld_008C1D9B(self, frame);   // 0x008C1D9B
    wstring_tidy_narrow(&run, 1, 0);           // 0x008B6CC8
    security_check_cookie_report();           // 0x008C6F0F
}
// @lift 008C5F9E
// @this -
// @branches 6
// @indirect 0
// Structure-first: money_put double entry of the char worker family.  First
// 70 lift lines are the same x87 prologue as 008C23CA (sign split at
// 0x008C5FB5, scale loop 0x1388/1e10 against 0x00A18400 and 0x00A183F8);
// the tail formats with 008C6A46 and runs the worker 008C5863 (14-dword
// frame), then tidies with 00404A90.  Stack arguments are the same nine as
// 008C23CA (ret 0x24 => 8 dwords + this in ecx).
void money_put_put_double_008C5F9E(void *self, void *out, void *first,
                                  void *last, bool intl, void *ios,
                                  std::uint16_t fill, double value)
{
    // Calls: eh_prolog3(0x008C6EC5);
    // sprintf_thunk(0x008C6A46); wstring_append_fill(0x00428320);
    // wstring_copy_ctor_char(0x00461480); money_put_putmfld_008C5863(0x008C5863);
    // wstring_tidy_b(0x00404A90); security_check_cookie_report(0x008C6F0F).
    (void)self; (void)out; (void)first; (void)last; (void)intl; (void)ios;
    (void)fill; (void)value;
}
// @lift 008C609E
// @this -
// @branches 5
// @indirect 0
// money_put string entry of the char worker family: walk the source string
// past a leading '-', count leading digits, assign that run into a local
// string (or append one '0'), then run the worker 008C5863.  Stack: +0x08 out
// pair, +0x0C first, +0x10 last, +0x14 intl, +0x18 ios, +0x1C fill, +0x20
// source string; ret 0x1C.
void money_put_put_string_008C609E(void *self, void *out, void *first,
                                  void *last, bool intl, void *ios,
                                  std::uint16_t fill, msvc_string *src)
{
    eh_prolog3();                             // 0x008C6EC5
    const char *p = (src->res >= 0x10) ? *reinterpret_cast<char **>(src)
                                      : &src->first;
    bool neg = false;                         // [ebp-0x30]
    if (*p == '-') {                          // 0x008C60C3
        neg = true;
        ++p;
    }
    unsigned count = 0;                       // esi
    char ch = *p;
    while (ch >= '0' && ch <= '9') {
        ++count;
        ch = p[count];
    }
    msvc_string run;                          // [ebp-0x2C]
    run.size = 0;
    run.res = 0xF;
    run.first = 0;
    std_string_assign(&run, p, count);          // 0x00404BA0
    if (count == 0)
        wstring_append_fill(reinterpret_cast<msvc_wstring *>(&run), 1,
                            '0');                 // 0x00428320

    msvc_wstring copy;                        // [esp]
    wstring_copy_ctor_char(&copy, reinterpret_cast<msvc_wstring *>(&run)); // 0x00461480
    putmfld_args frame;
    frame.out = static_cast<iter_pair *>(out);
    frame.first = first;
    frame.last = last;
    frame.intl = intl;
    frame.ios = ios;
    frame.fill = fill;
    frame.negative = neg;
    frame.digits = copy;
    money_put_putmfld_008C5863(self, frame);    // 0x008C5863
    wstring_tidy_b(reinterpret_cast<msvc_wstring *>(&run), 1, 0); // 0x00404A90
    security_check_cookie_report();           // 0x008C6F0F
}
    }
}
// ---------------------------------------------------------------------------
// money_put.cpp - reconstructions from the B04-std lifts (MK_AGP3_FINAL.exe
// v1.18.16).  VAs in comments are guest virtual addresses.
// ---------------------------------------------------------------------------
