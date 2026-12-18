#pragma once
// ---------------------------------------------------------------------------
// msg_batch57.h - msg slice of the cont-msg16 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// Only members the lifts reach are declared; // +0xNN is the guest byte offset.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 00782500 - state-record text refresh.  The owner at +0x64 is a dispatcher
// whose slots +0x14/+0x20 are called with magic keys; the text builder at
// +0x0C receives the formatted entries.  The +0x8C index selects entries of
// the two tables at 0x0099043C / 0x00990438 (5 dwords per entry inside the
// blob at [owner+0x94]+0x40).
// ---------------------------------------------------------------------------
class DispatchHost {
public:
    char _Reserved00[0x14];    // +0x00
    void (*_Slot14)(void *self, std::uint32_t magic,
                    std::uint32_t value);               // +0x14
    char _Reserved18[8];      // +0x18
    std::uint32_t (*_Slot20)(void *self,
                            std::uint32_t magic);       // +0x20
};
class RecordOwner94 {
public:
    char _Reserved00[0x40];    // +0x00
    void *_Data40;            // +0x40  base of the 5-dword records
};
class DispatchOwner {
public:
    char _Reserved00[0x0C];    // +0x00
    char _Text0C;             // +0x0C  text builder context (lea only)
    char _Reserved0D[0x57];    // +0x0D
    DispatchHost *_State64;   // +0x64
    char _Reserved68[0x24];    // +0x68
    std::int32_t _Index8C;    // +0x8C
    unsigned char _Flag90;    // +0x90
    RecordOwner94 *_Owner94;  // +0x94
};
// 0x004032E0 - formats one entry into the text context (context in eax at the
// call sites, format and value on the stack).
void print_4032E0(void *context, const void *format,
                  const void *value);                       // 0x004032E0
// 0x0099043C / 0x00990438 - selector tables indexed by the +0x8C counter
// (roles not established; each entry indexes a 5-dword record).
extern std::uint32_t g_dispatchTableA_99043C[];            // 0x0099043C
extern std::uint32_t g_dispatchTableB_990438[];            // 0x00990438
// 0x009F70E0 / 0x009F70EC - format arguments passed to 0x004032E0 (contents
// not established).
extern const char g_format9F70E0[];                         // 0x009F70E0
extern const char g_format9F70EC[];                         // 0x009F70EC
void state_text_refresh_00782500(DispatchOwner *self);
    }
}
#pragma pack(pop)
