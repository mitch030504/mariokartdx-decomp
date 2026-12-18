#pragma once
// ---------------------------------------------------------------------------
// msg_batch60.h - msg slice of the cont-msg16 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// Only members the lifts reach are declared; // +0xNN is the guest byte offset.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 007A67F0 - two-level selector dispatch.  The object (edx) points at an owner
// whose sub-object at +0x58 carries a slot at +0x14; the slot is called with
// (&sub-object, global, constant) for each (selector, sub-selector) pair.
// ---------------------------------------------------------------------------
class SelectorObject {
public:
    void *_Field0;          // +0x00  owner pointer (read with no displacement)
    char _Reserved04[0x10];  // +0x04
    std::uint32_t _Field14;  // +0x14  sub-selector
};
class DispatchTarget58 {
public:
    char _Reserved00[0x14]; // +0x00
    void (*_Slot14)(void *self, std::uintptr_t item,
                    std::uint32_t value);                // +0x14
};
class DispatchOwner58 {
public:
    char _Reserved00[0x58]; // +0x00
    DispatchTarget58 *_Target58; // +0x58  object with a slot at +0x14
};
// Globals passed as the second slot argument (roles not established).
extern void *g_ptrA9C734;                                // 0x00A9C734
extern void *g_ptrA9C738;                                // 0x00A9C738
extern void *g_ptrA9C73C;                                // 0x00A9C73C
extern void *g_ptrA9C740;                                // 0x00A9C740
extern void *g_ptrA9C714;                                // 0x00A9C714
extern void *g_ptrA9C718;                                // 0x00A9C718
void selector_slot_dispatch_007A67F0(std::uint32_t selector,
                                     SelectorObject *object);
    }
}
#pragma pack(pop)
