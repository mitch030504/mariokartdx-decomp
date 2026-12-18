#include "bad_alloc.h"
#include <new>
#include <cstring>
namespace mkdx {
    namespace stdx {
// Allocates 0x640 bytes; on failure the exception object (vtable 0x009446C4)
// is built and thrown through [0x9434B8] to throw_exception_thunk(...)
// (0x008C6E44).  Written as a C++ throw of the bad_alloc family (LIKELY).
// @lift 008698D0
// @this -
// @branches 1
// @indirect 1
void *allocate_640_or_throw_008698D0()
{
    void *p = operator_new(0x640);                        // 0x00830CA0
    if (p == nullptr)
        throw std::bad_alloc();                           // throw path throw_exception_thunk(...) (0x008C6E44)
    return p;
}
// Allocates 0x80 bytes; same throw path as allocate_640_or_throw.
// @lift 008739E0
// @this -
// @branches 1
// @indirect 1
void *allocate_80_or_throw_008739E0()
{
    void *p = operator_new(0x80);                         // 0x00830CA0
    if (p == nullptr)
        throw std::bad_alloc();                           // throw path throw_exception_thunk(...) (0x008C6E44)
    return p;
}
// Splits a record into (first pointer, first + count) and writes the triple
// (pointer, 0, pointer + count) through `out`.  Both arguments arrive in
// registers: edx = record, eax = out.
// @lift 008987D0
// @this -
// @branches 0
// @indirect 0
void split_record_008987D0(void *record, std::uint32_t *out)
{
    std::uint32_t count = *reinterpret_cast<std::uint32_t *>(
        static_cast<char *>(record) + 0x10);               // [edx+0x10]
    count += *reinterpret_cast<std::uint32_t *>(
        static_cast<char *>(record) + 0x0C);               // [edx+0xC]
    void *first = *reinterpret_cast<void **>(record);      // [edx]
    out[1] = 0;                                           // [eax+4]
    out[0] = static_cast<std::uint32_t>(
        reinterpret_cast<std::uintptr_t>(first));          // [eax]
    out[2] = count;                                       // [eax+8]
}
// eh_exception_object is declared in bad_alloc.h (same vptr-only layout).
// Both initializers below store the vtable into a global exception object and
// tail-call the exception-object destructor thunk with it in ecx.  They run
// from static initialization / exception setup, not from game logic.
// @lift 00942F35
// @this -
// @branches 0
// @indirect 0
void bad_alloc_exception_object_init_A_00942F35()
{
    eh_exception_object *ex = reinterpret_cast<eh_exception_object *>(
        static_cast<std::uintptr_t>(0x00AAA788));          // global exception object A
    ex->vptr = reinterpret_cast<void *>(0x009446C4);        // bad_alloc vtable
    thunk_exception_dtor_008C6908(ex);                      // 0x008C6908, ecx = ex
}
// @lift 00942F49
// @this -
// @branches 0
// @indirect 0
void bad_alloc_exception_object_init_B_00942F49()
{
    eh_exception_object *ex = reinterpret_cast<eh_exception_object *>(
        static_cast<std::uintptr_t>(0x00AAA770));          // global exception object B
    ex->vptr = reinterpret_cast<void *>(0x009446C4);        // bad_alloc vtable
    thunk_exception_dtor_008C6908(ex);                      // 0x008C6908, ecx = ex
}
// ---------------------------------------------------------------------------
// EH funclets.  These share their parent function's frame (no prologue of
// their own).  The fs:[0] handler chain and the frame words are compiler
// scaffolding and are not reproduced; what the bodies do is named here.
// 0x009446C4 is the bad_alloc vtable, 0x00A32608 the throw info, [0x9434B8]
// the EH dispatcher and 0x008C6E44 the exception throw thunk.
// ---------------------------------------------------------------------------
// Unwind funclet: destroys the in-flight object (`object` is the parent's
// [ebp+8] slot, passed to 0x0042FAB0 in edi - the calling convention of that
// helper is not established), then rethrows the bad_alloc.
// @lift 005E798F
// @this -
// @branches 0
// @indirect 1
void bad_alloc_unwind_005E798F(void *object)
{
    std_list_clear_0042FAB0(object);                        // 0x0042FAB0 (arg in edi)
    throw std::bad_alloc();                                // dispatch [0x9434B8]; throw_exception_thunk (0x008C6E44)
}
// Landing pad at the tail of 005E798F: builds the bad_alloc exception object
// and throws it through the dispatcher.
// @lift 005E79A0
// @this -
// @branches 0
// @indirect 1
void bad_alloc_rethrow_005E79A0(void *exception)
{
    (void)exception;
    throw std::bad_alloc();                                // dispatch [0x9434B8]; throw_exception_thunk (0x008C6E44)
}
// Unwind funclet: releases the block stored in the parent's [ebp+0x10] slot
// through the STL delete pointer, then rethrows.
// @lift 005E9632
// @this -
// @branches 0
// @indirect 2
void bad_alloc_unwind_005E9632(void *block)
{
    --g_liveBlockCount;                                    // 0x00EAF02C
    g_opDelete(block);                                     // call [0x00943480]
    throw std::bad_alloc();                                // dispatch [0x9434B8]; throw_exception_thunk (0x008C6E44)
}
// Landing pad at the tail of 005E9632.
// @lift 005E964E
// @this -
// @branches 0
// @indirect 1
void bad_alloc_rethrow_005E964E(void *exception)
{
    (void)exception;
    throw std::bad_alloc();                                // dispatch [0x9434B8]; throw_exception_thunk (0x008C6E44)
}
// Unwind funclet: releases [ebp+8] and rethrows.  Same shape as 005E9632 but
// the block arrives directly in the argument slot.
// @lift 00868AC2
// @this -
// @branches 0
// @indirect 2
void bad_alloc_unwind_00868AC2(void *block)
{
    --g_liveBlockCount;                                    // 0x00EAF02C
    g_opDelete(block);                                     // call [0x00943480]
    throw std::bad_alloc();                                // dispatch [0x9434B8]; throw_exception_thunk (0x008C6E44)
}
// Landing pad at the tail of 00868AC2.
// @lift 00868ADE
// @this -
// @branches 0
// @indirect 1
void bad_alloc_rethrow_00868ADE(void *exception)
{
    (void)exception;
    throw std::bad_alloc();                                // dispatch [0x9434B8]; throw_exception_thunk (0x008C6E44)
}
// ---------------------------------------------------------------------------
// Allocation helpers: operator new(size) followed by the bad_alloc throw on
// failure; the throw path is the same EH scaffolding as above.
// ---------------------------------------------------------------------------
// n is a count: allocates n*32 bytes, returns null for n == 0, throws when
// n > 0x07FFFFFF or the allocation fails.
// @lift 0061F960
// @this -
// @branches 3
// @indirect 1
void *allocate_n_32_or_throw_0061F960(std::int32_t n)
{
    if (n == 0)
        return nullptr;                                    // xor eax,eax / je epilogue
    if (n > 0x07FFFFFF)
        goto throw_bad_alloc;
    {
        void *p = operator_new(static_cast<std::size_t>(n) << 5); // 0x00830CA0
        if (p != nullptr)
            return p;                                      // jne epilogue
    }
throw_bad_alloc:
    throw std::bad_alloc();                                // dispatch [0x9434B8]; throw_exception_thunk (0x008C6E44)
}
// Lazily creates the global circular list sentinel at 0x00EB8C7C, marks its
// two flag bytes (+0x14, +0x15) and returns the list head 0x00EB8C78.
// LIKELY a std::list sentinel initializer (next/prev point to itself).
// @lift 006978D0
// @this -
// @branches 1
// @indirect 1
void *init_global_list_006978D0()
{
    *reinterpret_cast<std::uint32_t *>(static_cast<std::uintptr_t>(0x00EB8C80)) = 0; // global list size
    void *node = operator_new(0x18);                        // 0x00830CA0
    if (node == nullptr)
        throw std::bad_alloc();                            // dispatch [0x9434B8]; throw_exception_thunk (0x008C6E44)
    *reinterpret_cast<void **>(static_cast<std::uintptr_t>(0x00EB8C7C)) = node; // global sentinel pointer
    *reinterpret_cast<void **>(node) = node;                // next = self
    *reinterpret_cast<void **>(static_cast<char *>(node) + 4) = node;  // prev = self
    *reinterpret_cast<void **>(static_cast<char *>(node) + 8) = node;  // second next = self
    *reinterpret_cast<std::uint8_t *>(static_cast<char *>(node) + 0x14) = 1;
    *reinterpret_cast<std::uint8_t *>(static_cast<char *>(node) + 0x15) = 1;
    return reinterpret_cast<void *>(static_cast<std::uintptr_t>(0x00EB8C78)); // list head
}
// Allocates a 0x18-byte node, links it to the global sentinel and copies the
// two words at `source` into node+0xC.  `source` arrives in esi (register
// argument, no stack slot).  LIKELY a list-node insertion helper.
// @lift 00697FF0
// @this -
// @branches 2
// @indirect 1
void *new_global_list_node_00697FF0(void *source)
{
    void *node = operator_new(0x18);                        // 0x00830CA0
    if (node == nullptr)
        throw std::bad_alloc();                            // dispatch [0x9434B8]; throw_exception_thunk (0x008C6E44)
    void *sentinel = *reinterpret_cast<void **>(static_cast<std::uintptr_t>(0x00EB8C7C));
    *reinterpret_cast<void **>(node) = sentinel;           // [eax]
    *reinterpret_cast<void **>(static_cast<char *>(node) + 4) = sentinel;  // [eax+4]
    *reinterpret_cast<void **>(static_cast<char *>(node) + 8) = sentinel;  // [eax+8]
    *reinterpret_cast<std::uint16_t *>(static_cast<char *>(node) + 0x14) = 0;
    void *payload = static_cast<char *>(node) + 0xC;
    if (payload != nullptr) {
        *reinterpret_cast<std::uint32_t *>(payload) = *reinterpret_cast<std::uint32_t *>(source);
        *reinterpret_cast<std::uint32_t *>(static_cast<char *>(payload) + 4) =
            *reinterpret_cast<std::uint32_t *>(static_cast<char *>(source) + 4);
    }
    return node;
}
// n is a count: allocates n*0xA8 bytes; throws when n > 0x01861861 or the
// allocation fails.  Note: n == 0 still calls operator new(0) (the lift has
// no zero check) and returns its result.
// @lift 006A05B0
// @this -
// @branches 3
// @indirect 1
void *allocate_n_168_or_throw_006A05B0(std::int32_t n)
{
    if (n == 0)
        return nullptr;                                    // test/je: eax was zeroed
    if (n <= 0x01861861) {
        void *p = operator_new(static_cast<std::size_t>(n) * 0xA8); // 0x00830CA0
        if (p != nullptr)
            return p;
    }
    throw std::bad_alloc();                                // dispatch [0x9434B8]; throw_exception_thunk (0x008C6E44)
}
// n is a count: allocates n*16 bytes; throws when n > 0x0FFFFFFF or the
// allocation fails (n == 0 returns null).
// @lift 006A06E0
// @this -
// @branches 3
// @indirect 1
void *allocate_n_16_or_throw_006A06E0(std::int32_t n)
{
    if (n == 0)
        return nullptr;
    if (n <= 0x0FFFFFFF) {
        void *p = operator_new(static_cast<std::size_t>(n) << 4); // 0x00830CA0
        if (p != nullptr)
            return p;
    }
    throw std::bad_alloc();                                // dispatch [0x9434B8]; throw_exception_thunk (0x008C6E44)
}
// Builds a 0x200-byte record: key1 at +0x00, key2 at +0x04, then 0x7E dwords
// copied from `source` at +0x08.  Returns nothing (the block is only reachable
// through the record itself - the lift discards eax at the epilogue); the
// arguments are popped by `ret 0xC`.
// @lift 006FB840
// @this -
// @branches 2
// @indirect 1
void make_512_byte_record_006FB840(std::uint32_t key1, std::uint32_t key2,
                                  const void *source)
{
    char *record = static_cast<char *>(operator_new(0x200)); // 0x00830CA0
    if (record == nullptr)
        throw std::bad_alloc();                            // dispatch [0x9434B8]; throw_exception_thunk (0x008C6E44)
    *reinterpret_cast<std::uint32_t *>(record) = key1;     // [eax]
    *reinterpret_cast<std::uint32_t *>(record + 4) = key2;  // [eax+4]
    for (int i = 0; i < 0x7E; ++i)                          // rep movsd 0x7E dwords
        reinterpret_cast<std::uint32_t *>(record + 8)[i] =
            reinterpret_cast<const std::uint32_t *>(source)[i];
}
// Creates a 0x30-byte object: operator new, then the in-place constructor
// 005E6CE0 (its argument is pushed on the stack and popped by the callee),
// storing the result through `out` (which arrives in esi); on allocation
// failure it stores null.  The SEH prolog (cookie 0x00A57ABC, handler
// 0x008F8A3B) is compiler scaffolding.
// @lift 005E7290
// @this -
// @branches 1
// @indirect 0
void **create_object_005E7290(void **out)
{
    void *block = operator_new(0x30);                       // 0x00830CA0
    if (block != nullptr)
        *out = object_005E6CE0_ctor(block);                 // 0x005E6CE0 (arg on stack, ret 4)
    else
        *out = nullptr;
    return out;                                            // eax = esi
}
// In-place constructor of a 0x30-byte object.  `block` is the only stack
// argument ([ebp+8]); the 16-bit value stored at +0x00 is the *high* half of
// that argument ([ebp+0xA]) - how the caller packs it is not established.
// The object gets a self-linked 0x58-byte list sentinel at +0x04 and a
// float 1.0 at +0x28, then 005E7770(8) is called.  SEH prolog is scaffolding.
// @lift 005E6CE0
// @this -
// @branches 1
// @indirect 1
void *object_005E6CE0_ctor(void *block)
{
    char *self = static_cast<char *>(block);
    *reinterpret_cast<std::uint16_t *>(self) = 0; // high 16 bits of the argument (see note)
    *reinterpret_cast<void **>(self + 8) = nullptr;
    void *node = operator_new(0x58);                        // 0x00830CA0
    if (node == nullptr)
        throw std::bad_alloc();                            // dispatch [0x9434B8]; throw_exception_thunk (0x008C6E44)
    *reinterpret_cast<void **>(self + 4) = node;
    *reinterpret_cast<void **>(node) = node;                // sentinel next = self
    *reinterpret_cast<void **>(static_cast<char *>(node) + 4) = node; // sentinel prev = self
    *reinterpret_cast<void **>(self + 0x10) = nullptr;
    *reinterpret_cast<void **>(self + 0x14) = nullptr;
    *reinterpret_cast<void **>(self + 0x18) = nullptr;
    *reinterpret_cast<float *>(self + 0x28) = 1.0f;         // fld1 / fstp
    sub_005E7770(8);                                       // 0x005E7770
    return self;                                           // eax = edi
}
// n is a count: allocates n*0x58 bytes; throws when n > 0x02E8BA2E or the
// allocation fails (n == 0 returns null).
// @lift 007125A0
// @this -
// @branches 3
// @indirect 1
void *allocate_n_88_or_throw_007125A0(std::int32_t n)
{
    if (n == 0)
        return nullptr;
    if (n <= 0x02E8BA2E) {
        void *p = operator_new(static_cast<std::size_t>(n) * 0x58); // 0x00830CA0
        if (p != nullptr)
            return p;
    }
    throw std::bad_alloc();                                // dispatch [0x9434B8]; throw_exception_thunk (0x008C6E44)
}
// n is a count: allocates n*0x50 bytes; throws when n > 0x03333333 or the
// allocation fails (n == 0 returns null).
// @lift 007131D0
// @this -
// @branches 3
// @indirect 1
void *allocate_n_80_or_throw_007131D0(std::int32_t n)
{
    if (n == 0)
        return nullptr;
    if (n <= 0x03333333) {
        void *p = operator_new(static_cast<std::size_t>(n) * 0x50); // 0x00830CA0
        if (p != nullptr)
            return p;
    }
    throw std::bad_alloc();                                // dispatch [0x9434B8]; throw_exception_thunk (0x008C6E44)
}
// Initializes a list header `self` (in ecx, copied to esi): size at +0x04 is
// zeroed, a 0x10-byte sentinel is allocated and self-linked, and self is
// returned.  SEH prolog is scaffolding.
// @lift 00723A10
// @this ecx
// @extra 0x0 0x4 (both fields are reached through esi, the copy of this)
// @branches 1
// @indirect 1
void list_init_00723A10(void *self)
{
    list_header *list = static_cast<list_header *>(self);
    list->count = 0;                                       // +0x04
    void *sentinel = operator_new(0x10);                    // 0x00830CA0
    if (sentinel == nullptr)
        throw std::bad_alloc();                            // dispatch [0x9434B8]; throw_exception_thunk (0x008C6E44)
    list->sentinel = sentinel;                              // +0x00
    *reinterpret_cast<void **>(sentinel) = sentinel;        // next = self
    *reinterpret_cast<void **>(static_cast<char *>(sentinel) + 4) = sentinel; // prev = self
}
// Builds a 0x10-byte record: key1 at +0x00, key2 at +0x04, then the two words
// at `source` (which arrives in esi) at +0x08/+0x0C.  Arguments are popped by
// `ret 8`.
// @lift 007241B0
// @this -
// @branches 2
// @indirect 1
void make_16_byte_record_007241B0(std::uint32_t key1, std::uint32_t key2,
                                  const void *source)
{
    char *record = static_cast<char *>(operator_new(0x10)); // 0x00830CA0
    if (record == nullptr)
        throw std::bad_alloc();                            // dispatch [0x9434B8]; throw_exception_thunk (0x008C6E44)
    std::uint32_t *words = reinterpret_cast<std::uint32_t *>(record);
    words[0] = key1;
    words[1] = key2;
    words[2] = reinterpret_cast<const std::uint32_t *>(source)[0];
    words[3] = reinterpret_cast<const std::uint32_t *>(source)[1];
}
// n is a count: allocates n*0x30 bytes; throws when n > 0x05555555 or the
// allocation fails (n == 0 returns null).
// @lift 0074E040
// @this -
// @branches 3
// @indirect 1
void *allocate_n_48_or_throw_0074E040(std::int32_t n)
{
    if (n == 0)
        return nullptr;
    if (n <= 0x05555555) {
        void *p = operator_new(static_cast<std::size_t>(n) * 0x30); // 0x00830CA0
        if (p != nullptr)
            return p;
    }
    throw std::bad_alloc();                                // dispatch [0x9434B8]; throw_exception_thunk (0x008C6E44)
}
// n is a count: allocates n*8 bytes; throws when n > 0x1FFFFFFF or the
// allocation fails (n == 0 returns null).
// @lift 0079A7D0
// @this -
// @branches 3
// @indirect 1
void *allocate_n_8_or_throw_0079A7D0(std::int32_t n)
{
    if (n == 0)
        return nullptr;
    if (n <= 0x1FFFFFFF) {
        void *p = operator_new(static_cast<std::size_t>(n) * 8); // 0x00830CA0
        if (p != nullptr)
            return p;
    }
    throw std::bad_alloc();                                // dispatch [0x9434B8]; throw_exception_thunk (0x008C6E44)
}
// Builds a two-level table: out[0] = rows, out[1] = block of rows*0x80 bytes
// (the checked size is 0xFFFFFFFF on multiplication overflow), out byte +0x08
// = 0.  Every 8-byte cell of the block is zeroed (16 cells per row).  `rows`
// arrives in eax and `out` in esi; returns out.
// @lift 008478F0
// @this -
// @branches 3
// @indirect 0
std::int32_t *build_2level_table_008478F0(std::int32_t rows,
                                          std::int32_t *out)
{
    out[0] = rows;
    std::uint32_t bytes = static_cast<std::uint32_t>(rows) * 0x80u;
    std::uint32_t size = (bytes / 0x80u != static_cast<std::uint32_t>(rows))
                             ? 0xFFFFFFFFu : bytes;        // mul + seto/neg/or
    std::int32_t *block = static_cast<std::int32_t *>(
        operator_new(size));                               // 0x00830CA0
    out[1] = static_cast<std::int32_t>(
        reinterpret_cast<std::uintptr_t>(block));
    for (std::int32_t row = 0; row < out[0]; ++row) {
        for (int cell = 0; cell < 16; ++cell) {
            block[row * 32 + cell * 2] = 0;
            block[row * 32 + cell * 2 + 1] = 0;
        }
    }
    *reinterpret_cast<char *>(out) = 0;                     // byte +0x08 (bl = 0)
    return out;
}
// n is a count: allocates n*0x38 bytes; throws when n > 0x04924924 or the
// allocation fails.  No zero check: n == 0 still calls operator new(0).
// @lift 0084B5E0
// @this -
// @branches 2
// @indirect 1
void *allocate_n_56_or_throw_0084B5E0(std::int32_t n)
{
    if (n <= 0x04924924) {
        void *p = operator_new(static_cast<std::size_t>(n) * 0x38); // 0x00830CA0
        if (p != nullptr)
            return p;
    }
    throw std::bad_alloc();                                // dispatch [0x9434B8]; throw_exception_thunk (0x008C6E44)
}
// Builds a 0x0C-byte record: key1 at +0x00, key2 at +0x04, *src at +0x08.
// Arguments are popped by `ret 0xC`.
// @lift 0084D1B0
// @this -
// @branches 2
// @indirect 1
void make_12_byte_record_0084D1B0(std::uint32_t key1, std::uint32_t key2,
                                  const std::uint32_t *src)
{
    std::uint32_t *record = static_cast<std::uint32_t *>(
        operator_new(0x0C));                               // 0x00830CA0
    if (record == nullptr)
        throw std::bad_alloc();                            // dispatch [0x9434B8]; throw_exception_thunk (0x008C6E44)
    record[0] = key1;
    record[1] = key2;
    record[2] = *src;
}
// n is a count: allocates n*4 bytes; throws when n > 0x3FFFFFFF or the
// allocation fails (n == 0 returns null).
// @lift 00856F60
// @this -
// @branches 3
// @indirect 1
void *allocate_n_4_or_throw_00856F60(std::int32_t n)
{
    if (n == 0)
        return nullptr;
    if (n <= 0x3FFFFFFF) {
        void *p = operator_new(static_cast<std::size_t>(n) * 4); // 0x00830CA0
        if (p != nullptr)
            return p;
    }
    throw std::bad_alloc();                                // dispatch [0x9434B8]; throw_exception_thunk (0x008C6E44)
}
// n is a count: allocates n*0xD4 bytes; throws when n > 0x013521CF or the
// allocation fails (n == 0 returns null).
// @lift 00866560
// @this -
// @branches 3
// @indirect 1
void *allocate_n_212_or_throw_00866560(std::int32_t n)
{
    if (n == 0)
        return nullptr;
    if (n <= 0x013521CF) {
        void *p = operator_new(static_cast<std::size_t>(n) * 0xD4); // 0x00830CA0
        if (p != nullptr)
            return p;
    }
    throw std::bad_alloc();                                // dispatch [0x9434B8]; throw_exception_thunk (0x008C6E44)
}
// n is a count: allocates n*0x18 bytes; throws when n > 0x0AAAAAAA or the
// allocation fails (n == 0 returns null).
// @lift 008665C0
// @this -
// @branches 3
// @indirect 1
void *allocate_n_24_or_throw_008665C0(std::int32_t n)
{
    if (n == 0)
        return nullptr;
    if (n <= 0x0AAAAAAA) {
        void *p = operator_new(static_cast<std::size_t>(n) * 0x18); // 0x00830CA0
        if (p != nullptr)
            return p;
    }
    throw std::bad_alloc();                                // dispatch [0x9434B8]; throw_exception_thunk (0x008C6E44)
}
// n is a count: allocates n*0x3C bytes; throws when n > 0x04444444 or the
// allocation fails (n == 0 returns null).
// @lift 00866620
// @this -
// @branches 3
// @indirect 1
void *allocate_n_60_or_throw_00866620(std::int32_t n)
{
    if (n == 0)
        return nullptr;
    if (n <= 0x04444444) {
        void *p = operator_new(static_cast<std::size_t>(n) * 0x3C); // 0x00830CA0
        if (p != nullptr)
            return p;
    }
    throw std::bad_alloc();                                // dispatch [0x9434B8]; throw_exception_thunk (0x008C6E44)
}
// Builds a 0x14-byte record: key1 at +0x00, key2 at +0x04, then src[0..2] at
// +0x08..+0x10; if src[2] is non-null its pointed-to counter is incremented.
// Arguments are popped by `ret 8`; `source` arrives in esi.
// @lift 00868190
// @this -
// @branches 3
// @indirect 1
void make_20_byte_record_00868190(std::uint32_t key1, std::uint32_t key2,
                                  const std::uint32_t *src)
{
    std::uint32_t *record = static_cast<std::uint32_t *>(
        operator_new(0x14));                               // 0x00830CA0
    if (record == nullptr)
        throw std::bad_alloc();                            // dispatch [0x9434B8]; throw_exception_thunk (0x008C6E44)
    record[0] = key1;
    record[1] = key2;
    record[2] = src[0];
    record[3] = src[1];
    record[4] = src[2];
    if (src[2] != 0)
        ++*reinterpret_cast<std::uint32_t *>(
            static_cast<std::uintptr_t>(src[2]));           // inc dword ptr [edx]
}
// Walks a binary-tree node through the double pointer `it`: the node layout is
// { +0x00 left, +0x04 parent, +0x08 right, +0x31 is-nil byte } (MSVC _Tree
// shape, LIKELY).  The exact role (iterator step vs bound search) is not
// established; the right-climb path is the increment shape.
// @lift 008688E0
// @this -
// @branches 8
// @indirect 0
void tree_walk_008688E0(void **it)
{
    tree_node *node = static_cast<tree_node *>(*it);        // ecx = [eax]
    if (node->isnil == 0) {
        *it = node->right;                                  // [ecx+8]
        return;
    }
    tree_node *left = node->left;                            // edx = [ecx]
    if (left->isnil == 0) {
        tree_node *child = left->right;
        if (child->isnil == 0) {
            do {
                left = child;
                child = left->right;
            } while (child->isnil == 0);
        }
        *it = left;
        return;
    }
    tree_node *parent = node->parent;                        // [ecx+4]
    if (parent->isnil == 0) {
        do {
            if (*it != parent) break;
            *it = parent;
            parent = parent->parent;
        } while (parent->isnil == 0);
    }
    node = static_cast<tree_node *>(*it);
    if (node->isnil == 0)
        *it = parent;
}
// Builds a 0x28-byte record: key1 at +0x00, key2 at +0x04, then eight words
// from `source` (arrives in esi) at +0x08..+0x24; source[0] is refcounted
// (its counter is incremented when non-null).  Arguments are popped by
// `ret 8`.
// @lift 00886DE0
// @this -
// @branches 3
// @indirect 1
void make_40_byte_record_00886DE0(std::uint32_t key1, std::uint32_t key2,
                                  const std::uint32_t *src)
{
    std::uint32_t *record = static_cast<std::uint32_t *>(
        operator_new(0x28));                               // 0x00830CA0
    if (record == nullptr)
        throw std::bad_alloc();                            // dispatch [0x9434B8]; throw_exception_thunk (0x008C6E44)
    record[0] = key1;
    record[1] = key2;
    record[2] = src[0];
    if (src[0] != 0)
        ++*reinterpret_cast<std::uint32_t *>(
            static_cast<std::uintptr_t>(src[0]));           // inc dword ptr [edx]
    record[3] = src[1];
    record[4] = src[2];
    record[5] = src[3];
    record[6] = src[4];
    record[7] = src[5];
    record[8] = src[6];
    record[9] = src[7];
}
// n is a count: allocates n*0x3C bytes; throws when n > 0x04444444 or the
// allocation fails.  Same shape as allocate_n_60_or_throw_00866620 (twin),
// with no zero check: n == 0 still calls operator new(0).
// @lift 00889550
// @this -
// @branches 2
// @indirect 1
void *allocate_n_60_or_throw_00889550(std::int32_t n)
{
    if (n <= 0x04444444) {
        void *p = operator_new(static_cast<std::size_t>(n) * 0x3C); // 0x00830CA0
        if (p != nullptr)
            return p;
    }
    throw std::bad_alloc();                                // dispatch [0x9434B8]; throw_exception_thunk (0x008C6E44)
}
// Builds a 0x14-byte record: key1 at +0x00, key2 at +0x04, then
// { src[0] (refcounted), src[1], src[2] } at +0x08..+0x10.  Arguments are
// popped by `ret 8`; `source` arrives in esi.
// @lift 0088D330
// @this -
// @branches 3
// @indirect 1
void make_20_byte_record_0088D330(std::uint32_t key1, std::uint32_t key2,
                                  const std::uint32_t *src)
{
    std::uint32_t *record = static_cast<std::uint32_t *>(
        operator_new(0x14));                               // 0x00830CA0
    if (record == nullptr)
        throw std::bad_alloc();                            // dispatch [0x9434B8]; throw_exception_thunk (0x008C6E44)
    record[0] = key1;
    record[1] = key2;
    record[2] = src[0];
    if (src[0] != 0)
        ++*reinterpret_cast<std::uint32_t *>(
            static_cast<std::uintptr_t>(src[0]));           // inc dword ptr [edx]
    record[3] = src[1];
    record[4] = src[2];
}
// Builds a 0x18-byte record: key1 at +0x00, key2 at +0x04, then
// { src[0] (refcounted), src[1], src[2], src[3] } at +0x08..+0x14.
// Arguments are popped by `ret 8`; `source` arrives in esi.
// @lift 0088D430
// @this -
// @branches 3
// @indirect 1
void make_24_byte_record_0088D430(std::uint32_t key1, std::uint32_t key2,
                                  const std::uint32_t *src)
{
    std::uint32_t *record = static_cast<std::uint32_t *>(
        operator_new(0x18));                               // 0x00830CA0
    if (record == nullptr)
        throw std::bad_alloc();                            // dispatch [0x9434B8]; throw_exception_thunk (0x008C6E44)
    record[0] = key1;
    record[1] = key2;
    record[2] = src[0];
    if (src[0] != 0)
        ++*reinterpret_cast<std::uint32_t *>(
            static_cast<std::uintptr_t>(src[0]));           // inc dword ptr [edx]
    record[3] = src[1];
    record[4] = src[2];
    record[5] = src[3];
}
// EH funclet: takes the pair at [ebp+8] (a pointer to a structure whose
// +0x04 field is a node), reads *node and calls 0x00891470 with
// (value, node) plus &[ebp+0xC] as a hidden out argument in edi, then throws
// the bad_alloc object.  The called helper's role is not established here;
// the argument order is read from the pushes.
// @lift 00891C47
// @this -
// @branches 0
// @indirect 1
void eh_invoke_and_throw_00891C47(void *pair)
{
    // pair is the parent frame's [ebp+8]; [ebp+0xC] is a hidden out slot (edi)
    void *node = *reinterpret_cast<void **>(static_cast<char *>(pair) + 4);
    std::uint32_t value = *reinterpret_cast<std::uint32_t *>(node);
    sub_00891470(value, node);                             // 0x00891470 (edi = &out)
    throw std::bad_alloc();                                // dispatch [0x9434B8]; throw_exception_thunk (0x008C6E44)
}
// Landing pad at the tail of 00891C47.
// @lift 00891C62
// @this -
// @branches 0
// @indirect 1
void bad_alloc_rethrow_00891C62(void *exception)
{
    (void)exception;
    throw std::bad_alloc();                                // dispatch [0x9434B8]; throw_exception_thunk (0x008C6E44)
}
// Initializes a list header through `self` (arrives in esi): size at +0x08
// zeroed, sentinel pointer at +0x04, a 0x30-byte sentinel allocated and
// self-linked (next/prev/second), two flag bytes +0x28/+0x29 set to 1, and
// self returned.  Same shape as init_global_list_006978D0 with the header in
// esi instead of a global.
// @lift 00893FD0
// @this -
// @branches 1
// @indirect 1
void *list_init_00893FD0(void *self)
{
    list_header_full *list = static_cast<list_header_full *>(self);
    list->count = 0;                                       // +0x08
    void *sentinel = operator_new(0x30);                    // 0x00830CA0
    if (sentinel == nullptr)
        throw std::bad_alloc();                            // dispatch [0x9434B8]; throw_exception_thunk (0x008C6E44)
    list->sentinel = sentinel;                              // +0x04
    *reinterpret_cast<void **>(sentinel) = sentinel;
    *reinterpret_cast<void **>(static_cast<char *>(sentinel) + 4) = sentinel;
    *reinterpret_cast<void **>(static_cast<char *>(sentinel) + 8) = sentinel;
    *reinterpret_cast<std::uint8_t *>(static_cast<char *>(sentinel) + 0x28) = 1;
    *reinterpret_cast<std::uint8_t *>(static_cast<char *>(sentinel) + 0x29) = 1;
    return self;                                           // eax = esi
}
// EH funclet, same shape as 00891C47 but calling 0x008944A0.
// @lift 00894457
// @this -
// @branches 0
// @indirect 1
void eh_invoke_and_throw_00894457(void *pair)
{
    // pair is the parent frame's [ebp+8]; [ebp+0xC] is a hidden out slot (edi)
    void *node = *reinterpret_cast<void **>(static_cast<char *>(pair) + 4);
    std::uint32_t value = *reinterpret_cast<std::uint32_t *>(node);
    sub_008944A0(value, node);                             // 0x008944A0 (edi = &out)
    throw std::bad_alloc();                                // dispatch [0x9434B8]; throw_exception_thunk (0x008C6E44)
}
// Landing pad at the tail of 00894457.
// @lift 00894472
// @this -
// @branches 0
// @indirect 1
void bad_alloc_rethrow_00894472(void *exception)
{
    (void)exception;
    throw std::bad_alloc();                                // dispatch [0x9434B8]; throw_exception_thunk (0x008C6E44)
}
// Unwind funclet: releases [ebp+8] through the STL delete pointer and
// rethrows the bad_alloc.
// @lift 00894A8B
// @this -
// @branches 0
// @indirect 2
void bad_alloc_unwind_00894A8B(void *block)
{
    --g_liveBlockCount;                                    // 0x00EAF02C
    g_opDelete(block);                                     // call [0x00943480]
    throw std::bad_alloc();                                // dispatch [0x9434B8]; throw_exception_thunk (0x008C6E44)
}
// Landing pad at the tail of 00894A8B.
// @lift 00894AA7
// @this -
// @branches 0
// @indirect 1
void bad_alloc_rethrow_00894AA7(void *exception)
{
    (void)exception;
    throw std::bad_alloc();                                // dispatch [0x9434B8]; throw_exception_thunk (0x008C6E44)
}
// n is a count: allocates n*0x30 bytes; throws when n > 0x05555555 or the
// allocation fails.  Same shape as allocate_n_48_or_throw_0074E040 (twin),
// with no zero check: n == 0 still calls operator new(0).
// @lift 00894AD0
// @this -
// @branches 2
// @indirect 1
void *allocate_n_48_or_throw_00894AD0(std::int32_t n)
{
    if (n <= 0x05555555) {
        void *p = operator_new(static_cast<std::size_t>(n) * 0x30); // 0x00830CA0
        if (p != nullptr)
            return p;
    }
    throw std::bad_alloc();                                // dispatch [0x9434B8]; throw_exception_thunk (0x008C6E44)
}
// EH landing pad: builds two local exception objects ([ebp-0x13C] and
// [ebp-0x100]), throws through throw_exception_thunk, then continues with
// sub_00897FB0(2), stores its low byte in bl, calls sub_00404710 with
// ecx = [ebp-0x50] and tail-jumps to sub_00896D81.  The code after the throw
// is the compiler's catch continuation; roles are LIKELY.
// @lift 00896F93
// @this -
// @branches 0
// @indirect 1
void eh_landing_00896F93()
{
    throw std::bad_alloc();                                // dispatch [0x9434B8]; throw_exception_thunk (0x008C6E44)
    std::uint8_t bl = static_cast<std::uint8_t>(sub_00897FB0(2)); // 0x00897FB0
    sub_00404710();                                        // 0x00404710, ecx = [ebp-0x50]
    sub_00896D81((std::uint32_t)bl);                        // 0x00896D81 (tail jump)
}
// n is a count: allocates n*2 bytes; throws when n > 0x7FFFFFFF or the
// allocation fails (n == 0 returns null).  On the throw path the argument
// slot is zeroed and the exception object is passed to sub_008C690E before
// throw_exception_thunk.
// @lift 008B67D5
// @this -
// @branches 3
// @indirect 0
void *allocate_n_2_or_throw_008B67D5(std::int32_t n)
{
    if (n == 0)
        return nullptr;
    if (n <= 0x7FFFFFFF) {
        void *p = operator_new(static_cast<std::size_t>(n) * 2); // 0x00830CA0
        if (p != nullptr)
            return p;
    }
    sub_008C690E();                                        // 0x008C690E (exception object setup)
    throw std::bad_alloc();                                // throw_exception_thunk (0x008C6E44)
}
// Allocates a 0x21C-byte record and fills it from two sources: the three
// dwords at +0x00..+0x08 are all source_a->[4], +0x0C..+0x1F copies the first
// 0x14 bytes of source_b, +0x20..+0x217 copies 0x7E dwords from source_b+0x14,
// the word at +0x218 is zeroed and the last two bytes stay uninitialised.
// source_a arrives in eax, source_b in ecx; the record is returned.
// @lift 0074EAC0
// @this -
// @branches 2
// @indirect 1
void *copy_540_byte_record_0074EAC0(const void *source_a,
                                    const void *source_b)
{
    char *record = static_cast<char *>(operator_new(0x21C)); // 0x00830CA0
    if (record == nullptr)
        throw std::bad_alloc();                             // dispatch [0x9434B8]; throw_exception_thunk (0x008C6E44)
    const std::uint32_t *a = reinterpret_cast<const std::uint32_t *>(source_a);
    const char *b = static_cast<const char *>(source_b);
    std::uint32_t *words = reinterpret_cast<std::uint32_t *>(record);
    words[0] = a[1];                                        // src+0x04
    words[1] = a[1];
    words[2] = a[1];
    std::uint32_t * tail = reinterpret_cast<std::uint32_t *>(record + 0xC);
    for (int i = 0; i < 5; ++i)                             // 0x14 bytes
        tail[i] = reinterpret_cast<const std::uint32_t *>(b)[i];
    for (int i = 0; i < 0x7E; ++i)                          // rep movsd 0x7E dwords
        reinterpret_cast<std::uint32_t *>(record + 0x20)[i] =
            reinterpret_cast<const std::uint32_t *>(b + 0x14)[i];
    *reinterpret_cast<std::uint16_t *>(record + 0x218) = 0;
    return record;
}
// Pushes one 0x2C-byte element into the ring buffer `self` (arrives in edi):
// grows it when full (00898600), computes (begin + count) mod capacity,
// lazily allocates the slot, copies the three leading words, constructs the
// embedded string at +0x0C from source+0x0C (via 004047D0), copies the word at
// +0x28 and increments count.
// @lift 00898190
// @class ring_header
// @this edi
// @branches 5
// @indirect 1
void ring_push_00898190(ring_header *self, const ring_element *source)
{
    if (self->capacity <= self->count + 1)
        ring_grow_00898600(self);                          // 0x00898600
    std::uint32_t index = self->begin + self->count;
    if (index > self->capacity)
        index -= self->capacity;
    ring_element **slots = reinterpret_cast<ring_element **>(
        reinterpret_cast<char *>(self) + 0x04);
    if (slots[index] == nullptr) {
        slots[index] = static_cast<ring_element *>(
            operator_new(0x2C));                           // 0x00830CA0
        if (slots[index] == nullptr)
            throw std::bad_alloc();                        // dispatch [0x9434B8]; throw_exception_thunk (0x008C6E44)
    }
    ring_element *slot = slots[index];
    slot->words[0] = source->words[0];
    slot->words[1] = source->words[1];
    slot->words[2] = source->words[2];
    sub_004047D0(&slot->str, &source->str, 0, static_cast<std::uint32_t>(-1)); // 0x004047D0
    slot->tail = source->tail;
    ++self->count;
}
// ===========================================================================
// Global container initialiser.
// ===========================================================================
// Initialises one global container header: count = 0, a one-node circular
// sentinel list, three zeroed words, one zeroed global word, and three
// zeroed global tables (0x690 + 0x1A4 + 0x1A4 bytes).  The operator new
// result is checked against null and a bad_alloc is thrown through the
// guest EH runtime when it fails (the STL's "not enough memory" path).
// @lift 0068DD50
// @this esi
// @class list_container_0068DD50
// @extra 0x00 (head is loaded into eax and dereferenced there)
// @branches 1
// @indirect 1
void global_container_init_0068DD50(list_container_0068DD50 *self)
{
    self->count = 0;                                  // +0x04
    list_node *node = static_cast<list_node *>(operator_new(0x0C)); // 0x00830CA0
    if (!node) {
        eh_exception_object ex;
        ex.vptr = reinterpret_cast<void *>(0x009446C4);   // bad_alloc vtable
        throw_exception_thunk(&ex, reinterpret_cast<const void *>(0x00A32608));
    }
    self->head = node;                                // +0x00
    node->next = node;
    node = self->head;
    node->prev = node;
    self->field0C = 0;                                // +0x0C
    self->field10 = 0;                                // +0x10
    self->field14 = 0;                                // +0x14
    g_state_EAEE24 = 0;                               // 0x00EAEE24
    std::memset(g_buffer_EB78A8, 0, 0x690);           // 0x008C6F7E
    std::memset(g_buffer_EB7F38, 0, 0x1A4);
    std::memset(g_buffer_EB80E0, 0, 0x1A4);
}
// ===========================================================================
// List merge.
// ===========================================================================
// Merges the nodes of `other` into `self` in key order (key is the signed
// dword at node +0x0C).  The two list headers are compared first; equal
// headers return immediately.  Nodes are moved with the range-transfer
// helper 0x00723F00 instead of being relinked by hand.
// @lift 00723E90
// @this esi
// @class list_container_0068DD50
// @extra 0x00 (head is loaded into otherHead/selfHead and dereferenced there)
// @branches 6
// @indirect 0
void list_merge_00723E90(list_container_0068DD50 *self,
                         list_container_0068DD50 *other)
{
    if (self == other)
        return;
    list_node_key *otherHead =
        reinterpret_cast<list_node_key *>(other->head);   // [edi]
    list_node_key *selfHead =
        reinterpret_cast<list_node_key *>(self->head);     // [esi]
    list_node_key *a = reinterpret_cast<list_node_key *>(selfHead->next);  // [edx]
    list_node_key *b = reinterpret_cast<list_node_key *>(otherHead->next); // [ecx]
    if (b == otherHead)
        goto tail;
    do {
        if (a == selfHead)
            goto done;
        if (a->key < b->key) {
            std_list_transfer_range_00723F00(
                b, a, reinterpret_cast<list_node_key *>(a->next)); // 0x00723F00
            b = reinterpret_cast<list_node_key *>(b->next);
        } else {
            b = reinterpret_cast<list_node_key *>(b->next);
        }
    } while (b != otherHead);
tail:
    if (a != selfHead) {
        // The lift loads self->count into eax just before the call and nothing
        // reads it afterwards (dead in the source too).
        std::uint32_t deadCount = self->count;
        std_list_transfer_range_00723F00(otherHead, a, selfHead); // 0x00723F00
        (void)deadCount;
    }
done:
    return;
}
// ===========================================================================
// 0x54-byte record factory (second layout).
// ===========================================================================
// Allocates a 0x54-byte record and copies the source into it: the same source
// dword (+0x04) into the first three output dwords, then the inline array at
// +0x0C (two dwords from source +0x00/+0x04 and fifteen from source +0x08),
// then zeroes the word at +0x50.  The `if (address of +0x0C)` test can never
// be false; it is the residue of an inlined string assignment and is kept.
// @lift 007F1570
// @this -
// @branches 2
// @indirect 1
record_54b *record_54b_alloc_copy_007F1570(record_54b *out,
                                          const record_54b *src)
{
    out = static_cast<record_54b *>(operator_new(0x54)); // 0x00830CA0
    if (!out) {
        eh_exception_object ex;
        ex.vptr = reinterpret_cast<void *>(0x009446C4);   // bad_alloc vtable
        throw_exception_thunk(&ex, reinterpret_cast<const void *>(0x00A32608));
    }
    out->f00 = src->f04;
    out->f04 = src->f04;
    out->f08 = src->f04;
    if (reinterpret_cast<std::uintptr_t>(out->array0C) != 0) {
        out->array0C[0] = src->f00;
        out->array0C[1] = src->f04;
        for (std::uint32_t i = 0; i < 15; ++i)          // rep movsd
            out->array0C[2 + i] = src->array0C[2 + i];
    }
    out->f50 = 0;                                      // +0x50
    return out;
}
// ===========================================================================
// Ring buffer push (0x54-byte elements).
// ===========================================================================
// Grows the ring when capacity <= count + 1, wraps the write index
// (head + count, subtract capacity once), lazily allocates the element slot,
// copies a 0x54-byte record into it and increments the count.  The copy stops
// at +0x51: the last two bytes of the element are left untouched, as in the
// lift.
// @lift 00848F40
// @this ebx
// @class ring_54
// @branches 5
// @indirect 1
void ring_push_54_00848F40(ring_54 *self, const record_54 *value)
{
    if (self->capacity <= self->count + 1)             // +0x08, +0x10
        ring_grow_00849060(self);                      // 0x00849060
    std::uint32_t index = self->head + self->count;    // +0x0C, +0x10
    if (index >= self->capacity)                       // +0x08
        index -= self->capacity;
    if (!self->slots[index]) {                          // +0x04
        record_54 *created = static_cast<record_54 *>(operator_new(0x54));
        if (!created) {
            eh_exception_object ex;
            ex.vptr = reinterpret_cast<void *>(0x009446C4); // bad_alloc vtable
            throw_exception_thunk(&ex,
                                  reinterpret_cast<const void *>(0x00A32608));
        }
        self->slots[index] = created;
    }
    record_54 *slot = self->slots[index];
    if (slot) {
        for (int i = 0; i < 16; ++i)                    // rep movsd
            slot->words[i] = value->words[i];
        slot->f40 = value->f40;                         // +0x40
        slot->f44 = value->f44;                         // +0x44
        slot->f48 = value->f48;                         // +0x48
        slot->f4C = value->f4C;                         // +0x4C
        slot->f50 = value->f50;                         // +0x50
        slot->f51 = value->f51;                         // +0x51
    }
    ++self->count;                                     // +0x10
}
// ===========================================================================
// Stream-buffer buffer install.
// ===========================================================================
// Sets a new buffer of `count` bytes copied from `source`.  When mode bits 1
// and 2 are both set (0x40 & 6 == 6) the call is a no-op.  The end pointer is
// stored at +0x3C; the three pointer pairs are refreshed depending on mode
// bits 0x04 and 0x02; bit 0x01 is set at the end.  Mode bit 0x10 keeps the
// pre-call eax value (the mode mask) in the second pointer instead of the new
// buffer address - preserved because the lift does exactly that.
// @lift 004BC560
// @this esi
// @class stringbuf_state
// @branches 8
// @indirect 1
void streambuf_set_buffer_004BC560(stringbuf_state *self,
                                   const void *source,
                                   std::size_t count)
{
    std::uint32_t value = self->flags40 & 6u;          // +0x40, eax at entry
    if (value == 6u)
        return;
    char *buffer = nullptr;
    if (count != 0) {
        // The guest compares the count against 0xFFFFFFFF (npos) and throws
        // bad_alloc when larger; a 32-bit size_t can never be.
        if (count > static_cast<std::size_t>(0xFFFFFFFFu)) {
            eh_exception_object ex;
            ex.vptr = reinterpret_cast<void *>(0x009446C4); // bad_alloc vtable
            throw_exception_thunk(&ex,
                                  reinterpret_cast<const void *>(0x00A32608));
        }
        buffer = static_cast<char *>(operator_new(count)); // 0x00830CA0
        if (!buffer) {
            eh_exception_object ex;
            ex.vptr = reinterpret_cast<void *>(0x009446C4); // bad_alloc vtable
            throw_exception_thunk(&ex,
                                  reinterpret_cast<const void *>(0x00A32608));
        }
    }
    thunk_memcpy_008C6E50(buffer, source, count);       // 0x008C6E50
    self->endPtr3C = buffer + count;                    // +0x3C
    if (!(self->flags40 & 4u)) {
        *static_cast<void **>(self->ptr10) = buffer;    // +0x10
        *static_cast<void **>(self->ptr20) = buffer;    // +0x20
        *static_cast<std::uint32_t *>(self->ptr30) = static_cast<std::uint32_t>(count); // +0x30
    }
    if (!(self->flags40 & 2u)) {
        if (!(self->flags40 & 0x10u))
            value = reinterpret_cast<std::uintptr_t>(buffer);
        *static_cast<void **>(self->ptr14) = buffer;    // +0x14
        *static_cast<void **>(self->ptr24) =
            reinterpret_cast<void *>(value);           // +0x24
        *static_cast<std::uintptr_t *>(self->ptr34) =
            reinterpret_cast<std::uintptr_t>(buffer) - value + count; // +0x34
        if (*static_cast<void **>(self->ptr20) == nullptr) {
            *static_cast<void **>(self->ptr10) = buffer;
            *static_cast<void **>(self->ptr20) = nullptr;
            *static_cast<void **>(self->ptr30) = buffer;
        }
    }
    self->flags40 |= 1u;                               // +0x40
}
// ===========================================================================
// Two-header container constructor.
// ===========================================================================
// Builds two list-like headers: each header gets an 8-byte sentinel node from
// operator new whose links are zeroed and then next is set to the header
// address; four words after each sentinel pointer are zeroed.  The tail pairs
// +0x40/+0x44 and +0x70/+0x74 are capacity fields (0x0F) with a zeroed
// companion and a byte flag, and a word at +0x7C is set to 1.  The fs:[0]
// chain and cookie are SEH scaffolding; each failed allocation throws
// bad_alloc through the guest dispatcher.
// @lift 00895C80
// @this esi
// @class container_pair_00895C80
// @extra 0x00 (the sentinel pointer is written through [esi] with no offset)
// @branches 2
// @indirect 2
container_pair_00895C80 *container_pair_ctor_00895C80(
    container_pair_00895C80 *self)
{
    self->field00 = nullptr;                           // +0x00
    list_node *node = static_cast<list_node *>(operator_new(8)); // 0x00830CA0
    if (!node) {
        eh_exception_object ex;
        ex.vptr = reinterpret_cast<void *>(0x009446C4);   // bad_alloc vtable
        throw_exception_thunk(&ex, reinterpret_cast<const void *>(0x00A32608));
    }
    self->field00 = node;
    node->next = nullptr;
    node->prev = nullptr;
    self->field00->next = reinterpret_cast<list_node *>(self);
    self->field04 = 0;                                 // +0x04
    self->field08 = 0;                                 // +0x08
    self->field0C = 0;                                 // +0x0C
    self->field10 = 0;                                 // +0x10
    // Second header at +0x18, built the same way.
    list_node **second = reinterpret_cast<list_node **>(
        reinterpret_cast<char *>(self) + 0x18);
    *second = nullptr;
    list_node *node2 = static_cast<list_node *>(operator_new(8)); // 0x00830CA0
    if (!node2) {
        eh_exception_object ex;
        ex.vptr = reinterpret_cast<void *>(0x009446C4);   // bad_alloc vtable
        throw_exception_thunk(&ex, reinterpret_cast<const void *>(0x00A32608));
    }
    *second = node2;
    node2->next = nullptr;
    node2->prev = nullptr;
    (*second)->next = reinterpret_cast<list_node *>(second);
    *reinterpret_cast<std::uint32_t *>(second + 1) = 0; // +0x1C
    *reinterpret_cast<std::uint32_t *>(second + 2) = 0; // +0x20
    *reinterpret_cast<std::uint32_t *>(second + 3) = 0; // +0x24
    *reinterpret_cast<std::uint32_t *>(second + 4) = 0; // +0x28
    self->field44 = 0x0F;                               // +0x44
    self->field40 = 0;                                  // +0x40
    self->field30 = 0;                                  // +0x30
    self->field74 = 0x0F;                               // +0x74
    self->field70 = 0;                                  // +0x70
    self->field60 = 0;                                  // +0x60
    self->field7C = 1;                                  // +0x7C
    return self;
}
// ===========================================================================
// Composite (two lists + tree) constructor.
// ===========================================================================
// Three allocations, each checked and each throwing bad_alloc through the
// guest dispatcher on failure: a 0x14-byte list sentinel at +0x00, a second at
// +0x0C, and a 0x34-byte tree header at +0x1C whose links point to itself and
// whose colour/is-nil bytes at +0x30/+0x31 are both 1.  Counters at +0x10 and
// +0x20 are zeroed.  SEH frame is scaffolding.
// @lift 00867710
// @this esi
// @class composite_tree_00867710
// @extra 0x00 (the first sentinel pointer is written through [esi] with no offset)
// @branches 3
// @indirect 3
composite_tree_00867710 *composite_tree_ctor_00867710(
    composite_tree_00867710 *self)
{
    self->field04 = 0;                                 // +0x04
    list_node *first = static_cast<list_node *>(operator_new(0x14)); // 0x00830CA0
    if (!first) {
        eh_exception_object ex;
        ex.vptr = reinterpret_cast<void *>(0x009446C4);   // bad_alloc vtable
        throw_exception_thunk(&ex, reinterpret_cast<const void *>(0x00A32608));
    }
    self->field00 = first;                             // +0x00
    first->next = first;
    self->field00->prev = self->field00;
    self->field10 = 0;                                 // +0x10
    list_node *second = static_cast<list_node *>(operator_new(0x14)); // 0x00830CA0
    if (!second) {
        eh_exception_object ex;
        ex.vptr = reinterpret_cast<void *>(0x009446C4);   // bad_alloc vtable
        throw_exception_thunk(&ex, reinterpret_cast<const void *>(0x00A32608));
    }
    self->field0C = second;                            // +0x0C
    second->next = second;
    self->field0C->prev = self->field0C;
    tree_header *tree = static_cast<tree_header *>(operator_new(0x34)); // 0x00830CA0
    if (!tree) {
        eh_exception_object ex;
        ex.vptr = reinterpret_cast<void *>(0x009446C4);   // bad_alloc vtable
        throw_exception_thunk(&ex, reinterpret_cast<const void *>(0x00A32608));
    }
    self->field1C = tree;                              // +0x1C
    tree->left = tree;
    tree->parent = tree;
    tree->right = tree;
    tree->red = 1;                                     // +0x30
    tree->isnil = 1;                                   // +0x31
    self->field20 = 0;                                 // +0x20
    return self;
}
// ===========================================================================
// Six-list table initialiser.
// ===========================================================================
// Runs the manager's base initialiser, sets the element count to 6, allocates
// a six-pointer array (checked 6*4 product; the mul/seto/neg/or sequence uses
// -1 as the overflow sentinel) and fills each slot with a 0x10-byte element
// from the guest allocator [0x943374].  A failed allocation runs the heap
// report path ([0x94365C], [0x9434CC], [0x943658]) and stores null.  Each
// element gets an 8-byte-usable list sentinel from operator new; a second
// allocation failure throws bad_alloc.  The ring-teardown loop after the
// sentinel init is dead on this path (the sentinel is its own only node).
// Returns true (al = 1).  SEH frame is scaffolding.
// @lift 0084CB80
// @this -
// @branches 6
// @indirect 6
bool manager_init_six_lists_0084CB80(manager_0084CB80 *self)
{
    clCollisionManager__helper_0084CCF0(self);          // 0x0084CCF0
    self->field3B8 = 6;                                 // +0x3B8
    self->field3B4 = operator_new(24);                  // 0x00830CA0, 6 * 4 checked
    for (std::uint32_t i = 0; i < 6; ++i) {
        ++g_liveBlockCount;                            // 0x00EAF02C
        element_10 *elem = static_cast<element_10 *>(g_heapAlloc(0x10)); // [0x943374]
        if (!elem) {
            g_heapFreePair(nullptr, nullptr);           // [0x94365C]
            g_heapReport(g_heapBase_EAB8A0, g_heapBlock_A10178, 0x10,
                         static_cast<std::uint32_t>(g_liveBlockCount)); // [0x9434CC]
            g_heapSetup(nullptr, g_heapBase_EAB8A0, g_heapBlock_A10168,
                        0x51000);                      // [0x943658]
        }
        if (elem) {
            elem->field08 = 0;                         // +0x08
            list_node *node = static_cast<list_node *>(operator_new(0x0C)); // 0x00830CA0
            if (!node) {
                eh_exception_object ex;
                ex.vptr = reinterpret_cast<void *>(0x009446C4); // bad_alloc vtable
                throw_exception_thunk(&ex,
                                      reinterpret_cast<const void *>(0x00A32608));
            }
            elem->field04 = node;                      // +0x04
            node->next = node;
            elem->field00 = 0;                         // +0x00
            list_node *oldNext = node->next;            // eax = [ecx]
            node->next = node;                         // [ecx] = ecx
            node->prev = node;                         // [ecx+4] = ecx
            elem->field08 = 0;
            while (oldNext != elem->field04) {          // dead on this path
                list_node *next = oldNext->next;
                --g_liveBlockCount;                    // 0x00EAF02C
                g_opDelete(oldNext);                   // [0x00943480]
                oldNext = next;
            }
        }
        static_cast<void **>(self->field3B4)[i] = elem; // +0x3B4
    }
    return true;
}
// ===========================================================================
// Large manager-like object constructor (structure-first).
// ===========================================================================
// The object is [ebp+8] (ebx).  The first construction region is
// reconstructed exactly; the remaining 700 lift lines are covered by the
// field map and the call-edge list, not by statement-level reconstruction.
// Sub-objects constructed on the object, in call order:
//   0x007F3F30 msg_eggslt_param_007F3F30        base init, no arguments
//   0x007910F0 clMenuAnimationBase__vtable_init_007910F0   at +0x604
//   0x007917B0 FileResource__vtable_init_007917B0         at +0x6CC
//   0x00792740 clMenuAnimationBase__vtable_init_00792740   at +0x780
//   0x008C6920 __ArrayConstruct                  at +0x8CC, 10 x 0x38
//   0x007BC940 helper_clResultGPRewardAnimation_007BC940(...)
//   0x007F4C20 clTrophyAnimationTask__state_copy(...)
//   0x0068ED40 helper_clTrophyAnimationTask_0068ED40(...)
//   0x00849420 uses_crt_00849420(...)
//   0x008494D0 worker_thread_teardown(...)
// A 0x0C-byte list sentinel is allocated with operator new and checked; the
// failure path throws bad_alloc.  fs:[0] frame and cookie are scaffolding.
// @lift 007C6DF0
// @this ebx
// @class object_007C6DF0
// @branches 18
// @indirect 1
void ctor_object_007C6DF0(object_007C6DF0 *self)
{
    msg_eggslt_param_007F3F30();                        // 0x007F3F30
    std::uint32_t minusOne = 0xFFFFFFFFu;               // esi = -1
    std::uint32_t zero = 0;                             // edi = 0
    self->m_4C0 = zero;                                // +0x4C0
    self->m_4C4 = minusOne;                            // +0x4C4
    self->m_540 = minusOne;                            // +0x540
    self->m_544 = minusOne;
    self->m_548 = minusOne;
    self->m_54C = minusOne;
    self->m_550 = minusOne;
    self->m_554 = zero;
    self->m_558 = minusOne;
    self->m_55C = minusOne;
    self->m_560 = zero;
    self->m_564 = minusOne;
    self->m_568 = zero;
    self->m_5BC = zero;                                // +0x5BC
    self->m_5C0 = minusOne;                            // +0x5C0
    self->m_5C8 = zero;                                // +0x5C8
    list_node *node = static_cast<list_node *>(operator_new(0x0C)); // 0x00830CA0
    if (!node) {
        eh_exception_object ex;
        ex.vptr = reinterpret_cast<void *>(0x009446C4);   // bad_alloc vtable
        throw_exception_thunk(&ex, reinterpret_cast<const void *>(0x00A32608));
    }
    self->m_5C4 = reinterpret_cast<std::uint32_t>(node); // +0x5C4
    node->next = node;
    reinterpret_cast<list_node *>(self->m_5C4)->prev =
        reinterpret_cast<list_node *>(self->m_5C4);
    self->m_5D0 = zero;                                // +0x5D0
    self->m_5D4 = zero;
    self->m_5D8 = zero;
    clMenuAnimationBase__vtable_init_007910F0(
        reinterpret_cast<char *>(self) + 0x604);       // 0x007910F0
    FileResource__vtable_init_007917B0(
        reinterpret_cast<char *>(self) + 0x6CC);       // 0x007917B0
    clMenuAnimationBase__vtable_init_00792740(
        reinterpret_cast<char *>(self) + 0x780);       // 0x00792740

    // ---------------------------------------------------------------------
    // Structure-first remainder.  Every direct ebx offset in the lift is
    // listed below (field map from the stores; the header records access
    // widths).  Float-only stores (wrf32) are not field-checked and are not
    // listed here.  No behavioural claim is made for these regions.
    // Call edges in this remainder (address order):
    //   0x0068ED40 helper_clTrophyAnimationTask_0068ED40(...)
    //   0x007BC940 helper_clResultGPRewardAnimation_007BC940(...)
    //   0x007F4C20 clTrophyAnimationTask__state_copy(...)
    //   0x00849420 uses_crt_00849420(...)
    //   0x008494D0 worker_thread_teardown(...)
    //   0x008C6920 __ArrayConstruct(...) is called just before this block
    // m_010 m_014 m_018 m_01C m_020 m_024 m_028 m_02C m_030 m_040 m_044 m_048 m_04C m_050
    // m_054 m_060 m_064 m_068 m_06C m_070 m_074 m_078 m_07C m_080 m_084 m_088 m_08C m_090
    // m_094 m_098 m_0A0 m_0A4 m_0A8 m_0AC m_0C8 m_0CC m_0D0 m_0D4 m_0D8 m_0DC m_0E0 m_0E4
    // m_0E8 m_0EC m_0F0 m_0F4 m_0F8 m_0FC m_100 m_108 m_10C m_110 m_114 m_138 m_178 m_204
    // m_208 m_210 m_214 m_218 m_21C m_220 m_224 m_228 m_22C m_230 m_234 m_238 m_23C m_240
    // m_244 m_248 m_250 m_254 m_258 m_25C m_278 m_27C m_280 m_284 m_288 m_28C m_290 m_294
    // m_298 m_29C m_2A0 m_2A4 m_2A8 m_2AC m_2B0 m_2B8 m_2BC m_2C0 m_2C4 m_31C m_4C0 m_4C4
    // m_4C8 m_4CC m_4D0 m_4D4 m_4D8 m_4DC m_4E0 m_4E4 m_4E8 m_4EC m_4F0 m_4F4 m_4F8 m_4FC
    // m_500 m_504 m_508 m_50C m_510 m_514 m_518 m_51C m_520 m_524 m_528 m_52C m_530 m_534
    // m_538 m_53C m_540 m_544 m_548 m_54C m_550 m_554 m_558 m_55C m_560 m_564 m_568 m_56C
    // m_570 m_574 m_578 m_57C m_580 m_584 m_588 m_58C m_590 m_594 m_598 m_59C m_5A0 m_5A4
    // m_5A8 m_5AC m_5B0 m_5B4 m_5B8 m_5BC m_5C0 m_5C4 m_5C8 m_5D0 m_5D4 m_5D8 m_5DC m_5E0
    // m_5E4 m_5E8 m_5EC m_5F0 m_5F4 m_5F8 m_5FC m_600 m_854 m_858 m_85C m_860 m_864 m_868
    // m_86C m_870 m_874 m_8A0 m_8A4 m_8A8 m_8AC m_8B0 m_8B4 m_8B8 m_8BC m_8C0 m_8C4 m_8C8
    // m_AFC m_B00 m_B04 m_B08 m_B20 m_B30 m_B34 m_B3C m_B50 m_B54 m_B58 m_B5C m_B60 m_B64
    // m_B68 m_B6C m_B70 m_B74 m_B78 m_B7C m_B80 m_B84 m_B88 m_B8C m_B90 m_B94    // ---------------------------------------------------------------------
}
// ===========================================================================
// Global record-registry initialiser (structure-first).
// ===========================================================================
// ebx is the registry object ([ebp+8]); the body is 46 unrolled cycles of the
// same shape.  Each cycle fills a 0x54-byte record on the stack at
// [ebp-0x98] from the read-only float/template tables (a large set of
// 0x0098xxxx/0x00A17xxx constants plus two table pointers at [ebp-0x34] and
// [ebp-0x30]), clones it with 007F1570 and registers it with 007F1390.
// One 0x54-byte block is allocated at the top with operator new; the failure
// path throws bad_alloc.  fs:[0] frame and cookie are scaffolding.
// Summary form below - the guest has no loop, the 46 cycles are unrolled.
// @lift 007EA0D0
// @this -
// @branches 1
// @indirect 1
void init_record_registry_007EA0D0()
{
    void *block = operator_new(0x54);                   // 0x00830CA0 at 007EA10E
    if (!block) {
        eh_exception_object ex;
        ex.vptr = reinterpret_cast<void *>(0x009446C4);   // bad_alloc vtable
        throw_exception_thunk(&ex, reinterpret_cast<const void *>(0x00A32608));
    }
    for (int cycle = 0; cycle < 46; ++cycle) {
        // record at [ebp-0x98]: +0x00..+0x08 words, +0x0C/+0x10 table words,
        // +0x14 15 dwords copied by rep movsd from [ebp-0x54],
        // +0x40..+0x4C floats, +0x50 two words.
        record_54b_alloc_copy_007F1570(nullptr, nullptr); // 0x007F1570
        record_registry_insert_007F1390(nullptr, nullptr); // 0x007F1390
    }
}
// ===========================================================================
// Task/entity constructor (structure-first).
// ===========================================================================
// this arrives in ecx (moved to edi).  [0xEC29C0] is a singleton whose
// +4/+8/+0xC words drive the first base call; the object gets four float
// fields at +0x04..+0x10 (a scale from the doubles at 0x00A17920 and
// 0x00A176A0, then 1.0f), a sub-object at +0x18, and vtable slots at
// +0x14C/+0x150/+0x154.  The body mixes construction with 64 virtual
// dispatches and SEH scaffolding.  Only the first region is reconstructed
// statement by statement; the call edges and field map cover the rest.
// @lift 008467B0
// @this ecx
// @class task_object_008467B0
// @branches 25
// @indirect 64
void ctor_task_object_008467B0(task_object_008467B0 *self)
{
    void **registry = reinterpret_cast<void **>(g_taskRegistry_EC29C0); // 0x00EC29C0
    std::uint32_t word4 = reinterpret_cast<std::uint32_t *>(registry)[1];
    std::uint32_t word8 = reinterpret_cast<std::uint32_t *>(registry)[2];
    bool notOne = reinterpret_cast<std::uint8_t *>(registry)[0xC] != 1;
    clTaskBase__member_00832470(notOne, word4, word8);  // 0x00832470
    union { float f; std::uint32_t u; } scaleBits;
    scaleBits.f = static_cast<float>(
        *reinterpret_cast<double *>(0x00A17920) *
        *reinterpret_cast<double *>(0x00A176A0));
    self->f04 = scaleBits.u;                            // +0x04
    self->f08 = scaleBits.u;                            // +0x08
    self->f0C = scaleBits.u;                            // +0x0C
    self->f10 = 0x3F800000u;                            // +0x10, 1.0f

    // ---------------------------------------------------------------------
    // Structure-first remainder.
    // Field map through ecx: f04 f08 f0C f10 (float block above) and the
    // twice-read vtable slots f14C f150 f154.
    // Call edges in the remainder (address order):
    //   0x00832E80 bad_alloc__helper_00832E80(...)
    //   0x00835E20 Polygon2D__create(...)
    //   0x0083D910 load_task_wrapper_b(...)
    //   0x008478F0 bad_alloc__helper_008478F0(...)
    //   0x00847FC0 bad_alloc__vtable_init_00847FC0(...)
    //   0x00848240 PositionColor3D__create(...)
    //   0x00868F50 view_transform_init_00868F50(...)
    //   0x008690A0 camera_singleton_init_008690A0(...)
    //   0x008C68A1 __security_check_cookie(...)
    //   0x008C6920 __ArrayConstruct(...)
    //   0x008C6F7E memset(...)
    // plus 64 indirect dispatches and the bad_alloc throw through
    //   0x008C6E44 throw_exception_thunk(...)
    // g_liveBlockCount (0x00EAF02C) is incremented/decremented around each
    // allocation; the global allocator/report pointers are g_heapAlloc
    // [0x943374], g_heapReport [0x9434CC], g_heapSetup [0x943658],
    // g_heapFreePair [0x94365C] and [0x943784], with g_heapBlock_A10168,
    // g_heapBlock_A10178 and g_heapBase_EAB8A0 as their data arguments.
    // ---------------------------------------------------------------------
}
// ===========================================================================
// Ring grow (slots array of pointers).
// ===========================================================================
// Grows the slot array of the ring in 00848F40 to capacity + grow, where
// grow = max(capacity/2, 8) when that stays within the 0x30C30C3 limit and
// 1 otherwise.  The ring contents are linearised into the new array with
// three block moves through [0x9434BC] and two zero fills (rep stosd); the
// old slot array is released through g_opDelete.  The "head" index is NOT
// updated by this function - preserved oddity of the lift; the exact ring
// semantics of the rearranged blocks are not established, so the code keeps
// the guest arithmetic verbatim and names fields neutrally.
// @lift 00849060
// @this ebx
// @class ring_54
// @branches 9
// @indirect 5
void ring_grow_00849060(ring_54 *self)
{
    std::uint32_t capacity = self->capacity;            // +0x08
    std::uint32_t grow = 1;                             // edi, [ebp+8]
    if (0x30C30C3u - capacity < 1)                      // element limit
        length_error__vtable_init_008B2BC6(
            reinterpret_cast<void *>(0x009B3AA8));      // 0x008B2BC6
    std::uint32_t half = capacity >> 1;
    if (half < 8)
        half = 8;
    if (half > 1 && capacity <= 0x30C30C3u - half)
        grow = half;
    void **newSlots = static_cast<void **>(
        allocate_n_4_or_throw_00856F60(capacity + grow)); // 0x00856F60
    record_54 **slots = self->slots;                    // +0x04
    std::uint32_t head = self->head;                    // +0x0C
    std::size_t capBytes = capacity * 4u;
    std::size_t headBytes = head * 4u;
    std::size_t tailBytes = capBytes - headBytes;
    memmove_009434BC(newSlots, slots + head, tailBytes);
    char *p = reinterpret_cast<char *>(newSlots) + tailBytes;
    char *zeroAt;
    std::uint32_t zeroCount;
    if (head > grow) {
        memmove_009434BC(p, slots, grow * 4u);
        char *rest = reinterpret_cast<char *>(slots) + grow * 4u;
        std::size_t restBytes = (head - grow) * 4u;
        memmove_009434BC(newSlots, rest, restBytes);
        zeroAt = reinterpret_cast<char *>(newSlots) + restBytes;
        zeroCount = grow;
    } else {
        memmove_009434BC(p, slots, headBytes);
        zeroAt = p + headBytes;
        zeroCount = grow - head;
    }
    for (std::uint32_t i = 0; i < zeroCount; ++i)        // rep stosd
        reinterpret_cast<std::uint32_t *>(zeroAt)[i] = 0;
    for (std::uint32_t i = 0; i < head; ++i)             // second rep stosd
        reinterpret_cast<std::uint32_t *>(newSlots)[i] = 0;
    if (self->slots) {
        --g_liveBlockCount;                            // 0x00EAF02C
        g_opDelete(self->slots);                       // [0x00943480]
    }
    self->capacity += grow;                            // +0x08
    self->slots = reinterpret_cast<record_54 **>(newSlots); // +0x04
}
// @lift 006FB220
// @this esi
// @class arena_header
// @extra 0x0
// @branches 2
// @indirect 3
// Initialise a circular arena header: allocate a 0x200-byte sentinel block,
// self-link it, swap the header into the owner's fields at +0x134/+0x138 and
// release the owner's old arena through the allocator table.  Throws
// bad_alloc when the block allocation fails.  The SEH frame (handler
// 0x008F6E31) is scaffolding.
arena_header *arena_init_006FB220(arena_header *self, void *owner)
{
    const std::uint32_t cookie = g_securityCookie; // cookie xor ebp at entry
    (void)cookie;
    self->f04 = 0;                          // 006FB257
    void *block = operator_new(0x200);      // 006FB25A  00830CA0
    if (block == 0) {
        // 0x006FB2BF: exception vtable 0x009446C4, throw info 0x00A32608.
        eh_exception_object exc;
        g_exceptionInit(&exc);             // [0x9434B8]
        exc.vptr = &g_exceptionVtable;      // 0x009446C4
        throw_exception_thunk(&exc, &g_throwInfo); // 006FB2DF  008C6E44
    }
    self->head = block;                    // 006FB266 (bare [esi])
    static_cast<void **>(block)[0] = block;
    static_cast<void **>(block)[1] = block;
    // 0x006FB26F: the owner comes in through edi (custom convention) and its
    // allocator handle lives at +0x10.
    void *const arena = *(void **)((char *)owner + 0x10);
    g_arenaAlloc(-1, arena);                // [0x9431C0]
    if ((char *)self != (char *)owner + 0x134) { // 006FB281
        void *tmp = *(void **)((char *)owner + 0x134);
        *(void **)((char *)owner + 0x134) = self->head;
        self->head = tmp;
        const std::uint32_t t2 = *(std::uint32_t *)((char *)owner + 0x138);
        *(std::uint32_t *)((char *)owner + 0x138) = self->f04;
        self->f04 = t2;
    }
    g_arenaFree(arena);                    // 006FB2A4  [0x943180]
    return self;                           // eax = esi
}
// @lift 008B3C4F
// @this esi
// @class facet_vector
// @branches 7
// @indirect 1
// Facet-vector insert: with the facet table held, grow the array to
// max(index + 1, 0x28) when needed, zero-fill the new slots, then store the
// facet and release whatever was there.  A failed growth throws bad_alloc
// (exception vtable 0x009446C4, throw info 0x00A32608) after the one-time
// construction of the static exception object.
void facet_vector_insert_008B3C4F(facet_vector *self, void *facet,
                                  std::uint32_t index)
{
    seh_prolog_var();                      // 008C6E5C (handler 0x008F1D57)
    std::uint32_t tableGuard[4];             // [ebp-0x10]
    facet_table_set_008B2F71(tableGuard, 0); // 008B2F71
    if (self->count <= index)               // 008B3C6F: ja skips
        goto done;
    {
        std::uint32_t n = index + 1;        // 008B3C78
        if (n < 0x28)
            n = 0x28;
        void *p = thunk_realloc_crt_008C6FA2(self->array, n * 4); // 008C6FA2
        if (p == 0) {
            // 0x008B3C97: one-time init and throw.
            if ((g_badAllocInit & 1) == 0) {
                g_badAllocInit |= 1;
                exception_ctor_thunk_008C6F9C(&g_badAllocObj, &facet, 1); // 008C6F9C
                g_badAllocObj.vptr = &g_exceptionVtable;        // 0x009446C4
                atexit_008C6AED(nullptr);                      // 008C6AED (0x00942F49)
            }
            eh_exception_object exc;       // [ebp-0x1C]
            exception_ctor_008C68B0(&exc, &g_badAllocObj); // 008C68B0
            exc.vptr = &g_exceptionVtable;  // 0x009446C4
            throw_exception_thunk(&exc, &g_throwInfo); // 008C6E44 (0x00A32608)
        }
        self->array = static_cast<void **>(p); // 008B3CF0
        while (self->count < n) {           // 0x008B3CF5
            self->array[self->count] = 0;
            ++self->count;
        }
    }
done:
    // 0x008B3D07: register the new facet, delete any previous one.
    facet_addref_00429BC0(facet);           // 00429BC0
    void *old = self->array[index];         // 008B3D14
    if (old != 0) {
        void *r = facet_release_0042A080(old); // 0042A080
        if (r != 0) {
            void *vt = *static_cast<void **>(r);
            reinterpret_cast<void (*)(void *, int)>(vt)(r, 1); // [edx](1)
        }
    }
    self->array[index] = facet;             // 008B3D38
    facet_table_lookup_008B2F99(tableGuard);     // 008B2F99
    security_failure_stub();                // 008C6EFB
}
// @lift 008B420E
// @this esi
// @class facet_vector
// @branches 6
// @indirect 0
// Facet-vector copy/assign twin of 008B3C4F: when the source is the global
// locale singleton it goes through the locale helper, otherwise it allocates
// an array of self's count, copies the source facets (addref'ing each) and
// throws bad_alloc on a failed allocation after the one-time construction of
// a second static exception object at 0x00AAA788.
void facet_vector_copy_008B420E(facet_vector *self, facet_vector *src)
{
    seh_prolog_var();                      // 008C6E5C (handler 0x008F1DAF)
    if (src == g_localeSingleton_AAA5A4) {  // 008B421D
        char loc[0x10];                    // [ebp-0x40]
        locale_tmp_ctor(loc, nullptr);      // 00429990 (0x009F42A8)
        locale_getfacet_008B3FA0(loc, 0x3F, self, 0); // 008B3FA0
        locale_tmp_dtor(loc);              // 00429A60
        goto done;
    }
    {
        std::uint32_t tableGuard[4];        // [ebp-0x10]
        facet_table_set_008B2F71(tableGuard, 0); // 008B2F71
        const std::uint32_t n = self->count; // 008B4267
        if (n != 0) {
            void **p = static_cast<void **>(thunk_malloc_crt_008C6F72(n * 4)); // 008C6F72
            self->array = p;               // 008B4282
            if (p == 0) {                  // 008B4287
                if ((g_badAllocInit2 & 1) == 0) { // 008B4293
                    g_badAllocInit2 |= 1;
                    exception_ctor_thunk_008C6F9C(&g_badAllocObj2, &src, 1); // 008C6F9C
                    g_badAllocObj2.vptr = &g_exceptionVtable; // 0x009446C4
                    atexit_008C6AED(nullptr); // 008C6AED (0x00942F35)
                }
                eh_exception_object exc;   // [ebp-0x1C]
                exception_ctor_008C68B0(&exc, &g_badAllocObj2); // 008C68B0
                exc.vptr = &g_exceptionVtable; // 0x009446C4
                throw_exception_thunk(&exc, &g_throwInfo); // 008C6E44 (0x00A32608)
            }
            for (std::uint32_t i = n; i != 0; --i) { // 0x008B42E4
                void *f = static_cast<void **>(src->array)[i - 1];
                self->array[i - 1] = f;
                if (f != 0)
                    facet_addref_00429BC0(f); // 00429BC0
            }
        }
        facet_table_lookup_008B2F99(tableGuard); // 008B2F99
    }
done:
    security_failure_stub();               // 008C6EFB
}
// @lift 005E44D0
// @this -
// @branches 3
// @indirect 1
// Structure-first: Constructor of a large object (this at [ebp+8], ret 4): zero-inits +0x04..+0x34, the wide-string triple +0x324/+0x334/+0x338 (cap 7), subobjects +0x3A0..+0x3C4 and byte +0x3CC; 0xC-byte and 4-byte allocations, the 4-byte one only when 0x00EC2B58 is null.
void object_ctor_005E44D0(void *self)
{
    // calls: vfx_state_init_005E4150(0x005E4150); clVfxState_reset_transform(0x004C0870); operator_new(0x00830CA0); worker_init_005E7290(0x005E7290); throw_exception_thunk(0x008C6E44).
    // globals: g_securityCookie; g_exceptionInit; g_throwInfo; g_exceptionVtable.
    // fields on eax: +0x4.
    // fields on edi: +0x4 +0x8 +0xc +0x10 +0x14 +0x18 +0x1c +0x20 +0x24 +0x28 +0x2c +0x30 +0x34 +0x324 +0x334 +0x338 +0x3a0 +0x3a4 +0x3a8 +0x3b0 +0x3b4 +0x3b8 +0x3c0 +0x3c4 +0x3cc.
    (void)self;
}
// @lift 005E4620
// @this -
// @branches 5
// @indirect 5
// Structure-first: Destructor twin of 005E44D0 (ret 4): releases the subobjects through g_opDelete, decrements g_liveBlockCount, clears 0x00EC2B58, destroys the +0x324 string and the +0x3A0/+0x3B0 buffers.
void object_dtor_005E4620(void *self)
{
    // calls: object_delete_005E7D70(0x005E7D70); calls_only_clVfx__dtor_005E49C0(0x005E49C0); vfx_particle_buffer_free(0x005E4A60); subobject_dtor_0042FAB0(0x0042FAB0).
    // globals: g_securityCookie; g_opDelete; g_liveBlockCount.
    // fields on esi: +0x324 +0x334 +0x338 +0x3a0 +0x3a4 +0x3a8 +0x3b0 +0x3b4 +0x3b8.
    (void)self;
}
// @lift 005E4C80
// @this -
// @branches 14
// @indirect 7
// Structure-first: Release path over the same object family (ret 4): frees the +0x3A0..+0x3B4 buffers, runs two stream-read workers twice and checks the guest cookie.
void object_dtor_005E4C80(void *self)
{
    // calls: single_call_005E37C0_005E3860(0x005E3860); vfx_asset_map_helper_005E7690(0x005E7690); get_field_0x10_005E6E60(0x005E6E60); worker_stream_read_block(0x005E2420); calls_only_worker_stream_read_block_005E1FD0(0x005E1FD0); security_check_cookie(0x008C68A1).
    // globals: g_securityCookie; g_liveBlockCount; g_opDelete.
    // fields on ebx: +0x3a0 +0x3a4 +0x3b0 +0x3b4.
    // fields on edi: +0x4.
    (void)self;
}
// @lift 005E6B70
// @this -
// @branches 4
// @indirect 4
// Structure-first: Exception-raising constructor stub: four allocations, each null result throws the g_exceptionVtable/g_throwInfo object.
void object_ctor_005E6B70(void *self)
{
    // calls: operator_new(0x00830CA0); throw_exception_thunk(0x008C6E44).
    // globals: g_securityCookie; g_exceptionInit; g_throwInfo; g_exceptionVtable.
    // fields on eax: +0x4.
    // fields on esi: +0x4 +0xc +0x10.
    (void)self;
}
// @lift 00722BB0
// @this -
// @branches 31
// @indirect 7
// Structure-first: Constructor with a mode selector (no stack args): allocates, selects through menu_selector_for_mode_00722A90, may throw.
void object_ctor_00722BB0(void *self)
{
    // calls: operator_new(0x00830CA0); menu_selector_for_mode_00722A90(0x00722A90); throw_exception_thunk(0x008C6E44).
    // globals: g_securityCookie; g_opDelete; g_liveBlockCount; g_exceptionInit; g_throwInfo; g_exceptionVtable.
    // fields on ecx: +0x6 +0x8.
    // fields on edi: +0x4 +0x6 +0x8.
    // fields on esi: +0x55 +0x58 +0x188 +0x18c.
    (void)self;
}
// @lift 00722EB0
// @this -
// @branches 17
// @indirect 7
// Structure-first: Constructor (this at [ebp+8]) of a sequence-related object: allocates, destroys the character-select object, initialises a length_error object, constructs a child at 00723A90.
void object_ctor_00722EB0(void *self)
{
    // calls: operator_new(0x00830CA0); clSequenceCharacterSelect__destroy(0x007BF870); worker_init_007241B0(0x007241B0); length_error_vtable_init_008B2BC6(0x008B2BC6); object_ctor_00723A90(0x00723A90); throw_exception_thunk(0x008C6E44).
    // globals: g_securityCookie; g_opDelete; g_liveBlockCount; g_exceptionInit; g_throwInfo; g_exceptionVtable.
    // fields on eax: +0x4 +0x8 +0x188.
    // fields on edi: +0x4.
    // fields on esi: +0x4 +0x55 +0x61 +0x188 +0x18c.
    (void)self;
}
// @lift 00723A90
// @this -
// @branches 19
// @indirect 3
// Structure-first: Constructor (no stack args): builds an array (__ArrayConstruct/__ArrayUnwind), three calls to 0x00723E90, a list range transfer, a length_error object.
void object_ctor_00723A90(void *self)
{
    // calls: operator_new(0x00830CA0); __ArrayConstruct(0x008C6920); worker_00723E90(0x00723E90); std_list_transfer_range_00723F00(0x00723F00); __ArrayUnwind(0x008C69E3); security_check_cookie(0x008C68A1); length_error_vtable_init_008B2BC6(0x008B2BC6); throw_exception_thunk(0x008C6E44).
    // globals: g_securityCookie; g_opDelete; g_liveBlockCount; g_exceptionInit; g_throwInfo; g_exceptionVtable.
    // fields on eax: +0x4.
    // fields on ecx: +0x4.
    // fields on edi: +0x4.
    // fields on edx: +0x4.
    // fields on esi: +0x4.
    (void)self;
}
// @lift 007C3BA0
// @this -
// @branches 3
// @indirect 1
// Structure-first: Constructor (this at [ebp+8]) of an asset object: three allocations, a memset, the asset binary helper and two container helpers.
void object_ctor_007C3BA0(void *self)
{
    // calls: operator_new(0x00830CA0); memset_008C6F7E(0x008C6F7E); sub_004B9C80(0x004B9C80); msg_data_txtmessage_004B84E0(0x004B84E0); asset_bin_007C3D90(0x007C3D90); throw_exception_thunk(0x008C6E44).
    // globals: g_securityCookie; g_exceptionInit; g_throwInfo; g_exceptionVtable.
    // fields on eax: +0x4.
    // fields on esi: +0x8 +0xc +0x14 +0x18 +0x1c +0x24 +0x28 +0x2c +0x30 +0x34 +0x3c +0x70 +0x74 +0x78 +0x7c +0x80 +0x88 +0x8c +0x90.
    (void)self;
}
// @lift 00832E80
// @this -
// @branches 2
// @indirect 0
// Structure-first: Float-table initializer (x87-heavy, no calls): loads 1.0, 0.0, [0x00992668], [0x0098BCBC] and stores a 0x90-byte record of floats eight times.
void float_table_init_00832E80(void *self)
{
    // calls: none.
    // fields on eax: -0x10 -0xc.
    (void)self;
}
// @lift 00847FC0
// @this -
// @branches 3
// @indirect 3
// Structure-first: Constructor (this at [ebp+8]): three allocations with throw sites; fields +0x04..+0x18 and +0x8C/+0x90.
void object_ctor_00847FC0(void *self)
{
    // calls: operator_new(0x00830CA0); throw_exception_thunk(0x008C6E44).
    // globals: g_securityCookie; g_exceptionInit; g_throwInfo; g_exceptionVtable.
    // fields on eax: +0x4.
    // fields on edi: +0x4 +0x8 +0xc +0x10.
    // fields on esi: +0x4 +0x8 +0xc +0x10 +0x14 +0x18 +0x8c +0x90.
    (void)self;
}
// @lift 008554C0
// @this -
// @branches 2
// @indirect 2
// Structure-first: Constructor (this at [ebp+8]): two allocations with throw sites; fields +0x04..+0x51, bytes +0xD0/+0xD1.
void object_ctor_008554C0(void *self)
{
    // calls: operator_new(0x00830CA0); throw_exception_thunk(0x008C6E44).
    // globals: g_securityCookie; g_exceptionInit; g_throwInfo; g_exceptionVtable.
    // fields on eax: +0x4 +0x8 +0xd0.
    // fields on ecx: +0xd1.
    // fields on edi: +0x4 +0x8 +0xc +0x10.
    // fields on esi: +0x8 +0x10 +0x14 +0x1c +0x20 +0x28 +0x44 +0x48 +0x51.
    (void)self;
}
// @lift 00868200
// @this -
// @branches 27
// @indirect 0
// Structure-first: Three-argument element copy/assignment with overlap handling; only stl_runtime_00429D30 is called (three times).
void object_copy_00868200(void *self)
{
    // calls: stl_runtime_00429D30(0x00429D30).
    // fields on eax: +0x4 +0x8 +0x10 +0x14 +0x1c +0x31.
    // fields on ecx: +0x4 +0x10 +0x14 +0x31.
    // fields on edi: +0x10 +0x14 +0x31.
    // fields on edx: +0x4 +0x10 +0x31.
    (void)self;
}
// @lift 00868630
// @this -
// @branches 12
// @indirect 1
// Structure-first: Three-argument element assignment (ret 0xC): runtime helper, two container helpers, a shared-ptr/string destructor.
void object_assign_00868630(void *self)
{
    // calls: stl_runtime_00429D30(0x00429D30); sub_00868770(0x00868770); sub_008688E0(0x008688E0); stl_runtime_00461020(0x00461020); shared_ptr_and_string_dtor_00772970(0x00772970).
    // globals: g_liveBlockCount; g_opDelete.
    // fields on eax: +0x4 +0x14.
    // fields on ebx: +0x1c +0x20.
    // fields on ecx: +0x4.
    // fields on edx: +0xc.
    // fields on esi: +0x8 +0x1c +0x31.
    (void)self;
}
// @lift 00897100
// @this -
// @branches 27
// @indirect 2
// Structure-first: Constructor (this at [ebp+8]) of a playdata/JSON object: two allocations, JSON build/free helpers, a bookkeeping record and a string assign.
void object_ctor_00897100(void *self)
{
    // calls: operator_new(0x00830CA0); playdata_helper_00893FD0(0x00893FD0); locale_helper_008987D0(0x008987D0); locale_helper_00887070(0x00887070); clPlayData_Bookkeep__record(0x00893320); playdata_helper_00893280(0x00893280); playdata_helper_00896360(0x00896360); playdata_json_build(0x008938B0); msg_deque_t_too_long_004B6080(0x004B6080); playdata_helper_00895EF0(0x00895EF0); throw_exception_thunk(0x008C6E44); get_field_0x28_00897FB0(0x00897FB0); std_string_assign(0x00404BA0); json_error_record_free(0x00897F00); security_check_cookie(0x008C68A1).
    // globals: g_securityCookie; g_exceptionInit; g_throwInfo; g_exceptionVtable; g_liveBlockCount; g_opDelete.
    // fields on eax: +0x8.
    // fields on ebx: +0x4 +0x8 +0xc +0x10 +0x50 +0x54.
    // fields on edx: +0x4 +0x8.
    // fields on esi: +0x4 +0x8.
    (void)self;
}
// @lift 00898050
// @this -
// @branches 7
// @indirect 1
// Structure-first: Insert path with two stack args: locale helpers, a range copy, allocation and throw path; fields +0x04..+0x10.
void object_ctor_00898050(void *self)
{
    // calls: locale_helper_008987D0(0x008987D0); stl_helper_00898280(0x00898280); stl_range_copy_008982D0(0x008982D0); std_locale_helper_00898750(0x00898750); std_locale_helper_008982F0(0x008982F0); deque_too_long_00898600(0x00898600); operator_new(0x00830CA0); stl_helper_00898A60(0x00898A60); throw_exception_thunk(0x008C6E44).
    // globals: g_securityCookie; g_exceptionInit; g_throwInfo; g_exceptionVtable.
    // fields on ebx: +0x4 +0x8 +0xc +0x10.
    (void)self;
}
// @lift 00898600
// @this -
// @branches 9
// @indirect 5
// Structure-first: Deque growth path (this at [ebp+8]): length_error object init and a runtime helper; g_opDelete/g_liveBlockCount.
void deque_too_long_00898600(void *self)
{
    // calls: length_error_vtable_init_008B2BC6(0x008B2BC6); stl_helper_00856F60(0x00856F60).
    // globals: g_liveBlockCount; g_opDelete.
    // fields on ebx: +0x4 +0x8 +0xc.
    (void)self;
}
    }
}
// ---------------------------------------------------------------------------
// bad_alloc.cpp - reconstructions from the B04-std lifts (MK_AGP3_FINAL.exe
// v1.18.16).  VAs in comments are guest virtual addresses.
//
// The group is the SEH/exception scaffolding of the guest's C++ runtime plus a
// few data-structure helpers.  Entries are structure-first: the exact call
// set, field map and exception shape come from the lift; the full
// instruction-by-instruction behaviour is not reconstructed.
// ---------------------------------------------------------------------------
#include "mkdx/std/bad_alloc.h"
#include <cstring>
