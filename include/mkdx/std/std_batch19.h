#pragma once
// ---------------------------------------------------------------------------
// std_batch19.h - std shapes of the cont-msg14 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// Only members the lifts reach are declared; // +0xNN is the guest byte offset
// the self-check resolves the reconstruction against.
// ---------------------------------------------------------------------------
#include <cstddef>
#include <cstdint>
#include "std_common.h"
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 005F4BA0 - range destructor over an array of 0x144-byte entries.  Each entry
// holds two Dinkum strings, at +0x00 and +0x1C (data/size/capacity at
// +0/+0x10/+0x14 of each).  The element's remaining bytes are never touched by
// the lift, so their role is not established.
// ---------------------------------------------------------------------------
// The Dinkum char-string shape (same layout as StringVal in std_batch6.h),
// repeated locally so this header does not pull the batch6 include chain.
struct StringPairString {
    union {
        char *_Ptr;                // +0x00  heap block when _Myres >= 0x10
        char _Buf[16];             // +0x00  short-string buffer
    } _Bx;
    std::uint32_t _Mysize;         // +0x10
    std::uint32_t _Myres;          // +0x14
};
struct StringPairEntry {
    StringPairString _First0;      // +0x00
    std::uint32_t _Unk18;          // +0x18  not touched by the lift
    StringPairString _Second1C;    // +0x1C
    char _Reserved34[0x144 - 0x34]; // +0x34  not touched by the lift
};
// Destroys [first, last): `first` arrives in eax, `last` is the stack argument.
void std_string_pair_array_dtor_005F4BA0(StringPairEntry *first,
                                         StringPairEntry *last);
    }
}
