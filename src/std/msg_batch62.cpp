// ---------------------------------------------------------------------------
// msg_batch62.cpp - msg slice of the cont-msg16 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/msg_batch62.h"
namespace mkdx {
    namespace stdx {
// @lift 00756D00
// @this esi   (the target arrives in ecx and is copied to esi)
// @class UpdateTarget62
// @branches 10
// @indirect 2
void update_00756D00(UpdateTarget62 *self)
{
    void *saved = g_ptrEAF4A4;                              // 00756D13: [ebp-0x10C]
    Ec3738Object62 *ctx = g_objectEC3738;                   // 00756D19 (ebx)
    Ec3734Object *state = g_ptrEC3734;                      // 00756D26 (eax)
    unsigned char mode = state->_Mode116;                  // 00756D34 (kept at [ebp-0x105])
    if (state->_Flag11A != 0 && mode == 0x31) {             // 00756D41 / 00756D60
        if ((state->_Flags115 & 8) == 0)                    // 00756D65
            goto L_756E24;                                 // 00756D6C
        {
            std::uint32_t s = state->_State04;              // 00756D72
            unsigned char dl = 0;                          // 00756D75
            if (s == 1)                                    // 00756D77
                dl = static_cast<unsigned char>(s);         // 00756D7C
            if (s == 6) {                                  // 00756D7E
                state->_State04 = 1;                       // 00756D83
                state->_Flag118 = 0;                       // 00756D8A
            } else if (dl == 0) {                          // 00756D93
                goto L_756E24;
            }
        }
        // L_756D9B: initialise the scene slot.
        self->_Field44 = 5;                                // 00756D9B
        SceneObject62 *scene = static_cast<SceneObject62 *>(
            static_cast<Eaee6cObject62 *>(g_ptrEAEE6C)->_Field14); // 00756DA2..00756DA8
        std::uint32_t index = scene->_Index10A0;            // 00756DAB
        if (index != 0xFFFFFFFFu) {                         // 00756DB1 / 00756DB4
            g_tableA621D8[index](scene);                   // 00756DB6 / 00756DBF
            scene->_Field1098 = 3;                         // 00756DC6
            scene->_Field1088 = 3;                         // 00756DCC
        }
        scene = static_cast<SceneObject62 *>(
            static_cast<Eaee6cObject62 *>(g_ptrEAEE6C)->_Field14); // 00756DD2..00756DD7
        scene->_Index10A0 = 0x12;                           // 00756DDC
        scene->_ByteEC0 = 1;                               // 00756DE6
        g_fnA62188(scene);                                 // 00756DED
        scene->_Field1098 = 1;                             // 00756DF5
        scene->_Field1088 = 0;                             // 00756DFF
        scene->_Field1090 = 0;                             // 00756E05
        if (static_cast<std::int32_t>(ctx->_FieldFC) < 2)  // 00756E12: jge 0x756e1e
            ctx->_FieldF0 = 0xA;                           // 00756E14
        self->_Field40 = 0;                                // 00756E1E
        self->_Counter2C = 0;                              // 00756E21
    } else if (state->_State04 == 6) {                      // 00756D43
        state->_State04 = 3;                               // 00756D4D
        state->_Flag11A = 0;                               // 00756D54
    }

L_756E24:
    ++self->_Counter2C;                                    // 00756E24
    if (static_cast<std::int32_t>(self->_Counter2C) > 0x1E0) { // 00756E27 / 00756E2E
        void *implicit =
            static_cast<Aaac3cObject62 *>(g_ptrAAAC3C)->_Field0; // 00756E36 (edi at the call)
        (void)implicit;
        error_queue_emit(g_ptrAAAC3C, 0x62);               // 0x006095C0 at 00756E3A
        g_msgGlobal->_Byte195 = 0;                         // 00756E45
    }

    // L_756E4C: format the mode into a 0x104-byte text and append the label.
    char text[0x104];                                      // [ebp-0x104]
    (void)saved;                                           // 00756E64: reloaded into esi, never used
    crt_vsprintf_s_256_00607A30(text, g_fmt9F49E4,
                               static_cast<std::uint32_t>(mode)); // 0x00607A30 at 00756E5F
    screen_label_append(0xAA, 0x64, text, 0,                // ecx = 0xAA, edx = 0x64 at 00756EBD
                        1.0f, 1.0f, 1.0f, 1.0f);            // 0x00849910 at 00756EBD
    __security_check_cookie();                             // 0x008C68A1 at 00756ECA
}
    }
}
