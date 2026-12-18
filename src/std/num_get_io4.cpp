// ---------------------------------------------------------------------------
// num_get_io4.cpp - grouping-spec scan fragments of the num_get engines.
//
// 0x008B45F3, 0x008BC393 and 0x008BD26E are the same fragment in three engine
// copies: they differ only in which register holds the count and in the frame
// offsets of the cursor/cookie (the parameters below).  Each is a mid-function
// entry, so the caller's frame values are explicit parameters.
// ---------------------------------------------------------------------------
#include "mkdx/std/num_get_io4.h"
namespace mkdx {
    namespace stdx {
// ===========================================================================
// 0x008B45F3 - count in edi, cursor [ebp-0x50], reset [ebp-0x64],
// cookie [ebp-0x54].
// ===========================================================================
// @lift 008B45F3
// @branches 10
// @indirect 0
void num_get__member_008B45F3(int count, const char *groupingSpec,
                              string_sso &grouping, char &guardFlag,
                              int32_t &cursor, int32_t resetValue,
                              string_sso &outString, uint32_t cookie)
{
    for (;;) {
        // L_008B45F3
        if (count == 0)
            break;
        const signed char cl = static_cast<signed char>(*groupingSpec);
        if (cl == 0x7F)
            break;
        --count;
        if (count != 0) {
            if (cl != sso_data(grouping)[count]) {
                cursor = resetValue;                  // L_008B4640
                goto done;
            }
        } else if (cl < sso_data(grouping)[0]) {
            cursor = resetValue;
            goto done;
        }
        // L_008B4626: advance the spec only while its next byte is positive.
        if (static_cast<signed char>(groupingSpec[1]) > 0)
            ++groupingSpec;
    }
    if (!guardFlag) {                                 // L_008B462F
        *(char *)(uintptr_t)(uint32_t)cursor = '0';
        ++cursor;
    }
done:                                                 // L_008B4646
    *(char *)(uintptr_t)(uint32_t)cursor = 0;
    std_string_assign_n(&grouping, 1, 0);
    std_string_assign_n(&outString, 1, 0);
    __security_check_cookie_report(cookie);
}
// ===========================================================================
// 0x008BC393 - count in ebx, cursor [ebp-0xAC], reset [ebp-0x64],
// cookie [ebp-0x50].
// ===========================================================================
// @lift 008BC393
// @branches 10
// @indirect 0
void num_get__member_008BC393(int count, const char *groupingSpec,
                              string_sso &grouping, char &guardFlag,
                              int32_t &cursor, int32_t resetValue,
                              string_sso &outString, uint32_t cookie)
{
    for (;;) {
        // L_008BC393
        if (count == 0)
            break;
        const signed char cl = static_cast<signed char>(*groupingSpec);
        if (cl == 0x7F)
            break;
        --count;
        if (count != 0) {
            if (cl != sso_data(grouping)[count]) {
                cursor = resetValue;                  // L_008BC3E0
                goto done;
            }
        } else if (cl < sso_data(grouping)[0]) {
            cursor = resetValue;
            goto done;
        }
        if (static_cast<signed char>(groupingSpec[1]) > 0)
            ++groupingSpec;
    }
    if (!guardFlag) {                                 // L_008BC3CF
        *(char *)(uintptr_t)(uint32_t)cursor = '0';
        ++cursor;
    }
done:                                                 // L_008BC3E6
    *(char *)(uintptr_t)(uint32_t)cursor = 0;
    std_string_assign_n(&grouping, 1, 0);
    std_string_assign_n(&outString, 1, 0);
    __security_check_cookie_report(cookie);
}
// ===========================================================================
// 0x008BD26E - count in ebx, cursor [ebp-0xAC], reset [ebp-0x64],
// cookie [ebp-0x50].
// ===========================================================================
// @lift 008BD26E
// @branches 10
// @indirect 0
void num_get__member_008BD26E(int count, const char *groupingSpec,
                              string_sso &grouping, char &guardFlag,
                              int32_t &cursor, int32_t resetValue,
                              string_sso &outString, uint32_t cookie)
{
    for (;;) {
        // L_008BD26E
        if (count == 0)
            break;
        const signed char cl = static_cast<signed char>(*groupingSpec);
        if (cl == 0x7F)
            break;
        --count;
        if (count != 0) {
            if (cl != sso_data(grouping)[count]) {
                cursor = resetValue;                  // L_008BD2BB
                goto done;
            }
        } else if (cl < sso_data(grouping)[0]) {
            cursor = resetValue;
            goto done;
        }
        if (static_cast<signed char>(groupingSpec[1]) > 0)
            ++groupingSpec;
    }
    if (!guardFlag) {                                 // L_008BD2AA
        *(char *)(uintptr_t)(uint32_t)cursor = '0';
        ++cursor;
    }
done:                                                 // L_008BD2C1
    *(char *)(uintptr_t)(uint32_t)cursor = 0;
    std_string_assign_n(&grouping, 1, 0);
    std_string_assign_n(&outString, 1, 0);
    __security_check_cookie_report(cookie);
}
// ===========================================================================
// 0x008B4AC6 - digit/exponent tail of the integer field parser.
// Calls the iterator helpers on the shared frame; 0x008B4AD4 is a label in
// this body (lift line 10), so the two entries share one reconstruction.
// ===========================================================================
// @lift 008B4AC6
// @branches 25
// @indirect 0
void num_get__member_008B4AC6(num_get_parse_frame &f)
{
    int32_t digitCount = 0;
    if (num_get__helper_00835760(&f.it, (void *)(uintptr_t)f.argA8) == 0) {
        msg_0123456789abcdef_008B4A82(f);              // lift 8-9
        return;
    }
    if (f.guard49 != 0) {                               // lift 10-11
        if (num_get__helper_00835760(&f.it, (void *)(uintptr_t)f.argA8) != 0)
            goto L_008B4C0C;                           // lift 15-16
        if (f.it.loaded == 0)                          // lift 17-20
            helper_time_get_00835550(&f.it);
        if (f.it.ch != 0x70) {                          // lift 22-23
            if (f.it.loaded == 0)
                helper_time_get_00835550(&f.it);
            if (f.it.ch != 0x50)                       // lift 29-30
                goto L_008B4C0C;
        }
        *(char *)(uintptr_t)f.cursor50 = 'p';           // lift 31-35
        ++f.cursor50;
        helper_time_get_00835500(&f.it);
        f.guard49 = 0;                                  // lift 36-39
        if (num_get__helper_00835760(&f.it, (void *)(uintptr_t)f.argA8) != 0)
            goto L_008B4B6C;
        if (f.it.loaded == 0)                          // lift 41-46
            helper_time_get_00835550(&f.it);
        if (f.it.ch == '+') {                          // lift 47-51
            *(char *)(uintptr_t)f.cursor50 = '+';
        } else {
            if (f.it.loaded == 0)
                helper_time_get_00835550(&f.it);
            if (f.it.ch != '-')                        // lift 57-60
                goto L_008B4B6C;
            *(char *)(uintptr_t)f.cursor50 = '-';
        }
        ++f.cursor50;                                  // lift 61-64
        helper_time_get_00835500(&f.it);
    }
L_008B4B6C:
    if (num_get__helper_00835760(&f.it, (void *)(uintptr_t)f.argA8) != 0)
        goto L_008B4BFE;                               // lift 65-70
L_008B4B7E:
    if (f.it.loaded == 0)                              // lift 71-76
        helper_time_get_00835550(&f.it);
    if (f.it.ch != '0')                                // lift 77-78
        goto L_008B4BA9;
    f.guard49 = 1;                                    // lift 79-86
    helper_time_get_00835500(&f.it);
    if (num_get__helper_00835760(&f.it, (void *)(uintptr_t)f.argA8) == 0)
        goto L_008B4B7E;
L_008B4BA9:
    if (f.guard49 == 0)                                // lift 87-92
        goto L_008B4BFE;
    *(char *)(uintptr_t)f.cursor50 = '0';
    ++f.cursor50;
L_008B4BFE:
    if (num_get__helper_00835760(&f.it, (void *)(uintptr_t)f.argA8) != 0)
        goto L_008B4C0C;                               // lift 121-126
L_008B4BB4:
    if (f.it.loaded == 0)                              // lift 93-98
        helper_time_get_00835550(&f.it);
    if ((int8_t)f.it.ch < 0x30)                        // lift 99
        goto L_008B4C0C;
    if (f.it.loaded == 0)                              // lift 100-104
        helper_time_get_00835550(&f.it);
    if ((int8_t)f.it.ch > 0x39)                        // lift 105
        goto L_008B4C0C;
    if (digitCount < 8) {                             // lift 106-107
        if (f.it.loaded == 0)                          // lift 108-112
            helper_time_get_00835550(&f.it);
        *(char *)(uintptr_t)f.cursor50 = f.it.ch;      // lift 113-116
        ++f.cursor50;
        ++digitCount;
    }
    helper_time_get_00835500(&f.it);                   // lift 117-120
    if (num_get__helper_00835760(&f.it, (void *)(uintptr_t)f.argA8) == 0)
        goto L_008B4BB4;
L_008B4C0C:
    if (f.guard51 != 0 || f.guard49 == 0)              // lift 127-133
        f.cursor50 = f.cur74;
    *(char *)(uintptr_t)f.cursor50 = 0;                 // lift 134-139
    *(uint32_t *)(uintptr_t)f.ptr68 = f.val64;
    std_string_assign_n(&f.out, 1, 0);                  // lift 140-142
    __security_check_cookie_report();                   // lift 143-144
}
    }
}
