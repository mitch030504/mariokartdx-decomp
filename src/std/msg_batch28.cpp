// ---------------------------------------------------------------------------
// msg_batch28.cpp - continuation B04-std (cont-msg13), msg group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/msg_batch28.h"
namespace mkdx {
    namespace stdx {
// @lift 0075E340
// @this none   (free function; reads the 0x00EAEE5C singleton)
// @branches 7
// @indirect 0
int version_at_most_0075E340()
{
    // Dinkum string data: heap pointer only when capacity >= 0x10.
    const DinkumStringView &ver = g_versionEAEE5C->_VersionString54; // 0x00EAEE5C +0x54
    const char *version = *(const char *const *)&ver;
    if (ver._Capacity14 < 0x10)
        version = (const char *)&ver;

    char text[0x20] = {};                                         // 8 zeroed dwords

    {
        const char *src = version;
        char *dst = text;
        while ((*dst++ = *src++) != 0) {
        }
    }
    {
        const char *src = g_text99C714;                           // 0x0099C714
        char *dst = text + 0x10;
        while ((*dst++ = *src++) != 0) {
        }
    }

    std::int32_t acc[2] = {0, 0};
    for (int k = 0; k < 2; ++k) {
        for (const char *p = text + k * 0x10; *p != 0; ++p) {
            if (*p == '.')
                continue;
            acc[k] = (std::int32_t)(std::int8_t)*p + acc[k] * 10 - 0x30;
        }
    }

    bool atMost = acc[0] <= acc[1];                               // setle (signed)
    __security_check_cookie();                                   // 0x008C68A1 (scaffolding)
    return atMost;
}
    }
}
