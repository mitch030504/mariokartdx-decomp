#include "DefaultValueAllocator.h"
#include <cstring>
namespace mkdx {
    namespace stdx {
// Virtual dispatch through slot 3 (byte 0x0C) of the vtable at [self].
// The callee gets `arg` and -1 as stack arguments, `self` stays in ecx.
// @lift 00892C50
// @this ecx
// @branches 0
// @indirect 1
void alloc_vslot0C_dispatch(void *self, void *arg)
{
    void **vptr = *static_cast<void ***>(self);
    reinterpret_cast<void (*)(void *, int)>(vptr[3])(arg, -1);
}
// Tail jump through slot 4 (byte 0x10) of the vtable at [self].
// @lift 00892C70
// @this ecx
// @branches 0
// @indirect 0   (the lift's tail jump is dispatch_jmp, not a call)
void alloc_vslot10_tail(void *self)
{
    void **vptr = *static_cast<void ***>(self);
    reinterpret_cast<void (*)()>(vptr[4])();
}
// Duplicates a C string: when len is -1 the length is measured first, then
// len+1 bytes are allocated through [0x00943374], the bytes copied
// (0x008C6E50) and the copy terminated.  ret 8.
// @lift 00892C80
// @this -
// @branches 2
// @indirect 1
void *dup_string_n(const char *src, std::int32_t len)
{
    if (len == -1)
        len = static_cast<std::int32_t>(std::strlen(src));
    void *out = g_stringAllocFn(len + 1);              // call [0x00943374]
    memcpy_wide(out, src, static_cast<std::size_t>(len)); // 0x008C6E50
    static_cast<char *>(out)[len] = 0;
    return out;
}
// Frees the argument through the operator-delete entry when it is non-null.
// ret 4.
// @lift 00892CD0
// @this -
// @branches 1
// @indirect 1
void free_if_not_null(void *ptr)
{
    if (ptr != nullptr)
        g_opDelete(ptr);                               // call [0x00943480]
}
// One-time init of the lock object, then returns its address.
// @lift 00892CF0
// @this -
// @branches 1
// @indirect 0
void *lock_object_getter()
{
    if ((g_onceInitFlag & 1u) == 0) {
        g_onceInitFlag |= 1u;                          // 0x00EC521C
        g_lockVtable = reinterpret_cast<void *>(0x00A161F8); // 0x00EC38A4
        atexit(reinterpret_cast<void (*)(void)>(0x00942E90)); // 0x008C6AED
    }
    return static_cast<void *>(&g_lockObject);         // 0x00AA94B8
}
// Releases a handle through the lock object's slot 4 (byte 0x10).
// @lift 00892D30
// @this ecx   (copied to esi)
// @branches 2
// @indirect 1
void lock_release_handle(void *handle)
{
    void **p = static_cast<void **>(handle);
    if (p[0] == nullptr)
        return;
    if ((g_onceInitFlag & 1u) == 0) {
        g_onceInitFlag |= 1u;                          // 0x00EC521C
        g_lockVtable = reinterpret_cast<void *>(0x00A161F8); // 0x00EC38A4
        atexit(reinterpret_cast<void (*)(void)>(0x00942E90)); // 0x008C6AED
    }
    void *obj = g_lockObject;                          // 0x00AA94B8
    void **vt = *static_cast<void ***>(obj);
    reinterpret_cast<void (*)(void *, void *)>(vt[4])(obj, p[0]); // call eax (slot +0x10)
}
// Initializes a lock from a path string.  First releases the handle already
// stored at [self] through the lock, then, if the path does not start with
// '/' (and is non-empty), raises an exception.  Finally stores a new handle
// taken from the lock's slot 3 (byte 0x0C).  ret 4.
// @lift 00892D80
// @this esi   (object already in esi at entry; no prologue of its own)
// @branches 5
// @indirect 3
void lock_init_from_path(void *self, const char *path)
{
    void **p = static_cast<void **>(self);
    if (p[0] != nullptr) {
        if ((g_onceInitFlag & 1u) == 0) {
            g_onceInitFlag |= 1u;                      // 0x00EC521C
            g_lockVtable = reinterpret_cast<void *>(0x00A161F8); // 0x00EC38A4
            atexit(reinterpret_cast<void (*)(void)>(0x00942E90)); // 0x008C6AED
        }
        void *obj = g_lockObject;                      // 0x00AA94B8
        void **vt = *static_cast<void ***>(obj);
        reinterpret_cast<void (*)(void *, void *)>(vt[4])(obj, p[0]); // call eax (slot +0x10)
    }
    if (*path != 0 && *path != '/') {
        // The lift builds an exception object at [ebp-0xC] (its vptr becomes
        // 0x00944660), overwrites the [ebp+8] slot with the type descriptor
        // 0x00A16090 and calls the throw helper with (0x00A32640, &object).
        void *exc = nullptr;                           // [ebp-0xC]
        reinterpret_cast<void (*)(void *)>(
            *reinterpret_cast<void **>(0x009434B8))(reinterpret_cast<void *>(0x00A16090)); // call [0x9434B8]
        exc = reinterpret_cast<void *>(0x00944660);
        throw_exception_thunk(reinterpret_cast<void *>(0x00A32640), &exc); // 0x008C6E44
    }
    if ((g_onceInitFlag & 1u) == 0) {
        g_onceInitFlag |= 1u;                          // 0x00EC521C
        g_lockVtable = reinterpret_cast<void *>(0x00A161F8); // 0x00EC38A4
        atexit(reinterpret_cast<void (*)(void)>(0x00942E90)); // 0x008C6AED
    }
    void *obj = g_lockObject;                          // 0x00AA94B8
    void **vt = *static_cast<void ***>(obj);
    void *result = reinterpret_cast<void *(*)(void *, const char *, int)>(vt[3])(
        obj, path, -1);                                // call edx (slot +0x0C)
    p[0] = result;
}
// Reads a pair through `out`: when both words are set the lock's slot 1
// (byte 0x04) runs on the first word, otherwise the first word is copied.
// The second output word is the second input word (or 1 when the first word
// is set).  `self` arrives in eax.  Returns out in eax.
// @lift 00892E40
// @this eax   (object in eax, copied to esi; ret)
// @branches 4
// @indirect 1
// @delegated 0x04 (the [eax+4] read is the lock vtable slot, not a member of this object)
void *pair_read(void *self, void *out)
{
    void **p = static_cast<void **>(self);
    void **o = static_cast<void **>(out);
    void *value;
    if (p[1] != nullptr && p[0] != nullptr) {
        if ((g_onceInitFlag & 1u) == 0) {
            g_onceInitFlag |= 1u;                      // 0x00EC521C
            g_lockVtable = reinterpret_cast<void *>(0x00A161F8); // 0x00EC38A4
            atexit(reinterpret_cast<void (*)(void)>(0x00942E90)); // 0x008C6AED
        }
        void *obj = g_lockObject;                      // 0x00AA94B8
        void **vt = *static_cast<void ***>(obj);
        value = reinterpret_cast<void *(*)(void *, void *)>(vt[1])(obj, p[0]); // call eax (slot +0x04)
    } else {
        value = p[0];
    }
    o[0] = value;
    if (p[0] != nullptr) {
        o[1] = reinterpret_cast<void *>(p[1] != nullptr ? 1 : 0);
        return o;
    }
    o[1] = p[1];
    return o;
}
// Releases the pair stored at [self] through the lock's slot 2 (byte 0x08)
// when the first word is set and the second is 1.  `self` arrives in esi.
// @lift 00892EB0
// @this esi   (object already in esi at entry; no prologue of its own)
// @branches 3
// @indirect 1
// @delegated 0x04 (second word of the pair, read on the this register)
void pair_release(void *self, void *out)
{
    (void)out;
    void **p = static_cast<void **>(self);
    if (p[0] == nullptr || p[1] != reinterpret_cast<void *>(1))
        return;
    if ((g_onceInitFlag & 1u) == 0) {
        g_onceInitFlag |= 1u;                          // 0x00EC521C
        g_lockVtable = reinterpret_cast<void *>(0x00A161F8); // 0x00EC38A4
        atexit(reinterpret_cast<void (*)(void)>(0x00942E90)); // 0x008C6AED
    }
    void *obj = g_lockObject;                          // 0x00AA94B8
    void **vt = *static_cast<void ***>(obj);
    reinterpret_cast<void (*)(void *, void *)>(vt[2])(obj, p[0]); // call eax (slot +0x08)
}
// Sets the state word at +0x08 (low byte 4, then bit 0x100) and clears
// +0x0C, then stores a handle taken from the lock's slot 3.  ret 4.
// @lift 00893050
// @this esi   (object already in esi at entry; no prologue of its own)
// @class lock_state
// @branches 1
// @indirect 1
lock_state *lock_state_init_A(lock_state *self, void *arg)
{
    reinterpret_cast<std::uint8_t *>(&self->flags08)[0] = 4; // +0x08 byte store
    self->flags08 |= 0x100;                                  // +0x08
    self->field0C = nullptr;                                // +0x0C
    if ((g_onceInitFlag & 1u) == 0) {
        g_onceInitFlag |= 1u;                              // 0x00EC521C
        g_lockVtable = reinterpret_cast<void *>(0x00A161F8); // 0x00EC38A4
        atexit(reinterpret_cast<void (*)(void)>(0x00942E90)); // 0x008C6AED
    }
    void *obj = g_lockObject;                              // 0x00AA94B8
    void **vt = *static_cast<void ***>(obj);
    void *result = reinterpret_cast<void *(*)(void *, void *, int)>(vt[3])(obj, arg, -1);
    *reinterpret_cast<void **>(self) = result;              // +0x00
    return self;
}
// Same as lock_state_init_A, but the argument (in eax) is a string whose data
// pointer and size are passed to the lock's slot 3.
// @lift 008930B0
// @this esi   (object already in esi at entry; no prologue of its own)
// @class lock_state
// @branches 2
// @indirect 1
lock_state *lock_state_init_B(lock_state *self, void *argEax)
{
    msvc_string *s = static_cast<msvc_string *>(argEax);
    reinterpret_cast<std::uint8_t *>(&self->flags08)[0] = 4; // +0x08 byte store
    self->flags08 |= 0x100;                                  // +0x08
    self->field0C = nullptr;                                // +0x0C
    if ((g_onceInitFlag & 1u) == 0) {
        g_onceInitFlag |= 1u;                              // 0x00EC521C
        g_lockVtable = reinterpret_cast<void *>(0x00A161F8); // 0x00EC38A4
        atexit(reinterpret_cast<void (*)(void)>(0x00942E90)); // 0x008C6AED
    }
    char *data = s->res < 0x10 ? &s->first : *reinterpret_cast<char **>(&s->first);
    std::uint32_t size = s->size;
    void *obj = g_lockObject;                              // 0x00AA94B8
    void **vt = *static_cast<void ***>(obj);
    void *result = reinterpret_cast<void *(*)(void *, char *, std::uint32_t)>(vt[3])(
        obj, data, size);
    *reinterpret_cast<void **>(self) = result;              // +0x00
    return self;
}
// Destroys the state object at [self]: dispatches on the kind byte at +0x08
// for the C++ object at [self], then handles the pointer array at +0x0C.
// @lift 00893280
// @this edi   (object already in edi at entry; no prologue of its own)
// @class lock_state
// @branches 6
// @indirect 3
void lock_state_destroy(lock_state *self)
{
    std::int32_t kind = static_cast<std::int8_t>(self->flags08); // movsx byte [edi+8]
    if (kind == 4) {
        if ((self->flags08 & 0x100) == 0)                    // test dword [edi+8], 0x100
            goto tail;
        goto lock_dispatch_10;
    }
    if (static_cast<std::uint32_t>(kind - 6) > 1u)            // cmp eax,1 after add -6; ja
        goto tail;
    {
        void *obj = *reinterpret_cast<void **>(self);         // [edi]
        if (obj == nullptr)
            goto tail;
        alloc_helper_00894040(obj);                          // 0x00894040
        --g_liveBlockCount;                                  // 0x00EAF02C
        g_opDelete(obj);                                     // call ebx = [0x00943480]
    }
    goto tail;
lock_dispatch_10:
    {
        if ((g_onceInitFlag & 1u) == 0) {
            g_onceInitFlag |= 1u;                            // 0x00EC521C
            g_lockVtable = reinterpret_cast<void *>(0x00A161F8); // 0x00EC38A4
            atexit(reinterpret_cast<void (*)(void)>(0x00942E90)); // 0x008C6AED
        }
        void *obj = g_lockObject;                            // 0x00AA94B8
        void **vt = *static_cast<void ***>(obj);
        reinterpret_cast<void (*)(void *, void *)>(vt[4])(
            obj, *reinterpret_cast<void **>(self));           // call eax (slot +0x10)
    }
tail:
    {
        void *array = self->field0C;                         // +0x0C
        if (array == nullptr)
            return;
        void *count = *reinterpret_cast<void **>(static_cast<char *>(array) - 4);
        array_unwind(array, 4, count,
                     reinterpret_cast<void *>(0x00892D30)); // 0x008C69E3
        --g_liveBlockCount;                                 // 0x00EAF02C
        g_opDelete(static_cast<char *>(array) - 4);          // call ebx
    }
}
// Constructs the state at [self] (arg0): destroys the embedded state at +8,
// then releases the handle pair at [self] through the lock's slot 2 when it
// is (ptr,1).  ret 4.
// @lift 00893A30
// @this -   (object is [ebp+8]; ecx is not read)
// @branches 3
// @indirect 1
void *lock_state_ctor(void *self)
{
    // SEH prolog (0x008F9408, cookie 0x00A57ABC) is scaffolding.
    void **p = static_cast<void **>(self);
    lock_state_destroy(reinterpret_cast<lock_state *>(reinterpret_cast<char *>(self) + 8)); // 0x00893280
    if (p[0] != nullptr && p[1] == reinterpret_cast<void *>(1)) {
        if ((g_onceInitFlag & 1u) == 0) {
            g_onceInitFlag |= 1u;                        // 0x00EC521C
            g_lockVtable = reinterpret_cast<void *>(0x00A161F8); // 0x00EC38A4
            atexit(reinterpret_cast<void (*)(void)>(0x00942E90)); // 0x008C6AED
        }
        void *obj = g_lockObject;                        // 0x00AA94B8
        void **vt = *static_cast<void ***>(obj);
        return reinterpret_cast<void *(*)(void *, void *)>(vt[2])(obj, p[0]); // call eax (slot +0x08)
    }
    // the value left in eax on this path is not established; modelled as void
    return nullptr;
}
// Finds an entry: `self` is an object with a container pointer at +0x00 and a
// byte at +0x08; `context` (ecx) is the second word of the key pair built on
// the stack.  Returns the matched element +0x18, or the static empty object
// 0x00EC2460.  ret 4.
// @lift 00893AD0
// @this -   (ecx is only spilled to [ebp-0x14]; object is [ebp+8])
// @branches 2
// @indirect 0
void *map_find_A(void *self, void *context)
{
    // SEH prolog (0x008F6238, cookie 0x00A57ABC) is scaffolding.
    void *obj = self;                                          // [ebp+8]
    if (*reinterpret_cast<unsigned char *>(static_cast<char *>(obj) + 8) == 0)
        return reinterpret_cast<void *>(0x00EC2460);
    void *key[2] = {nullptr, context};                          // [ebp-0x18], [ebp-0x14]
    void *container = *static_cast<void **>(obj);               // [obj]
    void *match = *static_cast<void **>(map_lookup_00894330(container,
        static_cast<void **>(obj), key));                       // 0x00894330
    if (match == *reinterpret_cast<void **>(static_cast<char *>(container) + 4)) {
        pair_release(key, nullptr);                             // 0x00892EB0
        return reinterpret_cast<void *>(0x00EC2460);
    }
    void *result = static_cast<char *>(match) + 0x18;
    pair_release(key, nullptr);                                 // 0x00892EB0
    return result;
}
// Same as map_find_A (the two lifts differ only in addresses).
// @lift 00893D10
// @this -   (ecx is only spilled to [ebp-0x14]; object is [ebp+8])
// @branches 2
// @indirect 0
void *map_find_B(void *self, void *context)
{
    // SEH prolog (0x008F6238, cookie 0x00A57ABC) is scaffolding.
    void *obj = self;                                          // [ebp+8]
    if (*reinterpret_cast<unsigned char *>(static_cast<char *>(obj) + 8) == 0)
        return reinterpret_cast<void *>(0x00EC2460);
    void *key[2] = {nullptr, context};                          // [ebp-0x18], [ebp-0x14]
    void *container = *static_cast<void **>(obj);               // [obj]
    void *match = *static_cast<void **>(map_lookup_00894330(container,
        static_cast<void **>(obj), key));                       // 0x00894330
    if (match == *reinterpret_cast<void **>(static_cast<char *>(container) + 4)) {
        pair_release(key, nullptr);                             // 0x00892EB0
        return reinterpret_cast<void *>(0x00EC2460);
    }
    void *result = static_cast<char *>(match) + 0x18;
    pair_release(key, nullptr);                                 // 0x00892EB0
    return result;
}
// Looks a key up in a container: `self` has a pointer at +4; `argEax` points
// to a (char*, length) pair; the match is written through `out`.  The
// returned helper pointer is compared with the string data and stored.
// @lift 00894330
// @this ecx   (the container; a second argument arrives in eax)
// @branches 7
// @indirect 0
// @delegated 0x01 (ecx is reused as the compared string pointer at [ecx+1])
void *map_lookup_00894330(void *self, void **out, void *argEax)
{
    void *esi = self;
    void *edi = argEax;
    void *tmp = net_helper_00894650(esi);                // 0x00894650
    esi = *reinterpret_cast<void **>(static_cast<char *>(esi) + 4);
    int less;
    if (tmp == esi) {
        less = 1;
    } else if (*static_cast<void **>(edi) != nullptr) {
        const unsigned char *a = *static_cast<const unsigned char **>(edi);
        const unsigned char *b = *reinterpret_cast<const unsigned char **>(
            static_cast<char *>(tmp) + 0x10);
        for (;;) {
            unsigned char c0 = a[0], d0 = b[0];
            if (c0 != d0) { less = c0 < d0; break; }
            if (c0 == 0) { less = 0; break; }
            unsigned char c1 = a[1], d1 = b[1];
            if (c1 != d1) { less = c1 < d1; break; }
            a += 2; b += 2;
            if (c1 == 0) { less = 0; break; }
        }
    } else {
        less = *reinterpret_cast<std::int32_t *>(static_cast<char *>(edi) + 4) <
               *reinterpret_cast<std::int32_t *>(static_cast<char *>(tmp) + 0x14);
    }
    *out = less ? esi : tmp;
    return out;
}
// Erases a node list: for each node, erase its +8 subtree, destroy the state
// at +0x18, optionally dispatch the handle at +0x10, then free the node.  The
// loop ends when the +0x29 byte of the next node is set.  ret 4.
// @lift 00894560
// @this -   (ecx is only spilled to [ebp-0x10] and passed on to atexit's target)
// @branches 5
// @indirect 2
void tree_erase_facet(void *node, void *context)
{
    // SEH prolog (0x008FA948, cookie 0x00A57ABC) is scaffolding.
    if (*reinterpret_cast<unsigned char *>(static_cast<char *>(node) + 0x29) != 0)
        return;
    for (;;) {
        tree_erase_facet(*reinterpret_cast<void **>(static_cast<char *>(node) + 8), context); // 0x00894560
        void *next = *static_cast<void **>(node);           // [node]
        void *fields = static_cast<char *>(node) + 0x10;    // ebx
        lock_state_destroy(reinterpret_cast<lock_state *>(static_cast<char *>(node) + 0x18)); // 0x00893280
        void *handle = *reinterpret_cast<void **>(fields);
        if (handle != nullptr &&
            *reinterpret_cast<void **>(static_cast<char *>(fields) + 4) == reinterpret_cast<void *>(1)) {
            if ((g_onceInitFlag & 1u) == 0) {
                g_onceInitFlag |= 1u;                      // 0x00EC521C
                g_lockVtable = reinterpret_cast<void *>(0x00A161F8); // 0x00EC38A4
                atexit(reinterpret_cast<void (*)(void)>(0x00942E90)); // 0x008C6AED
            }
            void *obj = g_lockObject;                      // 0x00AA94B8
            void **vt = *static_cast<void ***>(obj);
            reinterpret_cast<void (*)(void *, void *)>(vt[2])(obj, handle); // call edx (slot +0x08)
        }
        --g_liveBlockCount;                                // 0x00EAF02C
        g_opDelete(node);                                  // call [0x00943480]
        if (*reinterpret_cast<unsigned char *>(static_cast<char *>(next) + 0x29) != 0)
            break;
        node = next;
    }
}
    }
}
