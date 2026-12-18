// ---------------------------------------------------------------------------
// psh.cpp - psh group (continuation pass cont-backend4-res).
// ---------------------------------------------------------------------------
#include "mkdx/render/psh.h"
namespace psh {
const char *PshStringData(const PshString *string)
{
    if (string->capacity < 8)                // +0x14
        return string->buffer;              // +0x00 inline buffer
    return *reinterpret_cast<const char *const *>(string->buffer);
}
// ---------------------------------------------------------------------------
// 0x005EF420 - release a named render state
// ---------------------------------------------------------------------------
// 0x005EF420 - when the by-value key string is non-empty, look it up in the
// StandardHash at 0xEC2B30 through slot 5 (0x008A6900) and take the resource
// pointer at entry+0x174. If the string owns heap storage (capacity >= 8),
// decrement the heap counter and free it through 0x943480. Finally clear the
// string (size 0, capacity 7 = inline) and return the resource (or null).
// Original ABI: 0x18-byte string by value on the stack (ret 4); no this.
// Note: the string destructor runs on the by-value copy because the guest
// string type has no callee-side destructor in this ABI.
// @lift 005EF420
// @branches 5
// @indirect 3
// @delegatedGlobals 0xA57ABC   (/GS cookie, compiler prologue only)
void *ReleaseRenderState(PshString key)
{
    void *result = nullptr;
    if (key.size != 0) {                    // +0x10
        void *entry = LookupRenderState(g_renderStateHash, // 0x00EC2B30
                                        PshStringData(&key), 0);
        if (entry != nullptr)
            result = *reinterpret_cast<void **>(static_cast<u8 *>(entry) + 0x174);
    }
    if (key.capacity >= 8) {                // +0x14 owns heap storage
        --g_heapAllocCount;                // 0x00EAF02C
        g_free943480(key.buffer);          // 0x00943480, +0x00 is the pointer
    }
    key.size = 0;                          // +0x10
    key.capacity = 7;                      // +0x14 back to the inline buffer
    return result;
}
}
