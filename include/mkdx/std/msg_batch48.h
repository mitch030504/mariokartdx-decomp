#pragma once
// ---------------------------------------------------------------------------
// msg_batch48.h - msg shapes of the cont-msg15 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// The structures are declared packed so the declared layout matches the
// `// +0xNN` offsets.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#include "mkdx/std/msg_misc3.h"
#include "mkdx/std/msg_misc11.h"
#include "mkdx/std/msg_batch28.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 00771A60 - refresh a clock/date text (symbol-map hint: the format has one
// %s and six %02d).  Free function, no arguments, no registers consumed.
//   if ([0xEC29C8]->+0x32 == 0) return;
//   if (([[0xEC29F4]+4]->+0x48 & 0x40000) != 0) {
//     if ([0xEC3870] == 0) {
//       time = 0; [0xEC3870] = 1; [0xEC3874] = 0;
//       0x009433AC(&time); tm = 0x009433A0(&time);
//       sprintf(0xEC5448, 0x104, fmt9F62D4, text, tm_year%100, tm_mon+1,
//               tm_mday, tm_hour, tm_min, tm_sec);
//       0x0094317C(0xEC5448, 0);  0x00943660([0xEAF488], fmt9F62F4);
//     } else {
//       [0xEC3870] = 0; 0x00943660([0xEAF488], fmt9F6304);
//     }
//   }
//   if ([0xEC3870] != 0) {
//     0x007728B0(fmt9F6314, 0xEC5448, ++[0xEC3874]); 0x0040F750(&local);
//   }
// The text buffer's owner and the meaning of the 0x40000 flag are not
// established.
// ---------------------------------------------------------------------------
class MsgInner48 {
public:
    char _Reserved0[0x48];
    std::uint32_t _Flags48;                   // +0x48
};
class MsgOwner48 {
public:
    char _Reserved0[4];
    MsgInner48 *_Inner4;                      // +0x04
};
class MsgStateEC29C8 {
public:
    char _Reserved0[0x0C];
    DinkumStringView _StringC;                // +0x0C
    char _Reserved24[0x32 - 0x24];
    std::uint8_t _Byte32;                     // +0x32
};
// The tm structure returned by 0x009433A0 (fields in their C order).
class GuestTm {
public:
    std::int32_t _Sec0;                       // +0x00
    std::int32_t _Min4;                       // +0x04
    std::int32_t _Hour8;                      // +0x08
    std::int32_t _MdayC;                      // +0x0C
    std::int32_t _Mon10;                      // +0x10
    std::int32_t _Year14;                     // +0x14
};
extern MsgStateEC29C8 *g_ptrEC29C8;            // 0x00EC29C8
extern std::uint8_t g_byteEC3870;              // 0x00EC3870
extern std::uint32_t g_wordEC3874;             // 0x00EC3874
extern char g_textEC5448[];                    // 0x00EC5448 (0x104-byte text buffer)
extern void *g_ptrEAF488;                     // 0x00EAF488
extern const char g_format9F62D4[];            // 0x009F62D4
extern const char g_format9F62F4[];            // 0x009F62F4
extern const char g_format9F6304[];            // 0x009F6304
extern const char g_format9F6314[];            // 0x009F6314
// 0x0094317C - two stack arguments (text, 0).
extern void (*g_output94317C)(const char *text, std::uint32_t mode);
// 0x00943660 - two stack arguments (value, format).
extern void (*g_log943660)(void *value, const char *format);
// vsprintf_s wrapper at 007728B0: format, buffer, counter on the stack,
// destination in edx.
std::int32_t vsprintf_s_260_wrapper_007728B0(const char *format, char *buffer,
                                             std::uint32_t counter);
// 0x0040F750 - one stack argument.
void texture_save_resource_0040F750(void *object);
void update_time_text_00771A60();
    }
}
#pragma pack(pop)
