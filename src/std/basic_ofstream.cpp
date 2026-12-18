#include "basic_ofstream.h"
namespace mkdx {
    namespace stdx {
// Destructor body of the ofstream family.  The virtual-base vptr is set to
// 0x00A10200, the filebuf at this+4 is torn down (0x004279E0 then its vptr
// 0x009447DC), and the tail subobject at this+0x60 is destroyed through
// 0x008B2DDB after its vptr becomes 0x009447D4.
// @lift 00834630
// @this ecx
// @class basic_ofstream
// @branches 0
// @indirect 0
void basic_ofstream_dtor_00834630(void *self)
{
    install_vbase_vptr(self, 0, g_vt_A10200);                   // 0x00A10200
    basic_filebuf_vtable_init(static_cast<char *>(self) + 0x04); // 0x004279E0
    install_vbase_vptr(self, 0, g_vt_9447DC);                    // 0x009447DC
    char *tail = static_cast<char *>(self) + 0x60;
    *reinterpret_cast<void **>(tail) = g_vt_9447D4;             // 0x009447D4
    sub_8B2DDB(tail);                                           // 0x008B2DDB
}
// Scalar deleting destructor: same teardown as above with `self` pointing 0x60
// into the complete object; frees the complete object when flag bit 0 is set.
// @lift 00834D60
// @this ecx   (ecx = complete object + 0x60)
// @class basic_ofstream
// @branches 1
// @indirect 1
void *basic_ofstream_deleting_dtor(void *self, unsigned int flags)
{
    char *complete = complete_object(static_cast<char *>(self), 0x60);
    install_vbase_vptr(complete, 0, g_vt_A10200);                // 0x00A10200
    basic_filebuf_vtable_init(complete + 0x04);                 // 0x004279E0
    install_vbase_vptr(complete, 0, g_vt_9447DC);                // 0x009447DC
    char *tail = complete + 0x60;
    *reinterpret_cast<void **>(tail) = g_vt_9447D4;             // 0x009447D4
    sub_8B2DDB(tail);                                           // 0x008B2DDB
    if (flags & 1u) {
        --g_liveBlockCount;                                     // 0x00EAF02C
        g_opDelete(complete);                                   // [0x00943480]
    }
    return complete;
}
    }
}
