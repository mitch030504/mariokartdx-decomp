// ---------------------------------------------------------------------------
// msg_batch59.cpp - msg slice of the cont-msg16 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/msg_batch59.h"
namespace mkdx {
    namespace stdx {
// @lift 0069C820
// @this none   (free function; the objects arrive as [ebp+8] and [ebp+0xC])
// @branches 14
// @indirect 1
bool xev_record_parse_0069C820(XevSource *source, void *arg1)
{
    char *cursor = static_cast<char *>(source->_Data8);      // 0069C838 (kept in esi)
    if (cursor == nullptr)                                   // 0069C841
        goto fail;                                           // 0069C843
    if (arg1 == nullptr)                                     // 0069C859
        goto fail;                                           // 0069C85B

    {
        char *name = cursor;                                 // 0069C85E (edi)
        cursor += 0x10;                                      // 0069C860
        if (name[0] != '.' || name[1] != 'X' ||               // 0069C863..0069C884
            name[2] != 'E' || name[3] != 'V') {
            worker_thread_teardown(reinterpret_cast<char *>(source) + 4); // 0x008494D0 at 0069C926
            __security_check_cookie();                       // 0x008C68A1 at 0069C935
            return false;                                    // 0069C932: xor al, al
        }

        unsigned char filter = 0;                            // [ebp-0x39]
        std::int32_t mode = static_cast<std::int32_t>(g_wordEB8F88); // 0069C88A
        if ((mode >= 3 && mode <= 4) || mode == 6) {          // 0069C893..0069C8A0
            std::uint8_t field = get_field_0046C330(g_ptrEAEE5C); // 0x0046C330 at 0069C8A7
            filter = (field == 0) ? 1 : 0;                    // 0069C8AC / 0069C8AE (sete)
        }

        std::int32_t count =
            *reinterpret_cast<std::int32_t *>(name + 4);      // 0069C8B2
        if (count > 0) {                                     // 0069C8B7: jle 0069C907
            do {
                Record34 record;                             // [ebp-0x38]
                msg_coin__helper_0069C940(cursor, &record);   // 0x0069C940 at 0069C8C5
                cursor += 0x34;                              // 0069C8CD
                if (record._Field30 != 0) {                   // 0069C8D0
                    record._Field2C = cursor;                 // 0069C8D4: [ebp-0xC]
                    cursor += record._Field30;                // 0069C8D7
                }
                if (filter != 0) {                           // 0069C8D9
                    if (g_match943434(g_str9D89D4, &record) != 0) // 0069C8E8
                        goto next;                           // 0069C8F3: jne 0069C901
                }
                msg_coin__helper_0069DCE0(arg1, &record);     // 0x0069DCE0 at 0069C8FC
            next:
                --count;                                     // 0069C901
            } while (count != 0);                            // 0069C902
        }
    }

    alias_of_worker_thread_teardown_0069C7C0(source);         // 0x0069C7C0 at 0069C909
    __security_check_cookie();                               // 0x008C68A1 at 0069C918
    return true;                                             // 0069C910: mov al, 1

fail:
    __security_check_cookie();                               // 0x008C68A1 at 0069C84E
    return false;                                            // 0069C846: xor al, al
}
    }
}
