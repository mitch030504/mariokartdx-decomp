#pragma once
// ---------------------------------------------------------------------------
// msg_batch33.h - msg shapes of the cont-msg13 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// The structures are declared packed so the declared layout matches the
// `// +0xNN` offsets.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#include "msg_batch28.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 00867E90 - map lookup/insert (ret 4: one map argument on the stack; the key
// C string arrives in ecx, so there is no this object).
//   - a Dinkum stack string (capacity 0xF) is assigned the key;
//   - 0x008683D0(string) returns a node iterator, compared with the end
//     sentinel [arg+0x1C]; the node's embedded string at +0xC is compared
//     with the stack text (memcmp of the shorter length, then size), and the
//     selected iterator is the node unless the comparison says "less";
//   - when the selected node is not the end sentinel, 0x00868140 is called on
//     node+0x28 with a local pair; a zero first word marks the insert case;
//   - 0x007729D0 releases the pair when the selected node path was taken;
//   - the insert case calls 0x00868200(arg, pair, text) and then
//     0x00772360(pair, saved, &saved, arg) and returns true, else false;
//   - a heap text (capacity >= 0x10) is released through 0x00EAF02C and
//     0x00943480.
// SEH and cookie are scaffolding.  Helper argument roles are LIKELY.
// ---------------------------------------------------------------------------
class MapArg {
public:
    char _Reserved0[0x1C];
    std::uint32_t *_End1C;                                     // +0x1C
};
void std_string_assign(void *self, const char *text,
                       std::uint32_t length);                   // 0x00404BA0
void *crt_helper_008683D0(void *text);                          // 0x008683D0
// a in ecx, b in edx, n on the stack (register roles LIKELY).
int memcmp_429D30(const void *a, const void *b, std::uint32_t n); // 0x00429D30
void *alias_of_refcount_release_shared_00868140(void *self,
                                                void *dest);   // 0x00868140
void refpair_release(void *pair);                               // 0x007729D0
void bad_alloc__member_00868200(MapArg *arg, void *pair,
                                void *text);                   // 0x00868200
void std_map_helper_00772360(std::uint32_t first, std::uint32_t second,
                             std::uint32_t *ediArg, MapArg *esiArg); // 0x00772360
void __security_check_cookie();                                // 0x008C68A1
bool std_map_insert_lookup_867E90(const char *key, MapArg *arg);
    }
}
#pragma pack(pop)
