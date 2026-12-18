#include "streambuf.h"
namespace mkdx {
    namespace stdx {
// Constructor-ish helper: `source` is the stream object (arg in EAX), `result`
// is the subobject being constructed (in ESI) and is also the return value.
// When the state bits (byte 0x0C of the vbtable-adjusted base, mask 6) are
// clear it forwards to a virtual slot (vtable byte 0x28) with four arguments;
// otherwise it fills the result with the two words at 0x00944678/0x0094467C.
// @lift 004B68E0
// @this eax   (the source object; esi carries the constructed result)
// @class basic_streambuf
// @branches 1
// @indirect 1
// @delegated 0x0C,0x38 (state byte and owner pointer reached through the vbtable-adjusted base)
// @delegatedGlobals 0x944678,0x94467C (copied into the result; role not established)
void *basic_streambuf_init(void *source, void *result)
{
    void **vbtable = *static_cast<void ***>(source);
    std::ptrdiff_t off = reinterpret_cast<std::ptrdiff_t>(vbtable[1]);
    if ((*reinterpret_cast<std::uint8_t *>(static_cast<char *>(source) + off + 0x0C) & 6u) == 0) {
        void *owner = *reinterpret_cast<void **>(static_cast<char *>(source) + off + 0x38);
        void **vt = *static_cast<void ***>(owner);
        // Slot 10 (byte 0x28) of the owner vtable; arguments (result,0,0,1,1).
        // Which virtual this is has not been established.
        reinterpret_cast<void (*)(void *, void *, int, int, int, int)>(vt[10])(
            owner, result, 0, 0, 1, 1);
    } else {
        *reinterpret_cast<void **>(static_cast<char *>(result) + 0x08) = nullptr;
        *reinterpret_cast<void **>(static_cast<char *>(result) + 0x0C) = nullptr;
        *reinterpret_cast<void **>(static_cast<char *>(result) + 0x10) = nullptr;
        *reinterpret_cast<void **>(result) = g_streamWordA;      // 0x00944678
        *reinterpret_cast<void **>(static_cast<char *>(result) + 0x04) = g_streamWordB; // 0x0094467C
    }
    return result;
}
// Writes `count` copies of one character through the put area of the stream
// buffer at `self`, using the inline sputc fast path and falling back to the
// virtual overflow slot (vtable byte 0x0C) when the area is full.  A -1 result
// sets bit 2 of the caller's state word and stops.
//
// ABI note: this function never sets up EBP - the count (ebp-0x1C), the state
// word (ebp-0x14) and the loop bound belong to the caller's frame, so it is a
// tail-shared continuation rather than a standalone function.  Reconstructed
// with the caller state passed by reference.
// @lift 004BD836
// @this edi   (the stream buffer)
// @class basic_streambuf
// @branches 4
// @indirect 1
// @delegated 0x24,0x34,0x38,0x40 (put-area pointers reached through the vbtable-adjusted base)
void streambuf_put_loop(void *self, std::int64_t count, std::uint32_t &state)
{
    if (count <= 0) {
        streambuf_put_loop_epilogue();   // 0x004BD7A7
        return;
    }
    do {
        void **vbtable = *static_cast<void ***>(self);
        std::ptrdiff_t off = reinterpret_cast<std::ptrdiff_t>(vbtable[1]);
        char ch = *reinterpret_cast<char *>(static_cast<char *>(self) + off + 0x40);
        void *putArea = *reinterpret_cast<void **>(static_cast<char *>(self) + off + 0x38);
        std::int32_t *remaining = *reinterpret_cast<std::int32_t **>(static_cast<char *>(putArea) + 0x34);
        std::int32_t result;
        if (remaining != nullptr && *remaining > 0) {
            --*remaining;
            char **next = *reinterpret_cast<char **   *>(static_cast<char *>(putArea) + 0x24);
            char *slot = *next;
            *next = slot + 1;
            *slot = ch;
            result = static_cast<std::int32_t>(ch);
        } else {
            void **vt = *static_cast<void ***>(putArea);
            result = reinterpret_cast<std::int32_t (*)(void *, int)>(vt[3])(putArea, ch);
        }
        if (result == -1) {
            state |= 4u;
            streambuf_put_loop_epilogue();   // 0x004BD7A7
            return;
        }
        --count;
    } while (count > 0);
}
    }
}
