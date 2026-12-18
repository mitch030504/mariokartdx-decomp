// clDriverMotionState_Hit.h - reconstructed from the lift (names LIKELY).
// Target: MK_AGP3_FINAL.exe v1.18.16. Method: pilot/METHOD.md.
#pragma once

#include <cstdint>

namespace mkdx {

typedef uintptr_t (*GuestFn0)();
typedef uintptr_t (*GuestFn1)(uintptr_t);
typedef uintptr_t (*GuestFn2)(uintptr_t, uintptr_t);
typedef uintptr_t (*GuestFn3)(uintptr_t, uintptr_t, uintptr_t);
typedef uintptr_t (*GuestFn4)(uintptr_t, uintptr_t, uintptr_t, uintptr_t);
typedef uintptr_t (*GuestFn5)(uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t);
typedef uintptr_t (*GuestFn6)(uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t);
typedef uintptr_t (*GuestFn7)(uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t);
typedef uintptr_t (*GuestFn8)(uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t);
typedef uintptr_t (*GuestFn9)(uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t);
typedef uintptr_t (*GuestFn10)(uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t);
typedef uintptr_t (*GuestFn11)(uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t);
typedef uintptr_t (*GuestFn12)(uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t);
typedef uintptr_t (*GuestFn13)(uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t);
typedef uintptr_t (*GuestFn14)(uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t);
typedef uintptr_t (*GuestFn15)(uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t);
typedef uintptr_t (*GuestFn16)(uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t);

struct clDriverMotionState_Hit {
};

extern uint32_t g_67EF60; // 0x67EF60
extern uint32_t g_67EF74; // 0x67EF74
extern uint32_t g_67EF88; // 0x67EF88
extern uint32_t g_992668; // 0x992668
extern uint32_t g_9C2EA0; // 0x9C2EA0
extern uint32_t g_A17880; // 0xA17880
extern uint32_t g_A17898; // 0xA17898

uint32_t clDriverMotionState_Hit__vtable_init_0067E410(...);
uint32_t clDriverMotionState_Hit_table_dispatch_0067ECF0(uint32_t arg0 = 0);
template <typename... A> uint32_t __builtin_isnan(A...);
template <typename... A> uint32_t clMakeCarBase__set_anchor_5dword(A...);
template <typename... A> uint32_t clMakeCarBase__state_predicate(A...);
template <typename... A> uint32_t crt_operator_new(A...);

} // namespace mkdx
