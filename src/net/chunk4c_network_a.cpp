// chunk4c_network_a - mid-entry continuations (shared frames).
// Both functions are entered inside a caller frame: they read stack slots the
// caller wrote and, in 008ABF40's case, pop registers it never pushed. They
// are therefore modelled as @fragment: the frame is an explicit parameter
// instead of a fabricated standalone signature.
#include "mkdx/net/chunk4c_network.h"
namespace mkdx {
    namespace net {
// ---------------------------------------------------------------------------
// @lift 00715B64
// @this edi
// @class clNBGPSyncFlags
// @branches 10
// @indirect 2
// @extra 0x354
// @fragment shared tail of clNBGPSyncFlags::vtable_init (0x00715B10)
// ---------------------------------------------------------------------------
// The caller (0x00715B10) installed the SEH frame and left in EBP:
//   ebp-0x0E wait flag, ebp-0x0D send flag, ebp-0x0C SEH link.
// EDI holds the clNBGPSyncFlags object, ECX a context whose +4 points at an
// object owning the mutex at +0x10.
void clNBGPSyncFlags_sync_tail(clNBGPSyncFlags *self, SyncContext *ctx,
                               SyncTailFrame *frame)
{
    self->flags_340 &= ~1u;                 // 00715B64: and [edi+0x340], ~1
    frame->waitFlag_12 = 1;                 // 00715B6B: [ebp-0xe] = 1
    if (self->enabled_33E == 0) {           // 00715B6F: cmp [edi+0x33e], 0
        void *mutex = *(void **)(*(uint32_t *)((uint8_t *)ctx + 4) + 0x10);
        g_waitForSingleObject(mutex, 0xFFFFFFFFu); // 00715B81: [0x9431c0]
        uint32_t sync = g_syncObject;       // 00715B87: [0xec3750]
        frame->sendFlag_13 = 1;             // 00715B8D: [ebp-0xd] = 1
        uint32_t off = 0x124;
        for (uint32_t i = 0; off < 0x134; ++i, off += 4) {
            // 00715BA0: cmp byte ptr [edi + ecx + 0x354], 0
            if (self->slots_354[i] == 0)
                continue;
            uint32_t slot = *(uint32_t *)(sync + 4);   // 00715BAA
            slot = *(uint32_t *)(off + slot);          // 00715BAD
            if (g_slotOwnerIndex == i)                // 00715BB0: cmp [0xa7af18], ecx
                slot = (uint32_t)(uintptr_t)&self->flags_340; // 00715BB8: lea edx, [edi+0x340]
            if (slot != 0 && (*(uint8_t *)slot & 1) != 0) // 00715BBE/BC2
                frame->sendFlag_13 = 0;               // 00715BD4: [ebp-0xd] = 0
        }
        self->enabled_33E = frame->sendFlag_13;        // 00715BD8/DBD
        g_releaseMutex(mutex);                        // 00715BE5: [0x943180]
    }
    if (frame->waitFlag_12 != 0) {                     // 00715BEB
        uint32_t net = g_netObject;                   // 00715BF1: [0xec373c]
        for (uint32_t i = 0; i < 4; ++i) {             // 00715C16 loop
            if (self->slots_354[i] == 0 || g_slotOwnerIndex == i)
                continue;
            net_frame_size_check(net, i, &frame->result_00); // 00715C2E: call 0x6f8210
        }
    }
    __writefsdword(0, frame->sehLink_14);              // 00715C3C: restore fs:[0]
}
// ---------------------------------------------------------------------------
// @lift 008ABF40
// @this edi
// @class NetworkBuildRecord
// @branches 9
// @indirect 2
// @fragment loop body of the network table builder; entered with
//   EAX = entry cursor, ECX = entry index, ESI = table byte offset,
//   EDX/EBX = 0, and the caller frame at EBP.
// ---------------------------------------------------------------------------
// The body fills three parallel tables from 0x10-byte response entries, then
// builds two presence masks from the record's table counts and finally copies
// words out of the global table into 0xEC699A. When the record counter runs
// past g_recordCount it tail-enters 0x008ABA00 with the same frame; otherwise
// it sets the event and releases the mutex.
void network_build_records_tail(NetworkBuildRecord *rec, BuildLoopFrame *frame,
                                uint32_t index, uint32_t entryOffset,
                                uint32_t *entry)
{
    for (;;) {
        uint32_t count = rec->entryCount_69;           // 008ABF40
        frame->scratch_00 = count;
        // The bound comes from a table unless the count fits in 4.
        const uint32_t *bound = &g_entryLimit;
        if (count <= 4)
            bound = &frame->scratch_00;
        if (index >= *bound)                          // 008ABF56: jae
            break;
        if (entry[0] == 0 && entry[1] == 0) {          // 008ABF58/5D: cmp word [eax]/[eax-2], bx
            uint32_t table = g_wordTableB;             // 008ABF63: [0xec28b0]
            uint32_t at = frame->base2_20 + index;
            uint16_t value = *(uint16_t *)(table + at * 2);
            entry[0] = value;                          // 008ABF74
            *(uint16_t *)(table + at * 2) = 0;         // 008ABF79
        }
        // 008ABF7C: word pairs into the per-record table
        uint32_t tableA = g_recordTableA;              // 008ABF80: [0xec28a8]
        *(uint16_t *)(tableA + index * 8 + entryOffset + 0x2CC) = (uint16_t)entry[-1];
        *(uint16_t *)(tableA + index * 8 + entryOffset + 0x2CE) = (uint16_t)entry[0];
        tableA = g_recordTableA;                      // 008ABFA5
        uint32_t flag = (entry[2] == 4) ? 1u : 0u;     // 008ABFAD/B4: sete dl
        ++index;                                      // 008ABFB7
        entry += 4;                                   // 008ABFB8: add eax, 0x10
        *(uint32_t *)(tableA + (index - 1) * 8 + entryOffset + 0x2D0) = flag;
    }

    uint32_t table = g_wordTableB;                     // 008ABFC9
    rec->field_270 = 0;                                // 008ABFD1..E3
    rec->field_274 = 0;
    rec->field_278 = 0;
    rec->field_27C = 0;
    rec->field_280 = 0;
    rec->field_284 = 0;
    rec->field_288 = 0;
    rec->field_28C = 0;                                // 008ABFFB
    // First presence mask: one bit per non-zero byte of the table.
    for (uint32_t i = 0;; ++i) {                       // 008AC004 loop
        frame->scratch_00 = rec->tableCount_72;
        const uint32_t *bound = &g_tableLimit;         // 008AC00E: 0x948674
        if (rec->tableCount_72 <= 0x28)
            bound = &frame->scratch_00;
        if (i >= *bound)                               // 008AC01A: jae
            break;
        uint32_t base = frame->base_0C + table;
        if (*(uint8_t *)(base + i + 0x10) == 0)         // 008AC021: cmp byte [eax+edx+0x10], bl
            continue;
        uint32_t bit = i & 7;                          // 008AC027/29
        bit = 1u << (7 - bit);                         // 008AC031/35: shl bl, cl
        table = g_wordTableB;                         // 008AC037
        ((uint8_t *)&rec->field_270)[i >> 3] |= (uint8_t)bit; // 008AC042: or [edi+eax+0x270], bl
    }
    rec->field_28E = 0;                                // 008AC050..62 (second mask)
    rec->field_292 = 0;
    rec->field_296 = 0;
    rec->field_29A = 0;
    // Word copy out of the global table.
    for (uint32_t i = 0;; ++i) {                       // 008AC070 loop
        frame->scratch_00 = rec->wordCount_73;
        const uint32_t *bound = &g_wordLimit;          // 008AC07A: 0x948678
        if (rec->wordCount_73 <= 8)
            bound = &frame->scratch_00;
        if (i >= *bound)                               // 008AC086: jae
            break;
        uint32_t at = frame->base2_20 + i;
        uint16_t value = *(uint16_t *)(table + at * 2 + 0x30); // 008AC090
        uint32_t dst = frame->base_0C + i;
        ((uint16_t *)&g_destinationWords)[dst] = value;        // 008AC097: [ebx*2 + 0xec699a]
    }

    // Advance to the next record; 0x638 stride on the record, 0x2EC on the
    // per-record table byte offset.
    frame->delta2_14 += 0xC7;                          // 008AC0A7
    frame->delta_10 += 0x176;                          // 008AC0AE
    frame->base_0C += 0x48;                            // 008AC0B5
    frame->base2_20 += 0x24;                           // 008AC0B9
    frame->base3_1C += 0x31C;                         // 008AC0BD: [ebp-8]
    uint32_t next = frame->recordIndex_04 + 1;         // 008AC0C4
    entryOffset += 0x2EC;                             // 008AC0C5
    rec = (NetworkBuildRecord *)((uint8_t *)rec + 0x638); // 008AC0CB
    frame->recordIndex_04 = next;
    if (next <= (uint32_t)g_recordCount) {             // 008AC0DA: jle 0x8aba00
        network__member_008ABA00();                   // shared-frame continuation
        return;
    }
    g_setEvent(*(void **)&g_eventHandle);              // 008AC0E7: [0x943140]
    g_releaseMutex(*(void **)&g_mutexHandle);          // 008AC0F4: [0x943180]
}
    }
}
