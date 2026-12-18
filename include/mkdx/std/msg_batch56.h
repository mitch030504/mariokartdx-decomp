#pragma once
// ---------------------------------------------------------------------------
// msg_batch56.h - msg slice of the cont-msg16 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// Only members the lifts reach are declared; // +0xNN is the guest byte offset.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 008E5D00 - lazily builds the 0x3C-byte record for one index and returns it
// through the out slot.  HRESULT-style results (0x80000011 index out of range,
// 0x80000004 allocation failure).  The 0x3C-byte template at 0x00948A3C is the
// DefaultGroup template the symbol map mentions for the sound group decoder.
// ---------------------------------------------------------------------------
class GroupSourceDesc {
public:
    char _Reserved00[0x14];    // +0x00
    std::uint32_t _ArrayOff14; // +0x14  byte offset of array A from this
    char _Reserved18[0x14];    // +0x18
    std::uint32_t _ArrayOff2C; // +0x2C  byte offset of array B from this
};
class GroupEntry3C {
public:
    void *_Id0;                // +0x00
    std::uint32_t _Encoded4;    // +0x04
    std::uint32_t _Size8;       // +0x08
    float _Weight0C;           // +0x0C
    char _Reserved10[0x10];     // +0x10
    std::uint32_t _Value20;     // +0x20
    std::uint32_t _Word24;      // +0x24
    char _Reserved28[4];       // +0x28
    std::uint32_t _Flags2C;     // +0x2C
};
class GroupEntryOwner {
public:
    char _Reserved00[4];       // +0x00
    GroupSourceDesc *_Source04; // +0x04
    char _Reserved08[4];       // +0x08
    std::uint32_t _RangeA0C;   // +0x0C
    std::uint32_t _RangeB10;   // +0x10
    std::uint32_t _Count14;    // +0x14
    char _Reserved18[8];       // +0x18
    GroupEntry3C **_Table20;   // +0x20  lazily filled slots, indexed by int
    std::uint32_t *_IdTable24;  // +0x24  8-byte stride id table
};
// 0x008ED5A0 - hook dispatch entry used as the record allocator here (size in
// the single stack argument, pointer back in eax).
void *global_hook_dispatch(std::uint32_t size);            // 0x008ED5A0
// DefaultGroup template copied into each new record, and the two static ids
// used for the trailing two indices (roles not established).
extern std::uint32_t g_defaultGroupTemplate_948A3C[0xF];    // 0x00948A3C
extern std::uint32_t g_groupStaticId_94887C;               // 0x0094887C
extern std::uint32_t g_groupStaticId_948884;               // 0x00948884
std::uint32_t group_entry_get_008E5D00(GroupEntryOwner *self,
                                       std::uint32_t index,
                                       GroupEntry3C **out);
    }
}
#pragma pack(pop)
