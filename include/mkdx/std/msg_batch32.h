#pragma once
// ---------------------------------------------------------------------------
// msg_batch32.h - msg shapes of the cont-msg13 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// The structures are declared packed so the declared layout matches the
// `// +0xNN` offsets.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 00769740 - ducking/attract audio flag update (ret 8: entry pointer and a
// byte value on the stack; no this register).
//   - if entry->+8 already holds the value, return;
//   - value != 0: when [0xEC2A34]->+0xBE0 is set, its vtable +8 result is
//     tested; on failure the error path runs: [0xEC2A34]->+0xC1F is set to 1
//     after one 0x008F12A0 call and, unless the result is 0, the value is
//     logged through 0x00830E90 (format 0x009B3B34).  Then
//     0x004B8320(0.0f) is called and the byte is stored;
//   - value == 0: 0x004B7DD0(entry->+0) and 0x004B8000(entry->+4) are called
//     with the entry's float fields and the byte is stored.
// The symbol names (audio clamp, sound command) suggest audio; the flag's
// meaning is not established.
// ---------------------------------------------------------------------------
class DuckingSub;
struct DuckingVtbl {
    void *_Reserved0[2];                                       // slots 0..1
    int (*_Slot8)(DuckingSub *self);                            // +0x08
};
class DuckingSub {
public:
    DuckingVtbl *_Vtbl0;                                       // +0x00
};
class SoundGlobalEC2A34 {
public:
    char _Reserved0[0xBE0];
    DuckingSub *_PtrBE0;                                       // +0xBE0
    char _ReservedBE4[0xC1F - 0xBE4];
    unsigned char _ByteC1F;                                    // +0xC1F
};
class DuckingEntry {
public:
    float _Value0;                                             // +0x00
    float _Value4;                                             // +0x04
    unsigned char _Byte8;                                      // +0x08
};
extern SoundGlobalEC2A34 *g_soundEC2A34;                       // 0x00EC2A34
extern char g_text9B3B34[];                                     // 0x009B3B34
// 0x00830E90 - variadic log/print helper.  The lift also puts a small value
// (2 here) in eax before the call; its role is not established.
void error_helper(const char *format, ...);                    // 0x00830E90
int nus3_sound_command_aprv_008F12A0();                        // 0x008F12A0
void audio_clamp_linear_to_db_004B8320(float value);           // 0x004B8320
void CHandle__vtable_init_004B7DD0(float value);                // 0x004B7DD0
void CHandle__vtable_init_004B8000(float value);                // 0x004B8000
void msg_setduckingattract_error_769740(DuckingEntry *entry,
                                        unsigned char value);
    }
}
#pragma pack(pop)
