#pragma once
// ---------------------------------------------------------------------------
// msg_batch37.h - msg shapes of the cont-msg14 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// The structures are declared packed so the declared layout matches the
// `// +0xNN` offsets.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#include "msg_batch21.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 007FE2D0 - popup window update, same +0xC04 family as the batch21 popups.
//   record = [this+0xC04]->+0x4C->+0x40 + 0x1F4, printed with format
//     0x009FA928 through the context [this+0xC04]->+0x44 (0x004032E0);
//   helper_7FB330(2, 0);
//   seven dispatch calls on [[this+0xC04]+0x44]+0x58, vtable +0x14:
//     0x87058538/1, 0x4E81DD6D/0, 0x3CB1AE64/1, 0xEED6380E/2,
//     0x55434B18/1, 0x1AF1BA9D/1, 0xE501D072/5;
//   if [host+8]->+0xD4 != 0, the map at that pointer +0x20 gets
//     key 0xE501D072 (0x00891070) and the slot stores this+0x1046.
//   The magic keys' meanings are not established; +0x1046 is only an address,
//   no member is read there.
// ---------------------------------------------------------------------------
// Owner reached through PopupDispatchHost+8 (msg_batch21.h declares the link
// as void *).  The map passed to 0x00891070 starts at +0x20 of [this+0xD4].
class PopupField8Owner {
public:
    char _Reserved0[0xD4];
    void *_FieldD4;                             // +0xD4
};
void *std_map_get_or_insert(void *map, const void *key); // 0x00891070 (partition name)
void popup_window_update_7FE2D0(PopupWindowObj *self);
// 007FEBF0 - popup update, same family: clears the byte at [this+0xEC1],
// prints the record at table+0xDC with format 0x009FA928, then ten dispatch
// calls, vtable +0x14: 0x4339F01B/0, 0x4E81DD6D/1, 0x87058538/1,
// 0xAB2F97A5/1, 0x3CF36FA3/1, 0xA2367105/2, 0x27B5C307/1, 0x051E428F/5,
// 0x55434B18/1, 0x1AF1BA9D/0.
void popup_window_update_7FEBF0(PopupWindowObj *self);
// 007FD9B0 - popup update, same family: prints the record at table+0xDC,
// then ten dispatch calls: 0x4339F01B/0, 0x4E81DD6D/1, 0x87058538/1,
// 0xAB2F97A5/1, 0x3CF36FA3/1, 0xA2367105/2, 0x27B5C307/1, 0x051E428F/2,
// 0x55434B18/1, 0x1AF1BA9D/0.
void popup_window_update_7FD9B0(PopupWindowObj *self);
    }
}
#pragma pack(pop)
