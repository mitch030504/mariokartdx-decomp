#pragma once
#include "cont_common.h"
namespace mkdx {
    namespace stdx {
typedef std::int32_t HRESULT;
// The object the wrappers build and throw (the real name is _com_error,
// LIKELY).  Vtable 0x009B3380; the four words below are all the lifts touch.
struct com_error {
    void *vptr;               // +0x00  vtable 0x009B3380
    std::uint32_t hr;         // +0x04  HRESULT
    void *info;               // +0x08  error-info interface (slot 1 copies, slot 2 releases)
    void *source;             // +0x0C  freed through [0x9431D8]
};
// The object behind the wrappers' [ecx]: one COM interface pointer followed by
// the driver state the wrappers read and write.  Offsets are guest offsets.
struct com_object {
    void *inner;               // +0x00  COM interface pointer
    std::uint8_t pad04[0x288];  // +0x04
    std::uint32_t f28C;        // +0x28C
    std::uint32_t f290;        // +0x290
    std::uint8_t pad294[0x100]; // +0x294
    std::uint8_t f394;         // +0x394  enabled flag checked by every wrapper
    std::uint8_t pad395;       // +0x395
    std::uint8_t f396;         // +0x396
    std::uint8_t pad397[3];     // +0x397
    std::uint8_t f39A;         // +0x39A
    std::uint8_t f39B;         // +0x39B
    std::uint8_t pad39C[2];     // +0x39C
    std::uint16_t f39E;        // +0x39E
    std::uint16_t f3A0;        // +0x3A0
    std::uint16_t f3A2;        // +0x3A2
    std::uint16_t f3A4;        // +0x3A4
    std::uint8_t pad3A6[2];     // +0x3A6
    std::uint16_t f3A8;        // +0x3A8
    std::uint16_t f3AA;        // +0x3AA
    std::uint8_t pad3AC[0x14];  // +0x3AC
    std::uint32_t f3C0;        // +0x3C0
};
// The wrappers' this: a pointer to a com_object.
struct com_holder {
    com_object *p;            // +0x00
};
// Calls COM vtable slot `slotOffset` (a byte offset) on `iface`.  The slot
// signatures differ per wrapper, so the argument types are deduced.
template <typename... A>
inline HRESULT com_call(void *iface, std::uint32_t slotOffset, A... args)
{
    void **vtable = *reinterpret_cast<void ***>(iface);
    return reinterpret_cast<HRESULT (*)(void *, A...)>(vtable[slotOffset / 4])(iface, args...);
}
// Out-of-batch helpers.
extern void throw_exception_thunk(void *object, void *throwInfo); // 0x008C6E44 (`_CxxThrowException` shape)
extern int log_printf_va(int level, const void *tag, ...);        // 0x00830E90
extern void (*g_free_9431D8)(void *);                             // 0x009431D8
// In-batch functions, in VA order.
com_error *com_error_dtor_delete_0047D480(com_error *self, bool deleting); // 0x0047D480
com_error *com_error_copy_ctor_0047D4D0(com_error *self,
    const com_error *src);                                 // 0x0047D4D0
void com_error_dtor_0047D510(com_error *self);             // 0x0047D510
void com_check_hr_0047D540(std::uint32_t hr);              // 0x0047D540
int com_slot2C_log_00480280(com_holder *self);              // 0x00480280
bool com_slot88_00481340(com_object **ppself);              // 0x00481340
bool com_slot8C_00481460(com_holder *self);                 // 0x00481460
bool com_slotA4_00481590(com_holder *self);                 // 0x00481590
bool com_slotAC_004816C0(com_holder *self);                 // 0x004816C0
bool com_slotDC_004818F0(com_holder *self);                 // 0x004818F0
bool com_slotE0_00481A10(com_holder *self, com_holder *arg); // 0x00481A10
bool com_slot6C_00481B20(com_holder *self);                 // 0x00481B20
bool com_slot74_00481D60(com_holder *self);                 // 0x00481D60
bool com_slot7C_00481FB0(com_holder *self);                 // 0x00481FB0
bool com_slot80_004820D0(com_holder *self, std::uint8_t value); // 0x004820D0
bool com_slot98_004821F0(com_holder *self, void *arg);      // 0x004821F0
bool com_slotB8_00482410(com_holder *self, void *arg);      // 0x00482410
bool com_slotBC_00482520(com_holder *self);                 // 0x00482520
bool com_slotD0_00482640(com_holder *self, void *arg);      // 0x00482640
bool com_slotD4_00482750(com_holder *self);                 // 0x00482750
bool com_slotE4_00482980(com_holder *self);                 // 0x00482980
bool com_slotE8_00482AA0(com_holder *self, void *arg);      // 0x00482AA0
void com_raise_error_008C6870(std::uint32_t hr, void *info); // 0x008C6870
    }
}
