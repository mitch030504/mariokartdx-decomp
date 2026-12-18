#pragma once
// ---------------------------------------------------------------------------
// msg_batch21.h - msg shapes of the cont-msg12 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// The structures are declared packed so the declared layout matches the
// `// +0xNN` offsets.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#include "stl_batch8.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 007FC4D0 - popup window update.  `this` arrives in ecx (moved to esi).
// One record is printed from [this+0xC04]->+0x4C->+0x40 through the context
// pointer [this+0xC04]->+0x44 (0x004032E0, format 0x009FA928); then seven
// dispatch calls drive the dispatch object at [[this+0xC04]+0x44]+0x58 with
// magic keys.  All offsets below +0xC04 are reached through other registers.
// ---------------------------------------------------------------------------
class PopupRecordTable {
public:
    char _Reserved0[0x40];
    std::uint32_t *_Base40;                     // +0x40
};
class PopupDispatchHost {
public:
    char _Reserved0[0x08];
    void *_Field8;                             // +0x08 (owner of the map at +0xD4; added by cont-msg14)
    char _ReservedC[0x58 - 0x0C];
    RecordDispatch _Dispatch58;                 // +0x58
};
class PopupSubC04 {
public:
    char _Reserved0[0x44];
    PopupDispatchHost *_Host44;                 // +0x44
    char _Reserved48[0x4C - 0x48];
    PopupRecordTable *_Table4C;                 // +0x4C
};
class PopupWindowObj {
public:
    char _Reserved0[0xC04];
    PopupSubC04 *_SubC04;                       // +0xC04
    char _ReservedC08[0xEC1 - 0xC08];
    unsigned char _ByteEC1;                     // +0xEC1 (added by cont-msg14)
};
extern const char g_recordFormat9FA928[];       // 0x009FA928
extern void *g_ptrEC2A34;                       // 0x00EC2A34
// 0x004032E0 - append one record: eax = context (its +8 is an owner whose
// +0x70 record sub-object takes vtable slot +0x24 with the format), stack
// arguments are the format and the record.
void print_4032E0(void *context, const void *format, std::uint32_t *record);
// 0x004B75D0 - report helper reached only when 0x00EC2A34 is set.  The lift
// passes two stack arguments (0x6E3 and the global) and zeros in ecx/edx; the
// tail of the argument list is filled in as zeros, and the roles of the first
// two arguments are LIKELY (object, code).
void report_4B75D0(void *object, int code, int arg2, int arg3);
// 0x007FB330 - two-argument helper (same declaration as msg_misc10.h).
void helper_7FB330(std::uint32_t a, std::uint32_t b);
void popup_window_update_7FC4D0(PopupWindowObj *self);
// 007FE710 - same +0xC04 owner, record offset by 0x230, six dispatch keys,
// then the optional report when 0x00EC2A34 is set.
void popup_window_update_7FE710(PopupWindowObj *self);
// 007FE800 - same shape, record offset 0x244, last key 0xA2367105 with 5 and
// report code 0x6E4.
void popup_window_update_7FE800(PopupWindowObj *self);
// 007FEA50 - record offset 0x294, a helper_7FB330(2, 0) call, seven dispatch
// keys; no report tail.
void popup_window_update_7FEA50(PopupWindowObj *self);
// 007FD1F0 - record offset 0x78, eight dispatch keys; no report tail.
void popup_window_update_7FD1F0(PopupWindowObj *self);
// 007FE4F0 - record offset 0x26C, seven dispatch keys, report code 0x6E2.
void popup_window_update_7FE4F0(PopupWindowObj *self);
// 007FE600 - record offset 0x280, same dispatch list and report code as
// 007FE4F0.
void popup_window_update_7FE600(PopupWindowObj *self);
    }
}
#pragma pack(pop)
