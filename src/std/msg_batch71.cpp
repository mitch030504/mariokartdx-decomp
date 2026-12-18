// ---------------------------------------------------------------------------
// msg_batch71.cpp - continuation B04-std (cont-msg17), msg group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/msg_batch71.h"
namespace mkdx {
    namespace stdx {
// @lift 00771690
// @this esi   (ctx = [0xEC386C])
// @class MsgCounterState71
// @extra 0x108   (reached only via lea edi,[eax+0x108])
// @branches 9
// @indirect 1
bool counter_flag_step_00771690(std::uint8_t *out)
{
    MsgCounterState71 *ctx = g_ptrEC386C;                 // 007716A3: eax = [0xEC386C]
    if (ctx->_Flag108 != 0) {                              // 007716A8: cmp byte [eax+0x108], 0
        *out = 0;                                         // 007717B2
        __security_check_cookie();                        // 007717BA (scaffolding)
        return true;                                      // 007717B7: mov al, 1
    }

    MsgOwnerEAF4B0 *owner = g_ptrEAF4B0;                   // 007716C3
    if (owner != nullptr && owner->_ByteF00 != 0) {        // 007716C8, 007716CC
        camera_update_view_proj(owner->_PtrEE8);          // 007716DC: call 0x832170([owner+0xEE8])
    }

    std::int32_t value = static_cast<std::int32_t>(ctx->_Count104); // 007716E1
    std::int32_t index = value / 8;                        // 007716ED..007716EF: sar eax, 3
    std::int32_t rem = value % 8;                          // 007716EA..007716FE: signed modulo 8
    if (index >= 4) {                                     // 007716FF: cmp eax, 4 / jl
        *out = 1;                                         // 00771704
        __security_check_cookie();                        // 00771711 (scaffolding)
        return true;                                      // 00771707: mov al, 1
    }

    if (rem == 1) {                                       // 0077171C: cmp ecx, 1
        const std::uint32_t *entry = &g_table9F6210[index * 4]; // 00771721..00771724
        g_A5C824 = entry[0];                              // 0077172E
        g_A5C828 = entry[1];                              // 00771737
        g_A5C82C = entry[2];                              // 00771740
        g_A5C830 = entry[3];                              // 00771746
    } else if (rem == 3) {                                 // 00771767: cmp ecx, 3
        DinkumStringView *text = &g_ptrEC29C8->_StringC;   // 00771772: ecx = [0xEC29C8]+0xC
        const char *textData =
            text->_Capacity14 >= 0x10
                ? *reinterpret_cast<const char **>(&text->_BufOrPtr0) // 0077177B
                : text->_BufOrPtr0;                       // 00771779: jb
        char buffer[0x104];                               // [ebp-0x110]
        g_sprintf9434C4(buffer, 0x104, g_format9F61FC, textData, ctx, index); // 00771791: call [0x9434C4]
        if (texture_save_resource_int_0040F750(buffer) == 0) { // 007717A1, 007717A6: test al, al
            ctx->_Flag108 = 1;                            // 007717AA: mov byte [edi], 1
            *out = 0;                                     // 007717B2
            __security_check_cookie();                    // 007717BA (scaffolding)
            return true;                                  // 007717B7: mov al, 1
        }
    }

    ctx->_Count104++;                                     // 0077174C: inc dword [esi+0x104]
    __security_check_cookie();                            // 0077175C (scaffolding)
    return false;                                         // 00771752: xor al, al
}
    }
}
