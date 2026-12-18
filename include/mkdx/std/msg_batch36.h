#pragma once
// ---------------------------------------------------------------------------
// msg_batch36.h - msg shapes of the cont-msg14 continuation (B04-std).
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
// 007F9480 - record and dispatch-table update.
//   owner = [this+0x154]; base = [this+0x170]->+0x40 + 0x64;
//   iface = [owner+8]->+0x70;
//   if (iface) {
//     slot = iface->vtable+0x24(iface, g_recordFormat9FA928);
//     record = iface->+0x1C + slot*0x14;
//     record = { base, 0.0f, 0.0f, 1.0f, 1.0f };
//   }
//   [owner+0x58] dispatch, vtable +0x14, seven (magic key, flag) pairs:
//     0x87058538/1, 0x4E81DD6D/2, 0x3CB1AE64/1, 0xEED6380E/0,
//     0x55434B18/1, 0x1AF1BA9D/0, 0xAB2F97A5/2.
//   The magic keys' meanings are not established; the 0x14-byte record shape
//   is what the stores show.
// ---------------------------------------------------------------------------
class HonorRecordIface36;
class HonorOwner36;
class HonorHost36;
struct HonorRecordIfaceVtbl36 {
    void (*_Reserved0[9])();                                    // +0x00..+0x20
    std::uint32_t (*_Lookup24)(HonorRecordIface36 *self,
                               const void *format);             // +0x24
};
class HonorRecordIface36 {
public:
    HonorRecordIfaceVtbl36 *_Vtbl0;                             // +0x00
    char _Reserved4[0x1C - 0x04];
    char *_Records1C;                                           // +0x1C
};
struct Record14 {
    void *_Field0;                                              // +0x00
    float _Field4;                                              // +0x04
    float _Field8;                                              // +0x08
    float _FieldC;                                              // +0x0C
    float _Field10;                                             // +0x10
};
struct HonorDispatchVtbl36 {
    void (*_Reserved0[5])();                                    // +0x00..+0x10
    void (*_Dispatch14)(void *self, std::uint32_t magic,
                        std::int32_t flag);                     // +0x14
};
class HonorDispatch36 {
public:
    HonorDispatchVtbl36 *_Vtbl0;                                // +0x00
};
class HonorSub36 {
public:
    char _Reserved0[0x70];
    HonorRecordIface36 *_Iface70;                               // +0x70
};
class HonorOwner36 {
public:
    char _Reserved0[0x08];
    HonorSub36 *_Sub8;                                          // +0x08
    char _ReservedC[0x58 - 0x0C];
    HonorDispatch36 _Dispatch58;                                // +0x58
};
class HonorBase170 {
public:
    char _Reserved0[0x40];
    char *_Base40;                                              // +0x40
};
class HonorHost36 {
public:
    char _Reserved0[0x154];
    HonorOwner36 *_Owner154;                                    // +0x154
    char _Reserved158[0x170 - 0x158];
    HonorBase170 *_Base170;                                     // +0x170
};
extern const char g_recordFormat9FA928[];                       // 0x009FA928
void msg_record_dispatch_7F9480(HonorHost36 *self);
    }
}
#pragma pack(pop)
