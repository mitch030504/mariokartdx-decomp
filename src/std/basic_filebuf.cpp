#include "basic_filebuf.h"
namespace mkdx {
    namespace stdx {
// Destructor body variant A (vtable 0x0094486C slot 1): closes myFile through
// the CRT dispatch slot 0x009434EC.  The callee is not established.
// @lift 00427A70
// @this ecx
// @class basic_filebuf
// @branches 1
// @indirect 1
void basic_filebuf_dtor(basic_filebuf *self)
{
    if (self->myFile != nullptr)                 // +0x54
        g_fileCloseA(self->myFile);             // 0x009434EC
}
// Destructor body variant B (slot 2): identical shape, different dispatch slot
// 0x009434F0.  Both slots are called with the FILE* and popped by the caller.
// @lift 00427A80
// @this ecx
// @class basic_filebuf
// @branches 1
// @indirect 1
void basic_filebuf_dtor_base(basic_filebuf *self)
{
    if (self->myFile != nullptr)                 // +0x54
        g_fileCloseB(self->myFile);             // 0x009434F0
}
// Get-area backup with a file fallback (LIKELY basic_filebuf::pbackfail, slot
// 4).  Fast path: when the get pointer is above the get-area base and the
// requested character matches the previous byte (or c == -1), back the get
// pointer up one and grow the remaining count.  Otherwise: put the character
// through the CRT putc slot when the stream is in the "no state" mode, or park
// it in the one-byte backup slot at +0x48 and let 0x00428B90 fix the get area.
// @lift 00427C80
// @this esi   (esi = ecx at entry)
// @class basic_filebuf
// @branches 9
// @indirect 1
// @extra 0x48 (address taken with lea; the byte store goes through eax)
int basic_filebuf_pbackfail(basic_filebuf *self, int c)
{
    char *gptr = *static_cast<char **>(self->getCurPtr);            // +0x20 -> +0x18
    if (gptr != nullptr) {
        char *gbase = *static_cast<char **>(self->field08Ptr);      // +0x10 -> +0x08
        if (reinterpret_cast<std::uintptr_t>(gptr) >
            reinterpret_cast<std::uintptr_t>(gbase)) {
            std::uint32_t uc = static_cast<std::uint32_t>(c);
            if (c == -1 || uc == static_cast<unsigned char>(gptr[-1])) {
                ++*static_cast<std::int32_t *>(self->getCountPtr);  // +0x30 -> +0x28
                --*static_cast<char **>(self->getCurPtr);           // +0x20 -> +0x18
                return c == -1 ? 0 : c;
            }
        }
    }
    if (self->myFile == nullptr)                                    // +0x54
        return -1;
    if (c == -1)
        return -1;
    if (self->state44 == 0) {                                       // +0x44
        int put = g_filePutc(static_cast<unsigned char>(c), self->myFile); // 0x009434E0
        if (put != -1)
            return put;
    }
    if (*static_cast<char **>(self->getCurPtr) == &self->backupChar) // +0x20, +0x48
        return -1;
    self->backupChar = static_cast<char>(c);                        // +0x48
    std_set_back_00428B90(self);                                    // 0x00428B90
    return c;
}
// Returns the current get character without consuming it: the byte at the get
// pointer when the get area has room, otherwise refill through virtual slot 7
// and pass the result through slot 4.  A -1 from slot 7 ends it (LIKELY
// basic_filebuf::underflow, vtable slot 6).
// @lift 00427D10
// @this esi   (esi = ecx at entry)
// @class basic_filebuf
// @branches 3
// @indirect 2
// @extra 0x00 (vptr read through [esi])
int basic_filebuf_sgetc(basic_filebuf *self)
{
    char *gptr = *static_cast<char **>(self->getCurPtr);            // +0x20 -> +0x18
    if (gptr != nullptr) {
        std::uint32_t cur = reinterpret_cast<std::uint32_t>(gptr);
        std::uint32_t end = cur + static_cast<std::uint32_t>(
            *static_cast<std::int32_t *>(self->getCountPtr));       // +0x30 -> +0x28
        if (cur < end)
            return static_cast<unsigned char>(*gptr);
    }
    int ch = reinterpret_cast<int (*)(basic_filebuf *)>(self->vptr[7])(self); // vptr+0x1C
    if (ch == -1)
        return ch;
    reinterpret_cast<void (*)(basic_filebuf *, int)>(self->vptr[4])(self, ch); // vptr+0x10
    return ch;
}
// Flush-and-sync (LIKELY basic_filebuf::sync, slot 13): when the file is open,
// first asks virtual slot 3 to synchronise with -1, then flushes the FILE* via
// the CRT flush slot; a negative flush result is an error.  A -1 from slot 3 is
// ignored (the lift treats it as success).  Returns 0 on success, -1 on a
// flush error.
// @lift 004281C0
// @this esi   (esi = ecx at entry)
// @class basic_filebuf
// @branches 3
// @indirect 2
// @extra 0x00 (vptr read through [esi])
int basic_filebuf_sync(basic_filebuf *self)
{
    if (self->myFile != nullptr) {                                  // +0x54
        int res = reinterpret_cast<int (*)(basic_filebuf *, int)>(self->vptr[3])(self, -1); // vptr+0x0C
        if (res != -1) {
            int flushed = g_fileFlush(self->myFile);                // 0x0094350C
            if (flushed < 0)
                return -1;
        }
    }
    return 0;
}
    }
}
