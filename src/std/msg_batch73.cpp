// ---------------------------------------------------------------------------
// msg_batch73.cpp - continuation B04-std (cont-msg17), msg group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/msg_batch73.h"
namespace mkdx {
    namespace stdx {
// @lift 00759530
// @this esi   (the target arrives in ecx and is copied to esi)
// @class UpdateTarget73
// @branches 10
// @indirect 2
void state_x_00759530(UpdateTarget73 *self)
{
    void *saved = g_ptrEAF4A4;                              // 00759543: [ebp-0x10C]
    Ec3734Object *state = g_ptrEC3734;                      // 00759550 (eax)
    Ec3738Object62 *ctx = g_objectEC3738;                   // 00759564: [ebp-0x120]
    unsigned char mode = state->_Mode116;                  // 0075955C (kept at [ebp-0x105])

    if (state->_Flag11A == 0 && mode == 0x31) {             // 00759577 / 0075957C
        if ((state->_Flags115 & 8) != 0) {                  // 0075959B / 007595A2
            std::uint32_t s = state->_State04;              // 007595A8
            unsigned char dl = 0;                          // 007595AB
            if (s == 1)                                    // 007595AD
                dl = static_cast<unsigned char>(s);         // 007595B2
            if (s == 6) {                                  // 007595B4
                state->_State04 = 1;                       // 007595B9
                state->_Flag118 = 0;                       // 007595C0
            } else if (dl == 0) {                          // 007595C9
                goto L_75663;
            }

            // L_007595D1: initialise the scene slot.
            {
                SceneObject62 *scene = static_cast<SceneObject62 *>(
                    static_cast<Eaee6cObject62 *>(g_ptrEAEE6C)->_Field14); // 007595D1..007595D7
                std::uint32_t index = scene->_Index10A0;    // 007595DA
                if (index != 0xFFFFFFFFu) {                 // 007595E5 / 007595E8
                    g_tableA621D8[index](scene);           // 007595EA / 007595F3
                    scene->_Field1098 = 3;                  // 007595F5
                    scene->_Field1088 = 3;                  // 007595FB
                }
                scene = static_cast<SceneObject62 *>(
                    static_cast<Eaee6cObject62 *>(g_ptrEAEE6C)->_Field14); // 00759601..00759607
                scene->_Index10A0 = 0x12;                   // 0075960C
                scene->_ByteEC0 = 1;                       // 00759616
                g_fnA62188(scene);                         // 0075961D
                scene->_Field1098 = 1;                     // 0075962B
                scene->_Field1088 = 0;                     // 00759635
                scene->_Field1090 = 0;                     // 0075963B
                self->_Field3C = 3;                        // 00759641
                if (static_cast<std::int32_t>(ctx->_FieldFC) < 2) // 0075964B: jge
                    ctx->_FieldF0 = 0xA;                    // 0075964D
            }
            self->_Counter2C = 0;                           // 00759657..0075965D
            self->_Field38 = 0;                            // 00759660
            goto L_75663;
        }
    } else if (state->_State04 == 6) {                      // 0075957E
        state->_State04 = 3;                               // 00759588
        state->_Flag11A = 0;                               // 0075958F
    }

L_75663:
    ++self->_Counter2C;                                    // 00759663
    if (static_cast<std::int32_t>(self->_Counter2C) > 0x1E0) { // 00759666 / 0075966D
        error_queue_emit(g_ptrAAAC3C, 0x62);               // 0x006095C0 at 00759679
        g_msgGlobal->_Byte195 = 0;                         // 00759683
    }

    // L_0075968A: format the mode into a 0x104-byte text and append the label.
    char text[0x104];                                      // [ebp-0x104]
    (void)saved;                                           // 0075969E: reloaded into esi, never used
    crt_vsprintf_s_256_00607A30(text, g_fmt9F49E4,
                               static_cast<std::uint32_t>(mode)); // 0x00607A30 at 00759699
    screen_label_append(0xAA, 0x64, text, 0,                // ecx = 0xAA, edx = 0x64 at 007596F7
                        1.0f, 1.0f, 1.0f, 1.0f);            // 0x00849910
    __security_check_cookie();                             // 0x008C68A1 at 00759704
}
    }
}
