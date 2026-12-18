// clFlashFont.h - reconstructed from the lift (names LIKELY).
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
struct clFlashFont {
    uint32_t field_14; // +0x14
    uint8_t field_80; // +0x80
    uint8_t field_8C; // +0x8C
    uint32_t field_90; // +0x90
    uint32_t field_98; // +0x98
    float field_29C; // +0x29C
    float field_2A0; // +0x2A0
};
uint32_t clFlashFont__dtor_00A03C94(uint32_t self = 0);
uint32_t clFlashFont__vslot2_00A03C94(uint32_t self = 0);
template <typename... A> uint32_t bad_alloc__vtable_init_008905C0(A...);
template <typename... A> uint32_t clHudEffectMikeMessage__update(A...);
template <typename... A> uint32_t stl_std_map_get_or_insert(A...);
}
