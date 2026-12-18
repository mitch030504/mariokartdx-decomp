// chunk4c_network_c - large record initialiser (008C9E60).
#include "mkdx/net/chunk4c_network.h"
namespace mkdx {
    namespace net {
// ---------------------------------------------------------------------------
// @lift 008C9E60
// @this esi
// @class NetworkRecord
// @branches 1
// @indirect 0
// @extra 0x28, 0x108, 0x4, 0x8, 0xC, 0x18, 0x1C, 0x20, 0x1E8, 0x1F8, 0x208, 0x218, 0x228, 0x238, 0x248, 0x258, 0x278, 0x27C, 0x280, 0x284, 0x190AC
// ---------------------------------------------------------------------------
// network_record_clear (parent name); the lift shows a constructor-shaped
// initialiser: two 0x1C-element template fills, capacity/pointer pairs for the
// embedded vectors (pointer at +N, capacity at +N+4), default float fields,
// then a conditional memset of the block at +0x274 and a finalisation call.
// Offsets in @extra are named in the source but not matched by the checker
// (SSE stores and lea-only members).
void network_record_clear(NetworkRecord *record)
{
    call_range_stride_00401C40(8, 0x1C, g_recordInitTemplate,
                               (uint32_t)(uintptr_t)&record->field_28);  // 008C9E75
    call_range_stride_00401C40(8, 0x1C, g_recordInitTemplate,
                               (uint32_t)(uintptr_t)&record->field_108); // 008C9E8C

    record->field_1F4 = 0;                       // 008C9E93
    record->field_204 = 0;                       // 008C9E99
    record->field_214 = 0;                       // 008C9E9F
    record->field_224 = 0;                       // 008C9EA5
    record->field_234 = 0;                       // 008C9EAB
    record->field_244 = 0;                       // 008C9EB1
    record->field_254 = 0;                       // 008C9EB7
    record->field_264 = 0;                       // 008C9EBD
    record->field_268 = 0;                       // 008C9EC3

    record->field_3C = 0x45C;                    // 008C9EC9
    record->field_38 = (uint32_t)(uintptr_t)record + 0x28C;  // 008C9ED6
    record->field_11C = 0x474;                   // 008C9ED9
    record->field_118 = (uint32_t)(uintptr_t)record + 0x13FC; // 008C9EE9
    record->field_58 = 0x4A4;                    // 008C9EEF
    record->field_54 = (uint32_t)(uintptr_t)record + 0x25CC;  // 008C9EFC
    record->field_138 = 0x4BC;                   // 008C9EFF
    record->field_134 = (uint32_t)(uintptr_t)record + 0x385C; // 008C9F0F
    record->field_74 = 0x500;                    // 008C9F15
    record->field_70 = (uint32_t)(uintptr_t)record + 0x4B4C;  // 008C9F22
    record->field_154 = 0x514;                   // 008C9F25
    record->field_150 = (uint32_t)(uintptr_t)record + 0x5F4C; // 008C9F35
    record->field_90 = 0x54C;                    // 008C9F3B
    record->field_8C = (uint32_t)(uintptr_t)record + 0x739C;  // 008C9F4B
    record->field_170 = 0x564;                   // 008C9F51
    record->field_16C = (uint32_t)(uintptr_t)record + 0x88CC; // 008C9F61
    record->field_AC = 0x590;                    // 008C9F67
    record->field_A8 = (uint32_t)(uintptr_t)record + 0x9E5C;  // 008C9F77
    record->field_18C = 0x5A8;                   // 008C9F7D
    record->field_188 = (uint32_t)(uintptr_t)record + 0xB49C; // 008C9F8D
    record->field_C8 = 0x5D4;                    // 008C9F93
    record->field_C4 = (uint32_t)(uintptr_t)record + 0xCB3C;  // 008C9FA3
    record->field_1A8 = 0x5EC;                   // 008C9FA9
    record->field_1A4 = (uint32_t)(uintptr_t)record + 0xE28C; // 008C9FB9
    record->field_E4 = 0x618;                    // 008C9FBF
    record->field_E0 = (uint32_t)(uintptr_t)record + 0xFA3C;  // 008C9FCF
    record->field_1C4 = 0x62C;                   // 008C9FD5
    record->field_1C0 = (uint32_t)(uintptr_t)record + 0x1129C; // 008C9FE5
    record->field_100 = 0x654;                   // 008C9FEB
    record->field_FC = (uint32_t)(uintptr_t)record + 0x12B4C; // 008C9FFB
    record->field_1E0 = 0x668;                   // 008CA001
    record->field_1DC = (uint32_t)(uintptr_t)record + 0x1449C; // 008CA011
    record->field_1EC = (uint32_t)(uintptr_t)record + 0x15E3C; // 008CA01D
    record->field_1F0 = 0x22C;                   // 008CA023
    record->field_22C = (uint32_t)(uintptr_t)record + 0x166EC; // 008CA039
    record->field_230 = 0x244;                   // 008CA03F
    record->field_1FC = (uint32_t)(uintptr_t)record + 0x16FFC; // 008CA049
    record->field_200 = 0x1BC;                   // 008CA057
    record->field_240 = 0x1D0;                   // 008CA061
    record->field_23C = (uint32_t)(uintptr_t)record + 0x176EC; // 008CA074
    record->field_210 = 0x158;                   // 008CA07A
    record->field_20C = (uint32_t)(uintptr_t)record + 0x17E2C; // 008CA08A
    record->field_250 = 0x16C;                   // 008CA090
    record->field_24C = (uint32_t)(uintptr_t)record + 0x1838C; // 008CA0A0
    record->field_220 = 0xE4;                    // 008CA0A6
    record->field_21C = (uint32_t)(uintptr_t)record + 0x1893C; // 008CA0B6
    record->field_260 = 0xF8;                    // 008CA0BC
    record->field_25C = (uint32_t)(uintptr_t)record + 0x18CCC; // 008CA0CC
    record->field_270 = 0x2580;                  // 008CA0D2
    record->field_274 = (uint32_t)(uintptr_t)&record->field_190AC; // 008CA0E2

    record->field_1E8 = g_floatConst_98BCBC;     // 008CA0E8 movss
    record->field_228 = g_floatConst_98BCBC;     // 008CA0F0 movss
    record->field_1F8 = g_floatConst_98BCBC;     // 008CA0F8 movss
    record->field_238 = g_floatConst_98BCBC;     // 008CA100 movss
    record->field_208 = g_floatConst_98BCBC;     // 008CA108 movss
    record->field_248 = g_floatConst_98BCBC;     // 008CA110 movss
    record->field_218 = g_floatConst_98BCBC;     // 008CA118 movss
    record->field_258 = g_floatConst_98BCBC;     // 008CA120 movss
    record->field_0C = g_floatConst_A9F830 * g_floatConst_94677C; // 008CA130
    record->field_04 = g_floatConst_A17AA8;      // 008CA145 movss
    record->field_08 = g_floatConst_99318C;      // 008CA152 movss
    record->field_20 = 0.0f;                     // 008CA15F: xmm1 (xorps)
    record->field_288 = 0;                       // 008CA164
    record->field_278 = 0.0f;                    // 008CA16A
    record->field_27C = 0.0f;                    // 008CA172
    record->field_280 = 0.0f;                    // 008CA17A
    record->field_284 = 0.0f;                    // 008CA182
    record->field_18 = 0.0f;                     // 008CA18A
    record->field_1C = g_floatConst_94679C;      // 008CA18F movss
    record->field_24 = 0x100;                    // 008CA194
    record->field_26C = 0;                      // 008CA1A0
    if (record->field_274 != 0) {                // 008CA1A6
        memset((void *)(uintptr_t)record->field_274, 0,
               record->field_270 * 4);           // 008CA1B7
    }
    record->field_268 = 0;                       // 008CA1C2
    record->field_20 = 0.0f;                     // 008CA1C9: movss xmm1
    record->field_288 = 0;                       // 008CA1CE
    network__member_008C9D10(record);            // 008CA1D4: call 0x8c9d10
}
    }
}
