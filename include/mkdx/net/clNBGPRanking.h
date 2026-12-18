#pragma once
// clNBGPRanking - NBGP ranking record (3 of 5 functions reconstructed;
// 0x006FAD90 and the 300-line 0x00717650 are deferred). 0x1F8-byte payload at
// +0xC, state field_04 must be 0x12.
#include "mkdx/net/net_globals.h"
namespace mkdx {
    namespace net {
class clNBGPRanking {
public:
    int ImportPayload(const void *src, int available);  // 0x006F8C10
    int ExportPayload(void *dst, int available);        // 0x006F8C50
    int PayloadSize();                                 // 0x006F8C90

    uint32_t field_04;      // +0x4  state; must be 0x12 for a transfer
    uint8_t payload[0x1F8]; // +0xC  0x1F8-byte payload
};
class clNBGPRankingSubmit {
public:
    void SubmitRecord(uint32_t arg1, uint32_t arg2, uint32_t data);  // 0x006FB130 ret 0xC
    void Update(uint32_t holder);                                   // 0x00717650 ret 4

    uint32_t field_10;   // +0x10  mutex handle
    uint32_t field_134;  // +0x134 list node
    uint32_t field_138;  // +0x138 element count
    uint32_t field_17C;  // +0x17C walk state: 0 idle, 0x1E7 active, 0x208 batch full, 0x211 exhausted, -1 aborted
    uint32_t field_180;  // +0x180 request flag: nonzero starts a walk with that value
    uint32_t field_184;  // +0x184 saved request flag (the frame flag byte is [> 1])
    uint32_t field_188;  // +0x188 walk index 0, bound 0xB
    uint32_t field_18C;  // +0x18C walk index 1, bound 6
    uint32_t field_190;  // +0x190 walk index 2, bound 0x14
    uint32_t field_194;  // +0x194 walk index 3, bound 4
    uint32_t field_198;  // +0x198 walk index 4, bound 0x14
    uint32_t field_19C;  // +0x19C frames queued since the walk started, limit 0x1E
};
// 0x006F83F0: parse a GN frame into a 0x208-byte record (parent batch).
void gn_frame_parser_006F83F0(uint32_t data);
// 0x006FB840: fills a record from the list node.
uint32_t list_fill_006FB840(void *node, uint32_t count, void *record);
// 0x008B2BC6: throws std::length_error.
void length_error_throw_008B2BC6(const char *what);
// 0x00717650 list header: sentinel pointer and element count. The nodes are
// freed through g_free and every free decrements g_liveBlockCount.
struct GnListNode {
    GnListNode *next;      // +0x0
    GnListNode *prev;      // +0x4
    uint8_t flag_08;       // +0x8  nonzero raises clNBGPRankingSubmit::field_180
    uint8_t pad_09[3];
    uint32_t word_0C;      // +0xC  passed to 0x0074BB70
    uint32_t word_10;      // +0x10 passed to 0x0074BB70
    uint32_t word_14;      // +0x14 passed to 0x0074BB70
    uint32_t word_18;      // +0x18 passed to 0x0074BB70
    uint32_t word_1C;      // +0x1C passed to 0x0074BB70 in EDI
    uint8_t payload_20[1];  // +0x20 block passed to 0x0074BB70; extent not established
};
struct GnListSlot {
    GnListNode *sentinel;  // +0x0
    uint32_t count;        // +0x4
};
// 0x006FB220: prepares the list slot (the sentinel pointer is live afterwards;
// the callee is outside this batch, symbol-map name bad_alloc__vtable_init).
void bad_alloc__vtable_init_006FB220(GnListSlot *slot);
    }
}
