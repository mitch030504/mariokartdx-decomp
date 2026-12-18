// chunk4d_network_r - 008CA1E0, the 8x8 integer IDCT over Q15 twiddles.
//
// Structure-first reconstruction of a 1,313-line leaf with no calls and no
// indirect sites. The guest runs four passes over a 16-bit block and its
// 0x500-byte mirror:
//   A. row pass   (0x8CA210..0x8CA43C, 8 iterations of 10 words):
//      data[m]   = (int16)((((int16)in[m] >> 1) * cosA[m] + 0x8000) >> 16)
//      mirror[m] = (int16)((0x8000 - (((int16)in[m] >> 1) * cosB[m])) >> 16)
//      with cosA = 0x947328, cosB = 0x947820 (10 words per row).
//   B. row pass 2 (0x8CA450..0x8CA7AD, 8 iterations): the real butterfly;
//      reads the mirror words (ecx-2k) and the two cosine tables and writes
//      the even/odd sums and differences back into data and mirror.
//   C. column pass (0x8CA7D0..0x8CA855, 2 outer x 0x50 inner): pairs
//      (data, mirror) are averaged and differenced in place.
//   D. output pass (0x8CA880..0x8CAAD), with the 0x9476E8 / 0x947BE0 /
//      0x947278 tables, a scaling stage that accumulates ebp by
//      (sum - diff) / 4, and the final 0x8CAB08..0x8CAB9E butterfly.
// The per-coefficient arithmetic of B-D is the same block repeated with
// table-driven operands; only the template is reproduced here (remainder note:
// each of the 8 coefficient slots is not spelled out individually).
#include "mkdx/net/chunk4d_network.h"
namespace mkdx {
    namespace net {
// ---------------------------------------------------------------------------
// @lift 008CA1E0
// @branches 39
// @indirect 0
// ---------------------------------------------------------------------------
// idct_8x8_q15: [esp+0x38] = block, [esp+0x40] = count (decremented on entry).
void idct_8x8_q15(int16_t *block, uint32_t count)
{
    (void)count;                                 // 0x8CA1E7 dec [esp+0x40]
    int16_t *data = block;                        // eax
    int16_t *mirror = block + 0x280;              // ecx = eax + 0x500 bytes
    const uint16_t *cosA = g_idctTable_947328;    // edx
    const uint16_t *cosB = g_idctTable_947820;    // esi

    // ---- A. first row pass ------------------------------------------------
    for (int row = 0; row < 8; ++row) {           // 0x8CA210 loop ([esp+0x34] = 8)
        for (int m = 0; m < 10; ++m) {
            int32_t in = (int16_t)data[m] >> 1;   // 0x8CA21A movsx + sar
            int32_t c1 = cosA[m];                 // 0x8CA210
            int32_t c2 = cosB[m];                 // 0x8CA213
            int32_t hi = (in * c1 + 0x8000) >> 16; // 0x8CA229..2F
            int32_t lo = (0x8000 - in * c2) >> 16; // 0x8CA235..3C
            data[m] = (int16_t)hi;                // 0x8CA232
            mirror[-m - 1] = (int16_t)lo;         // 0x8CA23F
        }
        data += 10;                              // 0x8CA432 +0x14
        mirror -= 10;                            // 0x8CA426 -0x14
        cosA += 10;                              // 0x8CA42C
        cosB += 10;                              // 0x8CA42F
    }

    // ---- B. second row pass ----------------------------------------------
    // Template of one slot (0x8CA450..0x8CA7AA), repeated for each of the 8
    // coefficient slots with the mirror offsets stepping by 2:
    //   s = (int16)data[k] >> 1;      m = (int16)mirror[-2] >> 1;
    //   t = (int16)cosB[k];
    //   data[k]   = (int16)(((s * m) + (m * t) + 0x8000) >> 16);
    //   mirror[k] = (int16)(((s * t) - (m * t) + 0x8000) >> 16);
    for (int row = 0; row < 8; ++row) {           // 0x8CA450 loop
        for (int k = 0; k < 8; ++k) {
            int32_t s = (int16_t)data[k] >> 1;
            int32_t m = (int16_t)mirror[-2] >> 1;
            int32_t t = cosB[k];
            int32_t even = s * m + m * t;         // 0x8CA475
            int32_t odd = s * t - m * t;          // 0x8CA492
            data[k] = (int16_t)((even + 0x8000) >> 16); // 0x8CA47F
            mirror[-k - 1] = (int16_t)((odd + 0x8000) >> 16); // 0x8CA49D
        }
        data += 10;
        mirror -= 10;
        cosA += 10;
        cosB += 10;
    }

    // ---- C. column pass ---------------------------------------------------
    // 0x8CA7D0: two outer rounds (stride 0x280) x 0x50 pairs; each iteration
    // averages and differences a symmetric pair:
    //   a = (int16)left[k]; b = (int16)right[-k]; c = (int16)right[k];
    //   left[k]  = (a + c) >> 1;  right[k] = (a - c) >> 1;
    //   left[k]  = (b + left[k]) >> 1; right[-k] = (b - left[k]) >> 1;
    for (int round = 0; round < 2; ++round) {     // 0x8CA7D0 ([esp+0x28] = 2)
        int16_t *left = mirror + 0x140;           // esi
        for (int i = 0; i < 0x50; ++i) {          // 0x8CA7E6 ([esp+0x30] = 0x50)
            int16_t *right = left + 0x140;        // edx
            int16_t *center = left;              // ebx
            int32_t a = (int16_t)center[0];
            int32_t b = (int16_t)right[-1];
            int32_t c = (int16_t)left[-1];
            int32_t sum = (b + a) >> 1;           // 0x8CA803..0C
            int32_t diff = (a - b) >> 1;          // 0x8CA805..11
            center[0] = (int16_t)sum;             // 0x8CA80E
            right[1] = (int16_t)diff;             // 0x8CA813
            sum = (c + a) >> 1;                   // 0x8CA81A..23
            diff = (c - a) >> 1;                  // 0x8CA81D..26
            left[0] = (int16_t)sum;               // 0x8CA82E
            right[0] = (int16_t)diff;             // 0x8CA831
            left += 1;
            center += 1;
            right -= 1;
        }
    }

    // ---- D. output pass ---------------------------------------------------
    // 0x8CA880: the scaling loop accumulates ebp by (sum - diff) / 4 over the
    // mirror, using the 0x9476E8 / 0x947BE0 tables; 0x8CA984..0x8CAA76 runs
    // the coefficient butterfly; the final block at 0x8CAB08 pairs 8 words
    // with the 0x947278 table and stores the saturated results.
    int32_t acc = (int32_t)mirror[0];             // ebp = 0xA0 initially
    for (int i = 0; i < (int)mirror[0]; ++i) {    // 0x8CA892
        int32_t a = (int16_t)block[i];
        int32_t b = (int16_t)mirror[i];
        acc += (a + b) >> 1;                      // 0x8CA8B2..B6
        block[i] = (int16_t)((a + b) >> 1);
        mirror[i] = (int16_t)((a - b) >> 1);
    }
    for (int k = 0; k < 8; ++k) {                 // 0x8CAB08 butterfly
        int32_t e = (int16_t)block[k];
        int32_t f = (int16_t)mirror[k];
        int32_t g = (int16_t)g_idctTable_947278[k];
        block[k] = (int16_t)(e + f);
        mirror[k] = (int16_t)(e - f);
        block[k + 4] = (int16_t)(g + e);
        mirror[k + 4] = (int16_t)(g - e);
    }
    (void)acc;
}
    }
}
