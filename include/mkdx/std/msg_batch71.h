#pragma once
// ---------------------------------------------------------------------------
// msg_batch71.h - msg shapes of the cont-msg17 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// The structures are declared packed so the declared layout matches the
// `// +0xNN` offsets.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#include "mkdx/std/msg_batch28.h"
#include "mkdx/std/msg_batch48.h"
#include "mkdx/std/msg_misc11.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 00771690 - counter/flag step (one stack byte argument, returns a bool).
//   ctx = [0xEC386C];
//   if (ctx->_Flag108 != 0) { *out = 0; return true; }
//   if ([0xEAF4B0] && [0xEAF4B0]->_ByteF00 != 0)
//       camera_update_view_proj([0xEAF4B0]->_PtrEE8);
//   index = ctx->_Count104 / 8;  rem = ctx->_Count104 % 8;   (signed)
//   if (index >= 4) { *out = 1; return true; }
//   if (rem == 1) copy 4 words of table[index] to 0xA5C824..0xA5C830;
//   else if (rem == 3) {
//       sprintf(buffer, 0x104, 0x9F61FC, text, ctx, index);
//       if (texture_save_resource_0040F750(buffer) == 0) {
//           ctx->_Flag108 = 1; *out = 0; return true;
//       }
//   }
//   ctx->_Count104++;  return false;
// The role of the counter/flag context is not established.
// ---------------------------------------------------------------------------
class MsgCounterState71 {
public:
    char _Reserved0[0x104];
    std::uint32_t _Count104;                  // +0x104
    std::uint8_t _Flag108;                    // +0x108
};
class MsgOwnerEAF4B0 {
public:
    char _Reserved0[0xEE8];
    void *_PtrEE8;                            // +0x0EE8
    char _ReservedEEC[0xF00 - 0xEEC];
    std::uint8_t _ByteF00;                    // +0x0F00
};
extern MsgCounterState71 *g_ptrEC386C;         // 0x00EC386C
extern MsgOwnerEAF4B0 *g_ptrEAF4B0;            // 0x00EAF4B0
extern const std::uint32_t g_table9F6210[];    // 0x009F6210 (16-byte entries)
extern const char g_format9F61FC[];            // 0x009F61FC
// 0x00832170 - one stack argument.
void camera_update_view_proj(void *object);
// 0x0040F750 - the lift tests al after the call, so this view returns int
// (msg_batch48.h declares the same address as void under another name).
int texture_save_resource_int_0040F750(void *object);
bool counter_flag_step_00771690(std::uint8_t *out);
    }
}
#pragma pack(pop)
