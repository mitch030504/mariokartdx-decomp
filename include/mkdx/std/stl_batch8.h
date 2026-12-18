#pragma once
// ---------------------------------------------------------------------------
// stl_batch8.h - stl shapes of the cont-msg10 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// The structures are declared packed so the declared layout matches the
// `// +0xNN` offsets.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#include "stl_batch7.h"
#include "std_batch11.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 0074D7D0 - red-black tree erase with the rebalance (LIKELY _Tree::erase).
// The arguments are the tree [ebp+8], the out slot [ebp+0xC] and the position
// node [ebp+0x10] (a stack copy, advanced to the successor in place).  The
// tree object keeps the head sentinel pointer at +4 and the element count at
// +8; the head sentinel's +0/+4/+8 are leftmost/root/rightmost.  A node has
// left at +0, parent at +4, right at +8, the colour byte at +0x218
// (1 = black, 0 = red) and the nil flag at +0x219.
// ---------------------------------------------------------------------------
class MapNode218 {
public:
    MapNode218 *_Left0;                          // +0x00
    MapNode218 *_Parent4;                        // +0x04
    MapNode218 *_Right8;                         // +0x08
    char _ReservedC[0x218 - 0x0C];
    unsigned char _Color218;                     // +0x218 (1 = black, 0 = red)
    unsigned char _IsNil219;                     // +0x219
};
class TreeObject218 {
public:
    char _Reserved0[4];
    MapNode218 *_Head4;                          // +0x04
    std::uint32_t _Size8;                        // +0x08
};
extern const char g_invalidIteratorMessage[];    // 0x0099C78C
// Declared here instead of pulling in msg_misc8.h, whose include chain
// redefines classes already declared by the stl headers.
void throw_out_of_range(const void *what);       // 0x008B2C13
void tree_iterator_increment(MapNode218 **position);       // 0x0074E0A0
MapNode218 *tree_min_node(MapNode218 *node);               // 0x0074DEE0
MapNode218 *tree_max_node(MapNode218 *node);               // 0x0074DEC0
void tree_rotate_left_74DE00(MapNode218 *node);            // 0x0074DE00
void tree_rotate_right_74DE60(MapNode218 *node);           // 0x0074DE60
void tree_erase(TreeObject218 *tree, MapNode218 **out,
                MapNode218 *position);
