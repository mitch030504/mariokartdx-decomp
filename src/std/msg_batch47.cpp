// ---------------------------------------------------------------------------
// msg_batch47.cpp - continuation B04-std (cont-msg15), msg group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/msg_batch47.h"
namespace mkdx {
    namespace stdx {
// @lift 008D7150
// @this none   (free function: id in eax, out pointer at [esp+4], context in esi)
// @branches 8
// @indirect 1
std::int32_t audio_reverb_param_set(std::uint32_t id, std::uint32_t *out,
                                    std::uint32_t context)
{
    if (out == nullptr)                                    // 008D7155: test ebx, ebx
        return 0x80000015;

    AudioListHead *head =
        reinterpret_cast<AudioListHead *>(g_ptrEABBC8);     // 008D7160
    AudioNode *node = head->_First8;                         // [ecx+8]
    while (node != nullptr) {                                // 008D7170 loop
        if (id == node->_Id18)                               // 008D7170: cmp eax, [edi+0x18]
            break;
        node = node->_Next8;                                // 008D7175
    }
    if (node == nullptr) {                                  // 008D717C
        *out = 0;                                           // 008D717D
        return 0x80000013;
    }

    // 008D718A: six stack arguments, slot in eax.
    std::uint32_t local = 0;
    std::int32_t result = node->_Slot28(g_wordEABBBC, 0, g_wordEABBB4,
                                       g_wordEABBB0, 0, &local);
    if (result < 0) {                                       // 008D71B1: js
        *out = 0;                                           // 008D71D7
        return 0x8000000E;
    }

    char *object = reinterpret_cast<char *>(local) + 0x20;  // 008D71B3, 008D71B7
    if (object != nullptr) {                                // 008D71BA: je
        object += 0x10;                                     // 008D71BC
        std::uint32_t handle = sub_8D6FC0(object, context); // 0x008D6FC0 (context pushed)
        if (handle == 0) {                                  // 008D71C9
            *out = 0;                                       // 008D71CC
            return 0x80000005;
        }
        // 0x008CEB20: the handle is also in eax at the call.
        std::int32_t init = nus3_nsfx_init_008CEB20(g_wordEABBBC, g_wordEABBB4,
                                                    g_wordEABBB0); // 0x008CEB20
        if (init >= 0) {                                    // 008D7204: jns
            *out = handle;                                  // 008D721A
            return 0;                                       // 008D721E: xor eax, eax
        }
        audio_allocator_free_locked_008D6F30();             // 0x008D6F30
    }
    *out = 0;                                               // 008D720D
    return 0x8000000E;
}
    }
}
