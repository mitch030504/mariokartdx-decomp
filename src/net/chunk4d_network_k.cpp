// chunk4d_network_k - 008D4A40, the RIFF-style chunk parser.
// The header ids are read little-endian as dwords and compared big-endian:
// "BNSF" (0x46534E42), "IS14" (0x34315349), "loop" (0x706F6F6C),
// "sdat" (0x74616473) and "smft" (0x746D6673).
#include "mkdx/net/chunk4d_network.h"
namespace mkdx {
    namespace net {
// ---------------------------------------------------------------------------
// @lift 008D4A40
// @branches 19
// @indirect 0
// ---------------------------------------------------------------------------
// network__member_008D4A40: parses one BNSF/SDAT container. cdecl, three
// arguments: the context (EBP), the chunk bytes (EBX) and the available length
// (EDX). The size field is a big-endian dword at chunk+4. The loop consumes
// one sub-chunk per iteration through 0x8CC120 and switches on its id:
//   IS14 - resets the two stack words and the derived fields, marks parsed;
//   loop - sample loop start/length (length modulo 0x280);
//   sdat - marks the data chunk and records its offset;
//   smft - the SWAV info chunk: format word, sample rate and the derived
//          rate-dependent counters (0x5DC0/0x7D00/0xBB80 for 0x3C/0x50/0x78).
// Returns 0 on success, 0x80000007 when no data chunk was seen, 0x80000008
// when the context has no size and 0x80000009 when nothing was parsed.
uint32_t network__member_008D4A40(uint32_t context, uint8_t *chunk, uint32_t length)
{
    SwavContext *ctx = (SwavContext *)(uintptr_t)context; // ebp
    uint32_t remaining = length;                 // esi (edx on entry)
    uint8_t parsed = 0;                          // [esp+0x13]

    if (*(uint32_t *)chunk == 0x46534E42u) {     // 0x8D4A48 "BNSF"
        uint32_t v = *(uint32_t *)(chunk + 4);   // 0x8D4A5E
        uint32_t size = (v << 16) | (v & 0xFF00u); // 0x8D4A63..6E
        size = (size << 8) | ((v >> 8) & 0xFF00u) | chunk[7]; // 0x8D4A73..82
        size += 8;                               // 0x8D4A84
        if (length > size)                       // 0x8D4A87
            remaining = size;                    // 0x8D4A8B
    }
    if (remaining == 0)                          // 0x8D4A8D
        return 0x80000009u;                     // 0x8D4CF0

    for (;;) {                                  // 0x8D4A95 loop
        uint32_t localA = 0, localB = 0;
        uint32_t result = network__helper_008CC120(chunk, &localA, &localB, 0); // 0x8D4AA7
        if (result != 0 && result != 0x80000001u) // 0x8D4AB1/15
            goto finish;
        switch (localB) {                        // 0x8D4AC4
        case 0x34315349u: {                      // 0x8D4B67 "IS14"
            ctx->field_00 = *(uint32_t *)(chunk + 8);  // [esp+0x28]
            ctx->field_04 = *(uint32_t *)(chunk + 12); // [esp+0x2c]
            ctx->field_18 = 0;                   // 0x8D4B75
            ctx->field_14 = 0;                   // 0x8D4B78
            ctx->field_10 = 0;                   // 0x8D4B7B
            ctx->field_30 = 0;                   // 0x8D4B7E
            ctx->field_2C = 0;                   // 0x8D4B81
            parsed = 1;                          // 0x8D4B84
            break;
        }
        case 0x706F6F6Cu: {                      // 0x8D4AE0 "loop"
            uint32_t start = bswap32(*(uint32_t *)(chunk + 8));  // 0x8D4AEB
            uint32_t count = bswap32(*(uint32_t *)(chunk + 12)); // 0x8D4B13
            ctx->field_2C = start;               // 0x8D4B10
            uint32_t limit = ctx->field_18 - 1;  // 0x8D4B39
            if (count > limit)                   // 0x8D4B42
                count = limit;
            ctx->field_30 = count;               // 0x8D4B3D/44
            uint32_t mod = (count + 1) % 0x280;  // 0x8D4B52 div
            ctx->field_24 = mod != 0 ? mod : 0x280; // 0x8D4B54/5F
            break;
        }
        case 0x74616473u:                       // 0x8D4B8E "sdat"
            ctx->byte_70 = 1;                   // 0x8D4B93
            ctx->field_08 = (uint32_t)(chunk - (uint8_t *)(uintptr_t)context) + 8; // 0x8D4B9A
            ctx->word_71 = 0;                   // 0x8D4B9D
            break;
        case 0x746D6673u: {                      // 0x8D4BA6 "smft"
            ctx->field_10 = bswap32(*(uint32_t *)(chunk + 12)); // 0x8D4BD6
            ctx->byte_73 = (uint8_t)((chunk[9] >> 1) & 1);      // 0x8D4BE1
            ctx->field_14 = ((*(uint16_t *)(chunk + 10) << 8) |
                             chunk[11]) & 0xFFFFu;             // 0x8D4BF5
            ctx->field_0C = ((*(uint16_t *)(chunk + 0x18) << 8) |
                             chunk[0x19]) & 0xFFFFu;           // 0x8D4C09
            ctx->field_20 = bswap32(*(uint32_t *)(chunk + 0x14)); // 0x8D4C31
            ctx->field_18 = bswap32(*(uint32_t *)(chunk + 0x10)); // 0x8D4C59
            uint32_t rate = ctx->field_18 / ctx->field_14;      // 0x8D4CAF
            if (rate == 0x3C)                   // 0x8D4CB2
                ctx->field_1C = 0x5DC0;         // 0x8D4CB7
            if (rate == 0x50)                   // 0x8D4CBE
                ctx->field_1C = 0x7D00;         // 0x8D4CC3
            if (rate == 0x78)                   // 0x8D4CCA
                ctx->field_1C = 0xBB80;         // 0x8D4CCF
            ctx->field_60 = (ctx->field_14 * 5) << 7; // 0x8D4CA4
            ctx->field_64 = (ctx->field_14 * 5) << 8; // 0x8D4CA7
            break;
        }
        default:
            break;
        }
        uint32_t consumed = localA;              // [esp+0x18]
        chunk += consumed;                      // 0x8D4CDA
        remaining -= consumed;                  // 0x8D4CDC
        if (remaining == 0)                     // 0x8D4CDE
            break;
    }

finish:                                         // 0x8D4CE6
    if (parsed == 0)                             // 0x8D4CE6
        return 0x80000009u;                     // 0x8D4CF0
    if (ctx->field_18 == 0)                      // 0x8D4CFA
        return 0x80000008u;                     // 0x8D4D02
    return ctx->field_08 != 0 ? 0u : 0x80000007u; // 0x8D4D0C..1B
}
    }
}
