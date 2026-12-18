#include "ios_base.h"
namespace mkdx {
    namespace stdx {
// ios_base destructor body (vtable 0x009447D4): reinstalls the vptr and runs
// the member teardown at 0x008B2DDB (role not established; the symbol map's
// name for it is contradicted by every use site).
// @lift 0042A3A0
// @this ecx
// @class ios_base
// @branches 0
// @indirect 0
// @extra 0x00 (the vptr store uses the bare this register)
void ios_base_dtor(ios_base *self)
{
    self->vptr = g_vt_9447D4;      // +0x00
    sub_8B2DDB(self);             // 0x008B2DDB
}
// Scalar deleting destructor of ios_base (ret 4): destructor body, then the
// heap release when flag bit 0 is set.
// @lift 0046BFE0
// @this esi   (esi = ecx at entry)
// @class ios_base
// @branches 1
// @indirect 1
// @extra 0x00 (the vptr store uses the bare this register)
void *ios_base_deleting_dtor(ios_base *self, unsigned int flags)
{
    self->vptr = g_vt_9447D4;      // +0x00
    sub_8B2DDB(self);             // 0x008B2DDB
    if (flags & 1u) {
        --g_liveBlockCount;       // 0x00EAF02C
        g_opDelete(self);         // [0x00943480]
    }
    return self;
}
// ios_base subobject destructor: the ios_base sits at outer+0x60; its base
// part is torn down (0x004BB240), the vptr reinstalled and the members released.
// @lift 004BAE50
// @this esi   (esi = eax + 0x60 after the prologue)
// @class ios_base
// @branches 0
// @indirect 0
// @extra 0x00 (the vptr store uses the bare this register)
void ios_base_subobject_dtor_004BAE50(void *outer)
{
    ios_base *self = reinterpret_cast<ios_base *>(static_cast<char *>(outer) + 0x60);
    basic_stringstream__vtable_init_004BB240(self); // 0x004BB240
    self->vptr = g_vt_9447D4;      // +0x00
    sub_8B2DDB(self);             // 0x008B2DDB
}
// Scalar deleting destructor of the ios_base subobject at sub (the complete
// object starts 0x60 earlier): same teardown, then the heap release of the
// complete object when flag bit 0 is set (ret 4).
// @lift 004BB950
// @this esi   (esi = edi + 0x60, edi = ecx - 0x60)
// @class ios_base
// @branches 1
// @indirect 1
// @extra 0x00 (the vptr store uses the bare this register)
void *ios_base_subobject_deleting_dtor_004BB950(void *sub, unsigned int flags)
{
    void *complete = static_cast<char *>(sub) - 0x60;
    ios_base *self = reinterpret_cast<ios_base *>(sub);
    basic_stringstream__vtable_init_004BB240(self); // 0x004BB240
    self->vptr = g_vt_9447D4;      // +0x00
    sub_8B2DDB(self);             // 0x008B2DDB
    if (flags & 1u) {
        --g_liveBlockCount;       // 0x00EAF02C
        g_opDelete(complete);     // [0x00943480]
    }
    return complete;
}
// Shared SEH epilogue of 0x00600740 (lift range 0x600893-0x6008A6): restores
// the exception chain, pops the saved registers and returns with the ret 4 ABI.
// The SEH frame is compiler scaffolding and is not reproduced, so no statement
// remains.
// @lift 00600893
// @branches 0
// @indirect 0
void ios_base_epilogue_00600893(void *self)
{
    (void)self;  // the caller's argument is popped by the ret 4 ABI
}
    }
}
