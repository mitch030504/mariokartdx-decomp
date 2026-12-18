#include "basic_ostream.h"
namespace mkdx {
    namespace stdx {
// Constructor of the ostream family.  ABI: this and one argument on the stack
// (ret 8); the object is returned in EAX.
// Installs the 0x009B2394 vtable in the virtual base, runs the basic_ios base
// constructor (0x00429510), stores the stream buffer and clears tie, then runs
// 0x0046AF90 and stores its result in the fill word.  A null buffer sets
// badbit and forwards to 0x0042A240.
// @lift 0046AD00
// @this edi   (edi = [ebp+8]: the object is passed on the stack)
// @class basic_ostream
// @branches 1
// @indirect 0
void *basic_ostream_ctor(void *self, void *rdbuf)
{
    char *base = static_cast<char *>(self);
    void **vbtable = *static_cast<void ***>(self);
    std::ptrdiff_t off = reinterpret_cast<std::ptrdiff_t>(vbtable[1]);
    basic_ios *ios = reinterpret_cast<basic_ios *>(base + off);
    *reinterpret_cast<void **>(ios) = g_vt_9B2394;   // 0x009B2394
    sub_429510(ios);                                 // 0x00429510  basic_ios ctor (LIKELY)
    ios->rdbuf_ = rdbuf;
    ios->tie_ = nullptr;
    std::uint32_t initResult = basic_ios_init_helper(ios);   // 0x0046AF90
    ios->fill_ = static_cast<std::uint16_t>(initResult);
    if (ios->rdbuf_ == nullptr) {
        ios->state |= 4u;
        sub_42A240(ios, ios->state, 0);               // 0x0042A240  clear/state helper (LIKELY)
    }
    return self;
}
// basic_ios initialization helper: builds a locale copy through 0x00429700,
// hands it to 0x0046BAD0, releases the locale reference through
// 0x008B2F71/0x008B2F99, then calls vtable slot 10 (byte 0x28) of the result
// with 0x20 and returns that call's value.
// @lift 0046AF90
// @this ecx
// @class basic_ios
// @branches 4
// @indirect 2
std::uint32_t basic_ios_init_helper(basic_ios *self)
{
    (void)self;
    void *loc = nullptr;
    void *arg = sub_429700(&loc);                    // 0x00429700
    std::uint32_t result = sub_46BAD0(arg);          // 0x0046BAD0
    if (loc != nullptr) {
        void *locCopy = nullptr;
        sub_8B2F71(&locCopy, 0);                     // 0x008B2F71
        int *refcount = reinterpret_cast<int *>(static_cast<char *>(loc) + 0x04);
        if (*refcount != 0 && static_cast<std::uint32_t>(*refcount) < 0xFFFFFFFFu)
            --*refcount;
        int keep = (*refcount != 0) ? 0 : ~0;
        sub_8B2F99(&locCopy);                        // 0x008B2F99
        keep &= reinterpret_cast<int>(loc);
        if (keep != 0) {
            void **vt = *reinterpret_cast<void ***>(keep);
            reinterpret_cast<void (*)(void *, int)>(vt[0])(reinterpret_cast<void *>(keep), 1);
        }
    }
    void **vt = *reinterpret_cast<void ***>(result);
    std::uint32_t tail = reinterpret_cast<std::uint32_t (*)(void *, std::uint32_t)>(vt[10])(
        reinterpret_cast<void *>(result), 0x20u);
    return tail;
}
// Deleting destructor, variant A (vtable 0x009B2394 subobject at this-8).
// @lift 0046BF80
// @this ecx   (ecx = complete object + 8)
// @class basic_ostream
// @branches 1
// @indirect 1
// @delegated 0x4 (vbtable[1] read inside install_vbase_vptr)
void *basic_ostream_deleting_dtor_A(void *self, unsigned int flags)
{
    char *complete = complete_object(static_cast<char *>(self), 0x08);
    install_vbase_vptr(complete, 0, g_vt_9B2394);    // 0x009B2394
    char *tail = complete + 0x08;
    *reinterpret_cast<void **>(tail) = g_vt_9447D4; // 0x009447D4
    sub_8B2DDB(tail);                               // 0x008B2DDB
    if (flags & 1u) {
        --g_liveBlockCount;                         // 0x00EAF02C
        g_opDelete(complete);                       // [0x00943480]
    }
    return complete;
}
// Virtual-base vptr install only (0x009B2394).
// @lift 0046BFD0
// @this ecx
// @class basic_ostream
// @branches 0
// @indirect 0
// @delegated 0xFFFFFFF8 (this-8: vbtable pointer of the containing object)
void basic_ostream_vptr_A(void *self)
{
    install_vbase_vptr(self, -0x08, g_vt_9B2394);   // 0x009B2394
}
// Deleting destructor, variant B (vtable 0x009447DC subobject at this-8).
// @lift 004BDF50
// @this ecx   (ecx = complete object + 8)
// @class basic_ostream
// @branches 1
// @indirect 1
// @delegated 0x4 (vbtable[1] read inside install_vbase_vptr)
void *basic_ostream_deleting_dtor_B(void *self, unsigned int flags)
{
    char *complete = complete_object(static_cast<char *>(self), 0x08);
    install_vbase_vptr(complete, 0, g_vt_9447DC);    // 0x009447DC
    char *tail = complete + 0x08;
    *reinterpret_cast<void **>(tail) = g_vt_9447D4; // 0x009447D4
    sub_8B2DDB(tail);                               // 0x008B2DDB
    if (flags & 1u) {
        --g_liveBlockCount;                         // 0x00EAF02C
        g_opDelete(complete);                       // [0x00943480]
    }
    return complete;
}
// Destructor, variant B: installs 0x009447DC in the virtual base, then
// destroys the tail subobject at this+8 (vptr 0x009447D4, 0x008B2DDB).
// @lift 004BDFA0
// @this ecx
// @class basic_ostream
// @branches 0
// @indirect 0
// @delegated 0x4 (vbtable[1] read inside install_vbase_vptr)
void basic_ostream_dtor_B(void *self)
{
    install_vbase_vptr(self, -0x08, g_vt_9447DC);   // 0x009447DC
    char *tail = static_cast<char *>(self) + 0x08;
    *reinterpret_cast<void **>(tail) = g_vt_9447D4; // 0x009447D4
    sub_8B2DDB(tail);                               // 0x008B2DDB
}
// Virtual-base vptr install only (0x009447DC).
// @lift 004BDFC0
// @this ecx
// @class basic_ostream
// @branches 0
// @indirect 0
// @delegated 0xFFFFFFF8 (this-8: vbtable pointer of the containing object)
void basic_ostream_vptr_B(void *self)
{
    install_vbase_vptr(self, -0x08, g_vt_9447DC);   // 0x009447DC
}
    }
}