// ---------------------------------------------------------------------------
// The same _Tree::erase algorithm instantiated for three more node types:
// 00889170 (colour +0x38, nil +0x39), 0088C330 (colour +0x18, nil +0x19)
// and 00891620 (colour +0x14, nil +0x15).  Each lift was read separately and
// a normalised diff confirmed they differ only in these offsets and in the
// helper targets below.  The tree objects keep the head sentinel pointer at
// +4 and the element count at +8; the head's +0/+4/+8 are
// leftmost/root/rightmost.
// ---------------------------------------------------------------------------
class MapNode39E {
public:
    MapNode39E *_Left0;                          // +0x00
    MapNode39E *_Parent4;                        // +0x04
    MapNode39E *_Right8;                         // +0x08
    char _ReservedC[0x38 - 0x0C];
    unsigned char _Color38;                      // +0x38 (1 = black, 0 = red)
    unsigned char _IsNil39;                      // +0x39
};
class TreeObject39E {
public:
    char _Reserved0[4];
    MapNode39E *_Head4;                          // +0x04
    std::uint32_t _Size8;                        // +0x08
};
class MapNode19E {
public:
    MapNode19E *_Left0;                          // +0x00
    MapNode19E *_Parent4;                        // +0x04
    MapNode19E *_Right8;                         // +0x08
    char _ReservedC[0x18 - 0x0C];
    unsigned char _Color18;                      // +0x18 (1 = black, 0 = red)
    unsigned char _IsNil19;                      // +0x19
};
class TreeObject19E {
public:
    char _Reserved0[4];
    MapNode19E *_Head4;                          // +0x04
    std::uint32_t _Size8;                        // +0x08
};
class MapNode15E {
public:
    MapNode15E *_Left0;                          // +0x00
    MapNode15E *_Parent4;                        // +0x04
    MapNode15E *_Right8;                         // +0x08
    char _ReservedC[0x14 - 0x0C];
    unsigned char _Color14;                      // +0x14 (1 = black, 0 = red)
    unsigned char _IsNil15;                      // +0x15
};
class TreeObject15E {
public:
    char _Reserved0[4];
    MapNode15E *_Head4;                          // +0x04
    std::uint32_t _Size8;                        // +0x08
};
void tree_increment_39(MapNode39E **position);         // 0x00889500
MapNode39E *tree_max_39(MapNode39E *node);             // 0x008894E0
void tree_rotate_left_39(MapNode39E *node);            // 0x00889420
void tree_rotate_right_39(MapNode39E *node);           // 0x00889480
void tree_increment_19(MapNode19E **position);         // 0x0088F2A0
MapNode19E *tree_max_19(MapNode19E *node);             // 0x0088F720
void tree_rotate_left_19(MapNode19E *node);            // 0x0088F660
void tree_rotate_right_19(MapNode19E *node);           // 0x0088F6C0
void tree_increment_15(MapNode15E **position);         // 0x00485CC0
MapNode15E *tree_max_15(MapNode15E *node);             // 0x00485D70
void tree_rotate_left_15(MapNode15E *node);            // 0x00485D10
void tree_rotate_right_15(MapNode15E *node);           // 0x00891890
void tree_erase_39(TreeObject39E *tree, MapNode39E **out,
                   MapNode39E *position);
void tree_erase_19(TreeObject19E *tree, MapNode19E **out,
                   MapNode19E *position);
void tree_erase_15(TreeObject15E *tree, MapNode15E **out,
                   MapNode15E *position);
// The rotations used by 0084B9E0 on the string-valued nodes.
void tree_rotate_left_84AA00(TreeNode *node);     // 0x0084AA00
void tree_rotate_right_84AA60(TreeNode *node);   // 0x0084AA60
// ---------------------------------------------------------------------------
// 007F91A0 - popup title software-texture record update (partition name
// msg_popup_title_swtex_back).  The object reaches a sub-object at +0x148 and
// a texture owner at +0x168; the sub-object's +0x58 is a dispatch object
// (vtable slot +0x14 called with a magic and a flag), and its +0x08 points to
// an owner whose +0x70 is the record sub-object (vtable slot +0x24 returns the
// index, records at +0x1C, 0x14 bytes each: one dword then four floats).
// ---------------------------------------------------------------------------
struct RecordDispatchVtbl {
    void *_Reserved0[5];                                        // slots 0..4
    void (*_Slot14)(void *self, std::uint32_t magic,
                    std::uint32_t flag);                        // +0x14
};
class RecordDispatch {
public:
    RecordDispatchVtbl *_Vtbl0;                                 // +0x00
};
class RecordOwner {
public:
    char _Reserved0[0x70];
    RecordSub *_Sub70;                                          // +0x70
};
class Sub148Object {
public:
    char _Reserved0[8];
    RecordOwner *_Ptr8;                                         // +0x08
    char _ReservedC[0x58 - 0x0C];
    RecordDispatch _Dispatch58;                                 // +0x58
};
class TextureOwner {
public:
    char _Reserved0[0x40];
    std::uint32_t _Ptr40;                                       // +0x40
};
class MsgRecordState {
public:
    char _Reserved0[0x148];
    Sub148Object *_Sub148;                                      // +0x148
    char _Reserved14C[0x168 - 0x14C];
    TextureOwner *_Obj168;                                      // +0x168
};
extern const char g_recordFormatMsg[];           // 0x009F644C
void popup_title_texture_record_update(MsgRecordState *self);
    }
}
#pragma pack(pop)
