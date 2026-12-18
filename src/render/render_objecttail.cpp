// B12-render continuation 4: the object-tail draw-entry consumer.
#include <cstdint>
#include <cstring>
#include "mkdx/render/ObjectTail.h"
namespace render {
// @lift 00848C50
// @this ebx
// @class render::ObjectTailRing
// @branches 11
// @indirect 0
// @extra 0x94 0x90  (0x94 only lea-ed; 0x90 reached through EDX = EBX)
// @cc cdecl 1 (ring in [ebp+8], moved to EBX)
//
// Drains the pending-entry ring: while the count at +0xA4 is nonzero, it
// resolves the read slot through the +0x94 range descriptor (owner->map[index
// - begin]), copies the 0x40-byte entry head to a stack block and hands it to
// 0x008485E0 with this = entry+0x40. On the +0x51 path the owner at +0x90 has
// its +0x234 busy flag set around the call. The read index +0xA0 wraps modulo
// the capacity +0x9C and is cleared when the count reaches zero.
void ObjectTailConsumer(ObjectTailRing* ring)
{
    if (ring->count == 0) {                                    // 0x00848C5A
        return;
    }
    do {
        uint32_t desc[3];                                     // [ebp-0x14]
        const void* descriptor = &ring->field94;
        RangeCopy(desc, reinterpret_cast<const uint8_t*>(descriptor));                       // 0x00848C72
        uint32_t* owner = reinterpret_cast<uint32_t*>(desc[0]);
        if (owner) {                                          // 0x00848C7B
            owner = reinterpret_cast<uint32_t*>(*owner);       // 0x00848C7D
        }
        uint32_t index = desc[2];                              // 0x00848C7F
        uint32_t begin = owner[2];                             // 0x00848C82
        if (begin <= index) {                                 // 0x00848C87 ja
            index -= begin;                                   // 0x00848C89
        }
        uint32_t* buffer = reinterpret_cast<uint32_t*>(owner[1]); // 0x00848C8B
        RenderListEntry* entry = reinterpret_cast<RenderListEntry*>(buffer[index]); // 0x00848C8E
        DrawItemBlock block;
        std::memcpy(&block, entry, sizeof(block));             // 0x00848CA9 rep movsd
        if (entry->byte51) {                                  // 0x00848C91
            uint32_t* owner90 = reinterpret_cast<uint32_t*>(ring->field90); // 0x00848CAB
            if (owner90) {
                owner90 = reinterpret_cast<uint32_t*>(*owner90); // 0x00848CB5
                if (owner90) {
                    owner90[0x234 / 4] = 1;                    // 0x00848CBB
                }
            }
            DrawItemBlock stackBlock;
            std::memcpy(&stackBlock, &block, sizeof(stackBlock)); // 0x00848CD2
            render_helper_008485E0(reinterpret_cast<uint8_t*>(entry) + 0x40,
                                   ring, entry->byte50, stackBlock); // 0x00848CDC
            owner90 = reinterpret_cast<uint32_t*>(ring->field90); // 0x00848CE3
            owner90 = reinterpret_cast<uint32_t*>(*owner90);  // 0x00848CE9 (no null check in the guest)
            if (owner90) {
                owner90[0x234 / 4] = 0;                        // 0x00848CEF
            }
        } else {                                              // 0x00848CFB
            DrawItemBlock stackBlock;
            std::memcpy(&stackBlock, entry, sizeof(stackBlock)); // 0x00848D00
            render_helper_008485E0(reinterpret_cast<uint8_t*>(entry) + 0x40,
                                   ring, entry->byte50, stackBlock); // 0x00848D0D
        }
        uint32_t remaining = ring->count;                      // 0x00848D12
        if (remaining != 0) {                                  // 0x00848D1C
            ++ring->readIndex;                                // 0x00848D1E
            if (ring->capacity <= ring->readIndex) {           // 0x00848D30 ja
                ring->readIndex = 0;                          // 0x00848D32
            }
            --remaining;                                      // 0x00848D38
            ring->count = remaining;                          // 0x00848D39
            if (remaining == 0) {                             // 0x00848D41
                ring->readIndex = 0;                          // 0x00848D43
            }
        }
    } while (ring->count != 0);                                // 0x00848D51
}
}
