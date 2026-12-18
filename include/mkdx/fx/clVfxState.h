// clVfxState.h - fx batch B14-fx continuation (cont-particles), group `clVfxState`.
// No clVfxState entry exists in the corpus; only the offsets the lift proves
// are modelled here (marked LIKELY).
#pragma once

#include "types.h"

namespace mkdx::fx {

// LIKELY view of the state object managed by 0x005E2560: a polymorphic
// resource pointer plus a linked range and the state machine value.
struct clVfxState {
    void *object_00;            // +0x0  polymorphic object
    uint8_t _reserved_04[0x10];  // +0x4..0x14
    void **begin_14;            // +0x14
    void **end_18;              // +0x18
    uint8_t _reserved_1C[0x8];   // +0x1C..0x24
    uint32_t field_24;           // +0x24
    uint32_t state_28;          // +0x28 state machine value
};

// The object pointed to by clVfxState::object_00.
struct clVfxStateObject {
    void *vtable;  // +0x0
};

// String-shaped fields of that object as read at [obj+0x30] / [obj+0x44].
struct clVfxStateName {
    uint8_t _reserved_00[0x30];  // +0x0..0x30
    void *data_30;              // +0x30
    uint8_t _reserved_34[0x10];  // +0x34..0x44
    uint32_t capacity_44;       // +0x44 compared against 8 (SSO threshold)
};

inline void *clVfxStateCallSlot1(clVfxStateObject *object)
{
    using Fn = void *(*)(clVfxStateObject *);
    return reinterpret_cast<Fn>(reinterpret_cast<void **>(object->vtable)[1])(object);
}

inline void clVfxStateCallSlot0(clVfxStateObject *object, uintptr_t arg)
{
    using Fn = void (*)(clVfxStateObject *, uintptr_t);
    reinterpret_cast<Fn>(reinterpret_cast<void **>(object->vtable)[0])(object, arg);
}

uint32_t clVfxState__load_and_register(clVfxState *self);  // 005E2560

} // namespace mkdx::fx
