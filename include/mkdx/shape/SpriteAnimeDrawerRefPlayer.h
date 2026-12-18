// SpriteAnimeDrawerRefPlayer.h - reconstructed from the lift (names LIKELY).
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
struct SpriteAnimeDrawerRefPlayer {
    uint32_t field_04; // +0x04
    uint32_t field_08; // +0x08
    uint32_t field_0C; // +0x0C
};
extern uint32_t g_8F3468; // 0x8F3468
extern uint32_t g_943480; // 0x943480
extern uint32_t g_A143B8; // 0xA143B8
extern uint32_t g_A1452C; // 0xA1452C
extern uint32_t g_A57ABC; // 0xA57ABC
extern uint32_t g_EAF02C; // 0xEAF02C
uint32_t SpriteAnimeDrawerRefPlayer__helper_00882F00(uint32_t self = 0);
uint32_t SpriteAnimeDrawerRefPlayer__vtable_init_00883930(uint32_t arg0 = 0, uint32_t arg1 = 0, uint32_t arg2 = 0, uint32_t arg3 = 0, uint32_t arg4 = 0);
uint32_t SpriteAnimeDrawerRefPlayer__dtor_delete_00A1452C(uint32_t self = 0, uint32_t arg0 = 0);
uint32_t SpriteAnimeDrawerRefPlayer__dtor_00A1452C(uint32_t arg0 = 0);
uint32_t SpriteAnimeDrawerRefPlayer__helper_0088A7A0(uint32_t arg0 = 0, uint32_t arg1 = 0, uint32_t arg2 = 0);
template <typename... A> uint32_t __builtin_isnan(A...);
template <typename... A> uint32_t crt_refcount_release_small(A...);
template <typename... A> uint32_t flags_logicz(A...);
template <typename... A> uint32_t registration(A...);
}
