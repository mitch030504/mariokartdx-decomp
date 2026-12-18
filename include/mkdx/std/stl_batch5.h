#pragma once
// ---------------------------------------------------------------------------
// stl_batch5.h - stl shapes of the cont-msg8 continuation (B04-std).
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
// 007DC510: the dispatch function reaches an owner through +0xD0 of its
// object, a context pointer at owner+0x08, a registration table at
// context+0xD4, and an interface sub-object at owner+0x58 whose first word is
// a vtable pointer.  The vtable slot used is +0x14 (slot 5).
// ---------------------------------------------------------------------------
class HandlerTarget;
// ---------------------------------------------------------------------------
// 0088CD90: list node assignment/insert with a refcounted value pair
// (partition name stl_list_insert_0088CD90).  The list head sits at list+0x04
// (first node at head+0x04), the list size counter at list+0x08.  A node keeps
// a value pointer at +0x08, a count pointer at +0x0C and a dword at +0x10, and
// is linked by next at +0x00 / prev at +0x04.  The count object has the
// reference count at +0x00 and a second dword at +0x04; the value object has
// a vtable pointer at +0x00, a byte at +0x28 and a pointer at +0x2C.
// ---------------------------------------------------------------------------
class ListObject;
struct HandlerVtbl {
    void *_Reserved0[5];                          // slots 0..4
    void (*_Slot14)(HandlerTarget *self, std::uint32_t value,
                    std::uint32_t flag);          // +0x14
};
class HandlerTarget {
public:
    HandlerVtbl *_Vtbl0;                          // +0x00
};
// Opaque map object at registrationTable+0x20: the lift only hands its
// address to 0x891070 together with a key address.
class HandlerMap {
public:
    char _Reserved0[1];
};
class RegistrationTable {
public:
    char _Reserved0[0x20];
    HandlerMap _Map20;                            // +0x20
};
class RegisterContext {
public:
    char _Reserved0[0xD4];
    RegistrationTable *_TableD4;                  // +0xD4
};
class DispatchOwner {
public:
    char _Reserved0[8];
    RegisterContext *_Context8;                   // +0x08
    char _ReservedC[0x58 - 0x0C];
    HandlerTarget _Target58;                      // +0x58
};
class TableDispatch {
public:
    char _Reserved0[0xD0];
    DispatchOwner *_OwnerD0;                      // +0xD0
};
// ---------------------------------------------------------------------------
// 008896E0: map/set tree insert (partition name stl_map_insert_node_008896E0).
// The tree head sentinel is at map+0x04, the nil marker is the byte at
// node+0x39, and the key dword compared is at +0x0C on both key and node.
// The result pair is written through esi (node at +0, inserted flag at +4).
// ---------------------------------------------------------------------------
class MapNode39 {
public:
    MapNode39 *_Left0;                            // +0x00
    MapNode39 *_Parent4;                          // +0x04
    MapNode39 *_Right8;                           // +0x08
    std::uint32_t _KeyC;                          // +0x0C
    char _Reserved10[0x39 - 0x10];
    unsigned char _IsNil39;                       // +0x39
};
class MapObject39 {
public:
    char _Reserved0[4];
    MapNode39 *_Head4;                            // +0x04
};
class Key39 {
public:
    char _Reserved0[0xC];
    std::uint32_t _ValueC;                        // +0x0C
};
class InsertResult39 {
public:
    MapNode39 *_Node0;                            // +0x00
    unsigned char _Flag4;                         // +0x04
};
struct ReleaseVtbl {
    void (*_Slot0)(void *self, std::uint32_t flag); // +0x00
};
class RefObject {
public:
    ReleaseVtbl *_Vtbl0;                          // +0x00
};
class ExpObj {
public:
    char _Reserved0[4];
    std::uint32_t _Value4;                        // +0x04
};
class ValueObj : public RefObject {
public:
    char _Reserved4[0x28 - 0x04];
    unsigned char _Byte28;                        // +0x28
    ExpObj *_Ptr2C;                               // +0x2C
};
class RefCount {
public:
    std::uint32_t _Count0;                        // +0x00
    std::uint32_t _Field4;                        // +0x04
};
class RefNode {
public:
    RefNode *_Next0;                              // +0x00
    RefNode *_Prev4;                              // +0x04
    RefObject *_Object8;                          // +0x08
    RefCount *_CountC;                            // +0x0C
    std::uint32_t _Field10;                       // +0x10
};
class ListHead {
public:
    char _Reserved0[4];
    RefNode *_Next4;                              // +0x04
};
class ListObject {
public:
    char _Reserved0[4];
    ListHead *_Head4;                             // +0x04
    std::uint32_t _Size8;                         // +0x08
};
class Pair8 {
public:
    std::uint32_t _Word0;                         // +0x00
    std::uint32_t _Word4;                         // +0x04
};
// ---------------------------------------------------------------------------
// 0088CEF0: the same counted list insert as 0088CD90 on a second list object:
// head at +0x10, size at +0x14, and a value type whose +0x34 pointer is used
// unconditionally (no +0x28 gate).  The allocation helper is 0x88D430 and the
// max size is 0xFFFFFFE.
// ---------------------------------------------------------------------------
class ListObject2 {
public:
    char _Reserved0[0x10];
    ListHead *_Head10;                            // +0x10
    std::uint32_t _Size14;                        // +0x14
};
class ValueObj2 : public RefObject {
public:
    char _Reserved4[0x34 - 0x04];
    ExpObj *_Ptr34;                               // +0x34
};
// ---------------------------------------------------------------------------
// Callees.
// ---------------------------------------------------------------------------
// 0x00891070 - map lookup/insert; the lift passes the map in eax and the key
// address in edx and uses the returned pointer as the value slot.
void **std_map_get_or_insert(HandlerMap *map, const std::uint32_t *key);
// 0x008897B0 - tree insert core (partition name msg_map_set_t_too_long).
// position arrives in eax; the stack arguments are the key slot address, a
// flag and the key pointer (4-argument form) or just the key slot address and
// the flag (3-argument form).  Returns a node-pointer slot.
MapNode39 **tree_insert(MapNode39 *position, Key39 **keySlot,
                        std::uint32_t flag, Key39 *key);
