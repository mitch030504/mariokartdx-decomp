#pragma once
// ---------------------------------------------------------------------------
// msg_batch17.h - msg shapes of the cont-msg11 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// The structures are declared packed so the declared layout matches the
// `// +0xNN` offsets.
// ---------------------------------------------------------------------------
#include <cstddef>
#include <cstdint>
#include "std_common.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 0085E460 - fill the slot table.  For every index below the count at +0x3D8
// whose +0x3DC entry is still zero, a text is formatted into a 0x104-byte
// buffer (0x009434C4, format 0x00A119A0, base text is [this+0x828] when set
// and this+0x521 otherwise, plus 0x2F and the item at [source+0xC][i]),
// parsed (0x0084AF40), and stored masked to zero when the parse failed.
// The source chain is [this+0x3D0]->+0x30, skipped when null, when its +8
// count is not positive or when its +0xC item array is null.
// ---------------------------------------------------------------------------
class SlotArray {
public:
    char _Reserved0[8];
    std::int32_t _Count8;                        // +0x08
    void *_ItemsC;                               // +0x0C
};
class SlotSource {
public:
    char _Reserved0[0x30];
    SlotArray *_Array30;                         // +0x30
};
class MsgSlotTable {
public:
    char _Reserved0[0x3D0];
    SlotSource *_Source3D0;                      // +0x3D0
    std::int32_t _Count3D8;                      // +0x3D8
    std::uint32_t *_Slots3DC;                     // +0x3DC
    char _Reserved3E0[0x521 - 0x3E0];
    char _PathText521[1];                        // +0x521 (extent not established)
    char _Reserved522[0x828 - 0x522];
    void *_Override828;                          // +0x828
};
extern void *g_refListHead;                      // 0x00EC29D4
extern const char g_formatA119A0[];               // 0x00A119A0
// 0x009434C4 - formatted-output entry (call [0x009434C4]), used as
// snprintf(buffer, size, format, ...).
extern int (*g_snprintf)(char *, std::size_t, const char *, ...); // 0x009434C4
void __security_check_cookie();                  // 0x008C68A1
// 0x0084AF40 - parse the formatted text: `self` arrives in ecx (the object at
// [[0x00EC29D4]]), the stack arguments are the out word, the text buffer and
// one more word whose role is not established; returns a bool in al.
bool parse_84AF40(void *self, std::uint32_t *out, const char *text,
                  std::uint32_t extra);
void fill_slot_table(MsgSlotTable *self, std::uint32_t context);
    }
}
#pragma pack(pop)
