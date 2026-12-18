// ---------------------------------------------------------------------------
// msg_batch64.cpp - msg slice of the cont-msg16 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/msg_batch64.h"
namespace mkdx {
    namespace stdx {
// @lift 008D4140
// @this esi   (the handle is the first stack argument, read at [esp+8])
// @class ComHandle8D
// @extra 0x00, 0x08, 0x10, 0x14, 0x18, 0x1C, 0x20, 0x24, 0x28, 0x2C, 0x30, 0x34, 0x40, 0x44
//        (SSE/x87 accesses and lea-only addresses are not counted by the checker)
// @branches 3
// @indirect 2
std::uint32_t com_release_008D4140(ComHandle8D *handle,
                                   std::uint32_t a1, std::uint32_t a2,
                                   std::uint32_t a3)
{
    volatile std::uint32_t *object =
        static_cast<volatile std::uint32_t *>(handle->_Object0); // 008D4145
    // lock xadd [object], eax with eax = 0: an atomic read that writes the
    // same value back.
    std::uint32_t old = __atomic_fetch_add(object, 0u, __ATOMIC_SEQ_CST); // 008D4149
    if (old != 0) {                                         // 008D414F: je 0x8d41f2
        std::uint32_t *sub =
            reinterpret_cast<std::uint32_t *>(&handle->_Field8); // 008D4156 (edi)
        if (sub != nullptr) {                              // 008D415B
            g_fn9431C0(*sub, 0xFFFFFFFFu);                  // 008D4162: call [0x9431c0]
            g_fn943180(*sub);                              // 008D416B: call [0x943180]
        }
        // ucomiss(0, +0x10) tested through the parity of (AH & 0x44): the
        // +0x4C byte becomes 0 only when 0 < +0x10 (ordered less).
        handle->_Byte4D = 1;                               // 008D4187
        handle->_Byte4C = (0.0f < handle->_Field10) ? 0 : 1; // 008D4174..008D418A
        handle->_Field2C = handle->_Field14 * g_f946788 + g_f94678C; // 008D418D..008D41A2
        handle->_Byte4D = 1;                               // 008D41A7
        handle->_Field30 = handle->_Field18 * g_f946784;   // 008D41AA..008D41B7
        handle->_Byte4D = 1;                               // 008D41BC
        float saved = handle->_Field24;                    // 008D41BF (fld)
        handle->_Field34 = handle->_Field1C * g_f94677C;   // 008D41C2..008D41CF
        handle->_Field40 = handle->_Field20 * g_f946780;   // 008D41D4..008D41E1
        handle->_Field44 = saved;                          // 008D41E6 (fstp)
        handle->_Byte4D = 1;                               // 008D41E9
        volatile std::uint32_t *owner =
            static_cast<volatile std::uint32_t *>(handle->_Object0); // 008D41EC
        __atomic_exchange_n(owner, 0u, __ATOMIC_SEQ_CST);  // 008D41F0: xchg [edx], ecx
    }

    // L_008D41F2: stack arguments are a1 (at [esp+0xC]), a3 (at [esp+0x18]) and
    // a2 (at [esp+0x1C]); they are pushed as a1, a3+4, a3, a2+4, a2, so the
    // callee sees (a2, a2+4, a3, a3+4, a1) as its stack parameters.
    worker_ring_append(handle->_Field0C, &handle->_Field28,  // 008D41FF / 008D420C
                       a2, a2 + 4, a3, a3 + 4, a1);        // 0x008C9780 at 008D420F
    return 0;                                              // 008D4214
}
    }
}
