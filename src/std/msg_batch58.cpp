// ---------------------------------------------------------------------------
// msg_batch58.cpp - msg slice of the cont-msg16 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/msg_batch58.h"
namespace mkdx {
    namespace stdx {
// @lift 007B79F0
// @this ebx   (the record arrives in ecx and is copied to ebx)
// @class BootScene
// @extra 0x38, 0x135, 0x15C   (lea-only addresses)
// @branches 13
// @indirect 0
void boot_scene_init_007B79F0(BootScene *self)
{
    BootContextEC3738 *ctx =
        static_cast<BootContextEC3738 *>(g_objectEC3738);   // 007B79F7

    // Inlined strcmp(self name at +0x135, context name at +0x4C): 0 when equal,
    // otherwise -1 / 1 from the first differing byte (sbb-based sign).
    int nameCmp;
    {
        const unsigned char *a =
            reinterpret_cast<const unsigned char *>(&self->_Name135);
        const unsigned char *b =
            reinterpret_cast<const unsigned char *>(&ctx->_Name4C);
        unsigned char ca;
        for (;;) {
            ca = *a;                                           // 007B7A10
            if (ca != *b) {                                    // 007B7A12
                nameCmp = (ca < *b) ? -1 : 1;
                break;
            }
            if (ca == 0) {                                     // 007B7A18
                nameCmp = 0;
                break;
            }
            ca = a[1];                                         // 007B7A1A
            if (ca != b[1]) {                                  // 007B7A1D
                nameCmp = (ca < b[1]) ? -1 : 1;
                break;
            }
            a += 2;                                            // 007B7A22
            b += 2;                                            // 007B7A25
            if (ca == 0) {                                     // 007B7A2A
                nameCmp = 0;
                break;
            }
        }
    }

    if (nameCmp == 0) {                                         // 007B7A39 / 007B7A3B
        log_enabled(3, g_str9FC588);                            // 0x00830D10 at 007B7A44
        state_machine_set_00773940(&self->_State38, 5);         // 0x00773940 at 007B7A54
        self->_Byte184 = 0;                                    // 007B7A59
        self->_Word130 = 0x10;                                  // 007B7A60
    } else {
        if ((g_msgInitFlag & 1) == 0) {                         // 007B7A6F / 007B7A76
            g_msgInitFlag |= 1;                                // 007B7A78
            atexit(reinterpret_cast<void (*)()>(&g_atexitRecord_942600)); // 0x008C6AED at 007B7A8A
            g_msgInitCount = 0;                                // 007B7A84
        }
        std::uint32_t owner = g_msgInitCount;                    // 007B7A92 (kept in esi)
        (void)owner;
        network_log_write(3, g_str9FC4E0, 0xB);                 // 0x00868D60 at 007B7AA1

        const char *text =
            self->_Word170 < 0x10
                ? &self->_Buf15C                              // 007B7AB7
                : *reinterpret_cast<const char **>(&self->_Buf15C); // 007B7AB5

        ctx->_FieldFC = 0;                                     // 007B7ACB
        ctx->_FieldF0 = 4;                                     // 007B7AD1
        ctx->_Field108 = 0x1000000;                             // 007B7ADB
        crt_vsprintf_s_100_00601A80(&ctx->_Field10C, g_str9B5510,
                                   g_str9B54DC, text);          // 0x00601A80 at 007B7AE5
        self->_Word130 = 0xA;                                  // 007B7AED
    }

    self->_Word178 = 0;                                        // 007B7AFC (edi is 0 here)
    if (g_atEC2A0C == nullptr ||
        static_cast<BootAtEC2A0C *>(g_atEC2A0C)->_FieldDBC != 1) { // 007B7B02..007B7B0D
        clTaskBase__helper_007B8360(self);                      // 0x007B8360 at 007B7B11
    }

    if (player_input_locked(g_msgOwner) != 0) {                 // 0x006CAF80 at 007B7B1C
        boot_record_clear(self);                               // 0x007B8240 at 007B7B45
    } else {
        void *sub = static_cast<void **>(g_ptrEAEE6C)[5];       // 007B7B25 / 007B7B2A
        bool doClear;
        if (sub == nullptr)
            doClear = self->_Byte17E != 0;                      // 007B7B3A
        else
            doClear = clScene__elapsed_frames(sub) <= 0 ||      // 0x007FB820 at 007B7B31
                      self->_Byte17E != 0;                      // 007B7B38
        if (doClear)
            boot_record_clear(self);
    }
}
    }
}
