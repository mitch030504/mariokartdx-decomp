#include "basic_streambuf.h"
namespace mkdx {
    namespace stdx {
// Returns a zero 64-bit value in EAX:EDX.
// @lift 00429E20
// @branches 0
// @indirect 0
std::int64_t basic_streambuf_zero_pair()
{
    return 0;
}
// Available get-area characters: the remaining count when the read pointer
// field is non-null, otherwise zero (the cdq sign-extends the count).
// @lift 00429E30
// @this ecx
// @class basic_streambuf
// @branches 1
// @indirect 0
std::int64_t basic_streambuf_available(basic_streambuf *self)
{
    if (*static_cast<void **>(self->getCurPtr) != nullptr)      // +0x20 -> +0x18
        return *static_cast<std::int32_t *>(self->getCountPtr); // +0x30 -> +0x28
    return 0;
}
// @lift 00429E50
// @branches 0
// @indirect 0
int basic_streambuf_neg_one()
{
    return -1;
}
// Calls vtable slot 6; on success consumes one character: decrements the
// remaining count and advances the read pointer.
// @lift 00429E60
// @this esi   (esi = ecx at entry)
// @class basic_streambuf
// @branches 1
// @indirect 1
// @extra 0x00 (vptr read through eax = [esi])
int basic_streambuf_slot6_get(basic_streambuf *self)
{
    int ch = reinterpret_cast<int (*)(basic_streambuf *)>(self->vptr[6])(self);
    if (ch == -1)
        return -1;
    --*static_cast<std::int32_t *>(self->getCountPtr);         // +0x30 -> +0x28
    char *p = *static_cast<char **>(self->getCurPtr);            // +0x20 -> +0x18
    *static_cast<char **>(self->getCurPtr) = p + 1;
    return static_cast<unsigned char>(*p);
}
// std::basic_streambuf<char>::xsgetn(char *dst, streamsize count):
// copy from the get area while it has data, else refill one character through
// vtable slot 3; a -1 result ends the loop.  Returns the 64-bit total.
// @lift 00429E90
// @this ebx   (ebx = ecx at entry)
// @class basic_streambuf
// @branches 13
// @indirect 1
// @extra 0x00 (vptr read through the vtable pointer)
std::int64_t basic_streambuf_xsgetn(basic_streambuf *self, char *dst, std::int64_t count)
{
    std::int64_t got = 0;
    if (count <= 0)
        return got;
    for (;;) {
        std::int64_t avail = basic_streambuf_available(self);   // 0x00429E30
        if (avail <= 0) {
            int ch = reinterpret_cast<int (*)(basic_streambuf *)>(self->vptr[3])(self);
            if (ch == -1)
                return got;
            *dst++ = static_cast<char>(ch);
            ++got;
            --count;
        } else {
            if (count < avail)
                avail = count;
            memcpy_wide(dst, *static_cast<char **>(self->getCurPtr),
                        static_cast<std::size_t>(avail));        // 0x008C6E50
            dst += avail;
            got += avail;
            count -= avail;
            *static_cast<std::int32_t *>(self->getCountPtr) -= static_cast<std::int32_t>(avail);
            *static_cast<char **>(self->getCurPtr) += avail;
        }
        if (count <= 0)
            return got;
    }
}
// Available put-area characters (mirror of 0x00429E30 on the put fields).
// @lift 00429F70
// @this ecx
// @class basic_streambuf
// @branches 1
// @indirect 0
std::int64_t basic_streambuf_put_available(basic_streambuf *self)
{
    if (*static_cast<void **>(self->putCurPtr) != nullptr)      // +0x24 -> +0x1C
        return *static_cast<std::int32_t *>(self->putCountPtr); // +0x34 -> +0x2C
    return 0;
}
// std::basic_streambuf<char>::xsputn(const char *src, streamsize count):
// copy into the put area while it has room, else flush one character through
// vtable slot 3; a -1 result ends the loop.
// @lift 00429F90
// @this ebx   (ebx = ecx at entry)
// @class basic_streambuf
// @branches 13
// @indirect 1
// @extra 0x00 (vptr read through the vtable pointer)
std::int64_t basic_streambuf_xsputn(basic_streambuf *self, const char *src, std::int64_t count)
{
    std::int64_t put = 0;
    if (count <= 0)
        return put;
    for (;;) {
        std::int64_t space = basic_streambuf_put_available(self); // 0x00429F70
        if (space <= 0) {
            int ch = static_cast<unsigned char>(*src);
            int res = reinterpret_cast<int (*)(basic_streambuf *, int)>(self->vptr[3])(self, ch);
            if (res == -1)
                return put;
            ++src;
            ++put;
            --count;
        } else {
            if (count < space)
                space = count;
            memcpy_wide(*static_cast<char **>(self->putCurPtr), src,
                        static_cast<std::size_t>(space));         // 0x008C6E50
            src += space;
            put += space;
            count -= space;
            *static_cast<std::int32_t *>(self->putCountPtr) -= static_cast<std::int32_t>(space);
            *static_cast<char **>(self->putCurPtr) += space;
        }
        if (count <= 0)
            return put;
    }
}
// Thunk: returns this unchanged and pops three stack arguments (ret 0xC).
// @lift 0042A070
// @this ecx
// @branches 0
// @indirect 0
basic_streambuf *basic_streambuf_return_this(basic_streambuf *self, int, int, int)
{
    return self;
}
// Constructor of the streambuf family: installs the vtable, builds the locale
// at +4, allocates the 4-byte lock block referenced by +0x38, and initialises
// the field pairs.  ABI: the object is passed on the stack ([ebp+8]) and
// returned in EAX (ret 4).
// @lift 0046AF10
// @this ebx   (ebx = [ebp+8]: the object is passed on the stack)
// @class basic_streambuf
// @branches 2
// @indirect 0
// @extra 0x00,0x04 (vptr store and locale member reached through registers)
basic_streambuf *basic_streambuf_ctor(basic_streambuf *self)
{
    self->vptr = reinterpret_cast<void **>(g_vt_9B2354);                       // 0x009B2354
    locale_init(&self->localeRep);                  // 0x008B2FB0 (ecx = self+4)
    void *lock = operator_new(4);                   // 0x00830CA0
    if (lock != nullptr) {
        *static_cast<void **>(lock) = sub_8B31C5(); // 0x008B31C5
        sub_8B307F();                              // 0x008B307F
        void *tmp = nullptr;
        sub_8B2F71(&tmp, 0);                        // 0x008B2F71
        int *refcount = reinterpret_cast<int *>(static_cast<char *>(tmp) + 4);
        if (static_cast<std::uint32_t>(*refcount) < 0xFFFFFFFFu)
            ++*refcount;
        sub_8B2F99(&tmp);                          // 0x008B2F99
    }
    self->bufferOwner = lock;                       // +0x38
    basic_streambuf_init_ptrs(self);                // 0x0046B040
    return self;
}
// Initialises the three field pairs so each partner pointer points at its
// field, then clears the referenced fields.  Object in EAX.
// @lift 0046B040
// @this eax
// @class basic_streambuf
// @branches 0
// @indirect 0
// @extra 0x08,0x0C,0x18,0x1C,0x28,0x2C (member addresses taken with lea)
void basic_streambuf_init_ptrs(basic_streambuf *self)
{
    self->getCurPtr = &self->getCur;                 // +0x20 = &+0x18
    self->putCurPtr = &self->putCur;                 // +0x24 = &+0x1C
    self->field08Ptr = &self->field08;               // +0x10 = &+0x08
    self->getCountPtr = &self->getCount;             // +0x30 = &+0x28
    self->field0CPtr = &self->field0C;               // +0x14 = &+0x0C
    self->putCountPtr = &self->putCount;             // +0x34 = &+0x2C
    *static_cast<void **>(self->field0CPtr) = nullptr;
    *static_cast<void **>(self->putCurPtr) = nullptr;
    *static_cast<void **>(self->putCountPtr) = nullptr;
    *static_cast<void **>(self->field08Ptr) = nullptr;
    *static_cast<void **>(self->getCurPtr) = nullptr;
    *static_cast<void **>(self->getCountPtr) = nullptr;
}
// Deleting destructor (ret 4).
// @lift 0046BC10
// @this esi   (esi = ecx at entry)
// @class basic_streambuf
// @branches 1
// @indirect 1
void *basic_streambuf_deleting_dtor(basic_streambuf *self, unsigned int flags)
{
    basic_streambuf_dtor(self);                    // 0x0046BF00
    if (flags & 1u) {
        --g_liveBlockCount;                        // 0x00EAF02C
        g_opDelete(self);                          // [0x00943480]
    }
    return self;
}
// @lift 0046BC60
// @branches 0
// @indirect 0
int basic_streambuf_ffff()
{
    return 0xFFFF;
}
// @lift 0046BDA0
// @branches 0
// @indirect 0
int basic_streambuf_ffff_ret4(int)
{
    return 0xFFFF;
}
// Fills a five-word output structure: the two static words at
// 0x00944678/0x0094467C then three zeros.  Pops five arguments (ret 0x14).
// @lift 0046BEA0
// @branches 0
// @indirect 0
void basic_streambuf_init_words5(void *out)
{
    void **p = static_cast<void **>(out);
    p[0] = g_streamWordA;                          // 0x00944678
    p[1] = g_streamWordB;                          // 0x0094467C
    p[2] = nullptr;
    p[3] = nullptr;
    p[4] = nullptr;
}
// Same stores as 0x0046BEA0 but pops eight arguments (ret 0x20); the last
// three words are not written.
// @lift 0046BED0
// @branches 0
// @indirect 0
void basic_streambuf_init_words8(void *out)
{
    void **p = static_cast<void **>(out);
    p[0] = g_streamWordA;                          // 0x00944678
    p[1] = g_streamWordB;                          // 0x0094467C
    p[2] = nullptr;
    p[3] = nullptr;
    p[4] = nullptr;
}
// Destructor body: reinstalls the vtable, releases the +0x38 owner block
// (reference count then free through [0x00943480]) and destroys the locale
// member at +4.
// @lift 0046BF00
// @this esi   (esi = ecx at entry)
// @class basic_streambuf
// @branches 5
// @indirect 2
// @extra 0x00,0x04 (vptr store and locale member reached through registers)
void basic_streambuf_dtor(basic_streambuf *self)
{
    self->vptr = reinterpret_cast<void **>(g_vt_9B2354);                       // 0x009B2354
    void *owner = static_cast<void *>(self->bufferOwner); // +0x38
    if (owner != nullptr) {
        void *loc = *static_cast<void **>(owner);
        if (loc != nullptr) {
            void *tmp = nullptr;
            sub_8B2F71(&tmp, 0);                    // 0x008B2F71
            int *refcount = reinterpret_cast<int *>(static_cast<char *>(loc) + 4);
            if (*refcount != 0 && static_cast<std::uint32_t>(*refcount) < 0xFFFFFFFFu)
                --*refcount;
            int keep = (*refcount != 0) ? 0 : ~0;
            sub_8B2F99(&tmp);                      // 0x008B2F99
            keep &= reinterpret_cast<int>(loc);
            if (keep != 0) {
                void **vt = *reinterpret_cast<void ***>(keep);
                reinterpret_cast<void (*)(void *, int)>(vt[0])(reinterpret_cast<void *>(keep), 1);
            }
        }
        --g_liveBlockCount;                        // 0x00EAF02C
        g_opDelete(owner);                         // [0x00943480]
    }
    sub_8B2FCA(&self->localeRep);                  // 0x008B2FCA (ecx = self+4)
}
// @lift 0085D450
// @branches 0
// @indirect 0
int basic_streambuf_neg_one_ret4(int)
{
    return -1;
}
    }
}
