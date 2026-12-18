// ---------------------------------------------------------------------------
// msg_batch53.cpp - continuation B04-std (cont-msg15), msg group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/msg_batch53.h"
namespace mkdx {
    namespace stdx {
// @lift 00870740
// @this esi   (desc arrives in esi; the extent never saves or sets it)
// @class MonitorDesc
// @branches 8
// @indirect 8
// @extra 0x00   (the size check reads [esi] without a displacement)
std::uint32_t get_monitor_info_00870740(void *info, MonitorDesc *desc)
{
    if (g_byteEC3889 == 0) {                                // 00870753
        g_byteEC3889 = 1;                                  // 00870766
        void *handle = g_fn943150(g_textA1397C);            // 0x00943150 (text pushed)
        if (handle != nullptr) {                            // 00870777
            char buffer[0x90];                              // [ebp-0xB0]
            crt_memset(buffer, 0, 0x90);                     // 0x008C6F7E
            std::uint32_t size = 0x94;                       // [ebp-0xB4]
            g_fn9430F0(&size);                              // 0x009430F0 (&size pushed)
            if (*reinterpret_cast<std::uint32_t *>(buffer + 0xC) == 2) { // [ebp-0xA4]
                g_ptrEC388C = g_fn943158(handle, g_textA1398C); // 0x00943158
            } else {
                g_ptrEC388C = g_fn943158(handle, g_textA1399C); // 0x00943158
            }
        }
    }

    void *fn = g_ptrEC388C;                                 // 008707D5
    if (fn != nullptr) {                                    // 008707DA
        std::uint32_t rc = reinterpret_cast<std::uint32_t (*)(void *)>(fn)(info); // 008707E0 (info pushed)
        __security_check_cookie();                          // 0x008C68A1 (scaffolding)
        return rc;
    }

    if (info == reinterpret_cast<void *>(0x12340042u) &&    // 008707F4
        desc != nullptr &&                                  // 008707FC
        desc->_Size0 >= 0x28) {                              // 00870800: jb
        std::uint32_t rect[0xC];                             // [ebp-0x18]
        if (g_fn943678(0x30, 0, rect, 0) != 0) {             // 0x00943678
            void *fn2 = g_fn94364C;                          // 0x0094364C
            desc->_Word4 = 0;                               // 00870822
            desc->_Word8 = 0;                               // 00870825
            desc->_WordC =
                reinterpret_cast<std::uint32_t (*)(std::uint32_t)>(fn2)(0); // 00870828
            desc->_Word10 =
                reinterpret_cast<std::uint32_t (*)(std::uint32_t)>(fn2)(1); // 0087082F
            desc->_Word14 = rect[0];                        // [ebp-0x18]
            desc->_Word18 = rect[1];                        // [ebp-0x14]
            desc->_Word1C = rect[2];                        // [ebp-0x10]
            desc->_Word20 = rect[3];                        // [ebp-0x0C]
            desc->_Word24 = 1;                              // 0087084C
            __security_check_cookie();                      // 0x008C68A1 (scaffolding)
            return 1;                                       // 00870853: mov eax, 1
        }
    }

    __security_check_cookie();                              // 0x008C68A1 (scaffolding)
    return 0;                                               // 00870870: xor eax, eax
}
    }
}
