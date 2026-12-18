// motion.h - reconstructed from the lift (names LIKELY).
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
struct motion {
    uint8_t field_04; // +0x04
    float field_10; // +0x10
    float field_1C; // +0x1C
    float field_20; // +0x20
    float field_24; // +0x24
    uint32_t field_28; // +0x28
    float field_2C; // +0x2C
};
uint32_t motion_pose_to_int_00856C30(uint32_t self = 0);
template <typename... A> uint32_t crt_ftol2(A...);
}
