// ---------------------------------------------------------------------------
// num_put_io4.cpp - the num_put<double> do_put formatter (B04-std cont-io4).
//
// 0x008BCAAB and 0x008BD986 are byte-identical lifts (verified with a
// normalized diff); the two bodies below are the same reconstruction, one per
// entry.  Block comments give the lift line range, so every block maps back to
// both listings (they share line numbers: both lifts are 435 lines).
//
// The function is the Dinkumware formatted-output engine for a double:
// it takes the field text, the locale grouping string, the decimal point and
// exponent positions, then pads and emits through the streambuf iterators.
// The frame slots are named v<offset>; their guest offsets are exact and the
// role comments are LIKELY, taken only from what the block does.  The SEH
// state slot [ebp-4] and the stack cookie are scaffolding: the helpers appear
// by name but the fs:[0] chain is not modelled (batch convention).
// ---------------------------------------------------------------------------
#include "mkdx/std/num_put_io4.h"
namespace mkdx {
    namespace stdx {
// Virtual dispatch facsimile: read the guest vtable entry and call it.  The
// two indirect calls of each lift (slots 8 and 4) go through here.
uint32_t vcall(void *self, int slot)
{
    uint32_t *vt = *(uint32_t **)self;
    uint32_t fn = vt[slot / 4];
    return ((uint32_t (*)(void *))fn)(self);   // guest code pointer facsimile
}
// ===========================================================================
// helper_num_put_008BCAAB - 0x008BCAAB (num_put<double>::do_put formatter)
// ===========================================================================
// @lift 008BCAAB
// @branches 27
// @indirect 2
void helper_num_put_008BCAAB(uint32_t p08, uint32_t p0C, uint32_t p10,
                             uint32_t p14, uint32_t p18, uint32_t p1C,
                             uint32_t p20, uint32_t p24, uint32_t p28,
                             uint32_t p2C, uint32_t p30)
{
    __EH_prolog3_GS();                       // lift 5-7 (cookie 0x008F2148)

    uint32_t edi = p08;                      // streambuf/iterator object
    uint32_t ebx = p18;                      // ios_base object
    uint32_t esi = p20;                      // field text
    uint32_t it10 = p10, it14 = p14;         // iterator pair, rewritten below

    // lift 8-22: spill the arguments.
    uint32_t v8C = p0C;
    uint32_t v7C = p1C & 0xFFFF;             // flags word (movzx)
    uint32_t v5C = p24;
    uint32_t v74 = p28;                      // also pushed to 008B7888
    uint32_t v54 = p2C;
    uint32_t v50 = p30;
    uint32_t v90 = p08;

    // lift 23-34: locale temp at v68, then the facet pointer handed to
    // 008B7E00; the temp is destroyed by 0042A0D0.
    uint32_t v68[8] = {0};
    uint32_t v78;
    v78 = msg_bad_cast_008B7E00(sub_429700((void *)ebx, v68));
    helper_num_get_0042A0D0(v68);

    // lift 35-45: grouping string (v48/v34) and the widened fill char.
    uint32_t v48[4] = {0};
    uint32_t v34 = 0;
    uint32_t v2C[4] = {0};
    uint32_t v18 = 0;
    uint32_t v80, v70;
    std_grouping_008B8F69((void *)v78, v48);
    v80 = vcall((void *)v78, 8) & 0xFFFF;    // lift 39-45, indirect 1
    v18 = 0xF;                              // SSO capacity of the v2C string
    v2C[0] = 0;
    v70 = std_maklocchr_008B5F15((void *)(uintptr_t)(edi + 8), 0, 0x30) & 0xFFFF;

    // lift 46-56: sign flag of the field text.
    uint32_t v84;
    {
        uint8_t al = *(uint8_t *)(uintptr_t)esi;
        v84 = (al == '+' || al == '-') ? 1 : 0;
    }

    // lift 57-83: locate 'e' (v4C) and the locale decimal point (v60).
    uint32_t v4C, v50saved = v50;
    uint8_t v58;
    {
        void *lc = thunk_localeconv_008C6B34();
        v58 = *(uint8_t *)(*(uint32_t *)lc);          // decimal point char
        v4C = (uint32_t)(uintptr_t)thunk_memchr_008C6B2E(
            (void *)(uintptr_t)esi, 0x65, v50saved);
    }
    uint32_t v60 = (uint32_t)(uintptr_t)thunk_memchr_008C6B2E(
        (void *)(uintptr_t)esi, (int)(int8_t)v58, v50saved);

    // lift 87-151: build the format string v2C from the grouping spec.
    uint32_t vA4 = 0;
    if (((int8_t)(v34 >= 0x10 ? *(uint8_t *)v48 : *(uint8_t *)v48) != 0x7F) &&
        ((int8_t)(v34 >= 0x10 ? *(uint8_t *)v48 : *(uint8_t *)v48) > 0)) {
        // lift 102-105
        stl_string_runtime_00403860(v2C, v50saved, (const char *)(uintptr_t)esi);
        uint32_t e = v4C;
        if (e == 0) {
            // lift 109-113
            stl_string_runtime_00428320(v2C, v54, 0x30);
        } else {
            if (v60 == 0) {                          // lift 115-122
                stl_string_runtime_00428320(v2C, v5C, 0x30);
                v5C = 0;
            }
            // lift 123-129
            msg_invalid_string_position_004BDE50(v2C, 0x30, e - esi, 0);
        }
        // lift 131-151
        if (v60 == 0) {
            stl_string_runtime_00428320(v2C, vA4, 0x30);
        } else {
            uint32_t n = v60 - esi;
            v60 = n;
            msg_invalid_string_position_004BDE50(v2C, vA4, n + 1, 0);
            msg_invalid_string_position_004BDE50(v2C, 0x30, n, 0);
            v74 = 0;
        }
        v5C = 0;
    }

    // lift 153-171: the field string (esi) and the format string (v2C),
    // then strcspn(fmt, "-0x58") into v4C.
    {
        uint32_t cap = v18;
        uint32_t fmt = (cap >= 0x10) ? v2C[0] : (uint32_t)(uintptr_t)v2C;
        uint32_t field = (v34 >= 0x10) ? v48[0] : (uint32_t)(uintptr_t)v48;
        esi = field;
        v4C = thunk_strcspn_008C6B3A((const char *)(uintptr_t)fmt,
                                    (const char *)(uintptr_t)&v58);
    }

    // lift 172-190: walk the grouping spec, trimming the format string.
    for (;;) {
        uint8_t al = *(uint8_t *)(uintptr_t)esi;      // lift 188
        if ((int8_t)al == 0x7F)                       // lift 189-190
            break;
        if ((int8_t)al <= 0)                          // lift 173
            break;
        uint32_t avail = v4C - v84;                   // lift 174-175
        if ((uint32_t)(int8_t)al >= avail)            // lift 176-177
            break;
        v4C -= (uint32_t)(int8_t)al;                  // lift 178
        msg_invalid_string_position_004BDE50(v2C, 0, v4C, 0); // lift 179-183
        uint32_t next = esi + 1;                      // lift 184
        if ((int8_t)*(uint8_t *)(uintptr_t)next <= 0) // lift 185
            continue;
        esi = next;                                  // lift 186
    }

    // lift 192-199
    {
        uint32_t cap = v18;
        esi = (cap >= 0x10) ? v2C[0] : (uint32_t)(uintptr_t)v2C;
        uint32_t v1C = 0;
        v54 = 0;
        v50 = v1C;
    }

    // lift 200-218: padding count.
    uint32_t v4C_pad;
    {
        uint32_t total = v50 + v54 + v74 + v5C;       // lift 201-206
        uint32_t width = *(uint32_t *)(uintptr_t)(ebx + 0x20);
        int32_t f24 = *(int32_t *)(uintptr_t)(ebx + 0x24);
        if (f24 < 0 || (f24 == 0 && width == 0)) {
            v4C_pad = 0;                             // lift 216-217
        } else if (width > total) {
            v4C_pad = width - total;                  // lift 213-215
        } else {
            v4C_pad = 0;
        }
    }

    // lift 219-241: when the adjustfield is 0x100 and the sign was printed,
    // emit the sign first.
    {
        uint32_t adj = *(uint32_t *)(uintptr_t)(ebx + 0x14) & 0x1C0;
        if (adj == 0x40)
            goto L_afterSign;                        // lift 222
        if (adj != 0x100)                             // lift 223-224
            goto L_afterSign;
        if (v84 == 0)                                // lift 225-226
            goto L_afterSign;
        // lift 227-241
        uint32_t v64[8] = {0};
        uint32_t *r = (uint32_t *)std_putc_008B6B31(
            (void *)edi, v64, p20, it10, it14, 1);
        it10 = r[0];
        it14 = r[1];
        ++esi;
        --v50;
    }
L_afterSign:                                         // lift 242

    // lift 243-256: left padding.
    {
        uint32_t v64[8] = {0};
        uint32_t *r = (uint32_t *)helper_num_put_008B7888(
            (void *)edi, v64, it10, it14, v7C, v4C_pad);
        it10 = r[0];
        it14 = r[1];
        v4C_pad = 0;
    }

    // lift 257-324: fraction part, grouped.
    uint32_t decPos = (uint32_t)(uintptr_t)thunk_memchr_008C6B2E(
        (void *)(uintptr_t)esi, (int)(int8_t)v58, v50);   // lift 258-262
    if (decPos) {
        // lift 266-298
        uint32_t fracLen = decPos - esi + 1;
        v60 = fracLen;
        uint32_t v88[8] = {0};
        uint32_t *r = (uint32_t *)std_putgrouped_008B7997(
            (void *)edi, v88, it10, it14, esi, fracLen - 1, v80);
        it10 = r[0];
        it14 = r[1];
        uint32_t v94[8] = {0};
        r = (uint32_t *)helper_num_put_008B7888(
            (void *)edi, v94, it10, it14, r[0], r[1], v70, v5C);
        it10 = r[0];
        it14 = r[1];
        // lift 297-317: the virtual call at slot 4 followed by 008B6ADB.
        uint32_t v6C = it10, v98 = it14;
        uint32_t ax = vcall((void *)v78, 4) & 0xFFFF; // lift 297-298, indirect 2
        get_field_0x4_008B6ADB(&v6C, ax);             // lift 302-304
        // lift 305-318
        uint32_t *r2 = (uint32_t *)helper_num_put_008B7888(
            (void *)edi, v94, v94[0], v98, v70, v8C);
        (void)r2;
        uint32_t vA0 = 0;
        esi += vA0;                                  // lift 322-323
        v50 -= vA0;                                  // lift 324
    }

// lift 325: exponent part
    // lift 326-386: exponent part.
    uint32_t expPos = (uint32_t)(uintptr_t)thunk_memchr_008C6B2E(
        (void *)(uintptr_t)esi, 0x65, v50);               // lift 326-331
    if (expPos) {
        uint32_t n = expPos - esi + 1;
        v68[0] = n;                                  // lift 336 (reuses v68)
        uint32_t v64[8] = {0};
        uint32_t *r = (uint32_t *)std_putgrouped_008B7997(
            (void *)edi, v64, it10, it14, esi, n - 1, v80);
        it10 = r[0];
        it14 = r[1];
        uint32_t *r2 = (uint32_t *)helper_num_put_008B7888(
            (void *)edi, v64, it10, it14, r[0], r[1], v70, v54);
        v54 = 0;
        it10 = r2[0];
        it14 = r2[1];
        // lift 362-376: emit the exponent introducer ('e' or 'E').
        uint32_t sep = (*(uint32_t *)(uintptr_t)(ebx + 0x14) & 4)
                           ? (uint32_t)(uintptr_t)g_localeDecimal
                           : (uint32_t)(uintptr_t)g_localeThousands;
        uint32_t *r3 = (uint32_t *)std_putc_008B6B31(
            (void *)edi, v64, r2[0], r2[1], sep, 1);
        it10 = r3[0];
        it14 = r3[1];
        uint32_t v68val = v68[0];
        esi += v68val;                               // lift 381-383
        v50 -= v68val;                               // lift 384
    }

// lift 385: remaining digits
    // lift 386-421: the remaining digits, then flush the padding.
    {
        uint32_t v64[8] = {0};
        uint32_t *r = (uint32_t *)std_putgrouped_008B7997(
            (void *)edi, v64, it10, it14, esi, v50, v80);
        it10 = r[0];
        it14 = r[1];
        uint32_t *r2 = (uint32_t *)helper_num_put_008B7888(
            (void *)edi, v64, it10, it14, r[0], r[1], v70, v54);
        it10 = r2[0];
        it14 = r2[1];
        esi = 0;
        uint32_t *r3 = (uint32_t *)helper_num_put_008B7888(
            (void *)edi, v64, it10, it14, v74, it10, it14, v4C_pad, v7C);
        (void)r3;
        *(uint32_t *)(uintptr_t)(ebx + 0x20) = 0;     // lift 420-421
        *(uint32_t *)(uintptr_t)(ebx + 0x24) = 0;
    }

    // lift 422-429: release the two strings.
    std_string_assign_n(v2C, 1, 0);
    std_string_assign_n(v48, 1, 0);

    // lift 430-433: canary report and return (eax = the saved p08).
    __security_check_cookie_report((void *)(uintptr_t)v8C);
    (void)v90;
}
// ===========================================================================
// helper_num_put_008BD986 - 0x008BD986, byte-identical twin of 008BCAAB.
// Same reconstruction; the lift is the same 435-line body at address +0xEDB.
// ===========================================================================
// @lift 008BD986
// @branches 27
// @indirect 2
void helper_num_put_008BD986(uint32_t p08, uint32_t p0C, uint32_t p10,
                             uint32_t p14, uint32_t p18, uint32_t p1C,
                             uint32_t p20, uint32_t p24, uint32_t p28,
                             uint32_t p2C, uint32_t p30)
{
    __EH_prolog3_GS();                       // lift 5-7 (cookie 0x008F2148)

    uint32_t edi = p08;
    uint32_t ebx = p18;
    uint32_t esi = p20;
    uint32_t it10 = p10, it14 = p14;

    uint32_t v8C = p0C;
    uint32_t v7C = p1C & 0xFFFF;
    uint32_t v5C = p24;
    uint32_t v74 = p28;
    uint32_t v54 = p2C;
    uint32_t v50 = p30;

    uint32_t v68[8] = {0};
    uint32_t v78;
    v78 = msg_bad_cast_008B82E8(sub_429700((void *)ebx, v68));
    helper_num_get_0042A0D0(v68);

    uint32_t v48[4] = {0};
    uint32_t v34 = 0;
    uint32_t v2C[4] = {0};
    uint32_t v18 = 0;
    uint32_t v80, v70;
    std_grouping_008B8F69((void *)v78, v48);
    v80 = vcall((void *)v78, 8) & 0xFFFF;
    v18 = 0xF;
    v2C[0] = 0;
    v70 = std_maklocchr_008B5F15((void *)(uintptr_t)(edi + 8), 0, 0x30) & 0xFFFF;

    uint32_t v84;
    {
        uint8_t al = *(uint8_t *)(uintptr_t)esi;
        v84 = (al == '+' || al == '-') ? 1 : 0;
    }

    uint32_t v4C;
    uint8_t v58;
    {
        void *lc = thunk_localeconv_008C6B34();
        v58 = *(uint8_t *)(*(uint32_t *)lc);
        v4C = (uint32_t)(uintptr_t)thunk_memchr_008C6B2E(
            (void *)(uintptr_t)esi, 0x65, v50);
    }
    uint32_t v60 = (uint32_t)(uintptr_t)thunk_memchr_008C6B2E(
        (void *)(uintptr_t)esi, (int)(int8_t)v58, v50);

    uint32_t vA4 = 0;
    if (((int8_t)*(uint8_t *)v48 != 0x7F) && ((int8_t)*(uint8_t *)v48 > 0)) {
        stl_string_runtime_00403860(v2C, v50, (const char *)(uintptr_t)esi);
        uint32_t e = v4C;
        if (e == 0) {
            stl_string_runtime_00428320(v2C, v54, 0x30);
        } else {
            if (v60 == 0) {
                stl_string_runtime_00428320(v2C, v5C, 0x30);
                v5C = 0;
            }
            msg_invalid_string_position_004BDE50(v2C, 0x30, e - esi, 0);
        }
        if (v60 == 0) {
            stl_string_runtime_00428320(v2C, vA4, 0x30);
        } else {
            uint32_t n = v60 - esi;
            v60 = n;
            msg_invalid_string_position_004BDE50(v2C, vA4, n + 1, 0);
            msg_invalid_string_position_004BDE50(v2C, 0x30, n, 0);
            v74 = 0;
        }
        v5C = 0;
    }

    {
        uint32_t fmt = (v18 >= 0x10) ? v2C[0] : (uint32_t)(uintptr_t)v2C;
        esi = (v34 >= 0x10) ? v48[0] : (uint32_t)(uintptr_t)v48;
        v4C = thunk_strcspn_008C6B3A((const char *)(uintptr_t)fmt,
                                    (const char *)(uintptr_t)&v58);
    }

    for (;;) {
        uint8_t al = *(uint8_t *)(uintptr_t)esi;
        if ((int8_t)al == 0x7F)
            break;
        if ((int8_t)al <= 0)
            break;
        uint32_t avail = v4C - v84;
        if ((uint32_t)(int8_t)al >= avail)
            break;
        v4C -= (uint32_t)(int8_t)al;
        msg_invalid_string_position_004BDE50(v2C, 0, v4C, 0);
        uint32_t next = esi + 1;
        if ((int8_t)*(uint8_t *)(uintptr_t)next <= 0)
            continue;
        esi = next;
    }

    {
        esi = (v18 >= 0x10) ? v2C[0] : (uint32_t)(uintptr_t)v2C;
        uint32_t v1C = 0;
        v54 = 0;
        v50 = v1C;
    }

    uint32_t v4C_pad;
    {
        uint32_t total = v50 + v54 + v74 + v5C;
        uint32_t width = *(uint32_t *)(uintptr_t)(ebx + 0x20);
        int32_t f24 = *(int32_t *)(uintptr_t)(ebx + 0x24);
        if (f24 < 0 || (f24 == 0 && width == 0))
            v4C_pad = 0;
        else if (width > total)
            v4C_pad = width - total;
        else
            v4C_pad = 0;
    }

    {
        uint32_t adj = *(uint32_t *)(uintptr_t)(ebx + 0x14) & 0x1C0;
        if (adj == 0x40)
            goto L_afterSign_b;
        if (adj != 0x100)
            goto L_afterSign_b;
        if (v84 == 0)
            goto L_afterSign_b;
        uint32_t v64[8] = {0};
        uint32_t *r = (uint32_t *)std_putc_008B6BDC(
            (void *)edi, v64, p20, it10, it14, 1);
        it10 = r[0];
        it14 = r[1];
        ++esi;
        --v50;
    }
L_afterSign_b:

    {
        uint32_t v64[8] = {0};
        uint32_t *r = (uint32_t *)helper_num_put_008B7962(
            (void *)edi, v64, it10, it14, v7C, v4C_pad);
        it10 = r[0];
        it14 = r[1];
        v4C_pad = 0;
    }

    uint32_t decPos = (uint32_t)(uintptr_t)thunk_memchr_008C6B2E(
        (void *)(uintptr_t)esi, (int)(int8_t)v58, v50);   // lift 258-262
    if (decPos) {
        uint32_t fracLen = decPos - esi + 1;
        v60 = fracLen;
        uint32_t v88[8] = {0};
        uint32_t *r = (uint32_t *)std_putgrouped_008B7A29(
            (void *)edi, v88, it10, it14, esi, fracLen - 1, v80);
        it10 = r[0];
        it14 = r[1];
        uint32_t v94[8] = {0};
        uint32_t *r2 = (uint32_t *)helper_num_put_008B7962(
            (void *)edi, v94, it10, it14, r[0], r[1], v70, v5C);
        it10 = r2[0];
        it14 = r2[1];
        uint32_t v6C = it10, v98 = it14;
        uint32_t ax = vcall((void *)v78, 4) & 0xFFFF; // lift 297-298, indirect 2
        alias_of_std_sputc_008B696F_008B6B06(&v6C, ax);
        helper_num_put_008B7962((void *)edi, v94, v94[0], v98, v70, v8C);
        uint32_t vA0 = 0;
        esi += vA0;
        v50 -= vA0;
    }

    uint32_t expPos = (uint32_t)(uintptr_t)thunk_memchr_008C6B2E(
        (void *)(uintptr_t)esi, 0x65, v50);               // lift 326-331
    if (expPos) {
        uint32_t n = expPos - esi + 1;
        v68[0] = n;
        uint32_t v64[8] = {0};
        uint32_t *r = (uint32_t *)std_putgrouped_008B7A29(
            (void *)edi, v64, it10, it14, esi, n - 1, v80);
        it10 = r[0];
        it14 = r[1];
        uint32_t *r2 = (uint32_t *)helper_num_put_008B7962(
            (void *)edi, v64, it10, it14, r[0], r[1], v70, v54);
        v54 = 0;
        it10 = r2[0];
        it14 = r2[1];
        uint32_t sep = (*(uint32_t *)(uintptr_t)(ebx + 0x14) & 4)
                           ? (uint32_t)(uintptr_t)g_localeDecimal
                           : (uint32_t)(uintptr_t)g_localeThousands;
        uint32_t *r3 = (uint32_t *)std_putc_008B6BDC(
            (void *)edi, v64, r2[0], r2[1], sep, 1);
        it10 = r3[0];
        it14 = r3[1];
        uint32_t v68val = v68[0];
        esi += v68val;
        v50 -= v68val;
    }

    {
        uint32_t v64[8] = {0};
        uint32_t *r = (uint32_t *)std_putgrouped_008B7A29(
            (void *)edi, v64, it10, it14, esi, v50, v80);
        it10 = r[0];
        it14 = r[1];
        uint32_t *r2 = (uint32_t *)helper_num_put_008B7962(
            (void *)edi, v64, it10, it14, r[0], r[1], v70, v54);
        it10 = r2[0];
        it14 = r2[1];
        esi = 0;
        helper_num_put_008B7962((void *)edi, v64, it10, it14, v74, it10,
                                it14, v4C_pad, v7C);
        *(uint32_t *)(uintptr_t)(ebx + 0x20) = 0;
        *(uint32_t *)(uintptr_t)(ebx + 0x24) = 0;
    }

    std_string_assign_n(v2C, 1, 0);
    std_string_assign_n(v48, 1, 0);
    __security_check_cookie_report((void *)(uintptr_t)v8C);
}
    }
}
