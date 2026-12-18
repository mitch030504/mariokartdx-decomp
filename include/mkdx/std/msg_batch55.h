#pragma once
// ---------------------------------------------------------------------------
// msg_batch55.h - msg shapes of the cont-msg15 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#include "mkdx/std/msg_batch21.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 007FFBA0 - popup window update, same family as 007FC4D0 (msg_batch21).
// this is already in esi (the extent never saves or sets it); no stack args.
//   print(0x004032E0, format 0x009F6370, [this+0xC04]->+0x4C->+0x40 + 0x78)
//     through the context [this+0xC04]->+0x44;
//   ten dispatch calls on [[this+0xC04]+0x44]+0x58 with magic keys:
//     (0x5C76F347,1) (0xD6549AFA,1) (0x79E3072F,0) (0x5EEA690D,1)
//     (0x2E63FCD5,1) (0x1B040AC7,1) (0xE10233CF,1) (0xBB944A6E,1)
//     (0x616A9DF0,1) (0xBF59D5E5,0).
// ---------------------------------------------------------------------------
extern const char g_recordFormat9F6370[];       // 0x009F6370 (same as msg_batch54.h)
// 007FFCE0 - same record (offset 0xDC) and twelve dispatch keys:
//   (0x5C76F347,1) (0xD6549AFA,1) (0x79E3072F,0) (0x5EEA690D,1)
//   (0x2E63FCD5,1) (0x1B040AC7,1) (0xE10233CF,1) (0xBB944A6E,2)
//   (0x5A121921,1) (0x718DFCCD,2) (0x616A9DF0,1) (0xBF59D5E5,0).
void popup_window_update_7FFCE0(PopupWindowObj *self);
void popup_window_update_7FFBA0(PopupWindowObj *self);
    }
}
#pragma pack(pop)
