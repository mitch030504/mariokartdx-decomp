// chunk4d_network_f - 00800E60, race sound-state update.
#include "mkdx/net/chunk4d_network.h"
namespace mkdx {
    namespace net {
// ---------------------------------------------------------------------------
// @lift 00800E60
// @branches 25
// @indirect 0
// @delegatedGlobals 0x00A57ABC
// ---------------------------------------------------------------------------
// race_sound_state_update: switches the active sound state (ECX = self, the
// new state id). g_EAEE70 keeps the current id at +0x80, an array of five
// 0x14-byte entries at +0x1C and a handle at +0x88. States 0..4 play the five
// entries from the 8-byte table at 0xA61FD8; 5/7 stop them; 9/0xA/0xB reprogram
// the sound object at g_EC2A34.
void race_sound_state_update(RaceSoundState *self)
{
    Global70 *sound = g_EAEE70;                  // 0x800E71
    uint32_t previous = sound->field_80;          // 0x800E77
    if (previous == (uint32_t)self)               // 0x800E84
        return;
    bool wasTwelve = (previous == 0x0C);          // 0x800E8C [ebp-0x19]
    if (previous == 0x0B)                         // 0x800E93
        nus3_sound_object__update(sound->entries_1C, 0); // 0x800EA0
    sound->field_80 = (uint32_t)self;             // 0x800EA5

    if ((uint32_t)self <= 4) {                    // 0x800EAE
        uint32_t *entry = (uint32_t *)((uint8_t *)sound + 0x1C); // 0x800EB4
        for (uint32_t i = 0; i < 5; ++i, entry += 5) { // 0x800EE4 loop
            uint32_t tableIndex = i + (uint32_t)self * 4 + (uint32_t)self; // 0x800EEA
            uint32_t *row = &g_soundTable_A61FD8[tableIndex * 2]; // 0x800EF3
            uint32_t value;
            if (wasTwelve && nus3_request_validate_008F0B00()) { // 0x800EFC
                value = row[1];                  // 0x800F05
            } else {
                if (g_EC2A34 != 0) {             // 0x800F0B
                    if (*(uint8_t *)(g_EC2A34 + 0xC1C) != 0) { // 0x800F14
                        nus3_sound_play_volume_004B7C40(0, i, 0.0f); // 0x800F29
                    } else {
                        g_EC2A34 += 0x678;       // 0x800F30
                    }
                    if (g_EC2A34 != 0) {         // 0x800F35
                        uint32_t handle = *(uint32_t *)(g_EC2A34 + 4); // 0x800F39
                        if (handle != 0)         // 0x800F3C
                            clCarSoundManager__update((uint32_t)((uint8_t *)sound + 0x1C),
                                                      handle); // 0x800F45
                    }
                }
                value = row[1];                  // 0x800F4A
            }
            nus3_sound_command_volu_008F0CD0(entry, value,
                (float)(int32_t)row[0]);          // 0x800F57
        }
        return;
    }

    if ((uint32_t)self == 5) {                    // 0x800F80
        uint32_t *entry = (uint32_t *)((uint8_t *)sound + 0x1C);
        for (int n = 5; n != 0; --n, entry += 5) // 0x800F88 loop
            nus3_sound_object__update(entry, 0); // 0x800F8A
        if (g_EC2A34 == 0)                       // 0x800F95
            return;
        nus3_sound_object_004B7D00(0, 0);         // 0x800FA6
        if (g_EC2A34 == 0)                       // 0x800FAB
            return;
        clGameDemoTask_C02__update(g_EC2A34, 9, 0xFFFFFFFFu); // 0x800FBD
        return;
    }
    if ((uint32_t)self == 7) {                    // 0x800FD3
        uint32_t *entry = (uint32_t *)((uint8_t *)sound + 0x1C);
        for (int n = 5; n != 0; --n, entry += 5) // 0x800FE0 loop
            nus3_sound_object__update(entry, 0); // 0x800FE2
        if (sound->field_88 == 0xFFFFFFFFu)       // 0x800FF3
            return;
        clCarActDamageSlip__state_check(sound->field_88, 0); // 0x800FFD
        sound->field_88 = 0xFFFFFFFFu;            // 0x801005
        return;
    }
    if ((uint32_t)self == 9) {                    // 0x801020
        if (g_EC2A34 == 0)                       // 0x801025
            return;
        clGameDemoTask_C02__update(g_EC2A34, 5, 0xFFFFFFFFu); // 0x801039
        return;
    }
    if ((uint32_t)self == 0xA) {                  // 0x80104F
        if (g_EC2A34 == 0)                       // 0x801054
            return;
        clGameDemoTask_C02__update(g_EC2A34, 0x16, 0xFFFFFFFFu); // 0x801064
        return;
    }
    if ((uint32_t)self == 0xB) {                  // 0x80107A
        uint32_t *entry = (uint32_t *)((uint8_t *)sound + 0x1C);
        for (int n = 5; n != 0; --n, entry += 5) // 0x801087 loop
            nus3_sound_object__update(entry, 0); // 0x801089
        if (g_EC2A34 != 0)                       // 0x801094
            clGameDemoTask_C02__update(g_EC2A34, 2, 0xA); // 0x8010A2
        else
            g_EC2A34 = 0;                       // 0x8010A9 xor eax,eax
        uint32_t handle = *(uint32_t *)(g_EC2A34 + 4); // 0x8010AB
        if (handle != 0)                         // 0x8010AE
            clCarSoundManager__update((uint32_t)((uint8_t *)sound + 0xB0), handle); // 0x8010B8
    }
    __security_check_cookie(g_securityCookie);    // 0x8010C5
}
    }
}
