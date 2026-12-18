#pragma once
// ---------------------------------------------------------------------------
// msg_batch29.h - msg shapes of the cont-msg13 continuation (B04-std).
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
// 00741410 - owner-array lookup (ret 8: key string and out pointer on the
// stack, `this` in edi).  [this+0x38] is an owner with a signed count at
// +0x2590 and a pointer array at +0x2594.  For each non-null item:
//   - when item->+0 has an object, its vtable +0x1C must return non-zero;
//   - the key's c_str is passed to that object's vtable +0x58;
//   - a non-negative result selects the item: vtable +0x6C(prev result)
//     returns three dwords that are copied to the out pointer, return true.
// Nothing found returns false.  The slot meanings are not established.
// ---------------------------------------------------------------------------
class LookupSub;
class ThreeDword {
public:
    std::int32_t _Word0;                                       // +0x00
    std::int32_t _Word1;                                       // +0x04
    std::int32_t _Word2;                                       // +0x08
};
struct LookupSubVtbl {
    void *_Reserved0[7];                                       // slots 0..6
    int (*_Slot1C)(LookupSub *self);                            // +0x1C
    void *_Reserved20[14];                                     // slots 8..21
    int (*_Slot58)(LookupSub *self, const char *text);          // +0x58
    void *_Reserved5C[4];                                      // slots 23..26
    ThreeDword *(*_Slot6C)(LookupSub *self, int value);         // +0x6C
};
class LookupSub {
public:
    LookupSubVtbl *_Vtbl0;                                     // +0x00
};
class LookupItem {
public:
    LookupSub *_Sub0;                                          // +0x00
};
class LookupOwner {
public:
    char _Reserved0[0x2590];
    std::int32_t _Count2590;                                   // +0x2590
    LookupItem **_Array2594;                                   // +0x2594
};
class LookupHost {
public:
    char _Reserved0[0x38];
    LookupOwner *_Owner38;                                     // +0x38
};
const char *std_string_c_str_00404CE0(void *self);             // 0x00404CE0
bool msg_owner_item_lookup_741410(LookupHost *self, void *key,
                                  ThreeDword *out);
    }
}
#pragma pack(pop)