MapNode39 **tree_insert(MapNode39 *position, Key39 **keySlot,
                        std::uint32_t flag);
// 0x00889920 - tree iterator decrement; the argument is the position slot.
void stl_tree_iterator_decrement(MapNode39 **positionRef);
// 0x0088D330 - partition name bad_alloc__vtable_init_0088D330; the role is not
// established.  thisWord arrives in ecx, the head and first node on the stack,
// the 8-byte output buffer in esi; returns the new node.
RefNode *helper_88D330(std::uint32_t thisWord, ListHead *head, RefNode *first,
                       Pair8 *out);
// 0x0088D430 - same calling shape as 0x88D330 for the second list object.
RefNode *helper_88D430(std::uint32_t thisWord, ListHead *head, RefNode *first,
                       Pair8 *out);
// 0x008B2BC6 - length error throw (also declared under other names elsewhere).
void length_error_throw(const void *what);
// ---------------------------------------------------------------------------
// Globals.  The lift only stores their addresses into map slots; their role
// is not established beyond that.
// ---------------------------------------------------------------------------
extern void *g_registrationA_9BA8E4;              // 0x009BA8E4
extern void *g_registrationB_A062E4;              // 0x00A062E4
extern const char g_listTooLongMessage[];          // 0x0099C778
// ---------------------------------------------------------------------------
// Functions.
// ---------------------------------------------------------------------------
void table_dispatch(TableDispatch *self);
InsertResult39 *map_insert_node(MapObject39 *map, Key39 *key,
                                InsertResult39 *out);
void list_insert(ListObject *list, ValueObj *value, RefCount *count);
void list_insert2(ListObject2 *list, ValueObj2 *value, RefCount *count);
    }
}
#pragma pack(pop)
