// ---------------------------------------------------------------------------
// stl_batch6.cpp - stl slice of the cont-msg9 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include "mkdx/std/stl_batch6.h"
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// One-element copy construct with an MSVC EH frame.  Per iteration:
//  - the temporary string at [ebp-0x34] is initialised (capacity 0xF, size 0,
//    first byte 0);
//  - when the destination is non-null: the three source words at
//    [ebp-0x40/-0x3C/-0x38] are copied, the destination string at dest+0xC is
//    initialised the same way and assigned from the temporary with
//    (source, 0, -1), and [ebp-0x18] is copied to dest+0x28;
//  - the temporary string is released when its capacity is >= 0x10
//    (--0x00EAF02C, free through 0x00943480);
//  - the count is decremented and the destination advances by 0x2C.
// The SEH prolog/registration (handler 0x008FA879), the cookie and the
// frame-state words are scaffolding and are not reproduced.  The count starts
// at 1, so exactly one element is constructed.
// NOTE: the source words _Word0/_Word4/_Word8/_Word18 of the stack block are
// read but never written in this body; the reconstruction keeps them
// uninitialised rather than inventing values.
// @lift 00898A60
// @this esi   (moved from ecx by the prologue)
// @class DequeElem
// @extra 0x0   (no-displacement store at [esi])
// @branches 2
// @indirect 1
void deque_copy_construct_898A60(DequeElem *dest)
{
    DequeElem *element = dest;                                // esi
    for (int count = 1; count > 0; --count) {                  // edi
        CopySource source;                                    // [ebp-0x40]
        source._Str._Capacity = 0xF;                           // [ebp-0x20]
        source._Str._Size = 0;                                 // [ebp-0x24]
        source._Str._Buf[0] = 0;                               // [ebp-0x34]
        if (element != nullptr) {                              // cmp esi, 0
            element->_Word0 = source._Word0;                   // [ebp-0x40]
            element->_Word4 = source._Word4;                   // [ebp-0x3C]
            element->_Word8 = source._Word8;                   // [ebp-0x38]
            MsvcString16 *str = reinterpret_cast<MsvcString16 *>(
                reinterpret_cast<char *>(element) + 0xC);     // ecx = esi+0xC
            str->_Buf[0] = 0;                                 // [ecx]
            str->_Size = 0;                                   // [ecx+0x10]
            str->_Capacity = 0xF;                             // [ecx+0x14]
            string_assign_from(str, &source._Str, 0,
                               0xFFFFFFFFu);                  // 0x004047D0
            element->_Word28 = source._Word18;                 // [ebp-0x18]
        }
        if (source._Str._Capacity >= 0x10) {                   // jb skips
            --g_liveBlockCount;                               // 0x00EAF02C
            g_opDelete(source._Str._Buf);                     // 0x00943480
        }
        element = reinterpret_cast<DequeElem *>(
            reinterpret_cast<char *>(element) + 0x2C);        // esi += 0x2C
    }
    deque_copy_end();                                         // 0x00898B35
}
// ---------------------------------------------------------------------------
// Reserve/grow for a vector of 0x10-byte elements.
//  - count > 0xFFFFFFF throws the length error at 0x99C72C.
//  - capacity = signed (endOfStorage - begin) >> 4; nothing to do when
//    capacity >= count (unsigned).
//  - allocate count elements (0x6A06E0 takes the count in ecx and allocates
//    count*0x10), move [begin,end) into it (0x835480: dest in eax and on the
//    stack, source/end in ecx/esi), then destroy the moved-from tail
//    (0x866AB0: first in eax, last on the stack) and free the old buffer
//    (--0x00EAF02C, release through 0x00943480).
//  - new end-of-storage = buffer + (count << 4); new end = buffer +
//    ((old end - old begin) & ~0xF); new begin = buffer.
// The SEH frame (handler 0x008F6670), cookie and state word [ebp-4] are
// scaffolding and are not reproduced; the second argument slot [ebp+8] is
// reused by the compiler for the new buffer.
// @lift 00866270
// @this edi   (moved from ecx by the prologue)
// @class Vector16
// @extra 0x0   (no-displacement loads/stores at [edi])
// @branches 3
// @indirect 1
void vector16_reserve_866270(Vector16 *self, std::uint32_t count)
{
    if (count > 0xFFFFFFFu)
        throw_length_error(g_vectorLengthErrorText);          // 0x008B2BC6
    std::uint32_t capacity = static_cast<std::uint32_t>(
        static_cast<std::int32_t>(
            reinterpret_cast<std::uintptr_t>(self->_EndOfStorage8) -
            reinterpret_cast<std::uintptr_t>(self->_Begin0)) >> 4);
    if (capacity >= count)
        return;
    char *newbuf = static_cast<char *>(allocate_16(count));    // 0x006A06E0, ecx = count
    void *movedEnd = move_range_10(newbuf, self->_Begin0,
                                   self->_End4);              // 0x00835480
    std::uint32_t bytes = static_cast<std::uint32_t>(
        reinterpret_cast<std::uintptr_t>(self->_End4) -
        reinterpret_cast<std::uintptr_t>(self->_Begin0));
    if (self->_Begin0 != nullptr) {
        destroy_range(movedEnd, self->_End4, nullptr);         // 0x00866AB0
        --g_liveBlockCount;                                    // 0x00EAF02C
        g_opDelete(self->_Begin0);                             // 0x00943480
    }
    self->_EndOfStorage8 = newbuf + (count << 4);              // +0x08
    self->_End4 = newbuf + (bytes & 0xFFFFFFF0u);               // +0x04
    self->_Begin0 = newbuf;                                    // +0x00
}
// ---------------------------------------------------------------------------
// Reserve/grow for a vector of 0x18-byte elements (same shape as 00866270).
//  - count > 0xAAAAAAA throws the length error at 0x99C72C.
//  - capacity = (endOfStorage - begin) / 0x18 (the lift uses the signed
//    0x2AAAAAAB multiply with a sign correction; the span is always a
//    multiple of 0x18).
//  - allocate count elements (0x8665C0), copy [begin,end) into the new buffer
//    (0x866B40: dest in eax, first in [esp+4], last in edx; the caller also
//    pushes the element count, which the callee body does not read), walk the
//    old range by 0x18 (empty destructor loop), free the old buffer, rewrite
//    begin/end/capacity.
// SEH frame (handler 0x008F6690), cookie and state word are scaffolding.
// @lift 00866160
// @this esi   (moved from ecx by the prologue)
// @class Vector24
// @extra 0x0   (no-displacement loads/stores at [esi])
// @branches 5
// @indirect 1
void vector24_reserve_866160(Vector24 *self, std::uint32_t count)
{
    if (count > 0xAAAAAAAu)
        throw_length_error(g_vectorLengthErrorText);          // 0x008B2BC6
    std::int32_t span = static_cast<std::int32_t>(
        reinterpret_cast<std::uintptr_t>(self->_EndOfStorage8) -
        reinterpret_cast<std::uintptr_t>(self->_Begin0));
    std::int32_t capacity = span / 0x18;                        // magic 0x2AAAAAAB
    if (static_cast<std::uint32_t>(capacity) >= count)
        return;
    char *newbuf = static_cast<char *>(allocate_24(count));     // 0x008665C0
    void *oldBegin = self->_Begin0;
    void *oldEnd = self->_End4;
    copy_range_18(newbuf, oldBegin, oldEnd);                   // 0x00866B40
    std::int32_t oldCount = static_cast<std::int32_t>(
        reinterpret_cast<std::uintptr_t>(self->_End4) -
        reinterpret_cast<std::uintptr_t>(self->_Begin0)) / 0x18;
    char *p = static_cast<char *>(self->_Begin0);
    if (p != nullptr) {
        for (char *end = static_cast<char *>(self->_End4); p != end; p += 0x18)
            ;                                                  // empty dtor loop
        --g_liveBlockCount;                                    // 0x00EAF02C
        g_opDelete(self->_Begin0);                             // 0x00943480
    }
    self->_EndOfStorage8 = newbuf + count * 0x18;              // +0x08
    self->_End4 = newbuf + oldCount * 0x18;                     // +0x04
    self->_Begin0 = newbuf;                                    // +0x00
}
// ---------------------------------------------------------------------------
// Reserve/grow for a vector of 0x3C-byte elements (same shape again).
//  - count > 0x4444444 throws the length error at 0x99C72C.
//  - capacity = (endOfStorage - begin) / 0x3C (0x88888889 magic, sar 5,
//    sign correction).
//  - allocate count elements (0x866620), copy [begin,end) (0x866B90: dest in
//    eax, first in [esp+4], last in edx; the element count is pushed too and
//    not read by the callee body), free the old buffer, rewrite the pointers
//    with count*0x3C = ((count << 4) - count) * 4.
// SEH frame (handler 0x008F35F0), cookie and state word are scaffolding.
// @lift 00866350
// @this esi   (moved from ecx by the prologue)
// @class Vector3C
// @extra 0x0   (no-displacement loads/stores at [esi])
// @branches 3
// @indirect 1
void vector3C_reserve_866350(Vector3C *self, std::uint32_t count)
{
    if (count > 0x4444444u)
        throw_length_error(g_vectorLengthErrorText);          // 0x008B2BC6
    std::int32_t span = static_cast<std::int32_t>(
        reinterpret_cast<std::uintptr_t>(self->_EndOfStorage8) -
        reinterpret_cast<std::uintptr_t>(self->_Begin0));
    std::int32_t capacity = span / 0x3C;                        // magic 0x88888889
    if (static_cast<std::uint32_t>(capacity) >= count)
        return;
    char *newbuf = static_cast<char *>(allocate_3C(count));     // 0x00866620
    void *oldBegin = self->_Begin0;
    void *oldEnd = self->_End4;
    copy_range_3C(newbuf, oldBegin, oldEnd);                   // 0x00866B90
    std::int32_t oldCount = static_cast<std::int32_t>(
        reinterpret_cast<std::uintptr_t>(self->_End4) -
        reinterpret_cast<std::uintptr_t>(self->_Begin0)) / 0x3C;
    if (self->_Begin0 != nullptr) {
        --g_liveBlockCount;                                    // 0x00EAF02C
        g_opDelete(self->_Begin0);                             // 0x00943480
    }
    self->_EndOfStorage8 = newbuf
        + ((count << 4) - count) * 4;                           // +0x08
    self->_End4 = newbuf
        + ((static_cast<std::uint32_t>(oldCount) << 4)
           - static_cast<std::uint32_t>(oldCount)) * 4;         // +0x04
    self->_Begin0 = newbuf;                                    // +0x00
}
    }
}
