// ---------------------------------------------------------------------------
// msg_batch32.cpp - continuation B04-std (cont-msg13), msg group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/msg_batch32.h"
namespace mkdx {
    namespace stdx {
// @lift 00769740
// @this none   (free function; entry pointer and byte on the stack)
// @branches 6
// @indirect 1
void msg_setduckingattract_error_769740(DuckingEntry *entry,
                                        unsigned char value)
{
    if (entry->_Byte8 == value)                                // +0x08
        return;

    if (value != 0) {
        SoundGlobalEC2A34 *global = g_soundEC2A34;            // 0x00EC2A34
        DuckingSub *sub = global->_PtrBE0;                     // +0xBE0
        if (sub != 0) {
            int result = sub->_Vtbl0->_Slot8(sub);             // vtable +0x08
            if ((unsigned char)result == 0) {
                int err = -1;
                if (global->_ByteC1F == 0) {                   // +0xC1F
                    err = nus3_sound_command_aprv_008F12A0(); // 0x008F12A0
                    global->_ByteC1F = 1;
                }
                if (err != 0)
                    error_helper(g_text9B3B34, err);           // 0x00830E90, 0x009B3B34
            }
        }
        audio_clamp_linear_to_db_004B8320(0.0f);               // 0x004B8320
    } else {
        CHandle__vtable_init_004B7DD0(entry->_Value0);         // 0x004B7DD0
        CHandle__vtable_init_004B8000(entry->_Value4);         // 0x004B8000
    }
    entry->_Byte8 = value;                                    // +0x08
}
    }
}
