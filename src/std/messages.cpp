#include "messages.h"
namespace mkdx {
    namespace stdx {
// Virtual slot returning -1 (ret 8: thiscall with two stack arguments).
// The lift is only `or eax, -1; ret 8`; which virtual this is has not been
// established (the partition calls it a deleting destructor, which the body
// contradicts - it returns a value and frees nothing).
// @lift 008B68BD
// @this -   (no object register is read; ret 8)
// @branches 0
// @indirect 0
int messages_neg1_008B68BD()
{
    return -1;
}
// Facet factory, vtable family A (0x00944BAC).  Same skeleton as the
// _Mpunct factories: lock, if the slot exists and is empty allocate the
// facet, construct it from the locale's facet pointer, store it.
// The 8-byte object only gets its vptr and a zero refcount - there is no
// facet-specific constructor call in the lift.
// @lift 008B72D7
// @this -   (cdecl: [ebp+8] = messages_facet**, [ebp+0xC] = const locale*)
// @branches 5
// @indirect 0
void messages_make_facet_A(messages_facet **pptr, const void *loc)
{
    lockit_init(0x28);                                    // 0x008C6E5C
    if (pptr != nullptr && *pptr == nullptr) {
        messages_facet *obj = static_cast<messages_facet *>(operator_new(8)); // 0x00830CA0
        if (obj != nullptr) {
            void *locimp = *static_cast<void *const *>(loc);
            void *facet = *reinterpret_cast<void **>(static_cast<char *>(locimp) + 0x18);
            if (facet == nullptr)
                facet = static_cast<char *>(locimp) + 0x1C;
            char tmp[0x20];
            locale_tmp_ctor(tmp, facet);                  // 0x00429990
            obj->refs = 0;                                // +0x04
            obj->vptr = reinterpret_cast<void *>(0x00944BAC); // vtable family A
            *pptr = obj;
            locale_tmp_dtor(tmp);                         // 0x00429A60
        } else {
            *pptr = nullptr;
        }
    }
    lockit_done(6);                                       // 0x008C6EFB (kind in eax)
}
// Facet factory, vtable family B (0x00944C7C); identical skeleton to A.
// @lift 008B7635
// @this -   (cdecl: [ebp+8] = messages_facet**, [ebp+0xC] = const locale*)
// @branches 5
// @indirect 0
void messages_make_facet_B(messages_facet **pptr, const void *loc)
{
    lockit_init(0x28);                                    // 0x008C6E5C
    if (pptr != nullptr && *pptr == nullptr) {
        messages_facet *obj = static_cast<messages_facet *>(operator_new(8)); // 0x00830CA0
        if (obj != nullptr) {
            void *locimp = *static_cast<void *const *>(loc);
            void *facet = *reinterpret_cast<void **>(static_cast<char *>(locimp) + 0x18);
            if (facet == nullptr)
                facet = static_cast<char *>(locimp) + 0x1C;
            char tmp[0x20];
            locale_tmp_ctor(tmp, facet);                  // 0x00429990
            obj->refs = 0;                                // +0x04
            obj->vptr = reinterpret_cast<void *>(0x00944C7C); // vtable family B
            *pptr = obj;
            locale_tmp_dtor(tmp);                         // 0x00429A60
        } else {
            *pptr = nullptr;
        }
    }
    lockit_done(6);                                       // 0x008C6EFB
}
// Forwarder (ret 0x14: five stack arguments).  The first stack argument is
// re-loaded into ecx (the thiscall object), the fifth is pushed, the target
// runs, and the first argument is returned in eax.  The `and [ebp-4], 0` is
// the compiler's EH-state local, not source.
// @lift 008BB653
// @this ecx   (loaded from [ebp+8] right before the call)
// @branches 0
// @indirect 0
void *messages_forward_A_008BB653(void *self, void *, void *, void *, void *arg4)
{
    helper_money_put_0046B530(self, arg4);                 // 0x0046B530
    return self;
}
// Forwarder, same shape as A, target 0x008BDE24.
// @lift 008BF805
// @this ecx   (loaded from [ebp+8] right before the call)
// @branches 0
// @indirect 0
void *messages_forward_B_008BF805(void *self, void *, void *, void *, void *arg4)
{
    helper_money_put_008BDE24(self, arg4);                 // 0x008BDE24
    return self;
}
// Empty virtual slot (ret 4: thiscall with one argument); no object access.
// @lift 008C31F5
// @this ecx
// @branches 0
// @indirect 0
void messages_noop_008C31F5(void *self)
{
    (void)self;
}
// Facet factory, vtable family C (0x00944F8C); identical skeleton to A.
// @lift 008C3419
// @this -   (cdecl: [ebp+8] = messages_facet**, [ebp+0xC] = const locale*)
// @branches 5
// @indirect 0
void messages_make_facet_C(messages_facet **pptr, const void *loc)
{
    lockit_init(0x28);                                    // 0x008C6E5C
    if (pptr != nullptr && *pptr == nullptr) {
        messages_facet *obj = static_cast<messages_facet *>(operator_new(8)); // 0x00830CA0
        if (obj != nullptr) {
            void *locimp = *static_cast<void *const *>(loc);
            void *facet = *reinterpret_cast<void **>(static_cast<char *>(locimp) + 0x18);
            if (facet == nullptr)
                facet = static_cast<char *>(locimp) + 0x1C;
            char tmp[0x20];
            locale_tmp_ctor(tmp, facet);                  // 0x00429990
            obj->refs = 0;                                // +0x04
            obj->vptr = reinterpret_cast<void *>(0x00944F8C); // vtable family C
            *pptr = obj;
            locale_tmp_dtor(tmp);                         // 0x00429A60
        } else {
            *pptr = nullptr;
        }
    }
    lockit_done(6);                                       // 0x008C6EFB
}
// Forwarder, same shape as A, target 0x00461480.
// @lift 008C4935
// @this ecx   (loaded from [ebp+8] right before the call)
// @branches 0
// @indirect 0
void *messages_forward_C_008C4935(void *self, void *, void *, void *, void *arg4)
{
    stl_runtime_00461480(self, arg4);                      // 0x00461480
    return self;
}
    }
}
