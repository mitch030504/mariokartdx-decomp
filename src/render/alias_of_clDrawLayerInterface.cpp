// ---------------------------------------------------------------------------
// alias_of_clDrawLayerInterface.cpp - the container constructor.
// ---------------------------------------------------------------------------
#include "mkdx/render/alias_of_clDrawLayerInterface.h"
namespace xelib {
// 0x00739370 - constructor: clears the header fields, resets the embedded
// bitset to one word and clears the trailing flag. Original ABI: the object
// is passed on the stack (`ret 4`), reached through [ebp+8].
// @lift 00739370
// @this ebx   (ebx = [ebp+8])
// @class clBitContainer
// @branches 0
// @indirect 0
// @delegated 0x1C..0x24 (bitset internals reached through esi = this+0x1C)
// @extra 0x0 (the first dword is cleared as [ebx] without a displacement) and 0x1C (bitset reached through lea esi, [ebx+0x1C])
clBitContainer::clBitContainer()
{
    field00 = 0;                              // +0x00
    field18 = 0;                              // +0x18
    bitset.words = nullptr;                   // +0x1C
    bitset.bitsPerWord = 0x20;                 // +0x20
    bitset.wordCount = 0;                     // +0x24
    bitset.Reset(1);                          // 0x004BA630
    flag28 = 0;                               // +0x28
    field04 = 0;                              // +0x04
    field08 = 0;                              // +0x08
    field0C = 0;                              // +0x0C
    field10 = 0;                              // +0x10
    field14 = 0;                              // +0x14
}
}
