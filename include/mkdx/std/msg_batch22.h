#pragma once
// ---------------------------------------------------------------------------
// msg_batch22.h - msg shapes of the cont-msg12 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// The structures are declared packed so the declared layout matches the
// `// +0xNN` offsets.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#include "stl_batch8.h"
#include "msg_batch21.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 007F9580 - popup record fill.  `this` arrives in ecx and is read twice
// (+0x158 dispatch host, +0x170 record table) before the register is reused.
// When the item at [[this+0x158]+8]->+0x70 is non-null, a virtual call on it
// (+0x24, with format 0x009FA928) returns a 0x14-byte record index; the record
// is filled with {base+0xC8, 0.0f, 0.0f, 1.0f, 1.0f}.  Six dispatch keys are
// then sent to [[this+0x158]+0x58].
// ---------------------------------------------------------------------------
class PopupItemVtbl {
public:
    void *_Reserved0[9];                                        // slots 0..8
    std::uint32_t (*_Slot24)(void *self, const void *format);    // +0x24
};
class PopupListItem {
public:
    PopupItemVtbl *_Vtbl0;                                      // +0x00
    char _Reserved4[0x1C - 4];
    std::uint32_t *_Base1C;                                     // +0x1C
};
class PopupHostInner {
public:
    char _Reserved0[0x70];
    PopupListItem *_Item70;                                     // +0x70
};
class PopupHost158 {
public:
    char _Reserved0[8];
    PopupHostInner *_Inner8;                                    // +0x08
    char _ReservedC[0x58 - 0x0C];
    RecordDispatch _Dispatch58;                                 // +0x58
    char _Reserved5C[0x64 - 0x5C];
    RecordDispatch _Dispatch64;                                 // +0x64
};
class PopupSwapObj {
public:
    char _Reserved0[0x158];
    PopupHost158 *_Host158;                                     // +0x158
    char _Reserved15C[0x170 - 0x15C];
    PopupRecordTable *_Table170;                                // +0x170
};
void popup_record_fill_7F9580(PopupSwapObj *self);
    }
}
#pragma pack(pop)
