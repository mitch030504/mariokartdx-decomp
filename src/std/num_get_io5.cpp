// ---------------------------------------------------------------------------
// num_get_io5.cpp - num_get continuation fragments (B04-std cont-io5).
//
// Mid-function entries of the num_get engines: they read the caller's frame
// slots, so the shared frame facsimile (num_get_parse_frame, num_get_io4.h) is
// passed by reference instead of inventing a standalone ABI (batch convention).
// ---------------------------------------------------------------------------
#include "mkdx/std/num_get_io4.h"
#include "mkdx/std/num_put_io4.h"
#include "mkdx/std/num_get_io5.h"
namespace mkdx {
    namespace stdx {
// Virtual dispatch facsimile: read the guest vtable entry and call it.
uint32_t vcall(void *self, int slot)
{
    uint32_t *vt = *(uint32_t **)self;
    uint32_t fn = vt[slot / 4];
    return ((uint32_t (*)(void *))fn)(self);   // guest code pointer facsimile
}
// ===========================================================================
// 0x008B4911 - grouping scan of the integer field parser, entered with the
// iterator in esi, the digit count in ebx, the grouping spec cursor in edx and
// the current char in cl.  Falls through into the decimal-point / trailing-zero
// part and tail-calls 0x008B4AC6 (the digit tail).
// ===========================================================================
// @lift 008B4911
// @this esi
// @class stream_iter
// @branches 18
// @indirect 1
void num_get__member_008B4911(num_get_parse_frame &f, int count,
                              const char *groupingSpec, char cl)
{
    for (;;) {
        // L_008B4911
        if (count == 0)
            break;
        if (cl == 0x7F)
            break;
        --count;
        if (count != 0) {
            // lift 13-19: compare against grouping[count] (SSO-aware).
            if (cl != sso_data(f.grouping)[count]) {
                f.guard51 = 1;                       // L_008B494D
                goto L_008B4951;
            }
        }
        // L_008B4930
        if (count == 0) {
            if ((signed char)cl < (signed char)sso_data(f.grouping)[0]) {
                f.guard51 = 1;                       // L_008B494D
                goto L_008B4951;
            }
        }
        // L_008B4944: advance the spec only while its next byte is positive.
        if ((signed char)groupingSpec[1] > 0)
            ++groupingSpec;
    }
L_008B4951:
    // lift 38-42: release the grouping string before the tail.
    std_string_assign_n(&f.grouping, 1, 0);
    // L_008B49DD
    if (f.guard49 != 0 && f.count60 == 0) {
        // lift 49-51: emit a '0' through the saved cursor.
        char *p = (char *)(uintptr_t)f.cursor50;
        ++f.cursor50;
        *p = '0';
    }
    if (num_get__helper_00835760(&f.it, (void *)(uintptr_t)f.argA8) == 0) {
        if (f.it.loaded == 0)                        // lift 58-61
            helper_time_get_00835550(&f.it);
        // lift 63-68: virtual call on the facet at [ebp-0x6C], compare its
        // result with the current char.
        uint32_t got = vcall((void *)(uintptr_t)f.ptr6C, 4);
        if ((uint8_t)got == (uint8_t)f.it.ch) {
            void *lc = thunk_localeconv_008C6B34();  // lift 69-74
            char dp = *(char *)(*(uint32_t *)lc);    // decimal point
            char *p = (char *)(uintptr_t)f.cursor50;
            ++f.cursor50;
            *p = dp;
            helper_time_get_00835500(&f.it);
        }
    }
    // L_008B4A33
    if (f.count60 != 0) {
        num_get__member_008B4AC6(f);                 // lift 78-81 (tail call)
        return;
    }
    // L_008B4A62
    if (num_get__helper_00835760(&f.it, (void *)(uintptr_t)f.argA8) == 0) {
        for (;;) {                                   // L_008B4A41
            if (f.it.loaded == 0)
                helper_time_get_00835550(&f.it);
            if (f.it.ch != '0')                      // lift 88-89
                break;
            --f.val64;
            f.guard49 = 1;
            helper_time_get_00835500(&f.it);
            if (num_get__helper_00835760(&f.it, (void *)(uintptr_t)f.argA8) != 0)
                break;
        }
    }
    // L_008B4A70
    if ((int32_t)f.val64 >= 0) {
        num_get__member_008B4AC6(f);                 // lift 101-103
        return;
    }
    *(char *)(uintptr_t)f.cursor50 = '0';            // lift 104-106
    ++f.cursor50;
    ++f.val64;
    num_get__member_008B4AC6(f);                     // lift 107
}
// ===========================================================================
// 0x008BDEAB - num_get vtable slot 11 (vtable family 0x00944B3C).
// Eight stack arguments plus this in ecx (ret 0x20).  Frame slot names are
// positional; role comments are LIKELY and come only from what each block does
// (nonzero flag 0x4000 -> build the text from the facet's currency symbol and
// positive sign; otherwise convert the field text with 0x008BC06E/__Stoulx).
// The EH state counter [ebp-4] and the SEH frame are scaffolding, not modelled.
// ===========================================================================
// @lift 008BDEAB
// @branches 7
// @indirect 0
void num_get__vslot11_00944B3C(uint32_t p08, uint32_t p0C, uint32_t p10,
                               uint32_t p14, uint32_t p18, uint32_t p1C,
                               uint32_t p20, uint32_t p24, uint32_t self)
{
    __EH_prolog3_GS();                          // lift 5-7
    uint32_t v50 = 0xFFFFFFFF;                   // [ebp-0x50] result slot, starts -1
    uint32_t v68 = p08;                         // [ebp-0x68]
    uint32_t v58 = p20;                         // [ebp-0x58] out flags
    uint32_t v6C = p24;                         // [ebp-0x6C] out byte
    uint32_t v54 = self;                        // [ebp-0x54] this (then a locale temp)
    uint32_t v5C = 0;                           // [ebp-0x5C] conversion counter
    uint32_t v64 = 0;                           // [ebp-0x64] 008B5D5F end pointer
    string_temp str1 = {};                      // [ebp-0x4C] size +0x10, cap +0x14
    string_temp str2 = {};                      // [ebp-0x2C] size +0x10, cap +0x14
    uint32_t iosFlags = *(uint32_t *)(uintptr_t)(p1C + 0x14); // ios_base::flags
    (void)p18;

    if ((iosFlags & 0x4000u) != 0) {
        // ---- lift 22-97: facet text path ---------------------------------
        helper_num_get_00429700(&v54);          // locale temp at [ebp-0x54]
        uint32_t facet = msg_bad_cast_008B7E00(v54);
        v50 = facet;                            // [ebp-0x50]
        helper_num_get_0042A0D0(&v54);
        str1.cap = 7;                           // [ebp-0x38]
        str1.size = 0;                          // [ebp-0x3C]
        *(uint16_t *)str1.buf = 0;               // mov word [ebp-0x4C], ax (ax = 0)
        num_get__set_field_0x10_008B9EEC(&str1, 1, 0);
        uint32_t r = std_curr_symbol_008B8F82((void *)(uintptr_t)v50, &str2);
        msg_invalid_string_position_0046A1D0(&str1, (void *)(uintptr_t)r, 0, -1);
        money_get__helper_0040FEA0(&str2, 1, 0);
        helper_money_put_0074D710(&str1, 1, 0);
        r = std_positive_sign_008B8B10((void *)(uintptr_t)v50, &str2);
        msg_invalid_string_position_0046A1D0(&str1, (void *)(uintptr_t)r, 0, -1);
        money_get__helper_0040FEA0(&str2, 1, 0);
        // lift 83-96: convert through the facet method, then release.
        v50 = time_get__member_008BB03F(&p0C, &p14, 2, string_temp_data(str1));
        money_get__helper_0040FEA0(&str1, 1, 0);
    } else {
        // ---- lift 98-137: field text path --------------------------------
        uint32_t v60 = 0;                       // [ebp-0x60] locale temp
        string_temp v30 = {};                   // [ebp-0x30] text for __Stoulx
        uint32_t loc = helper_num_get_00429700(&v60);
        uint32_t base = msg_0123456789abcdefabcdef_008BC06E(
            (void *)(uintptr_t)v54, &v30, &p0C, &p14, iosFlags, loc, &v5C);
        uint32_t value = __Stoulx(&v30, &v64, base);
        helper_num_get_0042A0D0(&v60);
        // lift 131-137: accept the converted value only when the end pointer
        // moved, nothing was left over and the value is 0 or 1.
        if (v64 != (uint32_t)(uintptr_t)&v30 && v5C == 0 && value <= 1u)
            v50 = value;
    }

    // ---- lift 138-162: report and write back ------------------------------
    uint32_t *outFlags = (uint32_t *)(uintptr_t)v58;
    if (std_istreambuf_iterator_equal(&p0C, &p14) == 0)
        *outFlags |= 1;
    if ((int32_t)v50 < 0) {
        *outFlags |= 2;
    } else {
        *(uint8_t *)(uintptr_t)v6C = (v50 != 0) ? 1 : 0;
    }
    *(uint32_t *)(uintptr_t)v68 = p0C;
    *(uint32_t *)(uintptr_t)(v68 + 4) = p10;
    __security_check_cookie_report();
}
    }
}
