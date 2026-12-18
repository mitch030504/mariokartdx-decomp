// chunk4d_network_j - 008ABA00 and 008ABDE6, two entries of the same
// record-table builder. 008ABDE6 is the loop at 0x8ABDE6 inside 008ABA00, so
// the loop is shared as a static helper and each entry keeps its own tail.
// The global tables are addressed literally (they belong to the parent batch's
// registry); every use carries its address in the comment.
#include "mkdx/net/chunk4d_network.h"
namespace mkdx {
    namespace net {
#define G_RECORD_BUFFER ((uint8_t *)(uintptr_t)0x00EC28A8)
#define G_WORD_TABLE_B  ((uint32_t)(uintptr_t)0x00EC28B0)
#define G_ENTRY_LIMIT   (*(uint32_t *)(uintptr_t)0x00948664)
#define G_TABLE_LIMIT   (*(uint32_t *)(uintptr_t)0x00948674)
#define G_WORD_LIMIT    (*(uint32_t *)(uintptr_t)0x00948678)
#define G_RECORD_COUNT  (*(uint32_t *)(uintptr_t)0x00EC248C)
// Packs one 0x8ABA00 header image at g_recordBuffer + offset.
// `bl` is the zero byte the original keeps in EBX.
static void pack_record_header(uint32_t offset, NetworkBuildRecord *rec, uint8_t bl)
{
    uint8_t *out = G_RECORD_BUFFER + offset;
    import_00943470((uint32_t)(uintptr_t)out, (uint32_t)(uintptr_t)rec + 3, 0x66); // 0x8ABA0E
    out[0x66] = bl;                              // 0x8ABA1A
    out[0x100] = rec->byte_00;                    // 0x8ABA26
    out[0x101] = rec->byte_01;                    // 0x8ABA37
    out[0x102] = rec->byte_02;                    // 0x8ABA48
    out[0x107] = 1;                              // 0x8ABA55
    out[0x108] = rec->byte_69;                    // 0x8ABA67
    out[0x109] = rec->byte_6A;                    // 0x8ABA77
    out[0x10A] = bl;                             // 0x8ABA84
    out[0x10B] = 2;                              // 0x8ABA91
    out[0x10C] = rec->byte_6B;                    // 0x8ABAA3
    out[0x10D] = bl;                             // 0x8ABAB0
    out[0x10E] = bl;                             // 0x8ABABC
    out[0x10F] = 3;                              // 0x8ABAC9
    out[0x110] = rec->byte_6C;                    // 0x8ABADA
    out[0x111] = rec->byte_79;                    // 0x8ABAEB
    out[0x112] = bl;                             // 0x8ABAF7
    out[0x113] = 4;                              // 0x8ABB04
    out[0x114] = rec->byte_6D;                    // 0x8ABB15
    out[0x115] = bl;                             // 0x8ABB22
    out[0x116] = bl;                             // 0x8ABB2F
    out[0x117] = rec->byte_6E != 0 ? 5 : 0;       // 0x8ABB43..49
    out[0x118] = bl;                             // 0x8ABB56
    out[0x119] = bl;                             // 0x8ABB62
    out[0x11A] = bl;                             // 0x8ABB6F
    out[0x11B] = 6;                              // 0x8ABB7C
    out[0x11C] = rec->byte_7A;                    // 0x8ABB8E
    out[0x11D] = rec->byte_7B;                    // 0x8ABB9E
    out[0x11E] = rec->byte_6F;                    // 0x8ABBAF
    out[0x11F] = 7;                              // 0x8ABBBB
    out[0x120] = rec->byte_75;                    // 0x8ABBCD
    out[0x121] = rec->byte_74;                    // 0x8ABBDE
    out[0x143] = 0x10;                           // 0x8ABBEB
    out[0x144] = rec->byte_70;                    // 0x8ABBFD
    out[0x145] = bl;                             // 0x8ABC0A
    out[0x146] = bl;                             // 0x8ABC16
    out[0x147] = 0x11;                           // 0x8ABC23
    out[0x148] = rec->byte_71;                    // 0x8ABC34
    out[0x149] = bl;                             // 0x8ABC41
    out[0x14A] = bl;                             // 0x8ABC4E
    out[0x14B] = 0x12;                           // 0x8ABC5A
    out[0x14C] = rec->byte_72;                    // 0x8ABC6C
    out[0x14D] = bl;                             // 0x8ABC78
    out[0x14E] = bl;                             // 0x8ABC85
    out[0x14F] = 0x13;                           // 0x8ABC92
    out[0x150] = rec->byte_73;                    // 0x8ABCA4
    out[0x151] = bl;                             // 0x8ABCB1
    out[0x152] = bl;                             // 0x8ABCBD
    out[0x153] = 0x14;                           // 0x8ABCCA
    out[0x154] = rec->byte_77;                    // 0x8ABCDB
    out[0x155] = rec->byte_78;                    // 0x8ABCEC
    out[0x156] = rec->byte_7C;                    // 0x8ABCFD
    out[0x157] = rec->byte_76 != 0 ? 0x15 : 0;    // 0x8ABD0D..14
    out[0x183] = (uint8_t)(rec->byte_95 >> 7);    // 0x8ABD2B
    out[0x184] = (uint8_t)((rec->byte_95 >> 6) & 1); // 0x8ABD44
    out[0x185] = (uint8_t)((rec->byte_95 >> 5) & 1); // 0x8ABD5D
    out[0x186] = (uint8_t)((rec->byte_95 >> 4) & 1); // 0x8ABD77
    out[0x187] = (uint8_t)(rec->byte_94 >> 7);    // 0x8ABD8E
    out[0x188] = (uint8_t)((rec->byte_94 >> 6) & 1); // 0x8ABDA7
    out[0x189] = (uint8_t)((rec->byte_94 >> 5) & 1); // 0x8ABDC1
    out[0x18A] = (uint8_t)((rec->byte_94 >> 4) & 1); // 0x8ABDDA
}
// The loop entered at 0x8ABDE6: unpacks the record's bit fields into the
// packed output, rewrites the word tables and advances the record. Returns
// true when the record index is still within g_recordCount (0xEC248C), i.e.
// the caller tail-enters 0x008ABA00 again.
static bool build_record_tables(BuildFrame *frame, uint32_t *offset,
                                NetworkBuildRecord **record, uint32_t *index)
{
    NetworkBuildRecord *rec = *record;
    uint32_t byteOffset = *offset;
    for (;;) {
        // --- bit-field unpack, first pass (0x8ABDE6 .. 0x8ABE67) ----------
        uint32_t outer = 0;
        do {
            uint32_t n69 = rec->byte_69;
            uint32_t limit69 = (n69 <= 4) ? n69 : G_ENTRY_LIMIT;
            if (outer >= limit69)
                break;
            uint32_t inner = 0;
            do {
                uint32_t n6A = rec->byte_6A;
                uint32_t limit6A = (n6A <= 0x40) ? n6A : *(uint32_t *)(uintptr_t)0x00948668;
                if (inner >= limit6A)
                    break;
                uint32_t bit = inner & 0xF;
                uint32_t shift = 0xF - bit;
                uint32_t mask = 1u << shift;
                uint32_t table = frame->slot_10 + outer;
                uint32_t entry = (inner >> 4) + table * 4;
                uint16_t word = *(uint16_t *)(uintptr_t)(0x00EC67A4 + entry * 2);
                uint8_t hit = (word & mask) != 0;
                uint32_t dst = byteOffset + frame->slot_0C + inner + 1;
                G_RECORD_BUFFER[dst + 0x18A] = hit; // 0x8ABE54
                ++inner;
            } while (1);
            ++outer;
            frame->slot_0C += 0x40;              // 0x8ABE63
        } while (1);

        // --- word copy, second pass (0x8ABE6C .. 0x8ABEAB) ----------------
        uint32_t copy = 0;
        do {
            uint32_t n6C = rec->byte_6C;
            uint32_t limit6C = (n6C <= 0x10) ? n6C : *(uint32_t *)(uintptr_t)0x0094866C;
            if (copy >= limit6C)
                break;
            uint32_t srcIndex = frame->slot_08 + copy;
            uint16_t word = *(uint16_t *)(uintptr_t)(0x00EC6874 + srcIndex * 2);
            uint32_t dstIndex = frame->slot_14 + copy;
            *(uint16_t *)(G_RECORD_BUFFER + dstIndex * 2) = word; // 0x8ABEA1
            ++copy;
        } while (1);

        // --- 0x2AC word table (0x8ABEAB .. 0x8ABF38) ----------------------
        {
            uint32_t i = 0;
            uint32_t *p = (uint32_t *)((uint8_t *)rec + 0xBC);
            do {
                uint32_t n6B = rec->byte_6B;
                uint32_t limit6B = (n6B <= 4) ? n6B : *(uint32_t *)(uintptr_t)0x00948670;
                if (i >= limit6B)
                    break;
                if (*(uint16_t *)p == 0 && *(uint16_t *)((uint8_t *)p - 2) == 0) {
                    uint32_t table = G_WORD_TABLE_B;
                    uint32_t at = frame->slot_04 + i;
                    uint16_t *slot = (uint16_t *)(table + at * 2 - 8);
                    *(uint16_t *)p = *slot;
                    *slot = 0;
                }
                uint32_t base = *(uint32_t *)(uintptr_t)0x00EC28A8 + i * 8;
                *(uint16_t *)(base + byteOffset + 0x2AC) = *(uint16_t *)((uint8_t *)p - 4);
                *(uint16_t *)(base + byteOffset + 0x2AE) = *(uint16_t *)p;
                *(uint32_t *)(base + byteOffset + 0x2B0) =
                    *(uint8_t *)((uint8_t *)p + 2);
                ++i;
                p += 7;                          // +0x1C
            } while (1);
        }

        // --- 0x2CC word table (0x8ABF38 .. 0x8ABFC9) ----------------------
        {
            uint32_t i = 0;
            uint32_t *p = (uint32_t *)((uint8_t *)rec + 0x12C);
            do {
                uint32_t n69 = rec->byte_69;
                uint32_t limit69 = (n69 <= 4) ? n69 : G_ENTRY_LIMIT;
                if (i >= limit69)
                    break;
                if (*(uint16_t *)p == 0 && *(uint16_t *)((uint8_t *)p - 2) == 0) {
                    uint32_t table = G_WORD_TABLE_B;
                    uint32_t at = frame->slot_04 + i;
                    uint16_t *slot = (uint16_t *)(table + at * 2);
                    *(uint16_t *)p = *slot;
                    *slot = 0;
                }
                uint32_t base = *(uint32_t *)(uintptr_t)0x00EC28A8 + i * 8;
                *(uint16_t *)(base + byteOffset + 0x2CC) = *(uint16_t *)((uint8_t *)p - 4);
                *(uint16_t *)(base + byteOffset + 0x2CE) = *(uint16_t *)p;
                *(uint32_t *)(base + byteOffset + 0x2D0) =
                    (*(uint32_t *)((uint8_t *)p + 8) == 4) ? 1u : 0u;
                ++i;
                p += 4;                          // +0x10
            } while (1);
        }

        // --- presence masks (0x8ABFC9 .. 0x8AC070) ------------------------
        rec->field_270 = 0; rec->field_274 = 0; rec->field_278 = 0;
        rec->field_27C = 0; rec->field_280 = 0; rec->field_284 = 0;
        rec->field_288 = 0; rec->field_28C = 0;
        for (uint32_t i = 0;; ++i) {
            uint32_t n72 = rec->byte_72;
            uint32_t limit72 = (n72 <= 0x28) ? n72 : G_TABLE_LIMIT;
            if (i >= limit72)
                break;
            uint32_t base = frame->slot_18 + G_WORD_TABLE_B;
            if (*(uint8_t *)(base + i + 0x10) == 0)
                continue;
            uint32_t bit = 1u << (7 - (i & 7));
            ((uint8_t *)&rec->field_270)[i >> 3] |= (uint8_t)bit; // 0x8AC042
        }
        rec->field_28E = 0; rec->field_292 = 0; rec->field_296 = 0; rec->field_29A = 0; // 0x8AC050..62

        // --- word copy out (0x8AC070 .. 0x8AC0A4) -------------------------
        for (uint32_t i = 0;; ++i) {
            uint32_t n73 = rec->byte_73;
            uint32_t limit73 = (n73 <= 8) ? n73 : G_WORD_LIMIT;
            if (i >= limit73)
                break;
            uint32_t src = frame->slot_04 + i;
            uint16_t word = *(uint16_t *)(G_WORD_TABLE_B + src * 2 + 0x30);
            uint32_t dst = frame->slot_08 + i;
            *(uint16_t *)(uintptr_t)(0x00EC699A + dst * 2) = word; // 0x8AC097
        }

        // --- advance (0x8AC0A4 .. 0x8AC0DA) ------------------------------
        uint32_t next = *index + 1;
        frame->slot_10 += 0xC7;                  // 0x8AC0A7
        frame->slot_14 += 0x176;                 // 0x8AC0AE
        frame->slot_18 += 0x48;                  // 0x8AC0B5
        frame->slot_04 += 0x24;                  // 0x8AC0B9
        frame->slot_08 += 0x31C;                 // 0x8AC0BD
        byteOffset += 0x2EC;                    // 0x8AC0C5
        rec = (NetworkBuildRecord *)((uint8_t *)rec + 0x638); // 0x8AC0CB
        *index = next;
        *offset = byteOffset;
        *record = rec;
        return next <= G_RECORD_COUNT;
    }
}
// ---------------------------------------------------------------------------
// @lift 008ABA00
// @branches 20
// @indirect 3
// @fragment continuation of the network table builder; EDI = record,
//   ESI = byte offset into g_recordBuffer, EBX = byte value, caller frame
//   at EBP (slots documented in BuildFrame).
// ---------------------------------------------------------------------------
// network__member_008ABA00: packs a record header into g_recordBuffer+ESI and
// then runs the table loop (0x8ABDE6). When the record counter passes
// g_recordCount the fragment pops the caller's registers, sets the event and
// releases the mutex.
void network__member_008ABA00(NetworkBuildRecord *rec, BuildFrame *frame,
                              uint32_t byteOffset, uint32_t index)
{
    pack_record_header(byteOffset, rec, 0);
    if (build_record_tables(frame, &byteOffset, &rec, &index))
        return;                                  // 0x8AC0DA tail-jumps to 0x8ABA00
    void *event = (void *)(uintptr_t)g_eventHandle;   // 0x8AC0E1 [0xec2494]
    SetEvent(event);                             // 0x8AC0E7
    ReleaseMutex((void *)(uintptr_t)g_mutexHandle); // 0x8AC0F4 [0xec249c]
}
// ---------------------------------------------------------------------------
// @lift 008ABDE6
// @branches 19
// @indirect 2
// @fragment mid-entry of 0x008ABA00 at the table loop; same caller frame.
// ---------------------------------------------------------------------------
// network__member_008ABDE6: the loop-only entry. It runs the shared table
// build and, while the record index stays within g_recordCount, tail-enters
// 0x008ABA00 (DCALL below); otherwise it sets the event and releases the mutex
// exactly like 0x008ABA00.
void network__member_008ABDE6(NetworkBuildRecord *rec, BuildFrame *frame,
                              uint32_t byteOffset, uint32_t index)
{
    if (build_record_tables(frame, &byteOffset, &rec, &index)) {
        network__member_008ABA00(rec, frame, byteOffset, index); // 0x8AC0DA
        return;
    }
    SetEvent((void *)(uintptr_t)g_eventHandle);       // 0x8AC0E7
    ReleaseMutex((void *)(uintptr_t)g_mutexHandle);   // 0x8AC0F4
}
    }
}
