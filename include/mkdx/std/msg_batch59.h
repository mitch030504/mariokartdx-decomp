#pragma once
// ---------------------------------------------------------------------------
// msg_batch59.h - msg slice of the cont-msg16 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// Only members the lifts reach are declared; // +0xNN is the guest byte offset.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 0069C820 - walks the records of an ".XEV"-named buffer.  The buffer header
// has a data pointer at +0x08 and the record count at +0x04 of that data; each
// 0x34-byte record is filled by 0x0069C940 and consumed by 0x0069DCE0.  A
// 0x30-byte field of the record, when non-zero, is the size of an extra blob
// that follows it.
// ---------------------------------------------------------------------------
class XevSource {
public:
    char _Reserved00[8];      // +0x00
    void *_Data8;             // +0x08
};
class Record34 {
public:
    char _Reserved00[0x2C];   // +0x00
    void *_Field2C;          // +0x2C
    std::uint32_t _Field30;   // +0x30
};
// Callees (symbol map names; roles are LIKELY unless the lift shows them).
std::uint8_t get_field_0046C330(void *self);               // 0x0046C330
void msg_coin__helper_0069C940(void *self, Record34 *out);  // 0x0069C940
void msg_coin__helper_0069DCE0(void *arg, Record34 *record); // 0x0069DCE0
void alias_of_worker_thread_teardown_0069C7C0(void *self);  // 0x0069C7C0
void worker_thread_teardown(void *self);                    // 0x008494D0
void __security_check_cookie();                             // 0x008C68A1
// Globals (existing names reused where another header already had one).
extern int (*g_match943434)(const void *field, const void *key); // 0x00943434
extern char g_str9D89D4[];                                       // 0x009D89D4
extern void *g_ptrEAEE5C;                                        // 0x00EAEE5C
extern std::uint32_t g_wordEB8F88;                               // 0x00EB8F88
bool xev_record_parse_0069C820(XevSource *source, void *arg1);
    }
}
#pragma pack(pop)
