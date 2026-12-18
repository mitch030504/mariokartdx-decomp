// ---------------------------------------------------------------------------
// clScreenEffectPlayer_cont.cpp - continuation of the screen effect player:
// the per-frame pool/bitset update (0x00690F90).
// ---------------------------------------------------------------------------
#include "mkdx/render/clScreenEffectPlayer.h"
namespace xelib {
using mkdx::Memcpy;
// Neighbours (out of this reconstruction slice).
bool DispatchEntry(EffectEntry *entry);                  // 0x004C1B30
void MatrixVectorTransform(void *matrix);                 // 0x005E3EB0 (this in ECX)
void CallObjectMethod(void *object);                      // 0x005E3AE0
f32 FloatingMath(f32 value);                             // 0x008F1BDC
// 0x00690F90 - per-frame update of the effect player: walks the 0x16-entry
// pool at +0x7C, keeps the bitset and the +0x80 mask in sync (bit per pool
// index, word size from +0x84), re-marks the four indices 4..7, dispatches
// each live entry and releases it when the dispatch succeeds. Finally it
// refreshes the +0x38 matrix when the +0x78 object has pending work.
// Original ABI: this in ECX (moved to EBX), one stack argument (ret 4).
// @lift 00690F90
// @this ebx
// @class clScreenEffectPlayer
// @branches 8
// @indirect 0
// @extra 0x38 (matrix block reached through lea/rep movsd)
// @delegatedGlobals 0xA57ABC
void clScreenEffectPlayer::Update()
{
    for (s32 i = 0; i < 0x16; ++i) {
        EffectEntry *entry = reinterpret_cast<EffectEntry *>(array7C[i]); // +0x7C
        if (entry == nullptr)
            continue;
        u32 word = static_cast<u32>(i) / maskBitsPerWord84;  // +0x84
        u32 bit = static_cast<u32>(i) % maskBitsPerWord84;
        u32 mask = 1u << bit;
        EffectBitset *bitset = entry->bitset;                // +0x00
        if ((mask80[word] & mask) != 0) {                    // +0x80
            // Mark bit 0 of the entry bitset (the guest divides 0 by the
            // word count, so both the word and the bit index are 0).
            u32 bword = 0 / bitset->wordCount;               // +0x4C
            u32 bbit = 0;
            bitset->bits[bword] |= 1u << bbit;               // +0x48
        } else {
            u32 bword = 0 / bitset->wordCount;
            u32 bbit = 0;
            bitset->bits[bword] &= ~(1u << bbit);
        }
        if (static_cast<u32>(i - 4) <= 3) {
            u32 rem = static_cast<u32>(i) % maskBitsPerWord84;
            mask80[word] |= 1u << rem;
        }
        if (!DispatchEntry(entry))                          // 0x004C1B30
            continue;
        EffectEntry *current = entry;
        if (current == nullptr)
            continue;
        EffectBitset *currentBits = current->bitset;
        u32 bword = 3 / currentBits->wordCount;
        u32 bbit = 3 % currentBits->wordCount;
        currentBits->bits[bword] |= 1u << bbit;
        if (current->flag08 != 0) {                          // +0x08
            void *inner = *reinterpret_cast<void **>(current);
            void *object = *reinterpret_cast<void **>(inner);
            *reinterpret_cast<u32 *>(static_cast<u8 *>(object) + 0x130) |= 1;
        }
        current->flag09 = 0;                                // +0x09
        array7C[i] = 0;
    }

    void *owner = object78;                                 // +0x78
    u32 *counts = *reinterpret_cast<u32 **>(owner);
    u32 count = counts[1] - counts[0];
    if ((count & 0xFFFFFFFCu) == 0)
        return;

    // Build a 4x4 matrix and copy it over the +0x38 block.
    f32 matrix[16];
    for (int i = 0; i < 16; ++i)
        matrix[i] = 0.0f;
    matrix[0] = 1.0f;
    matrix[5] = 1.0f;
    matrix[10] = 1.0f;
    matrix[15] = 1.0f;
    matrix[13] = g_effectValue;                             // 0x00993134
    Memcpy(&field38, matrix, 0x40);                         // +0x38

    void *context = static_cast<u8 *>(AsPointer(g_screenConfig)) + 0xEE8; // 0x00EAF4B0
    MatrixVectorTransform(context);                        // 0x005E3EB0
    owner = object78;
    field74 = 1.0f;                                        // +0x74
    counts = *reinterpret_cast<u32 **>(owner);
    CallObjectMethod(counts);                              // 0x005E3AE0
}
}
