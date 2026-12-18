// ---------------------------------------------------------------------------
// msg_batch33.cpp - continuation B04-std (cont-msg13), std group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/msg_batch33.h"
namespace mkdx {
    namespace stdx {
// @lift 00867E90
// @this none   (key C string in ecx; map argument on the stack)
// @branches 14
// @indirect 2
bool std_map_insert_lookup_867E90(const char *key, MapArg *arg)
{
    DinkumStringView text;
    text._Capacity14 = 0xF;                                    // [ebp-0x1C]
    text._Size10 = 0;                                          // [ebp-0x20]
    text._BufOrPtr0[0] = 0;                                    // [ebp-0x30]

    const char *p = key;                                      // strlen loop
    while (*p != 0)
        ++p;
    std_string_assign(&text, key, (std::uint32_t)(p - key));   // 0x00404BA0

    std::uint32_t *it = (std::uint32_t *)crt_helper_008683D0(&text); // 0x008683D0
    std::uint32_t *end = arg->_End1C;                          // +0x1C
    std::uint32_t *selected;

    if (it == end) {
        selected = end;
    } else {
        DinkumStringView *nodeText = (DinkumStringView *)((char *)it + 0xC);
        std::uint32_t keySize = nodeText->_Size10;             // it + 0x1C
        const char *keyData = nodeText->_Capacity14 >= 0x10
                                  ? *(const char **)&nodeText->_BufOrPtr0
                                  : nodeText->_BufOrPtr0;
        std::uint32_t n = text._Size10;
        if (n >= keySize)
            n = keySize;
        const char *textData = text._Capacity14 >= 0x10
                                   ? *(const char **)&text._BufOrPtr0
                                   : text._BufOrPtr0;
        int cmp = memcmp_429D30(keyData, textData, n);         // 0x00429D30
        if (cmp < 0) {
            selected = end;                                   // js
        } else if (cmp > 0) {
            selected = it;
        } else if (text._Size10 < keySize) {
            selected = end;
        } else {
            selected = it;                                    // setne result is 0/1
        }
    }

    std::uint32_t pair;                                       // [ebp-0x3C], written by 0x00868140
    std::uint32_t saved38 = 0;                                 // [ebp-0x38]
    unsigned char cl;
    unsigned char flag31;

    if (selected != arg->_End1C) {
        std::uint32_t *ref = (std::uint32_t *)
            alias_of_refcount_release_shared_00868140(
                (char *)selected + 0x28, &pair);              // ecx = node+0x28, edi = &pair
        if (*ref == 0)
            flag31 = 1;                                       // [ebp-0x31] = cl
        else
            flag31 = 0;
        cl = 1;
    } else {
        cl = (unsigned char)saved38;                           // 0
        flag31 = 0;
    }

    if ((cl & 1) != 0)
        refpair_release(&pair);                               // 0x007729D0, esi = &pair

    bool result;
    if (flag31 != 0) {
        bad_alloc__member_00868200(arg, &pair, &text);         // 0x00868200
        std_map_helper_00772360(pair, saved38, &saved38, arg); // 0x00772360
        result = true;                                        // al = 1
    } else {
        result = false;                                       // xor al, al
    }

    if (text._Capacity14 >= 0x10) {                            // heap text release
        g_liveBlockCount -= 1;                                 // 0x00EAF02C
        g_opDelete(*(void **)&text._BufOrPtr0);                // 0x00943480
    }
    __security_check_cookie();                                // 0x008C68A1 (scaffolding)
    return result;
}
    }
}
