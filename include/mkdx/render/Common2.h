#pragma once
// Shared layouts for the second render continuation (B12-render, render group).
// Every member carries its guest offset; names without proof are marked LIKELY.
#include <stdint.h>
namespace render {
// 20-byte record appended by AppendRecord20 (0x004032E0). The lift writes one
// dword key followed by four floats; the (0,0,1,1) tail is an opaque RGBA.
struct Record20 {
    uint32_t key;      // +0x00
    float    rgba0;    // +0x04
    float    rgba1;    // +0x08
    float    rgba2;    // +0x0C
    float    rgba3;    // +0x10
};
// The +0x70 member of Record20Sink: a vtable object owning the record array.
struct Record20List {
    void*    vtable;   // +0x00
    uint8_t  pad04[0x18]; // +0x04
    Record20* records; // +0x1C
};
// The [ebp+8] object of AppendRecord20. Identity not established; it owns the
// record list at +0x70 and is passed back into the list's vtable slot +0x24.
struct Record20Sink {
    uint8_t      pad00[8];  // +0x00
    void*        owner;    // +0x08
    uint8_t      pad0C[0x64]; // +0x0C
    Record20List* records; // +0x70
};
// Float range search (0x004C22B0): binary search over a sorted float array.
// No fields are touched; the range travels in EAX (first) and ECX (last).
}
