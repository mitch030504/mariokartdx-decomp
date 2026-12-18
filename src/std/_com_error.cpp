#include "_com_error.h"
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// The com_error object itself (vtable 0x009B3380).
// ---------------------------------------------------------------------------
// Scalar deleting destructor of com_error: releases the info interface
// (vtable slot 2), frees the source pointer, and when deleting accounts the
// block and calls the operator delete.  ret 4.
// @lift 0047D480
// @delegated 0x8 (vtable slot offsets and com_object fields read through this after it is reloaded)
// @this ecx   (copied to esi)
// @class com_error
// @branches 3
// @indirect 3   ([ecx+8], [0x9431D8], [0x943480])
// @extra 0x00,0x08,0x0C (accessed through esi = ecx after the prologue)
com_error *com_error_dtor_delete_0047D480(com_error *self, bool deleting)
{
    void *info = self->info;                               // +0x08
    self->vptr = reinterpret_cast<void *>(0x009B3380);     // +0x00
    if (info != nullptr) {
        void **vtable = *reinterpret_cast<void ***>(info);
        reinterpret_cast<void (*)(void *)>(vtable[2])(info); // call [ecx+8]
    }
    void *source = self->source;                           // +0x0C
    if (source != nullptr)
        g_free_9431D8(source);                             // call [0x9431D8]
    if (deleting) {                                       // test byte [ebp+8], 1
        g_liveBlockCount -= 1;                             // sub [0xEAF02C], eax
        g_opDelete(self);                                 // call [0x943480]
    }
    return self;
}
// Copy constructor: copies the HRESULT and the info pointer, AddRefs the
// info (vtable slot 1) and clears the source.  ret 4.
// @lift 0047D4D0
// @delegated 0x4 (vtable slot offsets and com_object fields read through this after it is reloaded)
// @this ecx   (copied to esi)
// @class com_error
// @branches 1
// @indirect 1   ([ecx+4])
// @extra 0x00,0x04,0x08,0x0C (accessed through esi = ecx)
com_error *com_error_copy_ctor_0047D4D0(com_error *self, const com_error *src)
{
    self->vptr = reinterpret_cast<void *>(0x009B3380);     // +0x00
    self->hr = src->hr;                                   // [eax+4]
    void *info = src->info;                               // [eax+8]
    self->info = info;                                    // +0x08
    self->source = nullptr;                               // +0x0C
    if (info != nullptr) {
        void **vtable = *reinterpret_cast<void ***>(info);
        reinterpret_cast<void (*)(void *)>(vtable[1])(info); // call [ecx+4]
    }
    return self;
}
// Destructor: releases the info interface (vtable slot 2) and frees the
// source pointer.
// @lift 0047D510
// @delegated 0x8 (vtable slot offsets and com_object fields read through this after it is reloaded)
// @this ecx   (copied to esi)
// @class com_error
// @branches 2
// @indirect 2   ([ecx+8], [0x9431D8])
// @extra 0x00,0x08,0x0C (accessed through esi = ecx)
void com_error_dtor_0047D510(com_error *self)
{
    void *info = self->info;                               // +0x08
    self->vptr = reinterpret_cast<void *>(0x009B3380);     // +0x00
    if (info != nullptr) {
        void **vtable = *reinterpret_cast<void ***>(info);
        reinterpret_cast<void (*)(void *)>(vtable[2])(info); // call [ecx+8]
    }
    void *source = self->source;                           // +0x0C
    if (source != nullptr)
        g_free_9431D8(source);                             // call [0x9431D8]
}
// Throws com_error when the HRESULT delivered in eax is negative (the helper
// takes its argument in eax, not on the stack).
// @lift 0047D540
// @this -
// @branches 1
// @indirect 0
void com_check_hr_0047D540(std::uint32_t hr)
{
    if (static_cast<std::int32_t>(hr) < 0) {               // jge skips the throw
        com_error err;
        err.vptr = reinterpret_cast<void *>(0x009B3380);
        err.hr = hr;
        err.info = nullptr;
        err.source = nullptr;
        throw_exception_thunk(&err, reinterpret_cast<void *>(0x00A32708)); // 0x008C6E44
    }
}
// ---------------------------------------------------------------------------
// Driver-interface wrappers.  Each one guards on the driver object, calls one
// COM vtable slot and throws com_error on a failed HRESULT.  Their SEH prologs
// (handler address and cookie 0x00A57ABC) are compiler scaffolding and are not
// reproduced; the shared tail blocks are named in each comment instead.
// ---------------------------------------------------------------------------
// Queries slot 0x2C into a word, logs it, and when that succeeded and the
// object is enabled, queries slot 0x24; a value of 3 there triggers
// slot 0x28(1).  Returns the first query's value.
// @lift 00480280
// @this edi   (the holder arrives in edi - not the usual thiscall register)
// @class com_holder
// @branches 4
// @indirect 3   ([ecx+0x2C], [ecx+0x24], [edx+0x28])
// @extra 0x00 (the com_object pointer at [edi] is dereferenced immediately)
int com_slot2C_log_00480280(com_holder *self)
{
    std::uint32_t value = 0;                               // [ebp-4]
    HRESULT hr = com_call(self->p->inner, 0x2C, &value);   // call [ecx+0x2C]
    log_printf_va(3, reinterpret_cast<const void *>(0x009B324C),
                  value);                                 // 0x00830E90
    if (hr >= 0 && self->p->f394 != 0) {                    // jge, cmp byte [eax+0x394]
        std::uint32_t state = 0;                           // [ebp-8]
        com_call(self->p->inner, 0x24, &state);            // call [ecx+0x24]
        if (state == 3) {                                  // cmp [ebp-8], 3
            HRESULT hr3 = com_call(self->p->inner, 0x28, 1); // call [edx+0x28]
            if (hr3 < 0) {
                com_error err;
                err.vptr = reinterpret_cast<void *>(0x009B3380);
                err.hr = static_cast<std::uint32_t>(hr3);
                err.info = nullptr;
                err.source = nullptr;
                throw_exception_thunk(&err, reinterpret_cast<void *>(0x00A32708)); // 0x008C6E44
            }
        }
    }
    return static_cast<int>(value);                        // mov eax, [ebp-4]
}
// Clears the +0x39B byte, calls slot 0x88 with 0 and logs the outcome.
// @lift 00481340
// @this -   (the holder arrives by pointer on the stack; ecx is unused)
// @branches 1
// @indirect 1   ([ecx+0x88])
bool com_slot88_00481340(com_object **ppself)
{
    com_object *p = *ppself;                               // [ebp+8] -> [eax]
    if (p == nullptr || p->inner == nullptr)               // cmp [ecx+0x394], 0 / cmp [ecx], 0
        return false;                                     // jmp sub_481440(...)
    p->f39B = 0;                                          // [ecx+0x39B] = 0
    HRESULT hr = com_call(p->inner, 0x88, 0);              // call [ecx+0x88]
    if (hr < 0) {
        com_error err;
        err.vptr = reinterpret_cast<void *>(0x009B3380);
        err.hr = static_cast<std::uint32_t>(hr);
        err.info = nullptr;
        err.source = nullptr;
        throw_exception_thunk(&err, reinterpret_cast<void *>(0x00A32708)); // 0x008C6E44
    }
    log_printf_va(3, reinterpret_cast<const void *>(0x009B332C), 0); // 0x00830E90
    return true;                                          // jmp sub_481442(...)
}
// Calls slot 0x8C into a word, copies +0x3A8 to +0x3AA and stores the result
// in +0x3A8.
// @lift 00481460
// @delegated 0x8c 0x3a8 0x3aa (vtable slot offsets and com_object fields read through this after it is reloaded)
// @this ecx   (copied to esi)
// @class com_holder
// @branches 1
// @indirect 1   ([ecx+0x8C])
// @extra 0x00 (the com_object pointer at [ecx] is reached through esi)
bool com_slot8C_00481460(com_holder *self)
{
    if (self->p == nullptr || self->p->inner == nullptr)
        return false;                                     // jmp sub_481567(...)
    std::uint16_t value;                                   // [ebp-0x38]
    HRESULT hr = com_call(self->p->inner, 0x8C, &value);   // call [ecx+0x8C]
    self->p->f3AA = self->p->f3A8;                         // mov dx, [ecx+0x3A8]; mov [ecx+0x3AA], dx
    self->p->f3A8 = value;                                 // mov [esi+0x3A8], cx
    if (hr < 0) {
        com_error err;
        err.vptr = reinterpret_cast<void *>(0x009B3380);
        err.hr = static_cast<std::uint32_t>(hr);
        err.info = nullptr;
        err.source = nullptr;
        throw_exception_thunk(&err, reinterpret_cast<void *>(0x00A32708)); // 0x008C6E44
    }
    return true;                                          // jmp sub_481569(...)
}
// Calls slot 0xA4 into a word; when +0x3C0 is not 3 it becomes
// (value != 1) + 1.
// @lift 00481590
// @delegated 0xa4 (vtable slot offsets and com_object fields read through this after it is reloaded)
// @this ecx   (copied to esi)
// @class com_holder
// @branches 2
// @indirect 1   ([ecx+0xA4])
// @extra 0x00 (the com_object pointer at [ecx] is reached through esi)
bool com_slotA4_00481590(com_holder *self)
{
    if (self->p == nullptr || self->p->inner == nullptr)
        return false;                                     // jmp sub_481696(...)
    std::uint16_t value = 0;                               // [ebp-0x38] = 0
    HRESULT hr = com_call(self->p->inner, 0xA4, &value);   // call [ecx+0xA4]
    if (hr < 0) {
        com_error err;
        err.vptr = reinterpret_cast<void *>(0x009B3380);
        err.hr = static_cast<std::uint32_t>(hr);
        err.info = nullptr;
        err.source = nullptr;
        throw_exception_thunk(&err, reinterpret_cast<void *>(0x00A32708)); // 0x008C6E44
    }
    if (self->p->f3C0 != 3)                                // cmp [esi+0x3C0], 3
        self->p->f3C0 = static_cast<std::uint32_t>(value != 1) + 1;
    return true;                                          // jmp sub_481698(...)
}
// Calls slot 0xAC into a word and stores it in +0x39E.
// @lift 004816C0
// @delegated 0xac (vtable slot offsets and com_object fields read through this after it is reloaded)
// @this ecx   (copied to esi)
// @class com_holder
// @branches 1
// @indirect 1   ([ecx+0xAC])
// @extra 0x00 (the com_object pointer at [ecx] is reached through esi)
bool com_slotAC_004816C0(com_holder *self)
{
    if (self->p == nullptr || self->p->inner == nullptr)
        return false;                                     // jmp sub_4817B7(...)
    std::uint16_t value;                                   // [ebp-0x38]
    HRESULT hr = com_call(self->p->inner, 0xAC, &value);   // call [ecx+0xAC]
    self->p->f39E = value;                                 // mov [esi+0x39E], cx
    if (hr < 0) {
        com_error err;
        err.vptr = reinterpret_cast<void *>(0x009B3380);
        err.hr = static_cast<std::uint32_t>(hr);
        err.info = nullptr;
        err.source = nullptr;
        throw_exception_thunk(&err, reinterpret_cast<void *>(0x00A32708)); // 0x008C6E44
    }
    return true;                                          // jmp sub_4817B9(...)
}
// Calls slot 0xDC into a word and stores it in +0x3A4.
// @lift 004818F0
// @delegated 0xdc (vtable slot offsets and com_object fields read through this after it is reloaded)
// @this ecx   (copied to esi)
// @class com_holder
// @branches 1
// @indirect 1   ([ecx+0xDC])
// @extra 0x00 (the com_object pointer at [ecx] is reached through esi)
bool com_slotDC_004818F0(com_holder *self)
{
    if (self->p == nullptr || self->p->inner == nullptr)
        return false;                                     // jmp sub_4819E7(...)
    std::uint16_t value;                                   // [ebp-0x38]
    HRESULT hr = com_call(self->p->inner, 0xDC, &value);   // call [ecx+0xDC]
    self->p->f3A4 = value;                                 // mov [esi+0x3A4], cx
    if (hr < 0) {
        com_error err;
        err.vptr = reinterpret_cast<void *>(0x009B3380);
        err.hr = static_cast<std::uint32_t>(hr);
        err.info = nullptr;
        err.source = nullptr;
        throw_exception_thunk(&err, reinterpret_cast<void *>(0x00A32708)); // 0x008C6E44
    }
    return true;                                          // jmp sub_4819E9(...)
}
// Calls slot 0xE0 with the wrapper's own address and stores its low word in
// +0x3A4.
// @lift 00481A10
// @delegated 0xe0 (vtable slot offsets and com_object fields read through this after it is reloaded)
// @this ecx   (copied to edi; the second argument arrives in edx)
// @class com_holder
// @branches 1
// @indirect 1   ([ecx+0xE0])
// @extra 0x00 (the com_object pointer at [ecx] is reached through edi)
bool com_slotE0_00481A10(com_holder *self, com_holder *arg)
{
    if (arg->p == nullptr || arg->p->inner == nullptr)
        return false;                                     // jmp sub_481AFF(...)
    HRESULT hr = com_call(arg->p->inner, 0xE0, self);      // push edi; call [ecx+0xE0]
    arg->p->f3A4 = static_cast<std::uint16_t>(
        reinterpret_cast<std::uintptr_t>(self));           // mov [esi+0x3A4], di
    if (hr < 0) {
        com_error err;
        err.vptr = reinterpret_cast<void *>(0x009B3380);
        err.hr = static_cast<std::uint32_t>(hr);
        err.info = nullptr;
        err.source = nullptr;
        throw_exception_thunk(&err, reinterpret_cast<void *>(0x00A32708)); // 0x008C6E44
    }
    return true;                                          // jmp sub_481B01(...)
}
// Calls slot 0x6C into a word, stores it in +0x28C and logs it.
// @lift 00481B20
// @delegated 0x6c (vtable slot offsets and com_object fields read through this after it is reloaded)
// @this ecx   (copied to esi)
// @class com_holder
// @branches 1
// @indirect 1   ([ecx+0x6C])
// @extra 0x00 (the com_object pointer at [ecx] is reached through esi)
bool com_slot6C_00481B20(com_holder *self)
{
    if (self->p == nullptr || self->p->inner == nullptr)
        return false;                                     // jmp sub_481C2D(...)
    std::uint32_t value = 0;                               // [ebp-0x38] = 0
    HRESULT hr = com_call(self->p->inner, 0x6C, &value);   // call [ecx+0x6C]
    if (hr < 0) {
        com_error err;
        err.vptr = reinterpret_cast<void *>(0x009B3380);
        err.hr = static_cast<std::uint32_t>(hr);
        err.info = nullptr;
        err.source = nullptr;
        throw_exception_thunk(&err, reinterpret_cast<void *>(0x00A32708)); // 0x008C6E44
    }
    self->p->f28C = value;                                 // mov [eax+0x28C], edx
    log_printf_va(3, reinterpret_cast<const void *>(0x009B3350),
                  self->p->f28C);                         // 0x00830E90
    return true;                                          // jmp sub_481C2F(...)
}
// Calls slot 0x74 into a word, stores it in +0x290 and logs it.
// @lift 00481D60
// @this ecx   (copied to esi)
// @class com_holder
// @branches 1
// @indirect 1   ([edx+0x74])
// @extra 0x00 (the com_object pointer at [ecx] is reached through esi)
bool com_slot74_00481D60(com_holder *self)
{
    if (self->p == nullptr || self->p->inner == nullptr)
        return false;                                     // jmp sub_481E73(...)
    std::uint32_t value = self->p->f290;                   // [ebp-0x38] = [eax+0x290]
    HRESULT hr = com_call(self->p->inner, 0x74, &value);   // call [edx+0x74]
    if (hr < 0) {
        com_error err;
        err.vptr = reinterpret_cast<void *>(0x009B3380);
        err.hr = static_cast<std::uint32_t>(hr);
        err.info = nullptr;
        err.source = nullptr;
        throw_exception_thunk(&err, reinterpret_cast<void *>(0x00A32708)); // 0x008C6E44
    }
    self->p->f290 = value;                                 // mov [eax+0x290], ecx
    log_printf_va(3, reinterpret_cast<const void *>(0x009B335C),
                  self->p->f290);                         // 0x00830E90
    return true;                                          // jmp sub_481E75(...)
}
// Calls slot 0x7C into a word and sets +0x39A to (value == 1).
// @lift 00481FB0
// @delegated 0x7c 0x39a (vtable slot offsets and com_object fields read through this after it is reloaded)
// @this ecx   (copied to esi)
// @class com_holder
// @branches 1
// @indirect 1   ([ecx+0x7C])
// @extra 0x00 (the com_object pointer at [ecx] is reached through esi)
bool com_slot7C_00481FB0(com_holder *self)
{
    if (self->p == nullptr || self->p->inner == nullptr)
        return false;                                     // jmp sub_4820A9(...)
    std::uint16_t value;                                   // [ebp-0x38]
    HRESULT hr = com_call(self->p->inner, 0x7C, &value);   // call [ecx+0x7C]
    if (hr < 0) {
        com_error err;
        err.vptr = reinterpret_cast<void *>(0x009B3380);
        err.hr = static_cast<std::uint32_t>(hr);
        err.info = nullptr;
        err.source = nullptr;
        throw_exception_thunk(&err, reinterpret_cast<void *>(0x00A32708)); // 0x008C6E44
    }
    self->p->f39A = (value == 1);                          // cmp [ebp-0x38], ax; sete dl
    return true;                                          // jmp sub_4820AB(...)
}
// Calls slot 0x80 with the zero-extended byte argument and stores that byte
// in +0x39A.
// @lift 004820D0
// @delegated 0x80 (vtable slot offsets and com_object fields read through this after it is reloaded)
// @this ecx   (copied to esi)
// @class com_holder
// @branches 1
// @indirect 1   ([ecx+0x80])
// @extra 0x00 (the com_object pointer at [ecx] is reached through esi)
bool com_slot80_004820D0(com_holder *self, std::uint8_t value)
{
    if (self->p == nullptr || self->p->inner == nullptr)
        return false;                                     // jmp sub_4821CA(...)
    HRESULT hr = com_call(self->p->inner, 0x80,
                          static_cast<std::uint16_t>(value)); // call [ecx+0x80]
    self->p->f39A = value;                                 // mov [esi+0x39A], bl
    if (hr < 0) {
        com_error err;
        err.vptr = reinterpret_cast<void *>(0x009B3380);
        err.hr = static_cast<std::uint32_t>(hr);
        err.info = nullptr;
        err.source = nullptr;
        throw_exception_thunk(&err, reinterpret_cast<void *>(0x00A32708)); // 0x008C6E44
    }
    return true;                                          // jmp sub_4821CC(...)
}
// Calls slot 0x98 with the caller's argument.
// @lift 004821F0
// @delegated 0x98 0x394 (vtable slot offsets and com_object fields read through this after it is reloaded)
// @this ecx   (copied to eax/ecx)
// @class com_holder
// @branches 1
// @indirect 1   ([ecx+0x98])
// @extra 0x00 (the com_object pointer at [ecx] is dereferenced immediately)
bool com_slot98_004821F0(com_holder *self, void *arg)
{
    if (self->p == nullptr || self->p->inner == nullptr)
        return false;                                     // jmp sub_4822DA(...)
    HRESULT hr = com_call(self->p->inner, 0x98, arg);      // call [ecx+0x98]
    if (hr < 0) {
        com_error err;
        err.vptr = reinterpret_cast<void *>(0x009B3380);
        err.hr = static_cast<std::uint32_t>(hr);
        err.info = nullptr;
        err.source = nullptr;
        throw_exception_thunk(&err, reinterpret_cast<void *>(0x00A32708)); // 0x008C6E44
    }
    return true;                                          // jmp sub_4822DC(...)
}
// Calls slot 0xB8 with the caller's argument.
// @lift 00482410
// @delegated 0xb8 0x394 (vtable slot offsets and com_object fields read through this after it is reloaded)
// @this ecx   (copied to eax/ecx)
// @class com_holder
// @branches 1
// @indirect 1   ([ecx+0xB8])
// @extra 0x00 (the com_object pointer at [ecx] is dereferenced immediately)
bool com_slotB8_00482410(com_holder *self, void *arg)
{
    if (self->p == nullptr || self->p->inner == nullptr)
        return false;                                     // jmp sub_4824FA(...)
    HRESULT hr = com_call(self->p->inner, 0xB8, arg);      // call [ecx+0xB8]
    if (hr < 0) {
        com_error err;
        err.vptr = reinterpret_cast<void *>(0x009B3380);
        err.hr = static_cast<std::uint32_t>(hr);
        err.info = nullptr;
        err.source = nullptr;
        throw_exception_thunk(&err, reinterpret_cast<void *>(0x00A32708)); // 0x008C6E44
    }
    return true;                                          // jmp sub_4824FC(...)
}
// Calls slot 0xBC with +0x3A0 and stores the result back in +0x3A0.
// @lift 00482520
// @this ecx   (copied to esi)
// @class com_holder
// @branches 1
// @indirect 1   ([edx+0xBC])
// @extra 0x00 (the com_object pointer at [ecx] is reached through esi)
bool com_slotBC_00482520(com_holder *self)
{
    if (self->p == nullptr || self->p->inner == nullptr)
        return false;                                     // jmp sub_48261E(...)
    std::uint32_t value = self->p->f3A0;                   // [ebp-0x38] = [eax+0x3A0]
    HRESULT hr = com_call(self->p->inner, 0xBC, value, &value); // call [edx+0xBC]
    self->p->f3A0 = static_cast<std::uint16_t>(value);     // mov [esi+0x3A0], cx
    if (hr < 0) {
        com_error err;
        err.vptr = reinterpret_cast<void *>(0x009B3380);
        err.hr = static_cast<std::uint32_t>(hr);
        err.info = nullptr;
        err.source = nullptr;
        throw_exception_thunk(&err, reinterpret_cast<void *>(0x00A32708)); // 0x008C6E44
    }
    return true;                                          // jmp sub_482620(...)
}
// Calls slot 0xD0 with the caller's argument.
// @lift 00482640
// @delegated 0xd0 0x394 (vtable slot offsets and com_object fields read through this after it is reloaded)
// @this ecx   (copied to eax/ecx)
// @class com_holder
// @branches 1
// @indirect 1   ([ecx+0xD0])
// @extra 0x00 (the com_object pointer at [ecx] is dereferenced immediately)
bool com_slotD0_00482640(com_holder *self, void *arg)
{
    if (self->p == nullptr || self->p->inner == nullptr)
        return false;                                     // jmp sub_48272A(...)
    HRESULT hr = com_call(self->p->inner, 0xD0, arg);      // call [ecx+0xD0]
    if (hr < 0) {
        com_error err;
        err.vptr = reinterpret_cast<void *>(0x009B3380);
        err.hr = static_cast<std::uint32_t>(hr);
        err.info = nullptr;
        err.source = nullptr;
        throw_exception_thunk(&err, reinterpret_cast<void *>(0x00A32708)); // 0x008C6E44
    }
    return true;                                          // jmp sub_48272C(...)
}
// Calls slot 0xD4 with +0x3A2 and stores the result back in +0x3A2.
// @lift 00482750
// @this ecx   (copied to esi)
// @class com_holder
// @branches 1
// @indirect 1   ([edx+0xD4])
// @extra 0x00 (the com_object pointer at [ecx] is reached through esi)
bool com_slotD4_00482750(com_holder *self)
{
    if (self->p == nullptr || self->p->inner == nullptr)
        return false;                                     // jmp sub_48284E(...)
    std::uint32_t value = self->p->f3A2;                   // [ebp-0x38] = [eax+0x3A2]
    HRESULT hr = com_call(self->p->inner, 0xD4, value, &value); // call [edx+0xD4]
    self->p->f3A2 = static_cast<std::uint16_t>(value);     // mov [esi+0x3A2], cx
    if (hr < 0) {
        com_error err;
        err.vptr = reinterpret_cast<void *>(0x009B3380);
        err.hr = static_cast<std::uint32_t>(hr);
        err.info = nullptr;
        err.source = nullptr;
        throw_exception_thunk(&err, reinterpret_cast<void *>(0x00A32708)); // 0x008C6E44
    }
    return true;                                          // jmp sub_482850(...)
}
// Calls slot 0xE4 seeded with +0x396 and sets +0x396 to (value == 1).
// @lift 00482980
// @delegated 0xe4 (vtable slot offsets and com_object fields read through this after it is reloaded)
// @this ecx   (copied to esi)
// @class com_holder
// @branches 1
// @indirect 1   ([ecx+0xE4])
// @extra 0x00 (the com_object pointer at [ecx] is reached through esi)
bool com_slotE4_00482980(com_holder *self)
{
    if (self->p == nullptr || self->p->inner == nullptr)
        return false;                                     // jmp sub_482A81(...)
    std::uint32_t value = self->p->f396;                   // movzx edx, byte [eax+0x396]
    HRESULT hr = com_call(self->p->inner, 0xE4, &value);   // call [ecx+0xE4]
    self->p->f396 = (value == 1);                          // cmp [ebp-0x38], 1; sete cl
    if (hr < 0) {
        com_error err;
        err.vptr = reinterpret_cast<void *>(0x009B3380);
        err.hr = static_cast<std::uint32_t>(hr);
        err.info = nullptr;
        err.source = nullptr;
        throw_exception_thunk(&err, reinterpret_cast<void *>(0x00A32708)); // 0x008C6E44
    }
    return true;                                          // jmp sub_482A83(...)
}
// Calls slot 0xE8 with the caller's argument.
// @lift 00482AA0
// @delegated 0xe8 0x394 (vtable slot offsets and com_object fields read through this after it is reloaded)
// @this ecx   (copied to eax/ecx)
// @class com_holder
// @branches 1
// @indirect 1   ([ecx+0xE8])
// @extra 0x00 (the com_object pointer at [ecx] is dereferenced immediately)
bool com_slotE8_00482AA0(com_holder *self, void *arg)
{
    if (self->p == nullptr || self->p->inner == nullptr)
        return false;                                     // jmp sub_482B8A(...)
    HRESULT hr = com_call(self->p->inner, 0xE8, arg);      // call [ecx+0xE8]
    if (hr < 0) {
        com_error err;
        err.vptr = reinterpret_cast<void *>(0x009B3380);
        err.hr = static_cast<std::uint32_t>(hr);
        err.info = nullptr;
        err.source = nullptr;
        throw_exception_thunk(&err, reinterpret_cast<void *>(0x00A32708)); // 0x008C6E44
    }
    return true;                                          // jmp sub_482B8C(...)
}
// ---------------------------------------------------------------------------
// Free helpers.
// ---------------------------------------------------------------------------
// Raises a com_error for an HRESULT with an optional error-info pointer: the
// temporary is {vtable, hr, info, 0} and is passed to the throw thunk, which
// never returns (the int3 after it is unreachable padding).
// @lift 008C6870
// @this -
// @branches 0
// @indirect 0
void com_raise_error_008C6870(std::uint32_t hr, void *info)
{
    com_error err;
    err.vptr = reinterpret_cast<void *>(0x009B3380);
    err.hr = hr;
    err.info = info;
    err.source = nullptr;
    throw_exception_thunk(&err, reinterpret_cast<void *>(0x00A32708)); // 0x008C6E44
    // int3 padding at 0x008C68A0
}
    }
}
