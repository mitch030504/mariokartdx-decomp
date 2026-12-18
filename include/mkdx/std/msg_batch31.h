#pragma once
// ---------------------------------------------------------------------------
// msg_batch31.h - msg shapes of the cont-msg13 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// The structures are declared packed so the declared layout matches the
// `// +0xNN` offsets.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
class GodraySub;
// ---------------------------------------------------------------------------
// 006A1060 - godray position update (`this` arrives in ecx, moved to esi;
// ret 4, one byte argument).
//   - [this+0x38]->+0 is an object: its vtable +0x64(0) result goes to
//     [0xEAD0B0]+0x4464 (0 when the object is null);
//   - the same object's vtable +0x58(0x009DA014) gives a value (-1 when
//     null), then vtable +0x70(that value) gives a 0x40-byte record, copied
//     with rep movsd (a null record copies from address 0);
//   - the record's +0x30/+0x34/+0x38 dwords go to [0xEAD0B0]+0x5F94/98/9C;
//     when the byte argument is non-zero the first one is negated as a float
//     (fchs) first.
// The partition name says godray position; the field roles follow from it
// (LIKELY).
// ---------------------------------------------------------------------------
class GodrayRecord40 {
public:
    char _Reserved0[0x30];
    std::uint32_t _Word30;                                     // +0x30 (float bits)
    std::uint32_t _Word34;                                     // +0x34
    std::uint32_t _Word38;                                     // +0x38
    char _Reserved3C[4];
};
class GodrayGlobal {
public:
    char _Reserved0[0x4464];
    std::uint32_t _Word4464;                                   // +0x4464
    char _Reserved4468[0x5F94 - 0x4468];
    std::uint32_t _Word5F94;                                   // +0x5F94
    std::uint32_t _Word5F98;                                   // +0x5F98
    std::uint32_t _Word5F9C;                                   // +0x5F9C
};
struct GodraySubVtbl {
    void *_Reserved0[22];                                      // slots 0..21
    int (*_Slot58)(GodraySub *self, const char *format);        // +0x58
    void *_Reserved5C[2];                                      // slots 23..24
    int (*_Slot64)(GodraySub *self, int arg);                   // +0x64
    void *_Reserved68[2];                                      // slots 26..27
    GodrayRecord40 *(*_Slot70)(GodraySub *self, int value);     // +0x70
};
class GodraySub {
public:
    GodraySubVtbl *_Vtbl0;                                     // +0x00
};
class GodrayOwner {
public:
    GodraySub *_Sub0;                                          // +0x00
};
class GodrayHost {
public:
    char _Reserved0[0x38];
    GodrayOwner *_Owner38;                                     // +0x38
};
extern GodrayGlobal *g_godrayEAD0B0;                           // 0x00EAD0B0
extern char g_recordFormat9DA014[];                            // 0x009DA014
void __security_check_cookie();                                // 0x008C68A1
void godray_pos_update_6A1060(GodrayHost *self, unsigned char negate);
    }
}
#pragma pack(pop)
