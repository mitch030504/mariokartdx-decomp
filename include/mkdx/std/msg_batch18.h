#pragma once
// ---------------------------------------------------------------------------
// msg_batch18.h - msg shapes of the cont-msg11 continuation (B04-std).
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
// 007AC570 - popup selector update.  The selector arrives in eax (no stack
// argument) and `this` in ecx (moved to esi): [this+0x8C] = selector.  Zero
// dispatches (0x2EBF051B, 1) on the object at +0x64 and returns.  Otherwise a
// record index is chosen (1 by default, 0 for selector 1, the selector itself
// for 2 and 3), one 0x14-byte record of the table at [this+0x98]->+0x40 is
// appended (0x004032E0 with format 0x009FA928 and the context at this+0xC),
// then four more dispatch calls (0x4E81DD6D/0, 0x87058538/1, 0x55434B18/1,
// 0x1AF1BA9D/1) run on the same +0x64 object.
// ---------------------------------------------------------------------------
class MsgRecordTable {
public:
    char _Reserved0[0x40];
    std::uint32_t *_Base40;                     // +0x40
};
class MsgRecordContext {
public:
    char _Reserved0[8];
    void *_Owner8;                              // +0x08
};
class MsgPopupObject {
public:
    char _Reserved0[0xC];
    MsgRecordContext _ContextC;                 // +0x0C
    char _Reserved14[0x64 - 0x14];
    RecordDispatch _Dispatch64;                 // +0x64
    char _Reserved68[0x8C - 0x68];
    std::uint32_t _State8C;                     // +0x8C
    char _Reserved90[0x98 - 0x90];
    MsgRecordTable *_Table98;                   // +0x98
};
// The address itself is passed as the format tag (the bytes there are not
// established).
extern const char g_recordFormat9FA928[];       // 0x009FA928
// 0x004032E0 - append one record: eax = context (its +8 is an owner whose
// +0x70 record sub-object takes vtable slot +0x24 with the format), stack
// arguments are the format and the record.
void print_4032E0(void *context, const void *format, std::uint32_t *record);
void popup_select_7AC570(MsgPopupObject *self, std::uint32_t selector);
    }
}
#pragma pack(pop)
