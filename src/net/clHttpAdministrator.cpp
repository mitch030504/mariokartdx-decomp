// clHttpAdministrator - HTTP administrator singleton.
#include "mkdx/net/clHttpAdministrator.h"
namespace mkdx {
    namespace net {
void winhttp_request_00484AB0(uint32_t arg);              // externals: 0x00484AB0
void *operator_new(uint32_t size);                        // externals: 0x00830CA0
void *clIJsonSerializer__vtable_init_006FD1F0();          // externals: 0x006FD1F0
// @lift 006FD670
// @branches 6
// @indirect 2
//
// `ret 4`, argument at [ebp+8]; ECX is saved and restored, never used, so
// this is a free function, not a member.
// First loop: n counts 3 down to 0 over the pointer slots at owner+0x50.
// For each non-null slot it calls winhttp_request_00484AB0(1) with the object
// in ESI, then releases the object through vtable slot 0 with argument 1 and
// clears the slot.
// Second loop: i counts 0..0x13 over the 20 pointer slots at owner+0, with
// the same per-slot release.
// The two virtual releases are the two indirect sites.
void ReleaseObjectTable(void *owner)
{
    uint32_t *slot = reinterpret_cast<uint32_t *>(static_cast<uint8_t *>(owner) + 0x50);
    for (int n = 3; n != 0; --n, ++slot) {
        if (*slot)
            winhttp_request_00484AB0(1);
        if (*slot) {
            reinterpret_cast<VtableObject *>(*slot)->Destroy(1);
            *slot = 0;
        }
    }
    uint32_t *base = reinterpret_cast<uint32_t *>(owner);
    for (int i = 0; i < 0x14; ++i) {
        if (base[i])
            winhttp_request_00484AB0(1);
        if (base[i]) {
            reinterpret_cast<VtableObject *>(base[i])->Destroy(1);
            base[i] = 0;
        }
    }
}
// @lift 006FD7A0
// @this ecx
// @class clHttpAdministrator
// @branches 2
// @indirect 2
// @extra 0x0 0xC (vtable stored as [ecx]; field_0C is freed from a register copy)
//
// vtable slot 0, `ret 4`, object returned in EAX.
// Stores the vtable 0x009ED830; when field_0C is non-null it releases that
// object table, decrements the live block counter and frees field_0C; then,
// when bit 0 of the flag argument is set, it decrements the counter again and
// frees the object itself; returns this.
// The two free calls go through the import slot 0x00943480 (indirect).
clHttpAdministrator *clHttpAdministrator::Dtor(bool freeObject)
{
    vtable = 0x009ED830;
    if (field_0C) {
        ReleaseObjectTable(field_0C);
        --g_liveBlockCount;
        g_free(field_0C);
    }
    if (freeObject) {
        --g_liveBlockCount;
        g_free(this);
    }
    return this;
}
// @lift 00771D50
// @branches 3
// @indirect 0
// @delegatedGlobals 0x00A57ABC (stack-cookie seed, compiler-generated)
//
// Singleton creator, cdecl, no stack arguments. When g_httpAdministrator is
// already set it returns immediately. Otherwise it allocates 0x10 bytes,
// installs the vtable 0x009ED830, zeroes field_04 and field_08, allocates
// 0x5C more bytes and stores clIJsonSerializer__vtable_init_006FD1F0() in
// field_0C when that allocation succeeded (0 otherwise), and publishes the
// object in g_httpAdministrator.
// The SEH registration is compiler scaffolding (wrapped around the two
// allocations) and is not reproduced; the throw path is a normal C++ unwind.
// The function does not return the singleton (EAX is left as the last computed
// value), so it is declared void.
void EnsureHttpAdministrator()
{
    if (g_httpAdministrator != nullptr)
        return;
    clHttpAdministrator *obj = static_cast<clHttpAdministrator *>(operator_new(0x10));
    if (obj != nullptr) {
        obj->vtable = 0x009ED830;
        obj->field_04 = 0;
        obj->field_08 = 0;
        void *inner = operator_new(0x5C);
        obj->field_0C = inner ? clIJsonSerializer__vtable_init_006FD1F0() : nullptr;
    }
    g_httpAdministrator = obj;
}
    }
}
