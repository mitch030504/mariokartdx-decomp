// ---------------------------------------------------------------------------
// msg_batch65.cpp - msg slice of the cont-msg16 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/msg_batch65.h"
namespace mkdx {
    namespace stdx {
// @lift 0071C770
// @this none   (free function, no arguments)
// @branches 4
// @indirect 4
void adapter_enum_0071C770()
{
    AdapterDesc desc;

    // ---- first pass ----
    memset(&desc._Field4, 0, 0x38);                  // 0x008C6F7E at 0071C77F
    desc._Size0 = 0x3C;                                    // 0071C797
    desc._Field8 = g_ptrEAF488;                            // 0071C79E
    desc._Field1C = 0;                                     // 0071C7A1
    desc._Field4 = 0x40;                                   // 0071C7A8
    desc._FieldC = g_str9EE658;                            // 0071C7AF
    desc._Field10 = g_str9EE664;                           // 0071C7B6
    desc._Field14 = g_str9EE674;                           // 0071C7BD
    int result = g_fn94357C(&desc);                        // 0071C7C4: call esi
    if (result == 0 ||                                    // 0071C7C8
        static_cast<std::int32_t>(desc._Field20) <= 0x20) { // 0071C7D2: jle
        log_printf_va(g_str9EE6A0, 1);                     // 0x00830E90 at 0071C86A
        return;                                           // 0071C876
    }
    g_fn9431C0(desc._Field38, 0xFFFFFFFFu);                // 0071C7E5: call [0x9431C0]

    // ---- second pass ----
    memset(&desc._Field4, 0, 0x38);                  // 0x008C6F7E at 0071C7EF
    desc._Size0 = 0x3C;                                    // 0071C801
    desc._Field8 = g_ptrEAF488;                            // 0071C808
    desc._Field1C = 0;                                     // 0071C80B
    desc._Field4 = 0x40;                                   // 0071C812
    desc._FieldC = g_str9EE658;                            // 0071C819
    desc._Field10 = g_str9EE664;                           // 0071C820
    desc._Field14 = g_str9EE6B8;                           // 0071C827
    result = g_fn94357C(&desc);                            // 0071C82E: call esi
    if (result == 0 ||                                    // 0071C832
        static_cast<std::int32_t>(desc._Field20) <= 0x20) { // 0071C838: jle
        log_printf_va(g_str9EE6A0, 1);                     // 0x00830E90 at 0071C852
        return;                                           // 0071C847
    }
    g_fn9431C0(desc._Field38, 0xFFFFFFFFu);                // 0071C840: call edi
}
    }
}
