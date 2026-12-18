// chunk4c_network_d - card/device word-table query (008B0AD0).
#include "mkdx/net/chunk4c_network.h"
namespace mkdx {
    namespace net {
// ---------------------------------------------------------------------------
// @lift 008B0AD0
// @branches 14
// @indirect 3
// @delegatedGlobals 0x00A57ABC
// ---------------------------------------------------------------------------
// network__member_008B0AD0 (parent name; thiscall, 4 stack arguments).
// No @this is claimed: EAX holds the 0x10-byte entry cursor early on and the
// output record later, so one register serves two objects.
//
// Shape (LIKELY): acquire a device token (0x8B0870), read a word table into
// the stack buffer (0x8B0990), derive the entry count from the first word
// ((n - 2) / 2), select an index (search for word 0x409 when the caller passed
// 0, otherwise clamp the caller's index), publish count/key into the output
// record and re-read up to three optional payloads flagged by +0x0E/+0x0F/
// +0x10. The /GS cookie check (0xA57ABC) is elided.
bool network__member_008B0AD0(NetCardDevice *self, uint32_t device,
                              const CardQueryFlags *in, CardQueryOut *out,
                              uint32_t index)
{
    uint16_t wordTable[0x82];  // ebp-0x104
    uint32_t countSlot;       // ebp-0x108 word count at entry, dword later
    uint32_t token = network__member_008B0870(self, device); // 008B0AF5
    if (token == 0) {
        --g_liveBlockCount;                   // 008B0B07
        g_free((void *)(uintptr_t)token);      // 008B0B0E: call [0x943480]
        return true;                          // 008B0B18: al = 1
    }
    if (!network__member_008B0990(device, 0, 0, wordTable, &countSlot)) { // 008B0B3F
        --g_liveBlockCount;                   // 008B0B51
        g_free((void *)(uintptr_t)token);      // 008B0B58
        return false;                         // 008B0B63: al = 0
    }

    uint32_t entries = ((uint16_t)countSlot - 2) / 2; // 008B0B74..84 signed divide by 2
    uint16_t count = (uint16_t)entries;       // 008B0B86: movzx edi, ax
    uint32_t at = 0;                         // 008B0B89: xor eax, eax
    countSlot = count;                       // 008B0B8B
    if (index != 0) {
        // Clamp a caller-supplied index: keep index-1 when it is still below
        // the entry count, otherwise fall back to 0.
        uint16_t limit = (uint16_t)count;     // 008B0BCA
        --index;                             // 008B0BCD
        if (index >= limit) {                 // 008B0BD3: jl
            index = at;                      // 008B0BD5
        }
    } else if (at < count) {
        // 008B0B97: search the word table for 0x409.
        for (;;) {
            uint16_t i = (uint16_t)at;        // 008B0BA0
            if (wordTable[i] == 0x409) {      // 008B0BA8
                index = i;                   // 008B0BC3
                break;
            }
            ++at;                            // 008B0BB8
            if ((uint16_t)at >= count)        // 008B0BBC: jb
                break;
        }
    }

    // 008B0BDA: publish count and the selected word.
    out->count_24 = count;
    if (count != 0)
        out->key_26 = wordTable[index];       // 008B0BE9

    // Optional payloads, one per flag byte.
    if (in->flag_0E != 0 && count != 0) {     // 008B0BF8..C02
        network__member_008B0990(device, in->flag_0E, wordTable[index],
                                 0, 0, out->data_28); // 008B0C16
    }
    if (in->flag_0F != 0 && count != 0) {     // 008B0C30..3A
        network__member_008B0990(device, in->flag_0F, wordTable[index],
                                 0, 0, out->data_228); // 008B0C51
    }
    if (in->flag_10 != 0 && count != 0) {     // 008B0C6B..75
        network__member_008B0990(device, in->flag_10, wordTable[index],
                                 0, 0, out->data_428); // 008B0C8C
    }

    --g_liveBlockCount;                       // 008B0C9A
    g_free((void *)(uintptr_t)token);          // 008B0CA1
    return true;                              // 008B0CB1: al = 1
}
    }
}
