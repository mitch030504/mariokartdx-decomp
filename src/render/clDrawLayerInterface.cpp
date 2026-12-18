// ---------------------------------------------------------------------------
// clDrawLayerInterface.cpp - ctor and bitset reset of the draw-layer object.
// ---------------------------------------------------------------------------
#include "mkdx/render/clDrawLayerInterface.h"
namespace xelib {
// Shared_ptr assign helper (0x00405C10): raw pointer in EAX, shared_ptr in EDI.
void AssignSharedPtr(SharedPtrPair &target, void *object);
using mkdx::g_liveBlockCount;
using mkdx::g_free;
using mkdx::OperatorNew;
// 0x004BA630 - free the bitset storage and, when wordCount is non-zero,
// allocate and zero that many 32-bit words.
// Original ABI: this in ESI, wordCount in EDI.
// @lift 004BA630
// @this esi
// @class DynamicBitset
// @branches 4
// @indirect 1   (free through the [0x943480] slot)
// @extra 0x0 (words is accessed as [esi] without a displacement)
void DynamicBitset::Reset(u32 count)
{
    if (words != nullptr) {
        --g_liveBlockCount;
        g_free(words);                        // [0x00943480]
        words = nullptr;
    }
    wordCount = 0;                            // +0x08
    if (count != 0) {
        // count * 4 with the overflow guard the original performs
        words = static_cast<u32 *>(OperatorNew(count * 4u)); // 0x00830CA0
        wordCount = count;                    // +0x08
        for (u32 i = 0; i < wordCount; ++i)
            words[i] = 0;
    }
}
// Inlined in 0x00405A20 (0x00405AAC..0x00405AD4): set bit `index` - word index
// and bit index come from the unsigned division by bitsPerWord.
void DynamicBitset::SetBit(u32 index)
{
    if (wordCount == 0)
        return;
    u32 word = index / bitsPerWord;            // div dword ptr [esi + 4]
    u32 bit = index % bitsPerWord;
    words[word] |= 1u << bit;
}
// 0x00405A20 - constructor. Original ABI: the object is passed on the stack
// (`ret 4`) and reached through [ebp+8].
// @lift 00405A20
// @this ebx
// @class clDrawLayerInterface
// @branches 3
// @indirect 0
// @delegated 0x0C,0x10 (DynamicBitset fields written through esi) and 0x20 (shared_ptr control word)
// @delegatedGlobals 0xA57ABC (GS cookie), 0x943480 (free, through the DynamicBitset reset)
// @extra 0x08 (bitset reached through lea esi, [ebx+8]) and 0x1C (shared_ptr target through lea edi)
clDrawLayerInterface::clDrawLayerInterface()
{
    field04 = 0;                              // +0x04
    bitset.words = nullptr;                   // +0x08
    bitset.bitsPerWord = 0x20;                 // +0x0C
    bitset.wordCount = 0;                      // +0x10
    bitset.Reset(1);                          // 0x004BA630
    field14 = -1;                             // +0x14
    flag18 = 0;                               // +0x18
    listener.object = nullptr;                // +0x1C
    listener.control = nullptr;               // +0x20

    clDrawLayerListener *created =
        static_cast<clDrawLayerListener *>(OperatorNew(8));   // 0x00830CA0
    if (created != nullptr) {
        *reinterpret_cast<void **>(created) = reinterpret_cast<void *>(0x0099C99C); // listener vftable
        created->owner = this;                // +0x04 of the listener
    } else {
        created = nullptr;
    }
    AssignSharedPtr(listener, created); // 0x00405C10
    bitset.SetBit(0);
}
}
