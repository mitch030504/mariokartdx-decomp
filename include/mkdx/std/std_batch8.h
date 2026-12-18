#pragma once
// ---------------------------------------------------------------------------
// std_batch8.h - std shapes of the cont-msg6 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// The structures are declared packed so the declared layout matches the
// `// +0xNN` offsets.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "msg_misc8.h"
#include "stl_batch2.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 008683D0: lower_bound walk over the map tree.  The map object points at the
// head sentinel; the node layout is (_Left, _Parent, _Right, key string at
// +0x0C, nil flag at +0x31).
// ---------------------------------------------------------------------------
class MapNodeLB {
public:
    MapNodeLB *_Left0;                             // +0x00
    MapNodeLB *_Parent4;                           // +0x04
    MapNodeLB *_Right8;                            // +0x08
    KeyString _Key;                                // +0x0C (size +0x1C, capacity +0x20)
    char _Reserved24[0x31 - 0x24];
    unsigned char _IsNil31;                        // +0x31
};
class MapObject {
public:
    char _Reserved0[4];
    MapNodeLB *_Head4;                             // +0x04
};
// ---------------------------------------------------------------------------
// 00868E10: guarded operation.  A lock word at +0x08, a state byte at +0x0C
// and a virtual interface (slot 1 returns a byte, slot 3 takes three words).
// ---------------------------------------------------------------------------
class GuardedObject {
public:
    virtual void _Slot0();
    virtual unsigned char _Slot1();
    virtual void _Slot2();
    virtual unsigned char _Slot3(std::uint32_t a, std::uint32_t b, std::uint32_t c);
    char _Reserved4[4];
    void *_Field8;                                 // +0x08
    unsigned char _ByteC;                          // +0x0C
};
// ---------------------------------------------------------------------------
// 006979B0: range erase over the global map tree.  Node layout here has the
// nil flag at +0x15 (a different instantiation from MapNodeLB).
// ---------------------------------------------------------------------------
class MapNode15 {
public:
    MapNode15 *_Left0;                             // +0x00
    MapNode15 *_Parent4;                           // +0x04
    MapNode15 *_Right8;                            // +0x08
    char _ReservedC[0x15 - 0x0C];
    unsigned char _IsNil15;                        // +0x15
};
class Iterator1 {
public:
    void *_Node;                                   // +0x00
};
// 005E6D90: node shape used by the list-like helper (LIKELY a list node:
// links at +0/+4, a link field at +0x10 and a size at +0x14).
class ListInsertNode {
public:
    ListInsertNode *_Next0;                              // +0x00
    ListInsertNode *_Prev4;                              // +0x04
    char _Reserved8[0x10 - 0x08];
    ListInsertNode *_Field10;                            // +0x10
    std::uint32_t _Size14;                         // +0x14
};
// ---------------------------------------------------------------------------
// Callees.
// ---------------------------------------------------------------------------
int memcmp_429D30(const void *left, const void *right, std::size_t count); // 0x00429D30
void std_map_reset_00697820();                     // 0x00697820
void tree_erase_node_00697A50(void *where, void *node); // 0x00697A50
extern void (*g_lock9431C0)(void *lock, std::uint32_t arg);  // 0x009431C0
extern void (*g_unlock943180)(void *lock);                   // 0x00943180
extern void *g_objectEC2A50;                       // 0x00EC2A50
extern const char g_str99C778[];                   // 0x0099C778
void helper_5E7690(void *list, std::uint32_t *out); // 0x005E7690
std::uint32_t std_list_length_error_005E7450(std::uint32_t count, void *list); // 0x005E7450
std::uint32_t helper_89CFA0(void *object, void *arg, void *position); // 0x0089CFA0
std::uint32_t bad_alloc__vtable_init_0084D1B0(ListInsertNode *a, std::uint32_t b, void *c); // 0x0084D1B0 (name is the partition's)
void length_error_throw(const void *what);         // 0x008B2BC6
// ---------------------------------------------------------------------------
// Functions.
// ---------------------------------------------------------------------------
MapNodeLB *lower_bound_8683D0(MapObject *self, const KeyString *key);
unsigned char guarded_operation(GuardedObject *self, std::uint32_t arg1,
                                std::uint32_t arg2, std::uint32_t arg3);
void map_erase_range(void *owner, MapNode15 *first, MapNode15 *last,
                     Iterator1 *out);
void list_insert_range(void *list, void *position, std::uint32_t count,
                       std::uint32_t limit);
    }
}
#pragma pack(pop)
