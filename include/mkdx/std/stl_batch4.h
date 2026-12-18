#pragma once
// ---------------------------------------------------------------------------
// stl_batch4.h - stl shapes of the cont-msg7 continuation (B04-std).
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
// 00865BE0: 24-byte-element vector (begin at +0, end at +4); the lift divides
// the byte size by 0x18 with a magic multiply.
// ---------------------------------------------------------------------------
class Vector24 {
public:
    char *_Begin0;                                // +0x00
    char *_End4;                                  // +0x04
};
// ---------------------------------------------------------------------------
// 00866460: 0x58-byte-element vector (begin +0, end +4, capacity +8) reserve,
// this moved from ecx to esi.  The count is checked against the max
// 0x2E8BA2E (length error through 0x8B2BC6 with 0x99C72C), the size comes from
// the magic division by 0x58, and only when the size is smaller does it
// allocate (0x7125A0), copy (0x866BC0 with the old begin in edx), release the
// old block (live-block count 0xEAF02C and the delete pointer 0x943480) and
// install the new begin/end/capacity.
// ---------------------------------------------------------------------------
class Vector58 {
public:
    char *_Begin0;                                // +0x00
    char *_End4;                                  // +0x04
    char *_Cap8;                                  // +0x08
};
// ---------------------------------------------------------------------------
// 0088F880: map insert position (LIKELY _Tree::_Insert lower half).  The map
// is [ebp+8] (head sentinel at +4), the heap key [ebp+0xC], and the result
// pair is written through edi (node at +0, success flag at +4; ret 8 so edi is
// a register argument).  The walk goes left while the key is smaller and right
// otherwise, comparing the signed dwords at key+0xC and node+0xC; nil is the
// byte at node+0x19.  A leftmost position inserts with flag 1; otherwise
// 0x88FAB0 is consulted and a position whose key is still smaller inserts
// with the saved flag.  When the existing key wins it is destroyed
// (0x8869C0 on +0x10, live-block count 0xEAF02C, delete pointer 0x943480) and
// the iterator reports the old node with flag 0.  Insertion calls 0x88F940
// (&map, flag, key; ecx = map, eax = position) and reports *its first word*
// with flag 1.
// ---------------------------------------------------------------------------
class MapNode19 {
public:
    MapNode19 *_Left0;                            // +0x00
    MapNode19 *_Parent4;                          // +0x04
    MapNode19 *_Right8;                           // +0x08
    std::uint32_t _KeyC;                          // +0x0C
    char _Reserved10[0x18 - 0x10];                 // the value sub-object
    unsigned char _Color18;                       // +0x18 (0 = red, 1 = black)
    unsigned char _IsNil19;                       // +0x19
};
class MapObject19 {
public:
    char _Reserved0[4];
    MapNode19 *_Head4;                            // +0x04
    std::uint32_t _Size8;                         // +0x08
};
class Key19 {
public:
    char _Reserved0[0xC];
    std::uint32_t _ValueC;                        // +0x0C
    char _Field10[1];                             // +0x10
};
class InsertResult {
public:
    MapNode19 *_Node0;                            // +0x00
    unsigned char _Flag4;                         // +0x04
};
// ---------------------------------------------------------------------------
// Callees.
// ---------------------------------------------------------------------------
void *helper_866A10(void *end, std::uint32_t count); // 0x00866A10 (ecx = end)
void helper_865EA0(void *self, std::uint32_t count);  // 0x00865EA0 (ecx = this)
void helper_866730(void *end, std::uint32_t count);   // 0x00866730 (eax = end)
void length_error_throw(const void *what);            // 0x008B2BC6
void *helper_7125A0();                                // 0x007125A0 (returns the new storage)
void helper_866BC0(void *end, std::uint32_t count);   // 0x00866BC0 (edx = old begin)
extern const char g_vectorTooLongMessage[];          // 0x0099C72C
void *helper_88F940(void *mapRef, std::uint32_t flag, void *key); // 0x0088F940 (ecx = map, eax = position; returns a node-pointer slot)
void helper_88FAB0(void *positionRef);                // 0x0088FAB0
void helper_8869C0(void *keyField);                   // 0x008869C0
// ---------------------------------------------------------------------------
// Functions.
// ---------------------------------------------------------------------------
void vector24_resize(Vector24 *self, std::uint32_t count);
void vector58_reserve(Vector58 *self, std::uint32_t count);
InsertResult *map_insert(MapObject19 *map, Key19 *key, InsertResult *out);
    }
}
#pragma pack(pop)
