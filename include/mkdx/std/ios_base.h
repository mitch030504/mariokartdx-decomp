#pragma once
#include "std_common.h"
namespace mkdx {
    namespace stdx {
// std::ios_base (vtable 0x009447D4, RTTI: .?AVios_base@std@@).
// Only the vptr is established by the lifts in this group.
struct ios_base {
    void *vptr;      // +0x00
};
// Out-of-batch helpers (parent symbol-table names).
extern void basic_stringstream__vtable_init_004BB240(void *self); // 0x004BB240
// This group.
void ios_base_dtor(ios_base *self);                       // 0x0042A3A0
void *ios_base_deleting_dtor(ios_base *self, unsigned int flags); // 0x0046BFE0
void ios_base_subobject_dtor_004BAE50(void *outer);       // 0x004BAE50
void *ios_base_subobject_deleting_dtor_004BB950(void *sub, unsigned int flags); // 0x004BB950
    }
}
