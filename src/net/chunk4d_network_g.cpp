// chunk4d_network_g - 0080DCB0, the HUD numeric text-list builder.
// Structure-first: the guest draws a fixed set of labels and then a grid of
// numbers through 0x4B9240 (sprite submission) and 0x849910 (label append).
// The stack-composed arguments are summarized by their constants (positions,
// sizes) read from the lift; the final cursor update is reproduced exactly.
#include "mkdx/net/chunk4d_network.h"
namespace mkdx {
    namespace net {
// ---------------------------------------------------------------------------
// @lift 0080DCB0
// @branches 38
// @indirect 4
// @delegatedGlobals 0x00A57ABC
// ---------------------------------------------------------------------------
// hud_number_text_list_build_b: builds the numeric HUD list (ECX = self).
// Early-out chain: the HUD owner at 0xEAD0C8, its +0x70 list, the list's +0x94
// count and a non-zero byte at list->[+0xA0]->[0]+0x40 are all required.
// Positions used by the draws: (0x152,0x138), (0x16C,0x138), (0x222,0x138),
// (0x16C,0x16C), (0x16C,0x208), (0x222,0x138), (0x23A,0x16C), (0x270,0x16C),
// (0x2C2,0x16C), (0x2F8,0x16C).
void hud_number_text_list_build_b(HudText *self)
{
    HudOwner *owner = g_HudOwner;                 // 0x80DCCA [0xead0c8]
    char text[0x100];                            // [esp+0x54] formatted text
    auto finish = [&]() { __security_check_cookie(g_securityCookie); }; // 0x80E4DB
    if (owner == 0)                              // 0x80DCD4
        { finish(); return; }
    uint32_t list = owner->array_70;              // 0x80DCDC
    if (list == 0)                               // 0x80DCDF
        { finish(); return; }
    {
        uint32_t first = *(uint32_t *)(list + 0xA0); // 0x80DCE7
        if (*(uint8_t *)(*(uint32_t *)first + 0x40) == 0) // 0x80DCEF
            { finish(); return; }
    }
    if (*(uint32_t *)(list + 0x94) == 0)          // 0x80DCF9
        { finish(); return; }

    // --- fixed label block (0x80DD06 .. 0x80DFA8) --------------------------
    guest_memcpy(text, text, 0x100);               // 0x80DD17 (stack copy of the label block)
    screen_label_append(g_EAF4A4, 0x152, 0x138, text, *(uint32_t *)0xA5C98C, 0); // 0x80DD4D
    screen_label_append(g_EAF4A4, 0x16C, 0x138, text, *(uint32_t *)0xA5C99C, 0); // 0x80DD8E
    screen_label_append(g_EAF4A4, 0x222, 0x138, text, *(uint32_t *)0xA5C990, 0); // 0x80DDD1
    {
        // [0xEAEC58] selects a -0x64/-0x40 pixel bias for the sprite rows.
        uint32_t bias = (*(uint32_t *)0xEAEC58 != 0 ? 0xFFFFFFFFu : 0u) & 0xFFFFFF9Cu;
        uint32_t column = *(uint32_t *)(list + 0xA0);
        uint32_t base = *(uint32_t *)column;
        if (*(uint8_t *)(base + 0x40) != 0 && (int32_t) *(uint32_t *)0xA5C93C >= 0) { // 0x80DDF8
            uint32_t entry = *(uint32_t *)(list + 0x94);
            self->field_04 = *(uint32_t *)0xA5C93C; // 0x80DE00
            Sprite__vtable_init_004B9240((uint32_t)(uintptr_t)self, entry, 0, 0, 0xFFFFFFFF, bias); // 0x80DE4E
        }
        if (*(uint8_t *)(base + 0x40) != 0 && (int32_t) *(uint32_t *)0xA5C94C >= 0) { // 0x80DE68
            uint32_t entry = *(uint32_t *)(list + 0x94);
            self->field_04 = *(uint32_t *)0xA5C94C; // 0x80DE70
            Sprite__vtable_init_004B9240((uint32_t)(uintptr_t)self, entry, 0, 0, 0xFFFFFFFF, bias); // 0x80DEBE
        }
        font_text_subsystem_004B9110(*(uint32_t *)0xA5C940,
                                     (uint32_t)((uint8_t *)self + bias + 0x11E), 0x222); // 0x80DED5
    }

    // --- number text rows (0x80DF12 .. 0x80E2F0) ----------------------------
    memset(text, 0, 0x200);                      // 0x80DF0D clears the number buffer
    self->field_10 = 0;                          // 0x80DEE6 [esp+0x30] = 0x18
    self->field_6C[0] = 0;                       // 0x80DEEE [esp+0x34] = 3
    if (self->field_6C[0] == 0x18) {              // 0x80DF18
        if (self->byte_90 == 1) {                // 0x80DF21
            // the x87 compare against self->float_9C selects the 0xFF00FF00 /
            // 0xFFFF0000 colour word written at [esp+0x10].
            self->colorWord = (*(float *)&self->float_9C >= 0.0f) ? 0xFF00FF00u : 0xFFFF0000u; // 0x80DF4B
        }
        sprintf(text, (const char *)0xA0E9BC, *(uint32_t *)0xA5C980); // 0x80DF60
        screen_label_append(g_EAF4A4, 0x16C, 0x16C, text, 0); // 0x80DFA8
    } else {
        sprintf(text, (const char *)0xA0E9C0, self->field_70); // 0x80E02B
        sprintf(text, (const char *)0xA0E9C8, self->field_70 * 0x0F); // 0x80E048
        screen_label_append(g_EAF4A4, 0x16C, 0x16C, text, 0); // 0x80E15F
    }
    // Second pass: 0x16C x 0x16C then the four sprite rows.
    sprintf(text, (const char *)0xA0E9D4, self->field_70); // 0x80E08D
    screen_label_append(g_EAF4A4, 0x16C, 0x16C, text, 0); // 0x80E1A2
    sprintf(text, (const char *)0xA0E9DC, self->field_70); // 0x80E0CC
    screen_label_append(g_EAF4A4, 0x16C, 0x208, text, 0); // 0x80E2EB

    Sprite__vtable_init_004B9240((uint32_t)(uintptr_t)self, g_spriteTable_A5CA10[self->field_6C[0]], 0, 0, 0xFFFFFFFF, 0x16C, 0x16C, 0x23A); // 0x80E311
    Sprite__vtable_init_004B9240((uint32_t)(uintptr_t)self, g_spriteTable_A5CA70[self->field_10], 0, 0, 0xFFFFFFFF, 0x16C, 0x270); // 0x80E337
    Sprite__vtable_init_004B9240((uint32_t)(uintptr_t)self, g_spriteTable_A5CA10[self->field_08], 0, 0, 0xFFFFFFFF, 0x16C, 0x2C2); // 0x80E35D
    Sprite__vtable_init_004B9240((uint32_t)(uintptr_t)self, g_spriteTable_A5CA70[self->field_08], 0, 0, 0xFFFFFFFF, 0x16C, 0x2F8); // 0x80E383
    if (*(uint8_t *)(*(uint32_t *)(*(uint32_t *)(list + 0xA0)) + 0x40) != 0) { // 0x80E390
        self->field_04 = 0x80;                   // 0x80E39E
        {
            uint32_t entry = *(uint32_t *)(list + 0x94);
            uint32_t table = *(uint32_t *)entry;
            uint32_t obj = *(uint32_t *)(table + 0x1430);
            uint32_t index = *(uint32_t *)(table + 8) + *(uint32_t *)(table + 4) * 5;
            Sprite__vtable_init_004B9240((uint32_t)(uintptr_t)self, table, *(uint32_t *)(table + 0x1410),
                0, 0xFFFFFFFF, 0x16C, obj + index * 4 + 0xC); // 0x80E3D8
        }
    }

    // --- final state / cursor update (0x80E3DD .. 0x80E4E3) -----------------
    HudCursorOwner *cursorOwner = g_HudCursorOwner; // 0x80E3DD [0xec29f4]
    uint32_t cursorBase = *(uint32_t *)(cursorOwner->field_10 + 0x80); // 0x80E3E6
    uint8_t bit = (uint8_t)((cursorBase >> 5) & 1); // 0x80E3EF/0x80E3F2
    uint8_t direction = 0;                        // [esp+0xF]
    uint8_t step = 0;                             // [esp+0xE]
    if ((int32_t)self->field_08 > 0x14) {         // 0x80E3FF
        int32_t remainder = (int32_t)self->field_08 % 3; // 0x80E40A idiv
        if (remainder == 0)                       // 0x80E40E
            goto setDirection;
    }
    if (bit == 0)                                // 0x80E410
        goto checkStep;
setDirection:
    direction = 1;                               // 0x80E414
    goto apply;
checkStep:
    if (testmode_menu_repeat_next_008073B0((uint32_t)self) != 0) // 0x80E41D
        step = 1;                                // 0x80E426
apply:
    if (direction != 0 || step != 0) {            // 0x80E42B / 0x80E43F
        self->float_94 = 0.0f;                    // 0x80E42D
        self->float_9C = self->float_98;          // 0x80E439
    }
    if (self->byte_90 != 1)                       // 0x80E43F
        { finish(); return; }
    {
        uint32_t index = self->field_10;          // 0x80E44C
        if ((int32_t)self->array_78[index] >= (int32_t)self->array_84[index]) // 0x80E453
            { finish(); return; }
        if (direction != 0) {                     // 0x80E45C
            if (++self->field_6C[index] > (int32_t)self->array_30[index]) // 0x80E467/73
                self->field_6C[index] = 0;        // 0x80E475
        }
        if (step != 0) {                         // 0x80E47D
            if (--self->field_6C[index] < 0)      // 0x80E484/88
                self->field_6C[index] = self->array_30[index]; // 0x80E48E
        }
        if ((*(uint8_t *)(cursorOwner->field_10 + 0x80) & 0x10) == 0) // 0x80E495
            { finish(); return; }
        ++self->array_78[index];                 // 0x80E4A1
        if (((self->array_78[index] & 0x80000001u) == 1) && self->field_6C[0] == 0x18) // 0x80E4BC/C1
            ++self->array_78[index];             // 0x80E4C7
    }

    finish();
}
    }
}
