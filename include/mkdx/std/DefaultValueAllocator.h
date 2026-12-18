#pragma once
#include "cont_common.h"
namespace mkdx {
    namespace stdx {
// The CRT lock/allocator singleton this group works on.  The object at
// 0x00AA94B8 has a vtable pointer as its first word (vtable 0x00A161F8); the
// slots dispatched through it are +0x04, +0x08, +0x0C and +0x10.  The roles of
// the slots and of the object are not established.
struct lock_state {
    std::uint8_t pad00[8];     // +0x00..+0x07
    std::uint32_t flags08;    // +0x08  low byte written as 4, then |= 0x100; low byte is a kind
    void *field0C;            // +0x0C  last element pointer (0 when empty)
};
// One-time-init state shared by the functions of this group.
extern std::uint32_t g_onceInitFlag;   // 0x00EC521C  tested/сet as a bit-0 guard
extern void *g_lockVtable;            // 0x00EC38A4  receives the vtable 0x00A161F8
extern void *g_lockObject;            // 0x00AA94B8  object whose first word is the vtable
extern void *(*g_stringAllocFn)(std::int32_t size); // 0x00943374  LIKELY allocation entry
// CRT helpers reached from this group.
extern int atexit(void (*fn)(void));                          // 0x008C6AED
extern void throw_exception_thunk(void *type, void *object); // 0x008C6E44
extern void array_unwind(void *facet, std::uint32_t count, void *elemSize, void *dtor); // 0x008C69E3
extern void alloc_helper_00894040(void *self);                // 0x00894040
extern void *net_helper_00894650(void *self);                 // 0x00894650
extern void memcpy_wide(void *dst, const void *src, std::size_t bytes); // 0x008C6E50
// In-batch functions, in VA order.
void alloc_vslot0C_dispatch(void *self, void *arg);           // 0x00892C50
void alloc_vslot10_tail(void *self);                          // 0x00892C70
void *dup_string_n(const char *src, std::int32_t len);        // 0x00892C80
void free_if_not_null(void *ptr);                             // 0x00892CD0
void *lock_object_getter();                                  // 0x00892CF0
void lock_release_handle(void *handle);                       // 0x00892D30
void lock_init_from_path(void *self, const char *path);       // 0x00892D80
void *pair_read(void *self, void *out);                       // 0x00892E40
void pair_release(void *self, void *out);                     // 0x00892EB0
lock_state *lock_state_init_A(lock_state *self, void *arg);   // 0x00893050
lock_state *lock_state_init_B(lock_state *self, void *arg);   // 0x008930B0
void lock_state_destroy(lock_state *self);                    // 0x00893280
void *lock_state_ctor(void *self);                            // 0x00893A30
void *map_find_A(void *self, void *context);                // 0x00893AD0
void *map_find_B(void *self, void *context);                // 0x00893D10
void *map_lookup_00894330(void *self, void *key, void *hint); // 0x00894330
void tree_erase_facet(void *node);                            // 0x00894560
    }
}
