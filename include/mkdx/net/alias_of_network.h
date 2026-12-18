#pragma once
// alias_of_network - ICF aliases of network helpers (symbol-map bucket,
// 2 functions).
#include "mkdx/net/net_globals.h"
namespace mkdx {
    namespace net {
// Intrusive list head: a sentinel node at +0x4 and a count at +0x8.
struct NetworkListNode {
    NetworkListNode *prev;   // +0x0
    NetworkListNode *next;   // +0x4
    NetworkListNode *self;   // +0x8
};
class NetworkListHead {
public:
    void Reset();

    uint32_t field_00;        // +0x0
    NetworkListNode *head;    // +0x4 sentinel node
    uint32_t count;           // +0x8
};
// Object with a large field block forwarded to 0x005BB770.
class NetworkCallbackObject {
public:
    void Forward(float value);

    uint32_t field_04;  // +0x4
    uint32_t field_08;  // +0x8
    uint32_t field_18;  // +0x18
    uint32_t field_20;  // +0x20
    uint32_t field_24;  // +0x24
    uint32_t field_28;  // +0x28
    uint32_t field_50;  // +0x50
};
    }
}
