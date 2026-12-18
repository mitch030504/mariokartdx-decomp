// ---------------------------------------------------------------------------
// std_batch5.cpp - fifth std slice of the B04-std continuation
// (MK_AGP3_FINAL.exe v1.18.16).  SEH frames are scaffolding and are not
// reproduced.
// ---------------------------------------------------------------------------
#include "std_batch5.h"
#include "std_containers.h"
#include "std_common.h"
namespace mkdx {
    namespace stdx {
// A char string value object: 16-byte _Bx, size at +0x10, capacity at +0x14.
class StringVal {
public:
    union {
        char *_Ptr;                // +0x00
        char _Buf[16];             // +0x00
    } _Bx;
    std::uint32_t _Mysize;         // +0x10
    std::uint32_t _Myres;          // +0x14
};
// The locale lock guard.
struct Lockit {
    void *prev;
};
// ---------------------------------------------------------------------------
// Fill `count` 0x18-byte elements with zeros.  The lift loads fldz once and
// stores it through four stack temporaries; every stored value is the same
// 0.0f, so the reconstruction keeps the store order with one zero value.
// @lift 00866730
// @branches 3
// @indirect 0
void fill_zero24_float(void *dst, std::uint32_t count)
{
    if (!count)
        return;
    unsigned char *p = static_cast<unsigned char *>(dst);
    for (std::uint32_t i = 0; i < count; ++i) {
        float zero = 0.0f;
        std::uint32_t zeroBits = *reinterpret_cast<std::uint32_t *>(&zero);
        *reinterpret_cast<float *>(p + 4) = zero;
        *reinterpret_cast<std::uint32_t *>(p) = 0;
        *reinterpret_cast<std::uint32_t *>(p + 8) = zeroBits;
        *reinterpret_cast<std::uint32_t *>(p + 0xC) = zeroBits;
        *reinterpret_cast<std::uint32_t *>(p + 0x10) = zeroBits;
        *reinterpret_cast<std::uint32_t *>(p + 0x14) = zeroBits;
        p += 0x18;
    }
}
// ---------------------------------------------------------------------------
// Copy a range of 0x3C-byte string records.  The destination string is at
// dst+0x20; its capacity/size words are the ones reached through ecx.
// @lift 0047C750
// @this ecx   (the destination string at dst+0x20)
// @class StringVal
// @branches 2
// @indirect 0
StringRecord3C *string_record_copy(StringRecord3C *dst, const StringRecord3C *first,
                                   const StringRecord3C *last)
{
    const unsigned char *src = reinterpret_cast<const unsigned char *>(first);
    const unsigned char *end = reinterpret_cast<const unsigned char *>(last);
    unsigned char *out = reinterpret_cast<unsigned char *>(dst);
    while (src != end) {
        const std::uint32_t *srcWords = reinterpret_cast<const std::uint32_t *>(src);
        std::uint32_t *words = reinterpret_cast<std::uint32_t *>(out);
        words[0] = srcWords[0];
        words[1] = srcWords[1];
        words[2] = srcWords[2];
        words[3] = srcWords[3];
        words[4] = srcWords[4];
        words[5] = srcWords[5];
        words[6] = srcWords[6];
        words[7] = srcWords[7];
        StringVal *str = reinterpret_cast<StringVal *>(out + 0x20);
        str->_Myres = 0xF;
        str->_Mysize = 0;
        str->_Bx._Buf[0] = 0;
        string_construct(str, src + 0x20, 0, static_cast<std::size_t>(-1));   // 0x004047D0
        src += 0x3C;
        out += 0x3C;
    }
    return reinterpret_cast<StringRecord3C *>(out);
}
// ---------------------------------------------------------------------------
// Tidy the two strings of the pair and release the sub-objects.
// @lift 00485AC0
// @this edi
// @class MsgPair
// @extra 0x18   (sub-object reached through lea)
// @branches 2
// @indirect 4
void msg_pair_tidy(MsgPair *self)
{
    if (self->_Field74 >= 0x10) {           // +0x74
        --g_liveBlockCount;                // 0x00EAF02C
        g_opDelete(reinterpret_cast<void *>(self->_Field60));   // +0x60; [0x00943480]
    }
    self->_Field74 = 0xF;                   // +0x74
    self->_Field70 = 0;                    // +0x70
    *reinterpret_cast<unsigned char *>(&self->_Field60) = 0;   // +0x60
    if (self->_Field44 >= 0x10) {           // +0x44
        --g_liveBlockCount;                // 0x00EAF02C
        g_opDelete(reinterpret_cast<void *>(self->_Field30));   // +0x30; [0x00943480]
    }
    self->_Field44 = 0xF;                   // +0x44
    self->_Field40 = 0;                    // +0x40
    *reinterpret_cast<unsigned char *>(&self->_Field30) = 0;   // +0x30
    helper_485C10(&self->_Field18);         // +0x18; 0x00485C10
    void *sub = self->_Field18;             // +0x18
    --g_liveBlockCount;                    // 0x00EAF02C
    g_opDelete(sub);                       // [0x00943480]
    self->_Field18 = 0;                    // +0x18
    helper_4B5F60(self);                   // 0x004B5F60
    void *head = reinterpret_cast<void *>(*reinterpret_cast<std::uint32_t *>(self));
    --g_liveBlockCount;                    // 0x00EAF02C
    g_opDelete(head);                      // [0x00943480]
    *reinterpret_cast<std::uint32_t *>(self) = 0;
}
// ---------------------------------------------------------------------------
// String construction with a global owner: build the temporary string from the
// source argument, run the sub-object helper, then tidy the source string.
// @lift 005F9BE0
// @branches 1
// @indirect 1
void msg_construct_from(StringVal *source)
{
    void *global = g_msgGlobal;             // 0x00EC2A08
    void *object = *reinterpret_cast<void **>(static_cast<char *>(global) + 0x190);
    StringVal temp;
    temp._Myres = 0xF;
    temp._Mysize = 0;
    temp._Bx._Buf[0] = 0;
    string_construct(&temp, source, 0, static_cast<std::size_t>(-1));   // 0x004047D0
    helper_5FE020(static_cast<char *>(object) + 0x38);                  // 0x005FE020
    if (source->_Myres >= 0x10) {           // +0x14
        --g_liveBlockCount;                // 0x00EAF02C
        g_opDelete(source->_Bx._Ptr);       // [0x00943480]
    }
}
// ---------------------------------------------------------------------------
// Replace the vector range: release the old tail range, destroy each
// 0x144-byte element through its vtable slot 0, then store the new end and the
// saved first pointer.
// @lift 00414480
// @this esi   (the vector; [ebp+8])
// @class Vector3
// @branches 3
// @indirect 1
void vector_assign_144(Vector3 *self, void *out, void *first, void *last)
{
    unsigned char *src = static_cast<unsigned char *>(first);
    unsigned char *end = static_cast<unsigned char *>(last);
    unsigned char *saved = src;
    if (src != end) {
        unsigned char *oldEnd = static_cast<unsigned char *>(self->_End);   // +0x04
        unsigned char *newEnd = static_cast<unsigned char *>(vector_release_range(self, oldEnd));   // 0x00415010
        unsigned char *element = newEnd;
        if (newEnd != oldEnd) {
            do {
                void *object = *reinterpret_cast<void **>(element);
                void (*destroy)(void *, int) = *reinterpret_cast<void (**)(void *, int)>(object);
                destroy(object, 0);
                element += 0x144;
            } while (element != oldEnd);
        }
        self->_End = reinterpret_cast<char *>(newEnd);   // +0x04
    }
    *static_cast<void **>(out) = saved;
}
// ---------------------------------------------------------------------------
// Lazy locale implementation creation under the locale lock.
// @lift 008B31C5
// @this esi   (the created locale implementation)
// @class Locimp
// @extra 0x18   (sub-object reached through lea)
// @branches 3
// @indirect 0
void *locale_init()
{
    seh_prolog(4, &g_sehScopeTable_8F1CF8);   // 0x008C6E5C (frame scaffolding)
    void *impl = g_localeImpl;               // 0x00AAA5A0
    if (!impl) {
        Lockit lock;
        lockit(&lock, 0);                    // 0x008B2F71
        impl = g_localeImpl;                 // 0x00AAA5A0
        if (!impl) {
            void *object = operator_new(0x20);              // 0x00830CA0
            if (object)
                object = locimp_alloc_init(object, 0);       // 0x00772AC0
            impl = object;
            set_global_locale(impl);                        // 0x008B3085
            Locimp *loc = static_cast<Locimp *>(impl);
            loc->_Field10 = 0x3F;                            // +0x10
            uses_crt(&loc->_Field18, g_localeCrtArg);        // +0x18; 0x0074F790
            g_localeImplB = impl;                           // 0x00AAA5A4
            facet_incref(impl);                             // 0x00429BC0
            g_localeImplC = g_localeImplB;                  // 0x00AAA5BC
        }
        unlockit(&lock);                     // 0x008B2F99
    }
    security_check_cookie();                 // 0x008C6EFB
    return impl;
}
// ---------------------------------------------------------------------------
// Insert one element of 0x244 bytes at pos: reserve when full, construct the
// element and copy its extra fields to the new end.
// @lift 00414310
// @this edi
// @class Vector3
// @extra 0x0   (begin pointer at offset 0 has no displacement in the lift)
// @branches 5
// @indirect 0
void vector_insert_244(Vector3 *self, unsigned char *pos)
{
    unsigned char *end = static_cast<unsigned char *>(self->_End);       // +0x04
    unsigned char *begin = static_cast<unsigned char *>(self->_Begin);   // +0x00
    unsigned char *element = pos;
    if (pos < end && begin <= pos) {
        std::size_t index = static_cast<std::size_t>(pos - begin) / 0x244;
        if (end == static_cast<unsigned char *>(self->_Cap))             // +0x08
            vector_reserve_244(self);                                   // 0x00414630
        element = begin + index * 0x244;
    } else {
        if (end == static_cast<unsigned char *>(self->_Cap))             // +0x08
            vector_reserve_244(self);                                   // 0x00414630
    }
    unsigned char *target = static_cast<unsigned char *>(self->_End);   // +0x04
    if (target) {
        element_copy_410580(target, element);                           // 0x00410580
        *reinterpret_cast<std::uint32_t *>(target + 0x90) =
            *reinterpret_cast<std::uint32_t *>(element + 0x90);
        element_sub_413270(target + 0x94, element + 0x94);              // 0x00413270
        *reinterpret_cast<std::uint32_t *>(target + 0x23C) =
            *reinterpret_cast<std::uint32_t *>(element + 0x23C);
        *reinterpret_cast<unsigned char *>(target + 0x240) =
            *reinterpret_cast<unsigned char *>(element + 0x240);
    }
    self->_End = reinterpret_cast<char *>(self->_End) + 0x244;          // +0x04
}
// ---------------------------------------------------------------------------
// List range insert with the size guard.
// @lift 005E83F0
// @this edi   (the list; [ebp+8])
// @class ListHead
// @branches 1
// @indirect 0
void list_insert_range(ListHead *self, void *where, void *first, void *last)
{
    unsigned char *element = static_cast<unsigned char *>(first);
    while (element != last) {
        ListNode *node = list_node_create(static_cast<ListNode *>(where),
                                      *reinterpret_cast<ListNode **>(static_cast<char *>(where) + 4),
                                      element + 8);                    // 0x0084D1B0
        std::uint32_t size = self->_Mysize;                            // +0x04
        if (0x3FFFFFFEu - size < 1)
            throw_length_error(reinterpret_cast<const char *>(0x0099C778));   // 0x008B2BC6
        self->_Mysize = size + 1;                                      // +0x04
        *reinterpret_cast<void **>(static_cast<char *>(where) + 4) = node;
        *reinterpret_cast<void **>(*reinterpret_cast<void **>(reinterpret_cast<char *>(node) + 4)) = node;
        element = *reinterpret_cast<unsigned char **>(element);
    }
    list_insert_finally(where);           // 0x005E84A1 (SEH __finally, tail call)
}
// ---------------------------------------------------------------------------
// Map destructor: destroy every value, then every node, then the sentinel.
// @lift 0068DDF0
// @this edi
// @class TreeVal
// @extra 0x0   (sentinel at offset 0 has no displacement in the lift)
// @branches 6
// @indirect 3
void map_dtor(TreeVal *self)
{
    if (self->_Mysize) {                          // +0x04
        MapNodeV *head = static_cast<MapNodeV *>(self->_Myhead);   // +0x00
        MapNodeV *node = static_cast<MapNodeV *>(head->_Next);
        if (node != head) {
            do {
                void *value = node->_Value;        // +0x08
                if (value) {
                    value_dtor(value);            // 0x0068D960
                    --g_liveBlockCount;           // 0x00EAF02C
                    g_opDelete(value);            // [0x00943480]
                    node->_Value = 0;             // +0x08
                }
                node = static_cast<MapNodeV *>(node->_Next);
            } while (node != static_cast<MapNodeV *>(self->_Myhead));
        }
    }
    MapNodeV *head = static_cast<MapNodeV *>(self->_Myhead);   // +0x00
    MapNodeV *first = static_cast<MapNodeV *>(head->_Next);
    head->_Next = head;
    head->_Unk4 = head;
    self->_Mysize = 0;                            // +0x04
    while (first != head) {
        MapNodeV *next = static_cast<MapNodeV *>(first->_Next);
        --g_liveBlockCount;                       // 0x00EAF02C
        g_opDelete(first);                        // [0x00943480]
        first = next;
    }
    --g_liveBlockCount;                           // 0x00EAF02C
    g_opDelete(self->_Myhead);                    // [0x00943480]
}
    }
}
