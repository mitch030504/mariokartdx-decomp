#pragma once
// ---------------------------------------------------------------------------
// stl_batch7.h - stl shapes of the cont-msg10 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// The structures are declared packed so the declared layout matches the
// `// +0xNN` offsets.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#include "stl_batch2.h"
#include "stl_batch4.h"
#include "stl_batch5.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 0088F940 - red-black tree insert core (LIKELY _Tree::_Insert).  Guest ABI:
// ecx = tree (head sentinel pointer at +4, element count at +8), eax =
// insertion position, stack = out slot, left-ish byte and the already
// allocated new node (key at +0xC, value sub-object at +0x10, colour byte at
// +0x18 where 0 = red and 1 = black, nil flag at +0x19).  The node is linked
// under the position, the tree is rebalanced, the out slot receives the node
// and the out slot address is returned.  The count bound 0x15555554 destroys
// the node and throws the "map/set<T> too long" message.
// ---------------------------------------------------------------------------
extern const char g_treeTooLongMessage[];        // 0x0099C7A8
// The same guest relink helpers as the TreeNode19/TreeHead declarations of
// stl_batch2.h, expressed with this container's node and tree facsimiles.
void tree_relink_left_19(MapNode19 *node, MapObject19 *tree);   // 0x0088F660
void tree_relink_right_19(MapNode19 *node, MapObject19 *tree);  // 0x0088F6C0
MapNode19 *tree_link_and_rebalance(MapObject19 *tree, MapNode19 *position,
                                   MapNode19 **out, std::uint32_t leftish,
                                   MapNode19 *node);
// ---------------------------------------------------------------------------
// 007DC6E0 - avatar record update (partition name msg_state01_avatar_tex).
// The object reaches an owner at +0xD0, a context at owner+0x08 and a
// registration table at context+0xD4; three magic keys are registered in the
// table's +0x20 map with the address of the +0xF0 member as the value.  Then
// a 0x14-byte record {dword, 0.0f, 0.0f, 1.0f, 1.0f} is written three times
// through the record sub-object at context+0x70 (vtable slot +0x24 returns
// the index, records base at +0x1C).  The record's dword is
// [this+0xD8]->+0x40 plus a depth offset of 0x3C or 0x190 chosen by whether
// the element word at [this+0xEC]->0x40 + [this+0xE0]*0x50 is zero.
// ---------------------------------------------------------------------------
class AvatarRecord14 {
public:
    std::uint32_t _Value0;                        // +0x00
    float _Float4;                               // +0x04
    float _Float8;                               // +0x08
    float _FloatC;                               // +0x0C
    float _Float10;                              // +0x10
};
struct RecordVtbl {
    void *_Reserved0[9];                         // slots 0..8
    std::uint32_t (*_Slot24)(void *self, const void *format); // +0x24
};
class RecordSub {
public:
    RecordVtbl *_Vtbl0;                          // +0x00
    char _Reserved4[0x1C - 0x04];
    AvatarRecord14 *_Records1C;                        // +0x1C
};
class SourceNode {
public:
    char _Reserved0[0x40];
    std::uint32_t _Depth40;                      // +0x40
};
class Element50 {
public:
    std::uint32_t _Word0;                        // +0x00
    char _Reserved4[0x50 - 0x04];
};
class ElementArray {
public:
    char _Reserved0[0x40];
    Element50 _Elements40[1];                    // +0x40 (stride 0x50, count unknown)
};
class AvatarContext {
public:
    char _Reserved0[0x70];
    RecordSub *_Sub70;                           // +0x70
    char _Reserved74[0xD4 - 0x74];
    RegistrationTable *_TableD4;                 // +0xD4
};
class AvatarOwner {
public:
    char _Reserved0[8];
    AvatarContext *_Context8;                    // +0x08
};
class AvatarState {
public:
    char _Reserved0[0xD0];
    AvatarOwner *_OwnerD0;                       // +0xD0
    SourceNode *_SourceD8;                       // +0xD8
    std::uint32_t _IndexE0;                       // +0xE0
    char _ReservedE4[0xEC - 0xE4];
    ElementArray *_ArrayEC;                      // +0xEC
    char _ObjectF0[1];                           // +0xF0 (registered address; extent not established)
};
extern const char g_recordFormatA[];             // 0x009F68B0
extern const char g_recordFormatB[];             // 0x009F689C
extern const char g_recordFormatC[];             // 0x009F6888
void avatar_record_update(AvatarState *self);
    }
}
#pragma pack(pop)
