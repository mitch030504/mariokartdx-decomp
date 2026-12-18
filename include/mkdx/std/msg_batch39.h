#pragma once
// ---------------------------------------------------------------------------
// msg_batch39.h - msg shapes of the cont-msg14 continuation (B04-std).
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
// 007DC8C0 - record-table entry update.
//   index = [this+0xE0]; the ZF flag comes from
//   [this+0xEC][index*0x50 + 0x40] == 0  (0x50-byte entries);
//   mapBase = [this+0xD4]->+8->+0xD4;
//   if (mapBase) {
//     slot = 0x00891070(mapBase + 0x20, &key), key = 0x2B176641;
//     *slot = this + 0xF0;
//   }
//   iface = [this+0xD4]->+8->+0x70;
//   record = [this+0xD8]->+0x40 + (flag ? 0x0F : 0x64) * 4;
//     (flag = (the ZF byte) != 0; the arithmetic is neg/sbb/and 0xFFFFFFEF
//      / lea [eax+eax*4+0x64], which yields 0x0F for 1 and 0x64 for 0)
//   if (iface) {
//     slot = iface->vtable+0x24(iface, 0x009DA854);
//     entry = iface->+0x1C + slot*0x14;
//     entry = { record, 0.0f, 0.0f, 1.0f, 1.0f };
//   }
// ---------------------------------------------------------------------------
class MsgHost39;
class MsgOwnerD439;
struct RecordIfaceVtbl39 {
    void (*_Reserved0[9])();                                    // +0x00..+0x20
    std::uint32_t (*_Lookup24)(void *self,
                               const void *format);            // +0x24
};
class RecordIface39 {
public:
    RecordIfaceVtbl39 *_Vtbl0;                                  // +0x00
    char _Reserved4[0x1C - 0x04];
    char *_Records1C;                                           // +0x1C
};
struct Record14B {
    void *_Field0;                                              // +0x00
    float _Field4;                                              // +0x04
    float _Field8;                                              // +0x08
    float _FieldC;                                              // +0x0C
    float _Field10;                                             // +0x10
};
// [this+0xD4]->+8: the map owner is at +0xD4, the record interface at +0x70.
class SubD439 {
public:
    char _Reserved0[0x70];
    RecordIface39 *_Iface70;                                    // +0x70
};
class MsgOwnerD439 {
public:
    char _Reserved0[0x08];
    SubD439 *_Sub8;                                             // +0x08
};
// [this+0xD8]: only the pointer at +0x40 is read.
class SubD839 {
public:
    char _Reserved0[0x40];
    char *_Field40;                                             // +0x40
};
class MsgHost39 {
public:
    char _Reserved0[0xD4];
    MsgOwnerD439 *_OwnerD4;                                     // +0xD4
    SubD839 *_FieldD8;                                          // +0xD8
    char _ReservedDC[0xE0 - 0xDC];
    std::uint32_t _IndexE0;                                     // +0xE0
    char _ReservedE4[0xEC - 0xE4];
    char *_TableEC;                                             // +0xEC
    char _FieldF0[4];                                           // +0xF0  address only
};
extern const char g_text9DA854[];                               // 0x009DA854
void *std_map_get_or_insert(void *map, const void *key);         // 0x00891070 (partition name)
void msg_record_entry_7DC8C0(MsgHost39 *self);
    }
}
#pragma pack(pop)
