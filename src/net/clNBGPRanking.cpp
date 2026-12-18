// clNBGPRanking - ranking record + ranking-submit.
#include "mkdx/net/clNBGPRanking.h"
#include <string.h>
namespace mkdx {
    namespace net {
// @lift 006F8C10
// @this ecx
// @class clNBGPRanking
// @branches 2
// @indirect 0
// @extra 0xC (payload base is a lea)
//
// `ret 8` (object + two stack arguments).
//   if (available < 0x1F8) return available - 0x1F8;
//   if (field_04 != 0x12) return 0;
//   memcpy(payload, src, 0x1F8); return 0x1F8;
int clNBGPRanking::ImportPayload(const void *src, int available)
{
    if (available < 0x1F8)
        return available - 0x1F8;
    if (field_04 != 0x12)
        return 0;
    memcpy(payload, src, 0x1F8);
    return 0x1F8;
}
// @lift 006F8C50
// @this ecx
// @class clNBGPRanking
// @branches 2
// @indirect 0
// @extra 0xC (payload base is a lea)
//
// `ret 8`: same guard with the copy reversed.
int clNBGPRanking::ExportPayload(void *dst, int available)
{
    if (available < 0x1F8)
        return available - 0x1F8;
    if (field_04 != 0x12)
        return 0;
    memcpy(dst, payload, 0x1F8);
    return 0x1F8;
}
// @lift 006F8C90
// @class clNBGPRanking
// @branches 0
// @indirect 0
//
// Returns the payload size 0x1F8; ECX is unused.
int clNBGPRanking::PayloadSize()
{
    return 0x1F8;
}
namespace {

// GN frame built by the 0x00717650 walk. The queued message is a vtable word,
// a state word, a zero word and this 0x1F8-byte frame.
struct RankingFrame {
    uint8_t flag_00;        // +0x0   ([+0x184] > 1)
    uint8_t pad_01[3];
    uint32_t index_04;      // +0x4   walk index 0
    uint32_t index_08;      // +0x8   walk index 1
    uint32_t index_0C;      // +0xC   walk index 2
    uint32_t index_10;      // +0x10  walk index 3
    uint32_t index_14;      // +0x14  walk index 4
    uint8_t record[0x1E0];  // +0x18  copied lookup result
};

struct RankingMessage {
    void *vtable;           // +0x0  0x009ED6DC
    uint32_t state;         // +0x4  0x12 when queued
    uint32_t field_08;      // +0x8  zeroed
    RankingFrame frame;     // +0xC
};

}  // namespace
// 0x0074BB70: member of network (parent batch); role not recovered.
void network__member_0074BB70(void *block, uint32_t selector, uint32_t a, uint32_t b,
                              uint32_t c, uint32_t d);
// 0x0074BF10: ranking asset lookup (symbol-map name
// asset_recordranking_02d_01d_02d); the 0xA selector is passed in ECX, the
// five indices on the stack and the 0x1E0-byte result buffer last.
bool asset_recordranking_02d_01d_02d__0074BF10(uint32_t selector, uint32_t i0, uint32_t i1,
                                               uint32_t i2, uint32_t i3, uint32_t i4,
                                               void *record);
// 0x006F8210: queues a GN frame for a slot (parent batch).
void gn_frame_queue_006F8210(void *owner, uint32_t slot, void *frame);
// @lift 006FB130
// @this edi
// @class clNBGPRankingSubmit
// @branches 1
// @indirect 2
// @delegatedGlobals 0x00A57ABC (stack-cookie seed, compiler-generated)
//
// ret 0xC. Builds a 0x214-byte frame with vtable 0x009ED6DC, parses the third
// stack argument through 0x006F83F0, locks the mutex at +0x10, fills a record
// from the list node at +0x134 through 0x006FB840, then inserts the returned
// node into the list and bumps the count at +0x138. The count is bounded by
// 0x82081F (length_error otherwise) and the mutex is released at the end.
// The list linkage details are from the lift; the semantic role of the node
// fields is not established.
void clNBGPRankingSubmit::SubmitRecord(uint32_t arg1, uint32_t arg2, uint32_t data)
{
    (void)arg1;
    (void)arg2;
    uint32_t frame[0x86];
    frame[0] = 0x009ED6DC;
    uint8_t *record = reinterpret_cast<uint8_t *>(frame + 3);
    gn_frame_parser_006F83F0(data);
    g_waitForSingleObject(reinterpret_cast<void *>(field_10), 0xFFFFFFFF);
    uint32_t node = field_134;
    uint32_t count = *reinterpret_cast<uint32_t *>(node + 4);
    uint32_t result = list_fill_006FB840(reinterpret_cast<void *>(node), count, record);
    uint32_t next = field_138 + 1;
    if (next > 0x82081F)
        length_error_throw_008B2BC6(reinterpret_cast<const char *>(0x0099C778));
    field_138 = next;
    *reinterpret_cast<uint32_t *>(node + 4) = result;
    uint32_t link = *reinterpret_cast<uint32_t *>(result + 4);
    *reinterpret_cast<uint32_t *>(link) = result;
    g_releaseMutex(reinterpret_cast<void *>(field_10));
}
// @lift 00717650
// @this ebx
// @class clNBGPRankingSubmit
// @branches 26
// @indirect 6
// @delegatedGlobals 0x00A57ABC (stack-cookie seed), 0x00908D96 (SEH handler)
//
// ret 4. [ebp+8] is a holder whose +0x4 word is the walk object (ebx). The
// function first drains a heap list (each node freed through g_free), then runs
// a five-deep index walk 0xB x 6 x 0x14 x 4 x 0x14. At every index it asks
// 0x0074BF10 for a record and, when one is returned, packs the indices and the
// record into a 0x1F8-byte GN frame (message vtable 0x009ED6DC, state 0x12) and
// queues it once per slot 0..3 through 0x006F8210. The walk stops after 0x1E
// queued frames (state 0x208, the next call resumes the walk) or when the index
// space is exhausted (state 0x211). The state word at +0x17C selects the path:
// 0 or 0x1E7 start/continue, 0x208 resume after a full batch, anything else
// aborts with -1. What the indices and the request flag at +0x180 mean is not
// established.
void clNBGPRankingSubmit::Update(uint32_t holder)
{
    // The lift's [ebp+8] holder: its +0x4 word is the walk object (EBX).
    clNBGPRankingSubmit *self =
        *reinterpret_cast<clNBGPRankingSubmit **>(static_cast<uintptr_t>(holder) + 4);
    GnListSlot list;
    uint8_t record[0x1E0];

    memset(record, 0, sizeof(record));
    bad_alloc__vtable_init_006FB220(&list);

    // Destroys the list: reinitialises the sentinel, frees every node and then
    // the sentinel itself, one g_liveBlockCount decrement per free.
    auto destroyList = [&list]() {
        GnListNode *sentinel = list.sentinel;
        GnListNode *node = sentinel->next;
        sentinel->next = sentinel;
        sentinel->prev = sentinel;
        list.count = 0;
        while (node != sentinel) {
            GnListNode *next = node->next;
            g_liveBlockCount--;
            g_free(node);
            node = next;
        }
        g_liveBlockCount--;
        g_free(sentinel);
    };

    // Drain the pending list: each node is handed to 0x0074BB70 with its
    // fields at +0xC..+0x18 as arguments (+0x1C travels in EDI, not modelled),
    // then unlinked and freed. A set flag byte raises +0x180 once.
    if (list.count != 0) {
        do {
            GnListNode *node = list.sentinel->next;
            if (node->flag_08 != 0 && self->field_180 == 0)
                self->field_180 = 1;
            network__member_0074BB70(node->payload_20, 0xA, node->word_0C, node->word_10,
                                     node->word_14, node->word_18);
            GnListNode *next = node->next;
            node->prev->next = next;
            next->prev = node->prev;
            g_liveBlockCount--;
            g_free(node);
            list.count--;
        } while (list.count != 0);
    }

    uint32_t state = self->field_17C;
    if (state == 0 || state == 0x1E7) {
        if (self->field_180 == 0) {
            self->field_17C = 0x1E7;
            destroyList();
            return;
        }
        self->field_184 = self->field_180;
        self->field_180 = 0;
        self->field_19C = 0;
        self->field_188 = 0;
        self->field_18C = 0;
        self->field_190 = 0;
        self->field_194 = 0;
        self->field_198 = 0;
    } else if (state == 0x208) {
        self->field_198++;  // the last queued record must not be looked up again
    } else {
        self->field_17C = 0xFFFFFFFF;
        destroyList();
        return;
    }

    // Odometer over (i0, i1, i2, i3, i4), i4 fastest - the lift's four nested
    // loops with the increments at their tails.
    for (;;) {
        if (self->field_198 < 0x14) {
            if (asset_recordranking_02d_01d_02d__0074BF10(0xA, self->field_188, self->field_18C,
                                                          self->field_190, self->field_194, self->field_198,
                                                          record)) {
                RankingMessage message;
                memset(&message.frame, 0, sizeof(message.frame));
                message.frame.flag_00 = (self->field_184 > 1) ? 1 : 0;
                message.frame.index_04 = self->field_188;
                message.frame.index_08 = self->field_18C;
                message.frame.index_0C = self->field_190;
                message.frame.index_10 = self->field_194;
                message.frame.index_14 = self->field_198;
                memcpy(message.frame.record, record, sizeof(record));
                message.field_08 = 0;
                message.vtable = reinterpret_cast<void *>(0x009ED6DC);
                message.state = 0x12;
                for (uint32_t slot = 0; slot < 4; slot++) {
                    if (g_testModeNetwork != 0)
                        gn_frame_queue_006F8210(g_netSyncOwner, slot, &message);
                }
                self->field_19C++;
                if (self->field_19C >= 0x1E) {
                    self->field_19C = 0;
                    self->field_17C = 0x208;
                    destroyList();
                    return;
                }
            }
            self->field_198++;
            continue;
        }
        self->field_198 = 0;
        if (++self->field_194 < 4)
            continue;
        self->field_194 = 0;
        if (++self->field_190 < 0x14)
            continue;
        self->field_190 = 0;
        if (++self->field_18C < 6)
            continue;
        self->field_18C = 0;
        if (++self->field_188 < 0xB)
            continue;
        break;
    }
    self->field_17C = 0x211;
    destroyList();
}
    }
}
